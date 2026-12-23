#include "audio.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"

typedef struct NpcDrawJointView {
    Actor actor;
    u8 unk_174[0x848 - 0x174];
    ToolActor* leftTool;
    xyz_t leftHandPosition;
    u8 unk_858[8];
    ToolActor* rightTool;
    xyz_t rightHandPosition;
    u8 unk_870[0x18];
    xyz_t feet[2];
} NpcDrawJointView;

typedef struct NpcFaceFrame {
    u8 texture;
    u8 duration;
} NpcFaceFrame;

typedef struct NpcFaceSequence {
    u8 type;
    u8 previousType;
    u8 pattern;
    u8 framesLeft;
    u8 texture;
    u8 ticksLeft;
    s8 stoppedTexture;
    u8 loopsLeft;
} NpcFaceSequence;

struct NpcFollowTimerView;
#include "m_demo.h"
#include "c_keyframe.h"
#include "sys_math_atan.h"
#include "sys_matrix.h"
#include "ac_npc.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_math.h"
#include "attributes.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_std_dma.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct NpcControl {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x7B4];
    /* 0x928 */ Actor* doorExitActor;
    /* 0x92C */ s32 doorExitTimer;
    /* 0x930 */ Actor* umbrellaOpenActor;
    /* 0x934 */ s32 umbrellaOpenTimer;
    /* 0x938 */ u8 unk_938[4];
} NpcControl;

void func_8053a354(Actor* thisx, Game_Play* game_play);
void func_8053a6fc(Actor* thisx, Game_Play* game_play);
void func_8053aab0(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Profile = {
    /* */ ACTOR_NPC,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc),
    /* */ func_8053a354,
    /* */ func_8053a6fc,
    /* */ func_8053aab0,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

extern ClObjPipe_Init aNPC_CoInfoData;
extern CollisionCheck_Status_Init aNPC_StatusData;
#if 0
ClObjPipe_Init aNPC_CoInfoData = { { OC1_1 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_PIPE }, { ELEM_FLAG_1 }, { { 0x14, 0x1E, 0, { 0, 0, 0 } } } };
CollisionCheck_Status_Init aNPC_StatusData = { 0, 0x14, 0x1E, 0, 50 };
#endif

typedef struct NpcClothBank {
    u8 unk_00[4];
    void* dst;
    u8 unk_08[0xC];
    DmaRequest request;
    OSMesgQueue queue;
    OSMesg message;
    u8 unk_50[4];
} NpcClothBank;

extern u8 D_B68000[];
extern u8 D_B88000[];

typedef struct NpcClothLoadEntry {
    /* 0x00 */ u8 loading;
    /* 0x01 */ u8 initFlag;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ u16 item;
    /* 0x06 */ s8 useCount;
    /* 0x07 */ u8 bankId;
    /* 0x08 */ NpcClothBank texture;
    /* 0x5C */ NpcClothBank palette;
} NpcClothLoadEntry; // size = 0xB0

const char RO_STR_809837C0_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809837D8_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809837F0_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_80983808_jp[24] = "../ac_npc_cloth.c_inc";

s32 func_809735B0_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->texture;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B68000 + index * 512, 512, 0, queue,
                            NULL, RO_STR_809837C0_jp, 61);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

s32 func_8097366C_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->palette;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B88000 + index * 32, 32, 0, queue,
                            NULL, RO_STR_809837D8_jp, 98);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

void func_80973728_jp(Actor* actor) {
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(actor + 1);
    s32 i;
    s32 index;
    s32 done;
    s32 item;

    for (i = 0; i < 10; i++, entry++) {
        item = entry->item;
        if (item != 0 && entry->loading == 1) {
            if (((item & 0xF000) >> 12) != 2 || ((item & 0xF00) >> 8) != 4) {
                item = entry->item = 0x2400;
            }
            index = item - 0x2400;
            done = func_809735B0_jp(entry, index);
            if (!func_8097366C_jp(entry, index)) {
                done = 0;
            }
            if (done == 1) {
                entry->loading = 0;
            }
        }
    }
}

void func_8097381C_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->texture.dst, (RomOffset)D_B68000 + index * 512, 512, RO_STR_809837F0_jp, 182);
}

void func_80973870_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->palette.dst, (RomOffset)D_B88000 + index * 32, 32, RO_STR_80983808_jp, 217);
}

extern Actor* D_80981970_jp;

void func_809738C4_jp(void) {
    Actor* control = D_80981970_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i;
    s32 index;
    s32 item;

    for (i = 0; i < 10; i++, entry++) {
        item = entry->item;
        if (item != 0 && entry->loading == 1) {
            if (((item & 0xF000) >> 12) != 2 || ((item & 0xF00) >> 8) != 4) {
                item = entry->item = 0x2400;
            }
            index = item - 0x2400;
            func_8097381C_jp(entry, index);
            func_80973870_jp(entry, index);
            entry->loading = 0;
        }
    }
}

void func_809739A0_jp(void) {
    Actor* control = D_80981970_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->item != 0) {
            entry->loading = 1;
        } else {
            entry->item = 0;
            entry->useCount = 0;
        }
    }
}

s32 func_80973AD8_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->item == item) {
            return i;
        }
    }
    return -1;
}

s32 func_80973B8C_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 index = func_80973AD8_jp(entry, item);

    if (index != -1) {
        entry[index].initFlag = 0;
        entry[index].useCount++;
    }
    return index + 1;
}

s32 func_80973BF4_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->item == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_80973CE8_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->loading == 0 && entry->initFlag == 0 && entry->useCount == 0) {
            return i;
        }
    }
    return -1;
}

void func_80973E6C_jp(Actor* actor) {
    s32 index = *(s8*)((u8*)actor + 0x728) - 1;
    if (index >= 0) {
        Actor* control = D_80981970_jp;
        NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
        entry[index].useCount--;
    }
}

void func_80973EAC_jp(u16 item) {
    Actor* control = D_80981970_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i = func_80973AD8_jp(entry, item);

    if (i == -1) {
        i = func_80973BF4_jp(entry);
        if (i == -1) {
            i = func_80973CE8_jp(entry);
        }
        if (i != -1) {
            entry += i;
            entry->loading = 1;
            entry->initFlag = 1;
            entry->useCount = 0;
            entry->item = item;
            entry->texture.request.vrom = 0;
            entry->palette.request.vrom = 0;
        }
    }
}

s32 func_80973F50_jp(u16 item) {
    s32 i;
    Actor* control = D_80981970_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 ready = 0;

    for (i = 0; i < 10; i++) {
        if (entry->item == item && entry->loading == 0) {
            ready = 1;
            break;
        }
        entry++;
    }
    return ready;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80973FAC_jp.s")


void func_809740AC_jp(void) {
    func_809739A0_jp();
    func_809738C4_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809740D4_jp.s")

s32 func_80974184_jp(Npc* npc) {
    s32 mood = 0;

    if (!(npc->demoFlags & 0x1000)) {
        Animal_c* animal = npc->npcInfo.animal;

        if (animal != NULL) {
            mood = animal->mood;
        }
    }
    return mood;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809741B4_jp.s")

typedef struct NpcAnimationBank {
    s16 id;
    s8 useCount;
    u8 unk_03[5];
} NpcAnimationBank;

void func_80974270_jp(NpcAnimationBank* bank, s32 idx) {
    if (idx >= 0) {
        bank += idx;
        bank->useCount--;
        if (bank->useCount < 0) {
            bank->useCount = 0;
        }
    }
}

typedef struct NpcAnimationBanksView {
    u8 unk_000[0x85C];
    u8* bankStorage;
    NpcAnimationBank banks[20];
} NpcAnimationBanksView;

typedef struct NpcAnimationSlotsView {
    u8 unk_000[0x34C];
    u8* mainBankData;
    s8 mainBank;
    u8 unk_351[0x1B7];
    u8* subBank0Data;
    s8 subBank0;
    u8 unk_50D[0x1B7];
    u8* subBank1Data;
    s8 subBank1;
} NpcAnimationSlotsView;

void func_809742A0_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots) {
    NpcAnimationBank* banks = actor->banks;

    func_80974270_jp(banks, slots->mainBank);
    func_80974270_jp(banks, slots->subBank0);
    func_80974270_jp(banks, slots->subBank1);
}

s32 func_809742F4_jp(NpcAnimationBanksView* actor, s32 id) {
    NpcAnimationBank* bank = actor->banks;
    s32 i;

    for (i = 0; i < 20; i++, bank++) {
        if (id == bank->id) {
            bank->useCount++;
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809743A4_jp.s")

extern u8* D_809821CC_jp[];
extern u8 D_6000000[];

u8* func_809744A0_jp(NpcAnimationBanksView* actor, s32 slot, s32 part) {
    u32 bank = (u32)actor->bankStorage + (u32)slot * 0xC00;
    u32 off = ((u32)D_809821CC_jp[part] - (u32)D_6000000 + 8);
    return (u8*)(bank - off);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809744E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974610_jp.s")

typedef struct NpcAnimationBankRequest NpcAnimationBankRequest;

s8 func_80974610_jp(NpcAnimationBanksView* actor, NpcAnimationBankRequest* request, u8** data);

void func_809746BC_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots, NpcAnimationBankRequest* main,
                      NpcAnimationBankRequest* sub0, NpcAnimationBankRequest* sub1) {
    func_809742A0_jp(actor, slots);
    slots->mainBank = func_80974610_jp(actor, main, &slots->mainBankData);
    slots->subBank0 = func_80974610_jp(actor, sub0, &slots->subBank0Data);
    slots->subBank1 = func_80974610_jp(actor, sub1, &slots->subBank1Data);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974734_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809747BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974884_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809749D0_jp.s")

typedef struct NpcSoundTiming {
    s32 count;
    s32* frames;
} NpcSoundTiming;

typedef struct NpcPoseFrameView {
    Actor actor;
    u8 unk_174[0x198 - 0x174];
    FrameControl mainFrameControl;
    u8 unk_1B0[0x6CC - 0x1B0];
    NpcSoundTiming footstepTiming[2];
    s32 soundCount;
    u8 soundData[0x80C - 0x6E0];
    u32 demoFlags;
    u8 unk_810[0x888 - 0x810];
    xyz_t feet[2];
} NpcPoseFrameView;

typedef struct NpcAnimationSound {
    NpcSoundTiming timing;
    u16 soundId;
} NpcAnimationSound;

s32 func_80974CFC_jp(Actor* actor, NpcSoundTiming* timing) {
    s32 found = FALSE;
    s32 count = timing->count;
    s32* frame = timing->frames;
    FrameControl* control = &((NpcPoseFrameView*)actor)->mainFrameControl;

    while (count != 0) {
        if (cKF_FrameControl_passCheck_now(control, (f32)*frame) == TRUE) {
            found = TRUE;
            break;
        }
        frame++;
        count--;
    }
    return found;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974D88_jp.s")

void func_80974F08_jp(Actor* actor, NpcAnimationSound* sound) {
    extern s32 func_80974CFC_jp(Actor*, NpcSoundTiming*);
    extern void func_80975980_jp(Actor*, u16);

    if (func_80974CFC_jp(actor, &sound->timing) == TRUE) {
        func_80975980_jp(actor, sound->soundId);
    }
}

void func_80974F4C_jp(Actor* actor, Game_Play* play) {
    extern void func_80974D88_jp(Actor*, Game_Play*, xyz_t*, NpcSoundTiming*);
    extern void func_80974F08_jp(Actor*, NpcAnimationSound*);
    NpcPoseFrameView* npc = (NpcPoseFrameView*)actor;

    if (!(npc->demoFlags & 0x800)) {
        func_80974D88_jp(actor, play, &npc->feet[0], &npc->footstepTiming[0]);
        func_80974D88_jp(actor, play, &npc->feet[1], &npc->footstepTiming[1]);
    }
    {
        s32 count = npc->soundCount;
        NpcAnimationSound* sound = (NpcAnimationSound*)npc->soundData;

        while (count != 0) {
            func_80974F08_jp(actor, sound);
            sound++;
            count--;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974FD8_jp.s")

typedef struct NpcTalkAnimationView {
    Actor actor;
    u8 unk_174[0x800 - 0x174];
    u8 forceTalking;
} NpcTalkAnimationView;

s32 func_809750E0_jp(Actor* actor) {
    extern s32 func_8009E6D4_jp(void);
    s32 unusedStack; /* Match the original IDO stack layout. */
    s32 active = FALSE;

    if (((mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) &&
         func_8009E6D4_jp() == TRUE) || ((NpcTalkAnimationView*)actor)->forceTalking != 0) {
        active = TRUE;
    }
    return active;
}

NpcFaceFrame* func_80975158_jp(s32 type, s32 pattern, s32 frame, s32 part) {
    extern NpcFaceFrame*** D_80982AC4_jp[];

    return &D_80982AC4_jp[part][pattern][type][frame];
}

u8 func_80975190_jp(s32 type, s32 pattern, s32 part) {
    extern u8** D_80982AF4_jp[];

    return D_80982AF4_jp[part][pattern][type];
}

void func_809751BC_jp(NpcFaceSequence* sequence, u8 type, s32 part, s32 wait, u8 loops) {
    extern f32 D_FLT_80982AFC_jp[];
    extern NpcFaceFrame* func_80975158_jp(s32, s32, s32, s32);
    extern u8 func_80975190_jp(s32, s32, s32);
    u8 pattern = (u8)(fqrand() * D_FLT_80982AFC_jp[part]);
    NpcFaceFrame* frame = func_80975158_jp(type, pattern, 0, part);

    sequence->type = type;
    sequence->pattern = pattern;
    sequence->framesLeft = func_80975190_jp(type, pattern, part);
    sequence->texture = frame->texture;
    if (wait == -1) {
        sequence->ticksLeft = frame->duration;
    } else {
        sequence->ticksLeft = wait;
    }
    sequence->loopsLeft = loops;
}

void func_80975300_jp(NpcFaceSequence* sequence) {
    sequence->texture = sequence->stoppedTexture;
    sequence->ticksLeft = 0;
    sequence->framesLeft = 0;
    sequence->loopsLeft = 1;
}

void func_80975320_jp(NpcFaceSequence* sequence, s32 part) {
    extern NpcFaceFrame* func_80975158_jp(s32, s32, s32, s32);
    NpcFaceFrame* frame;

    sequence->framesLeft--;
    frame = func_80975158_jp(sequence->type, sequence->pattern, sequence->framesLeft, part);
    sequence->texture = frame->texture;
    sequence->ticksLeft = frame->duration;
}

void func_80975370_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809751BC_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80975320_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809751BC_jp(sequence, sequence->type, part, -1, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809751BC_jp(sequence, sequence->type, part, 32 + RANDOM(16), 1.0f + RANDOM_F(3));
            } else {
                func_809751BC_jp(sequence, sequence->type, part, -1, sequence->loopsLeft);
            }
        } else {
            func_80975320_jp(sequence, part);
        }
    } else {
        sequence->ticksLeft--;
    }
}

void func_809755A0_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809751BC_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80975320_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809751BC_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809751BC_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
            } else {
                func_809751BC_jp(sequence, sequence->type, part, 0, sequence->loopsLeft);
            }
        } else {
            func_80975320_jp(sequence, part);
        }
    } else {
        sequence->ticksLeft--;
    }
}

typedef struct NpcSampleDataView {
    u8 unk_000[0x184];
    u8* samples;
} NpcSampleDataView;

typedef struct NpcSampleCursorView {
    u8 unk_00[4];
    u8 sample;
    u8 unk_05[3];
    s32 index;
} NpcSampleCursorView;

void func_809757B4_jp(NpcSampleDataView* actor, NpcSampleCursorView* cursor) {
    cursor->sample = (cursor->index + actor->samples)[-1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809757D0_jp.s")

typedef struct NpcRangeView {
    u8 unk_000[0x1A4];
    f32 unk_1A4;
    u8 unk_1A8[0x582];
    u8 unk_72A;
    u8 unk_72B[0x11];
    f32 unk_73C;
} NpcRangeView;

void func_80975954_jp(NpcRangeView* npc) {
    if (npc->unk_72A == 0) {
        npc->unk_73C = 1.0f;
    }
    npc->unk_1A4 = npc->unk_73C;
}

void func_80975980_jp(Actor* actor, u16 id) {
    sAdo_OngenTrgStart((u16)id, &actor->world.pos);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809759B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975A08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975AEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975C38_jp.s")

typedef struct NpcStateClearView {
    u8 unk_000[0x840];
    u8 unk_840;
    s16 unk_842;
    u8 unk_844;
    u8 unk_845;
    s32 unk_848;
} NpcStateClearView;

void func_80975CBC_jp(NpcStateClearView* actor) {
    actor->unk_840 = 0;
    actor->unk_842 = 0;
    actor->unk_844 = 0;
    actor->unk_845 = 0;
    actor->unk_848 = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975CD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975DBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975E20_jp.s")

/* Native NPC actions and schedules, named using corresponding GameCube routines. */
#define aNPC_act_wait_main_proc func_80978F88_jp
#define aNPC_act_walk_main_proc func_809790C8_jp
#define aNPC_set_avoid_pos func_80977468_jp
#define aNPC_set_dst_pos func_809774A0_jp
#define aNPC_act_greeting_chg_step func_8097A0FC_jp
#define aNPC_act_greeting_chg_cloth func_8097A2F8_jp
#define aNPC_act_greeting_main_proc func_8097A334_jp
#define aNPC_act_leave_house_init_proc func_8097AEA0_jp
#define aNPC_act_umb_close_init_proc func_8097B0A0_jp
#define aNPC_act_ensou_init_proc func_8097BB40_jp
#define aNPC_act_pitfall_chg_step func_8097BBA0_jp
#define aNPC_act_pitfall_fall func_8097BC78_jp
#define aNPC_act_pitfall_init_proc func_8097BCF8_jp
#define aNPC_set_hide_flg func_8097E8A0_jp
#define aNPC_think_sleep_set_force_schedule func_8097E5F4_jp
#define aNPC_think_init_proc func_8097E770_jp
#define aNPC_think_main_proc func_8097E7BC_jp
#define aNPC_check_chg_schedule func_8097E8E8_jp
#define aNPC_schedule_init_proc func_8097F084_jp
#define aNPC_set_schedule func_8097F0E4_jp
#define aNPC_schedule_proc func_8097F108_jp
#define aNPC_in_house_schedule_think_init func_8097EB24_jp
#define aNPC_sleep_schedule_think_init func_8097ECF8_jp
#define aNPC_stand_schedule_init_proc func_8097EF38_jp
#define aNPC_wander_schedule_main_proc func_8097EFAC_jp
#define aNPC_wander_schedule_init_proc func_8097EFF4_jp
#define aNPC_act_greeting_init_proc func_8097A3A0_jp
#define aNPC_think_wait_init_proc func_8097D400_jp
#define aNPC_think_wait_proc func_8097D438_jp
#define aNPC_think_into_house_init_proc func_8097DF0C_jp
#define aNPC_think_wander_init_proc func_8097DB60_jp
#define aNPC_act_wait_proc func_80979098_jp
#define aNPC_act_walk_proc func_8097924C_jp
#define aNPC_act_run_proc func_80979404_jp
#define aNPC_act_turn_proc func_80979568_jp
#define aNPC_act_greeting_proc func_8097A3D8_jp
#define aNPC_act_talk_proc func_8097A740_jp
#define aNPC_act_into_house_proc func_8097AAC8_jp
#define aNPC_act_leave_house_proc func_8097AEE0_jp
#define aNPC_act_umb_open_proc func_8097B000_jp
#define aNPC_act_umb_close_proc func_8097B0CC_jp
#define aNPC_act_trans_proc func_8097B47C_jp
#define aNPC_act_get_proc func_8097BAE4_jp
#define aNPC_act_ensou_proc func_8097BB70_jp
#define aNPC_act_pitfall_proc func_8097BD54_jp
#define aNPC_act_revive_proc func_8097BE3C_jp
#define aNPC_think_wander_proc func_8097DBA0_jp
#define aNPC_think_go_home_proc func_8097DEDC_jp
#define aNPC_think_into_house_proc func_8097DF78_jp
#define aNPC_think_leave_house_proc func_8097E080_jp
#define aNPC_think_in_block_proc func_8097E434_jp
#define aNPC_think_pitfall_proc func_8097E5C4_jp
#define aNPC_think_sleep_proc func_8097E71C_jp
#define aNPC_field_schedule_proc func_8097EAF4_jp
#define aNPC_in_house_schedule_proc func_8097ECC8_jp
#define aNPC_sleep_schedule_proc func_8097EE90_jp
#define aNPC_stand_schedule_proc func_8097EF7C_jp
#define aNPC_wander_schedule_proc func_8097F030_jp
#define aNPC_act_talk_main_proc func_8097A670_jp
#define aNPC_act_leave_house_main_proc func_8097AE6C_jp
#define aNPC_act_pitfall_main_proc func_8097BCC4_jp
#define aNPC_act_into_house_main_proc func_8097AA1C_jp
#define aNPC_act_walk_chg_data_proc func_8097915C_jp
#define aNPC_act_run_chg_data_proc func_80979310_jp
#define aNPC_act_turn_chg_data_proc func_80979480_jp
#define aNPC_act_wait_chg_data_proc func_80979004_jp
#define aNPC_act_wait_init_proc func_80979050_jp
#define aNPC_act_run_main_proc func_8097927C_jp
#define aNPC_act_turn_main_proc func_80979434_jp
#define aNPC_act_talk_chg_step func_8097A4BC_jp
#define aNPC_act_into_house_chg_step func_8097A770_jp
#define aNPC_act_leave_house_chg_step func_8097ACE0_jp
#define aNPC_act_turn func_80978DE0_jp
#define aNPC_act_anm_seq func_80978EE8_jp
#define aNPC_act_talk_turn func_8097A4F0_jp
#define aNPC_act_into_house_turn func_8097A7F0_jp
#define aNPC_act_leave_house_out_of_door func_8097ADC4_jp
#define aNPC_act_revive_main_proc func_8097BD84_jp
#define aNPC_act_ensou_main_proc func_8097BB14_jp
#define aNPC_think_demo_allways func_8097CC34_jp
#define aNPC_check_home_block func_8097E928_jp

extern s32 (*D_809832D0_jp[])(Npc*);
extern u8 D_80983374_jp[];
extern void func_8097B854_jp(Npc*, Game_Play*);
extern void func_8097965C_jp(Npc*);
extern void (*D_80983380_jp[])(Npc*, Game_Play*);
extern u8 D_809834AC_jp[];
extern void func_8097E860_jp(Npc*, u8);
void aNPC_act_wait_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_walk_main_proc(Npc* npc, Game_Play* play);
void aNPC_set_avoid_pos(Npc* npc, f32 x, f32 z, u8 direction);
void aNPC_set_dst_pos(Npc* npc, f32 x, f32 z);
void aNPC_act_greeting_chg_step(Npc* npc, u8 step);
void aNPC_act_greeting_chg_cloth(Npc* npc, Game_Play* play);
void aNPC_act_greeting_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_umb_close_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_ensou_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_chg_step(Npc* npc, u8 step);
void aNPC_act_pitfall_fall(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_init_proc(Npc* npc, Game_Play* play);
void aNPC_set_hide_flg(Npc* npc, u8 hide);
void aNPC_think_sleep_set_force_schedule(Npc* npc);
extern void (*D_809835F8_jp[])(Npc*, Game_Play*, s32);
extern void (*D_80983678_jp[])(Npc*, Game_Play*, s32);
extern s32 D_80983638_jp[];
extern s32 D_80983650_jp[];
extern void func_8097E8A0_jp(Npc*, u8);
extern void func_80979F00_jp(Npc*, Game_Play*);
extern void func_8097A0FC_jp(Npc*, u8);
extern u16 D_80981940_jp[];
extern s32 func_8097BF90_jp(Npc*, u8, u8, u8, u16*);
extern void func_809774A0_jp(Npc*, f32, f32);
extern void func_8097DBD0_jp(Npc*, Game_Play*);
void aNPC_think_init_proc(Npc* npc, Game_Play* play, s32 idx);
void aNPC_think_main_proc(Npc* npc, Game_Play* play);
s32 aNPC_check_chg_schedule(Npc* npc, s32 step);
void aNPC_schedule_init_proc(Npc* npc, Game_Play* play);
void func_8097F0BC_jp(Npc* npc, Game_Play* play, u8 type);
void aNPC_set_schedule(Npc* npc, Game_Play* play);
void aNPC_schedule_proc(Actor* actor, Game_Play* play);
void aNPC_in_house_schedule_think_init(Npc* npc, Game_Play* play);
void aNPC_sleep_schedule_think_init(Npc* npc, Game_Play* play, u8 step);
void aNPC_stand_schedule_init_proc(Npc* npc, Game_Play* play);
void aNPC_wander_schedule_main_proc(Npc* npc, Game_Play* play);
void aNPC_wander_schedule_init_proc(Npc* npc, Game_Play* play);
void func_8097ED30_jp(Npc* npc, Game_Play* play);
s32 aNPC_act_turn(Npc* npc);
s32 aNPC_check_home_block(Npc* npc);
void func_8097776C_jp(Npc* npc);
void aNPC_act_greeting_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wait_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wait_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_into_house_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wander_init_proc(Npc* npc, Game_Play* play);
extern void (*D_809832BC_jp[])(Npc*, Game_Play*);
extern void (*D_809832E0_jp[])(Npc*, Game_Play*);
extern void (*D_80983304_jp[])(Npc*, Game_Play*);
extern void (*D_80983320_jp[])(Npc*, Game_Play*);
extern void (*D_809833A4_jp[])(Npc*, Game_Play*);
extern void (*D_809833C0_jp[])(Npc*, Game_Play*);
extern void (*D_809833E0_jp[])(Npc*, Game_Play*);
extern void (*D_809833FC_jp[])(Npc*, Game_Play*);
extern void (*D_80983408_jp[])(Npc*, Game_Play*);
extern void (*D_80983414_jp[])(Npc*, Game_Play*);
extern void (*D_80983444_jp[])(Npc*, Game_Play*);
extern void (*D_80983494_jp[])(Npc*, Game_Play*);
extern void (*D_809834A0_jp[])(Npc*, Game_Play*);
extern void (*D_809834C0_jp[])(Npc*, Game_Play*);
extern void (*D_809834CC_jp[])(Npc*, Game_Play*);
extern void (*D_80983598_jp[])(Npc*, Game_Play*);
extern void (*D_809835A0_jp[])(Npc*, Game_Play*);
extern void (*D_809835A8_jp[])(Npc*, Game_Play*);
extern void (*D_809835B0_jp[])(Npc*, Game_Play*);
extern void (*D_809835E0_jp[])(Npc*, Game_Play*);
extern void (*D_809835E8_jp[])(Npc*, Game_Play*);
extern void (*D_809835F0_jp[])(Npc*, Game_Play*);
extern void (*D_80983630_jp[])(Npc*, Game_Play*);
extern void (*D_80983648_jp[])(Npc*, Game_Play*);
extern void (*D_80983660_jp[])(Npc*, Game_Play*);
extern void (*D_80983668_jp[])(Npc*, Game_Play*);
extern void (*D_80983670_jp[])(Npc*, Game_Play*);
extern void (*D_809833B4_jp[])(Npc*, Game_Play*);
extern void (*D_809833F0_jp[])(Npc*, Game_Play*);
extern void (*D_809834B0_jp[])(Npc*, Game_Play*);
extern void (*D_809833D0_jp[])(Npc*, Game_Play*);
extern u8 D_809832AC_jp[];
extern u8 D_809832C8_jp[];
extern u8 D_809832EC_jp[];
extern void func_8097782C_jp(Npc*, u8);
extern s32 (*D_809832F4_jp[])(Npc*);
extern s32 (*D_80983310_jp[])(Npc*);
extern u8 D_809833B0_jp[];
extern u8 D_809833CC_jp[];
extern u8 D_809833EC_jp[];
extern s32 D_80982F18_jp[];
void aNPC_act_wait_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_walk_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_run_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_turn_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_greeting_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_talk_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_into_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_leave_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_umb_open_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_umb_close_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_trans_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_get_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_ensou_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_pitfall_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_revive_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_wander_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_go_home_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_into_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_leave_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_in_block_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_pitfall_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_sleep_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_field_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_in_house_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_sleep_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_stand_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_wander_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_talk_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_into_house_main_proc(Npc* npc, Game_Play* play);
s32 func_80975F90_jp(Npc* npc);
void aNPC_act_walk_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_run_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_turn_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_wait_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_wait_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_run_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_turn_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_talk_chg_step(Npc* npc, u8 step);
void aNPC_act_into_house_chg_step(Npc* npc, u8 step);
void aNPC_act_leave_house_chg_step(Npc* npc, u8 step);
s32 aNPC_act_anm_seq(Npc* npc);
void aNPC_act_talk_turn(Npc* npc, Game_Play* play);
void aNPC_act_into_house_turn(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_out_of_door(Npc* npc, Game_Play* play);
void aNPC_act_revive_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_ensou_main_proc(Npc* npc, Game_Play* play);
void aNPC_think_demo_allways(Npc* npc, Game_Play* play);
void func_8097F450_jp(Npc* npc);
s32 func_80975F90_jp(Npc* npc) {
    return func_80974184_jp(npc) != 4;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975FB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976158_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809761C0_jp.s")

typedef struct NpcDemoRequestView {
    u8 unk_000[0x79D];
    u8 pending;
    u8 unk_79E[2];
    s32 message;
} NpcDemoRequestView;

s32 func_80976258_jp(NpcDemoRequestView* npc, s32 message) {
    s32 accepted = 0;

    if (npc->pending == 0) {
        npc->pending = 1;
        npc->message = message;
        accepted = 1;
    }
    return accepted;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976284_jp.s")

void func_809763DC_jp(void) {
    mDemo_Set_OrderValue(4, 1, 0);
    mDemo_Set_OrderValue(5, 0, 0);
    mDemo_Set_OrderValue(5, 1, 0);
    mDemo_Set_OrderValue(5, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976434_jp.s")

void func_80976588_jp(Actor* actor) {
    extern void func_80978800_jp(struct NpcFollowTimerView*, s32, s32);
    s32 cmd = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 2);

    if (cmd != 0) {
        s32 ticks = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 8);

        if (cmd == 5) {
            cmd = 0;
        }
        func_80978800_jp((struct NpcFollowTimerView*)actor, cmd, ticks);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 2, 0);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 8, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976604_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976670_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809766B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976714_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809767D4_jp.s")

void func_80976838_jp(NpcDemoRequestView* npc) {
    mDemo_Set_msg_num(npc->message);
    mDemo_Set_camera(1);
    npc->message = -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976870_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809769A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976A64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976B28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976C74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976D9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976E90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976F74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097703C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809770B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977194_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809771DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977274_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097736C_jp.s")

void func_8097742C_jp(Npc* npc) {
    npc->movementAngle = atans_table(npc->avoidPosZ - npc->actor.world.pos.z, npc->avoidPosX - npc->actor.world.pos.x);
}

void aNPC_set_avoid_pos(Npc* npc, f32 x, f32 z, u8 direction) {
    npc->avoidPosX = x;
    npc->avoidPosZ = z;
    npc->avoidDirection = direction;
    func_8097742C_jp(npc);
}

void aNPC_set_dst_pos(Npc* npc, f32 x, f32 z) {
    npc->dstPosX = x;
    npc->dstPosZ = z;
    npc->moveTimer = 0;
    aNPC_set_avoid_pos(npc, x, z, 0);
}

typedef struct NpcFollowTimerTarget {
    u8 unk_000[0x51E];
    u8 unk_51E;
} NpcFollowTimerTarget;

typedef struct NpcFollowTimerView {
    u8 unk_000[0x174];
    NpcFollowTimerTarget* target;
    u8 unk_178[0x68C];
    s32 timer;
    u8 unk_808[4];
    u32 flags;
} NpcFollowTimerView;

void func_809774DC_jp(NpcFollowTimerView* npc) {
    NpcFollowTimerTarget* target = npc->target;
    if (target != NULL) {
        if (!(npc->flags & 0x1000) && npc->timer > 0) {
            npc->timer--;
        }
        if (npc->timer == 0) {
            target->unk_51E = 0;
        }
    }
}

typedef struct NpcElapsedTimerView {
    Actor actor;
    u8 unk_174[0x8CC - 0x174];
    s16 elapsed;
} NpcElapsedTimerView;

void func_80977520_jp(Actor* actor) {
    NpcElapsedTimerView* npc = (NpcElapsedTimerView*)actor;
    s32 elapsed = npc->elapsed + 1;

    if (elapsed > 9000) {
        elapsed = 9000;
    }
    npc->elapsed = elapsed;
}

typedef struct NpcFrameTimerView {
    Actor actor;
    u8 unk_174[0x79E - 0x174];
    u16 countdown;
} NpcFrameTimerView;

void func_80977544_jp(Actor* actor) {
    NpcFrameTimerView* npc = (NpcFrameTimerView*)actor;

    if (npc->countdown != 0) {
        npc->countdown--;
    }
}

void func_8097755C_jp(Actor* actor) {
    extern void func_80977520_jp(Actor*);
    extern void func_80977544_jp(Actor*);

    func_80977520_jp(actor);
    func_80977544_jp(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977588_jp.s")

void func_8097760C_jp(Npc* npc) {
    chase_angle(&npc->actor.shape.rot.y, npc->movementAngle, npc->movementAngleAdd);
    npc->actor.world.rot.y = npc->actor.shape.rot.y;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977644_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809776B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097776C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809777B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097782C_jp.s")

void func_809778D0_jp(Actor* actor, Game_Play* play) {
    extern void func_8097F108_jp(Actor*, Game_Play*);
    extern void func_8097C00C_jp(Actor*, Game_Play*);

    func_8097F108_jp(actor, play);
    func_8097C00C_jp(actor, play);
    func_809774DC_jp((NpcFollowTimerView*)actor);
}

void func_80977910_jp(Actor* actor) {
    extern void func_80974FD8_jp(Actor*);
    extern void func_809757D0_jp(Actor*);
    extern void func_80977588_jp(Actor*);
    extern void func_80976B28_jp(Actor*, Actor*);
    extern void func_80977194_jp(Actor*);
    extern void func_80976E90_jp(Actor*);
    extern void func_809777B0_jp(Actor*);

    func_80974FD8_jp(actor);
    func_809757D0_jp(actor);
    func_80977588_jp(actor);
    func_80976B28_jp(actor, actor);
    func_80977194_jp(actor);
    func_80976E90_jp(actor);
    func_809777B0_jp(actor);
}

typedef struct NpcFrameCollisionView {
    Actor actor;
    u8 unk_174[0x7F8 - 0x174];
    f32 eyeOffset;
    u8 unk_7FC[0x10];
    u32 flags;
    u8 unk_810[0xE0];
    ClObjPipe collider;
} NpcFrameCollisionView;

void func_80977970_jp(NpcFrameCollisionView* npc, Game_Play* play) {
    extern void func_80977644_jp(Actor*);
    extern void func_80975FB8_jp(Actor*, Game_Play*);
    s32 unusedStack; /* Retain the original IDO stack layout. */
    ClObjPipe* collider;

    func_80975954_jp(&npc->actor);
    func_80977644_jp(&npc->actor);
    func_809774DC_jp((NpcFollowTimerView*)&npc->actor);
    func_8097755C_jp(&npc->actor);
    Actor_world_to_eye(&npc->actor, npc->eyeOffset);
    func_80975FB8_jp(&npc->actor, play);
    collider = &npc->collider;
    if (!(npc->flags & 8)) {
        CollisionCheck_Uty_ActorWorldPosSetPipeC(&npc->actor, collider);
        CollisionCheck_setOC(play, &play->unk_2138, (ClObj*)collider);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977A00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977AB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977B0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977B8C_jp.s")

typedef struct NpcMatrixRotationView {
    u8 unk_000[0x870];
    s16 y;
    s16 x;
} NpcMatrixRotationView;

void func_80977C4C_jp(void* arg0, NpcMatrixRotationView* npc, void* arg2) {
    Matrix_RotateX(npc->x, 1);
    Matrix_RotateY(npc->y, 1);
}

s32 func_80977C90_jp(Game_Play* play, SkeletonInfoR* skeleton, s32 joint, Gfx** shape, u8* flags, void* arg, s_xyz* rotation, xyz_t* position) {
    extern void (*D_809831AC_jp[])(Game_Play*, void*, xyz_t*);

    D_809831AC_jp[joint](play, arg, position);
    return TRUE;
}

void func_80977CDC_jp(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809831A0_jp;
    ToolActor* tool;

    Matrix_Position(&D_809831A0_jp, &npc->rightHandPosition);
    tool = npc->rightTool;
    if (tool != NULL) {
        f32 scale = 1.0f / (npc->actor.scale.x * 100.0f);

        Matrix_push();
        Matrix_scale(scale, scale, scale, MTXMODE_APPLY);
        Matrix_get(&tool->unk178);
        tool->unk1B8 = TRUE;
        Matrix_pull();
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977D80_jp.s")

void func_80977E18_jp(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809831A0_jp;

    Matrix_Position(&D_809831A0_jp, &npc->feet[joint == 9]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977E60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80977F04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978000_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978064_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809780A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809780E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097866C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809786A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809786DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097875C_jp.s")

void func_80978800_jp(NpcFollowTimerView* npc, s32 state, s32 duration) {
    NpcFollowTimerTarget* target = npc->target;

    if (target != NULL) {
        s32 timer = npc->timer;

        if (state != target->unk_51E) {
            target->unk_51E = state;
            if (state == 0) {
                timer = 0;
            } else {
                timer = duration * 1800;
            }
        } else {
            timer += duration * 1800;
            if (timer > 18000) {
                timer = 18000;
            }
        }
        npc->timer = timer;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978874_jp.s")

s32 func_809788E8_jp(Actor* actor) {
    s32 active = 1;

    if (actor == NULL || (actor->update == NULL && actor->draw == NULL)) {
        active = 0;
    }
    return active;
}

s32 func_80978918_jp(Npc* npc) {
    s32 ready = 1;

    if (npc->mainAnimationState == 2) {
        if (npc->unk_72B == 0) {
            if (npc->fatigue < 100) {
                ready = 0;
            }
        } else {
            npc->unk_72B--;
        }
    }
    return ready;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809789A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978AFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978D3C_jp.s")

s32 aNPC_act_turn(Npc* npc) {
    s32 ret = TRUE;
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        ret = FALSE;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978E04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978E80_jp.s")

s32 aNPC_act_anm_seq(Npc* npc) {
    s32 ret = TRUE;
    if (npc->mainAnimationState == 1) {
        ret = FALSE;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978F0C_jp.s")

void aNPC_act_wait_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            func_8097782C_jp(npc, D_809832AC_jp[feel]);
        }
    }
    if (!func_80978918_jp(npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_wait_chg_data_proc(Npc* npc, Game_Play* play) {
    npc->actionObject = npc->requestActArgs[0];
    npc->actionObjectId = npc->requestActArgs[1];
    if (npc->actionFeel != (u8)func_80974184_jp(npc)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_wait_init_proc(Npc* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->actionFeel = func_80974184_jp(npc);
    func_8097782C_jp(npc, D_809832AC_jp[func_80974184_jp(npc)]);
}

void aNPC_act_wait_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809832BC_jp[type](npc, play);
}

void aNPC_act_walk_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            func_8097782C_jp(npc, D_809832C8_jp[feel]);
        }
    }
    if (!D_809832D0_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_walk_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809791C8_jp.s")

void aNPC_act_walk_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809832E0_jp[type](npc, play);
}

void aNPC_act_run_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            func_8097782C_jp(npc, D_809832EC_jp[feel]);
        }
    }
    if (!D_809832F4_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_run_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097937C_jp.s")

void aNPC_act_run_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983304_jp[type](npc, play);
}

void aNPC_act_turn_main_proc(Npc* npc, Game_Play* play) {
    if (!D_80983310_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_turn_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809794EC_jp.s")

void aNPC_act_turn_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983320_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979598_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979608_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097965C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809796EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809798A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979AB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979B78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979BD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979C04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979E5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979ECC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979F00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A0D0_jp.s")

void aNPC_act_greeting_chg_step(Npc* npc, u8 step) {
    if (step == 1) {
        npc->demoMoveTimer = 40;
    }
    npc->actionStep = step;
    func_8097782C_jp(npc, D_80983374_jp[step]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A1CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A22C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A290_jp.s")

void aNPC_act_greeting_chg_cloth(Npc* npc, Game_Play* play) {
    func_8097B854_jp(npc, play);
    if (npc->actionStep == 0xFF) {
        func_8097965C_jp(npc);
    }
}

void aNPC_act_greeting_main_proc(Npc* npc, Game_Play* play) {
    Npc* pal = npc->palActor;
    if (pal == NULL) {
        func_8097965C_jp(npc);
    } else if (pal->palActor != npc) {
        npc->palActor = NULL;
        func_8097965C_jp(npc);
    } else {
        D_80983380_jp[npc->actionStep](npc, play);
    }
}

void aNPC_act_greeting_init_proc(Npc* npc, Game_Play* play) {
    npc->umbrellaDisabled = TRUE;
    npc->requestUmbFlag = 0;
    func_80979F00_jp(npc, play);
    func_8097A0FC_jp(npc, 0);
}

void aNPC_act_greeting_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833A4_jp[type](npc, play);
}

void func_8097A408_jp(Actor* actor) {
    extern void func_80976588_jp(Actor*);
    extern void func_80976284_jp(Actor*);
    extern void func_80976434_jp(Actor*);

    func_80976588_jp(actor);
    func_80976284_jp(actor);
    func_80976434_jp(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A43C_jp.s")

void aNPC_act_talk_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    func_8097782C_jp(npc, D_809833B0_jp[step]);
}

void aNPC_act_talk_turn(Npc* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        aNPC_act_talk_chg_step(npc, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A528_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A61C_jp.s")

void aNPC_act_talk_main_proc(Npc* npc, Game_Play* play) {
    D_809833B4_jp[npc->actionStep](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A6A4_jp.s")

void aNPC_act_talk_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833C0_jp[type](npc, play);
}

void aNPC_act_into_house_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    func_8097782C_jp(npc, D_809833CC_jp[step]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A7A4_jp.s")

void aNPC_act_into_house_turn(Npc* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        aNPC_act_into_house_chg_step(npc, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A828_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A8D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097A940_jp.s")

void aNPC_act_into_house_main_proc(Npc* npc, Game_Play* play) {
    if (npc->actionStep < 4) {
        D_809833D0_jp[npc->actionStep](npc, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AA58_jp.s")

void aNPC_act_into_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833E0_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AAF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AB90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AC60_jp.s")

void aNPC_act_leave_house_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    func_8097782C_jp(npc, D_809833EC_jp[step]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AD14_jp.s")

void aNPC_act_leave_house_out_of_door(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        aNPC_act_leave_house_chg_step(npc, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097ADFC_jp.s")

void aNPC_act_leave_house_main_proc(Npc* npc, Game_Play* play) {
    D_809833F0_jp[npc->actionStep](npc, play);
}

void aNPC_act_leave_house_init_proc(Npc* npc, Game_Play* play) {
    npc->palActorIgnoreTimer = -1;
    npc->demoFlags = 0x3E7;
    npc->arrivalAreaRadius = 72.0f;
    aNPC_act_leave_house_chg_step(npc, 0);
}

void aNPC_act_leave_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833FC_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AF10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097AF8C_jp.s")

void aNPC_act_umb_open_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983408_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B030_jp.s")

void aNPC_act_umb_close_init_proc(Npc* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->subAnimType = 0;
    func_8097782C_jp(npc, 0x1F);
}

void aNPC_act_umb_close_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983414_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B0FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B1D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B1F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B264_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B2C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B314_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B37C_jp.s")

void func_8097B404_jp(Npc* actor, struct Game_Play* play) {
    actor->actionObject = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B418_jp.s")

void aNPC_act_trans_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983444_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B4AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B5C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B620_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B6B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B718_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B818_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B854_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B908_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B96C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B9C0_jp.s")

void func_8097BA48_jp(Npc* actor, struct Game_Play* play) {
    actor->actionObject = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097BA5C_jp.s")

void aNPC_act_get_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983494_jp[type](npc, play);
}

void aNPC_act_ensou_main_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    if (npc->mainAnimationState == 2) {
        npc->demoFlags = 0x100;
        step = 0xFF;
    }
    npc->actionStep = step;
}

void aNPC_act_ensou_init_proc(Npc* npc, Game_Play* play) {
    npc->demoFlags = 0x333;
    npc->actionStep = 0;
    func_8097782C_jp(npc, 0x34);
}

void aNPC_act_ensou_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834A0_jp[type](npc, play);
}

void aNPC_act_pitfall_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    func_8097782C_jp(npc, D_809834AC_jp[step]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097BBD4_jp.s")

void aNPC_act_pitfall_fall(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->talkTurn = 2;
        npc->talkDefaultAnimation = 0x11;
        npc->demoFlags = 0x377;
        aNPC_act_pitfall_chg_step(npc, 3);
    }
}

void aNPC_act_pitfall_main_proc(Npc* npc, Game_Play* play) {
    D_809834B0_jp[npc->actionStep](npc, play);
}

void aNPC_act_pitfall_init_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    u32 flags;
    if (npc->talkDefaultAnimation == 0x11) {
        step = 3;
        flags = 0x377;
    } else {
        flags = 0x3F7;
    }
    npc->movementAngle = 0;
    npc->movementAngleAdd = 0x1000;
    aNPC_act_pitfall_chg_step(npc, step);
    npc->demoFlags = flags;
}

void aNPC_act_pitfall_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834C0_jp[type](npc, play);
}

void aNPC_act_revive_main_proc(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->actionStep = 0xFF;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097BDBC_jp.s")

void aNPC_act_revive_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834CC_jp[type](npc, play);
}

typedef struct NpcCallback_7D0 {
    u8 unk_000[0x7D0];
    void (*run)(struct NpcCallback_7D0*, Game_Play*);
} NpcCallback_7D0;

void func_8097BE6C_jp(NpcCallback_7D0* npc, Game_Play* play) {
    npc->run(npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097BE90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097BF90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C00C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C088_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C148_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C180_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C1E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C3EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C61C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C930_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CA48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CBD0_jp.s")

void aNPC_think_demo_allways(Npc* npc, Game_Play* play) {
    if (npc->actionStep == 0xFF) {
        npc->demoFlags = 0;
        npc->thinkEnd = TRUE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CC5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CD50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CDE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CFB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D048_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D110_jp.s")

void aNPC_think_wait_init_proc(Npc* npc, Game_Play* play) {
    func_8097BF90_jp(npc, 1, 0, 0, D_80981940_jp);
}

void aNPC_think_wait_proc(Npc* npc, Game_Play* play, s32 type) {
    if (type == 0) {
        aNPC_think_wait_init_proc(npc, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D460_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D8C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DAFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DB2C_jp.s")

void aNPC_think_wander_init_proc(Npc* npc, Game_Play* play) {
    npc->demoFlags = 0;
    npc->forceCallFlag = 0;
    func_8097BF90_jp(npc, 1, 0, 0, D_80981940_jp);
}

void aNPC_think_wander_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983598_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DBD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DD60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DDBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DE54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DEB0_jp.s")

void aNPC_think_go_home_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835A0_jp[type](npc, play);
}

void aNPC_think_into_house_init_proc(Npc* npc, Game_Play* play) {
    func_809774A0_jp(npc, npc->npcInfo.list->homePosition.x + 20.0f, npc->npcInfo.list->homePosition.z + 20.0f);
    func_8097BF90_jp(npc, 4, 7, 0, D_80981940_jp);
}

void aNPC_think_into_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835A8_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097DFA8_jp.s")

void aNPC_think_leave_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835B0_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E0B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E0F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E158_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E1E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E254_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E35C_jp.s")

void aNPC_think_in_block_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835E0_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E464_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E520_jp.s")

void aNPC_think_pitfall_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835E8_jp[type](npc, play);
}

void aNPC_think_sleep_set_force_schedule(Npc* npc) {
    NpsSchedule* schedule = npc->schedule;
    u8 type = 0;
    if (aNPC_check_home_block(npc) == TRUE) {
        type = 1;
    }
    schedule->forcedType = type;
    schedule->forcedTimer = 3600;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E63C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E6C0_jp.s")

void aNPC_think_sleep_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835F0_jp[type](npc, play);
}

typedef struct NpcCallback_7A4 {
    u8 unk_000[0x7A4];
    void (*run)(struct NpcCallback_7A4*, Game_Play*);
} NpcCallback_7A4;

void func_8097E74C_jp(NpcCallback_7A4* npc, Game_Play* play) {
    npc->run(npc, play);
}

void aNPC_think_init_proc(Npc* npc, Game_Play* play, s32 idx) {
    npc->thinkInterruptFlags = 0xF;
    npc->thinkIndex = idx;
    D_809835F8_jp[idx](npc, play, 0);
    npc->thinkEnd = FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E7BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E7F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E860_jp.s")

void aNPC_set_hide_flg(Npc* npc, u8 hide) {
    u8 inverse = hide ^ 1;
    npc->hideFlag = inverse;
    func_8097E860_jp(npc, hide);
    npc->actor.shape.drawShadow = inverse;
    npc->hideFlag = hide;
}

s32 aNPC_check_chg_schedule(Npc* npc, s32 step) {
    s32 ret = FALSE;
    if (npc->scheduleStep == step && npc->scheduleType != npc->schedule->currentType && npc->talkCondition == 0) {
        ret = TRUE;
    }
    return ret;
}

s32 aNPC_check_home_block(Npc* npc) {
    s32 ret = FALSE;
    if (npc->actor.blockX == npc->npcInfo.animal->homeInfo.blockX &&
        npc->actor.blockZ == npc->npcInfo.animal->homeInfo.blockZ) {
        ret = TRUE;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097E9B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EA90_jp.s")

void aNPC_field_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983630_jp[type](npc, play);
}

void aNPC_in_house_schedule_think_init(Npc* npc, Game_Play* play) {
    aNPC_think_init_proc(npc, play, D_80983638_jp[npc->scheduleStep]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EB54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EC28_jp.s")

void aNPC_in_house_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983648_jp[type](npc, play);
}

void aNPC_sleep_schedule_think_init(Npc* npc, Game_Play* play, u8 step) {
    npc->scheduleStep = step;
    aNPC_think_init_proc(npc, play, D_80983650_jp[step]);
}

void func_8097ED30_jp(Npc* npc, Game_Play* play) {
    func_80978800_jp((NpcFollowTimerView*)npc, 0, 0);
    npc->demoFlags = 0;
    npc->umbrellaDisabled = FALSE;
    aNPC_set_schedule(npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097ED70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EE3C_jp.s")

void aNPC_sleep_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983660_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EEC0_jp.s")

void aNPC_stand_schedule_init_proc(Npc* npc, Game_Play* play) {
    func_8097E8A0_jp(npc, FALSE);
    aNPC_think_init_proc(npc, play, 0);
    npc->demoFlags = 0x37;
}

void aNPC_stand_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983668_jp[type](npc, play);
}

void aNPC_wander_schedule_main_proc(Npc* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        aNPC_think_init_proc(npc, play, 6);
    }
}

void aNPC_wander_schedule_init_proc(Npc* npc, Game_Play* play) {
    func_8097E8A0_jp(npc, FALSE);
    aNPC_think_init_proc(npc, play, 1);
}

void aNPC_wander_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983670_jp[type](npc, play);
}

typedef struct NpcCallback_7C0 {
    u8 unk_000[0x7C0];
    void (*run)(struct NpcCallback_7C0*, Game_Play*);
} NpcCallback_7C0;

void func_8097F060_jp(NpcCallback_7C0* npc, Game_Play* play) {
    npc->run(npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F084_jp.s")

void func_8097F0BC_jp(Npc* npc, Game_Play* play, u8 type) {
    npc->scheduleType = type;
    aNPC_schedule_init_proc(npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F0E4_jp.s")

void aNPC_schedule_proc(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    if (npc->scheduleType != 0xFF) {
        D_80983678_jp[npc->scheduleType](npc, play, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F148_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F1C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F27C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F358_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F3A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F418_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F450_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F47C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F94C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FA44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FB5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FBAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FC44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FD50_jp.s")

void func_8097FD78_jp(u8 type, Actor* target, xyz_t* pos) {
    NpcAttention* request = &common_data.clip.unk_040->attentionRequest;

    request->type = type;
    request->actor = target;
    if (pos != NULL) {
        xyz_t_move(&request->pos, pos);
    }
}

typedef struct NpcRecordView {
    s16 active;
    u8 unk_02[0xA];
    RomOffset vromStart;
    u32 length;
    u32 loaded;
    u8 unk_18[0x38];
    s16 users;
    u8 unk_52;
    u8 state;
} NpcRecordView;

NpcRecordView* func_8097FDBC_jp(NpcRecordView* record, s32 count) {
    NpcRecordView* freeRecord = NULL;
    while (count != 0) {
        count--;
        if (record->active == 0) {
            freeRecord = record;
            break;
        }
        record++;
    }
    return freeRecord;
}

void func_8097FDF0_jp(NpcRecordView* records, s32 count, s16 objectId, u32 limit) {
    NpcRecordView* record;

    if (objectId != 0) {
        record = func_8097FDBC_jp(records, count);
        if (record != NULL) {
            ObjectOverlay* object = &gObjectTable[objectId];
            u32 length = object->vromEnd - object->vromStart;

            record->active = -objectId;
            record->vromStart = object->vromStart;
            if (length > limit) {
                length = limit;
            }
            record->length = length;
            record->users = 0;
            record->state = 1;
            record->loaded = 0;
        }
    }
}

typedef struct NpcRecordBankView {
    u8 unk_000[0x900];
    s32 primaryStart;
    s32 primaryCount;
    s32 secondaryStart;
    s32 secondaryCount;
} NpcRecordBankView;

void func_8097FE80_jp(NpcRecordView* records, s16 primaryObject, s16 secondaryObject) {
    NpcRecordBankView* bank = (NpcRecordBankView*)D_80981970_jp;

    func_8097FDF0_jp((NpcRecordView*)((u8*)records + (u32)bank->primaryStart * sizeof(NpcRecordView)), bank->primaryCount, primaryObject, 0x2800);
    func_8097FDF0_jp((NpcRecordView*)((u8*)records + (u32)bank->secondaryStart * sizeof(NpcRecordView)), bank->secondaryCount, secondaryObject, 0x1620);
}

void func_8097FF14_jp(NpcRecordView* records, s32 index, s16 objectId) {
    if (index != -1) {
        NpcRecordView* record = (NpcRecordView*)((u8*)records + (u32)index * sizeof(NpcRecordView));

        if (record->users > 0) {
            record->users--;
            if (record->users == 0) {
                record->active = 0;
                record->state = 3;
            }
        } else {
            record->active = 0;
            record->state = 3;
        }
    }
}

typedef struct NpcRecordOwner {
    u8 unk_000[0x26];
    s16 primaryIndex;
    u8 unk_028[0x6E0];
    s32 secondaryIndex;
    u8 unk_70C[0x2C];
    s16 primaryObject;
    s16 secondaryObject;
} NpcRecordOwner;

void func_8097FF14_jp(NpcRecordView*, s32, s16);

void func_8097FF78_jp(NpcRecordView* records, NpcRecordOwner* owner) {
    func_8097FF14_jp(records, owner->primaryIndex, owner->primaryObject);
    owner->primaryIndex = -1;
    func_8097FF14_jp(records, owner->secondaryIndex, owner->secondaryObject);
    owner->secondaryIndex = -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097FFD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980014_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809800CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980168_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8098026C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980328_jp.s")

s32 func_80980510_jp(NpcOverlaySlot* slot, s32 max) {
    s32 i;

    for (i = 0; i < max; i++) {
        if (!slot->used) {
            return i;
        }
        slot++;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809805C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980624_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980764_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980830_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980950_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809809FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980A78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980AE8_jp.s")

void func_80980BA4_jp(void) {
    Npc** actor = common_data.clip.unk_040->keepActors;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (*actor != NULL) {
            *actor = NULL;
        }
        actor++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980C2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980C58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980C84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980CB0_jp.s")

void func_80980CDC_jp(NpcOverlaySlot* slot, s32 count);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980CDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8053a354.s")

void func_8053a6fc(UNUSED Actor* thisx, UNUSED Game_Play* game_play) {
    if (common_data.clip.unk_040 != NULL) {
        func_80980BA4_jp();
        func_80980CDC_jp(common_data.clip.unk_040->keepNOverlay, 1);
        func_80980CDC_jp(common_data.clip.unk_040->keepSOverlay, 1);
        func_80980CDC_jp(common_data.clip.unk_040->keepKOverlay, 2);
        func_80980CDC_jp(common_data.clip.unk_040->keepEOverlay, 2);
        common_data.clip.unk_040 = NULL;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809810A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809811E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80981270_jp.s")

void func_8098146C_jp(void) {
    NpcAttention* attention = &common_data.clip.unk_040->attention;
    NpcAttention* request = &common_data.clip.unk_040->attentionRequest;

    if (request->type != 0) {
        mem_copy((u8*)attention, (u8*)request, sizeof(NpcAttention));
    } else {
        bzero(attention, sizeof(NpcAttention));
    }
    request->type = 0;
}

void func_809814CC_jp(NpcControl* ctrl) {
    ctrl->doorExitActor = NULL;
    ctrl->doorExitTimer = 30 + RANDOM(3) * 30;
}

void func_80981520_jp(NpcControl* ctrl, Actor* actor) {
    if (ctrl->doorExitActor == actor) {
        func_809814CC_jp(ctrl);
    }
}

void func_8098154C_jp(NpcControl* ctrl) {
    ctrl->umbrellaOpenActor = NULL;
    ctrl->umbrellaOpenTimer = 15 + RANDOM(15);
}

void func_80981594_jp(NpcControl* ctrl, Actor* actor) {
    if (ctrl->umbrellaOpenActor == actor) {
        func_8098154C_jp(ctrl);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8053aab0.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80981738_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80981838_jp.s")
