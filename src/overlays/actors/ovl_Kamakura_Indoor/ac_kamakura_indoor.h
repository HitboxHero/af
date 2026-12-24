#ifndef AC_KAMAKURA_INDOOR_H
#define AC_KAMAKURA_INDOOR_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Kamakura_Indoor;

typedef void (*Kamakura_IndoorActionFunc)(struct Kamakura_Indoor*, struct Game_Play*);

typedef struct Kamakura_Indoor {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x20];
    /* 0x194 */ s32 mochiCollisionId;
    /* 0x198 */ s8 mochiCollisionState[0x28];
    /* 0x1C0 */ xyz_t mochiPosition;
    /* 0x1CC */ xyz_t mochiPreviousPosition;
    /* 0x1D8 */ s16 mochiYaw;
    /* 0x1DA */ UNK_TYPE1 unk_1DA[0x26];
} Kamakura_Indoor; // size = 0x200

#endif
