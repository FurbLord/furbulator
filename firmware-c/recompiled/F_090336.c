// F_090336 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_090336(u16 arg_0)
{
    u16 R1;
    if ((s16)arg_0 <= (s16)0x40) goto L_090344;
    if ((s16)arg_0 > (s16)0x5A) goto L_090344;
    R1 = (u16)(arg_0 + 0x20);
    return R1;
L_090344:
    R1 = arg_0;
    return R1;
}
