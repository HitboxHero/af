#ifndef M_PLAYER_SUBMENU_REQUEST_H
#define M_PLAYER_SUBMENU_REQUEST_H

#include "ultra64.h"
#include "z64math.h"

typedef struct PlayerReleaseInsectRequest {
    xyz_t position;
    s32 insectType;
} PlayerReleaseInsectRequest;

typedef struct PlayerReleaseRequest {
    s32 type;
    PlayerReleaseInsectRequest insect;
} PlayerReleaseRequest;

/* Native 0x50-byte request record shared between the submenu and player. */
typedef struct PlayerSubmenuRequest {
    s32 requestedIndex;
    s32 pending;
    union {
        struct {
            xyz_t position;
            u16 item;
            s32 mode;
            s32 present;
            s32 surface;
        } item;
        struct {
            s32 type;
            s16 angle;
            s16 item;
        } release;
        PlayerReleaseRequest releaseInsect;
        u8 unknown[0x48];
    } data;
} PlayerSubmenuRequest;

PlayerSubmenuRequest* func_800B1F74_jp(void);
void func_800B1F84_jp(void);
s32 func_800B32FC_jp(void);

#endif
