/**
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (c) Bao Project and Contributors. All rights reserved.
 */

#include <crossconhyp.h>
#include <cpu.h>
#include <platform.h>
#include <arch/sysregs.h>

cpuid_t CPU_MASTER __attribute__((section(".data")));

/* Perform architecture dependent cpu cores initializations */
void cpu_arch_init(cpuid_t cpuid, paddr_t load_addr)
{
    UNUSED_ARG(cpuid);
    UNUSED_ARG(load_addr);

    volatile uint32_t* demcr = (volatile uint32_t*)0xe000edfcUL;
    volatile uint32_t* dwt_lar = (volatile uint32_t*)0xe0001fb0UL;
    volatile uint32_t* dwt_ctrl = (volatile uint32_t*)0xe0001000UL;
    volatile uint32_t* dwt_cyccnt = (volatile uint32_t*)0xe0001004UL;

    *demcr |= 0x01000000UL;
    *dwt_lar = 0xc5acce55UL;
    *dwt_cyccnt = 0;
    *dwt_ctrl = (*dwt_ctrl & ~(1UL << 23)) | 1UL;
}

void cpu_arch_standby()
{
    __asm__ volatile("wfi");
}

void cpu_arch_powerdown()
{
    __asm__ volatile("wfi");
}

void cpu_arch_park()
{
    // reset stack
    __asm__ volatile("mov sp, %0\n\r" ::"r"(&cpu()->stack[STACK_SIZE]));

    // enable interrupts
    // TODO:ARMV8M - What should we do here?
    // asm volatile("msr   daifclr, 0x3");

    while (true) {
        __asm__ volatile("wfi");
    }
}

void cpu_arch_idle()
{
    while (true) {
        __asm__ volatile("wfi");
    }
}
