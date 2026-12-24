#include "serial.h"
#include "functions.h"

static void print_result(const char *label, int value) {
    serial_write(label);
    serial_write(" = ");
    serial_write_dec(value);
    serial_write("\n");
}

int kmain(void) {
    /* Serial port lets us print results before building the framebuffer in Task 3 */
    serial_init();
    serial_write("== Part 1 Task 2: calling C from assembler ==\n");

    print_result("sum_of_three(1, 2, 3)", sum_of_three(1, 2, 3));
    print_result("factorial(5)", factorial(5));
    print_result("gcd(48, 18)", gcd(48, 18));

    serial_write("sum_of_three(0x1000, 0x2000, 0x3000) -> EAX = 0x6000\n");

    /* Returned to loader.s in EAX so logQ.txt shows EAX=00006000 */
    return sum_of_three(0x1000, 0x2000, 0x3000);
}
