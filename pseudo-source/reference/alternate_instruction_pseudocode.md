# Alternate resident instruction pseudo-source

All 44 decoded starts / 74 bytes in four disjoint regions. The recorded ROM
evidence (`maps/structure/bmhm_global_structure_rom_evidence.json`, factory
SHA-256 `6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004`) directly matches every candidate byte.
No incoming edge from the rooted graph is asserted; unrooted does not imply
unexecutable. This is resident pseudo-source, not a target compiler input.

## Machine-state notation

Same notation as [rooted reference-gap supplement](reference_gap_pseudocode.md).
All addresses wrap to 16 bits. add16 updates N/Z/V/C, preserving H. Stack
reads/writes are retained, including scratch bytes below the restored SP.
XGDX and TSX do not change flags. MUL updates only C from product bit 7.
TSTA sets N/Z, clears V/C. INS and PUL operations do not change flags.

## Standalone F564 multiply

Input unsigned D and X. Write P = uint32(D_in) * uint32(X_in) + 128.
The scalar equivalent of the observed partial-product algorithm is:

```c
uint32_t p = (uint32_t)D_in * (uint32_t)X_in + 128u;
X_out = (uint16_t)(p >> 16);
D_out = (p >> 8) > 0xFFFFu ? 0xFFFFu : (uint16_t)(p >> 8);
```

This is Q8 scaling with round-half-up and unsigned 16-bit saturation.
It is not the ordinary high-word multiply. **X is clobbered with the high
word of the rounded product**, even when D saturates. Y is untouched.
The seven scratch bytes and their update order are explicit below.
SP returns to its value before the caller's JSR after the final RTS.
The final flags are from TSTA (unsaturated) or LDD/STD FFFF (saturated),
not from the final returned D. H survives from the final ADCA. This
algebra was checked against a separate partial-product calculation for
70,756 operand pairs during reconstruction; CI additionally
executes the recorded 62-byte routine against the scalar oracle.
No external caller or calibration use is inferred.

## Literal address-level representations

### $7AA5–$7AA5: Scheduler-adjacent RTS

```c
L7AA5: PC = pull16(); transfer(PC); // ROM 39
```

### $A5D8–$A5D8: SWI continuation

```c
LA5D8: goto LA5D7; /* repeat SWI if the prior trap returns */ // ROM 20 FD
```

### $F564–$F5A1: Standalone multiply

```c
LF564: push8(A); // ROM 36
LF565: push16(X); // ROM 3C
LF566: push16(X); // ROM 3C
LF567: push8(B); // ROM 37
LF568: push8(A); // ROM 36
LF569: X = u16(SP + 1); // ROM 30
LF56A: A = nzv8(read8(X + 3)); // ROM A6 03
LF56C: D = u16(A * B); C = bit(D, 7); // ROM 3D
LF56D: A = add8(A, 0, C); // ROM 89 00
LF56F: write8(X + 5, nzv8(A)); // ROM A7 05
LF571: D = nzv16(read16(X + 1)); // ROM EC 01
LF573: D = u16(A * B); C = bit(D, 7); // ROM 3D
LF574: B = add8(B, read8(X + 5), 0); // ROM EB 05
LF576: A = add8(A, 0, C); // ROM 89 00
LF578: write16(X + 4, nzv16(D)); // ROM ED 04
LF57A: A = nzv8(read8(X)); // ROM A6 00
LF57C: B = nzv8(read8(X + 3)); // ROM E6 03
LF57E: (void)read8(X + 6); write8(X + 6, 0); N = V = C = 0; Z = 1; // ROM 6F 06
LF580: D = u16(A * B); C = bit(D, 7); // ROM 3D
LF581: D = add16(D, read16(X + 4)); // ROM E3 04
LF583: t = read8(X + 6); oldC = C; C = bit(t, 7); t = u8((t << 1) | oldC); N = bit(t, 7); Z = (t == 0); V = N ^ C; write8(X + 6, t); // ROM 69 06
LF585: write16(X + 4, nzv16(D)); // ROM ED 04
LF587: A = nzv8(read8(X)); // ROM A6 00
LF589: B = nzv8(read8(X + 2)); // ROM E6 02
LF58B: D = u16(A * B); C = bit(D, 7); // ROM 3D
LF58C: B = add8(B, read8(X + 4), 0); // ROM EB 04
LF58E: A = add8(A, read8(X + 6), C); // ROM A9 06
LF590: write8(X + 4, nzv8(B)); // ROM E7 04
LF592: write16(X + 2, nzv16(D)); // ROM ED 02
LF594: (void)nzv8(A); C = 0; // ROM 4D
LF595: if (Z) goto LF59C; // ROM 27 05
LF597: D = nzv16(0xFFFF); // ROM CC FF FF
LF59A: write16(X + 4, nzv16(D)); // ROM ED 04
LF59C: X = pull16(); // ROM 38
LF59D: X = pull16(); // ROM 38
LF59E: A = pull8(); // ROM 32
LF59F: B = pull8(); // ROM 33
LF5A0: SP = u16(SP + 1); // ROM 31
LF5A1: PC = pull16(); transfer(PC); // ROM 39
```

### $FF90–$FF96: Three tail jump stubs

```c
LFF90: goto L9899; /* A -> RAM[0008]; RTS */ // ROM 7E 98 99
LFF93: goto LA3FA; /* resident IAC homing entry; RTS */ // ROM 7E A3 FA
LFF96: goto LF326; /* resident retained diagnostic checksum entry; RTS */ // ROM 7E F3 26
```

## Tail jump contracts

- FF90 jumps to 9899 (97 08 39): store A at 0008 and return. It is not
  equivalent to calling the full IAC conversion function.
- FF93 jumps to A3FA: set 0009.0, clear 0036 mask 1C, clear A/store 0008,
  decrement A to FF/store 0007, return. Existing IAC reset request is the
  high-level representation; the tail does not push a second return address.
- FF96 jumps to F326: X=0014, B=0A, A=0; subtract ten descending RAM bytes
  with byte wrap, decrement X/B, repeat until B=0, return. Existing checksum
  source gives the result; machine callers also see X=000A and B=0.
- A5D8 branches to A5D7 (SWI). Normal rooted execution ends in the SWI
  handler's halt loop; no normal return from that handler is established.
- 7AA5 is a literal RTS. No rooted dispatch entry points there.

The literal entry effects and return semantics must remain available when
later converting to native source. Do not automatically schedule these
routines or promote any external invocation hypothesis into a proven root.
