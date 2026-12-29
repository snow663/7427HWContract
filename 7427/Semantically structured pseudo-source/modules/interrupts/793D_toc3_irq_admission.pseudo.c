/* BMHM $31 — TOC3 handler prefix, $793D–$7988.
 * Entry uses the hardware IRQ frame, or the previously stacked WAI frame.
 * This scope ends at factory diversion, dispatcher handoff, or busy RTI.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state toc3_irq_admission_793D() {
    // Advance the prior compare and issue the write-one acknowledgment.
L793D: D=nzv16(read16(0x301A));
L7940: D=add16(D,0x0333);
L7943: write16(0x301A,nzv16(D));
L7946: A=nzv8(0x20);
L7948: write8(0x3023,nzv8(A));
L794B: write8(0x0000,nzv8(read8(0x0000) | 0x01));
L794E: if (!(read8(0x0044) & 0x01)) goto L7958;
L7952: write8(0x0002,inc8(read8(0x0002)));
L7955: transfer(0xFA5B);

    // Test the snapshot of SP plus one, with room for an additional IRQ frame
    // required when busy is already set. PSHX/PULX touch the live stack.
L7958: cli_with_admission_rule();
L7959: X=u16(SP+1);
L795A: push16(X);
L795B: X=pull16();
L795C: if (read8(0x004F) & 0x04) goto L7967;
L7960: sub16(X,0x03F7);
L7963: if (C || Z) goto L796C;
L7965: goto L7971;
L7967: sub16(X,0x03EE);
L796A: if (!C && !Z) goto L7971;
L796C: sub16(X,0x03B0);
L796F: if (!C) goto L797A;
L7971: write8(0x003A,nzv8(read8(0x003A) | 0x08));
L7974: write8(0x004F,nzv8(read8(0x004F) & 0xFB));
L7977: SP=nzv16(0x03F6);

    // The post-service busy read determines the handoff or return.
L797A: call_resident(0x7B6D,0x797D);
L797D: if (!(read8(0x004F) & 0x04)) transfer(0x7989);
L7981: A=nzv8(read8(0x0002));
L7983: write8(0x0003,nzv8(A));
L7985: write8(0x003A,nzv8(read8(0x003A) | 0x20));
L7988: rti_restore_frame();
}

/* Exact reviewed PC/byte anchors:
 * 793D  FC 30 1A  LDD
 * 7940  C3 03 33  ADDD
 * 7943  FD 30 1A  STD
 * 7946  86 20  LDAA
 * 7948  B7 30 23  STAA
 * 794B  14 00 01  BSET
 * 794E  13 44 01 06  BRCLR
 * 7952  7C 00 02  INC
 * 7955  7E FA 5B  JMP
 * 7958  0E  CLI
 * 7959  30  TSX
 * 795A  3C  PSHX
 * 795B  38  PULX
 * 795C  12 4F 04 07  BRSET
 * 7960  8C 03 F7  CPX
 * 7963  23 07  BLS
 * 7965  20 0A  BRA
 * 7967  8C 03 EE  CPX
 * 796A  22 05  BHI
 * 796C  8C 03 B0  CPX
 * 796F  24 09  BCC
 * 7971  14 3A 08  BSET
 * 7974  15 4F 04  BCLR
 * 7977  8E 03 F6  LDS
 * 797A  BD 7B 6D  JSR
 * 797D  13 4F 04 08  BRCLR
 * 7981  96 02  LDAA
 * 7983  97 03  STAA
 * 7985  14 3A 20  BSET
 * 7988  3B  RTI
 */
