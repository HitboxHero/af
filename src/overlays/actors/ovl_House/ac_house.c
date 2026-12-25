#include "m_police_box.h"
#include "m_name_table.h"
#include "m_snowman.h"
#include "ac_house.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHUS_actor_ct(Actor* thisx, Game_Play* game_play);
void aHUS_actor_dt(Actor* thisx, Game_Play* game_play);
void aHUS_actor_init(Actor* thisx, Game_Play* game_play);
void aHUS_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "audio.h"
#include "m_player_lib.h"
#include "m_bgm.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"
extern s32 D_80A04D14_jp[], D_80A04D24_jp[];
extern u16 D_80A04D34_jp[];
extern ActorFunc D_80A04E20_jp[];
extern void func_80A03E08_jp(Actor*, f32);
void aHUS_actor_dt(Actor* thisx, Game_Play* play);
void func_80A039C0_jp(Actor* thisx, u16 se);
void func_80A039F0_jp(Actor* thisx, s32 keep);
void func_80A03BD8_jp(Actor* thisx);
s32 func_80A03C64_jp(Actor* thisx, Game_Play* play);
void func_80A0401C_jp(Actor* thisx);
s32 func_80A040B4_jp(Actor* thisx, Game_Play* play);
void func_80A041A4_jp(Actor* thisx);
s32 func_80A041D8_jp(Actor* thisx, Game_Play* play);
void func_80A044A4_jp(Actor* thisx);
void func_80A04590_jp(Actor* thisx, Game_Play* play);
void func_80A04654_jp(Actor* thisx, Game_Play* play);
void func_80A046C8_jp(Actor* thisx, Game_Play* play);
void func_80A0477C_jp(Actor* thisx, s32 action);
void func_80A04798_jp(Actor* thisx, Game_Play* play);
void aHUS_actor_init(Actor* thisx, Game_Play* play);

#if 0
ActorProfile House_Profile = {
    /* */ ACTOR_HOUSE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(House),
    /* */ aHUS_actor_ct,
    /* */ aHUS_actor_dt,
    /* */ aHUS_actor_init,
    /* */ aHUS_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/aHUS_actor_ct.s")

void aHUS_actor_dt(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, (s16)house->structure_type, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, (s16)house->structure_pal, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, (s16)house->structure_type, thisx);
    func_80A039F0_jp(thisx, FALSE);
    cKF_SkeletonInfo_R_dt(&house->keyframe);
}

void func_80A039C0_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void func_80A039F0_jp(Actor* thisx, s32 enable) {
    u16* item;
    s32 isBuriedItem;
    xyz_t pos;

    xyz_t_move(&pos, &thisx->world.pos);
    pos.z += 80.0f;
    if (enable == 0) {
        mFI_SetFG_common(0, pos, 1);
        return;
    }
    item = mFI_GetUnitFG(pos);
    if (item != NULL) {
        if (mSN_ClearSnowman(item) == 0) {
            isBuriedItem = *item >= 0x2A;
            if (!isBuriedItem || !(isBuriedItem = *item < 0x43)) {
                isBuriedItem = *item == 0x5C;
            }
            if (isBuriedItem == 1) {
                mPB_keep_item(bg_item_fg_sub_dig2take_conv(*item));
                mFI_SetFG_common(0xFFFF, pos, 1);
                mFI_Wpos2DepositOFF(pos);
                return;
            }
            mFI_Wpos2DepositOFF(pos);
            mPB_keep_item(*item);
            mFI_SetFG_common(0xFFFF, pos, 1);
            return;
        }
        mFI_SetFG_common(0xFFFF, pos, 1);
    }
}

void func_80A03BD8_jp(Actor* thisx) {
    House* house = (House*)thisx;
    s32 frame = (s32)house->keyframe.frameControl.currentFrame;
    s32 i;
    s32* frames;
    switch (house->request_type) {
        case 1:
        case 3: frames = D_80A04D14_jp; break;
        default: frames = D_80A04D24_jp; break;
    }
    for (i = 0; i < 4; i++, frames++) {
        if (frame == *frames) {
            func_80A039C0_jp(thisx, D_80A04D34_jp[i]);
            break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03C64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03E08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03EE4_jp.s")

void func_80A0401C_jp(Actor* thisx) {
    House* house = (House*)thisx;
    Color_RGBA8 color;
    s32 msg;
    if (house->absent_reason == 2.0f) msg = 0x1363 + house->looks;
    else msg = 0x2AFE;
    mDemo_Set_msg_num(msg);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_camera(TRUE);
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mDemo_Set_ListenAble();
    color.r = 145;
    color.g = 60;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A040B4_jp.s")

void func_80A041A4_jp(Actor* thisx) {
    mDemo_Set_house_info(40.0f, 4);
    mDemo_Set_camera(7);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A041D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A042A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A044A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A04590_jp.s")

void func_80A04654_jp(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    if (thisx == ((Player*)get_player_actor_withoutCheck((Game_Play*)gamePT))->unk_122C((Game_Play*)gamePT)) {
        mBGMPsComp_make_ps_wipe(0x28A);
        house->request_type = 3;
        func_80A03E08_jp(thisx, 1.0f);
        func_80A0477C_jp(thisx, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A046C8_jp.s")

void func_80A0477C_jp(Actor* thisx, s32 action) {
    House* house = (House*)thisx;
    house->action_proc = D_80A04E20_jp[action];
}

void func_80A04798_jp(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment((s16)house->structure_type) + 0x80000000U;
    func_80A03BD8_jp(thisx);
    house->action_proc(thisx, play);
    func_80A044A4_jp(thisx);
}

void aHUS_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common((u16)(thisx->fgName + 0xA005), thisx->home.pos, FALSE);
    func_80A04798_jp(thisx, play);
    thisx->update = func_80A04798_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A04880_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A04908_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/aHUS_actor_draw.s")
