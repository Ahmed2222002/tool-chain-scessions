CC = arm-none-eabi-gcc

CFLAGS = -c -mcpu=$(MACH) -mthumb

MACH = cortex-m4

LDFLAGS = -T stm32f446_linkerScript.ld -nostdlib -Wl,-Map=final.map

main.o: main.c
	$(CC) $(CFLAGS) main.c -o main.o

GPIO_prog.o: GPIO_prog.c
	$(CC) $(CFLAGS) GPIO_prog.c -o GPIO_prog.o

stm32f446_startup.o: stm32f446_startup.c
	$(CC) $(CFLAGS) stm32f446_startup.c -o stm32f446_startup.o

final.elf: main.o GPIO_prog.o stm32f446_startup.o
	$(CC) $(LDFLAGS) $^ -o $@

all: main.o GPIO_prog.o stm32f446_startup.o final.elf

clean:
	del *.o *.elf