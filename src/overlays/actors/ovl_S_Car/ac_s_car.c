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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_S_Car/ac_s_car/func_80A09A88_jp.s")

void aSCR_actor_init(Actor* thisx, Game_Play* game_play) {
    mFI_SetFG_common(0xF0F2, thisx->home.pos, FALSE);
    func_80A09A88_jp(thisx, game_play);
    thisx->update = func_80A09A88_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_S_Car/ac_s_car/func_80A09C9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_S_Car/ac_s_car/aSCR_actor_draw.s")
