// F_07BDBC recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u16 F_07BDBC(void)
{
    u16 R1, R2, s_1, s_2, s_3, t1, t5;
    s32 _rv;
    t1 = g_54E1;
    s_3 = g_54E0;
    s_2 = t1;
    _rv = F_08FC17(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    t5 = (u16)(g_54E1 + (u16)((((s32)(g_54E0) + (s32)(1)) >> 16) & 1));
    g_54E0 = (u16)(g_54E0 + 1);
    g_54E1 = t5;
    R1 = s_1;
    R2 = 0x54E1;
    return R1;
}
