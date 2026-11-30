// F_05CAF8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05CAF8(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, R3, R4, _c05CB0B, _c05CB17;
    g_01AE = arg_1;
    g_01AC = arg_0;
    R1 = 0;
    R2 = 0;
    R3 = 1;
    R4 = g_01AE;
L_05CB08:
    if ((u16)(R3 & R4) == 0) goto L_05CB0B;
    R2 = (u16)(R2 + 1);
L_05CB0B:
    _c05CB0B = R1 == 0xF;
    R1 = (u16)(R1 + 1);
    R3 = (u16)(R3 << 1);
    if (_c05CB0B) goto L_05CB10;
    goto L_05CB08;
L_05CB10:
    R1 = 0x10;
    R3 = 1;
    R4 = g_01AC;
L_05CB14:
    if ((u16)(R3 & R4) == 0) goto L_05CB17;
    R2 = (u16)(R2 + 1);
L_05CB17:
    _c05CB17 = (u16)(R1 + 1) == g_0275;
    R1 = (u16)(R1 + 1);
    R3 = (u16)(R3 << 1);
    if (_c05CB17) goto L_05CB1D;
    goto L_05CB14;
L_05CB1D:
    g_040E = R2;
    return;
}
