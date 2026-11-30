// F_05DF47 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07F73D();
void F_05DF47(void)
{
    u16 R1, R2, s_1, t3, t9;
    s32 _rv;
    s_1 = 0;
    t3 = s_1;
    s_1 = (u16)(s_1 + 1);
    far_write((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t3) >> 4))) >> 12))) + (s32)((u16)((((s32)(t3) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t3 + 0x562D))), 2);
    t9 = s_1;
    s_1 = (u16)(s_1 + 1);
    far_write((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t9) >> 4))) >> 12))) + (s32)((u16)((((s32)(t9) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t9 + 0x562D))), 0x14);
    _rv = F_07F73D(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
