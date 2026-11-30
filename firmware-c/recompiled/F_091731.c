// F_091731 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091731(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, t10, t12, t22, t24, t3, t9;
    s_3 = 0x29BE;
    s_2 = 0;
    t3 = (u16)((u16)((u16)(((s32)(s16)((u16)((u16)((u16)(arg_1 << 4) << 2) + arg_0)) >> 15)) + s_2) + (u16)((((s32)((u16)((u16)((u16)(arg_1 << 4) << 2) + arg_0)) + (s32)(s_3)) >> 16) & 1));
    s_3 = (u16)((u16)((u16)((u16)(arg_1 << 4) << 2) + arg_0) + s_3);
    s_2 = t3;
L_091746:
    t9 = arg_2;
    t10 = arg_3;
    t12 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t12;
    s_1 = far_read((((s32)((t10 & 0x3F)) << 16) + (s32)(t9)));
    R1 = t9;
    R2 = t10;
    if (s_1 == 0) goto L_09175F;
    t22 = s_3;
    t24 = s_2;
    far_write((((s32)((s_2 & 0x3F)) << 16) + (s32)(s_3)), (u16)(s_1 + 0xFFE0));
    s_3 = (u16)(t22 + 1);
    s_2 = (u16)(t24 + (u16)((((s32)(t22) + (s32)(1)) >> 16) & 1));
    R2 = (u16)(t22 + 1);
    goto L_091746;
L_09175F:
    return ((u32)R2 << 16) | R1;
}
