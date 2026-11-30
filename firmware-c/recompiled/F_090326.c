// F_090326 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_090326(u16 arg_0)
{
    u16 R1;
    if ((s16)arg_0 <= (s16)0x60) goto L_090334;
    if ((s16)arg_0 > (s16)0x7A) goto L_090334;
    R1 = (u16)(arg_0 + 0xFFE0);
    return R1;
L_090334:
    R1 = arg_0;
    return R1;
}
