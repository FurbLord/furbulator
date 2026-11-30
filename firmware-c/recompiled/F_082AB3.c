// F_082AB3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_082930();
void F_08295A();
void F_082BA0();
void F_082BBE();
void F_082AB3(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, s_1, s_2, s_3;
    F_082BA0();
    s_2 = arg_0;
    R1 = F_082930(s_2);
    s_1 = R1;
    F_082BBE();
    s_1 = (u16)(arg_1 & s_1);
    s_1 = (u16)(arg_2 | s_1);
    F_082BA0();
    s_3 = arg_0;
    s_2 = s_1;
    F_08295A(s_3, s_2);
    F_082BBE();
    R1 = 0;
    return;
}
