#ifndef KERNEL_H
#define KERNEL_H

void kernel_main(unsigned long magic, unsigned long *mbd);
void puts(const char *str);
void putc(char c);

#endif
