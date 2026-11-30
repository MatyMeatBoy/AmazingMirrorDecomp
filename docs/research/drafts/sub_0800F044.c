// TODO(match): NONMATCHING research draft for sub_0800F044; not default game code.
// Default builds keep asm/sub_0800F044.s. Against EU, 714 of 1741 normalized
// disassembly lines still differ (register allocation/spill slots, frame 0x34
// versus 0x3C); control flow and call order follow the reference.
// TODO(layout): unk1C..unk2B are treated as one 5x5 byte grid (row stride 5,
// centre [2][2] at 0x28) through GRID(); the header still declares three
// separate arrays, so the cast view indexes past unk1C's declared extent.
// Provenance: sh1ftmaker 60bb564a (original draft), MatyMeatBoy (defined
// storage + CFG subobject repair), grid/inline-bounds reshape in this revision.
#include "code_0800ECAC.h"
#include "kirby.h"
#include "functions.h"
#include "object_collision.h"
#include "constants/kirby.h"

/* The 0x1C..0x34 bytes form a 5x5 terrain grid centred on Kirby. */
#define GRID(a) ((u8 (*)[5])(a)->unk1C)

void sub_0800F044(struct Unk_02038590 *a1) {
    struct Kirby *kirby = a1->unk40;
    struct LevelInfo *li = a1->unk14;
    s16 array[4] = {
        li->unk_S32Vec2_6C.x >> 12, li->unk_S32Vec2_6C.y >> 12,
        li->unk_S32Vec2_74.x >> 12, li->unk_S32Vec2_74.y >> 12,
    };
    u16 kirbyCellX;
    u16 kirbyCellY;
    u8 *r5;
    u8 *q;
    bool32 onSlope;
    struct Object **objs;
    u16 kirbyPixelX, kirbyPixelY;

    kirbyCellX = kirby->base.x >> 12;
    kirbyCellY = kirby->base.y >> 12;
    onSlope = FALSE;
    GRID(a1)[2][2] = 0;
    switch (gCollisionAttributes[sub_080024F0(a1->unk14, kirbyCellX, kirbyCellY)] & 0xF0000000) {
    case 0x20000000:
    case 0x30000000:
    case 0x40000000:
    case 0x60000000:
        onSlope = TRUE;
        break;
    }
    r5 = GRID(a1)[2];
    if ((u16)array[0] >= (kirbyCellX - 1) || (kirbyCellX - 1) >= (u16)array[2])
        r5[1] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[1] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + -1), kirbyCellY)];

        if (attr & 0x2000)
            r5[1] = 1;
        else if (attr & 0x200) {
            if (onSlope)
                r5[1] = 0;
            else if (attr & 0x1000)
                r5[1] = 3;
            else
                r5[1] = 2;
        } else if (attr & 0x400) {
            r5[1] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[1] = 0;
        }
    }
    if ((u16)array[0] >= kirbyCellX - 2 || kirbyCellX - 2 >= (u16)array[2])
        r5[0] = 0xFF;
    else if (GRID(a1)[2][1])
        r5[0] = GRID(a1)[2][1];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + -2), kirbyCellY)];

        if (attr & 0x2000)
            r5[0] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                r5[0] = 3;
            else
                r5[0] = 2;
        } else if (attr & 0x400) {
            r5[0] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0] = 0;
        }
    }
    if ((u16)array[0] >= (kirbyCellX + 1) || (kirbyCellX + 1) >= (u16)array[2])
        r5[3] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[3] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + 1), kirbyCellY)];

        if (attr & 0x2000)
            r5[3] = 1;
        else if (attr & 0x200) {
            if (onSlope)
                r5[3] = 0;
            else if (attr & 0x1000)
                r5[3] = 3;
            else
                r5[3] = 2;
        } else if (attr & 0x400) {
            r5[3] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[3] = 0;
        }
    }
    q = GRID(a1)[2];
    if ((u16)array[0] >= kirbyCellX + 2 || kirbyCellX + 2 >= (u16)array[2])
        q[4] = 0xFF;
    else if (GRID(a1)[2][3])
        q[4] = GRID(a1)[2][3];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + 2), kirbyCellY)];

        if (attr & 0x2000)
            q[4] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                q[4] = 3;
            else
                q[4] = 2;
        } else if (attr & 0x400) {
            q[4] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[4] = 0;
        }
    }
    r5 = GRID(a1)[0];
    if ((u16)array[1] >= (kirbyCellY - 1) || (kirbyCellY - 1) >= (u16)array[3])
        r5[7] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[7] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16)(kirbyCellY + -1))];

        if (attr & 0x2000)
            r5[7] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                r5[7] = 3;
            else
                r5[7] = 2;
        } else if (attr & 0x400) {
            r5[7] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[7] = 0;
        }
    }
    if ((u16)array[1] >= kirbyCellY - 2 || kirbyCellY - 2 >= (u16)array[3])
        r5[2] = 0xFF;
    else if (GRID(a1)[1][2])
        r5[2] = GRID(a1)[1][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16)(kirbyCellY + -2))];

        if (attr & 0x2000)
            r5[2] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                r5[2] = 3;
            else
                r5[2] = 2;
        } else if (attr & 0x400) {
            r5[2] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[2] = 0;
        }
    }
    if ((u16)array[1] >= (kirbyCellY + 1) || (kirbyCellY + 1) >= (u16)array[3])
        r5[0x11] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[0x11] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16)(kirbyCellY + 1))];

        if (attr & 0x2000)
            r5[0x11] = 1;
        else if (attr & 0x20C) {
            if (attr & 0x1000)
                r5[0x11] = 3;
            else
                r5[0x11] = 2;
        } else if (attr & 0x400) {
            r5[0x11] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0x11] = 0;
        }
    }
    if ((u16)array[1] >= kirbyCellY + 2 || kirbyCellY + 2 >= (u16)array[3])
        r5[0x16] = 0xFF;
    else if (GRID(a1)[3][2])
        r5[0x16] = GRID(a1)[3][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16)(kirbyCellY + 2))];

        if (attr & 0x2000)
            r5[0x16] = 1;
        else if (attr & 0x20C) {
            if (attr & 0x1000)
                r5[0x16] = 3;
            else
                r5[0x16] = 2;
        } else if (attr & 0x400) {
            r5[0x16] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0x16] = 0;
        }
    }
    if ((u16)array[0] >= (kirbyCellX - 1) || (kirbyCellX - 1) >= (u16)array[2]
        || (u16)array[1] >= (kirbyCellY - 1) || (kirbyCellY - 1) >= (u16)array[3])
        r5[0x6] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[0x6] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + -1), (u16)(kirbyCellY + -1))];

        if (attr & 0x2000)
            r5[0x6] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                r5[0x6] = 3;
            else
                r5[0x6] = 2;
        } else if (attr & 0x400) {
            r5[0x6] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0x6] = 0;
        }
    }
    if ((u16)array[0] >= (kirbyCellX + 1) || (kirbyCellX + 1) >= (u16)array[2]
        || (u16)array[1] >= (kirbyCellY - 1) || (kirbyCellY - 1) >= (u16)array[3])
        r5[8] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[8] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + 1), (u16)(kirbyCellY + -1))];

        if (attr & 0x2000)
            r5[8] = 1;
        else if (attr & 0x200) {
            if (attr & 0x1000)
                r5[8] = 3;
            else
                r5[8] = 2;
        } else if (attr & 0x400) {
            r5[8] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[8] = 0;
        }
    }
    if ((u16)array[0] >= (kirbyCellX + 1) || (kirbyCellX + 1) >= (u16)array[2]
        || (u16)array[1] >= (kirbyCellY + 1) || (kirbyCellY + 1) >= (u16)array[3])
        r5[0x12] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[0x12] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + 1), (u16)(kirbyCellY + 1))];

        if (attr & 0x2000)
            r5[0x12] = 1;
        else if (attr & 0x20C) {
            if (attr & 0x1000)
                r5[0x12] = 3;
            else
                r5[0x12] = 2;
        } else if (attr & 0x400) {
            r5[0x12] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0x12] = 0;
        }
    }
    if ((u16)array[0] >= (kirbyCellX - 1) || (kirbyCellX - 1) >= (u16)array[2]
        || (u16)array[1] >= (kirbyCellY + 1) || (kirbyCellY + 1) >= (u16)array[3])
        r5[0x10] = 0xFF;
    else if (GRID(a1)[2][2])
        r5[0x10] = GRID(a1)[2][2];
    else {
        u32 attr = gCollisionAttributes[sub_080024F0(li, (u16)(kirbyCellX + -1), (u16)(kirbyCellY + 1))];

        if (attr & 0x2000)
            r5[0x10] = 1;
        else if (attr & 0x20C) {
            if (attr & 0x1000)
                r5[0x10] = 3;
            else
                r5[0x10] = 2;
        } else if (attr & 0x400) {
            r5[0x10] = kirby->ability != KIRBY_ABILITY_MINI ? 2 : 0;
        } else {
            r5[0x10] = 0;
        }
    }
    objs = GetRoomSolidCollisionList(&kirby->base);
    kirbyPixelX = kirby->base.x >> 8;
    kirbyPixelY = kirby->base.y >> 8;
    if (kirby->base.yspeed > 0) {
        if (kirby->base.flags & 1) {
            if (*objs != NULL) {
                do {
                    s16 rx = (*objs)->base.x >> 8;
                    s16 ry = (*objs)->base.y >> 8;
                    array[0] = (*objs)->base.unk3C + rx;
                    array[1] = (*objs)->base.unk3D + ry;
                    array[2] = (*objs)->base.unk3E + rx;
                    array[3] = (*objs)->base.unk3F + ry;
                    if (array[0] <= (s16)kirbyPixelX && array[2] >= kirbyPixelX) {
                        if (!r5[7]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x10 && array[3] >= (s16)kirbyPixelY - 0x10)
                                r5[7] = 2;
                        } else if (!r5[2]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x20 && array[3] >= (s16)kirbyPixelY - 0x20)
                                r5[2] = 2;
                        }
                    }
                    if (array[1] <= (s16)kirbyPixelY && array[3] >= (s16)kirbyPixelY) {
                        if (!r5[11]) {
                            if (array[0] <= (s16)(kirbyPixelX - 0x10) && array[2] >= (s16)(kirbyPixelX - 0x10))
                                r5[11] = 2;
                        } else if (!r5[10]) {
                            if (array[0] <= (s16)(kirbyPixelX - 0x20) && array[2] >= (s16)(kirbyPixelX - 0x20))
                                r5[10] = 2;
                        }
                    }
                    if (!r5[6]) {
                        u16 zz = kirbyPixelY - 0x10;

                        if (array[0] <= (s16)(kirbyPixelX - 0x10) && array[2] >= (s16)(kirbyPixelX - 0x10)
                            && array[1] <= (s16)zz && array[3] >= (s16)zz)
                            r5[6] = 2;
                    }
                    objs++;
                } while (*objs != NULL);
            }
        } else {
            if (*objs != NULL) {
                do {
                    s16 rx = (*objs)->base.x >> 8;
                    s16 ry = (*objs)->base.y >> 8;
                    array[0] = (*objs)->base.unk3C + rx;
                    array[1] = (*objs)->base.unk3D + ry;
                    array[2] = (*objs)->base.unk3E + rx;
                    array[3] = (*objs)->base.unk3F + ry;
                    if (array[0] <= (s16)kirbyPixelX && array[2] >= kirbyPixelX) {
                        if (!r5[7]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x10 && array[3] >= (s16)kirbyPixelY - 0x10)
                                r5[7] = 2;
                        } else if (!r5[2]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x20 && array[3] >= (s16)kirbyPixelY - 0x20)
                                r5[2] = 2;
                        }
                    }
                    if (array[1] <= (s16)kirbyPixelY && array[3] >= (s16)kirbyPixelY) {
                        if (!r5[13]) {
                            if (array[0] <= (s16)(kirbyPixelX + 0x10) && array[2] >= (s16)(kirbyPixelX + 0x10))
                                r5[13] = 2;
                        } else if (!r5[14]) {
                            if (array[0] <= (s16)(kirbyPixelX + 0x20) && array[2] >= (s16)(kirbyPixelX + 0x20))
                                r5[14] = 2;
                        }
                    }
                    if (!r5[8]) {
                        u16 zz = kirbyPixelY - 0x10;

                        if (array[0] <= (s16)(kirbyPixelX + 0x10) && array[2] >= (s16)(kirbyPixelX + 0x10)
                            && array[1] <= (s16)zz && array[3] >= (s16)zz)
                            r5[8] = 2;
                    }
                    objs++;
                } while (*objs != NULL);
            }
        }
    } else {
        if (kirby->base.flags & 1) {
            if (*objs != NULL) {
                do {
                    s16 rx = (*objs)->base.x >> 8;
                    s16 ry = (*objs)->base.y >> 8;
                    array[0] = (*objs)->base.unk3C + rx;
                    array[1] = (*objs)->base.unk3D + ry;
                    array[2] = (*objs)->base.unk3E + rx;
                    array[3] = (*objs)->base.unk3F + ry;
                    if (array[0] <= (s16)kirbyPixelX && array[2] >= kirbyPixelX) {
                        if (!r5[7]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x10 && array[3] >= (s16)kirbyPixelY - 0x10)
                                r5[7] = 2;
                        } else if (!r5[2]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x20 && array[3] >= (s16)kirbyPixelY - 0x20)
                                r5[2] = 2;
                        }
                    }
                    if (array[1] <= (s16)kirbyPixelY && array[3] >= (s16)kirbyPixelY) {
                        if (!r5[11]) {
                            if (array[0] <= (s16)(kirbyPixelX - 0x10) && array[2] >= (s16)(kirbyPixelX - 0x10))
                                r5[11] = 2;
                        } else if (!r5[10]) {
                            if (array[0] <= (s16)(kirbyPixelX - 0x20) && array[2] >= (s16)(kirbyPixelX - 0x20))
                                r5[10] = 2;
                        }
                    }
                    if (!r5[16]) {
                        u16 zz = kirbyPixelY + 0x10;

                        if (array[0] <= (s16)(kirbyPixelX - 0x10) && array[2] >= (s16)(kirbyPixelX - 0x10)
                            && array[1] <= (s16)zz && array[3] >= (s16)zz)
                            r5[16] = 2;
                    }
                    objs++;
                } while (*objs != NULL);
            }
        } else {
            if (*objs != NULL) {
                do {
                    s16 rx = (*objs)->base.x >> 8;
                    s16 ry = (*objs)->base.y >> 8;
                    array[0] = (*objs)->base.unk3C + rx;
                    array[1] = (*objs)->base.unk3D + ry;
                    array[2] = (*objs)->base.unk3E + rx;
                    array[3] = (*objs)->base.unk3F + ry;
                    if (array[0] <= (s16)kirbyPixelX && array[2] >= kirbyPixelX) {
                        if (!r5[7]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x10 && array[3] >= (s16)kirbyPixelY - 0x10)
                                r5[7] = 2;
                        } else if (!r5[2]) {
                            if (array[1] <= (s16)kirbyPixelY - 0x20 && array[3] >= (s16)kirbyPixelY - 0x20)
                                r5[2] = 2;
                        }
                    }
                    if (array[1] <= (s16)kirbyPixelY && array[3] >= (s16)kirbyPixelY) {
                        if (!r5[13]) {
                            if (array[0] <= (s16)(kirbyPixelX + 0x10) && array[2] >= (s16)(kirbyPixelX + 0x10))
                                r5[13] = 2;
                        } else if (!r5[14]) {
                            if (array[0] <= (s16)(kirbyPixelX + 0x20) && array[2] >= (s16)(kirbyPixelX + 0x20))
                                r5[14] = 2;
                        }
                    }
                    if (!r5[18]) {
                        u16 zz = kirbyPixelY + 0x10;

                        if (array[0] <= (s16)(kirbyPixelX + 0x10) && array[2] >= (s16)(kirbyPixelX + 0x10)
                            && array[1] <= (s16)zz && array[3] >= (s16)zz)
                            r5[18] = 2;
                    }
                    objs++;
                } while (*objs != NULL);
            }
        }
    }
}
