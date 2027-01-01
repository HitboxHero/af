#ifndef AC_MY_ROOM_H
#define AC_MY_ROOM_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"
#include "libc/stdint.h"

struct Game_Play;
struct Game;
struct My_Room;
struct Actor;


typedef void (*My_RoomActionFunc)(struct My_Room*, struct Game_Play*);

typedef struct RoomReserveEntry {
    u8 existFlag;
    u8 unk_01[0x1F];
} RoomReserveEntry;

typedef struct My_Room {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s16 state;
    /* 0x176 */ u8 unk_176[0x1D0 - 0x176];
    u8 allowRotationFlag;
    u8 unk_1D1[3];
    void* animationBuffer;
    SkeletonInfoR keyframe;
    u8 unk_248[0x2D8 - 0x248];
    s16 moveAngle;
    u8 unk_2DA[0x358 - 0x2DA];
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ xyz_t unk_35C;
    /* 0x368 */ f32 unk_368;
    /* 0x36C */ s32 leafPickupFlag;
    /* 0x370 */ u8 unk_370[4];
    /* 0x374 */ xyz_t leafPos;
    /* 0x380 */ s32 pickingUpFlag;
    /* 0x384 */ s16 leafLayer;
    /* 0x386 */ u8 unk_386[2];
    RoomReserveEntry reservedFurniture[3];
    /* 0x3E8 */ s16 interactionState;
    /* 0x3EA */ u8 unk_3EA[6];
    /* 0x3F0 */ s16 furnitureInteraction;
    /* 0x3F2 */ s16 selectedFurniture;
    /* 0x3F4 */ u8 unk_3F4[4];
    s16 pullTimer;
    s16 pushTimer;
    s16 msgTimer;
    u8 unk_3FE[0x402 - 0x3FE];
    s16 pullBubu;
    u8 unk_404[0x424 - 0x404];
    /* 0x424 */ s32 haniwaOnTable[14];
    /* 0x45C */ s32 recordIndex;
    /* 0x460 */ s32 previousRecordIndex;
    /* 0x464 */ s8 recordActive;
    /* 0x465 */ u8 unk_465;
    /* 0x466 */ s16 recordMode;
    /* 0x468 */ void* recordFurniture;
    /* 0x46C */ void* activeRecordFurniture;
    /* 0x470 */ s32 recordPlaying;
    /* 0x474 */ s32 shopFlag;
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ s32 emuRequestFlag;
    /* 0x480 */ s32 emuGameIndex;
    /* 0x484 */ s32 unk_484;
    /* 0x488 */ s32 emuSlot;
    s32 frame15;
    s32 frame45;
    s32 frame0;
    s32 frameMod60;
    u8 unk_49C[0x4AC - 0x49C];
    /* 0x4AC */ s32 furnitureCount;
    /* 0x4B0 */ u8 unk_4B0[0x10];
    /* 0x4C0 */ s32 unallocatedBankCount;
    /* 0x4C4 */ s32 allocatedBankCount;
    /* 0x4C8 */ s32 pendingGokiShock;
    /* 0x4CC */ u8 unk_4CC[2];
    s16 forceOpenDemoFlag;
    /* 0x4D0 */ void* roomBuffer;
    /* 0x4D4 */ u8 unk_4D4[4];
    /* 0x4D8 */ u32 unk_4D8;
    /* 0x4DC */ u8 unk_4DC[4];
} My_Room; // size = 0x4E0

typedef struct RoomFurnitureEdge {
    f32 start[2];
    f32 end[2];
    f32 normal[2];
    f32 height;
    f32 edgeContactRatio;
} RoomFurnitureEdge;

typedef struct RoomFurnitureEntry {
    u16 name;
    u8 unk_002[2];
    s32 slot;
    xyz_t position;
    xyz_t lastPosition;
    xyz_t targetPosition;
    u8 unk_02C[4];
    f32 distance;
    f32 angleY;
    f32 targetAngleY;
    s16 state;
    u8 shapeType;
    u8 originalShapeType;
    xyz_t basePosition;
    RoomFurnitureEdge edgeCollision[4];
    s16 unk_0CC;
    u8 unk_0CE[2];
    s32 moveBgIndex;
    s8 bgRegistration[0x28];
    u8 bgContact[0x28];
    u16 shortAngleY;
    u8 unk_126[2];
    f32 collisionScale;
    u8 switchState;
    u8 switchChanged;
    s8 haniwaStep;
    u8 unk_12F;
    s16 haniwaState;
    u8 unk_132[0x714 - 0x132];
    xyz_t scale;
    f32 birthScaleModifier;
    s16 birthAnimCounter;
    s16 birthAnimStep;
    s16 stateTimer;
    u8 unk_72A[0xE];
    s16 layer;
    u16 item;
    s16 interaction;
    s16 dustTimer;
} RoomFurnitureEntry;

typedef struct FurnitureActor {
    /* 0x000 */ u8 unk_000[4];
    /* 0x004 */ s32 slot;
    /* 0x008 */ xyz_t soundPosition;
    /* 0x014 */ u8 unk_014[0x12C - 0x14];
    /* 0x12C */ u8 unk_12C;
    /* 0x12D */ u8 switchChanged;
    /* 0x12E */ u8 unk_12E[6];
    /* 0x134 */ SkeletonInfoR skeletonInfo;
    /* 0x1A4 */ s_xyz jointTable[9];
    /* 0x1DA */ s_xyz morphTable[9];
    /* 0x210 */ Mtx matrix[2][10];
} FurnitureActor; // size >= 0xA10

typedef void (*FurnitureCreate)(FurnitureActor* this, u8* data);
typedef void (*FurnitureMove)(FurnitureActor* this, struct Actor* myRoomActor, struct Game_Play* game_play, u8* data);
typedef void (*FurnitureDraw)(FurnitureActor* this, struct Actor* myRoomActor, struct Game_Play* game_play, u8* data);
typedef void (*FurnitureDestroy)(FurnitureActor* this, u8* data);
typedef void (*FurnitureDma)(u16 name, u8* data);

typedef struct FurnitureActorFunctions {
    /* 0x00 */ FurnitureCreate furnitureCreate;
    /* 0x04 */ FurnitureMove furnitureMove;
    /* 0x08 */ FurnitureDraw furnitureDraw;
    /* 0x0C */ FurnitureDestroy furnitureDestroy;
    /* 0x10 */ FurnitureDma furnitureDma;
} FurnitureActorFunctions; // size = 0x14

typedef struct FurnitureActorProfile {
    /* 0x00 */ uintptr_t objectRomStart;
    /* 0x04 */ uintptr_t objectRomEnd;
    /* 0x08 */ void* objectSegmentStart;
    /* 0x0C */ void* objectSegmentEnd;
    /* 0x10 */ UNK_PTR unk10; // opaque0
    /* 0x14 */ UNK_PTR unk14; // opaque1
    /* 0x18 */ UNK_PTR unk18; // translucent0
    /* 0x1C */ UNK_PTR unk1C; // translucent1
    /* 0x20 */ UNK_PTR unk20; // texture
    /* 0x24 */ UNK_PTR unk24; // palette
    /* 0x28 */ UNK_PTR unk28; // rig
    /* 0x2C */ UNK_PTR unk2C; // tex_anim
    /* 0x30 */ f32 height;
    /* 0x34 */ f32 scale;
    /* 0x38 */ u8 unk38; // shape
    /* 0x39 */ UNK_TYPE1 unk39; // move_bg_type
    /* 0x3A */ UNK_TYPE1 unk3A; // check_rotation
    /* 0x3B */ UNK_TYPE1 unk3B; // kankyo_map
    /* 0x3C */ UNK_TYPE1 unk3C; // contact_action
    /* 0x3E */ UNK_TYPE2 unk3E; // interaction_type
    /* 0x40 */ FurnitureActorFunctions* furnitureActorFunctions;
} FurnitureActorProfile; // size = 0x44

#endif
