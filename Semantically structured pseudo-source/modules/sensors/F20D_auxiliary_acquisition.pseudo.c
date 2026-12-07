/* BMHM $31 — F20D..F243;24 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/adc_auxiliary.c;pseudo-source/src/drivers/adc_mux.c;pseudo-source/src/drivers/adc_convert.c
 * Finding: Legacy mux7/6/1 acquisition and publication order match. Restore exact X base, JSR versus BSR call forms, raw stores 082D,01A1,082F,00A5,00A7 and shared RTS tail at F25E. No mask mutation in this body; timeout still samples.
 * Open scope: RAM alias semantics, ADC peripheral response and caller mask histories; shared tail represented in F245 module
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state adc_auxiliary_F20D()
{
    X=nzv16(0x3000); A=nzv8(7); // F20D/F210
    call_resident(0xF275,0xF215); // F212 JSR
    A=nzv8(1); call_resident(0xF25F,0xF21A); // F215/F217 JSR
    A=nzv8(read8(X+0x34)); write8(0x082D,nzv8(A)); // F21A/F21C
    A=nzv8(6); call_resident(0xF275,0xF224); // F21F/F221 JSR
    A=nzv8(1); call_resident(0xF25F,0xF229); // F224/F226 JSR
    A=nzv8(read8(X+0x34)); write8(0x01A1,nzv8(A)); // F229/F22B
    A=nzv8(1); bsr_resident(0xF275,0xF232); // F22E/F230 BSR
    A=nzv8(0x11); bsr_resident(0xF25F,0xF236); // F232/F234 BSR
    A=nzv8(read8(X+0x32)); write8(0x082F,nzv8(A)); // F236/F238
    A=nzv8(read8(X+0x33)); write8(0x00A5,nzv8(A)); // F23B/F23D
    A=nzv8(read8(X+0x34)); write8(0x00A7,nzv8(A)); // F23F/F241
    transfer(0xF25E); // F243 BRA to shared RTS, no additional call frame
}

/* Exact reviewed PC/byte anchors:
 * F20D  CE 30 00  LDX
 * F210  86 07  LDAA
 * F212  BD F2 75  JSR
 * F215  86 01  LDAA
 * F217  BD F2 5F  JSR
 * F21A  A6 34  LDAA
 * F21C  B7 08 2D  STAA
 * F21F  86 06  LDAA
 * F221  BD F2 75  JSR
 * F224  86 01  LDAA
 * F226  BD F2 5F  JSR
 * F229  A6 34  LDAA
 * F22B  B7 01 A1  STAA
 * F22E  86 01  LDAA
 * F230  8D 43  BSR
 * F232  86 11  LDAA
 * F234  8D 29  BSR
 * F236  A6 32  LDAA
 * F238  B7 08 2F  STAA
 * F23B  A6 33  LDAA
 * F23D  97 A5  STAA
 * F23F  A6 34  LDAA
 * F241  97 A7  STAA
 * F243  20 19  BRA
 */
