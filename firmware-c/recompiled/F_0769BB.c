// F_0769BB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05CF05();
u32 F_05D2E5();
void F_05D5D3();
void F_06225C();
void F_064A39();
void F_0678F6();
void F_069FBC();
void F_06A5CB();
void F_06F90A();
void F_06FCA5();
void F_06FD32();
void F_076756();
void F_0767C1();
void F_0767E8();
void F_076995();
u16 F_0784A0();
u16 F_078563();
u32 F_0786F4();
u32 F_078730();
void F_07B9E8();
void F_07BE6E();
u16 F_080E36();
u16 F_080F4D();
void F_0864E5();
void F_08B703();
void F_08CFC4();
u16 F_08E66F();
u32 F_090F7F();
void F_0769BB(u16 arg_0)
{
    u16 R1, R2, s_1, s_10, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9;
    s32 _rv;
    if (g_5A6E == 0) goto L_0769C7;
    goto L_076AAA;
L_0769C7:
    if (g_5396 == 0) goto L_0769CF;
    goto L_076AAA;
L_0769CF:
    if (arg_0 == 3) goto L_0769DA;
    if (arg_0 == 1) goto L_0769DA;
    if (arg_0 == 0) goto L_0769DA;
    goto L_076AAA;
L_0769DA:
    R1 = F_0784A0();
    if (R1 != 0) goto L_0769E0;
    goto L_076AA8;
L_0769E0:
    F_07B9E8();
    s_6 = g_4FDF;
    R1 = F_078563();
    if (R1 != 0) goto L_0769FB;
    g_4FD4 = s_6;
    g_4FDF = g_4FD4;
    R1 = 0;
    return;
L_0769FB:
    if (g_53FC == 4) goto L_076A14;
    if (g_53FC == 5) goto L_076A14;
    s_7 = g_57B4;
    F_076756(s_7);
    F_05D5D3();
L_076A14:
    F_076995();
    if (g_57B4 <= 0x1000) goto L_076A35;
    s_7 = (u16)(g_57B4 + 0xEFFF);
    F_0864E5(s_7);
    g_4FDF = (u16)(g_57B4 + 0xEFFF);
    goto L_076A52;
L_076A35:
    s_7 = 0;
    F_06FD32(s_7);
    F_06F90A();
    s_10 = 0;
    s_9 = 0;
    s_8 = 0xC676;
    s_7 = 9;
    F_06FCA5(s_10, s_9, s_8, s_7);
L_076A52:
    s_7 = g_4FD4;
    F_08B703(s_7);
    F_06225C();
    g_50F5 = 0;
    if (g_5403 == 0xFFFF) goto L_076A6D;
    F_064A39();
L_076A6D:
    s_9 = 0xC68C;
    s_8 = 9;
    s_7 = 0;
    _rv = F_090F7F(s_9, s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_5403 = R1;
    g_5A6E = 1;
    F_0767C1();
    if (arg_0 == 1) goto L_076A8D;
    if (arg_0 != 3) goto L_076AA5;
L_076A8D:
    g_4FD3 = 1;
    s_8 = 0x1D;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    s_7 = 3;
    F_08CFC4(s_7);
L_076AA5:
    R1 = 1;
    return;
L_076AA8:
    goto L_076B5F;
L_076AAA:
    if (g_5A6E != 0) goto L_076AB2;
    goto L_076B5F;
L_076AB2:
    if (g_5396 == 0) goto L_076ABA;
    goto L_076B5F;
L_076ABA:
    R1 = F_0784A0();
    if (R1 == 0) goto L_076AC0;
    goto L_076B5C;
L_076AC0:
    g_4FD8 = 0;
    g_4FD4 = 0;
    F_07B9E8();
    F_064A39();
    g_5403 = 0xFFFF;
    g_4FDF = g_4FD4;
    s_7 = g_4FD4;
    F_0864E5(s_7);
    if (g_53FC == 4) goto L_076AFF;
    if (g_53FC == 5) goto L_076AFF;
    s_7 = g_4FD4;
    F_076756(s_7);
    F_05D5D3();
L_076AFF:
    s_7 = g_4FD4;
    F_08B703(s_7);
    g_4FD3 = 1;
    F_06225C();
    s_8 = 0x1D;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    g_5A6E = 0;
    s_8 = 0xC68C;
    s_7 = 9;
    _rv = F_078730(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    if (R2 != 0xFFFF) goto L_076B33;
    if (s_4 == 0xFFFF) goto L_076B3E;
L_076B33:
    s_8 = 0xC68C;
    s_7 = 9;
    _rv = F_0786F4(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_076B3E:
    s_8 = 0xC676;
    s_7 = 9;
    _rv = F_078730(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    if (R2 != 0xFFFF) goto L_076B51;
    if (s_3 == 0xFFFF) goto L_076B5C;
L_076B51:
    s_8 = 0xC676;
    s_7 = 9;
    _rv = F_0786F4(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_076B5C:
    R1 = 0;
    return;
L_076B5F:
    if (arg_0 == 3) goto L_076B6B;
    if (g_4FD6 != 0) goto L_076B6B;
    s_2 = 1;
    goto L_076B6D;
L_076B6B:
    s_2 = 0;
L_076B6D:
    if (s_2 != 0) goto L_076B72;
    goto L_076C55;
L_076B72:
    R1 = F_080F4D();
    s_5 = R1;
    if (s_5 != 0) goto L_076B7A;
    goto L_076C55;
L_076B7A:
    if (s_5 != 0) goto L_076B7F;
    goto L_076C52;
L_076B7F:
    R1 = F_080E36();
    s_5 = R1;
    if (s_5 == 0xFFFF) goto L_076B88;
L_076B86:
    goto L_076BEA;
L_076B88:
    if (g_5A76 == 0) goto L_076B86;
    if (g_5A77 != 0) goto L_076B96;
    goto L_076BEA;
L_076B96:
    g_4FDA = 0;
    g_4FD6 = 1;
    if (g_4FD7 != 0) goto L_076BBF;
    g_4FD7 = 1;
    if (g_53FC == 8) goto L_076BB7;
    if (g_53FC != 9) goto L_076BBF;
L_076BB7:
    s_7 = 0x13;
    _rv = F_05D2E5(s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_076BBF:
    if (arg_0 != 1) goto L_076BE2;
    s_8 = 0x1C;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    if (g_53FC == 8) goto L_076BE2;
    if (g_53FC == 9) goto L_076BE2;
    s_7 = 0xA;
    F_08CFC4(s_7);
L_076BE2:
    g_4FD9 = s_5;
    R1 = 1;
    return;
L_076BEA:
    if (s_5 != 0) goto L_076BEF;
L_076BED:
    goto L_076C52;
L_076BEF:
    if (g_5A76 == 0) goto L_076BED;
    if (g_5A77 != 0) goto L_076BFD;
    goto L_076C52;
L_076BFD:
    g_4FD4 = s_5;
    if (g_4FD4 != g_4FDF) goto L_076C0E;
    goto L_076C52;
L_076C0E:
    F_07BE6E();
    F_0767E8();
    s_7 = g_4FD4;
    F_076756(s_7);
    if (arg_0 != 1) goto L_076C45;
    s_8 = 0x1D;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    g_4FD3 = 1;
    if (g_53FC == 8) goto L_076C45;
    if (g_53FC == 9) goto L_076C45;
    s_7 = 3;
    F_08CFC4(s_7);
L_076C45:
    g_4FD6 = 1;
    g_4FD9 = s_5;
    R1 = 1;
    return;
L_076C52:
    R1 = 0;
    return;
L_076C55:
    if (g_4FD6 != 0) goto L_076C5D;
    goto L_076DA4;
L_076C5D:
    R1 = F_080F4D();
    s_5 = R1;
    if (s_5 == 0) goto L_076C73;
    if (s_5 != 0) goto L_076C68;
    goto L_076D9F;
L_076C68:
    R1 = F_080E36();
    if (g_4FD9 != R1) goto L_076C72;
    goto L_076D9F;
L_076C72:
    goto L_076C73;
L_076C73:
    if (g_4FDA != 0) goto L_076C88;
    g_4FDA = 1;
    g_4FDB = g_4381;
    goto L_076D9E;
L_076C88:
    s_7 = g_4FDB;
    R1 = F_08E66F(s_7);
    if (R1 > 0x1F4) goto L_076C98;
    goto L_076D9E;
L_076C98:
    g_4FDA = 0;
    g_4FDB = 0;
    if (g_4FD7 != 0) goto L_076CAA;
L_076CA8:
    goto L_076CF9;
L_076CAA:
    if (g_5A76 != 0) goto L_076CA8;
    if (g_5A77 == 0) goto L_076CB8;
    goto L_076CF9;
L_076CB8:
    g_4FD7 = 0;
    g_4FD6 = 0;
    F_07B9E8();
    if (g_53FC == 8) goto L_076CD0;
    if (g_53FC != 9) goto L_076CE4;
L_076CD0:
    s_7 = 0x14;
    _rv = F_05D2E5(s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_8 = 0x1B;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    goto L_076CF7;
L_076CE4:
    g_4F74 = 0;
    F_06A5CB();
    _rv = F_05CF05(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_069FBC();
    s_7 = 2;
    F_08CFC4(s_7);
L_076CF7:
    goto L_076D9E;
L_076CF9:
    if (g_5A76 != 0) goto L_076D08;
    if (g_5A77 != 0) goto L_076D08;
    s_1 = 1;
    goto L_076D0A;
L_076D08:
    s_1 = 0;
L_076D0A:
    if (s_1 != 0) goto L_076D1B;
    if (s_5 != 0) goto L_076D12;
L_076D10:
    goto L_076D9E;
L_076D12:
    R1 = F_080E36();
    if (g_4FD9 == R1) goto L_076D10;
    goto L_076D1B;
L_076D1B:
    g_4FD4 = 0;
    g_4FD9 = g_4FD4;
    if (g_4FD4 != g_4FDF) goto L_076D34;
    goto L_076D9E;
L_076D34:
    g_4FD6 = 0;
    F_07B9E8();
    g_4FDF = g_4FD4;
    s_7 = g_4FD4;
    F_0864E5(s_7);
    if (g_53FC == 4) goto L_076D67;
    if (g_53FC == 5) goto L_076D67;
    s_7 = g_4FD4;
    F_076756(s_7);
    F_05D5D3();
L_076D67:
    s_7 = g_4FD4;
    F_08B703(s_7);
    F_06225C();
    s_8 = 0x1D;
    s_7 = 0;
    F_0678F6(s_8, s_7);
    g_4FD3 = 1;
    if (g_53FC == 8) goto L_076D99;
    if (g_53FC == 9) goto L_076D99;
    s_7 = 3;
    F_08CFC4(s_7);
L_076D99:
    g_4FD6 = 0;
L_076D9E:
    goto L_076DA4;
L_076D9F:
    g_4FDA = 0;
L_076DA4:
    R1 = 0;
    return;
}
