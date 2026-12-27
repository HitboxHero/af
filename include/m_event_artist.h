#ifndef M_EVENT_ARTIST_H
#define M_EVENT_ARTIST_H

#include "m_private_internals.h"
#include "libc/stddef.h"

enum { ARTIST_GIFT_RECORD_COUNT = 2 };

/* Artist records occupy the shared special-event save area. */
typedef struct ArtistGiftRecords {
    PersonalID_c players[ARTIST_GIFT_RECORD_COUNT];
    s32 used;
    u16 wallpapers[ARTIST_GIFT_RECORD_COUNT];
} ArtistGiftRecords;

typedef char ArtistGiftWallpapersOffsetCheck[(offsetof(ArtistGiftRecords, wallpapers) == 0x24) ? 1 : -1];
typedef char ArtistGiftRecordSizeCheck[(sizeof(ArtistGiftRecords) == 0x28) ? 1 : -1];

#endif
