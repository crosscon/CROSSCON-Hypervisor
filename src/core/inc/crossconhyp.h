/**
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (c) Bao Project and Contributors. All rights reserved.
 */

#ifndef __BAO_H__
#define __BAO_H__

#include <arch/crossconhyp.h>

#ifndef __ASSEMBLER__

#include <types.h>
#include <console.h>
#include <util.h>

#define CROSSCONHYP_BENCHMARK_SILENT 1

#if CROSSCONHYP_BENCHMARK_SILENT
#define INFO(...)    ((void)0)
#define WARNING(...) ((void)0)
#define ERROR(...)                 \
    do {                           \
        while (true) { };          \
    } while (false);
#else
#define INFO(...)    console_printk("CROSSCONHYP INFO: " __VA_ARGS__);

#define WARNING(...) console_printk("CROSSCONHYP WARNING: " __VA_ARGS__);

#define ERROR(...)                                 \
    do {                                           \
        console_printk("CROSSCONHYP ERROR: " __VA_ARGS__); \
        while (true) { };                          \
    } while (false);
#endif

void init(cpuid_t cpu_id);

#endif /* __ASSEMBLER__ */

#endif /* __BAO_H__ */
