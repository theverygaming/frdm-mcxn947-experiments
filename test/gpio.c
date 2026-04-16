#include <stdint.h>
#include <gpio.h>
#include <mmio.h>

#define SYSCON0_BASE 0x40000000lu

#define RESETCTRL_PRESETCTRLSET_BASE(n) ((SYSCON0_BASE + 0x120) + (4 * n))
#define RESETCTRL_PRESETCTRLCLR_BASE(n) ((SYSCON0_BASE + 0x140) + (4 * n))

#define AHBCLKCTRL_AHBCLKCTRLSET_BASE(n) ((SYSCON0_BASE + 0x220) + (4 * n))
#define AHBCLKCTRL_AHBCLKCTRLCLR_BASE(n) ((SYSCON0_BASE + 0x240) + (4 * n))

static void resetctrl_reset(unsigned int n, uint32_t data) {
    mmio_write_32(RESETCTRL_PRESETCTRLSET_BASE(n), data);
    // TODO: do we need to wait here????????
    mmio_write_32(RESETCTRL_PRESETCTRLCLR_BASE(n), data);
}

static void ahbclkctrl_enable(unsigned int n, uint32_t data) {
    mmio_write_32(AHBCLKCTRL_AHBCLKCTRLSET_BASE(n), data);
}

#define PORT_BASE(n) (0x40116000 + (0x1000 * n))
#define PORT_PCR_N(n) (0x80 + (4 * n))

void port_init() {
    // reset PORT0-4
    resetctrl_reset(0, 0b11111 << 13);
    // enable CLK on PORT0-4
    ahbclkctrl_enable(0, 0b11111 << 13);
}

void port_mode(unsigned int port, unsigned int pin, unsigned int flags) {
    // TODO: implement - I didn't see any reason to cuz the default config seems fine for blinking an LED?

    // maybe the default config isn't fine. Lets allow setting that drive thing
    uint32_t p = mmio_read_32(PORT_BASE(port) + PORT_PCR_N(pin));
    if (flags & 0x1) {
        p |= (1 << 6); // 1 = DSE HIGH
    } else {
        // FIXME: support unsetting lol
    }
    //p = (1 << 6) | (1 << 12);
    mmio_write_32(PORT_BASE(port) + PORT_PCR_N(pin), p);
}

#define GPIO_BASE(n) (0x40096000 + (0x2000 * n))
// port data direction
#define GPIO_PDDR 0x54
// port input disable
#define GPIO_PIDR 0x58
// port set output
#define GPIO_PSOR 0x44
// port clear output
#define GPIO_PCOR 0x48

void gpio_init() {
    // reset GPIO0-4
    resetctrl_reset(0, 0b11111 << 19);
    // enable CLK on GPIO0-4
    ahbclkctrl_enable(0, 0b11111 << 19);
}

void gpio_pin_mode(unsigned int port, unsigned int pin, unsigned int flags) {
    uint32_t pddr = mmio_read_32(GPIO_BASE(port) + GPIO_PDDR);
    uint32_t pidr = mmio_read_32(GPIO_BASE(port) + GPIO_PIDR);
    if (flags & 0x1) {
        pddr |= 1 << pin;
        pidr &= ~(1 << pin);
    } else {
        pidr |= 1 << pin;
        pddr &= ~(1 << pin);
    }
    mmio_write_32(GPIO_BASE(port) + GPIO_PDDR, pddr);
    mmio_write_32(GPIO_BASE(port) + GPIO_PIDR, pidr);
}

void gpio_out_write(unsigned int port, unsigned int pin, int status) {
    uint32_t p = 1 << pin;
    if (status == GPIO_HIGH) {
        mmio_write_32(GPIO_BASE(port) + GPIO_PSOR, p);
    } else {
        mmio_write_32(GPIO_BASE(port) + GPIO_PCOR, p);
    }
}
