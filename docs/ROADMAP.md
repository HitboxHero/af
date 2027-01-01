# Development roadmap

## Two editions, one matching reference

| Build | Intended result | What belongs in it | What does **not** belong |
|---|---|---|---|
| **Japanese matching reference** | Readable C that reproduces the original Japanese N64 ROM byte-for-byte. | Decompiled C, symbol/struct accuracy, toolchain verification. | Gameplay or text changes. |
| **Animal Forest 64 — English Edition** | The N64 game as if it received an official, technically polished English localization. | Complete English dialogue, menus, letters/input, English Animalese where practical, selective minor interface QoL (QWERTY, faster dialogue reveal, clearer map labels), regional Wishing Well/art/calendar adaptations for cultural localization (LOC-012/017), and **bugs actually verified in N64**. | Museum, Blathers, Able Sisters, island, new house upgrades, expanded items, bulk selling or new gameplay mechanics. |
| **Animal Forest 64 — Enhanced Edition** | The fullest coherent first-generation-style Animal Crossing experience feasible on original N64 hardware. | Inherits English, adds curated GameCube/e+ mechanics, museum/island/house/content, QoL, restorations and optional experiments. | Unnecessary peripherals or unstable systems; physical e-Reader card support is not planned. |

**Preservation rules:** keep the original N64 four-human town design, event mechanics and seasonal pacing in English. Localize equivalent native settings, cultural presentation and dates as Nintendo of America did, including the Wishing Well; explicitly map each event and protect progression. Enhanced adds new events and optional Japanese regional variants. The original Japanese reference remains byte-identical. Try for the stock 16 MiB ROM in English where feasible; investigate 32 MiB for Enhanced only if needed. Prioritize stock 4 MiB N64 RAM and cartridge/RTC compatibility; measure optional Expansion Pak gains rather than assuming them.

**Vanilla design reference (Dec 28 hardware testing):** Dongwu Senlin demonstrates an N64-derived localization with a grid keyboard and selective interface improvements while retaining the core game, including single-item sales. English Edition follows that preservation philosophy, using US GameCube wording and presentation as the localization authority; the original Japanese N64 remains the matching authority. Larger new features and bulk transactions remain Enhanced candidates. Eight-character English names still require independently validated storage changes.

## Project goals and progress order

- [ ] **Matching decompilation:** reconstruct N64 code in maintainable byte-identical C; fix names/structs and preserve reference hashes.
- [ ] **English localization:** every reachable dialogue, interface string, item/event name, controllable text-entry field, letter scoring and Animalese behavior correctly adapted.
- [ ] **Verified N64 fixes:** comprehensive first-generation historical bug sweep; prioritize data-loss/crash/softlock and progression risks, then accuracy and visual defects. Trace each report to stock JP N64, apply minimal patches only to English and inherited Enhanced, and record reproduction/negative controls. No false “all bugs fixed” claim.
- [ ] **Stable English milestone:** playable from train intro through ordinary town life, all four residents, letters, mail, events, RTC and save on real hardware.
- [ ] **Enhanced foundation:** save migration/versioning, ROM budgets, stable item/actor IDs, profile actual N64 frame and memory requirements.
- [ ] **Enhanced flagship features:** museum/Blathers and direct fossil identification, Able Sisters, more house upgrades, island/Kapp’n, curated GameCube/e+ residents, items, holidays and tools.
- [ ] **Enhanced QoL:** stacking, multi-select, bulk selling, expanded storage, encyclopedia, town map and mail improvements.
- [ ] **Optional experiments:** cut content, NES/Famicom additions, native island minigame, additional art/audio, local export and networked letters.

**No fixed release date.** Work is prioritized by feasibility, authenticity, reliability and real-hardware results—not a promise to port every GameCube feature.

## Phase and release gates

1. **Matching baseline:** same Japanese ROM hashes and documented decomp progress, no unreviewed toolchain changes. *Historical snapshot: 20.11% code bytes matched at 2026-10-30, not a live metric.*
2. **English vertical slice:** start/train/Rover/Nook, town creation, four residents, English conversation, inventory, item name, mail and letter scoring, shop, save/RTC, one event.
3. **English release candidate:** all reachable N64 text reviewed; no known unfixed P0 defects; high-priority N64-specific fixes either regression-tested or clearly documented; no GameCube-only new systems.
4. **Enhanced technical foundation:** ROM map and item/actor ID plan, versioned saves and migration, hardware baseline metrics, per-feature flags or branches.
5. **Enhanced playable feature waves:** museum/Blathers, QoL, tailor/house, island/event, side content and experiments in dependencies order.

## Incremental delivery order


1. **Freeze the reference:** capture the verified Japanese ROM fingerprint, decomp status and a disposable save per test fixture.
2. **Identify N64 applicability:** audit all active BUG tickets in BUGS.md and the historical research register before trying GC-only steps. Every candidate must close with N64 proof, verified fix/regression, an absent/intentional classification, or a specifically documented unresolved blocker; do not label a gameplay redesign a defect.
3. **Deliver one playable translation loop:** Rover/train intro, Nook, villager dialogue, inventory, mail, save/reload and English sound; run structural control-code validation (`BUG-029`) from day one.
4. **Prioritize real fixes:** tackle reproduced P0/P1 risks, then deterministic RNG/lookup mistakes with small, reviewable commits.
5. **Stabilize English and milestone it:** do not block the first working release on the museum, GBA, whale, online mode or fully matching 100% decomp.
6. **Prototype Enhanced content in vertical slices:** use the Enhanced roadmap waves below; daily-life and museum/fossils first, then commerce, island and creative features. Networking is optional research.
7. **Publish honest progress:** count *confirmed N64 defects*, *patched defects*, *passed regressions*, and *accepted Enhanced features* separately from raw notes or work-in-progress code.


## Enhanced roadmap waves (e+ inspiration)

**Release boundary:** matching -> complete and test English Edition 1.0 -> Enhanced technical foundation. These owner-requested Enhanced goals are not stock-code changes or a second release deadline. Each needs a separate feature design, feasibility and real-hardware test.

| Wave | Theme | Canonical work |
|---|---|---|
| E0 | Foundation | TECH-002/003/004/005/007/008/012: save schema, IDs, geometry, budgets, fixtures. |
| E1 | Daily village life (high priority) | QOL-007 bulk mail actions; CONTENT-017 best friends, medicine, fleas; CONTENT-029 errands/consequences; QOL-009 well hints; QOL-011/012 tools; CONTENT-032 optional employment/monument. |
| E2 | Museum and collections (flagship) | CONTENT-001 museum/Blathers feasibility first; QOL-008 identify fossils locally; CONTENT-005 additional fish/bugs; QOL-005 encyclopedia; CONTENT-027 painting policy; QOL-016 tournament rod support. |
| E3 | Commerce, music and secrets | CONTENT-018 Nook after-hours opening; QOL-013/014 catalog and solo upgrade; CONTENT-020 OG K.K. songs, live recordings and curated e+ tracks; CONTENT-019 rare Reset Surveillance Center. |
| E4 | Island and town objects | CONTENT-003 native island purchase after mortgage, Kapp'n boat without GBA; CONTENT-004 optional minigame; CONTENT-030 outdoor decoration research. |
| E5 | Creative features | CONTENT-002 Able Sisters/patterns, QOL-015 furniture, CONTENT-031 generated town selection, CONTENT-033 regional shrine option and CONTENT-028 optional resident import; not English 1.0 blockers. |
| E6 | Town sharing | CONTENT-021 offline versioned lending first (SD/file exchange, email or manual upload/download); TECH-010 hardware interface feasibility; CONTENT-025 Wi-Fi convenience if supported. Live co-presence deferred, not promised. |

**Tentative post-1.0 community support:** consider Patreon-style voluntary support after stable 1.0 and legal/platform review, for original project work only. This is not a launch commitment or authorization to sell/distribute ROMs, Nintendo content, or access. No service/account to set up now.

**Town lending approach:** Nintendo itself supported PC-mediated asynchronous town loans, not simultaneous online play. Use one outstanding loan, explicit backup/restore/cancel, and validate original N64 travel/save hardware. Prefer Wi-Fi for convenience only if a safe game-visible interface is proven. [Original Nintendo SD town lending](https://www.nintendo.co.jp/ngc/gaej/sdcard/index.html); [original Object Delivery Center](https://www.nintendo.co.jp/ngc/gaej/obje/index.html) (distribution ended). See REFERENCES.md.

## Documentation and status

The [issue tracker](ISSUE_TRACKER.csv) indexes canonical specifications. Statuses describe plans or reported observations; none of this reorganization verifies gameplay or completes a feature. Preserve identifiers permanently. Proposed `match`, `english`, and `enhanced` code lines are a future separation model, not claims that those branches or build targets currently exist. The documentation was integrated on `ai-decomp`.

P0: crashes/data loss/memory safety; P1: progression or essential functionality; P2: ordinary correctness/usability; P3: optional polish/research. Dependencies are implementation gates, not evidence of completion. English localization and verified fixes precede Enhanced additions; hardware and save feasibility gate every Enhanced milestone.

See [localization](LOCALIZATION.md), [bugs](BUGS.md), [QoL](QUALITY_OF_LIFE.md), [Enhanced](ENHANCED_EDITION.md), [technical work](TECHNICAL.md), [testing](TESTING.md), and [references](REFERENCES.md).

Tracker dependency links include integration planning gates inferred from the specifications (catalogs before translation, parser/font before runtime QA, versioned saves before inventory changes). They are proposals to review during implementation; a mutual test dependency such as QOL-008/EBUG-007 denotes coordinated regression work, not two features blocking each other forever.
