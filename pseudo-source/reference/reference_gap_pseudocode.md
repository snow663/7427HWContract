# Rooted instruction reference-gap pseudo-source

Frozen baseline 5acbd852: 456 PCs, 29 contiguous groups. Machine-state C-like reference, not compilable replacement firmware. Existing C is retained. Each statement explicitly accounts for one previously unreferenced decoded PC. No new semantic certificate is awarded.

## Notation

A/B are 8-bit; D aliases A:B; X/Y/SP/PC are 16-bit. u8/u16 truncate. read8/16 and write8/16 are ordered bus accesses; words are big-endian. nzv8/16 truncate, set N/Z, clear V; add8 sets H/N/Z/V/C (optional carry input); sub8/16 set N/Z/V/C (borrow); inc8 sets N/Z/V on old 0x7F overflow and preserves C. bit returns 0 or 1. Unmentioned flags unchanged. Branches preserve flags. push8 writes at SP then decrements; pull8 increments then reads; push16 pushes low then high, pull16 pulls high then low. RTI pulls CCR,B,A,X,Y,PC in order, respecting X-mask restriction. CLI interrupt admission is symbolic. FDIV normal case: X=floor((oldD<<16)/oldX), D=remainder, Z=(X==0), C=V=0; if oldX==0 or oldD>=oldX, X=FFFF, D is indeterminate, Z=0, V=(oldD>=oldX), C=(oldX==0); other flags unchanged. This follows the manual-derived tests/audit/test_hc11_isa.py contract, not the simulator's chosen exceptional remainder. Labels outside a block refer to resident code, fallthrough to next decoded PC. Call return and hardware timing remain separate review obligations.

## $74D1–$74D1 (1)

C context: `src/system/background_pass.c`. Foreground wake resumes at 746C; host returns a wait boundary.

```c
L74D1: goto L746C; // ROM 20 99: BRA $746C
```

## $7B56–$7B59 (2)

C context: `src/slots/slot_0e.c`. Named refresh-late flag represents 0004.2.

```c
L7B56: write8(0x04, nzv8(read8(0x04) | 0x04)); // ROM 14 04 04: BSET $04,#$04
L7B59: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $9240–$924F (8)

C context: `src/idle/iac_boot.c` for 9240..9246; `src/idle/iac_error.c` for 9247..924F. First helper inlines sys_update(004C,0,10); second represents the input-shadow predicate with an inverted carry return. Literal X and carry effects retained here.

```c
L9240: X = nzv16(0x004C); // ROM CE 00 4C: LDX #$004C
L9243: write8(u16(X + 0x00), nzv8(read8(u16(X + 0x00)) | 0x10)); // ROM 1C 00 10: BSET $00,X,#$10
L9246: PC = pull16(); transfer(PC); // ROM 39: RTS 
L9247: if ((read8(0x4D) & 0x80) == 0x80) goto L924E; // ROM 12 4D 80 03: BRSET $4D,#$80,$924E
L924B: C = 1; // ROM 0D: SEC 
L924C: goto L924F; // ROM 20 01: BRA $924F
L924E: C = 0; // ROM 0C: CLC 
L924F: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $B9A2–$B9ED (35)

C context: `src/transmission/transmission_adaptive_restore.c`, `src/transmission/adaptive_cells_internal.h`. Adaptive restore: three banks, seventeen cells, checksum and mask/write order.

```c
LB9A2: (void)nzv8(B & 0x80); // ROM C5 80: BITB #$80
LB9A4: if (Z) goto LB9ED; // ROM 27 47: BEQ $B9ED
LB9A6: B = nzv8(B & 0x7F); // ROM C4 7F: ANDB #$7F
LB9A8: write8(0x011A, nzv8(B)); // ROM F7 01 1A: STAB $011A
LB9AB: B = 0; N = V = C = 0; Z = 1; // ROM 5F: CLRB 
LB9AC: write8(0x014A, nzv8(B)); // ROM F7 01 4A: STAB $014A
LB9AF: B = nzv8(read8(0x014A)); // ROM F6 01 4A: LDAB $014A
LB9B2: (void)sub8(B, 0x03); // ROM C1 03: CMPB #$03
LB9B4: if (Z) goto LB9ED; // ROM 27 37: BEQ $B9ED
LB9B6: X = nzv16(0xBC65); // ROM CE BC 65: LDX #$BC65
LB9B9: Y = nzv16(0xBA32); // ROM 18 CE BA 32: LDY #$BA32
LB9BD: C = bit(B,7); B = u8(B << 1); N = bit(B,7); Z = (B == 0); V = N ^ C; // ROM 58: ASLB 
LB9BE: X = u16(X + B); // ROM 3A: ABX 
LB9BF: Y = u16(Y + B); // ROM 18 3A: ABY 
LB9C1: X = nzv16(read16(u16(X + 0x00))); // ROM EE 00: LDX $00,X
LB9C3: Y = nzv16(read16(u16(Y + 0x00))); // ROM 18 EE 00: LDY $00,Y
LB9C6: (void)read8(0x014B); write8(0x014B, 0); N = V = C = 0; Z = 1; // ROM 7F 01 4B: CLR $014B
LB9C9: B = nzv8(read8(0x014B)); // ROM F6 01 4B: LDAB $014B
LB9CC: (void)sub8(B, 0x11); // ROM C1 11: CMPB #$11
LB9CE: if (!C) goto LB9E8; // ROM 24 18: BCC $B9E8
LB9D0: A = nzv8(read8(0x032B)); // ROM B6 03 2B: LDAA $032B
LB9D3: A = add8(A, read8(u16(X + 0x00))); // ROM AB 00: ADDA $00,X
LB9D5: B = nzv8(read8(u16(Y + 0x00))); // ROM 18 E6 00: LDAB $00,Y
LB9D8: I = 1; // ROM 0F: SEI 
LB9D9: write8(u16(X + 0x00), nzv8(B)); // ROM E7 00: STAB $00,X
LB9DB: A = sub8(A, B); // ROM 10: SBA 
LB9DC: write8(0x032B, nzv8(A)); // ROM B7 03 2B: STAA $032B
LB9DF: I = 0; apply_CLI_interrupt_admission_rule(); // ROM 0E: CLI 
LB9E0: write8(0x014B, inc8(read8(0x014B))); // ROM 7C 01 4B: INC $014B
LB9E3: X = u16(X + 1); Z = (X == 0); // ROM 08: INX 
LB9E4: Y = u16(Y + 1); Z = (Y == 0); // ROM 18 08: INY 
LB9E6: goto LB9C9; // ROM 20 E1: BRA $B9C9
LB9E8: write8(0x014A, inc8(read8(0x014A))); // ROM 7C 01 4A: INC $014A
LB9EB: goto LB9AF; // ROM 20 C2: BRA $B9AF
LB9ED: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $B9F1–$BA31 (31)

C context: `src/transmission/transmission_adaptive_reset.c`, `src/transmission/adaptive_cells_internal.h`. Adaptive reset: neutral 80, checksum and mask/write order.

```c
LB9F1: (void)nzv8(B & 0x40); // ROM C5 40: BITB #$40
LB9F3: if (Z) goto LBA31; // ROM 27 3C: BEQ $BA31
LB9F5: B = nzv8(B & 0xBF); // ROM C4 BF: ANDB #$BF
LB9F7: write8(0x011A, nzv8(B)); // ROM F7 01 1A: STAB $011A
LB9FA: B = 0; N = V = C = 0; Z = 1; // ROM 5F: CLRB 
LB9FB: write8(0x014A, nzv8(B)); // ROM F7 01 4A: STAB $014A
LB9FE: B = nzv8(read8(0x014A)); // ROM F6 01 4A: LDAB $014A
LBA01: (void)sub8(B, 0x03); // ROM C1 03: CMPB #$03
LBA03: if (Z) goto LBA31; // ROM 27 2C: BEQ $BA31
LBA05: X = nzv16(0xBC65); // ROM CE BC 65: LDX #$BC65
LBA08: C = bit(B,7); B = u8(B << 1); N = bit(B,7); Z = (B == 0); V = N ^ C; // ROM 58: ASLB 
LBA09: X = u16(X + B); // ROM 3A: ABX 
LBA0A: X = nzv16(read16(u16(X + 0x00))); // ROM EE 00: LDX $00,X
LBA0C: (void)read8(0x014B); write8(0x014B, 0); N = V = C = 0; Z = 1; // ROM 7F 01 4B: CLR $014B
LBA0F: A = nzv8(0x80); // ROM 86 80: LDAA #$80
LBA11: B = nzv8(read8(0x014B)); // ROM F6 01 4B: LDAB $014B
LBA14: (void)sub8(B, 0x11); // ROM C1 11: CMPB #$11
LBA16: if (!C) goto LBA2C; // ROM 24 14: BCC $BA2C
LBA18: B = nzv8(read8(0x032B)); // ROM F6 03 2B: LDAB $032B
LBA1B: B = add8(B, read8(u16(X + 0x00))); // ROM EB 00: ADDB $00,X
LBA1D: B = sub8(B, 0x80); // ROM C0 80: SUBB #$80
LBA1F: I = 1; // ROM 0F: SEI 
LBA20: write8(u16(X + 0x00), nzv8(A)); // ROM A7 00: STAA $00,X
LBA22: write8(0x032B, nzv8(B)); // ROM F7 03 2B: STAB $032B
LBA25: I = 0; apply_CLI_interrupt_admission_rule(); // ROM 0E: CLI 
LBA26: write8(0x014B, inc8(read8(0x014B))); // ROM 7C 01 4B: INC $014B
LBA29: X = u16(X + 1); Z = (X == 0); // ROM 08: INX 
LBA2A: goto LBA11; // ROM 20 E5: BRA $BA11
LBA2C: write8(0x014A, inc8(read8(0x014A))); // ROM 7C 01 4A: INC $014A
LBA2F: goto LB9FE; // ROM 20 CD: BRA $B9FE
LBA31: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $C8B4–$C8D5 (12)

C context: `src/service/diagnostic_slot_04.c`. Ordered diagnostic calls; fixed RTS calls preserved.

```c
LC8B4: push16(0xC8B7); goto LEE60; /* resume at LC8B7 if callee returns */ // ROM BD EE 60: JSR $EE60
LC8B7: push16(0xC8BA); goto LED3F; /* resume at LC8BA if callee returns */ // ROM BD ED 3F: JSR $ED3F
LC8BA: push16(0xC8BD); goto LED80; /* resume at LC8BD if callee returns */ // ROM BD ED 80: JSR $ED80
LC8BD: push16(0xC8C0); goto LEDC1; /* resume at LC8C0 if callee returns */ // ROM BD ED C1: JSR $EDC1
LC8C0: push16(0xC8C3); goto LEA40; /* resume at LC8C3 if callee returns */ // ROM BD EA 40: JSR $EA40
LC8C3: push16(0xC8C6); goto LEA7C; /* resume at LC8C6 if callee returns */ // ROM BD EA 7C: JSR $EA7C
LC8C6: push16(0xC8C9); goto LEC79; /* resume at LC8C9 if callee returns */ // ROM BD EC 79: JSR $EC79
LC8C9: push16(0xC8CC); goto LEB17; /* resume at LC8CC if callee returns */ // ROM BD EB 17: JSR $EB17
LC8CC: push16(0xC8CF); goto LEB18; /* resume at LC8CF if callee returns */ // ROM BD EB 18: JSR $EB18
LC8CF: push16(0xC8D2); goto LEB19; /* resume at LC8D2 if callee returns */ // ROM BD EB 19: JSR $EB19
LC8D2: push16(0xC8D5); goto LEB4D; /* resume at LC8D5 if callee returns */ // ROM BD EB 4D: JSR $EB4D
LC8D5: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $C8D8–$C8FC (16)

C context: `src/transmission/transmission_temperature_input.c`, `src/sensors/temperature_internal.h`. Range selection and table lookup with hysteresis.

```c
LC8D8: X = nzv16(0xFC45); // ROM CE FC 45: LDX #$FC45
LC8DB: if ((read8(0x43) & 0x80) == 0x80) goto LC8E6; // ROM 12 43 80 07: BRSET $43,#$80,$C8E6
LC8DF: if ((read8(0x4E) & 0x02) == 0x02) goto LC8E6; // ROM 12 4E 02 03: BRSET $4E,#$02,$C8E6
LC8E3: X = nzv16(0xFD45); // ROM CE FD 45: LDX #$FD45
LC8E6: B = nzv8(A); // ROM 16: TAB 
LC8E7: X = u16(X + B); // ROM 3A: ABX 
LC8E8: A = nzv8(read8(u16(X + 0x00))); // ROM A6 00: LDAA $00,X
LC8EA: (void)sub8(A, 0x78); // ROM 81 78: CMPA #$78
LC8EC: if (!C && !Z) goto LC8F7; // ROM 22 09: BHI $C8F7
LC8EE: (void)sub8(A, 0x6A); // ROM 81 6A: CMPA #$6A
LC8F0: if (!C && !Z) goto LC8FA; // ROM 22 08: BHI $C8FA
LC8F2: write8(0x4E, nzv8(read8(0x4E) | 0x02)); // ROM 14 4E 02: BSET $4E,#$02
LC8F5: goto LC8FA; // ROM 20 03: BRA $C8FA
LC8F7: write8(0x4E, nzv8(read8(0x4E) & ~ 0x02)); // ROM 15 4E 02: BCLR $4E,#$02
LC8FA: write8(0xB4, nzv8(A)); // ROM 97 B4: STAA $B4
LC8FC: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $C900–$C969 (44)

C context: `src/transmission/transmission_temperature_filter.c`, `src/sensors/temperature_internal.h`. Fallback, lag filter, temperature flags and fractional cold weight.

```c
LC900: A = nzv8(read8(0xB4)); // ROM 96 B4: LDAA $B4
LC902: if ((read8(u16(X + 0x30)) & 0x40) == 0) goto LC90A; // ROM 1F 30 40 04: BRCLR $30,X,#$40,$C90A
LC906: if ((read8(0x1B) & 0x40) == 0x40) goto LC912; // ROM 12 1B 40 08: BRSET $1B,#$40,$C912
LC90A: if ((read8(u16(X + 0x30)) & 0x20) == 0) goto LC914; // ROM 1F 30 20 06: BRCLR $30,X,#$20,$C914
LC90E: if ((read8(0x1B) & 0x20) == 0) goto LC914; // ROM 13 1B 20 02: BRCLR $1B,#$20,$C914
LC912: A = nzv8(read8(u16(X + 0x6A))); // ROM A6 6A: LDAA $6A,X
LC914: B = nzv8(0x80); // ROM C6 80: LDAB #$80
LC916: X = nzv16(read16(0xB5)); // ROM DE B5: LDX $B5
LC918: Y = nzv16(0x5D0B); // ROM 18 CE 5D 0B: LDY #$5D0B
LC91C: push16(0xC91F); goto LF436; /* resume at LC91F if callee returns */ // ROM BD F4 36: JSR $F436
LC91F: write16(0xB5, nzv16(D)); // ROM DD B5: STD $B5
LC921: B = nzv8(read8(0x6ABB)); // ROM F6 6A BB: LDAB $6ABB
LC924: if ((read8(0x87) & 0x02) == 0x02) goto LC92B; // ROM 12 87 02 03: BRSET $87,#$02,$C92B
LC928: B = nzv8(read8(0x6ABA)); // ROM F6 6A BA: LDAB $6ABA
LC92B: write8(0x87, nzv8(read8(0x87) & ~ 0x02)); // ROM 15 87 02: BCLR $87,#$02
LC92E: (void)sub8(A, B); // ROM 11: CBA 
LC92F: if (C) goto LC934; // ROM 25 03: BCS $C934
LC931: write8(0x87, nzv8(read8(0x87) | 0x02)); // ROM 14 87 02: BSET $87,#$02
LC934: B = nzv8(read8(0x00A9)); // ROM F6 00 A9: LDAB $00A9
LC937: (void)sub8(B, read8(0x5D34)); // ROM F1 5D 34: CMPB $5D34
LC93A: if (!C) goto LC93F; // ROM 24 03: BCC $C93F
LC93C: write8(0x87, nzv8(read8(0x87) | 0x01)); // ROM 14 87 01: BSET $87,#$01
LC93F: (void)sub8(B, read8(0x5D35)); // ROM F1 5D 35: CMPB $5D35
LC942: if (C || Z) goto LC947; // ROM 23 03: BLS $C947
LC944: write8(0x87, nzv8(read8(0x87) & ~ 0x01)); // ROM 15 87 01: BCLR $87,#$01
LC947: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LC948: (void)sub8(B, read8(0x5D36)); // ROM F1 5D 36: CMPB $5D36
LC94B: if (!C && !Z) goto LC950; // ROM 22 03: BHI $C950
LC94D: A = nzv8(~A); C = 1; // ROM 43: COMA 
LC94E: goto LC967; // ROM 20 17: BRA $C967
LC950: (void)sub8(B, read8(0x5D37)); // ROM F1 5D 37: CMPB $5D37
LC953: if (!C) goto LC967; // ROM 24 12: BCC $C967
LC955: A = nzv8(read8(0x5D37)); // ROM B6 5D 37: LDAA $5D37
LC958: A = sub8(A, read8(0x5D36)); // ROM B0 5D 36: SUBA $5D36
LC95B: B = 0; N = V = C = 0; Z = 1; // ROM 5F: CLRB 
LC95C: swap(D, X); // ROM 8F: XGDX 
LC95D: A = nzv8(read8(0x00A9)); // ROM B6 00 A9: LDAA $00A9
LC960: A = sub8(A, read8(0x5D36)); // ROM B0 5D 36: SUBA $5D36
LC963: B = 0; N = V = C = 0; Z = 1; // ROM 5F: CLRB 
LC964: fractional_divide_D_by_X(); /* overflow or zero divisor: X=FFFF, D indeterminate, Z=0, V=(oldD>=oldX), C=(oldX==0) */ // ROM 03: FDIV 
LC965: swap(D, X); // ROM 8F: XGDX 
LC966: A = nzv8(~A); C = 1; // ROM 43: COMA 
LC967: write8(0xAB, nzv8(A)); // ROM 97 AB: STAA $AB
LC969: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $C9C3–$C9F6 (19)

C context: `src/sensors/coolant_filter.c`, `src/sensors/temperature_internal.h`. Fallback, lag filter, hysteresis.

```c
LC9C3: A = nzv8(read8(0xA8)); // ROM 96 A8: LDAA $A8
LC9C5: if ((read8(u16(X + 0x2B)) & 0x40) == 0) goto LC9CD; // ROM 1F 2B 40 04: BRCLR $2B,X,#$40,$C9CD
LC9C9: if ((read8(0x16) & 0x40) == 0x40) goto LC9D5; // ROM 12 16 40 08: BRSET $16,#$40,$C9D5
LC9CD: if ((read8(u16(X + 0x2B)) & 0x20) == 0) goto LC9D7; // ROM 1F 2B 20 06: BRCLR $2B,X,#$20,$C9D7
LC9D1: if ((read8(0x16) & 0x20) == 0) goto LC9D7; // ROM 13 16 20 02: BRCLR $16,#$20,$C9D7
LC9D5: A = nzv8(read8(u16(X + 0x17))); // ROM A6 17: LDAA $17,X
LC9D7: B = nzv8(0x80); // ROM C6 80: LDAB #$80
LC9D9: X = nzv16(read16(0xA9)); // ROM DE A9: LDX $A9
LC9DB: Y = nzv16(0x5D0C); // ROM 18 CE 5D 0C: LDY #$5D0C
LC9DF: push16(0xC9E2); goto LF436; /* resume at LC9E2 if callee returns */ // ROM BD F4 36: JSR $F436
LC9E2: write16(0xA9, nzv16(D)); // ROM DD A9: STD $A9
LC9E4: (void)sub8(A, read8(0x5D04)); // ROM B1 5D 04: CMPA $5D04
LC9E7: if (C || Z) goto LC9EE; // ROM 23 05: BLS $C9EE
LC9E9: write8(0x87, nzv8(read8(0x87) | 0x04)); // ROM 14 87 04: BSET $87,#$04
LC9EC: goto LC9F6; // ROM 20 08: BRA $C9F6
LC9EE: (void)sub8(A, read8(0x5D05)); // ROM B1 5D 05: CMPA $5D05
LC9F1: if (!C) goto LC9F6; // ROM 24 03: BCC $C9F6
LC9F3: write8(0x87, nzv8(read8(0x87) & ~ 0x04)); // ROM 15 87 04: BCLR $87,#$04
LC9F6: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $D8F0–$D8FD (9)

C context: `src/transmission/transmission_gear_select.c`. Inlined descriptor lookup; saved B and carry-dependent return explicit.

```c
LD8F0: push8(B); // ROM 37: PSHB 
LD8F1: A = nzv8(read8(0x80)); // ROM 96 80: LDAA $80
LD8F3: push16(0xD8F5); goto LD8FE; /* resume at LD8F5 if callee returns */ // ROM 8D 09: BSR $D8FE
LD8F5: if (!C) goto LD8FA; // ROM 24 03: BCC $D8FA
LD8F7: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LD8F8: goto LD8FC; // ROM 20 02: BRA $D8FC
LD8FA: A = nzv8(read8(u16(X + 0x00))); // ROM A6 00: LDAA $00,X
LD8FC: B = pull8(); // ROM 33: PULB 
LD8FD: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $E6E4–$E6E4 (1)

C context: literal leaf. Fixed RTS leaf.

```c
LE6E4: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $E763–$E792 (20)

C context: `src/service/diagnostic_coolant_adc_low.c`, `src/service/slot4_monitor.h`. Below-threshold debounce.

```c
LE763: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LE766: if ((read8(u16(X + 0x00)) & 0x40) == 0) goto LE78E; // ROM 1F 00 40 24: BRCLR $00,X,#$40,$E78E
LE76A: A = nzv8(read8(0x0160)); // ROM B6 01 60: LDAA $0160
LE76D: B = nzv8(read8(0x082D)); // ROM F6 08 2D: LDAB $082D
LE770: (void)sub8(B, read8(u16(X + 0x13))); // ROM E1 13: CMPB $13,X
LE772: if (C) goto LE782; // ROM 25 0E: BCS $E782
LE774: if ((read8(0x16) & 0x40) == 0) goto LE78E; // ROM 13 16 40 16: BRCLR $16,#$40,$E78E
LE778: A = inc8(A); // ROM 4C: INCA 
LE779: (void)sub8(A, read8(u16(X + 0x14))); // ROM A1 14: CMPA $14,X
LE77B: if (C) goto LE78F; // ROM 25 12: BCS $E78F
LE77D: write8(0x16, nzv8(read8(0x16) & ~ 0x40)); // ROM 15 16 40: BCLR $16,#$40
LE780: goto LE78E; // ROM 20 0C: BRA $E78E
LE782: if ((read8(0x16) & 0x40) == 0x40) goto LE78E; // ROM 12 16 40 08: BRSET $16,#$40,$E78E
LE786: A = inc8(A); // ROM 4C: INCA 
LE787: (void)sub8(A, read8(u16(X + 0x14))); // ROM A1 14: CMPA $14,X
LE789: if (C) goto LE78F; // ROM 25 04: BCS $E78F
LE78B: write8(0x16, nzv8(read8(0x16) | 0x40)); // ROM 14 16 40: BSET $16,#$40
LE78E: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LE78F: write8(0x0160, nzv8(A)); // ROM B7 01 60: STAA $0160
LE792: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $E797–$E7C6 (20)

C context: `src/service/diagnostic_coolant_adc_high.c`, `src/service/slot4_monitor.h`. Above-threshold debounce.

```c
LE797: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LE79A: if ((read8(u16(X + 0x00)) & 0x20) == 0) goto LE7C2; // ROM 1F 00 20 24: BRCLR $00,X,#$20,$E7C2
LE79E: A = nzv8(read8(0x0161)); // ROM B6 01 61: LDAA $0161
LE7A1: B = nzv8(read8(0x082D)); // ROM F6 08 2D: LDAB $082D
LE7A4: (void)sub8(B, read8(u16(X + 0x15))); // ROM E1 15: CMPB $15,X
LE7A6: if (!C && !Z) goto LE7B6; // ROM 22 0E: BHI $E7B6
LE7A8: if ((read8(0x16) & 0x20) == 0) goto LE7C2; // ROM 13 16 20 16: BRCLR $16,#$20,$E7C2
LE7AC: A = inc8(A); // ROM 4C: INCA 
LE7AD: (void)sub8(A, read8(u16(X + 0x16))); // ROM A1 16: CMPA $16,X
LE7AF: if (C) goto LE7C3; // ROM 25 12: BCS $E7C3
LE7B1: write8(0x16, nzv8(read8(0x16) & ~ 0x20)); // ROM 15 16 20: BCLR $16,#$20
LE7B4: goto LE7C2; // ROM 20 0C: BRA $E7C2
LE7B6: if ((read8(0x16) & 0x20) == 0x20) goto LE7C2; // ROM 12 16 20 08: BRSET $16,#$20,$E7C2
LE7BA: A = inc8(A); // ROM 4C: INCA 
LE7BB: (void)sub8(A, read8(u16(X + 0x16))); // ROM A1 16: CMPA $16,X
LE7BD: if (C) goto LE7C3; // ROM 25 04: BCS $E7C3
LE7BF: write8(0x16, nzv8(read8(0x16) | 0x20)); // ROM 14 16 20: BSET $16,#$20
LE7C2: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LE7C3: write8(0x0161, nzv8(A)); // ROM B7 01 61: STAA $0161
LE7C6: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EA44–$EA7B (19)

C context: `src/service/diagnostic_battery_52.c`, `src/service/slot4_monitor.h`. Word age, first-good latch and recovery.

```c
LEA44: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEA47: if ((read8(u16(X + 0x04)) & 0x10) == 0) goto LEA73; // ROM 1F 04 10 28: BRCLR $04,X,#$10,$EA73
LEA4B: Y = nzv16(read16(0x0169)); // ROM 18 FE 01 69: LDY $0169
LEA4F: B = nzv8(read8(0xA7)); // ROM D6 A7: LDAB $A7
LEA51: (void)sub8(B, read8(u16(X + 0x63))); // ROM E1 63: CMPB $63,X
LEA53: if (!C && !Z) goto LEA65; // ROM 22 10: BHI $EA65
LEA55: if ((read8(0x97) & 0x01) == 0x01) goto LEA73; // ROM 12 97 01 1A: BRSET $97,#$01,$EA73
LEA59: write8(0x97, nzv8(read8(0x97) | 0x01)); // ROM 14 97 01: BSET $97,#$01
LEA5C: if ((read8(0x1A) & 0x10) == 0) goto LEA73; // ROM 13 1A 10 13: BRCLR $1A,#$10,$EA73
LEA60: write8(0x1A, nzv8(read8(0x1A) & ~ 0x10)); // ROM 15 1A 10: BCLR $1A,#$10
LEA63: goto LEA73; // ROM 20 0E: BRA $EA73
LEA65: if ((read8(0x1A) & 0x10) == 0x10) goto LEA73; // ROM 12 1A 10 0A: BRSET $1A,#$10,$EA73
LEA69: Y = u16(Y + 1); Z = (Y == 0); // ROM 18 08: INY 
LEA6B: (void)sub16(Y, read16(u16(X + 0x64))); // ROM 1A AC 64: CPY $64,X
LEA6E: if (C) goto LEA77; // ROM 25 07: BCS $EA77
LEA70: write8(0x1A, nzv8(read8(0x1A) | 0x10)); // ROM 14 1A 10: BSET $1A,#$10
LEA73: Y = nzv16(0x0000); // ROM 18 CE 00 00: LDY #$0000
LEA77: write16(0x0169, nzv16(Y)); // ROM 18 FF 01 69: STY $0169
LEA7B: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EA80–$EAB0 (19)

C context: `src/service/diagnostic_battery_53.c`, `src/service/slot4_monitor.h`. Byte age, first-good latch and recovery.

```c
LEA80: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEA83: if ((read8(u16(X + 0x04)) & 0x08) == 0) goto LEAAC; // ROM 1F 04 08 25: BRCLR $04,X,#$08,$EAAC
LEA87: A = nzv8(read8(0x016B)); // ROM B6 01 6B: LDAA $016B
LEA8A: B = nzv8(read8(0xA7)); // ROM D6 A7: LDAB $A7
LEA8C: (void)sub8(B, read8(u16(X + 0x66))); // ROM E1 66: CMPB $66,X
LEA8E: if (!C && !Z) goto LEAA0; // ROM 22 10: BHI $EAA0
LEA90: if ((read8(0x95) & 0x02) == 0x02) goto LEAAC; // ROM 12 95 02 18: BRSET $95,#$02,$EAAC
LEA94: write8(0x95, nzv8(read8(0x95) | 0x02)); // ROM 14 95 02: BSET $95,#$02
LEA97: if ((read8(0x1A) & 0x08) == 0) goto LEAAC; // ROM 13 1A 08 11: BRCLR $1A,#$08,$EAAC
LEA9B: write8(0x1A, nzv8(read8(0x1A) & ~ 0x08)); // ROM 15 1A 08: BCLR $1A,#$08
LEA9E: goto LEAAC; // ROM 20 0C: BRA $EAAC
LEAA0: if ((read8(0x1A) & 0x08) == 0x08) goto LEAAC; // ROM 12 1A 08 08: BRSET $1A,#$08,$EAAC
LEAA4: A = inc8(A); // ROM 4C: INCA 
LEAA5: (void)sub8(A, read8(u16(X + 0x67))); // ROM A1 67: CMPA $67,X
LEAA7: if (C) goto LEAAD; // ROM 25 04: BCS $EAAD
LEAA9: write8(0x1A, nzv8(read8(0x1A) | 0x08)); // ROM 14 1A 08: BSET $1A,#$08
LEAAC: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEAAD: write8(0x016B, nzv8(A)); // ROM B7 01 6B: STAA $016B
LEAB0: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EAB5–$EAE3 (20)

C context: `src/service/diagnostic_trans_temp_adc_low.c`, `src/service/slot4_monitor.h`. Below-threshold debounce.

```c
LEAB5: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEAB8: if ((read8(u16(X + 0x05)) & 0x40) == 0) goto LEADF; // ROM 1F 05 40 23: BRCLR $05,X,#$40,$EADF
LEABC: A = nzv8(read8(0x016C)); // ROM B6 01 6C: LDAA $016C
LEABF: B = nzv8(read8(0xA5)); // ROM D6 A5: LDAB $A5
LEAC1: (void)sub8(B, read8(u16(X + 0x68))); // ROM E1 68: CMPB $68,X
LEAC3: if (C) goto LEAD3; // ROM 25 0E: BCS $EAD3
LEAC5: if ((read8(0x1B) & 0x40) == 0) goto LEADF; // ROM 13 1B 40 16: BRCLR $1B,#$40,$EADF
LEAC9: A = inc8(A); // ROM 4C: INCA 
LEACA: (void)sub8(A, read8(u16(X + 0x69))); // ROM A1 69: CMPA $69,X
LEACC: if (C) goto LEAE0; // ROM 25 12: BCS $EAE0
LEACE: write8(0x1B, nzv8(read8(0x1B) & ~ 0x40)); // ROM 15 1B 40: BCLR $1B,#$40
LEAD1: goto LEADF; // ROM 20 0C: BRA $EADF
LEAD3: if ((read8(0x1B) & 0x40) == 0x40) goto LEADF; // ROM 12 1B 40 08: BRSET $1B,#$40,$EADF
LEAD7: A = inc8(A); // ROM 4C: INCA 
LEAD8: (void)sub8(A, read8(u16(X + 0x69))); // ROM A1 69: CMPA $69,X
LEADA: if (C) goto LEAE0; // ROM 25 04: BCS $EAE0
LEADC: write8(0x1B, nzv8(read8(0x1B) | 0x40)); // ROM 14 1B 40: BSET $1B,#$40
LEADF: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEAE0: write8(0x016C, nzv8(A)); // ROM B7 01 6C: STAA $016C
LEAE3: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EAE8–$EB18 (22)

C context: `src/service/diagnostic_trans_temp_adc_high.c`, `src/service/slot4_monitor.h`. Above-threshold debounce through EB16; EB17/EB18 fixed RTS leaves.

```c
LEAE8: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEAEB: if ((read8(u16(X + 0x05)) & 0x20) == 0) goto LEB12; // ROM 1F 05 20 23: BRCLR $05,X,#$20,$EB12
LEAEF: A = nzv8(read8(0x016D)); // ROM B6 01 6D: LDAA $016D
LEAF2: B = nzv8(read8(0xA5)); // ROM D6 A5: LDAB $A5
LEAF4: (void)sub8(B, read8(u16(X + 0x6B))); // ROM E1 6B: CMPB $6B,X
LEAF6: if (!C && !Z) goto LEB06; // ROM 22 0E: BHI $EB06
LEAF8: if ((read8(0x1B) & 0x20) == 0) goto LEB12; // ROM 13 1B 20 16: BRCLR $1B,#$20,$EB12
LEAFC: A = inc8(A); // ROM 4C: INCA 
LEAFD: (void)sub8(A, read8(u16(X + 0x6C))); // ROM A1 6C: CMPA $6C,X
LEAFF: if (C) goto LEB13; // ROM 25 12: BCS $EB13
LEB01: write8(0x1B, nzv8(read8(0x1B) & ~ 0x20)); // ROM 15 1B 20: BCLR $1B,#$20
LEB04: goto LEB12; // ROM 20 0C: BRA $EB12
LEB06: if ((read8(0x1B) & 0x20) == 0x20) goto LEB12; // ROM 12 1B 20 08: BRSET $1B,#$20,$EB12
LEB0A: A = inc8(A); // ROM 4C: INCA 
LEB0B: (void)sub8(A, read8(u16(X + 0x6C))); // ROM A1 6C: CMPA $6C,X
LEB0D: if (C) goto LEB13; // ROM 25 04: BCS $EB13
LEB0F: write8(0x1B, nzv8(read8(0x1B) | 0x20)); // ROM 14 1B 20: BSET $1B,#$20
LEB12: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEB13: write8(0x016D, nzv8(A)); // ROM B7 01 6D: STAA $016D
LEB16: PC = pull16(); transfer(PC); // ROM 39: RTS 
LEB17: PC = pull16(); transfer(PC); // ROM 39: RTS 
LEB18: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EB1D–$EB4C (20)

C context: `src/service/diagnostic_baro_adc_high.c`, `src/service/slot4_monitor.h`. Above-threshold debounce.

```c
LEB1D: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEB20: if ((read8(u16(X + 0x05)) & 0x04) == 0) goto LEB48; // ROM 1F 05 04 24: BRCLR $05,X,#$04,$EB48
LEB24: A = nzv8(read8(0x016E)); // ROM B6 01 6E: LDAA $016E
LEB27: B = nzv8(read8(0x02F3)); // ROM F6 02 F3: LDAB $02F3
LEB2A: (void)sub8(B, read8(u16(X + 0x6D))); // ROM E1 6D: CMPB $6D,X
LEB2C: if (!C && !Z) goto LEB3C; // ROM 22 0E: BHI $EB3C
LEB2E: if ((read8(0x1B) & 0x04) == 0) goto LEB48; // ROM 13 1B 04 16: BRCLR $1B,#$04,$EB48
LEB32: A = inc8(A); // ROM 4C: INCA 
LEB33: (void)sub8(A, read8(u16(X + 0x6E))); // ROM A1 6E: CMPA $6E,X
LEB35: if (C) goto LEB49; // ROM 25 12: BCS $EB49
LEB37: write8(0x1B, nzv8(read8(0x1B) & ~ 0x04)); // ROM 15 1B 04: BCLR $1B,#$04
LEB3A: goto LEB48; // ROM 20 0C: BRA $EB48
LEB3C: if ((read8(0x1B) & 0x04) == 0x04) goto LEB48; // ROM 12 1B 04 08: BRSET $1B,#$04,$EB48
LEB40: A = inc8(A); // ROM 4C: INCA 
LEB41: (void)sub8(A, read8(u16(X + 0x6E))); // ROM A1 6E: CMPA $6E,X
LEB43: if (C) goto LEB49; // ROM 25 04: BCS $EB49
LEB45: write8(0x1B, nzv8(read8(0x1B) | 0x04)); // ROM 14 1B 04: BSET $1B,#$04
LEB48: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEB49: write8(0x016E, nzv8(A)); // ROM B7 01 6E: STAA $016E
LEB4C: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EB51–$EB80 (20)

C context: `src/service/diagnostic_baro_adc_low.c`, `src/service/slot4_monitor.h`. Below-threshold debounce.

```c
LEB51: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEB54: if ((read8(u16(X + 0x05)) & 0x02) == 0) goto LEB7C; // ROM 1F 05 02 24: BRCLR $05,X,#$02,$EB7C
LEB58: A = nzv8(read8(0x016F)); // ROM B6 01 6F: LDAA $016F
LEB5B: B = nzv8(read8(0x02F3)); // ROM F6 02 F3: LDAB $02F3
LEB5E: (void)sub8(B, read8(u16(X + 0x71))); // ROM E1 71: CMPB $71,X
LEB60: if (C) goto LEB70; // ROM 25 0E: BCS $EB70
LEB62: if ((read8(0x1B) & 0x02) == 0) goto LEB7C; // ROM 13 1B 02 16: BRCLR $1B,#$02,$EB7C
LEB66: A = inc8(A); // ROM 4C: INCA 
LEB67: (void)sub8(A, read8(u16(X + 0x72))); // ROM A1 72: CMPA $72,X
LEB69: if (C) goto LEB7D; // ROM 25 12: BCS $EB7D
LEB6B: write8(0x1B, nzv8(read8(0x1B) & ~ 0x02)); // ROM 15 1B 02: BCLR $1B,#$02
LEB6E: goto LEB7C; // ROM 20 0C: BRA $EB7C
LEB70: if ((read8(0x1B) & 0x02) == 0x02) goto LEB7C; // ROM 12 1B 02 08: BRSET $1B,#$02,$EB7C
LEB74: A = inc8(A); // ROM 4C: INCA 
LEB75: (void)sub8(A, read8(u16(X + 0x72))); // ROM A1 72: CMPA $72,X
LEB77: if (C) goto LEB7D; // ROM 25 04: BCS $EB7D
LEB79: write8(0x1B, nzv8(read8(0x1B) | 0x02)); // ROM 14 1B 02: BSET $1B,#$02
LEB7C: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEB7D: write8(0x016F, nzv8(A)); // ROM B7 01 6F: STAA $016F
LEB80: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EC7D–$ECCB (35)

C context: `src/service/diagnostic_battery_compensated.c`, `src/service/slot4_monitor.h`. RPM gate, rounded temperature threshold and debounce.

```c
LEC7D: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEC80: if ((read8(u16(X + 0x07)) & 0x80) == 0) goto LECC7; // ROM 1F 07 80 43: BRCLR $07,X,#$80,$ECC7
LEC84: D = nzv16(read16(0x01AC)); // ROM FC 01 AC: LDD $01AC
LEC87: (void)sub16(D, read16(0x5B9B)); // ROM 1A B3 5B 9B: CPD $5B9B
LEC8B: if (C) goto LECC7; // ROM 25 3A: BCS $ECC7
LEC8D: if ((read8(0x1D) & 0x80) == 0x80) goto LEC9C; // ROM 12 1D 80 0B: BRSET $1D,#$80,$EC9C
LEC91: B = nzv8(read8(u16(X + 0x97))); // ROM E6 97: LDAB $97,X
LEC93: B = sub8(B, read8(u16(X + 0x96))); // ROM E0 96: SUBB $96,X
LEC95: A = nzv8(read8(0xB5)); // ROM 96 B5: LDAA $B5
LEC97: D = u16(A * B); C = bit(D,7); // ROM 3D: MUL 
LEC98: A = add8(A, read8(u16(X + 0x96)), C); // ROM A9 96: ADCA $96,X
LEC9A: goto LECA5; // ROM 20 09: BRA $ECA5
LEC9C: B = nzv8(read8(u16(X + 0x99))); // ROM E6 99: LDAB $99,X
LEC9E: B = sub8(B, read8(u16(X + 0x98))); // ROM E0 98: SUBB $98,X
LECA0: A = nzv8(read8(0xB5)); // ROM 96 B5: LDAA $B5
LECA2: D = u16(A * B); C = bit(D,7); // ROM 3D: MUL 
LECA3: A = add8(A, read8(u16(X + 0x98)), C); // ROM A9 98: ADCA $98,X
LECA5: B = nzv8(A); // ROM 16: TAB 
LECA6: A = nzv8(read8(0x0178)); // ROM B6 01 78: LDAA $0178
LECA9: (void)sub8(B, read8(0xA7)); // ROM D1 A7: CMPB $A7
LECAB: if (!C && !Z) goto LECBB; // ROM 22 0E: BHI $ECBB
LECAD: if ((read8(0x1D) & 0x80) == 0) goto LECC7; // ROM 13 1D 80 16: BRCLR $1D,#$80,$ECC7
LECB1: A = inc8(A); // ROM 4C: INCA 
LECB2: (void)sub8(A, read8(u16(X + 0x9A))); // ROM A1 9A: CMPA $9A,X
LECB4: if (C) goto LECC8; // ROM 25 12: BCS $ECC8
LECB6: write8(0x1D, nzv8(read8(0x1D) & ~ 0x80)); // ROM 15 1D 80: BCLR $1D,#$80
LECB9: goto LECC7; // ROM 20 0C: BRA $ECC7
LECBB: if ((read8(0x1D) & 0x80) == 0x80) goto LECC7; // ROM 12 1D 80 08: BRSET $1D,#$80,$ECC7
LECBF: A = inc8(A); // ROM 4C: INCA 
LECC0: (void)sub8(A, read8(u16(X + 0x9A))); // ROM A1 9A: CMPA $9A,X
LECC2: if (C) goto LECC8; // ROM 25 04: BCS $ECC8
LECC4: write8(0x1D, nzv8(read8(0x1D) | 0x80)); // ROM 14 1D 80: BSET $1D,#$80
LECC7: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LECC8: write8(0x0178, nzv8(A)); // ROM B7 01 78: STAA $0178
LECCB: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $ED43–$ED7F (24)

C context: `src/service/diagnostic_solenoid_81.c`, `src/service/slot4_monitor.h`. Solenoid pattern and recovery budget.

```c
LED43: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LED46: if ((read8(u16(X + 0x07)) & 0x04) == 0) goto LED7B; // ROM 1F 07 04 31: BRCLR $07,X,#$04,$ED7B
LED4A: A = nzv8(read8(0x017C)); // ROM B6 01 7C: LDAA $017C
LED4D: if ((read8(0x9E) & 0x01) == 0) goto LED55; // ROM 13 9E 01 04: BRCLR $9E,#$01,$ED55
LED51: if ((read8(0x9E) & 0x20) == 0) goto LED6F; // ROM 13 9E 20 1A: BRCLR $9E,#$20,$ED6F
LED55: if ((read8(0x96) & 0x01) == 0x01) goto LED7B; // ROM 12 96 01 22: BRSET $96,#$01,$ED7B
LED59: write8(0x96, nzv8(read8(0x96) | 0x01)); // ROM 14 96 01: BSET $96,#$01
LED5C: if ((read8(0x1D) & 0x04) == 0) goto LED7B; // ROM 13 1D 04 1B: BRCLR $1D,#$04,$ED7B
LED60: B = nzv8(read8(0x2B)); // ROM D6 2B: LDAB $2B
LED62: (void)sub8(B, read8(u16(X + 0xA3))); // ROM E1 A3: CMPB $A3,X
LED64: if (!C) goto LED7B; // ROM 24 15: BCC $ED7B
LED66: B = inc8(B); // ROM 5C: INCB 
LED67: B = inc8(B); // ROM 5C: INCB 
LED68: write8(0x2B, nzv8(B)); // ROM D7 2B: STAB $2B
LED6A: write8(0x1D, nzv8(read8(0x1D) & ~ 0x04)); // ROM 15 1D 04: BCLR $1D,#$04
LED6D: goto LED7B; // ROM 20 0C: BRA $ED7B
LED6F: if ((read8(0x1D) & 0x04) == 0x04) goto LED7B; // ROM 12 1D 04 08: BRSET $1D,#$04,$ED7B
LED73: A = inc8(A); // ROM 4C: INCA 
LED74: (void)sub8(A, read8(u16(X + 0xA2))); // ROM A1 A2: CMPA $A2,X
LED76: if (C) goto LED7C; // ROM 25 04: BCS $ED7C
LED78: write8(0x1D, nzv8(read8(0x1D) | 0x04)); // ROM 14 1D 04: BSET $1D,#$04
LED7B: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LED7C: write8(0x017C, nzv8(A)); // ROM B7 01 7C: STAA $017C
LED7F: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $ED84–$EDC0 (24)

C context: `src/service/diagnostic_solenoid_82.c`, `src/service/slot4_monitor.h`. Solenoid pattern and recovery budget.

```c
LED84: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LED87: if ((read8(u16(X + 0x07)) & 0x02) == 0) goto LEDBC; // ROM 1F 07 02 31: BRCLR $07,X,#$02,$EDBC
LED8B: A = nzv8(read8(0x017D)); // ROM B6 01 7D: LDAA $017D
LED8E: if ((read8(0x9E) & 0x01) == 0) goto LED96; // ROM 13 9E 01 04: BRCLR $9E,#$01,$ED96
LED92: if ((read8(0x9E) & 0x10) == 0) goto LEDB0; // ROM 13 9E 10 1A: BRCLR $9E,#$10,$EDB0
LED96: if ((read8(0x96) & 0x02) == 0x02) goto LEDBC; // ROM 12 96 02 22: BRSET $96,#$02,$EDBC
LED9A: write8(0x96, nzv8(read8(0x96) | 0x02)); // ROM 14 96 02: BSET $96,#$02
LED9D: if ((read8(0x1D) & 0x02) == 0) goto LEDBC; // ROM 13 1D 02 1B: BRCLR $1D,#$02,$EDBC
LEDA1: B = nzv8(read8(0x2C)); // ROM D6 2C: LDAB $2C
LEDA3: (void)sub8(B, read8(u16(X + 0xA5))); // ROM E1 A5: CMPB $A5,X
LEDA5: if (!C) goto LEDBC; // ROM 24 15: BCC $EDBC
LEDA7: B = inc8(B); // ROM 5C: INCB 
LEDA8: B = inc8(B); // ROM 5C: INCB 
LEDA9: write8(0x2C, nzv8(B)); // ROM D7 2C: STAB $2C
LEDAB: write8(0x1D, nzv8(read8(0x1D) & ~ 0x02)); // ROM 15 1D 02: BCLR $1D,#$02
LEDAE: goto LEDBC; // ROM 20 0C: BRA $EDBC
LEDB0: if ((read8(0x1D) & 0x02) == 0x02) goto LEDBC; // ROM 12 1D 02 08: BRSET $1D,#$02,$EDBC
LEDB4: A = inc8(A); // ROM 4C: INCA 
LEDB5: (void)sub8(A, read8(u16(X + 0xA4))); // ROM A1 A4: CMPA $A4,X
LEDB7: if (C) goto LEDBD; // ROM 25 04: BCS $EDBD
LEDB9: write8(0x1D, nzv8(read8(0x1D) | 0x02)); // ROM 14 1D 02: BSET $1D,#$02
LEDBC: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEDBD: write8(0x017D, nzv8(A)); // ROM B7 01 7D: STAA $017D
LEDC0: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EDC5–$EE01 (24)

C context: `src/service/diagnostic_solenoid_83.c`, `src/service/slot4_monitor.h`. All-selected-bit pattern and recovery budget.

```c
LEDC5: X = nzv16(0x5B00); // ROM CE 5B 00: LDX #$5B00
LEDC8: if ((read8(u16(X + 0x07)) & 0x01) == 0) goto LEDFD; // ROM 1F 07 01 31: BRCLR $07,X,#$01,$EDFD
LEDCC: A = nzv8(read8(0x017E)); // ROM B6 01 7E: LDAA $017E
LEDCF: if ((read8(0x9E) & 0x01) == 0) goto LEDD7; // ROM 13 9E 01 04: BRCLR $9E,#$01,$EDD7
LEDD3: if ((read8(0x9E) & 0x30) == 0x30) goto LEDF1; // ROM 12 9E 30 1A: BRSET $9E,#$30,$EDF1
LEDD7: if ((read8(0x96) & 0x04) == 0x04) goto LEDFD; // ROM 12 96 04 22: BRSET $96,#$04,$EDFD
LEDDB: write8(0x96, nzv8(read8(0x96) | 0x04)); // ROM 14 96 04: BSET $96,#$04
LEDDE: if ((read8(0x1D) & 0x01) == 0) goto LEDFD; // ROM 13 1D 01 1B: BRCLR $1D,#$01,$EDFD
LEDE2: B = nzv8(read8(0x2D)); // ROM D6 2D: LDAB $2D
LEDE4: (void)sub8(B, read8(u16(X + 0xA7))); // ROM E1 A7: CMPB $A7,X
LEDE6: if (!C) goto LEDFD; // ROM 24 15: BCC $EDFD
LEDE8: B = inc8(B); // ROM 5C: INCB 
LEDE9: B = inc8(B); // ROM 5C: INCB 
LEDEA: write8(0x2D, nzv8(B)); // ROM D7 2D: STAB $2D
LEDEC: write8(0x1D, nzv8(read8(0x1D) & ~ 0x01)); // ROM 15 1D 01: BCLR $1D,#$01
LEDEF: goto LEDFD; // ROM 20 0C: BRA $EDFD
LEDF1: if ((read8(0x1D) & 0x01) == 0x01) goto LEDFD; // ROM 12 1D 01 08: BRSET $1D,#$01,$EDFD
LEDF5: A = inc8(A); // ROM 4C: INCA 
LEDF6: (void)sub8(A, read8(u16(X + 0xA6))); // ROM A1 A6: CMPA $A6,X
LEDF8: if (C) goto LEDFE; // ROM 25 04: BCS $EDFE
LEDFA: write8(0x1D, nzv8(read8(0x1D) | 0x01)); // ROM 14 1D 01: BSET $1D,#$01
LEDFD: A = 0; N = V = C = 0; Z = 1; // ROM 4F: CLRA 
LEDFE: write8(0x017E, nzv8(A)); // ROM B7 01 7E: STAA $017E
LEE01: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $EE5F–$EE60 (2)

C context: literal leaf. Two fixed RTS leaves.

```c
LEE5F: PC = pull16(); transfer(PC); // ROM 39: RTS 
LEE60: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $F3ED–$F3ED (1)

C context: `src/drivers/board_latch.c`. Literal RTS delay leaf.

```c
LF3ED: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $F5CF–$F5DB (5)

C context: `src/slots/slot_03.c`. 0086.6 guard, opaque optional 1806 call, 0F00 marker.

```c
LF5CF: if ((read8(0x86) & 0x40) == 0) goto LF5D6; // ROM 13 86 40 03: BRCLR $86,#$40,$F5D6
LF5D3: push16(0xF5D6); goto L1806; /* resume at LF5D6 if callee returns */ // ROM BD 18 06: JSR $1806
LF5D6: A = nzv8(0xF7); // ROM 86 F7: LDAA #$F7
LF5D8: write8(0x0F00, nzv8(A)); // ROM B7 0F 00: STAA $0F00
LF5DB: PC = pull16(); transfer(PC); // ROM 39: RTS 
```

## $FC10–$FC10 (1)

C context: `src/interrupts/xirq_irq.c`. RTI restores saved frame including modified CCR.

```c
LFC10: restore_interrupt_frame(); transfer(PC); // ROM 3B: RTI 
```

## $FC19–$FC19 (1)

C context: `src/interrupts/factory_reference_irq.c`. RTI after factory reference acknowledge.

```c
LFC19: restore_interrupt_frame(); transfer(PC); // ROM 3B: RTI 
```

## $FC39–$FC39 (1)

C context: `src/interrupts/timer_fallback_irq.c`. RTI after fallback timer acknowledge.

```c
LFC39: restore_interrupt_frame(); transfer(PC); // ROM 3B: RTI 
```

