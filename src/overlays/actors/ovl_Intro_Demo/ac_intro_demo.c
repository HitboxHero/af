#include "ac_intro_demo.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aID_actor_ct(Actor* thisx, Game_Play* game_play);
void aID_actor_dt(Actor* thisx, Game_Play* game_play);
void aID_actor_move(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "audio.h"
#include "m_player_lib.h"
#include "m_quest.h"
#include "m_time.h"
#include "683030.h"
#include "6B81C0.h"
extern s32 func_80094CAC_jp(s32, s32);
extern void func_8007D810_jp(void);
extern void func_800BBDE0_jp(QuestErrand*);
#include "../ovl_Train1/ac_train1.h"

extern Intro_DemoActionFunc D_80953650_jp[],D_80953684_jp[];
extern xyz_t D_80953644_jp;
extern s32 func_800B2C3C_jp(Game_Play*,s32,void*);
extern void func_800B21D0_jp(s32),func_800741DC_jp(s32),func_8007D734_jp(void);
void aID_actor_dt(Actor* thisx, Game_Play* play);
void func_80952ACC_jp(Game_Play* play);
void func_80952B0C_jp(Intro_Demo* intro);
void func_80952B48_jp(Intro_Demo* intro);
void func_80952B8C_jp(Intro_Demo* intro, Game_Play* play);
void func_80952BD0_jp(Intro_Demo* intro, Game_Play* play);
void func_80952C34_jp(Intro_Demo* intro, Game_Play* play);
void func_80952C8C_jp(Intro_Demo* intro, Game_Play* play);
void func_80952D04_jp(Intro_Demo* intro, Game_Play* play);
void func_80952D70_jp(Intro_Demo* intro, Game_Play* play);
void func_80952F84_jp(Intro_Demo* intro, Game_Play* play);
void func_8095305C_jp(Intro_Demo* intro, Game_Play* play);
void func_809531C8_jp(Intro_Demo* intro, Game_Play* play);
void func_80953238_jp(Intro_Demo* intro, Game_Play* play);
void func_80953288_jp(Intro_Demo* intro, Game_Play* play);
void func_809532F0_jp(Intro_Demo* intro, Game_Play* play);
void func_8095337C_jp(Intro_Demo* intro, Game_Play* play);
void func_809533B8_jp(Intro_Demo* intro, Game_Play* play);
void func_809533F0_jp(Intro_Demo* intro, Game_Play* play);
void func_80953444_jp(Intro_Demo* intro, Game_Play* play);
void func_80953474_jp(Intro_Demo* intro, Game_Play* play);
void func_80953550_jp(Intro_Demo* intro, Game_Play* play,s32 idx);
void func_80953580_jp(Intro_Demo* intro, Game_Play* play,s32 idx);
void aID_actor_move(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Intro_Demo_Profile = {
    /* */ ACTOR_INTRO_DEMO,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Intro_Demo),
    /* */ aID_actor_ct,
    /* */ aID_actor_dt,
    /* */ aID_actor_move,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

extern DemoClip B_809536D0_jp;

void aID_actor_ct(Actor* thisx, Game_Play* play) {
    Intro_Demo* intro = (Intro_Demo*)thisx;

    common_data.clip.demo_clip = &B_809536D0_jp;
    common_data.clip.demo_clip->demoActor = thisx;
    common_data.clip.demo_clip->type = DEMO_CLIP_TYPE_INTRO_DEMO;

    if (mEv_CheckFirstIntro() == TRUE) {
        if (common_data.unk_10001 == 0) {
            if ((common_data.lastFieldId & 0xF000) == 0x6000) {
                intro->unk_1A4 = TRUE;
                intro->next_action = 10;
                func_80953580_jp(intro, play, 6);
                mBGMPsComp_make_ps_demo(0x30, 0x168);
            } else {
                func_80953580_jp(intro, play, 0);
            }
        } else {
            func_80953580_jp(intro, play, 9);
        }
    } else {
        func_80953580_jp(intro, play, 12);
    }
}

void aID_actor_dt(Actor* thisx, Game_Play* play) {
    Intro_Demo* intro=(Intro_Demo*)thisx;
    if(common_data.clip.demo_clip!=NULL)common_data.clip.demo_clip=NULL;
    if(intro->first_field_bgm_state==2)mBGMPsComp_delete_ps_fieldSuddenEv(0x33,0x168);
}

void func_80952ACC_jp(Game_Play* play) {
    if((mPlib_get_player_actor_main_index(play)==0x4E)!=TRUE)func_800B2D74_jp(play);
}

void func_80952B0C_jp(Intro_Demo* intro) {
    mBGMPsComp_make_ps_fieldSuddenEv(0x33,0x168,0);
    mBGMPsComp_scene_mode(1);
    intro->first_field_bgm_state=2;
}

void func_80952B48_jp(Intro_Demo* intro) {
    if(intro->first_field_bgm_state==1&&sAdo_BgmFadeoutCheck()==1)func_80952B0C_jp(intro);
}

void func_80952B8C_jp(Intro_Demo* intro, Game_Play* play) {
    common_data.train_coming_flag=3;
    func_80952ACC_jp(play);
    func_80953580_jp(intro,play,1);
}

void func_80952BD0_jp(Intro_Demo* intro, Game_Play* play) {
    Train1* train=(Train1*)Actor_info_fgName_search(&play->actorInfo,0x580B,0);
    func_80952ACC_jp(play);
    if(train!=NULL){intro->train=train;train->arg0=1;func_80953580_jp(intro,play,2);}
}

void func_80952C34_jp(Intro_Demo* intro, Game_Play* play) {
    Train1* train=intro->train;
    func_80952ACC_jp(play);
    if(train->action==5)func_80953580_jp(intro,play,3);
}

void func_80952C8C_jp(Intro_Demo* intro, Game_Play* play) {
    Actor* station_master=intro->station_master;
    if(intro->speaking==0){if(mDemo_Check(8,station_master)==1)intro->speaking=1;}else if(!mDemo_Check(8,station_master))func_80953580_jp(intro,play,4);
}

void func_80952D04_jp(Intro_Demo* intro, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    if (player != NULL) {
        if (player->world.pos.z >= 840.0f) {
            func_80953580_jp(intro, play, 5);
        } else {
            func_800B35E4_jp(2220.0f, 840.0f, 2.5f);
        }
    }
}


void func_80952D70_jp(Intro_Demo* intro, Game_Play* play) {
    Actor* player=(Actor*)get_player_actor_withoutCheck(play);
    if(player!=NULL&&player->world.pos.z>=970.0f){func_800B2C3C_jp(play,0,NULL);intro->next_action=7;func_80953580_jp(intro,play,6);}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Intro_Demo/ac_intro_demo/func_80952DE0_jp.s")

void func_80952F84_jp(Intro_Demo* intro, Game_Play* play) {
    if(intro->talk_flag==1){intro->talk_flag=0;func_80953580_jp(intro,play,8);}
}

#include "../ovl_Npc_Rcn_Guide/ac_npc_rcn_guide.h"

extern f32 D_FLT_8095363C_jp[];

void func_80952FB8_jp(Intro_Demo* intro, Game_Play* play) {
    Npc_Rcn_Guide* guide = (Npc_Rcn_Guide*)intro->guide;
    f32 scale = D_FLT_8095363C_jp[guide->actor.xzDistToPlayer < 80.0f];
    func_800B35E4_jp(guide->actor.world.pos.x,
                     guide->actor.world.pos.z, guide->actor.speed * scale);

    if (((Npc_Rcn_Guide*)intro->guide)->unk_7C5 == 0) {
        mPlib_request_main_wait_type3(play);
        func_80953580_jp(intro, play, 10);
    }
}


void func_8095305C_jp(Intro_Demo* intro, Game_Play* play) {
    if(intro->talk_flag==1)func_80953580_jp(intro,play,11);
}

/* Native first-home setup after Guide leaves. */
void func_8095308C_jp(Intro_Demo* intro, Game_Play* play) {
    if (intro->guide == NULL) {
        mPlib_request_main_wait_type3(play);
        func_80094CAC_jp(common_data.playerNumber, intro->homeIndex);
        mPr_SetItemCollectBit(common_data.privateInfo->cloth.item);
        mPr_SetItemCollectBit(0x1DA8);
        mPr_SetItemCollectBit(common_data.save.homes[intro->homeIndex].roomId + 0x2600);
        mPr_SetItemCollectBit(common_data.save.homes[intro->homeIndex].wallIdx + 0x2700);
        mHm_SetNowHome();
        func_800B21D0_jp(0);
        func_800741DC_jp(0);
        func_8007D810_jp();
        common_data.privateInfo->inventory.loan = 0x43F8;
        {
            QuestErrand* errand = mQst_GetFirstJobData();
            func_800BBDE0_jp(errand);
        }
        func_80953580_jp(intro, play, 12);
    }
    func_80952B48_jp(intro);
}

void func_809531C8_jp(Intro_Demo* intro, Game_Play* play) {
    if(intro->first_job_done==1){mQst_ClearErrand(mQst_GetFirstJobData(),1);func_8007D734_jp();mTM_off_renew_time(1);Actor_delete(&intro->actor);((u8*)&common_data)[0x107DF]=1;}else func_80952B48_jp(intro);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Intro_Demo/ac_intro_demo/func_80953238_jp.s")

void func_80953288_jp(Intro_Demo* intro, Game_Play* play) {
    xyz_t pos;
    pos.x = 2180.0f;
    pos.z = 820.0f;
    pos.y = 235.0f;
    func_800628F0_jp(play, &pos, 0.0f, 0.0f, 0.0f, 9);
}

void func_809532F0_jp(Intro_Demo* intro, Game_Play* play) {
    Train1* train=intro->train;
    intro->station_master=Actor_info_fgName_search(&play->actorInfo,0xD00E,3);train->arg0=0;func_800B2D18_jp(play);intro->speaking=0;func_80073C38_jp(D_80953644_jp,7);
}

void func_8095337C_jp(Intro_Demo* intro, Game_Play* play) {
    func_800B2C80_jp(play,2220.0f,840.0f,2.5f,0);
}

void func_809533B8_jp(Intro_Demo* intro, Game_Play* play) {
    mPlib_request_main_wait_type3(play);Camera2_request_main_normal(play,0,9);
}

void func_809533F0_jp(Intro_Demo* intro, Game_Play* play) {
    Actor* guide=intro->guide;
    func_800B2C80_jp(play,guide->world.pos.x,guide->world.pos.z,guide->speed*0.6f,0);
}

void func_80953444_jp(Intro_Demo* intro, Game_Play* play) {
    func_800B21D0_jp(1);func_800741DC_jp(1);
}

void func_80953474_jp(Intro_Demo* intro, Game_Play* play) {
    func_800B2C3C_jp(play,0,NULL);mBGMPsComp_delete_ps_demo(0x32,0x168);mBGMPsComp_make_ps_co_quiet(0x33C,0xC8);intro->first_field_bgm_state=1;
}

void func_809534C4_jp(Intro_Demo* intro, Game_Play* play UNUSED) {
    QuestErrand* errand = mQst_GetFirstJobData();
    if ((errand->base.questKind == 3 || errand->base.questKind == 14 ||
         (errand->base.questKind == 4 && errand->base.progress == 1)) &&
        common_data.unk_10001 == 0 && intro->first_field_bgm_state == 0) {
        func_80952B0C_jp(intro);
    }
}

void func_80953550_jp(Intro_Demo* intro, Game_Play* play,s32 idx) {
    D_80953650_jp[idx](intro,play);
}

void func_80953580_jp(Intro_Demo* intro, Game_Play* play,s32 idx) {
    intro->action_proc=D_80953684_jp[idx];intro->action=idx;func_80953550_jp(intro,play,idx);
}

void aID_actor_move(Actor* thisx, Game_Play* play) {
    ((Intro_Demo*)thisx)->action_proc((Intro_Demo*)thisx,play);
}
