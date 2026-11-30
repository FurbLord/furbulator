// F_075D36 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_075D36(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, t2, t3, t5;
    s_1 = 0;
L_075D3C:
    t2 = arg_0;
    t3 = arg_1;
    t5 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t5;
    R1 = t2;
    R2 = t3;
    if (far_read((((s32)((t3 & 0x3F)) << 16) + (s32)(t2))) == 0) goto L_075D4C;
    s_1 = (u16)(s_1 + 1);
    goto L_075D3C;
L_075D4C:
    R1 = s_1;
    return R1;
}
