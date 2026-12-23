# Technical plan, phase gates, and testing

**Invariant:** the source-matching Japanese build is a preservation baseline. Neither English translation nor gameplay modifications can be committed into that reference branch. English is the stable, faithful variant; Enhanced inherits it and adds isolated features.

## Workstreams

### TECH-001 — Matching reference and clean branch model
- **Work:** Pin JP reference ROM hashes, source compiler/tool wrappers, matching output, and isolate match/english/enhanced branches. All normal decomp commits leave the reference output bit-identical.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-002 — ROM-size/bank/resource expansion
- **Work:** Measure current 16 MiB usage and prototype 32 MiB only when justified; assess DMA tables, relocations, compression, boot compatibility and flashcart/physical cartridge behavior.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-003 — Save versioning and migration
- **Work:** Design version/checksum/backup/upgrade paths for all human residents and town state; preserve original item IDs and letter/Controller Pak data; reject unsupported versions without writing over them.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-004 — Stock RAM/performance budgets
- **Work:** Profile CPU/RSP/RDP, graphics heap, scene maps, actors, audio and 4 MiB behavior; optionally benchmark 8 MiB Expansion Pak if an enhancement benefits.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-005 — Asset and compression pipelines
- **Work:** Version source/asset manifests, validate extracted sizes, compression/decompression and dynamic load/evict timing, and test against constrained memory.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-006 — N64-appropriate rendering optimizations
- **Work:** Research N64 homebrew techniques and adopt only benchmarked wins with consistent lighting, geometry and camera behavior; avoid speculative engine rewrites.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-007 — Stable IDs and map/actor namespace
- **Work:** Allocate consistent IDs to new actors/items/rooms/messages and assert table bounds. No original save-data field may be silently repurposed.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-008 — Clock/calendar/event scheduling
- **Work:** Test N64 cartridge RTC, bad battery/reset behavior, midnight, leap day, seasons and long periods. Improved year ranges or new holidays are separate Enhanced decisions.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-009 — Famicom/NES and Pak loader integrity
- **Work:** Document available original emulator, Pak filesystem data and ROM-size/mapper checks; reject absent/invalid slots safely without bundling unauthorized game assets.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-010 — Optional networking interface
- **Work:** After offline snapshot/export CONTENT-021 works, prove documented Analogue 3D or flashcart game-visible interface using disposable copies. Vendor guide documents player-1 virtual Pak saved to SD at quit/power-off; firmware 1.6.0 documents Wi-Fi OS updates/time sync, not N64 game networking. Neither proves direct filesystem access or town export. Prefer manual file exchange first; optional Wi-Fi transport after validation. No proprietary firmware changes, unverified network API, automatic upload or required online boot.
- **Acceptance:** device/firmware/interface evidence, schema/checksum, capacity, replay/power-loss and safe rollback logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-011 — Protected localization catalogs and incremental builds
- **Work:** Use reviewed JP↔EN message master, chunk/context lookup and protected writes, versioned manifests, reproducible ROM output and an automated change report.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

### TECH-012 — Regression and original-hardware qualification
- **Work:** Build test matrix for multi-resident save, RTC, game state, full inventory, town boundaries, dialogs, letters, NES, seasonal events and frame pacing.
- **Acceptance:** reproduction/instrumentation logged, any relevant N64 build and original-hardware regression passed.
- **Status:** Planned (reference work may already be in progress; verify against repo).

## Build and compatibility policy

Keep Japanese matching, English and Enhanced outputs, asset manifests and test reports distinct. The code-line names in the roadmap are proposed; inspect current build configuration before adding targets. English and Enhanced must not overwrite reference output or change its expected hashes. Do not run ROM builds for documentation-only changes.

TECH-003 owns version/checksum/backup/migration and unsupported-version rejection. Define original Japanese ↔ English text compatibility explicitly; do not promise reverse conversion. Enhanced migration must preserve original item IDs, town layout, all four residents, house storage, letters and attachments. Never silently write incompatible state into a legacy save.

TECH-008 includes researching post-2030 calendar support as an Enhanced decision, independently of any verified original calendar fix. TECH-009 includes 32 KiB Controller Pak filesystem/reserved-page limits, NESINFO, Yay0, mapper and decompressed-size checks. TECH-006 may evaluate Kaze Emanuar-style optimization concepts only through N64 benchmarks.

## Fork progress provenance

On December 23, 2026, the verified Japanese build of [`e4952354e34463760e7826fcfc6099b4f9288942`](https://github.com/HitboxHero/af/commit/e4952354e34463760e7826fcfc6099b4f9288942) on `ai-decomp` matched **872,648 / 2,515,744 code bytes**. The generated report gives 34.6875%, which the README badge rounds to 34.69%.

To reproduce the snapshot after building that revision, run `python3 -m mapfile_parser objdiff_report build/player-native-request-bed-report.json --version jp` and read `matched_code`, `total_code`, and `matched_code_percent` under `measures`.


### Independent matching audit

After building the revision, run `python3 tools/verify_decomp_delta.py 86669aa` (the December 21 verified 25% milestone). The tool identifies assembly fallback pragmas removed since that revision, confirms each function has the original linked address and size, checks the absence of its NON_MATCHING marker, and compares every original function instruction against both locally extracted and rebuilt ROM bytes. It checks the full compressed and decompressed ROMs and flags added inline assembly. It does not change source, ROMs, or the progress metric.

On December 22, the audit independently verified 951 reconstructed functions, 82,780 instruction bytes, zero exceptions, and no added inline assembly. Instruction-byte totals exclude padding and may differ slightly from the standard progress report. A reversible negative-control test changed a freshly matched music callback return constant from 1 to 2; the regular build's checksum correctly rejected the resulting one-byte ROM difference at offset 0x96487B. Restoring the source restored both exact ROMs. This confirms the reconstructed source is actually being compiled, rather than merely reusing a stock output. Byte identity establishes compiled equivalence, not proof of Nintendo's original variable names, comments, or exact source spelling.


### Shared function naming and binary verification

Prefer the established GameCube decompilation names when the N64 instructions, data flow, tables, and callsites establish the same role. The original N64 code remains authoritative for signatures, values, timing, memory layout, and behavior. For example, [the player item, net, and fishing helpers](../src/overlays/actors/player_actor/m_player.c) now use the source spellings from [ACreTeam/ac-decomp](https://github.com/ACreTeam/ac-decomp/tree/09ca8e8b/src/game), while retaining an explicit C name-to-N64-linked-symbol cross-reference. This interim mapping preserves all assembly references and historical audit identities; it is not a new compiled implementation or an indication that a remaining assembly function is decompiled. The N64 uses 36 item kinds and original net interpolation parameters, rather than importing the larger GameCube tables and revised interpolation. The unmodified audit still verifies each removed fallback's actual address, instruction bytes and size, plus both complete original ROMs. Native field and enum names should remain unknown where evidence is uncertain.
