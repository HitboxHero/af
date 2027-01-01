#include "ac_set_npc_manager.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_field_info.h"
#include "libc64/qrand.h"

extern s32 D_80A25588_jp[9], D_80A255AC_jp[9];
extern u16 B_80A25620_jp[16];
extern s32 func_80A2356C_jp(s32, s32, s32, s32, u16, mCoBG_unkStructUnion*);
#include "m_npc.h"
#include "m_npc_walk.h"
#include "m_player_lib.h"
#include "m_common_data.h"
#include "macros.h"
#include "6A5B00.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Source names follow the GameCube manager roles where the native behavior agrees. */
#define aSNMgr_clear_event_info func_80A22EB0_jp
#define aSNMgr_get_player_pos func_80A22F64_jp
#define aSNMgr_renewal_player_now_block func_80A22FB8_jp
#define aSNMgr_check_in func_80A23130_jp
#define aSNMgr_check_in_scope func_80A2316C_jp
#define aSNMgr_set_in_block_npc_num func_80A23248_jp
#define aSNMgr_check_move_npc_schedule func_80A23330_jp
#define aSNMgr_get_safe_sp_event_structure_4x4 func_80A23608_jp
#define aSNMgr_get_event_npc_idx func_80A23CD8_jp
#define aSNMgr_set_npc_event func_80A23D10_jp
#define aSNMgr_reset_event_npc_pos func_80A23FC0_jp
#define aSNMgr_clear_make_npc func_80A2408C_jp
#define aSNMgr_get_make_npc_idx func_80A240C4_jp
#define aSNMgr_check_set_arrive func_80A24588_jp
#define aSNMgr_go_back_home_sub func_80A2460C_jp
#define aSNMgr_go_back_home func_80A246B4_jp
#define aSNMgr_check_into_block_npc_sum func_80A24734_jp
#define aSNMgr_init_winfo_p func_80A22ED0_jp
#define aSNMgr_renewal_set_scope func_80A23044_jp
#define aSNMgr_renewal_guest_scope func_80A230D0_jp
#define aSNMgr_set_appear_info_guest func_80A23488_jp
#define aSNMgr_set_event_info func_80A23BDC_jp
#define aSNMgr_get_event_name func_80A23F30_jp
#define aSNMgr_set_make_npc func_80A24114_jp
#define aSNMgr_make_npc func_80A241C4_jp
#define aSNMgr_walk_to_goal_npc func_80A247B4_jp

extern void aSNMgr_init_winfo_p(NpcWalkInfo**, NpcWalkInfo*, Animal_c*, s32);
extern void aSNMgr_renewal_set_scope(f32[2][2], s32*);
extern void aSNMgr_renewal_guest_scope(f32[2][2], f32[2][2]);

extern void aSNMgr_get_event_name(u16*, NpcPlacementEvent*, s32);
extern s32 mFI_GetBlockNum(s32,s32);


void aSNMgr_actor_ct(Actor* thisx, Game_Play* game_play);
void aSNMgr_actor_dt(Actor* thisx, Game_Play* game_play);
void aSNMgr_actor_move(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Set_Npc_Manager_Profile = {
    /* */ ACTOR_SET_NPC_MANAGER,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Set_Npc_Manager),
    /* */ aSNMgr_actor_ct,
    /* */ aSNMgr_actor_dt,
    /* */ aSNMgr_actor_move,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

void aSNMgr_clear_event_info(NpcPlacementEvent* event) {
    event->animalIndices = NULL;
    event->type = 0x46;
    event->mapIndex = -1;
    event->count = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A22ED0_jp.s")

s32 aSNMgr_get_player_pos(xyz_t* position, Game_Play* play) {
    s32 result = FALSE;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    if (player != NULL) {
        *position = player->world.pos;
        result = TRUE;
    }
    return result;
}

void aSNMgr_renewal_player_now_block(NpcPlacementPosition* player) {
    player->previousBlockX = player->blockX;
    /* The original routine snapshots the same X coordinate in both fields. */
    player->previousBlockZ = player->blockX;
    mFI_Wpos2BlockNum(&player->blockX, &player->blockZ, player->pos);
}

void func_80A23010_jp(NpcPlacementPosition* player) {
    extern void aSNMgr_renewal_player_now_block(NpcPlacementPosition*);

    mFI_GetNextBlockNum(&player->nextBlockX, &player->nextBlockZ);
    aSNMgr_renewal_player_now_block(player);
}

extern s32 D_80A25560_jp[2];
extern f32 D_FLT_80A25568_jp[2], D_FLT_80A25570_jp[2];
void aSNMgr_renewal_set_scope(f32 edge[2][2], s32* block) {
    s32 i, j;
    f32 center;
    for (i = 0; i < 2; i++) {
        center = (f32)(block[i] * D_80A25560_jp[i]) + D_FLT_80A25568_jp[i];
        for (j = 0; j < 2; j++) {
            edge[i][j] = D_FLT_80A25570_jp[j] + center;
        }
    }
}

extern f32 D_FLT_80A25578_jp[2];
void aSNMgr_renewal_guest_scope(f32 guest[2][2], f32 scope[2][2]) {
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            guest[i][j] = scope[i][j] + D_FLT_80A25578_jp[j];
        }
    }
}

s32 aSNMgr_check_in(f32 position, f32* edges) {
    s32 inScope = FALSE;

    if (edges[0] <= position && position < edges[1]) {
        inScope = TRUE;
    }
    return inScope;
}

s32 aSNMgr_check_in_scope(xyz_t position, f32 edges[2][2]) {
    extern s32 aSNMgr_check_in(f32, f32*);
    s32 inScope = FALSE;

    if (aSNMgr_check_in(position.x, edges[0]) == TRUE && aSNMgr_check_in(position.z, edges[1]) == TRUE) {
        inScope = TRUE;
    }
    return inScope;
}

void func_80A231D0_jp(u16* mask, Animal_c* animal) {
    s32 i;

    *mask = 0;
    for (i = 0; i < ANIMAL_NUM_MAX; i++, animal++) {
        if (!mNpc_CheckFreeAnimalPersonalID(&animal->id)) {
            *mask |= 1 << i;
        }
    }
}

void aSNMgr_set_in_block_npc_num(u8* counts, NpcList* list, u16 mask) {
    extern s32 mFI_GetBlockNum(s32, s32);
    s32 bx;
    s32 bz;
    s32 i;

    bzero(counts, 0x38);
    for (i = 0; i < ANIMAL_NUM_MAX; i++, list++) {
        if (((mask >> i) & 1) == 1) {
            mFI_Wpos2BlockNum(&bx, &bz, list->position);
            counts[mFI_GetBlockNum(bx, bz)]++;
        }
    }
}

s32 aSNMgr_check_move_npc_schedule(const u8* state, Animal_c* animal) {
    s32 result = FALSE;

    if (state[8] == 0 && animal != NULL && animal->isHome == FALSE) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23364_jp.s")

s32 func_80A233F0_jp(NpcWalkInfo* info,
                     NpcPlacementPosition* player,
                     s32 bx, s32 bz, s32 jointEvent,
                     s32 eventType) {
    s32 playerBX = player->nextBlockX;
    s32 playerBZ = player->nextBlockZ;
    s32 result = FALSE;

    if (info != NULL) {
        if (jointEvent == TRUE) {
            if (bx == playerBX && bz == playerBZ) {
                info->appearInfo.status = 0;
                result = TRUE;
            }
        } else {
            switch (info->status) {
                case 1:
                case 2:
                case 3:
                    if (bx == playerBX && bz == playerBZ) {
                        info->appearInfo.status = 0;
                        result = TRUE;
                    }
                    break;
            }
        }
    } else if (bx == playerBX && bz == playerBZ) {
        result = TRUE;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23488_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2356C_jp.s")

void aSNMgr_get_safe_sp_event_structure_4x4(s32* outX, s32* outZ, s32 x, s32 z, s32 centerX, s32 centerZ) {
    if (centerX > 0 && centerX < 16 && x >= centerX - 1 && x <= centerX + 1 &&
        centerZ > 0 && centerZ < 15 && z >= centerZ - 1 && z <= centerZ + 2) {
        if (x <= centerX) {
            *outX = centerX - 1;
        } else {
            *outX = centerX + 1;
        }
        *outZ = centerZ + 4;
    }
}

extern u16 D_80A25580_jp[4];

void func_80A23688_jp(s32* outX, s32* outZ,
                      s32 x, s32 z, u16* fg) {
    s32 i;
    s32 j;

    *outX = x;
    *outZ = z;

    if (fg != NULL) {
        for (i = 0; i < 256; i++) {
            for (j = 0; j < 4; j++) {
                if (*fg == D_80A25580_jp[j]) {
                    aSNMgr_get_safe_sp_event_structure_4x4(
                        outX, outZ, x, z, i & 0xF, i >> 4);
                    i = 256;
                    break;
                }
            }

            fg++;
        }
    }
}

/* GameCube aSNMgr_get_safe_utnum_3x3, with native explicit center coordinates. */
s32 func_80A2375C_jp(s32* outX, s32* outZ, s32 x, s32 z, s32 bx, s32 bz) {
    mCoBG_unkStructUnion* col = mFI_GetBkNum2ColTop(bx, bz);
    u16* fg = mFI_BkNumtoUtFGTop(bx, bz);
    s32 result = FALSE;

    if (col != NULL && fg != NULL) {
        s32 nx, nz, i, tile;
        for (i = 0; i < 9; i++) {
            nx = x + D_80A25588_jp[i];
            nz = z + D_80A255AC_jp[i];
            if (nx >= 1 && nx < 15 && nz >= 1 && nz < 15) {
                tile = nz * 16 + nx;
                if (func_80A2356C_jp(bx, bz, nx, nz, fg[tile], &col[tile]) == TRUE) {
                    *outX = nx;
                    *outZ = nz;
                    result = TRUE;
                    break;
                }
            }
        }
    }
    return result;
}

/* GameCube aSNMgr_get_safe_utnum_in_block. */
s32 func_80A238BC_jp(s32* outX, s32* outZ, s32 bx, s32 bz) {
    u16* candidates = B_80A25620_jp;
    s32 count = 0;
    mCoBG_unkStructUnion* col = mFI_GetBkNum2ColTop(bx, bz);
    u16* fg = mFI_BkNumtoUtFGTop(bx, bz);
    s32 selected;
    s32 result = FALSE;
    s32 z, x;

    if (col != NULL && fg != NULL) {
        bzero(B_80A25620_jp, sizeof(B_80A25620_jp));
        for (z = 0; z < 16; z++) {
            for (x = 0; x < 16; x++) {
                if (x >= 1 && x < 15 && z >= 1 && z < 15) {
                    if (func_80A2356C_jp(bx, bz, x, z, *fg, col) == TRUE) {
                        *candidates |= 1 << x;
                        count++;
                    }
                }
                fg++;
                col++;
            }
            candidates++;
        }
        if (count > 0) {
            candidates -= 16;
            selected = (s32)(fqrand() * count);
            for (z = 0; z < 16; z++) {
                for (x = 0; x < 16; x++) {
                    if (((*candidates >> x) & 1) == 1) {
                        if (selected <= 0) {
                            *outX = x;
                            *outZ = z;
                            result = TRUE;
                            z = 16;
                            break;
                        } else {
                            selected--;
                        }
                    }
                }
                candidates++;
            }
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23A84_jp.s")

s32 aSNMgr_set_event_info(NpcPlacementEvent* event) {
    s32 type;
    s32 result = FALSE;
    s32 i;
    if (event->type == 0x46) {
        type = mEvMN_GetEventTypeMap();
        if (type != -1) {
            event->type = type;
            event->mapIndex = mEvMN_GetMapIdx(type);
            if (event->mapIndex != -1) {
                event->animalIndices = mEv_get_save_area(type, 0xF);
                if (event->animalIndices == NULL) {
                    event->animalIndices = func_80080080_jp(type, 0xF);
                    for (i = 0; i < NPCW_MAX; i++) {
                        event->animalIndices[i] = 0xFF;
                    }
                    mEvMN_GetNpcJointEv(event->animalIndices, type);
                } else {
                    mEvMN_SetNpcJointEv(event->animalIndices, type);
                }
                result = TRUE;
            }
        }
    }
    return result;
}

s32 aSNMgr_get_event_npc_idx(u8* indices, s32 count, s32 target) {
    s32 index;
    s32 result = -1;

    for (index = 0; index < count; index++, indices++) {
        if (*indices == target) {
            result = index;
            break;
        }
    }
    return result;
}

void aSNMgr_set_npc_event(Animal_c* animal, NpcList* entry, NpcPlacementEvent* save, s32 index) {
    extern s32 aSNMgr_get_event_npc_idx(u8*, s32, s32);
    s32 slot = aSNMgr_get_event_npc_idx(save->animalIndices, save->count, index);

    if (slot != -1) {
        entry->position.x = save->positions[slot].x;
        entry->position.y = save->positions[slot].y;
        entry->position.z = save->positions[slot].z;
        animal->isHome = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23D88_jp.s")

void aSNMgr_get_event_name(u16* name, NpcPlacementEvent* event, s32 index) {
    s32 slot = -1;
    if (event->type != 0x46 && event->type != 0xE) {
        if (event->mapIndex != -1) {
            slot = aSNMgr_get_event_npc_idx(event->animalIndices, event->count, index);
        }
        mEvMN_GetEventNpcName(name, event->type, index, slot);
    }
}

void aSNMgr_reset_event_npc_pos(NpcList* list, NpcPlacementEvent* event) {
    u8* indices = event->animalIndices;
    s32 i;

    if (event->type != 0x46 && list != NULL && indices != NULL) {
        for (i = 0; i < ANIMAL_NUM_MAX; i++) {
            if (aSNMgr_get_event_npc_idx(indices, event->count, i) != -1) {
                list[i].position.x = list[i].homePosition.x;
                list[i].position.y = list[i].homePosition.y;
                list[i].position.z = list[i].homePosition.z;
            }
        }
    }
}

void aSNMgr_clear_make_npc(NpcPlacementEntry* entry, s32 count) {
    while (count > 0) {
        entry->name = 0;
        entry->actorName = 0;
        entry->bx = -1;
        entry->bz = -1;
        entry->ux = -1;
        entry->uz = -1;
        entry->index = -1;
        entry++;
        count--;
    }
}

s32 aSNMgr_get_make_npc_idx(u16 name, s32 index, NpcPlacementEntry* entry) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < NPCW_MAX; i++, entry++) {
        if (entry->name == name && entry->index == index) {
            result = i;
            break;
        }
    }
    return result;
}

s32 aSNMgr_set_make_npc(NpcPlacementEntry* entry, u16 name, s32 bx, s32 bz,
                           s32 ux, s32 uz, NpcPlacementEvent* info, s32 index) {
    NpcPlacementEntry* selected;
    s32 idx = aSNMgr_get_make_npc_idx(0, -1, entry);
    if (idx != -1) {
        selected = &entry[idx];
        selected->name = name;
        selected->actorName = name;
        aSNMgr_get_event_name(&selected->actorName, info, index);
        selected->bx = bx;
        selected->bz = bz;
        selected->ux = ux;
        selected->uz = uz;
        selected->index = index;
    }
    return idx;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A241C4_jp.s")

void func_80A242E0_jp(u8* toBlock, xyz_t pos,
                      u8 goalBX, u8 goalBZ) {
    s32 bx;
    s32 bz;
    s32 diff[2];
    s32 index = 0;

    if (mFI_Wpos2BlockNum(&bx, &bz, pos) == TRUE) {
        if (toBlock[0] == 0 && toBlock[1] == 0) {
            toBlock[0] = bx;
            toBlock[1] = bz;
        }

        if (bx == toBlock[0] && bz == toBlock[1]) {
            diff[0] = goalBX - bx;
            diff[1] = goalBZ - bz;

            if (ABS(diff[0]) < ABS(diff[1])) {
                index = 1;
            }

            if (diff[index] > 0) {
                toBlock[index]++;
            } else {
                toBlock[index]--;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24418_jp.s")

void aSNMgr_check_set_arrive(u8* status, xyz_t pos, u8 bx, u8 bz) {
    s32 blockX;
    s32 blockZ;

    if (mFI_Wpos2BlockNum(&blockX, &blockZ, pos) == TRUE && blockX == bx && blockZ == bz) {
        *status = 3;
    }
}

void aSNMgr_go_back_home_sub(NpcWalking* walking, NpcWalkInfo** info, NpcWalkInfo** out) {
    s32 villager = mNpcW_ChangeNpcWalk(walking, *info);

    if (villager >= 0) {
        s32 next;

        *info = NULL;
        next = mNpcW_GetNpcWalkInfoIdx(walking->info, NPCW_MAX, &common_data.save.animals[villager].id);
        out[villager] = &walking->info[next];
    }
}

void aSNMgr_go_back_home(NpcWalking* walking, NpcWalkInfo** info, NpcWalkInfo** out, u32* ticks) {
    extern void aSNMgr_go_back_home_sub(NpcWalking*, NpcWalkInfo**, NpcWalkInfo**);

    if (*ticks > 108000) {
        if ((*info)->type == NPCW_GOAL_MY_HOME) {
            aSNMgr_go_back_home_sub(walking, info, out);
        } else {
            (*info)->status = 1;
            (*info)->type = NPCW_GOAL_MY_HOME;
            *ticks = 0;
            mNpcW_SetGoalBlock(*info);
        }
    } else {
        (*ticks)++;
    }
}

void aSNMgr_check_into_block_npc_sum(u8* status, u8* block, u8* counts) {
    extern s32 mFI_GetBlockNum(s32, s32);
    s32 index = mFI_GetBlockNum(block[0], block[1]);

    if (counts[index] >= 4) {
        if (*status == 1) {
            *status = 2;
        }
    } else if (*status == 2) {
        *status = 1;
    }
}

extern void func_80A242E0_jp(u8*, xyz_t, u8, u8);
extern void func_80A24418_jp(xyz_t*, u8*, u8*, Set_Npc_Manager*);

void aSNMgr_walk_to_goal_npc(
    NpcList* list, NpcWalkInfo* info, u8* to_block,
    u8* in_block, Set_Npc_Manager* manager, s32 walk_flag) {
    func_80A242E0_jp(to_block, list->position, info->goalX, info->goalZ);

    if (walk_flag == TRUE) {
        func_80A24418_jp(&list->position, to_block, in_block, manager);
        aSNMgr_check_set_arrive(&info->status, list->position,
                                info->goalX, info->goalZ);
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2487C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24A8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24F24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2513C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/aSNMgr_actor_move.s")

void aSNMgr_actor_ct(Actor* thisx, Game_Play* play) {
    Set_Npc_Manager* manager = (Set_Npc_Manager*)thisx;
    s32 i;
    f32 (*scope)[2] = manager->scope;
    NpcPlacementPosition* player = &manager->playerPosition;
    manager->setMode = 0;
    aSNMgr_get_player_pos(&player->pos, play);
    func_80A23010_jp(player);
    mFI_Wpos2BlockNum(&manager->playerPosition.nextBlockX, &manager->playerPosition.nextBlockZ, player->pos);
    aSNMgr_renewal_set_scope(scope, &manager->playerPosition.blockX);
    aSNMgr_renewal_guest_scope(manager->guestScope, scope);
    manager->placementEnabled = TRUE;
    manager->animals = common_data.save.animals;
    manager->npcList = common_data.npclist;
    manager->schedule = common_data.npcSchedule;
    manager->walking = &common_data.npcWalk;
    aSNMgr_init_winfo_p(manager->walkInfo, common_data.npcWalk.info, manager->animals, ANIMAL_NUM_MAX);
    /* Preserve the original constructor's partial count-table clear. */
    bzero(manager->inBlockCounts, ANIMAL_NUM_MAX * 2);
    bzero(manager->toBlock, sizeof(manager->toBlock));
    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        manager->arriveStayCounts[i] = mNpcW_GetArriveStayCountP(i);
    }
    func_80A231D0_jp(&manager->existsMask, manager->animals);
    manager->appearMask = 0;
    manager->jointEventMask = 0;
    aSNMgr_clear_make_npc(manager->queue, NPCW_MAX);
    aSNMgr_clear_event_info(&manager->event);
    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (manager->walkInfo[i] != NULL) {
            mNpcW_SetGoalBlock(manager->walkInfo[i]);
        }
    }
    bzero(manager->timers, sizeof(manager->timers));
}

void aSNMgr_actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void aSNMgr_reset_event_npc_pos(NpcList*, NpcPlacementEvent*);
    Set_Npc_Manager* manager = (Set_Npc_Manager*)thisx;

    aSNMgr_reset_event_npc_pos(manager->npcList, &manager->event);
}
