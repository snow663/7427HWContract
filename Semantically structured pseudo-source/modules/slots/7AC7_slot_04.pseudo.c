/* BMHM $31 — $7AC7–$7B02.
 * Run common diagnostics, reread phase and select the input group. Preserve unrelated load-status bits.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_04_7AC7() {
L7AC7: call_resident(0xC8B1,0x7ACA);
L7ACA: if ((read8(0x0002) & 0x10) == 0) goto L7AE2;
L7ACE: call_resident(0xB9EE,0x7AD1);
L7AD1: call_resident(0xB99F,0x7AD4);
L7AD4: call_resident(0xEAB1,0x7AD7);
L7AD7: call_resident(0xEAE4,0x7ADA);
L7ADA: call_resident(0xC8D6,0x7ADD);
L7ADD: call_resident(0xC8FD,0x7AE0);
L7AE0: goto L7AF1;
L7AE2: call_resident(0xE75F,0x7AE5);
L7AE5: call_resident(0xE793,0x7AE8);
L7AE8: call_resident(0xC96A,0x7AEB);
L7AEB: call_resident(0xC9C0,0x7AEE);
L7AEE: call_resident(0xC9F7,0x7AF1);
L7AF1: write8(0x006F,nzv8(read8(0x006F) & 0xDB));
L7AF4: if ((read8(0x0016) & 0x01) == 0) goto L7AFB;
L7AF8: write8(0x006F,nzv8(read8(0x006F) | 0x04));
L7AFB: if ((read8(0x0017) & 0x80) == 0) goto L7B02;
L7AFF: write8(0x006F,nzv8(read8(0x006F) | 0x20));
L7B02: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7AC7  BD C8 B1  JSR
 * 7ACA  13 02 10 14  BRCLR
 * 7ACE  BD B9 EE  JSR
 * 7AD1  BD B9 9F  JSR
 * 7AD4  BD EA B1  JSR
 * 7AD7  BD EA E4  JSR
 * 7ADA  BD C8 D6  JSR
 * 7ADD  BD C8 FD  JSR
 * 7AE0  20 0F  BRA
 * 7AE2  BD E7 5F  JSR
 * 7AE5  BD E7 93  JSR
 * 7AE8  BD C9 6A  JSR
 * 7AEB  BD C9 C0  JSR
 * 7AEE  BD C9 F7  JSR
 * 7AF1  15 6F 24  BCLR
 * 7AF4  13 16 01 03  BRCLR
 * 7AF8  14 6F 04  BSET
 * 7AFB  13 17 80 03  BRCLR
 * 7AFF  14 6F 20  BSET
 * 7B02  39  RTS
 */
