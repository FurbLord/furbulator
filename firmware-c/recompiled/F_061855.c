// F_061855 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0769BB();
void F_088D3D();
void F_088DD9();
void F_08CFA7();
void F_061855(void)
{
    u16 s_1, s_2, s_3;
    g_4E8C = 4;
    s_1 = 0;
    F_0769BB(s_1);
    if (g_4FD7 != 1) goto L_06187B;
    s_3 = 0xC4CE;
    s_2 = 9;
    s_1 = 0xA;
    F_08CFA7(s_3, s_2, s_1);
    goto L_06188A;
L_06187B:
    s_3 = 0xC4CE;
    s_2 = 9;
    s_1 = 2;
    F_08CFA7(s_3, s_2, s_1);
L_06188A:
    s_1 = 2;
    F_088D3D(s_1);
    s_1 = 1;
    F_088DD9(s_1);
    return;
}
