/* MC68HC11F1 register offsets, with the stock 7427 register relocation. */
.equ RESET_REGS, 0x1000
.equ REGS,       0x3000
.equ TCNT,       0x0e
.equ TOC3,       0x1a
.equ TCTL1,      0x20
.equ TMSK1,      0x22
.equ TFLG1,      0x23
.equ TMSK2,      0x24
.equ ADCTL,      0x30
.equ ADR1,       0x31
.equ ADR2,       0x32
.equ ADR3,       0x33
.equ BPROT,      0x35
.equ OPT2,       0x38
.equ OPTION,     0x39
.equ COPRST,     0x3a
.equ INIT,       0x3d
.equ CSSTRH,     0x5c
.equ CSCTL,      0x5d
.equ CSGADR,     0x5e
.equ CSGSIZ,     0x5f

.equ OC3_FLAG,         0x20
.equ TICK_COUNTS,      512
.equ ADC_PRIMARY,      0x14
.equ ADC_COMPLETE,     0x80
.equ ADC_POLL_LIMIT,   64

/* Board period word and BMHM V8 RPM scale (RPM = 983040 / period). */
.equ ASIC_REF_PERIOD,   0x3fc0
.equ REF_TIMEOUT_TICKS, 128
.equ RPM_SCALE_HIGH,    15       /* 983040 = 15 * 65536 for FDIV. */
