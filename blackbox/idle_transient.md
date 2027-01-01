# Idle target additions, throttle follower and accessory-load transients — OS 16263425

This extends [idle control](idle_control.md), [airflow memory](idle_memory.md) and [idle O2 feedback](idle_oxygen.md) for the exact [reference image](reference.json). All arithmetic is in donor internal counts. The RAM stimulus is synthetic; ROM instructions and calibration remain unchanged. No physical flow units or connector pin assignments are inferred.

## 1. Idle target elevation and its separate airflow compensation

The 16-tick idle worker $02D4D6 calls $02A806. At $02B178–$02B28C, the additive RPM demand $A28A is constructed as follows:

- If $A29F is set, minimum absolute target = C2B8 = 3072 (~600 RPM); otherwise zero. Subtract selected start offset ($A2CA or $A2CC), $A2A2 base and previously published $A284 speed add (sum limited to $4600); floor the remaining minimum at zero.
- Common additions: $A2B0 + $A2AE + $A2B8 + $A2C0. Add $A2AA if nonzero (sum ceiling $4600), else add $A2BE. Take the greater of this result and the remaining minimum. These are prepared by upstream code; the replay supplies these inputs, not the complete producer network.
- Force the result immediately when the selector $A28D differs from previous $A29A or the engine is not running. Arm $A299 and set $A306 = now + C2C2 (1600).
- For unchanged running mode, an increase jumps directly only when the minimum-target request and $A299 are both set. Otherwise increase by C2C0=3 counts per call (without exceeding target), clear $A299 and reset the deadline.
- A decrease with minimum-target request jumps directly and arms $A299. Otherwise clear $A299, wait until the deadline, then decrement by 3 per call (never below target). The decrement does not itself advance the deadline.
- $A288 is nonzero when any of $A14C/$A14D or $A28A is nonzero. $02B2A6 updates $A284 from C2C4 at $A2A8 = min(1536, VSS/5), unless the local inhibit at -7(A6) clears it. The seven table points are 0, 102, 384, 512, 573, 640, 640 counts; at the established 5.12 counts/RPM scale the maximum speed-related elevation is about 125 RPM.

At $02D920–$02D992, when $A288 is set, use $A28A to produce **an additional air command** $991E:

| Target-add counts X | Q8 lookup coordinate |
| --- | --- |
| X <= 256 | 4X |
| 256 < X <= 1024 | X + 768 |
| X > 1024 | min(2560, X/2 + 1280) |

Interpolate C048 if $98CC=1, else C05E, then multiply by the ECT-indexed C074 table and divide by 2048 (truncate, cap $7FFF). Clear $991E if $A288 is clear. It enters the earlier verified $9926 subtotal; the vehicle-speed RPM term itself is not directly converted by this lookup.

## 2. Startup air reserve $9952 — not the throttle follower

$0668A4 (initialization) and $02D5CE (non-running branch) call **$05D5BC**. $992A is the nonlinear ECT index from $05DF50. The signed reserve $9952 starts at BAD0; $9950 is the decay increment from BB0A; $9FF4 = now + 16 * BAF6 and $9FF0 = now. When $9F9B is set, add C09C=983 to the signed reserve (signed saturation), add C09E=5 to the hold lookup (limited to 1200 before the shift). In the donor, $9F9B is set at $02D5C2 when previous ECT qualification $BE62 is set, $9F9A is still clear, and ECT meets C09B. $066844 clears $9F9A and the running worker sets it.

The independent initial feedback-age thresholds $9FA2/$9FA4 come from BBF8/BBD2. $98EB is cleared. Once running, $02D518–$02D5D4:
 
- Clear reserve when $A28E startup hold is false.
- Otherwise wait until both $9FF4 and $9FF0 are due.
- Positive term decreases by $9950 unless signed RPM error $A286 is below -BA18=-384 (roughly -75 RPM); negative term increases toward zero unless the combined idle gate $98C9 is true and error exceeds BA16=384.
- Saturate at zero on crossing; reset $9FF0 = now + 16 * BB09 (stock BB09=0), including when decay is blocked by the error condition.

These guards explain how this reserve can outlast its nominal initial timer. Ordinary feedback can also cancel $9952 toward zero using the incremental update at $045C26 (see [idle feedback](idle_control.md)). Replayed negative starting states are intentionally seeded to exercise the signed decay branch; stock initialization curves in this image are positive.

## 3. Throttle follower (dashpot): $038F10–$0393F0

This is the separate throttle-release airflow path. It tracks a retained demand state $993C, not a fixed IAC-position increment.

Inputs:

- $9C9C TPS byte, scaled 16 counts/code for Q8 tables; $98C9 is closed throttle AND slow vehicle.
- $993A = min(4096, $9A94 / 8) from $02DEC0–$02DED0 (RPM index).
- $995A from $05DC62: VSS <=1280 -> 2*VSS/5; <=7680 -> VSS/5+256; otherwise min(2816,VSS/10+1024). This is a vehicle-speed index, **not an IAT or ECT axis**.
- $992A ECT index. $98CC selects between two operating-mode curve banks. The exact donor byte $148ED is zero; alternate variation logic was not changed or tested.

Desired follower = RPM curve C0A2 (selector 1) or C0C4 (0), multiplied by TPS curve BF30 (or BF52 when combined idle is true), divided by 2048 and saturated at $7FFF. BF52 is zero in this donor.

Rising desired >= old $993C: select maximum BF7C/BF7E and reset decay accumulator $9FE0 and latch $98DF; target is min(desired, maximum). The special low-speed branch $9F9C selects BF7A/BF80/BF82 if set. It is statically qualified at $038FDC–$039008: selector 1, VSS below BF78 and desired > BF76*128, or the previous latch survives; it stays clear in these stock calibration traces (stock desired never exceeded that threshold in the exercised inputs).

Falling desired < old:

- Choose hold from C0E6/C108 (RPM) times BF00/BF18 (VSS), Q11, cap 4800; choose decrement from C12A/C14C (RPM) times BED0/BEE8 (VSS), Q11, cap $7FFF. Special latch substitutes BF80/BF82.
- If accumulated time $9FE0 is below hold and decay latch $98DF is false, retain old target and advance accumulator by bounded task elapsed ($CE86+10), cap 4800. Otherwise set decay latch and subtract the decrement without falling below desired. Clear special latch when the decay reaches desired.

There is a second, RPM/ECT-derived minimum $98FA produced by $02D808–$02D858: byte RPM table BFB2 or BFC4, times ECT curve BF8C, divide by 16. When VSS > BF88=768 or TPS isn't closed ($98EC=0), force target >= minimum. $993E is the resulting target.

Actual follower $993C rises by TPS curve BF54 up to target when desired >= target; falling target clamps follower. In the moving/open condition it may jump to the minimum directly. The low-speed cap BF8A=7170 applies when VSS <= BF88 and no prior high-speed latch $98D5 is set; a prior high-speed latch persists until the follower falls to that cap or below.

### Why idle can remain elevated after TPS closes

At $0392CC:

```
excess = max(0, follower - 128*BBCC)    # BBCC = 4, threshold 512
98DE = (excess == 0)
A292 = (excess != 0)
98F8 = min(32767, BEAA(ECT_index)*excess/2048)
```

$98DE is one input to the previously verified delayed air-feedback admission. $A292 also participates in the idle-error filter minimum (C322, zero in this donor). Thus closed TPS does **not** by itself imply normal closed idle. The 32 synthetic throttle/open/coast/stop sequences retained here explicitly exhibit both values of $98DE.

$039330–$0393F0 retains $98D2 using a directional gate: while TPS is closed, admit a smaller $98F8 or, with the departure latch and zero previous residual, a new value; while open, update only when absolute difference exceeds BF84=492. $98E5 is a departure latch formed from previous combined idle $98E7 (or previous latch), current closed TPS and not combined idle. This is then scaled by $9904 / 2048. Optional RAM bit 6 in BA1C/BA1A/BA18 restricts $9954 to BF86=983 above the VSS threshold, or zero at low speed; otherwise the departure latch limits it to 128*C16E=1024. In the replay $9904 is a synthetic unity gain, and the optional RAM gate is exercised independently rather than asserted to be active in a real vehicle.

**$9954 enters final air demand $992E at $02E60C, after the base subtotal gain**. It is not the same variable as the startup reserve $9952 and does not belong in $9926. The calculation from $98FA through $9954 was exercised against the original workers while carrying the state across consecutive calls. These are not actual engine or IAC response measurements.

## 4. Accessory engage/release compensation and four-mode memory

$03779A–$0377BA asserts preparatory request $9BCA before the output; $037784 sets $9BC8 and bit 3 of $9D5C (copied to $8802 at $065910). $0376D0–$0376F8 asserts release-preparation $9BCB and clears $9BCA; $037692 clears the output after its countdown. This is strong evidence of a pre-emptive accessory load path consistent with compressor control, not a physical relay/pin identification.

**$046BE2** on every running call:

- $AE42 is min(3072,16*IAT code). $AE40 = output OR request, $98C3 = that combination except while output and release are both true. This establishes the software origin of the "loaded" selector in [idle memory](idle_memory.md).
- A new request while prior $AE40=0 invokes $05E850. It bounds the loaded learned value ($98C4 or $991A) against the relevant unloaded value ($BE60 or $BE66) plus two calibration bounds, BD1C/BD1E or BD18/BD1A. This is preparation **before** the accessory output is set.
- $AE41 selects shaped behavior (always true if DEA2=0 or selector 0; else $A41A OR $AE3E). If shaped, initial $98C0 = C192(IAT index), positive, with hold C1AC=80 and further inhibition C1AE=192. Otherwise the positive amount is max(0, min($7FFF,$A410*C170/512) - max(0,$98C4-$BE60)).
- On output AND release with previous $98C3 set, and shaped behavior enabled, invoke $05FF34. This is the inverse learned memory bound: constrain the unloaded learned value to [loaded-high bound, loaded-low bound] floored at zero. Set $98C0 = -C172(IAT index), hold C18C=96, further inhibition C18E=144.
- Shaped mode enforces sign consistent with $98C3, sets active $AE3E for nonzero term, waits until the hold and decay clocks are due, then decays positives by C1B0(IAT) and negatives by C190=131. The same +/-384 RPM-error guards as startup air apply; schedule next decay at now+C1CA=16 even when guarded. $98C2 clears at the end of the inhibition period. $A28C reports nonzero $98C0 while running.
- Unshaped mode clears $AE3E, decays while loaded, or retains the nonnegative learned-demand difference only for release with $A408 in states 4 or 5. The replay exercises state 4. Non-running reset $065098 clears $AE3F/$AE40, $98C3/$98C0/$98C2 and resets the three clocks to now; it does not clear every historical flag.

The positive C192 table spans 328–983; negative C172 magnitudes span 0–983. The two learned air bound helpers are executed rather than stubbed. $98C0 enters $9926 before its gain. The synthetic sequence includes request, actual output, release, output-off and stopped-engine events; it verifies clamps, signs, gates and all three deadlines.

## 5. Separate auxiliary-load term

$03E9DE sets $9BCE before $03E9BA asserts $9BCD and bit 5 of $9D5F, which is published at $C004 (e.g. $06591C). The same worker uses ECT, VSS and timers; the pattern is consistent with fan/load anticipation, but physical identity remains to be checked.

At $02D85E–$02D920, rising $9BCE initializes $9FDC = BCA4, $98DC = BCA2 if hold nonzero else zero, $9FDE = min(4800,BCA4+BCA8), and sets $98D6 if the latter is nonzero. During subsequent calls, $9FDE and $9FDC count down using task elapsed. Request loss clears air/hold; with hold expired and request still on, decrement air by BCA6 to zero. $9F98 stores previous request.

**All four donor constants BCA2/BCA4/BCA6/BCA8 are zero**, so the normal transition creates neither auxiliary air nor feedback inhibition. Synthetic nonzero retained states verify the countdown and reset logic without changing the ROM.

## 6. Evidence and remaining boundaries

| Replay | Rows |
| --- | ---: |
| [Target ramp](idle_transient_target.csv) | 512 |
| [Speed add and target-related air](idle_transient_speed.csv) | 1344 |
| [Startup reserve and decay](idle_transient_start.csv) | 3600 |
| [Accessory state and learned demand bounds](idle_transient_accessory.csv) | 3360 |
| [Auxiliary load](idle_transient_auxiliary.csv) | 144 |
| [Throttle-following sequences](idle_transient_dashpot.csv) | 3104 |
| **Total** | **12064** |

[Verifier](idle_transient.py) and [snapshot/replay tests](test_idle_transient.py) compare independent arithmetic with the original ROM on the fixed donor SHA. Run:

```sh
python3 blackbox/idle_transient.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_transient.py -v
```

The [coordinated DFCO follow-up](idle_dfco.md) verifies the separate signed five-state term $9932 at $02E31E, its barometric gain and the request/fuel-scale/spark/air handoff. The [adaptive idle follow-up](idle_adaptive.md) verifies the upstream producers of $A2B0/$A2AE, TFT target floor, caller VSS inhibit and remaining learned-air reserve paths. The [range and scheduler follow-up](idle_state.md) verifies the separate shift-associated $9958 term, delayed selector and the MAP reserve-diversion flag, plus real scheduled target, air and motor execution. Full physical accessory/VSS capture and engine dynamics remain open. No modified calibration, executable ROM, or physical-controller I/O test is included.

The [vehicle-speed and accessory producer follow-up](vehicle_accessory.md) traces the actual TPU capture and request/feedback input, with the real scheduled 24-clock pre-engagement and 28-clock release delay. It verifies the airflow handoff without forcing the accessory flag in application RAM.
