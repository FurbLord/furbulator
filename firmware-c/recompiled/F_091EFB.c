// F_091EFB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091EFB(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2;
    s32 t0, t1, t2;
    t0 = ((s32)(u16)(arg_0) * (s32)(u16)(arg_2));
    t1 = ((s32)(s16)(arg_0) * (s32)(s16)(arg_3));
    t2 = ((s32)(s16)(arg_1) * (s32)(s16)(arg_2));
    R1 = (u16)(t0);
    R2 = (u16)((u16)((u16)((t0 >> 16)) + (u16)(t1)) + (u16)(t2));
    return ((u32)R2 << 16) | R1;
}
