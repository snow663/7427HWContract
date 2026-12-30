; 16197427 native hardware baseline, v0.1 SIMULATION ONLY.
; Factory CPU/CS settings from BMHM 7100..711A and CC7C..CCAF.
; No factory algorithms, calibration data, GPIO direction/latch or board ASIC writes.
; The generated vector table is a separate manifest (vectors.csv).
STACK_TOP EQU $03FF
BOOT_SIGNATURE EQU $0000
TICK_COUNT EQU $0002
REF_COUNT EQU $0004
LAST_REF EQU $0006
FAULT EQU $0008
RESET_CAUSE EQU $0009
INIT EQU $103D
OPTION EQU $3039
TMSK2 EQU $3024
OPT2 EQU $3038
BPROT EQU $3035
HPRIO EQU $303C
CSSTRH EQU $305C
CSCTL EQU $305D
CSGADR EQU $305E
CSGSIZ EQU $305F
OC1M EQU $300C
OC1D EQU $300D
TCTL1 EQU $3020
TCTL2 EQU $3021
TMSK1 EQU $3022
TFLG1 EQU $3023
TCNT EQU $300E
TOC3 EQU $301A
SPCR EQU $3028
BAUD EQU $302B
SCCR1 EQU $302C
SCCR2 EQU $302D
COPRST EQU $303A
TICK_COUNTS EQU $0333

.org $7100
RESET_ENTRY:
    SEI
    LDAA #$01
    BRA RESET_COMMON
COP_ENTRY:
    SEI
    LDAA #$02
RESET_COMMON:
    LDS #STACK_TOP
    STAA RESET_CAUSE
    ; Time-limited CPU initialization first. Prescaler/source values retain stock.
    LDAA #$03
    STAA INIT
    LDAA #$B8
    STAA OPTION
    LDAA #$03
    STAA TMSK2
    LDAA OPT2
    ANDA #$DF
    STAA OPT2
    LDAA #$1B
    STAA BPROT

    ; Disable ordinary sources; deselect all physical timer output/capture actions.
    ; Deliberately not the factory TCTL2=26 or TMSK1=A0: no engine control yet.
    CLRA
    STAA TMSK1
    STAA TCTL1
    STAA TCTL2
    STAA OC1D
    STAA OC1M
    STAA SPCR
    STAA SCCR1
    STAA SCCR2
    STAA CSSTRH
    LDAA #$04
    STAA BAUD
    LDAA #$15
    STAA HPRIO
    LDAA #$AC
    STAA CSCTL
    LDAA #$CB
    STAA CSGSIZ
    CLRA
    STAA CSGADR

    ; Initialize only owned state, leaving all future module memory unallocated.
    LDD #$0000
    STD BOOT_SIGNATURE
    STD TICK_COUNT
    STD REF_COUNT
    STD LAST_REF
    STAA FAULT
    ; Service watchdog before admitting interrupts.
    LDAA #$55
    STAA COPRST
    LDAA #$AA
    STAA COPRST

    ; First OC3 compare = sampled counter+819, modulo 16 bits.
    ; Its output action is disconnected by TCTL1 and OC1M above.
    LDD TCNT
    ADDD #TICK_COUNTS
    STD TOC3
    LDAA #$20
    STAA TFLG1
    STAA TMSK1
    LDD #$7427
    STD BOOT_SIGNATURE
    ; IRQ is a CPU-level external source (not individually maskable). Its
    ; vector below observes REF only, without fuel/spark behavior.
    CLI
    NOP
IDLE_LOOP:
    LDAA #$55
    STAA COPRST
    LDAA #$AA
    STAA COPRST
    WAI
    BRA IDLE_LOOP

; Timebase counts admitted timer events, not guaranteed elapsed real time
; under overload. No algorithm dispatch yet. RTI restores all CPU state.
OC3_ENTRY:
    LDD TOC3
    ADDD #TICK_COUNTS
    STD TOC3
    LDAA #$20
    STAA TFLG1
    LDD TICK_COUNT
    ADDD #$0001
    STD TICK_COUNT
    RTI

; Record the sampled counter and increment admitted reference edges.
; No pulse estimation or ignition/injector commands.
REF_ENTRY:
    LDD TCNT
    STD LAST_REF
    LDD REF_COUNT
    ADDD #$0001
    STD REF_COUNT
    RTI

; All presently unowned IRQs trap, never return to unknown execution.
; Only post-INIT entries use the relocated watchdog/control register block.
UNOWNED_ENTRY:
    SEI
    CLRA
    STAA TMSK1
    STAA SPCR
    STAA SCCR2
    LDAA #$FF
    STAA FAULT
FAULT_LOOP:
    LDAA #$55
    STAA COPRST
    LDAA #$AA
    STAA COPRST
    BRA FAULT_LOOP

; Clock-failure vector is a reset-class entry, not a stack-return ISR.
; Do not touch relocated registers before INIT; park without COP service.
CLOCK_ENTRY:
    SEI
    LDAA #$03
    STAA RESET_CAUSE
CLOCK_PARK:
    BRA CLOCK_PARK

CODE_END:
