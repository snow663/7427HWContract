#include "controller.h"
#include <stddef.h>

enum {
    RESET_CAUSE = 0x0000,
    STACK_TOP = 0x03ff,
    INIT_BEFORE_RELOCATION = 0x103d,
    CPU_REGISTER_BASE = 0x3000,
    TIMER_COUNT = 0x300e,
    TIMER_COMPARE_3 = 0x301a,
    TIMER_INTERRUPT_MASK = 0x3022,
    TIMER_INTERRUPT_FLAGS = 0x3023,
    SCI_CONTROL = 0x302d,
    SCI_STATUS_AND_DATA = 0x302e,
    BOARD_CONTROL = 0x3ffc,
    BOARD_CONTROL_CALIBRATION = 0x400b,
    BOARD_WRITE_DELAY = 0xf3ed,
};

/* $CC7C-$CCC0. The reset caller bases the register offsets at $3000. */
static void initialize_registers(const struct bmhm_machine *machine)
{
    static const struct {
        uint8_t offset;
        uint8_t value;
    } settings[] = {
        {0x0c, 0x00}, {0x0d, 0x00}, {0x2c, 0x00}, {0x0b, 0x00},
        {0x28, 0x00}, {0x3e, 0x00}, {0x5c, 0x00}, {0x03, 0x00},
        {0x21, 0x26}, {0x26, 0x40}, {0x01, 0x38}, {0x09, 0x38},
        {0x2b, 0x04}, {0x3c, 0x15}, {0x5d, 0xac}, {0x5f, 0xcb},
        {0x5e, 0x00}, {0x61, 0x90}, {0x63, 0xff}, {0x65, 0x00},
    };
    for (size_t i = 0; i < sizeof settings / sizeof settings[0]; ++i)
        machine->write_byte(CPU_REGISTER_BASE + settings[i].offset, settings[i].value);
}

/* External reset vector $FFFE -> $FC29 -> $7100. Stop at the RAM-init join $7164. */
void bmhm_external_reset(const struct bmhm_machine *machine)
{
    machine->write_byte(RESET_CAUSE, machine->read_byte(RESET_CAUSE) | 0x80);
    machine->set_stack_pointer(STACK_TOP);
    machine->write_byte(INIT_BEFORE_RELOCATION, 0x03);
    machine->write_byte(0x3039, 0xb8);
    machine->write_byte(0x3024, 0x03);
    machine->write_byte(0x3038, machine->read_byte(0x3038) & 0xdf);
    machine->write_byte(0x3035, 0x1b);
    initialize_registers(machine);
    machine->write_byte(0x3000, 0);
    machine->write_byte(0x3008, 0);
    machine->write_word(0x306e, 0x7fff);

    /* $712B-$7154. Use the sampled latch word after the second delay. */
    uint16_t initial_board_control =
        (machine->read_byte(BOARD_CONTROL_CALIBRATION) & 1) ? 0xb91a : 0xb93a;
    machine->write_word(BOARD_CONTROL, initial_board_control);
    machine->call_resident(BOARD_WRITE_DELAY);
    uint16_t sampled_board_control = machine->read_word(BOARD_CONTROL);
    machine->call_resident(BOARD_WRITE_DELAY);
    machine->write_word(BOARD_CONTROL, (sampled_board_control & 0xfffb) | 0x0008);

    (void)machine->read_word(SCI_STATUS_AND_DATA);
    machine->write_byte(SCI_CONTROL, 0x26);

    /* $715B-$7162 clear each word through $3FF8 inclusive. */
    for (uint16_t address = 0x3fc0; address < 0x3ffa; address += 2)
        machine->write_word(address, 0);
}

/* $7459-$746B. Both normal startup and manufacturing admission join here. */
void bmhm_arm_first_tick(const struct bmhm_machine *machine)
{
    machine->write_byte(TIMER_INTERRUPT_FLAGS, 0xff);
    uint16_t counter = machine->read_word(TIMER_COUNT);
    machine->write_word(TIMER_COMPARE_3, (uint16_t)(counter + 8u));
    machine->write_byte(TIMER_INTERRUPT_MASK, 0xa0);
}

/* $F2FD clears the remainder with byte CLR, then uses four word writes per block. */
static void clear_byte(const struct bmhm_machine *machine, uint16_t address)
{
    (void)machine->read_byte(address);
    machine->write_byte(address, 0);
}

static void clear_ram(const struct bmhm_machine *machine, uint16_t address, uint16_t size)
{
    uint16_t end = address + size;
    for (; (end - address) % 8 != 0; ++address)
        clear_byte(machine, address);
    for (; address < end; address += 2)
        machine->write_word(address, 0);
}

static void service_watchdog(const struct bmhm_machine *machine)
{
    machine->write_byte(0x303a, 0x55);
    machine->write_byte(0x303a, 0xaa);
}

/* $F2AA with startup's $4008 seed. Service COP at each $0800 boundary, including wrap. */
static uint16_t calibration_checksum(const struct bmhm_machine *machine)
{
    uint16_t sum = 0;
    for (uint32_t address = 0x4008; address < 0x10000; ++address) {
        sum = (uint16_t)(sum + machine->read_byte((uint16_t)address));
        if ((address & 0x07ff) == 0x07ff)
            service_watchdog(machine);
    }
    return sum;
}

static uint8_t retained_checksum(const struct bmhm_machine *machine)
{
    uint8_t checksum = 0;
    for (uint16_t address = 0x0014; address >= 0x000b; --address)
        checksum = (uint8_t)(checksum - machine->read_byte(address));
    return checksum;
}

static void recover_adaptive_cells(const struct bmhm_machine *machine)
{
    uint8_t sum = 0;
    bool any_nonzero_sum = false;
    for (uint16_t address = 0x032b; address >= 0x02f8; --address) {
        sum = (uint8_t)(sum + machine->read_byte(address));
        any_nonzero_sum |= sum != 0;
    }
    if (!any_nonzero_sum || sum != 0) {
        for (uint16_t address = 0x02f8; address <= 0x032b; ++address)
            machine->write_byte(address, 0x80);
        machine->write_byte(0x003a, machine->read_byte(0x003a) | 0x40);
    }
}

static void recover_retained_counters(const struct bmhm_machine *machine)
{
    static const uint16_t limits[] = {
        0x5b1e, 0x5b21, 0x5b42, 0x5b52, 0x5b58, 0x5b5e, 0x5b62,
        0x5b75, 0x5b76, 0x5b7a, 0x5b8c, 0x5b90, 0x5ba3, 0x5ba5,
        0x5ba7, 0x5ba9, 0x5bab, 0x5bc0, 0x5bca,
    };
    for (size_t i = 0; i < sizeof limits / sizeof limits[0]; ++i) {
        uint16_t address = (uint16_t)(0x001f + i);
        uint8_t count = machine->read_byte(address);
        if (count != 0 && count < machine->read_byte(limits[i]))
            machine->write_byte(address, (uint8_t)(count - 1u));
    }

    if (machine->read_byte(0x001e) & 0x04) {
        uint8_t count = machine->read_byte(0x0031);
        if (count < machine->read_byte(0x5bca)) {
            machine->write_byte(0x0031, (uint8_t)(count + 2u));
            machine->write_byte(0x001e, machine->read_byte(0x001e) & 0xfb);
        }
    }
    machine->write_byte(0x0019, machine->read_byte(0x0019) & 0xfb);
    machine->write_byte(0x0019, machine->read_byte(0x0019) & 0xfd);
    if (machine->read_byte(0x400f) & 0x80)
        machine->write_byte(0x0017, machine->read_byte(0x0017) & 0xdf);

    for (uint16_t address = 0x0032; address <= 0x0034; ++address) {
        uint8_t count = machine->read_byte(address);
        if (count >= machine->read_byte(0x5bc7 + address - 0x0032))
            machine->write_byte(address, 0);
    }
}

/* $71C3-$7392. Return $7208 for the captured-sample hold; zero reaches $7393. */
uint16_t bmhm_recover_retained(const struct bmhm_machine *machine)
{
    machine->write_byte(0x0005, machine->read_byte(0x0005) & 0xef);
    bool config_valid = machine->read_byte(0x303f) == 0x0b;
    bool calibration_valid = false;
    if (config_valid) {
        uint16_t computed = calibration_checksum(machine);
        uint8_t id = machine->read_byte(0x4008);
        uint16_t expected = machine->read_word(0x4006);
        calibration_valid = id == 0xaa || (id == 0x31 && computed == expected);
        if (!calibration_valid)
            machine->write_byte(0x003a, machine->read_byte(0x003a) | 0x02);
    } else {
        machine->write_byte(0x003a, machine->read_byte(0x003a) | 0x04);
    }
    if (!calibration_valid) {
        machine->write_byte(0x0005, machine->read_byte(0x0005) | 0x10);
        uint16_t board_control = machine->read_word(BOARD_CONTROL);
        machine->call_resident(BOARD_WRITE_DELAY);
        machine->write_word(BOARD_CONTROL, board_control & 0xfff7);
        machine->write_byte(0x001a, machine->read_byte(0x001a) | 0x20);
        machine->write_byte(0x000f, machine->read_byte(0x000f) | 0x20);
        machine->write_byte(0x0015, retained_checksum(machine));
        if (machine->read_byte(0x082f) >= 0x64)
            return 0x7208;  /* The loop compares the already latched A. */
    }

    uint8_t computed = retained_checksum(machine);
    if (computed != machine->read_byte(0x0015)) {
        clear_ram(machine, 0x0000, 0x000b);
        clear_ram(machine, 0x000b, 0x002b);
        clear_ram(machine, 0x029d, 0x00b1);
        machine->write_word(0x02f6, (uint16_t)(machine->read_byte(0x5b24) * 256u + 0x80));
        for (uint16_t address = 0x02b3; address <= 0x02c7; ++address)
            machine->write_byte(address, 0x80);
        machine->write_byte(0x0046, machine->read_byte(0x0046) | 0x40);
    }

    machine->write_byte(0x0086, machine->read_byte(0x0086) | 0x08);
    recover_adaptive_cells(machine);
    machine->write_word(0x01f6, (uint16_t)(machine->read_byte(0x4132) * 256u));
    recover_retained_counters(machine);
    return 0;
}

static void seed_controllers(const struct bmhm_machine *machine)
{
    uint8_t map = machine->read_byte(0x082e);
    machine->write_byte(0x01c6, map);
    machine->write_byte(0x01c3, map);
    uint32_t scaled = ((uint8_t)(map - 0x1a) * 0x97u + 0x40u) * 2u;
    uint8_t seed = scaled > 0xffffu ? 0xff : (uint8_t)(scaled >> 8);
    machine->write_byte(0x01c0, seed);
    machine->write_byte(0x01c7, seed);
    machine->call_resident(0xc614);
    machine->write_byte(0x004e, machine->read_byte(0x004e) | 0x01);
    machine->write_byte(0x0043, machine->read_byte(0x0043) | 0x80);
    machine->write_byte(0x0004, machine->read_byte(0x0004) & 0xef);
    uint8_t old_coolant = machine->read_byte(0x0006);
    machine->call_resident(0xc96a);
    machine->call_resident(0xc9f7);
    machine->call_resident(0xca6b);
    uint8_t coolant = machine->read_byte(0x0006);
    machine->write_byte(0x0282, coolant);
    if (old_coolant >= machine->read_byte(0x495a) && coolant >= machine->read_byte(0x495b))
        machine->write_byte(0x0004, machine->read_byte(0x0004) | 0x10);
    machine->call_resident(0x925e);

    uint8_t value = machine->read_byte(0x48be);
    machine->write_byte(0x01d5, value);
    machine->write_byte(0x01d0, value);
    machine->write_byte(0x01d2, value);
    machine->call_resident(0xb1ac);
    machine->call_resident(0xb0e4);
    value = machine->read_byte(0x01d9);
    machine->write_byte(0x01dc, value);
    machine->write_byte(0x01da, value);
    machine->write_byte(0x01db, value);
    machine->write_byte(0x01de, value);
    machine->write_byte(0x01b5, machine->read_byte(0x48a5));
    machine->call_resident(0xd14e);
    machine->write_word(0x01a2, (uint16_t)(machine->read_byte(0x01a1) * 256u));

    machine->write_word(0x3fcc, 0xd000);
    machine->call_resident(BOARD_WRITE_DELAY);
    machine->write_word(0x3fea, 0xdfff);
    machine->call_resident(BOARD_WRITE_DELAY);
    machine->write_byte(0x00d9, 1);

    value = machine->read_byte(0x00a8);
    uint8_t floor = machine->read_byte(0x4071);
    machine->write_byte(0x0078, value < floor ? 0 : machine->read_byte(0x4072));
    machine->write_word(0x0205, machine->read_word(0x3fca));
    machine->write_word(0x0851, machine->read_word(0x3012));
    machine->write_byte(0x024a, machine->read_byte(0x48e7));
}

static void seed_scheduler(const struct bmhm_machine *machine)
{
    machine->write_byte(0x0002, 0x0e);
    machine->write_byte(0x0248, 0x80);
    machine->write_byte(0x0049, 0x14);
    uint8_t maximum = machine->read_byte(0x48fd);
    uint8_t minimum = machine->read_byte(0x48fe);
    for (uint16_t cell = 0x02b3; cell <= 0x02c7; ++cell) {
        if (machine->read_byte(cell) > maximum)
            machine->write_byte(cell, maximum);
        if (machine->read_byte(cell) < minimum)
            machine->write_byte(cell, minimum);
    }
    service_watchdog(machine);
    machine->write_byte(0x004c, 0x40);
    if (machine->read_byte(0x0004) & 0x08)
        machine->write_byte(0x02ce, machine->read_byte(0x4d96));
}

/* $746C-$74CF. Caller yields at the native WAI at $74D0. */
void bmhm_prepare_foreground_wait(const struct bmhm_machine *machine)
{
    if (machine->read_byte(0x0051) & 0x04) {
        uint16_t cursor = machine->read_word(0x029b);
        for (; cursor != 0x0900;) {
            if (cursor == 0x0400) {
                cursor = 0x0800;
                machine->write_word(0x029b, cursor);
            }
            machine->mask_interrupts(true);
            for (uint16_t offset = 0; offset < 16; offset += 2) {
                uint16_t address = cursor + offset;
                machine->write_word(address, machine->read_word(address));
            }
            cursor += 16;
            machine->write_word(0x029b, cursor);
            machine->mask_interrupts(false);
        }
        clear_byte(machine, 0x029b);
        machine->write_byte(0x0051, machine->read_byte(0x0051) & 0xfb);
    }
    machine->mask_interrupts(false);
    uint16_t first_used = 0x03b0;
    while (machine->read_byte(first_used) == 0 && first_used < STACK_TOP)
        ++first_used;
    /* The nonzero branch reloads the old mark before comparing. */
    if (machine->read_word(0x02d1) == 0 || first_used < machine->read_word(0x02d1))
        machine->write_word(0x02d1, first_used);
}

/* Continue after external reset's $7164 join through the first WAI. */
uint16_t bmhm_boot_to_wait(const struct bmhm_machine *machine)
{
    clear_ram(machine, 0x0036, 0x00ca);
    clear_ram(machine, 0x0100, 0x019d);
    clear_ram(machine, 0x0800, 0x0100);
    for (uint16_t address = 0x0360; address < STACK_TOP; ++address)
        clear_byte(machine, address);

    machine->call_resident(0xf20d);
    machine->call_resident(0xf245);
    machine->call_resident(0xc56f);
    uint8_t sample = machine->read_byte(0x082f);
    bool factory_mode = false;
    if (sample >= 0x28 && sample < 0x64) {
        machine->write_byte(0x0050, machine->read_byte(0x0050) | 0x08);
        factory_mode = machine->read_byte(0x00a6) >= 0xfc
            && machine->read_byte(0x082d) >= 0xfc && machine->read_byte(0x00a5) <= 5;
    }
    if (factory_mode) {
        machine->write_byte(0x0044, machine->read_byte(0x0044) | 1);
        clear_byte(machine, 0x0001);
        machine->write_word(BOARD_CONTROL, 0xb93a);
    } else {
        uint16_t hold = bmhm_recover_retained(machine);
        if (hold != 0)
            return hold;
        seed_controllers(machine);
        seed_scheduler(machine);
    }
    bmhm_arm_first_tick(machine);
    bmhm_prepare_foreground_wait(machine);
    return 0x74d0;
}
