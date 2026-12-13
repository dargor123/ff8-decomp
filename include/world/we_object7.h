#ifndef WORLD_WE_OBJECT7_H
#define WORLD_WE_OBJECT7_H

#include "common.h"
#include "world.h"

/* File-private world data. */
extern u8 *D_800C96C8;

extern s32 func_800B310C(SVECTOR *, s16, SlotEntry *, SVECTOR *);
extern s32 func_800B33D8(SVECTOR *, s16, TrackEntry *, SVECTOR *);
extern s32 func_800B368C(SVECTOR *, SlotEntry *, s16);
extern s32 func_800B3ED0(SVECTOR *vecs1, SVECTOR *vecs2);
extern void func_800B438C(Slot *slot, s32 mode);
extern s32 func_800B454C(s32, s32);
extern s32  func_800B4AA0(void);
extern void func_800B56A0(void);
extern void func_800B6968(u32, VECTOR *);
extern void func_800B7240(s8 v);
extern void func_800B881C(void);
extern void func_800B893C(void);

extern void func_800B3FD4(Slot *slot, s32 mode);
extern s32 func_800B5974(s32, s16*, s16*, s32);
extern s32 func_800B5ADC(s32 ctx, SVECTOR *out, s16 *c, s32 d);


#endif /* WORLD_WE_OBJECT7_H */
