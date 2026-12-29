/* BMHM $31 — $DBFB–$DC88.
 * Acquire MAT through the masked ADC pair, retain display publication, and qualify delayed low/high faults before control-value selection.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state mat_input_DBFB() {
LDBFB: X=nzv16(0x3000);
LDBFE: I=1;
LDBFF: A=nzv8(0x04);
LDC01: call_resident(0xF275,0xDC04);
LDC04: A=nzv8(0x01);
LDC06: call_resident(0xF25F,0xDC09);
LDC09: cli_with_admission_rule();
LDC0A: A=nzv8(read8(u16(X+0x34)));
LDC0C: A=nzv8(~A); C=1;
LDC0D: write8(0x0230,nzv8(A));
LDC10: X=nzv16(read16(0x00FD));
LDC12: sub16(X,read16(0x4E45));
LDC15: if (C || Z) goto LDC72;
LDC17: B=nzv8(read8(0x0284));
LDC1A: A=nzv8(read8(0x0230));
LDC1D: X=nzv16(0x5B01);
LDC20: if ((read8(X) & 0x40) == 0) goto LDC3E;
LDC24: write8(0x0017,nzv8(read8(0x0017) & 0xBF));
LDC27: sub8(A,read8(0x4E41));
LDC2A: if (!C) goto LDC3E;
LDC2C: A=nzv8(read8(0x021D));
LDC2F: sub8(A,read8(0x4E42));
LDC32: if (!C && !Z) goto LDC43;
LDC34: sub8(B,read8(0x4E47));
LDC37: if (!C && !Z) goto LDC3E;
LDC39: write8(0x021D,inc8(read8(0x021D)));
LDC3C: goto LDC46;
LDC3E: clear_memory8(0x021D);
LDC41: goto LDC46;
LDC43: write8(0x0017,nzv8(read8(0x0017) | 0x40));
LDC46: X=nzv16(0x5B01);
LDC49: if ((read8(X) & 0x10) == 0) goto LDC6A;
LDC4D: write8(0x0017,nzv8(read8(0x0017) & 0xEF));
LDC50: A=nzv8(read8(0x0230));
LDC53: sub8(A,read8(0x4E49));
LDC56: if (C) goto LDC6A;
LDC58: A=nzv8(read8(0x021E));
LDC5B: sub8(A,read8(0x4E4A));
LDC5E: if (!C && !Z) goto LDC6F;
LDC60: sub8(B,read8(0x4E47));
LDC63: if (C || Z) goto LDC6A;
LDC65: write8(0x021E,inc8(read8(0x021E)));
LDC68: goto LDC72;
LDC6A: clear_memory8(0x021E);
LDC6D: goto LDC72;
LDC6F: write8(0x0017,nzv8(read8(0x0017) | 0x10));
LDC72: A=nzv8(read8(0x0230));
LDC75: X=nzv16(0xFE45);
LDC78: call_resident(0xF4C1,0xDC7B);
LDC7B: write8(0x0855,nzv8(A));
LDC7E: if ((read8(0x0017) & 0x50) == 0) goto LDC85;
LDC82: A=nzv8(read8(0x4E48));
LDC85: write8(0x022F,nzv8(A));
LDC88: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * DBFB  CE 30 00  LDX
 * DBFE  0F  SEI
 * DBFF  86 04  LDAA
 * DC01  BD F2 75  JSR
 * DC04  86 01  LDAA
 * DC06  BD F2 5F  JSR
 * DC09  0E  CLI
 * DC0A  A6 34  LDAA
 * DC0C  43  COMA
 * DC0D  B7 02 30  STAA
 * DC10  DE FD  LDX
 * DC12  BC 4E 45  CPX
 * DC15  23 5B  BLS
 * DC17  F6 02 84  LDAB
 * DC1A  B6 02 30  LDAA
 * DC1D  CE 5B 01  LDX
 * DC20  1F 00 40 1A  BRCLR
 * DC24  15 17 40  BCLR
 * DC27  B1 4E 41  CMPA
 * DC2A  24 12  BCC
 * DC2C  B6 02 1D  LDAA
 * DC2F  B1 4E 42  CMPA
 * DC32  22 0F  BHI
 * DC34  F1 4E 47  CMPB
 * DC37  22 05  BHI
 * DC39  7C 02 1D  INC
 * DC3C  20 08  BRA
 * DC3E  7F 02 1D  CLR
 * DC41  20 03  BRA
 * DC43  14 17 40  BSET
 * DC46  CE 5B 01  LDX
 * DC49  1F 00 10 1D  BRCLR
 * DC4D  15 17 10  BCLR
 * DC50  B6 02 30  LDAA
 * DC53  B1 4E 49  CMPA
 * DC56  25 12  BCS
 * DC58  B6 02 1E  LDAA
 * DC5B  B1 4E 4A  CMPA
 * DC5E  22 0F  BHI
 * DC60  F1 4E 47  CMPB
 * DC63  23 05  BLS
 * DC65  7C 02 1E  INC
 * DC68  20 08  BRA
 * DC6A  7F 02 1E  CLR
 * DC6D  20 03  BRA
 * DC6F  14 17 10  BSET
 * DC72  B6 02 30  LDAA
 * DC75  CE FE 45  LDX
 * DC78  BD F4 C1  JSR
 * DC7B  B7 08 55  STAA
 * DC7E  13 17 50 03  BRCLR
 * DC82  B6 4E 48  LDAA
 * DC85  B7 02 2F  STAA
 * DC88  39  RTS
 */
