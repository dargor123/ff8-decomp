#include "common.h"
#include "psxsdk/libgte.h"
#include "world/we_object10.h"
#include "world/we_object11.h"

#define LOOKUP_TARGET_BUFFER_COUNT 2

enum {
    UNK_800C239C_15 = 15,
    UNK_800C239C_19 = 19,
    UNK_800C239C_20 = 20,
    UNK_800C239C_21 = 21,
    UNK_800C239C_22 = 22,
    UNK_800C239C_25 = 25,
    UNK_800C239C_26 = 26,
    UNK_800C239C_28 = 28,
    UNK_800C239C_29 = 29,
};

extern MATRIX D_800C5DB8;
extern MATRIX D_800C5DD8;
extern ModelInstance *D_800DD8F8[];
extern s32 D_800DDB80[];
extern Model *D_800E1D58[];
extern s16 D_800E1E58[];

static void func_800BFD10(s32 *ot, s32 unused, ModelInstance **inst);
static s32 func_800C02D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_800C0224(s32 idx, VECTOR *arg1, s32 arg2);
static s32 func_800C0CA4(s32 idx, s32 arg1, Model *model);
static s32 *func_800C1718(s32 idx, Model *model, ModelInstance *inst);
static u8 *func_800C22B0(s32 idx, u32 arg1);
static void func_800C3278(s32 *arg0, MATRIX *m);
static void func_800C3674(SVECTOR *arg0, s32 *arg1, s16 *arg2, s32 arg3);
static void func_800C3714(POLY_FT3 *arg0, ModelTriangle *arg1, s32 *arg2, s32 arg3);
static void func_800C3918(POLY_FT4 *arg0, ModelQuad *arg1, s32 *arg2, s32 arg3);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BF80C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFBFC);

void func_800BFCC0(s32 *ot, MATRIX *m) {
    s32 i;
    for (i = 0; i < 32; i++) {
        D_800DD8F8[i] = D_800DDB00[i];
    }
    func_800C3278(&ot[1], m);
}

static void func_800BFD10(s32 *ot, s32 unused, ModelInstance **inst) {
    s32 i;
    s32 j;
    s32 k;
    u16 tri;
    u16 quad;
    POLY_G4 *polysG4_1;
    POLY_FT3 *polysFt3_1;
    POLY_G4 *polysG4_2;
    POLY_FT3 *polysFt3_2;
    POLY_FT4 *polysFt4_2;

    tri = 0;
    quad = 0;
    for (i = 0; i < (*inst)->model->drawGroupCount; i++) {
        k = 0;
        for (
            j = (*inst)->model->drawGroups[i].firstSkinObjectIndex;
            j < (*inst)->model->drawGroups[i].firstSkinObjectIndex + (*inst)->model->drawGroups[i].skinObjectCount;
            j++
        ) {
            SetRotMatrix(&(*inst)->bones[(*inst)->model->skinObjects[j].boneId].transform);
            SetTransMatrix(&(*inst)->bones[(*inst)->model->skinObjects[j].boneId].transform);
            func_800C3674(
                &(*inst)->model->vertices[(*inst)->model->skinObjects[j].firstVertexIndex],
                &D_800DDB80[k],
                &D_800E1E58[k],
                (*inst)->model->skinObjects[j].vertexCount
            );
            k += (*inst)->model->skinObjects[j].vertexCount;
        }

        polysG4_1 = (void *)(*inst)->prims + (*inst)->model->g3Count * sizeof(POLY_G3);
        polysFt3_1 = (void *)polysG4_1 + (*inst)->model->g4Count * sizeof(POLY_G4);

        func_800C3714(
            &polysFt3_1[tri],
            &(*inst)->model->triangles[tri],
            &ot[1],
            (*inst)->model->drawGroups[i].triangleCount
        );

        tri += (*inst)->model->drawGroups[i].triangleCount;

        polysG4_2 = (void *)(*inst)->prims + (*inst)->model->g3Count * sizeof(POLY_G3);
        polysFt3_2 = (void *)polysG4_2 + (*inst)->model->g4Count * sizeof(POLY_G4);
        polysFt4_2 = (void *)polysFt3_2 + (*inst)->model->triangleCount * sizeof(POLY_FT3);

        func_800C3918(
            &polysFt4_2[quad],
            &(*inst)->model->quads[quad],
            &ot[1],
            (*inst)->model->drawGroups[i].quadCount
        );

        quad += (*inst)->model->drawGroups[i].quadCount;
    }
}

void func_800BFFEC(void) {
    s32 i;
    for (i = 0; i < 64; i++) {
        D_800E1D58[i] = NULL;
    }
    for (i = 0; i < 32; i++) {
        D_800DDB00[i] = NULL;
    }
    SetFarColor(0, 60, 120);
    SetFogFar(2048, 512);
    SetFogNear(512, 512);
    SetColorMatrix(&D_800C5DB8);
    SetLightMatrix(&D_800C5DD8);
}

void func_800C0084(s32 idx, SVECTOR *arg1, s32 arg2) {
    ModelInstance *slot;
    switch (arg2) {
    case 0:
        D_800DDB00[idx]->unk10 = *arg1;
        slot = D_800DDB00[idx];
        break;
    case 1:
        D_800DDB00[idx]->unk10.vx += arg1->vx;
        D_800DDB00[idx]->unk10.vy += arg1->vy;
        D_800DDB00[idx]->unk10.vz += arg1->vz;
        slot = D_800DDB00[idx];
        break;
    default:
        return;
    }
    slot->renderFlags &= ~(ENTITY_RENDER_FLAG_8 | ENTITY_RENDER_FLAG_10);
}

void func_800C0154(s32 idx, SVECTOR *arg1, s32 arg2) {
    ModelInstance *slot;
    switch (arg2) {
    case 0:
        D_800DDB00[idx]->unk18 = *arg1;
        slot = D_800DDB00[idx];
        break;
    case 1:
        D_800DDB00[idx]->unk18.vx += arg1->vx;
        D_800DDB00[idx]->unk18.vy += arg1->vy;
        D_800DDB00[idx]->unk18.vz += arg1->vz;
        slot = D_800DDB00[idx];
        break;
    default:
        return;
    }
    slot->renderFlags &= ~(ENTITY_RENDER_FLAG_8 | ENTITY_RENDER_FLAG_10);
}

static void func_800C0224(s32 idx, VECTOR *arg1, s32 arg2) {
    ModelInstance *slot;
    switch (arg2) {
    case 0:
        slot = D_800DDB00[idx];
        slot->unk20 = *arg1;
        break;
    case 1:
        D_800DDB00[idx]->unk20.vx += arg1->vx;
        D_800DDB00[idx]->unk20.vy += arg1->vy;
        D_800DDB00[idx]->unk20.vz += arg1->vz;
        break;
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C02D8);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0CA4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0D00);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C1718);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C22B0);

void func_800C239C(s32 arg0, s32 arg1, void *arg2, s32 unused) {
    s32 i;
    s32 j;
    void *packet;
    POLY_FT4 *ft4;
    CVECTOR color;

    if (D_800DDB00[arg0]->model == NO_MODEL) {
        return;
    }

    switch (arg1) {
    case UNK_800C239C_19: {
        SVECTOR *vec = arg2;

        D_800DDB00[arg0]->renderFlags |= ENTITY_RENDER_FLAG_2;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->headBone + 1].rotation = *vec;
        break;
    }
    case UNK_800C239C_28: {
        SVECTOR *vec = arg2;

        D_800DDB00[arg0]->renderFlags |= ENTITY_RENDER_FLAG_2;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->headBone + 1].rotation = *vec;
        break;
    }
    case UNK_800C239C_20:
    case UNK_800C239C_29: {
        SVECTOR *vec = arg2;

        D_800DDB00[arg0]->renderFlags |= ENTITY_RENDER_FLAG_4;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->bodyBone + 1].rotation = *vec;
        break;
    }
    case UNK_800C239C_25: {
        SVECTOR *vec = arg2;

        D_800DDB00[arg0]->renderFlags |= ENTITY_RENDER_FLAG_2;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->headBone + 1].rotation.vx += vec->vx;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->headBone + 1].rotation.vy += vec->vy;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->headBone + 1].rotation.vz += vec->vz;
        break;
    }
    case UNK_800C239C_26: {
        SVECTOR *vec = arg2;

        D_800DDB00[arg0]->renderFlags |= ENTITY_RENDER_FLAG_4;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->bodyBone + 1].rotation.vx = vec->vx;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->bodyBone + 1].rotation.vy = vec->vy;
        D_800DDB00[arg0]->bones[D_800DDB00[arg0]->bodyBone + 1].rotation.vz = vec->vz;
        break;
    }
    case UNK_800C239C_21:
        D_800DDB00[arg0]->renderFlags &= ~ENTITY_RENDER_FLAG_2;
        break;
    case UNK_800C239C_22:
        D_800DDB00[arg0]->renderFlags &= ~ENTITY_RENDER_FLAG_4;
        break;
    case UNK_800C239C_15:
        for (i = 0; i < LOOKUP_TARGET_BUFFER_COUNT; i++) {
            packet = D_800DDB00[arg0]->primBuffers[i];
            for (j = 0; j < D_800DDB00[arg0]->model->g3Count; j++) {
                POLY_G3 *poly = packet;

                SetSemiTrans(poly, (s32)arg2);
                packet = &poly[1];
            }
            for (j = 0; j < D_800DDB00[arg0]->model->g4Count; j++) {
                POLY_G4 *poly = packet;

                SetSemiTrans(poly, (s32)arg2);
                packet = &poly[1];
            }
            for (j = 0; j < D_800DDB00[arg0]->model->triangleCount; j++) {
                POLY_FT3 *poly = packet;

                SetSemiTrans(poly, (s32)arg2);
                packet = &poly[1];
            }
            ft4 = packet;
            for (j = 0; j < D_800DDB00[arg0]->model->quadCount; j++) {
                SetSemiTrans(&ft4[j], (s32)arg2);
            }
        }
        break;
    case UNK_800C239C_16: {
        CVECTOR *rgb = arg2;

        color.r = rgb->r;
        color.g = rgb->g;
        color.b = rgb->b;
        for (i = 0; i < LOOKUP_TARGET_BUFFER_COUNT; i++) {
            packet = D_800DDB00[arg0]->primBuffers[i];
            for (j = 0; j < D_800DDB00[arg0]->model->g3Count; j++) {
                POLY_G3 *poly = packet;

                setRGB0(poly, color.r, color.g, color.b);
                setRGB1(poly, color.r, color.g, color.b);
                setRGB2(poly, color.r, color.g, color.b);
                packet = &poly[1];
            }
            for (j = 0; j < D_800DDB00[arg0]->model->g4Count; j++) {
                POLY_G4 *poly = packet;

                setRGB0(poly, color.r, color.g, color.b);
                setRGB1(poly, color.r, color.g, color.b);
                setRGB2(poly, color.r, color.g, color.b);
                packet = &poly[1];
            }
            for (j = 0; j < D_800DDB00[arg0]->model->triangleCount; j++) {
                POLY_FT3 *poly = packet;

                setRGB0(poly, color.r, color.g, color.b);
                packet = &poly[1];
            }
            for (j = 0; j < D_800DDB00[arg0]->model->quadCount; j++) {
                POLY_FT4 *poly = packet;

                setRGB0(poly, color.r, color.g, color.b);
                packet = &poly[1];
            }
        }
        break;
    }
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2B04);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2C00);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3B74);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3CE4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3DB0);
