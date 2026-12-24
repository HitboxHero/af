#include "ac_my_indoor.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void My_Indoor_Actor_ct(Actor* thisx, Game_Play* game_play);
void My_Indoor_Actor_dt(Actor* thisx, Game_Play* game_play);
void My_Indoor_Actor_move(Actor* thisx, Game_Play* game_play);
void My_Indoor_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"

#include "segment_symbols.h"
#include "m_std_dma.h"
#include "macros.h"

typedef struct RoomModelResource {
    uintptr_t segmentStart;
    uintptr_t segmentEnd;
    RomOffset romStart;
    RomOffset romEnd;
    Gfx* floorDisplayList;
    Gfx* wallDisplayList;
    Gfx* wallExtraDisplayList;
} RoomModelResource;

extern RoomModelResource* D_80952804_jp[];
#define FLOOR_BANK_SIZE ((size_t)0x2020)
#define WALL_BANK_SIZE ((size_t)0x1020)

extern void func_8095205C_jp(Actor*, Game_Play*);
extern void func_80952254_jp(Actor*, Game_Play*);
s32 func_80951A70_jp(s32 playerNo);
void func_80951A9C_jp(Actor* thisx, Game_Play* play);
void func_80951BC4_jp(Actor* thisx, s16 idx, s16 bank);
void func_80951CDC_jp(Actor* thisx, s16 idx, s16 bank);
void func_80951DF4_jp(Actor* thisx);
void func_80951E64_jp(Actor* thisx, Game_Play* play);
void func_80951EBC_jp(Actor* thisx, s32 clear);
void func_80951F14_jp(Actor* thisx, Game_Play* play);
u16 func_8095267C_jp(u16 item);
u16 func_809526D4_jp(u16 item);
void func_8095272C_jp(void);
void func_80952754_jp(void);
void func_80952444_jp(Actor* thisx, Game_Play* play);
void func_8095253C_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile My_Indoor_Profile = {
    /* */ ACTOR_MY_INDOOR,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(My_Indoor),
    /* */ My_Indoor_Actor_ct,
    /* */ My_Indoor_Actor_dt,
    /* */ My_Indoor_Actor_move,
    /* */ My_Indoor_Actor_draw,
    /* */ NULL,
};
#endif

s32 func_80951A70_jp(s32 playerNo) {
    if (common_data.unk_10001 == TRUE) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Indoor/ac_my_indoor/func_80951A9C_jp.s")

/* GameCube counterpart: aMI_CopyFloorTexture (N64 texture banks differ). */
void func_80951BC4_jp(Actor* thisx, s16 textureIdx, s16 bank) {
    s32 i;
    void** vramPtr = ((My_Indoor*)thisx)->floorData;

    if (bank == 2) {
        for (i = 0; i < 2; i++) {
            if (vramPtr[i] != NULL) {
                DmaMgr_RequestSyncDebug(vramPtr[i], SEGMENT_ROM_START(object_017A1000) + (textureIdx * FLOOR_BANK_SIZE), FLOOR_BANK_SIZE, "../ac_my_indoor.c", 364);
            }
        }
    } else if (vramPtr[bank] != NULL) {
        DmaMgr_RequestSyncDebug(vramPtr[bank], SEGMENT_ROM_START(object_017A1000) + (textureIdx * FLOOR_BANK_SIZE), FLOOR_BANK_SIZE, "../ac_my_indoor.c", 372);
    }
}

/* GameCube counterpart: aMI_CopyWallTexture (N64 texture banks differ). */
void func_80951CDC_jp(Actor* thisx, s16 textureIdx, s16 bank) {
    s32 i;
    void** vramPtr = ((My_Indoor*)thisx)->wallData;

    if (bank == 2) {
        for (i = 0; i < 2; i++) {
            if (vramPtr[i] != NULL) {
                DmaMgr_RequestSyncDebug(vramPtr[i], SEGMENT_ROM_START(object_0182A000) + (textureIdx * WALL_BANK_SIZE), WALL_BANK_SIZE, "../ac_my_indoor.c", 404);
            }
        }
    } else if (vramPtr[bank] != NULL) {
        DmaMgr_RequestSyncDebug(vramPtr[bank], SEGMENT_ROM_START(object_0182A000) + (textureIdx * WALL_BANK_SIZE), WALL_BANK_SIZE, "../ac_my_indoor.c", 416);
    }
}

void func_80951DF4_jp(Actor* thisx) {
    My_Indoor* this = (My_Indoor*)thisx;
    RoomModelResource* model = D_80952804_jp[this->roomKind];

    if (this->modelData != NULL) {
        RomOffset start = model->romStart;
        size_t size = model->romEnd - start;
        DmaMgr_RequestSyncDebug(this->modelData, start, ALIGN8(size), "../ac_my_indoor.c", 0x1BA);
    }
}

/* Reload the room model and both texture banks; keep the floor sound index in sync. */
void func_80951E64_jp(Actor* thisx, Game_Play* play) {
    My_Indoor* room = (My_Indoor*)thisx;
    func_80951DF4_jp(thisx);
    func_80951CDC_jp(thisx, room->wallIdx, 2);
    func_80951BC4_jp(thisx, room->floorIdx, 2);
    common_data.floorIdx = room->floorIdx;
}

void func_80951EBC_jp(Actor* thisx, s32 clear) {
    My_Indoor* room = (My_Indoor*)thisx;
    if (clear) {
        common_data.clip.unk_09C = NULL;
    } else {
        Clip_unk_09C* clip = &room->clip;
        common_data.clip.unk_09C = clip;
        clip->actor = thisx;
        clip->changeWall = func_809526D4_jp;
        clip->changeFloor = func_8095267C_jp;
        clip->unk_C = func_80952754_jp;
        clip->restoreDefaults = func_8095272C_jp;
    }
}

void func_80951F14_jp(Actor* thisx, Game_Play* play) {
    My_Indoor* room = (My_Indoor*)thisx;
    u16 fieldId = mFI_GetFieldId();
    s32 house = 0;
    if ((fieldId & 0xF000) == 0x6000) {
        house = fieldId - 0x6000;
    }
    switch (common_data.save.sceneNo) {
        case 0x14:
            room->roomKind = 0;
            break;
        case 0x15:
            room->roomKind = 1;
            break;
        case 0x16:
            room->roomKind = 2;
            break;
    }
    room->floorIdx = common_data.save.homes[house].roomId;
    room->wallIdx = common_data.save.homes[house].wallIdx;
    room->floorBank = 0;
    room->wallBank = 0;
    room->modelData = NULL;
    room->floorData[0] = NULL;
    room->floorData[1] = NULL;
    room->wallData[0] = NULL;
    room->wallData[1] = NULL;
}

void My_Indoor_Actor_ct(Actor* thisx, Game_Play* play) {
    func_80951F14_jp(thisx, play);
    func_80951A9C_jp(thisx, play);
    func_80951E64_jp(thisx, play);
    func_80951EBC_jp(thisx, FALSE);
}

void My_Indoor_Actor_dt(Actor* thisx, Game_Play* play) {
    func_80951EBC_jp(thisx, TRUE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Indoor/ac_my_indoor/func_8095205C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Indoor/ac_my_indoor/func_80952254_jp.s")

void My_Indoor_Actor_draw(Actor* thisx, Game_Play* play) {
    My_Indoor* room = (My_Indoor*)thisx;
    if (room->modelData != NULL) {
        func_80952254_jp(thisx, play);
        func_8095205C_jp(thisx, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Indoor/ac_my_indoor/func_80952444_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Indoor/ac_my_indoor/func_8095253C_jp.s")

void My_Indoor_Actor_move(Actor* thisx, Game_Play* play) {
    func_80952444_jp(thisx, play);
    func_8095253C_jp(thisx, play);
}

/* Queue a carpet change and return the previous carpet item, or zero if busy. */
u16 func_8095267C_jp(u16 item) {
    if (common_data.clip.unk_09C != NULL) {
        My_Indoor* room = (My_Indoor*)common_data.clip.unk_09C->actor;
        if (room != NULL && room->floorPending == 0) {
            u16 previous = room->floorIdx + 0x2600;
            room->floorPending = TRUE;
            room->floorItem = item;
            return previous;
        }
    }
    return 0;
}

/* Queue a wallpaper change and return the previous wallpaper item, or zero if busy. */
u16 func_809526D4_jp(u16 item) {
    if (common_data.clip.unk_09C != NULL) {
        My_Indoor* room = (My_Indoor*)common_data.clip.unk_09C->actor;
        if (room != NULL && room->wallPending == 0) {
            u16 previous = room->wallIdx + 0x2700;
            room->wallPending = TRUE;
            room->wallItem = item;
            return previous;
        }
    }
    return 0;
}

void func_8095272C_jp(void) {
    func_809526D4_jp(0x2700);
    func_8095267C_jp(0x2600);
}

void func_80952754_jp(void) {
    if (common_data.clip.unk_09C != NULL) {
        Actor* actor = common_data.clip.unk_09C->actor;
        if (actor != NULL) {
            My_Indoor* room = (My_Indoor*)actor;
            func_80951DF4_jp(actor);
            func_80951CDC_jp(actor, room->wallIdx, 2);
            func_80951BC4_jp(actor, room->floorIdx, 2);
        }
    }
}
