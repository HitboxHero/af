#ifndef SPAWN_MANAGER_H
#define SPAWN_MANAGER_H

#include "ultra64.h"

/* Native N64 fish and insect manager records. Both use eight-byte spawn entries. */
typedef struct SpawnData {
    u8 type;
    u8 unitX;
    u8 unitZ;
    u8 shouldSpawn;
    s32 extraData;
} SpawnData;

typedef struct SpawnTime {
    u8 month;
    u8 hour;
} SpawnTime;

typedef struct SpawnInfo {
    s32 type;
    u8 area;
    u8 weight;
    u8 unk_06[2];
} SpawnInfo;

typedef struct SpawnList {
    u8 count;
    SpawnInfo* info;
} SpawnList;

#endif
