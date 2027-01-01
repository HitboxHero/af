#include "m_msg_main.h"
#include "libc/stddef.h"
#include "m_common_data.h"
#include "m_controller.h"
#include "m_land.h"
#include "m_name_table.h"
#include "m_string.h"
#include "sys_matrix.h"

#include "m_handbill.h"
#include "libc64/qrand.h"
#include "m_house.h"
#include "6DA460.h"
#include "6B3DC0.h"
#include "m_lib.h"
#include "m_bgm.h"
#include "libu64/gfxprint.h"
#include "overlays/gamestates/ovl_play/m_play.h"


extern Gfx D_8010AD28_jp[], D_8010AD98_jp[], D_8010A7C0_jp[];
void mMsg_DrawWindowClientName(MessageWindow*, Game*, s32);
void mMsg_DrawWindowTurnButton(MessageWindow*, Game*, s32);
void func_800A2AD0_jp(MessageWindow*, struct Game_Play*, s32);

#define mMsg_request_main_index_fromAppear_wait func_800A272C_jp
#define mMsg_SetMatrix func_800A29B0_jp
#define mMsg_DrawNameWindow func_800A2AD0_jp
#define mMsg_DrawWindowBody func_800A2CE4_jp
#ifndef CC_CHECK
typedef char MessageWindow_size_check[(sizeof(MessageWindow) == 0x2F0) ? 1 : -1];
typedef char MessageWindow_center_offset[(offsetof(MessageWindow, centerX) == 0x10) ? 1 : -1];
typedef char MessageWindow_name_color_offset[(offsetof(MessageWindow, nameWindowColor) == 0x17A) ? 1 : -1];
typedef char MessageWindow_body_color_offset[(offsetof(MessageWindow, windowColor) == 0x17E) ? 1 : -1];
typedef char MessageWindow_width_offset[(offsetof(MessageWindow, width) == 0x18) ? 1 : -1];
typedef char MessageWindow_font_scale_offset[(offsetof(MessageWindow, fontScaleX) == 0x198) ? 1 : -1];
typedef char MessageWindow_text_lines_offset[(offsetof(MessageWindow, textLines) == 0x1A8) ? 1 : -1];
#endif

/* Native saved mushroom timestamp, corresponding to the GameCube mMsr_time_c. */
typedef struct NativeMushroomTime {
    u16 year:12;
    u16 month:4;
    u8 day:5;
    u8 pad0:3;
    u8 hour:5;
    u8 pad1:3;
    u8 hourQuarter:4;
    u8 active:1;
    u8 pad2:3;
} NativeMushroomTime;
typedef char NativeMushroomTime_size_check[sizeof(NativeMushroomTime) == 6 ? 1 : -1];
enum { NATIVE_MUSHROOM_SEASON = 15, NATIVE_EVENT_ACTIVE = 1 };
#define mMsr_Mushtime2Rtc func_800A43C0_jp
#define mMsr_Rtc2MushTime func_800A4448_jp
#define mMsr_CheckMushroomDay func_800A44D4_jp
#define mMsr_GetBlockClearAbleMushroomNum func_800A4614_jp
extern lbRTC_time_c D_8010AEC0_jp;
extern u32 func_800A456C_jp(lbRTC_time_c*, lbRTC_time_c*);
extern void func_800A4B00_jp(s32, s32, s32);
extern s32 func_80072828_jp(s32, s32, s32, s32);

// Established GameCube names retain native linker symbols.
#define mMsr_SetShareNum func_800A46F0_jp
#define mMsr_FirstClearMushroom func_800A4D10_jp
#define mMsm_DepositItemBlock_cancel func_800A3CF0_jp
#define mMsm_DepositItemBlock func_800A3E34_jp

extern void func_800A3CF0_jp(u16*, u16, u32*, u16*, u16*, u8);
extern s32 func_800A4E74_jp(u16*, u8, u8);
extern void func_800A4FD0_jp(u16*);
#define mMsr_SetBlockMashroom func_800A50AC_jp

/* Established GameCube source names for corresponding native message functions.
 * Preserve the original N64 linker symbols for assembly callers.
 */
#define mMsg_sound_MessageSpeedClear func_8009FAD4_jp
#define mMsg_sound_bgm_make func_8009FB54_jp
#define mMsg_sound_bgm_delete func_8009FBD8_jp
#define mMsg_Main_Cursol_GiveOpen_ControlCursol func_800A20E0_jp
#define mMsg_Main_Cursol_GiveClose_ControlCursol func_800A2150_jp
#define mMsg_MainSetup_Disappear func_800A268C_jp
#define mMsg_MainSetup_Cursol func_800A2538_jp
extern u8 D_80107C90_jp;
extern u8 D_80107C94_jp[];
extern u16 D_80107C9C_jp[];
void mMsg_sound_MessageSpeedClear(void);
void mMsg_sound_bgm_make(s32 bgm, s32 stop);
void mMsg_sound_bgm_delete(s32 bgm, s32 stop);
s32 mMsg_Main_Cursol_GiveOpen_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_GiveClose_ControlCursol(MessageWindow* window, s32* cursor);
void mMsg_MainSetup_Disappear(MessageWindow* window, struct Game_Play* play);
void mMsg_MainSetup_Cursol(MessageWindow* window, struct Game_Play* play);
#define mMsg_Check_give_item func_8009DBE0_jp
#define mMsg_request_main_index_fromAppear func_8009FF24_jp
#define mMsg_MsgTimeEnd_dec func_800A014C_jp
#define mMsg_Main_Cursol_Color_ControlCursol func_800A07E8_jp
#define mMsg_Main_Cursol_AbleCancel_ControlCursol func_800A0864_jp
#define mMsg_Main_Cursol_UnableCancel_ControlCursol func_800A08B0_jp
extern s32 func_8009EBB0_jp(char*, s32*, s32);
s32 mMsg_Check_give_item(void);
void mMsg_request_main_index_fromAppear(MessageWindow* window, struct Game_Play* play, s32 done);
s32 mMsg_MsgTimeEnd_dec(MessageWindow* window);
void func_800A0184_jp(MessageWindow* window);
s32 mMsg_Main_Cursol_Color_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_AbleCancel_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_UnableCancel_ControlCursol(MessageWindow* window, s32* cursor);
s32 func_800A1078_jp(MessageWindow* window, s32* cursor);
#define mMsg_Main_Hide func_8009FE4C_jp
#define mMsg_Main_Appear_SetScale func_8009FE90_jp
#define mMsg_Main_Cursol_Last_ControlCursol func_800A05D8_jp
#define mMsg_Main_Cursol_Continue_ControlCursol func_800A0614_jp
#define mMsg_Main_Cursol_Clear_ControlCursol func_800A0650_jp
#define mMsg_Main_Cursol_SetDemoOrderQuest_ControlCursol func_800A09E4_jp
#define mMsg_Main_Cursol_SetForceNext_ControlCursol func_800A102C_jp
#define mMsg_Main_Disappear_wait func_800A2904_jp
#define mMsg_MainSetup_Window func_800A3190_jp
#define mMsg_Main_Window func_800A31D8_jp
extern s32 func_8009FC5C_jp(MessageWindow*);
extern void func_8009E6F8_jp(struct Game_Play*);
extern void (*D_8010AE00_jp[8])(MessageWindow*, struct Game_Play*);
extern void (*D_8010AE20_jp[8])(MessageWindow*, struct Game_Play*);
s32 mMsg_sound_spec_change_voice(UNK_PTR msg);
void mMsg_Main_Hide(MessageWindow* window, struct Game_Play* play);
#define mMsg_MainSetup_Hide func_8009FE6C_jp
void mMsg_MainSetup_Hide(MessageWindow* window, struct Game_Play* play);
s32 mMsg_Main_Appear_SetScale(MessageWindow* window, struct Game_Play* play);
s32 mMsg_Main_Cursol_Last_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_Continue_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_Clear_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_SetDemoOrderQuest_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_SetForceNext_ControlCursol(MessageWindow* window, s32* cursor);
void mMsg_Main_Disappear_wait(MessageWindow* window, struct Game_Play* play);
void mMsg_MainSetup_Window(MessageWindow* window, struct Game_Play* play);
void mMsg_Main_Window(MessageWindow* window, struct Game_Play* play);
void func_800A49E8_jp(u16* dst, u16* mask);
void func_800A4A84_jp(u16* dst, u16* mask, u8* enabled);

/* Native message roles and controls; keep original linker identities. */
#define mMsg_Set_client_actor_p func_8009D308_jp
#define mMsg_Main_Cursol_Check_ControlCursol func_800A05A8_jp
#define mMsg_Main_Cursol_Proc_ControlCursol func_800A21C0_jp
#define mMsg_Main_Cursol_SetNextMessage_ControlCursol func_800A0A60_jp
#define mMsg_MainSetup_Appear_wait func_800A27FC_jp
#define mMsg_MainSetup_Wait func_800A289C_jp
#define mMsg_MainSetup_Disappear_wait func_800A2948_jp
#define mMsg_DrawWindowClientName func_800A2BB0_jp
#define mMsg_DrawWindowTurnButton func_800A2C4C_jp
#define mMsg_debug_draw func_800A332C_jp
#define mMsg_Main_Cursol func_800A24D0_jp
#define mMsg_request_main_index_fromCursol func_800A24A8_jp
#define mMsg_Main_Appear_wait func_800A2784_jp
#define mMsg_Main_Wait func_800A287C_jp
#define mMsg_request_main_index_fromDisappear_wait func_800A28DC_jp
enum { MSG_NATIVE_CONTROL_PREFIX = 0x7F, MSG_NATIVE_CONTROL_COUNT = 97 };
extern s32 (*D_80107CB8_jp[MSG_NATIVE_CONTROL_COUNT])(MessageWindow*, s32*);
extern char RO_STR_80117290_jp[];

#define mMsg_sound_voice_mode func_8009FCB8_jp
#define mMsg_Main_Appear func_8009FF68_jp
#define mMsg_request_main_index_fromNormal func_800A01C8_jp
#define mMsg_Main_Normal func_800A0478_jp
#define mMsg_MainSetup_Normal func_800A04E4_jp
#define mMsg_Main_Cursol_CursolSetTime_ControlCursol func_800A06AC_jp
#define mMsg_Main_Cursol_MsgTimeEnd_ControlCursol func_800A1EA0_jp
#define mMsg_Main_Disappear_SetScale func_800A2588_jp
extern void func_800A29B0_jp(MessageWindow*,struct Game_Play*,s32);
extern void func_800A2CE4_jp(MessageWindow*,struct Game_Play*,s32);
extern void func_800A2AB0_jp(void);
extern void func_800A2EAC_jp(MessageWindow*,struct Game_Play*);
void func_8009FA58_jp(f32 timer);
void mMsg_sound_voice_mode(MessageWindow* window);
void mMsg_Main_Appear(MessageWindow* window, struct Game_Play* play);
s32 func_800A0110_jp(MessageWindow* window);
void mMsg_request_main_index_fromNormal(MessageWindow* window, struct Game_Play* play);
void func_800A03B0_jp(MessageWindow* window, struct Game_Play* play);
void mMsg_Main_Normal(MessageWindow* window, struct Game_Play* play);
void mMsg_MainSetup_Normal(MessageWindow* window, struct Game_Play* play);
s32 mMsg_Main_Cursol_CursolSetTime_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Cursol_MsgTimeEnd_ControlCursol(MessageWindow* window, s32* cursor);
s32 mMsg_Main_Disappear_SetScale(MessageWindow* window, struct Game_Play* play);
void func_800A3220_jp(MessageWindow* window, struct Game_Play* play);
u8 func_800A4F38_jp(u16* items);


extern char D_8010AE40_jp[];
extern s32 D_8010AE48_jp[];
extern s32 D_8010AE50_jp[];
s32 func_800C2CC8_jp(s32);
s32 func_80072880_jp(s32);
extern Mail_c B_80142730_jp;
extern MessageWindow B_80142410_jp;

void func_800A3420_jp(mMl_unk_00* sender);
void func_800A345C_jp(Mail_c* mail, PersonalID_c* recipient, u16 present, s32 handbill);
s32 func_800A34E8_jp(PersonalID_c* recipient, s32 player, Mail_c* mail, u16 present, s32 handbill);
extern Choice B_801425C0_jp;

MessageWindow* mMsg_Get_base_window_p(void) {
    return &B_80142410_jp;
}

s32 func_8009D200_jp(MessageWindow* window, s32 priority) {
    s32 current = window->requestedPriority;
    return current < priority;
}

s32 func_8009D210_jp(MessageWindow* window, s32 index, s32 priority) {
    if (func_8009D200_jp(window, priority)) {
        window->requestedMainIndex = index;
        window->requestedPriority = priority;
        return 1;
    }
    return 0;
}

s32 mMsg_Check_main_index(MessageWindow* window, s32 index) {
    return index == window->mainIndex;
}

s32 func_8009D274_jp(MessageWindow* window) {
    return mMsg_Check_main_index(window, 6);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/mMsg_Check_not_series_main_wait.s")

s32 mMsg_Check_main_hide(UNK_PTR arg0) {
    return mMsg_Check_main_index(arg0, 0);
}

/* Set the current speaker and center the original six-character nameplate. */
void mMsg_Set_client_actor_p(MessageWindow* window, Actor* actor, s32 showName) {
    if (actor != NULL) {
        f32 width;
        f32 offset;
        char name[10];
        s32 len;

        window->speaker = actor;
        window->showSpeakerName = showName;
        mNpc_GetNpcWorldName(name, (Npc*)actor);
        len = mMsg_Get_Length_String(name, 6);
        width = mFont_GetStringWidth(name, len, FALSE);
        offset = (72.0f - width) * 0.5f;
        window->nameplateX = 61.0f + offset;
        window->nameplateY = 64.0f;
        window->speakerNameLength = len;
    } else {
        window->speaker = NULL;
        window->showSpeakerName = FALSE;
    }
}

s32 func_8009D3B4_jp(void) {
    return func_8009D210_jp(mMsg_Get_base_window_p(), 0, 9);
}

s32 mMsg_request_main_appear(MessageWindow* window, struct Actor* speaker, s32 showName,
                              Color_RGBA8* color, s32 messageId, s32 priority) {
    if (func_8009D210_jp(window, 1, priority)) {
        window->requestData0 = (s32)speaker;
        window->requestShowName = showName;
        window->requestColor = *color;
        window->requestData1 = messageId;
        return 1;
    }
    return 0;
}

s32 func_8009D458_jp(MessageWindow* window, s32 data, s32 priority) {
    if (func_8009D210_jp(window, 7, priority)) {
        window->requestData0 = data;
        return 1;
    }
    return 0;
}

s32 func_8009D4A0_jp(MessageWindow* window, s32 lastIndex) {
    if (mChoice_check_main_index(mChoice_Get_base_window_p()) == 0) {
        return func_8009D458_jp(window, lastIndex, 5);
    }
    return 0;
}

s32 func_8009D4F0_jp(MessageWindow* window) {
    return func_8009D4A0_jp(window, window->mainIndex);
}

s32 func_8009D510_jp(MessageWindow* window) {
    return func_8009D4A0_jp(window, 2);
}

s32 func_8009D530_jp(MessageWindow* window, s32 data, s32 priority) {
    if (func_8009D210_jp(window, 6, priority)) {
        window->requestData0 = data;
        return 1;
    }
    return 0;
}

s32 func_8009D578_jp(MessageWindow* window, s32 lastIndex, u32 setupFlag, s32 priority) {
    if (func_8009D210_jp(window, 5, priority)) {
        window->requestData0 = lastIndex;
        window->requestData1 = setupFlag;
        return 1;
    }
    return 0;
}

s32 func_8009D5CC_jp(MessageWindow* window, s32 clear) {
    s32 mainIndex = window->mainIndex;

    if (mainIndex == 6) {
        s32 lastIndex = window->lastMainIndex;
        u32 setupFlag = clear ? 1 : 0;

        return func_8009D578_jp(window, lastIndex, setupFlag, 5);
    }
    return 0;
}

s32 func_8009D620_jp(MessageWindow* window) {
    return func_8009D5CC_jp(window, 1);
}

s32 func_8009D640_jp(MessageWindow* window, s32 data, s32 priority) {
    if (func_8009D210_jp(window, 2, priority)) {
        window->requestData0 = data;
        return 1;
    }
    return 0;
}

s32 func_8009D688_jp(MessageWindow* window, s32 data, s32 priority) {
    if (func_8009D210_jp(window, 3, priority)) {
        window->requestData0 = data;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/mMsg_Set_free_str.s")

void func_8009D820_jp(MessageWindow* window, s32 slot, char* data, s32 len, s32 color) {
    mMsg_Set_free_str(window, slot, data, len);
    if (color != 0) {
        if (slot == 1) {
            window->freeStringColor[0] = color;
        } else if (slot == 2) {
            window->freeStringColor[1] = color;
        } else if (slot == 5) {
            window->freeStringColor[2] = color;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/mMsg_Set_item_str.s")

void func_8009D9A4_jp(MessageWindow* window, s32 slot, char* dst) {
    if (slot >= 0 && slot < 20 && dst != NULL) {
        s32 i;
        const char* src = (char*)window->freeString + (u32)slot * 10;
        for (i = 0; i < 10; i++) {
            dst[i] = src[i];
        }
    }
}

void func_8009DA1C_jp(MessageWindow* window, s32 slot, char* dst) {
    if (slot >= 0 && slot < 5 && dst != NULL) {
        s32 i;
        const char* src = (char*)window->itemString + (u32)slot * 10;
        for (i = 0; i < 10; i++) {
            dst[i] = src[i];
        }
    }
}

void mMsg_Set_mail_str(UNK_PTR arg0, s32 slot, char* str, s32 len) {
    MessageWindow* window = arg0;
    if (slot >= 0 && slot < 1 && str != NULL) {
        s32 src, dst, rows, width;
        u8* dst_p;
        u8* src_p;
        if (len > 0x44) len = 0x44;
        dst = 0;
        dst_p = (u8*)window->mailString + slot * 0x44;
        src_p = (u8*)str;
        rows = 0;
        width = 0;
        for (src = 0; src < len; src++) {
            u8 c = *src_p++;
            width++;
            if (c == 0xCD) {
                rows++;
                *dst_p++ = c;
                dst++;
                width = 0;
                if (dst >= 0x44 || rows > 4) break;
            } else {
                *dst_p++ = c;
                dst++;
                if (dst >= 0x44) break;
                else if (width >= 16) {
                    rows++;
                    *dst_p++ = 0xCD;
                    dst++;
                    width = 0;
                    if (dst >= 0x44 || rows > 4) break;
                }
            }
        }
        for (; dst < 0x44; dst++) *dst_p++ = 0x20;
    }
}

void func_8009DBA4_jp(MessageWindow* window, s32 messageId) {
    window->messageId = messageId;
}

s32 func_8009DBB0_jp(MessageWindow* window) {
    MessageDataHeader* data = window->messageData;
    s32 messageId = -1;

    if (window->unk_000 != 0 && data->active != 0) {
        return data->messageId;
    }
    return messageId;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009DBE0_jp.s")

s32 func_8009DC04_jp(MessageWindow* window, s32 index) {
    return func_800903A8_jp((char*)(window->messageData + 1), index);
}

s32 func_8009DC2C_jp(u8* data, s32 start, s32 end, u8 code) {
    s32 count = 0;
    s32 i = start;
    u8* cursor;
    u8 current;

    while (i < end) {
        cursor = &data[i];
        current = *cursor;
        if (current == 0x7F) {
            i += func_8009034C_jp(cursor);
        } else if (current == code) {
            count++;
            i++;
        } else {
            break;
        }
    }
    return count;
}

s32 func_8009DCD0_jp(u8* data, s32 index) {
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_8009DD04_jp(MessageWindow* window, s32 index) {
    return func_8009DCD0_jp((u8*)window->messageData + 0x10, index);
}

s32 func_8009DD2C_jp(u8* data, s32 index) {
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 1) {
            return 1;
        }
    }
    return 0;
}

s32 func_8009DD64_jp(MessageWindow* window, s32 index) {
    return func_8009DD2C_jp((u8*)window->messageData + 0x10, index);
}

s32 func_8009DD8C_jp(MessageWindow* window) {
    if (func_8009DD64_jp(window, window->savedCursor)) {
        return 1;
    }
    return 0;
}

s32 func_8009DDB8_jp(MessageWindow* window) {
    if (func_8009DD04_jp(window, window->savedCursor)) {
        return 1;
    }
    return 0;
}

s32 func_8009DDE4_jp(MessageWindow* window) {
    u8* data = (u8*)window->messageData + 0x10;
    s32 index = window->savedCursor;
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 0xD) {
            return 1;
        }
    }
    return 0;
}

f32 func_8009DE28_jp(u8* data, s32 index) {
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 3) {
            code = data[index + 2];
            return (f32)(s32)code;
        }
    }
    return 0.0f;
}

f32 func_8009DE6C_jp(MessageWindow* window, s32 index) {
    return func_8009DE28_jp((u8*)window->messageData + 0x10, index);
}

s32 func_8009DE94_jp(u8* data, s32 index, u8* r, u8* g, u8* b) {
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 5) {
            *r = data[index + 2];
            *g = data[index + 3];
            *b = data[index + 4];
            return 1;
        }
    }
    return 0;
}

s32 func_8009DEE8_jp(MessageWindow* window, s32 index, u8* r, u8* g, u8* b) {
    return func_8009DE94_jp((u8*)window->messageData + 0x10, index, r, g, b);
}

s32 func_8009DF1C_jp(u8* data, s32 index, s32* orderIndex, u16* orderValue) {
    u8 code = data[index];

    if (code == 0x7F) {
        code = data[index + 1];
        if (code == 8 || code == 9 || code == 10 || code == 11 || code == 12) {
            u16 val;

            *orderIndex = data[index + 2];
            val = (u16)data[index + 3] << 8;
            *orderValue = val | (data[index + 4] & 0xFF);
            return 1;
        }
    }
    return 0;
}

s32 func_8009DF90_jp(MessageWindow* window, s32 index, s32* orderIndex, u16* orderValue) {
    return func_8009DF1C_jp((u8*)window->messageData + 0x10, index, orderIndex, orderValue);
}

s32 func_8009DFBC_jp(u8* data, s32 index) {
    if (data[index] == 0x7F && data[index + 1] == 0x51) {
        return data[index + 2];
    }
    return 0;
}

s32 func_8009DFF4_jp(MessageWindow* window, s32 index) {
    return func_8009DFBC_jp((u8*)window->messageData + 0x10, index);
}

void func_8009E01C_jp(u8* data, s32 index, s32* bgm, s32* stop) {
    u8* code = &data[index];

    if (code[0] == 0x7F && code[1] == 0x56 && code[2] < 8 && code[3] < 3) {
        *bgm = code[2];
        *stop = code[3];
    } else {
        *bgm = 8;
        *stop = 3;
    }
}


void func_8009E084_jp(MessageWindow* window, s32 index, s32* selection, s32* style) {
    func_8009E01C_jp((u8*)window->messageData + 0x10, index, selection, style);
}

void func_8009E0B0_jp(u8* data, s32 index, s32* bgm, s32* stop) {
    u8* code = &data[index];

    if (code[0] == 0x7F && code[1] == 0x57 && code[2] < 8 && code[3] < 3) {
        *bgm = code[2];
        *stop = code[3];
    } else {
        *bgm = 8;
        *stop = 3;
    }
}


void func_8009E118_jp(MessageWindow* window, s32 index, s32* bgm, s32* stop) {
    func_8009E0B0_jp((u8*)window->messageData + 0x10, index, bgm, stop);
}

s32 func_8009E144_jp(u8* data, s32 index) {
    u8* code = &data[index];

    if (code[0] == 0x7F && code[1] == 0x58) {
        return code[2];
    }
    return 0;
}


s32 func_8009E17C_jp(MessageWindow* window, s32 index) {
    return func_8009E144_jp((u8*)window->messageData + 0x10, index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009E1A4_jp.s")

s32 func_8009E1A4_jp(u8* data, s32 index);

s32 func_8009E1D0_jp(MessageWindow* window, s32 index) {
    return func_8009E1A4_jp((u8*)window->messageData + 0x10, index);
}


s32 func_8009E1F8_jp(MessageWindow* window) {
    return func_8009E1D0_jp(window, window->savedCursor);
}

void func_8009E218_jp(u8* data, s32 index, s32* sound) {
    u8* code = &data[index];

    if (code[0] == 0x7F && code[1] == 0x59 && code[2] < 7) {
        *sound = code[2];
    } else {
        *sound = 7;
    }
}


void func_8009E264_jp(MessageWindow* window, s32 index, s32* sound) {
    func_8009E218_jp((u8*)window->messageData + 0x10, index, sound);
}

void func_8009E28C_jp(MessageWindow* window, s32 line, u8 r, u8 g, u8 b, u8 a) {
    if (line >= 0 && line < 4) {
        Color_RGBA8* color = &window->fontColor[line];

        color->r = r;
        color->g = g;
        color->b = b;
        color->a = a;
    }
}


void func_8009E2D0_jp(MessageWindow* window) {
    s32 line;

    for (line = 0; line < 4; line++) {
        func_8009E28C_jp(window, line, 50, 60, 50, 255);
    }
}

void func_8009E338_jp(MessageWindow* window) {
    window->displayLine = 0;
}


void func_8009E344_jp(MessageWindow* window) {
    window->startCursor = window->savedCursor;
    func_8009E2D0_jp(window);
    func_8009E338_jp(window);
}

void func_8009E374_jp(MessageWindow* window, f32 timer) {
    window->cursorTimer = timer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009E388_jp.s")

s32 func_8009E4C8_jp(u8* data) {
    s32 index = 0;

    do {
        if (func_8009DCD0_jp(data, index) || func_8009DD2C_jp(data, index) || func_8009E1A4_jp(data, index)) {
            index += func_800903A8_jp((char*)data, index);
            break;
        }
        index += func_800903A8_jp((char*)data, index);
    } while (index < 0x400);

    return index;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009E558_jp.s")

s32 func_8009E558_jp(MessageDataHeader* body, s32 index, s32 cut);

s32 func_8009E658_jp(MessageWindow* window, s32 index) {
    if (index >= 0 && index < 0x2DE8 && func_8009E558_jp(window->messageData, index, 0)) {
        window->savedCursor = 0;
        func_8009E344_jp(window);
        func_8009E374_jp(window, 10.0f);
        return 1;
    }
    return 0;
}

void func_8009E6B8_jp(MessageWindow* window) {
    window->nowUtter = 0;
}

void func_8009E6C4_jp(MessageWindow* window) {
    window->nowUtter = 1;
}

s32 func_8009E6D4_jp(void) {
    return mMsg_Get_base_window_p()->nowUtter;
}

extern MessageDataHeader B_80141FF0_jp;
extern f32 RO_FLT_80117294_jp;
extern void func_8009E9B4_jp(MessageWindow*);
extern void func_8009E9D0_jp(MessageWindow*);
extern void func_8009E9F8_jp(MessageWindow*);
extern void func_8009FB2C_jp(u8);
#define mMsg_init func_8009E6F8_jp
void mMsg_init(struct Game_Play* play UNUSED) {
    B_80141FF0_jp.active = FALSE;
    B_80142410_jp.unk_000 = FALSE;
    B_80142410_jp.currentMessage = 0;
    B_80142410_jp.unk_008 = 0;
    B_80142410_jp.messageData = &B_80141FF0_jp;
    B_80142410_jp.centerX = 160.0f;
    B_80142410_jp.centerY = RO_FLT_80117294_jp;
    B_80142410_jp.width = 245.0f;
    B_80142410_jp.height = 96.0f;
    B_80142410_jp.speaker = NULL;
    B_80142410_jp.speakerNameLength = 0;
    B_80142410_jp.nameplateX = 61.0f;
    B_80142410_jp.nameplateY = 64.0f;
    B_80142410_jp.showContinueButton = FALSE;
    B_80142410_jp.speakerNameColor.r = 0x32;
    B_80142410_jp.speakerNameColor.g = 0x5A;
    B_80142410_jp.speakerNameColor.b = 0;
    B_80142410_jp.speakerNameColor.a = 0xFF;
    B_80142410_jp.nameWindowColor.r = 0xA0;
    B_80142410_jp.nameWindowColor.g = 0xD7;
    B_80142410_jp.nameWindowColor.b = 0x1E;
    B_80142410_jp.nameWindowColor.a = 0xFF;
    B_80142410_jp.windowColor.r = 0xEB;
    B_80142410_jp.windowColor.g = 0xFF;
    B_80142410_jp.windowColor.b = 0xEB;
    B_80142410_jp.windowColor.a = 0xFF;
    func_8009E2D0_jp(&B_80142410_jp);
    func_8009E338_jp(&B_80142410_jp);
    B_80142410_jp.continueButtonColor.r = 0;
    B_80142410_jp.continueButtonColor.g = 0;
    B_80142410_jp.continueButtonColor.b = 255;
    B_80142410_jp.continueButtonColor.a = 0;
    B_80142410_jp.fontScaleX = 1.0f;
    B_80142410_jp.fontScaleY = 1.0f;
    B_80142410_jp.unk_1A0 = 196;
    B_80142410_jp.unk_1A4 = 66;
    B_80142410_jp.textLines = 4;
    B_80142410_jp.displayLine = 0;
    B_80142410_jp.timer = 0.0f;
    func_8009E374_jp(&B_80142410_jp, 0.0f);
    B_80142410_jp.continueButtonTimer = 0.0f;
    B_80142410_jp.startCursor = 0;
    B_80142410_jp.savedCursor = 0;
    B_80142410_jp.windowScale = 0.0f;
    B_80142410_jp.textScale = 1.0f;
    B_80142410_jp.requestedMainIndex = -1;
    B_80142410_jp.requestedPriority = 0;
    B_80142410_jp.mainIndex = 0;
    B_80142410_jp.drawFlag = 0;
    B_80142410_jp.advancePending = 0;
    B_80142410_jp.advanceEnabled = 0;
    B_80142410_jp.messageId = 0xFFFF;
    func_8009E9B4_jp(&B_80142410_jp);
    func_8009E9D0_jp(&B_80142410_jp);
    func_8009E9F8_jp(&B_80142410_jp);
    func_8009FA58_jp(0.0f);
    func_8009FB2C_jp(0);
    B_80142410_jp.flags &= ~0xC0;
    B_80142410_jp.freeStringColor[0] = 0;
    B_80142410_jp.freeStringColor[1] = 0;
    B_80142410_jp.freeStringColor[2] = 0;
}

size_t mMsg_Get_Length_String(char* str, s32 len) {
    s32 i;

    for (i = len - 1; i >= 0; i--) {
        if (str[i] != ' ') {
            break;
        }
    }

    return i + 1;
}

s32 func_8009E908_jp(MessageWindow* window) {
    if (window->mainIndex == 2 && func_8009DD8C_jp(window)) {
        return 1;
    }
    return 0;
}

s32 func_8009E94C_jp(MessageWindow* window) {
    if (window->mainIndex == 2) {
        return 1;
    }
    return 0;
}

s32 func_8009E970_jp(MessageWindow* window) {
    if (window->mainIndex == 0) {
        return 1;
    }
    return 0;
}

s32 func_8009E990_jp(MessageWindow* window) {
    return window->mainIndex == 4;
}

void func_8009E9A4_jp(MessageWindow* window) {
    window->continueCancel = 1;
}

void func_8009E9B4_jp(MessageWindow* window) {
    window->continueCancel = 0;
}

void func_8009E9C0_jp(MessageWindow* window) {
    window->forceNext = 1;
}

void func_8009E9D0_jp(MessageWindow* window) {
    window->forceNext = 0;
}

s32 func_8009E9DC_jp(MessageWindow* window) {
    return window->lockContinue;
}

void func_8009E9E8_jp(MessageWindow* window) {
    window->lockContinue = 1;
}

void func_8009E9F8_jp(MessageWindow* window) {
    window->lockContinue = 0;
}

void func_8009EA04_jp(MessageWindow* window) {
    window->flags |= 0x40;
}

s32 func_8009EA18_jp(MessageWindow* window) {
    return (window->flags & 0x80) != 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009EA2C_jp.s")

s32 func_8009EA2C_jp(char* data, s32 dst, s32 src, s32 len, s32 clear);

void func_8009EB44_jp(char* dst, const char* src, s32 len) {
    s32 i;

    for (i = 0; i < len; i++) {
        *dst++ = *src++;
    }
}

extern char D_80107B70_jp[6];
extern u8 D_80107B75_jp;
/* GameCube mMsg_Set_PlayerNameColor; native six-character name limit. */
#define mMsg_Set_PlayerNameColor func_8009EBB0_jp
s32 mMsg_Set_PlayerNameColor(char* data, s32* cursor, s32 len) {
    PrivateInfo* player = common_data.privateInfo;
    char* name = player->playerId.playerName;
    s32 nameLen = mMsg_Get_Length_String(name, PLAYER_NAME_LEN);
    s32 padding;
    s32 result;
    s32 index = *cursor;
    s32 commandLen = func_800903A8_jp(data, *cursor);
    if (nameLen > 0) {
        padding = func_8009DC2C_jp((u8*)data, *cursor + commandLen, len, 0x90);
        D_80107B75_jp = nameLen + padding;
        result = func_8009EA2C_jp(data, index + 6, index, len, 0);
        func_8009EB44_jp(data + index, D_80107B70_jp, 6);
        *cursor += 6;
    } else {
        result = len;
    }
    return result;
}

s32 mMsg_CopyPlayerName(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char* name = common_data.privateInfo->playerId.playerName;
    s32 nameLen = mMsg_Get_Length_String(name, PLAYER_NAME_LEN);
    s32 newLen = func_8009EA2C_jp(data, idx + nameLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, name, nameLen);
    return newLen;
}

s32 mMsg_CopyTalkName(struct Actor* actor, char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char name[6];
    s32 nameLen;
    s32 newLen;

    if (actor != NULL) {
        mNpc_GetNpcWorldName(name, (Npc*)actor);
        nameLen = mMsg_Get_Length_String(name, sizeof(name));
    } else {
        nameLen = 0;
    }
    newLen = func_8009EA2C_jp(data, idx + nameLen, idx + commandLen, len, 0);
    func_8009EB44_jp(data + idx, name, nameLen);
    return newLen;
}

s32 mMsg_CopyTail(struct Actor* actor, char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char* tail = actor != NULL ? mNpc_GetWordEnding(actor) : NULL;
    s32 tailLen = actor != NULL ? mMsg_Get_Length_String(tail, 4) : 0;
    s32 newLen = func_8009EA2C_jp(data, idx + tailLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, tail, tailLen);
    return newLen;
}

s32 mMsg_CopyYear(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[6];
    s32 textLen = mString_Load_YearStringFromRom(text, common_data.time.rtcTime.year);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyMonth(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[8];
    s32 textLen = mString_Load_MonthStringFromRom(text, common_data.time.rtcTime.month);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyWeek(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[5];
    s32 textLen = mString_Load_WeekStringFromRom(text, common_data.time.rtcTime.weekday);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyDay(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[8];
    s32 textLen = mString_Load_DayStringFromRom(text, common_data.time.rtcTime.day);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyHour(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[6];
    s32 textLen = mString_Load_HourStringFromRom(text, common_data.time.rtcTime.hour);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyMin(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[8];
    s32 textLen = mString_Load_MinStringFromRom(text, common_data.time.rtcTime.min);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopySec(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char text[8];
    s32 textLen = mString_Load_SecStringFromRom(text, common_data.time.rtcTime.sec);
    s32 newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, text, textLen);
    return newLen;
}

s32 mMsg_CopyFree(MessageWindow* window, s32 slot, char* data, s32 idx, s32 len) {
    if (slot < 0 || slot >= 20) {
        slot = 0;
    }

    {
        s32 commandLen = func_800903A8_jp(data, idx);
        char* free;
        s32 textLen;
        s32 newLen;
        free = window->freeString[slot];
        textLen = mMsg_Get_Length_String(free, sizeof(window->freeString[slot]));
        newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);
        func_8009EB44_jp(data + idx, free, textLen);
        return newLen;
    }
}

extern u8 D_80107B78_jp[][3];
extern char D_80107B88_jp[6];

s32 func_8009F2EC_jp(char* data, s32* cursor, s32 len, char* str, s32 color) {
    s32 strLen = mMsg_Get_Length_String(str, 10);
    s32 newLen;
    s32 initial = *cursor;
    u8* rgb = D_80107B78_jp[color];

    D_80107B88_jp[2] = rgb[0];
    D_80107B88_jp[3] = rgb[1];
    D_80107B88_jp[4] = rgb[2];
    D_80107B88_jp[5] = strLen;
    newLen = func_8009EA2C_jp(data, initial + 6, initial, len, 0);
    func_8009EB44_jp(data + initial, D_80107B88_jp, 6);
    *cursor += 6;
    return newLen;
}

s32 mMsg_CopyDetermination(MessageWindow* window, char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    char* str = window->choiceWindow.data.determinationString;
    s32 strLen = window->choiceWindow.data.determinationLenght;
    s32 newLen = func_8009EA2C_jp(data, idx + strLen, idx + commandLen, len, 0);

    func_8009EB44_jp(data + idx, str, strLen);
    return newLen;
}

s32 mMsg_CopyCountryName(char* data, s32 idx, s32 len) {
    s32 newLen;
    s32 next;
    s32 commandLen = func_800903A8_jp(data, idx);
    char* name = mLd_GetLandName();
    s32 nameLen = mMsg_Get_Length_String(name, LAND_NAME_SIZE);

    next = idx + nameLen;
    newLen = func_8009EA2C_jp(data, next, idx + commandLen, len, 0);
    func_8009EB44_jp(data + idx, name, nameLen);
    {
        char suffix[10];
        char* suffixPtr = suffix;
        s32 suffixLen;

        mString_Load_StringFromRom(suffixPtr, sizeof(suffix), 0x1E4);
        suffixLen = mMsg_Get_Length_String(suffixPtr, sizeof(suffix));
        newLen = func_8009EA2C_jp(data, next + suffixLen, next, newLen, 0);
        func_8009EB44_jp(data + next, suffixPtr, suffixLen);
    }
    return newLen;
}

s32 mMsg_CopyRamdomNumber2(char* data, s32 idx, s32 len) {
    s32 commandLen = func_800903A8_jp(data, idx);
    u16 number = get_random_timer(0, 100) % 100;
    char str[2];
    s32 textLen = mFont_UnintToString(str, number, 2, TRUE, FALSE);
    s32 newLen =
        func_8009EA2C_jp(data, idx + textLen,
                         idx + commandLen, len, FALSE);

    func_8009EB44_jp(data + idx, str, textLen);
    return newLen;
}


s32 mMsg_CopyItem(MessageWindow* window, s32 slot, char* data, s32 idx, s32 len) {
    if (slot < 0 || slot >= 5) {
        slot = 0;
    }

    {
        s32 commandLen = func_800903A8_jp(data, idx);
        char* text;
        s32 textLen;
        s32 newLen;

        text = (char*)window->itemString + (u32)slot * sizeof(window->itemString[0]);
        textLen = mMsg_Get_Length_String(text, 10);
        newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 0);
        func_8009EB44_jp(data + idx, text, textLen);
        return newLen;
    }
}

s32 func_8009F670_jp(MessageWindow* window, s32 slot, char* data, s32 idx, s32 len) {
    if (slot < 0 || slot >= 1) {
        slot = 0;
    }

    {
        s32 commandLen = func_800903A8_jp(data, idx);
        char* text;
        s32 textLen;
        s32 newLen;

        text = (char*)window->mailString + (u32)slot * sizeof(window->mailString);
        textLen = mMsg_Get_Length_String(text, sizeof(window->mailString));
        newLen = func_8009EA2C_jp(data, idx + textLen, idx + commandLen, len, 1);
        func_8009EB44_jp(data + idx, text, textLen);
        return newLen;
    }
}

extern u8 D_80107B90_jp[];

s32 func_8009F730_jp(s32 ch) {
    if (ch == 0x7F || ch == 0x80) {
        return -1;
    }
    return D_80107B90_jp[ch];
}

s32 func_8009F75C_jp(s32 ch) {
    if (ch == 0xCD) {
        return 0x53;
    }
    return func_8009F730_jp(ch);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009F790_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009F7CC_jp.s")

s32 func_8009F800_jp(MessageWindow* window) {
    Actor* speaker = window->speaker;
    s32 voice = 0;

    if (speaker != NULL && speaker->part == 3) {
        voice = *(s32*)((u8*)speaker + 0x930);
    }
    return voice;
}

void func_8009F830_jp(MessageWindow* window, s32 data, u8 code, s16 param) {
    window->voiceData = data;
    window->voiceCode = code;
    window->voiceParam = param;
    window->flags |= 0x20;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009F864_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009F8AC_jp.s")

void func_8009F9D8_jp(void) {
    sAdo_SysTrgStart(0xB);
}

void func_8009F9F8_jp(void) {
    sAdo_SysTrgStart(4);
}

void func_8009FA18_jp(void) {
    sAdo_SysTrgStart(5);
}

void func_8009FA38_jp(void) {
    sAdo_SysTrgStart(0x15);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009FA58_jp.s")

void mMsg_sound_MessageSpeedClear(void) {
    if (D_80107C90_jp != 1) {
        D_80107C90_jp = 1;
    } else if (sAdo_MessageSpeedGet() != 1) {
        sAdo_MessageSpeed(1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009FB2C_jp.s")

void mMsg_sound_bgm_make(s32 bgm, s32 stop) {
    if (bgm == 0) {
        mBGMPsComp_make_ps_quiet(D_80107C9C_jp[stop]);
    } else if (bgm == 6) {
        mBGMPsComp_make_ps_fc_quietField(D_80107C9C_jp[stop]);
    } else {
        mBGMPsComp_make_ps_demo(D_80107C94_jp[bgm], D_80107C9C_jp[stop]);
    }
}

void mMsg_sound_bgm_delete(s32 bgm, s32 stop) {
    if (bgm == 0) {
        mBGMPsComp_delete_ps_quiet();
    } else {
        mBGMPsComp_delete_ps_demo(D_80107C94_jp[bgm], D_80107C9C_jp[stop]);
    }
}

extern u16 D_80107CA4_jp[];

void func_8009FC2C_jp(s32 idx) {
    sAdo_SysTrgStart(D_80107CA4_jp[idx]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009FC5C_jp.s")

void mMsg_sound_voice_mode(MessageWindow* window) {
    sAdo_SetVoiceMode((u8)func_8009FC5C_jp(window));
}

s32 func_8009F790_jp(MessageWindow*);

void func_8009FCE0_jp(MessageWindow* window) {
    s32 spec;

    if (func_8009F790_jp(window)) {
        spec = 4;
    } else {
        spec = mNpc_GetNpcSoundSpec(window->speaker);
    }
    sAdo_SpecChange(spec);
    window->flags |= 0x10;
    window->voiceSpec = spec;
}

s32 mMsg_sound_spec_change_voice(UNK_PTR msg) {
    MessageWindow* window = msg;
    if (func_8009FC5C_jp(window) == 0) {
        func_8009FCE0_jp(window);
        return TRUE;
    }
    return FALSE;
}

void func_8009FD80_jp(MessageWindow* window) {
    if (window->flags & 0x10) {
        window->flags &= ~0x10;
    }
}

void func_8009FDA0_jp(MessageWindow* window) {
    Actor* speaker = window->speaker;

    if (speaker != NULL && speaker->part == 3 && (speaker->fgName == 0xD026 || speaker->fgName == 0xD037)) {
        sAdo_SpecChange(window->voiceSpec);
    }
}

void func_8009FDF8_jp(MessageWindow* window) {
    Actor* speaker = window->speaker;

    if (speaker != NULL && speaker->part == 3 && (speaker->fgName == 0xD026 || speaker->fgName == 0xD037)) {
        sAdo_SpecChange(7);
    }
}

void mMsg_Main_Hide(MessageWindow* window, struct Game_Play* play) {
    func_800A3190_jp(window, play);
}

void mMsg_MainSetup_Hide(MessageWindow* window, struct Game_Play* play) {
    func_8009E6F8_jp(play);
}

s32 mMsg_Main_Appear_SetScale(MessageWindow* window, struct Game_Play* play) {
    if (window->timer < 9.0f) {
        f32 scale;
        window->timer += 1.0f;
        scale = get_percent_forAccelBrake(window->timer, 0.0f, 9.0f, 0.0f, 0.0f);
        window->windowScale = scale;
        window->textScale = scale;
        return FALSE;
    } else {
        window->windowScale = 1.0f;
        window->textScale = 1.0f;
        window->timer = 0.0f;
        return TRUE;
    }
}

void mMsg_request_main_index_fromAppear(MessageWindow* window, struct Game_Play* play, s32 done) {
    if (done && func_8009D688_jp(window, 0, 5)) {
        func_8009E374_jp(window, 10.0f);
    }
}

void mMsg_Main_Appear(MessageWindow* window, struct Game_Play* play) {
    s32 done = mMsg_Main_Appear_SetScale(window, play);
    mMsg_request_main_index_fromAppear(window, play, done);
    mMsg_MainSetup_Window(window, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_8009FFB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A0110_jp.s")

s32 mMsg_MsgTimeEnd_dec(MessageWindow* window) {
    if (window->endTimer == 0) {
        return FALSE;
    }
    if (window->endTimer == 1) {
        return TRUE;
    }
    window->endTimer--;
    return FALSE;
}

void func_800A0184_jp(MessageWindow* window) {
    if (func_8009D210_jp(window, 4, 5)) {
        func_8009E344_jp(window);
        func_8009E9D0_jp(window);
    }
}

void mMsg_request_main_index_fromNormal(MessageWindow* window, struct Game_Play* play) {
    if (mMsg_MsgTimeEnd_dec(window) && func_8009E1F8_jp(window)) {
        func_800A0184_jp(window);
    } else if ((func_800A0110_jp(window) || window->forceNext) && window->lockContinue == FALSE) {
        s32 last = FALSE;
        if (func_8009DD8C_jp(window) && window->continueCancel == FALSE) {
            s32 next = window->messageId;
            if (next >= 0 && func_8009E658_jp(window, next)) {
                if (func_8009D688_jp(window, 0, 5) && !window->forceNext &&
                    !func_8009DDE4_jp(window) && !(window->flags & 2)) {
                    func_8009F9D8_jp();
                }
                func_8009E9D0_jp(window);
                func_8009DBA4_jp(window, -1);
            }
        } else if ((func_8009DD8C_jp(window) && window->continueCancel) ||
                   (last = func_8009DDB8_jp(window)) || func_8009E1F8_jp(window)) {
            if (!(window->flags & 0x80)) {
                if (last && (window->flags & 0x40)) {
                    window->flags |= 0x80;
                } else {
                    func_800A0184_jp(window);
                }
            }
        } else if (func_8009D688_jp(window, 0, 5)) {
            if (!window->forceNext && !func_8009DDE4_jp(window) && !(window->flags & 2)) {
                func_8009F9D8_jp();
            }
            func_8009E9D0_jp(window);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A03B0_jp.s")

void mMsg_Main_Normal(MessageWindow* window, struct Game_Play* play) {
    func_800A03B0_jp(window, play);
    mMsg_request_main_index_fromNormal(window, play);
    mMsg_MainSetup_Window(window, play);
    if (window->mainIndex != 2) {
        window->flags &= ~2;
    }
}

void mMsg_MainSetup_Normal(MessageWindow* window, struct Game_Play* play) {
    s32 wait = window->requestData0;
    window->mainIndex = 2;
    window->drawFlag = TRUE;
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
    window->flags &= ~0x80;
    if (wait != TRUE) {
        window->continueButtonTimer = 0.0f;
        window->continueButtonColor.a = 0;
        if (window->endTimer == 0) {
            window->showContinueButton = TRUE;
        } else {
            window->showContinueButton = FALSE;
        }
        window->advancePending = FALSE;
    }
}

s32 func_800A054C_jp(MessageWindow* window) {
    if (window->advanceEnabled && !window->advancePending && (chkTrigger(A_BUTTON) || chkTrigger(B_BUTTON))) {
        return 1;
    }
    return 0;
}

s32 mMsg_Main_Cursol_Check_ControlCursol(MessageWindow* window, s32 index) {
    u8* data = (u8*)(window->messageData + 1);
    s32 code = data[index];
    if (code == MSG_NATIVE_CONTROL_PREFIX) {
        return TRUE;
    }
    return FALSE;
}

s32 mMsg_Main_Cursol_Last_ControlCursol(MessageWindow* window, s32* cursor) {
    window->savedCursor = *cursor;
    if (window->flags & 8) {
        window->flags &= ~8;
        return 1;
    } else {
        window->flags |= 8;
        return 2;
    }
}

s32 mMsg_Main_Cursol_Continue_ControlCursol(MessageWindow* window, s32* cursor) {
    window->savedCursor = *cursor;
    if (window->flags & 8) {
        window->flags &= ~8;
        return 1;
    } else {
        window->flags |= 8;
        return 2;
    }
}

s32 mMsg_Main_Cursol_Clear_ControlCursol(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    func_8009E344_jp(window);
    func_8009E374_jp(window, 10.0f);
    return 2;
}

s32 mMsg_Main_Cursol_CursolSetTime_ControlCursol(MessageWindow* window, s32* cursor) {
    f32 timer = func_8009DE6C_jp(window, *cursor);
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    if (window->advancePending) {
        return 0;
    }
    if (timer > 0.0f) {
        window->cursorTimer = timer;
        if (window->flags & 0x100) {
            func_8009FA58_jp(1.0f);
        } else {
            func_8009FA58_jp(timer);
        }
        return 2;
    }
    return 0;
}

s32 func_800A0770_jp(MessageWindow* window, s32* cursor) {
    if (window->flags & 8) {
        window->flags &= ~8;
        *cursor += func_8009DC04_jp(window, *cursor);
        window->savedCursor = *cursor;
        return 1;
    }
    window->flags |= 8;
    window->savedCursor = *cursor;
    return 2;
}

s32 mMsg_Main_Cursol_Color_ControlCursol(MessageWindow* window, s32* cursor) {
    s32 line = window->displayLine;
    Color_RGBA8* color;
    if (line >= 0 && line < 4) {
        color = &window->fontColor[line];
    } else {
        color = &window->fontColor[0];
    }
    func_8009DEE8_jp(window, *cursor, &color->r, &color->g, &color->b);
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 mMsg_Main_Cursol_AbleCancel_ControlCursol(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    window->advanceEnabled = TRUE;
    return 0;
}

s32 mMsg_Main_Cursol_UnableCancel_ControlCursol(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    window->advancePending = FALSE;
    window->advanceEnabled = FALSE;
    return 0;
}

s32 func_800A08F8_jp(MessageWindow* window, s32* cursor, s32 type) {
    s32 index;
    u16 value;

    func_8009DF90_jp(window, *cursor, &index, &value);
    mDemo_Set_OrderValue(type, index, value);
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A0964_jp(MessageWindow* window, s32* cursor) {
    return func_800A08F8_jp(window, cursor, 0);
}

s32 func_800A0984_jp(MessageWindow* window, s32* cursor) {
    return func_800A08F8_jp(window, cursor, 4);
}

s32 func_800A09A4_jp(MessageWindow* window, s32* cursor) {
    return func_800A08F8_jp(window, cursor, 5);
}

s32 func_800A09C4_jp(MessageWindow* window, s32* cursor) {
    return func_800A08F8_jp(window, cursor, 6);
}

s32 mMsg_Main_Cursol_SetDemoOrderQuest_ControlCursol(MessageWindow* window, s32* cursor) {
    return func_800A08F8_jp(window, cursor, 9);
}

s32 func_800A0A04_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    mChoice_Change_request_main_index(&window->choiceWindow, 1);
    return 2;
}

s32 mMsg_Main_Cursol_SetNextMessage_ControlCursol(MessageWindow* window, s32* cursor, s32 index) {
    u16 next;
    u8* data = (u8*)(window->messageData + 1);
    s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
    next = data[*cursor + 2] << 8;
    next = (0xFF & data[*cursor + 3]) | next;
    if (index == 0xFF || index == choice) {
        if (next != 0xFFFF) {
            func_8009DBA4_jp(window, next);
        } else {
            func_8009E9A4_jp(window);
        }
    }
    *cursor += func_8009DC04_jp(window, *cursor);
    return FALSE;
}

s32 func_800A0B14_jp(MessageWindow* window, s32* cursor) {
    return func_800A0A60_jp(window, cursor, 0xFF);
}

s32 func_800A0B34_jp(MessageWindow* window, s32* cursor) {
    return func_800A0A60_jp(window, cursor, 0);
}

s32 func_800A0B54_jp(MessageWindow* window, s32* cursor) {
    return func_800A0A60_jp(window, cursor, 1);
}

s32 func_800A0B74_jp(MessageWindow* window, s32* cursor) {
    return func_800A0A60_jp(window, cursor, 2);
}

s32 func_800A0B94_jp(MessageWindow* window, s32* cursor) {
    return func_800A0A60_jp(window, cursor, 3);
}

/* Select one of the message control code's 2-4 message IDs. */
s32 func_800A0BB4_jp(MessageWindow* window, s32* cursor, s32 count) {
    u16 next[4];
    u8* data = (u8*)(window->messageData + 1);
    s32 index = get_random_timer(0, count);
    s32 i;
    for (i = 0; i < count; i++) {
        next[i] = data[*cursor + i * 2 + 2] << 8;
        next[i] = next[i] | (0xFF & data[*cursor + i * 2 + 3]);
    }
    if (index < 0 || index >= count) {
        index = 0;
    }
    func_8009DBA4_jp(window, next[index]);
    *cursor += func_8009DC04_jp(window, *cursor);
    return FALSE;
}

s32 func_800A0BB4_jp(MessageWindow*, s32*, s32);

s32 func_800A0D94_jp(MessageWindow* window, s32* cursor) {
    return func_800A0BB4_jp(window, cursor, 2);
}

s32 func_800A0DB4_jp(MessageWindow* window, s32* cursor) {
    return func_800A0BB4_jp(window, cursor, 3);
}

s32 func_800A0DD4_jp(MessageWindow* window, s32* cursor) {
    return func_800A0BB4_jp(window, cursor, 4);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A0DF4_jp.s")

s32 func_800A0DF4_jp(MessageWindow*, s32*, s32);

s32 func_800A0FCC_jp(MessageWindow* window, s32* cursor) {
    return func_800A0DF4_jp(window, cursor, 2);
}

s32 func_800A0FEC_jp(MessageWindow* window, s32* cursor) {
    return func_800A0DF4_jp(window, cursor, 3);
}

s32 func_800A100C_jp(MessageWindow* window, s32* cursor) {
    return func_800A0DF4_jp(window, cursor, 4);
}

s32 mMsg_Main_Cursol_SetForceNext_ControlCursol(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    func_8009E9C0_jp(window);
    return 0;
}

s32 func_800A1078_jp(MessageWindow* window, s32* cursor) {
    MessageDataHeader* message = window->messageData;
    char* data = (char*)(message + 1);
    message->length = func_8009EBB0_jp(data, cursor, message->length);
    message->length = mMsg_CopyPlayerName(data, *cursor, message->length);
    return 0;
}

s32 func_800A10D8_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyTalkName(window->speaker, (char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A1124_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyTail(window->speaker, (char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A1170_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyYear((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A11B4_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyMonth((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A11F8_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyWeek((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A123C_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyDay((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A1280_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyHour((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A12C4_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyMin((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A1308_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopySec((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A134C_jp(MessageWindow* window, s32 index, s32 slot) {
    MessageDataHeader* data = window->messageData;
    s32 len = data->length;
    window->messageData->length = mMsg_CopyFree(window, slot, (char*)(data + 1), index, len);
    return 0;
}

s32 func_8009F2EC_jp(char*, s32*, s32, char*, s32);
s32 func_800A134C_jp(MessageWindow*, s32, s32);

s32 func_800A1394_jp(MessageWindow* window, s32* cursor, s32 slot, s32 color) {
    if (color != 0) {
        MessageDataHeader* data = window->messageData;
        data->length = func_8009F2EC_jp((char*)(data + 1), cursor, data->length, (char*)window->freeString + (u32)slot * 10, color);
    }
    func_800A134C_jp(window, *cursor, slot);
    return 0;
}

s32 func_800A141C_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 0);
}

s32 func_800A1444_jp(MessageWindow* window, s32* cursor) {
    return func_800A1394_jp(window, cursor, 1, window->freeStringColor[0]);
}

s32 func_800A1468_jp(MessageWindow* window, s32* cursor) {
    return func_800A1394_jp(window, cursor, 2, window->freeStringColor[1]);
}

s32 func_800A148C_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 3);
}

s32 func_800A14B4_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 4);
}

s32 func_800A14DC_jp(MessageWindow* window, s32* cursor) {
    return func_800A1394_jp(window, cursor, 5, window->freeStringColor[2]);
}

s32 func_800A1500_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 6);
}

s32 func_800A1528_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 7);
}

s32 func_800A1550_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 8);
}

s32 func_800A1578_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 9);
}

s32 func_800A15A0_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 10);
}

s32 func_800A15C8_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 11);
}

s32 func_800A15F0_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 12);
}

s32 func_800A1618_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 13);
}

s32 func_800A1640_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 14);
}

s32 func_800A1668_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 15);
}

s32 func_800A1690_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 16);
}

s32 func_800A16B8_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 17);
}

s32 func_800A16E0_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 18);
}

s32 func_800A1708_jp(MessageWindow* window, s32* cursor) {
    return func_800A134C_jp(window, *cursor, 19);
}

s32 func_800A1730_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyDetermination(window, (char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 func_800A1774_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyCountryName((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 mMsg_CopyRamdomNumber2(char*, s32, s32);

s32 func_800A17B8_jp(MessageWindow* window, s32* cursor) {
    window->messageData->length = mMsg_CopyRamdomNumber2((char*)(window->messageData + 1), *cursor, window->messageData->length);
    return 0;
}

s32 mMsg_CopyItem(MessageWindow*, s32, char*, s32, s32);

s32 func_800A17FC_jp(MessageWindow* window, s32 index, s32 slot) {
    MessageDataHeader* data = window->messageData;
    s32 len = data->length;
    window->messageData->length = mMsg_CopyItem(window, slot, (char*)(data + 1), index, len);
    return 0;
}

s32 func_800A17FC_jp(MessageWindow*, s32, s32);

s32 func_800A1844_jp(MessageWindow* window, s32* cursor) {
    return func_800A17FC_jp(window, *cursor, 0);
}

s32 func_800A186C_jp(MessageWindow* window, s32* cursor) {
    return func_800A17FC_jp(window, *cursor, 1);
}

s32 func_800A1894_jp(MessageWindow* window, s32* cursor) {
    return func_800A17FC_jp(window, *cursor, 2);
}

s32 func_800A18BC_jp(MessageWindow* window, s32* cursor) {
    return func_800A17FC_jp(window, *cursor, 3);
}

s32 func_800A18E4_jp(MessageWindow* window, s32* cursor) {
    return func_800A17FC_jp(window, *cursor, 4);
}

s32 func_800A190C_jp(MessageWindow* window, s32 index, s32 slot) {
    MessageDataHeader* data = window->messageData;
    s32 len = data->length;
    window->messageData->length = func_8009F670_jp(window, slot, (char*)(data + 1), index, len);
    return 0;
}

s32 func_800A1954_jp(MessageWindow* window, s32* cursor) {
    return func_800A190C_jp(window, *cursor, 0);
}

s32 func_800A197C_jp(MessageWindow* window, s32* cursor, s8 destiny) {
    *cursor += func_8009DC04_jp(window, *cursor);
    mDemo_Set_change_player_destiny(destiny);
    return 0;
}

s32 func_800A19C4_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 0);
}

s32 func_800A19E4_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 1);
}

s32 func_800A1A04_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 2);
}

s32 func_800A1A24_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 3);
}

s32 func_800A1A44_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 4);
}

s32 func_800A1A64_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 5);
}

s32 func_800A1A84_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 6);
}

s32 func_800A1AA4_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 7);
}

s32 func_800A1AC4_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 8);
}

s32 func_800A1AE4_jp(MessageWindow* window, s32* cursor) {
    return func_800A197C_jp(window, cursor, 9);
}

void func_8009FB2C_jp(u8);

s32 func_800A1B04_jp(MessageWindow* window, s32* cursor, u8 status) {
    *cursor += func_8009DC04_jp(window, *cursor);
    func_8009FB2C_jp(status);
    return 0;
}

s32 func_800A1B4C_jp(MessageWindow* window, s32* cursor) {
    return func_800A1B04_jp(window, cursor, 0);
}

s32 func_800A1B6C_jp(MessageWindow* window, s32* cursor) {
    return func_800A1B04_jp(window, cursor, 1);
}

s32 func_800A1B8C_jp(MessageWindow* window, s32* cursor) {
    return func_800A1B04_jp(window, cursor, 2);
}

s32 func_800A1BAC_jp(MessageWindow* window, s32* cursor) {
    return func_800A1B04_jp(window, cursor, 3);
}

s32 func_800A1BCC_jp(MessageWindow* window, s32* cursor) {
    return func_800A1B04_jp(window, cursor, 4);
}

s32 func_800A1BEC_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A1C24_jp(MessageWindow* window, s32* cursor) {
    if (func_8009DFF4_jp(window, *cursor)) {
        window->flags &= ~1;
    } else {
        window->flags |= 1;
    }
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    return 0;
}

s32 func_800A1CA4_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A1CDC_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A1D14_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A1D4C_jp(MessageWindow* window, s32* cursor) {
    if (window->flags & 8) {
        window->flags &= ~8;
        *cursor += func_8009DC04_jp(window, *cursor);
        window->savedCursor = *cursor;
        window->flags |= 2;
        return 1;
    }
    window->flags |= 8;
    window->savedCursor = *cursor;
    return 2;
}

void func_8009FB54_jp(s32, s32);

s32 func_800A1DD0_jp(MessageWindow* window, s32* cursor) {
    s32 id;
    s32 setting;

    func_8009E084_jp(window, *cursor, &id, &setting);
    func_8009FB54_jp(id, setting);
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    return 0;
}

void func_8009FBD8_jp(s32, s32);

s32 func_800A1E38_jp(MessageWindow* window, s32* cursor) {
    s32 id;
    s32 setting;

    func_8009E118_jp(window, *cursor, &id, &setting);
    func_8009FBD8_jp(id, setting);
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    return 0;
}

s32 mMsg_Main_Cursol_MsgTimeEnd_ControlCursol(MessageWindow* window, s32* cursor) {
    window->savedCursor = *cursor;
    if (window->flags & 8) {
        s32 time = func_8009E17C_jp(window, *cursor);
        if (time > 0) {
            time--;
        }
        window->endTimer = (time << 1) + 1;
        window->flags &= ~8;
        return 1;
    } else {
        window->flags |= 8;
        return 2;
    }
}

s32 func_800A1F1C_jp(MessageWindow* window, s32* cursor) {
    s32 id;

    func_8009E264_jp(window, *cursor, &id);
    func_8009FC2C_jp(id);
    *cursor += func_8009DC04_jp(window, *cursor);
    window->savedCursor = *cursor;
    return 0;
}

s32 func_800A1F7C_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    return 0;
}

s32 func_800A1FB4_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    window->flags |= 2;
    return 0;
}

s32 func_800A2000_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    func_8009FDA0_jp(window);
    return 0;
}

s32 func_800A204C_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    func_8009FDF8_jp(window);
    return 0;
}

s32 func_800A2098_jp(MessageWindow* window, s32* cursor) {
    *cursor += func_8009DC04_jp(window, *cursor);
    mChoice_no_b_set(mChoice_Get_base_window_p());
    return 0;
}

s32 mMsg_Main_Cursol_GiveOpen_ControlCursol(MessageWindow* window, s32* cursor) {
    if (mMsg_Check_give_item()) {
        *cursor += func_8009DC04_jp(window, *cursor);
        window->savedCursor = *cursor;
        return 0;
    } else {
        window->savedCursor = *cursor;
        return 2;
    }
}

s32 mMsg_Main_Cursol_GiveClose_ControlCursol(MessageWindow* window, s32* cursor) {
    if (!mMsg_Check_give_item()) {
        *cursor += func_8009DC04_jp(window, *cursor);
        window->savedCursor = *cursor;
        return 0;
    } else {
        window->savedCursor = *cursor;
        return 2;
    }
}

s32 mMsg_Main_Cursol_Proc_ControlCursol(MessageWindow* window, s32* cursor) {
    u8* data = (u8*)(window->messageData + 1);
    u8* control = data + *cursor;
    s32 prefix = control[0];
    if (prefix == MSG_NATIVE_CONTROL_PREFIX) {
        s32 type = control[1];
        if (type < 0 || type >= MSG_NATIVE_CONTROL_COUNT || D_80107CB8_jp[type] == NULL) {
            return 0;
        } else {
            return D_80107CB8_jp[type](window, cursor);
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A223C_jp.s")

void mMsg_request_main_index_fromCursol(MessageWindow* window, s32 result) {
    if (result == 0) {
        func_8009D640_jp(window, 0, 5);
    }
}

s32 func_800A223C_jp(MessageWindow*);
void func_800A3190_jp(MessageWindow*, struct Game_Play*);

void mMsg_Main_Cursol(MessageWindow* window, struct Game_Play* play) {
    mMsg_request_main_index_fromCursol(window, func_800A223C_jp(window));
    func_800A3190_jp(window, play);
    if (window->mainIndex != 3) {
        window->flags &= ~0x100;
    }
}

void mMsg_MainSetup_Cursol(MessageWindow* window, struct Game_Play* play) {
    s32 wait = window->requestData0;
    window->mainIndex = 3;
    window->drawFlag = TRUE;
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
    window->endTimer = 0;
    window->flags &= ~8;
    if (wait != TRUE) {
        window->showContinueButton = FALSE;
    }
    window->hideChoiceWindowTimer = 0;
}

s32 mMsg_Main_Disappear_SetScale(MessageWindow* window, struct Game_Play* play) {
    if (window->timer < 9.0f) {
        f32 scale;
        window->timer += 1.0f;
        scale = 1.0f - get_percent_forAccelBrake(window->timer, 0.0f, 9.0f, 0.0f, 0.0f);
        window->windowScale = scale;
        window->textScale = scale;
        return FALSE;
    } else {
        window->windowScale = 0.0f;
        window->textScale = 0.0f;
        window->timer = 0.0f;
        return TRUE;
    }
}

void func_800A2620_jp(MessageWindow* window, s32 result) {
    if (result != 0) {
        func_8009D210_jp(window, 0, 5);
    }
}

s32 func_800A2588_jp(MessageWindow*, struct Game_Play*);

void func_800A2648_jp(MessageWindow* window, struct Game_Play* play) {
    func_800A2620_jp(window, func_800A2588_jp(window, play));
    func_800A3190_jp(window, play);
}

void mMsg_MainSetup_Disappear(MessageWindow* window, struct Game_Play* play) {
    func_8009FD80_jp(window);
    window->mainIndex = 4;
    window->drawFlag = TRUE;
    window->showContinueButton = FALSE;
    window->windowScale = 1.0f;
    window->textScale = 1.0f;
    window->timer = 0.0f;
    if (mDemo_Get_use_zoom_sound()) {
        if (!mDemo_Get_camera()) {
            func_8009FA18_jp();
        } else {
            func_8009FA38_jp();
        }
    }
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
}

void mMsg_request_main_index_fromAppear_wait(MessageWindow* window,
                      struct Game_Play* play, s32 done) {
    if (done) {
        s32 lastIndex = window->lastMainIndex;

        if (lastIndex == 3) {
            if (func_8009D688_jp(window, TRUE, 5)) {
                return;
            }
        } else {
            func_8009D640_jp(window, TRUE, 5);
        }
    }
}

void func_8009FCB8_jp(MessageWindow*);
s32 func_8009FE90_jp(MessageWindow*, struct Game_Play*);

void mMsg_Main_Appear_wait(MessageWindow* window, struct Game_Play* play) {
    if (!(window->flags & 4)) {
        window->flags |= 4;
        func_8009F9F8_jp();
        mMsg_sound_spec_change_voice(window);
        func_8009FCB8_jp(window);
    }
    func_800A272C_jp(window, play, func_8009FE90_jp(window, play));
    func_800A3190_jp(window, play);
}

void mMsg_MainSetup_Appear_wait(MessageWindow* window, Game_Play* play UNUSED) {
    if (window->requestData1 & 1) {
        func_8009E344_jp(window);
    }
    window->lastMainIndex = window->requestData0;
    window->mainIndex = 5;
    window->drawFlag = TRUE;
    window->flags &= ~4;
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
    window->windowScale = 0.0f;
    window->textScale = 0.0f;
    window->timer = 0.0f;
}

void mMsg_Main_Wait(MessageWindow* window, struct Game_Play* play) {
    func_800A3190_jp(window, play);
}

void mMsg_MainSetup_Wait(MessageWindow* window, Game_Play* play UNUSED) {
    window->lastMainIndex = window->requestData0;
    window->mainIndex = 6;
    window->drawFlag = FALSE;
    window->windowScale = 0.0f;
    window->textScale = 0.0f;
    window->timer = 0.0f;
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
}

void mMsg_request_main_index_fromDisappear_wait(MessageWindow* window, s32 result) {
    if (result != 0) {
        func_8009D530_jp(window, window->lastMainIndex, 5);
    }
}

void mMsg_Main_Disappear_wait(MessageWindow* window, struct Game_Play* play) {
    mMsg_request_main_index_fromDisappear_wait(window, func_800A2588_jp(window, play));
    func_800A3190_jp(window, play);
}

void mMsg_MainSetup_Disappear_wait(MessageWindow* window, Game_Play* play UNUSED) {
    window->lastMainIndex = window->requestData0;
    window->mainIndex = 7;
    window->drawFlag = TRUE;
    window->windowScale = 1.0f;
    window->textScale = 1.0f;
    window->timer = 0.0f;
    func_8009FA18_jp();
    window->requestedMainIndex = -1;
    window->requestedPriority = 4;
}

void mMsg_SetMatrix(MessageWindow* window,
                      struct Game_Play* play, s32 mode) {
    GraphicsContext* graph = play->state.gfxCtx;
    f32 scale = window->windowScale;
    f32 x = (window->centerX - 160.0f) * 16.0f;
    f32 y = (120.0f - window->centerY) * 16.0f;

    Matrix_push();
    Matrix_translate(x, y, 0.0f, 1);
    Matrix_scale(scale, scale, scale, 1);

    OPEN_DISPS(graph);

    if (mode == 1) {
        gSPMatrix(FONT_DISP++, _Matrix_to_Mtx_new(graph),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    } else {
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(graph),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }

    CLOSE_DISPS(graph);
}

void func_800A2AB0_jp(void) {
    Matrix_pull();
}

void mMsg_DrawNameWindow(MessageWindow* window,
                      struct Game_Play* play, s32 mode) {
    GraphicsContext* graph = play->state.gfxCtx;

    OPEN_DISPS(graph);

    if (mode == 1) {
        gDPSetPrimColor(FONT_DISP++, 0, 255,
                        window->nameWindowColor.r,
                        window->nameWindowColor.g,
                        window->nameWindowColor.b, 255);
        gSPDisplayList(FONT_DISP++, D_8010AD28_jp);
    } else {
        gDPSetPrimColor(POLY_OPA_DISP++, 0, 255,
                        window->nameWindowColor.r,
                        window->nameWindowColor.g,
                        window->nameWindowColor.b, 255);
        gSPDisplayList(POLY_OPA_DISP++, D_8010AD28_jp);
    }

    CLOSE_DISPS(graph);
}

void mMsg_DrawWindowClientName(MessageWindow* window, Game* game, s32 mode) {
    char name[ANIMAL_NAME_LEN];
    mNpc_GetNpcWorldName(name, (Npc*)window->speaker);
    mFont_SetLineStrings_AndSpace(game, name, window->speakerNameLength, window->nameplateX, window->nameplateY,
        window->speakerNameColor.r, window->speakerNameColor.g, window->speakerNameColor.b, window->speakerNameColor.a,
        FALSE, FALSE, TRUE, 1.0f, 1.0f, mode);
}

void mMsg_DrawWindowTurnButton(MessageWindow* window, Game* game, s32 mode) {
    if (window->showContinueButton != FALSE && window->lockContinue == FALSE) {
        mFont_SetMarkChar(game, 3, 257.0f, 136.0f,
            window->continueButtonColor.r, window->continueButtonColor.g, window->continueButtonColor.b,
            window->continueButtonColor.a, FALSE, 1.0f, 1.0f, mode);
    }
}

void mMsg_DrawWindowBody(MessageWindow* window,
                      struct Game_Play* play, s32 mode) {
    GraphicsContext* graph = play->state.gfxCtx;
    Color_RGBA8* color;

    OPEN_DISPS(graph);

    if (mode == 1) {
        gSPDisplayList(FONT_DISP++, D_8010AD98_jp);

        color = &window->windowColor;
        gDPSetPrimColor(FONT_DISP++, 0, 255,
                        color->r, color->g, color->b, color->a);

        gSPDisplayList(FONT_DISP++, D_8010A7C0_jp);

        if (window->showSpeakerName) {
            func_800A2AD0_jp(window, play, mode);
            mMsg_DrawWindowClientName(window, &play->state, mode);
        }

        mMsg_DrawWindowTurnButton(window, &play->state, mode);
    } else {
        gSPDisplayList(POLY_OPA_DISP++, D_8010AD98_jp);

        color = &window->windowColor;
        gDPSetPrimColor(POLY_OPA_DISP++, 0, 255,
                        color->r, color->g, color->b, color->a);

        gSPDisplayList(POLY_OPA_DISP++, D_8010A7C0_jp);

        if (window->showSpeakerName) {
            func_800A2AD0_jp(window, play, mode);
            mMsg_DrawWindowClientName(window, &play->state, mode);
        }

        mMsg_DrawWindowTurnButton(window, &play->state, mode);
    }

    CLOSE_DISPS(graph);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A2EAC_jp.s")

void mMsg_MainSetup_Window(MessageWindow* window, struct Game_Play* play) {
    s32 index = window->requestedMainIndex;
    if (index >= 0 && index < 8) {
        void (*proc)(MessageWindow*, struct Game_Play*) = D_8010AE00_jp[index];
        if (proc != NULL) {
            proc(window, play);
        }
    }
}

void mMsg_Main_Window(MessageWindow* window, struct Game_Play* play) {
    s32 index = window->mainIndex;
    if (index >= 0 && index < 8) {
        void (*proc)(MessageWindow*, struct Game_Play*) = D_8010AE20_jp[index];
        if (proc != NULL) {
            proc(window, play);
        }
    }
}

void func_800A3220_jp(MessageWindow* window, struct Game_Play* play) {
    if (window->drawFlag && window->unk_000) {
        mFont_SetMatrix(play->state.gfxCtx, 1);
        func_800A29B0_jp(window, play, 1);
        func_800A2CE4_jp(window, play, 1);
        func_800A2AB0_jp();
        mFont_UnSetMatrix(play->state.gfxCtx, 1);
        if (window->messageData->active) {
            func_800A2EAC_jp(window, play);
        }
        mChoice_Draw(&window->choiceWindow, (Game*)play, 1);
    }
}

void func_8009E6F8_jp(struct Game_Play*);

void mMsg_ct(struct Game_Play* play) {
    func_8009E6F8_jp(play);
    mChoice_ct(&B_801425C0_jp, (struct Game*)play);
}


void func_800A3304_jp(struct Game_Play* play) {
    mChoice_dt(&B_801425C0_jp, (struct Game*)play);
}

void mMsg_debug_draw(gfxprint* printer) {
    if (B_80142410_jp.messageData != NULL) {
        gfxprint_color(printer, 245, 255, 250, 255);
        gfxprint_locate8x8(printer, 3, 6);
        gfxprint_printf(printer, RO_STR_80117290_jp, B_80142410_jp.messageData->messageId);
    }
}

void func_800A31D8_jp(MessageWindow*, struct Game_Play*);

void mMsg_Main(struct Game_Play* play) {
    func_800A31D8_jp(&B_80142410_jp, play);
    mChoice_Main(&B_801425C0_jp, (struct Game*)play);
}

void mMsg_Draw(struct Game_Play* game_play) {
    func_800A3220_jp(&B_80142410_jp, game_play);
}

void mMsm_ClearRecord(MuseumRecord* record) {
    bzero(record, sizeof(MuseumRecord));
}

void func_800A3420_jp(mMl_unk_00* sender) {
    mPr_ClearPersonalID(&sender->personalID);
    mPr_CopyPlayerName(sender->personalID.playerName, D_8010AE40_jp);
    sender->type = MAIL_NAME_NUM;
}

void func_800A345C_jp(Mail_c* mail, PersonalID_c* recipient, u16 present, s32 handbill) {
    s32 headerBackStart;

    mMl_clear_mail(mail);
    mHandbill_Load_HandbillFromRom(mail->content.header, &headerBackStart, mail->content.footer, mail->content.body,
                                  handbill);
    mail->content.headerBackStart = headerBackStart;
    mail->content.font = 0;
    mail->content.mailType = 0;
    mPr_CopyPersonalID(&mail->header.recipient.personalID, recipient);
    mail->header.recipient.type = MAIL_NAME_TYPE_PLAYER;
    func_800A3420_jp(&mail->header.sender);
    mail->present = present;
    mail->content.paperType = 0x18;
}

s32 func_800A34E8_jp(PersonalID_c* recipient, s32 player, Mail_c* mail, u16 present, s32 handbill) {
    mHm_hs_c* home;
    UNUSED s32 pad;
    s32 mailboxIdx;
    s32 result = FALSE;
    UNUSED s32 tailPad;

    home = &common_data.save.homes[mHS_get_arrange_idx(player)];
    if (mPr_CheckCmpPersonalID(recipient, &home->ownerID) == TRUE) {
        mailboxIdx = mMl_chk_mail_free_space(home->mailbox, HOME_MAILBOX_SIZE);
        if (mailboxIdx != -1) {
            func_800A345C_jp(mail, recipient, present, handbill);
            mMl_copy_mail(&home->mailbox[mailboxIdx], mail);
            result = TRUE;
        }
    }
    return result;
}

s32 func_800A35C8_jp(PersonalID_c* recipient, s32 player, u16 present, s32 handbill) {
    Mail_c* mail = &B_80142730_jp;
    s32 result = func_800A34E8_jp(recipient, player, mail, present, handbill);
    if (result != TRUE && mPO_get_keep_mail_sum() < 5) {
        func_800A345C_jp(mail, recipient, present, handbill);
        result = mPO_receipt_proc(mail, 0);
    }
    return result;
}

void func_800A3658_jp(void) {
    PrivateInfo* priv = common_data.save.saveFilePrivateInfo;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, priv++) {
        if (!mPr_NullCheckPersonalID(&priv->playerId) && !mPr_CheckMuseumAddress(priv)) {
            priv->museumRecord.sendInfoMail = TRUE;
        }
    }
}

void mMsm_SendInformationMail(void) {
    PrivateInfo* priv = common_data.save.saveFilePrivateInfo;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, priv++) {
        if (!mPr_NullCheckPersonalID(&priv->playerId) && mPr_CheckMuseumInfoMail(priv)) {
            if (func_800A34E8_jp(&priv->playerId, i, &B_80142730_jp, 0, 0xBD) == TRUE) {
                priv->museumRecord.contacted = TRUE;
                priv->museumRecord.sendInfoMail = FALSE;
            }
        }
    }
}

void func_800A3784_jp(u16* item) {
    *item = func_800C2CC8_jp(D_8010AE48_jp[(s32)(fqrand() * 2.0f)]);
}

s32 func_800A37D0_jp(u16 item) {
    s32 i;
    if (item >= 0x1E3C && item < 0x1EA0) {
        i = ((s32)item - 0x1E3C) >> 2;
    } else {
        i = 0;
    }
    return D_8010AE50_jp[i];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A3810_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A3A5C_jp.s")

s32 func_800A3B84_jp(u16* items, u32* collision) {
    u8 count = 0;
    s32 i;

    if (items != NULL && collision != NULL) {
        for (i = 0; i < 0x100; i++, items++, collision++) {
            if (*items == 0 && func_80072880_jp(*collision & 0x3F)) {
                count++;
            }
        }
    }
    return count;
}

u8 func_800A3C18_jp(u16* items, u32* collision, u16* mask) {
    u8 count = 0;
    s32 x, z;
    if (items != NULL && collision != NULL) {
        for (z = 0; z < 16; z++, mask++) {
            for (x = 0; x < 16; x++, items++, collision++) {
                if (((*mask >> x) & 1) != 1 && *items == 0 && func_80072880_jp(*collision & 0x3F)) {
                    count++;
                }
            }
        }
    }
    return count;
}

void mMsm_DepositItemBlock_cancel(u16* items, u16 item, u32* collision,
                      u16* deposit, u16* cancel, u8 count) {
    s32 selected = (s32)(fqrand() * count);
    s32 z;

    for (z = 0; z < 16; z++, deposit++, cancel++) {
        s32 x;

        for (x = 0; x < 16; x++, items++, collision++) {
            if (((*cancel >> x) & 1) != TRUE &&
                *items == 0 &&
                func_80072880_jp(*collision & 0x3F)) {
                if (selected == 0) {
                    *items = item;
                    z = 16;
                    *deposit |= 1 << x;
                    break;
                } else {
                    selected--;
                }
            }

        }

    }
}

void mMsm_DepositItemBlock(u16* items, u16 item, s32 bx, s32 bz,
                      u16* deposit, u8 count) {
    u32* collision = (u32*)mFI_GetBkNum2ColTop(bx, bz);
    s32 selected = (s32)(fqrand() * count);
    s32 i;

    for (i = 0; i < 0x100; i++, items++, collision++) {
        if (*items == 0 &&
            func_80072880_jp(*collision & 0x3F)) {
            if (selected == 0) {
                if (item != 0x2512) {
                    *items = item;
                    deposit[i >> 4] |= 1 << (i & 15);
                } else {
                    s32 hole = func_80072828_jp(bx, bz, i & 15, i >> 4);

                    if (hole != -1) {
                        *items = 0x2A + hole;
                    }
                }
                break;
            } else {
                selected--;
            }
        }

    }
}

void func_800A3F70_jp(u16* items, u32* collision, u16* selected, u16* mask, u8 count) {
    func_800A3CF0_jp(items, 0x2511, collision, selected, mask, count);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A3FB4_jp.s")

s32 func_800A4184_jp(u8* flags, u16 item, s32 bit) {
    s32 result = FALSE;
    if (item == 0x2511) {
        *flags |= 1 << bit;
        result = TRUE;
    }
    return result;
}

u8 func_800A41BC_jp(u8 flags) {
    u8 count = 0;
    s32 bit;
    for (bit = 0; bit < 5; bit++) {
        if (((flags >> (bit + 1)) & 1) == 1) {
            count++;
        }
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A4254_jp.s")

void mMsr_Mushtime2Rtc(lbRTC_time_c* dst, NativeMushroomTime* src) {
    dst->year = src->year;
    dst->month = src->month;
    dst->day = src->day;
    dst->hour = src->hour;
    dst->min = src->hourQuarter * 15;
    dst->sec = 0;
    dst->weekday = lbRTC_Week(dst->year, dst->month, dst->day);
}

void mMsr_Rtc2MushTime(NativeMushroomTime* dst, lbRTC_time_c* src) {
    dst->year = src->year;
    dst->month = src->month;
    dst->day = src->day;
    dst->hour = src->hour;
    dst->hourQuarter = src->min / 15;
}

s32 mMsr_CheckMushroomDay(void) {
    if (mEv_check_status(NATIVE_MUSHROOM_SEASON, NATIVE_EVENT_ACTIVE) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mMsr_Set15Minites; preserve native N64 constants and flow. */
void func_800A4508_jp(lbRTC_time_c* dst, lbRTC_time_c* src) {
    extern u8 D_8010AEC8_jp[4];
    s32 i;

    lbRTC_TimeCopy(dst, src);

    for (i = 0; i < 4; i++) {
        if (dst->min >= D_8010AEC8_jp[i]) {
            dst->min = D_8010AEC8_jp[i];
            break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A456C_jp.s")

u8 mMsr_GetBlockClearAbleMushroomNum(u16* items, u16* deposit, u16* candidates) {
    u8 count = 0;
    s32 z, x;
    if (items != NULL && deposit != NULL && candidates != NULL) {
        for (z = 0; z < 16; z++, deposit++, candidates++) {
            for (x = 0; x < 16; x++, items++) {
                if (*items == ITM_FOOD_MUSHROOM && mFI_GetLineDeposit(deposit, x) == FALSE) {
                    *candidates |= 1 << x;
                    count++;
                }
            }
        }
    }
    return count;
}

void mMsr_SetShareNum(u8* share, u8* candidates,
                      s32 blocks, s32 total, s32 clear) {
    u8* shareStart = share;
    u8* candidateStart = candidates;
    s32 assigned;
    s32 i;

    while (total != 0 && blocks != 0 && clear > blocks) {
        share = shareStart;
        candidates = candidateStart;
        assigned = 0;

        for (i = 0; i < 30; i++) {
            if (*candidates - *share > 0) {
                assigned++;
                (*share)++;

                if (*candidates <= *share) {
                    blocks--;
                }
            }

            share++;
            candidates++;
        }

        if (assigned == 0) {
            break;
        }

        clear -= assigned;
        total -= assigned;
    }

    while (clear != 0 && blocks != 0 && total != 0) {
        s32 selected;

        share = shareStart;
        candidates = candidateStart;
        selected = (s32)(fqrand() * blocks);

        for (i = 0; i < 30; i++) {
            if (*candidates - *share > 0) {
                if (selected == 0) {
                    clear--;
                    (*share)++;
                    total--;

                    if (*candidates <= *share) {
                        blocks--;
                    }
                    break;
                }

                selected--;
            }

            share++;
            candidates++;
        }
    }
}

void func_800A49E8_jp(u16* dst, u16* mask) {
    s32 row, col;
    for (row = 0; row < 16; row++, mask++) {
        for (col = 0; col < 16; col++, dst++) {
            if (((*mask >> col) & 1) == 1) {
                *dst = 0;
            }
        }
    }
}

void func_800A4A84_jp(u16* dst, u16* mask, u8* enabled) {
    s32 i;
    for (i = 0; i < 30; i++, dst += 256, mask += 16, enabled++) {
        if (*enabled > 0) {
            func_800A49E8_jp(dst, mask);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A4B00_jp.s")

void mMsr_FirstClearMushroom(void) {
    s32 clear;
    lbRTC_time_c savedTime;
    NativeMushroomTime* saved =
        (NativeMushroomTime*)common_data.save.unk_0F83C;
    lbRTC_time_c* now = &common_data.time.rtcTime;

    mMsr_Mushtime2Rtc(&savedTime, saved);

    if (lbRTC_IsEqualTime(&savedTime, &D_8010AEC0_jp, 0x7F) == TRUE) {
        lbRTC_TimeCopy(&savedTime, now);
    }

    clear = func_800A456C_jp(now, &savedTime);

    if (clear > 0) {
        func_800A4B00_jp(clear, 0, 0);
    }

    if (lbRTC_IsEqualTime(&savedTime, now, 0x70) == FALSE) {
        saved->active = TRUE;
    }

    mMsr_Rtc2MushTime(saved, now);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A4DC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A4E74_jp.s")

u8 func_800A4F38_jp(u16* items) {
    extern s32 func_800A4E74_jp(u16*, u8, u8);
    u8 count = 0;
    u8 z;
    u8 x;
    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++, items++) {
            if (func_800A4E74_jp(items, x, z) == TRUE) {
                count++;
            }
        }
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A4FD0_jp.s")

void mMsr_SetBlockMashroom(u16* items, u8 count) {
    s32 selected = (s32)(fqrand() * count);
    u8 z, x;
    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++, items++) {
            if (func_800A4E74_jp(items, x, z) == TRUE) {
                if (selected <= 0) {
                    func_800A4FD0_jp(items);
                    z = 16;
                    break;
                }
                selected--;
            }
        }
    }
}

/* GameCube mMsr_SetLineMushroom. */
void func_800A518C_jp(Foreground* column, u8* candidates) {
    u8* start = candidates;
    s32 rows = 0;
    s32 z;
    for (z = 0; z < FG_BLOCK_Z_NUM; z++) {
        if (*candidates > 0) {
            rows++;
        }
        candidates += FG_BLOCK_X_NUM;
    }
    if (rows > 0) {
        s32 selected = (s32)(fqrand() * rows);
        candidates = start;
        for (z = 0; z < FG_BLOCK_Z_NUM; z++) {
            if (*candidates > 0) {
                if (selected <= 0) {
                    mMsr_SetBlockMashroom(column->items[0], *candidates);
                    break;
                }
                selected--;
            }
            candidates += FG_BLOCK_X_NUM;
            column += FG_BLOCK_X_NUM;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_msg_main/func_800A524C_jp.s")

extern s32 func_800A4DC8_jp(lbRTC_time_c*, lbRTC_time_c*, u8);
extern void func_800A524C_jp(s32, s32, s32);

#define mMsr_SetMushroom func_800A5460_jp

void mMsr_SetMushroom(xyz_t playerPos) {
    NativeMushroomTime* saved = (NativeMushroomTime*)common_data.save.unk_0F83C;
    lbRTC_time_c savedTime;
    u16 fieldId;
    s32 count;
    s32 clear;
    s32 blockX;
    s32 blockZ;

    mMsr_Mushtime2Rtc(&savedTime, saved);

    if (lbRTC_IsEqualTime(&savedTime, &D_8010AEC0_jp, 0x7F) == TRUE) {
        lbRTC_TimeCopy(&savedTime, (&common_data.time.rtcTime));
        lbRTC_Sub_DD(&savedTime, 1);
    }

    mFI_Wpos2BlockNum(&blockX, &blockZ, playerPos);

    if (mFI_CheckFieldData() == TRUE) {
        fieldId = mFI_GetFieldId();

        if (common_data.save.sceneNo == 7 &&
            (fieldId & 0xF000) == 0 &&
            mMsr_CheckMushroomDay() == TRUE) {
            count =
                func_800A4DC8_jp(&savedTime, (&common_data.time.rtcTime), saved->active);

            if (count > 0 && count <= 5) {
                func_800A524C_jp(count, blockX, blockZ);
                mMsr_Rtc2MushTime(saved, (&common_data.time.rtcTime));
                saved->active = FALSE;
            } else {
                clear = func_800A456C_jp((&common_data.time.rtcTime), &savedTime);

                if (clear > 0) {
                    func_800A4B00_jp(clear, blockX, blockZ);

                    if (saved->active != TRUE &&
                        lbRTC_IsEqualTime(&savedTime, (&common_data.time.rtcTime), 0x70) ==
                            FALSE) {
                        saved->active = TRUE;
                    }

                    mMsr_Rtc2MushTime(saved, (&common_data.time.rtcTime));
                }
            }
        }
    }
}
