// F_075370 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F394();
u16 F_07F4EB();
u32 F_08E0EC();
void F_075370(u16 arg_0)
{
    u16 R1, R2;
    s32 _rv;
    if ((s16)arg_0 <= (s16)1) goto L_075378;
    R1 = F_07F4EB();
L_075378:
    F_07F394();
    _rv = F_08E0EC(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
