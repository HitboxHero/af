#ifndef AC_TOKYOSO_NPC0_H
#define AC_TOKYOSO_NPC0_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "unk.h"

struct Game_Play;
struct Tokyoso_Npc0;

typedef void (*Tokyoso_Npc0ActionFunc)(struct Tokyoso_Npc0*, struct Game_Play*);

typedef struct Tokyoso_Npc0 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x24];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[0x5F4];
    /* 0x7A4 */ void (*thinkProc)(struct Tokyoso_Npc0*, struct Game_Play*, s32);
    /* 0x7A8 */ s32 thinkState;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ void (*scheduleProc)(struct Tokyoso_Npc0*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u8 requestArgs[12];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demoFlags;
    /* 0x810 */ u8 unk_810[0x50];
    /* 0x860 */ ToolActor* rightHandItem;
    /* 0x864 */ xyz_t rightHandPos;
    /* 0x870 */ u8 unk_870[6];
    /* 0x876 */ u8 headLock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 ignoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0xC];
    /* 0x8BC */ f32 moveTargetX;
    /* 0x8C0 */ f32 moveTargetZ;
    /* 0x8C4 */ u8 unk_8C4[0x1A];
    /* 0x8DE */ s16 turnStep;
    /* 0x8E0 */ u8 unk_8E0[0x31];
    /* 0x911 */ u8 collisionCheckKind;
    /* 0x912 */ u8 talkState;
    /* 0x913 */ u8 unk_913[0x9];
    /* 0x91C */ ActorFunc talkRequest;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ Tokyoso_Npc0ActionFunc actionProc;
    /* 0x93C */ Tokyoso_Npc0ActionFunc talkProc;
    /* 0x940 */ s32 baseMsg;
    /* 0x944 */ s16 timer;
    /* 0x946 */ s16 thinkIndex;
    /* 0x948 */ s16 nextThink;
    /* 0x94A */ u8 unk_94A[0x2];
    /* 0x94C */ s16 talkIndex;
    /* 0x94E */ u8 changeFlag;
    /* 0x94F */ u8 unk_94F[0x1];
} Tokyoso_Npc0; // size = 0x950

#endif
