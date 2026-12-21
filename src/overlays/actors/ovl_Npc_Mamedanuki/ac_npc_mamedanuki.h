#ifndef AC_NPC_MAMEDANUKI_H
#define AC_NPC_MAMEDANUKI_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Mamedanuki;

typedef void (*Npc_MamedanukiActionFunc)(struct Npc_Mamedanuki*, struct Game_Play*);

typedef struct Npc_Mamedanuki {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x8B0 - 0x174];
    /* 0x8B0 */ xyz_t movementTarget;
    /* 0x8BC */ u8 unk_8BC[0x94A - 0x8BC];
    /* 0x94A */ s16 playerAngle;
    /* 0x94C */ u8 unk_94C[0x964 - 0x94C];
    /* 0x964 */ s32 countdown;
    /* 0x968 */ s32 choice;
} Npc_Mamedanuki; // size = 0x96C

#endif
