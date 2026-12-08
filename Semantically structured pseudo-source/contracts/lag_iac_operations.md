# Lag and IAC machine operations

TPA copies the live CCR into A without changing flags. tap_ccr(A) is TAP:
software CCR update with X-mask restriction (X can clear, not set). If I
transitions 1 to 0, the next instruction executes before maskable IRQ
admission under the existing manual-derived ISA test. No synthetic saved
interrupt state is imposed. See tests/audit/test_hc11_isa.py.

TSX copies SP+1 to X, preserving flags. D aliases A:B, and stacked words
are big endian at the post-push SP+1. NEG on B uses the same N/Z/V/C rules
as NEG on A, preserving H. ABA is add8(A,B,0). MUL updates only C from bit7.
F420 tests N xor V; F436/F479 test C. F479 writes the intermediate to the
caller address X before the final rounded result is formed in D. This
is not a write of the final result by the helper. No extra machine calls
are introduced by grouped notation. Existing contracts supply remaining
operations. No claim of interrupt or physical timing closure.
