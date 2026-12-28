#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_s_car.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_common_data.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_demo.h"
#include "libc64/qrand.h"
#include "m_field_info.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
void aSCR_actor_ct(Actor* thisx, Game_Play* game_play);
void aSCR_actor_dt(Actor* thisx, Game_Play* game_play);
void aSCR_actor_init(Actor* thisx, Game_Play* game_play);
void aSCR_actor_draw(Actor* thisx, Game_Play* game_play);


extern void func_80A09928_jp(Actor*, s32);
extern void func_80A09A88_jp(Actor*, Game_Play*);
extern void func_8007D578_jp(void);
extern void func_8007D58C_jp(void);
extern s32* func_800808E0_jp(s32, s32);

#if 0
ActorProfile S_Car_Profile = {
    /* */ ACTOR_S_CAR,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5828,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(S_Car),
    /* */ aSCR_actor_ct,
    /* */ aSCR_actor_dt,
    /* */ aSCR_actor_init,
    /* */ aSCR_actor_draw,
    /* */ NULL,
};
#endif

void aSCR_actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    func_80A09928_jp(thisx, 0);
    func_8007D578_jp();
}

void aSCR_actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    /* Reset the designer event counter when its second state is active. */
    s32* area = func_800808E0_jp(0x3F, 0);
    if (area != NULL && area[1] == 2) {
        area[0] = 0;
    }
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, STRUCTURE_TYPE_S_CAR, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, STRUCTURE_PALETTE_S_CAR, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, STRUCTURE_TYPE_S_CAR, thisx);
    func_8007D58C_jp();
}

extern mCoBG_unkStruct2* D_80A0A130_jp[];
extern f32 D_FLT_80A0A138_jp[];
extern f32 D_80A0A144_jp[];

void func_80A09928_jp(Actor* thisx, s32 offs) {
    mCoBG_unkStruct2* offset;
    xyz_t pos;
    s32 j;
    s32 i;


    offset = D_80A0A130_jp[offs];

    /* The native offset helper uses X/Z only. */
    for (i = 0; i < 3; i++) {
        pos.z = D_80A0A144_jp[i] + thisx->home.pos.z;

        for (j = 0; j < 3; j++) {
            pos.x = D_FLT_80A0A138_jp[j] + thisx->home.pos.x;

            if (j + i * 3 != 2 && j + i * 3 != 6) {
                mCoBG_SetPluss5PointOffset_file(
                    pos, *offset, "../ac_s_car_move.c_inc", 74
                );
            }

            offset++;
        }
    }
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aSCR_actor_move func_80A09A88_jp
typedef struct {
    Actor actor;
    u8 unk_174[0x2B4 - 0x174];
    s32 action;
} SCarMoveView;

void aSCR_actor_move(Actor* thisx, Game_Play* play) {
    SCarMoveView* car = (SCarMoveView*)thisx;
    xyz_t* pos = &thisx->world.pos;
    Player* player = get_player_actor_withoutCheck(play);
    s32 car_bx;
    s32 car_bz;
    s32 player_bx;
    s32 player_bz;
    s32* designer;


    mFI_Wpos2BlockNum(&car_bx, &car_bz, *pos);
    mFI_Wpos2BlockNum(&player_bx, &player_bz,
                      player->actor.world.pos);

    if (!mDemo_Check(1, &player->actor) &&
        !mDemo_Check(5, &player->actor) &&
        (car_bx != player_bx || car_bz != player_bz)) {
        Actor_delete(thisx);
        return;
    }

    designer = func_800808E0_jp(0x3F, FALSE);

    if (designer != NULL && designer[0] >= 100) {
        if (car->action <= 0) {
            common_data.clip.unk_090->unk_00(
                0x5B, *pos, 1, 0, (Game*)play,
                thisx->fgName, designer[1] != 0, 0);
            car->action = (s32)(fqrand() * 3.0f) * 16 + 48;
        } else {
            car->action--;
        }
    }
}

void aSCR_actor_init(Actor* thisx, Game_Play* game_play) {
    mFI_SetFG_common(0xF0F2, thisx->home.pos, FALSE);
    func_80A09A88_jp(thisx, game_play);
    thisx->update = func_80A09A88_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_S_Car/ac_s_car/func_80A09C9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_S_Car/ac_s_car/aSCR_actor_draw.s")
