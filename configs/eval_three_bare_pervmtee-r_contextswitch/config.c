#include <config.h>

VM_IMAGE(nonsecbare, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/TestContextSwitch/baremetal-nonsecure/build/rzt2m/baremetal.bin")

struct vm_config nonsecbare = {
    .image = VM_IMAGE_LOADED(0x10160000, 0x10160000, 0x30000),
    .entry = 0x10160000,
    .type = 0,

    .platform = {
        .mmu = false,
        .cpu_num = 1,
        .region_num = 1,
        .regions =  (struct vm_mem_region[]) {
            {
                .base = 0x10160000, //SRAM1
                .size = 0x30000,
                .place_phys = true,
                .phys = 0x10160000
            }
        },
        .dev_num = 4,
        .devs =  (struct vm_dev_region[]) {
            {   
                /* UART0 */
                .pa = 0x80002000, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .va = 0x80002000, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .size = 0x400,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {337}
            },
            {
                .pa = 0x80280000, //SCI + TIMER -> habilita escrta
                .va = 0x80280000,
                .size = 0x3000,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {27}
            },
            {
                /* Shared MTU7 benchmark counter; no interrupt is assigned. */
                .pa = 0x90001000,
                .va = 0x90001000,
                .size = 0x1000
            },
            {
                .pa = 0x81280000,
                .va = 0x81280000,
                .size = 0x2000
            }
        },

        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x10080000,
                .size = 0x10000,
                .shmem_id = 0,
            //     .interrupt_num = 1,
            //     .interrupts = (irqid_t[]) {42}
            }
        },

        .arch = {
            .gic = {
                .gicc_addr = 0x91000000, //joao
                .gicd_addr = 0x94000000, //joao
                .gicr_addr = 0x94100000
            }
        }
    },
};

VM_IMAGE(secbare2, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/TestContextSwitch/baremetal-secure2/build/rzt2m/baremetal.bin")

struct vm_config secbare2 = {
    .image = VM_IMAGE_LOADED(0x10130000, 0x10130000, 0x30000),
    .entry = 0x10130000,
    .type = 1,
    .children_num = 1,
    .children = (struct vm_config*[]) { &nonsecbare },

    .platform = {
        .mmu = false,
        .cpu_num = 1,
        .region_num = 1,
        .regions =  (struct vm_mem_region[]) {
            {
                .base = 0x10130000, //SRAM1
                .size = 0x30000,
                .place_phys = true,
                .phys = 0x10130000
            }
        },
        .dev_num = 4,
        .devs =  (struct vm_dev_region[]) {
            {   
                /* UART0 */
                .pa = 0x80001800, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .va = 0x80001800, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .size = 0x400,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {329} /* RXI2: 297 + GIC SPI offset 32 */
            },
            {
                .pa = 0x80280000, //SCI + TIMER -> habilita escrta
                .va = 0x80280000,
                .size = 0x3000
            },
            {
                /* Shared MTU7 benchmark counter; no interrupt is assigned. */
                .pa = 0x90001000,
                .va = 0x90001000,
                .size = 0x1000
            },
            {
                .pa = 0x81280000,
                .va = 0x81280000,
                .size = 0x2000
            }
        },

        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x10080000,
                .size = 0x10000,
                .shmem_id = 0,
                //.interrupt_num = 1,
                //.interrupts = (irqid_t[]) {42}
            }
        },

        .arch = {
            .gic = {
                .gicc_addr = 0x91000000, //joao
                .gicd_addr = 0x94000000, //joao
                .gicr_addr = 0x94100000
            }
        }
    },
};

VM_IMAGE(secbare, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/TestContextSwitch/baremetal-secure/build/rzt2m/baremetal.bin")

struct vm_config secbare = {
    .image = VM_IMAGE_LOADED(0x10100000, 0x10100000, 0x30000),
    .entry = 0x10100000,
    .type = 1,
    .children_num = 1,
    .children = (struct vm_config*[]) { &secbare2 },

    .platform = {
        .mmu = false,
        .cpu_num = 1,
        .region_num = 1,
        .regions =  (struct vm_mem_region[]) {
            {
                .base = 0x10100000, //SRAM1
                .size = 0x30000,
                .place_phys = true,
                .phys = 0x10100000
            }
        },
        .dev_num = 4,
        .devs =  (struct vm_dev_region[]) {
            {   
                /* UART0 */
                .pa = 0x80001000, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .va = 0x80001000, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .size = 0x400,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {321} //289+32=321
            },
            {
                .pa = 0x80280000, //SCI + TIMER -> habilita escrta
                .va = 0x80280000,
                .size = 0x3000
            },
            {
                /* Shared MTU7 benchmark counter; no interrupt is assigned. */
                .pa = 0x90001000,
                .va = 0x90001000,
                .size = 0x1000
            },
            {
                .pa = 0x81280000,
                .va = 0x81280000,
                .size = 0x2000
            }
        },

        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x10080000,
                .size = 0x10000,
                .shmem_id = 0,
                //.interrupt_num = 1,
                //.interrupts = (irqid_t[]) {42}
            }
        },

        .arch = {
            .gic = {
                .gicc_addr = 0x91000000, //joao
                .gicd_addr = 0x94000000, //joao
                .gicr_addr = 0x94100000
            }
        }
    },
};

struct config config = {

    CONFIG_HEADER
    .shmemlist_size = 1,
    .shmemlist = (struct shmem[]) {
        [0] = { .base = 0x10080000, .size = 0x10000,},
    },
    .vmlist_size = 1,
    .vmlist = (struct vm_config*[]) {
        &secbare
    }
};
