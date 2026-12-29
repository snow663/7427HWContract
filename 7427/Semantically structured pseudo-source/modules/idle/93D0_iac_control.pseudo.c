/* BMHM $31 — $93D0–$940E.
 * Preserve the optional module admission, service call frame and reset/ignition/running decisions before startup or normal control.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_control_93D0() {
L93D0: if ((read8(0x0086) & 0x40) == 0) goto L93D7;
L93D4: call_external(0x1803,0x93D7);
L93D7: write8(0x0038,nzv8(read8(0x0038) & 0xBF));
L93DA: if ((read8(0x003B) & 0x10) == 0) goto L93E1;
L93DE: call_resident(0xA407,0x93E1);
L93E1: if ((read8(0x0009) & 0x01) == 0) goto L93F9;
L93E5: clear_memory8(0x0008);
L93E8: test8(read8(0x0007));
L93EB: if (Z) goto L93F0;
L93ED: transfer(0x989B);
L93F0: write8(0x0009,nzv8(read8(0x0009) & 0xFE));
L93F3: write8(0x0009,nzv8(read8(0x0009) | 0x04));
L93F6: call_resident(0x92A4,0x93F9);
L93F9: if ((read8(0x0044) & 0x10) == 0) goto L940A;
L93FD: if ((read8(0x0009) & 0x04) == 0) goto L9407;
L9401: A=nzv8(read8(0x4EB0));
L9404: transfer(0x9899);
L9407: transfer(0xA3FA);
L940A: if ((read8(0x004F) & 0x80) == 0) transfer(0x9411);
L940E: transfer(0x9537);
}

/* Exact reviewed PC/byte anchors:
 * 93D0  13 86 40 03  BRCLR
 * 93D4  BD 18 03  JSR
 * 93D7  15 38 40  BCLR
 * 93DA  13 3B 10 03  BRCLR
 * 93DE  BD A4 07  JSR
 * 93E1  13 09 01 14  BRCLR
 * 93E5  7F 00 08  CLR
 * 93E8  7D 00 07  TST
 * 93EB  27 03  BEQ
 * 93ED  7E 98 9B  JMP
 * 93F0  15 09 01  BCLR
 * 93F3  14 09 04  BSET
 * 93F6  BD 92 A4  JSR
 * 93F9  13 44 10 0D  BRCLR
 * 93FD  13 09 04 06  BRCLR
 * 9401  B6 4E B0  LDAA
 * 9404  7E 98 99  JMP
 * 9407  7E A3 FA  JMP
 * 940A  13 4F 80 03  BRCLR
 * 940E  7E 95 37  JMP
 */
