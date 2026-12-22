#ifndef AC_TOKYOSO_CONTROL_H
#define AC_TOKYOSO_CONTROL_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Tokyoso_Control;

typedef void (*Tokyoso_ControlActionFunc)(struct Tokyoso_Control*, struct Game_Play*);

typedef struct Tokyoso_Control {
    /* 0x000 */ Actor actor;
    /* 0x174 */ struct TokyosoClip {
        void (*nextRun)(Actor*);
        s16 (*getAngle)(Actor*);
        void (*runProc)(Actor*);
        s16 (*runCheck)(Actor*);
        s16 (*topCheck)(Actor*);
        s16 (*goalCheck)(Actor*);
        void (*thinkInit)(Actor*, struct Game_Play*, u8);
        void (*nextPos)(Actor*, s32);
        void (*nextWarmup)(Actor*);
        void (*talkRequest)(Actor*);
    } clip;
    /* 0x19C */ Tokyoso_ControlActionFunc actionProc;
    /* 0x1A0 */ s32 action;
    /* 0x1A4 */ s16 timer;
    /* 0x1A6 */ u8 unk_1A6[2];
} Tokyoso_Control; // size = 0x1A8

#endif
