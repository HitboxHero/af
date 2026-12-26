#ifndef AC_TUNAHIKI_NPC1_H
#define AC_TUNAHIKI_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Tunahiki_Npc1;

typedef void (*Tunahiki_Npc1ActionFunc)(struct Tunahiki_Npc1*, struct Game_Play*);

typedef struct Tunahiki_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x24];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[0x5F4];

    /* 0x7A4 */ void (*thinkProc)(
        struct Tunahiki_Npc1*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*scheduleProc)(
        struct Tunahiki_Npc1*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[0xD];

    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7;
    /* 0x7D8 */ u8 requestArgs[12];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demoFlags;

    /* 0x810 */ u8 unk_810[0x54];
    /* 0x864 */ xyz_t rightHandPos;
    /* 0x870 */ u8 unk_870[6];
    /* 0x876 */ u8 headLock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 ignoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x61];
    /* 0x911 */ u8 checkKind;
    /* 0x912 */ u8 unk_912[0xA];
    /* 0x91C */ ActorFunc talkRequest;
    /* 0x920 */ u8 unk_920[0xB];
    /* 0x92B */ u8 talkTurn;
    /* 0x92C */ s16 talkAnimation;
    /* 0x92E */ u8 unk_92E[0xA];

    /* 0x938 */ Tunahiki_Npc1ActionFunc actionProc;
    /* 0x93C */ Tunahiki_Npc1ActionFunc talkProc;
    /* 0x940 */ s32 baseMsg;
    /* 0x944 */ s16 direction;
    /* 0x946 */ s16 timer;
    /* 0x948 */ u8 talkIdx;
    /* 0x949 */ u8 thinkIndex;
    /* 0x94A */ u8 nextThink;
    /* 0x94B */ u8 talkPending;
} Tunahiki_Npc1; // size = 0x94C

#endif
