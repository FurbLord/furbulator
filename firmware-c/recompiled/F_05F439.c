// F_05F439 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05F5AD();
void F_0690D8();
void F_05F439(void)
{
    u16 R2, s_1, t46;
    if (io_7A3A != 0) goto L_05F446;
    goto L_05F5AB;
L_05F446:
    if ((u16)(io_7A3A & 1) == 0) goto L_05F45B;
    io_7A3A = 1;
    g_0C5C = 1;
    R2 = 1;
    goto L_05F5AB;
L_05F45B:
    if ((u16)(io_7A3A & 2) == 0) goto L_05F472;
    io_7A3A = 2;
    io_7A37 = 0x40;
    R2 = 0x40;
    goto L_05F5AB;
L_05F472:
    if ((u16)(io_7A3A & 4) == 0) goto L_05F4A2;
    g_0C57 = 4;
    s_1 = io_7A39;
    io_7A39 = (u16)(s_1 & 0xFFEF);
    s_1 = io_7A39;
    io_7A39 = (u16)(s_1 | 2);
    io_7A3A = 4;
    R2 = 4;
    goto L_05F5AB;
L_05F4A2:
    if ((u16)(io_7A3A & 8) == 0) goto L_05F4B9;
    io_7A3A = 8;
    io_7A37 = 0x40;
    R2 = 0x40;
    goto L_05F5AB;
L_05F4B9:
    if ((u16)(io_7A3A & 0x10) == 0) goto L_05F4DC;
    g_0C57 = 0x10;
    s_1 = io_7A39;
    io_7A39 = (u16)(s_1 & 0xFFEF);
    io_7A3A = 0x10;
    R2 = 0x10;
    goto L_05F5AB;
L_05F4DC:
    if ((u16)(io_7A3A & 0x20) == 0) goto L_05F4F1;
    io_7A3A = 0x20;
    g_0C5C = 0;
    R2 = 0x20;
    goto L_05F5AB;
L_05F4F1:
    if ((u16)(io_7A3A & 0x100) == 0) goto L_05F517;
    g_0C57 = 0x100;
    s_1 = io_7A39;
    io_7A39 = (u16)(s_1 & 0xFEFF);
    io_7A3A = 0x100;
    R2 = 0x100;
    goto L_05F5AB;
L_05F517:
    if ((u16)(io_7A3A & 0x400) == 0) goto L_05F542;
    g_0C57 = 0x400;
    g_0C5C = 4;
    s_1 = io_7A39;
    io_7A39 = (u16)(s_1 & 0xFBFF);
    io_7A3A = 0x400;
    R2 = 0x400;
    goto L_05F5AB;
L_05F542:
    if ((u16)(io_7A3A & 0x2000) == 0) goto L_05F56C;
    s_1 = io_7A39;
    s_1 = (u16)(s_1 | 0x4000);
    s_1 = (u16)(s_1 & 0xDFFF);
    io_7A39 = s_1;
    g_0C6E = 0;
    io_7A3A = 0x2000;
    F_0690D8();
    R2 = 0x2000;
    goto L_05F5AB;
L_05F56C:
    if ((u16)(io_7A3A & 0x4000) == 0) goto L_05F594;
    io_7A3A = 0x4000;
    s_1 = io_7A39;
    s_1 = (u16)(s_1 | 0x2000);
    s_1 = (u16)(s_1 & 0xBFFF);
    t46 = s_1;
    io_7A39 = s_1;
    g_0C5B = 0;
    R2 = t46;
    goto L_05F5AB;
L_05F594:
    if ((u16)(io_7A3A & 0x8000) == 0) goto L_05F5AB;
    io_7A3A = 0x8000;
    g_0C5B = 0;
    F_05F5AD();
L_05F5AB:
    return;
}
