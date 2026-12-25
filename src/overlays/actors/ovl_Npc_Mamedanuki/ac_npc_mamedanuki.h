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
    /* 0x8B0 */ xyz_t movementTuning;
    /* 0x8BC */ u8 unk_8BC[0x930 - 0x8BC];
    /* 0x930 */ s32 unk_930;
    /* 0x934 */ u8 unk_934[4];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 nextAction;
    /* 0x940 */ Npc_MamedanukiActionFunc process;
    /* 0x944 */ u8 unk_944[2];
    /* 0x946 */ u8 zone;
    /* 0x947 */ u8 nextZone;
    /* 0x948 */ u8 playerZone;
    /* 0x949 */ u8 saleType;
    /* 0x94A */ s16 playerAngle;
    /* 0x94C */ u8 unk_94C[4];
    /* 0x950 */ s32 itemPrice;
    /* 0x954 */ u8 unk_954[4];
    /* 0x958 */ u16 offeredItem;
    /* 0x95A */ u8 offerTileX;
    /* 0x95B */ u8 offerTileZ;
    /* 0x95C */ u8 isSelling;
    /* 0x95D */ u8 unk_95D;
    /* 0x95E */ u16 orderItem;
    /* 0x960 */ u16 playerCloth;
    /* 0x962 */ u16 changeCloth;
    /* 0x964 */ s32 countdown;
    /* 0x968 */ s32 msgNo;
} Npc_Mamedanuki; // size = 0x96C

#endif
