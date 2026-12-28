#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "m_common_data.h"
#include "audio.h"
#include "6C97F0.h"
#include "m_cpak.h"
#include "s_cpak.h"
#include "padmgr.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


s32 func_808A2EA0_jp(Submenu* submenu, s32 channel) {
    PakInfo* pak;
    OSPfsInfo* pfs;
    OSPfsState* state;
    s32 i;
    OSMesgQueue* lock;
    pak = mCPk_get_pkinfo();
    pfs = &pak->pfsInfo;
    state = pak->unk_94;

    for (i = 0; i < 16; i++, state++) {
        bzero(state, sizeof(OSPfsState));
    }

    if (submenu->unk_00 == 4 &&
        !mCPk_PakOpen(pak, channel)) {
        return 0;
    }

    lock = padmgr_LockSerialMesgQ();

    if (!mCPk_NoteNum(pak)) {
        padmgr_UnlockSerialMesgQ(lock);
        return 0;
    }

    state = pak->unk_94;

    for (i = 0; i < 16; i++, state++) {
        pfs->fileNo = i;

        if (!sCPk_FileState(pfs, state) &&
            pfs->err != 0 &&
            pfs->err != 5) {
            padmgr_UnlockSerialMesgQ(lock);
            return 0;
        }
    }

    if (!mCPk_FreeBlockNum(pak)) {
        padmgr_UnlockSerialMesgQ(lock);
        return 0;
    }

    padmgr_UnlockSerialMesgQ(lock);
    return 1;
}

s32 func_808A2FF0_jp(s32 index) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSPfsState* state = &pak->unk_94[index];
    OSMesgQueue* lock = padmgr_LockSerialMesgQ();
    s32 result = sCPk_DeleteFile(&pak->pfsInfo, state);
    padmgr_UnlockSerialMesgQ(lock);
    return result;
}

s32 func_808A3054_jp(void) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSMesgQueue* lock = padmgr_LockSerialMesgQ();
    s32 result = sCPk_RepairID(&pak->pfsInfo);
    padmgr_UnlockSerialMesgQ(lock);
    return result;
}

typedef struct NativeCPManageOverlay {
    u8 unk_00[2];
    u8 unk_02, unk_03;
    u8 unk_04[2];
    s16 timer;
    f32 position, offset;
} NativeCPManageOverlay;
void func_808A309C_jp(MenuInfo* menu, NativeCPManageOverlay* state) {
    state->unk_02 = 0;
    menu->procStatus = 0;
    if (menu->unk_38 == 9) {
        state->unk_03 = 8;
        menu->nextProc = 0;
    } else {
        menu->nextProc = 4;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A30D0_jp.s")

extern void func_808A30D0_jp(NativeCPManageOverlay*, MenuInfo*, s32);

void func_808A3164_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state =
        submenu->unk_2C->unk_10718;

    if (state->unk_02 == 0) {
        state->position -= 0.2f;

        if (state->position < 0.0f) {
            state->position = 0.0f;
            menu->procStatus = menu->nextProc;

            if (menu->procStatus == 0) {
                state->unk_02 = 1;

                state->unk_04[0] = menu->unk_38;
                menu->unk_38 = state->unk_03;

                if (menu->unk_38 == 0 ||
                    menu->unk_38 == 1 ||
                    menu->unk_38 == 2) {
                    menu->nextProc = 1;
                    state->timer = 15;
                } else {
                    menu->nextProc = 2;
                }
            }
        }

        if (state->position < state->offset) {
            state->offset = state->position;
        }
    } else if (state->unk_02 == 1) {
        state->position += 0.2f;

        if (state->position > 1.0f) {
            state->position = 1.0f;
            menu->procStatus = menu->nextProc;
            state->unk_00[0] = 0;
            state->unk_00[1] = 0;
        }
    } else {
        state->offset += 0.2f;

        if (state->offset > 1.0f) {
            state->offset = 1.0f;
            menu->procStatus = 3;
        }
    }
}

void func_808A32B4_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state =
        submenu->unk_2C->unk_10718;

    if (state->timer > 0) {
        state->timer--;
        return;
    }

    if (menu->unk_38 == 2) {
        if (!func_808A2FF0_jp(menu->unk_3C)) {
            func_808A30D0_jp(state, menu, 7);
            return;
        }
    } else if (menu->unk_38 == 0) {
        if (menu->unk_08 == 0x11) {
            PakInfo* pak = mCPk_get_pkinfo();
            OSPfsInfo* pfs = &pak->pfsInfo;

            if (func_80079EA4_jp(
                    (void*)menu->unk_40,
                    mCPk_get_pkinfo()) != 1 &&
                pfs->err != 5) {
                func_808A30D0_jp(state, menu, 5);

                if (state->unk_03 == 3) {
                    state->unk_03 = 5;
                }
                return;
            }
        } else {
            if (!func_808A2EA0_jp(submenu, 0)) {
                func_808A30D0_jp(state, menu, 5);

                if (state->unk_03 == 3) {
                    menu->unk_3C = 1;
                } else {
                    return;
                }
            }
        }
    } else {
        s32 result = func_80079E54_jp(
            (D801047B0Struct*)menu->unk_40,
            mCPk_get_pkinfo());

        if (result == -1) {
            func_808A30D0_jp(state, menu, 4);
            return;
        }

        if (result == 0) {
            return;
        }
    }

    menu->procStatus = 0;
    menu->nextProc = 4;
    state->unk_02 = 0;
}

void func_808A3434_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state;
    s32 trigger;
    trigger = submenu->unk_2C->unk_10670.unk_1C;
    state = submenu->unk_2C->unk_10718;

    if (trigger & 0xD000) {
        if (menu->unk_38 == 10) {
            state->unk_03 = 0;
            state->unk_02 = 0;
            menu->procStatus = 0;
            menu->nextProc = 0;
        } else if (menu->unk_38 == 8 ||
                   menu->unk_38 == 9) {
            if (trigger & 0x9000) {
                state->unk_02 = 2;
                menu->procStatus = 0;
                menu->nextProc = 0;
                state->unk_04[1] = 0;
            } else {
                func_808A309C_jp(menu, state);
            }
        } else if (state->unk_04[0] == 9 &&
                   (menu->unk_38 == 3 ||
                    menu->unk_38 == 6)) {
            state->unk_03 = 0;
            state->unk_02 = 0;
            menu->procStatus = 0;
            menu->nextProc = 0;
        } else {
            menu->procStatus = 0;
            menu->nextProc = 4;
            state->unk_02 = 0;
        }
    }

    state->unk_00[0] = (state->unk_00[0] + 1) % 30;

    if (state->unk_00[0] < 15) {
        state->unk_00[1] =
            (s32)((u32)state->unk_00[0] * 255.0f / 15.0f);
    } else {
        state->unk_00[1] =
            (s32)((30 - state->unk_00[0]) * 255.0f / 15.0f);
    }
}

void func_808A35EC_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state;
    s32 trigger;
    trigger = submenu->unk_2C->unk_10670.unk_1C;
    state = submenu->unk_2C->unk_10718;

    if (trigger & 0x9000) {
        if (menu->unk_38 == 8) {
            state->unk_02 = 0;
            menu->procStatus = 0;

            if (state->unk_04[1] == 0) {
                menu->nextProc = 0;
                state->unk_03 = 10;
            } else if (state->unk_04[1] == 1) {
                menu->nextProc = 0;
                state->unk_03 = 9;
            } else {
                menu->nextProc = 4;
            }
        } else if (state->unk_04[1] == 0) {
            if (func_808A3054_jp() == 0) {
                func_808A30D0_jp(state, menu, 8);
            } else {
                state->unk_03 = 0;
                state->unk_02 = 0;
                menu->procStatus = 0;
                menu->nextProc = 0;
            }
        } else {
            func_808A309C_jp(menu, state);
        }
    } else if (trigger & 0x4000) {
        func_808A309C_jp(menu, state);
    } else {
        s32 count;
        if (menu->unk_38 == 8) {
            count = 3;
        } else {
            count = 2;
        }

        if ((trigger & 4) &&
            state->unk_04[1] < count - 1) {
            state->unk_04[1]++;
        } else if ((trigger & 8) &&
                   state->unk_04[1] > 0) {
            state->unk_04[1]--;
        }
    }
}

void func_808A3758_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_808A4580_jp[])(Submenu*, MenuInfo*);

void func_808A3788_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    MenuInfo* menu = &overlay->unk_10088[SUBMENU_PROGRAM_18];

    menu->unk_0C(submenu);
    D_808A4580_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A37F0_jp.s")

extern void func_808A37F0_jp(Submenu*, MenuInfo*, Game_Play*);

void func_808A4004_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_18];
    menu->unk_10(submenu, game);
    func_808A37F0_jp(submenu, menu, game);
}

extern void func_808A3788_jp(Submenu*);

void func_808A4058_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10670* control = &overlay->unk_10670;
    control->unk_00 = func_808A3788_jp;
    control->unk_04 = func_808A4004_jp;
}

void func_808A4084_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state = submenu->unk_2C->unk_10718;

    submenu->unk_2C->animationFlag = FALSE;
    menu->procStatus = 0;

    if (menu->unk_38 == 0 || menu->unk_38 == 1 || menu->unk_38 == 2) {
        menu->nextProc = 1;
        state->timer = 15;
    } else {
        menu->nextProc = 2;
    }

    state->position = 0.0f;
    state->offset = 0.0f;
    state->unk_02 = 1;
}

extern struct_func_8085D43C_jp_arg2 D_808A45B4_jp;
extern u8 B_808A45D0_jp[];
extern void func_808A4084_jp(Submenu*, MenuInfo*);

void func_808A40F0_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_10718 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_18].resources, &D_808A45B4_jp);
        overlay->unk_10718 = B_808A45D0_jp;
    }
    func_808A4084_jp(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_18]);
    func_808A4058_jp(submenu);
}

void func_808A4188_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10718 = NULL;
}
