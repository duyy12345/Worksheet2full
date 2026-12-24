#include "terminal.h"
#include "frame_buffer.h"
#include "keyboard.h"
#include "hardware_interrupt_enabler.h"
#include "kstring.h"
#include "io.h"

#define PROMPT     "myos> "
#define LINE_MAX   128
#define OS_VERSION "myos 0.2 (UFCFWK-15-2 Worksheet 2)"

struct command {
    const char *name;
    const char *help;
    void (*function)(char *args);
};

static void cmd_help(char *args);
static void cmd_echo(char *args);
static void cmd_clear(char *args);
static void cmd_version(char *args);
static void cmd_color(char *args);
static void cmd_shutdown(char *args);

static const struct command commands[] = {
    { "help",     "help               show available commands", cmd_help },
    { "echo",     "echo [text]        print text to screen",    cmd_echo },
    { "clear",    "clear              clear the screen",        cmd_clear },
    { "version",  "version            show the OS version",     cmd_version },
    { "color",    "color [name]       change text colour",      cmd_color },
    { "shutdown", "shutdown           power off QEMU",          cmd_shutdown },
};
#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))

struct colour_name {
    const char *name;
    u8int value;
};

static const struct colour_name colour_names[] = {
    { "white",   FB_WHITE },
    { "grey",    FB_LIGHT_GREY },
    { "red",     FB_LIGHT_RED },
    { "green",   FB_LIGHT_GREEN },
    { "blue",    FB_LIGHT_BLUE },
    { "cyan",    FB_LIGHT_CYAN },
    { "magenta", FB_LIGHT_MAGENTA },
    { "yellow",  FB_YELLOW },
};
#define COLOUR_COUNT (sizeof(colour_names) / sizeof(colour_names[0]))

static u8int text_colour = FB_LIGHT_GREY;

static void cmd_help(__attribute__((unused)) char *args) {
    fb_write("Available commands:\n");
    for (u32int i = 0; i < COMMAND_COUNT; i++) {
        fb_write("  ");
        fb_write(commands[i].help);
        fb_write("\n");
    }
}

static void cmd_echo(char *args) {
    fb_write(args);
    fb_write("\n");
}

static void cmd_clear(__attribute__((unused)) char *args) {
    fb_clear();
}

static void cmd_version(__attribute__((unused)) char *args) {
    fb_write(OS_VERSION);
    fb_write("\n");
}

static void cmd_color(char *args) {
    for (u32int i = 0; i < COLOUR_COUNT; i++) {
        if (strcmp(args, colour_names[i].name) == 0) {
            text_colour = colour_names[i].value;
            fb_set_color(text_colour, FB_BLACK);
            fb_write("Text colour changed.\n");
            return;
        }
    }
    fb_write("Usage: color <name> (");
    for (u32int i = 0; i < COLOUR_COUNT; i++) {
        if (i > 0) fb_write(", ");
        fb_write(colour_names[i].name);
    }
    fb_write(")\n");
}

static void cmd_shutdown(__attribute__((unused)) char *args) {
    fb_set_color(FB_YELLOW, FB_BLACK);
    fb_write("Shutting down...\n");
    disable_hardware_interrupts();
    outw(0x604, 0x2000);    /* QEMU newer ACPI power off */
    outw(0xB004, 0x2000);   /* QEMU older / Bochs power off */
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

void terminal_execute(char *line) {
    /* Skip leading spaces */
    while (*line == ' ') {
        line++;
    }
    if (*line == '\0') {
        return;
    }

    /* First word is command name */
    char *name = line;
    while (*line != '\0' && *line != ' ') {
        line++;
    }
    if (*line != '\0') {
        *line = '\0';
        line++;
        while (*line == ' ') {
            line++;
        }
    }

    /* Everything after the command is the argument string */
    char *args = line;
    size_t len = strlen(args);
    while (len > 0 && args[len - 1] == ' ') {
        args[--len] = '\0';
    }

    for (u32int i = 0; i < COMMAND_COUNT; i++) {
        if (strcmp(name, commands[i].name) == 0) {
            commands[i].function(args);
            return;
        }
    }

    fb_write("Unknown command: ");
    fb_write(name);
    fb_write("\nType 'help' for a list of commands.\n");
}

void terminal_run(void) {
    char line[LINE_MAX];

    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("Welcome to myos! Type 'help' for a list of commands.\n");

    for (;;) {
        fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
        fb_write(PROMPT);
        fb_set_color(text_colour, FB_BLACK);

        readline(line, LINE_MAX);
        terminal_execute(line);
    }
}
