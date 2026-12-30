# OS 16263425 · QSPI transaction inventory

**Result:** The quiet application uses at least three distinct logical chip-select patterns on the queued-SPI bus. The cached security words are exchanged on only one of these patterns. The repeatedly updated 27-byte buffer is a separate 8-bit exchange family. A third, six-byte paired exchange also runs. This is evidence of several peripheral functions, not proof of three discrete chips or of their part numbers.

**Follow-up:** the [sensor identification](qspi_sensors.md) maps eight raw bytes through stock Mode 01 PIDs and five more active sensor roles through decoded DTC paths. The complete [channel map](qspi_sensor_map.csv) retains evidence classes for all 27 bytes.

## Scope and reproducibility

The exact 524,288-byte donor is identified in [reference.json](reference.json). This is a read-only investigation; no firmware modifications or physical PCM transactions are made. Register interpretation uses the [MC68332 user manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf), §6.3 and Appendix D.4, as a comparison model rather than proof of the GM derivative. PCs are file offsets, addresses use the low 24 bits, and numbered rounds are software-model scheduler rounds, not milliseconds.

- [qspi_launch_sites.csv](qspi_launch_sites.csv): eight literal occurrences of the SPE-setting instruction (`BSET #7,$FC1A.W`), six executed in this replay. Not a proof that no indirect or aliased register writes exist.
- [qspi_configs.csv](qspi_configs.csv): nine ROM configuration records and their command templates.
- [qspi_read_descriptors.csv](qspi_read_descriptors.csv): eight static descriptor builders, with individually verified TX/RX behavior.
- [qspi_quiet_groups.csv](qspi_quiet_groups.csv): twelve distinct observed launch configurations; literal command bytes, TX RAM words, queue bounds, destinations and counts.
- [qspi_quiet_events.csv](qspi_quiet_events.csv): all 809 completed launches in order, indexed by group.
- [qspi_buffer_accesses.csv](qspi_buffer_accesses.csv): observed CPU memory accesses overlapping the periodic and paired exchange buffers, with PC, address, width, count and round range. Includes initialization and transfer-copy code; it is not a complete static cross-reference or a signal identification.

The new [verifier](qspi_inventory.py) checks the donor digest, exact opcode bytes and tables, then exercises each of the eight descriptor builders in isolation. It invokes the actual common QSPI start and completion routines, inserts distinguishable synthetic RX words, and checks copy destinations, widths, surrounding sentinels and unchanged ROM.

A second experiment starts at the unmodified reset vector with the same [offline hardware model](reset.md#hardware-model), advances 512 modeled scheduler rounds and records each SPE launch before the model completes it. It checks live command and transmit RAM against the ROM or submitted descriptor; no diagnostic requests are injected. The model provides zero peripheral responses and synthetic completion events, not real peripheral data or measured bus timing. The boot produces five polled completions and 804 interrupt completions. The earlier cold-boot trace is extended, not replaced.

## Observed bus families

All observed launches have PORTQS = $40. The low nibble of the QSPI command byte gives the programmed PCS pattern under the comparison model, not necessarily the physical voltage or a unique physical device. All use SPI mode 0. The bit-rate divisor is relative to the system clock; the actual clock has not been measured. TX words in the CSV are 16-bit RAM containers even for 8-bit shifts.

| Family | Logical PCS pattern | SPCR0 | Width | Clock | Transfers |
|---|---|---|---|---|---:|
| Cached word exchanges | 9 | $8016 | 16 bits | system / 44 | 6 |
| Periodic byte exchanges | 0,0,1,1,2,2,3... | $A015 | 8 bits | system / 42 | 802 |
| Paired byte exchange | A,A,B,B,C,C | $A005 | 8 bits | system / 10 | 1 |

### Word exchanges

The first three polled startup transfers use the same logical PCS pattern as the later asynchronous reads. For those three boot transfers, the CPU copies 8, 8 and 12 whole words, respectively, skipping the first RX entry. The first two async variants are shorter (four words each). The security pair is one member of this family, not its only transaction.

| Boot PC | First TX word | Clocks | Destination | Count |
|---|---|---:|---|---:|
| $047DF4 | $0DC8 | 144 | $FF9804 | 8 words |
| $047E56 | $0DB8 | 144 | $FF9814 | 8 words |
| $047EBE | $0DA0 | 208 | $FFC030 | 12 words |

The eight static read cases are as follows. All send the first nonzero TX word followed by zero-filled entries, skip the first returned entry, then copy complete 16-bit words. Their start and completion handlers are $05EC0E and $05EB86.

| Selector | First TX word | Destination | RX words | Clocks | Observed round |
|---:|---|---|---:|---:|---:|
| 2 | $0DC8 | $FF9804 | 4 | 80 | — |
| 3 | $0DB8 | $FF9814 | 4 | 80 | — |
| 4 | $0DA0 | $FFC030 | 12 | 208 | — |
| 5 | $0DFC | $FF9800 | 2 | 48 | 3 |
| 6 | $0DE0 | $FFC014 | 14 | 240 | — |
| 7 | $0DD0 | $FF980C | 1 | 32 | 4 |
| 8 | $0DD4 | $FF9810 | 1 | 32 | — |
| 9 | $0DD2 | $FF980E | 1 | 32 | 5 |

Case 9 delegates to $061B32. An em dash means the asynchronous case was not reached in quiet boot and was tested by an isolated builder run. See [security.md](security.md) for the previously mapped cache consumers. Additional commands do not yet establish the peripheral's full function, storage technology, or protocol.

### Periodic byte exchanges

Each asynchronous group uses descriptor configuration $023A6A and command table $023A5A. Three distinct cadences fill adjacent slices of $FF99BB–$FF99D5.

| Submission call | TX table | RX buffer | Bytes | Observed rounds | Count |
|---|---|---|---:|---|---:|
| $06578E | $022E0A | $FF99BB–$FF99C4 | 10 | 0 through 512, every round | 513 |
| $064FDE | $022E2A | $FF99C5–$FF99CD | 9 | 1 through 511, every 2 | 256 |
| $064F8E | $022E4A | $FF99CE–$FF99D5 | 8 | 17 through 497, every 16 | 31 |

The first is submitted by $065786, reached directly from the TPU channel-7 callback at $065CB8. The second is submitted by $064FD0, reached from the two-round job at $0484BE. The third is submitted by $064F80 from $066024. Two startup polled exchanges ($0596A4 and $059700) account for the remaining two transfers; the first copy reads 16 low bytes beginning at $FFFD02 and thus reaches $FFFD20, the nominal TX RAM boundary in the comparison model. Do not infer an extra hardware RX word from this CPU copy.

The repeated selects and command sequences resemble external multiplexed input sampling, but neither an ADC nor a specific input has been identified. The access inventory gives concrete next tracing targets:

| Buffer cell(s) | Observed consumer PCs | Reads per PC in quiet replay |
|---|---|---:|
| $FF99BD/$FF99BE | $02FB9C/$02FBA0; $03A91E/$03A928 | 256 |
| $FF99BB/$FF99BC | $03ACCE/$03ACD4 | 256 |
| $FF99C7 | $0258FA; $02CC70 | 256; 128 |
| $FF99CC | $028F1E; $028F5C | 32 each |
| $FF99D2 | $03031A | 32 |

The common byte-copy instruction at $066292 writes each returned item into these buffers. The access counts include startup reads, where applicable; all values are model data.

### Paired byte exchange

At round 15 the submission at $053392 installs descriptor $FFA3F0, configuration $0231BA, for a six-entry in-place exchange at $FFA3A0–$FFA3A5. Command bytes are `9A 1A 9B 1B 9C 1C`, with CONT set on the first entry of each pair. TX RAM words are `0000 0000 0000 0100 0000 0000`. The CPU copies six low bytes without skipping any entry, after a total of 48 nominal clocks. The role remains unknown.

## Next investigation

The initial periodic-consumer trace and one-byte perturbation sweep are now recorded in [qspi_sensors.md](qspi_sensors.md). Continue tracing the supply-voltage candidate and gated four-sample average into actuator command publication, and identify the remaining unresolved bytes. Confirm what uses the paired buffer under nonquiet states. Resolve the remaining conditional polled and boot launch sites without assuming they execute during every reset.

For physical comparison, use the provisional [132-pin MC68332 package diagram](schematics/MC68332_QFP132_pinout.svg). Standard QFP132 MISO/MOSI/SCK are pins 43/44/45 and PCS0–3 are 46–49. Continuity and passive measurements on the actual board are needed before relying on these assignments. Logical PCS patterns can provide a recognizable signature in a passive capture. The photo and donor cannot establish the fitted peripheral identity or the actual PCM's software version.

## Run

From the repository root:

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/qspi_inventory.py "$BLACKBOX_BIN" --static-only
python3 -m unittest discover -s blackbox -p test_qspi_inventory.py -v
# In the same disposable environment as replay_reset.py:
python3 -m pip install unicorn==2.1.4
python3 blackbox/qspi_inventory.py "$BLACKBOX_BIN"
```

Use `--emit` with a new directory to regenerate reports instead of comparing them.
