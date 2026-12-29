# Machine-state contract

Use u8/u16/u32 truncation, explicit signed conversions and 16-bit address wrap.
D aliases A:B (A high); X/Y/SP/PC are 16-bit. CCR contains S/X-mask/H/I/N/Z/V/C.
Do not confuse the X register and X-mask flag.

read8/16 and write8/16 are ordered bus accesses; words are big-endian.
Preserve repeated reads, widths, RMW and access ordering. Named fields must
identify machine storage, alias lifetime, producers and consumers.

nzv8/16 set N/Z, clear V, preserve other flags. add8 sets H/N/Z/V/C
and may consume carry; add16 sets N/Z/V/C preserving H. sub8/16 set
N/Z/V/C (borrow). inc8 sets N/Z/V preserving C. bit(v,n) returns 0 or 1.
MUL updates only C from bit 7 of product. TSX/INS/PUL preserve flags.
TSTA sets N/Z and clears V/C. See existing manual-derived tests/audit/test_hc11_isa.py.
Extend the primitive contract as each module is reviewed.

push8 writes at SP then decrements; pull8 increments then reads. push16
pushes low then high; pull16 pulls high then low. JSR/BSR push exact
return address; JMP does not. RTS pulls PC; RTI pulls CCR,B,A,X,Y,PC
respecting X-mask restriction. Do not substitute a host status for
RTI/WAI/SWI/STOP. Preserve interrupt admission and timing dependencies
symbolically; physical timing qualification is later.

FDIV normal case: X=floor((oldD<<16)/oldX), D=remainder, Z=(X==0),
C=V=0. Zero divisor or overflow yields X=FFFF, D indeterminate,
Z=0, V=(oldD>=oldX), C=(oldX==0). Preserve other flags.
This is the existing ISA oracle contract, not a chosen emulator remainder.

Labels are original factory instruction addresses. goto/transfer describe
literal machine control flow. External calls may have unknown effects:
record admission, target, known register/memory effects and continuation.
No fabricated no-op success. This notation is not a full independent ISA
certificate or executable interface.
