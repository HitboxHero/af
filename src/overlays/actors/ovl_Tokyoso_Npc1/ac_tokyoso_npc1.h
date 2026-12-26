#ifndef AC_TOKYOSO_NPC1_H
#define AC_TOKYOSO_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "unk.h"

struct Game_Play;
struct Tokyoso_Npc1;

typedef void (*Tokyoso_Npc1ActionFunc)(struct Tokyoso_Npc1*, struct Game_Play*);

typedef struct Tokyoso_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x24];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[0x554];
    /* 0x704 */ s32 animationIndex;
    /* 0x708 */ u8 unk_708[0x9C];
    /* 0x7A4 */ void (*thinkProc)(struct Tokyoso_Npc1*, struct Game_Play*, s32);
    /* 0x7A8 */ s32 thinkState;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ void (*scheduleProc)(struct Tokyoso_Npc1*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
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
    /* 0x864 */ u8 unk_864[0x12];
    /* 0x876 */ u8 headLock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 ignoreTimer;
    /* 0x8B0 */ f32 maxSpeed;
    /* 0x8B4 */ u8 unk_8B4[0x4];
    /* 0x8B8 */ f32 deceleration;
    /* 0x8BC */ f32 moveTargetX;
    /* 0x8C0 */ f32 moveTargetZ;
    /* 0x8C4 */ u8 unk_8C4[0x18];
    /* 0x8DC */ s16 turnTarget;
    /* 0x8DE */ s16 turnStep;
    /* 0x8E0 */ u8 unk_8E0[0x32];
    /* 0x912 */ u8 talkState;
    /* 0x913 */ u8 unk_913[0x9];
    /* 0x91C */ ActorFunc talkRequest;
    /* 0x920 */ u8 unk_920[0xB];
    /* 0x92B */ u8 talkAnimMode;
    /* 0x92C */ s16 talkAnimation;
    /* 0x92E */ u8 unk_92E[0xA];
    /* 0x938 */ Tokyoso_Npc1ActionFunc actionProc;
    /* 0x93C */ Tokyoso_Npc1ActionFunc talkProc;
    /* 0x940 */ s32 baseMsg;
    /* 0x944 */ f32 runSpeed;
    /* 0x948 */ s16 timer;
    /* 0x94A */ s16 targetX;
    /* 0x94C */ s16 targetZ;
    /* 0x94E */ u8 thinkIndex;
    /* 0x94F */ u8 nextThink;
    /* 0x950 */ u8 nextAction;
    /* 0x951 */ u8 talkIndex;
    /* 0x952 */ u8 changeFlag;
    /* 0x953 */ u8 raceFlags;
    /* 0x954 */ u8 runTimer;
    /* 0x955 */ u8 unk_955[3];
} Tokyoso_Npc1; // size = 0x958

#endif
