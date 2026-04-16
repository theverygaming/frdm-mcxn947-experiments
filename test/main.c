#include <gpio.h>
#include <uart.h>

void setup() {
    uart_init();
    uart_write("hello world!\r\n");
    port_init();
    gpio_init();

    // RGB LED red P0_10
    port_mode(0, 10, PORT_MODE_DSE_HIGH);
    gpio_pin_mode(0, 10, GPIO_PIN_MODE_OUTPUT);
    gpio_out_write(0, 10, GPIO_HIGH);

    // RGB LED green P0_27
    port_mode(0, 27, PORT_MODE_DSE_HIGH);
    gpio_pin_mode(0, 27, GPIO_PIN_MODE_OUTPUT);
    gpio_out_write(0, 27, GPIO_HIGH);

    // RGB LED blue P1_2
    port_mode(1, 2, PORT_MODE_DSE_HIGH);
    gpio_pin_mode(1, 2, GPIO_PIN_MODE_OUTPUT);
    gpio_out_write(1, 2, GPIO_HIGH);
}

static void rel_wait(unsigned int n) {
    volatile int x;
    for (unsigned int i = 0; i < n; i++) {
        x++;
    }
}

void loop() {
    gpio_out_write(0, 10, GPIO_HIGH);
    rel_wait(10000);
    gpio_out_write(0, 10, GPIO_LOW);
    rel_wait(500);
}
