#ifndef AC_EV_KABUPEDDLER_H
#define AC_EV_KABUPEDDLER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_KabuPeddler;

typedef void (*Ev_KabuPeddlerActionFunc)(struct Ev_KabuPeddler*, struct Game_Play*);

typedef struct Ev_KabuPeddler {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x7C4];
    /* 0x938 */ s32 selectedQuantity;
    /* 0x93C */ s32 talkAction;
    /* 0x940 */ Ev_KabuPeddlerActionFunc talkActionFunc;
    /* 0x944 */ void (*setupTalk)(struct Ev_KabuPeddler*, struct Game_Play*, s32);
} Ev_KabuPeddler; // size = 0x948

#endif
