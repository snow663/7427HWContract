# Batch 40 — Resident SCI interrupt, receive and transmit

Baseline `6143183`. This batch adds 321 instruction starts across 14 modules. It covers the resident interrupt at $F7EA–$F821, the transmit and receive continuum at $F822–$FA5A, and the separately scheduled broadcast producer $F5E8–$F64D present in the same differential. The lifetime and service consumers from Batch 39 retain their previous scope.

| Factory scope | Reviewed behavior |
|---|---|
| $F5E8–$F64D | Gate against addressed sessions, fetch the descriptor through the unscaled phase offset and preserve the optional precopy, deferred request and driver-enable order. |
| $F7EA–$F821 | Test the enabled receive, transmit-empty and transmit-complete stages in priority order. Each selected stage can return without consuming a lower-priority cause. The native exit restores the interrupt frame. |
| $F822–$F90A | Preserve biased length, command byte, payload formats, pending companion and checksum order. Send through the data register before updating the checksum and count. Switch to completion waiting after the checksum. |
| $F90B–$F9BC | Read status and data, clear receive age, identify the descriptor, qualify length, and dispatch payload stores. Require a zero checksum accumulator at the checksum position. |
| $F9BE–$FA5A | Publish the accepted identifier, apply the selected command effects, and branch to reply startup or native reset. Keep the earlier publications on abort. |

## Significant findings

- **SF-159.** A selected higher-priority SCI enable can suppress a ready lower-priority event. With the receive enable set and its ready bit clear, the handler returns even with transmit ready. The transmit-empty enable similarly blocks transmit completion when its own ready bit is clear. The directed IRQ tests verify register, CCR, stack pointer and PC restoration through $F821.
- **SF-160.** The checksum, transmit-empty finish and transmit-complete release happen on separate interrupts. The checksum takes priority over an unconsumed companion. The following transmit-empty pass writes SCCR2=$40 and leaves the driver asserted. The completion pass writes $26 and clears only the SCI driver bit in the board word, preserving its high-byte fuel trigger bit.
- **SF-161.** A rejected checksum retains the addressed session and already stored payload. The directed bad frame clears count/checksum and descriptor while retaining the preceding accepted ID, selector and the current frame's buffer bytes. Receive age is refreshed.
- **SF-162.** Broadcast indexes $518F with the unscaled phase byte. The 33 stock schedule bytes are zero. A supplied descriptor at the phase-one overlapping word demonstrates precopy before transmit enable. When busy, the same poll sets the deferred bit without sending another ID.

## Verification

The serial C/ROM suite compares register transactions and RAM publications for SCI control and status, byte-count and checksum boundaries, descriptor formats, broadcast, and representative requests. Its interrupt-body comparison stops before hardware RTI. Four directed native tests use the actual $FFD6 vector, exercise the RTI boundary, and verify transmit completion, rejected-frame retention and the broadcast precopy order. Together the traces reach all 321 newly admitted starts.

Physical SCI timing and peripheral side effects outside the representative replay conditions remain open. The factory-cycle code at $FA5B and later factory action branches retain separate scope.

**Checkpoint.** Follow the factory-cycle entry and its staged ADC/input checks through the distinct manufacturing-mode action routing.
