#ifndef BMHM_INFERRED_CONTROLLER_H
#define BMHM_INFERRED_CONTROLLER_H

#include <stdbool.h>
#include <stdint.h>

/* Host replay interface. Word transactions follow HC11 big-endian order. */
struct bmhm_machine {
    uint8_t (*read_byte)(uint16_t address);
    uint16_t (*read_word)(uint16_t address);
    void (*write_byte)(uint16_t address, uint8_t value);
    void (*write_word)(uint16_t address, uint16_t value);
    void (*set_stack_pointer)(uint16_t address);
    void (*mask_interrupts)(bool masked);
    void (*call_resident)(uint16_t address);
    uint16_t (*stack_pointer)(void);
};

/* A nonzero result names the native transfer at the current model boundary. */
uint16_t bmhm_recover_retained(const struct bmhm_machine *machine);
uint16_t bmhm_boot_to_wait(const struct bmhm_machine *machine);
void bmhm_prepare_foreground_wait(const struct bmhm_machine *machine);
uint16_t bmhm_admit_toc3(const struct bmhm_machine *machine);
uint16_t bmhm_first_reference(const struct bmhm_machine *machine);

enum bmhm_dispatch_exit {
    BMHM_RETURN_FROM_INTERRUPT,
    BMHM_DISPATCH_PENDING_PASS,
};

void bmhm_external_reset(const struct bmhm_machine *machine);
void bmhm_arm_first_tick(const struct bmhm_machine *machine);
enum bmhm_dispatch_exit bmhm_dispatch_slot(const struct bmhm_machine *machine);

#endif
