// F_050082 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_050082(void)
{
    u16 DS, R1, R2, R3, _c050089, t4;
    R1 = 0x8E;
    R2 = 0x6FEA;
    R3 = 0x16;
    DS = 5;
L_050089:
    *(u16*)(R2) = far_read((((s32)(DS) << 16) + (s32)(R1)));
    t4 = R1;
    _c050089 = R3 != 1;
    R1 = (u16)(t4 + 1);
    R2 = (u16)(R2 + 1);
    R3 = (u16)(R3 + 0xFFFF);
    DS = (u16)((u16)(DS + ((u16)(t4 + 1) == 0)) & 0x3F);
    if (_c050089) goto L_050089;
    return;
}
