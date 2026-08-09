# Makefile for building a simple kernel

CC = gcc
AS = nasm
LD = ld
CFLAGS = -ffreestanding -O2 -Wall -Wextra -I./include -m32 -fno-pie -fno-stack-protector -nostdlib -nostartfiles
LDFLAGS = -T linker/kernel.ld -m elf_i386

SRCS_C = $(wildcard src/*.c)
OBJS_C = $(SRCS_C:.c=.o)

SRCS_ASM = $(wildcard src/*.asm)
OBJS_ASM = $(SRCS_ASM:.asm=.o)

OBJS = $(OBJS_C) $(OBJS_ASM)

TARGET = kernel.bin

all: $(TARGET)

$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

src/%.o: src/%.asm
	$(AS) -f elf32 $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	qemu-system-i386 -kernel $(TARGET)

.PHONY: all clean run
