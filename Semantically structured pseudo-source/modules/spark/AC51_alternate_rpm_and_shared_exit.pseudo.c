/* BMHM $31 — AC51..ACA6;43 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_alternate.c;pseudo-source/src/spark/alternate_rpm.c
 * Finding: Alternate path stores raw period in 005F/01E8, multiplies calibration 4141 by 32 with low byte selection, optional F550 gain. Divisor doubled modulo 65536 before FDIV. Actual stack transfers preserve quotient X, independent coordinate transforms, SBCA incorporates carry from rounded add. Shared ACA0 request clear and ACA3 fresh clear then literal RTS; direct entry and tail entry use caller's frame.
 * Open scope: Joined runtime histories of the new representation, all live alias/interrupt permutations, physical acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; COM sets NZ, V=0, C=1; SBCA subtracts operand+incoming C, sets NZVC.
 * compare leaves operand unchanged. FDIV follows existing machine-state contract.
 * Not compilable firmware.
 */
machine_state alternate_rpm_AC51() {
    X=nzv16(0xFFFF); // AC51
    if (!(read8(0x0044)&8)) goto no_first; // AC54
    D=nzv16(read16(0x3FC0)); write16(0x005F,nzv16(D)); write16(0x01E8,nzv16(D)); // AC58..AC5D
    X=nzv16(0x005F); A=nzv8(read8(0x4141)); B=nzv8(0x20); // AC60..AC66
    D=u16(A*B); C=bit(D,7); A=nzv8(B); // AC68/AC69
    if (!Z) { call_resident(0xF550,0xAC6F); write16(0x005F,nzv16(D)); } // AC6A..AC6F
    D=nzv16(read16(0x005F)); D=asld(D); swap(D,X); // AC71..AC74
    D=nzv16(0x0133); fdiv(); // AC75/AC78; machine_state.md FDIV contract
    push16(X); A=pull8(); B=pull8(); // AC79..AC7B
    (void)sub8(A,0x60); // AC7C
    if (!C) { // AC7E
        D=add16(D,0x4080); if (C) A=nzv8(0xFF); // AC80..AC87
    } else {
        D=asld(D); D=sub16(D,0x1F80); if (C) A=clear8(); // AC89..AC8F
    }
    write8(0x0061,nzv8(A)); // AC90
    push16(X); A=pull8(); B=pull8(); // AC92..AC94
    D=add16(D,0x0080); A=sub8_with_borrow(A,0,C); // AC95/AC98; SBCA
    write8(0x0062,nzv8(A)); goto clear_request; // AC9A/AC9C
no_first:
    write16(0x005F,nzv16(X)); // AC9E
clear_request:
    write8(0x004B,nzv8(read8(0x004B)&0xEF)); // ACA0 shared entry
clear_fresh:
    write8(0x0050,nzv8(read8(0x0050)&0xFB)); // ACA3 shared entry
    PC=pull16(); transfer(PC); // ACA6
}

/* Exact reviewed PC/byte anchors:
 * AC51  CE FF FF  LDX
 * AC54  13 44 08 46  BRCLR
 * AC58  FC 3F C0  LDD
 * AC5B  DD 5F  STD
 * AC5D  FD 01 E8  STD
 * AC60  CE 00 5F  LDX
 * AC63  B6 41 41  LDAA
 * AC66  C6 20  LDAB
 * AC68  3D  MUL
 * AC69  17  TBA
 * AC6A  27 05  BEQ
 * AC6C  BD F5 50  JSR
 * AC6F  DD 5F  STD
 * AC71  DC 5F  LDD
 * AC73  05  ASLD
 * AC74  8F  XGDX
 * AC75  CC 01 33  LDD
 * AC78  03  FDIV
 * AC79  3C  PSHX
 * AC7A  32  PULA
 * AC7B  33  PULB
 * AC7C  81 60  CMPA
 * AC7E  25 09  BCS
 * AC80  C3 40 80  ADDD
 * AC83  24 0B  BCC
 * AC85  86 FF  LDAA
 * AC87  20 07  BRA
 * AC89  05  ASLD
 * AC8A  83 1F 80  SUBD
 * AC8D  24 01  BCC
 * AC8F  4F  CLRA
 * AC90  97 61  STAA
 * AC92  3C  PSHX
 * AC93  32  PULA
 * AC94  33  PULB
 * AC95  C3 00 80  ADDD
 * AC98  82 00  SBCA
 * AC9A  97 62  STAA
 * AC9C  20 02  BRA
 * AC9E  DF 5F  STX
 * ACA0  15 4B 10  BCLR
 * ACA3  15 50 04  BCLR
 * ACA6  39  RTS
 */
