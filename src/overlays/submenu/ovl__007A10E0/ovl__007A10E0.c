#include "global.h"
#include "m_cpak.h"
#include "m_lib.h"
#include "gfx.h"
#include "sys_matrix.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;

#ifndef CC_CHECK
typedef char PakListNamesCheck[(offsetof(TagListView, names) == 0x000) ? 1 : -1];
typedef char PakListBlockDigitsCheck[(offsetof(TagListView, occupiedBlocks) == 0x120) ? 1 : -1];
typedef char PakListFreeBlocksCheck[(offsetof(TagListView, freeBlocks) == 0x150) ? 1 : -1];
typedef char PakListFreeEntriesCheck[(offsetof(TagListView, freeEntries) == 0x164) ? 1 : -1];
typedef char PakListPulseCheck[(offsetof(TagListView, pulseFrame) == 0x166) ? 1 : -1];
typedef char PakListPulseAlphaCheck[(offsetof(TagListView, pulseAlpha) == 0x167) ? 1 : -1];
#endif


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4780_jp.s")

extern void func_808A4780_jp(u8*, u32);

void func_808A4840_jp(Submenu* submenu) {
    PakInfo* pak = mCPk_get_pkinfo();
    TagListView* list = submenu->unk_2C->tagList;
    OSPfsState* state = pak->unk_94;
    s32 i;
    u8 (*blockStr)[3] = list->occupiedBlocks;
    u8 (*name)[18] = list->names;
    s8* entry = list->entry;

    for (i = 0; i < 16; i++, state++) {
        if (state->file_size != 0) {
            s32 len;
            func_808A4780_jp(*blockStr, state->file_size);
            mem_copy(*name, (u8*)state->game_name, 16);
            len = mMl_strlen((const char*)*name, 16, 0);
            (*name)[len] = 0x3C;
            (*name)[len + 1] = state->ext_name[0];
            blockStr++;
            name++;
            *entry++ = i;
            list->count++;
        }
    }
    if (pak->freeBytes < 0) {
        func_808A4780_jp(list->freeBlocks, 0);
    } else {
        func_808A4780_jp(list->freeBlocks, pak->freeBytes);
    }
    list->freeEntries = 16 - list->count;
}

void func_808A4978_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

/* Native Controller Pak editor play state. */
void func_808A49A8_jp(Submenu* submenu, MenuInfo* menu) {
    if (*(s32*)menu->unk_2C == 0) {
        mSM_open_submenu(submenu, SUBMENU_PROGRAM_18, 0, 0);
        menu->procStatus = 3;
        *(s32*)menu->unk_2C = 1;
        submenu->unk_2C->tag->changeTag(submenu, 12, 0, 0.0f, 0.0f, 0);
    } else {
        submenu->unk_2C->unk_10670.tagMove(submenu, menu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4A58_jp.s")

extern void func_808A4840_jp(Submenu*);

void func_808A4B94_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* next = &submenu->unk_2C->unk_10088[
        SUBMENU_PROGRAM_18];

    if (next->procStatus == 0 && next->nextProc == 4) {
        if (next->unk_38 == 0 && next->unk_3C == 0) {
            func_808A4840_jp(submenu);
            menu->procStatus = 1;
        } else {
            menu->procStatus = 1;
        }
    }
}

void func_808A4C10_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4C40_jp.s")

extern u8 D_C000000[];
extern Vtx D_808A5E30_jp[];

/* Draw one character from the native Controller Pak filename atlas. */
void func_808A4DB0_jp(GraphicsContext* gfxCtx, Gfx** gfx, f32 x, f32 y, s32 code, s32 r, s32 g, s32 b) {
    s32 s, t;
    if (code >= 0xA0) {
        code = 0;
    }
    Matrix_translate(x, y, 0.0f, MTXMODE_APPLY);
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 255, r, g, b, 255);
    gSPMatrix((*gfx)++, _Matrix_to_Mtx_new(gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    s = code & 0xFFF0;
    t = (code & 0xF) << 4;
    gDPLoadTextureTile_4b((*gfx)++, D_C000000, G_IM_FMT_I, 160, 256,
                         s, t, s + 15, t + 15, 0,
                         G_TX_WRAP, G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex((*gfx)++, D_808A5E30_jp, 4, 0);
    gSP2Triangles((*gfx)++, 0, 1, 2, 0, 0, 2, 3, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5034_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5594_jp.s")

extern void func_808A5594_jp(Submenu*, MenuInfo*, Game_Play*);

void func_808A5BD4_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_19];
    menu->unk_10(submenu, game);
    func_808A5594_jp(submenu, menu, game);
}

extern void func_808A4C40_jp(Submenu*);

void func_808A5C28_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10670* control = &overlay->unk_10670;
    control->unk_00 = func_808A4C40_jp;
    control->unk_04 = func_808A5BD4_jp;
    if (overlay->hand != NULL && overlay->unk_10088[SUBMENU_PROGRAM_19].nextProc != 4) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

void func_808A5C94_jp(Submenu* submenu, MenuInfo* menu) {
    TagListView* list = submenu->unk_2C->tagList;
    u8* blocks = (u8*)&list->occupiedBlocks;
    u8* names = (u8*)&list->names;
    u8* freeBlocks = list->freeBlocks;
    s32 i;

    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 5);

    list->pulseFrame = 0;
    list->pulseAlpha = 0;
    list->top = 0;
    list->freeEntries = 0;
    list->count = 0;
    for (i = 0; i < 16; i++) {
        list->entry[i] = -1;
    }
    for (i = 0; i < (s32)sizeof(list->occupiedBlocks); i++, blocks++) {
        *blocks = 0;
    }
    for (i = 0; i < (s32)sizeof(list->names); i++, names++) {
        *names = 0;
    }
    for (i = 0; i < (s32)sizeof(list->freeBlocks); i++, freeBlocks++) {
        *freeBlocks = 0;
    }
}

extern struct_func_8085D43C_jp_arg2 D_808A5EB0_jp;
extern TagListView B_808A5EC0_jp;
extern void func_808A5C94_jp(Submenu*, MenuInfo*);

void func_808A5D7C_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->tagList == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_19].resources, &D_808A5EB0_jp);
        overlay->tagList = &B_808A5EC0_jp;
    }
    func_808A5C94_jp(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_19]);
    func_808A5C28_jp(submenu);
}

void func_808A5E14_jp(Submenu* submenu) {
    submenu->unk_2C->tagList = NULL;
}
