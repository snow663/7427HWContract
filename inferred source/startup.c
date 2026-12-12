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
