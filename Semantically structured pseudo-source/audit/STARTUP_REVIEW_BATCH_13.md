# Batch 13 — crank reference and asynchronous delivery

Baseline 4c38809ab615a8db8d7999fa8be1aafc06cd19f6. All three batch 12 workflows passed. 139 distinct rooted starts, 3 legacy routine migrations, 1 resident entry. 7535 and 7594 are internal REF paths, not independently inventoried entry points. 7587 belongs to the additive prefix, 7594 starts timer branch. The shared 77C6 RTI remains pending running/common review.

- 7535: Strict skip gate and no age update on rejected reference. Literal saturating reference count avoids FF rewrite. Delivered packet is reloaded before async call; bytewise additive offset wraps before N-only clamp. Event age wraps FF to F0, writes before low-battery cap. Exit JMP77C6, not RTS.
- 7594: Actual timer path is an in-ISR branch, not a native call. Bank A latch/gain/decrement path, bank B acknowledgment and count CLR, fresh timer reads, conditional deadline reload, force compare RMW and N-only selection retained. Two defensive overflow guards require direct-entry fixtures beyond ordinary caller range.
- 8548: Short-packet shaping uses original D on stack, offset lookup and subtraction clamp; additive offset always applied even to zero. Three real JSR F3ED/RTS pairs surround the literal packet/control sequence, omitted by legacy host driver. One control word read, same sample reused, no invented second read or IRQ unmask.

All spans decoded from recorded BMHM ROM; no overlapping admission PCs. F4BD/F4C1, F550, 7827, 785A and F3ED are previously admitted callees. The historical REF comparator covers 2502 full cases, 143 failure prefixes, 38 direct timer cases and 423 scoped starts; not rerun here. Stable host arithmetic is retained but actual calls, bus ordering and flags are explicit. Stock 400B=04,400C=B7 select async crank route; optional timer branches retained. No BIN, legacy source or full fidelity certificate changes. Significant findings follow in same maintenance batch.

Next: 7650..77C6 running reference/decay/common tail and join audit; keep pcm_reference_irq pending until its full local body is reviewed.
