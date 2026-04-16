CROSS = arm-none-eabi-
LD = ld
CC = gcc
OBJCOPY = objcopy
# -mfloat-abi=soft: actually CPU0 has an FPU and CPU1 doesn't. Lets be safe and just use softfloat
CFLAGS = -Wall -Werror -I./include -mcpu=cortex-m33 -mthumb -nostartfiles -ffreestanding -fno-builtin -mfloat-abi=soft
LDFLAGS = -T linker.ld -nostdlib

.PHONY: all
all: out.bin

out.elf: init.o main.o handle_reset.o gpio.o uart.o
	$(CROSS)$(LD) $(LDFLAGS) -o $@ $^

out.bin: out.elf
	$(CROSS)$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CROSS)$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CROSS)$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f out.elf out.bin init.o main.o handle_reset.o gpio.o uart.o
