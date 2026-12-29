/* Logical RAM provider for the frozen resident pressure/TCC C routines. */
#include "resident_transmission.h"

#include <stdio.h>
#include <string.h>

static uint8_t image[65536], memory[65536];
static unsigned writes, fail_at;

static PcmStatus read_byte(void *context, uint16_t address, uint8_t *value)
{
    (void)context;
    *value = memory[address];
    return PCM_OK;
}

static PcmStatus read_word(void *context, uint16_t address, uint16_t *value)
{
    (void)context;
    *value = (uint16_t)((uint16_t)memory[address] << 8) | memory[(uint16_t)(address + 1)];
    return PCM_OK;
}

static PcmStatus write_byte(void *context, uint16_t address, uint8_t value)
{
    (void)context;
    printf(" b%04x%02x", (unsigned)address, (unsigned)value);
    if (++writes == fail_at) return PCM_NO_HARDWARE;
    memory[address] = value;
    return PCM_OK;
}

static PcmStatus write_word(void *context, uint16_t address, uint16_t value)
{
    (void)context;
    printf(" w%04x%04x", (unsigned)address, (unsigned)value);
    if (++writes == fail_at) return PCM_NO_HARDWARE;
    memory[address] = (uint8_t)(value >> 8);
    memory[(uint16_t)(address + 1)] = (uint8_t)value;
    return PCM_OK;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    FILE *file = fopen(argv[1], "rb");
    if (!file) return 2;
    size_t size = fread(image, 1, sizeof(image), file);
    fclose(file);
    if (size != sizeof(image)) return 2;

    PcmPlatform platform = {
        .read8 = read_byte, .read16 = read_word, .write8 = write_byte, .write16 = write_word,
    };
    unsigned entry, passes, mutation, edits;
    while (scanf("%x%u%u%u%u", &entry, &passes, &fail_at, &mutation, &edits) == 5) {
        if (mutation) return 2;
        memcpy(memory, image, sizeof(memory));
        for (unsigned i = 0; i < edits; ++i) {
            unsigned address, value;
            if (scanf("%u%u", &address, &value) != 2 || address >= sizeof(memory) || value > 255)
                return 2;
            memory[address] = (uint8_t)value;
        }
        Pcm pcm = {.platform = &platform};
        writes = 0;
        for (unsigned i = 0; i < passes; ++i) {
            uint16_t shape;
            PcmStatus result;
            switch (entry) {
            case 0xb56b: result = pcm_resident_pressure_group(&pcm); break;
            case 0xb587: result = pcm_resident_pressure_main(&pcm); break;
            case 0xbcc6: result = pcm_resident_pressure_shape(&pcm, &shape); break;
            case 0xc00b: result = pcm_resident_tcc_command(&pcm); break;
            default: return 2;
            }
            if (result != PCM_OK && result != PCM_NO_HARDWARE) return 1;
            printf(" %s ", result == PCM_OK ? "ok" : "failed");
            for (unsigned address = 0; address < 0x350; ++address)
                printf("%02x", (unsigned)memory[address]);
            if (result != PCM_OK) break;
        }
        putchar('\n');
    }
    return ferror(stdin) != 0;
}
