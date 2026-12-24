#include "global.h"
#include "6A5B00.h"
#include "m_event.h"
#include "m_field_info.h"
#include "m_common_data.h"
#include "m_land.h"
#include "m_npc.h"
#include "m_random_field.h"
#include "m_lib.h"

/* The original N64 event table has 15 entries, unlike the later 17-entry GC table. */
#define mEvMN_TYPE_NUM 15

typedef struct event_map_actor_pos_s {
    u8 ux;
    u8 uz;
} mEvMN_actor_pos_c;

typedef struct event_map_actor_info_s {
    u16* name_table;
    mEvMN_actor_pos_c* pos_table;
} mEvMN_actor_info_c;

typedef struct event_map_npc_data_s {
    u16 are_npc_flags;
    u16 cloth;
} mEvMN_npc_data_c;

typedef struct event_map_data_s {
    u8 get_npc_idx_type;
    u8 normal_npc_max;
    u8 map_max;
    u8 npc_max;
    mEvMN_actor_info_c** actor_info;
    mEvMN_npc_data_c* npc_data;
    u32 block_kind;
} mEvMN_data_c;

typedef char EvMNDataSizeCheck[(sizeof(mEvMN_data_c) == 0x10) ? 1 : -1];
/* Native IDO aligns Animal_c memories to 0x10 after the 0xC identity record. */
#ifndef CC_CHECK
typedef char EvMNAnimalMemoryOffsetCheck[(offsetof(Animal_c, memories) == 0x10) ? 1 : -1];
typedef char EvMNAnimalSizeCheck[(sizeof(Animal_c) == 0x528) ? 1 : -1];
#endif

typedef char EvMNPosSizeCheck[(sizeof(mEvMN_actor_pos_c) == 2) ? 1 : -1];
typedef char EvMNInfoSizeCheck[(sizeof(mEvMN_actor_info_c) == 8) ? 1 : -1];

typedef void (*mEvMN_GET_NPC_IDX_PROC)(u8*, s32);
typedef void (*mEvMN_SET_NAME_PROC)(u16*, s32, s32, s32);
extern s32 D_80105030_jp[mEvMN_TYPE_NUM];
extern mEvMN_data_c* D_801055E8_jp[mEvMN_TYPE_NUM];
extern mEvMN_GET_NPC_IDX_PROC D_80105624_jp[];
extern mEvMN_SET_NAME_PROC D_80105628_jp[mEvMN_TYPE_NUM];

#define l_event_map_type_table D_80105030_jp
#define l_event_set_table D_801055E8_jp
#define mEvMN_GetMapIdx_sub func_80081E60_jp
#define mEvMN_GetDataBaseIdx func_80081F5C_jp
#define mEvMN_GetJointAllNpcMax func_80081FBC_jp
#define mEvMN_CheckCanJointEvent func_80082168_jp
#define mEvMN_GetNpcIdxRandom func_800821B0_jp
#define mEvMN_GetNpcIdx func_80082418_jp
#define mEvMN_ClearRemoveNpcJoint func_800824A4_jp
#define mEvMN_SetNpcJointEvRandom func_8008256C_jp
#define mEvMN_CheckEventNpcList func_80082910_jp
#define mEvMN_GetFireWorksNpcName func_800829D4_jp
#define mEvMN_GetHalloweenNpcName func_80082B4C_jp
#define mEvMN_GetNpcIdxListJointEvent func_80082C30_jp

s32 mEvMN_GetMapIdx_sub(s32);
s32 mEvMN_GetDataBaseIdx(u32);
s32 mEvMN_GetJointAllNpcMax(s32);
s32 mEvMN_CheckCanJointEvent(Anmmem_c*, PersonalID_c*);
void mEvMN_GetNpcIdxRandom(u8*, s32);
void mEvMN_GetNpcIdx(u8*, s32, u8);
void mEvMN_ClearRemoveNpcJoint(u8*, s32);
void mEvMN_SetNpcJointEvRandom(u8*, s32);
NpcEvent* mEvMN_CheckEventNpcList(u16);
void mEvMN_GetFireWorksNpcName(u16*, s32, s32, s32);
void mEvMN_GetHalloweenNpcName(u16*, s32, s32, s32);
s32 mEvMN_GetNpcIdxListJointEvent(u8**, s32*);
s32 func_8008D574_jp(s32,s32,u16,s32,s32);


s32 mEvMN_GetMapIdx_sub(s32 event_type) {
    s32* event_type_p = l_event_map_type_table;
    s32 res = -1;
    s32 i;

    for (i = 0; i < mEvMN_TYPE_NUM; i++) {
        if (*event_type_p == event_type) {
            res = i;
            break;
        }

        event_type_p++;
    }

    return res;
}

s32 mEvMN_GetMapIdx(s32 event_type) {
    s32 res = mEvMN_GetMapIdx_sub(event_type);

    if (res != -1 && l_event_set_table[res] == NULL) {
        res = -1;
    }

    return res;
}

s32 mEvMN_GetEventTypeMap(void) {
    s32* event_type_p = l_event_map_type_table;
    s32 res = -1;
    s32 i;

    for (i = 0; i < mEvMN_TYPE_NUM; i++) {
        if (mEv_check_status(*event_type_p, 1)) {
            res = *event_type_p;
            break;
        }

        event_type_p++;
    }

    return res;
}

s32 mEvMN_GetDataBaseIdx(u32 block_kind) {
    s32 res = 0;

    if (block_kind == mRF_BLOCKKIND_POOL) {
        res = mFI_GetPuleIdx();
    }

    return res;
}

u32 mEvMN_GetEventBlockKind(s32 map_type) {
    mEvMN_data_c* data_p = l_event_set_table[map_type];
    u32 block_kind = 0;

    if (data_p != NULL) {
        block_kind = data_p->block_kind;
    }

    return block_kind;
}

s32 mEvMN_GetJointAllNpcMax(s32 map_type) {
    mEvMN_data_c* data_p = l_event_set_table[map_type];
    s32 npc_max = 0;

    if (data_p != NULL) {
        npc_max = data_p->npc_max;
    }

    return npc_max;
}

s32 mEvMN_GetJointNpcMax(s32 map_type) {
    mEvMN_data_c* data_p = l_event_set_table[map_type];
    s32 normal_npc_max = 0;

    if (data_p != NULL) {
        normal_npc_max = data_p->normal_npc_max;
    }

    return normal_npc_max;
}

s32 mEvMN_GetEventSetUtInBlockMapIdx(s32* block_ux, s32* block_uz, s32 map_type, s32 idx) {
    mEvMN_data_c* data_p;
    mEvMN_actor_pos_c* pos_p;
    mEvMN_actor_info_c* info_p;
    s32 base_idx;
    s32 res;

    res = FALSE;
    if (map_type >= 0 && map_type < mEvMN_TYPE_NUM) {
        data_p = l_event_set_table[map_type];

        if (data_p != NULL) {
            base_idx = mEvMN_GetDataBaseIdx(data_p->block_kind);
            info_p = data_p->actor_info[base_idx];
            pos_p = &info_p->pos_table[idx];
            *block_ux = pos_p->ux;
            *block_uz = pos_p->uz;
            res = TRUE;
        }
    }

    return res;
}

s32 mEvMN_GetEventSetUtInBlock(u16* actor_name, s32* block_ux, s32* block_uz, s32 event_type,
                                      s32 idx) {
    mEvMN_data_c* data_p;
    mEvMN_actor_pos_c* pos_p;
    mEvMN_actor_info_c* info_p;
    s32 base_idx;
    s32 map_idx;
    s32 res;

    res = FALSE;
    map_idx = mEvMN_GetMapIdx(event_type);
    if (map_idx != -1) {
        data_p = l_event_set_table[map_idx];

        if (data_p != NULL) {
            base_idx = mEvMN_GetDataBaseIdx(data_p->block_kind);
            info_p = data_p->actor_info[base_idx];
            pos_p = &info_p->pos_table[idx];
            *actor_name = info_p->name_table[idx];
            *block_ux = pos_p->ux;
            *block_uz = pos_p->uz;
            res = TRUE;
        }
    }

    return res;
}

s32 mEvMN_CheckCanJointEvent(Anmmem_c* memory, PersonalID_c* pid) {
    s32 res = FALSE;

    if (mNpc_GetAnimalMemoryIdx(pid, memory, ANIMAL_MEMORY_NUM) != -1) {
        res = TRUE;
    }

    return res;
}

void mEvMN_GetNpcIdxRandom(u8* animal_idx, s32 max) {
    Animal_c* animal = common_data.save.animals;
    s32 idx;
    s32 count = 0;
    s32 animal_count = 0;
    u16 animal_bitfield = 0;
    s32 i;

    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (mNpc_CheckFreeAnimalPersonalID(&animal->id) == FALSE) {
            animal_bitfield |= 1 << i;
            animal_count++;
        }

        animal++;
    }

    animal_count -= max;
    animal -= ANIMAL_NUM_MAX;
    if (animal_count > 0 && mLd_PlayerManKindCheck() == FALSE) {
        for (i = 0; i < ANIMAL_NUM_MAX; i++) {
            if (((animal_bitfield >> i) & 1) == 1 &&
                mEvMN_CheckCanJointEvent(animal->memories, &common_data.privateInfo->playerId) == FALSE) {
                animal_bitfield &= ~(1 << i);
                animal_count--;

                if (animal_count <= 0) {
                    break;
                }
            }

            animal++;
        }
    }

    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (((animal_bitfield >> i) & 1) == 1) {
            count++;
        }
    }

    if (count < max) {
        max = count;
    }

    while (count > 0 && max > 0) {
        if (animal_bitfield == 0) {
            break;
        }

        idx = ((s32)(fqrand() * (count)));
        for (i = 0; i < ANIMAL_NUM_MAX; i++) {
            if (((animal_bitfield >> i) & 1) == 1) {
                if (idx <= 0) {
                    animal_bitfield &= ~(1 << i);
                    *animal_idx = (u8)i;
                    count--;
                    break;
                }

                idx--;
            }
        }

        if (i == ANIMAL_NUM_MAX) {
            break;
        }

        max--;
        animal_idx++;
    }
}

void mEvMN_GetNpcIdx(u8* animal_idx, s32 max, u8 type) {
    D_80105624_jp[type](animal_idx, max);
}

void mEvMN_GetNpcJointEv(u8* event_data, s32 event_type) {
    s32 idx;
    mEvMN_data_c* data_p;

    idx = mEvMN_GetMapIdx(event_type);
    if (idx != -1) {
        data_p = l_event_set_table[idx];

        if (data_p != NULL) {
            mEvMN_GetNpcIdx(event_data, data_p->normal_npc_max, data_p->get_npc_idx_type);
        }
    }
}

void mEvMN_ClearRemoveNpcJoint(u8* animal_idx, s32 max) {
    Animal_c* animal;
    s32 i;

    for (i = 0; i < max; i++) {
        if (*animal_idx != 0xFF && *animal_idx < ANIMAL_NUM_MAX) {
            animal = &common_data.save.animals[*animal_idx];

            if (mNpc_CheckFreeAnimalInfo(animal) == TRUE) {
                *animal_idx = 0xFF;
            }
        }

        animal_idx++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A5B00/func_8008256C_jp.s")

void mEvMN_SetNpcJointEv(u8* event_data, s32 event_type) {
    s32 idx = mEvMN_GetMapIdx(event_type);
    mEvMN_data_c* data_p;

    if (idx != -1) {
        data_p = l_event_set_table[idx];

        if (data_p != NULL) {
            mEvMN_ClearRemoveNpcJoint(event_data, data_p->normal_npc_max);
            mEvMN_SetNpcJointEvRandom(event_data, data_p->normal_npc_max);
        }
    }
}

NpcEvent* mEvMN_CheckEventNpcList(u16 npc_name) {
    NpcEvent* event_npc = common_data.npcEvent;
    NpcEvent* ret_npc = NULL;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (event_npc->use == TRUE && event_npc->npcId == npc_name) {
            ret_npc = event_npc;
        }

        event_npc++;
    }

    return ret_npc;
}

void mEvMN_GetFireWorksNpcName(u16* npc_name, s32 map_type, s32 animal_idx, s32 idx) {
    s32 max_npc = l_event_set_table[map_type]->normal_npc_max;

    if (idx >= 0 && idx < max_npc && map_type >= 0 && map_type < mEvMN_TYPE_NUM) {
        NpcEvent* event_npc = mEvMN_CheckEventNpcList(*npc_name);

        if (event_npc == NULL) {
            mEvMN_data_c* data_p = l_event_set_table[map_type];

            if (data_p != NULL) {
                s32 base_idx = mEvMN_GetDataBaseIdx(data_p->block_kind);
                mEvMN_actor_info_c* info_p = data_p->actor_info[base_idx];
                mEvMN_npc_data_c* npc_p;
                u16 spnpc_name = info_p->name_table[idx];
                u16 tex_name;
                u16 anm_name = *npc_name;
                u16 cloth_name;
                u16 check_bitfield;
                npc_p = data_p->npc_data;
                check_bitfield = npc_p->are_npc_flags;

                if (((check_bitfield >> idx) & 1) == 1) {
                    cloth_name = npc_p->cloth;
                    tex_name = anm_name;

                    if (cloth_name != 0 &&
                        mNpc_GetLooks2Sex(common_data.save.animals[animal_idx].id.looks) == NPC_SEX_MALE) {
                        cloth_name++;
                    }
                } else {
                    tex_name = spnpc_name;
                    cloth_name = 0;
                }

                mNpc_RegistEventNpc(spnpc_name, tex_name, anm_name, cloth_name);
                *npc_name = spnpc_name;
            }
        } else {
            *npc_name = event_npc->eventId;
        }
    }
}

void mEvMN_GetHalloweenNpcName(u16* npc_name, s32 map_type, s32 animal_idx, s32 idx) {
    NpcEvent* event_npc = mEvMN_CheckEventNpcList(*npc_name);

    if (event_npc == NULL) {
        s32 free_idx = mNpc_GetFreeEventNpcIdx();

        if (free_idx != -1) {
            u16 event_name = 0xD020 + free_idx;

            {
                u16 original_name = *npc_name;
                mNpc_RegistEventNpc(event_name, event_name, original_name, 0);
            }
            *npc_name = event_name;
        }
    } else {
        *npc_name = event_npc->eventId;
    }
}

void mEvMN_GetEventNpcName(u16* npc_name, s32 event_type, s32 animal_idx, s32 idx) {
    s32 map_type = mEvMN_GetMapIdx_sub(event_type);
    if (map_type != -1) {
        D_80105628_jp[map_type](npc_name, map_type, animal_idx, idx);
    }
}

s32 mEvMN_GetNpcIdxListJointEvent(u8** npc_idx_pp, s32* npc_max_p) {
    u8* event_save_p;
    s32 event_type;
    s32 map_type;
    s32 res;

    res = FALSE;
    *npc_idx_pp = NULL;
    *npc_max_p = 0;
    event_type = mEvMN_GetEventTypeMap();

    if (event_type != -1) {
        map_type = mEvMN_GetMapIdx(event_type);

        if (map_type != -1) {
            event_save_p = (u8*)mEv_get_save_area(event_type, 15);

            if (event_save_p != NULL) {
                *npc_max_p = mEvMN_GetJointNpcMax(map_type);
                *npc_idx_pp = event_save_p;
                res = TRUE;
            }
        }
    }

    return res;
}

s32 mEvNM_CheckJointEvent(u16 npc_name) {
    u8* animal_idx_p;
    s32 npc_max;
    s32 animal_idx;
    s32 res;
    s32 i;

    res = FALSE;

    if (((npc_name & 0xF000) >> 12) == 0xE &&
        mEvMN_GetNpcIdxListJointEvent(&animal_idx_p, &npc_max) == TRUE && animal_idx_p != NULL) {
        animal_idx = mNpc_SearchAnimalinfo(common_data.save.animals, npc_name, ANIMAL_NUM_MAX);

        if (animal_idx != -1) {
            for (i = 0; i < npc_max; i++) {
                if (*animal_idx_p != 0xFF && *animal_idx_p == (u8)animal_idx) {
                    res = TRUE;
                    break;
                }

                animal_idx_p++;
            }
        }
    }

    return res;
}

s32 mEvMN_GetJointEventRandomNpc(u16* npc_name_p) {
    Animal_c* animal;
    u8* animal_idx_p;
    s32 npc_max;
    s32 sel_npc_idx;
    s32 sel_idx;
    s32 res;

    res = FALSE;
    if (mEvMN_GetNpcIdxListJointEvent(&animal_idx_p, &npc_max) == TRUE) {
        sel_idx = ((s32)(fqrand() * (npc_max)));
        sel_npc_idx = animal_idx_p[sel_idx];
        animal = &common_data.save.animals[sel_npc_idx];
        *npc_name_p = animal->id.npcId;
        res = TRUE;
    }

    return res;
}

s32 mEvMN_CheckLapPlayer(s32 block_ux, s32 block_uz) {
    s32 event_type;
    s32 map_type;
    s32 npc_max;
    u16 name;
    s32 ux;
    s32 uz;
    s32 res;
    s32 i;
    s32 j;
    s32 k;

    event_type = mEvMN_GetEventTypeMap();
    if (event_type != -1) {
        map_type = mEvMN_GetMapIdx(event_type);
        if (map_type != -1) {
            npc_max = mEvMN_GetJointAllNpcMax(map_type);
            if (npc_max > 0) {
                for (i = 0; i < npc_max; i++) {
                    mEvMN_GetEventSetUtInBlock(&name, &ux, &uz, event_type, i);

                    if (((name & 0xF000) >> 12) == 5) {
                        res = func_8008D574_jp(block_ux, block_uz, name, ux, uz);
                        if (res == TRUE) {
                            return 2;
                        }
                    } else {
                        for (j = -1; j < 2; j++) {
                            for (k = -1; k < 2; k++) {
                                if (block_ux == ux + k && block_uz == uz + j) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}
