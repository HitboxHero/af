#include "global.h"
#include "m_mail.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "sys_matrix.h"
#include "audio.h"
#include "m_common_data.h"
#include "m_private.h"
#include "m_npc.h"

/* Shared GameCube address-book roles with native symbols. */
#define mAD_set_addressSel_tag_field func_8088BB78_jp
#define mAD_set_addressSel_tag_character func_8088BCF4_jp
#define mAD_set_addressSel_tag func_8088BF80_jp

typedef struct_8085E9B0_unk_10088 MenuInfo;
typedef struct NativeAddressOverlay {
    u8 pageBitfield;
    u8 pageCount;
    u8 procIdx;
    u8 curIdx;
    u8 nextIdx;
    u8 selectedEntry;
    u8 showMuseumAddress;
    u8 pageEntryCount[3];
    u8 unk_0A[2];
    f32 posX;
    f32 speedX;
    f32 pile[3];
    f32 goalPile[3];
    mMl_unk_00 playerMailName[5];
    mMl_unk_00 animalMailName[15];
    Gfx* savedDisplayList;
} NativeAddressOverlay;




/* GameCube mAD_cancel_edit; original native behavior retained. */
void func_8088ADB0_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* previous =
        &submenu->unk_2C->unk_10088[menu->unk_08];

    if (previous->procStatus == 1) {
        submenu->unk_2C->returnFunc(
            submenu, (struct_mSM_return_func_arg1*)menu);

        submenu->unk_2C->moveChgBase(
            (struct_mSM_move_chg_base_arg0*)previous, 4);

        sAdo_SysTrgStart(0x1003);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088AE48_jp.s")

/* GameCube mAD_pile_init. */
void func_8088AEB8_jp(NativeAddressOverlay* address, f32* pile, s32 idx) {
    if (address->pageCount == 2) {
        if (idx == 0) {
            pile[0] = 0.0f;
            pile[2] = 0.0f;
            pile[1] = 5.0f;
        } else {
            pile[0] = 5.0f;
            pile[2] = 5.0f;
            pile[1] = 0.0f;
        }
    } else if (address->pageCount == 3) {
        pile[idx] = 0.0f;
        pile[(idx + 1) % 3] = 5.0f;
        pile[(idx + 2) % 3] = 10.0f;
    } else {
        pile[0] = 0.0f;
        pile[1] = 0.0f;
        pile[2] = 0.0f;
    }
}

extern s32 func_8088AE48_jp(NativeAddressOverlay*, s32, s32);
extern void func_8088AEB8_jp(NativeAddressOverlay*, f32*, s32);
/* GameCube mAD_move_between; original native behavior retained. */
void func_8088AFC8_jp(Submenu* submenu, s32 add) {
    s32 next;
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;

    next = func_8088AE48_jp(address, address->curIdx, add);
    if (next != -1) {
        address->procIdx = 3;
        if (add == -1) {
            address->speedX = 1.0f;
        } else {
            address->speedX = -1.0f;
        }
        address->nextIdx = next;
        func_8088AEB8_jp(address, address->goalPile, next);
        sAdo_SysTrgStart(0x41C);
    }
}

/* GameCube mAD_move_cursol. */
void func_8088B060_jp(Submenu* submenu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;
    if (trigger & 2) {
        func_8088AFC8_jp(submenu, -1);
    } else if (trigger & 4) {
        if (address->selectedEntry < address->pageEntryCount[address->curIdx] - 1) {
            address->selectedEntry++;
            sAdo_SysTrgStart(1);
        } else {
            func_8088AFC8_jp(submenu, 1);
        }
    } else if (trigger & 8) {
        if (address->selectedEntry > 0) {
            address->selectedEntry--;
            sAdo_SysTrgStart(1);
        } else {
            func_8088AFC8_jp(submenu, -1);
        }
    } else if (trigger & 1) {
        func_8088AFC8_jp(submenu, 1);
    }
}

extern void func_800A3420_jp(mMl_unk_00*);
/* GameCube mAD_make_player_address. */
void func_8088B140_jp(NativeAddressOverlay* address) {
    s32 playerNo = common_data.playerNumber;
    mMl_unk_00* name = address->playerMailName;
    u8* count = &address->pageEntryCount[0];
    PersonalID_c* pid;
    s32 i;

    *count = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        if (i != playerNo) {
            pid = &SAVE_GET(saveFilePrivateInfo[i].playerId);
            if (mPr_NullCheckPersonalID(pid) == FALSE) {
                mPr_CopyPersonalID(&name->personalID, pid);
                name->type = 0;
                name++;
                (*count)++;
            }
        }
    }
    if (mPr_CheckMuseumAddress(common_data.privateInfo)) {
        func_800A3420_jp(name);
        (*count)++;
        address->showMuseumAddress = TRUE;
    } else {
        address->showMuseumAddress = FALSE;
    }
}

/* GameCube mAD_make_npc_address; first eight entries are page one. */
void func_8088B250_jp(NativeAddressOverlay* address) {
    Animal_c* animal = SAVE_GET(animals);
    mMl_unk_00* name = address->animalMailName;
    PersonalID_c* pid = &common_data.privateInfo->playerId;
    s32 i;
    s32 count = 0;
    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (mNpc_CheckFreeAnimalPersonalID(&animal->id) == FALSE &&
            mNpc_GetAnimalMemoryIdx(pid, animal->memories, ANIMAL_MEMORY_NUM) != -1) {
            mMl_set_mail_name_npcinfo(name, &animal->id);
            name++;
            count++;
        }
        animal++;
    }
    if (count < 8) {
        address->pageEntryCount[1] = count;
        address->pageEntryCount[2] = 0;
    } else {
        address->pageEntryCount[1] = 8;
        address->pageEntryCount[2] = count - 8;
    }
}

/* GameCube mAD_refuse_proc; original native behavior retained. */
void func_8088B330_jp(Submenu* submenu, MenuInfo* menu) {
    if (submenu->unk_2C->unk_10670.unk_1C & 0xD000) {
        func_8088ADB0_jp(submenu, menu);
    }
}

/* GameCube mAD_start_proc; original native behavior retained. */
void func_8088B36C_jp(Submenu* submenu, MenuInfo* menu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;
    if (trigger & 0x4000) {
        func_8088ADB0_jp(submenu, menu);
    } else if (trigger & 0x9000) {
        address->procIdx = 2;
        sAdo_SysTrgStart(2);
        func_8088AEB8_jp(address, address->pile, address->curIdx);
        address->selectedEntry = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B3E4_jp.s")

/* GameCube mAD_turn_page_proc; native uses 2.0/0.5 acceleration factors. */
void func_8088B588_jp(Submenu* submenu, UNUSED MenuInfo* menu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    u8 idx;
    s32 i;
    f32 pos = fabsf(address->posX);

    if (pos < 14.0f) {
        address->speedX *= 2.0f;
    } else if (pos > 30.0f) {
        address->speedX *= 0.5f;
        if (fabsf(address->speedX) < 0.5f) {
            idx = address->curIdx;
            address->curIdx = address->nextIdx;
            address->nextIdx = idx;
            address->procIdx = 4;
            if (address->speedX < 0.0f) {
                address->selectedEntry = 0;
            } else {
                address->selectedEntry = address->pageEntryCount[address->curIdx] - 1;
            }
            func_8088AEB8_jp(address, address->pile, address->curIdx);
            address->posX *= -1.0f;
            return;
        }
    }
    address->posX += address->speedX;
    for (i = 0; i < 3; i++) {
        chase_f(&address->pile[i], address->goalPile[i], 0.6f);
    }
}

void func_8088B708_jp(Submenu* submenu, UNUSED MenuInfo* menu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    f32 pos = fabsf(address->posX);
    if (pos > 30.0f) {
        address->speedX *= 2.0f;
    } else if (pos < 14.0f) {
        address->speedX *= 0.5f;
    }
    address->posX += address->speedX;
    if (address->posX * address->speedX > 0.0f) {
        address->posX = 0.0f;
        address->speedX = 0.0f;
        address->procIdx = 2;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B7C0_jp.s")

/* GameCube mAD_move_Wait; original native behavior retained. */
void func_8088B804_jp(Submenu* submenu, MenuInfo* menu) {
    typedef struct { u8 unk_00[2]; u8 headerPos; } NativeBoardHeaderState;
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    NativeBoardHeaderState* board = (NativeBoardHeaderState*)submenu->unk_2C->board;
    menu->nextProc = 1;
    if (board->headerPos == 1) {
        menu->procStatus = 1;
        menu->nextProc = 2;
        address->procIdx = 2;
        address->selectedEntry = 0;
        if (address->pageEntryCount[0] != 0) {
            address->curIdx = 0;
        } else if (address->pageEntryCount[1] != 0) {
            address->curIdx = 1;
        }
        func_8088AEB8_jp(address, address->pile, address->curIdx);
    }
}

/* GameCube mAD_move_End; original native behavior retained. */
void func_8088B890_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8088C874_jp[])(Submenu*, MenuInfo*);
/* GameCube mAD_address_ovl_move; original native behavior retained. */
void func_8088B8C0_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_13];
    menu->unk_0C(submenu);
    D_8088C874_jp[menu->procStatus](submenu, menu);
}

extern u8 D_8088C560_jp[][256];

/* Native vertex coordinates are ten times the later GameCube mesh units. */
void func_8088B920_jp(Submenu* submenu) {
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 count = ((NativeAddressOverlay*)submenu->unk_2C->addressOverlay)->pageEntryCount[i] - 1;
        if (count >= 0) {
            Vtx* vtx = (Vtx*)D_8088C560_jp[i];
            s32 offset;
            s32 j;
            Vtx* p;
            if (i == 0 && ((NativeAddressOverlay*)submenu->unk_2C->addressOverlay)->showMuseumAddress && count > 0) {
                count++;
            }
            offset = (s32)(count * (900.0f / 7.0f));
            for (j = 0, p = vtx; j != 16; j += 8, p += 8) {
                p[4].v.ob[1] = p[0].v.ob[1] - offset;
                p[6].v.ob[1] = p[1].v.ob[1] - offset;
                p[5].v.ob[1] = p[4].v.ob[1] - 170;
                p[7].v.ob[1] = p[6].v.ob[1] - 170;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B9F4_jp.s")
extern Color_RGBA8 D_8088C8A0_jp[2][3];
extern Gfx D_C0000E0[];
extern Gfx D_C000068[];

void mAD_set_addressSel_tag_field(GraphicsContext* gfx, f32 x, f32 y, s32 index, s32 layer) {
    Color_RGBA8* color;
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);
    Matrix_scale(0.1f, 0.1f, 1.0f, MTXMODE_APPLY);

    OPEN_DISPS(gfx);
    {
        Gfx* g = POLY_OPA_DISP;
        u8* texture = D_8088C560_jp[index];
        gSPSegment(g++, 8, texture);
        gSPMatrix(g++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(g++, D_C0000E0);
        color = &D_8088C8A0_jp[texture != D_8088C560_jp[0]][layer];
        gDPSetPrimColor(g++, 0, 255, color->r, color->g, color->b, 255);
        gSPDisplayList(g++, D_C000068);
        POLY_OPA_DISP = g;
    }
    CLOSE_DISPS(gfx);
}

extern Color_RGBA8 D_8088C8B8_jp[5];

/* GameCube mAD_set_addressSel_tag_character; native six-character names. */
void mAD_set_addressSel_tag_character(Submenu* submenu, Game_Play* game, f32 posX, f32 posY, s32 idx) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    s32 flag = (idx == address->curIdx) != FALSE && (address->procIdx == 2) != FALSE;
    s32 count;
    mMl_unk_00* name;
    s32 i;
    f32 offsetY;
    Color_RGBA8* color;

    count = address->pageEntryCount[idx];
    offsetY = 11.0f + (count - 1) * (3.0f / 7.0f);
    posX = ((posX + 7.0f) + -34.0f) + 160.0f;
    posY = 120.0f - ((posY - offsetY) + 17.0f);
    if (idx == 0) {
        name = address->playerMailName;
    } else if (idx == 1) {
        name = &address->animalMailName[0];
    } else {
        name = &address->animalMailName[8];
    }
    for (i = 0; i < count; i++, name++) {
        if (flag == TRUE && i == address->selectedEntry) {
            if (idx == 0 && address->showMuseumAddress && i == count - 1) {
                color = &D_8088C8B8_jp[4];
            } else {
                color = &D_8088C8B8_jp[3];
            }
        } else if (idx == 0) {
            if (address->showMuseumAddress && i == count - 1) {
                color = &D_8088C8B8_jp[2];
            } else {
                color = &D_8088C8B8_jp[0];
            }
        } else {
            color = &D_8088C8B8_jp[1];
        }
        func_80090E98_jp((Game*)game, (u8*)name->personalID.playerName, PLAYER_NAME_LEN,
            posX, posY, color->r, color->g, color->b, 255, FALSE, FALSE, 0.75f, 0.75f, 0);
        if (address->showMuseumAddress && i == count - 2 && idx == 0) {
            posY += 24.0f;
        } else {
            posY += 12.0f;
        }
    }
}

typedef struct AddressBoardView {
    u8 unk_00[0xB0];
    f32 pointX;
    f32 pointY;
} AddressBoardView;

extern void func_8088BCF4_jp(Submenu*, Game_Play*, f32, f32, s32);

/* GameCube mAD_set_addressSel_tag; native page order and transforms. */
void mAD_set_addressSel_tag(Submenu* submenu, GraphicsContext* gfx, Game_Play* game) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    AddressBoardView* board = (AddressBoardView*)submenu->unk_2C->board;
    s32 pageBitfield = address->pageBitfield;
    s32 idx = address->curIdx;
    f32 posX, posY, x, y;
    s32 i;
    s32 col = 2;

    if (board != NULL) {
        posX = board->pointX + 4.0f;
        posY = board->pointY - 20.0f;
    } else {
        posX = 0.0f;
        posY = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        if (idx == 0) {
            idx = 2;
        } else {
            idx--;
        }
        if ((pageBitfield >> idx) & 1) {
            if (idx == address->curIdx) {
                x = address->posX + posX;
            } else if (idx == address->nextIdx) {
                x = posX - address->posX;
            } else if ((address->procIdx == 3 && address->speedX < 0.0f) ||
                       (address->procIdx == 4 && address->speedX > 0.0f)) {
                x = posX - address->posX;
            } else {
                x = address->posX + posX;
            }
            x += address->pile[idx];
            y = posY - address->pile[idx];
            mAD_set_addressSel_tag_field(gfx, x, y, idx, col);
            submenu->unk_2C->setCharMatrix(gfx);
            mAD_set_addressSel_tag_character(submenu, game, x, y, idx);
        }
        col--;
    }
}

extern void func_8088B9F4_jp(Submenu*, Game_Play*, GraphicsContext*, f32, f32);
extern void func_8088BF80_jp(Submenu*, GraphicsContext*, Game_Play*);
void func_8088C18C_jp(Submenu* submenu, Game_Play* game, MenuInfo* menu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    SegmentBaseAddress[0xC] = (uintptr_t)menu->resources - K0BASE;
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 0xC, menu->resources);
    CLOSE_POLY_OPA_DISP(gfx);
    if (address->procIdx == 0 || address->procIdx == 1) {
        func_8088B9F4_jp(submenu, game, gfx, x, y);
    } else {
        func_8088BF80_jp(submenu, gfx, game);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C24C_jp.s")

void func_8088B8C0_jp(Submenu*);
void func_8088C24C_jp(Submenu*, Game_Play*);
/* GameCube mAD_address_ovl_set_proc; original native behavior retained. */
void func_8088C344_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_8088B8C0_jp;
    control->unk_04 = func_8088C24C_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C374_jp.s")

extern struct_func_8085D43C_jp_arg2 D_8088C8CC_jp;
extern NativeAddressOverlay B_8088C8F0_jp;
void func_8088C374_jp(Submenu*);
void func_8088B920_jp(Submenu*);

void func_8088C4A0_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    s32 first = FALSE;

    if (overlay->addressOverlay == NULL) {
        submenu->unk_2C->unk_106CC(
            submenu, &overlay->unk_10088[SUBMENU_PROGRAM_13].resources,
            &D_8088C8CC_jp);
        overlay->addressOverlay = &B_8088C8F0_jp;
        first = TRUE;
    }
    func_8088C374_jp(submenu);
    func_8088C344_jp(submenu);
    if (first) {
        func_8088B920_jp(submenu);
    }
}

/* GameCube mAD_address_ovl_destruct; original native behavior retained. */
void func_8088C548_jp(Submenu* submenu) {
    submenu->unk_2C->addressOverlay = NULL;
}
