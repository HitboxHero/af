#include "padmgr.h"
#include "ac_npc_p_sel2.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_cpak.h"
#include "m_choice_main.h"
#include "audio.h"
#include "m_demo.h"
#include "m_house.h"
#include "m_msg_main.h"
#include "m_player_lib.h"
#include "lb_rtc.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNPS2_actor_ct(Actor* thisx, Game_Play* game_play);
void aNPS2_actor_dt(Actor* thisx, Game_Play* game_play);
void aNPS2_actor_init(Actor* thisx, Game_Play* game_play);
void aNPS2_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_flashrom.h"
#include "sFRm_flashrom.h"

extern s32 func_8009E908_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
extern void func_8009E9F8_jp(MessageWindow*);

extern void func_809BF070_jp(char*, char**, s32);
extern void func_809BF12C_jp(char*, char**, s32);
extern void func_809BF244_jp(Npc_P_Sel2*, s32);

void func_809BF3E4_jp(Npc_P_Sel2*, s32);
void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

extern s32 D_809C0CEC_jp[3];
extern s32 D_809C0CF8_jp[3];
extern s32 D_809C0D04_jp[5];
extern s32 D_809C0D18_jp[5];
// Native linker symbols, with established sibling function names.
#define aNPS2_chk_clr_pl_data2 func_809BFFA4_jp
#define aNPS2_clr_village_data_cartridge func_809BFDF4_jp
#define aNPS2_clr_pl_data func_809C01A8_jp
#define aNPS2_chk_option func_809BFAEC_jp
#define aNPS2_chk_clr_pl_data func_809BFE9C_jp
#define aNPS2_chk_clr_pl_data3 func_809C0050_jp
#define aNPS2_chk_clr_village_data_cartridge func_809BFD44_jp
#define aNPS2_set_choice_str2 func_809BF3E4_jp
#define aNPS2_chk_option2 func_809BFBB4_jp

#if 0
ActorProfile Npc_P_Sel2_Profile = {
    /* */ ACTOR_NPC_P_SEL2,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD01F,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_P_Sel2),
    /* */ aNPS2_actor_ct,
    /* */ aNPS2_actor_dt,
    /* */ aNPS2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNPS2_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/aNPS2_actor_ct.s")

void aNPS2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNPS2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aNPS2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809BE948_jp(Actor* actor, Game_Play* play) {
    extern s32 func_809BF690_jp(Npc_P_Sel2*, Game_Play*);
    Npc_P_Sel2* self = (Npc_P_Sel2*)actor;

    common_data.clip.unk_040->unk_D0(actor, play);
    if (self->unk_950 == TRUE && func_809BF690_jp(self, play) == TRUE) {
        self->unk_950 = FALSE;
    }

    if (self->unk_951 == 1 && !func_800D6AD4_jp(0)) {
        self->unk_951 = 2;
    }
}

void func_809BE9D8_jp(Npc_P_Sel2* self, Game_Play* play UNUSED) {
    extern void func_809C0A98_jp(Npc_P_Sel2*, Game_Play*);

    if (self->scheduleState == 0xFF && !self->talkEnded) {
        self->talkRequest = func_809C0A98_jp;
    }
}

void func_809BEA0C_jp(Npc_P_Sel2* self, Game_Play* play UNUSED) {
    self->unk_7D4 = 4;
    self->unk_7D5 = 0;
    self->unk_7D6 = 0;
}

void func_809BEA28_jp(Npc_P_Sel2* self, Game_Play* play, s32 index) {
    extern Npc_P_Sel2ActionFunc D_809C0C20_jp[];

    D_809C0C20_jp[index](self, play);
}

void func_809BEA58_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809BEA28_jp(Npc_P_Sel2*, Game_Play*, s32);

    self->scheduleProc = func_809BEA28_jp;
    common_data.clip.unk_040->unk_110((Actor*)self, play, 6, 0);
}

void func_809BEA98_jp(Npc_P_Sel2* self, Game_Play* play) {
    if (!common_data.clip.unk_040->unk_110((Actor*)self, play, -1, 1)) {
        common_data.clip.unk_040->unk_110((Actor*)self, play, -1, 2);
    }
}

void func_809BEB04_jp(Npc_P_Sel2* self, Game_Play* play, s32 index) {
    extern Npc_P_Sel2ActionFunc D_809C0C28_jp[];

    D_809C0C28_jp[index](self, play);
}

void func_809BEB34_jp(lbRTC_time_c* time, const lbRTC_time_c* oldTime) {
    lbRTC_Sub_ss(time, oldTime->sec);
    lbRTC_Sub_mm(time, oldTime->min);
    lbRTC_Sub_hh(time, oldTime->hour);
    time->day = 0;
    time->month = 0;
    time->year = 0;
}

void func_809BEB98_jp(s32 address) {
    Mail_c* mail = common_data.save.postOfficeMail;
    s16 count = common_data.save.keepMailSumPlayers;
    s32 i;
    for (i = 0; i < 5; i++, mail++) {
        if (!mMl_check_not_used_mail(mail) && mMl_hunt_for_send_address(mail) == address) {
            count--;
            if (count < 0) {
                count = 0;
            }
            mMl_clear_mail(mail);
        }
    }
    common_data.save.keepMailSumPlayers = count;
}

s32 func_809BEC44_jp(s32 remaining) {
    PrivateInfo* player = common_data.save.saveFilePrivateInfo;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, player++) {
        if (mPr_NullCheckPersonalID(&player->playerId) == FALSE) {
            if (remaining == 0) {
                break;
            }
            remaining--;
        }
    }
    return i;
}

void func_809BECB4_jp(s32 slot) {
    common_data.playerNumber = slot;
    common_data.privateInfo = &common_data.save.saveFilePrivateInfo[slot];
}

void func_809BECF8_jp(s32 slot) {
    extern void func_8009D820_jp(MessageWindow*, s32, char*, s32, s32);
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009D820_jp(window, 1, common_data.save.saveFilePrivateInfo[slot].playerId.playerName, PLAYER_NAME_LEN, 4);
}

s32 func_809BED64_jp(Npc_P_Sel2* self, s32 choice) {
    s32 slot = func_809BEC44_jp(choice);

    func_809BECF8_jp(slot);
    if (common_data.save.saveFilePrivateInfo[slot].exists == TRUE) {
        self->selectedSlot = slot;
        func_809BECB4_jp(slot);
        return FALSE;
    }
    return TRUE;
}

void func_809BEDE4_jp(void) {
    if ((u8)common_data.unk_10A3B[0] != 0) {
        lbRTC_time_c elapsed;
        lbRTC_time_c adjusted;

        lbRTC_GetTime(&elapsed);

        func_809BEB34_jp(
            &elapsed,
            (const lbRTC_time_c*)common_data.unk_10A8C);

        adjusted = common_data.newlySetTime;
        lbRTC_Add_Date(&adjusted, &elapsed);
        lbRTC_SetTime(&adjusted);
        lbRTC_GetTime(&common_data.time.rtcTime);
    }
}

s32 func_809BEE64_jp(void) {
    extern u8 D_809C0C30_jp[];
    extern u8 D_809C0BE4_jp[];
    s32 order = mDemo_Get_OrderValue(4, 9);
    s32 result = FALSE;

    if (order) {
        s32 index = 0;

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                index = 0;
                break;
            case 1:
                index = 1;
                break;
            case 2:
                index = 2;
                break;
        }

        common_data.save.unk_F430[0] = D_809C0C30_jp[index];
        sAdo_SetOutMode(D_809C0BE4_jp[index]);
        mDemo_Set_OrderValue(4, 9, 0);
        result = TRUE;
    }
    return result;
}

s32 func_809BEF0C_jp(void) {
    extern u8 D_809C0C34_jp[];
    extern u8 D_809C0BE8_jp[];
    extern void func_8009FCE0_jp(MessageWindow*);
    s32 order = mDemo_Get_OrderValue(4, 9);
    s32 result = FALSE;

    if (order) {
        s32 index = 0;

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                index = 0;
                break;
            case 1:
                index = 1;
                break;
            case 2:
                index = 2;
                break;
        }

        common_data.save.unk_F430[1] = D_809C0C34_jp[index];
        sAdo_SetVoiceMode(D_809C0BE8_jp[index]);
        func_8009FCE0_jp(mMsg_Get_base_window_p());
        mDemo_Set_OrderValue(4, 9, 0);
        result = TRUE;
    }
    return result;
}

s32 func_809BEFC4_jp(void) {
    PrivateInfo* player = common_data.save.saveFilePrivateInfo;
    s32 count = 0;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, player++) {
        if (mPr_NullCheckPersonalID(&player->playerId) == FALSE) {
            count++;
        }
    }
    return count;
}

void func_809BF02C_jp(void) {
    extern void func_8009D820_jp(MessageWindow*, s32, char*, s32, s32);
    UNUSED u32 pad;
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009D820_jp(window, 2, func_80079838_jp(), 6, 3);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/func_809BF070_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/func_809BF12C_jp.s")

void func_809BF1E8_jp(Actor* actor, char* strings) {
    Choice* choice = mChoice_Get_base_window_p();

    mChoice_Load_ChoseStringFromRom((s32)choice, strings + 2 * Choice_CHOICE_STRING_LEN, 0x1B9, actor);
    mChoice_Load_ChoseStringFromRom((s32)choice, strings + 3 * Choice_CHOICE_STRING_LEN, 0x29, actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/func_809BF244_jp.s")

void aNPS2_set_choice_str2(Npc_P_Sel2* self, s32 type) {
    Choice* choice = mChoice_Get_base_window_p();
    u8 strings[4 * Choice_CHOICE_STRING_LEN];
    char* names[4];
    s32 i;
    char* str = (char*)strings;

    mem_clear(strings, sizeof(strings), 0x20);

    for (i = 0; i < 4; i++) {
        names[i] = str + i * Choice_CHOICE_STRING_LEN;
    }

    if (type == 0) {
        func_809BF070_jp(str, names, 2);
    } else {
        func_809BF12C_jp(str, names, 2);
    }

    func_809BF1E8_jp(&self->actor, str);

    mChoice_Set_choice_data(
        choice,
        names[0], Choice_CHOICE_STRING_LEN,
        names[1], Choice_CHOICE_STRING_LEN,
        names[2], Choice_CHOICE_STRING_LEN,
        names[3], Choice_CHOICE_STRING_LEN);
}

s32 func_809BF4C0_jp(void) {
    PrivateInfo* player = common_data.save.saveFilePrivateInfo;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, player++) {
        if (mPr_NullCheckPersonalID(&player->playerId) == TRUE) {
            break;
        }
    }
    return i;
}

s32 func_809BF528_jp(void) {
    PrivateInfo* player = common_data.save.saveFilePrivateInfo;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, player++) {
        if (mPr_NullCheckPersonalID(&player->playerId) == FALSE) {
            break;
        }
    }
    return i;
}

/* Established GameCube role; native scene and wipe data are authoritative. */
#define aNPS2_make_door_data func_809BF584_jp
void aNPS2_make_door_data(DoorData* door, s32 type, Npc_P_Sel2* self) {
    typedef struct {
        s32 scene;
        u8 orientation;
        u8 exitType;
        u16 params;
        s16 x;
        s16 z;
    } DoorTemplate;
    extern DoorTemplate* D_809C0C60_jp[4];
    extern s16 D_809C0C70_jp[];
    extern s16 D_809C0C78_jp[];
    extern u8 D_809C0C80_jp[];
    DoorTemplate* data = D_809C0C60_jp[type];

    door->nextSceneId = data->scene;
    door->exitOrientation = data->orientation;
    door->exitType = data->exitType;
    door->params = data->params;
    door->exitPos.x = data->x;
    door->exitPos.y = 0;
    door->exitPos.z = data->z;
    door->fgName = 0;
    door->wipeType = 3;

    if (type == 0) {
        s32 arrange = mHS_get_arrange_idx(self->selectedSlot);
        door->exitPos.x = D_809C0C70_jp[arrange];
        door->exitPos.z = D_809C0C78_jp[arrange];
        door->exitOrientation = D_809C0C80_jp[arrange];
        door->fgName = 0x5800 + arrange;
        common_data.unk_1014B = 1;
    } else if (type == 3) {
        common_data.unk_1014B = 3;
    } else {
        common_data.unk_107B6 = 0x17;
        common_data.unk_1014B = 4;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/func_809BF690_jp.s")

extern s32 func_80095BC4_jp(s32, s32, s32, s32);
extern s32* D_809C0CB4_jp[4];

s32 func_809BF7D4_jp(Npc_P_Sel2* self, Game_Play* play) {
    s32 index = self->talkIndex - 22;
    s32* args = D_809C0CB4_jp[index];

    return func_80095BC4_jp(args[0], args[1], args[2],
                            self->selectedSlot);
}

void func_809BF824_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

    extern s32 func_809BEE64_jp(void);

    if (func_809BEE64_jp() == TRUE) {
        func_809C0A38_jp(self, play, 1);
    }
}

void func_809BF864_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

    extern s32 func_809BEF0C_jp(void);

    if (func_809BEF0C_jp() == TRUE) {
        func_809C0A38_jp(self, play, 2);
    }
}

void func_809BF8A4_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_809C0A38_jp(self, play, 3);
                break;
            case 1:
                func_809C0A38_jp(self, play, 0);
                break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel2/ac_npc_p_sel2/func_809BF92C_jp.s")

void aNPS2_chk_option(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order == 3 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 next = -1;

        mDemo_Set_OrderValue(4, 9, 0);

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                next = 0;
                break;

            case 1:
                next = 5;
                break;

            case 2:
                next = 3;
                break;
        }

        if (next != -1) {
            func_809C0A38_jp(self, play, next);
        }
    }
}

void aNPS2_chk_option2(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    s32 message;
    s32 plNo;

    if (order == 3 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 next = -1;

        mDemo_Set_OrderValue(4, 9, 0);

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                switch (self->playerCount) {
                    case 1:
                        plNo = func_809BF528_jp();
                        func_809BECB4_jp(plNo);
                        message = self->message + 25;
                        next = 3;
                        break;

                    case 4:
                        func_809BF3E4_jp(self, 0);
                        message = self->message + 7;
                        next = 10;
                        break;

                    default:
                        func_809BF244_jp(self, 0);
                        message = self->message + 7;
                        next = 8;
                        break;
                }

                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(), message);
                break;

            case 1:
                next = 6;
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(),
                    self->message + 13);
                break;

            case 2:
                next = 13;
                break;

            case 3:
                next = 3;
                break;
        }

        if (next != -1) {
            func_809C0A38_jp(self, play, next);
        }
    }
}

void aNPS2_chk_clr_village_data_cartridge(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order == 2 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 next = -1;

        mDemo_Set_OrderValue(4, 9, 0);

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 1:
                next = 7;
                break;

            case 0:
                next = 3;
                break;
        }

        if (next != -1) {
            func_809C0A38_jp(self, play, next);
        }
    }
}

void aNPS2_clr_village_data_cartridge(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    switch (order) {
        case 1:
            mDemo_Set_OrderValue(4, 9, 2);
            func_8009E9E8_jp(mMsg_Get_base_window_p());
            break;

        case 2:
            sFRm_EraseAll();
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_809C0A38_jp(self, play, 26);
            mDemo_Set_OrderValue(4, 9, 0);
            break;
    }
}

void aNPS2_chk_clr_pl_data(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order == 4 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 count;
        s32 choice;
        s32 index;

        mDemo_Set_OrderValue(4, 9, 0);

        count = self->playerCount;
        choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

        if (count == 4) {
            index = func_809BED64_jp(self, choice);
        } else if (choice < count) {
            index = func_809BED64_jp(self, choice);
        } else {
            index = 2;
        }

        func_8009DBA4_jp(
            mMsg_Get_base_window_p(),
            D_809C0CF8_jp[index] + self->message);

        func_809C0A38_jp(
            self, play, D_809C0CEC_jp[index]);
    }
}

void aNPS2_chk_clr_pl_data2(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    s32 next = -1;

    if (order == 5 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        mDemo_Set_OrderValue(4, 9, 0);

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 1:
                next = 12;
                break;

            case 0:
                next = 3;
                break;
        }

        if (next != -1) {
            func_809C0A38_jp(self, play, next);
        }
    }
}

void aNPS2_chk_clr_pl_data3(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order == 4 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 index;
        s32 choice;

        mDemo_Set_OrderValue(4, 9, 0);

        index = 0;
        choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

        switch (choice) {
            case 0:
            case 1:
                if (self->talkIndex == 11) {
                    choice += 2;
                }

                index = func_809BED64_jp(self, choice);
                break;

            case 2:
                if (self->talkIndex == 10) {
                    index = 4;
                    func_809BF3E4_jp(self, 1);
                } else {
                    index = 3;
                    func_809BF3E4_jp(self, 0);
                }
                break;

            case 3:
                index = 2;
                break;
        }

        func_8009DBA4_jp(
            mMsg_Get_base_window_p(),
            D_809C0D18_jp[index] + self->message);

        func_809C0A38_jp(
            self, play, D_809C0D04_jp[index]);
    }
}

void aNPS2_clr_pl_data(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    switch (order) {
        case 0:
            break;

        case 1:
            mDemo_Set_OrderValue(4, 9, 2);
            func_8009E9E8_jp(mMsg_Get_base_window_p());
            break;

        case 2:
            if (func_80090044_jp() == 1) {
                self->playerCount--;
                mDemo_Set_OrderValue(4, 9, 0);
                func_8009E9F8_jp(mMsg_Get_base_window_p());
                func_809C0A38_jp(self, play, 3);
            }
            break;
    }
}

void func_809C0270_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809C0A38_jp(self, play, self->talkIndex + 1);
    }
}

void func_809C02BC_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809C0A38_jp(self, play, self->talkIndex + 1);
    }
}

void func_809C0308_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);
    extern void func_8009E9C0_jp(MessageWindow*);
    if (play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == TRUE) {
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        switch (self->talkIndex) {
            case 0xF:
                func_809C0A38_jp(self, play, 3);
                break;
            case 0x15:
                func_809C0A38_jp(self, play, 0x16);
                func_809BECB4_jp(self->selectedSlot);
                break;
        }
    }
}

void func_809C03B0_jp(Npc_P_Sel2* self, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) == 6 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        s32 choice;

        mDemo_Set_OrderValue(4, 9, 0);
        choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

        if (choice == self->playerCount) {
            self->selectedSlot = func_809BF4C0_jp();
            func_8009DBA4_jp(
                mMsg_Get_base_window_p(), self->message + 0x13);
            func_809C0A38_jp(self, play, 0x19);
        } else {
            self->selectedSlot = func_809BEC44_jp(choice);
            func_809BECB4_jp(self->selectedSlot);

            if (common_data.save.saveFilePrivateInfo[
                    self->selectedSlot].exists == TRUE) {
                func_809C0A38_jp(self, play, 0x16);
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(), self->message + 0x12);
            } else {
                func_809C0A38_jp(self, play, 0x11);
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(), self->message + 0x1D);
            }
        }
    }
}

void func_809C0510_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);
    if (mDemo_Get_OrderValue(4, 9) == 7 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_809C0A38_jp(self, play, 22);
                break;
            case 1:
                func_809C0A38_jp(self, play, 16);
                break;
        }
    }
}

void func_809C05BC_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);
    if (mDemo_Get_OrderValue(4, 9) == 1 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_809C0A38_jp(self, play, 23);
                break;
            case 1:
                func_809C0A38_jp(self, play, 3);
                self->unk_951 = 0;
                break;
        }
    }
}

/* GameCube aNPS2_game_start_wait; native two-stage order/slot state retained. */
#define aNPS2_game_start_wait func_809C0670_jp
void aNPS2_game_start_wait(Npc_P_Sel2* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    switch (order) {
        case 1:
            if (self->unk_951 == 2 ||
                (self->unk_951 != 0 &&
                 !func_800D6AD4_jp(0))) {
                mDemo_Set_OrderValue(4, 9, 0);
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(),
                    self->message + 0x14);
                func_809C0A38_jp(self, play, 3);
            } else {
                mDemo_Set_OrderValue(4, 9, 2);
                func_8009E9E8_jp(
                    mMsg_Get_base_window_p());
                func_809BEDE4_jp();
            }

            self->unk_951 = 0;
            break;

        case 2: {
            s32 result = func_809BF7D4_jp(self, play);

            switch (result) {
                case 1:
                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                    mDemo_Set_OrderValue(4, 9, 0);
                    break;

                case -2:
                case -1:
                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                    mDemo_Set_OrderValue(4, 9, 0);

                    if (result == -2 &&
                        func_800D6AD4_jp(0)) {
                        func_8009DBA4_jp(
                            mMsg_Get_base_window_p(),
                            self->message + 0x21);
                    } else {
                        func_8009DBA4_jp(
                            mMsg_Get_base_window_p(),
                            self->message + 0x26);
                    }

                    func_809C0A38_jp(self, play, 0x1A);
                    break;
            }
            break;
        }
    }

    if (!mDemo_Check(8, (Actor*)self)) {
        self->unk_950 = 1;
    }
}


void func_809C0854_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809C0A38_jp(Npc_P_Sel2*, Game_Play*, s32);

    if (!mDemo_Check(8, (Actor*)self)) {
        play->unk_1EE0 = 4;
        mPlib_request_main_invade_type1(play);
        Actor_info_save_actor(play);
        func_809C0A38_jp(self, play, 0x1B);
    }
}

void func_809C08AC_jp(Npc_P_Sel2* self, Game_Play* play UNUSED) {
    extern void func_809BEB98_jp(s32);
    extern void func_80094520_jp(s32);
    extern void func_8007D36C_jp(s32);
    s32 slot = self->selectedSlot;

    func_809BEB98_jp(mHS_get_arrange_idx(slot));
    mPr_ClearPrivateInfo(&common_data.save.saveFilePrivateInfo[slot]);
    func_80094520_jp(mHS_get_arrange_idx(slot));
    func_8007D36C_jp(slot);
}

s32 func_809C0934_jp(Npc_P_Sel2* self UNUSED, Game_Play* play UNUSED) {
    extern s32 func_8009D4F0_jp(MessageWindow*);

    return func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809C0964_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern s32 func_8009D620_jp(MessageWindow*);
    switch (self->talkIndex) {
        case 0xF:
            mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_3, 0, 0);
            break;
        case 0x15:
            mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_LEDIT, 0, 0);
            break;
    }
    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809C09E4_jp(Npc_P_Sel2* self, Game_Play* play UNUSED) {
    extern void func_809BF244_jp(Npc_P_Sel2*, s32);

    func_809BF244_jp(self, 1);
}

void func_809C0A08_jp(Npc_P_Sel2* self, Game_Play* play, s32 index) {
    extern Npc_P_Sel2ActionFunc D_809C0D2C_jp[];

    D_809C0D2C_jp[index](self, play);
}

void func_809C0A38_jp(Npc_P_Sel2* self, Game_Play* play, s32 index) {
    extern Npc_P_Sel2ActionFunc D_809C0D9C_jp[];
    extern void func_809C0A08_jp(Npc_P_Sel2*, Game_Play*, s32);

    self->talkIndex = index;
    self->talkProc = D_809C0D9C_jp[index];
    func_809C0A08_jp(self, play, index);
}

void func_809C0A6C_jp(Actor* actor) {
    Npc_P_Sel2* self = (Npc_P_Sel2*)actor;

    mDemo_Set_msg_num(self->message);
    mDemo_Set_camera(1);
}

void func_809C0A98_jp(Npc_P_Sel2* self, Game_Play* play UNUSED) {
    extern void func_809C0A6C_jp(Actor*);

    mDemo_Request(8, (Actor*)self, func_809C0A6C_jp);
}

s32 func_809C0ACC_jp(Npc_P_Sel2* self, Game_Play* play) {
    func_809C0A38_jp(self, play, 3);
    mDemo_Set_ListenAble();
    self->talkRequest = (Npc_P_Sel2ActionFunc)none_proc1;
    self->unk_951 = 0;
    self->unk_950 = 0;
    mDemo_Set_talk_return_demo_wait(TRUE);
    return TRUE;
}

s32 func_809C0B24_jp(Npc_P_Sel2* self, Game_Play* play) {
    extern void func_809BEA0C_jp(Npc_P_Sel2*, Game_Play*);
    UNUSED u32 pad[2];
    s32 result = FALSE;

    self->talkProc(self, play);
    if (!mDemo_Check(8, (Actor*)self)) {
        func_809BEA0C_jp(self, play);
        self->talkEnded = TRUE;
        result = TRUE;
    }
    return result;
}

void func_809C0B94_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
