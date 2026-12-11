#include <config.h>

VM_IMAGE(freertos, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/freertos-over-CROSSCONHyp/build/rzt2m/freertos.bin")

struct vm_config freertos = {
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
        .dev_num = 3,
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
            // {
            //     //Timer
            //     .pa = 0x90000000, 
            //     .va = 0x90000000,
            //     .size = 0x3000, 
            //     .interrupt_num = 1,
            //     .interrupts = (irqid_t[]) {125} // <--- CH4 do MTU3 93+32=125, 463+32=495    
            // },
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

VM_IMAGE(mtower3, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/mTower3/build/secure/arch/cortex-r52/rzt2m/src/rzt2m/secure/bl32.bin")

struct vm_config mtower3 = {
    .image = VM_IMAGE_LOADED(0x10130000, 0x10130000, 0x30000),
    .entry = 0x10130000,
    .type = 1,
    .children_num = 1,
    .children = (struct vm_config*[]) { &freertos },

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
        .dev_num = 3,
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
            // {
            //     //Timer
            //     .pa = 0x90000000, 
            //     .va = 0x90000000,
            //     .size = 0x3000, 
            //     //.interrupt_num = 1,
            //     //.interrupts = (irqid_t[]) {125} // <--- CH4 do MTU3 93+32=125, 463+32=495    
            // },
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

VM_IMAGE(mtower, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/mTower/build/secure/arch/cortex-r52/rzt2m/src/rzt2m/secure/bl32.bin")

struct vm_config mtower = {
    .image = VM_IMAGE_LOADED(0x10100000, 0x10100000, 0x30000),
    .entry = 0x10100000,
    .type = 1,
    .children_num = 1,
    .children = (struct vm_config*[]) { &mtower3 },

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
        .dev_num = 3,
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
            // {
            //     //Timer
            //     .pa = 0x90000000, 
            //     .va = 0x90000000,
            //     .size = 0x3000, 
            //     //.interrupt_num = 1,
            //     //.interrupts = (irqid_t[]) {125} // <--- CH4 do MTU3 93+32=125, 463+32=495    
            // },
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
        &mtower
    }
};