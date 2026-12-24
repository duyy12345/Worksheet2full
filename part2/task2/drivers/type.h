#ifndef INCLUDE_TYPE_H
#define INCLUDE_TYPE_H

typedef unsigned int   u32int;
typedef int            s32int;
typedef unsigned short u16int;
typedef short          s16int;
typedef unsigned char  u8int;
typedef char           s8int;
typedef unsigned int   size_t;

#define NULL ((void *)0)

/* VGA text mode colours */
#define FB_BLACK         0
#define FB_BLUE          1
#define FB_GREEN         2
#define FB_CYAN          3
#define FB_RED           4
#define FB_MAGENTA       5
#define FB_BROWN         6
#define FB_LIGHT_GREY    7
#define FB_DARK_GREY     8
#define FB_LIGHT_BLUE    9
#define FB_LIGHT_GREEN   10
#define FB_LIGHT_CYAN    11
#define FB_LIGHT_RED     12
#define FB_LIGHT_MAGENTA 13
#define FB_YELLOW        14
#define FB_WHITE         15

/* Aliases matching the worksheet examples */
#define BLACK      FB_BLACK
#define BLUE       FB_BLUE
#define LIGHT_GREY FB_LIGHT_GREY

#endif /* INCLUDE_TYPE_H */
