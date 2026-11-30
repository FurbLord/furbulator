// F_07F3FD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F3FD(u16 arg_0)
{
    u16 R1, R2;
    far_write((s32)0x552D + (s32)(s16)(g_552B), arg_0);
    g_552B = (u16)(g_552B + 1);
    R1 = 0x552D;
    R2 = 0;
    if ((s16)g_552B <= (s16)0xFF) goto L_07F425;
    g_552B = 0;
L_07F425:
    return;
}
