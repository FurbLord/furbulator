// F_06D631 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06D631(u16 arg_0, u16 arg_1)
{
    u16 R2;
    if (arg_0 == 0) goto L_06D63E;
    if (arg_0 == 1) goto L_06D650;
    if (arg_0 == 2) goto L_06D662;
    goto L_06D674;
L_06D63E:
    io_7042 = (u16)((u16)(io_7042 & 0xFFDF) | (u16)((u16)((u16)(arg_1 & 1) << 4) << 1));
    R2 = 0x7042;
    goto L_06D674;
L_06D650:
    io_7042 = (u16)((u16)(io_7042 & 0xFFBF) | (u16)((u16)((u16)(arg_1 & 1) << 4) << 2));
    R2 = 0x7042;
    goto L_06D674;
L_06D662:
    io_7042 = (u16)((u16)(io_7042 & 0xFF7F) | (u16)((u16)((u16)(arg_1 & 1) << 4) << 3));
    R2 = 0x7042;
    goto L_06D674;
L_06D674:
    return;
}
