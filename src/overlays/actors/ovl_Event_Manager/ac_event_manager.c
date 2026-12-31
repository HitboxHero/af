#include "6DA460.h"
#include "ac_event_manager.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_event.h"
#include "6A5B00.h"
#include "m_field_info.h"
#include "m_police_box.h"
#include "m_malloc.h"
#include "m_handbill.h"
#include "m_string.h"
#include "m_all_grow.h"
#include "libc64/qrand.h"
#include "m_npc.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#define delete_effect func_8095E49C_jp
#define schedule_init func_80961768_jp

/* GameCube source names retained where native event dispatch and data agree. */
#define anglingtournament_start func_8095FD80_jp
#define countdown_start func_8095FF3C_jp
#define countdown_stop func_8096002C_jp
#define firework_start func_809600C0_jp
#define flowerviewing_start func_80960280_jp
#define flowerviewing_stop func_80960370_jp
#define radiogymnastic_start func_80960404_jp
#define newyear_start func_80960E40_jp
#define event_at_oclock func_80961004_jp
#define anglingtournament_stop func_8095FE70_jp
#define anglingtournament_in func_8095FEFC_jp
#define firework_stop func_809601AC_jp
#define firework_in func_80960240_jp
#define radiogymnastic_stop func_809604F4_jp
#define fdrace_start func_80960740_jp
#define fdrace_stop func_80960808_jp
#define fdtug_start func_809609C8_jp
#define newyear_stop func_80960F38_jp
#define event_at_wade func_80961100_jp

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
    s32 (*startProc)(Event_Manager*, struct EventManagerControl*);
    s32 (*stopProc)(Event_Manager*, struct EventManagerControl*);
    s32 (*inProc)(Event_Manager*, struct EventManagerControl*);
    s32 (*outProc)(Event_Manager*, struct EventManagerControl*);
    s32 (*behindProc)(Event_Manager*, struct EventManagerControl*);
    s32 forwardZ;
    s32 forwardX;
} EventManagerControl;

#include "m_player_lib.h"
extern EventManagerPlace* func_80080C68_jp(s32, u8);
extern s32 func_8008BE38_jp(u16, s32, s32, s32, s32, s16);
extern s32 func_8095C6C8_jp(Event_Manager*, EventManagerControl*, EventManagerPlace*, EventManagerUnit*, s32);
extern s32 func_8095C994_jp(Event_Manager*, EventManagerControl*, EventManagerPlace*, EventManagerUnit*, s32);
extern s32 func_8095CD98_jp(Event_Manager*, EventManagerUnit*, EventManagerUnit*, s32);
extern s32 func_8095CF90_jp(Event_Manager*, EventManagerUnit*, EventManagerUnit*, s32);
extern s32 B_809623D4_jp;
extern void* memcpy(void*, const void*, size_t);

// Established GameCube names retain native linker symbols.
#define make_actor_in_seaside_block func_8095D524_jp
#define make_actor_in_free_block func_8095D608_jp
#define make_move_actor_in_free_block func_8095D6F4_jp
#define walk_FG_somewhere_lot4sale func_8095E2A4_jp
#define designer_behind func_8095F280_jp

/* Native event status bits; the same flags are named in the GameCube reference. */
enum {
    EVENT_ACTIVE = 1,
    EVENT_STOP = 2,
    EVENT_SHOW = 4,
    EVENT_RUN = 0x10,
    EVENT_ERROR = 0x20
};
typedef char EventManagerControl_size_check[sizeof(EventManagerControl) == 0x20 ? 1 : -1];
typedef char EventManagerReservedBlock_size_check[sizeof(EventManagerReservedBlock) == 0xC ? 1 : -1];
typedef char EventManager_size_check[sizeof(Event_Manager) == 0x250 ? 1 : -1];

extern s32 func_80080040_jp(s32);
extern void func_80080000_jp(s32);
extern void func_8008172C_jp(void);
extern s32 func_8095D1E0_jp(EventManagerControl*, u8);
extern void func_8007FFC4_jp(s32);

void aEvMgr_ct(Actor* thisx, Game_Play* game_play);
void aEvMgr_dt(Actor* thisx, Game_Play* game_play);
void aEvMgr_move(Actor* thisx, Game_Play* game_play);
void aEvMgr_draw(Actor* thisx, Game_Play* game_play);
void aEvMgr_save(Actor* thisx, Game_Play* game_play);

extern s32 D_80961C04_jp[];
extern EventManagerPlace D_80961F30_jp;
extern EventManagerUnit D_80961F38_jp;
extern EventManagerPlace* func_8095D608_jp(Event_Manager*, EventManagerControl*, u16, u8);
extern EventManagerPlace* func_8095D524_jp(Event_Manager*, EventManagerControl*, u16, u8);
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

typedef struct EventManagerFactors {
    u32 factor[8];
} EventManagerFactors;
extern EventManagerFactors D_809622CC_jp;
extern s32 B_809623D4_jp;
#include "6B3DC0.h"
#include "m_item_name.h"

typedef struct CountText { char count[1]; } CountText;
extern CountText D_80961C00_jp;

typedef struct EventShopHandbill {
    u8 unk_00[0xC];
    lbRTC_time_c startTime;
    lbRTC_time_c endTime;
    u16 items[5];
} EventShopHandbill;

/* Native event manager player block lookup. */
s32 func_8095B8B0_jp(s32* bx, s32* bz) {
    if (common_data.unk_107B8[0x26] == 0) {
        return FALSE;
    }
    if (!mFI_GetNextBlockNum(bx, bz)) {
        Actor* player = (Actor*)get_player_actor_withoutCheck((Game_Play*)gamePT);
        xyz_t pos;
        if (player == NULL) {
            return FALSE;
        }
        pos = player->world.pos;
        if (!mFI_Wpos2BlockNum(bx, bz, pos)) {
            return FALSE;
        }
    }
    return TRUE;
}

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

extern Mail_c B_80962330_jp;
extern u8 B_80962356_jp, B_80962357_jp, B_80962358_jp, B_80962359_jp;
extern u8 B_8096235A_jp[], B_80962364_jp[], B_809623C4_jp[];
void func_8095B9CC_jp(s32 kind, u8 paper, u8 type) {
    Mail_c* mail = &B_80962330_jp;
    s32 headerBack;
    mMl_clear_mail(mail);
    mHandbill_Load_HandbillFromRom(B_8096235A_jp, &headerBack, B_809623C4_jp, B_80962364_jp, kind);
    B_80962356_jp = 0;
    B_80962359_jp = paper;
    B_80962357_jp = headerBack;
    B_80962358_jp = type;
    mPO_receipt_proc(mail, 2);
}

/* GameCube counterpart: aEvMgr_actor_set_shop_handbill_str (native string capacities) */
void func_8095BA60_jp(EventShopHandbill* event,
                      s32 saleItemCount) {
    u16* items = event->items;
    lbRTC_time_c* start = &event->startTime;
    s32 monthLen;
    CountText itemCount = D_80961C00_jp;
    char month[4];
    char day[4];
    char hour[6];
    char itemName[10];
    s32 dayLen;
    s32 hourLen;
    s32 i;
    s32 count = saleItemCount;

    mFont_UnintToString(itemCount.count, saleItemCount, 1, 1, 0);
    mHandbill_Set_free_str(0, itemCount.count, 1);

    for (i = 0; i < count; i++) {
        mIN_copy_name_str(itemName, items[i]);
        mHandbill_Set_free_str(i + 7, itemName, 10);
    }

    monthLen = mString_Load_MonthStringFromRom(month, start->month);
    mHandbill_Set_free_str(17, month, monthLen);

    dayLen = mString_Load_DayStringFromRom(day, start->day);
    mHandbill_Set_free_str(18, day, dayLen);

    hourLen = mString_Load_HourStringFromRom(hour, start->hour);
    mHandbill_Set_free_str(19, hour, hourLen);
}

void func_8095BB80_jp(lbRTC_time_c* time) {
    s32 len;
    char month[4];
    char day[4];
    char hour[6];
    len = mString_Load_MonthStringFromRom(month, time->month);
    mHandbill_Set_free_str(0, month, len);
    len = mString_Load_DayStringFromRom(day, time->day);
    mHandbill_Set_free_str(1, day, len);
    len = mString_Load_HourStringFromRom(hour, time->hour);
    mHandbill_Set_free_str(2, hour, len);
}

void func_8095BBFC_jp(lbRTC_time_c* time) {
    s32 idx = (s32)(fqrand() * 3.0f);

    func_8095BB80_jp(time);
    func_8095B9CC_jp(D_80961C04_jp[idx], 0x36, 3);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095BC60_jp.s")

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

/* Native last-play date is a packed month/day halfword. */
typedef union EventManagerDate {
    struct {
        u8 month;
        u8 day;
    } d;
    u16 md;
} EventManagerDate;

void aEvMgr_save(Actor* thisx, Game_Play* game_play) {
    lbRTC_time_c* rtc = &common_data.time.rtcTime;
    EventManagerDate date;
    extern void func_80081360_jp(void);

    if ((mFI_GetFieldId() & 0xF000) == 0) {
        func_80081360_jp();
    }

    date.d.month = rtc->month;
    date.d.day = rtc->day;
    common_data.save.eventDate = date.md;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095BDE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C09C_jp.s")

#include "m_event_artist.h"

s32 func_8095C264_jp(void) {
    ArtistGiftRecords* records = (ArtistGiftRecords*)&common_data.save.eventSaveInfo.unk00[0xC];
    s32 i;
    for (i = 0; i < ARTIST_GIFT_RECORD_COUNT; i++) {
        mPr_ClearPersonalID(&records->players[i]);
        records->wallpapers[i] = 0;
    }
    return TRUE;
}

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

s32 func_8095C2FC_jp(s32 kind) {
    s32 result;
    switch (kind) {
        case 0x22:
        case 0x3E:
            result = 2;
            break;
        case 0x3F:
            result = 1;
            break;
        case 0x3D:
            result = 3;
            break;
        case 0x42:
            result = 4;
            break;
        case 0x40:
            result = 5;
            break;
        case 0x23:
        default:
            result = 0;
            break;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C37C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C4A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095C6C8_jp.s")

extern s32 func_80088F94_jp(s32, s32);
extern s32 func_8008114C_jp(s32, EventManagerUnit);

/* GameCube search_empty_unit; native Z/X and reservation handling retained. */
#define search_empty_unit func_8095C994_jp
s32 search_empty_unit(Event_Manager* manager,
                     EventManagerControl* control,
                     EventManagerPlace* place,
                     EventManagerUnit* unit,
                     s32 seed) {
    EventManagerFieldInfo* field = &manager->fieldInfo;
    lbRTC_time_c* rtc = &common_data.time.rtcTime;
    EventManagerUnit ball;
    EventManagerUnit block;
    EventManagerUnit selected;
    s32 x = field->bxMax - 2;
    s32 z = field->bzMax - 3;
    s32 n = x * z;
    s32 cur;
    s32 i;
    s32 nseed;

    for (i = 3; i > 0; i--) {
        for (cur = n; cur > 0; cur--) {
            nseed = rtc->sec + rtc->month * rtc->day +
                    (rtc->hour + cur) * 7 - seed;

            if (nseed < 0) {
                nseed = -nseed;
            }

            nseed %= n;
            block.coord1 = 1 + nseed % x;
            block.coord0 = 2 + nseed / x;

            if ((i < 2 ||
                 func_80088F94_jp(block.coord1,
                                  block.coord0) == FALSE) &&
                (block.coord1 != manager->reserved8000.x ||
                 block.coord0 != manager->reserved8000.z) &&
                (block.coord1 != manager->reserved20.x ||
                 block.coord0 != manager->reserved20.z) &&
                (block.coord1 != manager->reserved4.x ||
                 block.coord0 != manager->reserved4.z) &&
                (block.coord1 != manager->reserved1.x ||
                 block.coord0 != manager->reserved1.z) &&
                (i < 3 ||
                 func_8008114C_jp(control->type, block) == FALSE)) {

                if (i < 3 ||
                    mFI_Wpos2BlockNum(
                        &ball.coord1, &ball.coord0,
                        common_data.unk_10A6C) == FALSE ||
                    block.coord1 != ball.coord1 ||
                    block.coord0 != ball.coord0) {

                    if (mNpc_GetMakeUtNuminBlock_hard_area(
                            &selected.coord1, &selected.coord0,
                            block.coord1, block.coord0, i)) {
                        place->block = block;
                        *unit = selected;
                        i = 0;
                        break;
                    }
                }
            }
        }
    }

    return cur;
}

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

    if (!(mFI_GetFieldId() & 0xF000)) {
        switch (blockKind) {
            case 0x8000:
                mPB_keep_all_item_in_block(manager->reserved8000.x, manager->reserved8000.z);
                break;
            case 4:
                mPB_keep_all_item_in_block(manager->reserved4.x, manager->reserved4.z);
                break;
            case 0x20:
                mPB_keep_all_item_in_block(manager->reserved20.x, manager->reserved20.z);
                break;
            case 1:
                mPB_keep_all_item_in_block(manager->reserved1.x, manager->reserved1.z);
                break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_8095D324_jp.s")

EventManagerPlace* make_actor_in_seaside_block(
    Event_Manager* manager,
    EventManagerControl* control,
    u16 actorName,
    u8 id) {
    EventManagerPlace data;
    EventManagerPlace* place;

    if ((mFI_GetFieldId() & 0xF000) != 0) {
        return NULL;
    }

    place = func_80080D68_jp(control->type, id);

    if (place == NULL) {
        data.actorName = actorName;
        data.flags = 1;

        if (func_8095CD98_jp(manager,
                             &data.block,
                             &data.unit,
                             control->type + actorName + id)
            == FALSE) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        place = func_80080C68_jp(control->type, id);

        if (place == NULL) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        memcpy(place, &data, sizeof(data));
    }

    return place;
}

EventManagerPlace* make_actor_in_free_block(
    Event_Manager* manager,
    EventManagerControl* control,
    u16 actorName,
    u8 id) {
    EventManagerPlace data;
    EventManagerPlace* place;

    if ((mFI_GetFieldId() & 0xF000) != 0) {
        return NULL;
    }

    place = func_80080D68_jp(control->type, id);

    if (place == NULL) {
        data.actorName = actorName;
        data.flags = 1;

        if (func_8095C6C8_jp(manager,
                             control,
                             &data,
                             &data.unit,
                             control->type + actorName + id)
            == FALSE) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        place = func_80080C68_jp(control->type, id);

        if (place == NULL) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        memcpy(place, &data, sizeof(data));
    }

    return place;
}

EventManagerPlace* make_move_actor_in_free_block(
    Event_Manager* manager,
    EventManagerControl* control,
    u16 actorName,
    u8 id) {
    EventManagerPlace data;
    EventManagerPlace* place;

    if ((mFI_GetFieldId() & 0xF000) != 0) {
        return NULL;
    }

    place = func_80080D68_jp(control->type, id);

    if (place == NULL) {
        data.actorName = actorName;
        data.flags = 1;

        if (func_8095C994_jp(manager,
                             control,
                             &data,
                             &data.unit,
                             control->type + actorName + id)
            == FALSE) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        place = func_80080C68_jp(control->type, id);

        if (place == NULL) {
            mEv_set_status(control->type, EVENT_ERROR);
            return NULL;
        }

        memcpy(place, &data, sizeof(data));
    }

    if (func_8008BE38_jp(place->actorName,
                         place->block.coord1,
                         place->block.coord0,
                         place->unit.coord1,
                         place->unit.coord0,
                         0) == FALSE) {
        mEv_set_status(control->type, EVENT_ERROR);
        return NULL;
    }

    return place;
}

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
        if (!mEvMN_GetEventSetUtInBlock(&placeData.actorName, &placeData.unit.coord1, &placeData.unit.coord0,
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
        if (!mEvMN_GetEventSetUtInBlock(&placeData.actorName, &placeData.unit.coord1, &placeData.unit.coord0,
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

EventManagerPlace* walk_FG_somewhere_lot4sale(
    Event_Manager* manager,
    EventManagerControl* control,
    u8 id) {
    EventManagerPlace data;
    EventManagerPlace* place;
    u8* save;

    if ((mFI_GetFieldId() & 0xF000) == 0) {
        place = func_80080D68_jp(control->type, id);

        if (place != NULL) {
            memcpy(&data, place, sizeof(data));

            func_8095D1E0_jp(control, id);

            if (func_8095CF90_jp(
                    manager,
                    &data.block,
                    &data.unit,
                    control->type + B_809623D4_jp +
                    data.actorName + id) == FALSE) {
                mEv_set_status(control->type, EVENT_ERROR);
                return NULL;
            }

            if (func_8008D3A4_jp(
                    data.actorName,
                    data.block.coord1,
                    data.block.coord0,
                    data.unit.coord1,
                    data.unit.coord0,
                    0) == FALSE) {
                mEv_set_status(control->type, EVENT_ERROR);
                return NULL;
            }

            place = func_80080C68_jp(control->type, id);

            if (place == NULL) {
                mEv_set_status(control->type, EVENT_ERROR);
                return NULL;
            }

            memcpy(place, &data, sizeof(data));

            save = mEv_get_save_area(control->type, 0x77);

            if (save == NULL) {
                save = func_80080080_jp(control->type, 0x77);
            }

            if (save != NULL) {
                memcpy(save, &data, sizeof(data));
            }

            return place;
        }
    }

    return NULL;
}

void func_8095E404_jp(s32 effect) {
    Actor* player = (Actor*)get_player_actor_withoutCheck((Game_Play*)gamePT);

    if (!(mFI_GetFieldId() & 0xF000)) {
        common_data.clip.unk_090->unk_00(effect, player->world.pos, 3, 0, gamePT, 0xFFFF, 0, 0);
    }
}

void delete_effect(s32 effect) {
    common_data.clip.unk_090->effect_kill_proc(effect, 0xFFFF);
}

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

    extern s32 func_8095E534_jp(s32, s32, s32, s32);

    if (mEvMN_CheckLapPlayer(ux, uz)) {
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
    extern EventManagerPlace* func_8095D608_jp(Event_Manager*, EventManagerControl*, u16, u8);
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

s32 designer_behind(
    Event_Manager* manager,
    EventManagerControl* control) {
    EventManagerPlace* place;
    EventManagerUnit unit;

    if (mEv_check_status(control->type, 0x40)) {
        place = func_8095E2A4_jp(manager, control, 0x51);

        if (place != NULL) {
            unit.coord1 = place->unit.coord1;
            unit.coord0 = place->unit.coord0 + 2;

            func_80080F0C_jp(control->type, 1);
            func_8095D818_jp(manager, control,
                             place, &unit, 0xD002, 1);

            mEv_clear_status(control->type, 0x40);
            return TRUE;
        }
    }

    return TRUE;
}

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

s32 func_8095FA28_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D608_jp(manager, control, 0xD00F, 0x51);
    }
    return result;
}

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

s32 func_8095FBD4_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D608_jp(manager, control, 0xD025, 0x51);
    }
    return result;
}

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

s32 anglingtournament_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved8000.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 0x8000);
        func_8095DC64_jp(manager, control, 6, 0x8000, 6);
        func_8095DAD4_jp(manager, control, 5, 0x8000, 5);
    }
    return result;
}

s32 anglingtournament_stop(Event_Manager* manager, EventManagerControl* control) {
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

s32 anglingtournament_in(Event_Manager* manager, EventManagerControl* control) {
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

s32 countdown_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved8000.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 0x8000);
        func_8095DC64_jp(manager, control, 5, 0x8000, 5);
        func_8095DC64_jp(manager, control, 6, 0x8000, 6);
    }
    return result;
}

s32 countdown_stop(Event_Manager* manager, EventManagerControl* control) {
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
        func_8095D1E0_jp(control, 6);
    }
    return result;
}

s32 firework_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved8000.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 0x8000);
        func_8095DC64_jp(manager, control, 6, 0x8000, 6);
        func_8095DAD4_jp(manager, control, 5, 0x8000, 5);
        func_8095E404_jp(0x2B);
    }
    return result;
}

extern void func_8095E49C_jp(s32 eventType);

s32 firework_stop(Event_Manager* manager, EventManagerControl* control) {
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

s32 firework_in(Event_Manager* manager, EventManagerControl* control) {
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

s32 flowerviewing_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 4);
        func_8095DC64_jp(manager, control, 5, 4, 0x6E);
        func_8095DC64_jp(manager, control, 6, 4, 0x6F);
    }
    return result;
}

s32 flowerviewing_stop(Event_Manager* manager, EventManagerControl* control) {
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
        func_8095D1E0_jp(control, 0x6E);
        func_8095D1E0_jp(control, 0x6F);
    }
    return result;
}

s32 radiogymnastic_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 4);
        func_8095DC64_jp(manager, control, 5, 4, 5);
        func_8095DAD4_jp(manager, control, 4, 4, 4);
    }
    return result;
}

s32 radiogymnastic_stop(Event_Manager* manager, EventManagerControl* control) {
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

s32 func_809605C0_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 4);
        func_8095DC64_jp(manager, control, 5, 4, 5);
        func_8095DAD4_jp(manager, control, 4, 4, 4);
    }
    return result;
}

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

s32 fdrace_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8095D1E0_jp(control, 5);
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095DA20_jp(manager, control, ACTOR_TOKYOSO_CONTROL);
    }
    return result;
}

s32 fdrace_stop(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 func_80960858_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 4);
        func_8095DC64_jp(manager, control, 5, 4, 5);
        func_8095DC64_jp(manager, control, 6, 4, 6);
        func_8095DC64_jp(manager, control, 7, 4, 7);
        func_8095DC64_jp(manager, control, 8, 4, 8);
    }
    return result;
}

s32 func_80960978_jp(Event_Manager* manager UNUSED, EventManagerControl* control) {
    s32 result = 2;

    if (func_80080040_jp(control->type)) {
        func_80080000_jp(control->type);
        result = 1;
    }

    return result;
}

s32 fdtug_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8095D1E0_jp(control, 6);
            func_8095D1E0_jp(control, 5);
            func_8095D1E0_jp(control, 8);
            func_8095D1E0_jp(control, 7);
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095DA20_jp(manager, control, ACTOR_TUNAHIKI);
    }
    return result;
}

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

s32 func_80960B28_jp(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved8000.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 0x8000)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 0x8000);
        func_8095DC64_jp(manager, control, 5, 0x8000, 5);
        if (control->type == 0x15) {
            func_8095E404_jp(0x41);
        } else {
            func_8095E404_jp(0x40);
        }
    }
    return result;
}

s32 func_80960C28_jp(Event_Manager* manager, EventManagerControl* control) {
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
        if (control->type == 0x15) {
            func_8095E49C_jp(0x41);
        } else {
            func_8095E49C_jp(0x40);
        }
    }
    return result;
}

typedef struct EventItemCheck { u16 items[3]; } EventItemCheck;
extern EventItemCheck D_80961F40_jp;
extern s32 func_8008B878_jp(u16*, s32);
extern s32 func_80081D24_jp(void);
s32 func_80960CCC_jp(Event_Manager* manager, EventManagerControl* control) {
    EventItemCheck check = D_80961F40_jp;
    s32 exists = func_8008B878_jp(check.items, 3);
    if (!exists) {
        if (func_80081D24_jp()) {
            make_move_actor_in_free_block(manager, control, 0x800D, 0x64);
            make_move_actor_in_free_block(manager, control, 0x800E, 0x65);
        }
    }
    return TRUE;
}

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

s32 newyear_start(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 2;
    if (manager->reserved4.exists == FALSE) {
        mEv_clear_status(control->type, EVENT_ACTIVE);
        mEv_set_status(control->type, EVENT_ERROR);
        return 0;
    }
    if (!func_80080040_jp(control->type)) {
        if (func_8095EC24_jp(manager, control->type, 1, 4)) {
            func_8007FFC4_jp(control->type);
            result = 1;
        } else {
            result = 0;
        }
    }
    if (result != 0) {
        func_8095D280_jp(manager, 4);
        func_8095DC64_jp(manager, control, 6, 4, 6);
        func_8095DA20_jp(manager, control, ACTOR_HATUMODE_CONTROL);
        func_8095DAD4_jp(manager, control, 5, 4, 5);
    }
    return result;
}

s32 newyear_stop(Event_Manager* manager, EventManagerControl* control) {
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

s32 event_at_oclock(Event_Manager* manager, EventManagerControl* control) {
    s32 result = TRUE;
    if (mEv_check_status(control->type, EVENT_ACTIVE) != FALSE && mEv_check_status(control->type, EVENT_RUN) == FALSE) {
        if (control->startProc != NULL && (*control->startProc)(manager, control) == 0) {
            result = FALSE;
        } else if (mEv_check_status(control->type, EVENT_ERROR) == FALSE) {
            mEv_set_status(control->type, EVENT_RUN);
        }
    } else {
        if (mEv_check_status(control->type, EVENT_ACTIVE) == FALSE && mEv_check_status(control->type, EVENT_RUN) != FALSE) {
            if (control->stopProc != NULL && (*control->stopProc)(manager, control) == 0) {
                result = FALSE;
            } else {
                mEv_clear_status(control->type, EVENT_RUN);
            }
        }
    }
    return result;
}

s32 event_at_wade(Event_Manager* manager, EventManagerControl* control) {
    s32 result = 0;
    if (manager->skipEventAtWade) {
        return FALSE;
    }
    if (mEv_check_status(control->type, EVENT_ACTIVE) == FALSE || mEv_check_status(control->type, EVENT_STOP) != FALSE) {
        if (mEv_check_status(control->type, EVENT_SHOW) != FALSE) {
            if (control->outProc != NULL && (*control->outProc)(manager, control) == 0) {
                return FALSE;
            }
            mEv_clear_status(control->type, EVENT_SHOW);
            mEv_clear_status(control->type, EVENT_STOP);
            if (control->behindProc != NULL) {
                (*control->behindProc)(manager, control);
            }
        }
    } else {
        if (mFI_CheckPlayerWade(0) == TRUE && ((Game_Play*)gamePT)->unk_1EE0 == 0) {
            return FALSE;
        }
        if (mEv_check_status(control->type, EVENT_SHOW) == FALSE) {
            if (control->inProc != NULL) {
                result = (*control->inProc)(manager, control);
                if (result == 0) {
                    return FALSE;
                }
            }
            if (result == 1 && mEv_check_status(control->type, EVENT_ERROR) == FALSE) {
                mEv_set_status(control->type, EVENT_SHOW);
            }
        }
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961274_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_809612B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961380_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Event_Manager/ac_event_manager/func_80961654_jp.s")

void schedule_init(Actor* actor) {
    Event_Manager* manager = (Event_Manager*)actor;
    u32 sec;
    EventManagerFactors factors = D_809622CC_jp;

    manager->unk_200 = 0;
    manager->unk_208 = 0;
    manager->unk_204 = 0;

    manager->nextBlockX = -1;
    manager->nextBlockZ = -1;
    manager->skipEventAtWade = 0;

    sec = common_data.time.rtcTime.sec;

    B_809623D4_jp =
        factors.factor[sec & 7] * sec +
        (common_data.time.rtcTime.min << 4);

    manager->reserved8000.exists = TRUE;
    manager->reserved20.exists = TRUE;
    manager->reserved4.exists = TRUE;
    manager->reserved1.exists = TRUE;

    if (!mFI_BlockKind2BkNum(
            &manager->reserved8000.x,
            &manager->reserved8000.z, 0x8000)) {
        manager->reserved8000.exists = FALSE;
    }

    if (!mFI_BlockKind2BkNum(
            &manager->reserved20.x,
            &manager->reserved20.z, 0x20)) {
        manager->reserved20.exists = FALSE;
    }

    if (!mFI_BlockKind2BkNum(
            &manager->reserved4.x,
            &manager->reserved4.z, 4)) {
        manager->reserved4.exists = FALSE;
    }

    if (!mFI_BlockKind2BkNum(
            &manager->reserved1.x,
            &manager->reserved1.z, 1)) {
        manager->reserved1.exists = FALSE;
    }
}

#include "m_demo.h"

extern EventManagerControl* B_809623D8_jp[];
extern s32 B_80962458_jp;

extern void func_8095C37C_jp(void);
extern void func_809612B0_jp(void);
extern void func_80961380_jp(void);
extern void func_80961654_jp(void);

#ifndef CC_CHECK
typedef char Save_eventResetPending_offset[(offsetof(Save, eventResetPending) == 0xEE41) ? 1 : -1];
typedef char Save_eventDate_offset[(offsetof(Save, eventDate) == 0xEE46) ? 1 : -1];
typedef char Save_eventChangedType_offset[(offsetof(Save, eventChangedType) == 0xEF4C) ? 1 : -1];
typedef char Save_fruit_offset[(offsetof(Save, fruit) == 0xEF58) ? 1 : -1];
typedef char Save_size_check[(sizeof(Save) == 0x10000) ? 1 : -1];
#endif

/* GameCube schedule_main; native event eligibility and seed arithmetic retained. */
#define schedule_main func_809618A4_jp
void schedule_main(Actor* actor) {
    Actor* player =
        (Actor*)get_player_actor_withoutCheck((Game_Play*)gamePT);
    Game_Play* play = (Game_Play*)gamePT;
    Event_Manager* manager = (Event_Manager*)actor;
    lbRTC_time_c* now = &common_data.time.rtcTime;
    Event* event = &play->event;
    s32 month = mEv_GetMonth(event);
    s32 day = mEv_GetDay(event);
    s32 hour = mEv_GetHour(event);
    s32 i;
    s32 month_day;
    s32 day_hour;
    s32 change;
    s32 waiting;
    EventManagerUnit block;
    EventManagerControl* control;
    u32 player_no = common_data.playerNumber;

    if (common_data.save.eventResetPending == 1) {
        func_8095C37C_jp();
        common_data.save.eventResetPending = 0;
    }

    if (mDemo_CheckDemo() == FALSE) {
        month_day = (month << 8) + day;

        if (month_day != manager->unk_200) {
            if (mEv_ArbeitPlayer(player_no) == FALSE &&
                mEv_LivePlayer(player_no) != FALSE) {
                func_809612B0_jp();
            }

            manager->unk_200 = month_day;
            func_80961380_jp();
        }

        day_hour = (day << 8) + hour;

        if (day_hour != manager->unk_204) {
            func_80961654_jp();
            manager->unk_204 = day_hour;
        }

        if (mEv_ArbeitPlayer(player_no) == FALSE &&
            mEv_LivePlayer(player_no) != FALSE) {
            change = func_80081B98_jp(event);

            if (change != manager->unk_208) {
                waiting = 0;

                for (i = 0; i < B_80962458_jp; i++) {
                    control = B_809623D8_jp[i];

                    if (event_at_oclock(manager, control) == FALSE) {
                        waiting++;
                    }
                }

                if (waiting == 0) {
                    manager->unk_208 = change;
                    common_data.save.eventChangedType = 0;
                }
            }
        }
    }

    if (mEv_ArbeitPlayer(player_no) != FALSE ||
        mEv_LivePlayer(player_no) == FALSE) {
        return;
    }

    if ((mFI_GetFieldId() & 0xF000) == 0) {
        mFI_Wpos2BlockNum(&block.coord1, &block.coord0,
                          player->world.pos);

        if (block.coord1 != manager->nextBlockX ||
            block.coord0 != manager->nextBlockZ ||
            mFI_CheckPlayerWade(1) == TRUE ||
            mFI_CheckPlayerWade(2) == TRUE ||
            mFI_CheckPlayerWade(3) == TRUE ||
            play->unk_1EE0 != 0 ||
            mEv_someone_died() != FALSE) {
            waiting = 0;

            for (i = 0; i < B_80962458_jp; i++) {
                control = B_809623D8_jp[i];

                if (event_at_wade(manager, control) == FALSE) {
                    waiting++;
                }
            }

            if (waiting == 0) {
                mFI_GetNextBlockNum(&block.coord1, &block.coord0);
                manager->nextBlockX = block.coord1;
                manager->nextBlockZ = block.coord0;
            }

            B_809623D4_jp =
                (u32)B_809623D4_jp * 2 +
                (((u32)B_809623D4_jp & 0xD5FE46CFU) +
                 (now->sec | 1)) * 9;
        }
    } else {
        manager->nextBlockX = -1;
        manager->nextBlockZ = -1;
    }
}
