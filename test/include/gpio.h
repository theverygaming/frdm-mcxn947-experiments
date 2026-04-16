#pragma once
#include <stdint.h>

void port_init();
#define PORT_MODE_DSE_LOW (0)
#define PORT_MODE_DSE_HIGH (1)
void port_mode(unsigned int port, unsigned int pin, unsigned int flags);
void gpio_init();
#define GPIO_PIN_MODE_INPUT (0)
#define GPIO_PIN_MODE_OUTPUT (1)
void gpio_pin_mode(unsigned int port, unsigned int pin, unsigned int flags);
#define GPIO_LOW (0)
#define GPIO_HIGH (1)
void gpio_out_write(unsigned int port, unsigned int pin, int status);
