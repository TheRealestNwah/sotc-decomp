#include "sdk_iop.h"

#include <string.h>

static uint8_t iop_ram[SDK_IOP_RAM_SIZE];

uint8_t *sdk_iop_ram(void)
{
    return iop_ram;
}

uint8_t *sdk_iop_ptr(uint32_t addr, uint32_t size)
{
    uint32_t phys = addr & 0x1FFFFFFFu;

    if (phys >= SDK_IOP_RAM_SIZE || size > SDK_IOP_RAM_SIZE - phys)
        return NULL;
    return iop_ram + phys;
}

void sdk_iop_clear(void)
{
    memset(iop_ram, 0, sizeof(iop_ram));
}
