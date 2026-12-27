#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_common_data.h"
#include "unknown_structs.h"
#include "global.h"
#include "sys_math3d.h"
#include "m_lib.h"
#include "libc/math.h"
typedef struct {
    xyz_t normal;
    f32 originDistance;
} Math3DPlaneData;

/* The native helper reads the consecutive normal and plane-distance fields. */
typedef char Math3DPlaneSizeCheck[(sizeof(Math3DPlaneData) == 0x10) ? 1 : -1];
f32 func_800DC2A8_jp(Math3DPlaneData*, xyz_t*);

/* Original native collision structure layouts. */
typedef char SphereSizeCheck[(sizeof(Sphere) == 0x8) ? 1 : -1];
typedef char PipeHeightCheck[(offsetof(Pipe, height) == 2) ? 1 : -1];
typedef char PipePositionCheck[(offsetof(Pipe, pos) == 6) ? 1 : -1];
typedef char TriangleNormalCheck[(offsetof(Triangle3, normal) == 0x24) ? 1 : -1];
typedef char TriangleOriginCheck[(offsetof(Triangle3, originDistance) == 0x30) ? 1 : -1];

/* IDO double-precision square root, as used by the native vector length. */
extern double sqrt(double x);
#pragma intrinsic(sqrt)

f32 func_800DADAC_jp(f32 a, f32 b);
f32 func_800DADE8_jp(f32 x0, f32 y0, f32 x1, f32 y1);
f32 func_800DAE5C_jp(xyz_t* v);
f32 func_800DAE88_jp(xyz_t* v);
s32 M3D_getCos2(xyz_t* a, xyz_t* b, f32* cosAngle);
f32 M3D_getCos(xyz_t* a, xyz_t* b);
void Math3DInDivPos1(xyz_t* v, xyz_t* d, f32 t, xyz_t* c);
f32 func_800DC268_jp(f32 nox, f32 noy, f32 noz, f32 odist, xyz_t* pos);
f32 func_800DC31C_jp(f32 nox, f32 noy, f32 noz, f32 odist, xyz_t* pos);
extern xyz_t B_80146278_jp, B_80146288_jp;
s32 func_800DDCAC_jp(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32* lsq);
typedef struct Math3DLine {
    xyz_t pos;
    xyz_t dir;
} Math3DLine;

/* Native line position and direction are consecutive three-float vectors. */
typedef char Math3DLineSizeCheck[(sizeof(Math3DLine) == 0x18) ? 1 : -1];

s32 func_800DA540_jp(f32 a1, f32 b1, f32 c1, f32 d1, f32 a2, f32 b2, f32 c2, f32 d2, Math3DLine* line);
void func_800DA4E0_jp(f32 a, f32 b, f32 c, f32 d, f32 det, f32 dist1, f32 dist2, f32* out1, f32* out2);
void Math3D_lineVsPosSuisenCross(Math3DLine* line, xyz_t* pos, xyz_t* out);
extern Math3DLine B_80146170_jp;

s32 func_800DF4CC_jp(Sphere* a, Sphere* b, f32* overlap, f32* distance);
s32 func_800DF5C4_jp(Sphere* sphere, Pipe* pipe, f32* overlap, f32* distance);
s32 Math3D_pipeVsPipe_cl_cc(Pipe* a, Pipe* b, f32* overlap, f32* distance);
s32 func_800DC3A0_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 p0, f32 p1, f32 dt, f32 dist, f32 normal);
s32 func_800DCB14_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 p0, f32 p1, f32 dt, f32 dist, f32 normal);
s32 func_800DD1A4_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 p0, f32 p1, f32 dt, f32 dist, f32 normal);


f32 Math3d_normalizeXyz_t(xyz_t* a) {
    f32 length = func_800DAE88_jp(a);
    f32 inverse;
    if (fabsf(length) < 0.008f) {
        return 0.0f;
    }
    inverse = 1.0f / length;
    a->x *= inverse;
    a->y *= inverse;
    a->z *= inverse;
    return length;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DA028_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DA148_jp.s")

// Project onto the line; native near-zero path copies pos but continues.
void Math3D_lineVsPosSuisenCross(Math3DLine* line, xyz_t* pos, xyz_t* out) {
    f32 length = func_800DAE5C_jp(&line->dir);
    f32 t;
    if (fabsf(length) < 0.008f) {
        xyz_t_move(out, pos);
    }
    t = ((pos->x - line->pos.x) * line->dir.x + (pos->y - line->pos.y) * line->dir.y +
         (pos->z - line->pos.z) * line->dir.z) / length;
    out->x = line->dir.x * t + line->pos.x;
    out->y = line->dir.y * t + line->pos.y;
    out->z = line->dir.z * t + line->pos.z;
}

// Solve the pair of plane equations for two coordinates.
void func_800DA4E0_jp(
    f32 a, f32 b, f32 c, f32 d,
    f32 det, f32 dist1, f32 dist2,
    f32* out1, f32* out2) {
    *out1 = (b * dist2 - d * dist1) / det;
    *out2 = (c * dist1 - a * dist2) / det;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DA540_jp.s")

// Project onto the intersection of two planes.
s32 func_800DA720_jp(
    f32 a1, f32 b1, f32 c1, f32 d1,
    f32 a2, f32 b2, f32 c2, f32 d2,
    xyz_t* pos, xyz_t* out) {
    if (!func_800DA540_jp(
            a1, b1, c1, d1,
            a2, b2, c2, d2, &B_80146170_jp)) {
        return 0;
    }

    Math3D_lineVsPosSuisenCross(&B_80146170_jp, pos, out);

    return 1;
}

void Math3DInDivPos1(xyz_t* v, xyz_t* d, f32 t, xyz_t* c) {
    c->x = d->x * t + v->x;
    c->y = d->y * t + v->y;
    c->z = d->z * t + v->z;
}

// Unlike GameCube, the original N64 ABI takes t before the result.
void Math3DInDivPos2(xyz_t* v, xyz_t* d, f32 t, xyz_t* c) {
    xyz_t df;
    xyz_t_sub(d, v, &df);
    Math3DInDivPos1(v, &df, t, c);
}

f32 M3D_getCos(xyz_t* a, xyz_t* b) {
    f32 cosAngle;
    M3D_getCos2(a, b, &cosAngle);
    return cosAngle;
}

s32 M3D_getCos2(xyz_t* a, xyz_t* b, f32* cosAngle) {
    f32 length;
    f32 lengthA = func_800DAE88_jp(a);
    length = func_800DAE88_jp(b) * lengthA;
    if (fabsf(length) < 0.008f) {
        *cosAngle = 0.0f;
        return 1;
    }
    *cosAngle = (a->x * b->x + a->y * b->y + a->z * b->z) / length;
    return 0;
}

void M3D_getRefVec(xyz_t* in, xyz_t* normal, xyz_t* out) {
    f32 cosAngle;
    xyz_t opposite;
    xyz_t projected;

    opposite.x = -1.0f * in->x;
    opposite.y = -1.0f * in->y;
    opposite.z = -1.0f * in->z;
    cosAngle = M3D_getCos(&opposite, normal);
    projected.x = normal->x * cosAngle;
    projected.y = normal->y * cosAngle;
    projected.z = normal->z * cosAngle;

    out->x = (in->x + projected.x) * 2.0f + opposite.x;
    out->y = (in->y + projected.y) * 2.0f + opposite.y;
    out->z = (in->z + projected.z) * 2.0f + opposite.z;
}

s32 func_800DA9E4_jp(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 x, f32 y) {
    if (minX <= x && x <= maxX && minY <= y && y <= maxY) {
        return 1;
    }
    return 0;
}

// GameCube: Math3DCheck3PointMinMaxAreaInside2D.
s32 func_800DAA48_jp(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 cx, f32 cy, f32 r) {
    f32 minx, maxx, miny, maxy;

    minx = maxx = x0;
    miny = maxy = y0;

    if (minx > x1) {
        minx = x1;
    } else if (minx < x1) {
        maxx = x1;
    }

    if (miny > y1) {
        miny = y1;
    } else if (maxy < y1) {
        maxy = y1;
    }

    if (minx > x2) {
        minx = x2;
    } else if (maxx < x2) {
        maxx = x2;
    }

    if (miny > y2) {
        miny = y2;
    } else if (maxy < y2) {
        maxy = y2;
    }

    if ((minx - r) <= cx && (maxx + r) >= cx && (miny - r) <= cy && (maxy + r) >= cy) {
        return 1;
    }

    return 0;
}

s32 Math3DCheck3PointMinMaxAreaInside3D(xyz_t* v0, xyz_t* v1, xyz_t* v2, xyz_t* c, f32 r) {
    xyz_t min;
    xyz_t max;

    min.x = max.x = v0->x;
    min.y = max.y = v0->y;
    min.z = max.z = v0->z;

    if (min.x > v1->x) {
        min.x = v1->x;
    } else if (max.x < v1->x) {
        max.x = v1->x;
    }

    if (min.y > v1->y) {
        min.y = v1->y;
    } else if (max.y < v1->y) {
        max.y = v1->y;
    }

    if (min.z > v1->z) {
        min.z = v1->z;
    } else if (max.z < v1->z) {
        max.z = v1->z;
    }

    if (min.x > v2->x) {
        min.x = v2->x;
    } else if (max.x < v2->x) {
        max.x = v2->x;
    }

    if (min.y > v2->y) {
        min.y = v2->y;
    } else if (max.y < v2->y) {
        max.y = v2->y;
    }

    if (min.z > v2->z) {
        min.z = v2->z;
    } else if (max.z < v2->z) {
        max.z = v2->z;
    }

    if (((min.x - r) <= c->x) && ((max.x + r) >= c->x) && ((min.y - r) <= c->y) && ((max.y + r) >= c->y) &&
        ((min.z - r) <= c->z) && ((max.z + r) >= c->z)) {
        return 1;
    }

    return 0;
}

// GameCube: Math3DVecLengthSquare2D.
f32 func_800DADAC_jp(f32 a, f32 b) {
    return a * a + b * b;
}

// GameCube: Math3DVecLength2D.
f32 func_800DADC4_jp(f32 a, f32 b) {
    return sqrtf(func_800DADAC_jp(a, b));
}

// GameCube: Math3DLengthSquare2D.
f32 func_800DADE8_jp(f32 x0, f32 y0, f32 x1, f32 y1) {
    return func_800DADAC_jp(x0 - x1, y0 - y1);
}

// GameCube: Math3DLength2D.
f32 func_800DAE2C_jp(f32 x0, f32 y0, f32 x1, f32 y1) {
    return sqrtf(func_800DADE8_jp(x0, y0, x1, y1));
}

// GameCube: Math3DVecLengthSquare.
f32 func_800DAE5C_jp(xyz_t* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

// GameCube: Math3DVecLength; native length uses double square root.
f32 func_800DAE88_jp(xyz_t* v) {
    return sqrt(func_800DAE5C_jp(v));
}

// GameCube: Math3DLengthSquare.
f32 func_800DAEB0_jp(xyz_t* a, xyz_t* b) {
    xyz_t d;
    xyz_t_sub(a, b, &d);
    return func_800DAE5C_jp(&d);
}

f32 Math3DLength(xyz_t* a, xyz_t* b) {
    return search_position_distance(a, b);
}

// GameCube: Math3DLength_s_f.
f32 func_800DAEF8_jp(s_xyz* a, xyz_t* b) {
    xyz_t d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return func_800DAE88_jp(&d);
}

// Signed projected cross product in the XY plane.
f32 func_800DAF70_jp(xyz_t* a, xyz_t* b, f32 x, f32 y) {
    return (a->x - x) * (b->y - y) - (a->y - y) * (b->x - x);
}

// Signed projected cross product in the YZ plane.
f32 func_800DAFB0_jp(xyz_t* a, xyz_t* b, f32 y, f32 z) {
    return (a->y - y) * (b->z - z) - (a->z - z) * (b->y - y);
}

// Signed projected cross product in the ZX plane.
f32 func_800DAFF0_jp(xyz_t* a, xyz_t* b, f32 z, f32 x) {
    return (a->z - z) * (b->x - x) - (a->x - x) * (b->z - z);
}

void Math3DVectorProduct2Vec(xyz_t* a, xyz_t* b, xyz_t* ret) {
    ret->x = a->y * b->z - a->z * b->y;
    ret->y = a->z * b->x - a->x * b->z;
    ret->z = a->x * b->y - a->y * b->x;
}

void Math3DVectorProductXYZ(xyz_t* va, xyz_t* vb, xyz_t* vc, xyz_t* ret) {
    xyz_t_sub(vb, va, &B_80146278_jp);
    xyz_t_sub(vc, va, &B_80146288_jp);
    Math3DVectorProduct2Vec(&B_80146278_jp, &B_80146288_jp, ret);
}

// Six axis-aligned box-face outcodes.
s32 func_800DB10C_jp(
    xyz_t* p, xyz_t* min, xyz_t* max) {
    s32 flags = 0;

    if (max->x < p->x) {
        flags |= 0x01;
    }
    if (p->x < min->x) {
        flags |= 0x02;
    }
    if (max->y < p->y) {
        flags |= 0x04;
    }
    if (p->y < min->y) {
        flags |= 0x08;
    }
    if (max->z < p->z) {
        flags |= 0x10;
    }
    if (p->z < min->z) {
        flags |= 0x20;
    }

    return flags;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DB1B8_jp.s")

// Corner-diagonal box outcodes. Preserve the original duplicate test.
s32 func_800DB368_jp(
    xyz_t* p, xyz_t* min, xyz_t* max) {
    s32 flags = 0;

    if (max->x + max->y + max->z <
        p->x + p->y + p->z) {
        flags |= 0x01;
    }

    if (-min->x + max->y + max->z <
        -p->x + p->y + p->z) {
        flags |= 0x02;
    }

    if (-min->x + max->y - min->z <
        -p->x + p->y - p->z) {
        flags |= 0x04;
    }

    if (max->x + max->y - min->z <
        p->x + p->y - p->z) {
        flags |= 0x08;
    }

    if (max->x - min->y + max->z <
        p->x - p->y + p->z) {
        flags |= 0x10;
    }

    if (-min->x - min->y + max->z <
        -p->x - p->y + p->z) {
        flags |= 0x20;
    }

    /* The native function repeats the previous test. */
    if (-min->x - min->y + max->z <
        -p->x - p->y + p->z) {
        flags |= 0x40;
    }

    if (-min->x - min->y - min->z <
        -p->x - p->y - p->z) {
        flags |= 0x80;
    }

    return flags;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DB4E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DBF5C_jp.s")

// Compute a vertical plane passing through pos with the given angle.
void func_800DC0C8_jp(xyz_t* pos, s16 angle, f32* nox, f32* noz, f32* dst) {
    *nox = sin_s(angle) * 32767.0f;
    *noz = cos_s(angle) * 32767.0f;
    *dst = -(*nox * pos->x + *noz * pos->z);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3DPlane.s")

// GameCube: Math3DPlaneFunc.
f32 func_800DC268_jp(f32 nox, f32 noy, f32 noz, f32 odist, xyz_t* pos) {
    return nox * pos->x + noy * pos->y + noz * pos->z + odist;
}

f32 func_800DC2A8_jp(Math3DPlaneData* plane, xyz_t* pos) {
    return plane->normal.x * pos->x + plane->normal.y * pos->y +
           plane->normal.z * pos->z + plane->originDistance;
}

f32 Math3DLengthPlaneAndPos(f32 nox, f32 noy, f32 noz, f32 odist, xyz_t* pos) {
    return fabsf(func_800DC31C_jp(nox, noy, noz, odist, pos));
}

// GameCube: Math3DSignedLengthPlaneAndPos.
f32 func_800DC31C_jp(f32 nox, f32 noy, f32 noz, f32 odist, xyz_t* pos) {
    f32 nm = sqrtf(nox * nox + noy * noy + noz * noz);
    if (fabsf(nm) < 0.008f) {
        return 0.0f;
    }
    return func_800DC268_jp(nox, noy, noz, odist, pos) / nm;
}

// GameCube: Math3DTriangleCrossYCheck_general.
s32 func_800DC3A0_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 z, f32 x, f32 dt, f32 dist, f32 noy) {
    f32 dvovi;
    f32 dvive;
    f32 dvevo;
    f32 edge;
    f32 dist_sq;

    if (!func_800DAA48_jp(v0->z, v0->x, v1->z, v1->x, v2->z, v2->x, z, x, dist)) {
        return FALSE;
    }

    dist_sq = dist * dist;

    if (((v0->z - z) * (v0->z - z)) + ((v0->x - x) * (v0->x - x)) < dist_sq ||
        ((v1->z - z) * (v1->z - z)) + ((v1->x - x) * (v1->x - x)) < dist_sq ||
        ((v2->z - z) * (v2->z - z)) + ((v2->x - x) * (v2->x - x)) < dist_sq) {
        return TRUE;
    }

    dvovi = (((v0->z - z) * (v1->x - x)) - (v0->x - x) * (v1->z - z));
    dvive = (((v1->z - z) * (v2->x - x)) - (v1->x - x) * (v2->z - z));
    dvevo = (((v2->z - z) * (v0->x - x)) - (v2->x - x) * (v0->z - z));

    if ((dvovi <= dt) && (dvive <= dt) && (dvevo <= dt) || (dvovi >= -dt) && (dvive >= -dt) && (dvevo >= -dt)) {
        return TRUE;
    }

    if (fabsf(noy) > 0.5f) {
        if (func_800DDCAC_jp(z, x, v0->z, v0->x, v1->z, v1->x, &edge) && (edge < dist_sq)) {
            return TRUE;
        }
        if (func_800DDCAC_jp(z, x, v1->z, v1->x, v2->z, v2->x, &edge) && (edge < dist_sq)) {
            return TRUE;
        }
        if (func_800DDCAC_jp(z, x, v2->z, v2->x, v0->z, v0->x, &edge) && (edge < dist_sq)) {
            return TRUE;
        }
    }
    return FALSE;
}

// GameCube: Math3DTriangleCrossYCheck_chparam.
s32 func_800DC6BC_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 z, f32 x, f32 dt, f32 noy) {
    return func_800DC3A0_jp(v0, v1, v2, z, x, dt, 1.0f, noy);
}

s32 func_800DC704_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 z, f32 x) {
    return func_800DC3A0_jp(v0, v1, v2, z, x, 300.0f, 1.0f, 0.6f);
}

// Projected triangle intersection along the Y axis.
s32 func_800DC754_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst, f32 z, f32 x, f32* out, f32 dist) {
    if (fabsf(noy) < 0.008f) {
        return 0;
    }
    if (func_800DC3A0_jp(v0, v1, v2, z, x, 300.0f, dist, noy)) {
        *out = ((-nox * x) - (noz * z) - dst) / noy;
        return 1;
    }
    return 0;
}

// Projected triangle intersection along the Y axis.
s32 func_800DC804_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst, f32 z, f32 x, f32* out, f32 dist) {
    if (fabsf(noy) < 0.008f) {
        return 0;
    }
    if (func_800DC3A0_jp(v0, v1, v2, z, x, 0.0f, dist, noy)) {
        *out = ((-nox * x) - (noz * z) - dst) / noy;
        return 1;
    }
    return 0;
}

s32 func_800DC8B0_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 noy, f32 z, f32 x) {
    if (fabsf(noy) < 0.008f) {
        return 0;
    }
    if (func_800DC3A0_jp(v0, v1, v2, z, x, 300.0f, 1.0f, noy)) {
        return 1;
    }
    return 0;
}

// GameCube: Math3DTriangleCrossYLine_scope (native arguments and workspace).
s32 func_800DC92C_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst, f32 z, f32 x, f32* out, f32 scopeY0, f32 scopeY1) {
    f32 das, dbs;
    xyz_t pos;
    if (fabsf(noy) < 0.008f) {
        return 0;
    }
    pos.x = x;
    pos.y = scopeY0;
    pos.z = z;
    das = func_800DC268_jp(nox, noy, noz, dst, &pos);
    pos.y = scopeY1;
    dbs = func_800DC268_jp(nox, noy, noz, dst, &pos);
    if ((das > 0.0f && dbs > 0.0f) || (das < 0.0f && dbs < 0.0f)) {
        return 0;
    }
    if (func_800DC3A0_jp(v0, v1, v2, z, x, 300.0f, 1.0f, noy)) {
        *out = ((-nox * x) - (noz * z) - dst) / noy;
        return 1;
    }
    return 0;
}

s32 func_800DCAA0_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, xyz_t* normal, f32 z, f32 x, f32 dist) {
    if (fabsf(normal->y) < 0.008f) {
        return 0;
    }
    if (func_800DC3A0_jp(v0, v1, v2, z, x, 0.0f, dist, normal->y)) {
        return 1;
    }
    return 0;
}

// GameCube: Math3DTriangleCrossXCheck_general.
s32 func_800DCB14_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 y, f32 z, f32 dt, f32 dist, f32 nox) {
    f32 dvovi, dvive, dvevo;
    f32 edge;
    f32 dist_sq;

    if (!func_800DAA48_jp(v0->y, v0->z, v1->y, v1->z, v2->y, v2->z, y, z, dist)) {
        return 0;
    }
    dist_sq = (dist * dist);

    if ((((v0->y - y) * (v0->y - y)) + ((v0->z - z) * (v0->z - z)) < dist_sq) ||
        (((v1->y - y) * (v1->y - y)) + ((v1->z - z) * (v1->z - z)) < dist_sq) ||
        (((v2->y - y) * (v2->y - y)) + ((v2->z - z) * (v2->z - z)) < dist_sq)) {
        return 1;
    }

    dvovi = (((v0->y - y) * (v1->z - z)) - (v0->z - z) * (v1->y - y));
    dvive = (((v1->y - y) * (v2->z - z)) - (v1->z - z) * (v2->y - y));
    dvevo = (((v2->y - y) * (v0->z - z)) - (v2->z - z) * (v0->y - y));

    if (((dvovi <= dt) && (dvive <= dt) && (dvevo <= dt)) || ((dvovi >= -dt) && (dvive >= -dt) && (dvevo >= -dt))) {
        return 1;
    }

    if (fabsf(nox) > 0.5f) {
        if (func_800DDCAC_jp(y, z, v0->y, v0->z, v1->y, v1->z, &edge) && (edge < dist_sq)) {
            return 1;
        }
        if (func_800DDCAC_jp(y, z, v1->y, v1->z, v2->y, v2->z, &edge) && (edge < dist_sq)) {
            return 1;
        }
        if (func_800DDCAC_jp(y, z, v2->y, v2->z, v0->y, v0->z, &edge) && (edge < dist_sq)) {
            return 1;
        }
    }
    return 0;
}

// GameCube: Math3DTriangleCrossXCheck_chparam.
s32 func_800DCE30_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 y, f32 z, f32 dt, f32 nox) {
    return func_800DCB14_jp(v0, v1, v2, y, z, dt, 1.0f, nox);
}

// Projected triangle intersection along the X axis.
s32 func_800DCE78_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst, f32 y, f32 z, f32* out) {
    if (fabsf(nox) < 0.008f) {
        return 0;
    }
    if (func_800DCB14_jp(v0, v1, v2, y, z, 300.0f, 1.0f, nox)) {
        *out = ((-noy * y) - (noz * z) - dst) / nox;
        return 1;
    }
    return 0;
}

s32 func_800DCF2C_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 y, f32 z) {
    if (fabsf(nox) < 0.008f) {
        return 0;
    }
    if (func_800DCB14_jp(v0, v1, v2, y, z, 300.0f, 1.0f, nox)) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DCFA8_jp.s")

s32 func_800DD130_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, xyz_t* normal, f32 y, f32 z, f32 dist) {
    if (fabsf(normal->x) < 0.008f) {
        return 0;
    }
    if (func_800DCB14_jp(v0, v1, v2, y, z, 0.0f, dist, normal->x)) {
        return 1;
    }
    return 0;
}

s32 func_800DD1A4_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2,
                     f32 x, f32 y, f32 dt, f32 dist, f32 noz) {
    f32 dvovi;
    f32 dvive;
    f32 dvevo;
    f32 edge;
    f32 dist_sq;

    if (!func_800DAA48_jp(v0->x, v0->y,
                          v1->x, v1->y,
                          v2->x, v2->y,
                          x, y, dist)) {
        return 0;
    }

    dist_sq = dist * dist;

    if (((x - v0->x) * (x - v0->x) +
         (y - v0->y) * (y - v0->y) < dist_sq) ||
        ((x - v1->x) * (x - v1->x) +
         (y - v1->y) * (y - v1->y) < dist_sq) ||
        ((x - v2->x) * (x - v2->x) +
         (y - v2->y) * (y - v2->y) < dist_sq)) {
        return 1;
    }

    dvovi = (v0->x - x) * (v1->y - y) -
            (v0->y - y) * (v1->x - x);

    dvive = (v1->x - x) * (v2->y - y) -
            (v1->y - y) * (v2->x - x);

    dvevo = (v2->x - x) * (v0->y - y) -
            (v2->y - y) * (v0->x - x);

    if (((dvovi <= dt) && (dvive <= dt) && (dvevo <= dt)) ||
        ((dvovi >= -dt) && (dvive >= -dt) && (dvevo >= -dt))) {
        return 1;
    }

    if (fabsf(noz) > 0.5f) {
        if (func_800DDCAC_jp(x, y, v0->x, v0->y,
                              v1->x, v1->y, &edge) &&
            edge < dist_sq) {
            return 1;
        }

        if (func_800DDCAC_jp(x, y, v1->x, v1->y,
                              v2->x, v2->y, &edge) &&
            edge < dist_sq) {
            return 1;
        }

        if (func_800DDCAC_jp(x, y, v2->x, v2->y,
                              v0->x, v0->y, &edge) &&
            edge < dist_sq) {
            return 1;
        }
    }

    return 0;
}

// GameCube: Math3DTriangleCrossZCheck_chparam.
s32 func_800DD4EC_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 x, f32 y, f32 dt, f32 noz) {
    return func_800DD1A4_jp(v0, v1, v2, x, y, dt, 1.0f, noz);
}

// Projected triangle intersection along the Z axis.
s32 func_800DD534_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst, f32 x, f32 y, f32* out) {
    if (fabsf(noz) < 0.008f) {
        return 0;
    }
    if (func_800DD1A4_jp(v0, v1, v2, x, y, 300.0f, 1.0f, noz)) {
        *out = ((-nox * x) - (noy * y) - dst) / noz;
        return 1;
    }
    return 0;
}

s32 func_800DD5E8_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 noz, f32 x, f32 y) {
    if (fabsf(noz) < 0.008f) {
        return 0;
    }
    if (func_800DD1A4_jp(v0, v1, v2, x, y, 300.0f, 1.0f, noz)) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DD664_jp.s")

s32 func_800DD7F0_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, xyz_t* normal, f32 x, f32 y, f32 dist) {
    if (fabsf(normal->z) < 0.008f) {
        return 0;
    }
    if (func_800DD1A4_jp(v0, v1, v2, x, y, 0.0f, dist, normal->z)) {
        return 1;
    }
    return 0;
}

// Interpolate the segment at its signed plane-distance zero crossing.
s32 func_800DD864_jp(f32 da, f32 db, xyz_t* a, xyz_t* b, xyz_t* out) {
    f32 diff = da - db;
    if (fabsf(diff) < 0.008f) {
        *out = *b;
        return 0;
    }
    if (da == 0.0f) {
        *out = *a;
    } else if (db == 0.0f) {
        *out = *b;
    } else {
        Math3DInDivPos2(a, b, da / diff, out);
    }
    return 1;
}

// Intersect a directed segment with a plane.
s32 func_800DD940_jp(f32 nox, f32 noy, f32 noz, f32 dst, xyz_t* a, xyz_t* b, xyz_t* out, s32 oneSided) {
    f32 da = func_800DC268_jp(nox, noy, noz, dst, a);
    f32 db = func_800DC268_jp(nox, noy, noz, dst, b);
    if (da * db > 0.0f) {
        *out = *b;
        return 0;
    }
    if (oneSided && da < 0.0f && db > 0.0f) {
        *out = *b;
        return 0;
    }
    return func_800DD864_jp(da, db, a, b, out);
}

s32 func_800DDA48_jp(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 nox, f32 noy, f32 noz, f32 dst,
                       xyz_t* a, xyz_t* b, xyz_t* out, s32 oneSided) {
    if (!func_800DD940_jp(nox, noy, noz, dst, a, b, out, oneSided)) {
        return 0;
    }
    if ((nox == 0.0f || func_800DCF2C_jp(v0, v1, v2, nox, out->y, out->z)) &&
        (noy == 0.0f || func_800DC8B0_jp(v0, v1, v2, noy, out->z, out->x)) &&
        (noz == 0.0f || func_800DD5E8_jp(v0, v1, v2, noz, out->x, out->y))) {
        return 1;
    }
    *out = *b;
    return 0;
}

// Initialize three vertices and their plane.
void func_800DDBAC_jp(Triangle3* tri, xyz_t* a, xyz_t* b, xyz_t* c) {
    tri->triangle.vertices[0] = *a;
    tri->triangle.vertices[1] = *b;
    tri->triangle.vertices[2] = *c;
    Math3DPlane(a, b, c, &tri->normal.x, &tri->normal.y, &tri->normal.z, &tri->originDistance);
}

// GameCube: Math3D_sphereCollisionPoint.
s32 func_800DDC5C_jp(Sphere* sphere, xyz_t* pos) {
    if (func_800DAEF8_jp(&sphere->center, pos) < sphere->radius) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DDCAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3D_sphereCrossLineSegment.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3D_sphereCrossTriangleCalc_cp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3D_sphereCrossTriangle3_cp.s")

// GameCube: Math3D_pipeVsPos. Native cylinder excludes the caps and curved boundary.
s32 func_800DE55C_jp(Pipe* pipe, xyz_t* pos) {
    f32 dx = (f32)pipe->pos.x - pos->x;
    f32 dz = (f32)pipe->pos.z - pos->z;
    f32 bottom = (f32)pipe->pos.y + (f32)pipe->yShift;
    f32 top = (f32)pipe->height + bottom;
    f32 radius = pipe->radius;
    if (dx * dx + dz * dz < radius * radius && bottom < pos->y && pos->y < top) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DE618_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3D_pipeCrossTriangle_cp.s")

s32 func_800DF46C_jp(Pipe* pipe, Triangle* tri) {
    xyz_t cross;
    return Math3D_pipeCrossTriangle_cp(pipe, tri, &cross);
}

s32 func_800DF48C_jp(Sphere* a, Sphere* b) {
    f32 overlap;
    return Math3D_sphereCrossSphere_cl(a, b, &overlap);
}

s32 Math3D_sphereCrossSphere_cl(Sphere* a, Sphere* b, f32* overlap) {
    f32 distance;
    return func_800DF4CC_jp(a, b, overlap, &distance);
}

s32 func_800DF4CC_jp(Sphere* a, Sphere* b, f32* overlap, f32* distance) {
    f32 dx = (f32)a->center.x - (f32)b->center.x;
    f32 dy = (f32)a->center.y - (f32)b->center.y;
    f32 dz = (f32)a->center.z - (f32)b->center.z;
    *distance = sqrt(dx * dx + dy * dy + dz * dz);
    *overlap = (f32)a->radius + (f32)b->radius - *distance;
    if (*overlap > 0.008f) {
        return 1;
    }
    *overlap = 0.0f;
    return 0;
}

s32 Math3D_sphereVsPipe_cl(Sphere* a, Pipe* b, f32* overlap) {
    f32 distance;
    return func_800DF5C4_jp(a, b, overlap, &distance);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/func_800DF5C4_jp.s")

s32 Math3D_pipeVsPipe_cl(Pipe* a, Pipe* b, f32* overlap) {
    f32 distance;
    return Math3D_pipeVsPipe_cl_cc(a, b, overlap, &distance);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/sys_math3d/Math3D_pipeVsPipe_cl_cc.s")

/* Triangle and plane view are contiguous in the native layout. */
#define PLANE_OF(t) ((Math3DPlaneData*)&(t)->normal)
#define VERT(t, i) (&(t)->triangle.vertices[i])

#define EDGE_TEST(t, p, q, out)                         \
    func_800DDA48_jp(                                  \
        VERT(t, 0), VERT(t, 1), VERT(t, 2),            \
        (t)->normal.x, (t)->normal.y, (t)->normal.z,   \
        (t)->originDistance, (p), (q), (out), FALSE)

s32 func_800DF924_jp(Triangle3* a, Triangle3* b, xyz_t* out) {
    f32 d0;
    f32 d1;
    f32 d2;

    d0 = func_800DC2A8_jp(PLANE_OF(a), VERT(b, 0));
    d1 = func_800DC2A8_jp(PLANE_OF(a), VERT(b, 1));
    d2 = func_800DC2A8_jp(PLANE_OF(a), VERT(b, 2));

    if ((d0 > 0.0f && d1 > 0.0f && d2 > 0.0f) ||
        (d0 < 0.0f && d1 < 0.0f && d2 < 0.0f)) {
        return FALSE;
    }

    d0 = func_800DC2A8_jp(PLANE_OF(b), VERT(a, 0));
    d1 = func_800DC2A8_jp(PLANE_OF(b), VERT(a, 1));
    d2 = func_800DC2A8_jp(PLANE_OF(b), VERT(a, 2));

    if ((d0 > 0.0f && d1 > 0.0f && d2 > 0.0f) ||
        (d0 < 0.0f && d1 < 0.0f && d2 < 0.0f)) {
        return FALSE;
    }

    if (EDGE_TEST(b, VERT(a, 0), VERT(a, 1), out)) {
        return TRUE;
    }

    if (EDGE_TEST(b, VERT(a, 1), VERT(a, 2), out)) {
        return TRUE;
    }

    if (EDGE_TEST(b, VERT(a, 2), VERT(a, 0), out)) {
        return TRUE;
    }

    if (EDGE_TEST(a, VERT(b, 0), VERT(b, 1), out) == TRUE) {
        return TRUE;
    }

    if (EDGE_TEST(a, VERT(b, 1), VERT(b, 2), out) == TRUE) {
        return TRUE;
    }

    if (EDGE_TEST(a, VERT(b, 2), VERT(b, 0), out) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

#undef EDGE_TEST
#undef VERT
#undef PLANE_OF

// Test a point against the sphere's projected XZ disk.
s32 func_800DFCA4_jp(Sphere* sphere, f32 x, f32 z) {
    f32 dx = (f32)sphere->center.x - x;
    f32 dz = (f32)sphere->center.z - z;
    f32 radius = sphere->radius;
    if (dx * dx + dz * dz <= radius * radius) {
        return 1;
    }
    return 0;
}

// Test a point against the sphere's projected XY disk.
s32 func_800DFD10_jp(Sphere* sphere, f32 x, f32 y) {
    f32 dx = (f32)sphere->center.x - x;
    f32 dy = (f32)sphere->center.y - y;
    f32 radius = sphere->radius;
    if (dx * dx + dy * dy <= radius * radius) {
        return 1;
    }
    return 0;
}

// Test a point against the sphere's projected YZ disk.
s32 func_800DFD7C_jp(Sphere* sphere, f32 y, f32 z) {
    f32 dy = (f32)sphere->center.y - y;
    f32 dz = (f32)sphere->center.z - z;
    f32 radius = sphere->radius;
    if (dy * dy + dz * dz <= radius * radius) {
        return 1;
    }
    return 0;
}

void sMath_RotateY(xyz_t* pos, f32 rad) {
    xyz_t p;
    f32 c = cosf_table(rad);
    f32 s = sinf_table(rad);
    p = *pos;
    pos->x = p.x * c + p.z * s;
    pos->z = -p.x * s + p.z * c;
}

void sMath_RotateX(xyz_t* pos, f32 rad) {
    xyz_t p;
    f32 c = cosf_table(rad);
    f32 s = sinf_table(rad);
    p = *pos;
    pos->y = p.y * c - p.z * s;
    pos->z = p.y * s + p.z * c;
}

void sMath_RotateZ(xyz_t* pos, f32 rad) {
    xyz_t p;
    f32 c = cosf_table(rad);
    f32 s = sinf_table(rad);
    p = *pos;
    pos->x = p.x * c - p.y * s;
    pos->y = p.x * s + p.y * c;
}
