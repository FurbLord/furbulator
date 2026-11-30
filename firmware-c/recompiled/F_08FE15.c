// F_08FE15 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FE15(u16 arg_0, u16 arg_1)
{
    u16 DS, R1, R2, R3;
    R2 = arg_0;
    R3 = arg_1;
    if (arg_1 < 0x20) goto L_08FE25;
    io_7810 = ((R3 >> 4) >> 1);
    R1 = (u16)((u16)(R3 & 0x3F) | 0x20);
    DS = (u16)((u16)(R3 & 0x3F) | 0x20);
    goto L_08FE26;
L_08FE25:
    DS = (u16)(R3 & 0x3F);
L_08FE26:
    R1 = far_read((((s32)(DS) << 16) + (s32)(R2)));
    return ((u32)R2 << 16) | R1;
}
