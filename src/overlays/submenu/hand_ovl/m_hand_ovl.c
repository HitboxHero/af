#include "global.h"
#include "m_submenu.h"
#include "m_lib.h"
#include "audio.h"
#include "m_private.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "m_hand_ovl.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "overlays/submenu/inventory_ovl/m_inventory_ovl.h"

#define mHD_draw_item func_8087B734_jp
#define mHD_draw_mail func_8087B8CC_jp
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"

typedef struct HandAnimation {
    BaseAnimationR* animation;
    f32 unk_04;
    f32 start;
    f32 end;
    s32 mode;
    u32 unk_14;
} HandAnimation;

extern HandAnimation D_8087C5D0_jp[HAND_ACTION_MAX];
extern f32 D_FLT_8087C660_jp[HAND_ACTION_MAX];
extern f32 D_8087C678_jp[HAND_ACTION_MAX];
extern f32 D_8087C690_jp[HAND_ACTION_MAX];
extern BaseSkeletonR D_C00347C;
extern void (*D_8087C6B8_jp[HAND_ACTION_MAX])(Submenu*);

typedef char Hand_keyframe_offset[(offsetof(HandOverlay, keyframe) == 0x18) ? 1 : -1];
typedef char Hand_morph_offset[(offsetof(HandOverlay, morph) == 0x13A) ? 1 : -1];
typedef char Hand_render_offset[(offsetof(HandOverlay, render) == 0x1E8) ? 1 : -1];
typedef char Hand_action_offset[(offsetof(HandOverlay, action) == 0x238) ? 1 : -1];
typedef char Hand_mail_offset[(offsetof(HandOverlay, mail) == 0x23E) ? 1 : -1];
typedef char Hand_setHand_offset[(offsetof(HandOverlay, setHand) == 0x2F4) ? 1 : -1];
typedef char Hand_size_check[(sizeof(HandOverlay) == 0x300) ? 1 : -1];
typedef char Hand_pointer_offset[(offsetof(struct_8085E9B0, hand) == 0x106D4) ? 1 : -1];

void func_8087A474_jp(Submenu*, SkeletonInfoR*);
void func_8087A654_jp(Submenu*);
void func_8087B07C_jp(Submenu*);
void func_8087B698_jp(Submenu*);
void func_8087BEFC_jp(Submenu*, struct Game_Play*);
void func_8087C2F8_jp(Submenu*);

/* Native 32-by-32 capture target initialization. */
void func_8087A330_jp(GraphicsContext* gfx, PreRender* render) {
    gDPPipeSync(gfx->polyOpa.p++);
    gSPLoadGeometryMode(gfx->polyOpa.p++, 0);

    gDPSetOtherMode(
        gfx->polyOpa.p++,
        G_AD_DISABLE | G_CD_DISABLE | G_CK_NONE |
            G_TC_FILT | G_TF_BILERP | G_TT_NONE |
            G_TL_TILE | G_TD_CLAMP | G_TP_NONE |
            G_CYC_FILL | G_PM_NPRIMITIVE,
        G_AC_NONE | G_ZS_PRIM | G_RM_NOOP | G_RM_NOOP2);

    gDPSetScissor(gfx->polyOpa.p++,
                  G_SC_NON_INTERLACE, 0, 0, 32, 32);
    gSPClipRatio(gfx->polyOpa.p++, FRUSTRATIO_1);

    gDPSetColorImage(gfx->polyOpa.p++,
                     G_IM_FMT_RGBA, G_IM_SIZ_16b,
                     32, render->fbuf_save);

    gDPSetFillColor(gfx->polyOpa.p++, 0);
    gDPFillRectangle(gfx->polyOpa.p++, 0, 0, 31, 31);
}

/* GameCube mHD_set_anime; native action table and morph duration. */
void func_8087A474_jp(Submenu* submenu, SkeletonInfoR* keyframe) {
    s32 idx = submenu->unk_2C->hand->action;
    HandAnimation* info = &D_8087C5D0_jp[idx];
    f32 speed = D_FLT_8087C660_jp[idx];
    cKF_SkeletonInfo_R_init(keyframe, keyframe->skeleton, info->animation, info->start, info->end,
                            info->start, speed, -1.0f, info->mode, NULL);
}

/* GameCube mHD_hand_shape_init */
void func_8087A514_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    SkeletonInfoR* keyframe = &hand->keyframe;
    SegmentBaseAddress[12] = (uintptr_t)submenu->unk_2C->unk_10000.handBank - K0BASE;
    cKF_SkeletonInfo_R_ct(keyframe, &D_C00347C, NULL, hand->work, hand->morph);
    func_8087A474_jp(submenu, keyframe);
    keyframe->morphCounter = 0.0f;
}

/* GameCube mHD_hand_shape_move */
void func_8087A590_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    SegmentBaseAddress[12] = (uintptr_t)submenu->unk_2C->unk_10000.handBank - K0BASE;
    hand->keyframeState = cKF_SkeletonInfo_R_play(&hand->keyframe);
}

/* GameCube mHD_calc_hand_offset; native 1.0 step per update. */
void func_8087A5E0_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    chase_f(&hand->offset[0], D_8087C678_jp[hand->action], 1.0f);
    chase_f(&hand->offset[1], D_8087C690_jp[hand->action], 1.0f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/func_8087A654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/func_8087A94C_jp.s")

void func_8087A94C_jp(Submenu*, TagInfo*, u16*, Mail_c*);

/* GameCube mHD_drop_item2; native ticket stacking only. */
void func_8087AC90_jp(Submenu* submenu, TagInfo* tag, u16* item, s32 idx) {
    HandOverlay* hand = submenu->unk_2C->hand;
    u32 cond = hand->itemCondition;
    u16 held = hand->item;
    s32 shift = idx << 1;

    if (*item != 0) {
        hand->itemCondition = ((common_data.privateInfo->inventory.item_conditions >> shift) & 3);
    } else {
        hand->itemCondition = mPr_ITEM_COND_NORMAL;
    }
    common_data.privateInfo->inventory.item_conditions =
        (common_data.privateInfo->inventory.item_conditions & ~(3U << shift)) |
        (cond << shift);

    if (((held & 0xF000) >> 12) == 2 && ((*item & 0xF000) >> 12) == 2 &&
        ((held & 0xF00) >> 8) == 12 && ((*item & 0xF00) >> 8) == 12 &&
        hand->itemCondition == mPr_ITEM_COND_NORMAL && cond == mPr_ITEM_COND_NORMAL) {
        s32 month = ((held >> 3) & 0xF) + 1;
        if (month == (((*item >> 3) & 0xF) + 1)) {
            s32 heldCount = (held & 7) + 1;
            s32 targetCount = (*item & 7) + 1;
            if (heldCount != 5 && targetCount != 5) {
                s32 total = heldCount + targetCount;
                s32 leftover = total - 5;
                if (leftover > 0) {
                    common_data.privateInfo->inventory.pockets[idx] = 0x2C00 | ((month - 1) << 3) | (leftover - 1);
                    hand->item = 0x2C00 | ((month - 1) << 3) | 4;
                } else {
                    common_data.privateInfo->inventory.pockets[idx] = 0;
                    hand->item = 0x2C00 | ((month - 1) << 3) | (total - 1);
                }
            }
        }
    }
    func_8087A94C_jp(submenu, tag, item, NULL);
}

extern s32 D_808742A8_jp[];

// Return the held money sack to the wallet and start the count animation.
void func_8087AE40_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    s32 amount = D_808742A8_jp[hand->item];
    hand->item = 0;
    common_data.privateInfo->inventory.wallet += amount;
    hand->moveFlag = TRUE;
    hand->nextAction = HAND_ACTION_POINT;
    hand->waitTimer = 21;
    sAdo_SysTrgStart(0x1052);
    submenu->unk_2C->inventory->displayMoneyChangeStep = amount / 21;
}

/* GameCube mHD_drop_mail; native empty-slot and swap paths. */
void func_8087AEE0_jp(Submenu* s, Mail_c* mail) {
    HandOverlay* hand = s->unk_2C->hand;
    if (mMl_check_not_used_mail(mail) == TRUE) {
        mMl_copy_mail(mail, &hand->mail);
        mMl_clear_mail(&hand->mail);
        hand->moveFlag = 1;
        hand->nextAction = HAND_ACTION_POINT;
        sAdo_SysTrgStart(0x60);
    } else {
        Mail_c temp;
        mMl_copy_mail(&temp, mail);
        mMl_copy_mail(mail, &hand->mail);
        mMl_copy_mail(&hand->mail, &temp);
        hand->nextAction = HAND_ACTION_CLOSE;
        sAdo_SysTrgStart(0x41C);
    }
    s->unk_2C->tag->initItemWindow(s);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/func_8087AFC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/func_8087B07C_jp.s")

/* GameCube mHD_close_move */
void func_8087B5D4_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    if (hand->keyframeState == 1) {
        hand->moveFlag = 1;
        hand->nextAction = HAND_ACTION_HOLD;
    }
}

/* Native hand completion dispatch. */
void func_8087B608_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];

    if (hand->keyframeState == 1) {
        if (tag->table != 10) {
            func_8087B07C_jp(submenu);
        } else {
            hand->nextAction = HAND_ACTION_POINT;
            hand->moveFlag = TRUE;
        }
    } else if (hand->returnFlag != 0 && tag->table == 10) {
        func_8087B07C_jp(submenu);
    }
}

/* GameCube mHD_hand_ovl_move */
void func_8087B698_jp(Submenu* submenu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    if (hand->type != 0) {
        func_8087A590_jp(submenu);
        func_8087A654_jp(submenu);
        func_8087A5E0_jp(submenu);
        D_8087C6B8_jp[hand->action](submenu);
        if (hand->action != hand->nextAction) {
            hand->action = hand->nextAction;
            func_8087A474_jp(submenu, &hand->keyframe);
        }
    }
}

extern Gfx D_C012330[], D_C012300[];

// Render the item held by the hand at its shadow and foreground positions.
void mHD_draw_item(Submenu* submenu, GraphicsContext* gfx, f32 pos[2]) {
    HandOverlay* hand = submenu->unk_2C->hand;
    if (hand->item != 0) {
        s32 condition = hand->itemCondition & 1;
        SegmentBaseAddress[12] = (uintptr_t)submenu->unk_2C->unk_10000.unk_08 - K0BASE;
        {
            OPEN_POLY_OPA_DISP(gfx);
            gSPSegment(__polyOpa++, 12, submenu->unk_2C->unk_10000.unk_08);
            gSPDisplayList(__polyOpa++, D_C012330);
            CLOSE_POLY_OPA_DISP(gfx);
        }
        submenu->unk_2C->drawItem(gfx, pos[0] + 4.0f, pos[1] - 4.0f, 1.0f,
                                 hand->item, condition, TRUE, FALSE, TRUE);
        {
            OPEN_POLY_OPA_DISP(gfx);
            gSPDisplayList(__polyOpa++, D_C012300);
            CLOSE_POLY_OPA_DISP(gfx);
        }
        submenu->unk_2C->drawItem(gfx, pos[0], pos[1], 1.0f,
                                 hand->item, condition, TRUE, FALSE, FALSE);
    }
}

// mHD_draw_mail (native held letter shadow and icon).
void mHD_draw_mail(Submenu* submenu, GraphicsContext* gfx, f32 pos[2]) {
    HandOverlay* hand = submenu->unk_2C->hand;
    Mail_c* mail = &hand->mail;
    if (mMl_check_not_used_mail(mail) != TRUE) {
        SegmentBaseAddress[12] = (uintptr_t)submenu->unk_2C->unk_10000.unk_08 - K0BASE;
        {
            OPEN_POLY_OPA_DISP(gfx);
            gSPSegment(__polyOpa++, 12, submenu->unk_2C->unk_10000.unk_08);
            gSPDisplayList(__polyOpa++, D_C012330);
            CLOSE_POLY_OPA_DISP(gfx);
        }
        submenu->unk_2C->drawMail(gfx, pos[0] + 4.0f, pos[1] - 4.0f, 1.0f, mail, TRUE, TRUE);
        {
            OPEN_POLY_OPA_DISP(gfx);
            gSPDisplayList(__polyOpa++, D_C012300);
            CLOSE_POLY_OPA_DISP(gfx);
        }
        submenu->unk_2C->drawMail(gfx, pos[0], pos[1], 1.0f, mail, TRUE, FALSE);
    }
}

extern u8 D_C001AE0[];
extern u16 D_C001AC0[];

/* GameCube mHD_hand_shape_draw; original N64 hand capture texture setup. */
void func_8087BA44_jp(Submenu* submenu, Game_Play* play, s32 shadow) {
    HandOverlay* hand = submenu->unk_2C->hand;
    GraphicsContext* gfx = play->state.gfxCtx;
    Mtx* mtx = GRAPH_ALLOC_NO_ALIGN(gfx, hand->keyframe.skeleton->unk01 * sizeof(Mtx));

    if (mtx != NULL) {
        OPEN_DISPS(gfx);
        SegmentBaseAddress[12] = (uintptr_t)submenu->unk_2C->unk_10000.handBank - K0BASE;
        gSPSegment(POLY_OPA_DISP++, 12, submenu->unk_2C->unk_10000.handBank);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_NEW);
        Matrix_rotateXYZ(-0x6000, 0, 0x3200, MTXMODE_APPLY);
        gDPPipeSync(POLY_OPA_DISP++);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        if (shadow) {
            POLY_OPA_DISP = func_800BD428_jp(POLY_OPA_DISP, 11);
        } else {
            _texture_z_light_fog_prim(play->state.gfxCtx);
        }
        gDPLoadTextureBlockS(POLY_OPA_DISP++, D_C001AE0, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
            G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 7, 7, G_TX_NOLOD, G_TX_NOLOD);
        gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_C001AC0);
        gDPSetPrimColor(POLY_OPA_DISP++, 0, 128, 255, 255, 255, 255);
        cKF_Si3_draw_R_SV(play, &hand->keyframe, mtx, NULL, NULL, NULL);
        CLOSE_DISPS(gfx);
    }
}

// Display the captured hand texture over the menu.
void func_8087BD3C_jp(Submenu* submenu, GraphicsContext* gfx, xyz_t* pos, Gfx* model) {
    OPEN_POLY_OPA_DISP(gfx);
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(pos->x, pos->y, pos->z, MTXMODE_APPLY);
    gSPSegment(__polyOpa++, 12, submenu->unk_2C->unk_10000.handBank);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetColorImage(__polyOpa++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, gfx->unk_2E4);
    gDPPipeSync(__polyOpa++);
    gDPLoadTextureBlock(__polyOpa++, submenu->unk_2C, G_IM_FMT_RGBA, G_IM_SIZ_16b,
        32, 32, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(__polyOpa++, model);
    CLOSE_POLY_OPA_DISP(gfx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/func_8087BEFC_jp.s")

/* GameCube mHD_nop_hand_func */
void func_8087C2F8_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10670.unk_08 = none_proc1;
    submenu->unk_2C->unk_10670.unk_0C = none_proc1;
}

/* GameCube mHD_set_hand_func; shared control stores generic callbacks. */
void func_8087C328_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10670.unk_08 = (UNK_FUN_PTR)func_8087B698_jp;
    submenu->unk_2C->unk_10670.unk_0C = (UNK_FUN_PTR)func_8087BEFC_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/hand_ovl/m_hand_ovl/mHD_hand_ovl_construct.s")

void mHD_hand_ovl_destruct(Submenu* submenu) {
    cKF_SkeletonInfo_R_dt(&submenu->unk_2C->hand->keyframe);
    func_8087C2F8_jp(submenu);
    submenu->unk_2C->hand = NULL;
}
