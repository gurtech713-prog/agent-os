// main.c - Kernel entry point
#include "kernel.h"

void putc(char c) {
    static int x = 0, y = 0;
    volatile char *vga = (char *)0xB8000;
    
    if (c == '\n') {
        x = 0;
        y++;
    } else {
        vga[(y * 80 + x) * 2] = c;
        vga[(y * 80 + x) * 2 + 1] = 0x07; // white on black
        x++;
        if (x >= 80) {
            x = 0;
            y++;
        }
    }
    
    if (y >= 25) {
        // Simple scroll: clear screen
        for (int i = 0; i < 80 * 25; i++) {
            vga[i * 2] = ' ';
            vga[i * 2 + 1] = 0x07;
        }
        x = 0;
        y = 0;
    }
}

void puts(const char *str) {
    while (*str) {
        putc(*str++);
    }
}

void kernel_main(unsigned long magic, unsigned long *mbd) {
    (void)magic;
    (void)mbd;
    
    puts("Hello from my kernel!");
    puts("\n");
    puts("Kernel loaded successfully.\n");
    
    while (1) {
        __asm__ volatile ("hlt");
    }
}
