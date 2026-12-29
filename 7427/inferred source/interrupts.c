#include "controller.h"

enum {
    CPU_TIMER = 0x300e,
    COMPARE_1 = 0x3016,
    COMPARE_3 = 0x301a,
    TIMER_FLAGS = 0x3023,
    ADC_CONTROL = 0x3030,
    ADC_RESULT = 0x3031,
    FACTORY_STATUS = 0x0044,
    SCHEDULER_STATUS = 0x004f,
    SCHEDULER_BUSY = 0x04,
    ISR_STATUS = 0x003a,
    REF_ACKNOWLEDGE = 0x01,
};

/* $7B6D-$7BA6. The IAC, sensor publication and current-control leaves are resident calls. */
static void service_fast_outputs(const struct bmhm_machine *machine)
{
    machine->call_resident(0x91a3);
    machine->mask_interrupts(true);
    machine->write_byte(ADC_CONTROL, 7);
    while (!(machine->read_byte(ADC_CONTROL) & 0x80)) {
        /* Wait for the hardware ADC completion flag. */
    }
    uint16_t sum = 0;
    for (uint16_t address = ADC_RESULT; address <= ADC_RESULT + 3; ++address)
        sum += machine->read_byte(address);
    machine->write_byte(0x014e, (uint8_t)((sum + 2u) / 4u));
    machine->call_resident(0xf245);
    machine->mask_interrupts(false);
    machine->call_resident(0x7c13);
    machine->write_word(0x3068, (uint16_t)(0x0600u | machine->read_byte(0x014c)));
}

/* $793D-$7988. Return the factory-cycle, dispatcher, or RTI address. */
uint16_t bmhm_admit_toc3(const struct bmhm_machine *machine)
{
    uint16_t compare = machine->read_word(COMPARE_3);
    machine->write_word(COMPARE_3, (uint16_t)(compare + 0x0333u));
    machine->write_byte(TIMER_FLAGS, 0x20);
    machine->write_byte(0x0000, machine->read_byte(0x0000) | 0x01);

    if (machine->read_byte(FACTORY_STATUS) & 0x01) {
        machine->write_byte(0x0002, (uint8_t)(machine->read_byte(0x0002) + 1u));
        return 0xfa5b;
    }

    machine->mask_interrupts(false);
    uint16_t first_frame_byte = (uint16_t)(machine->stack_pointer() + 1u);
    bool busy = (machine->read_byte(SCHEDULER_STATUS) & SCHEDULER_BUSY) != 0;
    uint16_t upper = busy ? 0x03ee : 0x03f7;
    if (first_frame_byte < 0x03b0 || first_frame_byte > upper) {
        machine->write_byte(ISR_STATUS, machine->read_byte(ISR_STATUS) | 0x08);
        machine->write_byte(SCHEDULER_STATUS,
                            machine->read_byte(SCHEDULER_STATUS) & ~SCHEDULER_BUSY);
        machine->set_stack_pointer(0x03f6);
    }

    service_fast_outputs(machine);
    if (!(machine->read_byte(SCHEDULER_STATUS) & SCHEDULER_BUSY))
        return 0x7989;
    machine->write_byte(0x0003, machine->read_byte(0x0002));
    machine->write_byte(ISR_STATUS, machine->read_byte(ISR_STATUS) | 0x20);
    return 0x7988;
}

/* $F4C1 on the crank admission table. Interpolate and round the unsigned delta. */
static uint8_t crank_reference_threshold(const struct bmhm_machine *machine, uint8_t input)
{
    uint16_t address = 0x4dcd + (input >> 4);
    uint16_t pair = machine->read_word(address);
    uint8_t left = (uint8_t)(pair >> 8);
    uint8_t right = (uint8_t)pair;
    uint16_t fraction = (input & 15u) * 16u;
    bool rising = right > left;
    uint16_t delta = rising ? right - left : left - right;
    uint8_t step = (uint8_t)((delta * fraction + 128u) / 256u);
    uint8_t anchor = machine->read_byte(address);  /* The ROM reloads the left point. */
    return rising ? (uint8_t)(anchor + step) : (uint8_t)(anchor - step);
}

/* $74EA-$755D. Usual first REF and manufacturing REF reach native RTI. */
uint16_t bmhm_first_reference(const struct bmhm_machine *machine)
{
    if (machine->read_byte(FACTORY_STATUS) & 0x01) {
        machine->write_byte(0x0000, machine->read_byte(0x0000) | 0x02);
        machine->write_byte(TIMER_FLAGS, REF_ACKNOWLEDGE);
        return 0xfc19;
    }

    uint16_t counter = machine->read_word(CPU_TIMER);
    uint8_t offset = (machine->read_byte(0x0062) >> 1) & 0xfe;
    uint16_t delay = machine->read_word(0x465d + offset);
    machine->write_word(COMPARE_1, (uint16_t)(counter + delay));
    machine->write_byte(0x3062, machine->read_byte(0x3062) & 0xbf);
    machine->write_byte(0x3062, machine->read_byte(0x3062) | 0x40);
    if (!(machine->read_byte(FACTORY_STATUS) & 0x10))
        machine->write_byte(0x0050, machine->read_byte(0x0050) | 0x20);
    machine->write_byte(0x306f, 0xff);

    if (machine->read_byte(0x0050) & 0x01) {
        machine->write_byte(ADC_CONTROL, 5);
        /* Native arithmetic at $7524-$7527 supplies the conversion delay. */
        machine->write_byte(0x082e, machine->read_byte(ADC_RESULT));
    }
    if (machine->read_byte(SCHEDULER_STATUS) & 0x10)
        return 0x7650;

    machine->write_word(0x006a, machine->read_word(0x0068));
    if (!(machine->read_byte(FACTORY_STATUS) & 0x10)) {
        uint8_t count = (uint8_t)(machine->read_byte(0x02cd) + 1u);
        if (count != 0)
            machine->write_byte(0x02cd, count);
        uint8_t limit = crank_reference_threshold(machine, machine->read_byte(0x0006));
        if (limit < machine->read_byte(0x02cd))
            return 0x755f;
    }

    machine->write_byte(TIMER_FLAGS, REF_ACKNOWLEDGE);
    return 0x77c6;
}
