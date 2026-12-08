.include "registers.inc"

.section .text,"ax"
.global reset, unexpected_vector, cop_reset, clock_reset

reset:
        ldab #1
        bra reset_common
cop_reset:
        ldab #2
        bra reset_common
clock_reset:
        ldab #3
reset_common:
        /* No subroutine calls before the timed reset writes. */
        lds #__stack_top
        ldx #RESET_REGS
        ldaa #0x03
        staa INIT,x
        ldx #REGS
        ldaa #0xb8
        staa OPTION,x
        ldaa #0x03
        staa TMSK2,x
        bclr OPT2,x,#0x20
        ldaa #0x1b
        staa BPROT,x

        /* Stock F1 chip-select decode from BMHM CC7C. */
        clr CSSTRH,x
        ldaa #0xac
        staa CSCTL,x
        ldaa #0xcb
        staa CSGSIZ,x
        clr CSGADR,x

        ldy #__bss_start
clear_state:
        clr 0,y
        iny
        cpy #__bss_end
        bne clear_state
        stab reset_cause
        ldaa #REF_TIMEOUT_TICKS
        staa ref_age
        jsr service_cop

        /* OC3 sets a flag only. The external REF IRQ has its own vector. */
        clr TCTL1,x
        clr TMSK1,x
        ldd TCNT,x
        addd #TICK_COUNTS
        std TOC3,x
        ldaa #OC3_FLAG
        staa TFLG1,x
        cli

wait_tick:
        brclr TFLG1,x,#OC3_FLAG,wait_tick
        ldaa #OC3_FLAG
        staa TFLG1,x
        ldd TOC3,x
        addd #TICK_COUNTS
        std TOC3,x

        jsr age_reference
        bsr sample_primary
        ldd heartbeat
        addd #1
        std heartbeat
        bsr service_cop
        bra wait_tick

/* First tick also gives the ADC time to settle after OPTION powers it up. */
sample_primary:
        ldaa #ADC_PRIMARY
        staa ADCTL,x
        ldab #ADC_POLL_LIMIT
wait_adc:
        brset ADCTL,x,#ADC_COMPLETE,adc_ready
        decb
        bne wait_adc
        clr adc_valid
        rts
adc_ready:
        ldaa ADR1,x
        staa raw_tps
        ldaa ADR2,x
        staa raw_map
        ldaa ADR3,x
        staa raw_o2
        ldaa #1
        staa adc_valid
        rts

service_cop:
        ldaa #0x55
        staa COPRST,x
        ldaa #0xaa
        staa COPRST,x
        rts

unexpected_vector:
        sei
        clr adc_valid
        jsr invalidate_reference
        inc trap_seen
trap:
        bra trap

.section .bss,"aw",@nobits
.global reset_cause, trap_seen, heartbeat, adc_valid, raw_tps, raw_map, raw_o2
reset_cause: .space 1
trap_seen:   .space 1
heartbeat:   .space 2
adc_valid:   .space 1
raw_tps:     .space 1
raw_map:     .space 1
raw_o2:      .space 1

.section .text,"ax"
.include "reference.inc"
.include "sync_plan.inc"

.section .vectors,"a"
        .rept 14               /* SCI (FFD6) through RTI timer (FFF0). */
        .word unexpected_vector
        .endr
        .word reference_irq    /* FFF2 */
        .rept 3                /* XIRQ through illegal opcode. */
        .word unexpected_vector
        .endr
        .word cop_reset        /* FFFA */
        .word clock_reset      /* FFFC */
        .word reset            /* FFFE */
