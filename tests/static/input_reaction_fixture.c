#include "pcm.h"
#include "hardware.h"

static uint8_t *memory;
static uint32_t *writes;
static unsigned count;
static uint16_t sample_address;
static uint16_t next_sample;
static unsigned sample_width;

void bind_input_reaction_fixture(uint8_t *image, uint32_t *events)
{
    memory = image;
    writes = events;
    count = 0;
    sample_width = 0;
}

unsigned input_reaction_write_count(void)
{
    return count;
}

void set_input_reaction_sample(uint16_t address, unsigned width, uint16_t next_value)
{
    sample_address = address;
    sample_width = width;
    next_sample = next_value;
}

static void advance_sample(uint16_t address, unsigned width)
{
    if (address != sample_address || width != sample_width)
        return;
    sample_width = 0;
    if (width == 8) {
        memory[address] = (uint8_t)next_sample;
    } else {
        memory[address] = (uint8_t)(next_sample >> 8);
        memory[(uint16_t)(address + 1)] = (uint8_t)next_sample;
    }
}

static PcmStatus record(uint32_t event)
{
    if (count >= 128)
        return PCM_BAD_CONFIGURATION;
    writes[count++] = event;
    return PCM_OK;
}

PcmStatus pcm_read8(Pcm *pcm, uint16_t address, uint8_t *value)
{
    (void)pcm;
    *value = memory[address];
    advance_sample(address, 8);
    return PCM_OK;
}

PcmStatus pcm_read16(Pcm *pcm, uint16_t address, uint16_t *value)
{
    (void)pcm;
    *value = (uint16_t)((memory[address] << 8) | memory[(uint16_t)(address + 1)]);
    advance_sample(address, 16);
    return PCM_OK;
}

PcmStatus pcm_write8(Pcm *pcm, uint16_t address, uint8_t value)
{
    (void)pcm;
    memory[address] = value;
    return record(((uint32_t)address << 8) | value);
}

PcmStatus pcm_write16(Pcm *pcm, uint16_t address, uint16_t value)
{
    (void)pcm;
    memory[address] = (uint8_t)(value >> 8);
    memory[(uint16_t)(address + 1)] = (uint8_t)value;
    return record(0x80000000u | ((uint32_t)address << 16) | value);
}

PcmStatus pcm_mask_irq(Pcm *pcm, bool masked)
{
    (void)pcm;
    return record(0x40000000u | (uint32_t)masked);
}

PcmStatus pcm_delay_cycles(Pcm *pcm, uint16_t cycles)
{
    (void)pcm;
    return record(0x20000000u | cycles);
}

PcmStatus pcm_update8(Pcm *pcm, uint16_t address, uint8_t clear, uint8_t set)
{
    return pcm_write8(pcm, address, (uint8_t)((memory[address] & ~clear) | set));
}
