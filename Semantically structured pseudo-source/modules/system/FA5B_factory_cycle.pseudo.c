/* BMHM $31 — $FA5B–$FA82.
 * Replace SP and qualify two ADC channels in order. A rejected sample takes the native SWI trap.
 * swi_stack_and_vector stacks the resume PC and pre-SWI frame, sets I, and loads the vector word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_cycle_FA5B() {
LFA5B: SP=nzv16(0x03FF);
LFA5E: A=nzv8(0x01);
LFA60: X=nzv16(0x3000);
LFA63: call_resident(0xF275,0xFA66);
LFA66: A=nzv8(0x01);
LFA68: call_resident(0xF25F,0xFA6B);
LFA6B: A=nzv8(read8(0x3031));
LFA6E: sub8(A,0x64);
LFA70: if (!C) goto LFA82;
LFA72: sub8(A,0x28);
LFA74: if (C) goto LFA82;
LFA76: A=nzv8(0x03);
LFA78: call_resident(0xF25F,0xFA7B);
LFA7B: A=nzv8(read8(0x3031));
LFA7E: sub8(A,0x1A);
LFA80: if (!C && !Z) transfer(0xFA83);
LFA82: swi_stack_and_vector(0xFA83,0xFFF6);
}

/* Exact reviewed PC/byte anchors:
 * FA5B  8E 03 FF  LDS
 * FA5E  86 01  LDAA
 * FA60  CE 30 00  LDX
 * FA63  BD F2 75  JSR
 * FA66  86 01  LDAA
 * FA68  BD F2 5F  JSR
 * FA6B  B6 30 31  LDAA
 * FA6E  81 64  CMPA
 * FA70  24 10  BCC
 * FA72  81 28  CMPA
 * FA74  25 0C  BCS
 * FA76  86 03  LDAA
 * FA78  BD F2 5F  JSR
 * FA7B  B6 30 31  LDAA
 * FA7E  81 1A  CMPA
 * FA80  22 01  BHI
 * FA82  3F  SWI
 */
