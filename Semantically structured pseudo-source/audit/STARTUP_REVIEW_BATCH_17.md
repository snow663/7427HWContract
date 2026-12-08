# Batch 17 — Normal spark period, RPM and timing preparation

Baseline a05e37b5b88f46d5988e228caa237839b229c5bf; all three batch 16 final workflows passed. 124 new rooted starts, five legacy routine migrations, no resident-entry additions. Precompute wrapper remains pending joined review. A5E5..A6FF contiguous; normal continuation A700 remains open. The coordinates scalar also maps to prior AC51 module.

- A5E5: Raw 3FC0 stored twice before optional scaling; stock 4141=08 yields zero low multiplier. Wrapped ASLD divisor, FDIV then XGDX publishes quotient083D. Separate low and rounded coordinates; reload083D before ADDD/SBCA, live A for A62A. Alternate AC71..AC9A already admitted.
- A62A: Live A from A628 is F459 target; monitor rounding wraps without SBCA, phase gate samples0002. Two ASLD carry gates produce0067. F479 writes intermediate0068 and caller stores final; zero old state seeds directly regardless of gain. F436 modifies saved X; only caller stores final0063/0064. 083D reread for each producer.
- A687: Adaptive adoption tests N alone on wrapped candidate minus old. Reread01EA on adoption and cap. Piecewise period uses exact sequential shifts/subtractions. 01EC store precedes fresh3FC0 read; limit subtracts39 modulo word and rereads current01EC on clamp path.

Static review: 22 relative branch edges including the explicit A700 frontier [["A6F8","A700"]]; 4 JSR sites with admitted targets and local continuations. Exhaustive scalar reference-term check: 65536 raw period words, literal shift/subtract/add arithmetic compared with the piecewise formula; zero mismatches. This is not a new CPU/ROM execution suite. Existing spark_period_contract.md reports 699,057 C/ROM comparisons covering 163 starts including helper bodies; preserved, not rerun.

Stock 4141=08 yields low multiplier zero; 4517/50E4=00 and 4153=F0. Zero initial filter state follows direct seeding path despite zero gain. 0062 saturation-corrected rounding differs from 028E monitor wrap. 083D has distinct live reads. Final timing cap uses fresh3FC0 minus39 modulo word and reads 01EC after the I/O sample; earlier stores survive. No new formal review certificates or frozen legacy/BIN changes.

Calls:
- A5F9 -> F550 -> A5FC
- A630 -> F459 -> A633
- A669 -> F479 -> A66C
- A682 -> F436 -> A685

Next: A700..AB43 main spark command, start with input terms and modifier producers.
