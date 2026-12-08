/* Exercise the REF-to-fuel scheduling policy in RAM. A plan is a candidate
   command for a selected edge. ASIC latch/trigger timing is a bench boundary. */
.equ SYNC_TEST_PW,  66          /* Approximately 1 ms at BMHM's inferred scale. */

reset_sync_plan:
        clr sync_phase
        clr sync_pw
        clr sync_pw+1
        rts

plan_sync_event:
        clr sync_pw
        clr sync_pw+1
        tst sync_phase
        bne skip_sync_edge

        /* Two scheduled shots per revolution with the BMHM V8 four-edge REF. */
        inc sync_phase
        ldd REGS+TCNT
        std sync_plan_tcnt
        ldd #SYNC_TEST_PW
        std sync_pw
        ldd sync_plans
        addd #1
        std sync_plans
        rts

skip_sync_edge:
        clr sync_phase
        rts

.pushsection .bss,"aw",@nobits
.global sync_pw, sync_plans, sync_plan_tcnt
sync_pw:        .space 2
sync_plans:     .space 2
sync_plan_tcnt: .space 2
sync_phase:     .space 1
.popsection
