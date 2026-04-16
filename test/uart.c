#include <uart.h>
#include <mmio.h>

#define LPUART_BASE(n) (n < 4 ? 0x40092000 + (0x1000 * n) : 0x400B4000 + (0x1000 * (n - 4)))

void uart_init() {

}

void uart_write(const char *s) {

}
