#include <config.h>

struct vm_config nonsecurebare = {
    .image = VM_IMAGE_LOADED(0x30000, 0x30000, 0xE020),
    .entry = 0x30000,

    .type = 0,

    .platform = {
        .cpu_num = 1,
        .region_num = 2,
        .regions =  (struct vm_mem_region[]) {
                {
                    .base = 0x20020000,
                    .size = 0x10000,
                    .place_phys = true,
                    .phys = 0x20020000
                },
                { //FLASH: without it code can't run
                    .base = 0x30000,
                    .size = 0x10000,
                    .place_phys = true,
                    .phys = 0x30000
                }
            },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x20000000, //there wasn't any conflict with the parent VM, but since this is shared memory, it doesn't matter which one we choose
                .size = 0x10000,
                .shmem_id = 0//,
                // .interrupt_num = 1, //I had to remove this, othewise there were interrupt conflicts between the parent and the child.
                // .interrupts = (irqid_t[]) {78}
            },
        },
        .dev_num = 3,
        .devs =  (struct vm_dev_region[]) {
            { //removed cause of limited number of SAU regions
                /* Flexcomm Interface 2 (USART2) */
                .pa = 0x40089000,
                .va = 0x40089000,
                .size = 0x1000,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {17+16}
            },
            { //removed cause of limited number of SAU regions
                /* TIMER0 */
                .pa = 0x40008000,
                .va = 0x40008000,
                .size = 0x1000,
                //.interrupt_num = 1, //when using timer to measure context switch comment
                //.interrupts = (irqid_t[]) {10+16}
            },
            {
                /* SYSCON + IOCON */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x2000,
            }
        }
    }
};

struct vm_config securebare2 = {
    .image = VM_IMAGE_LOADED(0x70000, 0x70000, 0xD588),
    .entry = 0x70000,

    .type = 1,//check if type matterss
    .children_num = 1,
    .children = (struct vm_config*[]) { &nonsecurebare },

    .platform = {
        .cpu_num = 1,
        .region_num = 2,
        .regions =  (struct vm_mem_region[]) {
                {
                    .base = 0x20030000,
                    .size = 0x10000,
                    .place_phys = true,
                    .phys = 0x20030000
                },
                { //FLASH: without it code can't run
                    .base = 0x70000,
                    .size = 0x20000,
                    .place_phys = true,
                    .phys = 0x70000
                }
            },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x20000000, //there wasn't any conflict with the parent VM, but since this is shared memory, it doesn't matter which one we choose
                .size = 0x10000,
                .shmem_id = 0//,
                // .interrupt_num = 1, //I had to remove this, othewise there were interrupt conflicts between the parent and the child.
                // .interrupts = (irqid_t[]) {78}
            },
        },
        .dev_num = 1,
        .devs = (struct vm_dev_region[]) {
            {
                /* Shared free-running CTIMER0 context-switch counter. */
                .pa = 0x40008000,
                .va = 0x40008000,
                .size = 0x1000,
            },
        }
    }
};


struct vm_config securebare = {
    .image = VM_IMAGE_LOADED(0x20000, 0x20000, 0xAC44),
    .entry = 0x20000,

    .type = 1,//check if type matterss
    .children_num = 1,
    .children = (struct vm_config*[]) { &securebare2 },

    .platform = {
        .cpu_num = 1,
        .region_num = 3,
        .regions =  (struct vm_mem_region[]) {
                {
                    .base = 0x20010000, //SRAM1
                    .size = 0x10000
                    // .place_phys = true, //since this is the parent, no need place_phys configuration parameter
                    // .phys = 0x20020000
                },
                { //FLASH: without it code can't run
                    .base = 0x20000,
                    .size = 0x10000
                    // .place_phys = true,
                    // .phys = 0x80000
                },
                { // NMPA DCDC calibration data used by POWER_SetVoltageForFreq.
                    .base = 0x9FC00,
                    .size = 0x400,
                    .place_phys = true,
                    .phys = 0x9FC00
                }
            },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                /* TA1 publishes CA-to-TA samples for the non-secure VM. */
                .base = 0x20000000,
                .size = 0x10000,
                .shmem_id = 0
            },
        },
        .dev_num = 3,
        .devs =  (struct vm_dev_region[]) {
            {
                /* SYSCON, IOCON, CTIMER0 and intervening LPC55S69 MMIO. */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x9000,
            },
            {
                /* ANACTRL and PMC are grouped to fit the LPC55S69 SAU limit. */
                .pa = 0x40013000,
                .va = 0x40013000,
                .size = 0xE000,
            },
            {
                /* FLASH controller for 150 MHz wait-state setup. */
                .pa = 0x40034000,
                .va = 0x40034000,
                .size = 0x1000,
            }
        }
    }
};

struct config config = {

    CONFIG_HEADER
    .shmemlist_size = 1,
    .shmemlist = (struct shmem[]) {
        [0] = { .base = 0x20000000, .size = 0x10000,},
    },
    .vmlist_size = 1,
    .vmlist = (struct vm_config*[]) {
        &securebare
    }
};

