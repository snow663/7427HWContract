#include "pcm.h"
#include "hardware.h"

static uint8_t *memory;
static uint32_t *writes;
static unsigned count;

void bind_input_reaction_fixture(uint8_t *image, uint32_t *events)
{
    memory = image;
    writes = events;
    count = 0;
}

unsigned input_reaction_write_count(void)
{
    return count;
}

PcmStatus pcm_read8(Pcm *pcm, uint16_t address, uint8_t *value)
{
    (void)pcm;
    *value = memory[address];
    return PCM_OK;
}

PcmStatus pcm_read16(Pcm *pcm, uint16_t address, uint16_t *value)
{
    (void)pcm;
    *value = (uint16_t)((memory[address] << 8) | memory[(uint16_t)(address + 1)]);
    return PCM_OK;
}

PcmStatus pcm_write8(Pcm *pcm, uint16_t address, uint8_t value)
{
    (void)pcm;
    if (count >= 128)
        return PCM_BAD_CONFIGURATION;
    memory[address] = value;
    writes[count++] = ((uint32_t)address << 8) | value;
    return PCM_OK;
}

PcmStatus pcm_update8(Pcm *pcm, uint16_t address, uint8_t clear, uint8_t set)
{
    return pcm_write8(pcm, address, (uint8_t)((memory[address] & ~clear) | set));
}
