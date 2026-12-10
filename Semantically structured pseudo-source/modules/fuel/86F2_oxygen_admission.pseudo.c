/* BMHM $31 — $86F2–$878D.
 * Local service polarity can select reset even when the slower admission task set closed loop.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_admission_86F2() {
L86F2: if ((read8(0x003B) & 0x10) == 0) goto L8706;
L86F6: X=nzv16(0x0391);
L86F9: if ((read8(X) & 0x01) == 0) goto L8706;
L86FD: if ((read8(u16(X+0x01)) & 0x01) == 0) goto L8703;
L8701: goto L8779;
L8703: transfer(0x8790);
L8706: if ((read8(0x003E) & 0x80) == 0x80) goto L870E;
L870A: if ((read8(0x0052) & 0x80) == 0) goto L877C;
L870E: if ((read8(0x0046) & 0x08) == 0x08) goto L8776;
L8712: if ((read8(0x003D) & 0x20) == 0x20) goto L8776;
L8716: if ((read8(0x0052) & 0x40) == 0x40) goto L8776;
L871A: X=nzv16(0x400C);
L871D: if ((read8(X) & 0x20) == 0) goto L872A;
L8721: if ((read8(0x006E) & 0x08) == 0) goto L872A;
L8725: write8(0x006E,nzv8(read8(0x006E) & 0xF7));
L8728: goto L8779;
L872A: X=nzv16(0x400C);
L872D: if ((read8(X) & 0x10) == 0x10) goto L8735;
L8731: if ((read8(X) & 0x40) == 0) goto L8739;
L8735: if ((read8(0x003D) & 0x04) == 0x04) goto L8779;
L8739: if ((read8(0x004F) & 0x20) == 0) goto L8742;
L873D: write8(0x004F,nzv8(read8(0x004F) & 0xDF));
L8740: goto L8779;
L8742: if ((read8(0x003D) & 0x10) == 0) goto L8751;
L8746: if ((read8(0x003E) & 0x40) == 0x40) transfer(0x8790);
L874A: A=nzv8(read8(0x020F));
L874D: if (!N) transfer(0x8790);
L874F: goto L8779;
L8751: B=nzv8(read8(0x01C0));
L8754: sub8(B,read8(0x490B));
L8757: if (!C && !Z) transfer(0x8790);
L8759: B=nzv8(read8(0x0062));
L875B: sub8(B,read8(0x490C));
L875E: if (C || Z) transfer(0x8790);
L8760: sub8(B,read8(0x490D));
L8763: if (!C && !Z) transfer(0x8790);
L8765: B=nzv8(read8(0x0284));
L8768: sub8(B,read8(0x490E));
L876B: if (C) transfer(0x8790);
L876D: if ((read8(0x003E) & 0x40) == 0x40) transfer(0x8790);
L8771: A=nzv8(read8(0x020F));
L8774: if (!N) transfer(0x8790);
L8776: write8(0x0071,nzv8(read8(0x0071) | 0x04));
L8779: write8(0x006E,nzv8(read8(0x006E) | 0x01));
L877C: A=nzv8(0x80);
L877E: write8(0x020F,nzv8(A));
L8781: A=nzv8(0x66);
L8783: write8(0x01D2,nzv8(A));
L8786: A=clear8();
L8787: write8(0x025F,nzv8(A));
L878A: write8(0x027A,nzv8(A));
L878D: transfer(0x8911);
}

/* Exact reviewed PC/byte anchors:
 * 86F2  13 3B 10 10  BRCLR
 * 86F6  CE 03 91  LDX
 * 86F9  1F 00 01 09  BRCLR
 * 86FD  1F 01 01 02  BRCLR
 * 8701  20 76  BRA
 * 8703  7E 87 90  JMP
 * 8706  12 3E 80 04  BRSET
 * 870A  13 52 80 6E  BRCLR
 * 870E  12 46 08 64  BRSET
 * 8712  12 3D 20 60  BRSET
 * 8716  12 52 40 5C  BRSET
 * 871A  CE 40 0C  LDX
 * 871D  1F 00 20 09  BRCLR
 * 8721  13 6E 08 05  BRCLR
 * 8725  15 6E 08  BCLR
 * 8728  20 4F  BRA
 * 872A  CE 40 0C  LDX
 * 872D  1E 00 10 04  BRSET
 * 8731  1F 00 40 04  BRCLR
 * 8735  12 3D 04 40  BRSET
 * 8739  13 4F 20 05  BRCLR
 * 873D  15 4F 20  BCLR
 * 8740  20 37  BRA
 * 8742  13 3D 10 0B  BRCLR
 * 8746  12 3E 40 46  BRSET
 * 874A  B6 02 0F  LDAA
 * 874D  2A 41  BPL
 * 874F  20 28  BRA
 * 8751  F6 01 C0  LDAB
 * 8754  F1 49 0B  CMPB
 * 8757  22 37  BHI
 * 8759  D6 62  LDAB
 * 875B  F1 49 0C  CMPB
 * 875E  23 30  BLS
 * 8760  F1 49 0D  CMPB
 * 8763  22 2B  BHI
 * 8765  F6 02 84  LDAB
 * 8768  F1 49 0E  CMPB
 * 876B  25 23  BCS
 * 876D  12 3E 40 1F  BRSET
 * 8771  B6 02 0F  LDAA
 * 8774  2A 1A  BPL
 * 8776  14 71 04  BSET
 * 8779  14 6E 01  BSET
 * 877C  86 80  LDAA
 * 877E  B7 02 0F  STAA
 * 8781  86 66  LDAA
 * 8783  B7 01 D2  STAA
 * 8786  4F  CLRA
 * 8787  B7 02 5F  STAA
 * 878A  B7 02 7A  STAA
 * 878D  7E 89 11  JMP
 */
