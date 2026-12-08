# Startup review batch 8 — joined reset control-flow checkpoint

Baseline main 2eefce335a347d6aca5d336e626fd6ebe95aee8d. All three batch 7 push workflows completed successfully before this pass. This is an integration audit, not a new module admission or independent source-fidelity certificate. Stock BMHM identity and frozen legacy tree remain unchanged.

## Joined foreground graph

Reset vector FFFE selects FC29, which sets RAM[0000].7 and falls through FC2C JMP 7100. COP vector FFFA selects FC1F, sets RAM[0000].5 and branches to FC2C. These cause-bit handlers are still pending admission into the parallel tree. Clock monitor FC24, illegal FC1A and SWI FC04 instead latch their respective causes and self-loop; they do not directly return or jump to 7100. A subsequent hardware reset is a separate event.

Normal sequence (each arrow is a transfer, not a host function return):

    FC29/FC1F -> FC2C -> 7100 -> 712B -> 7164 -> 718A
    718A -> 71C3 -> 7393 -> 7431 -> 7459 -> 746C
    746C -> refresh/watermark -> 74D0 WAI -> 74D1 -> 746C
    7393 block: 740F JSR 74D3 -> 74E9 RTS -> 7412

Manufacturing alternative: at 7193..71B2 the gates require 40 <= RAM[082F] < 100, RAM[00A6] >= FC, RAM[082D] >= FC, RAM[00A5] <= 5. All values hexadecimal except 40 and 100 (decimal). 0050.3 is set after the first window even if a later gate fails. Success sets 0044.0, clears 0001, writes B93A to 3FFC and jumps at 71C0 directly to 7459. It does not execute the ordinary retained/controller/post-controller seeds. It still arms TOC3/OC1 and enters the common foreground. IRQ74EA can subsequently select FC11 on 0044.0.

ROM/config validation alternative: CONFIG != 0B takes the failure path regardless of ROM ID; valid CONFIG allows matching checksum and ID31 or IDAA. The failure path has a captured-A self-loop at 7208 if the value read at 7205 is >=64 hex. Do not treat this as a sensor polling loop or host error return. Asynchronous reset/interrupt behavior remains a separate history.

## Direct call joins

29 JSR sites, 19 distinct targets, all represented by admitted scoped modules. The JSR sites and return PCs are distinct even for repeated targets.

| JSR PC | Target | Return |
|---|---|---|
|711C|CC7C|711F|
|713D|F3ED|7140|
|7143|F3ED|7146|
|716A|F2FD|716D|
|7173|F2FD|7176|
|717C|F2FD|717F|
|718A|F20D|718D|
|718D|F245|7190|
|7190|C56F|7193|
|71D5|F2AA|71D8|
|71F2|F3ED|71F5|
|7200|F326|7203|
|720C|F326|720F|
|7219|F2FD|721C|
|7222|F2FD|7225|
|722B|F2FD|722E|
|7236|F280|7239|
|73B0|C614|73B3|
|73BF|C96A|73C2|
|73C2|C9F7|73C5|
|73C5|CA6B|73C8|
|73DB|925E|73DE|
|73EA|B1AC|73ED|
|73ED|B0E4|73F0|
|7405|D14E|7408|
|740F|74D3|7412|
|743E|F28E|7441|
|74D9|F3ED|74DC|
|74E2|F3ED|74E5|

## Legacy orchestration reconciliation

- `pseudo-source/src/startup/reset_sequence.c` checks host configuration, initializes C model structures and returns on host errors. These operations are host adapters, not instructions in the factory reset graph. Do not introduce them in joined replay.
- The host returns PCM_FACTORY_BOUNDARY after factory admission. Actual 71C0 jumps to 7459; factory mode is not an exit from hardware initialization.
- `reset_outputs.c` accepts a precomputed board startup word; 712B..7137 selects it from live ROM[400B].0. SCI initialization occurs here, not at 7431.
- The host sets phase from calibration; ROM 7433 writes literal 0E to RAM[0002]. The subsequent call named reset_serial is actually a post-controller seed block in the resident graph.
- `reset_timers.c` returns from a timer-arm helper. Factory writes FF to TFLG1, reads TCNT, adds literal 8 modulo 65536, writes TOC3, writes A0 to TMSK1 and falls through to 746C. This ordering does not by itself prove pending-source timing.
- Foreground may unmask at 74AA following each 16-byte refresh block; BRA74AB executes before newly unmasked ordinary IRQ admission. CLI74B3 similarly admits after LDX74B4. WAI74D0 pre-stacks the frame, resumes at 74D1 after a returning handler; do not push a duplicate frame on wake. A real reset abandons old execution.
- Retained RAM and raw hardware aliases must remain shared across stages; JSR and RTS must carry actual CPU registers, CCR, SP and bus effects. Do not zero host state in place of the exact RAM ranges.

## Interrupt entry boundary

The existing factory_global_vectors.csv and factory_interrupt_admission.csv govern vector routing and conditional resident IRQ admission. FFE4/793D is the sole ordinary resident handler with nesting windows in the recorded closure; REF74EA and SCI F7EA inherit I=1 through RTI. FFE0/7875, FFE2/78D9, FFE8/CE7C and fallback FC2F/FC3A/FC44 remain individually traceable. This is not proof that every source is enabled or that all theoretical nesting schedules are physically possible. Source evidence: docs/analysis/FACTORY_INTERRUPT_ADMISSION_AND_CURRENT_OUTPUT.md.

## Structural verification

Parsed existing byte anchors from ten startup/foreground modules, in address order. 429 distinct instruction starts with no gaps or overlaps across 7100..74E9 inclusive. All 79 signed relative branch targets and one absolute JMP resolve to starts in the region; all 29 direct JSR continuations resolve and all 19 direct targets are represented in module_index.csv. Eight branch/JMP transfers cross module ownership boundaries (7198,719C,71A5,71AC,71B2 ->71C3;71C0 ->7459;738F ->7393;744F ->7459). Sequential region boundaries are additional fall-through joins. Reproduce with:

    python "Semantically structured pseudo-source/tools/check_startup_joins.py"

The check tests recorded anchor connectivity, not independent ROM-byte authenticity, complete callee behavior, conditional path feasibility or IRQ timing. Existing findings already document these individual divergences; no new SF identifier or PDF revision is asserted for this join-only pass. No changes to modules, migration counts, admission records, legacy tree, ROMs or calibration.

Next: admit the FC04..FC44 exception/reset/fallback leaves with exact stack and control effects, then join FC29/FC1F and selected ordinary interrupt handlers into a reset-to-WAI dynamic replay. Exercise manufacturing bypass, config/ID failure, retained checksum outcomes, refresh/watermark and returning WAI wake. Preserve pending IRQ, peripheral providers and opaque boundaries instead of inventing successful behavior.
