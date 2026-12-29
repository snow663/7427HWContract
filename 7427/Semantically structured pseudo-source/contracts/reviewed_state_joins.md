# Reviewed state joins: startup, REF and output timers

Initial bounded ownership register; not a complete alias census. Factory raw addresses remain authoritative.

| Storage | Width / mask | Producer / consumer and lifetime |
|---|---|---|
| 0000 | byte, FE cause bits; bit01 separate | FC04/09/11/1A/1F/24/29 cause RMW; retained validation may clear causes |
| 0050 | byte, bit20 / bit01 | 7513 pending latch set unless 0044.4; 751B separately samples bit01 for MAP |
| 082E | byte | 752B ADC sample write; consumer review pending |
| 081F | word | 77CA/77FA delay read, minimum six; producer review pending |
| 0821 / 0823 | word each | 77D8/7808 armed publication, compare and rereads; 78CD/7931 compare, 78D3/7937 reload |
| 0825 / 0827 | word each | 789A/78B2 and 78FE/7916 extension publication; compare/reload; crank producer review pending |
| 0250 | word | pulse input to OC4/5; REF producer review pending |
| 023A | word | shared reservoir read only when 0046.0 set and PORTA high; clear after extension store |
| 0046.0 | bit | 84B6 set / 84B1 clear per legacy timer analysis; 7886/78EA sampled, 78A2/7906 clear; producer review pending |
| 0203 | word | CE81 sample, CE86 baseline subtraction, CE8F advance even on rejection |
| 020D | byte | CEB0 read only on first-sum no carry, CEB7 saturated observation store; consumer pending |
| 0062 | byte | REF and OC1 coordinate; OC1 reloads for bias |
| 029B | word/high byte | 747B/74A7 refresh cursor writes, 74AD byte clear |
| 02D1 | word | 74C3 read, 74C8 conditional reread, 74CD watermark write |

0250/023A/0046.0 are shared; no duplicate reservoir. TFLG1/TFLG2 W1C is not ordinary RAM. Interrupt arbitration, physical timer edges, bus timing and remaining aliases open. Evidence: batch 08–11 modules; docs/analysis/FACTORY_OUTPUT_TIMER_IMPLEMENTATION.md; pseudo-source/reference/ref_event_contract.md and oc1_knock_contract.md.
