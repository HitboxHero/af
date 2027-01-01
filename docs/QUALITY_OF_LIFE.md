# Quality-of-life improvements — Enhanced Edition only

These are **deliberate changes to user experience**, not existing N64 bugs. The English Edition does **not** receive item stacking, extra storage, new maps or altered fossil workflows. Each QoL feature can be switched off/removed without invalidating the base English localization, and each needs real-hardware input, performance and save tests.

### QOL-001 — Conservative item stacking
- **Plan:** Stack only eligible consumables/resources; never collapse unique furniture, letters, turnips with differing states, or items whose metadata differs. Decide max stack count and split/merge behavior.
- **Definition of done:** A stack can split, transfer, sell, mail and survive reload without dupes.
- **Status:** Proposed. **Priority:** P2.

### QOL-002 — Multi-select pockets
- **Plan:** Provide select range/toggle and clear action preview for tools, clothes, fossils, storage and trash. Preserve item identities and existing input affordances.
- **Definition of done:** Cancel/confirm correctly; no ghost items or mismatched counts.
- **Status:** Proposed. **Priority:** P2.

### QOL-003 — Bulk sell, deposit and withdrawal
- **Plan:** Combine valid selected items into one Nook transaction and one storage transfer. Safely reject protected/invalid items and handle insufficient capacity or bell cap.
- **Definition of done:** Totals and bell balance exact, no lost items or double sale.
- **Status:** Proposed. **Priority:** P2.

### QOL-004 — Expanded organized home storage
- **Plan:** More storage capacity with categorized tabs/search or simple sorting; audit save payload and wardrobe/furniture ownership. Add migration from baseline without implicit deleting.
- **Definition of done:** Four residents’ stores isolated; 100% item persistence in save/reload tests.
- **Status:** Proposed. **Priority:** P2.

### QOL-005 — Collection encyclopedia
- **Plan:** Track caught fish, bugs, fossils/art and donated versus merely obtained items separately; integrate museum exhibit data only once museum exists.
- **Definition of done:** Lists are accurate, complete and do not unlock by invalid item ID.
- **Status:** Proposed. **Priority:** P2.

### QOL-006 — Detailed town map
- **Plan:** Show resident homes, shops, important NPC buildings, key event locations and current position with icons that fit N64 memory/UI.
- **Definition of done:** No wrong markers in different generated layouts; proper acre bounds.
- **Status:** Proposed. **Priority:** P3.

### QOL-007 — Mailbox and draft management
- **Plan:** Owner-priority: select several completed letters and mail in one post-office visit. Preview recipient, count and attachments, confirm/cancel, handle partial queue capacity and retain rejected entries; organize/archive drafts and reply states. Reuse bounded English score and original delivery semantics. Extend the selection UI to mark mail read, claim enclosed gifts and discard selected mail in one action (including indoors where safe); protect quest-critical letters and attachments when pockets are full.
- **Definition of done:** Single and multiple sends, mixed recipients, attachments, full queue, cancel/reload: each valid letter and item leaves once; no wrong recipient, loss or duplication. Verify bulk read, gift receipt, discard, full pockets, cancellation and save/reload.
- **Status:** Proposed. **Priority:** P1.

### QOL-008 — Blathers assesses fossils locally
- **Plan:** Required with museum: direct Blathers fossil identification instead of compulsory mail; give identified fossil back to player to keep/sell/display or offer a separate donation choice. Bulk assessment only after single-item flow works. Preserve a deliberate translated faraway museum letter event if chosen; discovery flag must trigger even when fossil was reburied before next boot.
- **Definition of done:** Dig, rebury, restart, assess without losing item, keep/sell or donate, duplicate/full pockets, check mail and reload; discovery flag once.
- **Status:** Proposed. **Priority:** P1.

### QOL-009 — Better quest and collection feedback
- **Plan:** Contextual non-spoiler messages for eligible rewards, donation progress, full pockets, mailed gifts and rare items; no intrusive modern task list by default. At the localized Wishing Well, give progressively more specific feedback about deficient acres, trees, litter and town rating, based on native rating criteria. Optional regional shrine uses the same feedback.
- **Definition of done:** Truthful feedback under edge cases without accidental item/quest state changes; compare well hints against native ratings, dump exemption and several simultaneous deficiencies.
- **Status:** Proposed. **Priority:** P2.

### QOL-010 — Faster repeat interactions
- **Plan:** Offer optional quicker text and fewer redundant menu steps for repeated visits while protecting first-time scenes, branch choices and quest flags.
- **Definition of done:** No scene skipping, twice-paid events or missing gifts at high input speed.
- **Status:** Proposed. **Priority:** P3.

### QOL-011 — D-pad tool selection and stow
- **Plan:** Use left/right to cycle carried tools and a context-safe stow shortcut. Resolve conflicts with running, fishing, furniture, text entry, menus and design actions; keep ordinary inventory access.
- **Definition of done:** Equip/stow once per action; empty inventory, broken axe, simultaneous input, modals and reload work safely.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** TECH-007;QOL-002.

### QOL-012 — Contextual hole filling and tree shaking
- **Plan:** Fill an empty hole without a shovel, and shake a tree while holding a net or rod when valid. Preserve tool attacks, burial and hazards.
- **Definition of done:** No item loss or duplicate fruit, bee spawns or tool use; normal digging/shaking still work.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** TECH-007;QOL-011.

### QOL-013 — Optional alphabetical Nook catalog
- **Plan:** Toggle between original ordering and alphabetical English item names; stable tie-break by native item ID; ownership and pricing independent of sorting.
- **Definition of done:** Switch sorts, buy the right ID, cancel, reopen and reload; boundary pages and identical labels correct.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** LOC-013;TECH-003;TECH-007.

### QOL-014 — Single-player final Nook shop upgrade
- **Plan:** Provide a solo route to Nookington’s/final native tier if the original requires a visitor. Preserve ordinary spending and time thresholds; do not require Controller Pak travel.
- **Definition of done:** Verify actual native prerequisites; solo/visitor routes unlock once, no missed stages or event overlap.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** TECH-003;TECH-007;CONTENT-018.

### QOL-015 — Furniture placement and rotation conveniences
- **Plan:** Allow more compatible tabletop surfaces/objects, including gyroids where supported, and intentional tabletop rotation. Persist orientation; use native footprints and ownership. Unwanted diary rotation resets are investigated separately in BUG-048.
- **Definition of done:** Place, rotate, push, pull, pick up and reload; no clipping, duplicates, invalid supports or blocked exits.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** CONTENT-015;TECH-003;TECH-007;BUG-043;BUG-048.

### QOL-016 — Fishing tournament rod assistance
- **Plan:** If the native tournament coordinator exists, offer a basic rod once to players without one; no new tournament/NPC implied.
- **Definition of done:** No duplicate rod; full pockets, cancel, repeated visit and reload preserve the original event.
- **Status:** Proposed; owner-approved backlog, not implemented. **Priority:** P1.
- **Dependencies:** CONTENT-013;TECH-003;LOC-006.


## Baseline and dependency matrix

Current-behavior descriptions are design baselines to verify on the original N64, not newly measured results. Each proposal above includes its intended acceptance test. Optional QoL belongs to Enhanced; only a documented requirement for functional English text/input may enter English.

| Task | Current baseline / affected system | Required gates |
|---|---|---|
| QOL-001 | Individual inventory item records; pockets, transfers, sales | TECH-003; TECH-007 |
| QOL-002 | Single-item actions; inventory input and ownership | TECH-003; QOL-001 compatibility |
| QOL-003 | Repeated sale/storage dialogues; shop economy | QOL-002; TECH-003 |
| QOL-004 | Original limited storage; save payload and ownership | TECH-003; TECH-004 |
| QOL-005 | Original collection tracking; new encyclopedia UI | TECH-007; CONTENT-001 for donation data |
| QOL-006 | Original acre map; layout/icons/bounds | TECH-004; BUG-017 applicability |
| QOL-007 | Original individual letter flow; post office/Pak | LOC-009; LOC-011; TECH-003 |
| QOL-008 | Original distant fossil correspondence; no local museum | CONTENT-001; EBUG-007; TECH-003 |
| QOL-009 | Original contextual dialogue; quests/collections | LOC-003; LOC-006; related content |
| QOL-010 | Original text/menu pacing; modal and quest state | LOC-003; LOC-016 |
| QOL-011 | Controller shortcuts | TECH-007; QOL-002 |
| QOL-012 | Tool/world actions | QOL-011; TECH-007 |
| QOL-013 | Stable ID catalog sorting | LOC-013; TECH-003 |
| QOL-014 | Native shop upgrade prerequisites | CONTENT-018; TECH-003 |
| QOL-015 | Furniture footprint/ownership | CONTENT-015; BUG-043; BUG-048 |
| QOL-016 | Existing tournament/tool ownership | CONTENT-013; TECH-003 |
