/* BMHM $31 — $8662–$86AD.
 * Publish the airflow proxy, direction thresholds and interval base.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_thresholds_8662() {
L8662: A=nzv8(read8(0x0232));
L8665: B=nzv8(read8(0x4949));
L8668: D=u16(A*B); C=bit(D,7);
L8669: D=asld(D);
L866A: if (C) goto L8673;
L866C: D=asld(D);
L866D: if (C) goto L8673;
L866F: sub8(A,0x80);
L8671: if (C || Z) goto L8675;
L8673: A=nzv8(0x80);
L8675: write8(0x027B,nzv8(A));
L8678: B=nzv8(0x03);
L867A: if ((read8(0x0050) & 0x80) == 0) goto L868B;
L867E: D=nzv16(read16(0x494A));
L8681: write16(0x026D,nzv16(D));
L8684: A=nzv8(read8(0x494C));
L8687: write8(0x026C,nzv8(A));
L868A: B=clear8();
L868B: push8(B);
L868C: A=nzv8(0x09);
L868E: D=u16(A*B); C=bit(D,7);
L868F: X=nzv16(0x4CE1);
L8692: X=u16(X+B);
L8693: A=nzv8(read8(0x027B));
L8696: call_resident(0xF4C1,0x8699);
L8699: X=nzv16(0x026B);
L869C: B=pull8();
L869D: test8(B);
L869E: if (Z) goto L86A6;
L86A0: X=u16(X+B);
L86A1: write8(X,nzv8(A));
L86A3: B=dec8(B);
L86A4: goto L868B;
L86A6: if ((read8(0x0070) & 0x04) == 0) goto L86AD;
L86AA: A=nzv8(read8(0x4E58));
L86AD: write8(0x026B,nzv8(A));
    transfer(0x86B0); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8662  B6 02 32  LDAA
 * 8665  F6 49 49  LDAB
 * 8668  3D  MUL
 * 8669  05  ASLD
 * 866A  25 07  BCS
 * 866C  05  ASLD
 * 866D  25 04  BCS
 * 866F  81 80  CMPA
 * 8671  23 02  BLS
 * 8673  86 80  LDAA
 * 8675  B7 02 7B  STAA
 * 8678  C6 03  LDAB
 * 867A  13 50 80 0D  BRCLR
 * 867E  FC 49 4A  LDD
 * 8681  FD 02 6D  STD
 * 8684  B6 49 4C  LDAA
 * 8687  B7 02 6C  STAA
 * 868A  5F  CLRB
 * 868B  37  PSHB
 * 868C  86 09  LDAA
 * 868E  3D  MUL
 * 868F  CE 4C E1  LDX
 * 8692  3A  ABX
 * 8693  B6 02 7B  LDAA
 * 8696  BD F4 C1  JSR
 * 8699  CE 02 6B  LDX
 * 869C  33  PULB
 * 869D  5D  TSTB
 * 869E  27 06  BEQ
 * 86A0  3A  ABX
 * 86A1  A7 00  STAA
 * 86A3  5A  DECB
 * 86A4  20 E5  BRA
 * 86A6  13 70 04 03  BRCLR
 * 86AA  B6 4E 58  LDAA
 * 86AD  B7 02 6B  STAA
 */
