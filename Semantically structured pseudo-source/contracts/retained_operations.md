# Additional retained/startup operations

dec16_z decrements u16 and updates only Z. inc8 increments u8 and updates
N/Z/V (V for old 7F), preserving C. test8 updates N/Z, clears V/C, preserves
H and other flags. asld shifts 16-bit D left, updates C from old bit15,
N/Z from result and V=N xor C. swap(D,Y) is XGDY, no flag change.
MUL changes C from product bit7 only. COMA sets N/Z, clears V, sets C.
All other notation follows machine_state.md and startup_operations.md.
Unrolled for_each_in_order is a source grouping, never an extra target
branch/counter. Compare operations discard the arithmetic result and keep
the exact flags. Raw memory and stack operations remain ordered.

Evidence: existing manual-derived tests/audit/test_hc11_isa.py and original
recorded instruction bytes. No hardware qualification is claimed.
