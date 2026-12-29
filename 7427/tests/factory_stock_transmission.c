/* Joined host fixture using the existing serial and service state bindings. */
#define PCM_SERIAL_TEST_MAIN inherited_serial_main
#include "../pseudo-source/tests/serial_test.c"
#undef PCM_SERIAL_TEST_MAIN
#include "../pseudo-source/tests/service_fixture_map.h"
#include "control.h"

static void joined_transfer(Pcm *pcm, Fixture *fixture, bool load)
{
    serial_transfer(pcm, fixture, load);
    transfer(pcm, fixture->memory, service_state_map, SIZE(service_state_map), load);
}

static PcmStatus joined_read8(void *ctx, uint16_t address, uint8_t *value)
{
    Fixture *f = ctx;
    joined_transfer(f->pcm, f, false);
    *value = f->memory[address];
    return record(f, 'R', 8, address, *value);
}

static PcmStatus joined_read16(void *ctx, uint16_t address, uint16_t *value)
{
    Fixture *f = ctx;
    joined_transfer(f->pcm, f, false);
    *value = word(f->memory, address);
    return record(f, 'R', 16, address, *value);
}

static PcmStatus joined_write8(void *ctx, uint16_t address, uint8_t value)
{
    Fixture *f = ctx;
    joined_transfer(f->pcm, f, false);
    PcmStatus result = record(f, 'W', 8, address, value);
    if (result == PCM_OK) {
        f->memory[address] = value;
        joined_transfer(f->pcm, f, true);
    }
    return result;
}

static PcmStatus joined_write16(void *ctx, uint16_t address, uint16_t value)
{
    Fixture *f = ctx;
    joined_transfer(f->pcm, f, false);
    PcmStatus result = record(f, 'W', 16, address, value);
    if (result == PCM_OK) {
        f->memory[address] = (uint8_t)(value >> 8);
        f->memory[(uint16_t)(address + 1u)] = (uint8_t)value;
        joined_transfer(f->pcm, f, true);
    }
    return result;
}

static unsigned lock_reads;

static PcmStatus read_changing_lock(void *ctx, uint16_t address, uint8_t *value)
{
    Fixture *f = ctx;
    if (address == 0x0089 && lock_reads < 3) {
        ++lock_reads;
        f->pcm->transmission.range_context = lock_reads == 2 ? 0x20 : 0;
    }
    return joined_read8(ctx, address, value);
}

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    FILE *image = fopen(argv[1], "rb");
    if (image == NULL) return 2;
    serial_rom_loaded = fread(serial_rom, 1, sizeof(serial_rom), image) == sizeof(serial_rom);
    fclose(image);
    if (!serial_rom_loaded) return 2;

    static Fixture f;
    Pcm pcm;
    PcmCalibration root;
    PcmFuelCalibration fuel;
    PcmIacCalibration iac;
    PcmAirCalibration air;
    PcmIoCalibration io;
    PcmMixtureCalibration mix;
    PcmFeedbackCalibration fb;
    PcmDeliveryCalibration dl;
    unsigned entry, count;
    while (scanf("%x %u", &entry, &count) == 2) {
        serial_init(&f, &pcm, &root, &fuel, &iac, &air, &io, &mix, &fb, &dl);
        f.platform.read8 = joined_read8;
        f.platform.read16 = joined_read16;
        f.platform.write8 = joined_write8;
        f.platform.write16 = joined_write16;
        for (unsigned i = 0; i < count; ++i) {
            unsigned address, value;
            if (scanf("%u %u", &address, &value) != 2 || address >= 65536 || value >= 256)
                return 2;
            f.memory[address] = (uint8_t)value;
        }
        joined_transfer(&pcm, &f, true);
        PcmStatus result;
        if (entry == 0xadaa) {
            lock_reads = 0;
            f.platform.read8 = read_changing_lock;
            result = pcm_tcc_non_electronic(&pcm);
        } else if (entry == 0xae85) {
            f.platform.enable_resident_transmission_input = true;
            result = pcm_transmission_input(&pcm);
        } else if (entry == 0xb56b) {
            f.platform.enable_resident_pressure_tcc = true;
            result = pcm_pressure_tcc(&pcm);
        } else return 2;

        joined_transfer(&pcm, &f, false);
        printf("%u ", (unsigned)result);
        for (unsigned a = 0; a < 0x900; ++a)
            printf("%02x", (unsigned)f.memory[a]);
        for (unsigned i = 0; i < f.used; ++i) {
            const Event *e = &f.events[i];
            if (e->kind == 'W' || e->kind == 'R')
                printf(" %c%u:%04x:%04x", e->kind, e->width, e->address, (unsigned)e->value);
        }
        puts("");
    }
    return 0;
}
