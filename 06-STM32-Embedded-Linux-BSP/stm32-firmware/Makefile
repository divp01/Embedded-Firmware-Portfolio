.RECIPEPREFIX := >
TARGET  := build/blink
CFLAGS  := -mcpu=cortex-m3 -mthumb -Wall -Wextra -O0 -g -ffreestanding -ICore -Iuart -Ispi
LDFLAGS := -T stm32f103c8.ld -nostdlib -Wl,-Map=$(TARGET).map
SRCS    := Core/main.c Core/startup.c Core/button.c uart/uart.c spi/spi.c

all: $(TARGET).bin

$(TARGET).elf: $(SRCS) stm32f103c8.ld
> mkdir -p build
> arm-none-eabi-gcc $(CFLAGS) $(SRCS) $(LDFLAGS) -o $@

$(TARGET).bin: $(TARGET).elf
> arm-none-eabi-objcopy -O binary $< $@
> arm-none-eabi-size $<

clean:
> rm -rf build

.PHONY: all clean