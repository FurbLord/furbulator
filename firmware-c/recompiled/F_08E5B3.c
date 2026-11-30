// F_08E5B3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08E5B3(u16 arg_0, u16 arg_1)
{
    u16 R1;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != 0x2E) goto L_08E5BE;
    R1 = 0xFFFF;
    return;
L_08E5BE:
    R1 = 0;
    return;
}
