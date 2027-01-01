# Blocked matching candidates

See [AGENTS.md](../AGENTS.md) for the bounded-attempt rule. Keep old observations as history; check the current fallback status before reopening any entry. Add native address, best observed mismatch, evidence tried and revisit trigger. Never count a blocked candidate as matching. The [technical-debt register](../docs/DECOMP_TECHNICAL_DEBT.md) contains earlier detailed pass histories.

## Earlier observations (historical; may since be resolved)

ac_reserve func_80A0940C_jp: reverted after 2 attempts; final asm-differ score 105.
ac_ride_off_demo aROD_actor_move: left in assembly; action pointer at actor+0x17C remains undeclared; 0 attempts.
ac_ride_off_demo func_80953C90_jp: left in assembly; state/action pointer at actor+0x174/0x17C remain undeclared; 0 attempts.
ac_ride_off_demo func_80953C24_jp: left in assembly; func_800B2C80_jp has no verified prototype; 0 attempts.
ac_ride_off_demo func_8095388C_jp: left in assembly; func_800B2D74_jp has no verified prototype; 0 attempts.
ac_ride_off_demo aROD_actor_ct: left in assembly; demo clip fields +0/+4 are undeclared; 0 attempts.
ac_ride_off_demo func_809538CC_jp: left in assembly; common_data+0x10A3E remains opaque; 0 attempts.
ac_ride_off_demo func_80953974_jp: left in assembly; train pointer at actor+0x180 remains undeclared; 0 attempts.
ac_ride_off_demo func_80953910_jp: left in assembly; train pointer at actor+0x180 remains undeclared; 0 attempts.
ac_ride_off_demo func_80953B30_jp: left in assembly; func_800628F0_jp has no verified prototype; 0 attempts.
ac_ride_off_demo func_809539CC_jp: left in assembly; station actor/state at actor+0x184/0x188 remain undeclared; 0 attempts.
ac_ride_off_demo func_80953B98_jp: left in assembly; actor fields +0x180/+0x184/+0x188 and func_800B2D18_jp prototype are unverified; 0 attempts.
ac_ride_off_demo func_80953A44_jp: left in assembly; station actor at actor+0x184 and func_800B35E4_jp prototype are unverified; 0 attempts.
ac_ride_off_demo aROD_actor_dt: reverted after 1 attempt (score 10); actual demo pointer is opaque Clip.unk_0A0 at common_data+0x100AC, not declared Clip.unk_09C.
ac_npc_sleep_obaba func_809CF138_jp: B, 20 bytes; 0 attempts; undeclared NPC byte +0x7C9; original assembly retained.
ac_npc_sleep_obaba func_809CF058_jp: B, 32 bytes; 0 attempts; undeclared NPC bytes +0x7D4/+0x7D5/+0x7D6; original assembly retained.
ac_npc_sleep_obaba func_809CF0AC_jp: B, 32 bytes; 0 attempts; undeclared NPC word +0x188 and byte +0x7C6; original assembly retained.
ac_npc_sleep_obaba func_809CF170_jp: B, 40 bytes; 0 attempts; undeclared actor callback +0x93C; original assembly retained.
ac_npc_sleep_obaba func_809CF240_jp: B, 48 bytes; 0 attempts; undeclared NPC word +0x7A8 and callback +0x7D0; original assembly retained.
ac_npc_sleep_obaba func_809CF024_jp: B, 52 bytes; 0 attempts; undeclared NPC demo flags word +0x80C; original assembly retained.
ac_npc_sleep_obaba func_809CF078_jp: B, 52 bytes; 0 attempts; undeclared NPC word +0x188 and bytes +0x72B/+0x7C6; original assembly retained.
ac_npc_sleep_obaba func_809CF2A0_jp: B, 68 bytes; 0 attempts; undeclared NPC callback +0x7A4 and byte +0x7FD; original assembly retained.
ac_npc_sleep_obaba func_809CF0CC_jp: B, 108 bytes; 0 attempts; undeclared NPC bytes +0x7C6/+0x72B and actor state/callback +0x938/+0x93C; original assembly retained.
ac_npc_sleep_obaba func_809CF1C8_jp: B, 120 bytes; 0 attempts; undeclared NPC action bytes +0x7C5/+0x7C6; original assembly retained.
ac_npc_sleep_obaba aNSO_actor_ct: B, 160 bytes; 0 attempts; undeclared NPC schedule callback +0x7C0; original assembly retained.
ac_t_umbrella func_80A1EE48_jp: B, 60 bytes; 0 attempts; undeclared umbrella scale vectors +0x1D4/+0x1E0; original assembly retained.
ac_t_umbrella aTUMB_actor_move: B, 80 bytes; 0 attempts; undeclared umbrella action +0x1CC and callback +0x1C8; original assembly retained.
ac_t_umbrella func_80A1EF20_jp: B, 116 bytes; 0 attempts; undeclared umbrella callback/action/frame/opened fields +0x1C8/+0x1CC/+0x1D0/+0x1EC; original assembly retained.
ac_t_umbrella func_80A1EE84_jp: B, 124 bytes; 0 attempts; undeclared umbrella action/frame/opened fields +0x1CC/+0x1D0/+0x1EC; original assembly retained.
ac_t_umbrella func_80A1ED4C_jp: B, 252 bytes; 0 attempts; undeclared umbrella action/frame +0x1CC/+0x1D0 and N64 interpolation-table type; original assembly retained.
ac_t_umbrella aTUMB_actor_draw: B, 448 bytes; 0 attempts; undeclared umbrella scale vectors +0x1D4/+0x1E0; original assembly retained.
ac_yatai func_80A76F50_jp: B (unverified local field value), 528 bytes; 0 attempts; xyz_t pos.y at sp+0x7C is passed without initialization; matching C would require forbidden undefined behavior; original assembly retained.
ac_yatai func_80A77190_jp: reverted after 2 attempts; final asm-differ score 52 (stack/register allocation); original assembly retained.

## Current carry-forward (Dec 29, 2026 UTC)

- Quest 8091B7FC: 272 native / 276 candidate bytes after switch-order refinement; callback spill and branch layout still differ. Revisit when native callback lifetime is understood.
- Room 8093BFF4: 128/112 bytes; native parameter spill. 809421A8: 84/104, shared upper relocation for contiguous vector table. 809467F0: 104/104, six register/unsigned-field differences. 809452BC: 116/116, four floating-point instruction differences. 80946C58: 164/164, 24 graphics frame/register differences. Revisit only with new native type, relocation, or lifetime evidence.
- First-job 8091CBE8: 160/160, two frame-size instructions (0x48 native vs 0x40 compiled); no invented padding. Revisit on new local-lifetime evidence. 8091D3E0: not attempted, native letter offset 0x2A versus shared header 0x32. 8091D594: not attempted, shared callback return type inconsistent with native dispatcher; review native consumers before editing.

## Dec 29 05:45 UTC — NPC placement/return-home family

- 80A24A8C (636 native bytes): ordinary C with native placement subobject at manager +0x1C0, original home checks and 108001 counter; two compilations both 652 bytes, best 118 differing instruction words. Separate native cursor registers, conditional loads and stack lifetimes remain unresolved. Reopen when surrounding placement routines establish the dataflow or a new native compiler-lifetime hypothesis.
- 80A2487C (528 native bytes): ordinary C with unsigned frame modulo 420, native walking dispatch and corrected candidate player-position argument; first compilation 528 bytes/103 differing words, refinement 524 bytes/122 differing words. Need native mask spill and cursor allocation/dispatch source structure. Reopen with fresh evidence only.
- Existing 15 previously blocked manager candidates were reviewed but not retested unchanged. Original function fallbacks and shared header restored; no C credit or name changes.

## Dec 29 06:45 UTC — dragonfly behavior overlay 007E08D0

- 808E748C: 132/132 bytes, nine FP register/lifetime differences. Revisit with native ground-height expression dataflow.
- 808E7690: 216/216, six instruction scheduling/store differences; revisit with native branch and speed-control lifetime context.
- 808E7768: 344/344, 16 differences around collision-bit tests and dispatch. Revisit with shared collision helper context.
- 808E78C0: 884 native/880 compiled, 58 word differences, native switch/action scheduling and local spill. Revisit after neighboring state routines are understood.
- 808E7C34: 256/256, 26 register/store and branch differences. Revisit with original release/escape local lifetimes.
- All five retained original ASM; 7510 became exact after reversing equivalent speed comparison operands to match native FP operand order. No invented padding or skipped verification.

## Dec 29 07:15 UTC — ladybug/mantis behavior overlay 007E18F0

- 808E8220: 488/488 bytes, 27 instruction differences in pointer-end loop registers, frame and local dataflow; revisit with native iteration and local lifetime evidence.
- 808E85A0: 608 native/616 candidate, 77 differences in timer branch, absolute-value expression and register allocation; revisit with native movement boundary code.
- 808E8868: 196/192 bytes; two attempts (31 then 20 instruction differences), gravity-store ordering improved; unresolved random yaw subtraction and reload, revisit with native angle arithmetic/local lifetime evidence.
- All three retained original ASM. 808E844C intentionally not attempted.

## Dec 29 07:45 UTC — firefly behavior overlay 007E2440

- 808E90C4: 176/176 bytes, best three FP register differences, three attempts including reordered addition and direct expression (eight differences). Revisit with native floating-point local lifetime evidence.
- 808E94F8: 188/184 bytes, 28 register/scheduling differences in escape initialization random yaw. Revisit with native release-angle arithmetic.
- 808E9348: 432/432, 21 differences in stack and random steering temporary allocation. Revisit with native angle lifetime.
- 808E8D70: 684/692, 101 differences in placement table loop, frame and registers. Revisit with native cached position and weather-check dataflow.
- 808E9614: 796/784, 180 differences in global player/light state and local allocation. Revisit after surrounding light callbacks are understood.
- All five retained original fallbacks. 901C became exact by restoring native alpha-store sequence across three attempts.

## Dec 29 08:15 UTC — cicada behavior overlay 007E3170

- 808E9C2C: 276/276 bytes, three differing instruction words in native gravity-clamp store scheduling; alternate conditional branch and ternary attempts both 280 bytes/53 differences. Retain native fallback. Reopen on fresh evidence for original clamp local lifetime and countdown read scheduling; similar pattern to neighboring butterfly/firefly/insect routines.
- 808E9AA0 and 808E9D40 remain untouched.

## Dec 29 08:45 UTC — beetle behavior overlay 007E3990

- 808EA778: native 288 / C 284 bytes, 45 differing words in random-angle subtraction, integer register choice and branch layout. Explicit offset-local refinement unchanged. Retain fallback and reopen with native angle temporary lifetime evidence.
- 808EA584: native 500 / C 484 bytes, 80 differing words in stack pointer placement, reaction float store scheduling and counter paths. Explicit world-position pointer refinement still 484 bytes/80 differences. Retain fallback and reopen with native local lifetime / reaction constant scheduling evidence.
- 808EA448 remains untouched.

## Dec 29 09:15 UTC — cockroach behavior overlay 007E4130

- 808EB350: native 336 / C 332 bytes, 43 differing words initially, 46 after local order and explicit angle assignment. Native 0x20 frame, player spill and random-angle subtraction scheduling remain unresolved; retain fallback until fresh local-lifetime evidence.
- 808EAA60: native and candidate 556 bytes, 72 differing instruction words; explicit iterator advancement unchanged. Native five-position search, loop-end materialization, register allocation and stack layout need further evidence. Retain fallback.
- 808EACD0 and 808EAE0C remain untouched.

## Dec 29 09:45 UTC — police item actor

- 808EBA24: native and C 104 bytes, five differing instruction words in draw-flag clear, block count fetch and table/iterator setup. Pointer local plus guarded do-while refinements unchanged; three attempts. Retain native fallback until fresh native scheduling evidence.
- 808EBB4C matched after standard opaque-display macro and direct native work-context expression. 808EB720 matched first attempt.

## Dec 29 10:15 UTC — post office item actor

- bPTI_actor_draw (808EBFD8): native 364 / C 368 bytes, 72 differing words using an unsigned field pointer. Direct cast of existing signed byte members produced 364 bytes/26 differences; native opaque-display macro reduced to 364 bytes/10 differences, chiefly count and position-table register allocation. Retain original fallback after three attempts; reopen with fresh native local-lifetime evidence.
- bPTI_actor_ct matched on the first attempt.

## Dec 29 10:45 UTC — Birth_Control actor setup

- 80935DF0: native/C 168 bytes, six differing words in initial block-coordinate loads vs independent actor-list index scheduling. s32 coordinate locals/ActorInfo pointer and GC-style last-block pointer refinements unchanged across three attempts. Retain ASM; revisit with fresh native scheduler evidence.
- aBC_actor_move (809364C8): native 380/C376, 75 differing words around setup equality and stack-local coordinate pairs. Explicit setup-result local did not improve. Retain ASM; revisit once native state-field layout and call lifetime are understood.
- 80935FA8: native 532/C528, best 74 differing words after changing result-local initialization, nested switch branch layout and profile indexing unresolved. Retain ASM.
- 8093629C: native 556/C552, 80 differing words, current-play pointer variant unchanged; profile-table addressing and moving-actor bitfield lifetime unresolved. Retain ASM.
- All trial-only header refinements were reverted; original fallbacks and source unchanged.

## Dec 29 11:15 UTC — My_Room furniture interaction

- 80936B7C: 436 native / 440 C, 54 differing words; outer-scope declarations and explicit layer load reached 436/20; restoring conditional layer load and scoped bit local returned to 440/54. Needs native 64-bit temporary lifetime and aggregate position scheduling evidence.
- 8093A530: 436 native/C, initial four differing words in callback output stack slots (+0x54/+0x5A native, +0x58/+0x5C trial). Moving output locals to function scope resulted in 23 differences; moving to outer inner-loop scope resulted in eight (including frame size). Retain ASM pending native stack-local ordering/lifetime evidence.
- 80938D44: 428 native / 440 C, 83 differences, then pointer traversal 436/84. Need exact bank allocation statement order and end-pointer relocation plus original rodata ownership; retain fallback.
- 80941DC8: 472 native / 484 C, 112 differences, direct halfword access 468/88. Need typed native halfword fields and precise branch scheduling; no speculative shared layout edits.
- 80939350: 420 bytes exact after declaration lifetime/order refinement; separately named aMR_MsgControlOwnerExistItem following native table and ownership-transfer behavior. No other candidates accepted.

## Dec 29 11:45 UTC — shop master schedule and lottery tickets

- 80A6E094 and 80A6E0E0: native/C 76 bytes each, seven differing register words; explicit route index local changed to nine, explicit coordinate widening returned to seven. Retain native fallback pending argument expression and temporary allocation evidence.
- 80A6E13C: native/C 92 bytes, best ten differences including coordinate subtraction; index local and widening failed. Same family as previous two; retain.
- 80A6DEAC: native 84/C80, 14 differences; explicit TRUE comparison 88/13; reversed equality and branches 84/7. Need native boolean materialization and branch polarity evidence; retain.
- 80A6CD68: native/C 180 bytes, three then two differing words (common-data base scheduling around two counter initializations). Declaration/initialization order refinements failed; retain pending native loop scheduling evidence.
- 80A6DFA0: native/C 88 bytes exact with typed actor alias before RTC aggregate copy, after two differing stack-slot instructions on second attempt. Separate aSHM_think_init_proc rename supported by equivalent GameCube routine and native callback/offsets.

## Dec 29 14:45 UTC — quest transaction handlers

- 8091F2E0: native 128/C132, 28 differing words; separate sum with refreshed private pointer C136/30, direct common-data sum C136/30. Preserve ASM pending evidence for native private pointer lifetime and v1/v0 sum split.
- 8091F360: native/C156, seven differing words in final manager reloads, byte stores and epilogue after exact earlier shared-base/pocket operations. Defer rather than induce reloads with artificial volatility or casts; revisit with actual state-field layout/source evidence.
- 8091F3FC: native/C92, seven differing words in same final manager reload/store sequence; retain ASM for same reason.
- 8091F2B0, 8091F458, 8091F4D4 and 80920DF4: 336 bytes accepted; original fallbacks preserved in private audit archive.

## Dec 29 15:15 UTC — broad pass

- 8091D7B0 weighted selector: native 184/C204, 38 mismatches, pointer traversal/late counter init 204/43. Needs native byte counter allocation and stack lifetime evidence.
- Math3DPlane (800DC154): native 276/C268, 63 differing words. GC vector formula compared; original split BSS float references and late-rodata scheduling differ.
- padmgr_PakConnectCheck (800D6B8C): native 252/C240, 51 differing words; GC loop with N64 state/round robin differs in global index/pointer allocation.
- mFM_RenewalReserve (800878D4): native/C220, 27 differences; explicit stride second draft 220/32. Native loop-local register allocation unresolved.
- mMsg_Set_free_str (8009D6D0): native/C336, 26 differing words; GC-style bounded substitution loop has different compiler register allocation. mMsg_Set_item_str (8009D88C): native/C280, 47 differences; same issue.
- 8008EA5C field treasure placement: native580/C584, 143 differences; pointer and stack allocation, overlapping data labels.
- 80A999D0 fossil bobber search: native/C436, 58 differences; local width, saved position and table relocations.
- 809188C8 quest slot scan: native384/C388, 91 differences; stack allocation and native loop data flow.
- 80919AE0 quest record dispatch: native180/C176, 12 differences on both direct and explicit slot local; native branch scheduling and result register.
- 80919BC4 quest string substitution: native/C384, 19 differences, native stack buffer arrangement and pointer spill unresolved.

## Dec 29 15:45 UTC — seasonal and replacement trials

- Four seasonal burial bodies 8090EED4/808EDB74/808F8AD4/80903AC4: native/C452, best two words differ in non-glowing-hole branch and delay slot; alternate early returns worsened. Retain pending exact native common-exit control flow.
- Seasonal cut counters 8090FD84/808EEA24/808F9984/80904974 native236/C248, 53 differences; fruit drop 8090FE70/808EEB10/808F9A70/80904A60 native/C332, best17 differences in split data operand materialization; hole effect 80910660/808EF300/808FA260/80905250 native228/C220, 52 differences, alternate loop C232/54; shadow 809118F0/808F0590/808FB4F0/809064E0 native/C500, 35 differences; type 80911CD8/808F0978/808FB8D8/809068C8 native/C436, 74 differences; body 80911F58/808F0BF8/808FBB58/80906B48 native232/C224, 55 differences. Native shared families remain fallback until compiler and layout evidence; no redundant seasonal trials.
- 809E7628 native/C76 seven register differences; 809671D8 native/C84 best ten comparisons/returns; 80961274 native60/C64 best13 branch differences; 80A18170 native72/C192, loop unrolling; 80A1902C native64/C64 best10; 80942688 native/C60 eight; 80945028 native/C92 best7; 80938C24 native80/C76 best19; retain fallbacks.
- 800959AC native128/C124 16 differences; 80060D78 native/C48 six; 8007D3F0 native/C24 three; 808BE8C4 native164/C156 29; 808BED44 native/C32 best4; 8091E9FC native152/C156 27; 8091FB24 native/C156 29. Defer until native stack/branch or source evidence.

## Dec 29 16:15 UTC — native predicates, quest and object-bank candidates

- Player/field/message boolean families: mPlib speak/boat/door/wade request priority, 800B5DA8/800B5DEC/800B5E30/800B5EA4 and mMsg_Check_not_series_main_wait failed native boolean/branch code generation on repeated real C drafts. 800B2350 native/C84 best2 words; 800B22FC native84/C80 best10; 800B11F8 and resource-bank 800B1AE0/800B1B6C still differ. 80A23364 native/C140 best19; 809593D4 native/C96 best2; 80092BA0 native72/C68 best11. Retain original fallbacks pending native type or control-flow evidence.
- Quest 8091EC58 native268/C272 63 differences; 8091DD04/8091DE8C/8091E04C exact-sized two stack differences; 809187C8 native/C76 four differences; 8091A02C native180/C176 40 differences (initializer copy); 80955264 native132/C124 ten differences after native field correction; 80955E88 native128/C132 28 differences.
- Event 8095BC60 native/C124 best3 stack differences; handover 80963E08 native/C72 best2 stack differences; Gyoei 80A5B04C native/C144 best2 stack differences; mailbox 8096D0E0 native180/C176 18 differences; 80A64B20 native72/C60 14 differences. Do not treat close instruction counts as matches. Use original ROM/GC to resolve meaningful declarations and callbacks rather than padding or compiler tricks.

## Dec 29 16:45 UTC — shared shop, UI and engine near matches

- Shared shop quantity labels 809CB044/809A6598/809AAEB8/809CFF74/809B73C0 native 212/C212 best14 differences; player-angle 809CB874/809A6DC8/809AB6E8/809D07A4/809B7C68 native/C272 best12; renovation wait 809CC12C/809A7680/809ABFA0/809D105C native416/C428 77. Preserve original until native scheduling/pointer context improves. Five sale-answer bodies matched and are not blocked.
- Handbill/message DMA 800935F8/80093738/80093878/8009E388 native320/C316 best21, stack and epilogue; 80889028/8089447C native228/C224 ten (no fake labels); 8088A604 native/C228 41 plus string ownership; 8086F960 native/C120 best7 FP grouping; 8087D480 native156/C160 25. 8009EA2C native280/C296 41, 800A03B0 native200/C196 40, 800A4E74 native196/C152 34.
- Flash 8008F8A0 native/C152 initially18 differences; 8008F530 native204/C200 best40; 8008F968 native192/C180 38; 8008FA74 native/C64 four. House 8009480C native420/C412 102 and 80094A04 native/C140 best12. Collision-cache 80089704 native204/C208 26; 800897D0 native/C184 19. Event status/schedule mEv_check_schedule, mEv_check_status, mEv_clear_status, 8007FEBC remain fallback; avoid out-of-range pointer arithmetic. NPC event request 809761C0/8099867C native152/C156 37; texture lookup 80980014/809A059C native/C184 20.
- Item range predicates 80AB0E54/0E78/0E9C/0EC0/0EE4/0F08 native36/C40 seven; 80AB0F2C native64/C60 13. Bool message 8009E1A4/8009F790/8009F7CC/800A0110, 8007F950/8007DDE8/800B553C/80080040 not exact. 800C1674 native124/C112 22; 80062F50 native92/C112 17. 80894250 native/C76 five; 80882738 native/C64 six; 809D7454 native/C88 four; 809D5C7C native/C92 three; 80A3CCB4 native/C84 eight; 809E7BF0 native/C80 four. Title 800C8D98 native/C112 best2 frame words; fish selection 8092E564 native/C124 best5; 809DBDA0 native/C132 three instruction schedules; 80A78698 native152/C144 24. Revisit only on fresh evidence; no stack padding or compiler changes.


## Dec 29 17:15 UTC — camera, NPC, effect and furniture renderer trials

- Visual constructor 80A2C8D4 native/C104 best two stack-offset words; fishing bobber 80A65F4C native/C120 best four; Taisou 809E3B30 native/C136 best four scheduling words; NPC animation bank acquisition 80974610/80996B54 native172/C168 best16 (signed return and common exit). Preserve fallbacks. Player bee spawn 808CA724/808D9144 native/C116 six stack differences; 80A8632C native/C144 seven; field draw 80934E5C native/C128 nine; 809259E0 native124/C120 26; pad 800D6B34 native/C88 14.
- Camera 8005FE9C native/C104 best7; 8006100C native144/C136 29; 80062388 native/C136 best9; 800630D8 native/C108 best3; 800643D4 native/C112 best6; 80063CA0 native/C112 best2 frame words even after GC declaration order. Event mEv_2nd_init native/C116 five; postal 800B6C14 native/C116 14, mPO_business_proc native/C92 eight. No unused padding or artificial scheduling devices.
- 32 native furniture renderer bodies (532 bytes each; 31 identical instruction shapes and one texture offset variant). Tested 80A3F1BC/80A4345C/80A40BBC with ordinary C and actual GC keyframe locals; native/C532 best22 instruction differences, other drafts 42–52. The existing previously matched named siblings contain unexplained unused padding and empty if; do not replicate these. Preserve all 32 fallbacks until a genuine clean native implementation is found. Native similarity is research, not 17,024 bytes of progress.
- Seasonal burial representative research reconfirmed two discrepancies, no fresh corroborated C solution; do not retry prior return variants.

## Dec 29 17:45 UTC — player, terrain and map candidates

- Air tool transitions 808CABA8/808CB17C/808D1FF8/808DCA08 native/C272 best16 (stack and FP order); seasonal hole draw 80910660/80905250/808EF300/808FA260 native228/C220 52. Four short mPlib priority callbacks native96/C100 best8, talk native272/C276 39, wade native200/C204 31. Three conventional boolean forms not exact; do not repeat without new evidence.
- Camera 800631EC native/C160 best2 frame words, 8006339C native/C204 best16 local copies, 800626E4 native124/C116 29. Dialogue 800A0DF4 native/C472 41; mushroom 800A456C native/C168 best2 stack offsets, 800A4DC8 native/C172 7, 800A4FD0 native220/C376 37. Map 8088E230 native512/C524 128; field 80087380 native/C160 14. Home 80094744 deferred pending save layout. No artificially added stack locals; retain fallbacks. Two native camera terrain probes 800615D4/800617F8 verified exact.

## Dec 29 18:45 UTC — UI, travel and player candidates

- Player 808C78D4 native236/C232 23 differences; 808C6AE4 native260/C248 48, 808D9DF8 native264/C260 24; 808C6014 native/C240 seven instruction schedules, 808C532C native/C236 23. Travel 80096330 native/C136 eight frame/parameter words; 800B0E48 native/C160 14. Halloween 809A536C native/C132 ten; Tukimi 809E0704 native/C284 best8, remaining register/stack order.
- Fish resource 80A5B0DC native/C128 seven; UI 80896898 native160/C152 21, 808820F4 native164/C180 14. Police box 80A07C2C native/C180 sixteen, 80A07CE0 native/C220 two frame words; no artificial local padding. Save slot names 809BF070/809BF12C native/C188 21; four Majin location bodies 809B3770/809B43E8/809B5388/809B602C native276/C280 56, player state 800B5E30/800B5EA4 native116/C120 27. Revisit on fresh context.

## Dec 29 19:15 UTC — direct research during Codex allowance reset

- Travel 80095844 native120/C116 best26, 80096228 native/C128 best25; wash-car 800B55D0 native80/C76 14, 800B5620 native88/C84 15 (genuine wash state and animation fields identified, branch form differs). Wallet total 800CD59C native/C152 best6 in direct GameCube loop form, branch-delay schedule; no table or checksum alterations. Tag 8086F9D8 native/C88 best12 (always stores the native edge difference), 8086FB9C native/C72 best3; 8008C764 native/C52 nine, address 8088B7C0 native/C68 eight.
- Calendar 8007DACC native/C84 13, 8007DD84 native100/C108 23, 8007DF04 native148/C136 32; warning draw 808971D8 native/C96 nine. Train 800C942C native128/C124 11, 800C94AC native92/C88 21; confirmed native train day and timer offsets, but reverted the speculative header change with all rejected trials. Three event getters and one valid gyroid dispatch reset exact.

## Dec 29 19:45 UTC — seasonal, shop and fish action research

- Seasonal coin draw 8090E3E8 native580/C572 128 differences; equivalent upstream loop found, but native color interpolation, graphics pointer and register allocation not yet exact. Shop greeting 809CBDF4 native596/C592 best59; native HRA path, house bits, statue count and foreground actor ID identified, no speculative layout retained. Do not expand either replicated family until a representative genuinely matches.
- Snowball label 808BB4D0/808BB520 native80/C72 seven, NPC talk animation 809747BC/80996D00 native200/C196 27 differences; partial type edits restored. Fish near 80932B1C native/C332 best9 (initial pointer/type table scheduling), 80A9A0E0 native/C352 best22; native fossil touch distance 25 or 15 confirmed. Fish position 80931934 and 80A990BC not staged because native returns a partially initialized position (Y unused by relevant upstream callers but not safe to guess). Eight other fish steering, wait, swim and escape variants matched exactly using existing actor and controller views.

## Dec 29 20:15 UTC — fish action refinement

- River near 80932B1C native/C332 remains nine initial load-scheduling differences with genuine actor alias; fossil 80A9A0E0 native/C352 best22. Retain fallbacks rather than forcing source scheduling. Four touch/comeback bodies now independently matched and removed from the candidate queue; native bobber position and scale types confirmed.

## Dec 29 20:45 UTC — four seasonal foreground-item families

- Representative shine scan 80913404 (496 bytes) reached nine differing float-register allocation instructions with genuine block coordinate locals and exact stack/loop structure; retain native fallback, revisit only with new source evidence. Clip shadow 8090D65C (484 bytes) best 53 differences, native segment setup/vertex count/color scheduling; remaining single BT shadow 80911AE4 not staged pending BSS ownership and caller type proof. The four each sapling settling, fly-entry, draw-item and common draw siblings all match genuine C (16 total, 6,848 bytes). No artificial stack padding, header size changes, or unverified body retained.

## Dec 29 21:15 UTC — player setup and direct actor families

- Corrected Codex bare-address filter eliminated repeated blocked seasonal/shop candidates before compiling. Player walk 808C14B0 native/C296 best27 differences, furniture requests 808C62F8 native148/C140 16 and 808C6554 native164/C156 17, hold 808C4DB4 native/C152 best10 copy/load scheduling, scoop setup 808D0258 native168/C164 34, scoop lean 808D2FBC native192/C196 43; common scoop lean 808D07F4 untried because native return convention remains unclear, not safe to guess. Shock 808DB89C native/C208 29, item transition 808B91CC native/C124 23. Twelve other player bodies independently verified exact (including talk setup).
- Native furniture texture/palette family 80A7D598 and nine siblings (808 bytes each) first genuine macro reconstruction 804 bytes and 179 differences; no padded/hacky C retained. Police camera cull 809671D8 native/C84 best10, NPC greeting 80981270/809A1020 native508/C520 127. Native nearest-NPC searches and police/posthouse light setup both matched. Field neighbor search 8008B3E8/8008B4C0 intentionally withheld due partially initialized position returned by native; do not guess Y. All unverified edits restored.

## Dec 29 21:45 UTC — player timer, NPC, menu and handbill candidates

- Player shrine setup 808D8408/808D87DC native/C260/280, four stack-frame words only, no artificial padding. Native item timer 808D5170 native260/C264 best55 (native animation speed 9.0), 808D565C native160/C156 best27, request priority 808B3648 native160/C156 20, scoop exchange 808D2A58 native124/C132 31, reset 808B87FC native120/C116 14, menu checks 808BBF38 native/C104 12 and 808BC308 native/C80 14, net timer 808B5DA4 native64/C64 best9, animation check 808B9568 native/C44 best6.
- Library callbacks 800B3330 native/C124 best6, mPlib_able_submenu_type1 800B3408 native176/C180 20. NPC 8097CD50 native/C152 best8 stack words (array length evidence needed), 8097D048 native/C200 best3 initial schedule, 8097EA90 native/C100 best7. UI 8088AE48 native112/C108 27, 80882984 native200/C208 45, 808A30D0 native148/C144 26, 808A4780 native/C192 17. Handbill 80093478 native/C168 best5 (loop length and cursor confirmed, scheduling differs). All rejected edits restored. Five accepted bodies exact.

## Dec 29 22:15 UTC — seasonal, event, collision, NPC, travel and camera

- Hole effect 809100B4 native/C644 best43 differences (target local stack and register, switch/branch ordering). Siblings 80904CA4/808EED54/808F9CB4 withheld rather than duplicate unverified representative. Event status 8007FD40, 8007FE0C native104/C100 or104 best16; do not form out-of-bounds pointer for FF sentinel. Event save/common reservation/lookup/clear and place family 80080200/8008033C/800804AC/800807E0/800808E0/80080A50/80080C68/80080D68/80080F0C/8008114C/80081360: native slots and masks confirmed but direct/nested struct codegen, unrolling and register order differ; all header trials restored. Last erase best9.
- Scope X/Z 800DCFA8/800DD664 matched all object instruction words after relocation normalization with honest static vectors (392+396 bytes). Full stock ROM gate FAILED: static BSS placed at 80146090/A0 instead of native 80146110/20, shifting remaining original symbols. Reverted; no credit. Recover native BSS ownership before revisiting, never force linker or alter verifier. Projection 800DDCAC native328/C312 best68. NPC face ctrl 809757D0 native/C388 best16, actor and saved seq registers swapped; sibling 80997CF4 withheld.
- Travel transfer callbacks 800958BC/80095AD4/800962A8/800963B8/80096524 best12 differences, native six-arg departure signature and result spill confirmed. Event aerobics init 8007F8DC native/C116 best5; shop lineup 800C1428 native112/C104 best8. Camera border 8005FB18 native128/C56 (optimizer merges identical cases); center interpolation 8005FDA0 native/C252 two stack words, no padding; custom talk 80063EF0 native/C172 best20, 80063F9C native140/C136 best29. Two other camera routines 8005FF3C/80060154 independently ROM-verified exact. All unverified edits restored.


## Dec 29 22:45 UTC — random field, collision, controller and structure actors

- Random field 80922A08 native492/C480 111 differences; 80922BF4 native/C352 85; cliff/river validators 80922D54/80923590 native/C244 best12 (native frame0x68; C0x58/0x60, base/index operand order and repeat-call argument scheduling); 809233A0 native/C420 23; 80923A14 native432/C428 45, 80923BC4 native444/C440 47; pool placement 80924B98 native/C260 13. Preserve native bounds, trace retries and endpoint predicates distinct from GC. Collision 80067F50 native/C188 36, 80070AE4 native/C388 26, 80070C68 native/C192 14, mCoBG_CheckBallRollingArea native/C480 58. Controller request native/C388 28, main native332/C336 72.
- Building animations 80A03E08 native/C220 best15, 80A0890C native/C200 best10, 80A061BC native/C200 22. Reusing request index reproduced switch but frame/animation load scheduling remains; no artificial locals. Mailbox constructor 8096C7E0 native/C240 24; segment rebind 8096CCD4 native/C276 43. Two windmill functions independently matched and accepted, all other drafts restored.
- Separate BSS evidence: native math3d region 80146090–801462B0 is 0x220, including seven collision vectors at 90–F0, plane cross product at 100, scoped X/Z at 110/120, existing vector-product temporaries at 278/288 and late collision dependency at 298. Original ownership must be established before accepting scoped candidates; no linker workaround.


## Dec 29 23:15 UTC — effects, player tools, item handover, collision and menus

- Effect coordinate 80A177C8 native164/C156 best14, original preserves Y and computes X/Z offset in same block; 80A18344 native332/C324 58, 80A18490 native260/C256 40, 80A186AC native232/C228 55, eEC_actor_draw 320 best28, 80A18D50 native280/C284 45, texture load 80A19ADC native/C176 best6 (real output locals and argument order; no padding).
- Player 808B8C5C native/C152 7 frame words, 808B8DB8 native240/C236 31, 808B8EA8 native140/C108 25, 808B9028 native/C160 six float-register allocation words, paired 808BA94C/808BAA18 native/C204 seven frame words, 808BDF6C native/C148 10. Net restore 808CCEC8 native/C108 best2 branch targets; corrected draft always calls matrix update (original research mistakenly returned early). Net swing 808CCA80 and scoop lean 808D106C matched exactly and accepted.
- Handover 80963E50 native/C176 30, 809641DC native/C300 best22 after correcting local order, 80964308 native/C176 26, 809643B8 native236/C256 58. Collision 8006806C native176/C172 31, 8006D3B0 native/C200 best9 (saved argument register ordering), 8006DFE4 native/C200 25, 800738A4 native204/C196 45. Address book 8088C24C native248/C260 59; item name mIN_copy_name_str native284/C276 63; message give check 8009DBE0 native36/C40 best5. Logo reset 80A9FF60 native152/C156 best7, finish 80AA0320 native/C64 two stack words, aAL_actor_draw native68/C64 10. All failed source changes restored; no artificial stack padding, no verification exceptions.


## Dec 29 23:45 UTC — high-yield shared blocker research

- Native sibling survey found no unblocked strict relocation-only equivalents among 1,565 assembly-backed functions, but accepted both close analogues: visitor-shop 809FF3EC (328) and river-fish escape 8093246C (352).
- Shared 32 furniture renderer family (17,024 bytes) has correct gSPMatrix / gDPLoadTextureBlockS / gDPLoadTLUT_pal16 / cKF_Si3_draw_R_SV semantics. Representative 80A3F1BC genuine keyframe local yields exact 0x38 frame/spill offsets, 42 differences (33 from v1/a1 register exchange, three load-sync register differences, six final argument scheduling). No proof for padding/empty conditional; retain fallbacks.
- Separate ten 808-byte renderers: genuine symbol-based D_6000040 texture and D_6000000 palette now reproduce address construction, but representative 80A7D598 native/C808 still 196 differing words due to 0x28 vs native 0x20 frame, frame-index spill and graphics packet scheduling. Direct graphics-context variant 804 bytes, 192 differences; legitimate register/unsigned frame, aliases and scope did not resolve. Restored original. Seek actual shared native graphics macro/lifetime evidence rather than repeated blind source variants.


## Dec 30 00:45 UTC — native fish families and follow-up evidence

- River-fish splash 80931A04: GC switch emitted jump table (372 vs 388); native explicit comparisons 4 through 8 produce 388 with ten scheduling differences. Real linked-actor pointer introduced frame 0x58 vs 0x50, 17 differences; restored original. Fossil splash 80A9918C and river initialization 809317D0 accepted after exact checks.
- Catalog paper 808A6730: real segmentOffset field rather than duplicate table dereference reduces to native/C292, 18 differences; frame 0x38 vs 0x28, segment symbol lifetime. Broker 809D8958: newly noticed exact atans_table prototype removes unintended double conversion, but native196/C192 and remaining register/argument schedule differences. Both retained as original assembly, no credit. Prior shrine constructor debt unchanged, no retry.


## Dec 30 01:15 UTC — native handbill, mailbox and snowball

- Snowball scoop search 800B3DD0: GameCube mPlib_Search_exist_snowball_forScoop confirms radius clamp and original snowball normalizedScale at 0x1D0. Native 352 / C344, 57 differing words; frame 0x70 vs 0x60, compiler reuses radius constant in a different register and delay slot. No artificial frame padding; restored original. Native handbill footer and two mailbox routines independently passed all gates.


## Dec 30 01:45 UTC — native quest and mailbox follow-up

- Handbill header 80093B28: native 368/C360, first draft 53 differences; real declaration order recovers header/back offsets 0x3C/0x38 (native DMA buffer 29, header buffer 23), but C356, 52 differences in copy and tail scheduling. Mailbox item renderer 80882398 native548/C532, 118 differences, native original single-selection and scaling logic mapped, correct 0xB8 frame, differing register allocation and pointer lifetimes. Secret letter 8091E960 native156/C160, best14 differences; actual static GC signature and native split data symbols confirmed, real return local restores exact frame and header position but global-store scheduling remains. All three retained original assembly. Three other quest routines matched and verified.


## Dec 30 02:15 UTC — quest payment and letter viewer

- Letter message selection 8091F994: typed shared memory/mail fields confirmed by exact viewer 80921618; GC declaration order recovers initial native stack/register allocation, best native252/C248, 16 differences remaining in final BSS/load/store and branch-likely scheduling. Reward handoff 80919F04 native296/C292, best34 differences; original target/pocket/wallet fields mapped, but target parameter spills and branch scheduling differ. Both restored; six other functions passed the exact gates.


## Dec 30 03:15 UTC — native dual-pipeline clock renderers

- 80A9D548 native/C860, 207 instruction differences, original 0x28 frame vs C0x20. 80A48D28 and 80A42DE8 native/C820, 198 differences, native 0x20 vs C0x28 or 0x30 with real keyframe/matrix locals. Both opaque and translucent texture/palette macro sequences mapped, but frame-index lifetime and register scheduling differ. Restored all three. Eight other clock draw routines and 30 other clock controls/lifecycle functions independently exact. One standard OPEN_DISPS scope with play->state.gfxCtx directly was crucial to matching six 492/512-byte variants; real pointer locals recovered animated segment 80AA7AF8. This is new evidence for older blocked furniture rendering families, but no automatic credit.

- 2026-12-30 04:15 UTC: 808BDAE4/808BDBF4 fishing hand transforms (native length 272 each, best 14 mismatching words; if/OR branch matches but genuine local layout differs), 808BE014/808BF374 tool display routines (156 each, 18 differing words in normal opaque macro; direct OPEN_DISPS 140 bytes), 80975FB8/80998474 NPC head tracking (416 each, 10 differing words, branch scheduling/clamp; no semantic change assumed). All restored to ASM; no progress credit. Revisit when surrounding shared views clarify local lifetimes.

- 2026-12-30 04:45 UTC: 80918EF4 quest decision (17 differences after correcting animal pointer; stack frame 0x48 vs 0x50); 80976284/80998740 NPC animation selection (17 words differ with equivalent 344-byte C; native special-code indexing requires producer evidence), 80A1DC64/80A1DE88 winter tree display callbacks (native 548/1052, C 560/1052, differing register lifetimes and rotations). Restored all; no matching credit.

- 2026-12-30 05:15 UTC: 809CBAD4 shop message controller (native 800 bytes, candidate 812, stack and register scheduling); sibling 809A7028/809AB948/809D0A04 deferred until representative exact and callback prototype debt resolved. Direct none_proc1 cast would introduce a function-type warning; no casts or unmatched source landed.

- 2026-12-30 05:45 UTC: quest occurrence 80918C20 (native/C724, best 33 differences, local spill and branch scheduling); reward helper 8091A02C (180/172 bytes), reward dispatch 8091A0E0 (408/408, 58 differences), proposed header fields restored with unsuccessful bodies. Snowman ground normals 8096EA18 (796/776) and earlier hole offset 8096E8DC (316/316 best18 differing floating scheduling words). New hole-offset evidence: native uses inherited reversed nested MIN/MAX clamp, not corrected clamp; retain original until exact. Read-only clock comparison found 532-byte 80A4D31C/80A3F1BC still blocked on genuine context spill, and new broad report duplicated already-attempted 808-byte furniture family. No blind retry, no match credit.

- Dec 30 07:15 UTC room scoring: 80926FA0 base completion 716/716 best 13 register differences (direct type field + merged complementary bit tests); 80926B34 theme completion native 1132/C1136 best 36 differences (early initialized mask + direct type + merged bit tests, stack frame 0x60 vs 0x58); 809274F8 base points native768/C764, frame 0xE8 vs 0xE0 and different grid induction; 80925A5C remaining-furniture helper native348/C332 best82, native conditional argument homes absent. All original ASM retained; avoid repeating identical trials absent new evidence.

- Dec 30 07:45 UTC: NPC selection/restart constructors aNPS_actor_ct (384 vs368), aNRST_actor_ct (376 vs368), aNPS2_actor_ct (420 vs412) retain fallback; scoped camera locals reproduced store order but config addressing and stack/register allocation still differ. Pipe collision Math3D_pipeVsPipe_cl_cc 464 vs460 using individual scratch symbols (77 normalized differences), typed struct view 400; edge outcodes 800DB1B8 432 vs436 (89); monthly terrain loader 80086BD0 212 vs208 (51); speed timing snapshot 800D93F4 244 vs256 (50). All trial source/header edits restored. Revisit after new native common-data layout, math scratch or timing-lifetime evidence. Clothing constructor 80A31C44 previously deferred now verified using the established GameCube expression/order, plus matching move; see latest provenance.

- Dec 30 08:15 UTC: mochi steam move 80A29670 native/C316, best three stack-slot differences (timer home 0x28 vs 0x2C). Happiness child ctor 80A2EBF0 native324/C320, best31 differing words around preelapsed loop; move 80A2ED34 native/C248, six differing stack slot and pointer-lifetime words. Original fallbacks retained and unused clip declaration restored; no matching credit. Revisit with new local-lifetime evidence. Twelve other native visual-effect callbacks passed exact gates.

- Dec 30 08:45 UTC: seasonal representative collision offset 80912D40 native460/C476 with safe initialized Y, 111 differing words; native and GC omit Y initialization, do not deliberately introduce uninitialized stack dependence to match. Draw classification 80913010 native820/C824 (140 differences, frame 0xE8 vs 0xF0). Fruit placement 8090F630 native1372/C1364 (161 differences, frame 0x158 vs 0x150); native +0x86 halfword evidence noted, trial layout and all C candidates restored. Revisit when surrounding structures/locals are better evidenced; do not repeat all seasons until representative passes. Nineteen other effect lifecycle routines verified.

- Dec 30 09:15 UTC: 008FC7E0 (sweat constructor 80A34DE4) split withheld due to native 4-word late-rodata / 10-instruction ratio exceeding existing asm-processor constraint; restored whole-overlay ASM, no tooling modification. NPC item-receipt step selection 8097B4AC / 8099B85C native/C276, best four differing words (step-store and master-test delay-slot scheduling), alternate switch stores increased to288; Hanabi NPC0 reaction 809DD258 native332/C324 (68 differences), NPC1 alternate reaction 809DDCF4 native152/C156 (22 differences). Restored all trial sources; positional 809DDDEC deferred for split data-table boundary evidence. Other 18 reaction/particle functions exact.

- Dec 30 09:45 UTC: native shop sales 800C1498 (272/C264, 60 differing words, common-data absolute addressing and widened sum), plant stock 800C0AAC (244/C240 best23; pointer loop C244 best39; index reuse and clear order), shop save initialization 800C1D5C (348/C344 best57, native global layout addressing). Water flow 80076290 C200 / native200, external constant best12 scheduling differences; local static const gave normalized 0 differences but emitted duplicate sea-flow constant at incorrect rodata position, so not credited. Restored all four candidates and header, leave unchanged until new data-layout evidence. Six separate visual-effect bodies verified.

- Dec 30 10:15 UTC: field block data 80085B40 native384/C392 best79 differing words (frame, max in fp vs stack and loop), set block info 8008609C native576/C576 best46 after per-branch division (local frame 0x68 vs 0x70 and resource setup order), move actor 80085D94 native604/C564 first119 (convergent bounds checks and native layout still need evidence), seasonal foreground palette 800862DC native/C304 best9 (three stack homes and last DMA argument scheduling). All rejected trials restored. Secondary NPC room FG and deposit pointers verified 732 bytes; use fresh field layout evidence before retrying.

- Dec 30 10:45 UTC: shop category list search 800C0490 native/C336, best four words differ solely in descriptor spill 0x2C vs 0x30; upgrade notice 800C1230 native/C504 best19, frame 0x118 vs 0x120, leaflet and header-back-start placement; rare furniture notice 800C1070 native448/C444 best95, frame and preserved-register allocation; debug sales display 800C17F8 native1016/C1008 first230 variadic scheduling/branch register allocation. All shop trials restored. Revisit with new native local/type evidence, not fake stack padding. Five visual-only routines passed exact gates.

- Dec 30 11:15 UTC: NPC playback 80974FD8 / 809974FC native264, best C264 two spill words (frame-control pointer 0x48 vs native 0x4C); separate segment locals and nonzero byte test fixed all other words. NPC bank loader 809744E0 / 80996A24 native304 / best C296 (34 differing words after range arithmetic, pointer/stack and filename ownership still unverified); initialization 809749D0 / 80996F14 native812/C812 best26, first 169 instructions normalize exactly, native mouth-speed tail and state write scheduling still unresolved. Sibling trials deferred until representative exact. Talk-area 80981838 native/C260 best6 post-call reload/scheduling. Player request predicates 800B2EBC, 800B2F1C, 800B2F7C, 800B30A4 native96/C100 best8; event status 8007FDA8 native100/C112 best22, signature header reverted; player item skeleton 808BD81C native/C100 best13 frame and bank load scheduling. All rejected trials restored; no fake stacking. Two unrelated native gameplay callbacks matched.

- Dec 30 11:45 UTC: **Resolved** previous NPC playback and initialization blockers (80974FD8/809974FC, 809749D0/80996F14). Typed actor parameter removes redundant alias and restores native spill; nested speed declaration and original state assignment order resolve the tail. All four bodies compiled and passed both ROMs and independent delta. NPC bank loader remains blocked; new animation layout evidence may assist.

- Dec 30 12:15 UTC: column ground intersection 8006DE00 native320/C324 best49 words after early counter increment (operand and vector stack/scheduling); actor ground/water adjustment 80069354 native392/C392 best72 (frame 0x18 vs 0x28; actor Y reuse and speed pointer improve but not exact); fresh NPC bank-loader 809744E0 native304/C296, 54 words, frame 0x48 vs 0x50, still unresolved destination/bank lifetime. All three restored; no matching credit. Two other collision helpers passed exact gates.

- Dec 30 12:45 UTC: scope wall 800743EC native/C604 best35 words, frame 0x58 vs 0x50; GC unused rev_type alone is insufficient evidence to add padding. Line wall 80074D88 native/C356 best25 words, frame 0x88 vs 0x80 and three local stack offsets. Ground intersection 800753B8 native1172/C1168 best239 words after flat-ground compare, shared zero/loop scheduling. Virtual actor check 80076A04 native304/C308 best31 words, BSS global bitfield and hi/lo scheduling; direct global variants worse. All withheld, original fallbacks intact. Three other collision routines exact, corrected native halfword ABI verified across complete dependency rebuild.

- Dec 30 13:15 UTC geometry: 800DA540 native/C480 best7 instruction differences (normal vectors at exact 0x60/0x54, signed X spill 0x48 instead of 0x44 and reverse second-normal FPR assignment). 800DF5C4 native/C368 best70 after signed radii and bottom computation, native scratch addressing differs; pipeVsPipe native464/C400 first84; sphere segment native520/C524 first80; triangle contact native320/C312 first70; sphere triangle native1056/C1000 first237; plane/closest caller native288/C256 first60; closest-lines native684/C664 first166. Static scratch ownership needs genuine evidence; no speculative BSS allocation. Visual spawn 80A2C8D4 native/C104 best2 angle spill 0x22 vs 0x1E; visual scale 80A26178 native164/C168 best33, pulse 80A30CF0 native/C196 best14 native word timer spill and common-data addressing. All rejected source restored, no credit. One separate visual-selection routine passed all exact gates.

- Dec 30 13:45 UTC: police 809C23E4 native/C280 best40 words after coordinate expression refinement; player forced position 808B606C native/C192 best7 (all are frame 0x20 vs 0x28 plus argument homes); quest pocket lookup 800BACEC native/C208 best16 (global pointer load, register allocation, branch scheduling); NPC placement walk lookup 80A22ED0 native148/C156 best31 (24-byte stride and register induction), adjacent block setup 80A23488 native228/C224 first33. Room shape center 8093C430 native/C144 first28; ellipse 80944358 native/C164 best22 after explicit float abs and actual intrinsic declarations; rotation 809443FC native236/C232 best45. Texture load queue 80A19254 native/C176 best5 (size local and argument scheduling), field load 80088E74 native/C160 best10 (slot/field pointer ordering and destination home). Restored all rejected bodies and declarations; only two NPC functions accepted. Do not repeat without fresh evidence.

- Dec 30 14:15 UTC: tag mail table 80874EA4 native/C568 best27 words (native submenu preserved in a3 and hand spill 0x1C vs C 0x18); catalog cursor 80874444 native572/C584 first121 (frame 0x38 vs 0x40); item take 80873510 native388/C388 best43, alternate C392 best36 action-store branches; held item drop 80876004 native512/C508 first113 sparse switch order; quest handover 8091BBBC native/C248 best30 argument and friendship branch scheduling. Calendar 8091FEC8 native/C408 matches all except two move-versus-andi instructions after 8007DF04 weekday helper returns; original helper returns a byte-range value and mQst_SetDayFreeString currently takes lbRTC_day_t. Need established native ABI, not prototype tricks. All six rejected bodies restored. Four separate tag/quest functions passed both original ROMs and delta verification.

- Dec 30 14:45 UTC: inventory hand position 8086F35C native/C240 best3 words (load order and float add operands), tag return 8086F4AC native/C408 best2 (pointer register a1 vs v0), tag initialization 8087080C native/C360 first30, inventory action 80871F74 native/C264 first31, tag draw 80878648 native344/C340 first64, selection window 8087047C native/C688 first19. Quest random amount 8091EC58 native/C268 best1 (final addition operand order; return declaration restored), weekday 8007DF04 native/C148 best2 (temporary a1 vs a0). All eight rejected drafts restored. GC/e+ u32 quest day setter is useful additional evidence, but native ABI and existing callers still require verification. No changes to current day setter or original verification.

- Dec 30 15:15 UTC: camera direction 8005F3DC native/C264 best10 (frame and vector local offsets); demo interpolation 8006295C native456/C440 first104; lock center 80063018 native/C192 best4 (saved vector at 0x28 vs native 0x24); door 80063468 native292/C300 first60; interpolation setup 800642D8 native/C252 best16; culling 80060A6C native172/C192 first40; conversation request 80061280 native236/C220 first49; conversation center 800613DC native268/C272 first63; angle 80061B04 native/C296 best15; goal 80061C2C native388/C364 first67; normal angular approach 8006244C native/C196 best2 (X saved halfword 0x2A instead of 0x24, native duplicate Z store retained); normal position 80062510 native/C308 best10; item camera 80062CD8 native256/C264 first52. Handbill resize 80092E80 native324/C328 first68; token expansion 80092FC4 native/C236 best6 stack slots; header token 80093520 native/C216 best8; separator 800939B8 native/C368 best3 (unrolled cursor increment schedule); message region 80093F94 native276/C268 first54; DMA 800940A8 native/C264 best8; postscript 80094400 native/C184 best14; player paired initializers 808B4924 native288/C276 best53, 808B4A44 native296/C284 best57, 808B4B6C native284/C272 best54 (segment table load ownership and frame). Two previously blocked candidates re-examined with Codex evidence: 8086F35C still3, 8091EC58 still1 best from previous pass. All rejected bodies restored. No speculative staff data or normal angle-table ownership changes.

- Dec 30 15:45 UTC: representative seasonal single-item shadow 80911AE4 native500/C492 then C504/508; body 809120C8 native740/C732 then C744. BSS field ownership established independently; graphics display-list advance schedules, segment arithmetic and frame 0x38/0xA0 still differ substantially. Do not propagate nonmatching bodies to seasonal siblings. Restored shared header and all four seasonal files. Other fresh attempts: Uki reel transition 80A66714 native/C132 best4 (timer narrowing/branch), pumpkin dialogue action 809E6B54 native/C140 best7 (frame 0x20 vs0x28), logo table copy 80AA0234 native/C48 best7 (end-pointer relocation and loop register), fish segmented pointer 80A5B15C native36/C32 best7. Restored all four. NPC graphics and guide movement research drafts not compiled this pass; guide has potential uninitialized terrain vector issue, keep safe initialization.

- Dec 30 16:15 UTC: floating heart movement 80A32564 native/C156 best2 (position destination register move vs velocity pointer load scheduling); explicit pointers increased frame 0x30 to 0x38. Bush snow constructor 80A519F4 native/C292 best24 (random arithmetic FPR allocation and constant loads). Both restored; 23 separate native effect functions verified independently. Eight overlay splits checked with zero credit before matching.

- Dec 30 16:45 UTC: camera-relative laugh effect constructor 80A2A614 native184/C188 first39 (camera call and unsigned angle scheduling); tape rotation constructor 80A30734 native/C232 best3 words (horizontal magnitude local at 0x24 versus native 0x20; vector correct). Both restored. Fishing splash overlays 00928230 and 00928530 not attempted due late-rodata ownership/alignment risks; remain research candidates, not failed bodies. 32 separate native functions passed all integrity checks.

- Dec 30 17:15 UTC: effect rotation 80A36628 native124/C120 best24 instruction differences (signed timer narrowing and scheduling across rotation store, clip call and constant load). Restored original assembly; 29 independent candidates passed. Previously risky sweat/fishing overlays 008FC7E0, 00928230 and 00928530 and three drawing callbacks not attempted; revisit only with new evidence.

- Dec 30 17:45 UTC: rotated effect position 80A34F80 native/C160 best8 (vector copy register order), translucent scale/model 80A2D680 native/C168 best4 (frame 0x28 vs C0x20), translucent segment/model 80A2FBC0 native/C168 best12 (frame 0x30 vs C0x28 and graphics-context home). All restored rather than inserting padding or opaque matching hacks. 17 separate routines verified; matrix clip +0x18/+0x1C types now supported by native registration and callers.

- 2026-12-30 19:15 UTC: 80A71D34 (136/136 bytes, best six differences: native 0x30 frame vs 0x38, velocity home and second-call scheduling); 80A53898 (184/176, best 23 differences: vector home, float constant load/pooling and scheduling); 80A2E750 (192/192, eight differences: native 0x30 frame vs 0x20, alpha/gfx homes otherwise match). All retained original assembly. Revisit with new compiler-local or graphics evidence, not forced stack padding.

- Dec 30 20:15 UTC: calendar 8007DBB0 native468/C440 (month induction, signed remainder and register lifetimes); house letter 8009CC94 native/C276 best9 (stack ordering 0xD8 vs0xD0); house evaluation overlay loader 8009CDA8 native520/C516 best60 after native flag representation; interpolation 80082FA0 native/C152 best2 (float spill sp+4 vs sp+0); 80083038 native416/C412 best50 after correct pointer-plus-index loop; room score letter 80925E48 native/C604 best32 (local frame/letter offsets 0x110 vs0x108), score entry 809281B8 native504/C508 first102 (register scheduling/field layout). Restored all seven native bodies. Eight independently matching event/house routines passed both stock ROM checks.

- Dec 30 20:45 UTC: 80A48498 native/C676 best2 (graphics packet spill sp+0x5C versus +0x58); 80AA9708 and 80AA9C58 native/C544 best4 each (frame/context homes +0x30/+0x28 versus +0x34/+0x2C or two scheduling differences). Restored all three. Eleven substantive renderer candidates independently passed both stock ROMs. No changes to paired non-rendering callbacks.

- Dec 30 21:15 UTC: storage renderer representative 80A3F1BC (532/532, 42 differences) still exchanges graphics context and packet registers even with the newly proven skeleton locals; do not propagate to the 32-function group. Statue joint callback 80AA68D0 (448/452, best 67 differences) preserves broad joint logic but cannot yet reproduce index/context allocation and branch scheduling; restored header/source. Native caller confirms two word fields at +0x2B8/+0x2BC, retain as research evidence. House-clock 80A9106C matched independently after resolving three context spill differences.

- Dec 30 21:45 UTC: 80A548A0 (224/228, best 40 word differences; timer snapshot spill and interpolation scheduling) and 80A33298 (292/292 best 11; frame 0x30 or 0x38 vs native 0x40 and byte-alpha home). GC counterparts eAmi_Mizu_mv/ePunRed_dw corroborate broad logic but not native lifetime/stack allocation. Restored both original fallbacks. Seven separate visual effects matched, including two renderers using explicit native vector pointers.

- Dec 30 22:15 UTC: beach shell placement 8008DF04 (340/344, best61; base reset/register allocation and loop scheduling), post-office receipt 800B690C (304/300, best43; corrected result/house local order, shared return branch still differs), movement 80A3208C (212/216, best45; timer snapshot), velocity/interpolation 80A2881C (240/240, best6 after explicit signed timer; frame/spill and final argument scheduling). Restored all four. Eight separate native effect routines verified.

- Dec 30 22:45 UTC: 80A3B388 (236/236) and 80A51534 (260/260) best two differences each, shared final vector-call argument scheduling; 80A315D8 (216/216 best6, camera-angle immediate/branch schedule); 80A2F1E0 (292/292 best4, angle spill +0x26 vs native +0x22); 80A2CAE4 (284/284 best17, frame 0x38 vs0x40 and local homes); 80A3724C (296/296 best13, frame/alpha home). Restored all six fallbacks. Five source reconstructions independently verified.

- Dec 30 23:15 UTC: equipped-item dispatch 808BD3F8 (396/396 best88; shared branch subtract/register and return path), room state selector 80945330 (448/448 best61; frame/entry lookup), occupancy 80946160 (428/452 best104; argument/remainder/entry layout), pull state 80941C08 (448/444 best84; branch topology). Original source/header restored for all four. Native halfword reads/stores at room+0x402/+0x408 documented as evidence, not committed as a broad header change. Four core gameplay routines matched.

- Dec 30 23:45 UTC: NPC pitfall detection 8097CC5C (244/244 best2, local world-position pointer +0x28 vs native +0x2C or result +0x34 vs +0x30; GameCube counterpart aNPC_chk_pitfall confirms villager branch; native non-villager clears pitfall field), room furniture lookup 80945ED8 (324/308 best76, frame and argument homes), postman spawning 800B7350 (280/272 best31, native block pointer and result locals). All drafts restored. Native collision reverse/water contact separately matched.

- Dec 31 00:15 UTC: fishing splash size variant 80A68018 (136/128 best12; switch default layout and separate late-rodata ordering), scale/fade draw 80A2DDC0 (360/356 best69; pointer/frame and branch scheduling), highlight draw 80A345A4 (364/364 best6; actual GameCube pointer and chained vector assignment pattern narrows differences to timer, opacity and graphics-context stack slots). Original fallbacks retained; ten other visual-effect functions independently verified.

- Dec 31 00:45 UTC: catalog wallpaper 808A7C4C (268/268, best12) and carpet 808A7D58 (340/340, best10) compare with native packet scratch homes uniformly shifted by four bytes; explicit packet locals and scope variants did not solve them. Field periodic update 8008E514 (224/228, best48; repeated global-address register and branch scheduling). Train demo initializer 800C9580 (180/180 best20; RTC/constant scheduling), normal initializer 800C96B0 (120/120 best19; shared state constant and float ordering), schedule 800C9728 (376/376 best24; state branches and result register). Native word at common_data+0x10A48 holds train start seconds (GameCube train_start_timer); proposed header member restored because the initializer remains unmatched. Train call initializer and heart draw separately verified.

- Dec 31 01:45 UTC: new native sibling switch evidence made dig/fill 808D08D4/808D10D8 exact-length (368 bytes each; best fill 10 differing words, original frame 0x48 versus generated 0x38 and argument homes). Both restored pending genuine local-lifetime evidence. Rod rendering 808BF288 exact length 216, best 25 differing words (pointer/frame homes and packet update scheduling); item skeleton +0xA18 and matrix double-buffer +0xAE0 native offsets identified, but view not accepted. Other previously blocked action/hand candidates not rerun. Field destructor 80087280 independently matched.

- Dec 31 02:15 UTC: bed movement request 808C7020 native416/C404 (88 mismatches; existing signed controller-angle prototype and shorter local frame; no unsupported signature change); fishing notice setup 808CF664 native336/C328 (34 mismatches with safe guarded pointer read; native delay slot reads fish type before null branch, do not introduce unsafe dereference to match). Both restored. Previously blocked seasonal shine and collision sibling families not repeated. Two lunar renderers matched in ordinary C.

- 2026-12-31 02:45 UTC: firework visual draw 80A38E00 / 80A39E90 (660 bytes each), 644-byte C candidate; best 63 differing aligned instructions for representative. Native morph callback +0x2C corresponds to existing nine-byte EffectMorphData writer; debug register MYKREG(20) and native 55/40 lifetimes established. Native calculates three scale products, compiler commoned identical expressions; local result buffer and scale spill homes also differ. Type declaration changes and candidates reverted; revisit only with new lawful compiler/source evidence for the shared multiply/stack pattern.

- 2026-12-31 03:45 UTC: bush-leaf constructor 80A51238 (764 native/C bytes), best six differing instructions, all frame 0x38 vs C 0x30 and argument/vertical-speed stack homes (native sp+0x30 vs C +0x2C). Native arithmetic and branch sequence now agrees; restore original fallback pending evidence for legitimate original locals or scope. No artificial padding or speculative unused locals. Existing shop greeting-family blockers were not repeated.

- 2026-12-31 04:15 UTC: bush-leaf draw 80A51638 (612 native/C bytes; best 143 differing aligned words). Correct palette offset +0xE0 and native branches confirmed, but compiler keeps field palette in saved register instead of native sp+0x6C, shifting register allocation and scheduling. Outer/nested display scope and repeated-scale expressions tested; restored native fallback pending meaningful allocation evidence. Five unrelated footprint/net-water/snow routines verified.

- 2026-12-31 05:15 UTC: wind leaf draw 80A31880 (592 native/C, best9 differing words: frame 0x40 vs 0x38, timer and argument homes); animated billboard draw 80A31218 (696 native/C, best3: graphics context native sp+0x34 vs C +0x3C despite matching counter/alpha). Map label top draw 8088F73C (384 native/C, best48: saved-register allocation; verified 28-byte label stride, resident pointer slots and byte +7, proposed views restored). Field placement 8008AB14 (352 native/C, best23: frame 0x58 vs 0x50, induction and stack homes); native deposit argument is scaled row offset, retain and investigate original behavior rather than changing it. All four restored; revisit with new evidence. Map acre renderer and three effects verified separately.

## December 31, 05:45 UTC — quest inventory
- 800BB270 (308/308 bytes, best 2 instructions): delivery exchange temporary at native sp+0x34 vs C sp+0x3C/0x40; scope changes affect register allocation. Keep assembly until native local layout is better understood.
- 800BB4B0 (300/300 bytes, best 18 instructions): recipient/sender lookup; pointer scope fixed frame, result register/bitfield load and spill order differ. Native bounds-checks third pocket index argument; tag overlay declaration currently has only two arguments. Revisit declaration and callers together when matching callee.
- 800BAE78 (280 native, 276 C, best 56 instructions): shared private pointer plus loop register lifetimes differ; no credit.
- 800BB10C (356 native, 364 C, best 61 instructions): grab-state BSS labels and private/errand pointer lifetime differ. Preserve aggregate QuestGrab; revisit when declarations or compiler allocation evidence improves.

## December 31, 06:45 UTC — clock/indoor and page selection
- Clock animation movement family 80A4311C, 80A6B05C, 80A9B97C, 80A9D93C (252 native/C each, best 3 instructions): keyframe spill sp+0x18 vs native +0x1C; all other instructions match. GC clock_info_p tick0/tick1/tick_stop matches native clip+0x60 pointer, but proposed global header and furniture state refinement reverted until representative matches.
- Indoor wall/floor renderers 80952254 (432 native /428 C) and 8095205C (504 native /484 C): argument homes, texture pointer spills and graphics packet allocation differ significantly. Native 0x20/0x800 texture offsets and bank segment mappings established; source restored.
- House clock animation callback 80A9140C native/C196 best11 stack and remainder register; initialization 80A90DCC native232/C220 best50. Original assembly retained.
- Indoor allocation 80951A9C native/C296 best19 (only initial pointer/model load ordering and register allocation); pending wall/floor updates 80952444 native248/C244 best42 and 8095253C native264/C260 best46 (native item/field house local, branch and save instruction scheduling). All rejected and restored.
- Inventory page change 80875B88 native/C108 best1 (equal branch operands swapped); Controller Pak counterpart matched, inventory remains original ASM. Revisit with additional compiler evidence.

## December 31, 07:15 UTC — player and effect state
- 808B5E8C native/C224, best2 (only stack frame 0x30 vs C0x28; all remaining instructions including original shadow interpolation match). No artificial padding.
- 808BF0D0 native/C120 best11, native 15-frame rod putaway scale and clamp confirmed; floating register allocation remains different.
- 80A56470 native/C276 best4 (native flower item a0 vs C v1, otherwise exact); GC eSwing_Axe flower logic supports two petals and original argument 3.
- 80A9FC70 native/C96 best12, three-word menu-value table copy; index/frame offsets supported by native but register/pointer order differs, proposed header restored.
- Guide camera and seasonal scan not compiled: native camera ground vector omits Y initialization; 496-byte seasonal shine family already blocked on normal representative. No unsafe data reconstruction or repeated speculative family trial.

## December 31, 07:45 UTC — quest/spawn managers
- Room furniture duplicate-mode counter 80937274 (224 native, 228 C best 42 differing aligned words; switch form 248 C): native uses one saved register, two counters and separate used-pointer lifetime, while C allocates two saved registers. Native entry name/slot/switchState offsets supported; retain original fallback pending new caller/allocator evidence.
- Both NPC quest lookup candidates were resolved by using npcInfo.animal (+0x174), named NPC pointer and a separate ID local. Four quest/spawn bodies verified; the previous near-match attempts are superseded.

## December 31, 08:15 UTC — room state and collision cache
- Haniwa step load 80936D30 native324/C336, best54 differing aligned words; signed fallback byte and packed step semantics confirmed against GC, but native frame 0x50 vs C0x48, branch scheduling and literal global relocs differ.
- Haniwa step save 80936E98 native/C392 best8 (all non-stack instructions agree): x/z at native sp+0x68/0x64 versus closest C+0x64/0x60, frame0x78 vs0x70. Named packed-row pointer and outer coordinate locals resolve arithmetic, but do not add fake padding or unused locals.
- Furniture switch-table scan 80937140 native308/C300 best48, outer layer pointer and row/column register allocation differs. Overlay teardown 8093690C native/C260 best28; compiler loop peeling/unrolling matches size but uses different saved pointer registers. Both restored.
- Collision-cache 80089698 native108/C104 (best-size split first record then eight; differing data relocations and unroll arrangement); 80089704 native204/C208 best26 (conditional store and pointer update scheduling); 800897D0 native184/C184 best19 (record-end pointer vs count, byte stack local offset). Native data confirms nine 12-byte records, each x,z,collision pointer; center index4. Cache refresh covers 3x3 neighbors, invalid coordinates use 0xFF and NULL. All restored, proposed record type remains private evidence, no credit. Revisit only with new compiler/local evidence.

## December 31, 08:45 UTC — player tool callbacks
- Random item position callback 808BB98C native/C128, best one aligned word (native local xyz address sp+0x1C vs C+0x18). Outer local declaration reaches the native stack address but alters branch scheduling. Retain original fallback, no fake padding.
- Caught insect matrix 808BDEF0 native124/C116, best seven differing aligned words: redundant native exit branch not produced by equivalent C conditional or switch. Native insect slot +0x178 matrix and +0x1B8 flag confirmed by producer/consumer instructions; header refinement remains unapplied. Both remain uncredited.

## December 31, 09:15 UTC — field, house and player banks
- House assignment 80094CAC native/C280, best nine differing aligned words. Explicit cached home pointer and result declaration order recover native stack, but arrangement and shift registers still differ. Native packed two-bit house mapping and owner initialization verified; retain original fallback.
- Clothing bank refresh 800B1BE8 native/C156, best nine differences solely frame and spills (native 0x40, C 0x38; index native sp+0x24 vs C+0x20). Exact source/destination stride, clothing ID width, debug line numbers and two DMA calls confirmed; no fake padding, retain fallback.

## December 31, 09:45 UTC — player action setup
- Pickup furniture 808C8A64 native/C304 best17, GC-style position pointer plus third unsuffixed animation argument resolves size, but frame 0x68 versus native0x70 and spills differ. Local vector form C320/324; no fake padding.
- Put-in scoop 808D251C native/C300 best6, all non-stack words agree. Native state at sp+0x38 versus C+0x3C, native x/z +0x40/+0x3C vs C+0x48/+0x40. Typed clip callback and unsigned cached item supported, original fallback retained.
- Rotate furniture 808C5BFC native280/C268–272, frame and scheduling differ; native callback +0x18 and relative offsets supported, header refinement restored.
- Notice net 808CD4D4 native/C240 best13 after local label scope, native label at sp+0x28 vs C+0x24 and temporary register allocation differ. Insect item offset +0x21C supported, proposed header refinement restored. All four remain uncredited.

## December 31, 10:15 UTC — submenu text
- Warning text 8089700C native460/C452; corrected horizontal scale to native 120.0f from prior 80.0f, but register allocation, float expression scheduling and initial callback ordering differ; native frame 0x80 matches. Original stub retained. Confirmation answer 8089652C not retried (no new evidence).
- Visitor 80882B2C and notice 8089542C historical blockers resolved using previously untried board renderer 80889A9C and its exact 16-byte-limit-first indexed scan. No further attempts needed.

## December 31, 10:45 UTC — submenu page order and birthday
- Birthday input 8089A3F4 native512/C496, 122 differing aligned words; native selection pointer and RTC layout supported but native register allocation and branch lowering differ. RTC month symbol ownership (+5 within date object) remains uncertain; original fallback retained.
- Catalog and CP-mail page movement resolved with actual pointer traversal during search and descending shift, first entry stored through original member. Four functions verified; no more attempts needed.

## December 31, 11:15 UTC — submenu rendering and placement
- Controller Pak mail renderer 8089B218 native604/C576, 141 aligned differences, multiple register choices and loop/segment sequence differ. Original fallback retained.
- Tag selection text 80877FF4 native/C688 best34 aligned differences; table pointer native sp+0x68 vs C+0x70, coordinate float scheduling differs.
- Warning panel 80896D70 native/C668 best29 aligned differences using explicit opaque cursor; native frame0x58, C0x50, coordinate scheduling and spills differ.
- Room placement 80872B54 native664/C660, best38 aligned differences; final floor-placement condition has native branch-likely and different scheduling. Proposed clip callback layout restored with original fallback.
- Catalog model renderer resolved exact via explicit graphics context before branch and translucent-list cursor declarations; native +0x34 rotation field confirmed.

## December 31, 12:15 UTC — seasonal drop physics and room placement
- Drop flight 8091115C native/C1052 best33 differing aligned words: phase constant hoisting, FPR scheduling and native scale sp+0x30 vs C+0x34 plus bounce scheduling remain; signed +0x86 countdown evidence retained privately but header restored. Equivalent siblings 80905D4C/808EFDFC/808FAD5C not attempted after representative failed.
- Money-rock entry 8090DDBC native908/C896 best78, typed iterator resolves saved register but frame 0x68 vs 0x60, tier switch paths and return allocation differ. Native signed hit counter +0x56 supported; proposed header restored. Siblings 809029AC/808ECA5C/808F79BC not attempted.
- Room random unit selection 8093AD18 native/C652 best99 after explicit row pointer traversal; frame now exact, induction variables and table pointer spills still differ. Initial cockroach placement 8093B054 native/C484 best37 with separate X offset local; frame exact but limit branch, player pointer sp+0x70 vs C+0x74 and position sp+0x54 vs C+0x5C remain. Original fallback and proposed room callback member restored.
- Insect furniture animation 80A450D4/80A7BEC4/80A7C3C4/80A7CDC4/80A7DEF4/80A7E3F4/80A7E8F4 excluded without attempt because dependent feedback return ABI is unresolved and audio-related. No source changes.

- Dec 31 12:45 UTC: event placement 8095D324 (512 native bytes), not attempted; fresh path copies record whose flags initialization is not established. Revisit once placement-helper/record ownership is understood; original assembly retained.

- Dec 31 13:15 UTC: effect light interpolation 80A178FC (native 792 bytes, first C 920; 197 aligned differences), restored. Revisit with evidence for native unsigned color conversions, callback/register lifetime and independent blue output symbol. Haniwa selector 8096B1A4 remains conditional on packed home flag layout; not attempted.

- Dec 31 13:45 UTC: fixed-color two-texture renderer 80A2AD80 (native/C 364 bytes), best nine aligned differences after typed table-row pointer; all non-stack instructions exact but native frame 0x40 versus C 0x38 and signed frame spill 0x3A versus 0x36. Explicit graphics context changes other spills. Restored original assembly; revisit with newly recovered local lifetime evidence.

- Dec 31 14:15 UTC: rotated-offset effect creation 80A36940 (native/C 360 bytes), best 35 aligned differences in original frame 0x48; typed table entry and separate random sample changed frame to 0x50 and worsened to 56. Native float scheduling and indexed vector lifetime unresolved; restored original assembly.

- Dec 31 14:45 UTC: player item collision triangles Player_actor_SetPosition_OBJtoLine_forItem / 808B4F04 (588 native bytes, C 576 initially and 572 after scoped narrowed rotation and collision registration; best 96 differing aligned words). Native frame 0xB0 vs C 0x80, original vector and argument spill lifetimes still unresolved. Restored original assembly; the paired 808CC3A0 matched, so shared xyz_t fields +0x111C/+0x1128 are retained with unchanged layout. Revisit when further native local/triangle ownership evidence exists.

- Dec 31 15:15 UTC: effect movement 80A2918C (native/C 456 bytes), best two instructions differ solely in delay-slot choice around the second xyz_t_add (move a2 vs reload a1). Scoped scale and angle-before-damping restore all other words; function restored. Animated translucent renderer 80A30DB4 (native/C 400), best two stack differences: exact frame and remaining instructions, gfx context spill native +0x34 vs C +0x3C. Direct timer reads and explicit graphics-context local before colors established useful evidence; alternative scopes changed unrelated slots. Restored original assembly. Revisit with new evidence; no progress credit.

- Dec 31 15:45 UTC: young-tree movement 80A72288 (660 native/C664), best 55 aligned differences; initial vector-call delay slot, second position-copy branch-likely and s0 lifetime unresolved. Explicit position and snow-pointer aliases shifted other native spills or retained extra instruction; restored. Inspiration draw 80A34280 (native480/C484), best91 aligned differences from a single extra branch delay nop plus downstream shift; consistent register order established with primitive colors before environment colors, but branch scheduling unresolved. Restored. Both have genuine native C proposals retained privately; no credit.

- Dec 31 16:15 UTC: repayment text renderer 80898128 (native/C804), best four aligned differences (frame 0xB0 vs C0xB8 and two FPR operand-order differences after using repeated -y and scoped single-byte digit). Correct digit buffer +0xA3. Restored; revisit with fresh compiler evidence. Player item animation DMA 808BD934 (native/C408), best16 differences with explicit bank-index locals; change result +0x6C vs +0x68 and segment restore scheduling/constant register lifetime remain. Offset-checked local view restored; morph array capacity still unverified. NPC greeting 80979F00 not attempted: native table passes three callback arguments but 80979BD8/80979E5C/80979ECC have matching two-argument definitions and original prologues do not home third argument. Resolve heterogeneous ABI cleanly before integrating. No credit for these three.

- Dec 31 16:45 UTC: designer car color 80A09C9C (596 native, best C588 with 17 aligned differences), shared white contribution and unsigned FCSR conversion structure confirmed; float operand ordering and final store/branch scheduling unresolved. Event placement 8095C6C8 (native/C716), best11 differences solely s4/s5 swap for total and seed*9; fieldInfo/RTC pointers and native addition order resolve all other words. Alternative local/loop scopes did not resolve allocation. Both restored; no unverified credit.

- Dec 31 17:45 UTC: casting transition 808CE0E0 (native/C600 best22 aligned differences). Frame snapshot, early ready assignment and final local water height restore size, frame and most instructions; original position sp+0x68, ready +0x64 and array pointer/float scheduling remain different. Native source strings and line numbers retained in private draft; original fallback restored. Revisit on new local lifetime evidence.

- Dec 31 18:45 UTC: field assessment 80084A40 (612 bytes) native/C 612/612 best 53 aligned differences (switch form); distinct selection flag resolved native v0 but good/perfect accumulator allocation, total counters/vegetation argument stack slots and foreground/points registers differ. Initial C 620 bytes. Restored exact original fallback; revisit after vegetation count 80084748 and further compiler/data-flow context.

- Dec 31 19:15 UTC: 8097D520 (NPC wander move, 936 bytes), 8097D8C8 (wander decision, 564 bytes): deferred without compile, native copies the temporary position Y word by value at 8097D640/8097D974 but no native write to the Y slot is visible. Research drafts initialize Y to zero; do not drop that initialization merely to achieve byte matching. Revisit if an evidence-supported initialized representation is established. Original fallbacks retained.

- 2026-12-31 19:45 UTC: player item arbitration 808BB1DC (608 bytes), C 604, best aligned disagreement 111 instructions. Native signed first state load resolved, but frame 0x50 vs 0x48 and current item range branch/locals remain unresolved; restore original assembly and revisit when Player request ownership is unified. Water-height 80075EA0 (876 bytes) deferred before compile: effective table bases 80103D70/80103D80 not existing linker symbols; biased symbols 80103D55/80103D59 cannot safely be represented as arrays spanning unrelated data. Resolve owning table declarations before retry.

- 2026-12-31 20:15 UTC: rain particle renderer 80A3C5F0 (452 native/C bytes), best 16 positional differences, native position/angle/disp offsets resolved but graphics packet spill and first branch register assignment differ. Restore assembly; revisit with new graphics macro evidence.

- 2026-12-31 20:45 UTC: ready-walk net 808CBCE8 (528 native/C524 best121 positional disagreements) and ordinary walk 808C191C (748 native/C744 best174) share the initial float return-to-register move and speed/target spill mismatch. Restore assembly; revisit with evidence of a shared compiler/variable-lifetime pattern. Bobber water movement 80A65754 (1108 native/C1108 best27) native angle sign and state dispatch resolved with actual ABS macro and separate adjusted height local; frame 0x48 vs 0x50, height spill and final angle allocation remain. Restore assembly; no credit.

- 2026-12-31 21:15 UTC: fish wall and shallow-water rejection 80A99CAC (448 native/C bytes), best six positional differences after early return and function-scope locals. Native frame 0x58 vs C0x60 and attribute/ground local offsets remain; all other instructions align in preview. Deferred quest reward 8091BF94 (416 native/C408 best94 positional differences with target pointer and explicit aggregate copy; stack frame and argument/pointer spill lifetimes differ). Initial reward 8091BCCC (612) deferred until shared table-copy/target ABI solved; no trial. Restore all original assembly, no credit.

- 2026-12-31 21:45 UTC: Player released-creature gaze 808D7570 (676 native/C668 or C672), best146 positional differences; native type/target/timer/birth fields and unused return confirmed, but target-register allocation, branch-likely delay slots and stack/angle spills remain. Original declarations and assembly restored. Home order 80094A90/mHm_CheckRehouseOrder (336 native/C336 best17 positional differences), date/size/renewal fields and original instruction count recovered; register allocator still differs in packed-field stores. Previously blocked under native address, now exact size but not exact instructions; do not retry without new context. Snowman swimming 80970A90 remains excluded (audio-dependent transition), 8096E388 pointer-safety and 809988F0 partially initialized request arrays deferred before trials. No credit.

- 2026-12-31 22:15 UTC: Inventory page/play transition 8087F0BC (800 native/C804 or C796), best195 positional disagreements; native frame 0x28 vs C0x30/0x38, overlay base and callback pointer lifetimes unresolved. Inventory/mail/Haniwa pickup 80872E84 (872 native/C884), best201 differences; hand signed condition/unsigned price type evidence and ordinary bounded menu cursor contract identified, but local/register scheduling and repeated save home calculations differ. Restore both source and header declarations. Shop renovation 809ABC68 (596) deferred before compile until pending renovation stage bounds and typed date/flags subrecord proven. No credit for these candidates.

- 2026-12-31 22:45 UTC: Loan repayment 80897B18 (896 native/C896), best ten positional disagreements after resolving native 0x38 frame and denomination pointer scheduling; remaining digit-pointer register allocation (native a0/v0, generated a2/a0) persists. Native six denominations validated and alias at 8089874C identified. Inventory scroll frame 8087F728 (856 native/C856, 100 positional disagreements), graphics cursor packet spills and texture macro scheduling remain. Both original assembly bodies restored. Map icon renderer 8088EA60 (896) deferred before compile pending native producer proof for resident pointer/count and house-index bounds. No credit.

- 2026-12-31 23:15 UTC: Hand drop/exchange 8087A94C (836 native/C856, C844, C832), best198 positional disagreements; native segment base and dual pocket-index/byte-offset induction clarified but remaining frame, branch and pointer lifetime differences substantial. Original assembly restored. Map resident label construction 8088DE88 (936) deferred before compile pending proof of per-acre pointer/count limit, terminated house table, and label type initialization. Hand constructor 8087C360 remains blocked; no new evidence resolving original absolute relocation issue. No credit.

- 2027-01-01 00:45 UTC: ground angle from three vertices 80068D10 (588 native, C492/568), native 0x38 frame and explicit stack-resident two-component difference remain unresolved; scalar and two-element array drafts fail. Original assembly restored. Wall height 8006E0AC deferred until the diagonal intersection helper 8006DFE4 output initialization contract is established. Full query 80070290 and inventory renderers 80880058/8087FD04, tag routing 80876204 deferred for native callback/table ownership; no trials or credit.

- 2027-01-01 01:15 UTC: river/cliff crossing search 80923774 (672 native, C668 best five positional differences). Native seven-entry inner loop and division/remainder calculation exact through instruction 161; compiler uses a normal outer loop branch with pointer increment delay slot rather than native branch-likely and next-acre load. Original fallback retained. Room occupancy 8093C5C0 deferred until valid ranges for all neighbor indices are established; NPC 80974884/80996DC8/809972CC were found to be audio-specific animation setup/footstep routines, excluded without compile. No credit.

- 2027-01-01 01:45 UTC: player stand-up bed request 808C75E0 (native/C444, 27 positional disagreements entirely stack frame/offsets). GC-matching direction logic and native collision-helper ABI recovered; frame 0x40 vs 0x38 remains. Original fallback and union declaration restored. Net local capture geometry 808CC54C deferred: original radial-vector temporary is read without initialization if length is zero, not proven impossible in native callers. Player 808C7A1C and 808BB43C include audio-specific control, excluded. Pickup 808C8598/808C8CF0 require validated ownership of the clip callbacks and native position records; no trials or credit.

- 2027-01-01 02:15 UTC: turnip schedule 800968C0 deferred until the five-entry saved market selector invariant is verified; original constants and table sizes established. Effect clip registration 80A187F8 deferred until all 18 callback signatures and ownership are consistently typed (existing partial view and Game/Game_Play pointer signature differ). Event 80081BA4/8095BDE8 deferred for event-save subrecord/season index evidence; 80AA4648 deferred until successful unit-coordinate conversion is guaranteed by native actor placement. No trial or matching credit.

- 2027-01-01 02:45 UTC: mFont_UnintToString 8009264C (616 native, best C576/95 positional disagreements) native 64-bit truncation, digit switch and left trim recovered, but compiler loop/switch scheduling, local spill placement and zero-padding branches differ. Position transform 800C90F0 (240 native, C220 best51 differences) native constant conversion and output/base fields understood, but frame and float lifetime remain unresolved. Both original assembly fallbacks restored; no credit. Revisit on new surrounding evidence.

- 2027-01-01 03:15 UTC: Revisited dialogue choice loading 800A0DF4 based on newly matching sibling 800A0BB4. Native/C472, best four positional disagreements (initial message pointer load and cursor/count comparison ordering); exact local frame, choice-label pointer conditions and all subsequent instructions recovered. Original fallback retained; revisit with new compiler scheduling evidence. Snowman constructor aPSM_actor_ct / 80972290 (584 native, C544 best31 disagreements), first 84 instructions largely exact after scale write order and float operand order; final modulo/score expression uses shared divisor and native division guards, frame/spill and epilogue unresolved. Temporary Psnowman field types and original assembly restored. No matching credit.

- 2027-01-01 03:45 UTC: Growth tree thinning 80AB2014 / mAGrw_ThinTree (376 native/C376 best41 differences), native 256-cell tree count, 32-tree threshold, wrapped u8 planted count established; loop unroll recovered with separate excess variable and pointer restoration, but stack frame and induction register allocation remain. Igloo interpolation 80A80A9C / aKI_MakeSinPointHalf (412 native/C412, best19 positional differences; all nonrelocation differences are native frame 0x40 versus 0x38 and local/argument spill offsets). All real arithmetic matches, no artificial padding. Fish wall steering 809325CC / aGYO_check_wall (212 native/C212, best17), native wall count bounded to two by mCoBG_RegistWallCount; signed-angle branch and parameter move scheduling differ. All original fallbacks restored. Field palette DMA 8008640C deferred pending the original successful allocation and term-index preconditions; 800862DC already blocked. Shine-spot scan family 80913404/80907FF4/808F20A4/808FD024 already researched and blocked; no redundant compile. No credit.

- Jan 1 04:45 UTC: room placement 8093FD14 Native/C592 best99 (profile table and loop register allocation, native frame 0x60 reproduced; no credit). Catalog item movement 808A6C54 Native/C564 best49 (native segment arithmetic fixed but texture frame reload/control flow differs), leaf movement 80A316B0 Native464/C468 best69 (mid-phase angular conversion and original zero-delta stores schedule differently). All restored; do not repeat unchanged variants. Prior leaf initializer 80A315D8 now exact with signed angle intermediate learned from camera-relative sparkle initializer.

- Jan 1 05:15 UTC: room sitting 8093FF64 native928/C932 best42, original angle intermediate recovered via explicit s16 moveAngle, remaining frame and local scheduling; bed 80940D4C native/C944 best13 solely local stack offsets, native structure field evidence recorded privately and temporary header restored. Room ranking8093E234 deferred pending proof of complete geometry rank invariant. Weather dash effect80A3512C native492/C484 best92, compiler eliminates original native initial countdown branch; confetti80A2BD74 native/C568 best25 stack homes/ordering, GC eKamifubuki_ct and native RNG sequence known. All withheld and restored; no repeated variants without new evidence.

- Jan 1 05:45 UTC: native fish-spawn selection 8092E5F4 (812 native/C812) now only ONE differing instruction, at +0x170: conditional branch should target the shared loop increment instead of the equivalent nearby jump; height/width minus 1/2 predicates resolved all four branch operand order differences, native 0x13/0x1F/0x23 species cases, sea depth and signed random selection confirmed. No credit; original fallback restored. Growth sapling neighbor 80AB0B58 native764/C812 (187 disagreements, frame/lifetime and duplicated predicate control flow); carp reservation 80AB2510 native1096/C1104 (254 positional disagreements, bitmap allocation/order). Both fallbacks restored. 80AB2958 exact after ordinary local declaration order and GC check-before-toggle flow; no changes to verification tools. Water collision 80072CC4 and pad IRQ 800D73F0 deferred due earlier recorded native ABI/compiler blockers; catalog 808A6A8C excluded due song-menu dependency.
