// F_07533C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07F3A4();
void F_07533C(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3;
    s_2 = 0;
L_075342:
    if ((s16)s_2 > (s16)0xB) goto L_07536D;
    s_3 = arg_0;
    R1 = F_07F3A4(s_3);
    s_1 = far_read((s32)0x552D + (s32)(s16)(R1));
    far_write((s32)0x536D + (s32)(s16)(s_2), s_1);
    arg_0 = (u16)(arg_0 + 1);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x536D;
    R2 = 0;
    goto L_075342;
L_07536D:
    R1 = arg_0;
    return;
}
