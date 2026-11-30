// F_08F25B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08F25B(void)
{
    u16 R1, R2;
    R1 = io_7964;
    R2 = g_437A;
    if (g_437A == 0) goto L_08F27C;
    if (R1 > 0x8000) goto L_08F274;
    g_4377 = (u16)((u16)~R1 + 0x8001);
    g_4376 = 1;
    R2 = 1;
    return;
L_08F274:
    g_4377 = (u16)(R1 + 0x8000);
    g_4376 = 1;
    R1 = (u16)(R1 + 0x8000);
    R2 = 1;
L_08F27C:
    return;
}
