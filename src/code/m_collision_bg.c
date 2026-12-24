#include "global.h"
#include "m_collision_bg.h"
#include "sys_math.h"
#include "sys_math_atan.h"
#include "sys_math3d.h"
#include "m_actor.h"
#include "m_field_info.h"

// Source names shared with the GameCube reference, confirmed against the native bodies.
#define mCoBG_RotateY func_80067430_jp
#define mCoBG_GetVectorProductin2D func_800674B0_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_XY func_800674D8_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_XZ func_8006755C_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_YZ func_800675E0_jp
#define mCoBG_GetDimension2Idx func_800678AC_jp
#define mCoBG_GetVectorScalar2D func_80067B48_jp
#define mCoBG_GetCrossJudge_2Vector func_80067B70_jp
#define mCoBG_GetCross2Line func_80067CE8_jp
#define mCoBG_Get2VectorAngleF func_80067D98_jp
#define mCoBG_Get2VectorAngleS func_80067EB0_jp
#define mCoBG_GetCrossCircleAndLine2DvectorPlaneXZ_Xyz func_800682F4_jp
#define mCoBG_GetCrossCircleAndLine2D func_800683F4_jp
#define mCoBG_GetReverseVector2D func_8006844C_jp
#define mCoBG_GetUnitVector2D func_8006847C_jp
#define mCoBG_JudgePointInCircle_Xyz func_800684C8_jp
#define mCoBG_JudgePointInCircle func_8006851C_jp
#define mCoBG_GetAbsBiggerF func_80068570_jp
#define mCoBG_GetDeffVec func_800685D4_jp
#define mCoBG_GetNorm_By2Vector func_80068648_jp
#define mCoBG_GetNorm_By3Point func_800686C4_jp
#define mCoBG_SelectBiggerUnint func_80068730_jp
#define mCoBG_SelectSmallerUnint func_8006874C_jp
#define mCoBG_GetMaxOffset func_80068768_jp
#define mCoBG_GetMinOffset func_800687B8_jp
#define mCoBG_RangeCheckLinePoint func_80068808_jp
#define mCoBG_SetLinePos func_800688B4_jp
#define mCoBG_PlusLinePos func_800688D0_jp
#define mCoBG_PlusEqualPos func_800688FC_jp
#define mCoBG_PlussDirectOffset func_80068934_jp
#define mCoBG_SetXyz_t func_800689A4_jp
#define mCoBG_SetXZ func_800689C8_jp
#define mCoBG_Wpos2Upos func_800689E4_jp
#define mCoBG_GetSpeedByWpos func_80069558_jp
#define mCoBG_InitRevpos func_80069680_jp
#define mCoBG_SetTopBtm func_80069EF4_jp
#define mCoBG_JudgeTopAndSet func_8006A13C_jp
#define mCoBG_GetCurrentCenterPosition func_8007071C_jp
#define mCoBG_GetOldCenterPosition func_8007073C_jp
#define mCoBG_CheckPlace_OrgAttr func_800721C8_jp
#define mCoBG_CheckPlace func_800721E4_jp
#define mCoBG_UtCheckPlace func_80072238_jp
#define mCoBG_Unit2CheckNpc func_80072398_jp
#define mCoBG_Wpos2CheckNpc func_800723C4_jp
#define mCoBG_Attr2CheckPoorGround func_80072418_jp
#define mCoBG_Attr2CheckPlaceNpc func_8007244C_jp
#define mCoBG_UtNum2BgAttr func_8007246C_jp
#define mCoBG_Wpos2BgAttribute_Original func_800725C4_jp
#define mCoBG_CheckHole_OrgAttr func_80072880_jp
#define mCoBG_CheckSandHole_ClData func_800728B4_jp
#define mCoBG_BnumUnum2SandHole func_80072938_jp
#define mCoBG_GetSpeedXZ func_800749D0_jp
#define mCoBG_CheckWaterAttribute func_8007620C_jp
#define mCoBG_CheckWaterAttribute_OutOfSea func_80076248_jp
#define mCoBG_WaveCos2BgCheck func_80076270_jp
#define mCoBG_WaveCos func_80076280_jp
#define mCoBG_CheckWaveAttr func_80076358_jp

extern u8 D_8010432C_jp[]; // terrain action flags
extern u32 D_80104518_jp;
extern f32 D_FLT_801045F8_jp;
s32 mCoBG_Attr2CheckPlaceNpc(u32);
s32 func_80072610_jp(mCoBG_unkStructUnion*);

extern xyz_t D_80103EA4_jp; // zero-valued point used to initialize intersection outputs
extern xyz_t D_FLT_80103EB0_jp[]; // eight neighboring-unit offsets
extern f32 B_80124150_jp[]; // three-component normal calculation scratch
extern f32 B_80124160_jp[]; // three-component normal calculation scratch

s32 func_8006818C_jp(f32*, f32*, f32*, f32*, f32*, f32);
s32 func_8006800C_jp(f32*, f32*, f32*);


void mCoBG_RotateY(f32* pos, f32 rad) {
    f32 p[2];
    f32 cos;
    f32 sin;

    cos = cosf_table(rad);
    sin = sinf_table(rad);
    p[0] = pos[0];
    p[1] = pos[1];
    pos[0] = p[0] * cos + p[1] * sin;
    pos[1] = -p[0] * sin + p[1] * cos;
}

f32 mCoBG_GetVectorProductin2D(f32* a, f32* b) {
    return a[0] * b[1] - a[1] * b[0];
}

void mCoBG_JudgeCrossTriangleAndLine2D_XY(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->x * v1->y - v0->y * v1->x) * (v0->x * v2->y - v0->y * v2->x);
    *m1 = (v2->x * v0->y - v2->y * v0->x) * (v2->x * v1->y - v2->y * v1->x);
}

void mCoBG_JudgeCrossTriangleAndLine2D_XZ(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->x * v1->z - v0->z * v1->x) * (v0->x * v2->z - v0->z * v2->x);
    *m1 = (v2->x * v0->z - v2->z * v0->x) * (v2->x * v1->z - v2->z * v1->x);
}

void mCoBG_JudgeCrossTriangleAndLine2D_YZ(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->y * v1->z - v0->z * v1->y) * (v0->y * v2->z - v0->z * v2->y);
    *m1 = (v2->y * v0->z - v2->z * v0->y) * (v2->y * v1->z - v2->z * v1->y);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067664_jp.s")

enum {
    mCoBG_DIM_XY,
    mCoBG_DIM_XZ,
    mCoBG_DIM_YZ,
    mCoBG_DIM_ALL
};

s32 mCoBG_GetDimension2Idx(f32 p0, f32 p1, f32 p2) {
    if ((fabsf(p0) < 0.008f) && (fabsf(p2) < 0.008f)) {
        return mCoBG_DIM_XZ;
    }

    if ((fabsf(p0) < 0.008f) && (fabsf(p1) < 0.008f)) {
        return mCoBG_DIM_XY;
    }

    if ((fabsf(p1) < 0.008f) && (fabsf(p2) < 0.008f)) {
        return mCoBG_DIM_YZ;
    }

    return mCoBG_DIM_ALL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067954_jp.s")

f32 mCoBG_GetVectorScalar2D(f32* a, f32* b) {
    return a[0] * b[0] + a[1] * b[1];
}

s32 mCoBG_GetCrossJudge_2Vector(f32* vec0_p0, f32* vec0_p1, f32* vec1_p0, f32* vec1_p1) {
    f32 v0[2];
    f32 v1[2];
    f32 v2[2];
    f32 product0;
    f32 product1;

    v0[0] = vec1_p1[0] - vec0_p0[0];
    v0[1] = vec1_p1[1] - vec0_p0[1];
    v1[0] = vec0_p1[0] - vec0_p0[0];
    v1[1] = vec0_p1[1] - vec0_p0[1];
    v2[0] = vec1_p0[0] - vec0_p0[0];
    v2[1] = vec1_p0[1] - vec0_p0[1];
    product0 = mCoBG_GetVectorProductin2D(v1, v0) * mCoBG_GetVectorProductin2D(v1, v2);

    v0[0] = vec0_p1[0] - vec1_p0[0];
    v0[1] = vec0_p1[1] - vec1_p0[1];
    v1[0] = vec1_p1[0] - vec1_p0[0];
    v1[1] = vec1_p1[1] - vec1_p0[1];
    v2[0] = vec0_p0[0] - vec1_p0[0];
    v2[1] = vec0_p0[1] - vec1_p0[1];
    product1 = mCoBG_GetVectorProductin2D(v1, v0) * mCoBG_GetVectorProductin2D(v1, v2);

    if (product0 < 0.0f && product1 < 0.0f) {
        return TRUE;
    }

    return FALSE;
}

void mCoBG_GetCross2Line(f32* cross,
                                f32* line0_p0,
                                f32* line0_p1,
                                f32* line1_p0,
                                f32* line1_p1)
{
    f32 t;
    f32 vec[2];

    vec[0] = line0_p1[0] - line0_p0[0];
    vec[1] = line0_p1[1] - line0_p0[1];

    t =
      (
          ( ( line1_p0[0] - line0_p0[0] ) * ( line1_p1[1] - line1_p0[1] ) ) +
          ( ( line1_p1[0] - line1_p0[0] ) * ( line0_p0[1] - line1_p0[1] ) )
      )
      /
      (
          ( (line1_p1[1] - line1_p0[1]) * ( line0_p1[0] - line0_p0[0] ) ) -
          ( (line0_p1[1] - line0_p0[1]) * ( line1_p1[0] - line1_p0[0] ) )
      );

    cross[0] = line0_p0[0] + t * vec[0];
    cross[1] = line0_p0[1] + t * vec[1];
}

enum {
    mCoBG_UNIT_RADIAN,
    mCoBG_UNIT_DEGREE
};

f32 mCoBG_Get2VectorAngleF(f32* v0, f32* v1, u8 unit) {
    if (v0[0] != 0.0f || v0[1] != 0.0f || v1[0] != 0.0f || v1[1] != 0.0f) {
        switch (unit) {
            case mCoBG_UNIT_RADIAN:
                return atanf_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1));
            case mCoBG_UNIT_DEGREE:
                return (atanf_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1)) * 57.29577637f);
            default:
                return 1.0f;
        }
    }

    return 1.0f;
}

s16 mCoBG_Get2VectorAngleS(f32* v0, f32* v1) {
    if (v0[0] != 0.0f || v0[1] != 0.0f || v1[0] != 0.0f || v1[1] != 0.0f) {
        return atans_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1));
    }

    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067F50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006800C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006806C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006811C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006818C_jp.s")

s32 mCoBG_GetCrossCircleAndLine2DvectorPlaneXZ_Xyz(xyz_t* cross1, xyz_t* cross2, const xyz_t* point, const xyz_t* vec, const xyz_t* center, f32 radius) {

    f32 cross1_xz[2];
    f32 cross2_xz[2];
    f32 point_xz[2];
    f32 vec_xz[2];
    f32 center_xz[2];

    *cross1 = D_80103EA4_jp;
    *cross2 = D_80103EA4_jp;

    point_xz[0] = point->x;
    point_xz[1] = point->z;
    vec_xz[0] = vec->x;
    vec_xz[1] = vec->z;
    center_xz[0] = center->x;
    center_xz[1] = center->z;

    if (func_8006818C_jp(cross1_xz, cross2_xz, point_xz, vec_xz, center_xz, radius)) {
        cross1->x = cross1_xz[0];
        cross1->z = cross1_xz[1];
        cross2->x = cross2_xz[0];
        cross2->z = cross2_xz[1];
        return TRUE;
    }

    return FALSE;
}

s32 mCoBG_GetCrossCircleAndLine2D(f32* cross0, f32* cross1, f32* p0, f32* p1, f32* center, f32 radius) {
    f32 vec[2];

    vec[0] = p1[0] - p0[0];
    vec[1] = p1[1] - p0[1];
    return func_8006818C_jp(cross0, cross1, p0, vec, center, radius);
}

void mCoBG_GetReverseVector2D(f32* vec) {
    vec[0] *= -1.0f;
    vec[1] *= -1.0f;
}

void mCoBG_GetUnitVector2D(f32* vec) {
    f32 len = sqrtf(vec[0] * vec[0] + vec[1] * vec[1]);

    if (!(fabsf(len) < 0.008f)) {
        vec[0] /= len;
        vec[1] /= len;
    }
}

s32 mCoBG_JudgePointInCircle_Xyz(const xyz_t* pos, const xyz_t* center, f32 radius) {
    f32 dx = pos->x - center->x;
    f32 dz = pos->z - center->z;

    if (dx * dx + dz * dz <= radius * radius) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_JudgePointInCircle(f32* pos, f32* center, f32 radius) {
    f32 dx = pos[0] - center[0];
    f32 dz = pos[1] - center[1];

    if (dx * dx + dz * dz <= radius * radius) {
        return TRUE;
    }
    return FALSE;
}

f32 mCoBG_GetAbsBiggerF(f32 a, f32 b) {
    if ((a >= 0.0f ? a : -a) > (b >= 0.0f ? b : -b)) {
        return a;
    }
    return b;
}

void mCoBG_GetDeffVec(f32* a, f32* b, f32* c, f32* ab, f32* bc) {
    ab[0] = a[0] - b[0];
    bc[0] = b[0] - c[0];
    ab[1] = a[1] - b[1];
    bc[1] = b[1] - c[1];
    ab[2] = a[2] - b[2];
    bc[2] = b[2] - c[2];
}

void mCoBG_GetNorm_By2Vector(f32* a, f32* b, xyz_t* normal) {
    if (normal != NULL) {
        normal->x = a[1] * b[2] - a[2] * b[1];
        normal->y = a[2] * b[0] - a[0] * b[2];
        normal->z = a[0] * b[1] - a[1] * b[0];
    }
}

void mCoBG_GetNorm_By3Point(xyz_t* normal, f32* v0, f32* v1, f32* v2) {

    if (normal != NULL) {
        mCoBG_GetDeffVec(v0, v1, v2, B_80124150_jp, B_80124160_jp);
        mCoBG_GetNorm_By2Vector(B_80124150_jp, B_80124160_jp, normal);
    }
}

u32 mCoBG_SelectBiggerUnint(u32 a, u32 b) {
    if (a > b) {
        return a;
    }
    return b;
}

u32 mCoBG_SelectSmallerUnint(u32 a, u32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

u32 mCoBG_GetMaxOffset(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return mCoBG_SelectBiggerUnint(mCoBG_SelectBiggerUnint(mCoBG_SelectBiggerUnint(a, b),
                             mCoBG_SelectBiggerUnint(c, d)), e);
}

u32 mCoBG_GetMinOffset(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return mCoBG_SelectSmallerUnint(mCoBG_SelectSmallerUnint(mCoBG_SelectSmallerUnint(a, b),
                             mCoBG_SelectSmallerUnint(c, d)), e);
}

s32 mCoBG_RangeCheckLinePoint(f32* start, f32* end, f32* point) {
    f32 normal01[2];

    normal01[0] = end[0] - start[0];
    normal01[1] = end[1] - start[1];
    if (func_8006800C_jp(start, point, normal01)) {
        f32 normal10[2];

        normal10[0] = start[0] - end[0];
        normal10[1] = start[1] - end[1];
        if (func_8006800C_jp(end, point, normal10)) {
            return TRUE;
        }
    }

    return FALSE;
}

void mCoBG_SetLinePos(f32* line, f32 x, f32 z) {
    line[0] = x;
    line[1] = z;
}

void mCoBG_PlusLinePos(f32* line, f32 x, f32 z) {
    line[0] += x;
    line[1] += z;
}

void mCoBG_PlusEqualPos(xyz_t* a, xyz_t* b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void mCoBG_PlussDirectOffset(xyz_t* ofs_wpos, xyz_t wpos, s32 direct) {
  if (ofs_wpos != NULL && direct >= 0 && direct < 8) {
    ofs_wpos->x = wpos.x + D_FLT_80103EB0_jp[direct].x;
    ofs_wpos->y = wpos.y + D_FLT_80103EB0_jp[direct].y;
    ofs_wpos->z = wpos.z + D_FLT_80103EB0_jp[direct].z;
  }
}

void mCoBG_SetXyz_t(xyz_t* pos, f32 x, f32 y, f32 z) {
    pos->x = x;
    pos->y = y;
    pos->z = z;
}

void mCoBG_SetXZ(f32* pos, f32 x, f32 z) {
    pos[0] = x;
    pos[1] = z;
}

void mCoBG_Wpos2Upos(xyz_t* relative, xyz_t pos, s32 ux, s32 uz) {
    relative->x = pos.x - (f32)ux * 40.0f - 20.0f;
    relative->z = pos.z - (f32)uz * 40.0f - 20.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068A50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068BB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068C88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068D10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068F5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069280_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069354_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800694DC_jp.s")

void mCoBG_GetSpeedByWpos(f32* delta, Actor* actor) {
    delta[0] = actor->world.pos.x - actor->prevPos.x;
    delta[1] = actor->world.pos.z - actor->prevPos.z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069580_jp.s")

void mCoBG_InitRevpos(xyz_t* pos) {
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006969C_jp.s")

void func_80069750_jp(f32* old, f32* current, Actor* actor) {
    old[0] = actor->prevPos.x;
    old[1] = actor->prevPos.z;
    current[0] = actor->world.pos.x;
    current[1] = actor->world.pos.z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069778_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800698C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069948_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800699D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069C00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069C4C_jp.s")

typedef struct {
    f32 start_top;
    f32 start_btm;
    f32 end_top;
    f32 end_btm;
} mCoBG_WallBounds_c;

void mCoBG_SetTopBtm(mCoBG_WallBounds_c* bounds, f32 start_top, f32 end_top,
                    f32 start_btm, f32 end_btm) {
    bounds->start_top = start_top;
    bounds->end_top = end_top;
    bounds->start_btm = start_btm;
    bounds->end_btm = end_btm;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069F20_jp.s")

void mCoBG_JudgeTopAndSet(f32* high, f32* low, f32 a, f32 b) {
    if (a >= b) {
        *high = a;
        *low = b;
    } else {
        *high = b;
        *low = a;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006A174_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006A490_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006A6FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006A760_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006A7B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AA94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AAAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AB50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AB9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006ABFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AC74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006ACF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AD0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AD58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006ADA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AF00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AF14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006AF54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B1A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B39C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B5C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B664_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B92C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_RegistMoveBg.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BAA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_CrossOffMoveBg.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BB64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BB9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BBE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BBF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BC20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BC54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BCB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BD00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BE78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006BF0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C4B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C5A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C634_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_CalcTimerDecalCircle.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C7B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C8D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C910_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006C980_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D3B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D478_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D65C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D7F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D80C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D854_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D9C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DA1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DE00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DF40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DF9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DFE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E0AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E2DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E30C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E374_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E4B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E548_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E7A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E8CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E900_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EA38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EAE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EBA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EDC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EE70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006EFB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F250_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F36C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F540_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F62C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F928_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006FE98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070290_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070590_jp.s")

void mCoBG_GetCurrentCenterPosition(xyz_t* pos, Actor* actor) {
    *pos = actor->world.pos;
}

void mCoBG_GetOldCenterPosition(xyz_t* pos, Actor* actor) {
    *pos = actor->prevPos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007075C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070880_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070950_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070990_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800709A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800709E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070A28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070AE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070C68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070D28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070F5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070FBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_80116464_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071064_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800713CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071460_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetShadowBgY_AngleS_FromWpos.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800715B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071604_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071728_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007175C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetBgY_AngleS_FromWpos.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetBgY_OnlyCenter_FromWpos.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071AB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetBgY_OnlyCenter_FromWpos2.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetBgNorm_FromWpos.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071DB4_jp.s")

s32 mCoBG_CheckPlace_OrgAttr(u32 attr) {
    u8 info = D_8010432C_jp[attr];
    return (info >> 3) & 1;
}

s32 mCoBG_CheckPlace(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return mCoBG_CheckPlace_OrgAttr(col->data.unitAttribute);
}

s32 mCoBG_UtCheckPlace(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    return mCoBG_CheckPlace_OrgAttr(col->data.unitAttribute);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_Attribute2CheckPlant.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072340_jp.s")

s32 mCoBG_Unit2CheckNpc(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    return mCoBG_Attr2CheckPlaceNpc(col->data.unitAttribute);
}

s32 mCoBG_Wpos2CheckNpc(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return mCoBG_Attr2CheckPlaceNpc(col->data.unitAttribute);
}

s32 mCoBG_Attr2CheckPoorGround(u32 attr) {
    u8 info = D_8010432C_jp[attr];
    u8 plant = info & 7;
    if (plant == 7 || plant == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_Attr2CheckPlaceNpc(u32 attr) {
    u8 info = D_8010432C_jp[attr & 0x3F];
    return (info >> 4) & 1;
}

s32 mCoBG_UtNum2BgAttr(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    if (col != NULL) {
        return col->data.unitAttribute;
    }
    return mCoBG_ATTRIBUTE_GRASS0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007249C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072530_jp.s")

u32 mCoBG_Wpos2BgAttribute_Original(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return col->data.unitAttribute;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072610_jp.s")

s32 func_800727D8_jp(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return func_80072610_jp(col);
}

s32 func_80072828_jp(s32 bx, s32 bz, s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(bx * 16 + ux, bz * 16 + uz);
    if (col != NULL) {
        return func_80072610_jp(col);
    }
    return -1;
}

s32 mCoBG_CheckHole_OrgAttr(u32 attribute) {
    switch (attribute) {
        case mCoBG_ATTRIBUTE_GRASS0:
        case mCoBG_ATTRIBUTE_GRASS1:
        case mCoBG_ATTRIBUTE_GRASS2:
        case mCoBG_ATTRIBUTE_SOIL0:
        case mCoBG_ATTRIBUTE_SOIL1:
        case mCoBG_ATTRIBUTE_SOIL2:
        case mCoBG_ATTRIBUTE_HOLE:
        case mCoBG_ATTRIBUTE_SAND:
        case mCoBG_ATTRIBUTE_SHALLOW0_NW:
        case mCoBG_ATTRIBUTE_SHALLOW0_NE:
        case mCoBG_ATTRIBUTE_SHALLOW1_S:
        case mCoBG_ATTRIBUTE_BANK_N:
        case mCoBG_ATTRIBUTE_BANK_W:
        case mCoBG_ATTRIBUTE_BANK_E:
        case mCoBG_ATTRIBUTE_BANK_S:
        case mCoBG_ATTRIBUTE_BANK_WN:
        case mCoBG_ATTRIBUTE_BANK_UNK:
        case mCoBG_ATTRIBUTE_61:
        case mCoBG_ATTRIBUTE_62:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 mCoBG_CheckSandHole_ClData(mCoBG_unkStructUnion* col) {
    s32 attribute = col->data.unitAttribute;
    switch (attribute) {
        case mCoBG_ATTRIBUTE_HOLE:
        case mCoBG_ATTRIBUTE_SAND:
        case mCoBG_ATTRIBUTE_SHALLOW0_NW:
        case mCoBG_ATTRIBUTE_SHALLOW0_NE:
        case mCoBG_ATTRIBUTE_SHALLOW1_S:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 func_800728F4_jp(xyz_t* pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(*pos);
    return mCoBG_CheckSandHole_ClData(col);
}

s32 mCoBG_BnumUnum2SandHole(s32 bx, s32 bz, s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(bx * 16 + ux, bz * 16 + uz);
    if (col != NULL) {
        return mCoBG_CheckSandHole_ClData(col);
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072990_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072B24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072BE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072C60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_SearchWaterLimitDistN.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072E70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetBalloonGroundY.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_CheckAttribute_BallRolling.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800731A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_CheckBallRollingArea.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800734BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_ExistHeightGap_KeepAndNow_Detail.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073680_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073718_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073784_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800737D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073800_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800738A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073970_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_SetPlussOffset.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073C38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073CC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_SetPluss5PointOffset_file.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074090_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074174_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800741DC_jp.s")

u32 func_800741F4_jp(void) {
    return D_80104518_jp & 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074208_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800743EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074648_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074690_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074860_jp.s")

void mCoBG_GetSpeedXZ(f32* delta, xyz_t* start, xyz_t* end) {
    delta[0] = end->x - start->x;
    delta[1] = end->z - start->z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800749F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074AA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074BA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074D88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074EEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007532C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800753B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007584C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80075954_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80075A10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80075AB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80075B28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetWaterHeight_File.s")

s32 mCoBG_CheckWaterAttribute(u32 attr) {
    if (attr == mCoBG_ATTRIBUTE_SEA) {
        return TRUE;
    }
    if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_CheckWaterAttribute_OutOfSea(u32 attr) {
    if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return TRUE;
    }
    return FALSE;
}

void mCoBG_WaveCos2BgCheck(f32 value) {
    D_FLT_801045F8_jp = value;
}

f32 mCoBG_WaveCos(void) {
    return D_FLT_801045F8_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetWaterFlow.s")

s32 mCoBG_CheckWaveAttr(u32 attr) {
    if (attr == mCoBG_ATTRIBUTE_WAVE || attr == mCoBG_ATTRIBUTE_SHALLOW1_S ||
        attr == mCoBG_ATTRIBUTE_SHALLOW0_NW || attr == mCoBG_ATTRIBUTE_SHALLOW0_NE) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8007638C_jp(xyz_t* pos) {
    u32 attr = mCoBG_Wpos2BgAttribute_Original(*pos);
    if (attr == mCoBG_ATTRIBUTE_SAND || mCoBG_CheckWaveAttr(attr)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800763F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800763FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8007648C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800764CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_BgCheckControll.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80076778_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800768C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80076A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_FLT_80116484_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_801164B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_801164D4_jp.s")
