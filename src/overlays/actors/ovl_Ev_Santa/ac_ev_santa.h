#ifndef AC_EV_SANTA_H
#define AC_EV_SANTA_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Santa;

typedef void (*Ev_SantaActionFunc)(struct Ev_Santa*, struct Game_Play*);

struct SantaEvent;
struct SantaEventCommon;
typedef struct SantaTalkData {
    s32 msg_no;
    s32 action;
} SantaTalkData;

typedef struct Ev_Santa {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x7C4];
    /* 0x938 */ s32 talk_action;
    /* 0x93C */ Ev_SantaActionFunc talk_proc;
    /* 0x940 */ void (*setup_talk_proc)(struct Ev_Santa*, struct Game_Play*, s32);
    /* 0x944 */ u16 present;
    /* 0x946 */ u8 unk_946[2];
    /* 0x948 */ SantaTalkData* talk_data;
    /* 0x94C */ struct SantaEvent* event;
    /* 0x950 */ struct SantaEventCommon* event_common;
} Ev_Santa; // size = 0x954

#endif
