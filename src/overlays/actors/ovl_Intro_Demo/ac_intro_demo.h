#ifndef AC_INTRO_DEMO_H
#define AC_INTRO_DEMO_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Intro_Demo;

typedef void (*Intro_DemoActionFunc)(struct Intro_Demo*, struct Game_Play*);

typedef struct Intro_Demo {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 action;
    /* 0x178 */ s32 next_action;
    /* 0x17C */ Intro_DemoActionFunc action_proc;
    /* 0x180 */ struct Train1* train;
    /* 0x184 */ Actor* station_master;
    /* 0x188 */ Actor* guide;
    /* 0x18C */ u8 unk_18C[4];
    /* 0x190 */ s32 player_intro_demo_state;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 talk_flag;
    /* 0x19C */ u8 first_field_bgm_state;
    /* 0x19D */ u8 unk_19D[3];
    /* 0x1A0 */ s32 speaking;
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ s32 first_job_done;
} Intro_Demo; // size = 0x1AC

#endif
