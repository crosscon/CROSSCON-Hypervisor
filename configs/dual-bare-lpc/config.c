#include <config.h>

struct vm_config bare0 = {
    .image = VM_IMAGE_LOADED(0x20000, 0x20000, 0x10000),
    .entry = 0x20000,
    .type = 0,

    .platform = {
        .cpu_num = 1,
        .region_num = 2,
        .regions =  (struct vm_mem_region[]) {
            {
                .base = 0x20010000, //SRAM1
                .size = 0x8000,
                .place_phys = true,
                .phys = 0x20010000
            },
            {
                .base = 0x20000,
                .size = 0x10000,
                .place_phys = true,
                .phys = 0x20000
            }//,
            // {
            //     .base = 0x40013000,
            //     .size = 0x00040000,
            //     .place_phys = true,
            //     .phys = 0x40013000
            // },
            // {
            //     /**< 192MHz Free Running OScillator (FRO) Control register, offset: 0x10 */
            //     .base = 0x9FC00u,
            //     .size = 0x400
            // }
        },
        .dev_num = 2,
        .devs =  (struct vm_dev_region[]) {
            {
                /* Flexcomm Interface 2 (USART2) */
                .pa = 0x40088000,
                .va = 0x40088000,
                .size = 0x1000,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {16+16}
            },
            {
                /* SYSCON + IOCON */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x2000,
            }
        },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x20040000,
                .size = 0x20000,
                .shmem_id = 0,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {79}
            }
        },
    },
};

struct vm_config bare1 = {
    .image = VM_IMAGE_LOADED(0x40000, 0x40000, 0x10000),
    .entry = 0x40000,

    .type = 0,
    .children_num = 0,

    .platform = {
        .cpu_num = 1,
        .region_num = 2,
        .regions =  (struct vm_mem_region[]) {
                {
                    .base = 0x20030000, //SRAM1
                    .size = 0x8000
                },
                {
                    .base = 0x40000,
                    .size = 0x10000
                }
                // {
                //     .base = 0x40013000,
                //     .size = 0x00040000
                // },
                // {
                //     /**< 192MHz Free Running OScillator (FRO) Control register, offset: 0x10 */
                //     .base = 0x9FC00u,
                //     .size = 0x400
                // }
            },
        .dev_num = 2,
        .devs =  (struct vm_dev_region[]) {
            {
                /* Flexcomm Interface 2 (USART2) */
                .pa = 0x40089000,
                .va = 0x40089000,
                .size = 0x1000,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {17+16}
            },
            {
                /* SYSCON + IOCON */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x2000,
            }
        },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) {
            {
                .base = 0x20040000,
                .size = 0x20000,
                .shmem_id = 0,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {78}
            },
        },
    }
};




struct config config = {

    CONFIG_HEADER
    .shmemlist_size = 1,
    .shmemlist = (struct shmem[]) {
        [0] = { .base = 0x20040000, .size = 0x20000,}
    },
    .vmlist_size = 2,
    .vmlist = (struct vm_config*[]) {
        &bare0,
        &bare1
    }
};