// F_0641E9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0641E9(u16 arg_0)
{
    u16 R1;
    if ((s16)arg_0 <= (s16)0x4FFF) goto L_0641F5;
    arg_0 = (u16)(arg_0 + 0xB000);
    goto L_06420F;
L_0641F5:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_0641FE;
    arg_0 = (u16)(arg_0 + 0xC000);
    goto L_06420F;
L_0641FE:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_064207;
    arg_0 = (u16)(arg_0 + 0xD000);
    goto L_06420F;
L_064207:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_06420F;
    arg_0 = (u16)(arg_0 + 0xE000);
L_06420F:
    R1 = arg_0;
    return R1;
}
