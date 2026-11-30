// F_05F400 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05E789();
u16 F_072F56();
void F_05F400(void)
{
    u16 R1, R2, s_1;
    s_1 = 0x11;
    R1 = F_072F56(s_1);
    g_0C65 = R1;
    if (g_0C65 == 0) goto L_05F41C;
    if (g_0C65 == 1) goto L_05F42D;
    goto L_05F42E;
L_05F41C:
    io_7A34 = g_0C66;
    io_7A37 = 0x100;
    R2 = 0x100;
    goto L_05F437;
L_05F42D:
    goto L_05F437;
L_05F42E:
    s_1 = 0x1A;
    F_05E789(s_1);
    goto L_05F437;
L_05F437:
    return;
}
