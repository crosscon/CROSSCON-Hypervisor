#include <config.h>

struct vm_config ipc1 = {
    .image = VM_IMAGE_LOADED(0x50000, 0x50000, 0xD00),
    .entry = 0x00050000,
    .type = 0,

    .platform = {
        .cpu_num = 1,
        .region_num = 4,
        .regions =  (struct vm_mem_region[]) {
            {
                .base = 0x20030000, //SRAM1
                .size = 0x00010000,
                .place_phys = true,
                .phys = 0x20030000
            },
            {
                .base = 0x50000,
                .size = 0x25000,
                .place_phys = true,
                .phys = 0x50000
            },
            {
                .base = 0x40013000,
                .size = 0x00040000,
                .place_phys = true,
                .phys = 0x40013000
            },
            {
                /**< 192MHz Free Running OScillator (FRO) Control register, offset: 0x10 */
                .base = 0x9FC00u,
                .size = 0x400
            }
        },
        .dev_num = 2,
        .devs =  (struct vm_dev_region[]) {
            {
                /* Flexcomm Interface 3 (USART3) */
                .pa = 0x40089000,
                .va = 0x40089000,
                .size = 0x1000,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {17+16}
            },
            {
                /* SYSCON + IOCON + free-running CTIMER0.  Keep these in one
                 * region: the LPC55S69 SAU does not have room for another
                 * independent guest device region in this configuration. */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x9000,
            }
        },
        .ipc_num = 1,
        .ipcs = (struct ipc[]) { //this region is needed for hypercall to be done
            {
                .base = 0x20000000, //for hotp test I put value 0x20030000 otherwise 0x20000000
                .size = 0x10000, //for hotp test I put value 0x20000 otherwise 0x10000
                .shmem_id = 0,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {79}
            }
        },
    },
};

struct vm_config mtower = {
    .image = VM_IMAGE_LOADED(0x10000, 0x10000, 0xD00),
    .entry = 0x00010000,

    .type = 1,//check if type matterss
    .children_num = 1,
    .children = (struct vm_config*[]) { &ipc1 },

    .platform = {
        .cpu_num = 1,
        .region_num = 2,
        .regions =  (struct vm_mem_region[]) {
                {
                    .base = 0x20010000, //SRAM1
                    .size = 0x10000
                },
                { //FLASH: without it code can't run
                    .base = 0x10000,
                    .size = 0x35000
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
        .ipc_num = 1,
        .ipcs = (struct ipc[]) { //this region is needed for hypercall to be done
            {
                .base = 0x20000000,
                .size = 0x10000,
                .shmem_id = 0,
                .interrupt_num = 1,
                .interrupts = (irqid_t[]) {78}
            },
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
                /* SYSCON + IOCON + free-running CTIMER0. */
                .pa = 0x40000000,
                .va = 0x40000000,
                .size = 0x9000,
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
        &mtower
    }
};
