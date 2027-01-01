# Animal Forest 64 - regional localization reference and implementation matrix

Research snapshot: 2026-12-22, updated with December 28 hardware testing and January 1 owner clarification. This is a reference, not a patch specification or an assertion that every GameCube feature should be ported. The matching Japanese N64 decomp remains the immediate priority; the original and rebuilt stock ROMs must remain identical. English Edition work is a separate, later stage from matching, and Enhanced Edition features require separate approval.

## Sources and lineage

The primary evidence for this document is the supplied PDF captures of The Cutting Room Floor (TCRF), credited to its contributors under their indicated CC BY 3.0 license. These are secondary historical research sources; the supplied Region Break video transcript is supplementary visual/playthrough evidence (especially chapters 2, 4, 5, 6 and 7). The accessible live site did not return the requested article content during this review; the captures were used instead. Links are included for future human verification. This is an independently organized summary and engineering interpretation, not a copy of the articles. Some TCRF sections are incomplete; any uncertain attribution, item ID, or implementation must be resolved against the actual game.

| Key | Source | Captured revision / scope |
|---|---|---|
| V | [The Cutting Room Floor - Version Differences](https://tcrf.net/Animal_Crossing/Version_Differences) | General lineage, regional presentation, mechanical differences |
| P | [Changes made in Doubutsu no Mori +](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Doubutsu_no_Mori_%2B) | [oldid 2216900](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Changes_made_in_Doubutsu_no_Mori_%2B&oldid=2216900), 2026-11-08 |
| A | [Changes made in Animal Crossing](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Animal_Crossing) | [oldid 2175960](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Changes_made_in_Animal_Crossing&oldid=2175960), 2026-09-06 |
| I | [Item Differences](https://tcrf.net/Animal_Crossing/Version_Differences/Item_Differences) | [oldid 2093882](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Item_Differences&oldid=2093882), 2026-05-26 |
| C | [Character Differences](https://tcrf.net/Animal_Crossing/Version_Differences/Character_Differences) | [oldid 2216902](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Character_Differences&oldid=2216902), 2026-11-08 |
| L | [Location Differences](https://tcrf.net/Animal_Crossing/Version_Differences/Location_Differences) | [oldid 2216903](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Location_Differences&oldid=2216903), 2026-11-08 |
| Q | [Changes made in Dongwu Senlin](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Dongwu_Senlin) | [oldid 2216899](https://tcrf.net/index.php?title=Animal_Crossing/Version_Differences/Changes_made_in_Dongwu_Senlin&oldid=2216899), 2026-11-08 |
| R | Supplied Region Break transcript, "Animal Forest+ vs. Animal Crossing" | Timestamps refer to the supplied transcript; video URL not supplied, and some narration is interpretation. |
| N | [Matching N64 fork](https://github.com/HitboxHero/af/tree/5540b873cdb41cf5169538d8aa1d5e6869ff70f4) | Reproducible source snapshot, 28.30% at time of research |
| G | [GameCube decomp](https://github.com/ACreTeam/ac-decomp/tree/986dce2514c2d4a2ba5fefb75360fa3e4f3a04c0) | Native GameCube source reference, not N64 binaries |

**Source selection:** Doubutsu no Mori (N64, Japan, April 2001) is the game being preserved. Doubutsu no Mori+ (GameCube, Japan, December 2001) expands the game; Animal Crossing (GameCube, North America, September 2002) localizes that expanded version. Doubutsu no Mori e+ (GameCube, Japan, June 2003) builds on the western release with additional features and some reversions. Dongwu Senlin (iQue Player, China, 2006) instead localizes the original N64 branch, making it a very useful intermediary for determining what can work within an N64-derived engine. European Animal Crossing is a separate localization with differing dates, labels and no e-Reader; it is not the English-US wording authority.

For each change use the following disposition:
- **E (English Edition):** native-equivalent localization, regional art and text only when cultural/American/linguistic motive is supported; exact counterpart and native constraints must be verified. Rows marked E before January 1 are candidate observations, not approval to change unrelated art. Ledger motive/disposition takes precedence.
- **R (reference only):** useful information for understanding the later game; preserve N64 functionality, avoid importing a later mechanic accidentally.
- **X (Enhanced candidate):** changes the gameplay/content, needs independent approval, design, storage budget and hardware QA. Do not insert these in stock matching or the English Edition automatically.
- **U (unverified):** source or ID correspondence not yet verified; never count as implemented.

## 1. Keyboard and input - highest-priority engine reference

| Version | Documented typing interface | Name capacity | Implications |
|---|---|---|---|
| N64 Japanese | Rotary/dial-based input with control-stick direction selecting a character and A committing; multiple character pages. | **6 player and 6 town characters**, verified source constants | Native storage and editor limits are distinct; no safe in-place expansion. |
| GameCube + | Japanese-style rotary input, expanded platform capabilities | Verify specific mode against GC reference | Compare Japanese scene and dynamic fields before choosing English equivalent. |
| GameCube US | Grid-style English QWERTY keyboard with lowercase/uppercase, punctuation, icons, space, backspace and confirmation; cursor navigation | **8 player/town characters** in GC reference | Visual and behavioral target; do not blindly transplant hardware-specific code. |
| GameCube e+ | TCRF general page groups e+ with its Japanese dial UI; transcript claims later keyboard adoption. | Verify specific modes; expanded kanji font | Disagreement is explicitly unresolved; not a primary US target. |
| iQue Chinese | TCRF Q shows a grid keyboard resembling US Animal Crossing, redesigned for the iQue controller and Chinese text. | **Three Latin characters observed for both player and town on hardware (Dec 28).** Serialized width remains unknown; two-byte encoding in a six-byte field is a hypothesis, not a confirmed layout. | Strong proof that an N64-derived branch can support a keyboard, not proof that it supports eight-character names or identical save layout. |

Sources: [V - Writing Interface](https://tcrf.net/Animal_Crossing/Version_Differences#Writing_Interface), [Q - Writing Interface](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Dongwu_Senlin#Writing_Interface), R 35:05-36:20. Screenshot observations from the project's hardware comparisons: replace Japanese name/destination prompts, the segmented destination arrow and dial with the US keyboard style, not just English captions on the existing dial. Preserve original stock input until matching is complete.
### December 28 hardware reference

The locally available, verified unQue Chinese adaptation reaches the grid keyboard and ordinary town gameplay on N64-compatible hardware after a per-ROM FlashRAM/no-forced-RTC configuration. The new keyboard has uppercase, lowercase, punctuation/symbol pages and native-style controller art. Player and destination entry accepted three Latin characters; the destination displays the Chinese village suffix separately. The bulletin board maximum screenshot appears to show 16 + 16 + 15 Latin glyphs (47 total), but exact editor/serialized capacity is not yet independently verified. The owner confirmed the shop sells only one item per transaction, the map retains numeric-numeric coordinates, fish/insects appear broadly native, dialogue reveal can be accelerated with button presses, and a narrow top-of-screen strip remains during building transitions. This is strong evidence for selective localized interface polish without wholesale GameCube gameplay changes. It is not proof of the eight-character name storage layout or the cause of the fade artifact. Keep original N64 gameplay in English Edition, support improved input/presentation and reviewed minor usability polish, and defer new mechanics such as bulk selling, new locations and catalog expansion to Enhanced. No ROM data or private screenshots are reproduced here.

### Verified engine anchors and research order

1. N64 [`include/m_private_internals.h`](../include/m_private_internals.h) defines `PLAYER_NAME_LEN 6`; [`include/m_land.h`](../include/m_land.h) defines `LAND_NAME_SIZE 6`. Name storage neighbors other fields. Previously tested naive in-place expansion corrupts adjacent data. GameCube [`m_land_h.h`](https://github.com/ACreTeam/ac-decomp/blob/986dce2514c2d4a2ba5fefb75360fa3e4f3a04c0/include/m_land_h.h) uses eight. Do not infer iQue storage width from the number of visible Chinese glyphs.
2. N64 [`src/overlays/submenu/ledit_ovl/m_ledit_ovl.c`](../src/overlays/submenu/ledit_ovl/m_ledit_ovl.c), `func_80884B30_jp`, already matched: player/town buffer selection, per-mode maxLength from `D_80884D70_jp`, clearing of the provided buffer, and editor open in program 10 mode 3. [GC LEDIT reference](https://github.com/ACreTeam/ac-decomp/blob/986dce2514c2d4a2ba5fefb75360fa3e4f3a04c0/src/game/m_ledit_ovl.c).
3. Shared [N64 editor](../src/overlays/submenu/ovl__0078CB80/ovl__0078CB80.c): shared init, insertion guard and native stick classifier are matched C. At the pinned source 45/55 functions are matched. `808883F8` is the shared constructor, not the name-limit setter (236 bytes still ASM); `80886674` board command dispatch is 128 bytes. The remaining draw/preview group `80886C78, 80886CC4, 80887768, 80887A78, 80887BF4, 80887DF0, 808881C0, 80888294` totals 4,836 bytes. [GC editor reference](https://github.com/ACreTeam/ac-decomp/blob/986dce2514c2d4a2ba5fefb75360fa3e4f3a04c0/src/game/m_editor_ovl.c). The earlier matching board section-switch `80886588` does not implement player-name expansion.
4. Future iQue examination: use only the locally supplied, lawfully available unmodified/decrypted reference or the separately identified unQue-patched version; record version and hashes, not ROM bytes. Distinguish original decryption/RTC/save/controller changes from Nintendo's localization. Trace player name and destination selection, max-length argument, cursor indexing, repeated insertion, accepted glyph encoding, copy/clear routines, uniqueness checks, letter sender/recipient fields, town name suffix rendering, persistence/reload and visitor/travel data. Measure whether limit counts bytes, glyphs or cells; compare 6/7/8/9 input lengths, explicit empty-name handling, multibyte/Chinese glyphs, and width vs capacity. Use emulator with isolated temporary saves, never the owner's Controller Pak. Record exact addresses/data structures only after evidence. The PDF screenshot establishes layout, not length or encoding; no unverified guess may enter the implementation.
5. After matching, plan a separate English-specific QWERTY implementation with keyboard art, N64 controller mappings, letter/case/punctuation/icon tables, glyph metrics, insertion/deletion, cursor repeat, display-list budget, dynamic message substitution and validation. Check every name consumer, save and migration separately. Test names including maximum-width glyphs, spaces, apostrophes, duplicate names, town lookup and mail, plus length of choices such as K.K.'s two US departure responses. No shortening official wording as a substitute for a real capacity solution.

## 2. UI, dialogue, language and audio

| Evidence | Localization target and validation | Disposition |
|---|---|---|
| US clock: time then weekday, month/day/year; lower-case punctuated a.m./p.m. after time. Japan uses year-first date and different AM/PM placement. Europe uses 24h and day/month. (V, R 36:20) | Match US display for Rover clock question, date adjustment panel, HUD, schedules, calendar/placeholders; verify weekday and ordinal formatting across midnight, leap day and AM/PM transitions. Keep RTC semantics. | E |
| US destination panel uses a solid arrow; Japanese adds village suffix/segmented arrow. iQue reportedly appends the Chinese village suffix to town names. (V,Q,R 35:40) | Use GC input art and bare English name where appropriate. Check suffix display separately from serialized name. | E |
| US dialogue boxes and decision labels differ in word spacing, line breaking, wait indicators, choices and page boundaries (user's side-by-side screenshots, GC source). | Compare scene/speaker/branch and page-control stream, not merely text ID. Preserve pauses, choice branch/delay/order, punctuation, contractions, color and name/town variables. Use exact US dialogue when it exists for the same N64 scene and retain N64-exclusive content as a distinct localization task. Do not hardcode test-player/town names; no guessed or shortened official wording. | E |
| Numeric acre labels in Japan vs letter-number coordinates in US (R 34:32). | Match exact GC axis convention in map screen, signs, directions and dialogue; verify both corners and every acre. The video gives an example but actual orientation must be checked against data, not presumed. | E |
| Town Tune: Japanese kana note labels vs US Latin note labels (V). | Swap the note-label glyphs while preserving pitch/octave and tune save encoding. | E |
| UI money: US groups thousands with commas; Europe uses periods. US English names/labels in inventory. (V, user tests) | Confirm actual item name, quantity, Bells formatting and length; use one Bells label, horizontal Items, Letters instead of Mail, separate town/player lines (not a speech bubble), Fish/Insects headers with original N64 slot count, Give/Quit menu, correct glyphs. | E |
| Laugh: Japanese curved effects vs US written Ha; thinking vortex vs cogs; crafty dark-line effect reduced; anger shape altered (R 32:48-34:25). | Compare exact effect models/textures/animation mapping by effect ID; prioritize laugh from user tests. Texture/render changes later, not in matching branch. | E |
| US startup title logo animation differs from Japanese; Japanese N64 startup has rotating color hardware logo; GC uses colored Nintendo fade; iQue has its own logo on white. US intro voices also differ. (V,Q,R 36:59) | Translate English title/logo and relevant UI with N64-safe rendering. Do not change platform identity to GameCube/iQue; animation/art redesign is separate review. | E/R |
| N64 output is approximately 320x240 vs GC higher-resolution output. GC video modes, input parallax timings and art are not proof of a N64 defect. (V, project testing) | Rebuild original scales/word widths for N64, validate top/bottom margin and transition strip in emulator AND hardware. Do not assume identical display-list sizes; 4MB/RDP budget. | E/R |
| Animalese US lower pitch/Western phonetics; startup voices adapted; e+ otherwise retains Japanese synthesizer. DJ K.K. live guitar and K.K. Ballad live/aircheck arrangements altered; New Year's and cherry-blossom music changed. Kapp'n song localized but character not N64. (A,V,R 15:42-19:54) | Identify samples/sequences/engine, test English vowels/consonants and punctuation timing; music arrangement swaps only for existing corresponding songs subject to review; Kapp'n is not an English omission. No sample/ROM distribution. | E / R/X |

**January 1 owner decision:** English adopts Nintendo of America-style changes for native-equivalent locations, assets, dialogue, culture and calendar only when the reason is American cultural/linguistic localization, including Wishing Well. Other motives (rights/copyright, censorship, gameplay, hardware/platform changes, unrelated redesign) preserve original N64 content; rights clearance for distributing any original asset remains a separate question. If the motive is unknown, retain native until reviewed. The [individual regional-change ledger](REGIONAL_CHANGE_LEDGER.csv) records each captured subject, observed change, inferred reason/confidence, disposition, and fields for exact N64/US resource IDs/hashes, motive evidence and testing. The matrix records evidence and constraints rather than a mandate to retain Japanese presentation. LOC-012 and LOC-017 govern each native-equivalent mapping. Where a later release assumes new content or absent actors, adapt the native scene instead of adding that content. Stock JP remains unchanged; optional original regional content can be restored in Enhanced. Review any older conflicting matrix note under this rule.

## 3. Buildings, signs, textures and matching furniture replicas

Source [L](https://tcrf.net/Animal_Crossing/Version_Differences/Location_Differences); supplemental [I](https://tcrf.net/Animal_Crossing/Version_Differences/Item_Differences) and R 20:03-27:56.

| Location | Japanese N64 / + vs US | Proposed treatment |
|---|---|---|
| Bell Shrine | N64/+ shrine beside a tree, night illumination, New Year coin/rope interaction; US/e+ Wishing Well lacks illumination and receives tossed Bell Coin. iQue retains a redesigned shrine with rope and roof ornaments omitted. | **E — authorized January 1:** localize the default English location to the official US Wishing Well, including compatible art, name/model replica, native-compatible coin interaction and New Year presentation. Preserve native rating, placement, collision and event state; no Farley/Tortimer import. Original Shrine remains in matching JP and optional Enhanced CONTENT-033. |
| Post Office | Postal mark removed for US window; interior bags localized to MAIL (R); Pete cap mark removed; iQue uses envelope mark. US/Australia bench replaced with e-Card Transfer Machine; Europe retains bench. | E: signs/bags/Pete and letter terminology; keep N64 bench and omit e-Reader/ETM-specific text. Post Model and mail-equivalent decoration should agree with chosen art. |
| Nook's Cranny | Japanese text-heavy sign vs leaf identity; iQue changes side sign palette. | E: GC sign/leaf-compatible asset, preserve base shop geometry/lighting; Shop Model matches exterior. |
| Nook 'n' Go | Western shop name/sign and different door textures; transcript shows removed recruitment sign. | E: sign, door, interior text; do not add new geometry unless required. |
| Nookway | Western shop name and door graphics, Nook model/uniform adjusted. | E: exact US text/art for shared shop tier. |
| Nookington's | Large redesign: signage, surface, doorway canopy and windows, top banners replaced by upper window; R notes changed mannequin placement and interior clearance/welcome signs. | E: start with logos and text. Geometry/layout or additional floor changes X unless separately validated against original N64 tier. Check mirrored welcome texture from US rather than blindly copying graphical errors. |
| Dump | Japanese schedule sign vs concise US label; same changes in Dump Model. | E: readable US signage, preserve original collection schedule; do not infer schedule from simplified sign. |
| Police | Exterior banner + poster, interior recruitment and wanted posters changed; an extra sign removed abroad. Transcript identifies exterior police label, interior recruitment and wanted artwork. | E: correct US art on existing UVs; decide whether hide extra sign later as layout change. Keep Copper/Booker roles. Police Model must match. Earlier lossless sign extraction/reinsertion verified, no art installed. |
| Redd's market/fireworks booth | Japanese writing and festive layout altered to US market identity/cart; uniforms also changed. | E: same-role sign/costume; don't swap event schedules or add missing interactions. Market Model coordinates with booth texture. |
| Cherry Blossom | Tatami/bento in Japanese; tables and western picnic food in US, along with music. | E art candidate if same actor slots/scene; X if collision/layout or event mechanics change. |
| Igloo | Japanese charcoal grill and mochi; US chowder pot/stove, distinct sound/animation. Kamakura Hibachi item is corresponding replacement. | E same scene theme where feasible; validate sound, collision and animation; preserve original N64 game/rules. |
| Villager house signs, sold-out signs, longer empty-house plot/dump notices | Transcript notes symbolic Japanese house nameplate vs US cursive style and different sold-out text. User observed spacing mismatch in longer signs. | E: inspect exact native texture/record and dynamic name field. Correct long-text layout and validate at smallest intended display. |

Asset workflow: identify original ROM resource, texture type/size/palette, model mesh/UV and display-list reference, compare official GC counterpart with nearest same scene and iQue variant; use lossless extraction and round-trip test first. Document IDs/offsets, not copied game assets. Preserve N64 collision and memory limits; test all lighting/animation variants, furniture replicas, interiors/exteriors. No generated substitutes where original official art is available and appropriate.

## 4. Character and outfit matrix

Source [C](https://tcrf.net/Animal_Crossing/Version_Differences/Character_Differences); R 1:03-9:05. Distinguish localized character art from changes already introduced with the Japanese GameCube port. The N64 game is not missing a redesign that belongs to + by default.

| Subject | Difference | Disposition |
|---|---|---|
| Player faces | N64/+ use dark eyes across all face variants; US/e+ recolor most, retaining four dark-eye variants. R notes US tanning introduction. | U: motive of palette changes requires evidence; keep N64 faces until cultural rationale established. Tanning is X (behavior). |
| Tom Nook | Japanese store character on loincloth vs leaf in US; Nook 'n' Go and Nookway models/color themes exchanged; lottery-day outfit Westernized. | E visual, map outfit by **store stage and event**, not same asset index. |
| Redd | Japanese market characters replaced with B and US shop/Fireworks outfit; letter B's expansion is not confirmed. | E art; verify normal/event variants separately. |
| Copper / Booker | Western police badges/uniforms replace Japanese uniforms; post/Police art goes together. | E texture/model with original skeleton. |
| Pete | Postal logo on cap replaced. | E. |
| Resetti / Don | Shirt/waist warmer replaced by overalls, helmets recolored yellow. | E, only actors present. |
| Chip | US model alters face/eye placement, glasses, muzzle/fur and clothing trim; booth photograph changes. e+ restores original character design but retains the US photo. | U: role equivalence is insufficient; inspect exact cause of model/photo redesign, retain native until cultural motive is supported. |
| Katrina | Japanese New Year outfit vs regular western-localized outfit in US/e+. | E for existing event; match costume branch. |
| Tortimer | + Japanese mayor appearance vs top hat/clear glasses international redesign. | X: mayor first present in +, absent from original N64. |
| Elina | + islander, international outfit/face alteration (forehead mark removed). | X: islander absent from base. |
| Cesar and Cousteau | US default clothing: Two-Ball Shirt instead of A Shirt for Cesar, Rally Shirt instead of Noodle Shirt for Cousteau; both retained item alternatives, not replacements; e+ reverses. | U: verify base resident and clothing identity; adopt changed default only if cultural reason is shown. |
| Jane | US design changes fur, face and eye shape; e+ reverted. | U: retain native design until motivation for US changes is shown; verify resident identity. |

Additional C-listed N64 -> GameCube model/palette differences (track individually and identify whether + already has the new look; not all are specifically English localization):

| Resident | Main differences to compare |
|---|---|
| Amelia | Larger repositioned pupils, different eyelid expression |
| Bangle | Bigger open eyes, pupil position |
| Bluebear | Smaller facial features/muzzle, paler cheeks, darker hair/redrawn mouth |
| Boris | Bluish-gray rounded eyebrows, different eye shape |
| Carmen | Warmer fur; pupils instead of solid eyes |
| Chevre | Rounder eyes, pink freckles, changed bangs |
| Cleo | Smaller nostrils and side-swept hair |
| Cupcake | Brighter fur, swapped eyelid/hair colors, smaller facial features |
| Fang | Darker fur, smaller/lower eyes, purple eyelids |
| Friga | Brightened feathers/blush, eyes/expression, removed brows |
| Gwen | Wider smaller eyes, pink eyelids, longer hair lock |
| Huggy | Beige/yellow fur, redesigned face |
| Kody | Larger closer eyes and smaller mouth |
| Lucy | Larger eyes, one prominent lash, flat hair shading, lower solid pink cheeks |
| Maple | Teddy-bear style facial redesign |
| Murphy | Right-ear green patch, smaller neutral face |
| Nibbles | Teal fur, smile, rounded teeth, yellow hair marks, freckles |
| Portia | Longer eyes, new mouth, repositioned nose/pupils, stern brows |
| Puck | Brighter pink areas and narrower eyes |
| Scoot | Darker skin and outlined narrower eyes |
| Spike | Darker skin, larger eyes, stitched scar |
| Static | Purple-to-blue fur, rounder spaced eyes, small pupils, changed mouth |
| Stella | Curved smile, beige skin, salmon blush |
| Tiara | Lightened skin, larger pupils, single lash |
| Ursala | Full dark hair, reshaped brows, cream muzzle, brighter fur |
| Valise | Blue-to-gray fur, eyes/hair redesign |
| Vladimir | Reddish fur, larger pupils, golden hair, added muzzle |
| Yuka | Smaller mouth, brighter fur, side bangs |
| Aziz, Hambo | TCRF identifies further changes but capture does not describe them. U; inspect actual assets. |

Never replace roster entries by index without matching internal species/ID. The US names already visible in the English build should remain correct; comprehensive roster/name audit remains separate from appearance. Keep original inhabitants and IDs even where some were omitted/replaced in later releases. Owner prefers native designs by default, pending individual side-by-side visual review; no automatic GameCube redesign.

## 5. Item identities, catalog, localization and art

Primary [I](https://tcrf.net/Animal_Crossing/Version_Differences/Item_Differences) and [P](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Doubutsu_no_Mori_%2B), [A](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Animal_Crossing), [Q](https://tcrf.net/Animal_Crossing/Version_Differences/Changes_made_in_Dongwu_Senlin).

**Important:** Same IDs across releases may denote different items. Map identity first, then official English name, texture/model, shop/reward/delivery references, alternate variants. Prior ACSE dictionary observation: N64 ID 0x5825 is Shrine, GC's equivalent is Wishing Well. Matching Japanese retains Shrine; LOC-017 explicitly authorizes the equivalent Wishing Well art and identity in English only. Use the N64 English dictionary as a cross-check and independently compare N64/GC name tables. Never import GC-only item IDs into stock matching. Build an explicit cross-version mapping of native ID, JP text, + ID/context, US label/asset, iQue ID/label, disposition and evidence; leave uncertain matches U.

### Clothing

| Original JP N64 / + | Later target / difference | Decision |
|---|---|---|
| N-Logo Shirt | G-Logo Shirt in GC; iQue logo item in Dongwu | R/E: console branding is version-specific; retain N64 platform identity (owner confirmed). |
| I Love 64 Shirt | I Love GC in +; Cherry Shirt in US/e+ | Retain original I Love 64 Shirt and platform identity; no GC/Cherry Shirt replacement (owner confirmed). |
| Three-Arc / Familiar Shirt | Fortune Shirt US/e+ | E art/name pairing; ensure default outfits reference same native slot. |
| Tomato Juice Shirt | Fishbone Shirt US/e+ (Tabby) | E same slot localized art/name. |
| W Shirt | Houndstooth Tee US/e+ | E same slot. |
| Puzzling Shirt | Palette/redrawn squares in US/e+ | E visual. |
| Party Dress 0x1814, Tuxedo 0x1818 | unused in N64, removed from + onward; Chinese names exist | R, preserve unused records and IDs, no new availability. |
| Festival outfits 0x2412 Plum Kimono, 0x2413 Somber Robe, 0x2418 Summer Robe, 0x2419 Bamboo Robe | US villagers wear regular outfits during the corresponding festivals; clothing records remain. | R/E decision for existing event costume only; do not remove items. |

### Furniture and art pairs (verify native IDs, model and names)

| JP item or visual difference | US counterpart or alteration |
|---|---|
| Bus Stop; Cubby Hole; Detour Sign; School Desk; Letter Cubby | Western designs |
| Graffiti Desk | Flip-Top Desk |
| Garbage Can | metal-style rather than blue plastic |
| Work Ahead | Men At Work Sign |
| Striped Cone | Traffic Cone |
| Fire Extinguisher | different label |
| Chalkboard | US subject label (Social Study); Europe different label, not our target |
| College Rule, Diary, Journal, Organizer, School Pad | mirrored orientation |
| High-End Stereo | speakers/front/control-panel redesign |
| Glass Top Table | glass/pattern layer order corrected |
| Mailbox | American style; Piggy Bank and Tissue remove Japanese postal symbol |
| Miniature Car | US left-hand-drive steering wheel |
| Nintendo Bench | international pill-shaped logo/domain arrangement; e+ restores Japanese design; introduced in + |
| Dump / Police / Post / Shop / Market Model | corresponding location art |
| Shrine Model | Localize to Well Model in English, corresponding native ID; original Shrine Model in matching JP/optional regional Enhanced |
| Kamakura Hibachi | Chowder (igloo counterpart) |
| Birthday Cake | English/Japanese main version; European languages have translated labels. |
| Mario/Luigi trophies | US/JP older base shape vs Europe/e+ shortened base; both trophies are US-added content. X. |
| Vibraphone | mirrored in e+, not mandatory for US English. |
| Fortune Paper and New Years Card | US/e+ artwork changed; preserve mail semantics. |
| Djimbe Drum / Iron Frame | + corrected Japanese spellings/descriptions; official English item naming cross-check needed. |
Paintings: N64's Dreadful and Novel Paintings (Munch/Mondrian) became unavailable normally in +, with limited Data Moving Service import; US/e+ IDs point at dummy assets, whereas Dongwu retains actual artwork per P. Separately, US replaces four Japanese artwork slots (Fine Painting based on Modigliani, Healing, Lovely, Pleasant Feeling) with Basic, Classic, Quaint and Scary paintings; do not assume pairings until ID-confirmed. A different Fine Painting (Gauguin) exists. Owner confirms retain ALL original N64 paintings, artwork and availability; use accurate English names for those native paintings. Do not substitute later paintings or assume rights clearance. A lists 58 other Japan-specific furniture items removed in US, 37 later restored in e+; supplied PDF does not expose hidden item list, so use a future item-ID comparison rather than inventing it. Bathhouse Wall, Worn-Out Mud Wall, Bathhouse Tile, Old Board Floor removed for US and restored e+. Keep the N64 catalog unless a specific asset substitution is justified by cultural evidence. P lists unused original furniture IDs: chest 0x10B0, modern den chair 0x1344, nice speaker 0x11F8, rack 0x10B4, unused dresser 0x12F0, unused monkey 0x1314, zabuton 0x109C. Later placeholder IDs are not replacement names.

### iQue replacement/addition ledger (Q)

Chinese localization changes include console logo furniture and shirt, grab-bag icon, and numerous regional furniture substitutions. Record IDs before adapting anything. Catalog leads named in supplied capture: Podium, School Desk, Graffiti Desk, Desk with Books, Yellow Sand Pile, Back Rubbing Bed, Bedside Table, Heating Oven, Wooden Slippers, Stone Table/Stool, Incense Burner, Terracotta and Bronze warriors/figurines (armored, kneeling, general, headless terracotta), painted face eggs, porcelain/pottery piggy banks, Wine Jar, Large Water Tank, Brazier, Wooden Toilet, Left/Right Stone Lion, Large Bonsai, New Year's Eve Goods, Noodle Man Rack, Guan Gong Statue; Round Forest Fence wallpaper and Light-Colored Wood Flooring; Mexican and Game Console shirts; soccer-themed Corner Flag, Goal, Electronic Scoreboard, Telephoto Camera, Billboard, Switching Cards, Audience Wallpaper and Green Field flooring. This list from Q is incomplete and does not identify replaced IDs. **R/X only**: use Chinese branch for resource/keyboard and native named-item evidence, not automatic imports. Q also notes carp red recolor; original N64 brown is not a translation bug. US Herabuna -> Brook Trout replacement lowers sale value from 300 to 150 Bells (A); that is a species/price change, not a pure translation. Owner explicitly approves the culturally motivated US Brook Trout substitution for Herabuna. Adapt the original native species slot, art and localized wording; retain native price and spawn/availability pending an explicit balance decision. No additional species or altered count.

## 6. Distinguish GameCube additions from localization

The following arrived primarily with + (P). They are not missing English strings or N64 defects. Use in dialogue mapping as exclusions, and any future implementation belongs to Enhanced scope unless expressly requested.

| Added or changed after N64 | Project treatment |
|---|---|
| Island/GBA link, Animal Island GBA mode, museum (four wings), Able Sisters pattern creation (350 Bells), e-Reader | X; don't insert references to unavailable features. European US-localized variant without e-Reader is helpful for context but not wholesale text source. |
| Blathers, Kapp'n, Mabel, Sable, Tortimer, Wisp; two regular villagers Punchy and Cheri; 18 islanders (Ankha, Annalise, Bliss, Boomer, Bud, Dobie, Drift, Elina, Faith, Flash, Flossie, June, Maelle, O'Hare, Pigleg, Plucky, Rowan, Yodel) | X. Capture has an inconsistent count/list (reports five special, actually names six; islander list appears incomplete). Verify actual roster rather than rely on totals. Franklin and Farley arrive in US (A), not base. |
| Breakable axe after 23 uses; golden shovel/net/rod/axe; expanded house floors/basement; 57-59 GC card blocks vs N64 save | R/X. Keep stock tools, house and save behavior. Separate future schema/feature work. |
| Eight new fish (Arapaima, Barred Knifejaw, Crawfish, Frog, Jellyfish, Killifish, Red Snapper, Sea Bass) and eight new bugs (Ant, Bagworm, Mole Cricket, Mosquito, Pill Bug, Pond Skater, Snail, Spider) | X. Original 32/32 collection; GC menus may show 40; use US-style labels/layout adapted to original capacity rather than adding entries. |
| Gulliver's Treasury (20 items), island-exclusive furnishings and Aloha shirts, Aerobics Radio, G Logo, Museum Model, Nintendo Bench, sign board | X where absent; do not translate random N64 Gulliver reward into later GC exclusive mechanic. |
| NES games: seven original Famicom games plus later additions; + expands with Baseball, DK3, Gomoku Narabe Renju, Clu Clu Land D, DK Jr Math, Punch-Out, Wario's Woods, Mahjong, Super Mario Bros, Ice Climber, Mario Bros, Zelda. US models become NES with boxes; Renju/Mahjong replaced by Soccer/Excitebike, various ROM/access changes, unique named boxes, Super Tortimer gag item. | R/X. Retain original titles, acquisition routes and native save rules. Only localize names/UI for games actually present. No ROM bundling or substitute gameplay. |
| US adds Mario/Luigi trophies and Mario Theme (10 objects + Block Flooring/Mushroom Mural); GC promotional passwords, regional codes and e-Reader delivery. | X. No automatic port or nonexistent NPC dialogue. |
| V: N64 released fish bounce, GC dives immediately; creatures' acre/ocean behavior differs; N64 Wendell accepts fish only vs later edible items; N64 catalog handhelds umbrellas only; one storage item/radio song instead of larger GC capacity; stationery single sheet vs four pack; dropped items sprites vs later 3D models/distinct ground icons; GC town travel/card features; e+ ink meter absence and bolder kanji font. | R. Keep original mechanics, don't import GC hardware/save/data behavior. Graphic presentation changes are separately reviewed if desired. |
| Data Moving Service from original N64 to + exported selective save data; inventory letters/delivery items/exclusive shirts/catalog entries were not all preserved. | R: official precedent for explicit migration, not permission to discard player data. Native save changes require versioning/migration and rollback. |

## 7. Holiday/event text matching and culture

P/A/V and R: US localization transformed many Japanese calendar events, not just strings. **Use this as a scene-alignment and reward guardrail.** The base N64 lacks Tortimer; even if an original event existed in N64, a +/US mayor reward/dialogue may be absent. Dates below are from source versions, not claims about N64 event logic. Align original event script and actor list first. Native-equivalent calendar/cultural substitutions are authorized if culturally motivated; event internals, availability changes with non-cultural reasons, new actors and rewards remain separate.

| + Japanese context / reward | US change | Guardrail |
|---|---|---|
| New Year: food, shrine rope; Katrina special dress | Diary reward, well/coin, regular fortune outfit | English Well/coin presentation approved; adapt native event branch and actor interaction, not GC-only rewards. |
| Seven Herbs Jan 7 Weed Model | Founder's Day Aug 21 Weed Model | Don't invent mayor event. |
| Coming of Age second Mon Jan Tailor Model | Graduation second Fri Jun | No mayor in original. |
| Bean-Tossing Feb 3 set | Removed | Audit actual N64 applicability and official US removal; decide replacement/retention with progression review, not automatic deletion. |
| Valentine's Feb 14 / White Day Mar 14 gendered gifts | Reciprocal Valentine's, White Day gone | Verify gender flags/date; wording must match existing event. |
| Hometown Feb 11 Station Model | random July date except 4th | Confirm base trigger. |
| Girl's Day Mar 3 Lovely Phone | Mother's Day Lovely Phone | Later reward route, not original dialogue. |
| Spring Day vernal equinox Market Model | Market Model on Sale Day | Avoid conflation. |
| Sports Fair spring Mar 20-21; autumn 2nd Mon Oct | spring Mar 20-21, autumn Sep 22-23 (A) | Validate exact stock timing; preserve exercises. |
| Cherry Blossom Apr 5-7 Pink Tree Model, JP picnic | Western food/table arrangement | Art candidate same event; reward mayor absent. |
| Fresh Green Apr 29 Tree Model | Nature Day Apr 22 | Use official regional date for the verified native equivalent after event scheduler/seasonal QA; no new event. |
| Garbage Day May 3 Dump Model | Spring Cleaning May 1 NA / Mar 15 Europe | Don't copy Europe dates into US version. |
| Children's Day May 5 Locomotive | Father's Day Locomotive | Map equivalent regional date/theme after verifying native actor logic and reward route. |
| Summer Fishing every Sunday June, sushi | Angler Trophy | Match fish tourney scene, not mayor reward if absent. |
| Tanabata Jul 7 | Removed, Palm from Redd | Review documented US omission and native reward route; no invented event or silent loss of reachable progression. |
| Summer Day Jul 20 Life Ring | Removed; island source | Island absent, preserve original item if present. |
| Fireworks Saturdays August, Three-Foot Ball; robes | July 4 Bottle Rocket, normal outfits | Use localized US date, wardrobe and dialogue together where the native event supports the counterpart; no inconsistent calendar/text. |
| Morning Aerobics Jul 25-Aug 31, 6-7 on fine days, exercise card/radio | +/US may have associated exercise routines | Validate original N64 sports logic; no importing additional event. |
| Moon viewing uses lunar calendar; Tsukimi Dango and later Moon item | Harvest Moon Moon item; Meteor Shower Aug 12 Telescope | Original lunar/RTC event/date and rewards preserved. Source notes 2000-2032 conversion table and 2030 selectable cap in +; unQue 2099 is patch, not proof original ROM supports it. |
| Mayor's Day Sep 15 Well Model | day following first Mon Nov | Later/absent character. |
| Autumn Day equinox Katrina model | Officer's Day Nov 11 Police Model; Halloween Katrina model | Keep original Halloween interaction; no absent reward. |
| Autumn fishing Sundays November Big Haul Flag | Fishing Trophy | Verify native event and prize. |
| Winter Day Nov 3 Snowman model | Snow Day Dec 1 | Use verified localized equivalent date where safe; otherwise flag the unresolved calendar decision. |
| Labor Day Nov 23 Shop Model | first Mon November NA / May 1 Europe | Preserve US source variant only when matching appropriate event. |
| Fukubukuro first three days of year | Sale Day 4th Fri Nov, grab bags priced by year, Redd appearance | Map equivalent US timing and terms where verified; retain native economy unless a bounded substitution is specifically approved. |
| Eve Eve Dec 23 / Dec 24 Jingle | Toy Day Dec 23; Dec 24 Jingle Comes to Town | Keep actual date, gift flow and variables. |
| New Year's Countdown noodles | Noisemaker | Item/actor guard. |
| No Japanese + equivalent | Groundhog Day Feb 2, April Fools Apr 1, summer camping weekends June-Aug, Explorer's Day 2nd Mon Oct, Harvest Festival fourth Thu Nov/Franklin | X new US content; not missing original N64 dialogue. |

## 8. How to use this during and after decomp

- Current matching objective is genuine complete N64 C recovery; see current README progress and verified milestones. Continue all-code passes plus selective isolated Codex review of genuine mismatches. Do not count translated text, padding, art, copied assembly, or approximations as C recovery.
- For every candidate, confirm source comes from native disassembly/real reference, review changed functions, rebuild both stock ROMs, compare both byte-for-byte, run `python3 tools/verify_decomp_delta.py <prior-commit>`, then use the project objdiff metric and update progress documentation. At milestones re-run the aggregate audit from 86669aa and correct any exceptions before publishing. The already published negative-control test changed one constant and verified the regular build rejected a one-byte mismatch.
- Future localization mapping: one row per native record/asset with native location/ID/hash, Japanese meaning/scene/branch, exact US counterpart (GC source ID and control tokens), + and iQue witnesses when helpful, disposition (E/R/X/U), reason, constraints, and independently reproduced test. Mark missing GC exact match U; no fabricated translation or duplicate inferred mapping. Map static and dynamic phrases separately. Chinese is corroboration, not the American wording authority.
- Prioritize dialogue/input engine, shared constructor, keyboard render path, page waits/choices and variable limits; defer cosmetic dial work and all functional changes for now. Then US keyboard, exact K.K./Rover/Nook sequences; remaining menu/item names and layout; signs/visual assets; controls and polish. Before calling any version playable, isolate save tests, run hardware checklist and verify no feedback regression in user screenshots. Preserve N64 gameplay quirks unless explicit feature decision.
- Open questions: actual Dongwu Senlin player/town serialized buffer sizes and exact bulletin board/renderer limits; native vs Chinese editor/encoding implementation; exact + vs US-only resident asset deltas; item ID mapping for replacements and missing hidden furniture list; exact acre orientation; version-specific choice/control codes. These are research tasks, not confirmed changes.

See [LOCALIZATION.md](LOCALIZATION.md), [TECHNICAL.md](TECHNICAL.md), [REFERENCES.md](REFERENCES.md), [ENHANCED_EDITION.md](ENHANCED_EDITION.md) and [TESTING.md](TESTING.md) for the existing project scope and verification procedures.
