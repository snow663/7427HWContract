# Batch 20 — Spark prelude, publication and joined root

Baseline 42fb84a1530a197b98e6eb61078268899b381587; all three batch19 workflows passed. 119 new rooted starts, five routine migrations, zero new resident entries. Full A466..ACA6 local representation: 888 rooted starts plus alternate A5D8, 202 direct branch/jump edges, 30 calls including two external sites. All continuations admitted. SWI A5D7 vectors to FC04; no immediate reset. A581 and ACA6 are RTS sites. Check is now mandatory in source-fidelity CI. It is not a runtime proof.

- A466: Vacuum calculation forces positive delta to at least one, negates the scaled byte, and rereads MAP for separate load coordinate. Normalized load uses numerator word0257 and divisor01CE high byte, FDIV overflow and literal shift/cap.
- A4B3: Clear paired MAP indications first. Old count strictly greater than limit sets both fault bits without increment; other conditions reset or wrap count. No cached samples across gates.
- AB44: Classify sign from bit15, use byte magnitude. Separate startup word high/low samples; rounded multiplier can wrap to zero; product truncates then increments. Actual stack preserves A across latency lookup. Resample sign after external hook; subtract live0201 with borrow.
- AB62: Shared0086.6 gates genuine external JSR180F; A argument/result consumed, other supplied-code effects unknown. Do not substitute successful no-op.
- AB89: Real stack word saved/replaced by N-only branch; two independent3FF6 reads, four real F3ED calls, NOP ABB6, two separate01EC samples (second held in X before3FE6 write). Four ordered writes then actual stack pulls.

Wrapper ownership: spark_prepare -> load, MAP, admission; precompute -> A5E5/A62A/A687; terms -> A700..A84D; modifiers -> A84E..A9DF; composite joins those; command -> A9E0..AB43 including burst then normal KR; calculate joins composite/command; build joins prepare, precompute, calculate; output -> AB44/AB62/AB89; publish joins build/output; control joins publication and ABCB monitor on normal path only. These are host abstractions, not native extra calls. All their local scopes are now accounted for, but wrapper and A466 inventory migration remain pending until joined review of machine effects (including both unknown external hooks); do not inflate counts.

New exhaustive scalar check: 65536 raw anchor periods compared with negative-ceiling formula, including special zero F000. Historical 603,682 output and 468,978 controller C/ROM comparisons preserved, not rerun. No full formal source review or firmware changes.

Direct calls (PC,target,continuation):
- A518 -> A581 -> A51B
- A530 -> F459 -> A533
- A54E -> A581 -> A551
- A5F9 -> F550 -> A5FC
- A630 -> F459 -> A633
- A669 -> F479 -> A66C
- A682 -> F436 -> A685
- A727 -> F4DE -> A72A
- A74B -> F4DE -> A74E
- A774 -> F4DE -> A777
- A783 -> F4C1 -> A786
- A7C8 -> F4DE -> A7CB
- A7D1 -> F459 -> A7D4
- A82B -> F4C1 -> A82E
- A8BA -> F499 -> A8BD
- A8C5 -> F499 -> A8C8
- A8E4 -> F4C1 -> A8E7
- A936 -> F4C1 -> A939
- A940 -> F459 -> A943
- A9BF -> F459 -> A9C2
- A9E4 -> 1812 -> A9E7
- AB66 -> 180F -> AB69
- AB6F -> F499 -> AB72
- AB79 -> F550 -> AB7C
- ABA7 -> F3ED -> ABAA
- ABAD -> F3ED -> ABB0
- ABBD -> F3ED -> ABC0
- ABC3 -> F3ED -> ABC6
- AC2B -> F3ED -> AC2E
- AC6C -> F550 -> AC6F

Next: scheduled MAT/PE, adaptive spark gains, knock decay/sensor; then joined producer-consumer audit.
