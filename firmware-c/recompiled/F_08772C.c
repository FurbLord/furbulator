// F_08772C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0876FA();
void F_08772C(void)
{
    u16 s_1;
    s_1 = 0;
L_087732:
    if ((s16)s_1 > (s16)0x1F) goto L_08773B;
    s_1 = (u16)(s_1 + 1);
    goto L_087732;
L_08773B:
    F_0876FA();
    s_1 = 0;
L_08773F:
    if ((s16)s_1 > (s16)0x9F) goto L_087749;
    s_1 = (u16)(s_1 + 1);
    goto L_08773F;
L_087749:
    return;
}
