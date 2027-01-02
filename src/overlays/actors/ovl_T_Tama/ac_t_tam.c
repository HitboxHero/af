#include "ac_t_tam.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_rcp.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTTM_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile T_Tama_Profile = {
    /* */ ACTOR_T_TAMA,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_391,
    /* */ sizeof(T_Tama),
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ aTTM_actor_draw,
    /* */ NULL,
};
#endif

extern Gfx* D_80A215C4_jp[4];
extern u8* D_80A215D4_jp[4][3];
extern xyz_t D_80A21604_jp;
extern const f32 RO_FLT_80A21610_jp[];

void aTTM_actor_draw(Actor* thisx, Game_Play* game_play) {
    T_Tama* this = (T_Tama*)thisx;
    Actor* parent = thisx->parent;
    s32 work2 = this->work2;
    s32 tool_name;
    GraphicsContext* gfx;
    xyz_t position1;
    xyz_t position2;

    if (work2 > 0 && this->toolActor.initMatrix == TRUE) {
        tool_name = this->toolActor.toolName - TOOL_TAMA1;
        gfx = game_play->state.gfxCtx;
        work2--;
        switch (tool_name) {
            case 0:
            case 1:
                Matrix_put(&this->toolActor.matrixWork);
                Matrix_scale(0.5f, 0.5f, 0.5f, MTXMODE_APPLY);
                break;
            case 2:
            case 3:
                Matrix_RotateY(parent->shape.rot.y - 0x4000, MTXMODE_NEW);
                Matrix_translate(6.0f, 3.0f, 3.0f, MTXMODE_APPLY);
                Matrix_Position(&D_80A21604_jp, &position1);
                Matrix_put(&this->toolActor.matrixWork);
                Matrix_Position(&D_80A21604_jp, &position2);
                position2.x += position1.x;
                position2.y += position1.y;
                position2.z += position1.z;
                Matrix_translate(position2.x, position2.y, position2.z, MTXMODE_NEW);
                Matrix_scale(RO_FLT_80A21610_jp[0], RO_FLT_80A21610_jp[0], RO_FLT_80A21610_jp[0], MTXMODE_APPLY);
                break;
            default:
                return;
        }
        this->toolActor.initMatrix = FALSE;
        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(__polyOpa++, 8, Lib_SegmentedToVirtual(D_80A215D4_jp[tool_name][work2]));
        gSPDisplayList(__polyOpa++, D_80A215C4_jp[tool_name]);
        CLOSE_POLY_OPA_DISP(gfx);
    }
}

const f32 RO_FLT_80A21610_jp[] = { 0.01f, 0.0f, 0.0f, 0.0f };
