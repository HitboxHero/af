#ifndef AC_EV_ARTIST_H
#define AC_EV_ARTIST_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Artist;

typedef void (*Ev_ArtistActionFunc)(struct Ev_Artist*, struct Game_Play*);

typedef void (*Ev_ArtistSetupActionFunc)(struct Ev_Artist*, struct Game_Play*, s32);

typedef struct Ev_Artist {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x7C8];
    /* 0x93C */ Ev_ArtistActionFunc action;
    /* 0x940 */ Ev_ArtistSetupActionFunc setupAction;
    /* 0x944 */ u16 present;
    /* 0x946 */ u16 receivedItem;
} Ev_Artist; // size = 0x948

#endif
