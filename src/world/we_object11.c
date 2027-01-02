#include "common.h"
#include "psxsdk/libgpu.h"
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

static s32 func_800C0CA4(s32 idx, s32 arg1, Model *model) {
    if (D_800E1D58[idx] != NULL) {
        return 0;
    }
    D_800E1D58[idx] = model;
    model->unk44 = 0;
    return func_800C02D8(arg1, 17, idx, idx);
}

void *func_800C0D00(s32 arg0, s32 arg1, ModelInstance *inst) {
    ModelInstance **pInst;
    ModelInstance **pLkp2;
    void *addr;
    void *addr2;
    s32 val1;
    s32 val2;
    s32 i;
    s32 j;
    POLY_G3 *polyG3;
    POLY_G4 *polyG4;
    POLY_FT3 *polyFt3;
    POLY_FT4 *polyFt4;

    if (D_800DDB00[arg0] != NULL) {
        return NULL;
    }

    pInst = &D_800DDB00[arg0];
    *pInst = inst;
    (*pInst)->model = D_800E1D58[arg1];
    (*pInst)->renderFlags = 0;
    (*pInst)->animFlags = 0;
    (*pInst)->unk61 = 0xFF;
    (*pInst)->heightOffset = 0;
    (*pInst)->headBone = 0;
    (*pInst)->bodyBone = 0;
    (*pInst)->cachedAnimationStart = NO_ANIMATION_START;
    (*pInst)->cachedPhase = 0xFFFF;
    (*pInst)->bones = &(*pInst)->subBuffer;
    FastMemCpy((*pInst)->bones, (*pInst)->model->boneTemplate, (*pInst)->model->boneCount * 0x40 + 0x40);
    (*pInst)->animationCount = D_800E1D58[arg1]->animationCount;
    (*pInst)->animationTable = D_800E1D58[arg1]->animationTable;
    (*pInst)->animationStart = D_800E1D58[arg1]->animations;
    (*pInst)->bones->rotation.vx = 0;
    (*pInst)->bones->rotation.vy = 0;
    (*pInst)->bones->rotation.vz = 0x400;
    (*pInst)->bones->boneVector.vx = 0;
    (*pInst)->bones->boneVector.vy = 0;
    (*pInst)->bones->boneVector.vz = 0;
    addr2 = (void *)&(*pInst)->bones[(*pInst)->model->boneCount + 2];
    (*pInst)->primOrderIndices = addr2;

    pLkp2 = pInst;
    for (j = 0; j < D_800E1D58[arg1]->g3Count + D_800E1D58[arg1]->g4Count + D_800E1D58[arg1]->triangleCount + D_800E1D58[arg1]->quadCount; j++) {
        (*pLkp2)->primOrderIndices[0] = 0;
    }

    addr2 += (D_800E1D58[arg1]->g3Count + D_800E1D58[arg1]->g4Count + D_800E1D58[arg1]->triangleCount + D_800E1D58[arg1]->quadCount) * 2;
    val2 = (s32)addr2 & 3;
    if (val2 != 0) {
        val1 = (s32)addr2 + 4;
        addr2 = (void *)val1 - val2;
    }
    D_800DDB00[arg0]->animationLength = D_800DDB00[arg0]->animationTable[0] * 0x10;
    D_800DDB00[arg0]->posesPerFrame = D_800DDB00[arg0]->animationTable[1];
    D_800DDB00[arg0]->animations = D_800DDB00[arg0]->animationStart;
    D_800DDB00[arg0]->prims = addr2;
    addr = addr2;

    for (i = 0; i < 2; i++) {
        D_800DDB00[arg0]->primBuffers[i] = addr;

        polyG3 = addr;
        for (j = 0; j < D_800E1D58[arg1]->g3Count; polyG3++, j++) {
            func_8004D684(polyG3);
            setRGB0(polyG3,
                    D_800E1D58[arg1]->unk04[j].unkC.r,
                    D_800E1D58[arg1]->unk04[j].unkC.g,
                    D_800E1D58[arg1]->unk04[j].unkC.b);
            setRGB1(polyG3,
                    D_800E1D58[arg1]->unk04[j].unk10.r,
                    D_800E1D58[arg1]->unk04[j].unk10.g,
                    D_800E1D58[arg1]->unk04[j].unk10.b);
            setRGB2(polyG3,
                    D_800E1D58[arg1]->unk04[j].unk14.r,
                    D_800E1D58[arg1]->unk04[j].unk14.g,
                    D_800E1D58[arg1]->unk04[j].unk14.b);
        }

        polyG4 = (POLY_G4 *)polyG3;
        for (j = 0; j < D_800E1D58[arg1]->g4Count; polyG4++, j++) {
            func_8004D6C4(polyG4);
            setRGB0(polyG4,
                    D_800E1D58[arg1]->unk08[j].unk10.r,
                    D_800E1D58[arg1]->unk08[j].unk10.g,
                    D_800E1D58[arg1]->unk08[j].unk10.b);
            setRGB1(polyG4,
                    D_800E1D58[arg1]->unk08[j].unk14.r,
                    D_800E1D58[arg1]->unk08[j].unk14.g,
                    D_800E1D58[arg1]->unk08[j].unk14.b);
            setRGB2(polyG4,
                    D_800E1D58[arg1]->unk08[j].unk18.r,
                    D_800E1D58[arg1]->unk08[j].unk18.g,
                    D_800E1D58[arg1]->unk08[j].unk18.b);
            setRGB3(polyG4,
                    D_800E1D58[arg1]->unk08[j].unk1C.r,
                    D_800E1D58[arg1]->unk08[j].unk1C.g,
                    D_800E1D58[arg1]->unk08[j].unk1C.b);
        }

        addr = polyG4;
        polyFt3 = addr;
        for (j = 0; j < D_800E1D58[arg1]->triangleCount; polyFt3++, j++) {
            func_8004D664(addr);
            setRGB0(polyFt3,
                    D_800E1D58[arg1]->triangles[j].unk10.r,
                    D_800E1D58[arg1]->triangles[j].unk10.g,
                    D_800E1D58[arg1]->triangles[j].unk10.b);
            polyFt3->pad1 = D_800E1D58[arg1]->triangles[j].unk10.cd;
            polyFt3->tpage = D_800E1D58[arg1]->triangles[j].unkE;
            polyFt3->clut = D_800E1D58[arg1]->triangles[j].unkC;
            *(s16 *)&polyFt3->u0 = D_800E1D58[arg1]->triangles[j].unk6;
            *(s16 *)&polyFt3->u1 = D_800E1D58[arg1]->triangles[j].unk8;
            *(s16 *)&polyFt3->u2 = D_800E1D58[arg1]->triangles[j].unkA;
            addr += sizeof(POLY_FT3);
        }

        polyFt4 = addr;
        for (j = 0; j < D_800E1D58[arg1]->quadCount; polyFt4++, j++) {
            func_8004D6A4(addr);
            setRGB0(polyFt4,
                    D_800E1D58[arg1]->quads[j].unk14.r,
                    D_800E1D58[arg1]->quads[j].unk14.g,
                    D_800E1D58[arg1]->quads[j].unk14.b);
            polyFt4->pad1 = D_800E1D58[arg1]->quads[j].unk14.cd;
            polyFt4->tpage = D_800E1D58[arg1]->quads[j].unk12;
            polyFt4->clut = D_800E1D58[arg1]->quads[j].unk10;
            *(s16 *)&polyFt4->u0 = D_800E1D58[arg1]->quads[j].unk8;
            *(s16 *)&polyFt4->u1 = D_800E1D58[arg1]->quads[j].unkA;
            *(s16 *)&polyFt4->u2 = D_800E1D58[arg1]->quads[j].unkC;
            *(s16 *)&polyFt4->u3 = D_800E1D58[arg1]->quads[j].unkE;
            addr += sizeof(POLY_FT4);
        }
    }

    D_800DDB00[arg0]->unk10.vx = 0;
    D_800DDB00[arg0]->unk10.vy = 0x190;
    D_800DDB00[arg0]->unk10.vz = 0;
    D_800DDB00[arg0]->unk18.vx = 0;
    D_800DDB00[arg0]->unk18.vy = 0;
    D_800DDB00[arg0]->unk18.vz = 0;
    D_800DDB00[arg0]->unk20.vx = ONE;
    D_800DDB00[arg0]->unk20.vy = ONE;
    D_800DDB00[arg0]->unk20.vz = ONE;
    D_800DDB00[arg0]->unk50 = 0;
    D_800DDB00[arg0]->animationPhase = 0;
    return addr;
}

static s32 *func_800C1718(s32 idx, Model *model, ModelInstance *inst) {
    if (D_800DDB00[idx] != NULL) {
        return NULL;
    }
    D_800DDB00[idx] = inst;
    inst->model = model;
    D_800DDB00[idx]->renderFlags = 0;
    D_800DDB00[idx]->unk10.vx = 0;
    D_800DDB00[idx]->unk10.vy = 400;
    D_800DDB00[idx]->unk10.vz = 0;
    D_800DDB00[idx]->unk18.vx = 0;
    D_800DDB00[idx]->unk18.vy = 0;
    D_800DDB00[idx]->unk18.vz = 0;
    D_800DDB00[idx]->unk20.vx = ONE;
    D_800DDB00[idx]->unk20.vy = ONE;
    D_800DDB00[idx]->unk20.vz = ONE;
    D_800DDB00[idx]->unk50 = 0;
    D_800DDB00[idx]->animationPhase = 0;
    D_800DDB00[idx]->renderFlags = 0;
    return &inst->subBuffer;
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);

static u8 *func_800C22B0(s32 idx, u32 arg1) {
    u8 *result;
    switch (arg1) {
    case 0x1C:
        result = (u8 *)&D_800DDB00[idx]->bones[D_800DDB00[idx]->headBone + 1].rotation;
        break;
    case 0x1D:
        result = (u8 *)&D_800DDB00[idx]->bones[D_800DDB00[idx]->bodyBone + 1].rotation;
        break;
    case 0x1E:
        result = (u8 *)&D_800DDB00[idx]->bones[D_800DDB00[idx]->bodyBone + 1].transform.t;
        break;
    case 0x1F:
        result = D_800DDB00[idx]->unk30.m;
        break;
    }
    return result;
}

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

void func_800C2B04(s32 idx, s32 arg1, u32 arg2, s32 unused) {
    ModelInstance *slot = D_800DDB00[idx];
    s32 i;
    s32 j;
    s32 sum;
    s32 prodSum;

    if (slot->model != NO_MODEL) {
        j = 2;
        if (arg1 == 13) {
            prodSum = 0;
            sum = 0;
            for (i = 0; i < arg2; i++) {
                sum += slot->animationTable[j - 2];
                prodSum += slot->animationTable[j - 2] * slot->animationTable[j - 1];
                j += 2;
            }
            D_800DDB00[idx]->animationLength = D_800DDB00[idx]->animationTable[j - 2] * 16;
            D_800DDB00[idx]->posesPerFrame = D_800DDB00[idx]->animationTable[j - 1];
            D_800DDB00[idx]->animationStart = prodSum + sum + D_800DDB00[idx]->animations;
            D_800DDB00[idx]->unk50 = 0;
        }
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2C00);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3B74);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3CE4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3DB0);
