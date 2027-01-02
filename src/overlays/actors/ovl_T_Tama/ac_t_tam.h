#ifndef AC_T_TAM_H
#define AC_T_TAM_H

#include "ultra64.h"
#include "m_actor.h"
#include "../ovl_Tools/ac_tools.h"
#include "unk.h"

struct Game_Play;
struct T_Tama;

typedef void (*T_TamaActionFunc)(struct T_Tama*, struct Game_Play*);

typedef struct T_Tama {
    /* 0x000 */ ToolActor toolActor;
    /* 0x1C0 */ UNK_TYPE unk_1C0;
    /* 0x1C4 */ s32 work2;
} T_Tama; // size = 0x1C8

#endif
