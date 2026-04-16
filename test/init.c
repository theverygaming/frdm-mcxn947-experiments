#include <main.h>
#include <stdint.h>

void hcf();

uint8_t stack[4096] __attribute__((aligned(8)));

extern uint32_t __data_start;
extern uint32_t __data_end;
extern uint32_t __data_load;
void init_data() {
    uint32_t *src = &__data_load;
    uint32_t *dst = &__data_start;

    while (dst < &__data_end) {
        *dst++ = *src++;
    }
}

extern uint32_t __bss_start;
extern uint32_t __bss_end;
void init_bss() {
    uint32_t *dst = &__bss_start;
    while (dst < &__bss_end) {
        *dst++ = 0;
    }
}

void handle_reset(void);

// MCX N Reference Manual (MCXNP184M150F70RM): 3.3.3 Interrupt channel assignments
// at the same time part of this is the image header: MCX N Reference Manual (MCXNP184M150F70RM): Table 228. Image header
__attribute__((used, section(".ivt"))) void (* const interrupt_vector_table[172])(void) = {
    // vector 0: initial SP
    (void (*)(void))(&stack[0] + sizeof(stack)),
    // vector 1: initial PC (reset)
    &handle_reset,
    // vector 2: NMI
    &hcf,
    // vector 3: Hard fault
    &hcf,
    // vector 4: MemManage fault
    &hcf,
    // vector 5: Bus fault
    &hcf,
    // vector 6: Usage fault
    &hcf,
    // vector 7: Secure fault
    &hcf,
    // vector 8: reserved - image header: image length -> not set for this image type I think?
    0,
    // vector 9: reserved - image header: image type (0 = plain image, no version, no TZM preset)
    0,
    // vector 10: reserved - image header: offset to extended header -> not set for this image type (plain image)
    0,
    // vector 11: Supervisor call
    &hcf,
    // vector 12: Debug monitor
    &hcf,
    // vector 13: reserved - image header: imageExecutionAddress (0 = Execute-In-Place (XIP) image)
    0,
    // vector 14: Pendable request for system service
    &hcf,
    // vector 15: System Tick Timer
    &hcf,
    // bunch of IRQs, we'll figure that out later..
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
    &hcf,
};
