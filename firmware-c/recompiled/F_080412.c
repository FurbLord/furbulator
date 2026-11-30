// F_080412 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_080412(u16 arg_0)
{
    u16 R1;
    if ((s16)arg_0 <= (s16)0x9C) goto L_08044E;
    if ((s16)arg_0 > (s16)0x608) goto L_080422;
    arg_0 = (u16)(arg_0 + 0xFF63);
    goto L_08044E;
L_080422:
    if ((s16)arg_0 > (s16)0xB72) goto L_08042B;
    arg_0 = (u16)(arg_0 + 0xF9F9);
    goto L_08044E;
L_08042B:
    if ((s16)arg_0 > (s16)0x10DE) goto L_080434;
    arg_0 = (u16)(arg_0 + 0xF48F);
    goto L_08044E;
L_080434:
    if ((s16)arg_0 > (s16)0x1649) goto L_08043D;
    arg_0 = (u16)(arg_0 + 0xEF22);
    goto L_08044E;
L_08043D:
    if ((s16)arg_0 > (s16)0x1BBA) goto L_080446;
    arg_0 = (u16)(arg_0 + 0xE9B7);
    goto L_08044E;
L_080446:
    if ((s16)arg_0 > (s16)0x2126) goto L_08044E;
    arg_0 = (u16)(arg_0 + 0xE446);
L_08044E:
    R1 = arg_0;
    return;
}
