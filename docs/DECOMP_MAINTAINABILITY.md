# Matching and maintainability

This policy applies to the original Japanese N64 matching branch. It does not authorize changes to game behavior, the English edition, save format, or enhancements. The goal is human-quality C comparable to established community decompilations, while pursuing 70% standard matching progress by December 31, 2026 (a stretch objective; matching integrity takes precedence over the date).

## Productive effort

Aim for approximately **85% new genuine matching C / 15% semantic recovery and maintainability**. This is a flexible effort allocation, not a quota per commit, a measured historical time split, or a replacement for validation. A build or correctness issue takes precedence over both. Prioritize high-yield native function families across flexible multi-file passes. Improve related existing source when new callees, callers, layouts or upstream evidence make the improvement economical. Avoid repeating unchanged reviews or unsuccessful variants without a new hypothesis.

### Minimum standard at initial matching

- Use genuine C compiled by the normal original toolchain. No embedded instructions, opaque instruction arrays, artificial padding, compiler manipulation, checksum changes or progress-accounting tricks.
- Preserve reproducibility and both original full ROM outputs. Independently verify newly removed fallbacks and both full ROMs for each consolidated pass; audit historical aggregate ranges once or twice daily. Keep the ordinary and strict C-body progress measurements distinct.
- Follow [project style](STYLE.md); use correct known signatures, scalar widths, callback types, layouts and established names. Investigate newly introduced incompatible-pointer diagnostics rather than silencing them.
- Prefer original or established GameCube names only where native instructions, data flow, callsites, tables and layouts support the same role. Preserve original address/linker identity for historical checks. Use neutral address/offset labels for genuinely unknown functions or fields. GC US and e+ are references, not authorities for N64 binary behavior; agreement between the two can reflect shared research.
- Record unusual compiler constraints, genuine platform differences, important uncertainty and failed matching approaches while evidence is at hand. Do not invent semantic names or recreate unsafe/undefined C simply to match.

### Defer until additional evidence warrants it

Uncertain names, full structures, enums and constants, comprehensive subsystem documentation and detailed semantic reconstruction are legitimate later work. Leave precise known offsets and types in place where available. Store a short register entry only for an unresolved issue involving expensive rediscovery or an actual blocker; every anonymous function need not have an individual entry.

### Separate metrics

- **Binary matching:** existing standard matched code and strictly sized C-function bodies, with denominator, source commit and independent audit numbers in [progress provenance](TECHNICAL.md#fork-progress-provenance). A byte match is evidence of compiled instruction equivalence, not proof of the original source spelling or full semantic understanding.
- **Semantic understanding:** record evidence-backed, partial or deferred status for selected subsystems in the [register](DECOMP_TECHNICAL_DEBT.md). Track resolved roles, layouts and unknowns separately from binary counts. Do not invent an overall semantic percentage; define and independently enumerate a stable denominator before reporting one.
- **Maintenance:** track concrete debt closed, new constraints documented, and batches of source-level names/types propagated. A matching-only pass can make genuine progress without claiming semantic closure.

When context improves, revisit the relevant entry, propagate confirmed names/types through declarations and affected callsites in a coherent batch, preserve native binary identity, and re-run the same checks. Close an entry with the supporting evidence and revision; retain the record to prevent rediscovery. A clean compile is not enough to claim semantic equivalence, and a correct name is not permission to change the original behavior.

## Current reference hierarchy

1. Original Japanese N64 ROM and native behavior.
2. US GameCube source for shared logic and English-localization research.
3. Japanese GameCube e+ for supplementary context and later revisions.
4. Other references, including iQue, only with version-specific evidence.

Keep proprietary assets, binaries and extracted dialogue outside this public repository. See [references](REFERENCES.md) and [technical verification](TECHNICAL.md).
