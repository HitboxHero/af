# Mechanics and research notes — not defects by default

The project notes contain many useful observations about first-generation GameCube code. Preserve them as research references without treating them as defects in the original Japanese N64 cartridge.

## Stalk Market prediction and turnips

The supplied GameCube transcript describes Sunday buying prices reportedly 70–129 bells per turnip, Monday–Saturday prices derived from seeded state, rare 8× Sunday-price spikes, and predictable patterns. These are **GameCube observations**; inspect N64 turnip manager, RNG seed, schedule and clock behavior before using the figures in a patch or guide. Predictable RNG alone is not a bug. The material mentions a nonspoilage exploit but provides **no reproducible sequence**, so this is not an active bug.

## Letters as gameplay

A villager-specific request to receive a letter can use different reward logic from ordinary language scoring in the GameCube research: rank 0–11, a length component, a three-word/nonrepetition component, and an attached-present component. For English, see `LOC-008` through `LOC-011`; test N64 applicability before implementing the GameCube-specific quest behavior.

## Famicom games and Controller Pak

N64 already contains Nintendo/Famicom minigame functionality and research into special Controller Pak notes, including Ice Climber. Existing shipped behavior is to be preserved in English; additional compatible games, safe missing-ROM paths and storage work are Enhanced research. Any reference to sample ROM names/headers is not an instruction to bundle copyrighted games. Original user research included Pak layout/formatting and physical device testing.

## Unused and development material

The notes mention paper airplane, whale, sickle, gold collision cube, debug clothing display, `SOLDIER1`, `SOLDIER2`, `OBA`, early Blathers/Wisp and dungeon maps. Source provenance is crucial: retail N64 assets, later GameCube assets and leak-only developmental data are not interchangeable. Do not call unfinished prototypes 'N64 bugs' until a feature exists in the unmodified playable ROM. The original source material also mentions in-engine developer mode research: https://jamchamb.net/2018/06/09/animal-crossing-developer-mode.html

## Sources from the submitted notes

- Original project vision/notes (2026-10-30) and appended technical transcripts (2026-11-05).
- `https://www.youtube.com/watch?v=EWWu0CNrMds` (later-release glitch descriptions; cross-check exact version before claiming applicability).
- `https://www.youtube.com/watch?v=R7WGwVzlMBk&t=320s` (paper airplane demonstration).
- `https://www.youtube.com/watch?v=VB0kLldqid0` (Spring Sports Fair / mortgage interaction).
- `https://github.com/Prakxo/ac-decomp/` (GameCube decomp, reference only).
- `https://github.com/zeldaret/af` (upstream matching N64 project).
- `https://nookipedia.com/wiki/Doubutsu_no_Mori%2B` (major GC additions absent from original N64).

**Important:** Videos and transcript explanations identify hypotheses, not independently verified N64 code facts. Attach concrete symbol addresses, hashes and test results as work proceeds.

## Additional preserved references and provenance

The source research was a mix of direct project ideas and game-specific transcriptions, not a fully validated set of reports. The documentary data should be treated as **candidate evidence** until reproduced against its specific version. Several transcript blocks duplicate the same cases; they have been consolidated above.

1. **Original project notes:** *Animal Forest 64 — Development Roadmap*, dated 2026-10-30, plus the appended documented bugs, tool ideas and video transcripts provided with this revision.
2. **Hunter R., “Fixing Animal Crossing's Broken Code”** (technical GameCube-focused source, timestamped chapters): https://www.youtube.com/watch?v=EWWu0CNrMds — remote sapling, sakura, flying snails, dump rating, coconut table, wrong item IDs, Tortimer diaries, oranges, lunar dates, prototype airplane.
3. **Paper airplane demonstration** (originally linked in notes): https://www.youtube.com/watch?v=R7WGwVzlMBk&t=320s
4. **Mortgage/Spring Sports Fair demonstration:** https://www.youtube.com/watch?v=VB0kLldqid0
5. **Animal Crossing developer mode/technical notes:** https://jamchamb.net/2018/06/09/animal-crossing-developer-mode.html
6. **N64 content and Controller Pak reference:** https://nookipedia.com/wiki/Doubutsu_no_Mori_%28game%29
7. **First-generation differences/reference features:** https://nookipedia.com/wiki/First_generation
8. **NES furniture/Controller Pak behavior:** https://nookipedia.com/wiki/NES_games

**Source limitations:** Original user notes include transcribed demonstrations without a direct URL for every clip. IDs, date ranges, percentage match, unusual mechanics and numerical claims are **research prompts** until traced to N64 code or an identified GameCube revision. N64 has no vanilla GameCube island, museum, Able Sisters or e-Reader hardware integration; therefore, those dependencies must not be reported as already broken in vanilla Japanese N64.

---

## Integration source

`Animal_Forest_All_In_One_README.md`, supplied from `C:\Users\Alex\Downloads`, integrated November 5, 2026; SHA-256: `890318ac60d002929e7275855398cc5139872d28e2a0cf801477e0017e528356`. Specifications were split without treating reports as verified facts. External links are preserved research citations; their contents were not independently revalidated in this documentation task. The supplied paper-airplane link retains its 320-second timestamp. No additional memory addresses or video timestamps have been invented.

## Previous README content ID migration

The supplied All-in-One establishes the canonical content IDs. Earlier uncommitted README labels map as follows; use subject and source revision when reading old notes.

| Previous README ID | Canonical ID | Subject |
|---|---|---|
| CONTENT-013 | CONTENT-020 | Title/K.K. audio |
| CONTENT-014 | CONTENT-016 | Visual refinements |
| CONTENT-015 | CONTENT-013 | Events |
| CONTENT-016 | CONTENT-014 | Golden tools |
| CONTENT-020 | CONTENT-028 | Custom villager import |

Previous localization IDs were also condensed; current LOC-001 through LOC-016 are defined only by [Localization](LOCALIZATION.md). In particular, old LOC-006 letter-quest references now mean LOC-010; ordinary scoring is LOC-008/009.

## Additional supplied links

- [N64 to GameCube additions](https://nookipedia.com/wiki/Doubutsu_no_Mori%2B).
- [Supplied upstream CI badge endpoint](https://github.com/zeldaret/af/actions/workflows/ci.yml/badge.svg?branch=main) (upstream only; README retains the original badge URL).

## Regional localization comparison

See [Animal Forest 64 - regional localization reference and implementation matrix](REGIONAL_LOCALIZATION_REFERENCE.md) for a source-linked version comparison covering original N64, GameCube +/US/e+, and the iQue Chinese port. It distinguishes English localization from later gameplay additions, records the keyboard and unknown iQue name limits, and gives asset/dialogue verification priorities.

## e+ Enhanced Edition inspiration (December 22, 2026)

- [Nintendo e+ official homepage](https://www.nintendo.co.jp/ngc/gaej/index.html) - original feature and historical service pages.
- [Nintendo SD town-lending instructions](https://www.nintendo.co.jp/ngc/gaej/sdcard/index.html) - PC-mediated asynchronous lending/return; home town becomes an empty shell while lent, with pocket inventory retained.
- [Nintendo e+ features](https://www.nintendo.co.jp/ngc/gaej/tasai/index.html) and [screenshots](https://www.nintendo.co.jp/ngc/gaej/shot/index.html) - content additions, private island without GBA, SD features.
- [Nintendo Object Delivery Center](https://www.nintendo.co.jp/ngc/gaej/obje/index.html) - original service page explicitly says object distribution ended. [Item exchange](https://www.nintendo.co.jp/ngc/gaej/exchange/index.html) ended as well; [code instructions](https://www.nintendo.co.jp/ngc/gaej/aikotoba/index.html) remain historical reference.
- [Analogue 3D Controller Pak guide](https://www.analogue.co/support/3d/guide/compatible-media) - player 1 virtual Pak requires SD and flushes at quit/power-off.
- [Analogue 3D firmware 1.6.0](https://www.analogue.co/support/3d/firmware/1.6.0) - Wi-Fi OS updates, time synchronization and optional analytics, not a documented game-facing networking API. Verify real supported interfaces before planning a feature.

Supplied e+ deep-dive transcript: multiple letters (1:39); new creatures, errands, delivery outcomes, lost items and medicine (3:52-5:05); best friends and live K.K. recordings/new secret songs (5:05-5:55); after-hours shop and reset center (6:05-6:39); island after mortgage payoff (7:02); outdoor objects (9:48-10:58); SD lending (21:12-23:04). Secondary evidence; check game/reference code before implementing exact prices, cooldowns, code lengths or state. E+ removed direct player-requested errands; we explicitly retain them from original N64. See ROADMAP.md and ENHANCED_EDITION.md for selected features and order.

## Japanese GameCube e+ supplementary source and dialogue reference

The optional [ACreTeam/afe-decomp repository](https://github.com/ACreTeam/afe-decomp) was cloned recursively and pinned to [56136b03437aa1e28a03cc496167f8051d3a6abe](https://github.com/ACreTeam/afe-decomp/tree/56136b03437aa1e28a03cc496167f8051d3a6abe), including the decomp-permuter submodule at efc5c5e7d9850f7267323b7dca6b41bc30a42d1f. The local reference uses the existing Japanese GameCube Rev 1 disc (GAEJ01_01). Its original image was left unchanged; the private working copy and extracted filesystem are outside the N64 checkout. Upstream's configure and Ninja build completed, and all five rebuilt executables (static.dol and foresta, forestd, foresti and foresto RELs) match the SHA-1 entries in [the revision manifest](https://github.com/ACreTeam/afe-decomp/blob/56136b03437aa1e28a03cc496167f8051d3a6abe/config/GAEJ01_01/build.sha1). The input RELs were Yaz0-compressed on disc and were separately decompressed for the build. No reference game files are included in this repository.

### Evidence priority

1. Original Japanese N64 Animal Forest: absolute authority for matching, behavior, memory layouts and binary accuracy.
2. US GameCube Animal Crossing: primary external reference for English wording, established names, shared code and readable organization.
3. Japanese GameCube Animal Forest e+: supplementary reference for Japanese-language ambiguities, later engine refinements, symbols and possible quality-of-life improvements.
4. iQue and other identified versions: additional evidence where applicable.

Agreement between two GameCube decompilations may reflect shared reverse engineering, not independent proof. Every N64 source change still requires the original N64 instruction-level audit and both full ROM comparisons. The e+ checkout is optional and is not a required N64 build dependency.

### Local-only organization

Paths are relative to the common external reference workspace, not the public checkout:

- `afe-decomp/`: upstream source, headers, symbols and revision configuration.
- `localization/extracts/gamecube_eplus_GAEJ01_01/`: private verified disc/executable/filesystem and archive extraction.
- `localization/tools/index_eplus_reference.py`: repeatable private source and BMG index tool.
- `localization/database/animal_forest.sqlite`: existing localization database, extended by eplus-specific tables without replacing N64 or US message tables.
- `localization/research/eplus/`: index report, verification and private reference notes.

Index snapshot: 6,674 source/header files, 65,559 declaration candidates, 77,932 upstream symbol entries (23,366 function symbols), and 80 literal message call sites. Eleven BMG banks contain 32,071 records, of which 22,328 are in the main dialogue bank. Raw payloads, IDs, offsets, control/tag bytes and names are preserved with round-trip validation. Kana readings and tag interpretations are provisional where glyph mappings or branch/speaker metadata are not yet proven. Same-numbered message IDs across releases must not be treated as matches. Raw dialogue, executable outputs, generated index data and assets remain private.

### Initial confirmed engine differences

- [Player name capacity](https://github.com/ACreTeam/afe-decomp/blob/56136b03437aa1e28a03cc496167f8051d3a6abe/include/m_personal_id.h) and [town name capacity](https://github.com/ACreTeam/afe-decomp/blob/56136b03437aa1e28a03cc496167f8051d3a6abe/include/m_land_h.h) are both six in e+, unlike the eight-character US GameCube limit. Its [editor](https://github.com/ACreTeam/afe-decomp/blob/56136b03437aa1e28a03cc496167f8051d3a6abe/src/game/m_editor_ovl.c) contains radial keyboard drawing, so e+ is not a drop-in English keyboard model.
- [Choice string buffer](https://github.com/ACreTeam/afe-decomp/blob/56136b03437aa1e28a03cc496167f8051d3a6abe/include/m_choice.h): 66 bytes in e+. This is a useful later implementation reference, not proof of 66 displayable glyphs or an immediately safe N64 expansion.
- e+ message archives contain BMG banks with encoded tags and Japanese glyph resources, not the US offset-table format. Retain release-specific control metadata and compare by scene, speaker, branch, substitutions, and page flow; uncertain relationships remain research candidates.

For later optional features, the existing [Enhanced Edition roadmap](ENHANCED_EDITION.md) and private e+ research backlog carry inventory, input, dialogue, movement, menus, storage, map and NPC investigations. Do not implement later behavior as part of original Japanese matching decompilation.


## Supplementary community localization reference: AFTR (Oprel)

- Repository: https://github.com/oprel/AFTR (public fork of zeldaret/af). As of 2026-12-24 UTC, verified remote main SHA: `d6f7d56b65f545b915ab032dd333ce1161a0e225`. [Pinned README](https://github.com/oprel/AFTR/blob/d6f7d56b65f545b915ab032dd333ce1161a0e225/README.md).
- The maintainer reports approximately 19,500 matched bank strings of roughly 20,000, including non-dialogue banks. This denominator and a matching relationship are not evidence that every line is correct or rendered correctly, and are not comparable to our native binary code percentage. Reported completed work includes expanding option labels, proportional text, item names to 16 characters, NPC names to eight and default Latin input. The eight-character claim is for NPCs, **not** proof of expanded town/player-name save storage.
- The pinned README still identifies GC-style keyboard, extended mail save storage, longer catchphrases, larger-than-1 KiB message entries, text spacing and remaining hardcoded regional strings as unfinished. The linked repo contains a patch but no verified gameplay release is established here; no patch, assets, ROM, or dialogue data were retrieved or adopted.
- Treat as a supplementary source-only research reference, not an authority over original N64 matching. Review actual implementation, provenance and licensing before reuse. Compare the choice capacity, glyph geometry, and regional time/date handling selectively when localization scope reopens. Explicitly test Nook's tutorial letter submission, delivery and completion plus save/reload and longer-mail bounds using disposable save files before English 1.0. A report of save stability is not a substitute for these checks. Do not alter the original user's save or Controller Pak.


### Additional community matching source references (December 24, 2026)

Source-only investigation of public forks identified 16 pinned useful branches. The private inventory verifies 147 source and metadata blobs (CC0 licenses present) and identifies 130 missing candidate functions / 28,132 native bytes. These are **candidates, not matched progress**. Each must be adapted to native layouts and independently checked; do not import binary assets or patches.

- [AngheloAlf board_ovl](https://github.com/AngheloAlf/af/tree/e94c5e76fdea163f91d65b031e25995f4c3b3d20): bulletin-board input/rendering, not a replacement keyboard; nonmatching/non-equivalent fallbacks remain.
- [hensldm mflash](https://github.com/hensldm/af/tree/0c7f78161b5c842b3df9b749911ba2f394c5d0e4): native Flash routines, some explicitly incomplete.
- [ellie-fisher shop](https://github.com/ellie-fisher/af/tree/d14d1c568f36bf6161444e95cd568170a357cae4): original shop actor.
- [Kelebek1 quest manager](https://github.com/Kelebek1/af/tree/f2b66aeb): original quest routines.
- [kuchenmitsahne random-field overlay](https://github.com/kuchenmitsahne/af/tree/657f0ed1): field generation overlay.
- Other actor references include inspectredc indoor, igloo and Douzou; some declare non-equivalence. Use established names where supported, never count until the original N64 binary and strict C-body evidence verify.


## January 1 historical bug and regional-change review

- [Cuyler’s published Deluxe feature page](https://cuyler36.github.io/acdx/features/) and [changelog](https://cuyler36.github.io/acdx/) are inspiration and reports, not permission to extract or copy private code/assets. Independently implement approved native features and give appropriate credit. Changelog reports from later versions are candidates until native evidence exists.
- [Nookipedia glitch index](https://nookipedia.com/wiki/Glitch) points to version-specific community reports; [loan/event demonstration](https://www.youtube.com/watch?v=VB0kLldqid0), [tabletop demonstration](https://www.youtube.com/watch?v=8a44WU8TRRM), and [NPC collision demonstration](https://www.youtube.com/watch?v=pclXno0nNdY) are cited reference leads, not independently replayed in this pass.
- [Firsthand original N64 report (April 2025)](https://www.reddit.com/r/AnimalCrossingGCN/comments/1jz1ww9/) mentions fruit selling crash and out-of-bounds fishing, insufficient detail for reproduction; battery failure is a hardware condition, not automatically a game bug.
- [Pinned local GameCube source revision](https://github.com/ACreTeam/ac-decomp/tree/09ca8e8b5b24e6ab44047ee980cf0088ad7ecb4c) contains explicit BUGFIXES annotations. The native source was inspected at the audited 6b53b54 checkpoint; exact primary source findings are linked per ticket. Not all GameCube annotations apply: later museum/island/password/ARAM/e-Reader features, optimized renderer or port-specific fixes are feature-gated. For a broad second pass, triage field allocation, collision registration, shop state, camera/view, NPC pointers/indices, item category and foreground checks, weather/effect table bounds, room evaluation, event status/handbill flags, title-demo table bounds and per-version comparisons. Report testable native leads individually rather than declare all guards genuine bugs.
- [Regional matrix](REGIONAL_LOCALIZATION_REFERENCE.md) remains the evidence list from the six supplied TCRF captures; [regional ledger](REGIONAL_CHANGE_LEDGER.csv) records individual subjects, reason hypotheses and native/US mapping fields. Cultural localization only; retain original noncultural/rights/censorship changes unless separately decided, and do not assume original assets are licensed for distribution.

**Deluxe access clarification:** Cuyler’s [published features](https://cuyler36.github.io/acdx/features/) and public GameCube decomp contributions are available as research. [Nookery credits](https://github.com/flyngmt/Nookery#credits) describe its developer being privately granted Deluxe source; this project has no such grant and must not claim access, obtain private materials indirectly, or import them. Public, authorized source and documented observed behavior may guide independent native fixes; verify licensing/provenance for any reuse. Ask Cuyler before using any nonpublic work; no contact authorized at this stage.
