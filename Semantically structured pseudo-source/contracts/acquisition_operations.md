# Acquisition and interpolation operations

asl8 shifts unsigned byte left; C=old bit7, N/Z from result, V=N xor C.
neg8 computes u8(0-old), N/Z from result, V for old 80, C if old nonzero.
Other flags unchanged. bsr_resident has identical return-stack semantics
to call_resident (JSR), with original relative target encoding and distinct
instruction timing; do not replace either with a host function return.
transfer to a shared RTS is a tail transfer without pushing another frame.
Bit-test branch predicates preserve CCR. BRCLR branches if all selected
bits are zero. BRSET branches if all selected bits are set.
Grouped operations retain literal PC anchors; no extra machine loop.
MUL, stack, carry and CLI use existing shared contracts.

For ADC paths, never assume a successful host return establishes fresh ADC
results: the recorded controller sets timeout flags and still reads results.
No peripheral model or physical timing qualification is asserted here.
