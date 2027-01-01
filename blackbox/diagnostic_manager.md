# Shared DTC lifecycle, freeze frames, reporting, readiness and warmup aging

GM Black Box OS 16263425, the exact 512 KiB donor specified in [reference.json](reference.json). Extends the [P0500 and cooling output](speed_fan.md) and [accessory feedback](accessory_feedback.md) studies from individual monitors to the common database, reporting and shutdown processes. All tests execute the unchanged donor offline. Short RAM references use the existing $FFxxxx spelling.

## 1. Complete diagnostic inventory

For item i = 1..150:

| Address | Role |
| --- | --- |
| ROM $021FCE + 4i | Big-endian 16-bit diagnostic number |
| ROM $021FD0 + 4i | Group 0..31 |
| ROM $021FD1 + 4i | Partition selector for grouped clear/count |
| ROM $00A5D4 + i | Maturation/reporting class |
| ROM $00A66C + i | Warning activation enable |
| RAM $BA00 + 2i | Status byte |
| RAM $BA01 + 2i | Companion cycle/recovery count |

[All 150 entries](diagnostic_inventory.csv): 44 class-0, 43 class-1, 31 class-2 and 32 class-3. All 87 class-0/1 entries have warning enable 1; class-2/3 entries have zero in this donor. 118 items can enter the admitted common failure manager, but only 87 are in ordinary Mode $03/$07 reporting classes. Partitions contain 11, 106, 2 and 31 items for selectors 0, 1, 2 and 4. The last six metadata numbers are $Dxxx, not fabricated P-codes. Item $2C has nominal $0300; report iterators may substitute $BDB6.

The [rooted direct call-site inventory](diagnostic_callsites.csv) checks original JSR bytes for 91 failure-helper calls, 101 pass-helper calls and one partition-clear call. 175 sites have an immediately adjacent literal load/clear; this is not proof of the argument on every incoming path. No arbitrary variable or out-of-range argument is assigned an item. Calls outside the rooted atlas and upstream monitor admission beyond these sites remain open.

## 2. Internal status and common manager

| Status bit | Role established by workers |
| --- | --- |
| .0 | Qualified pass this cycle, cleared at cycle entry |
| .1 | Initialized not-passed state, cleared by pass helper, used by readiness |
| .2 | Retained failure marker |
| .3 | Maturation / warning demand |
| .4 | Stored/confirmed history for ordinary reporting classes |
| .5 | Fault recorded this cycle, capture suppression until rollover |
| .6 | Active fault |
| .7 | Prior-cycle failure marker produced at shutdown |

The factory enhanced status packer $0591A6 is separate: output bits 7..1 map from internal 3,5,NOT 0,4,2,1,6; output bit 0 is 1 if class !=3. The [complete status vectors](diagnostic_status_byte.csv) verify all 150 × 256 input patterns, storing a 256-byte output vector per item. Callers $03AE9C and $03AF04 are visible; complete enhanced-service transport remains open.

$053B4C takes item in D0 low byte. It rejects failure if $BC16=0, class=3, $A789 nonzero, or $A9E8 nonzero with $A9F3=0. The master latch is enabled at $064630 when raw RPM >128; initialization can also enable it from raw ADC inputs ($054044). An admitted report sets .6/.2, captures or refreshes a ring record and sets .5 if this was the first report of the cycle, and sets $A74E. It increments active aggregates only when newly active.

$060DA8 pass helper is gated only by $A789. It sets .0 and clears .6/.1, decrementing active counts only for previously active items. It does not erase history or current-cycle failure.

- $A74F total active; $A751 active class 0/1; $A750 active class 2/3.
- $A752..$A771 are the 32 group active counters.
- $BB2E longword is the active-group bitfield; pass clears group bit only when that count is zero.
- $A74A longword marks groups with current-cycle .5 faults. Updated by the evaluator/rebuilder, not immediately by the failure setter.
- $05E2C0 rebuilds all aggregates from 150 items.

The [manager matrix](diagnostic_manager.csv) executes both real helpers in 19,200 item/prior-status/admission combinations; compares independent flag, count, capture and pointer predictions. Seeded cases deliberately include boundary or inconsistent retained statuses, not just naturally attainable states.

## 3. Freeze frame ring

$0534A6 writes a 36-byte record. Primary is $BB38; five additional slots start at +36, +72, +108, +144 and +180. $BB36 is next replacement pointer (1..5); item byte is $BB5B + 36n. First failure of a cycle refreshes matching slot (if present) or replaces the next slot and advances pointer modulo five. Same-cycle repeat does not capture. The warning evaluator selects/copies primary separately.

| Offset | Source / conversion |
| --- | --- |
| $00–01 | Literal diagnostic number |
| $02–03 | Raw $9B8C |
| $04–05 | $9CD4 × 625 / 512 |
| $06 | $BE86 / 204, low byte |
| $07 | max(0, (3 × $A967 − 2) / 4), ECT diagnostic encoding |
| $08–0B | Initial $BC12 on new capture, retained on refresh |
| $0C–0F | Latest $BC12 |
| $10–11,$12–13 | $9AD2/$9ADC × 64 / 83 |
| $14–15 | Bank-1/2 short-term trim $9B18/$9B16 divided by 16, capped 255 |
| $16–17 | Bank-1/2 long-term trim $9D08/$9D06 divided by 16, capped 255; minimum internal $800 if mode=2 or $9D76 nonzero |
| $18 | MAP diagnostic code (94 × $9CA8 + 2632) / 255 |
| $19 | Not assigned by capture |
| $1A–1B | RPM diagnostic code $9A94 × 25 / 32 |
| $1C–1D | $AE66 status word |
| $1E | Speed code min(255, $9A8E / 159) |
| $1F | TPS $A96C |
| $20–22 | Cycle outcome counts, cleared only for new slot |
| $23 | Item ID |

Arithmetic is truncated integer division. Unknown quantities remain named by address; $BC12 has a speed-derived accumulator writer at $063EEC but its physical units are not established. [Capture](diagnostic_freeze.csv) tests 1,200 profiles including all items, refresh, sentinel retention, and conversion boundaries. [Ring sequence](diagnostic_ring.csv) verifies refresh, overwrite and wrap. [Freeze PID consumers](diagnostic_freeze_pid.csv) verifies 12 fields through $0634C4 with D1=1 primary or D1=2 and $AFFF slot 0..5; the latter is an internal alternate-slot path, not proof that the ordinary Mode $02 request accepts arbitrary frame numbers.

## 4. Periodic warning and report maturation

The 80-tick task $05F0CE calls $043DB4 at $05F138. This acts separately from immediate fault state.

- Class 0: current-cycle failure plus warning enable matures directly to history and warning. Warning remains until .6/.5 clear, .0 set and recovery companion <=1.
- Class 1: warning normally requires prior-cycle .7, or group $0E/$15 operating-point admission. When qualified and .5 set it sets warning/history; group $0E/$15 additionally require matched recovery for warning removal. Some retained-state branches leave history unchanged.
- Class 2: maintains history, separate warning branch gated by enable. Its enable bytes are zero in this donor. Class 3 has warning .3 cleared; artificial retained history does not imply a class-3 item can enter the stock failure/report path.

$A772 is MIL demand OR $AD87.6 override; $A773 latches class-0/1 warning, $A77A is a lamp-state request which may alternate via $A780 under override. $A774 is a separate class-2 warning-related latch with saturating $A786 duration and $A5D2=1600 threshold. The physical lamps are not assigned.

The evaluator prioritizes groups $0E/$15 when choosing a primary snapshot from class-0/1 stored items, and copies the entire record only if the chosen item exists in the ring. $04405C is special item $3B cleanup: if .3/.0 set and .6 clear, clear .4/.3/.5 and companion, invalidating primary if item $3B. This happens after warning and group evaluation.

[Maturation matrix](diagnostic_maturation.csv): 768 complete database scans, 115,200 item-level evaluations. [Actual multi-cycle sequence](diagnostic_lifecycle.csv) uses cycle entry, fail/pass, maturation, report iterators and shutdown workers:

| Item | Class | First failure | Second failure | Third qualified pass |
| --- | --- | --- | --- | --- |
| $01 P0101 | 0 | MIL and Mode $03 | — | MIL off; history remains |
| $0C P0121 | 1 | Mode $07 only, MIL off | MIL and Mode $03 | MIL off; history remains |
| $2B P0218 | 2 | Active/history, no ordinary report | — | No ordinary report |

The passes are three separately qualified cycles, not three helper calls inside one drive cycle. These are bounded synthetic monitor actions with original worker execution.

## 5. Operating-point recovery and shutdown aging

$053B4C stores group $0E/$15 latest operating points at $BC1C/$BC20 (RPM $9A94, load $9B6A, ECT $BE84). Cycle entry copies to $BC24/$BC28. $05FDD8 matches current and previous conditions if absolute load delta <= floor(old load × 13/128), absolute raw RPM delta <=1920, and both coolant codes <= $A5C9=161 or both >= $A5C8=147. The coolant ranges overlap intentionally.

$05E964 (called at $058FA8) adds task interval to $A782/$A784 if matching and admitted via $A77C/$A77D, saturating at 65535. Both threshold words $A5CC/$A5D0 equal 40; threshold sets $A77E/$A77F and clears admission. $BC1A/$BC1B can also be raised on comparable new failure if the preceding group counter is nonzero. [Recovery matrix](diagnostic_recovery.csv): 2,500 operating-point comparisons, five timer starting values per test, both groups.

### Newly traced shutdown routine

$03F24C was a rooted but outside-atlas target. Direct caller $058888 follows $9D54=2 and elapsed shutdown-duration qualification, with interrupts masked. Its execution is now directly tested; the existing atlas global coverage count is not silently increased.

1. Warmup flag $A78C is set when ECT raw >149 and clamp(ECT − start ECT +54, 0,255)>83. These are internal codes, not degrees.
2. Increment one of each secondary record's outcome counts +$20/+21/+22 (failed, passed, neither), saturating at 255.
3. Current-cycle fail or pass updates previous-cycle .7 to the value of .5 (failure takes precedence). For class<=1, qualifying failure with .3 or companion>1 loads companion=3. Pass decrements when companion nonzero and $A788 indicates run-age admission; groups $0E/$15 also require comparable recovery $A77E/$A77F. $064646 sets $A788 at raw run age >=160.
4. $BC18/$BC19 track items $27–$2A and $2C across cycles: clear if any companion nonzero, set to 1 on failure, otherwise clear on matched recovery or after crossing the 80-cycle boundary with qualified passes.
5. $BC10 ages class 0/1. Any .5 or warning .3 resets it. Otherwise qualified warmup increments to saturation. At exactly 40, clear .4/.2/.3/.6/.7 and companion for classes <=1 and invalidate their primary/ring records (zero code word and item byte).
6. $BC11 ages class>1: current-cycle .5 resets; qualified warmups increment, and at 40 clear .4/.2 and invalidate corresponding secondary records. Shutdown itself does not rebuild active aggregates; cycle entry does.

[Shutdown matrix](diagnostic_aging.csv) checks 768 full-item scans, threshold and saturation cases and frame counts. [Forty-warmup sequence](diagnostic_aging_sequence.csv) checks history retention through warmup 39 and expiration at 40 using the original worker each step. Synthetic warmup invocations are not measured physical heat/cool cycles.

## 6. Clears and cycle initialization

$053F2C clears cycle .0/.5; in ordinary retained initialization preserves history and active state, sets .3 if companion nonzero. With $9D53 full initialization it also clears .6/.4/.7/.2 and companion, sets .1 for non-class-3, clears .1 for class 3. Calls summary rebuild and maturity evaluation later, then resets report cursors. Full initialization also clears snapshot markers, counters and related state. [Cycle-entry trials](diagnostic_cycle.csv) check state immediately before rebuild.

$0605C2 resets matching partition records to status 2 (non-class-3) or 0 (class 3), clears companion, invalidates primary if matching and rebuilds aggregates while $A789 locks reporting. [Partition matrix](diagnostic_partition.csv) covers every donor partition and an unmatched value.

Standard Mode $04 request handler $063638 invokes $05D14E, which resets additional learned/diagnostic state, calling $05BFBA with D0=1. The all-item clear worker resets statuses/companions/aggregates, initializes readiness, and for nonzero D0 resets all six snapshot validity markers, pointer and cycle counters. D0=0 retains those markers in this bounded worker. $A772 refreshed by later evaluator, not directly cleared here. [Clear matrix](diagnostic_clear.csv) verifies both variants offline, no live command sent.

## 7. Actual reporting and readiness

Mode $01 PID $01 at $030A82 yields four bytes: byte 0 = min(127,count of class 0/1 history .4) OR MIL bit7; byte 1=$07; byte 2=supported mask $E5 from $A5BE..$A5C5; byte 3=support AND NOT completion $BB37 except $B4B2 forces $FF. Readiness initialization writes unsupported bits $1A. The 160-tick task $05C962 calls $04A252 at $05C9CA for completion:

| Completion bit | Stock group of item indices (hex) |
| --- | --- |
| 3 | $38 |
| 0 | $39,$3A |
| 7 | $36,$37,$7A,$35 |
| 2 | $3B,$3D,$3E,$7D |
| 6 | $14,$18,$1C,$21,$25,$26 |
| 5 | $12,$6C,$6D,$1F,$70,$71 |

Set completion when no member has .1, or any member has .3; sticky bits are retained. $A5CA=0/$A5CB=1 govern optional group members in this donor. [Readiness tests](diagnostic_readiness.csv) cover all relevant group bit combinations, every completion byte, MIL, reset and forced incomplete output.

Mode $03 $065A7A -> $05E7C4 scans class 0/1 records with .4; Mode $07 $065B3E -> $05DEBA scans class 0/1 with .7 or .5. Both substitute $BDB6 for item $2C, enumerate sorted by item index, reset cursors on terminal response, and omit class 2/3. Original reply builders $043262 and $0433C6 emit $43 or $47 and three big-endian code pairs (zero padding if fewer). [Report tests](diagnostic_reporting.csv) verify complete iterator streams and the actual first payload, including buffered last byte; no external VPW timing is modeled. Mode $02 uses the common freeze PID formatter above.

## 8. Real reset and scheduler integration

1,120 original scheduler rounds after reset. Stages 160 baseline, 480 with ECT/TPS/MAP raw 255, 480 returning to baseline. The prior hardware-boundary REF/QSPI/TPU and idle fixture is retained, with no forced diagnostic, output, RPM, or MIL state. The previously observed no-message fuel-authority condition produces item $85 (P1626, class 2): active at round 47, stored history at round 79, ring contains $85, primary remains empty and MIL stays zero. Ordinary Mode $03/$07 class gates exclude it. Extreme sensor input codes did not produce additional active items in this scenario; this is a bounded observation, not proof the corresponding monitors are disabled.

All 136 failure calls, 6 pass calls, 15 maturation evaluations and 7 readiness evaluations matched independent predictions; the donor bytes were compared at completion. [Scheduled evidence](diagnostic_scheduled.csv).

## 9. Reproduce

| Evidence | Rows |
| --- | ---: |
| [Inventory](diagnostic_inventory.csv) | 150 |
| [Callsites](diagnostic_callsites.csv) | 193 |
| [Fail/pass](diagnostic_manager.csv) | 19200 |
| [Capture](diagnostic_freeze.csv) | 1200 |
| [Ring](diagnostic_ring.csv) | 14 |
| [Freeze PID](diagnostic_freeze_pid.csv) | 2016 |
| [Partition](diagnostic_partition.csv) | 60 |
| [Maturation](diagnostic_maturation.csv) | 768 |
| [Cycle](diagnostic_cycle.csv) | 32 |
| [Recovery](diagnostic_recovery.csv) | 2500 |
| [Shutdown](diagnostic_aging.csv) | 768 |
| [Warmup sequence](diagnostic_aging_sequence.csv) | 42 |
| [Clear](diagnostic_clear.csv) | 16 |
| [Enhanced status vectors](diagnostic_status_byte.csv) | 150 |
| [Readiness](diagnostic_readiness.csv) | 10260 |
| [Reporting](diagnostic_reporting.csv) | 48 |
| [Lifecycle](diagnostic_lifecycle.csv) | 18 |
| [Scheduler](diagnostic_scheduled.csv) | 1120 |
| **Total** | **38555** |

[Verifier](diagnostic_manager.py), [tests](test_diagnostic_manager.py).

    export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
    python3 blackbox/diagnostic_manager.py "$BLACKBOX_BIN"
    python3 -m unittest discover -s blackbox -p test_diagnostic_manager.py -v

All replays are offline; no calibration or firmware changes, no 7427/7060 edits. This extends common-manager coverage, not every upstream monitor's threshold, enhanced diagnostic service transport, physical lamp signal or actual clock frequency. Next: use item/call-site map to resolve EGR, EVAP and remaining auxiliary-output producers plus per-group readiness admission and hardware evidence.
