# Batch 18 — Base and environmental spark terms

Baseline a949034fd68cc6287ecfc5f2a9d7d4e266eb8d05; all three batch 17 final workflows passed. 142 new rooted starts, seven legacy routine migrations, no resident-entry additions. A700..A84D contiguous; terms wrapper remains pending joined execution. A84E is explicit next boundary.

- A700: Shift old load history before fresh load sample for table. Retained 0050.6 selects idle table before current idle modifier. Low RPM coordinate <=40 hex uses 0061; otherwise fresh0062+10 hex saturates.
- A72D: Mode byte43AE sampled after vacuum; alternate load fresh read. INX advances to header43AF. Coolant transform and fresh cold-idle floor read; idle bit0050.7 tested by LDAB/BPL.
- A764: Disabled altitude retains previous 01FB. Enabled path samples barometer and vacuum, then literal lookup and store.
- A77A: F4C1 preserves input B (RPM factor). Two successive MUL/ADCA roundings with fresh activity020A in between, not combined product.
- A792: Inactive path writes bias word. Active mode samples fraction before mode selection; vacuum mode uses byte NEG and piecewise capped column. F459 returns filtered word in D and STD preserves live D for A7D7.
- A7D7: Incoming D is EGR producer's just-stored word, not reread01F4. ADDD0080 wraps; ABX builds sum without CCR effects; sequential SUBB/SBCA borrows subtract biases, conditional transmission bias and two retard terms.
- A81E: Sign selects curve at first sample, then resampled after truncating MUL high byte store083C. Negative branch reloads effect from RAM; positive uses live A via TAB/ABX, not reread. Both wrap command; branch to A84E remains explicit.

Static review: 20 relative edges including explicit A84E frontier [["A844","A84E"]]; 7 JSR sites with admitted targets and local continuations. New scalar exhaustive comparison of two rounded products versus one merged rounded product: 16,777,216 triples, 2099069 different results, first example (a,b,c,sequential,merged)=[1,128,128,1,0]. This is arithmetic sensitivity, not a new ROM execution suite. The historical spark_terms_contract.md reports 753,561 C/ROM comparisons covering 336 scoped starts including auxiliary/helper bodies; retained, not rerun.

All seven slices preserve literal read/write order, live accumulator handoffs, old and fresh state, rounding, bias and borrow operations. No physical degree conversion asserted. No new formal review certificates or frozen legacy/BIN changes.

Calls:
- A727 -> F4DE -> A72A
- A74B -> F4DE -> A74E
- A774 -> F4DE -> A777
- A783 -> F4C1 -> A786
- A7C8 -> F4DE -> A7CB
- A7D1 -> F459 -> A7D4
- A82B -> F4C1 -> A82E

Next: A84E..A9DF idle, transient, DFCO and recovery modifiers, then A9E0..AB43 command limits and service.
