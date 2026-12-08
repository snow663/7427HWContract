/* Called with I clear from the foreground. Protect the age/validity update
   from an intervening REF IRQ. */
age_reference:
        sei
        ldaa ref_age
        cmpa #REF_TIMEOUT_TICKS
        beq age_done
        inca
        staa ref_age
        cmpa #REF_TIMEOUT_TICKS
        bne age_done
        bsr invalidate_reference
age_done:
        cli
        rts

invalidate_reference:
        clr ref_valid
        clr engine_rpm
        clr engine_rpm+1
        jmp reset_sync_plan

/* OPTION.IRQE already selects the CPU's falling-edge IRQ latch. The CPU
   acknowledges that latch on entry and saves the complete register frame. */
reference_irq:
        ldd ref_events
        addd #1
        std ref_events
        ldd ASIC_REF_PERIOD
        std ref_period
        ldaa ref_age
        clr ref_age
        cmpa #REF_TIMEOUT_TICKS
        beq invalid_period      /* First edge establishes the interval start. */

        ldx ref_period
        cpx #RPM_SCALE_HIGH+1   /* FDIV requires numerator < divisor. */
        blo invalid_period
        cpx #0xffff
        beq invalid_period
        ldd #RPM_SCALE_HIGH
        fdiv
        stx engine_rpm
        ldaa #1
        staa ref_valid
        jsr plan_sync_event
        rti

invalid_period:
        bsr invalidate_reference
        rti

.pushsection .bss,"aw",@nobits
.global ref_events, ref_period, engine_rpm, ref_age, ref_valid
ref_events: .space 2
ref_period: .space 2
engine_rpm: .space 2
ref_age:    .space 1
ref_valid:  .space 1
.popsection
