// F_05CF05 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06A5CB();
u32 F_07F73D();
u32 F_05CF05(void)
{
    u16 R1, R2, s_1, t3, t9;
    s32 _rv;
    s_1 = 0;
    g_5325 = 0x3E7;
    F_06A5CB();
    t3 = s_1;
    s_1 = (u16)(s_1 + 1);
    far_write((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t3) >> 4))) >> 12))) + (s32)((u16)((((s32)(t3) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t3 + 0x562D))), 2);
    t9 = s_1;
    s_1 = (u16)(s_1 + 1);
    far_write((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t9) >> 4))) >> 12))) + (s32)((u16)((((s32)(t9) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t9 + 0x562D))), 2);
    _rv = F_07F73D(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
