#include "ac_set_npc_manager.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_field_info.h"
#include "m_npc.h"
#include "m_npc_walk.h"
#include "m_player_lib.h"
typedef struct NpcPlacementEvent {
    void* save;
    s32 type;
    s32 mapIndex;
    s32 count;
} NpcPlacementEvent;

typedef struct NpcPlacementPosition {
    xyz_t pos;
    s32 nextBlockX;
    s32 nextBlockZ;
    s32 blockX;
    s32 blockZ;
    s32 previousBlockX;
    s32 previousBlockZ;
} NpcPlacementPosition;

typedef struct NpcPlacementEntry {
    u16 name;
    u16 actorName;
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;
    s32 index;
} NpcPlacementEntry;

typedef struct NpcPlacementEventSave {
    u8* animalIndices;
    u8 unk_04[8];
    s32 count;
    xyz_t positions[ANIMAL_NUM_MAX];
} NpcPlacementEventSave;

#include "overlays/gamestates/ovl_play/m_play.h"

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

void func_80A22EB0_jp(NpcPlacementEvent* event) {
    event->save = NULL;
    event->type = 0x46;
    event->mapIndex = -1;
    event->count = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A22ED0_jp.s")

s32 func_80A22F64_jp(xyz_t* position, Game_Play* play) {
    s32 result = FALSE;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    if (player != NULL) {
        *position = player->world.pos;
        result = TRUE;
    }
    return result;
}

void func_80A22FB8_jp(NpcPlacementPosition* player) {
    player->previousBlockX = player->blockX;
    /* The original routine snapshots the same X coordinate in both fields. */
    player->previousBlockZ = player->blockX;
    mFI_Wpos2BlockNum(&player->blockX, &player->blockZ, player->pos);
}

void func_80A23010_jp(NpcPlacementPosition* player) {
    extern void func_80A22FB8_jp(NpcPlacementPosition*);

    mFI_GetNextBlockNum(&player->nextBlockX, &player->nextBlockZ);
    func_80A22FB8_jp(player);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23044_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A230D0_jp.s")

s32 func_80A23130_jp(f32 position, f32* edges) {
    s32 inScope = FALSE;

    if (edges[0] <= position && position < edges[1]) {
        inScope = TRUE;
    }
    return inScope;
}

s32 func_80A2316C_jp(xyz_t position, f32 edges[2][2]) {
    extern s32 func_80A23130_jp(f32, f32*);
    s32 inScope = FALSE;

    if (func_80A23130_jp(position.x, edges[0]) == TRUE && func_80A23130_jp(position.z, edges[1]) == TRUE) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23248_jp.s")

s32 func_80A23330_jp(const u8* state, Animal_c* animal) {
    s32 result = FALSE;

    if (state[8] == 0 && animal != NULL && animal->isHome == FALSE) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23364_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A233F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23488_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2356C_jp.s")

void func_80A23608_jp(s32* outX, s32* outZ, s32 x, s32 z, s32 centerX, s32 centerZ) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23688_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2375C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A238BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23BDC_jp.s")

s32 func_80A23CD8_jp(u8* indices, s32 count, s32 target) {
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

void func_80A23D10_jp(Animal_c* animal, NpcList* entry, NpcPlacementEventSave* save, s32 index) {
    extern s32 func_80A23CD8_jp(u8*, s32, s32);
    s32 slot = func_80A23CD8_jp(save->animalIndices, save->count, index);

    if (slot != -1) {
        entry->position.x = save->positions[slot].x;
        entry->position.y = save->positions[slot].y;
        entry->position.z = save->positions[slot].z;
        animal->isHome = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23D88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23F30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A23FC0_jp.s")

void func_80A2408C_jp(NpcPlacementEntry* entry, s32 count) {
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

s32 func_80A240C4_jp(u16 name, s32 index, NpcPlacementEntry* entry) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24114_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A241C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A242E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24418_jp.s")

void func_80A24588_jp(u8* status, xyz_t pos, u8 bx, u8 bz) {
    s32 blockX;
    s32 blockZ;

    if (mFI_Wpos2BlockNum(&blockX, &blockZ, pos) == TRUE && blockX == bx && blockZ == bz) {
        *status = 3;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2460C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A246B4_jp.s")

void func_80A24734_jp(u8* status, u8* block, u8* counts) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A247B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2487C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24A8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A24F24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/func_80A2513C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/aSNMgr_actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/aSNMgr_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Set_Npc_Manager/ac_set_npc_manager/aSNMgr_actor_dt.s")
