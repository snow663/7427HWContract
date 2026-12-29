# Factory disassembly fidelity — Phase 1 acceptance contract

Approved direction, 2026-12-03. Applies to the BMHM $31 resident ROM on
the canonical `main` branch (formerly `work/pseudo-source-development`). Supersedes the earlier assumption that the
pseudo-source is a replacement firmware deliverable. Preserve the frozen legacy
`pseudo-source/` tree; ongoing semantic admission belongs to the separately
maintained semantic source and review records. See [current working state](../WORKING_STATE.md).

## Three independent phases

1. **Disassembly-faithful pseudo-source** (current priority). Represent the
   entire resident factory program, including transmission, emissions,
   diagnostics, startup, interrupt handlers and optional call sites. This is
   a source reconstruction, not a target port.
2. **Native firmware conversion**. Select storage layout, ABI, compiler,
   linker, entry stubs and device providers. Do not change the authoritative
   Phase 1 representation simply to make the target compile.
3. **System equivalence and qualification**. Persistent ROM/C and dual-BIN
   comparisons, peripheral models, bench and vehicle validation, timing
   and release qualification. Feature removal follows a documented factory
   baseline and remains a separately reviewed derivative.

Host differential testing may help Phase 1 by finding translation errors.
A failed test must be investigated: source errors block Phase 1; proven
fixture, native ABI or device-model limitations belong in later phases.
Neither host compilation nor a passing test count is a completion criterion.

## What must be represented

The original ROM bytes outrank decoded instructions, which outrank control/
data-flow deductions, pseudo-source, names and comments. HAC names are
hypotheses, not independent proof. Preserve widths, signedness, wrap,
saturation, flags (including live carry and condition codes), stack-local
effects, indirect and indexed accesses, branch predicates and destinations,
call/tail-call/return/RTI/WAI behavior, order and repetition of RAM, ROM and
device accesses, interrupt mask changes, scheduler order, calibration
selectors and table indexing. Preserve observable delay instructions and
timing dependencies symbolically where necessary; physical timing
qualification is not required here. Do not substitute convenient algorithms
or silently simplify an apparently redundant operation.

C-like notation, explicit machine-state expressions, and bounded assembly
annotations are all acceptable. An address may be represented inline, in
a shared helper, or as a low-level statement; one C function per ROM entry
is not required. Unknown engineering meaning may remain labeled UNKNOWN if
the raw operation is faithfully represented. Unknown *resident instruction
behavior*, missing branch effects or uncertain executable/data classification
remain open. Do not replace these with successful no-ops.

For out-of-image code, represent the call site, target or target expression,
admission condition, machine state at the call, caller-visible return
handling, known clobbers and potential unknown effects. Mark what the image
cannot establish explicitly; no fabricated external implementations are
required. For in-image targets discovered through an indirect call, extend
the resident mapping as evidence permits. This bounded resident-source
claim is not a guarantee of arbitrary external code behavior.

## Current worklist (baseline 5acbd852)

465 indexed C routines; 253 known resident entries, with 242 implemented
but not behaviorally certified, 8 justified RTS replacements and 3 partial
entries in the existing functional inventory. No missing resident bodies in
that inventory. These counts are not a fidelity percentage.

- $7100: translate the complete reset path through WAI, manufacturing test,
  retained RAM handling, stack, register setup, flags and called routines.
  Native startup execution is a later obligation.
- $AE85: represent all eight ordered prefix calls and F781/F64E tail with
  shared state and conditions. Reconcile staged PR #58 against canonical
  source; distinguish source mismatches from fixture limitations.
- $F5DC: document and represent signature qualification, $180C call and
  return handling, without inventing the external body.
- Review all external call sites, the RAM[$038E] dynamic callback, alternate
  instruction candidates, control edges, vectors and the ROM region map.
- Audit existing translations for semantic fidelity, including all eight
  RTS replacements and their call/return/delay semantics.

## Evidence and gates

The new ledger is independent of the existing functional-equivalence
inventory. It inventories each recorded rooted instruction, control edge,
resident entry, external frontier site, alternate instruction, vector and
ROM region. A source review may cover several rows together. Record exact
row identities and SHA-256 fingerprints, referenced source files/line spans
and file hashes, reviewer, and a substantive rationale explaining how the
operation or classification is represented. Region reviews must address
code/data boundaries and the completeness of the mapped resident program;
extend the underlying maps if new code is found. External reviews may use
documented unknown effects; data regions need classification evidence rather
than invented C code. No review is automatically inferred from a routine
name, address range, green test or current functional classification.

Run:

    python tools/source_fidelity/check.py
    python tools/source_fidelity/check.py --catalog
    python tools/source_fidelity/check.py --require-complete

Report mode is informational; require-complete returns 1 for incomplete
review coverage and 2 for malformed/stale evidence. A zero result is a
reviewed ledger closure over the recorded universe, not a machine proof of
semantics or a native readiness certificate. Reviewers must confirm the
underlying ROM structural scope; counts alone do not prove that scope.
The review ledger starts without new semantic certificates; this is not zero reconstruction. The [fresh reconstruction baseline](../audit/PSEUDO_SOURCE_RECONSTRUCTION_BASELINE_2026-12-03.md) records existing source-reference coverage and the actual review candidates. Review groups are invalidated if the referenced
source content or map rows change.

Existing functional readiness is unchanged and remains independent:

    python tools/audit/build_equivalence_inventory.py --check --require-complete

Its native/whole-system blockers are not Phase 1 completion blockers merely
because they appear in its inventory. Its historical findings and safeguards
are preserved. A successful source review must never promote a functional
certificate automatically.

## Supplemental address accounting (2026-12-03)

All 14,523 rooted starts and 44 alternate starts have been accounted for
by source references or explicit machine-state pseudo-source. See
[reconciliation](../audit/ALTERNATE_RECONCILIATION_2026-12-03.md). This
closes the address-accounting axis only, not independent semantic review.
The unified per-PC inventory is generated by baseline.py. Existing module
bodies remain intact; supplements describe literal effects not expressed
by host interfaces. Reconcile actual semantic differences during review.
