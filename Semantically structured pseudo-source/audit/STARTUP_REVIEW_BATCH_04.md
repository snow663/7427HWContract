# Startup semantic review batch 4: environmental inputs and capped lookup

Baseline main 174b3b3d88aba8654d13cf73ebf3534fbe829903. Two new scoped-reviewed modules; 55 distinct rooted starts checked against raw ROM bytes; three legacy routines and three resident entries mapped. Shared RTS CB14 is accounted here once and must not be counted again in the CA6B review.

- F499/F49A: separate zero-offset and incoming-offset entries, conditional second cap read, X advances past cap, nested BSR F4BD, literal RTS.
- C9F7: six ordered writes; raw 0283/0006 rereads; low-coolant correction gate and subtract clamp; density cap precedes offset; CA4C falls through to burst gain, then JMP CB14, not an extra call.

Scalar checks performed independently in JavaScript: 256 coolant bytes against the legacy saturated transform and rounded gain; 65,536 coolant/cap pairs against the cap-before-offset density expression. These are algebra checks, not dynamic ROM replay. Static byte anchors matched the ROM evidence for all 55 starts. No legacy source, ROM, or calibration changes. No full semantic certification. Next: CA6B..CB11 and F4DE lookup dependencies, then remaining startup callees and interrupt joins.
