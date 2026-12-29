/* BMHM $31 — 92F1..93C4;86 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_restore.c
 * Finding: Snapshot growth uses alternate calibrated fallback only on carry; word restore clears fraction only when grown snapshot exceeds old high byte. ROM 4E8F is BITA against live RAM 0008. TPA/TAP preserve one coolant comparison across four unrolled additions; each selected gain read is fresh. Overflow writes fraction FF before high byte only for 02A0 and 02AA integral cells, not snapshots. Legacy stable transaction order largely agrees.
 * Open scope: TAP/IRQ interleavings, memory owners and live bus replay
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state iac_restore_92F1()
{
    if(read8(0x0009)&0x10) { // 92F1
        A=nzv8(read8(0x02A9)); B=clear8(); A=add8(A,read8(0x5098),0);
        if(C) A=nzv8(read8(0x50C3)); // 92F5..92FE
        store8_nzv(0x02A9,A); compare8(A,read8(0x02A7));
        if(!(C||Z)) write16(0x02A7,nzv16(D)); // 9301..9309
        write8(0x0009,nzv8(read8(0x0009)&0xEF)); // 930C
    }
    if(read8(0x0009)&0x20) { // 930F
        B=clear8(); A=nzv8(read8(0x02AC)); A=add8(A,read8(0x5099),0);
        if(C) A=nzv8(read8(0x50C4)); // 9313..931C
        store8_nzv(0x02AC,A); compare8(A,read8(0x02AA));
        if(!(C||Z)) write16(0x02AA,nzv16(D)); // 931F..9327
        write8(0x0009,nzv8(read8(0x0009)&0xDF)); // 932A
    }
    B=nzv8(read8(0x4E90)); (void)nzv8(B&1); // 932D/9330
    if(!Z) { A=nzv8(read8(0x029F)); store8_nzv(0x029D,A);
        A=nzv8(read8(0x02A9)); store8_nzv(0x02A7,A); } // 9332..933D
    A=nzv8(read8(0x4E8F)); (void)nzv8(A&read8(0x0008)); // 9340/9343
    if(!Z) { // 9345
        A=nzv8(read8(0x0006)); compare8(A,read8(0x4EB5)); A=CCR; // 9347..934C
        B=nzv8(read8(0x029D)); tap_ccr(A); // 934D/9350
        if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0);
        if(C) { B=nzv8(0xFF); store8_nzv(0x02A1,B); } // 9351..9361
        store8_nzv(0x02A0,B); // 9364
        B=nzv8(read8(0x029F)); tap_ccr(A); // 9367/936A
        if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0);
        if(C) B=nzv8(0xFF); store8_nzv(0x02A2,B); // 936B..937B
        B=nzv8(read8(0x02A7)); tap_ccr(A); // 937E/9381
        if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0);
        if(C) { B=nzv8(0xFF); store8_nzv(0x02AB,B); } // 9382..9392
        store8_nzv(0x02AA,B); // 9395
        B=nzv8(read8(0x02A9)); tap_ccr(A); // 9398/939B
        if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0);
        if(C) B=nzv8(0xFF); store8_nzv(0x02AC,B); // 939C..93AC
        // 93AF BRA 93C4
    } else {
        B=nzv8(read8(0x4E90)); (void)nzv8(B&1); // 93B1/93B4
        if(!Z) { A=nzv8(read8(0x02A2)); store8_nzv(0x02A0,A);
            A=nzv8(read8(0x02AC)); store8_nzv(0x02AA,A); } // 93B6..93C1
    }
    PC=pull16(); transfer(PC); // 93C4
}

/* Exact reviewed PC/byte anchors:
 * 92F1  13 09 10 1A  BRCLR
 * 92F5  B6 02 A9  LDAA
 * 92F8  5F  CLRB
 * 92F9  BB 50 98  ADDA
 * 92FC  24 03  BCC
 * 92FE  B6 50 C3  LDAA
 * 9301  B7 02 A9  STAA
 * 9304  B1 02 A7  CMPA
 * 9307  23 03  BLS
 * 9309  FD 02 A7  STD
 * 930C  15 09 10  BCLR
 * 930F  13 09 20 1A  BRCLR
 * 9313  5F  CLRB
 * 9314  B6 02 AC  LDAA
 * 9317  BB 50 99  ADDA
 * 931A  24 03  BCC
 * 931C  B6 50 C4  LDAA
 * 931F  B7 02 AC  STAA
 * 9322  B1 02 AA  CMPA
 * 9325  23 03  BLS
 * 9327  FD 02 AA  STD
 * 932A  15 09 20  BCLR
 * 932D  F6 4E 90  LDAB
 * 9330  C5 01  BITB
 * 9332  27 0C  BEQ
 * 9334  B6 02 9F  LDAA
 * 9337  B7 02 9D  STAA
 * 933A  B6 02 A9  LDAA
 * 933D  B7 02 A7  STAA
 * 9340  B6 4E 8F  LDAA
 * 9343  95 08  BITA
 * 9345  27 6A  BEQ
 * 9347  96 06  LDAA
 * 9349  B1 4E B5  CMPA
 * 934C  07  TPA
 * 934D  F6 02 9D  LDAB
 * 9350  06  TAP
 * 9351  25 07  BCS
 * 9353  FB 4E B3  ADDB
 * 9356  25 07  BCS
 * 9358  20 0A  BRA
 * 935A  FB 4E B4  ADDB
 * 935D  24 05  BCC
 * 935F  C6 FF  LDAB
 * 9361  F7 02 A1  STAB
 * 9364  F7 02 A0  STAB
 * 9367  F6 02 9F  LDAB
 * 936A  06  TAP
 * 936B  25 07  BCS
 * 936D  FB 4E B3  ADDB
 * 9370  25 07  BCS
 * 9372  20 07  BRA
 * 9374  FB 4E B4  ADDB
 * 9377  24 02  BCC
 * 9379  C6 FF  LDAB
 * 937B  F7 02 A2  STAB
 * 937E  F6 02 A7  LDAB
 * 9381  06  TAP
 * 9382  25 07  BCS
 * 9384  FB 4E B3  ADDB
 * 9387  25 07  BCS
 * 9389  20 0A  BRA
 * 938B  FB 4E B4  ADDB
 * 938E  24 05  BCC
 * 9390  C6 FF  LDAB
 * 9392  F7 02 AB  STAB
 * 9395  F7 02 AA  STAB
 * 9398  F6 02 A9  LDAB
 * 939B  06  TAP
 * 939C  25 07  BCS
 * 939E  FB 4E B3  ADDB
 * 93A1  25 07  BCS
 * 93A3  20 07  BRA
 * 93A5  FB 4E B4  ADDB
 * 93A8  24 02  BCC
 * 93AA  C6 FF  LDAB
 * 93AC  F7 02 AC  STAB
 * 93AF  20 13  BRA
 * 93B1  F6 4E 90  LDAB
 * 93B4  C5 01  BITB
 * 93B6  27 0C  BEQ
 * 93B8  B6 02 A2  LDAA
 * 93BB  B7 02 A0  STAA
 * 93BE  B6 02 AC  LDAA
 * 93C1  B7 02 AA  STAA
 * 93C4  39  RTS
 */
