#include "controller.h"

enum {
    PHASE = 0x0002,
    PENDING_STATUS = 0x003a,
    PENDING_PASS = 0x20,
    DISPATCH_STATUS = 0x004f,
    DISPATCH_BUSY = 0x04,
    PROFILING_STATUS = 0x0086,
    PROFILING_ENABLED = 0x40,
    SLOT_PEAK_TIMES = 0x02d3,
    TIMER_COUNT = 0x300e,
    TIMER_COMPARE_3 = 0x301a,
    SLOT_ROUTINES = 0x7a85,
    TICK_INTERVAL = 0x0333,
};

static uint16_t live_slot_offset(const struct bmhm_machine *machine)
{
    return 2u * (machine->read_byte(PHASE) & 0x0f);
}

/* $7A44-$7A84. Entry follows the fast groups in the admitted TOC3 pass. */
enum bmhm_dispatch_exit bmhm_dispatch_slot(const struct bmhm_machine *machine)
{
    uint16_t target = machine->read_word(SLOT_ROUTINES + live_slot_offset(machine));
    machine->call_resident(target);  /* Factory slot RTS resumes at $7A51. */

    machine->mask_interrupts(true);
    machine->write_byte(DISPATCH_STATUS, machine->read_byte(DISPATCH_STATUS) & ~DISPATCH_BUSY);

    if (machine->read_byte(PROFILING_STATUS) & PROFILING_ENABLED) {
        /* The slot may have changed the phase. Profile the phase read after RTS. */
        uint16_t peak_address = SLOT_PEAK_TIMES + live_slot_offset(machine);
        uint16_t counter = machine->read_word(TIMER_COUNT);
        uint16_t compare = machine->read_word(TIMER_COMPARE_3);
        uint16_t elapsed = (uint16_t)(counter - compare + TICK_INTERVAL);
        if (machine->read_byte(PENDING_STATUS) & PENDING_PASS)
            elapsed = (uint16_t)(elapsed + TICK_INTERVAL);
        if (elapsed > machine->read_word(peak_address))
            machine->write_word(peak_address, elapsed);
    }

    if (!(machine->read_byte(PENDING_STATUS) & PENDING_PASS))
        return BMHM_RETURN_FROM_INTERRUPT;  /* $7A84 restores the interrupted frame. */

    machine->write_byte(PENDING_STATUS, machine->read_byte(PENDING_STATUS) & ~PENDING_PASS);
    machine->mask_interrupts(false);
    return BMHM_DISPATCH_PENDING_PASS;  /* $7A81 jumps to $7989 with the frame still live. */
}
