# Enhanced Edition — complete implementation specification

The Enhanced Edition inherits the approved English localization and N64 bug fixes, then adds first-generation GameCube ideas and deliberate new features. It is **not** a GameCube ROM port and does not require GameCube/GBA connectivity. The goal is the richest *Animal Forest* experience feasible **on one N64 cartridge**, offline and ideally on stock 4 MiB N64 hardware; Expansion Pak-specific improvements remain optional unless documented otherwise.

**Edition boundaries:** The English Edition receives none of the features listed below by accident. Every addition requires an explicitly accepted proposal, isolated changeset, unique IDs, a save schema review, a performance measurement and real-hardware test. The descriptions below are design targets—not claims already implemented or promised for a release date.

**Out of scope:** physical e-Reader cards, scanning card data, card promotion/reward bugs, native GameCube memory card or SD adapter compatibility. N64-native asynchronous town lending inspired by e+ is exploratory. Content known from `e+` may be adapted *natively* without importing those card mechanisms.

## Recommended delivery slices

1. **Foundation:** stable English build, isolated feature branches, profiled memory and safe save ID/version plan.
2. **Flagship core:** museum/Blathers + local fossil assessment; best friends, direct errands, medicine, more fish/bugs; house upgrades and complete item imports.
3. **Playability:** multiple letters, safe storage/selling/stacking, collection journal, map, after-hours Nook, while preserving the original slow-paced feel.
4. **Travel and events:** Kapp’n + island, seasonal/GC events and island minigame, correctness checks on weather/calendar.
5. **Optional novelty:** rare Reset Surveillance Center, town objects, K.K. live recordings/new songs, native patterns after English 1.0, NES growth and other e+ features.
6. **Experiments:** offline asynchronous town lending first, Wi-Fi transfer only with proven support; live multiplayer deferred.

## Enhanced feature specifications

### CONTENT-001 — Museum, Blathers and donated collections
- **Source / nature:** GameCube core. **Status:** Proposed / not confirmed implemented. **Priority:** P1.
- **Implementation target:** Build a usable museum entrance/interior and Blathers NPC; create separate fish, insects, fossil, and art ledgers, displays and donation dialogues, accept no duplicated or impossible submissions, and preserve exhibition state across all four residents. Design a safe placement for the building on original N64 acreage. First prototype one entrance, Blathers and one exhibit with real N64 room/collision, memory/frame/ROM and save tests; expand to four wings only after feasibility. Blathers must identify fossils directly (QOL-008) even when the player chooses not to donate.
- **Acceptance:** Walk in, donate each type, view exhibit, reload, receive distinct already-owned and invalid-legacy art responses; direct fossil assessment/keep/donate and duplicates tested; performance/save stable.
- **Prerequisites / porting checks:** TECH-003;TECH-007;LOC-013. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-002 — Able Sisters and custom-pattern service
- **Source / nature:** GameCube core. **Status:** Proposed / not confirmed implemented. **Priority:** P1.
- **Implementation target:** After stable English 1.0, add shop placement/interior, Sable/Mabel routines and localized dialogue, clothes and original first-generation pattern editing/shopping. Save pattern ownership and protect existing N64 clothing item IDs.
- **Acceptance:** Purchase/change a shirt, create/reuse a design, visit on different days, save/reload; no unsupported design corruption.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-003 — Animal Island and Kapp’n boat
- **Source / nature:** GameCube core. **Status:** Proposed / not confirmed implemented. **Priority:** P1.
- **Implementation target:** Use e+ inspiration: native island ownership unlocked after full mortgage payoff and a separately balanced Nook purchase; no GBA requirement. Native islander acquisition, not card scanning. Add island acreage, dock/boat travel/return scenes and Kapp’n dialogue/music, sunny island weather rules, island resident and house activities, native island-only items and coconuts. Treat all GC island bugs as integration regression tests, never assume N64 originals.
- **Acceptance:** Debt-gated purchase charges once; ownership for each human player; depart/return without save loss, continue from disconnect/cancel, island coconut recovery works, events and weather remain correct on mainland.
- **Prerequisites / porting checks:** TECH-002;TECH-003;TECH-007. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-004 — In-game island handheld minigame
- **Source / nature:** Original N64 adaptation of GC/GBA feature. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Recreate the island resident minigame inside the N64 experience, accessible through an in-world GBA-like object or menu. **Do not attempt general GBA emulation**; implement the relevant actions, rewards, and state natively.
- **Acceptance:** Start, play, save, quit, return to island, synchronize resident rewards; playable without a GBA cable.
- **Prerequisites / porting checks:** CONTENT-003. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-005 — Expanded first-generation item catalog
- **Source / nature:** GC/NA/e+ curated imports. **Status:** Proposed / not confirmed implemented. **Priority:** P1.
- **Implementation target:** Prioritize additional official +/US/e+ fish and insects, with names, sprites/models, seasonal/time/location spawns, shadows, catch animations, prices, collection slots and museum exhibits. Preserve original N64 species and prices unless deliberately changed. E+ dung beetle and flea are examples (flea in CONTENT-017). Then compatible furniture, clothing, wallpapers, carpets, tools and collectibles in complete batches. Allocate stable unique IDs and string/graphics references; add shop/reward/season spawn sources, not only menu art.
- **Acceptance:** Every species can spawn/catch/release/sell/display/donate once and reload; every new item can be obtained, displayed, stored/sold/dropped or explicitly restricted without crashing.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-006 — Villagers, personality and dialogue expansion
- **Source / nature:** GC/NA/e+. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Add selected villagers with models/animation/voices/houses, distinct personalities and more dialogue/requests. Carry original early-series snark and friendship dynamics; preserve varied moving-in/out rather than letting every town become the same.
- **Acceptance:** Introduce and depart a new resident through ordinary town simulation; correct friendship, diary, letter and schedule saves.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-007 — Additional playable NES/Famicom furniture
- **Source / nature:** Original N64 capability plus safe growth. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Inventory the existing N64 Famicom emulator/games and Controller Pak support. Keep shipped ROMs working; explore additional compatible games in furniture/optional Pak data only after validating ROM legality, memory, mapper, input, and unload behavior. Do not expose missing slots.
- **Acceptance:** All selectable games enter and exit back into town safely; unsupported ROM never loads.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-008 — Functional paper airplane prototype
- **Source / nature:** Cut-content restoration. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Identify N64 versus GC assets and exact item lifecycle: creating/writing a letter, holding, throwing, steering and landing. Prevent GC-reported auto-duplication and player input suppression, and forbid item action during cutscenes/boat/NES modes.
- **Acceptance:** Spawn one; reload without clones; write/throw/land/recover; regain player control; cannot interrupt dialogs or corrupt save.
- **Prerequisites / porting checks:** EBUG-008. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-009 — Catchable whale with correct species text
- **Source / nature:** Cut-content/new wildlife. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Investigate source whale item/species ID and actual N64 model availability. Add an intentional ocean encounter, rarity and hitbox, catch/escape animation, inventory category and unique localized quip; reported hacked ID currently indexes unrelated dialogue in later GC script.
- **Acceptance:** Ocean whale can be encountered/caught/released or sold; no Able Sisters dialogue or collection index collision.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-010 — Shaki as a gardening visitor
- **Source / nature:** New feature inspired by cut/character research. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Confirm identity/assets for Shaki before claiming original content. Create an appropriate traveling gardening NPC with distinct schedule, themed goods and dialogue plus a paid, bounded weed-clearing service.
- **Acceptance:** Purchases charge once, weeds removed only from intended town, town rating and save updated with no phantom cleanup.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-011 — Water-bottle trash fish-up
- **Source / nature:** Unused item art / new fishing loot. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Check for the water bottle texture in N64; add a safe river/ocean junk catch with separate shadow/rarity and unique English text. Decide disposal, resale, recycling and town-rating implications.
- **Acceptance:** Fishing can return bottle from planned waters, inventory/category correct, collection and trash flags consistent.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-012 — Recovered scared and purple-mist reactions
- **Source / nature:** Unused first-generation reactions. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Locate existing reaction IDs and graphics in N64/GC and distinguish actual N64 code from GC leftovers. Add complete trigger, animation and state cleanup, with English NPC reactions where appropriate.
- **Acceptance:** Animation renders, sound/timing work, event finishes, player/NPC controls restored.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-013 — Expanded holidays and seasonal events
- **Source / nature:** GC/NA/e+ curated imports. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Select additional compatible GameCube holidays and seasonal events; preserve the English Edition localized equivalents by default and offer Japanese regional variants where explicitly designed; examples from supplied notes: winter igloos, morning aerobics, Spring Sports Fair, North American celebratory days, new seasonal gifts. Support independent calendar entries and event-specific dialog.
- **Acceptance:** Each added event spawns on its documented date and cleans up; rain/clock rollovers, gift reward pools and building transitions pass tests.
- **Prerequisites / porting checks:** TECH-008. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-014 — Golden tools and progression rewards
- **Source / nature:** GC core. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Add individually approved golden tools and appropriate first-generation unlock goals/reward conversations. Ensure original durability/tool behaviors and economy remain coherent.
- **Acceptance:** Tool can be earned legitimately, used/saved correctly, with unlocks documented and no free unintended duplication.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-015 — More home renovations/upgrades
- **Source / nature:** GC core. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Introduce selected GameCube-era house expansion tiers and interiors while respecting N64 acre footprint and save RAM. Assess roof/exterior upgrades, additional room layouts, furniture capacity, mortgage balance and debt payoff event correctness.
- **Acceptance:** Upgrade, pay, exit/enter rooms, furnish and reload without floor/slot clipping; no conflict with event cutscenes.
- **Prerequisites / porting checks:** TECH-003;EBUG-004. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-016 — Improved town visuals with N64 art direction
- **Source / nature:** Enhanced presentation. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Refine trees, foliage, grass, building and terrain textures, object details, palette and baked-light appearance; optionally add geometry where strict RSP/RDP/frame benchmarks allow. Keep low-poly readability and original silhouettes.
- **Acceptance:** Side-by-side screenshot comparisons, same gameplay hitboxes, steady budget on stock N64.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-017 — e+ style deep friendships, sickness and fleas
- **Source / nature:** e+ gameplay imports. **Status:** Proposed / not confirmed implemented. **Priority:** P1 (Enhanced owner priority).
- **Implementation target:** Best-friend status earned through interactions/requests/letters; villagers call out to player and unlock distinctive dialogue/rewards including live K.K. recordings (CONTENT-020). Medicine is required: buy at Nook, give to sick villagers, gradual recovery, use for bee stings. Investigate fleas separately. Preserve original direct errands (CONTENT-029). Make the states time-bound and not punitive to infrequent players.
- **Acceptance:** Friendship, callouts, reward, illness/medicine/stings/flea events have valid start/end and unique dialog; multiple residents and move-out/reload tested, no infinite loops; move-in/out still diverse.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-018 — After-hours Nook shop knock
- **Source / nature:** e+ gameplay import. **Status:** Proposed / not confirmed implemented. **Priority:** P2 (Enhanced owner priority).
- **Implementation target:** Knock on closed shop with shovel; sleepy Nook in pajamas, slower movement, tier-appropriate Timmy/Tommy variants and deliberate price penalty; keep normal daytime schedule/progression; recorded video claims +20% shop sales and −30% purchasing, verify numbers against the reference before encoding.
- **Acceptance:** Open only eligible nights outside incompatible events/upgrades, penalty displays correctly, preserves clock/event/shop saves and original daytime economy.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-019 — Reset Surveillance Center
- **Source / nature:** e+ location import. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Add a rare discoverable rock/hole entrance; transcript suggests eligibility after two Resetti encounters and a weekly rare event. Verify reference and set deliberately infrequent unlock/cooldown, not a daily destination. Add basement map, Resetti brothers, themed furniture and special event dialogue. Reserve map/actor/save identifiers without impacting original acres.
- **Acceptance:** No entry before unlock; cooldown persists through reload, entry, visit and leave with correct reset accounting; no inaccessible map, save or camera break.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-020 — Additional title-theme and K.K. audio options
- **Source / nature:** GC/e+ audio import. **Status:** Proposed / not confirmed implemented. **Priority:** P2 music; optional title remix P3.
- **Implementation target:** Preserve entire OG N64 repertoire and performance melodies. Distinguish live recordings from standard airchecks and earn eligible live versions through best-friend rewards (CONTENT-017), playable in the home. Investigate e+ secret requests To the Edge, Forest Life, My Place, and additional official songs; native unlocks without physical cards. Optional e+ title remix remains independently gated. Budget original N64 audio sequencing, banks and memory.
- **Acceptance:** OG repertoire, live performances, airchecks and separate unlocks persist; track selection and time transitions work; no audio dropout or extra frame stutter on hardware.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-021 — Optional local town export / lending
- **Source / nature:** Concept inspired by e+ SD town sharing. **Status:** Proposed / not confirmed implemented. **Priority:** P2 research, after offline Enhanced foundation.
- **Implementation target:** Design native asynchronous town lending inspired by e+ SD transfer: owner exports versioned snapshot with town ID, revision and checksum; retain full backup and freeze or explicitly read-only the loaned town. One outstanding loan at a time. PC-mediated file/email/upload-download to a friend, train visit using existing gameplay, validate and return permitted changes; owner reviews and atomically restores or cancels. Reject stale/replayed/foreign/malformed/incompatible return. Protect inventory/mail, visitor provenance and duplication; no concurrent merging. Investigate compatible flashcart/Controller Pak and Analogue 3D SD paths. A 32KiB Controller Pak is not a full-town storage budget, and Analogue virtual Pak is player-1 only and flushed after quit/power-off; neither proves a full-town export or game-visible SD API. Do not transplant GC adapter.
- **Acceptance:** Prove export, cancel, visit/return, malformed/wrong-version/stale/replayed file, RTC progression, interrupted import and rollback. No town/item loss, duplication or accidental primary-save overwrite. No automatic external sharing; offline required.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-022 — Unused/gigaleak asset catalog and safe prototypes
- **Source / nature:** Historical research only. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Catalog soldier models, OBA, early Blathers/Wisp, sickle, unused dungeon, test textures, golden cube, debug gyroid and prototype clothing; label source: retail N64, GC, or leaked development-only. Do not redistribute leak-only data or unrelated trademarks as if licensed.
- **Acceptance:** For each candidate: evidence, image/prototype screenshot, provenance, availability and go/no-go decision.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-023 — Controller Pak Famicom/Ice Climber compatibility
- **Source / nature:** Original N64 research. **Status:** Proposed / not confirmed implemented. **Priority:** P2.
- **Implementation target:** Document base N64 Famicom furniture, memory note format and NESINFO/Yay0/iNES assumptions from research. Test an authorized compatible Pak note and graceful invalid/oversized rejection; separate support from adding copyrighted game ROMs.
- **Acceptance:** Stock furniture and eligible Pak note load/exit consistently on hardware; bad note does not crash or corrupt town.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-024 — New minigames and townside activities
- **Source / nature:** Original enhancements. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Prototype small first-generation-styled competitions and interactions using existing movement/animation, distinct from a full handheld emulator. Prioritize events players can repeatedly access.
- **Acceptance:** Activity has setup, scoring/reward, ending and persistent state without performance problems.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-025 — Optional letters/presents exchange over network
- **Source / nature:** Long-term hardware experiment. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Investigate a documented, optional Analogue 3D-compatible/flashcart/cartridge interface for basic N64↔server exchange; transport validated CONTENT-021 loans over asynchronous Wi-Fi upload/download if a supported interface exists, plus queued letters/presents and later design exchange. Current Analogue firmware advertises OS updates/time sync, not a game network API. If unsupported, manual PC-mediated files remain the product. Real-time co-presence/live visits deferred until genuine interface/latency/performance proof.
- **Acceptance:** Offline game never needs a network; authenticated, bounded transfers verify schema/checksums before import, retries nonduplicating and interrupted transfers recover. No automatic sharing, required server, or account now.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-026 — Seasonal wildlife/plant animation refinements
- **Source / nature:** New optional behavior. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Add subtle nature behaviors and improved feedback. BUG-007 is the canonical English investigation for the native single-flower resting predicate; if intentional, broader eligibility is an Enhanced change, not a duplicate bug task. Keep original rarity/time tables unless an explicit design choice changes them.
- **Acceptance:** Multiple eligible flowers with no invisible or uncatchable states, documented spawning differences.
- **Prerequisites / porting checks:** TECH-004;TECH-007;LOC-016 as applicable. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

### CONTENT-027 — Regional original art and legacy painting display
- **Source / nature:** Original N64 preservation + museum import. **Status:** Proposed / not confirmed implemented. **Priority:** P3.
- **Implementation target:** Keep all original N64 painting items intact in English. In Enhanced, decide whether they can be displayed in homes only, donated, or refused by Blathers; document a coherent rule for originals vs GC replacement paintings and map all model/item/text IDs.
- **Acceptance:** Original paintings survive save migration, museum art categories remain consistent, deliberate special refusal dialogue tested.
- **Prerequisites / porting checks:** CONTENT-001;EBUG-006. Include baseline N64 save, frame timing, item IDs, object/dialogue ownership and controlled regressions.

## Explicit design decisions to settle before coding

- **Museum geography:** select a safe N64 acre/location and entrance collision, not a late-game variable that overlaps houses or town geography.
- **Cultural timeline:** English follows Nintendo of America-style localization for equivalent native events and locations. Enhanced may offer Japanese alternatives, including the shrine, and additional independently scheduled events.
- **Island:** implement N64-native travel/minigame. Do not require a physical Game Boy Advance.
- **Painting policy:** preserve original N64 items; special refusal dialogue is an Enhanced museum issue, not an English Edition defect.
- **Save migration:** no changes that silently destroy or reinterpret existing English/JP items, house layout, letter attachments or four human residents.
- **Asset provenance:** retail vs debug vs leak-only references recorded. A named prototype does not demonstrate shipped functionality, and third-party IP is not cleared for redistribution.
- **ROM ceiling:** 16 MiB original, investigate a 32 MiB expansion if necessary. Larger size, custom flashcart/RTC, or Expansion Pak requirements need real-hardware proof and a separate documented decision.

## Feature pull request checklist

- [ ] Approved design/scope, branch and dependencies.
- [ ] Source edition/ROM ID and original screenshots recorded.
- [ ] New item/actor/message/room IDs allocated and collisions checked.
- [ ] Original and migrated save versions tested with four residents.
- [ ] Performance profiled in a worst-case busy town on actual N64.
- [ ] Feature entry, normal loop, failure/exit and reload behavior verified.
- [ ] English text / Animalese / control-code rules included.

## Additional retained requirements

- CONTENT-018: verify reported e+ after-hours price adjustments (20% buying / 30% selling) against its code before choosing Enhanced balance.
- CONTENT-021: investigate optional screenshots and e+ town-exchange/limbo behavior alongside local export; N64 storage hardware needs separate proof.
- CONTENT-023: verify `NAFJ01` Controller Pak note, NESINFO, iNES header, Yay0, 32 KiB Pak formatting and reserved filesystem pages; preserve existing compatibility in English.

### CONTENT-028 — Optional custom villager import
- **Scope:** Enhanced only; long-term experiment retained from the previous README's CONTENT-020; the All-in-One uses CONTENT-020 for music. Use CONTENT-028 for custom villagers going forward.
- **Current behavior:** no custom import capability verified by this documentation.
- **Proposal:** an optional tool imports validated resident appearance, name, personality and clothing, without physical card support.
- **Dependencies:** TECH-003; TECH-005; TECH-007; LOC-016.
- **Acceptance:** reject invalid assets/IDs/text; retain four residents and existing villagers across save migration; measure RAM/frame costs and test offline recovery.
- **Status:** Proposed. **Priority:** P3.

### CONTENT-029 - Expanded errands, delivery consequences and lost items

- **Source / nature:** e+ mechanics + original N64 direct requests. **Status:** Owner-requested Enhanced design target, unimplemented. **Priority:** P1.
- **Implementation target:** Retain ability to directly ask villagers for errands (e+ removed it; do not copy the removal). Complement with spontaneous requests, report delivery feedback, recover lost items and return them, buy requested items at Nook with reimbursement/occasional tip, and explicitly let the player open a delivery package and keep the item. Doing so displeases the requesting villager and reduces friendship, not item duplication. Medicine integrates with CONTENT-017. Preserve target/item ownership, deadlines, gift/reward economy and quest flags.
- **Acceptance:** Directly ask, accept/decline, fulfill delivery and report feedback, open/keep and receive disappointed reaction, return lost item, shop/reimbursement, insufficient funds/capacity, quit, target moves out, reload, multiple human residents. Each quest resolves once; no duplicated item or negative balance.
- **Dependencies:** CONTENT-017; TECH-003; TECH-007; LOC-003; LOC-006; QOL-009.

### CONTENT-030 - Town objects / outdoor decorations

- **Source / nature:** e+ object-placement mechanic and [Nintendo Object Delivery Center](https://www.nintendo.co.jp/ngc/gaej/obje/index.html) (distribution ended). **Status:** Research / owner interested, not approved for coding or final object list. **Priority:** P3.
- **Implementation target:** Inventory official objects and native signpost/acre rules; evaluate a small safe curated set and Nook purchase/installation, with preview, confirm, remove, ownership/economy, capacity and persistence. Ensure object never replaces house plots, bridges, shops or essential signposts, impairs pathfinding/event locations or terrain generation. Prefer native order menu rather than mandatory defunct website and long code input. More research required before final design.
- **Acceptance:** Place/remove/relocate in valid free cell, reject occupied/invalid acres and full quota, reload; no lost buildings/residents, inaccessible paths or memory budget failures. Confirm each object's identity and evidence before adding more.
- **Dependencies:** TECH-003; TECH-004; TECH-005; TECH-007; TECH-008; CONTENT-005.
- **Reference:** [Original e+ homepage](https://www.nintendo.co.jp/ngc/gaej/index.html), [Object Delivery Center](https://www.nintendo.co.jp/ngc/gaej/obje/index.html) and [Nintendo item exchange](https://www.nintendo.co.jp/ngc/gaej/exchange/index.html) (both services ended). The supplied video at 9:48-10:59 is secondary evidence on Redd bartering, placement and password generation; verify exact price/code details first.

### CONTENT-031 — Choose among several generated town layouts
- **Source / nature:** Independently designed N64 adaptation; see [Deluxe feature reference](https://cuyler36.github.io/acdx/features/). **Status:** Owner-approved design target; not implemented. **Priority:** P2.
- **Implementation target:** During new town creation offer multiple previews using the original N64 generation rules, initially four candidates if budgets support it. Show rivers, cliffs, plaza/well, civic buildings and coast. Commit only the selected seed; no reroll of existing towns, no hidden items revealed.
- **Acceptance:** Preview equals final chosen legal town; cancellation/restart and low memory cannot write a partial save. Validate deterministic seeds, generation time, RAM and four residents.
- **Dependencies:** TECH-003;TECH-004;TECH-007;QOL-006.

### CONTENT-032 — Optional Nook employment and payoff monument
- **Source / nature:** Independently designed N64 adaptation; see [Deluxe feature reference](https://cuyler36.github.io/acdx/features/). **Status:** Owner-approved design target; not implemented. **Priority:** P2.
- **Implementation target:** Allow a resident to decline part-time work after the faithful English tutorial exists. Grant only progression unlocks needed for ordinary play, not unearned rewards. At full mortgage payoff offer accept/decline statue if the native event exists; otherwise investigate separately before adding it.
- **Acceptance:** Accept preserves original tutorial; decline leaves shops, letters, movement and saves usable. Statue decision persists once and cannot block mortgage completion or occupy invalid plots.
- **Dependencies:** TECH-003;LOC-003;LOC-014;CONTENT-015.

### CONTENT-033 — Optional Japanese regional shrine presentation
- **Source / nature:** Independently designed N64 adaptation; see [Deluxe feature reference](https://cuyler36.github.io/acdx/features/). **Status:** Owner-approved design target; not implemented. **Priority:** P3.
- **Implementation target:** Enhanced may offer the original shrine/coin-and-rope presentation as an explicit alternative to default English Wishing Well. Coordinate dialogue, replica, calendar, rating and collision; do not randomly alter existing towns on upgrade.
- **Acceptance:** Both variants agree with graphics, labels, interactions and calendar; no plot movement or save loss. Matching JP unchanged.
- **Dependencies:** LOC-017;LOC-012;TECH-003;TECH-007.
