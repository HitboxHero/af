#ifndef AC_EVENT_MANAGER_H
#define AC_EVENT_MANAGER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Anmhome_c;

struct Game_Play;
struct Event_Manager;

typedef void (*Event_ManagerActionFunc)(struct Event_Manager*, struct Game_Play*);

typedef struct EventManagerPlayerBlock {
    s32 bx;
    s32 bz;
    s32 lastBx;
    s32 lastBz;
} EventManagerPlayerBlock;

typedef struct EventManagerFieldInfo {
    s32 bzMax;
    s32 bxMax;
    struct Anmhome_c* reservations;
    s32 reservationCount;
} EventManagerFieldInfo;

typedef struct EventManagerReservedBlock {
    s32 z;
    s32 x;
    s32 exists;
} EventManagerReservedBlock;

typedef struct Event_Manager {
    /* 0x000 */ Actor actor;
    /* 0x174 */ EventManagerPlayerBlock playerBlock;
    /* 0x184 */ u8 unk_184[0x1E8 - 0x184];
    /* 0x1E8 */ EventManagerFieldInfo fieldInfo;
    /* 0x1F8 */ u8 unk_1F8[8];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ s32 nextBlockZ;
    /* 0x210 */ s32 nextBlockX;
    /* 0x214 */ EventManagerReservedBlock reserved8000;
    /* 0x220 */ EventManagerReservedBlock reserved20;
    /* 0x22C */ EventManagerReservedBlock reserved4;
    /* 0x238 */ EventManagerReservedBlock reserved1;
    /* 0x244 */ s32 skipEventAtWade;
    /* 0x248 */ u8 unk_248[0x250 - 0x248];
} Event_Manager; // size = 0x250

#endif
