/*
 * BMHM $31 F564..F5A1: 39 alternate instruction starts, 62 bytes.
 * Status: scoped_verified, not complete semantic review.
 * Sources: pseudo-source/reference/alternate_instruction_pseudocode.md;
 * maps/audit/unrooted_alternate_inventory.csv;
 * maps/structure/bmhm_global_structure_rom_evidence.json.
 * Evidence: CI 47173620906 at b09a7f4: 2169 ROM-byte comparisons
 * of D/X/Y/SP/PC/NZVC; 70756 algebra comparisons.
 * No rooted caller established. Do not schedule.
 * Open: scratch writes, H flag, interrupt histories and caller context.
 * C-like semantic notation, not a compilable translation unit.
 */

/* Functional view for ordinary uninterrupted entry/return. */
F564_result rounded_saturating_multiply(uint16_t D_in, uint16_t X_in)
{
    uint32_t p = (uint32_t)D_in * (uint32_t)X_in + 128u;
    F564_result result;
    result.X = (uint16_t)(p >> 16);
    result.D = (p >> 8) > 0xFFFFu ? 0xFFFFu : (uint16_t)(p >> 8);
    return result;
}

/* Literal machine-state view; scalar result alone is insufficient. */
machine_state F564()
{
    LF564: push8(A); // ROM 36
    LF565: push16(X); // ROM 3C
    LF566: push16(X); // ROM 3C
    LF567: push8(B); // ROM 37
    LF568: push8(A); // ROM 36
    LF569: X = u16(SP + 1); // ROM 30
    LF56A: A = nzv8(read8(X + 3)); // ROM A6 03
    LF56C: D = u16(A * B); C = bit(D, 7); // ROM 3D
    LF56D: A = add8(A, 0, C); // ROM 89 00
    LF56F: write8(X + 5, nzv8(A)); // ROM A7 05
    LF571: D = nzv16(read16(X + 1)); // ROM EC 01
    LF573: D = u16(A * B); C = bit(D, 7); // ROM 3D
    LF574: B = add8(B, read8(X + 5), 0); // ROM EB 05
    LF576: A = add8(A, 0, C); // ROM 89 00
    LF578: write16(X + 4, nzv16(D)); // ROM ED 04
    LF57A: A = nzv8(read8(X)); // ROM A6 00
    LF57C: B = nzv8(read8(X + 3)); // ROM E6 03
    LF57E: (void)read8(X + 6); write8(X + 6, 0); N = V = C = 0; Z = 1; // ROM 6F 06
    LF580: D = u16(A * B); C = bit(D, 7); // ROM 3D
    LF581: D = add16(D, read16(X + 4)); // ROM E3 04
    LF583: t = read8(X + 6); oldC = C; C = bit(t, 7); t = u8((t << 1) | oldC); N = bit(t, 7); Z = (t == 0); V = N ^ C; write8(X + 6, t); // ROM 69 06
    LF585: write16(X + 4, nzv16(D)); // ROM ED 04
    LF587: A = nzv8(read8(X)); // ROM A6 00
    LF589: B = nzv8(read8(X + 2)); // ROM E6 02
    LF58B: D = u16(A * B); C = bit(D, 7); // ROM 3D
    LF58C: B = add8(B, read8(X + 4), 0); // ROM EB 04
    LF58E: A = add8(A, read8(X + 6), C); // ROM A9 06
    LF590: write8(X + 4, nzv8(B)); // ROM E7 04
    LF592: write16(X + 2, nzv16(D)); // ROM ED 02
    LF594: (void)nzv8(A); C = 0; // ROM 4D
    LF595: if (Z) goto LF59C; // ROM 27 05
    LF597: D = nzv16(0xFFFF); // ROM CC FF FF
    LF59A: write16(X + 4, nzv16(D)); // ROM ED 04
    LF59C: X = pull16(); // ROM 38
    LF59D: X = pull16(); // ROM 38
    LF59E: A = pull8(); // ROM 32
    LF59F: B = pull8(); // ROM 33
    LF5A0: SP = u16(SP + 1); // ROM 31
    LF5A1: PC = pull16(); transfer(PC); // ROM 39
}

/* NZVC from TSTA or saturated LDD/STD; H from final ADCA.
 * Y untouched. Seven scratch bytes below entry SP remain in memory.
 * RTS consumes the original caller return address.
 */
