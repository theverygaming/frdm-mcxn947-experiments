.syntax unified
.thumb

.global handle_reset
.type handle_reset, %function
handle_reset:
    // disable interrupts
    cpsid i

    // set VTOR
    ldr r0, =interrupt_vector_table
    ldr r1, =0xe000ed08 // Arm v8-M Architecture Reference Manual (DDI0553B.y version ID09082024): D1.2.272 VTOR, Vector Table Offset Register
    str r0, [r1]

    // get initial SP from vector table
    // r0 still points to interrupt_vector_table
    ldr r1, [r0]

    // set msp
    msr msp, r1

    // set msplim 
    ldr r1, =stack
    msr msplim, r1

    // FIXME: removed calls to init_data and init_bss cuz they be doin a little bullshit rn (init_bss is overwriting the stack, crashing the system)
    // init .data section
    //bl init_data

    // init .bss section
    //bl init_bss

    // re-enable interrupts
    cpsie i

    // run user code
    bl setup
call_loop:
    bl loop
    b call_loop

.global hcf
.type hcf, %function
hcf:
    // disable interrupts
    cpsid i
hcf_loop:
    // wait for interrupt
    wfi
    b hcf_loop
