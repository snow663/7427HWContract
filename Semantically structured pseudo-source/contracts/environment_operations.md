# Environmental lookup operations

compare8(a,b) discards sub8(a,b)'s result, preserving its flag effects.
lsr8 shifts right, C=old bit0, N=0, Z from result, V=N xor C.
store8_nzv(address,value) writes the byte and sets N/Z, clears V;
other flags preserved. inc16_z, ASLA, MUL and call/return notation follow
existing contracts. An LDAA #0 changes N/Z/V but preserves C; it is not CLRA.
Grouped source expressions preserve original instruction boundaries.
The conditional second cap read is an actual bus transaction. F499 and
F49A have distinct entry semantics, with F49A preserving incoming B.
CA4C is an interior continuation and CB14 is a shared literal RTS.
Neither raw memory stability nor IRQ timing is guaranteed by scalar checks.
