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

On December 24, 2026 UTC, the verified Japanese build of [`580ba8bff3feb4a8edd40a744e1e590fec70814e`](https://github.com/HitboxHero/af/commit/580ba8bff3feb4a8edd40a744e1e590fec70814e) on `ai-decomp` matched **917,920 / 2,515,744 code bytes**. The generated report gives 36.48702%, rounded to 36.49% in the README. The separately sized C-function-body count is 904,496 bytes (35.95%), including 44,892 bytes of library C. The report counts 8,014 of 14,406 functions (55.63% by function count, not the byte-weighted progress target).

To reproduce the snapshot after building that revision, run `python3 -m mapfile_parser objdiff_report build/math3d-report.json --version jp` and read `matched_code`, `total_code`, and `matched_code_percent` under `measures`. Run `python3 tools/measure_c_function_bodies.py build/math3d-report.json` for the conservative C-body count.

The native system geometry translation unit was split into 87 separate fallbacks in [`48b09d9790b058b93dcd94f95f90b34deaea80c7`](https://github.com/HitboxHero/af/commit/48b09d9790b058b93dcd94f95f90b34deaea80c7), with native rodata owned by the C unit. Fresh extraction and both original ROMs established that the split earned **zero credit** (911,788 standard and 898,364 strict bytes unchanged). Forty-five real native C bodies subsequently matched, **6,132 original instruction bytes in both measures**. The functions include vector normalization, length and cross products, cosine, three-axis rotation, 2D/3D expanded bounding boxes, original collision wrappers and sphere overlap, Y/X projected triangle checks and a plane intersection projection wrapper. The native interpolation ABI puts the parameter before the result, unlike GameCube; native vector length uses the standard IDO double square-root intrinsic, not a single-precision approximation. Four independently compiled Codex candidates matched (two-coordinate solver, plane-intersection projection, face and corner outcodes); the latter preserves two identical bit tests documented by the native instructions. The native line position/direction layout has a size assertion. Forty-two remaining geometry functions are still assembly fallbacks; candidates that fail the compiler or full-ROM check are not counted.

Independent delta verified 45/45; aggregate audit verified **3,146 of 3,146**, 288,588 original instruction bytes since 25%, zero exceptions or added inline assembly. All five audit regression tests passed. A separate clean extraction/build from the original compressed ROM reproduced both original SHA-256 hashes and the strict report; all 419 linked source objects (321 nonempty text) matched text and normalized relocations. Zero incompatible-pointer diagnostics; no functional, localization, save or asset changes.

At the preceding [player-library checkpoint](https://github.com/HitboxHero/af/commit/96cc280c95c9bc9afcc08486426b56634d2e9adf), forty-five additional original player-library functions match, bringing this unit to 126 of 170. The pass added **3,876 original instruction bytes** and 3,884 standard matched code bytes (eight trailing alignment bytes explicitly counted only in the standard measure). It reconstructs native tool and tree queries, packed title-demo controller record access/reset/equipment, snowball callbacks, event restrictions, native item bank registration wrappers, texture/palette and animation DMA, and two shovel actor searches. Thirty-five supported local role aliases retain original linker symbols. Four additional layout assertions verify the native controller and callback records. Confirmed `Player.addressAbleDisplay`, `itemKind`, and `ableHandAllItemInDemo` replace address-only fields across their original actor/library users. Narrowing the public net-label argument to the signed callback byte changed five bytes in the existing Bee caller, so the external ABI remains unchanged while the native callback receives the required signed byte. Included read-only Codex analyzed shovel searches and the large aftermath function; two searches independently matched (NPC/completed snowman and ordinary ball), preserving N64 list ordering and native differences from GameCube. Rolling snowball search and large aftermath remain fallbacks.

The independent delta verified 45/45; aggregate audit verified **3,101 of 3,101**, 282,456 original instruction bytes since 25%, zero exceptions or added inline assembly. Five audit regression tests passed. Independent fresh extraction/build from the original compressed ROM matched both original SHA-256 hashes and strict report; all 418 linked source objects (320 nonempty text) matched text and normalized relocations. Original debug DMA strings are preserved in the compiler-produced read-only data. Zero incompatible-pointer diagnostics; no localization, gameplay, save or asset changes.

At the preceding [player request checkpoint](https://github.com/HitboxHero/af/commit/a2781bcf4e85f32c4052b875ed60ead0f441ee8c), fifty more native functions (3,732 original instruction bytes in both metrics) match in [`b16e7cb1a9c1c417eb471ec7a43406652cd5dc2f`](https://github.com/HitboxHero/af/commit/b16e7cb1a9c1c417eb471ec7a43406652cd5dc2f). Forty-eight are player-library routines: force-speech permission and label/reset, original talk/talk-end, hold, receive/give, furniture, door, outdoor, wash car, train, shock, push snowball, submenu checks, demo-walk order values and event-warp state. Two native player-actor callbacks for force-speech and clothing-change dispatch also match, with the native two-field talk-data interpretation. Original constructor assignments establish the callback offsets, and ten layout assertions protect the local views; the actor existence flag is set and cleared by the original constructor and destructor. Native return values were restored in nine shared request declarations, and corrected local signatures in ten actor files preserve the original code. Thirty-eight evidence-supported library aliases and two actor aliases retain original linker symbols; subsequent source-only reset naming was aligned exactly to the GameCube reference. Broad shared structure expansion did not preserve the full match and was not adopted. A read-only included Codex allocation diagnostic supplied alternative candidate layouts and comparisons; none of those follow-up resource candidates matched, so all remain fallbacks. No localization, gameplay, save format or assets changed.

The delta verified 50/50; aggregate audit verified **3,056 of 3,056**, 278,580 original instruction bytes since 25%, with zero exceptions or added inline assembly. Five audit tests passed. A fresh independent extraction/build from the original compressed ROM matched both original SHA-256 hashes and the strict report; all 418 linked source objects (320 nonempty text) agree in text and normalized relocations with the final named source, including the reconstructed floating-point demo-walk constant. Zero incompatible-pointer diagnostics.

At the preceding [player-library split checkpoint](https://github.com/HitboxHero/af/commit/8c337abffb30826ae3f5724322b5781abfeeae56), the native player library was split into 170 individual C fallbacks in [`c820845f91e2a72f0d5ea9ceaf4c687a0836342e`](https://github.com/HitboxHero/af/commit/c820845f91e2a72f0d5ea9ceaf4c687a0836342e), with original rodata owned by the C translation unit as required for native jump-table labels. The split received **zero credit**; both original ROMs matched with the previous 902,312 standard and 888,896 strict bytes. Thirty-three genuine C function bodies subsequently matched, adding 1,860 instruction bytes to both measures. These recover native animation and item resource-size selectors, face-selection calculation, actor lookup and pending action, clothing assignment, submenu requests and texture-animation lookup. Native player request index and changed flag are now named across their original callers; the 0x50-byte submenu request has three layout checks. Fourteen supported source-level role aliases preserve original linker symbols. Read-only included Codex analyzed the complex resource selectors and allocation sizing, and nine of its eleven tested candidates matched independently; failed candidates remain original fallbacks. Shared header propagation was deferred when unrelated native address relocations changed; local aliases and existing header declarations retain exact output.

The independent delta verified 33/33; aggregate audit verified **3,006 of 3,006**, 274,848 original instruction bytes since 25%, zero exceptions, no added inline assembly. Five audit regression tests passed. A separate clean final extraction/build from the original compressed ROM matched both SHA-256 hashes and the strict report; all 418 linked source objects agreed in .text and normalized text relocations (320 with nonempty .text). Zero incompatible-pointer diagnostics. No localization, gameplay, save or asset changes.

At the preceding [lost-property core checkpoint](https://github.com/HitboxHero/af/commit/a9a5be1c4c4c11caeaea109b48393116c4da4528), all eleven native lost-property core functions in `src/code/6D9D80.c` now match ordinary compiler-generated C. The original all-assembly unit was first split into individually identified assembly fallbacks in a fresh private extraction, and the zero-credit baseline [`5f6b9d570d1a4c51bdde4c84d7af59b1adad9df7`](https://github.com/HitboxHero/af/commit/5f6b9d570d1a4c51bdde4c84d7af59b1adad9df7) produced exactly the same 900,552 standard bytes and 887,140 strict C bytes and both original ROMs. Only the subsequent genuine C replacements advance progress: **1,756 original function instruction bytes**, 1,760 standard matched bytes including four alignment bytes. The read-only aggregate audit now includes this explicit zero-credit split baseline when auditing from an earlier revision, with duplicate paths eliminated and all existing original address, size, fallback marker, instruction, full-ROM and inline-assembly checks unchanged. Five regression tests pass. The aggregate audit verified **2,973 of 2,973** reconstructed functions since 25%, 272,988 instruction bytes, zero exceptions and no added inline assembly.

Native save item capacity is twenty; the reconstructed inventory logic accepts item types 1 and 2, whereas later GameCube accepts type 3 too. Native RNG selects five tool entries rather than GC six; stock signed comparisons, inclusive thresholds, original table data and seven-argument shop call are preserved. All core functions, including compaction, count, insertion, whole-acre transfer, four random category selectors, category dispatch, force restock and initialization, are now C. Confirmed public interfaces are centralized in `m_police_box.h` with old linker symbols preserved, and event/actor calls use established role names. Read-only Codex analyzed the more complex routines in tandem; subsequent native compiler tests validated the source incl. the full-block transfer and original declaration-order refinements. The final source commit also passed a completely fresh private extraction and build. Both original ROM SHA-256 hashes matched, all 319 executable project C objects had identical text and normalized text relocations to the incremental build, the strict C-body report agreed, and zero incompatible-pointer diagnostic lines were observed. No gameplay, localization, save layout or asset modifications.

At the preceding [police actor checkpoint](https://github.com/HitboxHero/af/commit/d277d767c0998a7b5b1c46f581ccf7009300d60c), ten additional native functions (1,576 instruction bytes) reconstruct police event-date/choice processing, lost-property conversational labels and exit handling, player-zone navigation, turning, and the original map handoff. The native lost-property count and compaction routines prove 20 u16 item slots at save offset 0xF3F4; the existing save size and layout are preserved. Nine native actor/player/save layout assertions and nine movement state identifiers, plus evidence-supported GameCube role names, preserve the original linker symbols. Read-only Codex identified the coordinate-local lifetimes in two navigation routines; both independently matched. Three other Codex candidates did not match and remain assembly fallbacks. The independent aggregate audit verified **2,962 of 2,962** reconstructed functions since 25%, 271,232 instruction bytes, no exceptions or added inline assembly. Both original ROMs rebuilt byte-for-byte and zero incompatible-pointer diagnostic lines were observed. An additional fresh independent source archive extraction and full build produced the original ROM hashes, the same strict C-body report, identical text and normalized text relocations for all 318 linked project C objects, and zero incompatible-pointer diagnostics. No localization, gameplay, assets or save changes.

At the preceding [postman checkpoint](https://github.com/HitboxHero/af/commit/c4583fcdec01045b31cd2e5ee4e48dbc10943d3e), thirteen additional native functions (2,512 instruction bytes) complete all 44 function bodies of the original postman actor; no function-level assembly fallbacks remain in that translation unit, though its data tables remain separate. The reconstructed original mail flags, recipient lookup, culling, movement, landing, delivery state and constructor use 40 evidence-supported source aliases, a 13-state native action enum and 13 target layout checks. The original code at `func_809749D0_jp` consumes three animation-init arguments, not four; the previous fourth parameter was unnecessary. Its native callback at offset 0x104 is now named `animation_init_proc`, with verified three-argument type propagated across 34 caller files and redundant casts removed. The native head-request callback's result and byte parameters are also typed. A parallel read-only Codex diagnostic supplied substantive hypotheses for three difficult postman functions; independent builds accepted the animation callback correction, message-expression order and action call after follow-through refinements. The independent aggregate audit verified **2,952 of 2,952** reconstructed functions since 25%, 269,656 instruction bytes, no exceptions or added inline assembly.

Because that batch changed shared callback declarations, a separate clean extraction and rebuild from the original compressed ROM was performed before publication. Both complete ROMs matched their original SHA-256 hashes, all 318 executable project C objects had identical text and normalized text relocations to the incremental build, the strict C-body report agreed, and zero incompatible-pointer diagnostic lines were observed. The native IDO ABI checks confirm the mail flags at 0xEF68, 0xF3E8 and 0xF3EA; the GCC host syntax checker's different aggregate alignment is not used as evidence of a native save offset. There were no functional, localization, game asset or save changes.

The earlier [22:15 room checkpoint](https://github.com/HitboxHero/af/commit/cf95271153485052b348e85397f93830d9dc5d4a) additionally underwent a fresh independent extraction from the original compressed ROM and full rebuild. Both original ROM hashes matched and all 318 executable project C objects had identical text and normalized text relocations to the incremental build. The independent strict C-body report agreed (879,000 bytes at that revision); zero incompatible-pointer diagnostic lines were observed. This extra clean check verified the unchanged house save layout and ownership of the recovered DMA source filename string.

The audit parser was corrected to constrain pragma matching to the changed diff line: formerly a deleted blank line could mistakenly classify the following unchanged context pragma as removed. An independent before/after source-pragma set comparison confirmed exactly 2,876 removals, matching the corrected parser; the still-present `func_80975DBC_jp` fallback was not credited. Three regression tests cover both blank-line cases and relocated pragmas (`python3 tools/test_verify_decomp_delta.py`). All ROM, symbol/address/size, original instruction, and assembly-marker checks remain unchanged.

### Clean extraction and conservative C-body measurement

An independent audit of the earlier `4ee8bf6` checkpoint identified a fresh-extraction linker defect: `RO_STR_80117A80_jp` was emitted once in the remaining title-demo assembly function and once in the standalone title-demo rodata segment. On December 23, a separate private source-only checkout of `2a444bd` reproduced both definitions. The symbol declaration now specifies `force_not_migration:True`, preserving the existing standalone rodata and leaving the original reference and instructions intact.

After the correction, a fresh extraction from the authorized original compressed ROM, compilation and link, followed by compression, all succeeded with the normal toolchain and checksum settings. Both complete outputs compared byte-for-byte with the original references. A separate comparison of all 318 linked project C objects against the previous incremental build found zero differences in text sections or text relocations. The ordinary report remained at 873,104 / 2,515,744 bytes. No ROM, compiler, build flags, checksum files or progress accounting were modified. The audit was a real fresh build, not a reuse of existing generated assembly or linked output.

The ordinary matched-code percentage follows the upstream reporting convention. It is not exactly the percentage of original instructions recovered as C, because it credits some alignment and library assembly. To expose the distinction without changing the ordinary metric, the separate read-only measurement counts individually sized code symbols in linked C objects, excludes assembly fallback markers, and determines library archive member source languages from the actual built object files.

```sh
python3 -m mapfile_parser objdiff_report build/strict-report.json --version jp
python3 tools/measure_c_function_bodies.py build/strict-report.json
```

At the December 23 clean build the conservative measurement was:

| Classification | Bytes |
|---|---:|
| Project C-function bodies (7,420) | 814,800 |
| Library C-function bodies | 44,892 |
| Combined individually sized C bodies | **859,692 (34.1725%)** |
| Library assembly (31 linked members) | 5,936 |
| Remaining library C-section bytes outside individually sized function symbols | 5,972 |
| Other credited project bytes | 1,504 |
| Ordinary project matched-code measure | **873,104 (34.7056%)** |

The strict count deliberately excludes unsized or otherwise unattributed bytes; they are not necessarily non-C or padding. The measurement was identical on the fresh and incremental builds. It complements the original instruction-range audit and full-ROM comparison; it is not a raw compiler-output audit, and byte identity cannot determine Nintendo's exact original source text. A follow-up native-type cleanup corrected actual Game/Game_Play and NPC actor-prefix callsites plus a redundant prototype-scope callback typedef. In a separate full rebuild, the 38 incompatible-pointer diagnostic lines observed in the initial clean build fell to zero, without suppressing diagnostics or changing ROM bytes. Other compiler warnings remain a source-quality backlog. Seventeen explicit unused stack-layout declarations were each independently tested for removal; all removal variants changed the original compiled bytes and were restored. These are documented compiler-frame reconstruction limitations, not functional changes or proven original source variables. Prefer replacing these with data-flow-supported original declarations or source structure; do not introduce new unused frame padding to increase the percentage. Upstream CI does not independently certify this fork; clean builds should be repeated on a separate checkout at milestones and after extraction configuration changes.

### 35% milestone clean rebuild

At the 35% milestone, a new private source-only archive of `cc0c2b3` was extracted and built from the authorized original compressed Japanese ROM, using the ordinary build instructions and checks. Both complete stock ROMs matched byte-for-byte, and all 318 linked project C objects matched the incremental build in their text sections and normalized text relocations. Both independently generated reports agreed: 880,776 / 2,515,744 standard matched-code bytes (35.01056%), and 867,364 individually sized C-function-body bytes (34.47743%) including library C. Fourteen new native IDO layout assertions passed for the Resetti actors and the original ten-byte response buffer. No compiler flags, ROM data, checksums or progress accounting were changed.

The aggregate delta audit from the 25% checkpoint verified 2,833 / 2,833 reconstructed functions, 251,456 instruction bytes, zero exceptions and zero added inline assembly. There were zero incompatible-pointer-type diagnostics in the fresh build; existing function-pointer-cast and other diagnostic categories still require normal source review.

### Independent matching audit

After building the revision, run `python3 tools/verify_decomp_delta.py 86669aa` (the December 21 verified 25% milestone). The tool identifies assembly fallback pragmas removed since that revision, confirms each function has the original linked address and size, checks the absence of its NON_MATCHING marker, and compares every original function instruction against both locally extracted and rebuilt ROM bytes. It checks the full compressed and decompressed ROMs and flags added inline assembly. It does not change source, ROMs, or the progress metric.

On December 22, the audit independently verified 951 reconstructed functions, 82,780 instruction bytes, zero exceptions, and no added inline assembly. Instruction-byte totals exclude padding and may differ slightly from the standard progress report. A reversible negative-control test changed a freshly matched music callback return constant from 1 to 2; the regular build's checksum correctly rejected the resulting one-byte ROM difference at offset 0x96487B. Restoring the source restored both exact ROMs. This confirms the reconstructed source is actually being compiled, rather than merely reusing a stock output. Byte identity establishes compiled equivalence, not proof of Nintendo's original variable names, comments, or exact source spelling.


### Shared function naming and binary verification

See [matching and maintainability](DECOMP_MAINTAINABILITY.md) for the 85/15 effort strategy and minimum quality gate, and the [decompilation technical-debt register](DECOMP_TECHNICAL_DEBT.md) for deferred evidence-driven semantic work.

Prefer the established GameCube decompilation names when the N64 instructions, data flow, tables, and callsites establish the same role. The original N64 code remains authoritative for signatures, values, timing, memory layout, and behavior. For example, [the player item, net, and fishing helpers](../src/overlays/actors/player_actor/m_player.c) now use the source spellings from [ACreTeam/ac-decomp](https://github.com/ACreTeam/ac-decomp/tree/09ca8e8b/src/game), while retaining an explicit C name-to-N64-linked-symbol cross-reference. This interim mapping preserves all assembly references and historical audit identities; it is not a new compiled implementation or an indication that a remaining assembly function is decompiled. The N64 uses 36 item kinds and original net interpolation parameters, rather than importing the larger GameCube tables and revised interpolation. The unmodified audit still verifies each removed fallback's actual address, instruction bytes and size, plus both complete original ROMs. Native field and enum names should remain unknown where evidence is uncertain.
