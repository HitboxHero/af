#include "ac_my_room.h"
#include "audio.h"
#include "m_bgm.h"
#include "m_malloc.h"
#include "m_private.h"
#include "m_choice_main.h"
#include "m_cockroach.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_room_type.h"

typedef struct RoomFurnitureEntry {
    u8 unk_000[0x12C];
    u8 switchState;
    u8 switchChanged;
    u8 unk_12E[0x73A - 0x12E];
    u16 item;
    s16 interaction;
    u8 unk_73E[2];
} RoomFurnitureEntry;

extern RoomFurnitureEntry* D_80947560_jp;
s32 func_80937DB0_jp(My_Room*, s32);
RoomFurnitureEntry* func_8093919C_jp(My_Room*);
void func_809391C8_jp(My_Room*, s16);
s32 func_8009E970_jp(MessageWindow*);
s32 func_8009E990_jp(MessageWindow*);
s32 func_80937E70_jp(My_Room*, s32);
s32 func_800B26E8_jp(struct Game_Play*);

#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void My_Room_Actor_ct(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_dt(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_move(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile My_Room_Profile = {
    /* */ ACTOR_MY_ROOM,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x8002,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(My_Room),
    /* */ My_Room_Actor_ct,
    /* */ My_Room_Actor_dt,
    /* */ My_Room_Actor_move,
    /* */ My_Room_Actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936710_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093678C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093690C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936A10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936ADC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936B68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936B7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936D30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936E74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936E98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937020_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937274_jp.s")

s32 func_80937354_jp(u8 category) {
    return 1;
}

void func_80937364_jp(My_Room* room, FurnitureActorProfile* profile) {
    room->furnitureCount += func_80937354_jp(*(u8*)&profile->unk3E);
}

void func_80937394_jp(My_Room* room, FurnitureActorProfile* profile) {
    room->furnitureCount -= func_80937354_jp(*(u8*)&profile->unk3E);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809373C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937414_jp.s")

s32 func_80937490_jp(u16 objectId) {
    extern u8 B_8094F0C0_jp[];
    s32 loaded = FALSE;

    if (B_8094F0C0_jp[objectId] != 0xFF) {
        return TRUE;
    }
    return loaded;
}

s32 func_809374C4_jp(u16 objectId) {
    extern u8 B_8094F0C0_jp[];
    s32 slot = B_8094F0C0_jp[objectId];

    if (slot == 0xFF) {
        return -1;
    }
    return slot;
}

void* func_809374F4_jp(s32 slot) {
    extern void* B_8094F478_jp[];
    void* segment;

    if (slot == -1) {
        segment = NULL;
    } else {
        segment = B_8094F478_jp[slot];
    }
    return segment;
}

void* func_80937520_jp(u16 objectId) {
    return func_809374F4_jp(func_809374C4_jp(objectId));
}

void* func_80937550_jp(u16 objectId) {
    return func_80937520_jp(objectId);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937578_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809375E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809376B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809376F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937740_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809377C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937820_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937894_jp.s")

void* func_8093792C_jp(s16 layer) {
    extern void* D_8094C260_jp;
    extern void* D_8094C264_jp;
    void* table;

    if (layer == 0) {
        table = D_8094C260_jp;
    } else {
        table = D_8094C264_jp;
    }
    return table;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093795C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809379DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937ABC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937B84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937BE4_jp.s")

void func_80937C84_jp(u16 objectId) {
    extern s32 func_80937740_jp(u16);
    extern u8 B_8094F0C0_jp[];

    if (func_80937740_jp(objectId) == 0) {
        B_8094F0C0_jp[objectId] = 0xFF;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937CC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937D00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937DB0_jp.s")

s32 func_80937E70_jp(My_Room* room, s32 id) {
    s32 i;
    s32* slot = room->furnitureSlots;
    for (i = 0; i < 14; i++, slot++) {
        if (*slot == id) {
            func_80937DB0_jp(room, i);
            return TRUE;
        }
    }
    return FALSE;
}

void func_80937EC0_jp(My_Room* room, FurnitureActor* furniture) {
    furniture->switchChanged = 0;
    furniture->unk_12C = 0;
    func_80937E70_jp(room, furniture->slot);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937EEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937FB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809380EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809381FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938310_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093837C_jp.s")

void func_809383EC_jp(My_Room* room, RoomFurnitureEntry* entry) {
    if (room->recordActive == 1) {
        if (room->recordPlaying == 0) {
            if (room->recordIndex == -1) {
                room->previousRecordIndex = room->recordIndex;
            } else {
                mBGMPsComp_make_ps_room((u8)room->recordIndex, 0);
                mBGMPsComp_MDPlayerPos_make();
                room->recordPlaying = 1;
                room->activeRecordFurniture = entry;
                room->previousRecordIndex = room->recordIndex;
            }
        } else if (room->recordIndex == -1) {
            mBGMPsComp_delete_ps_room((u8)room->previousRecordIndex, 0);
            mBGMPsComp_MDPlayerPos_delete();
            room->recordPlaying = 0;
            room->activeRecordFurniture = NULL;
            room->previousRecordIndex = room->recordIndex;
        } else {
            mBGMPsComp_delete_ps_room((u8)room->previousRecordIndex, 0);
            mBGMPsComp_MDPlayerPos_delete();
            mBGMPsComp_make_ps_room((u8)room->recordIndex, 0);
            mBGMPsComp_MDPlayerPos_make();
            room->recordPlaying = 1;
            room->activeRecordFurniture = entry;
            room->previousRecordIndex = room->recordIndex;
        }
        room->recordActive = 0;
    }
}

void func_809384F0_jp(My_Room* room, u16 item, RoomFurnitureEntry* entry, s16 mode) {
    if (item >= 0x2A00 && item < 0x2A38) {
        room->recordActive = 1;
        room->recordMode = mode;
        room->recordIndex = item - 0x2980;
        room->recordFurniture = entry;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938534_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938554_jp.s")

void func_809385E4_jp(RoomFurnitureEntry* entry) {
    extern void func_80938554_jp(void);

    func_80938554_jp();
    entry->switchState = 1;
    entry->switchChanged = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938614_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938650_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093885C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093893C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809389AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938A18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938B2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938BE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938C24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938C74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938CE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938D44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938EF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938F50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938FD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939050_jp.s")

RoomFurnitureEntry* func_8093919C_jp(My_Room* room) {
    s32 index = room->selectedFurniture;
    return &D_80947560_jp[index];
}

void func_809391C8_jp(My_Room* room, s16 interaction) {
    func_8093919C_jp(room)->interaction = interaction;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809391F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809391FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093920C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809392E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939350_jp.s")

void func_809394F4_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 10;
    }
}

void func_80939534_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 10;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939574_jp.s")

void func_80939580_jp(My_Room* room, Game_Play* play) {
    if (mDemo_Check(DEMO_TYPE_REPORT, &room->actor) == FALSE) {
        room->interactionState = 0;
    }
}

void func_809395B8_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 9, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 8;
    }
}

void func_80939618_jp(My_Room* room, Game_Play* play) {
    s32 unusedStack[2]; /* Original IDO stack layout. */
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = func_8093919C_jp(room);

            entry->item = submenu->unk_E0;
        }
        if (func_800B26E8_jp(play)) {
            func_809391C8_jp(room, 5);
            room->interactionState = 9;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939694_jp.s")

void func_809396A4_jp(My_Room* room, Game_Play* play) {
    if (room->furnitureInteraction == 1) {
        s32 index = room->selectedFurniture;
        RoomFurnitureEntry* entry = &D_80947560_jp[index];

        if (entry->interaction == 0) {
            room->furnitureInteraction = 0;
            room->interactionState = 0;
        }
    } else {
        room->interactionState = 0;
        room->selectedFurniture = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939708_jp.s")

void func_80939714_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p()) || func_8009E970_jp(mMsg_Get_base_window_p())) {
        if (func_800B26E8_jp(play)) {
            func_809391C8_jp(room, 5);
            room->interactionState = 9;
        }
    }
}

void func_80939788_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 9, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 15;
    }
}

void func_809397E8_jp(My_Room* room, Game_Play* play) {
    s32 unusedStack[2]; /* Original IDO stack layout. */
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = func_8093919C_jp(room);

            mPr_SetFreePossessionItem(COMMON_GET(privateInfo), entry->item, 0);
            entry->item = submenu->unk_E0;
        }
        if (func_800B26E8_jp(play)) {
            func_809391C8_jp(room, 5);
            room->interactionState = 9;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939884_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809399C8_jp.s")

void func_80939C04_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 26;
    }
}

void func_80939C44_jp(My_Room* room, Game_Play* play) {
    extern void func_8093D9C0_jp(My_Room*, s32);

    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 26;
        func_8093D9C0_jp(room, room->selectedFurniture);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939C8C_jp.s")

void func_80939C9C_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 10, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 24;
    }
}

void func_80939CFC_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 10, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 30;
    }
}

void func_80939D5C_jp(My_Room* room, Game_Play* play) {
    extern void func_809385E4_jp(RoomFurnitureEntry*);
    extern void func_809384F0_jp(My_Room*, u16, RoomFurnitureEntry*, s16);
    extern void func_809383EC_jp(My_Room*, RoomFurnitureEntry*);
    s32 unusedStack[2]; /* Original IDO stack layout. */
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = func_8093919C_jp(room);

            entry->item = submenu->unk_E0;
            func_809385E4_jp(entry);
            func_809384F0_jp(room, entry->item, entry, 0);
            func_809383EC_jp(room, entry);
        }
        func_809391C8_jp(room, 5);
        room->interactionState = 25;
    }
}

void func_80939DF4_jp(My_Room* room, Game_Play* play) {
    extern void func_809385E4_jp(RoomFurnitureEntry*);
    extern void func_809384F0_jp(My_Room*, u16, RoomFurnitureEntry*, s16);
    extern void func_809383EC_jp(My_Room*, RoomFurnitureEntry*);
    s32 unusedStack[2]; /* Original IDO stack layout. */
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = func_8093919C_jp(room);

            mPr_SetFreePossessionItem(COMMON_GET(privateInfo), entry->item, 0);
            entry->item = submenu->unk_E0;
            func_809385E4_jp(entry);
            func_809384F0_jp(room, entry->item, entry, 0);
            func_809383EC_jp(room, entry);
        }
        func_809391C8_jp(room, 5);
        room->interactionState = 25;
    }
}

void func_80939EA4_jp(My_Room* room, Game_Play* play) {
    if (room->furnitureInteraction == 1) {
        s32 index = room->selectedFurniture;
        RoomFurnitureEntry* entry = &D_80947560_jp[index];

        if (entry->interaction == 0) {
            room->unk_174 = 0;
            room->furnitureInteraction = 0;
            room->interactionState = 0;
        }
    } else {
        room->interactionState = 0;
        room->selectedFurniture = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939F0C_jp.s")

void func_80939F18_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p()) || func_8009E970_jp(mMsg_Get_base_window_p())) {
        func_809391C8_jp(room, 5);
        room->interactionState = 25;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939F80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939F90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939F9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A05C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A068_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A080_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A08C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A14C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A158_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A170_jp.s")

void func_8093A17C_jp(My_Room* room, Game_Play* play) {
    extern void func_8009E9A4_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);

    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 0;
        func_8009E9A4_jp(mMsg_Get_base_window_p());
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        room->unk_4D8 = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A1DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A284_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A2E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A364_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A530_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A6E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A728_jp.s")

void func_8093A79C_jp(My_Room* room) {
    extern void* func_8093A728_jp(My_Room*);

    sAdo_SetRhythmInfo(func_8093A728_jp(room));
}

void func_8093A7C4_jp(My_Room* room) {
    extern void* func_8093A728_jp(My_Room*);
    void* rhythm = func_8093A728_jp(room);

    if (rhythm != NULL) {
        sAdo_GetRhythmInfo(rhythm);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A7F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A824_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A89C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093AC78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093AD18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093AFA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B044_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B054_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B238_jp.s")

void func_8093B2A8_jp(void) {
    mCkRh_PlussGokiN_NowRoom(mCkRh_GetCanLookGokiCount());
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B2D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B360_jp.s")

void func_8093B3F4_jp(u8* melody) {
    mRmTp_MakeMelodyData();
}

u8* func_8093B418_jp(Actor* actor) {
    return mRmTp_GetMelodyData();
}

void func_8093B43C_jp(FurnitureActor* furniture, Actor* actor, u8 track) {
    if (furniture->switchChanged != 0) {
        sAdo_FurnitureInst((s32)furniture, track, (s32)func_8093B418_jp(actor), &furniture->soundPosition);
    }
    sAdo_FurnitureInstPos((s32)furniture, &furniture->soundPosition);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B498_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B6F4_jp.s")

void func_8093B778_jp(My_Room* room) {
    extern u8* D_80947564_jp;
    extern void func_8093690C_jp(void);
    extern void func_8093B6F4_jp(My_Room*);
    RoomFurnitureEntry* entries = D_80947560_jp;

    if (entries != NULL) {
        zelda_free(entries);
    }
    if (D_80947564_jp != NULL) {
        zelda_free(D_80947564_jp);
    }
    if (room->roomBuffer != NULL) {
        zelda_free(room->roomBuffer);
    }
    func_8093690C_jp();
    func_8093B6F4_jp(room);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B7EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B88C_jp.s")

void func_8093B9B4_jp(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            room->unk_36C = 0;
        }
    }
}

s16 func_8093B9DC_jp(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            return room->unk_384;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BA0C_jp.s")

s32 func_8093BA68_jp(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            return room->unk_380;
        }
    }
    return 0;
}

s32 func_8093BA98_jp(xyz_t* pos, f32 angle) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL && (room = clip->room) != NULL) {
        if (room->unk_358 == 0) {
            room->unk_35C = *pos;
            room->unk_368 = angle;
            room->unk_358 = 1;
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BB5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BC30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BC94_jp.s")

void func_8093BD60_jp(FurnitureActor* furniture, My_Room* room, Game_Play* play, s32 arg) {
    extern void func_8093BC94_jp(My_Room*, s32);
    extern void func_8093BC30_jp(My_Room*, s32);

    if (furniture->switchChanged != 0) {
        if (arg == 0) {
            func_8093BC94_jp(room, 0);
        } else {
            func_8093BC30_jp(room, arg);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BDB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BEB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BFF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C074_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C0EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C188_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C2E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C348_jp.s")

void func_8093C380_jp(xyz_t position) {
    sAdo_OngenTrgStart(0x58, &position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C3B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C430_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C4C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C540_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C5C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C7E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C9E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CA1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CAF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CD3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CE38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CF44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D1B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D2FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D400_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D504_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D604_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D6E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D9C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093DB4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093DB64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E178_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E190_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E204_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E234_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E5C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E608_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E628_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E648_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E984_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EA34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EA60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EAD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EB10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EBA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EBF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EE40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F010_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F438_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F7A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F854_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F894_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F8F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F9D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FAF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FBE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FCD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FD14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FF64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940304_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940378_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940498_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940784_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940A64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940D4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809410FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941258_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941284_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094146C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941818_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941868_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941C08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941DC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941FA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942174_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809421A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809421FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942318_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942444_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809424D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809425D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942688_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809426C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942824_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942914_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809430A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943234_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943294_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943AF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943B4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943C10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943FF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944080_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809441A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809442CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809442E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809442F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944310_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944328_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944340_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944358_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809443FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809444E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809445C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944A5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944CA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944D9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944DCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944DFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945028_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945084_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809452BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945330_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809454F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945534_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945578_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809457DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945810_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945DD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945E30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945ED8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094601C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946160_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094630C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809465CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809467F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946858_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946A2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946C58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946CFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946E68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946F40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80947024_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809472D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809473D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_draw.s")
