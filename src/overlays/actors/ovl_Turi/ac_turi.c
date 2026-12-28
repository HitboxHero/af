#include "ac_turi.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "macros.h"
#include "m_common_data.h"
#include "m_event.h"
#include "m_field_info.h"
#include "m_msg_main.h"
#include "m_string.h"
#include "libc64/qrand.h"

#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct AnglerSaveRecord {
    s32 size;
    PersonalID_c playerId;
} AnglerSaveRecord;

#define get_fish_save_area func_80A8FE38_jp
#define get_top_of_angler_size func_80A8FEA8_jp
#define set_top_of_angler_pID func_80A8FECC_jp
#define getP_top_of_angler_pID func_80A8FF08_jp
AnglerSaveRecord* get_fish_save_area(void);

/* Established GameCube roles with original N64 linked names. */
#define aTUR_wait func_80A90530_jp
#define aTUR_setup_action func_80A90540_jp
#define aTUR_actor_move func_80A90560_jp
#define aTRC_clip_ct func_80A8FDE0_jp
#define aTRC_clip_dt func_80A8FE28_jp
#define aTRC_clip_fish_rndsize func_80A8FF2C_jp
#define aTRC_clip_set_topname func_80A902CC_jp
#define aTUR_set_bgOffset func_80A90334_jp
#define aTRC_clip_get_msgno func_80A8FFEC_jp
#define aTRC_clip_random_topsize func_80A90124_jp

void aTUR_wait(Turi*, Game_Play*);
void aTUR_setup_action(Turi*, s32);
void aTUR_actor_move(Actor*, Game_Play*);
void aTRC_clip_ct(void);
void aTRC_clip_dt(void);
void aTUR_set_bgOffset(Actor*, s32);
s32 aTRC_clip_get_msgno(u16);
void aTRC_clip_random_topsize(void);
void aTRC_clip_set_topname(void);
s32 aTRC_clip_fish_rndsize(s32);

extern AnglerFishClip B_80A909D0_jp;
extern TuriActionFunc D_80A90904_jp[];

void aTUR_actor_ct(Actor* thisx, Game_Play* game_play);
void aTUR_actor_dt(Actor* thisx, Game_Play* game_play);
void aTUR_actor_init(Actor* thisx, Game_Play* game_play);
void aTUR_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Turi_Profile = {
    /* */ ACTOR_TURI,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5837,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Turi),
    /* */ aTUR_actor_ct,
    /* */ aTUR_actor_dt,
    /* */ aTUR_actor_init,
    /* */ aTUR_actor_draw,
    /* */ NULL,
};
#endif

void aTUR_actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    Turi* turi = (Turi*)thisx;
    enum { FISHCHECK_STAND0 = 0x5837 };
    /* Native left/right stand variant. */
    turi->structureActor.unk_2B8 = thisx->fgName - FISHCHECK_STAND0;
    turi->structureActor.structureType = STRUCTURE_TYPE_TURI_1 + turi->structureActor.unk_2B8;
    turi->structureActor.structurePalette = STRUCTURE_PALETTE_TURI_1 + turi->structureActor.unk_2B8;
    aTUR_setup_action(turi, 0);
    aTUR_set_bgOffset(thisx, turi->structureActor.unk_2B8 + 2);
    aTRC_clip_ct();
}

void aTUR_actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    Turi* turi = (Turi*)thisx;

    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable,
                                                       ARRAY_COUNT(common_data.clip.structureClip->objectSegmentTable),
                                                       turi->structureActor.structureType, &turi->structureActor.actor);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable,
                                                       ARRAY_COUNT(common_data.clip.structureClip->paletteSegmentTable),
                                                       turi->structureActor.structurePalette, &turi->structureActor.actor);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable,
                                                       ARRAY_COUNT(common_data.clip.structureClip->shadowSegmentTable),
                                                       turi->structureActor.structureType, &turi->structureActor.actor);
    aTRC_clip_dt();
}

void aTRC_clip_ct(void) {
    B_80A909D0_jp.getMessage = aTRC_clip_get_msgno;
    B_80A909D0_jp.randomTopSize = aTRC_clip_random_topsize;
    B_80A909D0_jp.setTopName = aTRC_clip_set_topname;
    B_80A909D0_jp.fishRandomSize = aTRC_clip_fish_rndsize;
    common_data.clip.anglerFishClip = &B_80A909D0_jp;
}

void aTRC_clip_dt(void) {
    common_data.clip.anglerFishClip = NULL;
}

AnglerSaveRecord* get_fish_save_area(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    AnglerSaveRecord* record;

    if (now.month == lbRTC_JUNE) {
        record = (AnglerSaveRecord*)mEv_get_save_area(20, 0);
    } else {
        record = (AnglerSaveRecord*)mEv_get_save_area(2, 0);
    }
    return record;
}

s32 get_top_of_angler_size(void) {
    return get_fish_save_area()->size;
}

void set_top_of_angler_pID(PersonalID_c playerId) {
    AnglerSaveRecord* record = get_fish_save_area();

    mPr_CopyPersonalID(&record->playerId, &playerId);
}

PersonalID_c* getP_top_of_angler_pID(void) {
    return &get_fish_save_area()->playerId;
}

s32 aTRC_clip_fish_rndsize(s32 rank) {
    f32 random = fqrand();
    s32 size;
    switch (rank) {
        default:
            size = 30.0f - 20.0f * random * random;
            break;
        case 2:
            size = 20.0f * random * random + 50.0f;
            break;
        case 1:
            size = 20.0f * random + 30.0f;
            break;
    }
    return size;
}

s32 aTRC_clip_get_msgno(u16 item) {
    enum { FISH_ITEM_BASE = 0x2300 };
    switch (item) {
        case FISH_ITEM_BASE + 0:
            return 0x10F6;
        case FISH_ITEM_BASE + 1:
            return 0x10F7;
        case FISH_ITEM_BASE + 2:
            return 0x10F8;
        case FISH_ITEM_BASE + 3:
            return 0x10F9;
        case FISH_ITEM_BASE + 4:
            return 0x10FA;
        case FISH_ITEM_BASE + 5:
            return 0x1112;
        case FISH_ITEM_BASE + 6:
            return 0x1116;
        case FISH_ITEM_BASE + 7:
            return 0x111A;
        case FISH_ITEM_BASE + 8:
            return 0x10FB;
        case FISH_ITEM_BASE + 9:
            return 0x10FC;
        case FISH_ITEM_BASE + 10:
            return 0x10FD;
        case FISH_ITEM_BASE + 11:
            return 0x10FE;
        case FISH_ITEM_BASE + 12:
            return 0x10FF;
        case FISH_ITEM_BASE + 13:
            return 0x1100;
        case FISH_ITEM_BASE + 14:
            return 0x1101;
        case FISH_ITEM_BASE + 15:
            return 0x1102;
        case FISH_ITEM_BASE + 16:
            return 0x110C;
        case FISH_ITEM_BASE + 17:
            return 0x1103;
        case FISH_ITEM_BASE + 18:
            return 0x1104;
        case FISH_ITEM_BASE + 19:
            return 0x1105;
        case FISH_ITEM_BASE + 20:
            return 0x1106;
        case FISH_ITEM_BASE + 21:
            return 0x1107;
        case FISH_ITEM_BASE + 22:
            return 0x1108;
        case FISH_ITEM_BASE + 23:
            return 0x1109;
        case FISH_ITEM_BASE + 24:
            return 0x110A;
        case FISH_ITEM_BASE + 25:
            return 0x110B;
        case FISH_ITEM_BASE + 26:
            return 0x110D;
        case FISH_ITEM_BASE + 27:
            return 0x17E6;
        case FISH_ITEM_BASE + 28:
            return 0x17E7;
        case FISH_ITEM_BASE + 29:
            return 0x17E8;
        case FISH_ITEM_BASE + 30:
            return 0x17E9;
        case FISH_ITEM_BASE + 31:
            return 0x17EA;
        default:
            return 0x10F2;
    }
}

#include "6A5B00.h"
#include "m_npc.h"
#include "m_land.h"
#include "m_lib.h"

extern u8 D_80A90854_jp[];

void aTRC_clip_random_topsize(void) {
    char npcName[6];
    u16 npcId;
    AnglerSaveRecord* record = get_fish_save_area();
    lbRTC_time_c now = common_data.time.rtcTime;
    s32 size;
    char* landName;

    if (record != NULL) {
        if (now.hour < 9) {
            size = aTRC_clip_fish_rndsize(0);
        } else if (now.hour < 15) {
            size = aTRC_clip_fish_rndsize((s32)(fqrand() * 2.0f));
        } else {
            size = aTRC_clip_fish_rndsize((s32)(fqrand() * 3.0f));
        }

        if (size >= record->size) {
            record->size = size;
            set_top_of_angler_pID(common_data.privateInfo->playerId);
            record->playerId.landId = 0xFFFF;
            record->playerId.playerId = 0xFFFF;

            if (mEvMN_GetJointEventRandomNpc(&npcId) == TRUE) {
                mNpc_GetNpcWorldNameTableNo(npcName, npcId);
            } else {
                mNpc_GetRandomAnimalName(npcName);
            }

            mem_copy((u8*)record->playerId.playerName, (u8*)npcName, sizeof(npcName));
            landName = record->playerId.landName;
            mLd_ClearLandName(landName);
            mem_copy((u8*)landName, D_80A90854_jp, 5);
        }
    }
}

void aTRC_clip_set_topname(void) {
    MessageWindow* window = mMsg_Get_base_window_p();
    char number[10];
    PersonalID_c* playerId;
    s32 length;

    /* Native number formatter writes ten characters, unlike later GC. */
    length = mString_Load_NumberStringAddUnitFromRom(number, get_top_of_angler_size(), 0x29E);
    mMsg_Set_free_str(window, 1, number, length);
    playerId = getP_top_of_angler_pID();
    mMsg_Set_free_str(window, 0, playerId->playerName, PLAYER_NAME_LEN);
}

#include "m_collision_bg.h"

extern mCoBG_unkStruct2* D_80A908DC_jp[];
extern f32 D_FLT_80A908EC_jp[];
extern f32 D_80A908F8_jp[];

void aTUR_set_bgOffset(Actor* thisx, s32 idx) {
    mCoBG_unkStruct2* offset;
    xyz_t pos;
    s32 type;
    s32 i, j;

    offset = D_80A908DC_jp[idx];
    type = idx & 1;
    for (i = 0; i < 3; i++) {
        pos.z = D_80A908F8_jp[i] + thisx->home.pos.z;
        for (j = 0; j < 3; j++) {
            if (type == 0) {
                if (j + i * 3 != 0 && j + i * 3 != 8) {
                    pos.x = D_FLT_80A908EC_jp[j] + thisx->home.pos.x;
                    mCoBG_SetPluss5PointOffset_file(pos, *offset, "../ac_turi_move.c_inc", 106);
                }
            } else {
                if (j + i * 3 != 2 && j + i * 3 != 6) {
                    pos.x = D_FLT_80A908EC_jp[j] + thisx->home.pos.x;
                    mCoBG_SetPluss5PointOffset_file(pos, *offset, "../ac_turi_move.c_inc", 112);
                }
            }
            offset++;
        }
    }
}

void aTUR_wait(Turi* turi UNUSED, Game_Play* play UNUSED) {
}

void aTUR_setup_action(Turi* turi, s32 action) {
    turi->structureActor.process = D_80A90904_jp[action];
    turi->structureActor.unk_2B4 = action; /* Native action index. */
}

#include "m_demo.h"
#include "m_player_lib.h"

void aTUR_actor_move(Actor* thisx, Game_Play* game) {
    Game_Play* play = game;
    Turi* turi = (Turi*)thisx;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 bx, bz;
    s32 playerBx, playerBz;

    mFI_Wpos2BlockNum(&bx, &bz, thisx->world.pos);
    mFI_Wpos2BlockNum(&playerBx, &playerBz, player->world.pos);

    if (!mDemo_Check(1, player) && !mDemo_Check(5, player) &&
        (bx != playerBx || bz != playerBz)) {
        Actor_delete(thisx);
    } else {
        ((TuriActionFunc)turi->structureActor.process)(turi, play);
    }
}

void aTUR_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0FD, thisx->home.pos, FALSE);
    aTUR_actor_move(thisx, play);
    thisx->update = aTUR_actor_move;
}

/* GameCube aTUR_actor_draw; original N64 behavior. */
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "unknown_structs.h"

extern Gfx* D_80A90908_jp[];
extern ShadowData* D_80A90910_jp[];

void aTUR_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* structure = &((Turi*)thisx)->structureActor;

    s32 object =
        common_data.clip.structureClip->getObjectSegment(
            (s16)structure->structureType);

    u16* palette =
        common_data.clip.structureClip->getPalSegment(
            (s16)structure->structurePalette);

    Mtx* matrix = _Matrix_to_Mtx_new(gfx);

    if (matrix != NULL) {
        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);

        gSPMatrix(__polyOpa++, matrix,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPDisplayList(
            __polyOpa++, D_80A90908_jp[structure->unk_2B8]);

        CLOSE_POLY_OPA_DISP(gfx);

        common_data.clip.unk_074->unk_04(
            play,
            D_80A90910_jp[structure->unk_2B8],
            structure->structureType);
    }
}
