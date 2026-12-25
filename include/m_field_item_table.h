#ifndef M_FIELD_ITEM_TABLE_H
#define M_FIELD_ITEM_TABLE_H

/* Visible foreground blocks: native signed block coordinates and world position. */
typedef struct mFIBlockTable {
    s8 blockX;
    s8 blockZ;
    f32 posX;
    f32 posZ;
    u16* items;
} mFIBlockTable;

typedef struct mFIItemTable {
    s32 count;
    mFIBlockTable blocks[4];
} mFIItemTable;

s32 func_8008B1A0_jp(mFIItemTable* table, xyz_t wpos, const char* file, s32 line);
void func_8008CCFC_jp(s32 bx, s32 bz);
void func_8008CD74_jp(s32 bx, s32 bz);

#endif
