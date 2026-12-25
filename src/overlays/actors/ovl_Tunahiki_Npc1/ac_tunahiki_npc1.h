#ifndef AC_TUNAHIKI_NPC1_H
#define AC_TUNAHIKI_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Tunahiki_Npc1;

typedef void (*Tunahiki_Npc1ActionFunc)(struct Tunahiki_Npc1*, struct Game_Play*);

typedef struct Tunahiki_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*thinkProc)(struct Tunahiki_Npc1*,struct Game_Play*,s32);
    /* 0x7A8 */ u8 unk_7A8[0x1E];
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7;
    /* 0x7D8 */ u8 requestArgs[12];
    /* 0x7E4 */ u8 unk_7E4[0x28];
    /* 0x80C */ s32 demoFlags;
    /* 0x810 */ u8 unk_810[0x128];
    /* 0x938 */ Tunahiki_Npc1ActionFunc actionProc;
    /* 0x93C */ Tunahiki_Npc1ActionFunc talkProc;
    /* 0x940 */ s32 baseMsg;
    /* 0x944 */ u8 unk_944[4];
    /* 0x948 */ u8 talkIdx;
    /* 0x949 */ u8 unk_949[2];
    /* 0x94B */ u8 talkPending;
} Tunahiki_Npc1; // size = 0x94C

#endif
