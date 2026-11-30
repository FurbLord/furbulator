// F_08E5C0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_089877();
void F_08E5C0(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    io_7863 = 0xC0FF;
    io_7862 = 0xFF;
    io_7860 = 0x3F00;
    io_786B = (u16)(io_786B & 0xBFFF);
    io_786A = (u16)(io_786A & 0xBFFF);
    io_7868 = (u16)(io_7869 & 0x9FFF);
    s_3 = 2;
    s_2 = 0xB;
    s_1 = 7;
    _rv = F_089877(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
