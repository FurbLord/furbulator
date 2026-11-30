// F_07311B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07311B(void)
{
    u16 R1, R2;
    R1 = (u16)(g_0C31 | (u16)((u16)(g_0C32 << 4) << 4));
    R2 = (u16)(g_0C33 | (u16)((u16)(g_0C34 << 4) << 4));
    return ((u32)R2 << 16) | R1;
}
