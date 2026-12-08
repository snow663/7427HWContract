/* BMHM $31 — C9F7..CA68 plus CB14;48 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/environment_inputs.c;pseudo-source/src/spark/burst_gain.c;pseudo-source/src/math/lookup_capped.c;pseudo-source/src/math/lookup16.c
 * Finding: Legacy environmental and burst arithmetic agrees for stable storage. Preserve fresh reads of 0283 and 0006 for each consumer, 003F.6 short-circuit and unsigned low-coolant threshold, literal offset 50 at F49A, cap-before-offset, two ASLA operations and second-shift carry saturation. CA4C is an interior continuation, not a JSR. Tail JMP CB14 shares RTS with CA6B; no extra frame. Six stores are 01E5,0243,0272,01CB,01BB,0842.
 * Open scope: named RAM/calibration aliases, varying read values, nested lookup live ABI and interrupt histories; CA6B spark producer not reviewed in this batch
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state environmental_inputs_C9F7()
{
    A=nzv8(read8(0x0283)); X=nzv16(0x4B64);
    call_resident(0xF4C1,0xCA00); store8_nzv(0x01E5,A); // C9F7..CA00
    A=nzv8(read8(0x0283)); A=lsr8(A); X=nzv16(0x4C8D);
    call_resident(0xF4C1,0xCA0D); store8_nzv(0x0243,A); // CA03..CA0D
    X=nzv16(0x4BAD); A=nzv8(read8(0x0006));
    compare8(A,0xC0); if (!(C || Z)) A=nzv8(0xC0); // CA10..CA19
    call_resident(0xF4C1,0xCA1E);
    if (!(read8(0x003F)&0x40)) { // CA1E BRSET skips adjustment
        B=nzv8(read8(0x0006)); compare8(B,read8(0x48E3)); // CA22/24
        if (C || Z) { // CA27 BHI skips adjustment
            A=sub8(A,read8(0x48E8)); if (C) A=nzv8(0); // CA29..CA2E
        }
    }
    store8_nzv(0x0272,A); // CA30
    X=nzv16(0x4B3C); A=nzv8(read8(0x0283));
    call_resident(0xF4C1,0xCA3C); store8_nzv(0x01CB,A); // CA33..CA3C
    X=nzv16(0x475F); A=nzv8(read8(0x0006)); B=nzv8(0x50);
    call_resident(0xF49A,0xCA49); store8_nzv(0x01BB,A); // CA3F..CA49
L_CA4C: // interior continuation; no extra stack frame
    A=nzv8(read8(0x0006)); A=sub8(A,0x99);
    if (C) A=nzv8(0); // CA4C..CA52
    A=asl8(A); A=asl8(A); if (C) A=nzv8(0xFF); // CA54..CA58
    B=nzv8(0x99); D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // CA5A..CA5D
    X=nzv16(0x46E3); call_resident(0xF499,0xCA65); // CA5F/62
    store8_nzv(0x0842,A); // CA65
    transfer(0xCB14); // CA68 JMP, shared return also used by CA6B
L_CB14:
    PC=pull16(); transfer(PC); // CB14 RTS
}
// Stable byte coolant t: q=min(255,4*max(t-153,0));
// burst coordinate=(q*153+128)>>8, then F499 cap and interpolate.
// First ASLA cannot carry for this input domain (delta<=102).
// Density coordinate=max(min(t,ROM[475F])-80,0).
// Named legacy roles are hypotheses until raw storage ownership is joined.

/* Exact reviewed PC/byte anchors:
 * C9F7  B6 02 83  LDAA
 * C9FA  CE 4B 64  LDX
 * C9FD  BD F4 C1  JSR
 * CA00  B7 01 E5  STAA
 * CA03  B6 02 83  LDAA
 * CA06  44  LSRA
 * CA07  CE 4C 8D  LDX
 * CA0A  BD F4 C1  JSR
 * CA0D  B7 02 43  STAA
 * CA10  CE 4B AD  LDX
 * CA13  96 06  LDAA
 * CA15  81 C0  CMPA
 * CA17  23 02  BLS
 * CA19  86 C0  LDAA
 * CA1B  BD F4 C1  JSR
 * CA1E  12 3F 40 0E  BRSET
 * CA22  D6 06  LDAB
 * CA24  F1 48 E3  CMPB
 * CA27  22 07  BHI
 * CA29  B0 48 E8  SUBA
 * CA2C  24 02  BCC
 * CA2E  86 00  LDAA
 * CA30  B7 02 72  STAA
 * CA33  CE 4B 3C  LDX
 * CA36  B6 02 83  LDAA
 * CA39  BD F4 C1  JSR
 * CA3C  B7 01 CB  STAA
 * CA3F  CE 47 5F  LDX
 * CA42  96 06  LDAA
 * CA44  C6 50  LDAB
 * CA46  BD F4 9A  JSR
 * CA49  B7 01 BB  STAA
 * CA4C  96 06  LDAA
 * CA4E  80 99  SUBA
 * CA50  24 02  BCC
 * CA52  86 00  LDAA
 * CA54  48  ASLA
 * CA55  48  ASLA
 * CA56  24 02  BCC
 * CA58  86 FF  LDAA
 * CA5A  C6 99  LDAB
 * CA5C  3D  MUL
 * CA5D  89 00  ADCA
 * CA5F  CE 46 E3  LDX
 * CA62  BD F4 99  JSR
 * CA65  B7 08 42  STAA
 * CA68  7E CB 14  JMP
 * CB14  39  RTS
 */
