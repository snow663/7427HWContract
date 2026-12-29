/* BMHM $31 — A62A..A685;39 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_rpm_filters.c
 * Finding: Live A from A628 is F459 target; monitor rounding wraps without SBCA, phase gate samples0002. Two ASLD carry gates produce0067. F479 writes intermediate0068 and caller stores final; zero old state seeds directly regardless of gain. F436 modifies saved X; only caller stores final0063/0064. 083D reread for each producer.
 * Open scope: Live alias and interrupt permutations, joined execution of semantic notation, physical output acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; LSRD N=0, Z from result, C=old bit0, V=N xor C.
 * SBCA subtracts operand+incoming C, sets NZVC. FDIV follows machine-state contract.
 * Not compilable firmware.
 */
machine_state spark_rpm_filters_A62A() {
    X=nzv16(read16(0x028E)); B=nzv8(read8(0x50E4)); // A62A/A62D
    call_resident(0xF459,0xA633); write16(0x028E,nzv16(D)); D=add16(D,0x0080); // A630..A636
    B=nzv8(read8(0x0002)); B=nzv8(B&0x1F); (void)sub8(B,4); // A639..A63D
    if (Z) { B=nzv8(A); B=sub8(B,read8(0x028C)); write8(0x028D,nzv8(B)); write8(0x028C,nzv8(A)); } // A63F..A648
    D=nzv16(read16(0x083D)); D=asld(D); if (C) goto saturate_load; // A64B..A64F
    D=asld(D); if (C) goto saturate_load; // A651/A652
    D=add16(D,0x0080); if (!C) goto load_target; // A654/A657
saturate_load:
    A=nzv8(0xFF); // A659
load_target:
    write8(0x0067,nzv8(A)); B=clear8(); X=nzv16(read16(0x0068)); // A65B..A65E
    if (!Z) { X=nzv16(0x0068); Y=nzv16(0x4517); call_resident(0xF479,0xA66C); } // A660..A669
    write16(0x0068,nzv16(D)); // A66C
    D=nzv16(read16(0x083D)); D=asld(D); if (C) D=nzv16(0xFFFF); // A66E..A674
    write8(0x0837,nzv8(A)); X=nzv16(read16(0x0063)); // A677/A67A
    if (!Z) { Y=nzv16(0x4153); call_resident(0xF436,0xA685); } // A67C..A682
    write16(0x0063,nzv16(D)); transfer(0xA687); // A685
}

/* Exact reviewed PC/byte anchors:
 * A62A  FE 02 8E  LDX
 * A62D  F6 50 E4  LDAB
 * A630  BD F4 59  JSR
 * A633  FD 02 8E  STD
 * A636  C3 00 80  ADDD
 * A639  D6 02  LDAB
 * A63B  C4 1F  ANDB
 * A63D  C1 04  CMPB
 * A63F  26 0A  BNE
 * A641  16  TAB
 * A642  F0 02 8C  SUBB
 * A645  F7 02 8D  STAB
 * A648  B7 02 8C  STAA
 * A64B  FC 08 3D  LDD
 * A64E  05  ASLD
 * A64F  25 08  BCS
 * A651  05  ASLD
 * A652  25 05  BCS
 * A654  C3 00 80  ADDD
 * A657  24 02  BCC
 * A659  86 FF  LDAA
 * A65B  97 67  STAA
 * A65D  5F  CLRB
 * A65E  DE 68  LDX
 * A660  27 0A  BEQ
 * A662  CE 00 68  LDX
 * A665  18 CE 45 17  LDY
 * A669  BD F4 79  JSR
 * A66C  DD 68  STD
 * A66E  FC 08 3D  LDD
 * A671  05  ASLD
 * A672  24 03  BCC
 * A674  CC FF FF  LDD
 * A677  B7 08 37  STAA
 * A67A  DE 63  LDX
 * A67C  27 07  BEQ
 * A67E  18 CE 41 53  LDY
 * A682  BD F4 36  JSR
 * A685  DD 63  STD
 */
