#include "ac_event_manager.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_event.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "m_handbill.h"
#include "m_string.h"
#include "m_all_grow.h"
#include "libc64/qrand.h"
#include "m_npc.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct EventManagerUnit {
    s32 coord0;
    s32 coord1;
} EventManagerUnit;

typedef struct EventManagerPlace {
    EventManagerUnit block;
    EventManagerUnit unit;
    u16 actorName;
    u16 flags;
} EventManagerPlace;

extern EventManagerPlace* func_80080D68_jp(s32, u8);
extern void func_80080F0C_jp(s32, u8);
extern s32 func_8008D3A4_jp(u16, s32, s32, s32, s32, s32);

typedef struct EventManagerControl {
    s32 type;
    u8 unk_04[0x18 - 4];
    s32 forwardZ;
    s32 forwardX;
} EventManagerControl;

extern s32 func_80080040_jp(s32);
extern void func_80080000_jp(s32);
extern void func_8007D2B8_jp(s32);
extern void func_8008172C_jp(void);
extern s32 func_8095D1E0_jp(EventManagerControl*, u8);
extern void func_8007FFC4_jp(s32);
extern void func_8007D25C_jp(s32);

void aEvMgr_ct(Actor* thisx, Game_Play* game_play);
void aEvMgr_dt(Actor* thisx, Game_Play* game_play);
void aEvMgr_move(Actor* thisx, Game_Play* game_play);
void aEvMgr_draw(Actor* thisx, Game_Play* game_play);
void aEvMgr_save(Actor* thisx, Game_Play* game_play);

extern s32 D_80961C04_jp[];
extern EventManagerPlace D_80961F30_jp;
extern EventManagerUnit D_80961F38_jp;
extern s32 func_8095D608_jp(Event_Manager*, EventManagerControl*, u16, u8);
extern s32 func_8095D524_jp(Event_Manager*, EventManagerControl*, u16, u8);
extern s32 func_8095EC24_jp(Event_Manager*, s32, s32, s32);
extern void func_8095B9CC_jp(s32, u8, u8);
extern void func_8095BB80_jp(lbRTC_time_c* time);

#if 0
ActorProfile Event_Manager_Profile = {
    /* */ ACTOR_EVENT_MANAGER,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Event_Manager),
    /* */ aEvMgr_ct,
    /* */ aEvMgr_dt,
    /* */ aEvMgr_move,
    /* */ aEvMgr_draw,
    /* */ aEvMgr_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095B8B0_jp.s")

void func_8095B96C_jp(Game_Play* game_play UNUSED, Event_Manager* manager) {
    extern s32 func_8095B8B0_jp(s32*, s32*);
    EventManagerPlayerBlock* playerBlock = &manager->playerBlock;
    s32 bx;
    s32 bz;

    playerBlock->lastBx = playerBlock->bx;
    playerBlock->lastBz = playerBlock->bz;
    if (func_8095B8B0_jp(&bx, &bz) == TRUE) {
        playerBlock->bx = bx;
        playerBlock->bz = bz;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095B9CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095BA60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095BB80_jp.s")

void func_8095BBFC_jp(lbRTC_time_c* time) {
    s32 idx = (s32)(fqrand() * 3.0f);

    func_8095BB80_jp(time);
    func_8095B9CC_jp(D_80961C04_jp[idx], 0x36, 3);
}

void func_8095BC60_jp(EventManagerFieldInfo* fieldInfo) {
    s32 unusedStack[1]; /* Original IDO stack layout. */
    s32 capacity;
    u8 reservationCount;

    fieldInfo->bxMax = mFI_GetBlockXMax();
    fieldInfo->bzMax = mFI_GetBlockZMax();
    capacity = fieldInfo->bxMax * fieldInfo->bzMax;
    fieldInfo->reservations = zelda_malloc(capacity * sizeof(Anmhome_c));
    reservationCount = 0;
    mNpc_MakeReservedListAfterFieldct(fieldInfo->reservations, capacity, &reservationCount,
                                    fieldInfo->bxMax, fieldInfo->bzMax);
    fieldInfo->reservationCount = reservationCount;
}

void aEvMgr_move(Actor* thisx, Game_Play* game_play) {
    extern void func_8095B96C_jp(Game_Play*, Event_Manager*);
    extern void func_8007D9C8_jp(void);
    extern void func_809618A4_jp(Actor*);
    Event_Manager* manager = (Event_Manager*)thisx;

    func_8095B96C_jp(game_play, manager);
    func_8007D9C8_jp();
    func_809618A4_jp(thisx);
}

void aEvMgr_draw(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void func_8095BD28_jp(Event_Manager* manager) {
    manager->playerBlock.bx = 0;
    manager->playerBlock.bz = 0;
    manager->playerBlock.lastBx = 0;
    manager->playerBlock.lastBz = 0;
}

void aEvMgr_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_8095BC60_jp(EventManagerFieldInfo*);
    extern void func_80961768_jp(Actor*);
    Event_Manager* manager = (Event_Manager*)thisx;

    func_8095BD28_jp(manager);
    func_8095BC60_jp(&manager->fieldInfo);
    func_80961768_jp(thisx);
}

void aEvMgr_dt(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/aEvMgr_save.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095BDE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C09C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C264_jp.s")

s32 func_8095C2C0_jp(void) {
    *(u32*)(common_data.save.eventSaveInfo.unk00 + 0xC) = 0;
    *(u16*)(common_data.save.eventSaveInfo.unk00 + 0x10) = 0;
    return 1;
}

s32 func_8095C2DC_jp(void) {
    *(u32*)(common_data.save.eventSaveInfo.unk00 + 0xC) = 0;
    return 1;
}

s32 func_8095C2F0_jp(void) {
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C2FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C37C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C4A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C6C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C994_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095CC88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095CD98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095CF90_jp.s")

s32 func_8095D1E0_jp(EventManagerControl* control, u8 id) {
    EventManagerPlace* place;

    if (mFI_CheckFieldData() != TRUE) {
        return FALSE;
    }

    place = func_80080D68_jp(control->type, id);
    if (place != NULL) {
        if (!func_8008D3A4_jp(place->actorName, place->block.coord1, place->block.coord0, place->unit.coord1, place->unit.coord0, 1)) {
            mEv_set_status(control->type, 0x20);
            return FALSE;
        }
        func_80080F0C_jp(control->type, id);
    }
    return TRUE;
}

void func_8095D280_jp(Event_Manager* manager, u32 blockKind) {
    extern void func_800B62B0_jp(s32, s32);

    if (!(mFI_GetFieldId() & 0xF000)) {
        switch (blockKind) {
            case 0x8000:
                func_800B62B0_jp(manager->reserved8000.x, manager->reserved8000.z);
                break;
            case 4:
                func_800B62B0_jp(manager->reserved4.x, manager->reserved4.z);
                break;
            case 0x20:
                func_800B62B0_jp(manager->reserved20.x, manager->reserved20.z);
                break;
            case 1:
                func_800B62B0_jp(manager->reserved1.x, manager->reserved1.z);
                break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095D324_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095D524_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095D608_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095D6F4_jp.s")

EventManagerPlace* func_8095D818_jp(Event_Manager* manager UNUSED, EventManagerControl* control, EventManagerPlace* origin, EventManagerUnit* unit, u16 actorName, u8 id) {
    extern EventManagerPlace* func_80080C68_jp(s32, u8);
    extern s32 func_8095C4A8_jp(s32*, s32*, s32, s32);
    EventManagerPlace placeData;
    EventManagerPlace* place;

    if (mFI_GetFieldId() & 0xF000) {
        return NULL;
    }

    place = func_80080D68_jp(control->type, id);
    if (place == NULL) {
        placeData.flags = 2;
        placeData.actorName = actorName;
        placeData.block = origin->block;
        placeData.unit = *unit;
        if (!mNpc_CheckNpcSet(placeData.block.coord1, placeData.block.coord0,
                              placeData.unit.coord1, placeData.unit.coord0) &&
            !func_8095C4A8_jp(&placeData.unit.coord1, &placeData.unit.coord0,
                              placeData.block.coord1, placeData.block.coord0)) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        place = func_80080C68_jp(control->type, id);
        if (place == NULL) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        memcpy(place, &placeData, sizeof(placeData));
    }

    return place;
}

EventManagerPlace* func_8095D940_jp(Event_Manager* manager UNUSED, EventManagerControl* control, EventManagerPlace* origin, EventManagerUnit* unit, u16 actorName, u8 id) {
    extern EventManagerPlace* func_80080C68_jp(s32, u8);
    EventManagerPlace placeData;
    EventManagerPlace* place;

    if (mFI_GetFieldId() & 0xF000) {
        return NULL;
    }

    place = func_80080D68_jp(control->type, id);
    if (place == NULL) {
        placeData.flags = 2;
        placeData.actorName = actorName;
        placeData.block = origin->block;
        placeData.unit = *unit;
        place = func_80080C68_jp(control->type, id);
        if (place == NULL) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        memcpy(place, &placeData, sizeof(placeData));
    }

    return place;
}

s32 func_8095DA20_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED, s16 actorId) {
    Game_Play* play;

    if (mFI_GetFieldId() & 0xF000) {
        return FALSE;
    }
    play = (Game_Play*)gamePT;
    if (Actor_info_make_actor(&play->actorInfo, play, actorId, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                              -1, -1, -1, 0, -1, -1, -1) == NULL) {
        return FALSE;
    }
    return TRUE;
}

EventManagerPlace* func_8095DAD4_jp(Event_Manager* manager, EventManagerControl* control, s32 mapType, u32 blockKind, u8 id) {
    extern EventManagerPlace* func_80080C68_jp(s32, u8);
    extern s32 func_800820B0_jp(u16*, s32*, s32*, s32, s32);
    EventManagerPlace placeData;
    EventManagerPlace* place;

    if (mFI_GetFieldId() & 0xF000) {
        return NULL;
    }
    place = func_80080D68_jp(control->type, id);
    if (place == NULL) {
        placeData.flags = 1;
        switch (blockKind) {
            case 0x8000:
                placeData.block.coord1 = manager->reserved8000.x;
                placeData.block.coord0 = manager->reserved8000.z;
                break;
            case 0x20:
                placeData.block.coord1 = manager->reserved20.x;
                placeData.block.coord0 = manager->reserved20.z;
                break;
            case 0x4:
                placeData.block.coord1 = manager->reserved4.x;
                placeData.block.coord0 = manager->reserved4.z;
                break;
            case 0x1:
                placeData.block.coord1 = manager->reserved1.x;
                placeData.block.coord0 = manager->reserved1.z;
                break;
            default:
                if (!mFI_BlockKind2BkNum(&placeData.block.coord1, &placeData.block.coord0, blockKind)) {
                    mEv_set_status(control->type, 0x20);
                    return NULL;
                }
                break;
        }
        if (!func_800820B0_jp(&placeData.actorName, &placeData.unit.coord1, &placeData.unit.coord0,
                             control->type, mapType)) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        place = func_80080C68_jp(control->type, id);
        if (place == NULL) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        memcpy(place, &placeData, sizeof(placeData));
    }
    return place;
}

EventManagerPlace* func_8095DC64_jp(Event_Manager* manager, EventManagerControl* control, s32 mapType, u32 blockKind, u8 id) {
    extern EventManagerPlace* func_80080C68_jp(s32, u8);
    extern s32 func_800820B0_jp(u16*, s32*, s32*, s32, s32);
    EventManagerPlace placeData;
    EventManagerPlace* place;

    if (mFI_GetFieldId() & 0xF000) {
        return NULL;
    }
    place = func_80080D68_jp(control->type, id);
    if (place == NULL) {
        switch (blockKind) {
            case 0x8000:
                placeData.block.coord1 = manager->reserved8000.x;
                placeData.block.coord0 = manager->reserved8000.z;
                break;
            case 0x4:
                placeData.block.coord1 = manager->reserved4.x;
                placeData.block.coord0 = manager->reserved4.z;
                break;
            default:
                if (!mFI_BlockKind2BkNum(&placeData.block.coord1, &placeData.block.coord0, blockKind)) {
                    mEv_set_status(control->type, 0x20);
                    return NULL;
                }
                break;
        }
        if (!func_800820B0_jp(&placeData.actorName, &placeData.unit.coord1, &placeData.unit.coord0,
                             control->type, mapType)) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        place = func_80080C68_jp(control->type, id);
        if (place == NULL) {
            mEv_set_status(control->type, 0x20);
            return NULL;
        }
        memcpy(place, &placeData, sizeof(placeData));
    }
    if (!func_8008D3A4_jp(place->actorName, place->block.coord1, place->block.coord0,
                         place->unit.coord1, place->unit.coord0, 0)) {
        mEv_set_status(control->type, 0x20);
        return NULL;
    }
    return place;
}

s32 func_8095DDE8_jp(Event_Manager* manager, EventManagerControl* control, u8 id) {
    extern s32 func_8095B8B0_jp(s32*, s32*);
    extern void func_8095CC88_jp(EventManagerPlace*);
    extern s32 func_8008D884_jp(s32, s32, s32, s32);
    extern s32 func_8095C6C8_jp(Event_Manager*, EventManagerControl*, EventManagerPlace*, EventManagerUnit*, s32);
    extern s32 B_809623D4_jp;
    EventManagerPlace selected;
    EventManagerPlace* place;

    if (!(mFI_GetFieldId() & 0xF000)) {
        place = func_80080D68_jp(control->type, (u8)id);
        if (place != NULL) {
            if (manager->nextBlockX == place->block.coord1 && manager->nextBlockZ == place->block.coord0) {
                return -1;
            }
            if (!func_8095B8B0_jp(&control->forwardX, &control->forwardZ)) {
                return -1;
            }
            if (control->forwardX != place->block.coord1 || control->forwardZ != place->block.coord0) {
                return -1;
            }
            if (!mNpc_CheckNpcSet(place->block.coord1, place->block.coord0, place->unit.coord1, place->unit.coord0) ||
                func_8008D884_jp(place->block.coord1, place->block.coord0, place->unit.coord1, place->unit.coord0)) {
                memcpy(&selected, place, sizeof(selected));
                if (!mNpc_GetMakeUtNuminBlock(&selected.unit.coord1, &selected.unit.coord0, place->block.coord1, place->block.coord0)) {
                    if (func_8095C6C8_jp(manager, control, place, &place->unit, control->type + B_809623D4_jp + id)) {
                        memcpy(place, &selected, sizeof(selected));
                    } else {
                        mEv_set_status(control->type, 0x20);
                        return 0;
                    }
                }
                memcpy(place, &selected, sizeof(selected));
            }
            func_8095CC88_jp(place);
            if (common_data.clip.unk_040->setupActor_proc((Game_Play*)gamePT, place->actorName, -1, -1, -1,
                                                        place->block.coord1, place->block.coord0,
                                                        place->unit.coord1, place->unit.coord0) == FALSE) {
                return 0;
            }
            return (s32)place;
        }
    }
    return -1;
}

s32 func_8095DFF0_jp(Event_Manager* manager, EventManagerControl* control, u8 id) {
    extern s32 func_8095B8B0_jp(s32*, s32*);
    extern void func_8095CC88_jp(EventManagerPlace*);
    EventManagerPlace* place;

    if (!(mFI_GetFieldId() & 0xF000)) {
        place = func_80080D68_jp(control->type, (u8)id);
        if (place != NULL) {
            if (manager->nextBlockX == place->block.coord1 && manager->nextBlockZ == place->block.coord0) {
                return -1;
            }
            if (!func_8095B8B0_jp(&control->forwardX, &control->forwardZ)) {
                return -1;
            }
            if (control->forwardX != place->block.coord1 || control->forwardZ != place->block.coord0) {
                return -1;
            }
            func_8095CC88_jp(place);
            if (common_data.clip.unk_040->setupActor_proc((Game_Play*)gamePT, place->actorName, -1, -1, -1,
                                                        place->block.coord1, place->block.coord0,
                                                        place->unit.coord1, place->unit.coord0) == FALSE) {
                return 0;
            }
            return (s32)place;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095E130_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095E2A4_jp.s")

void func_8095E404_jp(s32 effect) {
    Actor* player = get_player_actor_withoutCheck(gamePT);

    if (!(mFI_GetFieldId() & 0xF000)) {
        common_data.clip.unk_090->unk_00(effect, player->world.pos, 3, 0, gamePT, 0xFFFF, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095E49C_jp.s")

void func_8095E4CC_jp(s_xyz* out, s32 bx, s32 bz, s32 ux, s32 uz) {
    xyz_t pos;

    mFI_BkandUtNum2CenterWpos(&pos, bx, bz, ux, uz);
    out->x = (s16)pos.x;
    out->y = (s16)pos.y;
    out->z = (s16)pos.z;
}

s32 func_8095E534_jp(s32 bx, s32 bz, s32 ux, s32 uz) {
    extern s32 func_8008D884_jp(s32, s32, s32, s32);

    if (func_8008D884_jp(bx, bz, ux, uz)) {
        return TRUE;
    }
    if (bx == 3 && bz == 1 && ux == 7 && uz == 7) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8095E5B4_jp(s32 bx, s32 bz, s32 ux, s32 uz) {
    extern s32 func_80082E40_jp(s32, s32);
    extern s32 func_8095E534_jp(s32, s32, s32, s32);

    if (func_80082E40_jp(ux, uz)) {
        return TRUE;
    }
    if (func_8095E534_jp(bx, bz, ux, uz)) {
        return TRUE;
    }
    if (!mNpc_CheckNpcSet(bx, bz, ux, uz)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095E63C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095EC24_jp.s")

s32 func_8095EDE4_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    if (mEv_check_status(control->type, 2)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8095EE1C_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095D608_jp(Event_Manager*, EventManagerControl*, u16, u8);
    s32 result = 2;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }

    if (result != 0) {
        func_8095D608_jp(manager, control, 0xD000, 0x51);
        func_8007D25C_jp(3);
    }
    return result;
}

s32 func_8095EE90_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0x3);
    func_8008172C_jp();
    return result;
}

s32 func_8095EEF0_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095EF30_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095E130_jp(Event_Manager*, EventManagerControl*, s32);

    if (mEv_check_status(control->type, 0x40) && func_8095E130_jp(manager, control, 81)) {
        mEv_clear_status(control->type, 0x40);
        return TRUE;
    }
    return FALSE;
}

s32 func_8095EF94_jp(Event_Manager* manager, EventManagerControl* control) {
    extern EventManagerPlace* func_8095D324_jp(Event_Manager*, EventManagerControl*, u16, u8);
    extern EventManagerPlace* func_8095D940_jp(Event_Manager*, EventManagerControl*, EventManagerPlace*, EventManagerUnit*, u16, u8);
    s32 result = 2;
    EventManagerUnit unit;
    EventManagerPlace* place = func_8095D324_jp(manager, control, 0x5826, 0x51);

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }

    if (result != 0) {
        if (place != NULL) {
            unit.coord1 = place->unit.coord1;
            unit.coord0 = place->unit.coord0 + 2;
            func_8095D940_jp(manager, control, place, &unit, 0xD001, TRUE);
        }
        func_8007D25C_jp(2);
    }
    return result;
}

s32 func_8095F054_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0x2);
    func_8008172C_jp();
    func_8095D1E0_jp(control, 0x51);
    return result;
}

s32 func_8095F0C0_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x1);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095F100_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_8095F114_jp(Event_Manager* manager, EventManagerControl* control) {
    extern EventManagerPlace* func_8095D324_jp(Event_Manager*, EventManagerControl*, u16, u8);
    extern EventManagerPlace* func_8095D818_jp(Event_Manager*, EventManagerControl*, EventManagerPlace*, EventManagerUnit*, u16, u8);
    s32 result = 2;
    EventManagerUnit unit;
    EventManagerPlace* place = func_8095D324_jp(manager, control, 0x5828, 0x51);

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }

    if (result != 0) {
        if (place != NULL) {
            unit.coord1 = place->unit.coord1;
            unit.coord0 = place->unit.coord0 + 2;
            func_8095D818_jp(manager, control, place, &unit, 0xD002, TRUE);
        }
        func_8007D25C_jp(1);
    }
    return result;
}

s32 func_8095F1D4_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0x1);
    func_8008172C_jp();
    func_8095D1E0_jp(control, 0x51);
    return result;
}

s32 func_8095F240_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x1);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095F280_jp.s")

s32 func_8095F330_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }
    if (result != 0) {
        func_8095D608_jp(manager, control, 0xD006, 0x51);
        func_8007D25C_jp(4);
    }
    return result;
}

s32 func_8095F3A4_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0x4);
    func_8008172C_jp();
    return result;
}

s32 func_8095F404_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095F444_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095E130_jp(Event_Manager*, EventManagerControl*, s32);

    if (mEv_check_status(control->type, 0x40) && func_8095E130_jp(manager, control, 81)) {
        mEv_clear_status(control->type, 0x40);
        return TRUE;
    }
    return FALSE;
}

s32 func_8095F4A8_jp(Event_Manager* manager, EventManagerControl* control) {
    extern EventManagerPlace* func_8095D324_jp(Event_Manager*, EventManagerControl*, u16, u8);
    s32 result;

    func_8095D324_jp(manager, control, 0x5827, 0x51);
    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    } else {
        result = 2;
    }

    func_8007D25C_jp(5);
    return result;
}

s32 func_8095F50C_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0x5);
    func_8008172C_jp();
    func_8095D1E0_jp(control, 0x51);
    return result;
}

s32 func_8095F578_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_8095F58C_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_8095F5A0_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_8095F5B4_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    } else {
        result = 2;
    }

    func_8007D25C_jp(0);
    return result;
}

s32 func_8095F60C_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    func_8007D2B8_jp(0);
    func_8008172C_jp();
    return result;
}

s32 func_8095F66C_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_8095F680_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }
    if (result != 0) {
        func_8095D940_jp(manager, control, &D_80961F30_jp, &D_80961F38_jp, 0xD05D, 0x51);
    }
    return result;
}

s32 func_8095F708_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 func_8095F758_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result;

    if (common_data.unk_107E4 != 0) {
        return 3;
    }

    result = func_8095DFF0_jp(manager, control, 0x51);
    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095F7B8_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }
    if (result != 0 && mAGrw_CheckKabuPeddler()) {
        func_8095D608_jp(manager, control, 0xD007, 0x51);
    }
    return result;
}

s32 func_8095F834_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 func_8095F884_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095F8C4_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095E130_jp(Event_Manager*, EventManagerControl*, s32);

    if (mEv_check_status(control->type, 0x40) && func_8095E130_jp(manager, control, 81)) {
        mEv_clear_status(control->type, 0x40);
        return TRUE;
    }
    return FALSE;
}

s32 func_8095F928_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    }
    if (result != 0) {
        func_8095D524_jp(manager, control, 0xD064, 0x51);
    }
    return result;
}

s32 func_8095F998_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 func_8095F9E8_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095FA28_jp.s")

s32 func_8095FABC_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

s32 func_8095FB30_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095FB70_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095E130_jp(Event_Manager*, EventManagerControl*, s32);

    if (mEv_check_status(control->type, 0x40) && func_8095E130_jp(manager, control, 81)) {
        mEv_clear_status(control->type, 0x40);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095FBD4_jp.s")

s32 func_8095FC68_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

s32 func_8095FCDC_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x51);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

s32 func_8095FD1C_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095E130_jp(Event_Manager*, EventManagerControl*, s32);

    if (mEv_check_status(control->type, 0x40) && func_8095E130_jp(manager, control, 81)) {
        mEv_clear_status(control->type, 0x40);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095FD80_jp.s")

s32 func_8095FE70_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D1E0_jp(control, 6);
    }
    return result;
}

s32 func_8095FEFC_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DDE8_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DDE8_jp(manager, control, 0x5);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095FF3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8096002C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809600C0_jp.s")

extern void func_8095E49C_jp(s32 eventType);

s32 func_809601AC_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D1E0_jp(control, 6);
        func_8095E49C_jp(0x2B);
    }
    return result;
}

s32 func_80960240_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x5);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960280_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960370_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960404_jp.s")

s32 func_809604F4_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D1E0_jp(control, 5);
    }
    return result;
}

s32 func_80960580_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x4);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809605C0_jp.s")

s32 func_809606B0_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 func_80960700_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x4);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960740_jp.s")

s32 func_80960808_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960858_jp.s")

s32 func_80960978_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809609C8_jp.s")

s32 func_80960AB4_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960B28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960C28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960CCC_jp.s")

s32 func_80960D50_jp(Event_Manager* manager, EventManagerControl* control) {
    extern EventManagerPlace* func_8095D324_jp(Event_Manager*, EventManagerControl*, u16, u8);
    s32 result;

    if (!func_80080040_jp(control->type)) {
        func_8007FFC4_jp(control->type);
        result = 1;
    } else {
        result = 2;
    }

    if (result) {
        func_8095D324_jp(manager, control, 0x5829, 0x51);
    }
    return result;
}

s32 func_80960DBC_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }
    func_8095D1E0_jp(control, 0x51);
    return result;
}

s32 func_80960E18_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

s32 func_80960E2C_jp(Event_Manager* manager UNUSED, EventManagerControl* control UNUSED) {
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80960E40_jp.s")

s32 func_80960F38_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 9, 0)) {
            func_80080000_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D1E0_jp(control, 6);
    }
    return result;
}

s32 func_80960FC4_jp(Event_Manager* manager, EventManagerControl* control) {
    extern s32 func_8095DFF0_jp(Event_Manager*, EventManagerControl*, u8);
    s32 result = func_8095DFF0_jp(manager, control, 0x5);

    if (result == -1) {
        return 2;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961004_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961100_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961274_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809612B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961380_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961768_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809618A4_jp.s")
