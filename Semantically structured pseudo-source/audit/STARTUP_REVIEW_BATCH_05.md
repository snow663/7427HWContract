# Startup semantic review batch 5: spark auxiliary and 2D lookup

Baseline main 623595a59da8c629f5a0db0fa704ca18717a995c. Previous batch 4 passed all three push workflows. Two scoped modules, 147 distinct rooted starts compared to original recorded bytes, five legacy routine and two resident entry mappings. CB14 remains owned by C9F7, not counted twice.

- F4DE: two offset clamps, low-byte row stride product, two live header stride reads, second-row then first-row then row blend. Independent rounding per stage, saved B/X/Y and literal stack temporaries. No host bounds-check branch in factory body.
- CA6B: MAT disable/cold path preserves sign while writing zero magnitude; active path uses wrapped N flag, not a widened signed difference. PE correction requires coolant strictly above threshold, clear fault and PE active. Knock gains follow regardless of MAT/PE results. Raw flag bits and five destinations preserved; CB14 shared return.

Independent scalar checks: 65536 coordinate pairs with deterministic varying offsets/stride and knots, including 44059 row-product wrap cases; 65536 MAT value/bias pairs, 16384 cases where wrapped N differs from a widened negative comparison. These checks are algebra, not execution of target ROM or pseudo-source. No legacy source, ROM or calibration changes. No full semantic certificates. Next: remaining startup callees 925E, B1AC, B0E4, D14E and interrupt joins.
