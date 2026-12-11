#include <config.h>

VM_IMAGE(nonsecurebare, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/TestBareInterruptLatency/baremetal-nonsecure/build/rzt2m/baremetal.bin")

struct vm_config nonsecurebare = {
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
                .pa = 0x80002000U, //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
                .va = 0x80002000U   , //CH0=0x80001000 CH2=0x80001800 CH4=0x80002000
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
            }//,
            // { //used to config pinnout and to enable the SCI pins in microkBUS
            //     .pa = 0x81030000,
            //     .va = 0x81030000,
            //     .size = 0x10000
            // },
            // {
            //     .pa = 0x800A0000,
            //     .va = 0x800A0000,
            //     .size = 0x10000
            // }
        },

        // .ipc_num = 1,
        // .ipcs = (struct ipc[]) {
        //     {
        //         .base = 0x10080000,
        //         .size = 0x10000,
        //         .shmem_id = 0,
        //     //     .interrupt_num = 1,
        //     //     .interrupts = (irqid_t[]) {42}
        //     }
        // },

        .arch = {
            .gic = {
                .gicc_addr = 0x91000000, //joao
                .gicd_addr = 0x94000000, //joao
                .gicr_addr = 0x94100000
            }
        }
    },
};

VM_IMAGE(baresec, "/home/mjs/CROSSCON/TOREMOVE/RebaseTester/TestBareInterruptLatency/baremetal-secure/build/rzt2m/baremetal.bin")

struct vm_config baresec = {
    .image = VM_IMAGE_LOADED(0x10100000, 0x10100000, 0x30000),
    .entry = 0x10100000,
    .type = 1,
    .children_num = 1,
    .children = (struct vm_config*[]) { &nonsecurebare },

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
                .interrupt_num = 4,
                .interrupts = (irqid_t[]) {320,321,322,323} //288+32=320, 289+32=321, 290+32=322, 291+32=323*/
            },
            {
                .pa = 0x80280000, //SCI + TIMER -> habilita escrta
                .va = 0x80280000,
                .size = 0x3000
            },
            {
                //Timer
                .pa = 0x90000000, 
                .va = 0x90000000,
                .size = 0x3000, 
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {125} // <--- CH4 do MTU3 93+32=125, 463+32=495    
            },
            {
                .pa = 0x81280000,
                .va = 0x81280000,
                .size = 0x2000
            }//,
            // {
            //     .pa = 0x81030000,
            //     .va = 0x81030000,
            //     .size = 0x10000
            // },
            // {
            //     .pa = 0x800A0000,
            //     .va = 0x800A0000,
            //     .size = 0x10000
            // }
        },

        // .ipc_num = 1,
        // .ipcs = (struct ipc[]) {
        //     {
        //         .base = 0x10080000,
        //         .size = 0x10000,
        //         .shmem_id = 0,
        //         //.interrupt_num = 1,
        //         //.interrupts = (irqid_t[]) {42}
        //     }
        // },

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
    // .shmemlist_size = 1,
    // .shmemlist = (struct shmem[]) {
    //     [0] = { .base = 0x10080000, .size = 0x10000,},
    // },
    .vmlist_size = 1,
    .vmlist = (struct vm_config*[]) {
        &baresec
    }
};