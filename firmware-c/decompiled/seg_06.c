// Furby Connect firmware (GameCode.bin), decompiled by tools/unsp_decompile.py - see README.md.
// u16 = 16-bit word. mem[a] = word at address a (D: accesses resolved with the known DS).
// g_XXXX = RAM word, local_N / arg_N = stack slots, R1-R4 / flag_* = CPU registers and flags.

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_061629(void)
{
    frame_0 = BP;                                                // 061629
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 061631
    R1 = F_07ED5B(local_2);                                      // 061632
    t1 = mem[0x09779D];                                          // 06163C
    mem[(u16)(SP_entry - 1 - 2)] = mem[0x09779C];                // 06163C
    mem[(u16)(SP_entry - 1 - 1)] = t1;                           // 06163D
    DS = 9;                                                      // 06163E
    R1 = F_0649DD();                                             // 06163E
    t4 = mem[0x0977A5];                                          // 061648
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977A4];                // 061648
    mem[(u16)(SP_entry - 1 - 3)] = t4;                           // 061649
    mem[(u16)(SP_entry - 1 - 2)] = 0x8D50;                       // 061650
    mem[(u16)(SP_entry - 1 - 1)] = 0x64;                         // 061651
    R2 = 0x8D50;                                                 // 061652
    DS = 9;                                                      // 061652
    R1 = F_06803C();  /* register inputs: R2 */                  // 061652
    R1 = F_076697();                                             // 061655
    R1 = F_076657();                                             // 061657
    R1 = F_083BDA();                                             // 061659
    R1 = F_083BA0();                                             // 06165B
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 061661
    R1 = F_086520(local_2);                                      // 061662
    mem[(u16)(SP_entry - 1)] = R1;                               // 061665
    t6 = mem[0x0977A3];                                          // 06166D
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977A2];                // 06166D
    mem[(u16)(SP_entry - 1 - 3)] = t6;                           // 06166E
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1)];     // 061672
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 061673
    DS = 9;                                                      // 061674
    R1 = F_08673A(local_5, local_4, local_3, local_2);           // 061674
    R1 = F_08AA7A();                                             // 061677
    mem[(u16)(SP_entry - 1)] = R1;                               // 061679
    t12 = mem[0x0977B3];                                         // 061682
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977B2];                // 061682
    mem[(u16)(SP_entry - 1 - 3)] = t12;                          // 061683
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1)];     // 061687
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 061688
    DS = 9;                                                      // 061689
    R1 = F_08ABBD(local_5, local_4, local_3, local_2);           // 061689
    R1 = F_06EC7B();                                             // 06168C
    mem[(u16)(SP_entry - 1)] = R1;                               // 06168E
    t18 = mem[0x0977AD];                                         // 061697
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977AC];                // 061697
    mem[(u16)(SP_entry - 1 - 3)] = t18;                          // 061698
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1)];     // 06169C
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 06169D
    DS = 9;                                                      // 06169E
    R1 = F_06ED57(local_5, local_4, local_3, local_2);           // 06169E
    R1 = F_08B513();                                             // 0616A1
    mem[(u16)(SP_entry - 1)] = R1;                               // 0616A3
    t24 = mem[0x0977AF];                                         // 0616AC
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977AE];                // 0616AC
    mem[(u16)(SP_entry - 1 - 3)] = t24;                          // 0616AD
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1)];     // 0616B1
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0616B2
    DS = 9;                                                      // 0616B3
    R1 = F_08B4C3(local_5, local_4, local_3, local_2);           // 0616B3
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0616B9
    R1 = F_0864E5();                                             // 0616BA
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0616BF
    R1 = F_06FD70();                                             // 0616C0
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 0616C5
    R1 = F_06FD32(local_2);                                      // 0616C6
    mem[(u16)(SP_entry - 1 - 4)] = 1;                            // 0616CC
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0616D0
    mem[(u16)(SP_entry - 1 - 2)] = 0xB1F9;                       // 0616D6
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 0616D7
    R1 = F_06FCA5(local_5, local_4, local_3, local_2);           // 0616D8
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 0616DE
    R1 = F_06FD70();                                             // 0616DF
    t31 = mem[0x0977A7];                                         // 0616E9
    mem[(u16)(SP_entry - 1 - 4)] = mem[0x0977A6];                // 0616E9
    mem[(u16)(SP_entry - 1 - 3)] = t31;                          // 0616EA
    mem[(u16)(SP_entry - 1 - 2)] = 0xF328;                       // 0616F1
    mem[(u16)(SP_entry - 1 - 1)] = 0x62;                         // 0616F2
    DS = 9;                                                      // 0616F3
    R1 = F_089638(local_5, local_4, local_3, local_2);           // 0616F3
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0616F9
    R1 = F_08B703();                                             // 0616FA
    t33 = mem[(u16)(SP_entry - 1 + 2)];                          // 0616FD
    goto *(((t33 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0616FD
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0616FE(void)
{
    frame_0 = BP;                                                // 0616FE
    g_4E96 = 0;                                                  // 061705
    g_4E95 = 0;                                                  // 06170A
    g_58D7 = 0;                                                  // 06170F
    R1 = F_05D200();                                             // 061710
    mem[(u16)(SP_entry - 1)] = 0;                                // 061716
    F_08BC9F();                                                  // 061717
    R1 = F_07EC92();                                             // 06171A
    F_064601();                                                  // 06171C
    DS = 0;                                                      // 06171E
    R1 = F_07ED53();                                             // 06171E
    F_062957();                                                  // 061720
    R1 = F_06FC6D();                                             // 061722
    F_06F90A();                                                  // 061724
    R1 = F_08864C();                                             // 061726
    R1 = F_074C49();                                             // 061728
    F_07F546();                                                  // 06172A
    R1 = F_069FBC();                                             // 06172C
    mem[(u16)(SP_entry - 1)] = 1;                                // 061732
    R1 = F_05E139();                                             // 061733
    R1 = F_05DF47();                                             // 061736
    R1 = F_05D054();                                             // 061738
    g_4FDF = 0;                                                  // 06173E
    R1 = F_083F03();                                             // 06173F
    R1 = F_083F03();                                             // 061741
    g_551B = R1;                                                 // 061746
    R1 = F_061629();                                             // 061747
    R1 = F_07B8A8();                                             // 061749
    R1 = F_0719DB();                                             // 06174B
    g_4E87 = 0xF;                                                // 061751
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 061756
    mem[(u16)(SP_entry - 1)] = 0;                                // 06175A
    R1 = F_06D79E();                                             // 06175B
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 061760
    mem[(u16)(SP_entry - 1)] = 0;                                // 061764
    R1 = F_06D79E();                                             // 061765
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 06176A
    mem[(u16)(SP_entry - 1)] = 1;                                // 06176E
    R1 = F_06D79E();                                             // 06176F
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 061774
    mem[(u16)(SP_entry - 1)] = 1;                                // 061778
    R1 = F_06D79E();                                             // 061779
    mem[(u16)(SP_entry - 1 - 1)] = 4;                            // 06177E
    mem[(u16)(SP_entry - 1)] = 2;                                // 061782
    R1 = F_06D79E();                                             // 061783
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 061788
    mem[(u16)(SP_entry - 1)] = 2;                                // 06178C
    R1 = F_06D79E();                                             // 06178D
    mem[(u16)(SP_entry - 1 - 1)] = 6;                            // 061792
    mem[(u16)(SP_entry - 1)] = 3;                                // 061796
    R1 = F_06D79E();                                             // 061797
    mem[(u16)(SP_entry - 1 - 1)] = 7;                            // 06179C
    mem[(u16)(SP_entry - 1)] = 3;                                // 0617A0
    R1 = F_06D79E();                                             // 0617A1
    mem[(u16)(SP_entry - 1)] = 1;                                // 0617A7
    F_06D676();                                                  // 0617A8
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0617AE
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617B3
    R1 = F_0641D2();                                             // 0617B4
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 0617B9
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617BE
    R1 = F_0641D2();                                             // 0617BF
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 0617C4
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617C9
    R1 = F_0641D2();                                             // 0617CA
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 0617CF
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617D4
    R1 = F_0641D2();                                             // 0617D5
    mem[(u16)(SP_entry - 1 - 1)] = 4;                            // 0617DA
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617DF
    R1 = F_0641D2();                                             // 0617E0
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 0617E5
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617EA
    R1 = F_0641D2();                                             // 0617EB
    mem[(u16)(SP_entry - 1 - 1)] = 6;                            // 0617F0
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0617F5
    R1 = F_0641D2();                                             // 0617F6
    mem[(u16)(SP_entry - 1 - 1)] = 7;                            // 0617FB
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 061800
    R1 = F_0641D2();                                             // 061801
    g_4E88 = 0xFFFF;                                             // 061808
    g_4E8C = 1;                                                  // 06180D
    R1 = F_0660D5();                                             // 06180E
    R1 = F_0691BC();                                             // 061810
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 061812
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 061812
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_061813(void)
{
    frame_0 = BP;                                                // 061813
    mem[(u16)(SP_entry - 1)] = 1;                                // 06181A
    R1 = F_0919C5();                                             // 06181B
L_06181E:
    R1 = F_07F680();                                             // 06181E
    goto L_06181E;                                         // 061820
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_061855(void)
{
    frame_0 = BP;                                                // 061855
    g_4E8C = 4;                                                  // 06185C
    mem[(u16)(SP_entry - 1)] = 0;                                // 061861
    R1 = F_0769BB();                                             // 061862
    if (g_4FD7 != 1) goto L_06187B;     // 06186A
    local_3 = 0xC4CE;                                            // 061871
    local_2 = 9;                                                 // 061872
    local_1 = 0xA;                                               // 061876
    F_08CFA7();                                                  // 061877
    goto L_06188A;                                         // 06187A
L_06187B:
    local_3 = 0xC4CE;                                            // 061881
    local_2 = 9;                                                 // 061882
    local_1 = 2;                                                 // 061886
    F_08CFA7();                                                  // 061887
L_06188A:
    local_1 = 2;                                                 // 06188E
    R1 = F_088D3D();                                             // 06188F
    local_1 = 1;                                                 // 061894
    R1 = F_088DD9();                                             // 061895
    return;                                                     // 061898
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_061899(void)
{
    frame_0 = BP;                                                // 061899
    g_4E8B = 0;                                                  // 0618A0
    g_436F = 0;                                                  // 0618A5
    g_436E = 0;                                                  // 0618AA
    mem[(u16)(SP_entry - 1)] = 1;                                // 0618AF
    F_08BC9F();                                                  // 0618B0
    g_4E8C = 5;                                                  // 0618B7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0618B8
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0618B8
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0618B9(void)
{
    frame_0 = BP;                                                // 0618B9
    g_4E81 = 0;                                                  // 0618C0
    DS = 0;                                                      // 0618C1
    R1 = F_091B06();                                             // 0618C1
    R1 = F_08E687();                                             // 0618C3
    R1 = F_091DD3();                                             // 0618C5
    mem[(u16)(SP_entry - 1)] = 0;                                // 0618CB
    F_08E64F();                                                  // 0618CC
    P_Watchdog_Ctrl = 0x8000;                                    // 0618D5
    P_Watchdog_Clear = 0xA000;                                   // 0618DC
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0618DD
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0618DD
}

// call, 4 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_061E3C(void)
{
    frame_0 = BP;                                                // 061E3C
    mem[(u16)(SP_entry - 1 - 0xF)] = 0;                          // 061E41
    t1 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF);             // 061E47
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 061E47
    t3 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xC) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 8) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 4) & 0xF | ((mem[(u16)(SP_entry - 1 + 4)] & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 061E47
    mem[(u16)(SP_entry - 1 - 0xE)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 061E47
    mem[(u16)(SP_entry - 1 - 0xE)] = t1;                         // 061E48
    mem[(u16)(SP_entry - 1 - 0xD)] = t2;                         // 061E49
    mem[(u16)(SP_entry - 1 - 0xB)] = (u16)(t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t2 << 1) >= 0x4DE1); // 061E52
    mem[(u16)(SP_entry - 1 - 0xC)] = (u16)(t2 << 1) - 0x4DE1;    // 061E53
    R1 = t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3;           // 061E56
    if (mem[(u16)(SP_entry - 1 - 0xE)] <= 0) goto L_061E59;     // 061E56
    goto L_0621F1;                                         // 061E57
L_061E59:
    if (local_15 != 0) goto L_061E62;     // 061E5B
    if (local_14 < 0x4D) goto L_061E62;     // 061E5F
    goto L_0621F1;                                         // 061E60
L_061E62:
    t7 = mem[((local_12 & 0x3F) << 0x10) + local_13];            // 061E67
    t9 = mem[(((local_12 & 0x3F) + (local_13 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_13 + 1)]; // 061E67
    local_17 = mem[((local_12 & 0x3F) << 0x10) + local_13];      // 061E67
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t9;                      // 061E68
    R2 = t7;                                                     // 061E69
    return;                                                     // 061E69
L_0621F1:
    if (local_16 != 0) goto L_06220E;     // 0621F3
    if (arg_0 == 0xA) goto L_06220E;     // 0621F6
    R1 = F_07976E();                                             // 0621F7
    g_50B1 = R1;                                                 // 0621FC
    g_50B2 = R2;                                                 // 0621FD
    if (arg_0 == 0x14) goto L_06220E;     // 062200
    if (arg_0 == 8) goto L_06220E;     // 062203
    if (arg_0 == 0x11) goto L_06220E;     // 062206
    g_4F75 = 0;                                                  // 06220C
    g_4F76 = 0;                                                  // 06220D
L_06220E:
    R1 = F_07E947();                                             // 06220E
    R1 = F_08D3F7();                                             // 062210
    R1 = F_08F111();                                             // 062212
    F_08EC5D();                                                  // 062214
    R1 = F_08E8B3();  /* register inputs: R2 */                  // 062216
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 062218
    if (R1 != 0) goto L_06222C;     // 06221B
    if (g_53FC == 6) goto L_06222C;     // 062221
    g_4E88 = g_4E88 | 0xFE00;                                    // 06222B
L_06222C:
    return;                                                     // 06222D
}

// call, 2 caller(s); register inputs: -; may write: R3 R4
void F_06222E(void)
{
    frame_0 = BP;                                                // 06222E
    if ((g_437D & 0xF00) == 0) goto L_06223C;     // 062239
    return;                                                     // 06223B
L_06223C:
    local_2 = 0;                                                 // 06223D
L_06223E:
    if ((s16)local_2 > (s16)4) goto L_06224B;     // 062240
    local_1 = P_ASADC_Data;                                      // 062246
    local_2 = local_2 + 1;                                       // 062249
    goto L_06223E;                                         // 06224A
L_06224B:
    g_437B = 0;                                                  // 06224F
    g_4E8D = 0;                                                  // 062254
    g_437A = 1;                                                  // 062259
    return;                                                     // 06225B
}

// call, 52 caller(s); register inputs: -; may write: R3 R4
void F_06225C(void)
{
    frame_0 = BP;                                                // 06225C
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 062261
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 062263
L_062264:
    if ((s16)local_2 > (s16)4) goto L_062271;     // 062266
    local_1 = P_ASADC_Data;                                      // 06226C
    local_2 = local_2 + 1;                                       // 06226F
    goto L_062264;                                         // 062270
L_062271:
    g_437A = 0;                                                  // 062275
    return;                                                     // 062277
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_062278(void)
{
    frame_0 = BP;                                                // 062278
    if (g_4E9C != 1) goto L_062286;     // 062280
    g_4E8B = 0;                                                  // 062285
L_062286:
    return;                                                     // 062286
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_062287(void)
{
    frame_0 = BP;                                                // 062287
    mem[(u16)(SP_entry - 1 - 0x13)] = 4;                         // 06228C
    mem[(u16)(SP_entry - 1 - 0x12)] = 3;                         // 06228E
    F_05744F();                                                  // 06228F
    if (g_4E8B == 0) goto L_0622B5;     // 062296
    if (g_4E8B == 1) goto L_0622CA;     // 06229C
    if (g_4E8B == 2) goto L_0622DE;     // 0622A2
    if (g_4E8B != 5) goto L_0622AB;     // 0622A8
    goto L_0622F2;                                         // 0622A9
L_0622AB:
    if (g_4E8B != 6) goto L_0622B3;     // 0622B0
    goto L_062306;                                         // 0622B1
L_0622B3:
    goto L_06231A;                                         // 0622B3
L_0622B5:
    local_24 = local_20;                                         // 0622B9
    local_23 = local_19;                                         // 0622BD
    local_22 = 0xB2B9;                                           // 0622C3
    local_21 = 9;                                                // 0622C4
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 0622C5
    goto L_06231A;                                         // 0622C8
L_0622CA:
    local_24 = local_20;                                         // 0622CE
    local_23 = local_19;                                         // 0622D2
    local_22 = 0xB2C7;                                           // 0622D8
    local_21 = 9;                                                // 0622D9
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 0622DA
    goto L_06231A;                                         // 0622DD
L_0622DE:
    local_24 = local_20;                                         // 0622E2
    local_23 = local_19;                                         // 0622E6
    local_22 = 0xB2D5;                                           // 0622EC
    local_21 = 9;                                                // 0622ED
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 0622EE
    goto L_06231A;                                         // 0622F1
L_0622F2:
    local_24 = local_20;                                         // 0622F6
    local_23 = local_19;                                         // 0622FA
    local_22 = 0xB2E3;                                           // 062300
    local_21 = 9;                                                // 062301
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 062302
    goto L_06231A;                                         // 062305
L_062306:
    local_24 = local_20;                                         // 06230A
    local_23 = local_19;                                         // 06230E
    local_22 = 0xB2F1;                                           // 062314
    local_21 = 9;                                                // 062315
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 062316
    goto L_06231A;                                         // 062319
L_06231A:
    local_25 = SP_entry - 0x12;                                  // 062320
    local_24 = 0;                                                // 062321
    local_23 = 0xB2FF;                                           // 062327
    local_22 = 9;                                                // 062328
    local_21 = g_4E9C;                                           // 06232F
    R1 = F_081380(local_25, local_24, local_23, local_22);       // 062330
    local_24 = local_20;                                         // 062336
    local_23 = local_19 + 1;                                     // 06233B
    local_22 = SP_entry - 0x12;                                  // 062341
    local_21 = 0;                                                // 062342
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 062343
    local_24 = SP_entry - 0x12;                                  // 06234A
    local_23 = 0;                                                // 06234B
    local_22 = 0xB30A;                                           // 062351
    local_21 = 9;                                                // 062352
    R1 = F_075D4F(local_24, local_23, local_22, local_21);       // 062353
    R1 = F_07976E();                                             // 062356
    local_1 = R1;                                                // 062358
    local_24 = SP_entry - 0x12;                                  // 06235F
    local_23 = 0;                                                // 062360
    local_22 = local_1;                                          // 062364
    local_21 = R2;                                               // 062365
    R1 = F_075E50(local_24, local_23);                           // 062366
    local_24 = 0;                                                // 06236B
    local_23 = local_19 + 2;                                     // 062370
    local_22 = SP_entry - 0x12;                                  // 062376
    local_21 = 0;                                                // 062377
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 062378
    local_24 = SP_entry - 0x12;                                  // 06237F
    local_23 = 0;                                                // 062380
    local_22 = 0xB30A;                                           // 062386
    local_21 = 9;                                                // 062387
    R1 = F_075D4F(local_24, local_23, local_22, local_21);       // 062388
    local_24 = SP_entry - 0x12;                                  // 06238F
    local_23 = 0;                                                // 062390
    t19 = g_50B2;                                                // 062398
    local_22 = g_50B1;                                           // 062398
    local_21 = t19;                                              // 062399
    R1 = F_075E50(local_24, local_23);                           // 06239A
    local_24 = 0;                                                // 06239F
    local_23 = local_19 + 3;                                     // 0623A4
    local_22 = SP_entry - 0x12;                                  // 0623AA
    local_21 = 0;                                                // 0623AB
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 0623AC
    local_24 = SP_entry - 0x12;                                  // 0623B3
    local_23 = 0;                                                // 0623B4
    local_22 = 0xB30A;                                           // 0623BA
    local_21 = 9;                                                // 0623BB
    R1 = F_075D4F(local_24, local_23, local_22, local_21);       // 0623BC
    local_24 = SP_entry - 0x12;                                  // 0623C3
    local_23 = 0;                                                // 0623C4
    t23 = g_4F76;                                                // 0623CC
    local_22 = g_4F75;                                           // 0623CC
    local_21 = t23;                                              // 0623CD
    R1 = F_075E50(local_24, local_23);                           // 0623CE
    local_24 = 0;                                                // 0623D3
    local_23 = local_19 + 4;                                     // 0623D8
    local_22 = SP_entry - 0x12;                                  // 0623DE
    local_21 = 0;                                                // 0623DF
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 0623E0
    local_24 = SP_entry - 0x12;                                  // 0623E7
    local_23 = 0;                                                // 0623E8
    local_22 = 0xB30A;                                           // 0623EE
    local_21 = 9;                                                // 0623EF
    R1 = F_075D4F(local_24, local_23, local_22, local_21);       // 0623F0
    local_24 = SP_entry - 0x12;                                  // 0623F7
    local_23 = 0;                                                // 0623F8
    t27 = g_4F78;                                                // 062400
    local_22 = g_4F77;                                           // 062400
    local_21 = t27;                                              // 062401
    R1 = F_075E50(local_24, local_23);                           // 062402
    local_24 = 0;                                                // 062407
    local_23 = local_19 + 5;                                     // 06240C
    local_22 = SP_entry - 0x12;                                  // 062412
    local_21 = 0;                                                // 062413
    R1 = F_091731(local_24, local_23, local_22, local_21);       // 062414
    return;                                                     // 062417
}

// prologue, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06275C(u16 arg_0)
{
    frame_0 = BP;                                                // 06275C
    if (g_4E9C != 1) goto L_06276F;     // 062764
    if (arg_0 != 0) goto L_06276F;     // 062767
    R1 = F_07976E();                                             // 062768
    g_4F77 = R1;                                                 // 06276D
    g_4F78 = R2;                                                 // 06276E
L_06276F:
    g_4E9C = arg_0;                                              // 062773
    return;                                                     // 062774
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_062820(void)
{
    frame_0 = BP;                                                // 062820
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 062825
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 062828
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 062829
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06282B
    mem[(u16)(SP_entry - 1 - 1)] = 0x7FFF;                       // 06282E
    mem[(u16)(SP_entry - 1)] = 0;                                // 062830
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 062832
L_062833:
    if ((s16)local_6 < (s16)g_4E9E) goto L_06283C;     // 062839
    goto L_06288A;                                         // 06283A
L_06283C:
    SB = ((s16)local_6 >> 0xC) & 0xF | (((s16)local_6 >> 8) & 0xF | (((s16)local_6 >> 4) & 0xF | ((local_6 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06284A
    if (mem[0x004EAD + (s16)local_6] >= local_2) goto L_062858;     // 06284A
    t6 = ((s16)local_6 >> 0xC) & 0xF | (((s16)local_6 >> 8) & 0xF | (((s16)local_6 >> 4) & 0xF | ((local_6 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 062857
    local_2 = mem[0x004EAD + (s16)local_6];                      // 062857
    SB = t6;                                                     // 062857
L_062858:
    SB = ((s16)local_6 >> 0xC) & 0xF | (((s16)local_6 >> 8) & 0xF | (((s16)local_6 >> 4) & 0xF | ((local_6 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 062866
    if (mem[0x004EAD + (s16)local_6] <= local_1) goto L_062874;     // 062866
    t15 = ((s16)local_6 >> 0xC) & 0xF | (((s16)local_6 >> 8) & 0xF | (((s16)local_6 >> 4) & 0xF | ((local_6 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 062873
    local_1 = mem[0x004EAD + (s16)local_6];                      // 062873
    SB = t15;                                                    // 062873
L_062874:
    t22 = local_4 + (((mem[0x004EAD + (s16)local_6] + local_5 >> 16) & 1)); // 062883
    t24 = ((s16)local_6 >> 0xC) & 0xF | (((s16)local_6 >> 8) & 0xF | (((s16)local_6 >> 4) & 0xF | ((local_6 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 062883
    local_5 = mem[0x004EAD + (s16)local_6] + local_5;            // 062883
    local_4 = t22;                                               // 062884
    local_6 = local_6 + 1;                                       // 062887
    SB = t24;                                                    // 062888
    goto L_062833;                                         // 062888
L_06288A:
    if ((s16)g_4E9E <= (s16)2) goto L_0628AF;     // 06288F
    t35 = local_4 + 0xFFFF + (local_5 >= local_1) + 0xFFFF + ((u16)(local_5 - local_1) >= local_2); // 06289A
    local_5 = local_5 + (u16)~local_1 + 1 - local_2;             // 06289A
    local_4 = t35;                                               // 06289B
    t41 = local_5;                                               // 0628A7
    t42 = local_4;                                               // 0628A7
    t44 = g_4E9E - 2;                                            // 0628A7
    t46 = ((s16)((u16)(g_4E9E - 2)) >> 0xC) & 0xF | (((s16)((u16)(g_4E9E - 2)) >> 8) & 0xF | (((s16)((u16)(g_4E9E - 2)) >> 4) & 0xF | ((g_4E9E + 0xFFFE & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0628A7
    local_7 = ((s16)((u16)(g_4E9E - 2)) >> 0xF);                 // 0628A7
    mem[(u16)(SP_entry + 0xFFF9 - 1)] = t44;                     // 0628A8
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1)] = t42;                 // 0628A9
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1)] = t41;             // 0628A9
    SB = t46;                                                    // 0628AA
    R1 = F_08FE84(local_10, local_9, local_8, local_7);          // 0628AA
    local_3 = R1;                                                // 0628AD
    goto L_0628C0;                                         // 0628AE
L_0628AF:
    t50 = local_5;                                               // 0628B9
    t51 = local_4;                                               // 0628B9
    t53 = g_4E9E;                                                // 0628B9
    t54 = ((s16)g_4E9E >> 0xC) & 0xF | (((s16)g_4E9E >> 8) & 0xF | (((s16)g_4E9E >> 4) & 0xF | ((g_4E9E & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0628B9
    local_7 = ((s16)g_4E9E >> 0xF);                              // 0628B9
    mem[(u16)(SP_entry + 0xFFF9 - 1)] = t53;                     // 0628BA
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1)] = t51;                 // 0628BB
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1)] = t50;             // 0628BB
    SB = t54;                                                    // 0628BC
    R1 = F_08FE84(local_10, local_9, local_8, local_7);          // 0628BC
    local_3 = R1;                                                // 0628BF
L_0628C0:
    g_4E9E = 0;                                                  // 0628C4
    R1 = local_3;                                                // 0628C7
    return;                                                     // 0628C7
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0628C8(void)
{
    frame_0 = BP;                                                // 0628C8
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0628CD
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0628D0
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0628D1
    mem[(u16)(SP_entry - 1)] = 0;                                // 0628D3
    mem[(u16)(SP_entry - 1)] = g_4E9D - 1;                       // 0628D9
    if ((s16)mem[(u16)(SP_entry - 1)] <= (s16)4) goto L_0628DF;     // 0628DC
    local_1 = 4;                                                 // 0628DE
L_0628DF:
    local_4 = 0;                                                 // 0628E0
L_0628E1:
    if ((s16)local_4 > (s16)local_1) goto L_0628FA;     // 0628E4
    t10 = local_2 + (((mem[0x004EC1 + (s16)local_4] + local_3 >> 16) & 1)); // 0628F4
    t12 = ((s16)local_4 >> 0xC) & 0xF | (((s16)local_4 >> 8) & 0xF | (((s16)local_4 >> 4) & 0xF | ((local_4 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0628F4
    local_3 = mem[0x004EC1 + (s16)local_4] + local_3;            // 0628F4
    local_2 = t10;                                               // 0628F5
    local_4 = local_4 + 1;                                       // 0628F8
    SB = t12;                                                    // 0628F9
    goto L_0628E1;                                         // 0628F9
L_0628FA:
    t22 = local_3;                                               // 062902
    t23 = local_2;                                               // 062902
    t25 = local_1 + 1;                                           // 062902
    t27 = ((s16)((u16)(local_1 + 1)) >> 0xC) & 0xF | (((s16)((u16)(local_1 + 1)) >> 8) & 0xF | (((s16)((u16)(local_1 + 1)) >> 4) & 0xF | ((local_1 + 1 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 062902
    local_5 = ((s16)((u16)(local_1 + 1)) >> 0xF);                // 062902
    mem[(u16)(SP_entry + 0xFFFB - 1)] = t25;                     // 062903
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1)] = t23;                 // 062904
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1)] = t22;             // 062904
    SB = t27;                                                    // 062905
    R1 = F_08FE84(local_8, local_7, local_6, local_5);           // 062905
    t29 = mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1 - 1 + 0xA)];   // 062908
    goto *(((t29 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1 - 1 + 0xB)]);  /* computed jump */ // 062908
}

// prologue, 0 caller(s); register inputs: R2; may write: R1 R2 R3 R4
void F_062925(void)
{
    frame_0 = BP;                                                // 062925
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 062928
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06292A
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06292A
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R4
void F_06292B(void)
{
    frame_0 = BP;                                                // 06292B
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062932
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062932
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R4
void F_062933(void)
{
    frame_0 = BP;                                                // 062933
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06293B
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06293B
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_06293C(void)
{
    frame_0 = BP;                                                // 06293C
    g_5080 = 0x3C;                                               // 062943
    g_5081 = 0x64;                                               // 062949
    F_080000();                                                  // 06294A
    g_50ED = 0;                                                  // 062950
    g_50EC = 0;                                                  // 062955
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062956
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062956
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_062957(void)
{
    frame_0 = BP;                                                // 062957
    g_4FE0 = 0;                                                  // 06295E
    g_4FDF = 0;                                                  // 062963
    g_4FD4 = 0;                                                  // 062968
    mem[(u16)(SP_entry - 1)] = 0;                                // 06296D
    F_062C99();                                                  // 06296E
    g_50F1 = 0;                                                  // 062975
    g_50F4 = 0;                                                  // 06297A
    g_50F5 = 0;                                                  // 06297F
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062980
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062980
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R4
void F_062994(void)
{
    frame_0 = BP;                                                // 062994
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06299C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06299C
}

// call, 1 caller(s); register inputs: -; may write: R1 R4
void F_06299D(void)
{
    frame_0 = BP;                                                // 06299D
    if (g_4FE5 == 0) goto L_0629AA;     // 0629A6
    local_1 = 0;                                                 // 0629A8
    goto L_0629AC;                                         // 0629A9
L_0629AA:
    local_1 = 1;                                                 // 0629AB
L_0629AC:
    R1 = local_1;                                                // 0629AE
    return;                                                     // 0629AE
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R4
void F_0629AF(void)
{
    frame_0 = BP;                                                // 0629AF
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0629B6
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0629B6
}

// prologue, 5 caller(s); register inputs: -; may write: R1 R4
void F_0629B7(void)
{
    frame_0 = BP;                                                // 0629B7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0629BE
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0629BE
}

// call, 7 caller(s); register inputs: -; may write: R3 R4
void F_0629BF(u16 arg_0)
{
    frame_0 = BP;                                                // 0629BF
    if ((s16)((u16)(mem[(u16)(SP_entry - 1 + 4)] + g_5081)) < 0) goto L_0629DB;     // 0629C9
    t2 = arg_0 + g_5081;                                         // 0629CF
    local_3 = arg_0 + g_5081;                                    // 0629CF
    local_2 = 0x64;                                              // 0629D2
    if ((s16)t2 <= (s16)0x64) goto L_0629D8;     // 0629D4
    local_1 = local_2;                                           // 0629D6
    goto L_0629DA;                                         // 0629D7
L_0629D8:
    local_1 = local_3;                                           // 0629D9
L_0629DA:
    goto L_0629DD;                                         // 0629DA
L_0629DB:
    local_1 = 0;                                                 // 0629DC
L_0629DD:
    g_5081 = local_1;                                            // 0629E1
    return;                                                     // 0629E3
}

// call, 3 caller(s); register inputs: -; may write: R3 R4
void F_0629E4(u16 arg_0)
{
    frame_0 = BP;                                                // 0629E4
    if ((s16)((u16)(mem[(u16)(SP_entry - 1 + 4)] + g_5080)) < 0) goto L_062A00;     // 0629EE
    t2 = arg_0 + g_5080;                                         // 0629F4
    local_3 = arg_0 + g_5080;                                    // 0629F4
    local_2 = 0x64;                                              // 0629F7
    if ((s16)t2 <= (s16)0x64) goto L_0629FD;     // 0629F9
    local_1 = local_2;                                           // 0629FB
    goto L_0629FF;                                         // 0629FC
L_0629FD:
    local_1 = local_3;                                           // 0629FE
L_0629FF:
    goto L_062A02;                                         // 0629FF
L_062A00:
    local_1 = 0;                                                 // 062A01
L_062A02:
    g_5080 = local_1;                                            // 062A06
    return;                                                     // 062A08
}

// call, 1 caller(s); register inputs: -; may write: R3 R4
void F_062A09(u16 arg_0)
{
    frame_0 = BP;                                                // 062A09
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] < 0) goto L_062A1D;     // 062A0F
    t1 = arg_0;                                                  // 062A11
    local_3 = arg_0;                                             // 062A11
    local_2 = 0x64;                                              // 062A14
    if ((s16)t1 <= (s16)0x64) goto L_062A1A;     // 062A16
    local_1 = local_2;                                           // 062A18
    goto L_062A1C;                                         // 062A19
L_062A1A:
    local_1 = local_3;                                           // 062A1B
L_062A1C:
    goto L_062A1F;                                         // 062A1C
L_062A1D:
    local_1 = 0;                                                 // 062A1E
L_062A1F:
    g_5081 = local_1;                                            // 062A23
    return;                                                     // 062A25
}

// call, 1 caller(s); register inputs: -; may write: R3 R4
void F_062A26(u16 arg_0)
{
    frame_0 = BP;                                                // 062A26
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] < 0) goto L_062A3A;     // 062A2C
    t1 = arg_0;                                                  // 062A2E
    local_3 = arg_0;                                             // 062A2E
    local_2 = 0x64;                                              // 062A31
    if ((s16)t1 <= (s16)0x64) goto L_062A37;     // 062A33
    local_1 = local_2;                                           // 062A35
    goto L_062A39;                                         // 062A36
L_062A37:
    local_1 = local_3;                                           // 062A38
L_062A39:
    goto L_062A3C;                                         // 062A39
L_062A3A:
    local_1 = 0;                                                 // 062A3B
L_062A3C:
    g_5080 = local_1;                                            // 062A40
    return;                                                     // 062A42
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R4
void F_062A43(void)
{
    frame_0 = BP;                                                // 062A43
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062A4A
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062A4A
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_062A4B(void)
{
    frame_0 = BP;                                                // 062A4B
    R1 = F_07976E();                                             // 062A4F
    mem[(u16)(SP_entry - 1 - 9)] = R1;                           // 062A51
    mem[(u16)(SP_entry - 1 - 8)] = R2;                           // 062A52
    R1 = F_0629B7();                                             // 062A53
    if ((s16)R1 <= (s16)0x32) goto L_062A5B;     // 062A56
    R1 = F_0629AF();                                             // 062A57
    if ((s16)R1 > (s16)0x32) goto L_062A7F;     // 062A5A
L_062A5B:
    t2 = local_10 - g_50B7;                                      // 062A62
    t3 = local_9 + (u16)~g_50B8 + (local_10 >= g_50B7);          // 062A62
    local_7 = local_9 + (u16)~g_50B8 + (local_10 >= g_50B7);     // 062A62
    local_8 = t2;                                                // 062A63
    R2 = 0x50B7;                                                 // 062A65
    if (t3 < 0) goto L_062A7E;     // 062A65
    if (local_7 != 0) goto L_062A6C;     // 062A68
    if (local_8 <= 0xD) goto L_062A7E;     // 062A6B
L_062A6C:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 062A6C
    if (R1 != 0) goto L_062A7E;     // 062A6F
    if (g_4E9C != 0) goto L_062A7E;     // 062A75
    if (g_4F7B == 0) goto L_062A7E;     // 062A7B
    R1 = F_087940();                                             // 062A7C
L_062A7E:
    goto L_062AA2;                                         // 062A7E
L_062A7F:
    if ((g_4FE0 & 2) == 0) goto L_062AA2;     // 062A85
    if (g_50EC != 0) goto L_062AA2;     // 062A8B
    g_4FE0 = g_4FE0 & 0xFFFD;                                    // 062A95
    g_50ED = 1;                                                  // 062A9A
    t10 = local_9;                                               // 062AA0
    g_509D = local_10;                                           // 062AA0
    g_509E = t10;                                                // 062AA1
L_062AA2:
    if (g_50EC != 0) goto L_062AAA;     // 062AA7
    goto L_062AEA;                                         // 062AA8
L_062AAA:
    t13 = local_10 - g_509B;                                     // 062AB1
    t14 = local_9 + (u16)~g_509C + (local_10 >= g_509B);         // 062AB1
    local_5 = local_9 + (u16)~g_509C + (local_10 >= g_509B);     // 062AB1
    local_6 = t13;                                               // 062AB2
    if (t14 < 0) goto L_062AE1;     // 062AB4
    if (local_5 != 0) goto L_062ABC;     // 062AB7
    if (local_6 <= 0x3840) goto L_062AE1;     // 062ABB
L_062ABC:
    g_50EC = 0;                                                  // 062AC0
    local_11 = 0x64;                                             // 062AC6
    F_0629BF(local_11);                                          // 062AC7
    g_4FE0 = g_4FE0 & 0xFFFD;                                    // 062AD3
    t21 = local_9;                                               // 062AD9
    g_509D = local_10;                                           // 062AD9
    g_509E = t21;                                                // 062ADA
    g_50ED = 1;                                                  // 062ADF
    goto L_062AEA;                                         // 062AE0
L_062AE1:
    g_4FE0 = g_4FE0 | 2;                                         // 062AE9
L_062AEA:
    if ((s16)g_5081 <= (s16)0xE) goto L_062AF2;     // 062AEF
    goto L_062B32;                                         // 062AF0
L_062AF2:
    g_5082 = 0x50;                                               // 062AF7
    g_5083 = 0x14;                                               // 062AFC
    g_5084 = 0x14;                                               // 062B01
    g_4FE2 = 0;                                                  // 062B06
    g_50E9 = 1;                                                  // 062B0B
    if (g_5081 != 0) goto L_062B32;     // 062B11
    if (g_50EC != 0) goto L_062B32;     // 062B17
    g_4FE0 = g_4FE0 | 2;                                         // 062B20
    g_5081 = 5;                                                  // 062B25
    g_50EC = 1;                                                  // 062B2A
    t27 = local_9;                                               // 062B30
    g_509B = local_10;                                           // 062B30
    g_509C = t27;                                                // 062B31
L_062B32:
    if (g_50ED == 0) goto L_062B72;     // 062B37
    t30 = local_10 - g_509D;                                     // 062B3F
    t31 = local_9 + (u16)~g_509E + (local_10 >= g_509D);         // 062B3F
    local_3 = local_9 + (u16)~g_509E + (local_10 >= g_509D);     // 062B3F
    local_4 = t30;                                               // 062B40
    if (t31 < 2) goto L_062B72;     // 062B42
    if (local_3 != 2) goto L_062B4A;     // 062B45
    if (local_4 <= 0xA2FF) goto L_062B72;     // 062B49
L_062B4A:
    g_50ED = g_50ED;                                             // 062B51
    g_50ED = 0;                                                  // 062B56
    g_50E8 = g_4381;                                             // 062B5E
    local_11 = 0x64;                                             // 062B64
    F_0629BF(local_11);                                          // 062B65
    g_4FE0 = g_4FE0 & 0xFFFD;                                    // 062B71
L_062B72:
    R1 = F_080027();                                             // 062B72
    if ((s16)R1 <= (s16)0x4B) goto L_062BA3;     // 062B76
    t43 = local_10 - g_50BF;                                     // 062B7E
    t44 = local_9 + (u16)~g_50C0 + (local_10 >= g_50BF);         // 062B7E
    local_1 = local_9 + (u16)~g_50C0 + (local_10 >= g_50BF);     // 062B7E
    local_2 = t43;                                               // 062B7F
    if (t44 < 0) goto L_062BA3;     // 062B81
    if (local_1 != 0) goto L_062B88;     // 062B84
    if (local_2 <= 0xA) goto L_062BA3;     // 062B87
L_062B88:
    if (g_50ED != 0) goto L_062B9C;     // 062B8D
    if (g_50EC != 0) goto L_062B9C;     // 062B93
    local_11 = 0xFFF6;                                           // 062B98
    F_0629BF(local_11);                                          // 062B99
L_062B9C:
    t49 = local_9;                                               // 062BA1
    g_50BF = local_10;                                           // 062BA1
    g_50C0 = t49;                                                // 062BA2
L_062BA3:
    local_11 = g_50E8;                                           // 062BAA
    R1 = F_08E66F(local_11);                                     // 062BAB
    if (R1 > 0x1388) goto L_062BB3;     // 062BB0
    goto L_062C03;                                         // 062BB1
L_062BB3:
    g_50E8 = g_4381;                                             // 062BBA
    if ((s16)g_5081 > (s16)0x31) goto L_062BFE;     // 062BC0
    if (g_50ED != 0) goto L_062BD5;     // 062BC6
    if (g_50EC != 0) goto L_062BD5;     // 062BCC
    local_11 = 0xFFFF;                                           // 062BD1
    F_0629BF(local_11);                                          // 062BD2
L_062BD5:
    g_50EE = g_50EE + 1;                                         // 062BDD
    if ((s16)g_50EE <= (s16)0xB) goto L_062BFD;     // 062BE3
    if (g_50ED != 0) goto L_062BFD;     // 062BE9
    if (g_50EC != 0) goto L_062BFD;     // 062BEF
    g_50EE = 0;                                                  // 062BF4
    local_11 = 5;                                                // 062BF9
    F_08003F(local_11);                                          // 062BFA
L_062BFD:
    goto L_062C03;                                         // 062BFD
L_062BFE:
    g_50EE = 0;                                                  // 062C02
L_062C03:
    if ((s16)g_5081 > (s16)0x32) goto L_062C13;     // 062C08
    g_4FE0 = g_4FE0 | 2;                                         // 062C11
    goto L_062C23;                                         // 062C12
L_062C13:
    if (g_50EC != 0) goto L_062C23;     // 062C18
    g_4FE0 = g_4FE0 & 0xFFFD;                                    // 062C22
L_062C23:
    return;                                                     // 062C24
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_062C25(void)
{
    frame_0 = BP;                                                // 062C25
    R1 = F_07976E();                                             // 062C29
    mem[(u16)(SP_entry - 1 - 5)] = R1;                           // 062C2B
    mem[(u16)(SP_entry - 1 - 4)] = R2;                           // 062C2C
    t2 = mem[(u16)(SP_entry - 1 - 5)] - g_50BB;                  // 062C34
    t3 = mem[(u16)(SP_entry - 1 - 4)] + (u16)~g_50BC + (mem[(u16)(SP_entry - 1 - 5)] >= g_50BB); // 062C34
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 - 4)] + (u16)~g_50BC + (mem[(u16)(SP_entry - 1 - 5)] >= g_50BB); // 062C34
    mem[(u16)(SP_entry - 1 - 3)] = t2;                           // 062C35
    if (t3 < 0) goto L_062C4D;     // 062C37
    if (local_3 != 0) goto L_062C3E;     // 062C3A
    if (local_4 <= 0x28) goto L_062C4D;     // 062C3D
L_062C3E:
    t8 = local_5;                                                // 062C43
    g_50BB = local_6;                                            // 062C43
    g_50BC = t8;                                                 // 062C44
    local_7 = 0xFFFF;                                            // 062C49
    F_0629E4(local_7);                                           // 062C4A
L_062C4D:
    R1 = F_0629B7();                                             // 062C4D
    if ((s16)R1 > (s16)9) goto L_062C77;     // 062C50
    t11 = local_6 - g_50BD;                                      // 062C58
    t12 = local_5 + (u16)~g_50BE + (local_6 >= g_50BD);          // 062C58
    local_1 = local_5 + (u16)~g_50BE + (local_6 >= g_50BD);      // 062C58
    local_2 = t11;                                               // 062C59
    if (t12 < 0) goto L_062C77;     // 062C5B
    if (local_1 != 0) goto L_062C62;     // 062C5E
    if (local_2 <= 0x28) goto L_062C77;     // 062C61
L_062C62:
    t17 = local_5;                                               // 062C67
    g_50BD = local_6;                                            // 062C67
    g_50BE = t17;                                                // 062C68
    if (g_50ED != 0) goto L_062C77;     // 062C6E
    local_7 = 0xFFF6;                                            // 062C73
    F_0629BF(local_7);                                           // 062C74
L_062C77:
    R1 = F_0629B7();                                             // 062C77
    if ((s16)R1 > (s16)0x32) goto L_062C85;     // 062C7A
    g_4FE0 = g_4FE0 | 1;                                         // 062C83
    goto L_062C8F;                                         // 062C84
L_062C85:
    g_4FE0 = g_4FE0 & 0xFFFE;                                    // 062C8E
L_062C8F:
    return;                                                     // 062C90
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R4
void F_062C91(void)
{
    frame_0 = BP;                                                // 062C91
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062C98
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062C98
}

// prologue, 4 caller(s); register inputs: -; may write: R3 R4
void F_062C99(void)
{
    frame_0 = BP;                                                // 062C99
    g_4FE5 = mem[(u16)(SP_entry - 1 + 4)];                       // 062CA0
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 062CA1
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062CA1
}

// prologue, 5 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_062CA2(void)
{
    frame_0 = BP;                                                // 062CA2
    R1 = F_080105();                                             // 062CA5
    R1 = F_062A4B();                                             // 062CA7
    R1 = F_062C25();                                             // 062CA9
    if (g_53FC == 4) goto L_062CBD;     // 062CB0
    if (g_53FC == 5) goto L_062CBD;     // 062CB6
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 062CB7
    if (R1 != 0) goto L_062CBD;     // 062CBA
    R1 = F_067975();  /* register inputs: R2 */                  // 062CBB
L_062CBD:
    return;                                                     // 062CBD
}

// prologue, 20 caller(s); register inputs: -; may write: R3 R4
void F_062CBE(void)
{
    frame_0 = BP;                                                // 062CBE
    g_50F1 = mem[(u16)(SP_entry - 1 + 4)];                       // 062CC5
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 062CC6
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062CC6
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_062CC7(void)
{
    frame_0 = BP;                                                // 062CC7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 062CCA
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 062CCA
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06340D(void)
{
    frame_0 = BP;                                                // 06340D
    R1 = F_079A62();                                             // 063410
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 063412
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 063412
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063413(void)
{
    frame_0 = BP;                                                // 063413
    R1 = F_082185();                                             // 063416
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 063418
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 063418
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063419(void)
{
    frame_0 = BP;                                                // 063419
    R1 = F_062287();                                             // 06341C
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06341E
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06341E
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06341F(void)
{
    frame_0 = BP;                                                // 06341F
    R1 = F_06A633();                                             // 063422
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 063424
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 063424
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063425(void)
{
    frame_0 = BP;                                                // 063425
    R1 = F_069365();                                             // 063428
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06342A
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06342A
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06342B(void)
{
    frame_0 = BP;                                                // 06342B
    R1 = F_063756();                                             // 06342E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 063430
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 063430
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063472(void)
{
    frame_0 = BP;                                                // 063472
    R1 = F_07976E();                                             // 063476
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 063478
    mem[(u16)(SP_entry - 1)] = R2;                               // 063479
    t1 = mem[(u16)(SP_entry - 1)];                               // 06347F
    g_50DD = mem[(u16)(SP_entry - 1 - 1)];                       // 06347F
    g_50DE = t1;                                                 // 063480
    t3 = g_50DE;                                                 // 063489
    g_50DB = g_50DD;                                             // 063489
    g_50DC = t3;                                                 // 06348A
    t6 = g_50DC;                                                 // 063493
    g_50D9 = g_50DB;                                             // 063493
    g_50DA = t6;                                                 // 063494
    t9 = g_50DA;                                                 // 06349D
    g_50D7 = g_50D9;                                             // 06349D
    g_50D8 = t9;                                                 // 06349E
    t12 = g_50D8;                                                // 0634A7
    g_50D5 = g_50D7;                                             // 0634A7
    g_50D6 = t12;                                                // 0634A8
    t15 = g_50D6;                                                // 0634B1
    g_50D3 = g_50D5;                                             // 0634B1
    g_50D4 = t15;                                                // 0634B2
    t18 = g_50D4;                                                // 0634BB
    g_50D1 = g_50D3;                                             // 0634BB
    g_50D2 = t18;                                                // 0634BC
    t21 = g_50D2;                                                // 0634C5
    g_50CF = g_50D1;                                             // 0634C5
    g_50D0 = t21;                                                // 0634C6
    t24 = g_50D0;                                                // 0634CF
    g_50CD = g_50CF;                                             // 0634CF
    g_50CE = t24;                                                // 0634D0
    t27 = g_50CE;                                                // 0634D9
    g_50CB = g_50CD;                                             // 0634D9
    g_50CC = t27;                                                // 0634DA
    t30 = g_50CC;                                                // 0634E3
    g_50C9 = g_50CB;                                             // 0634E3
    g_50CA = t30;                                                // 0634E4
    t33 = g_50CA;                                                // 0634ED
    g_50C7 = g_50C9;                                             // 0634ED
    g_50C8 = t33;                                                // 0634EE
    t36 = g_50C8;                                                // 0634F7
    g_50C5 = g_50C7;                                             // 0634F7
    g_50C6 = t36;                                                // 0634F8
    t39 = g_50C6;                                                // 063501
    g_50C3 = g_50C5;                                             // 063501
    g_50C4 = t39;                                                // 063502
    t42 = g_50C4;                                                // 06350B
    g_50C1 = g_50C3;                                             // 06350B
    g_50C2 = t42;                                                // 06350C
    t45 = g_50C2;                                                // 063515
    g_50BF = g_50C1;                                             // 063515
    g_50C0 = t45;                                                // 063516
    t48 = g_50C0;                                                // 06351F
    g_50BD = g_50BF;                                             // 06351F
    g_50BE = t48;                                                // 063520
    t51 = g_50BE;                                                // 063529
    g_50BB = g_50BD;                                             // 063529
    g_50BC = t51;                                                // 06352A
    t54 = g_50BC;                                                // 063533
    g_50B9 = g_50BB;                                             // 063533
    g_50BA = t54;                                                // 063534
    t57 = g_50BA;                                                // 06353D
    g_50B7 = g_50B9;                                             // 06353D
    g_50B8 = t57;                                                // 06353E
    t60 = g_50B8;                                                // 063547
    g_50B5 = g_50B7;                                             // 063547
    g_50B6 = t60;                                                // 063548
    t63 = g_50B6;                                                // 063551
    g_50B3 = g_50B5;                                             // 063551
    g_50B4 = t63;                                                // 063552
    t66 = g_50B4;                                                // 06355B
    g_50B1 = g_50B3;                                             // 06355B
    g_50B2 = t66;                                                // 06355C
    t69 = g_50B2;                                                // 063565
    g_50AF = g_50B1;                                             // 063565
    g_50B0 = t69;                                                // 063566
    t72 = g_50B0;                                                // 06356F
    g_50AD = g_50AF;                                             // 06356F
    g_50AE = t72;                                                // 063570
    t75 = g_50AE;                                                // 063579
    g_50AB = g_50AD;                                             // 063579
    g_50AC = t75;                                                // 06357A
    t78 = g_50AC;                                                // 063583
    g_50A9 = g_50AB;                                             // 063583
    g_50AA = t78;                                                // 063584
    t81 = g_50AA;                                                // 06358D
    g_50A7 = g_50A9;                                             // 06358D
    g_50A8 = t81;                                                // 06358E
    t84 = mem[(u16)(SP_entry - 1)];                              // 063594
    g_50E3 = mem[(u16)(SP_entry - 1 - 1)];                       // 063594
    g_50E4 = t84;                                                // 063595
    t86 = g_50E4;                                                // 06359E
    g_50E1 = g_50E3;                                             // 06359E
    g_50E2 = t86;                                                // 06359F
    g_50E8 = g_4381;                                             // 0635A7
    g_50E7 = g_50E8;                                             // 0635AF
    g_50E6 = g_50E7;                                             // 0635B7
    g_50E5 = g_50E6;                                             // 0635BF
    t96 = mem[(u16)(SP_entry - 1 + 2)];                          // 0635C1
    goto *(((t96 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0635C1
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0635C2(void)
{
    frame_0 = BP;                                                // 0635C2
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0635C7
L_0635C8:
    if ((s16)local_4 > (s16)0x1F) goto L_0635EC;     // 0635CA
    local_3 = 0;                                                 // 0635CC
    local_2 = 0x51DA;                                            // 0635CF
    local_1 = 0;                                                 // 0635D1
    t2 = local_4;                                                // 0635D7
    local_5 = ((s16)local_4 >> 0xF);                             // 0635D7
    mem[(u16)(SP_entry + 0xFFFB - 1)] = t2;                      // 0635D8
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1)] = 0;                   // 0635DB
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1)] = 0xA;             // 0635DB
    R1 = F_091EFB();                                             // 0635DC
    mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 1)] = local_3; // 0635E7
    local_4 = local_4 + 1;                                       // 0635EA
    goto L_0635C8;                                         // 0635EB
L_0635EC:
    return;                                                     // 0635ED
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0635EE(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7, u16 arg_8, u16 arg_9, u16 arg_10)
{
    frame_0 = BP;                                                // 0635EE
    R1 = F_07976E();                                             // 0635F2
    mem[(u16)(SP_entry - 1 - 0x22)] = R1;                        // 0635F4
    mem[(u16)(SP_entry - 1 - 0x21)] = R2;                        // 0635F5
    if ((s16)mem[(u16)(SP_entry - 1 + 6)] <= (s16)0x1F) goto L_0635FC;     // 0635F8
    R1 = 0;                                                      // 0635FB
    return;                                                     // 0635FB
L_0635FC:
    if (arg_1 == 0) goto L_06360B;     // 0635FE
    if (arg_1 != 1) goto L_063604;     // 063601
    goto L_06370A;                                         // 063602
L_063604:
    if (arg_1 != 2) goto L_063609;     // 063606
    goto L_063728;                                         // 063607
L_063609:
    goto L_06374F;                                         // 063609
L_06360B:
    local_32 = arg_0;                                            // 06360C
    local_31 = 0x51DA;                                           // 06360F
    local_30 = 0;                                                // 063611
    t6 = arg_2;                                                  // 063617
    t7 = ((s16)arg_2 >> 0xC) & 0xF | (((s16)arg_2 >> 8) & 0xF | (((s16)arg_2 >> 4) & 0xF | ((arg_2 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063617
    local_36 = ((s16)arg_2 >> 0xF);                              // 063617
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t6;                      // 063618
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 06361B
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 0xA;             // 06361B
    R1 = F_091EFB();                                             // 06361C
    mem[((R2 + local_30 + (((R1 + local_31 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_31)] = local_32; // 063625
    local_29 = 1;                                                // 063627
    local_28 = 0x51DA;                                           // 06362A
    local_27 = 0;                                                // 06362C
    t20 = arg_2;                                                 // 063632
    t21 = ((s16)arg_2 >> 0xC) & 0xF | (((s16)arg_2 >> 8) & 0xF | (((s16)arg_2 >> 4) & 0xF | ((arg_2 & 0xF | t7 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063632
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 063632
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1)] = t20; // 063633
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063636
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 063636
    R1 = F_091EFB();                                             // 063637
    mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 1)] = local_29; // 063642
    t34 = (u16)(arg_3 << 1) + local_35;                          // 06364A
    t37 = (((((t21 << 4 | arg_3 >> 0xC) & 0xF) << 1 | arg_4 >> 0xF) & 0xF) << 1 | arg_3 >> 0xF) & 0xF; // 06364A
    local_25 = (u16)(arg_4 << 1 | ((t21 << 4 | arg_3 >> 0xC) & 0xF) >> 3) + local_34 + ((((u16)(arg_3 << 1) + local_35 >> 16) & 1)); // 06364A
    local_26 = t34;                                              // 06364B
    local_24 = 0x51DA;                                           // 06364E
    local_23 = 0;                                                // 063650
    t41 = arg_2;                                                 // 063656
    t42 = ((s16)arg_2 >> 0xC) & 0xF | (((s16)arg_2 >> 8) & 0xF | (((s16)arg_2 >> 4) & 0xF | ((arg_2 & 0xF | t37 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063656
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 063656
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t41; // 063657
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06365A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06365A
    R1 = F_091EFB();                                             // 06365B
    t45 = R2 + local_23 + (((R1 + local_24 >> 16) & 1)) + ((u16)(R1 + local_24) >= 0xFFFE) & 0x3F; // 063666
    t47 = R1 + local_24 + 2;                                     // 063666
    mem[((R2 + local_23 + (((R1 + local_24 >> 16) & 1)) + ((u16)(R1 + local_24) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_24 + 2)] = local_26; // 063666
    mem[((t45 + (t47 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t47 + 1)] = local_25; // 063668
    t57 = arg_5;                                                 // 06366D
    local_22 = arg_6 << 1 | ((t42 << 4 | arg_5 >> 0xC) & 0xF) >> 3; // 06366D
    local_21 = t57 << 1;                                         // 06366F
    local_20 = 0x51DA;                                           // 063672
    local_19 = 0;                                                // 063674
    t63 = arg_2;                                                 // 06367A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 06367A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t63; // 06367B
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06367E
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06367E
    R1 = F_091EFB();                                             // 06367F
    t67 = R2 + local_19 + (((R1 + local_20 >> 16) & 1)) + ((u16)(R1 + local_20) >= 0xFFFC) & 0x3F; // 06368A
    t69 = R1 + local_20 + 4;                                     // 06368A
    mem[((R2 + local_19 + (((R1 + local_20 >> 16) & 1)) + ((u16)(R1 + local_20) >= 0xFFFC) & 0x3F) << 0x10) + (u16)(R1 + local_20 + 4)] = local_21; // 06368A
    mem[((t67 + (t69 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t69 + 1)] = local_22; // 06368C
    local_18 = arg_7;                                            // 06368E
    local_17 = 0x51DA;                                           // 063691
    local_16 = 0;                                                // 063693
    t83 = arg_2;                                                 // 063699
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 063699
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t83; // 06369A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06369D
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06369D
    R1 = F_091EFB();                                             // 06369E
    mem[((R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + ((u16)(R1 + local_17) >= 0xFFFA) & 0x3F) << 0x10) + (u16)(R1 + local_17 + 6)] = local_18; // 0636A9
    local_15 = arg_8;                                            // 0636AB
    local_14 = 0x51DA;                                           // 0636AE
    local_13 = 0;                                                // 0636B0
    t100 = arg_2;                                                // 0636B6
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 0636B6
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t100; // 0636B7
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0636BA
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0636BA
    R1 = F_091EFB();                                             // 0636BB
    mem[((R2 + local_13 + (((R1 + local_14 >> 16) & 1)) + ((u16)(R1 + local_14) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_14 + 7)] = local_15; // 0636C6
    local_12 = arg_9;                                            // 0636C8
    local_11 = 0x51DA;                                           // 0636CB
    local_10 = 0;                                                // 0636CD
    t117 = arg_2;                                                // 0636D3
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 0636D3
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t117; // 0636D4
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0636D7
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0636D7
    R1 = F_091EFB();                                             // 0636D8
    mem[((R2 + local_10 + (((R1 + local_11 >> 16) & 1)) + ((u16)(R1 + local_11) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + local_11 + 8)] = local_12; // 0636E3
    local_9 = arg_10;                                            // 0636E5
    local_8 = 0x51DA;                                            // 0636E8
    local_7 = 0;                                                 // 0636EA
    t134 = arg_2;                                                // 0636F0
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_2 >> 0xF); // 0636F0
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t134; // 0636F1
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0636F4
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0636F4
    R1 = F_091EFB();                                             // 0636F5
    mem[((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + ((u16)(R1 + local_8) >= 0xFFF7) & 0x3F) << 0x10) + (u16)(R1 + local_8 + 9)] = local_9; // 063700
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = 0x1B; // 063704
    R1 = F_05D2E5(local_36);                                     // 063705
    goto L_06374F;                                         // 063708
L_06370A:
    local_6 = 0;                                                 // 06370B
    local_5 = 0x51DA;                                            // 06370E
    local_4 = 0;                                                 // 063710
    t148 = arg_2;                                                // 063716
    t149 = ((s16)arg_2 >> 0xC) & 0xF | (((s16)arg_2 >> 8) & 0xF | (((s16)arg_2 >> 4) & 0xF | ((arg_2 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063716
    local_36 = ((s16)arg_2 >> 0xF);                              // 063716
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t148;                    // 063717
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 06371A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 0xA;             // 06371A
    R1 = F_091EFB();                                             // 06371B
    mem[((R2 + local_4 + (((R1 + local_5 >> 16) & 1)) + ((u16)(R1 + local_5) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_5 + 1)] = local_6; // 063726
    SB = t149;                                                   // 063727
    goto L_06374F;                                         // 063727
L_063728:
    local_33 = 0;                                                // 063729
L_06372A:
    if ((s16)local_33 > (s16)0x1F) goto L_06374E;     // 06372C
    local_3 = 0;                                                 // 06372E
    local_2 = 0x51DA;                                            // 063731
    local_1 = 0;                                                 // 063733
    t162 = local_33;                                             // 063739
    t163 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063739
    local_36 = ((s16)local_33 >> 0xF);                           // 063739
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t162;                    // 06373A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 06373D
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 0xA;             // 06373D
    R1 = F_091EFB();                                             // 06373E
    mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 1)] = local_3; // 063749
    local_33 = local_33 + 1;                                     // 06374C
    SB = t163;                                                   // 06374D
    goto L_06372A;                                         // 06374D
L_06374E:
    goto L_06374F;                                         // 06374E
L_06374F:
    R1 = F_08F61B();                                             // 06374F
    R1 = 1;                                                      // 063753
    return;                                                     // 063753
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063756(void)
{
    frame_0 = BP;                                                // 063756
    R1 = F_07976E();                                             // 06375A
    mem[(u16)(SP_entry - 1 - 0x17)] = R1;                        // 06375C
    mem[(u16)(SP_entry - 1 - 0x16)] = R2;                        // 06375D
    mem[(u16)(SP_entry - 1 - 0x1B)] = SP_entry - 1 - 0x15;       // 063764
    mem[(u16)(SP_entry - 1 - 0x1A)] = 0;                         // 063765
    t1 = mem[(u16)(SP_entry - 1 - 0x16)];                        // 06376A
    mem[(u16)(SP_entry - 1 - 0x19)] = mem[(u16)(SP_entry - 1 - 0x17)]; // 06376A
    mem[(u16)(SP_entry - 1 - 0x18)] = t1;                        // 06376B
    R1 = F_075E50(local_28, local_27);                           // 06376C
    mem[(u16)(SP_entry - 1 - 0x1B)] = 0;                         // 063771
    mem[(u16)(SP_entry - 1 - 0x1A)] = 3;                         // 063775
    mem[(u16)(SP_entry - 1 - 0x19)] = SP_entry - 1 - 0x15;       // 06377B
    mem[(u16)(SP_entry - 1 - 0x18)] = 0;                         // 06377C
    R1 = F_091731(local_28, local_27, local_26, local_25);       // 06377D
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 063781
L_063782:
    if ((s16)local_5 <= (s16)3) goto L_063787;     // 063784
    goto L_06380E;                                         // 063785
L_063787:
    local_4 = 0x51DA;                                            // 063789
    local_3 = 0;                                                 // 06378B
    t4 = local_5;                                                // 063791
    t5 = ((s16)local_5 >> 0xC) & 0xF | (((s16)local_5 >> 8) & 0xF | (((s16)local_5 >> 4) & 0xF | ((local_5 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063791
    local_25 = ((s16)local_5 >> 0xF);                            // 063791
    mem[(u16)(SP_entry + 0xFFE7 - 1)] = t4;                      // 063792
    mem[(u16)(SP_entry + 0xFFE7 - 1 - 1)] = 0;                   // 063795
    mem[(u16)(SP_entry + 0xFFE7 - 1 - 1 - 1)] = 0xA;             // 063795
    R1 = F_091EFB();                                             // 063796
    SB = t5;                                                     // 0637A2
    if (mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 1)] == 0) goto L_0637E0;     // 0637A2
    local_28 = SP_entry - 0x16;                                  // 0637A9
    local_27 = 0;                                                // 0637AA
    local_2 = 0x51DA;                                            // 0637AD
    local_1 = 0;                                                 // 0637AF
    t9 = local_5;                                                // 0637B5
    t10 = ((s16)local_5 >> 0xC) & 0xF | (((s16)local_5 >> 8) & 0xF | (((s16)local_5 >> 4) & 0xF | ((local_5 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0637B5
    local_29 = ((s16)local_5 >> 0xF);                            // 0637B5
    mem[(u16)(SP_entry + 0xFFE3 - 1)] = t9;                      // 0637B6
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1)] = 0;                   // 0637B9
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1)] = 0xA;             // 0637B9
    R1 = F_091EFB();                                             // 0637BA
    t15 = mem[(((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFE) & 0x3F) + (R1 + local_2 == 0xFFFD) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 3)]; // 0637C8
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 7)] = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 2)]; // 0637C8
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 8)] = t15;     // 0637C9
    SB = t10;                                                    // 0637CA
    R1 = F_075E50(local_28, local_27);                           // 0637CA
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 5)] = 2;       // 0637CF
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 6)] = local_5 + 6; // 0637D4
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 7)] = SP_entry - 0x16; // 0637DA
    mem[(u16)(SP_entry + 0xFFE3 - 1 - 1 - 1 - 1 + 8)] = 0;       // 0637DB
    R1 = F_091731(local_28, local_27, local_26, local_25);       // 0637DC
    goto L_063809;                                         // 0637DF
L_0637E0:
    local_29 = SP_entry - 0x16;                                  // 0637E6
    local_28 = 0;                                                // 0637E7
    local_27 = 0xA3B6;                                           // 0637ED
    local_26 = 9;                                                // 0637EE
    local_25 = local_5;                                          // 0637F2
    R1 = F_081380(local_29, local_28, local_27, local_26);       // 0637F3
    local_28 = 0;                                                // 0637F9
    local_27 = local_5 + 6;                                      // 0637FE
    local_26 = SP_entry - 0x16;                                  // 063804
    local_25 = 0;                                                // 063805
    R1 = F_091731(local_28, local_27, local_26, local_25);       // 063806
L_063809:
    local_5 = local_5 + 1;                                       // 06380B
    goto L_063782;                                         // 06380C
L_06380E:
    return;                                                     // 06380F
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_063810(void)
{
    frame_0 = BP;                                                // 063810
    R1 = F_07976E();                                             // 063814
    mem[(u16)(SP_entry - 1 - 0x34)] = R1;                        // 063816
    mem[(u16)(SP_entry - 1 - 0x33)] = R2;                        // 063817
    mem[(u16)(SP_entry - 1 - 0x32)] = 0;                         // 063819
L_06381A:
    if ((s16)local_51 <= (s16)0x1F) goto L_06381F;     // 06381C
    goto L_063A53;                                         // 06381D
L_06381F:
    local_42 = 0x51DA;                                           // 063821
    local_41 = 0;                                                // 063823
    t2 = local_51;                                               // 063829
    t3 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063829
    local_54 = ((s16)local_51 >> 0xF);                           // 063829
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t2;                      // 06382A
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 06382D
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 06382D
    R1 = F_091EFB();                                             // 06382E
    SB = t3;                                                     // 06383A
    if (mem[((R2 + local_41 + (((R1 + local_42 >> 16) & 1)) + ((u16)(R1 + local_42) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_42 + 1)] != 0) goto L_06383D;     // 06383A
    goto L_063A4E;                                         // 06383B
L_06383D:
    local_40 = 0x51DA;                                           // 06383F
    local_39 = 0;                                                // 063841
    t7 = local_51;                                               // 063847
    t8 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063847
    local_54 = ((s16)local_51 >> 0xF);                           // 063847
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t7;                      // 063848
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 06384B
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 06384B
    R1 = F_091EFB();                                             // 06384C
    t16 = mem[(((R2 + local_39 + (((R1 + local_40 >> 16) & 1)) + ((u16)(R1 + local_40) >= 0xFFFE) & 0x3F) + (R1 + local_40 == 0xFFFD) & 0x3F) << 0x10) + (u16)(R1 + local_40 + 3)]; // 063858
    local_50 = mem[((R2 + local_39 + (((R1 + local_40 >> 16) & 1)) + ((u16)(R1 + local_40) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_40 + 2)]; // 063858
    local_49 = t16;                                              // 063859
    local_38 = 0x51DA;                                           // 06385C
    local_37 = 0;                                                // 06385E
    t22 = local_51;                                              // 063864
    t23 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t8 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063864
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 063864
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1)] = t22; // 063865
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063868
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 063868
    R1 = F_091EFB();                                             // 063869
    t31 = mem[(((R2 + local_37 + (((R1 + local_38 >> 16) & 1)) + ((u16)(R1 + local_38) >= 0xFFFC) & 0x3F) + (R1 + local_38 == 0xFFFB) & 0x3F) << 0x10) + (u16)(R1 + local_38 + 5)]; // 063875
    local_48 = mem[((R2 + local_37 + (((R1 + local_38 >> 16) & 1)) + ((u16)(R1 + local_38) >= 0xFFFC) & 0x3F) << 0x10) + (u16)(R1 + local_38 + 4)]; // 063875
    local_47 = t31;                                              // 063876
    local_36 = local_53;                                         // 063878
    t39 = local_52;                                              // 06387A
    local_35 = local_52;                                         // 06387A
    t43 = local_50 + local_48;                                   // 06387F
    t44 = local_49 + local_47 + (((local_50 + local_48 >> 16) & 1)); // 06387F
    local_33 = local_49 + local_47 + (((local_50 + local_48 >> 16) & 1)); // 06387F
    local_34 = t43;                                              // 063880
    SB = t23;                                                    // 063882
    if (t39 < t44) goto L_0638AD;     // 063882
    if (local_35 != local_33) goto L_06388B;     // 063886
    if (local_36 <= local_34) goto L_0638AD;     // 06388A
L_06388B:
    local_32 = 0;                                                // 06388C
    local_31 = 0x51DA;                                           // 06388F
    local_30 = 0;                                                // 063891
    t49 = local_51;                                              // 063897
    t50 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063897
    local_54 = ((s16)local_51 >> 0xF);                           // 063897
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t49;                     // 063898
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 06389B
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 06389B
    R1 = F_091EFB();                                             // 06389C
    mem[((R2 + local_30 + (((R1 + local_31 >> 16) & 1)) + ((u16)(R1 + local_31) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_31 + 1)] = local_32; // 0638A7
    SB = t50;                                                    // 0638A8
    R1 = F_08F61B();                                             // 0638A8
    t61 = mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 0x3B)];  // 0638AC
    goto *(((t61 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 0x3C)]);  /* computed jump */ // 0638AC
L_0638AD:
    local_29 = 0x51DA;                                           // 0638AF
    local_28 = 0;                                                // 0638B1
    t64 = local_51;                                              // 0638B7
    t65 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0638B7
    local_54 = ((s16)local_51 >> 0xF);                           // 0638B7
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t64;                     // 0638B8
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 0638BB
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 0638BB
    R1 = F_091EFB();                                             // 0638BC
    SB = t65;                                                    // 0638C8
    if (mem[((R2 + local_28 + (((R1 + local_29 >> 16) & 1)) + ((u16)(R1 + local_29) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_29 + 1)] == 1) goto L_063907;     // 0638C8
    local_27 = 0x51DA;                                           // 0638CB
    local_26 = 0;                                                // 0638CD
    t69 = local_51;                                              // 0638D3
    t70 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0638D3
    local_54 = ((s16)local_51 >> 0xF);                           // 0638D3
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t69;                     // 0638D4
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 0638D7
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 0638D7
    R1 = F_091EFB();                                             // 0638D8
    cond_0638C9 = mem[((R2 + local_26 + (((R1 + local_27 >> 16) & 1)) + ((u16)(R1 + local_27) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_27 + 1)] != 2; // 0638E4
    R2 = R2 + local_26 + (((R1 + local_27 >> 16) & 1)) + ((u16)(R1 + local_27) >= 0xFFFF); // 0638E4
    SB = t70;                                                    // 0638E4
    if (cond_0638C9) goto L_0638E7;     // 0638E4
    goto L_06393D;                                         // 0638E5
L_0638E7:
    local_25 = 0x51DA;                                           // 0638E9
    local_24 = 0;                                                // 0638EB
    t74 = local_51;                                              // 0638F1
    t75 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0638F1
    local_54 = ((s16)local_51 >> 0xF);                           // 0638F1
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t74;                     // 0638F2
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 0638F5
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 0638F5
    R1 = F_091EFB();                                             // 0638F6
    cond_0638E7 = mem[((R2 + local_24 + (((R1 + local_25 >> 16) & 1)) + ((u16)(R1 + local_25) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_25 + 1)] != 3; // 063902
    R2 = R2 + local_24 + (((R1 + local_25 >> 16) & 1)) + ((u16)(R1 + local_25) >= 0xFFFF); // 063902
    SB = t75;                                                    // 063902
    if (cond_0638E7) goto L_063905;     // 063902
    goto L_06399C;                                         // 063903
L_063905:
    goto L_063A4E;                                         // 063905
L_063907:
    local_23 = local_50;                                         // 063908
    t81 = local_49;                                              // 06390A
    local_22 = local_49;                                         // 06390A
    local_21 = local_53;                                         // 06390C
    t87 = local_52;                                              // 06390E
    local_20 = local_52;                                         // 06390E
    if (t81 > t87) goto L_06393B;     // 063910
    if (local_22 != local_20) goto L_063919;     // 063914
    if (local_23 >= local_21) goto L_06393B;     // 063918
L_063919:
    local_19 = 2;                                                // 06391A
    local_18 = 0x51DA;                                           // 06391D
    local_17 = 0;                                                // 06391F
    t91 = local_51;                                              // 063925
    t92 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063925
    local_54 = ((s16)local_51 >> 0xF);                           // 063925
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t91;                     // 063926
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 063929
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 063929
    R1 = F_091EFB();                                             // 06392A
    mem[((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) + ((u16)(R1 + local_18) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_18 + 1)] = local_19; // 063935
    SB = t92;                                                    // 063936
    R1 = F_08F61B();                                             // 063936
    t103 = mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 0x3B)]; // 06393A
    goto *(((t103 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 0x3C)]);  /* computed jump */ // 06393A
L_06393B:
    goto L_063A4E;                                         // 06393B
L_06393D:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06393D
    if (R1 == 0) goto L_063943;     // 063940
    goto L_06399A;                                         // 063941
L_063943:
    local_16 = 3;                                                // 063944
    local_15 = 0x51DA;                                           // 063947
    local_14 = 0;                                                // 063949
    t106 = local_51;                                             // 06394F
    t107 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06394F
    local_54 = ((s16)local_51 >> 0xF);                           // 06394F
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t106;                    // 063950
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 063953
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 063953
    R1 = F_091EFB();                                             // 063954
    mem[((R2 + local_14 + (((R1 + local_15 >> 16) & 1)) + ((u16)(R1 + local_15) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_15 + 1)] = local_16; // 06395F
    F_06225C();                                                  // 063960
    g_4F7B = 0;                                                  // 063966
    local_13 = 0x51DA;                                           // 063969
    local_12 = 0;                                                // 06396B
    t120 = local_51;                                             // 063971
    t121 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t107 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063971
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 063971
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1)] = t120; // 063972
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063975
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 063975
    R1 = F_091EFB();                                             // 063976
    SB = t121;                                                   // 063980
    if (mem[((R2 + local_12 + (((R1 + local_13 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_13)] == 0) goto L_063995;     // 063980
    local_54 = 1;                                                // 063985
    R1 = F_06FD70();                                             // 063986
    local_54 = 0;                                                // 06398B
    R1 = F_06F921(local_54);  /* register inputs: R2 */          // 06398C
    local_54 = 8;                                                // 063991
    R1 = F_074C65();                                             // 063992
L_063995:
    R1 = F_08F61B();                                             // 063995
    R1 = 1;                                                      // 063999
    return;                                                     // 063999
L_06399A:
    goto L_063A4E;                                         // 06399A
L_06399C:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06399C
    if (R1 == 0) goto L_0639A2;     // 06399F
L_0639A0:
    goto L_063A4D;                                         // 0639A0
L_0639A2:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 0639A2
    if (R1 != 0) goto L_0639A0;     // 0639A5
    local_11 = 0;                                                // 0639A7
    local_10 = 0x51DA;                                           // 0639AA
    local_9 = 0;                                                 // 0639AC
    t126 = local_51;                                             // 0639B2
    t127 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0639B2
    local_54 = ((s16)local_51 >> 0xF);                           // 0639B2
    mem[(u16)(SP_entry + 0xFFCA - 1)] = t126;                    // 0639B3
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1)] = 0;                   // 0639B6
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1)] = 0xA;             // 0639B6
    R1 = F_091EFB();                                             // 0639B7
    mem[((R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_10 + 1)] = local_11; // 0639C2
    F_06225C();                                                  // 0639C3
    g_4F7B = 0;                                                  // 0639C9
    local_8 = 0x51DA;                                            // 0639CC
    local_7 = 0;                                                 // 0639CE
    t140 = local_51;                                             // 0639D4
    t141 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t127 >> 4) & 0xF) >> 4) >> 4) >> 4; // 0639D4
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 0639D4
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1)] = t140; // 0639D5
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0639D8
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0639D8
    R1 = F_091EFB();                                             // 0639D9
    local_46 = mem[((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + ((u16)(R1 + local_8) >= 0xFFFA) & 0x3F) << 0x10) + (u16)(R1 + local_8 + 6)]; // 0639E4
    local_6 = 0x51DA;                                            // 0639E7
    local_5 = 0;                                                 // 0639E9
    t155 = local_51;                                             // 0639EF
    t156 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t141 >> 4) & 0xF) >> 4) >> 4) >> 4; // 0639EF
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 0639EF
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t155; // 0639F0
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0639F3
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0639F3
    R1 = F_091EFB();                                             // 0639F4
    local_45 = mem[((R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + ((u16)(R1 + local_6) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_6 + 7)]; // 0639FF
    local_4 = 0x51DA;                                            // 063A02
    local_3 = 0;                                                 // 063A04
    t170 = local_51;                                             // 063A0A
    t171 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t156 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063A0A
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 063A0A
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t170; // 063A0B
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063A0E
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 063A0E
    R1 = F_091EFB();                                             // 063A0F
    local_44 = mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 8)]; // 063A1A
    local_2 = 0x51DA;                                            // 063A1D
    local_1 = 0;                                                 // 063A1F
    t185 = local_51;                                             // 063A25
    t186 = ((s16)local_51 >> 0xC) & 0xF | (((s16)local_51 >> 8) & 0xF | (((s16)local_51 >> 4) & 0xF | ((local_51 & 0xF | t171 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063A25
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_51 >> 0xF); // 063A25
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t185; // 063A26
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063A29
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 063A29
    R1 = F_091EFB();                                             // 063A2A
    local_43 = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFF7) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 9)]; // 063A34
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 1)] = local_46; // 063A38
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = local_45; // 063A3C
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = local_44; // 063A40
    mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = local_43; // 063A44
    SB = t186;                                                   // 063A45
    R1 = F_067DC1(local_57, local_56, local_55, local_54);       // 063A45
    R1 = F_08F61B();                                             // 063A48
    t202 = mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x3B)]; // 063A4C
    goto *(((t202 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFCA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x3C)]);  /* computed jump */ // 063A4C
L_063A4D:
    goto L_063A4E;                                         // 063A4D
L_063A4E:
    local_51 = local_51 + 1;                                     // 063A50
    goto L_06381A;                                         // 063A51
L_063A53:
    return;                                                     // 063A54
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063A55(void)
{
    frame_0 = BP;                                                // 063A55
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 063A5A
L_063A5B:
    if ((s16)local_4 > (s16)0x1F) goto L_063A7D;     // 063A5D
    local_3 = 0;                                                 // 063A5F
    local_2 = 0x50FA;                                            // 063A62
    local_1 = 0;                                                 // 063A64
    t2 = local_4;                                                // 063A6A
    local_5 = ((s16)local_4 >> 0xF);                             // 063A6A
    mem[(u16)(SP_entry + 0xFFFB - 1)] = t2;                      // 063A6B
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1)] = 0;                   // 063A6E
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1)] = 7;               // 063A6E
    R1 = F_091EFB();                                             // 063A6F
    mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_2)] = local_3; // 063A78
    local_4 = local_4 + 1;                                       // 063A7B
    goto L_063A5B;                                         // 063A7C
L_063A7D:
    return;                                                     // 063A7E
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_063A7F(void)
{
    frame_0 = BP;                                                // 063A7F
    R1 = F_063A55();                                             // 063A82
    R1 = F_08F61B();                                             // 063A84
    R1 = F_05E562();                                             // 063A86
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 063A88
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 063A88
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063A89(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6)
{
    frame_0 = BP;                                                // 063A89
    R1 = F_07976E();                                             // 063A8D
    mem[(u16)(SP_entry - 1 - 0x10)] = R1;                        // 063A8F
    mem[(u16)(SP_entry - 1 - 0xF)] = R2;                         // 063A90
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x1F) goto L_063A97;     // 063A93
    R1 = 0;                                                      // 063A96
    return;                                                     // 063A96
L_063A97:
    local_15 = 1;                                                // 063A98
    local_14 = 0x50FA;                                           // 063A9B
    local_13 = 0;                                                // 063A9D
    t3 = arg_0;                                                  // 063AA3
    t4 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063AA3
    local_18 = ((s16)arg_0 >> 0xF);                              // 063AA3
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t3;                      // 063AA4
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 063AA7
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 7;               // 063AA7
    R1 = F_091EFB();                                             // 063AA8
    mem[((R2 + local_13 + (((R1 + local_14 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_14)] = local_15; // 063AB1
    t17 = (u16)(arg_1 << 1) + local_17;                          // 063AB9
    t20 = (((((t4 << 4 | arg_1 >> 0xC) & 0xF) << 1 | arg_2 >> 0xF) & 0xF) << 1 | arg_1 >> 0xF) & 0xF; // 063AB9
    local_11 = (u16)(arg_2 << 1 | ((t4 << 4 | arg_1 >> 0xC) & 0xF) >> 3) + local_16 + ((((u16)(arg_1 << 1) + local_17 >> 16) & 1)); // 063AB9
    local_12 = t17;                                              // 063ABA
    local_10 = 0x50FA;                                           // 063ABD
    local_9 = 0;                                                 // 063ABF
    t24 = arg_0;                                                 // 063AC5
    t25 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | t20 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063AC5
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 063AC5
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1)] = t24; // 063AC6
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063AC9
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 7; // 063AC9
    R1 = F_091EFB();                                             // 063ACA
    t28 = R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFFD) & 0x3F; // 063AD5
    t30 = R1 + local_10 + 3;                                     // 063AD5
    mem[((R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFFD) & 0x3F) << 0x10) + (u16)(R1 + local_10 + 3)] = local_12; // 063AD5
    mem[((t28 + (t30 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t30 + 1)] = local_11; // 063AD7
    t40 = arg_3;                                                 // 063ADC
    local_8 = arg_4 << 1 | ((t25 << 4 | arg_3 >> 0xC) & 0xF) >> 3; // 063ADC
    local_7 = t40 << 1;                                          // 063ADE
    local_6 = 0x50FA;                                            // 063AE1
    local_5 = 0;                                                 // 063AE3
    t46 = arg_0;                                                 // 063AE9
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 063AE9
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t46; // 063AEA
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063AED
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 7; // 063AED
    R1 = F_091EFB();                                             // 063AEE
    t50 = R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + ((u16)(R1 + local_6) >= 0xFFFB) & 0x3F; // 063AF9
    t52 = R1 + local_6 + 5;                                      // 063AF9
    mem[((R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + ((u16)(R1 + local_6) >= 0xFFFB) & 0x3F) << 0x10) + (u16)(R1 + local_6 + 5)] = local_7; // 063AF9
    mem[((t50 + (t52 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t52 + 1)] = local_8; // 063AFB
    local_4 = arg_5;                                             // 063AFD
    local_3 = arg_6;                                             // 063AFF
    local_2 = 0x50FA;                                            // 063B02
    local_1 = 0;                                                 // 063B04
    t69 = arg_0;                                                 // 063B0A
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 063B0A
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t69; // 063B0B
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063B0E
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 7; // 063B0E
    R1 = F_091EFB();                                             // 063B0F
    t73 = R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F; // 063B1A
    t75 = R1 + local_2 + 1;                                      // 063B1A
    mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 1)] = local_4; // 063B1A
    mem[((t73 + (t75 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t75 + 1)] = local_3; // 063B1C
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = 0x1A; // 063B20
    R1 = F_05D2E5(local_18);                                     // 063B21
    t84 = mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x17)]; // 063B25
    goto *(((t84 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x18)]);  /* computed jump */ // 063B25
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_063B26(void)
{
    frame_0 = BP;                                                // 063B26
    R1 = F_07976E();                                             // 063B2A
    mem[(u16)(SP_entry - 1 - 0x22)] = R1;                        // 063B2C
    mem[(u16)(SP_entry - 1 - 0x21)] = R2;                        // 063B2D
    mem[(u16)(SP_entry - 1 - 0x20)] = 0;                         // 063B2F
L_063B30:
    if ((s16)local_33 <= (s16)0x1F) goto L_063B35;     // 063B32
    goto L_063C8D;                                         // 063B33
L_063B35:
    local_28 = 0x50FA;                                           // 063B37
    local_27 = 0;                                                // 063B39
    t2 = local_33;                                               // 063B3F
    t3 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063B3F
    local_36 = ((s16)local_33 >> 0xF);                           // 063B3F
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t2;                      // 063B40
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063B43
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063B43
    R1 = F_091EFB();                                             // 063B44
    SB = t3;                                                     // 063B4E
    if (mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_28)] != 0) goto L_063B51;     // 063B4E
    goto L_063C88;                                         // 063B4F
L_063B51:
    local_26 = 0x50FA;                                           // 063B53
    local_25 = 0;                                                // 063B55
    t7 = local_33;                                               // 063B5B
    t8 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063B5B
    local_36 = ((s16)local_33 >> 0xF);                           // 063B5B
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t7;                      // 063B5C
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063B5F
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063B5F
    R1 = F_091EFB();                                             // 063B60
    t16 = mem[(((R2 + local_25 + (((R1 + local_26 >> 16) & 1)) + ((u16)(R1 + local_26) >= 0xFFFD) & 0x3F) + (R1 + local_26 == 0xFFFC) & 0x3F) << 0x10) + (u16)(R1 + local_26 + 4)]; // 063B6C
    local_32 = mem[((R2 + local_25 + (((R1 + local_26 >> 16) & 1)) + ((u16)(R1 + local_26) >= 0xFFFD) & 0x3F) << 0x10) + (u16)(R1 + local_26 + 3)]; // 063B6C
    local_31 = t16;                                              // 063B6D
    local_24 = 0x50FA;                                           // 063B70
    local_23 = 0;                                                // 063B72
    t22 = local_33;                                              // 063B78
    t23 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | t8 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063B78
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4)] = ((s16)local_33 >> 0xF); // 063B78
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1)] = t22; // 063B79
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 063B7C
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 7; // 063B7C
    R1 = F_091EFB();                                             // 063B7D
    t31 = mem[(((R2 + local_23 + (((R1 + local_24 >> 16) & 1)) + ((u16)(R1 + local_24) >= 0xFFFB) & 0x3F) + (R1 + local_24 == 0xFFFA) & 0x3F) << 0x10) + (u16)(R1 + local_24 + 6)]; // 063B89
    local_30 = mem[((R2 + local_23 + (((R1 + local_24 >> 16) & 1)) + ((u16)(R1 + local_24) >= 0xFFFB) & 0x3F) << 0x10) + (u16)(R1 + local_24 + 5)]; // 063B89
    local_29 = t31;                                              // 063B8A
    local_22 = local_35;                                         // 063B8C
    t39 = local_34;                                              // 063B8E
    local_21 = local_34;                                         // 063B8E
    t43 = local_32 + local_30;                                   // 063B93
    t44 = local_31 + local_29 + (((local_32 + local_30 >> 16) & 1)); // 063B93
    local_19 = local_31 + local_29 + (((local_32 + local_30 >> 16) & 1)); // 063B93
    local_20 = t43;                                              // 063B94
    SB = t23;                                                    // 063B96
    if (t39 >= t44) goto L_063B99;     // 063B96
    goto L_063C0C;                                         // 063B97
L_063B99:
    if (local_21 != local_19) goto L_063BA3;     // 063B9C
    if (local_22 > local_20) goto L_063BA3;     // 063BA0
    goto L_063C0C;                                         // 063BA1
L_063BA3:
    local_18 = 0x50FA;                                           // 063BA5
    local_17 = 0;                                                // 063BA7
    t49 = local_33;                                              // 063BAD
    t50 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063BAD
    local_36 = ((s16)local_33 >> 0xF);                           // 063BAD
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t49;                     // 063BAE
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063BB1
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063BB1
    R1 = F_091EFB();                                             // 063BB2
    SB = t50;                                                    // 063BBC
    if (mem[((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_18)] != 2) goto L_063BEA;     // 063BBC
    local_16 = 0x50FA;                                           // 063BC0
    local_15 = 0;                                                // 063BC2
    t54 = local_33;                                              // 063BC8
    t55 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063BC8
    local_38 = ((s16)local_33 >> 0xF);                           // 063BC8
    mem[(u16)(SP_entry + 0xFFDA - 1)] = t54;                     // 063BC9
    mem[(u16)(SP_entry + 0xFFDA - 1 - 1)] = 0;                   // 063BCC
    mem[(u16)(SP_entry + 0xFFDA - 1 - 1 - 1)] = 7;               // 063BCC
    R1 = F_091EFB();                                             // 063BCD
    t59 = (mem[(((R2 + local_15 + (((R1 + local_16 >> 16) & 1)) + ((u16)(R1 + local_16) >= 0xFFFF) & 0x3F) + (R1 + local_16 == 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_16 + 2)] ^ 0xFFFF) & g_4FDE; // 063BE5
    mem[(u16)(SP_entry + 0xFFDA - 1 - 1 - 1 - 1 + 5)] = (mem[((R2 + local_15 + (((R1 + local_16 >> 16) & 1)) + ((u16)(R1 + local_16) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_16 + 1)] ^ 0xFFFF) & g_4FDD | 1; // 063BE5
    mem[(u16)(SP_entry + 0xFFDA - 1 - 1 - 1 - 1 + 6)] = t59;     // 063BE6
    F_067198();                                                  // 063BE7
    SB = t55;                                                    // 063BE9
L_063BEA:
    local_14 = 0;                                                // 063BEB
    local_13 = 0x50FA;                                           // 063BEE
    local_12 = 0;                                                // 063BF0
    t63 = local_33;                                              // 063BF6
    t64 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063BF6
    local_36 = ((s16)local_33 >> 0xF);                           // 063BF6
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t63;                     // 063BF7
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063BFA
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063BFA
    R1 = F_091EFB();                                             // 063BFB
    mem[((R2 + local_12 + (((R1 + local_13 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_13)] = local_14; // 063C04
    SB = t64;                                                    // 063C05
    R1 = F_05E562();                                             // 063C05
    R1 = F_08F61B();                                             // 063C07
    t75 = mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 0x29)];  // 063C0B
    goto *(((t75 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 0x2A)]);  /* computed jump */ // 063C0B
L_063C0C:
    local_11 = 0x50FA;                                           // 063C0E
    local_10 = 0;                                                // 063C10
    t78 = local_33;                                              // 063C16
    t79 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063C16
    local_36 = ((s16)local_33 >> 0xF);                           // 063C16
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t78;                     // 063C17
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063C1A
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063C1A
    R1 = F_091EFB();                                             // 063C1B
    SB = t79;                                                    // 063C25
    if (mem[((R2 + local_10 + (((R1 + local_11 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_11)] == 1) goto L_063C28;     // 063C25
    goto L_063C88;                                         // 063C26
L_063C28:
    local_9 = local_32;                                          // 063C29
    t85 = local_31;                                              // 063C2B
    local_8 = local_31;                                          // 063C2B
    local_7 = local_35;                                          // 063C2D
    t91 = local_34;                                              // 063C2F
    local_6 = local_34;                                          // 063C2F
    if (t85 <= t91) goto L_063C34;     // 063C31
    goto L_063C88;                                         // 063C32
L_063C34:
    if (local_8 != local_6) goto L_063C3E;     // 063C37
    if (local_9 < local_7) goto L_063C3E;     // 063C3B
    goto L_063C88;                                         // 063C3C
L_063C3E:
    local_5 = 2;                                                 // 063C3F
    local_4 = 0x50FA;                                            // 063C42
    local_3 = 0;                                                 // 063C44
    t95 = local_33;                                              // 063C4A
    t96 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063C4A
    local_36 = ((s16)local_33 >> 0xF);                           // 063C4A
    mem[(u16)(SP_entry + 0xFFDC - 1)] = t95;                     // 063C4B
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1)] = 0;                   // 063C4E
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1)] = 7;               // 063C4E
    R1 = F_091EFB();                                             // 063C4F
    mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_4)] = local_5; // 063C58
    local_2 = 0x50FA;                                            // 063C5B
    local_1 = 0;                                                 // 063C5D
    t109 = local_33;                                             // 063C63
    t110 = ((s16)local_33 >> 0xC) & 0xF | (((s16)local_33 >> 8) & 0xF | (((s16)local_33 >> 4) & 0xF | ((local_33 & 0xF | t96 >> 4) & 0xF) >> 4) >> 4) >> 4; // 063C63
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2)] = ((s16)local_33 >> 0xF); // 063C63
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1)] = t109; // 063C64
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1)] = 0; // 063C67
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1)] = 7; // 063C67
    R1 = F_091EFB();                                             // 063C68
    t114 = mem[(((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F) + (R1 + local_2 == 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 2)] | g_4FDE; // 063C7C
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 1)] | g_4FDD | 1; // 063C7C
    mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6)] = t114; // 063C7D
    F_067198();                                                  // 063C7E
    SB = t110;                                                   // 063C81
    R1 = F_05E562();                                             // 063C81
    R1 = F_08F61B();                                             // 063C83
    t116 = mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 0x2B)]; // 063C87
    goto *(((t116 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFDC - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 0x2C)]);  /* computed jump */ // 063C87
L_063C88:
    local_33 = local_33 + 1;                                     // 063C8A
    goto L_063B30;                                         // 063C8B
L_063C8D:
    return;                                                     // 063C8E
}

// call, 30 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063C8F(void)
{
    frame_0 = BP;                                                // 063C8F
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 + 4)]; // 063C97
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 5)]; // 063C9B
    R1 = F_06D8D3();                                             // 063C9C
    mem[(u16)(SP_entry - 1 - 5)] = R1;                           // 063C9E
    mem[(u16)(SP_entry - 1 - 4)] = R2;                           // 063C9F
    t3 = mem[(u16)(SP_entry - 1 - 4)];                           // 063CA4
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 5)]; // 063CA4
    mem[(u16)(SP_entry - 1 - 6)] = t3;                           // 063CA5
    R1 = F_08FE15(local_8, local_7);                             // 063CA6
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 063CA8
    t5 = mem[(u16)(SP_entry - 1 - 4)] + (mem[(u16)(SP_entry - 1 - 5)] >= 0xFFFE); // 063CAF
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 5)] + 2; // 063CAF
    mem[(u16)(SP_entry - 1 - 6)] = t5;                           // 063CB0
    R1 = F_08FE15(local_8, local_7);                             // 063CB1
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 063CB3
    t7 = mem[(u16)(SP_entry - 1 - 4)] + (mem[(u16)(SP_entry - 1 - 5)] >= 0xFFFC); // 063CBA
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 5)] + 4; // 063CBA
    mem[(u16)(SP_entry - 1 - 6)] = t7;                           // 063CBB
    R1 = F_08FE15(local_8, local_7);                             // 063CBC
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 063CBE
    t9 = mem[(u16)(SP_entry - 1 - 4)] + (mem[(u16)(SP_entry - 1 - 5)] >= 0xFFFA); // 063CC5
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 5)] + 6; // 063CC5
    mem[(u16)(SP_entry - 1 - 6)] = t9;                           // 063CC6
    R1 = F_08FE15(local_8, local_7);                             // 063CC7
    mem[(u16)(SP_entry - 1)] = R1;                               // 063CCA
    if (mem[(u16)(SP_entry - 1 - 3)] != 0) goto L_063CDA;     // 063CCD
    if (local_3 != 0) goto L_063CDA;     // 063CD0
    if (local_2 != 0) goto L_063CDA;     // 063CD3
    if (local_1 != 0) goto L_063CDA;     // 063CD6
    R1 = 0;                                                      // 063CD9
    return;                                                     // 063CD9
L_063CDA:
    t12 = local_5;                                               // 063CDF
    local_8 = local_6;                                           // 063CDF
    local_7 = t12;                                               // 063CE0
    R1 = F_08FE15(local_8, local_7);                             // 063CE1
    if (R1 != 0xFFFF) goto L_063CEA;     // 063CE6
    R1 = 0;                                                      // 063CE9
    return;                                                     // 063CE9
L_063CEA:
    R1 = 1;                                                      // 063CEC
    return;                                                     // 063CEC
}

// prologue, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063CEF(void)
{
    frame_0 = BP;                                                // 063CEF
    R1 = F_06D5B7();                                             // 063CF2
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)];     // 063CF8
    R1 = F_064211();                                             // 063CF9
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 063CFF
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 5)]; // 063D03
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D06
    R1 = F_0640CF();                                             // 063D07
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0xD)];   // 063D0D
    R1 = F_064211();                                             // 063D0E
    mem[(u16)(SP_entry - 1 - 2)] = 2;                            // 063D14
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0xD)]; // 063D18
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D1B
    R1 = F_0640CF();                                             // 063D1C
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x15)];  // 063D22
    R1 = F_064211();                                             // 063D23
    mem[(u16)(SP_entry - 1 - 2)] = 4;                            // 063D29
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x15)]; // 063D2D
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D30
    R1 = F_0640CF();                                             // 063D31
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x1D)];  // 063D37
    R1 = F_064211();                                             // 063D38
    mem[(u16)(SP_entry - 1 - 2)] = 6;                            // 063D3E
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x1D)]; // 063D42
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D45
    R1 = F_0640CF();                                             // 063D46
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 9)];     // 063D4C
    R1 = F_064211();                                             // 063D4D
    mem[(u16)(SP_entry - 1 - 2)] = 1;                            // 063D53
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 9)]; // 063D57
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D5A
    R1 = F_0640CF();                                             // 063D5B
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x11)];  // 063D61
    R1 = F_064211();                                             // 063D62
    mem[(u16)(SP_entry - 1 - 2)] = 3;                            // 063D68
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x11)]; // 063D6C
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D6F
    R1 = F_0640CF();                                             // 063D70
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x19)];  // 063D76
    R1 = F_064211();                                             // 063D77
    mem[(u16)(SP_entry - 1 - 2)] = 5;                            // 063D7D
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x19)]; // 063D81
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D84
    R1 = F_0640CF();                                             // 063D85
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x21)];  // 063D8B
    R1 = F_064211();                                             // 063D8C
    mem[(u16)(SP_entry - 1 - 2)] = 7;                            // 063D92
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x21)]; // 063D96
    mem[(u16)(SP_entry - 1)] = R1;                               // 063D99
    R1 = F_0640CF();                                             // 063D9A
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 5)]; // 063DA0
    mem[(u16)(SP_entry - 1)] = 0;                                // 063DA4
    R1 = F_063C8F();                                             // 063DA5
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 063DAA
    mem[(u16)(SP_entry - 1)] = R1;                               // 063DAD
    R1 = F_06403A();                                             // 063DAE
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0xD)]; // 063DB3
    mem[(u16)(SP_entry - 1)] = 0;                                // 063DB7
    R1 = F_063C8F();                                             // 063DB8
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 063DBD
    mem[(u16)(SP_entry - 1)] = R1;                               // 063DC0
    R1 = F_06403A();                                             // 063DC1
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x15)]; // 063DC6
    mem[(u16)(SP_entry - 1)] = 0;                                // 063DCA
    R1 = F_063C8F();                                             // 063DCB
    mem[(u16)(SP_entry - 1 - 1)] = 4;                            // 063DD0
    mem[(u16)(SP_entry - 1)] = R1;                               // 063DD3
    R1 = F_06403A();                                             // 063DD4
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x1D)]; // 063DD9
    mem[(u16)(SP_entry - 1)] = 0;                                // 063DDD
    R1 = F_063C8F();                                             // 063DDE
    mem[(u16)(SP_entry - 1 - 1)] = 6;                            // 063DE3
    mem[(u16)(SP_entry - 1)] = R1;                               // 063DE6
    R1 = F_06403A();                                             // 063DE7
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 9)]; // 063DEC
    mem[(u16)(SP_entry - 1)] = 0;                                // 063DF0
    R1 = F_063C8F();                                             // 063DF1
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 063DF6
    mem[(u16)(SP_entry - 1)] = R1;                               // 063DF9
    R1 = F_06403A();                                             // 063DFA
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x11)]; // 063DFF
    mem[(u16)(SP_entry - 1)] = 0;                                // 063E03
    R1 = F_063C8F();                                             // 063E04
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 063E09
    mem[(u16)(SP_entry - 1)] = R1;                               // 063E0C
    R1 = F_06403A();                                             // 063E0D
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x19)]; // 063E12
    mem[(u16)(SP_entry - 1)] = 0;                                // 063E16
    R1 = F_063C8F();                                             // 063E17
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 063E1C
    mem[(u16)(SP_entry - 1)] = R1;                               // 063E1F
    R1 = F_06403A();                                             // 063E20
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 0x21)]; // 063E25
    mem[(u16)(SP_entry - 1)] = 0;                                // 063E29
    R1 = F_063C8F();                                             // 063E2A
    mem[(u16)(SP_entry - 1 - 1)] = 7;                            // 063E2F
    mem[(u16)(SP_entry - 1)] = R1;                               // 063E32
    R1 = F_06403A();                                             // 063E33
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 063E38
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 7)];     // 063E3C
    R1 = F_06D827();                                             // 063E3D
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 063E42
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0xB)];   // 063E46
    R1 = F_06D827();                                             // 063E47
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 063E4C
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0xF)];   // 063E50
    R1 = F_06D827();                                             // 063E51
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 063E56
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x13)];  // 063E5A
    R1 = F_06D827();                                             // 063E5B
    mem[(u16)(SP_entry - 1 - 1)] = 4;                            // 063E60
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x17)];  // 063E64
    R1 = F_06D827();                                             // 063E65
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 063E6A
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x1B)];  // 063E6E
    R1 = F_06D827();                                             // 063E6F
    mem[(u16)(SP_entry - 1 - 1)] = 6;                            // 063E74
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x1F)];  // 063E78
    R1 = F_06D827();                                             // 063E79
    mem[(u16)(SP_entry - 1 - 1)] = 7;                            // 063E7E
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 0x23)];  // 063E82
    R1 = F_06D827();                                             // 063E83
    if (mem[(u16)(SP_entry - 1 + 7)] == 0x3F) goto L_063E96;     // 063E88
    local_2 = 0;                                                 // 063E8D
    local_1 = 1;                                                 // 063E91
    R1 = F_06D7E1();                                             // 063E92
    goto L_063EA2;                                         // 063E95
L_063E96:
    local_2 = 0;                                                 // 063E9A
    local_1 = 0;                                                 // 063E9E
    R1 = F_06D7E1();                                             // 063E9F
L_063EA2:
    if (arg_7 == 0x3F) goto L_063EB2;     // 063EA4
    local_2 = 1;                                                 // 063EA9
    local_1 = 1;                                                 // 063EAD
    R1 = F_06D7E1();                                             // 063EAE
    goto L_063EBE;                                         // 063EB1
L_063EB2:
    local_2 = 1;                                                 // 063EB6
    local_1 = 0;                                                 // 063EBA
    R1 = F_06D7E1();                                             // 063EBB
L_063EBE:
    if (arg_11 == 0x3F) goto L_063ECE;     // 063EC0
    local_2 = 2;                                                 // 063EC5
    local_1 = 1;                                                 // 063EC9
    R1 = F_06D7E1();                                             // 063ECA
    goto L_063EDA;                                         // 063ECD
L_063ECE:
    local_2 = 2;                                                 // 063ED2
    local_1 = 0;                                                 // 063ED6
    R1 = F_06D7E1();                                             // 063ED7
L_063EDA:
    if (arg_15 == 0x3F) goto L_063EEA;     // 063EDC
    local_2 = 3;                                                 // 063EE1
    local_1 = 1;                                                 // 063EE5
    R1 = F_06D7E1();                                             // 063EE6
    goto L_063EF6;                                         // 063EE9
L_063EEA:
    local_2 = 3;                                                 // 063EEE
    local_1 = 0;                                                 // 063EF2
    R1 = F_06D7E1();                                             // 063EF3
L_063EF6:
    if (arg_19 == 0x3F) goto L_063F06;     // 063EF8
    local_2 = 4;                                                 // 063EFD
    local_1 = 1;                                                 // 063F01
    R1 = F_06D7E1();                                             // 063F02
    goto L_063F12;                                         // 063F05
L_063F06:
    local_2 = 4;                                                 // 063F0A
    local_1 = 0;                                                 // 063F0E
    R1 = F_06D7E1();                                             // 063F0F
L_063F12:
    if (arg_23 == 0x3F) goto L_063F22;     // 063F14
    local_2 = 5;                                                 // 063F19
    local_1 = 1;                                                 // 063F1D
    R1 = F_06D7E1();                                             // 063F1E
    goto L_063F2E;                                         // 063F21
L_063F22:
    local_2 = 5;                                                 // 063F26
    local_1 = 0;                                                 // 063F2A
    R1 = F_06D7E1();                                             // 063F2B
L_063F2E:
    if (arg_27 == 0x3F) goto L_063F3E;     // 063F30
    local_2 = 6;                                                 // 063F35
    local_1 = 1;                                                 // 063F39
    R1 = F_06D7E1();                                             // 063F3A
    goto L_063F4A;                                         // 063F3D
L_063F3E:
    local_2 = 6;                                                 // 063F42
    local_1 = 0;                                                 // 063F46
    R1 = F_06D7E1();                                             // 063F47
L_063F4A:
    if (arg_31 == 0x3F) goto L_063F5A;     // 063F4C
    local_2 = 7;                                                 // 063F51
    local_1 = 1;                                                 // 063F55
    R1 = F_06D7E1();                                             // 063F56
    goto L_063F66;                                         // 063F59
L_063F5A:
    local_2 = 7;                                                 // 063F5E
    local_1 = 0;                                                 // 063F62
    R1 = F_06D7E1();                                             // 063F63
L_063F66:
    if (arg_2 == 0) goto L_063F75;     // 063F68
    local_2 = 0;                                                 // 063F6D
    local_1 = 1;                                                 // 063F71
    R1 = F_06D86A();                                             // 063F72
L_063F75:
    if (arg_6 == 0) goto L_063F84;     // 063F77
    local_2 = 1;                                                 // 063F7C
    local_1 = 1;                                                 // 063F80
    R1 = F_06D86A();                                             // 063F81
L_063F84:
    if (arg_10 == 0) goto L_063F93;     // 063F86
    local_2 = 2;                                                 // 063F8B
    local_1 = 1;                                                 // 063F8F
    R1 = F_06D86A();                                             // 063F90
L_063F93:
    if (arg_14 == 0) goto L_063FA2;     // 063F95
    local_2 = 3;                                                 // 063F9A
    local_1 = 1;                                                 // 063F9E
    R1 = F_06D86A();                                             // 063F9F
L_063FA2:
    if (arg_18 == 0) goto L_063FB1;     // 063FA4
    local_2 = 4;                                                 // 063FA9
    local_1 = 1;                                                 // 063FAD
    R1 = F_06D86A();                                             // 063FAE
L_063FB1:
    if (arg_22 == 0) goto L_063FC0;     // 063FB3
    local_2 = 5;                                                 // 063FB8
    local_1 = 1;                                                 // 063FBC
    R1 = F_06D86A();                                             // 063FBD
L_063FC0:
    if (arg_26 == 0) goto L_063FCF;     // 063FC2
    local_2 = 6;                                                 // 063FC7
    local_1 = 1;                                                 // 063FCB
    R1 = F_06D86A();                                             // 063FCC
L_063FCF:
    if (arg_30 == 0) goto L_063FDE;     // 063FD1
    local_2 = 7;                                                 // 063FD6
    local_1 = 1;                                                 // 063FDA
    R1 = F_06D86A();                                             // 063FDB
L_063FDE:
    return;                                                     // 063FDE
}

// call, 5 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_063FDF(void)
{
    frame_0 = BP;                                                // 063FDF
    t1 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF);             // 063FE8
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 063FE8
    t3 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xC) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 8) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 4) & 0xF | ((mem[(u16)(SP_entry - 1 + 4)] & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 063FE8
    mem[(u16)(SP_entry - 1 - 3)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 063FE8
    mem[(u16)(SP_entry - 1 - 3)] = t1;                           // 063FE9
    mem[(u16)(SP_entry - 1 - 2)] = t2;                           // 063FEA
    mem[(u16)(SP_entry - 1)] = (u16)(t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t2 << 1) >= 0x417E); // 063FF3
    mem[(u16)(SP_entry - 1 - 1)] = (u16)(t2 << 1) - 0x417E;      // 063FF4
    R1 = t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3;           // 063FF7
    if (mem[(u16)(SP_entry - 1 - 3)] > 0) goto L_064036;     // 063FF7
    if (local_4 != 0) goto L_063FFE;     // 063FFA
    if (local_3 >= 8) goto L_064036;     // 063FFD
L_063FFE:
    t7 = mem[((local_1 & 0x3F) << 0x10) + local_2];              // 064003
    t9 = mem[(((local_1 & 0x3F) + (local_2 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_2 + 1)]; // 064003
    local_7 = mem[((local_1 & 0x3F) << 0x10) + local_2];         // 064003
    mem[(u16)(SP_entry + 0xFFF9 - 1)] = t9;                      // 064004
    R2 = t7;                                                     // 064005
    return;                                                     // 064005
L_064036:
    R1 = local_6;                                                // 064039
    R2 = local_5;                                                // 064039
    return;                                                     // 064039
}

// call, 24 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06403A(void)
{
    frame_0 = BP;                                                // 06403A
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 064042
    R1 = F_063FDF();                                             // 064043
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 064046
    mem[(u16)(SP_entry - 1)] = R2;                               // 064047
    if (mem[(u16)(SP_entry - 1 + 5)] == 0) goto L_064055;     // 06404A
    mem[((local_1 & 0x3F) << 0x10) + local_2] = mem[((local_1 & 0x3F) << 0x10) + local_2] | 1; // 064053
    goto L_06405F;                                         // 064054
L_064055:
    mem[((local_1 & 0x3F) << 0x10) + local_2] = mem[((local_1 & 0x3F) << 0x10) + local_2] & 0xFFFE; // 06405E
L_06405F:
    return;                                                     // 064060
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06407E(void)
{
    frame_0 = BP;                                                // 06407E
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)];     // 064085
    R1 = F_064211();                                             // 064086
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 06408C
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 5)]; // 064090
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064094
    mem[(u16)(SP_entry - 1)] = R1;                               // 064097
    R1 = F_0640B1();                                             // 064098
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)];     // 06409E
    R1 = F_064211();                                             // 06409F
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 0640A5
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 5)]; // 0640A9
    mem[(u16)(SP_entry - 1)] = R1;                               // 0640AC
    R1 = F_0640CF();                                             // 0640AD
    t6 = mem[(u16)(SP_entry - 1 + 2)];                           // 0640B0
    goto *(((t6 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0640B0
}

// call, 17 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0640B1(void)
{
    frame_0 = BP;                                                // 0640B1
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 0640B9
    R1 = F_063FDF();                                             // 0640BA
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 0640BD
    mem[(u16)(SP_entry - 1)] = R2;                               // 0640BE
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFB) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 0640C5
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFA) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 6)] = mem[(u16)(SP_entry - 1 + 7)]; // 0640CC
    t17 = mem[(u16)(SP_entry - 1 + 2)];                          // 0640CE
    goto *(((t17 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0640CE
}

// call, 17 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0640CF(void)
{
    frame_0 = BP;                                                // 0640CF
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 0640D7
    R1 = F_063FDF();                                             // 0640D8
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 0640DC
    mem[(u16)(SP_entry - 1)] = R2;                               // 0640DD
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFF9) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 7)] = mem[(u16)(SP_entry - 1 + 5)]; // 0640E4
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFF8) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 8)] = mem[(u16)(SP_entry - 1 + 6)]; // 0640EB
    mem[((mem[(u16)(SP_entry - 1)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1)]] = mem[((mem[(u16)(SP_entry - 1)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1)]] & 0xFF7F; // 0640F5
    t24 = mem[(u16)(SP_entry - 1 + 2)];                          // 0640F7
    goto *(((t24 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0640F7
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0640F8(void)
{
    frame_0 = BP;                                                // 0640F8
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 064100
    R1 = F_063FDF();                                             // 064101
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 064105
    mem[(u16)(SP_entry - 1)] = R2;                               // 064106
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 3)] = mem[(u16)(SP_entry - 1 + 6)]; // 06410D
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 2)] = mem[(u16)(SP_entry - 1 + 5)]; // 064114
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFC) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 4)] = mem[(u16)(SP_entry - 1 + 7)]; // 06411B
    mem[((mem[(u16)(SP_entry - 1)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1)]] = mem[((mem[(u16)(SP_entry - 1)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1)]] & 0xFF7F; // 064125
    t32 = mem[(u16)(SP_entry - 1 + 2)];                          // 064127
    goto *(((t32 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 064127
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_064128(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 064128
    mem[(u16)(SP_entry - 1)] = 0;                                // 06412D
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFF6) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0xA)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)]; // 064139
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFF7) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 9)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 064145
    if (mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFF9) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 7)] == 0xFFFF) goto L_064180;     // 06414E
    mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] = 0; // 064155
    mem[((arg_1 + (arg_0 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] = mem[((arg_1 + (arg_0 >= 0xFFF9) & 0x3F) << 0x10) + (u16)(arg_0 + 7)]; // 064161
    mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)] = mem[((arg_1 + (arg_0 >= 0xFFF8) & 0x3F) << 0x10) + (u16)(arg_0 + 8)]; // 06416D
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0xFF7F; // 064177
    mem[((arg_1 + (arg_0 >= 0xFFF9) & 0x3F) << 0x10) + (u16)(arg_0 + 7)] = 0xFFFF; // 06417E
    goto L_064193;                                         // 06417F
L_064180:
    mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] = mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] + mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)]; // 064192
L_064193:
    if ((s16)mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] <= (s16)(u16)((u16)((u16)(mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)] << 4) << 2) - 1)) goto L_0641CF;     // 0641A3
    mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] = 0; // 0641AA
    mem[((arg_1 + (arg_0 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] = mem[((arg_1 + (arg_0 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(arg_0 + 5)]; // 0641B6
    mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)] = mem[((arg_1 + (arg_0 >= 0xFFFA) & 0x3F) << 0x10) + (u16)(arg_0 + 6)]; // 0641C2
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = mem[((arg_1 & 0x3F) << 0x10) + arg_0] | 0x80; // 0641CC
    local_1 = 1;                                                 // 0641CE
L_0641CF:
    R1 = local_1;                                                // 0641D1
    return;                                                     // 0641D1
}

// call, 16 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0641D2(void)
{
    frame_0 = BP;                                                // 0641D2
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 0641DA
    R1 = F_063FDF();                                             // 0641DB
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 0641DE
    mem[(u16)(SP_entry - 1)] = R2;                               // 0641DF
    mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 1)] = mem[(u16)(SP_entry - 1 + 5)]; // 0641E6
    t9 = mem[(u16)(SP_entry - 1 + 2)];                           // 0641E8
    goto *(((t9 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0641E8
}

// prologue, 6 caller(s); register inputs: -; may write: R1 R4
void F_0641E9(u16 arg_0)
{
    frame_0 = BP;                                                // 0641E9
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x4FFF) goto L_0641F5;     // 0641EF
    arg_0 = arg_0 - 0x5000;                                      // 0641F3
    goto L_06420F;                                         // 0641F4
L_0641F5:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_0641FE;     // 0641F8
    arg_0 = arg_0 - 0x4000;                                      // 0641FC
    goto L_06420F;                                         // 0641FD
L_0641FE:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_064207;     // 064201
    arg_0 = arg_0 - 0x3000;                                      // 064205
    goto L_06420F;                                         // 064206
L_064207:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_06420F;     // 06420A
    arg_0 = arg_0 - 0x2000;                                      // 06420E
L_06420F:
    R1 = arg_0;                                                  // 064210
    return;                                                     // 064210
}

// call, 42 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_064211(void)
{
    frame_0 = BP;                                                // 064211
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 064217
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 064218
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 06421D
    R1 = F_07EB8A();                                             // 06421E
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 064220
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 064221
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 064225
    R1 = F_0641E9(local_6);                                      // 064226
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 064229
    t2 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 7);                // 06422C
    t6 = (u16)(((s16)((u16)(t2)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 3)] + ((((u16)(t2) + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 064233
    mem[(u16)(SP_entry - 1 - 4)] = (u16)(t2) + mem[(u16)(SP_entry - 1 - 4)]; // 064233
    mem[(u16)(SP_entry - 1 - 3)] = t6;                           // 064234
    t10 = mem[(u16)(SP_entry - 1 - 3)] + mem[(u16)(SP_entry - 1 - 1)] + (((mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 06423B
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)]; // 06423B
    mem[(u16)(SP_entry - 1 - 5)] = t10;                          // 06423C
    R1 = F_08FE15(local_7, local_6);                             // 06423D
    mem[(u16)(SP_entry - 1)] = R1;                               // 064240
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 064243
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 064243
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_064244(void)
{
    frame_0 = BP;                                                // 064244
    mem[(u16)(SP_entry - 1)] = 0;                                // 06424B
    R1 = F_064211();                                             // 06424C
    mem[(u16)(SP_entry - 1 - 3)] = 1;                            // 064252
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064256
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06425A
    mem[(u16)(SP_entry - 1)] = R1;                               // 06425D
    R1 = F_0640B1();                                             // 06425E
    mem[(u16)(SP_entry - 1)] = 0;                                // 064264
    R1 = F_064211();                                             // 064265
    mem[(u16)(SP_entry - 1 - 2)] = 1;                            // 06426B
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06426F
    mem[(u16)(SP_entry - 1)] = R1;                               // 064272
    R1 = F_0640CF();                                             // 064273
    mem[(u16)(SP_entry - 1)] = 0;                                // 064279
    R1 = F_064211();                                             // 06427A
    mem[(u16)(SP_entry - 1 - 3)] = 1;                            // 064280
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064284
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064288
    mem[(u16)(SP_entry - 1)] = R1;                               // 06428B
    R1 = F_0640F8();                                             // 06428C
    mem[(u16)(SP_entry - 1)] = 1;                                // 064292
    R1 = F_064211();                                             // 064293
    mem[(u16)(SP_entry - 1 - 3)] = 3;                            // 064299
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06429D
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0642A1
    mem[(u16)(SP_entry - 1)] = R1;                               // 0642A4
    R1 = F_0640B1();                                             // 0642A5
    mem[(u16)(SP_entry - 1)] = 1;                                // 0642AB
    R1 = F_064211();                                             // 0642AC
    mem[(u16)(SP_entry - 1 - 2)] = 3;                            // 0642B2
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0642B6
    mem[(u16)(SP_entry - 1)] = R1;                               // 0642B9
    R1 = F_0640CF();                                             // 0642BA
    mem[(u16)(SP_entry - 1)] = 1;                                // 0642C0
    R1 = F_064211();                                             // 0642C1
    mem[(u16)(SP_entry - 1 - 3)] = 3;                            // 0642C7
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0642CB
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0642CF
    mem[(u16)(SP_entry - 1)] = R1;                               // 0642D2
    R1 = F_0640F8();                                             // 0642D3
    mem[(u16)(SP_entry - 1)] = 1;                                // 0642D9
    R1 = F_064211();                                             // 0642DA
    mem[(u16)(SP_entry - 1 - 3)] = 5;                            // 0642E0
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0642E4
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0642E8
    mem[(u16)(SP_entry - 1)] = R1;                               // 0642EB
    R1 = F_0640B1();                                             // 0642EC
    mem[(u16)(SP_entry - 1)] = 1;                                // 0642F2
    R1 = F_064211();                                             // 0642F3
    mem[(u16)(SP_entry - 1 - 2)] = 5;                            // 0642F9
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0642FD
    mem[(u16)(SP_entry - 1)] = R1;                               // 064300
    R1 = F_0640CF();                                             // 064301
    mem[(u16)(SP_entry - 1)] = 1;                                // 064307
    R1 = F_064211();                                             // 064308
    mem[(u16)(SP_entry - 1 - 3)] = 5;                            // 06430E
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064312
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064316
    mem[(u16)(SP_entry - 1)] = R1;                               // 064319
    R1 = F_0640F8();                                             // 06431A
    mem[(u16)(SP_entry - 1)] = 1;                                // 064320
    R1 = F_064211();                                             // 064321
    mem[(u16)(SP_entry - 1 - 3)] = 7;                            // 064327
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06432B
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06432F
    mem[(u16)(SP_entry - 1)] = R1;                               // 064332
    R1 = F_0640B1();                                             // 064333
    mem[(u16)(SP_entry - 1)] = 1;                                // 064339
    R1 = F_064211();                                             // 06433A
    mem[(u16)(SP_entry - 1 - 2)] = 7;                            // 064340
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064344
    mem[(u16)(SP_entry - 1)] = R1;                               // 064347
    R1 = F_0640CF();                                             // 064348
    mem[(u16)(SP_entry - 1)] = 1;                                // 06434E
    R1 = F_064211();                                             // 06434F
    mem[(u16)(SP_entry - 1 - 3)] = 7;                            // 064355
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064359
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06435D
    mem[(u16)(SP_entry - 1)] = R1;                               // 064360
    R1 = F_0640F8();                                             // 064361
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 064367
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 06436C
    R1 = F_0641D2();                                             // 06436D
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 064372
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 064377
    R1 = F_0641D2();                                             // 064378
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06437D
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 064382
    R1 = F_0641D2();                                             // 064383
    mem[(u16)(SP_entry - 1 - 1)] = 7;                            // 064388
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 06438D
    R1 = F_0641D2();                                             // 06438E
    mem[(u16)(SP_entry - 1)] = 2;                                // 064394
    R1 = F_064211();                                             // 064395
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06439B
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06439F
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0643A3
    mem[(u16)(SP_entry - 1)] = R1;                               // 0643A6
    R1 = F_0640B1();                                             // 0643A7
    mem[(u16)(SP_entry - 1)] = 2;                                // 0643AD
    R1 = F_064211();                                             // 0643AE
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0643B4
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0643B8
    mem[(u16)(SP_entry - 1)] = R1;                               // 0643BB
    R1 = F_0640CF();                                             // 0643BC
    mem[(u16)(SP_entry - 1)] = 2;                                // 0643C2
    R1 = F_064211();                                             // 0643C3
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0643C9
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0643CD
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0643D1
    mem[(u16)(SP_entry - 1)] = R1;                               // 0643D4
    R1 = F_0640F8();                                             // 0643D5
    mem[(u16)(SP_entry - 1)] = 3;                                // 0643DB
    R1 = F_064211();                                             // 0643DC
    mem[(u16)(SP_entry - 1 - 3)] = 2;                            // 0643E2
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0643E6
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0643EA
    mem[(u16)(SP_entry - 1)] = R1;                               // 0643ED
    R1 = F_0640B1();                                             // 0643EE
    mem[(u16)(SP_entry - 1)] = 3;                                // 0643F4
    R1 = F_064211();                                             // 0643F5
    mem[(u16)(SP_entry - 1 - 2)] = 2;                            // 0643FB
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0643FF
    mem[(u16)(SP_entry - 1)] = R1;                               // 064402
    R1 = F_0640CF();                                             // 064403
    mem[(u16)(SP_entry - 1)] = 3;                                // 064409
    R1 = F_064211();                                             // 06440A
    mem[(u16)(SP_entry - 1 - 3)] = 2;                            // 064410
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064414
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064418
    mem[(u16)(SP_entry - 1)] = R1;                               // 06441B
    R1 = F_0640F8();                                             // 06441C
    mem[(u16)(SP_entry - 1)] = 0;                                // 064422
    R1 = F_064211();                                             // 064423
    mem[(u16)(SP_entry - 1 - 3)] = 4;                            // 064429
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06442D
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064431
    mem[(u16)(SP_entry - 1)] = R1;                               // 064434
    R1 = F_0640B1();                                             // 064435
    mem[(u16)(SP_entry - 1)] = 0;                                // 06443B
    R1 = F_064211();                                             // 06443C
    mem[(u16)(SP_entry - 1 - 2)] = 4;                            // 064442
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064446
    mem[(u16)(SP_entry - 1)] = R1;                               // 064449
    R1 = F_0640CF();                                             // 06444A
    mem[(u16)(SP_entry - 1)] = 0;                                // 064450
    R1 = F_064211();                                             // 064451
    mem[(u16)(SP_entry - 1 - 3)] = 4;                            // 064457
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06445B
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06445F
    mem[(u16)(SP_entry - 1)] = R1;                               // 064462
    R1 = F_0640F8();                                             // 064463
    mem[(u16)(SP_entry - 1)] = 0;                                // 064469
    R1 = F_064211();                                             // 06446A
    mem[(u16)(SP_entry - 1 - 3)] = 6;                            // 064470
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 064474
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 064478
    mem[(u16)(SP_entry - 1)] = R1;                               // 06447B
    R1 = F_0640B1();                                             // 06447C
    mem[(u16)(SP_entry - 1)] = 0;                                // 064482
    R1 = F_064211();                                             // 064483
    mem[(u16)(SP_entry - 1 - 2)] = 6;                            // 064489
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06448D
    mem[(u16)(SP_entry - 1)] = R1;                               // 064490
    R1 = F_0640CF();                                             // 064491
    mem[(u16)(SP_entry - 1)] = 0;                                // 064497
    R1 = F_064211();                                             // 064498
    mem[(u16)(SP_entry - 1 - 3)] = 6;                            // 06449E
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0644A2
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0644A6
    mem[(u16)(SP_entry - 1)] = R1;                               // 0644A9
    R1 = F_0640F8();                                             // 0644AA
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0644B0
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0644B5
    R1 = F_0641D2();                                             // 0644B6
    mem[(u16)(SP_entry - 1 - 1)] = 2;                            // 0644BB
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0644C0
    R1 = F_0641D2();                                             // 0644C1
    mem[(u16)(SP_entry - 1 - 1)] = 4;                            // 0644C6
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0644CB
    R1 = F_0641D2();                                             // 0644CC
    mem[(u16)(SP_entry - 1 - 1)] = 6;                            // 0644D1
    mem[(u16)(SP_entry - 1)] = 0x40;                             // 0644D6
    R1 = F_0641D2();                                             // 0644D7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0644DB
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0644DB
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0644F2(void)
{
    frame_0 = BP;                                                // 0644F2
    mem[(u16)(SP_entry - 1 - 1)] = 0x540E;                       // 0644FB
    mem[(u16)(SP_entry - 1)] = 0;                                // 0644FC
    R1 = F_064128(local_2, local_1);                             // 0644FD
    if ((g_540E & 0x80) == 0) goto L_06450D;     // 064507
    g_5468 = 1;                                                  // 06450C
L_06450D:
    local_2 = 0x5419;                                            // 064513
    local_1 = 0;                                                 // 064514
    R1 = F_064128(local_2, local_1);                             // 064515
    local_2 = 0x5424;                                            // 06451C
    local_1 = 0;                                                 // 06451D
    R1 = F_064128(local_2, local_1);                             // 06451E
    local_2 = 0x542F;                                            // 064525
    local_1 = 0;                                                 // 064526
    R1 = F_064128(local_2, local_1);                             // 064527
    local_2 = 0x543A;                                            // 06452E
    local_1 = 0;                                                 // 06452F
    R1 = F_064128(local_2, local_1);                             // 064530
    local_2 = 0x5445;                                            // 064537
    local_1 = 0;                                                 // 064538
    R1 = F_064128(local_2, local_1);                             // 064539
    local_2 = 0x5450;                                            // 064540
    local_1 = 0;                                                 // 064541
    R1 = F_064128(local_2, local_1);                             // 064542
    local_2 = 0x545B;                                            // 064549
    local_1 = 0;                                                 // 06454A
    R1 = F_064128(local_2, local_1);                             // 06454B
    return;                                                     // 06454E
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_064601(void)
{
    frame_0 = BP;                                                // 064601
    g_5402 = 0xFFFF;                                             // 064608
    g_5403 = 0xFFFF;                                             // 06460D
    g_5404 = 0;                                                  // 064612
    g_5405 = 0;                                                  // 064617
    g_5406 = 0;                                                  // 06461C
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06461D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06461D
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R4
void F_06461E(void)
{
    frame_0 = BP;                                                // 06461E
    if (g_5406 == 0) goto L_06462C;     // 064626
    R1 = 0xDB70;                                                 // 06462B
    R2 = 0x64;                                                   // 06462B
    return;                                                     // 06462B
L_06462C:
    R1 = 0xA170;                                                 // 064630
    R2 = 0x65;                                                   // 064630
    return;                                                     // 064630
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R4
void F_064632(void)
{
    frame_0 = BP;                                                // 064632
    if (g_5406 == 0) goto L_064640;     // 06463A
    R1 = 0xA170;                                                 // 06463F
    R2 = 0x65;                                                   // 06463F
    return;                                                     // 06463F
L_064640:
    R1 = 0xDB70;                                                 // 064644
    R2 = 0x64;                                                   // 064644
    return;                                                     // 064644
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_064646(void)
{
    frame_0 = BP;                                                // 064646
    g_5406 = g_5406 ^ 1;                                         // 064651
    R1 = F_064632();                                             // 064652
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 064657
    mem[(u16)(SP_entry - 1)] = R2;                               // 064658
    F_06D8AC(local_2, local_1);                                  // 064659
    if (g_5406 == 0) goto L_064667;     // 064661
    R1 = 0xDB70;                                                 // 064666
    R2 = 0x64;                                                   // 064666
    return;                                                     // 064666
L_064667:
    R1 = 0xA170;                                                 // 06466B
    R2 = 0x65;                                                   // 06466B
    return;                                                     // 06466B
}

// call, 4 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06466D(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 06466D
    if (mem[(u16)(SP_entry - 1 + 6)] != 0xFFFF) goto L_064677;     // 064674
    goto L_0646D2;                                         // 064675
L_064677:
    R1 = F_06461E();                                             // 064677
    local_7 = R1;                                                // 064679
    local_6 = R2;                                                // 06467A
    t2 = arg_0;                                                  // 064680
    t3 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 064680
    local_8 = ((s16)arg_0 >> 0xF);                               // 064680
    mem[(u16)(SP_entry + 0xFFF8 - 1)] = t2;                      // 064681
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1)] = 0;                   // 064685
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1)] = 0x600;           // 064685
    R1 = F_091EFB();                                             // 064686
    t8 = R2 + local_6 + (((R1 + local_7 >> 16) & 1));            // 06468B
    local_7 = R1 + local_7;                                      // 06468B
    local_6 = t8;                                                // 06468C
    t13 = local_6 << 1 | ((t3 << 4 | local_7 >> 0xC) & 0xF) >> 3; // 064692
    local_5 = local_7 << 1;                                      // 064692
    local_4 = t13;                                               // 064693
    t19 = arg_1;                                                 // 064699
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_1 >> 0xF); // 064699
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1)] = t19; // 06469A
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06469E
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xC00; // 06469E
    R1 = F_091EFB();                                             // 06469F
    local_3 = R1;                                                // 0646A2
    local_2 = R2;                                                // 0646A3
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 - 1)] = arg_2; // 0646A7
    t24 = local_3;                                               // 0646AF
    t26 = local_2;                                               // 0646AF
    t27 = ((s16)local_2 >> 0xF);                                 // 0646AF
    local_1 = ((s16)local_2 >> 0xF);                             // 0646AF
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1)] = t24; // 0646B2
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 1)] = t26; // 0646B3
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = t27; // 0646B4
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = local_1; // 0646B6
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = 0; // 0646BA
    R1 = F_09167E();                                             // 0646BB
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1)] = arg_2; // 0646C1
    t35 = local_4;                                               // 0646C6
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 1)] = local_5; // 0646C6
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = t35; // 0646C7
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = 0xC00; // 0646CD
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = 0; // 0646CE
    R1 = F_090000(local_12, local_11, local_10, local_9);        // 0646CF
L_0646D2:
    return;                                                     // 0646D3
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0646D4(void)
{
    frame_0 = BP;                                                // 0646D4
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x4FFF) goto L_064712;     // 0646DA
    if (g_540B == 0xA00) goto L_06470D;     // 0646E1
    if (g_5408 == 0xFFFF) goto L_0646F4;     // 0646E8
    local_1 = g_5408;                                            // 0646F0
    R1 = F_091C93();                                             // 0646F1
L_0646F4:
    local_3 = 0xBECC;                                            // 0646FA
    local_2 = 9;                                                 // 0646FB
    local_1 = 0;                                                 // 0646FF
    R1 = F_090F7F(local_3, local_2, local_1);                    // 064700
    g_5408 = R1;                                                 // 064706
    g_540B = 0xA00;                                              // 06470C
L_06470D:
    R1 = g_5408;                                                 // 064711
    return;                                                     // 064711
L_064712:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_06474D;     // 064715
    if (g_540D == 0x800) goto L_064748;     // 06471C
    if (g_540A == 0xFFFF) goto L_06472F;     // 064723
    local_1 = g_540A;                                            // 06472B
    R1 = F_091C93();                                             // 06472C
L_06472F:
    local_3 = 0xBEE1;                                            // 064735
    local_2 = 9;                                                 // 064736
    local_1 = 0;                                                 // 06473A
    R1 = F_090F7F(local_3, local_2, local_1);                    // 06473B
    g_540A = R1;                                                 // 064741
    g_540D = 0x800;                                              // 064747
L_064748:
    R1 = g_540A;                                                 // 06474C
    return;                                                     // 06474C
L_06474D:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_064756;     // 064750
    R1 = g_5403;                                                 // 064755
    return;                                                     // 064755
L_064756:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_064791;     // 064759
    if (g_540C == 0x400) goto L_06478C;     // 064760
    if (g_5409 == 0xFFFF) goto L_064773;     // 064767
    local_1 = g_5409;                                            // 06476F
    R1 = F_091C93();                                             // 064770
L_064773:
    local_3 = 0xBEE1;                                            // 064779
    local_2 = 9;                                                 // 06477A
    local_1 = 0;                                                 // 06477E
    R1 = F_090F7F(local_3, local_2, local_1);                    // 06477F
    g_5409 = R1;                                                 // 064785
    g_540C = 0x400;                                              // 06478B
L_06478C:
    R1 = g_5409;                                                 // 064790
    return;                                                     // 064790
L_064791:
    R1 = g_5402;                                                 // 064795
    return;                                                     // 064795
}

// call, 8 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_064797(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 064797
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 06479F
    R1 = F_0646D4();                                             // 0647A0
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 0647A3
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 0647A7
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 5)]; // 0647AB
    R1 = F_06DCAF();                                             // 0647AC
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0647AE
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0647AF
    t4 = mem[(u16)(SP_entry - 1 - 1)];                           // 0647B4
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 - 2)]; // 0647B4
    mem[(u16)(SP_entry - 1 - 4)] = t4;                           // 0647B5
    R1 = F_08FE15(local_6, local_5);                             // 0647B6
    mem[(u16)(SP_entry - 1)] = R1;                               // 0647B9
    if (mem[(u16)(SP_entry - 1)] != 0xFFFF) goto L_0647C0;     // 0647BD
    return;                                                     // 0647BF
L_0647C0:
    local_7 = arg_2;                                             // 0647C4
    local_6 = local_1;                                           // 0647C8
    local_5 = local_4;                                           // 0647CC
    R1 = F_06466D(local_7, local_6, local_5);                    // 0647CD
    t12 = local_2 + (local_3 >= 0xFFFE);                         // 0647D4
    local_3 = local_3 + 2;                                       // 0647D4
    local_2 = t12;                                               // 0647D5
    t16 = local_2;                                               // 0647DA
    local_6 = local_3;                                           // 0647DA
    local_5 = t16;                                               // 0647DB
    R1 = F_08FE15(local_6, local_5);                             // 0647DC
    local_1 = R1;                                                // 0647DF
    if (local_1 != 0xFFFF) goto L_0647E6;     // 0647E3
    return;                                                     // 0647E5
L_0647E6:
    local_7 = arg_2 + 1;                                         // 0647EB
    local_6 = local_1;                                           // 0647EF
    local_5 = local_4;                                           // 0647F3
    R1 = F_06466D(local_7, local_6, local_5);                    // 0647F4
    t24 = local_2 + (local_3 >= 0xFFFE);                         // 0647FB
    local_3 = local_3 + 2;                                       // 0647FB
    local_2 = t24;                                               // 0647FC
    t28 = local_2;                                               // 064801
    local_6 = local_3;                                           // 064801
    local_5 = t28;                                               // 064802
    R1 = F_08FE15(local_6, local_5);                             // 064803
    local_1 = R1;                                                // 064806
    if (local_1 != 0xFFFF) goto L_06480D;     // 06480A
    return;                                                     // 06480C
L_06480D:
    local_7 = arg_2 + 2;                                         // 064812
    local_6 = local_1;                                           // 064816
    local_5 = local_4;                                           // 06481A
    R1 = F_06466D(local_7, local_6, local_5);                    // 06481B
    t36 = local_2 + (local_3 >= 0xFFFE);                         // 064822
    local_3 = local_3 + 2;                                       // 064822
    local_2 = t36;                                               // 064823
    t40 = local_2;                                               // 064828
    local_6 = local_3;                                           // 064828
    local_5 = t40;                                               // 064829
    R1 = F_08FE15(local_6, local_5);                             // 06482A
    local_1 = R1;                                                // 06482D
    if (local_1 != 0xFFFF) goto L_064834;     // 064831
    return;                                                     // 064833
L_064834:
    local_7 = arg_2 + 3;                                         // 064839
    local_6 = local_1;                                           // 06483D
    local_5 = local_4;                                           // 064841
    R1 = F_06466D(local_7, local_6, local_5);                    // 064842
    t48 = local_2 + (local_3 >= 0xFFFE);                         // 064849
    local_3 = local_3 + 2;                                       // 064849
    local_2 = t48;                                               // 06484A
    return;                                                     // 06484C
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06484D(void)
{
    frame_0 = BP;                                                // 06484D
    if (g_5404 != 0) goto L_064858;     // 064855
    goto L_0649CD;                                         // 064856
L_064858:
    R1 = F_08FE0B();  /* register inputs: R2 */                  // 064858
    if (g_5405 == 0) goto L_064882;     // 06485F
    if (g_5405 != 1) goto L_064868;     // 064865
    goto L_0648D4;                                         // 064866
L_064868:
    if (g_5405 != 2) goto L_064870;     // 06486D
    goto L_064924;                                         // 06486E
L_064870:
    if (g_5405 != 3) goto L_064878;     // 064875
    goto L_064974;                                         // 064876
L_064878:
    if (g_5405 != 4) goto L_064880;     // 06487D
    goto L_0649C3;                                         // 06487E
L_064880:
    goto L_0649CB;                                         // 064880
L_064882:
    R1 = F_064646();                                             // 064882
    if (g_5402 == 0xFFFF) goto L_0648C9;     // 06488A
    if ((g_540E & 1) == 0) goto L_0648AA;     // 064891
    local_3 = g_5410;                                            // 064899
    local_2 = ((s16)g_5411 >> 6);                                // 0648A2
    local_1 = 1;                                                 // 0648A6
    R1 = F_064797(local_3, local_2, local_1);                    // 0648A7
L_0648AA:
    if ((g_5419 & 1) == 0) goto L_0648C9;     // 0648B0
    local_3 = g_541B;                                            // 0648B8
    local_2 = ((s16)g_541C >> 6);                                // 0648C1
    local_1 = 5;                                                 // 0648C5
    R1 = F_064797(local_3, local_2, local_1);                    // 0648C6
L_0648C9:
    g_5405 = g_5405 + 1;                                         // 0648D1
    goto L_0649CB;                                         // 0648D2
L_0648D4:
    if (g_5402 == 0xFFFF) goto L_064919;     // 0648DA
    if ((g_5424 & 1) == 0) goto L_0648FA;     // 0648E1
    local_3 = g_5426;                                            // 0648E9
    local_2 = ((s16)g_5427 >> 6);                                // 0648F2
    local_1 = 9;                                                 // 0648F6
    R1 = F_064797(local_3, local_2, local_1);                    // 0648F7
L_0648FA:
    if ((g_542F & 1) == 0) goto L_064919;     // 064900
    local_3 = g_5431;                                            // 064908
    local_2 = ((s16)g_5432 >> 6);                                // 064911
    local_1 = 0xD;                                               // 064915
    R1 = F_064797(local_3, local_2, local_1);                    // 064916
L_064919:
    g_5405 = g_5405 + 1;                                         // 064921
    goto L_0649CB;                                         // 064922
L_064924:
    if (g_5402 == 0xFFFF) goto L_064969;     // 06492A
    if ((g_543A & 1) == 0) goto L_06494A;     // 064931
    local_3 = g_543C;                                            // 064939
    local_2 = ((s16)g_543D >> 6);                                // 064942
    local_1 = 0x11;                                              // 064946
    R1 = F_064797(local_3, local_2, local_1);                    // 064947
L_06494A:
    if ((g_5445 & 1) == 0) goto L_064969;     // 064950
    local_3 = g_5447;                                            // 064958
    local_2 = ((s16)g_5448 >> 6);                                // 064961
    local_1 = 0x15;                                              // 064965
    R1 = F_064797(local_3, local_2, local_1);                    // 064966
L_064969:
    g_5405 = g_5405 + 1;                                         // 064971
    goto L_0649CB;                                         // 064972
L_064974:
    if (g_5402 == 0xFFFF) goto L_0649B9;     // 06497A
    if ((g_5450 & 1) == 0) goto L_06499A;     // 064981
    local_3 = g_5452;                                            // 064989
    local_2 = ((s16)g_5453 >> 6);                                // 064992
    local_1 = 0x19;                                              // 064996
    R1 = F_064797(local_3, local_2, local_1);                    // 064997
L_06499A:
    if ((g_545B & 1) == 0) goto L_0649B9;     // 0649A0
    local_3 = g_545D;                                            // 0649A8
    local_2 = ((s16)g_545E >> 6);                                // 0649B1
    local_1 = 0x1D;                                              // 0649B5
    R1 = F_064797(local_3, local_2, local_1);                    // 0649B6
L_0649B9:
    g_5405 = g_5405 + 1;                                         // 0649C1
    goto L_0649CB;                                         // 0649C2
L_0649C3:
    g_5405 = 0;                                                  // 0649C7
    R1 = F_0644F2();                                             // 0649C8
    goto L_0649CB;                                         // 0649CA
L_0649CB:
    R1 = F_08FE10();  /* register inputs: R2 */                  // 0649CB
L_0649CD:
    return;                                                     // 0649CD
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0649CE(void)
{
    frame_0 = BP;                                                // 0649CE
    mem[(u16)(SP_entry - 1)] = g_5402;                           // 0649D8
    R1 = F_091C93();                                             // 0649D9
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 0649DC
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0649DC
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0649DD(void)
{
    frame_0 = BP;                                                // 0649DD
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0649E5
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 0649E5
    mem[(u16)(SP_entry - 1 - 1)] = t1;                           // 0649E6
    mem[(u16)(SP_entry - 1)] = 0;                                // 0649EA
    R1 = F_090F7F(local_3, local_2, local_1);                    // 0649EB
    g_5402 = R1;                                                 // 0649F1
    if (g_5402 == 0xFFFF) goto L_0649FE;     // 0649F8
    g_5404 = 1;                                                  // 0649FD
L_0649FE:
    return;                                                     // 0649FE
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0649FF(u16 arg_0)
{
    frame_0 = BP;                                                // 0649FF
    if (g_5403 == 0xFFFF) goto L_064A0C;     // 064A09
    R1 = F_064A39();                                             // 064A0A
L_064A0C:
    local_2 = 0x7766;                                            // 064A0F
    local_1 = 9;                                                 // 064A11
    t3 = arg_0 + 2;                                              // 064A18
    local_6 = ((s16)((u16)(arg_0 + 2)) >> 0xF);                  // 064A18
    mem[(u16)(SP_entry + 0xFFFA - 1)] = t3;                      // 064A19
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1)] = 0;                   // 064A1C
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1)] = 0x1A;            // 064A1C
    R1 = F_091EFB();                                             // 064A1D
    t7 = (R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFE) & 0x3F) + (R1 + local_2 == 0xFFFD) & 0x3F; // 064A2B
    t10 = mem[(((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFE) & 0x3F) + (R1 + local_2 == 0xFFFD) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 3)]; // 064A2B
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 2)]; // 064A2B
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1 - 1 + 6)] = t10;     // 064A2C
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1 - 1 + 7)] = 0;       // 064A30
    DS = t7;                                                     // 064A31
    R1 = F_090F7F(local_5, local_4, local_3);                    // 064A31
    g_5403 = R1;                                                 // 064A37
    t12 = mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1 - 1 + 0xB)];   // 064A38
    goto *(((t12 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1 - 1 + 0xC)]);  /* computed jump */ // 064A38
}

// prologue, 5 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_064A39(void)
{
    frame_0 = BP;                                                // 064A39
    mem[(u16)(SP_entry - 1)] = g_5403;                           // 064A43
    R1 = F_091C93();                                             // 064A44
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 064A47
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 064A47
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_064A48(void)
{
    frame_0 = BP;                                                // 064A48
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_064A55;     // 064A4D
    if (arg_0 != 1) goto L_064A53;     // 064A50
    goto L_064CFC;                                         // 064A51
L_064A53:
    goto L_064FA2;                                         // 064A53
L_064A55:
    local_4 = 1;                                                 // 064A59
    local_3 = g_4E74;                                            // 064A60
    local_2 = g_4E75;                                            // 064A67
    local_1 = 0;                                                 // 064A6B
    R1 = F_06D68A();                                             // 064A6C
    local_4 = 3;                                                 // 064A71
    local_3 = g_4E74;                                            // 064A78
    local_2 = g_4E75;                                            // 064A7F
    local_1 = 0;                                                 // 064A83
    R1 = F_06D68A();                                             // 064A84
    local_4 = 5;                                                 // 064A89
    local_3 = g_4E74;                                            // 064A90
    local_2 = g_4E75;                                            // 064A97
    local_1 = 0;                                                 // 064A9B
    R1 = F_06D68A();                                             // 064A9C
    local_4 = 7;                                                 // 064AA1
    local_3 = g_4E74;                                            // 064AA8
    local_2 = g_4E75;                                            // 064AAF
    local_1 = 0;                                                 // 064AB3
    R1 = F_06D68A();                                             // 064AB4
    local_4 = 0;                                                 // 064AB9
    local_3 = g_4E76;                                            // 064AC0
    local_2 = g_4E77;                                            // 064AC7
    local_1 = 0;                                                 // 064ACB
    R1 = F_06D68A();                                             // 064ACC
    local_4 = 2;                                                 // 064AD1
    local_3 = g_4E76;                                            // 064AD8
    local_2 = g_4E77;                                            // 064ADF
    local_1 = 0;                                                 // 064AE3
    R1 = F_06D68A();                                             // 064AE4
    local_4 = 4;                                                 // 064AE9
    local_3 = g_4E76;                                            // 064AF0
    local_2 = g_4E77;                                            // 064AF7
    local_1 = 0;                                                 // 064AFB
    R1 = F_06D68A();                                             // 064AFC
    local_4 = 6;                                                 // 064B01
    local_3 = g_4E74;                                            // 064B08
    local_2 = g_4E75;                                            // 064B0F
    local_1 = 0;                                                 // 064B13
    R1 = F_06D68A();                                             // 064B14
    local_2 = g_5410;                                            // 064B1D
    local_1 = ((s16)g_5411 >> 6);                                // 064B26
    R1 = F_063C8F();                                             // 064B27
    local_2 = 0;                                                 // 064B2C
    local_1 = R1;                                                // 064B2F
    R1 = F_06403A();                                             // 064B30
    local_2 = g_5426;                                            // 064B38
    local_1 = ((s16)g_5427 >> 6);                                // 064B41
    R1 = F_063C8F();                                             // 064B42
    local_2 = 2;                                                 // 064B47
    local_1 = R1;                                                // 064B4A
    R1 = F_06403A();                                             // 064B4B
    local_2 = g_543C;                                            // 064B53
    local_1 = ((s16)g_543D >> 6);                                // 064B5C
    R1 = F_063C8F();                                             // 064B5D
    local_2 = 4;                                                 // 064B62
    local_1 = R1;                                                // 064B65
    R1 = F_06403A();                                             // 064B66
    local_2 = g_5452;                                            // 064B6E
    local_1 = ((s16)g_5453 >> 6);                                // 064B77
    R1 = F_063C8F();                                             // 064B78
    local_2 = 6;                                                 // 064B7D
    local_1 = R1;                                                // 064B80
    R1 = F_06403A();                                             // 064B81
    local_2 = g_541B;                                            // 064B89
    local_1 = ((s16)g_541C >> 6);                                // 064B92
    R1 = F_063C8F();                                             // 064B93
    local_2 = 1;                                                 // 064B98
    local_1 = R1;                                                // 064B9B
    R1 = F_06403A();                                             // 064B9C
    local_2 = g_5431;                                            // 064BA4
    local_1 = ((s16)g_5432 >> 6);                                // 064BAD
    R1 = F_063C8F();                                             // 064BAE
    local_2 = 3;                                                 // 064BB3
    local_1 = R1;                                                // 064BB6
    R1 = F_06403A();                                             // 064BB7
    local_2 = g_5447;                                            // 064BBF
    local_1 = ((s16)g_5448 >> 6);                                // 064BC8
    R1 = F_063C8F();                                             // 064BC9
    local_2 = 5;                                                 // 064BCE
    local_1 = R1;                                                // 064BD1
    R1 = F_06403A();                                             // 064BD2
    local_2 = g_545D;                                            // 064BDA
    local_1 = ((s16)g_545E >> 6);                                // 064BE3
    R1 = F_063C8F();                                             // 064BE4
    local_2 = 7;                                                 // 064BE9
    local_1 = R1;                                                // 064BEC
    R1 = F_06403A();                                             // 064BED
    local_4 = 0;                                                 // 064BF3
    local_3 = g_5417;                                            // 064BFA
    t75 = (((s16)g_5418 >> 4) & 3) << 2 | ((g_5418 & 0xF | SB >> 4) & 0xF) >> 2; // 064C03
    local_2 = ((s16)g_5418 >> 6);                                // 064C03
    local_1 = 1;                                                 // 064C07
    SB = t75;                                                    // 064C08
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064C08
    local_2 = g_542D;                                            // 064C11
    local_1 = ((s16)g_542E >> 6);                                // 064C1A
    R1 = F_063C8F();                                             // 064C1B
    local_4 = 2;                                                 // 064C21
    local_3 = g_542D;                                            // 064C28
    t85 = (((s16)g_542E >> 4) & 3) << 2 | ((g_542E & 0xF | SB >> 4) & 0xF) >> 2; // 064C31
    local_2 = ((s16)g_542E >> 6);                                // 064C31
    local_1 = R1;                                                // 064C34
    SB = t85;                                                    // 064C35
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064C35
    local_2 = g_5443;                                            // 064C3E
    local_1 = ((s16)g_5444 >> 6);                                // 064C47
    R1 = F_063C8F();                                             // 064C48
    local_4 = 4;                                                 // 064C4E
    local_3 = g_5443;                                            // 064C55
    t95 = (((s16)g_5444 >> 4) & 3) << 2 | ((g_5444 & 0xF | SB >> 4) & 0xF) >> 2; // 064C5E
    local_2 = ((s16)g_5444 >> 6);                                // 064C5E
    local_1 = R1;                                                // 064C61
    SB = t95;                                                    // 064C62
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064C62
    local_2 = g_5459;                                            // 064C6B
    local_1 = ((s16)g_545A >> 6);                                // 064C74
    R1 = F_063C8F();                                             // 064C75
    local_4 = 6;                                                 // 064C7B
    local_3 = g_5459;                                            // 064C82
    t105 = (((s16)g_545A >> 4) & 3) << 2 | ((g_545A & 0xF | SB >> 4) & 0xF) >> 2; // 064C8B
    local_2 = ((s16)g_545A >> 6);                                // 064C8B
    local_1 = R1;                                                // 064C8E
    SB = t105;                                                   // 064C8F
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064C8F
    local_4 = 1;                                                 // 064C94
    local_3 = g_5422;                                            // 064C9B
    t110 = (((s16)g_5423 >> 4) & 3) << 2 | ((g_5423 & 0xF | SB >> 4) & 0xF) >> 2; // 064CA4
    local_2 = ((s16)g_5423 >> 6);                                // 064CA4
    local_1 = 0;                                                 // 064CA8
    SB = t110;                                                   // 064CA9
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064CA9
    local_4 = 3;                                                 // 064CAE
    local_3 = g_5438;                                            // 064CB5
    t115 = (((s16)g_5439 >> 4) & 3) << 2 | ((g_5439 & 0xF | SB >> 4) & 0xF) >> 2; // 064CBE
    local_2 = ((s16)g_5439 >> 6);                                // 064CBE
    local_1 = 0;                                                 // 064CC2
    SB = t115;                                                   // 064CC3
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064CC3
    local_4 = 5;                                                 // 064CC8
    local_3 = g_544E;                                            // 064CCF
    t120 = (((s16)g_544F >> 4) & 3) << 2 | ((g_544F & 0xF | SB >> 4) & 0xF) >> 2; // 064CD8
    local_2 = ((s16)g_544F >> 6);                                // 064CD8
    local_1 = 0;                                                 // 064CDC
    SB = t120;                                                   // 064CDD
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064CDD
    local_4 = 7;                                                 // 064CE2
    local_3 = g_5464;                                            // 064CE9
    t125 = (((s16)g_5465 >> 4) & 3) << 2 | ((g_5465 & 0xF | SB >> 4) & 0xF) >> 2; // 064CF2
    local_2 = ((s16)g_5465 >> 6);                                // 064CF2
    local_1 = 0;                                                 // 064CF6
    SB = t125;                                                   // 064CF7
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064CF7
    goto L_064FA2;                                         // 064CFA
L_064CFC:
    local_4 = 1;                                                 // 064D00
    local_3 = g_4E74;                                            // 064D07
    local_2 = g_4E75;                                            // 064D0E
    local_1 = 0;                                                 // 064D12
    R1 = F_06D68A();                                             // 064D13
    local_4 = 3;                                                 // 064D18
    local_3 = g_4E74;                                            // 064D1F
    local_2 = g_4E75;                                            // 064D26
    local_1 = 0;                                                 // 064D2A
    R1 = F_06D68A();                                             // 064D2B
    local_4 = 5;                                                 // 064D30
    local_3 = g_4E74;                                            // 064D37
    local_2 = g_4E75;                                            // 064D3E
    local_1 = 0;                                                 // 064D42
    R1 = F_06D68A();                                             // 064D43
    local_4 = 7;                                                 // 064D48
    local_3 = g_4E74;                                            // 064D4F
    local_2 = g_4E75;                                            // 064D56
    local_1 = 0;                                                 // 064D5A
    R1 = F_06D68A();                                             // 064D5B
    local_4 = 0;                                                 // 064D60
    local_3 = g_4E76;                                            // 064D67
    local_2 = g_4E77;                                            // 064D6E
    local_1 = 0;                                                 // 064D72
    R1 = F_06D68A();                                             // 064D73
    local_4 = 2;                                                 // 064D78
    local_3 = g_4E76;                                            // 064D7F
    local_2 = g_4E77;                                            // 064D86
    local_1 = 0;                                                 // 064D8A
    R1 = F_06D68A();                                             // 064D8B
    local_4 = 4;                                                 // 064D90
    local_3 = g_4E76;                                            // 064D97
    local_2 = g_4E77;                                            // 064D9E
    local_1 = 0;                                                 // 064DA2
    R1 = F_06D68A();                                             // 064DA3
    local_4 = 6;                                                 // 064DA8
    local_3 = g_4E76;                                            // 064DAF
    local_2 = g_4E77;                                            // 064DB6
    local_1 = 0;                                                 // 064DBA
    R1 = F_06D68A();                                             // 064DBB
    local_2 = g_5410;                                            // 064DC4
    local_1 = ((s16)g_5411 >> 6);                                // 064DCD
    R1 = F_063C8F();                                             // 064DCE
    local_2 = 0;                                                 // 064DD3
    local_1 = R1;                                                // 064DD6
    R1 = F_06403A();                                             // 064DD7
    local_2 = g_5426;                                            // 064DDF
    local_1 = ((s16)g_5427 >> 6);                                // 064DE8
    R1 = F_063C8F();                                             // 064DE9
    local_2 = 2;                                                 // 064DEE
    local_1 = R1;                                                // 064DF1
    R1 = F_06403A();                                             // 064DF2
    local_2 = g_543C;                                            // 064DFA
    local_1 = ((s16)g_543D >> 6);                                // 064E03
    R1 = F_063C8F();                                             // 064E04
    local_2 = 4;                                                 // 064E09
    local_1 = R1;                                                // 064E0C
    R1 = F_06403A();                                             // 064E0D
    local_2 = g_5452;                                            // 064E15
    local_1 = ((s16)g_5453 >> 6);                                // 064E1E
    R1 = F_063C8F();                                             // 064E1F
    local_2 = 6;                                                 // 064E24
    local_1 = R1;                                                // 064E27
    R1 = F_06403A();                                             // 064E28
    local_2 = g_541B;                                            // 064E30
    local_1 = ((s16)g_541C >> 6);                                // 064E39
    R1 = F_063C8F();                                             // 064E3A
    local_2 = 1;                                                 // 064E3F
    local_1 = R1;                                                // 064E42
    R1 = F_06403A();                                             // 064E43
    local_2 = g_5431;                                            // 064E4B
    local_1 = ((s16)g_5432 >> 6);                                // 064E54
    R1 = F_063C8F();                                             // 064E55
    local_2 = 3;                                                 // 064E5A
    local_1 = R1;                                                // 064E5D
    R1 = F_06403A();                                             // 064E5E
    local_2 = g_5447;                                            // 064E66
    local_1 = ((s16)g_5448 >> 6);                                // 064E6F
    R1 = F_063C8F();                                             // 064E70
    local_2 = 5;                                                 // 064E75
    local_1 = R1;                                                // 064E78
    R1 = F_06403A();                                             // 064E79
    local_2 = g_545D;                                            // 064E81
    local_1 = ((s16)g_545E >> 6);                                // 064E8A
    R1 = F_063C8F();                                             // 064E8B
    local_2 = 7;                                                 // 064E90
    local_1 = R1;                                                // 064E93
    R1 = F_06403A();                                             // 064E94
    local_4 = 0;                                                 // 064E9A
    local_3 = g_5417;                                            // 064EA1
    t202 = (((s16)g_5418 >> 4) & 3) << 2 | ((g_5418 & 0xF | SB >> 4) & 0xF) >> 2; // 064EAA
    local_2 = ((s16)g_5418 >> 6);                                // 064EAA
    local_1 = 0;                                                 // 064EAE
    SB = t202;                                                   // 064EAF
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064EAF
    local_4 = 2;                                                 // 064EB4
    local_3 = g_542D;                                            // 064EBB
    t207 = (((s16)g_542E >> 4) & 3) << 2 | ((g_542E & 0xF | SB >> 4) & 0xF) >> 2; // 064EC4
    local_2 = ((s16)g_542E >> 6);                                // 064EC4
    local_1 = 0;                                                 // 064EC8
    SB = t207;                                                   // 064EC9
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064EC9
    local_4 = 4;                                                 // 064ECE
    local_3 = g_5443;                                            // 064ED5
    t212 = (((s16)g_5444 >> 4) & 3) << 2 | ((g_5444 & 0xF | SB >> 4) & 0xF) >> 2; // 064EDE
    local_2 = ((s16)g_5444 >> 6);                                // 064EDE
    local_1 = 0;                                                 // 064EE2
    SB = t212;                                                   // 064EE3
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064EE3
    local_4 = 6;                                                 // 064EE8
    local_3 = g_5459;                                            // 064EEF
    t217 = (((s16)g_545A >> 4) & 3) << 2 | ((g_545A & 0xF | SB >> 4) & 0xF) >> 2; // 064EF8
    local_2 = ((s16)g_545A >> 6);                                // 064EF8
    local_1 = 0;                                                 // 064EFC
    SB = t217;                                                   // 064EFD
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064EFD
    local_4 = 1;                                                 // 064F02
    local_3 = g_5422;                                            // 064F09
    t222 = (((s16)g_5423 >> 4) & 3) << 2 | ((g_5423 & 0xF | SB >> 4) & 0xF) >> 2; // 064F12
    local_2 = ((s16)g_5423 >> 6);                                // 064F12
    local_1 = 1;                                                 // 064F16
    SB = t222;                                                   // 064F17
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064F17
    local_2 = g_5438;                                            // 064F20
    local_1 = ((s16)g_5439 >> 6);                                // 064F29
    R1 = F_063C8F();                                             // 064F2A
    local_4 = 3;                                                 // 064F30
    local_3 = g_5438;                                            // 064F37
    t232 = (((s16)g_5439 >> 4) & 3) << 2 | ((g_5439 & 0xF | SB >> 4) & 0xF) >> 2; // 064F40
    local_2 = ((s16)g_5439 >> 6);                                // 064F40
    local_1 = R1;                                                // 064F43
    SB = t232;                                                   // 064F44
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064F44
    local_2 = g_544E;                                            // 064F4D
    local_1 = ((s16)g_544F >> 6);                                // 064F56
    R1 = F_063C8F();                                             // 064F57
    local_4 = 5;                                                 // 064F5D
    local_3 = g_544E;                                            // 064F64
    t242 = (((s16)g_544F >> 4) & 3) << 2 | ((g_544F & 0xF | SB >> 4) & 0xF) >> 2; // 064F6D
    local_2 = ((s16)g_544F >> 6);                                // 064F6D
    local_1 = R1;                                                // 064F70
    SB = t242;                                                   // 064F71
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064F71
    local_2 = g_5464;                                            // 064F7A
    local_1 = ((s16)g_5465 >> 6);                                // 064F83
    R1 = F_063C8F();                                             // 064F84
    local_4 = 7;                                                 // 064F8A
    local_3 = g_5464;                                            // 064F91
    t252 = (((s16)g_5465 >> 4) & 3) << 2 | ((g_5465 & 0xF | SB >> 4) & 0xF) >> 2; // 064F9A
    local_2 = ((s16)g_5465 >> 6);                                // 064F9A
    local_1 = R1;                                                // 064F9D
    SB = t252;                                                   // 064F9E
    R1 = F_06DAC5(local_4, local_3, local_2);                    // 064F9E
    goto L_064FA2;                                         // 064FA1
L_064FA2:
    return;                                                     // 064FA2
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_064FDA(void)
{
    frame_0 = BP;                                                // 064FDA
    if (g_461D != 1) goto L_06500B;     // 064FE3
    local_8 = g_4619;                                            // 064FEB
    local_7 = 0x8C3C;                                            // 064FF4
    local_6 = ((SB << 4 | 4) & 0xF) >> 3;                        // 064FF5
    local_5 = 0x800;                                             // 064FFB
    local_4 = 0;                                                 // 064FFC
    R1 = F_090000(local_8, local_7, local_6, local_5);           // 064FFD
    local_3 = R1;                                                // 065000
    goto L_065005;                                         // 065001
L_065005:
    g_461D = 0xB;                                                // 065009
    goto L_065042;                                         // 06500A
L_06500B:
    if (g_461D != 2) goto L_065042;     // 065010
    local_2 = 0x461E;                                            // 065014
    local_1 = 0;                                                 // 065015
    t5 = local_1 + (local_2 >= 0xFC00);                          // 06501B
    local_2 = local_2 + 0x400;                                   // 06501B
    local_1 = t5;                                                // 06501C
    local_8 = g_4619;                                            // 065024
    t10 = local_1 << 1 | ((SB << 4 | local_2 >> 0xC) & 0xF) >> 3; // 06502C
    local_7 = local_2 << 1;                                      // 06502C
    local_6 = t10;                                               // 06502D
    local_5 = 0x800;                                             // 065033
    local_4 = 0;                                                 // 065034
    R1 = F_090000(local_8, local_7, local_6, local_5);           // 065035
    local_3 = R1;                                                // 065038
    goto L_06503D;                                         // 065039
L_06503D:
    g_461D = 0xC;                                                // 065041
L_065042:
    return;                                                     // 065043
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065CD1(void)
{
    frame_0 = BP;                                                // 065CD1
    t0 = mem[(u16)(SP_entry - 1 + 5)];                           // 065CD9
    t1 = mem[(u16)(SP_entry - 1 + 6)];                           // 065CD9
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 5)]; // 065CD9
    mem[(u16)(SP_entry - 1)] = t1;                               // 065CDA
    F_08DDFE();                                                  // 065CDB
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 065CE1
    R2 = t0;                                                     // 065CE2
    R1 = F_081FE0(local_1);  /* register inputs: R2 */           // 065CE2
    mem[(u16)(SP_entry - 1 - 2)] = 0xFFFF;                       // 065CE8
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 065CEC
    mem[(u16)(SP_entry - 1)] = 0;                                // 065CF0
    R4 = SP_entry - 1;                                           // 065CF1
    F_081E3A();  /* register inputs: R4 */                       // 065CF1
    t3 = mem[(u16)(SP_entry - 1 + 2)];                           // 065CF5
    goto *(((t3 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 065CF5
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065CF6(void)
{
    frame_0 = BP;                                                // 065CF6
    g_4619 = mem[(u16)(SP_entry - 1 + 5)];                       // 065CFD
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 065D02
    R1 = F_081FE0(local_1);  /* register inputs: R2 */           // 065D03
    mem[(u16)(SP_entry - 1 - 1)] = 0x5044;                       // 065D0B
    mem[(u16)(SP_entry - 1)] = 6;                                // 065D0C
    F_08DE67();                                                  // 065D0D
    g_461C = 0;                                                  // 065D14
    g_461D = 1;                                                  // 065D19
    R1 = F_064FDA();                                             // 065D1A
    g_461D = 2;                                                  // 065D20
    R1 = F_064FDA();                                             // 065D21
    mem[(u16)(SP_entry - 1 - 2)] = 0xFFFF;                       // 065D27
    mem[(u16)(SP_entry - 1 - 1)] = 3;                            // 065D2B
    mem[(u16)(SP_entry - 1)] = 0;                                // 065D2F
    R4 = SP_entry - 1;                                           // 065D30
    DS = 0;                                                      // 065D30
    F_081E3A();  /* register inputs: R4 */                       // 065D30
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 065D34
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 065D34
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065D35(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 065D35
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 065D3C
    R1 = F_081FE0(local_1);  /* register inputs: R2 */           // 065D3D
    if (mem[(u16)(SP_entry - 1 + 4)] != 1) goto L_065D4E;     // 065D42
    t2 = arg_2;                                                  // 065D48
    local_2 = arg_1;                                             // 065D48
    local_1 = t2;                                                // 065D49
    R1 = F_08DEB8();                                             // 065D4A
    goto L_065D5A;                                         // 065D4D
L_065D4E:
    t4 = arg_2 + (arg_1 >= 0xFFFE);                              // 065D55
    local_2 = arg_1 + 2;                                         // 065D55
    local_1 = t4;                                                // 065D56
    R1 = F_08DEB8();                                             // 065D57
L_065D5A:
    if (arg_0 != 0) goto L_065D68;     // 065D5C
    local_1 = g_461B;                                            // 065D64
    F_082161();  /* register inputs: R1 R2 */                    // 065D65
    DS = 0;                                                      // 065D67
L_065D68:
    local_2 = 0;                                                 // 065D6C
    local_1 = arg_3;                                             // 065D70
    F_0820E2();  /* register inputs: R2 */                       // 065D71
    R1 = 1;                                                      // 065D75
    return;                                                     // 065D75
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065D76(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 065D76
    if ((s16)g_4619 < 0) goto L_065D8F;     // 065D7E
    local_1 = g_4619;                                            // 065D86
    R1 = F_091C93();                                             // 065D87
    g_4619 = 0xFFFF;                                             // 065D8E
L_065D8F:
    g_4619 = arg_0;                                              // 065D93
    local_1 = arg_1;                                             // 065D98
    R1 = F_081FE0(local_1);  /* register inputs: R2 */           // 065D99
    local_2 = 0x515B;                                            // 065DA1
    local_1 = 6;                                                 // 065DA2
    F_08DE67();                                                  // 065DA3
    local_2 = 0;                                                 // 065DA8
    local_1 = arg_2;                                             // 065DAC
    F_0820E2();  /* register inputs: R2 */                       // 065DAD
    return;                                                     // 065DB0
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065DB1(void)
{
    frame_0 = BP;                                                // 065DB1
    F_081F3F();  /* register inputs: R2 */                       // 065DB4
    if ((s16)g_4619 < 0) goto L_065DCC;     // 065DBB
    local_1 = g_4619;                                            // 065DC3
    R1 = F_091C93();                                             // 065DC4
    g_4619 = 0xFFFF;                                             // 065DCB
L_065DCC:
    if ((s16)g_461A < 0) goto L_065DE2;     // 065DD1
    local_1 = g_461A;                                            // 065DD9
    R1 = F_091C93();                                             // 065DDA
    g_461A = 0xFFFF;                                             // 065DE1
L_065DE2:
    R1 = 1;                                                      // 065DE3
    return;                                                     // 065DE3
}

// prologue, 0 caller(s); register inputs: R2; may write: R1 R4
void F_065DE4(void)
{
    frame_0 = BP;                                                // 065DE4
    F_08209A();  /* register inputs: R2 */                       // 065DE7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 065DEA
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 065DEA
}

// prologue, 0 caller(s); register inputs: R2; may write: R1 R4
void F_065DEB(void)
{
    frame_0 = BP;                                                // 065DEB
    F_0820BA();  /* register inputs: R2 */                       // 065DEE
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 065DF1
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 065DF1
}

// call, 2 caller(s); register inputs: R2; may write: R1 R4
void F_065DF2(void)
{
    frame_0 = BP;                                                // 065DF2
    R1 = F_081FDD();  /* register inputs: R2 */                  // 065DF6
    mem[(u16)(SP_entry - 1)] = R1;                               // 065DF8
    if ((mem[(u16)(SP_entry - 1)] & 0x8000) == 0) goto L_065E01;     // 065DFD
    R1 = 0;                                                      // 065E00
    return;                                                     // 065E00
L_065E01:
    if ((local_1 & 1) == 0) goto L_065E0C;     // 065E04
    if ((local_1 & 4) == 0) goto L_065E0C;     // 065E08
    R1 = 2;                                                      // 065E0B
    return;                                                     // 065E0B
L_065E0C:
    if ((local_1 & 1) == 0) goto L_065E1F;     // 065E0F
    if ((local_1 & 4) != 0) goto L_065E1F;     // 065E13
    if ((local_1 & 0x800) == 0) goto L_065E1C;     // 065E18
    R1 = 3;                                                      // 065E1B
    return;                                                     // 065E1B
L_065E1C:
    R1 = 1;                                                      // 065E1E
    return;                                                     // 065E1E
L_065E1F:
    return;                                                     // 065E20
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065E21(void)
{
    frame_0 = BP;                                                // 065E21
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 065E27
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 065E28
    mem[(u16)(SP_entry - 1 - 3)] = SP_entry - 1 - 1;             // 065E2C
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 065E2D
    t2 = g_0068 << 1 | ((SB << 4 | g_0067 >> 0xC) & 0xF) >> 3;   // 065E36
    mem[(u16)(SP_entry - 1 - 1)] = g_0067 << 1;                  // 065E36
    mem[(u16)(SP_entry - 1)] = t2;                               // 065E37
    mem[(u16)(SP_entry - 1 - 9)] = g_4619;                       // 065E3F
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 065E45
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 065E47
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 065E48
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 065E49
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 065E4D
    R1 = F_09167E();                                             // 065E4E
    mem[(u16)(SP_entry - 1 - 8)] = g_4619;                       // 065E57
    t11 = mem[(u16)(SP_entry - 1 - 2)] << 1 | ((SB << 4 | mem[(u16)(SP_entry - 1 - 3)] >> 0xC) & 0xF) >> 3; // 065E5F
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 3)] << 1; // 065E5F
    mem[(u16)(SP_entry - 1 - 6)] = t11;                          // 065E60
    mem[(u16)(SP_entry - 1 - 5)] = 4;                            // 065E65
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 065E66
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065E67
    mem[(u16)(SP_entry - 1 - 4)] = g_4619;                       // 065E70
    R1 = F_091C93();                                             // 065E71
    g_4619 = 0xFFFF;                                             // 065E78
    t16 = mem[(u16)(SP_entry - 1 + 2)];                          // 065E79
    goto *(((t16 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 065E79
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_065E7A(void)
{
    frame_0 = BP;                                                // 065E7A
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 065E81
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 065E82
    if (g_4E20 != 1) goto L_065EB4;     // 065E88
    g_4E20 = 0;                                                  // 065E8D
    local_9 = g_4619;                                            // 065E95
    t2 = local_3 << 1 | ((SB << 4 | local_4 >> 0xC) & 0xF) >> 3; // 065E9D
    local_8 = local_4 << 1;                                      // 065E9D
    local_7 = t2;                                                // 065E9E
    local_6 = 0x1000;                                            // 065EA4
    local_5 = 0;                                                 // 065EA5
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065EA6
    local_2 = R1;                                                // 065EA9
    if (!((s16)local_2 < 0)) goto L_065EB2;     // 065EAC
    F_081F3F();  /* register inputs: R2 */                       // 065EAD
    R1 = 0xFFFF;                                                 // 065EB1
    return;                                                     // 065EB1
L_065EB2:
    goto L_06601D;                                         // 065EB2
L_065EB4:
    if (g_4E20 != 2) goto L_065EE8;     // 065EB9
    g_4E20 = 0;                                                  // 065EBE
    local_9 = g_4619;                                            // 065EC6
    t8 = (u16)(local_3 + (local_4 >= 0xF800)) << 1 | ((SB << 4 | (u16)(local_4 + 0x800) >> 0xC) & 0xF) >> 3; // 065ED1
    local_8 = (u16)(local_4 + 0x800) << 1;                       // 065ED1
    local_7 = t8;                                                // 065ED2
    local_6 = 0x1000;                                            // 065ED8
    local_5 = 0;                                                 // 065ED9
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065EDA
    local_2 = R1;                                                // 065EDD
    if (!((s16)local_2 < 0)) goto L_065EE6;     // 065EE0
    F_081F3F();  /* register inputs: R2 */                       // 065EE1
    R1 = 0xFFFF;                                                 // 065EE5
    return;                                                     // 065EE5
L_065EE6:
    goto L_06601D;                                         // 065EE6
L_065EE8:
    if (g_4E20 != 3) goto L_065F1C;     // 065EED
    g_4E20 = 0;                                                  // 065EF2
    local_9 = g_4619;                                            // 065EFA
    t14 = (u16)(local_3 + (local_4 >= 0xF000)) << 1 | ((SB << 4 | (u16)(local_4 + 0x1000) >> 0xC) & 0xF) >> 3; // 065F05
    local_8 = (u16)(local_4 + 0x1000) << 1;                      // 065F05
    local_7 = t14;                                               // 065F06
    local_6 = 0x1000;                                            // 065F0C
    local_5 = 0;                                                 // 065F0D
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065F0E
    local_2 = R1;                                                // 065F11
    if (!((s16)local_2 < 0)) goto L_065F1A;     // 065F14
    F_081F3F();  /* register inputs: R2 */                       // 065F15
    R1 = 0xFFFF;                                                 // 065F19
    return;                                                     // 065F19
L_065F1A:
    goto L_06601D;                                         // 065F1A
L_065F1C:
    if (g_4E20 != 4) goto L_065F50;     // 065F21
    g_4E20 = 0;                                                  // 065F26
    local_9 = g_4619;                                            // 065F2E
    t20 = (u16)(local_3 + (local_4 >= 0xE800)) << 1 | ((SB << 4 | (u16)(local_4 + 0x1800) >> 0xC) & 0xF) >> 3; // 065F39
    local_8 = (u16)(local_4 + 0x1800) << 1;                      // 065F39
    local_7 = t20;                                               // 065F3A
    local_6 = 0x1000;                                            // 065F40
    local_5 = 0;                                                 // 065F41
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065F42
    local_2 = R1;                                                // 065F45
    if (!((s16)local_2 < 0)) goto L_065F4E;     // 065F48
    F_081F3F();  /* register inputs: R2 */                       // 065F49
    R1 = 0xFFFF;                                                 // 065F4D
    return;                                                     // 065F4D
L_065F4E:
    goto L_06601D;                                         // 065F4E
L_065F50:
    if (g_4E20 != 5) goto L_065F84;     // 065F55
    g_4E20 = 0;                                                  // 065F5A
    local_9 = g_4619;                                            // 065F62
    t26 = (u16)(local_3 + (local_4 >= 0xE000)) << 1 | ((SB << 4 | (u16)(local_4 + 0x2000) >> 0xC) & 0xF) >> 3; // 065F6D
    local_8 = (u16)(local_4 + 0x2000) << 1;                      // 065F6D
    local_7 = t26;                                               // 065F6E
    local_6 = 0x1000;                                            // 065F74
    local_5 = 0;                                                 // 065F75
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065F76
    local_2 = R1;                                                // 065F79
    if (!((s16)local_2 < 0)) goto L_065F82;     // 065F7C
    F_081F3F();  /* register inputs: R2 */                       // 065F7D
    R1 = 0xFFFF;                                                 // 065F81
    return;                                                     // 065F81
L_065F82:
    goto L_06601D;                                         // 065F82
L_065F84:
    if (g_4E20 != 6) goto L_065FB8;     // 065F89
    g_4E20 = 0;                                                  // 065F8E
    local_9 = g_4619;                                            // 065F96
    t32 = (u16)(local_3 + (local_4 >= 0xD800)) << 1 | ((SB << 4 | (u16)(local_4 + 0x2800) >> 0xC) & 0xF) >> 3; // 065FA1
    local_8 = (u16)(local_4 + 0x2800) << 1;                      // 065FA1
    local_7 = t32;                                               // 065FA2
    local_6 = 0x1000;                                            // 065FA8
    local_5 = 0;                                                 // 065FA9
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065FAA
    local_2 = R1;                                                // 065FAD
    if (!((s16)local_2 < 0)) goto L_065FB6;     // 065FB0
    F_081F3F();  /* register inputs: R2 */                       // 065FB1
    R1 = 0xFFFF;                                                 // 065FB5
    return;                                                     // 065FB5
L_065FB6:
    goto L_06601D;                                         // 065FB6
L_065FB8:
    if (g_4E20 != 7) goto L_065FEB;     // 065FBD
    g_4E20 = 0;                                                  // 065FC2
    local_9 = g_4619;                                            // 065FCA
    t38 = (u16)(local_3 + (local_4 >= 0xD000)) << 1 | ((SB << 4 | (u16)(local_4 + 0x3000) >> 0xC) & 0xF) >> 3; // 065FD5
    local_8 = (u16)(local_4 + 0x3000) << 1;                      // 065FD5
    local_7 = t38;                                               // 065FD6
    local_6 = 0x1000;                                            // 065FDC
    local_5 = 0;                                                 // 065FDD
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 065FDE
    local_2 = R1;                                                // 065FE1
    if (!((s16)local_2 < 0)) goto L_065FEA;     // 065FE4
    F_081F3F();  /* register inputs: R2 */                       // 065FE5
    R1 = 0xFFFF;                                                 // 065FE9
    return;                                                     // 065FE9
L_065FEA:
    goto L_06601D;                                         // 065FEA
L_065FEB:
    if (g_4E20 != 8) goto L_06601D;     // 065FF0
    g_4E20 = 0;                                                  // 065FF5
    local_9 = g_4619;                                            // 065FFD
    t44 = (u16)(local_3 + (local_4 >= 0xC800)) << 1 | ((SB << 4 | (u16)(local_4 + 0x3800) >> 0xC) & 0xF) >> 3; // 066008
    local_8 = (u16)(local_4 + 0x3800) << 1;                      // 066008
    local_7 = t44;                                               // 066009
    local_6 = 0x1000;                                            // 06600F
    local_5 = 0;                                                 // 066010
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 066011
    local_2 = R1;                                                // 066014
    if (!((s16)local_2 < 0)) goto L_06601D;     // 066017
    F_081F3F();  /* register inputs: R2 */                       // 066018
    R1 = 0xFFFF;                                                 // 06601C
    return;                                                     // 06601C
L_06601D:
    if (g_4E1F <= 0x7FF) goto L_06605C;     // 066023
    local_1 = g_4E1F & 0x7FF;                                    // 06602A
    local_9 = g_4619;                                            // 066032
    t53 = (u16)(SP_entry - 0xA) >= 0xFFFF;                       // 066038
    t54 = 0;                                                     // 066038
    t55 = 0;                                                     // 066038
    t56 = g_4E1F;                                                // 066038
    t57 = 0xB;                                                   // 066038
    t58 = (s16)(u16)(SP_entry - 0xA) < (s16)-1;                  // 066038
    t59 = 0;                                                     // 066038
    R3 = t56;                                                    // 066038
    R4 = t57;                                                    // 066038
    flag_N = t55;                                                // 066038
    flag_Z = t59;                                                // 066038
    flag_S = t58;                                                // 066038
    flag_C = t53;                                                // 066038
    DS = t54;                                                    // 066038
    R3 = lsft_lsr(R3, R4);  /* exact: 066038 */                  // 066038
    t61 = 0;                                                     // 06603A
    t62 = 0xB;                                                   // 06603A
    t63 = 0;                                                     // 06603A
    R4 = t62;                                                    // 06603A
    flag_N = t61;                                                // 06603A
    flag_Z = t63;                                                // 06603A
    R3 = lsft_lsl(R3, R4);  /* exact: 06603A */                  // 06603A
    t65 = (u16)(local_3 + (((R3 + local_4 >> 16) & 1))) << 1 | ((SB << 4 | (u16)(R3 + local_4) >> 0xC) & 0xF) >> 3; // 066043
    local_8 = (u16)(R3 + local_4) << 1;                          // 066043
    local_7 = t65;                                               // 066044
    t68 = ((s16)((u16)(local_1 << 1)) >> 0xF);                   // 06604D
    local_6 = local_1 << 1;                                      // 06604D
    local_5 = t68;                                               // 06604E
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 06604F
    local_2 = R1;                                                // 066052
    if (!((s16)local_2 < 0)) goto L_06605B;     // 066055
    F_081F3F();  /* register inputs: R2 */                       // 066056
    R1 = 0xFFFF;                                                 // 06605A
    return;                                                     // 06605A
L_06605B:
    goto L_066089;                                         // 06605B
L_06605C:
    local_1 = g_4E1F;                                            // 066060
    local_9 = g_4619;                                            // 066068
    local_8 = 0;                                                 // 066071
    local_7 = (SB << 4 & 0xF) >> 3;                              // 066072
    t78 = ((s16)((u16)(local_1 << 1)) >> 0xF);                   // 06607B
    local_6 = local_1 << 1;                                      // 06607B
    local_5 = t78;                                               // 06607C
    R1 = F_0900EA(local_9, local_8, local_7, local_6);           // 06607D
    local_2 = R1;                                                // 066080
    if (!((s16)local_2 < 0)) goto L_066089;     // 066083
    F_081F3F();  /* register inputs: R2 */                       // 066084
    R1 = 0xFFFF;                                                 // 066088
    return;                                                     // 066088
L_066089:
    return;                                                     // 06608A
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06608B(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    frame_0 = BP;                                                // 06608B
    t0 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06608E
    t1 = (((u16)(SP_entry - 1 + 1) >> 15) & 1);                  // 06608E
    t2 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06608E
    t3 = SP_entry - 1 == 0xFFFF;                                 // 06608E
    flag_N = t1;                                                 // 06608E
    flag_Z = t3;                                                 // 06608E
    flag_S = t2;                                                 // 06608E
    flag_C = t0;                                                 // 06608E
    FR = FIQ-;  /* exact: 06608E */                              // 06608E
    FR = IRQ-;  /* exact: 06608F */                              // 06608F
    goto L_066092;                                         // 066090
L_066092:
    io_7A80 = 0x200;                                             // 066098
    io_7A81 = arg_2;                                             // 06609E
    io_7A84 = arg_3;                                             // 0660A4
    io_7A82 = arg_0;                                             // 0660AA
    io_7A85 = arg_1;                                             // 0660B0
    io_7A83 = arg_4;                                             // 0660B6
    io_7A86 = arg_5;                                             // 0660BC
    io_7A80 = 9;                                                 // 0660C2
L_0660C3:
    if ((io_7ABF & 1) != 0) goto L_0660CC;     // 0660CA
    goto L_0660C3;                                         // 0660CB
L_0660CC:
    io_7ABF = 1;                                                 // 0660D1
    t10 = 0;                                                     // 0660D2
    t11 = 0;                                                     // 0660D2
    t12 = 1;                                                     // 0660D2
    t13 = 0x7ABF;                                                // 0660D2
    t14 = 0;                                                     // 0660D2
    t15 = 1;                                                     // 0660D2
    R2 = t12;                                                    // 0660D2
    R3 = t13;                                                    // 0660D2
    R4 = t14;                                                    // 0660D2
    flag_N = t11;                                                // 0660D2
    flag_Z = t15;                                                // 0660D2
    DS = t10;                                                    // 0660D2
    FR = FIQ+;  /* exact: 0660D2 */                              // 0660D2
    FR = IRQ+;  /* exact: 0660D3 */                              // 0660D3
    return;                                                     // 0660D4
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0660D5(void)
{
    frame_0 = BP;                                                // 0660D5
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0660DA
L_0660DB:
    if ((s16)local_4 > (s16)0x10) goto L_066105;     // 0660DD
    local_3 = 0;                                                 // 0660DF
L_0660E0:
    if ((s16)local_3 > (s16)0xF) goto L_066101;     // 0660E2
    t2 = local_3;                                                // 0660E8
    t3 = ((s16)local_3 >> 0xC) & 0xF | (((s16)local_3 >> 8) & 0xF | (((s16)local_3 >> 4) & 0xF | ((local_3 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0660E8
    local_2 = ((s16)local_3 >> 0xF);                             // 0660E8
    local_1 = t2;                                                // 0660E9
    t11 = ((((((s16)local_4 >> 0xC) & 0xF | (((s16)local_4 >> 8) & 0xF | (((s16)local_4 >> 4) & 0xF | ((local_4 & 0xF | t3 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_4 >> 0xC) & 0xF) << 4 | (u16)(((s16)local_4 >> 0xF)) >> 0xC) & 0xF; // 0660FC
    mem[((local_2 + ((u16)((u16)(((s16)local_4 >> 0xF)) << 4 | (((((s16)local_4 >> 0xC) & 0xF | (((s16)local_4 >> 8) & 0xF | (((s16)local_4 >> 4) & 0xF | ((local_4 & 0xF | t3 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_4 >> 0xC) & 0xF) >> 0) + ((u16)(local_4 << 4) >= 0xA84A)) + (((local_1 + (u16)((u16)(local_4 << 4) + 0x57B6) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + ((u16)(local_4 << 4) + 0x57B6))] = 0; // 0660FC
    local_3 = local_3 + 1;                                       // 0660FF
    SB = t11;                                                    // 066100
    goto L_0660E0;                                         // 066100
L_066101:
    local_4 = local_4 + 1;                                       // 066103
    goto L_0660DB;                                         // 066104
L_066105:
    return;                                                     // 066106
}

// call, 1 caller(s); register inputs: -; may write: R1 R4
void F_066107(u16 arg_0)
{
    frame_0 = BP;                                                // 066107
    if (mem[(u16)(SP_entry - 1 + 4)] <= 0x3FFF) goto L_066114;     // 06610E
    local_1 = arg_0 - 0x4000;                                    // 066112
    goto L_066131;                                         // 066113
L_066114:
    if (arg_0 <= 0x2FFF) goto L_06611D;     // 066117
    local_1 = arg_0 - 0x3000;                                    // 06611B
    goto L_066131;                                         // 06611C
L_06611D:
    if (arg_0 <= 0x1FFF) goto L_066126;     // 066120
    local_1 = arg_0 - 0x2000;                                    // 066124
    goto L_066131;                                         // 066125
L_066126:
    if (arg_0 <= 0xFFF) goto L_06612F;     // 066129
    local_1 = arg_0 - 0x1000;                                    // 06612D
    goto L_066131;                                         // 06612E
L_06612F:
    local_1 = arg_0;                                             // 066130
L_066131:
    R1 = local_1;                                                // 066133
    return;                                                     // 066133
}

// call, 3 caller(s); register inputs: -; may write: R1 R4
void F_066134(u16 arg_0)
{
    frame_0 = BP;                                                // 066134
    if (mem[(u16)(SP_entry - 1 + 4)] <= 0xDF5) goto L_066141;     // 06613B
    local_1 = arg_0 - 0xDF6;                                     // 06613F
    goto L_06615E;                                         // 066140
L_066141:
    if (arg_0 <= 0xBF5) goto L_06614A;     // 066144
    local_1 = arg_0 - 0xBF6;                                     // 066148
    goto L_06615E;                                         // 066149
L_06614A:
    if (arg_0 <= 0x745) goto L_066153;     // 06614D
    local_1 = arg_0 - 0x746;                                     // 066151
    goto L_06615E;                                         // 066152
L_066153:
    if (arg_0 <= 0x545) goto L_06615C;     // 066156
    local_1 = arg_0 - 0x546;                                     // 06615A
    goto L_06615E;                                         // 06615B
L_06615C:
    local_1 = arg_0;                                             // 06615D
L_06615E:
    R1 = local_1;                                                // 066160
    return;                                                     // 066160
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_066161(void)
{
    frame_0 = BP;                                                // 066161
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0xDF5) goto L_066170;     // 066168
    local_2 = 0x6C8B;                                            // 06616D
    local_1 = 0x61;                                              // 06616E
    goto L_06619A;                                         // 06616F
L_066170:
    if ((s16)arg_0 <= (s16)0xBF5) goto L_06617B;     // 066173
    local_2 = 0xCE33;                                            // 066178
    local_1 = 0x61;                                              // 066179
    goto L_06619A;                                         // 06617A
L_06617B:
    if ((s16)arg_0 <= (s16)0x745) goto L_066186;     // 06617E
    local_2 = 0x9183;                                            // 066183
    local_1 = 0x62;                                              // 066184
    goto L_06619A;                                         // 066185
L_066186:
    if ((s16)arg_0 <= (s16)0x545) goto L_066191;     // 066189
    local_2 = 0x2FDB;                                            // 06618E
    local_1 = 0x62;                                              // 06618F
    goto L_06619A;                                         // 066190
L_066191:
    if ((s16)arg_0 < 0) goto L_06619A;     // 066193
    local_2 = 0xF32B;                                            // 066198
    local_1 = 0x62;                                              // 066199
L_06619A:
    R1 = local_2;                                                // 06619D
    R2 = local_1;                                                // 06619D
    return;                                                     // 06619D
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06619E(void)
{
    frame_0 = BP;                                                // 06619E
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0xDF5) goto L_0661AD;     // 0661A5
    local_2 = 0x3FE4;                                            // 0661AA
    local_1 = 0x5F;                                              // 0661AB
    goto L_0661D7;                                         // 0661AC
L_0661AD:
    if ((s16)arg_0 <= (s16)0xBF5) goto L_0661B8;     // 0661B0
    local_2 = 0x66F4;                                            // 0661B5
    local_1 = 0x5F;                                              // 0661B6
    goto L_0661D7;                                         // 0661B7
L_0661B8:
    if ((s16)arg_0 <= (s16)0x745) goto L_0661C3;     // 0661BB
    local_2 = 0xB514;                                            // 0661C0
    local_1 = 0x5F;                                              // 0661C1
    goto L_0661D7;                                         // 0661C2
L_0661C3:
    if ((s16)arg_0 <= (s16)0x545) goto L_0661CE;     // 0661C6
    local_2 = 0x8E04;                                            // 0661CB
    local_1 = 0x5F;                                              // 0661CC
    goto L_0661D7;                                         // 0661CD
L_0661CE:
    if ((s16)arg_0 < 0) goto L_0661D7;     // 0661D0
    local_2 = 0xDC24;                                            // 0661D5
    local_1 = 0x5F;                                              // 0661D6
L_0661D7:
    R1 = local_2;                                                // 0661DA
    R2 = local_1;                                                // 0661DA
    return;                                                     // 0661DA
}

// call, 1 caller(s); register inputs: -; may write: R1 R4
void F_0661DB(u16 arg_0)
{
    frame_0 = BP;                                                // 0661DB
    if (mem[(u16)(SP_entry - 1 + 4)] <= 0x9FF) goto L_0661E8;     // 0661E2
    local_1 = arg_0 - 0xA00;                                     // 0661E6
    goto L_066205;                                         // 0661E7
L_0661E8:
    if (arg_0 <= 0x7FF) goto L_0661F1;     // 0661EB
    local_1 = arg_0 - 0x800;                                     // 0661EF
    goto L_066205;                                         // 0661F0
L_0661F1:
    if (arg_0 <= 0x5FF) goto L_0661FA;     // 0661F4
    local_1 = arg_0 - 0x600;                                     // 0661F8
    goto L_066205;                                         // 0661F9
L_0661FA:
    if (arg_0 <= 0x3FF) goto L_066203;     // 0661FD
    local_1 = arg_0 - 0x400;                                     // 066201
    goto L_066205;                                         // 066202
L_066203:
    local_1 = arg_0;                                             // 066204
L_066205:
    R1 = local_1;                                                // 066207
    return;                                                     // 066207
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_066208(void)
{
    frame_0 = BP;                                                // 066208
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x9FF) goto L_066217;     // 06620F
    local_2 = 0x3BB7;                                            // 066214
    local_1 = 0x61;                                              // 066215
    goto L_066241;                                         // 066216
L_066217:
    if ((s16)arg_0 <= (s16)0x7FF) goto L_066222;     // 06621A
    local_2 = 0x457B;                                            // 06621F
    local_1 = 0x61;                                              // 066220
    goto L_066241;                                         // 066221
L_066222:
    if ((s16)arg_0 <= (s16)0x5FF) goto L_06622D;     // 066225
    local_2 = 0x5903;                                            // 06622A
    local_1 = 0x61;                                              // 06622B
    goto L_066241;                                         // 06622C
L_06622D:
    if ((s16)arg_0 <= (s16)0x3FF) goto L_066238;     // 066230
    local_2 = 0x4F3F;                                            // 066235
    local_1 = 0x61;                                              // 066236
    goto L_066241;                                         // 066237
L_066238:
    if ((s16)arg_0 < 0) goto L_066241;     // 06623A
    local_2 = 0x62C7;                                            // 06623F
    local_1 = 0x61;                                              // 066240
L_066241:
    R1 = local_2;                                                // 066244
    R2 = local_1;                                                // 066244
    return;                                                     // 066244
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_066292(u16 arg_0)
{
    frame_0 = BP;                                                // 066292
    mem[(u16)(SP_entry - 1 - 0x14)] = 0xAAA1;                    // 066299
    mem[(u16)(SP_entry - 1 - 0x13)] = 9;                         // 06629B
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 0662A1
    mem[(u16)(SP_entry - 1 - 0x19)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 0662A1
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1)] = t2;                  // 0662A2
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1)] = 0;               // 0662A5
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1)] = 0x31;        // 0662A5
    R1 = F_091EFB();                                             // 0662A6
    t6 = R2 + mem[(u16)(SP_entry - 1 - 0x13)] + (((R1 + mem[(u16)(SP_entry - 1 - 0x14)] >> 16) & 1)); // 0662AF
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 5)] = R1 + mem[(u16)(SP_entry - 1 - 0x14)]; // 0662AF
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 6)] = t6;  // 0662B0
    R1 = F_08FC17();                                             // 0662B1
    mem[(u16)(SP_entry - 1 - 0x16)] = R1;                        // 0662B3
    mem[(u16)(SP_entry - 1 - 0x12)] = 0xAAA4;                    // 0662B6
    mem[(u16)(SP_entry - 1 - 0x11)] = 9;                         // 0662B8
    t10 = mem[(u16)(SP_entry - 1 + 4)];                          // 0662BE
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 0662BE
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4 - 1)] = t10; // 0662BF
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0662C2
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 0662C2
    R1 = F_091EFB();                                             // 0662C3
    t14 = R2 + mem[(u16)(SP_entry - 1 - 0x11)] + (((R1 + mem[(u16)(SP_entry - 1 - 0x12)] >> 16) & 1)); // 0662CC
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + mem[(u16)(SP_entry - 1 - 0x12)]; // 0662CC
    mem[(u16)(SP_entry - 1 + 0xFFE7 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t14; // 0662CD
    R1 = F_08FC17();                                             // 0662CE
    mem[(u16)(SP_entry - 1 - 0x15)] = R1;                        // 0662D1
    g_57B2 = 0;                                                  // 0662D6
    DS = 0;                                                      // 0662D9
    if (mem[(u16)(SP_entry - 1 - 0x16)] == 0) goto L_0662DD;     // 0662D9
    if (local_23 != 1) goto L_0662E0;     // 0662DC
L_0662DD:
    local_17 = 1;                                                // 0662DE
    goto L_0662E2;                                         // 0662DF
L_0662E0:
    local_17 = 0;                                                // 0662E1
L_0662E2:
    if (local_17 != 0) goto L_066305;     // 0662E4
    local_16 = 0xAAA5;                                           // 0662E8
    local_15 = 9;                                                // 0662EA
    t18 = arg_0;                                                 // 0662F0
    local_26 = ((s16)arg_0 >> 0xF);                              // 0662F0
    mem[(u16)(SP_entry + 0xFFE6 - 1)] = t18;                     // 0662F1
    mem[(u16)(SP_entry + 0xFFE6 - 1 - 1)] = 0;                   // 0662F4
    mem[(u16)(SP_entry + 0xFFE6 - 1 - 1 - 1)] = 0x31;            // 0662F4
    R1 = F_091EFB();                                             // 0662F5
    t22 = R2 + local_15 + (((R1 + local_16 >> 16) & 1));         // 0662FE
    mem[(u16)(SP_entry + 0xFFE6 - 1 - 1 - 1 - 1 + 5)] = R1 + local_16; // 0662FE
    mem[(u16)(SP_entry + 0xFFE6 - 1 - 1 - 1 - 1 + 6)] = t22;     // 0662FF
    R1 = F_08FC17();                                             // 066300
    if (R1 == 1) goto L_066313;     // 066304
L_066305:
    local_25 = arg_0;                                            // 066309
    local_24 = 4;                                                // 06630D
    R1 = F_05DA1A();                                             // 06630E
    R1 = 0;                                                      // 066312
    return;                                                     // 066312
L_066313:
    local_25 = arg_0;                                            // 066317
    local_24 = 3;                                                // 06631B
    R1 = F_05DA1A();                                             // 06631C
    if (local_22 == 0) goto L_066338;     // 066321
    if (local_22 != 1) goto L_066327;     // 066324
    goto L_06637E;                                         // 066325
L_066327:
    if (local_22 != 2) goto L_06632C;     // 066329
    goto L_066422;                                         // 06632A
L_06632C:
    if (local_22 != 5) goto L_066331;     // 06632E
    goto L_066422;                                         // 06632F
L_066331:
    if (local_22 != 3) goto L_066336;     // 066333
    goto L_0664B5;                                         // 066334
L_066336:
    goto L_06652D;                                         // 066336
L_066338:
    local_25 = 0xBA6A;                                           // 06633E
    local_24 = 9;                                                // 06633F
    R1 = F_0786F4(local_25, local_24);                           // 066340
    local_14 = 0xAAA5;                                           // 066345
    local_13 = 9;                                                // 066347
    t29 = arg_0;                                                 // 06634D
    local_27 = ((s16)arg_0 >> 0xF);                              // 06634D
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t29;                     // 06634E
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1)] = 0;                   // 066351
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1)] = 0x31;            // 066351
    R1 = F_091EFB();                                             // 066352
    t32 = R1 + local_14;                                         // 06635B
    t33 = R2 + local_13 + (((R1 + local_14 >> 16) & 1));         // 06635B
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_14; // 06635B
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 6)] = t33;     // 06635C
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066360
    R1 = t32;                                                    // 066361
    R1 = F_08FC52();  /* register inputs: R1 */                  // 066361
    R1 = F_069689();                                             // 066364
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 0;       // 06636A
    F_08E64F();                                                  // 06636B
    P_Watchdog_Ctrl = 0x8000;                                    // 066374
    P_Watchdog_Clear = 0xA000;                                   // 06637B
    goto L_06652D;                                         // 06637C
L_06637E:
    local_12 = 0xAAA5;                                           // 066381
    local_11 = 9;                                                // 066383
    t37 = arg_0;                                                 // 066389
    local_27 = ((s16)arg_0 >> 0xF);                              // 066389
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t37;                     // 06638A
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1)] = 0;                   // 06638D
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1)] = 0x31;            // 06638D
    R1 = F_091EFB();                                             // 06638E
    t40 = R1 + local_12;                                         // 066397
    t41 = R2 + local_11 + (((R1 + local_12 >> 16) & 1));         // 066397
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_12; // 066397
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 6)] = t41;     // 066398
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 0;       // 06639C
    R1 = t40;                                                    // 06639D
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06639D
    R1 = F_069689();                                             // 0663A0
    g_4FD4 = 0;                                                  // 0663A6
    R1 = F_07B9E8();                                             // 0663A7
    R1 = F_06F9A9();                                             // 0663A9
    R1 = F_083D4D();                                             // 0663AB
    R1 = F_064A39();                                             // 0663AD
    g_5403 = 0xFFFF;                                             // 0663B3
    g_4FDF = g_4FD4;                                             // 0663BB
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = g_4FD4;  // 0663C3
    R1 = F_0864E5();                                             // 0663C4
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = g_4FD4;  // 0663CC
    R1 = F_08B703();                                             // 0663CD
    F_06225C();                                                  // 0663D0
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 1;       // 0663D6
    R1 = F_088D3D();                                             // 0663D7
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 1;       // 0663DC
    R1 = F_088DD9();                                             // 0663DD
    g_5A6E = 0;                                                  // 0663E4
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 6)] = 0xBA81;  // 0663EA
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 9;       // 0663EB
    R1 = F_078730();                                             // 0663EC
    local_10 = R1;                                               // 0663EF
    if (R2 != 0xFFFF) goto L_0663F7;     // 0663F2
    if (local_10 == 0xFFFF) goto L_066402;     // 0663F6
L_0663F7:
    local_25 = 0xBA81;                                           // 0663FD
    local_24 = 9;                                                // 0663FE
    R1 = F_0786F4(local_25, local_24);                           // 0663FF
L_066402:
    local_25 = 0xBA97;                                           // 066408
    local_24 = 9;                                                // 066409
    R1 = F_078730();                                             // 06640A
    local_9 = R1;                                                // 06640D
    if (R2 != 0xFFFF) goto L_066415;     // 066410
    if (local_9 == 0xFFFF) goto L_066420;     // 066414
L_066415:
    local_25 = 0xBA97;                                           // 06641B
    local_24 = 9;                                                // 06641C
    R1 = F_0786F4(local_25, local_24);                           // 06641D
L_066420:
    goto L_06652D;                                         // 066420
L_066422:
    local_8 = 0xAAA5;                                            // 066425
    local_7 = 9;                                                 // 066427
    t51 = arg_0;                                                 // 06642D
    local_27 = ((s16)arg_0 >> 0xF);                              // 06642D
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t51;                     // 06642E
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1)] = 0;                   // 066431
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1)] = 0x31;            // 066431
    R1 = F_091EFB();                                             // 066432
    t54 = R1 + local_8;                                          // 06643B
    t55 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 06643B
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 06643B
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 6)] = t55;     // 06643C
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066440
    R1 = t54;                                                    // 066441
    R1 = F_08FC52();  /* register inputs: R1 */                  // 066441
    R1 = F_069689();                                             // 066444
    g_58CE = 0;                                                  // 06644A
    g_58CF = 0;                                                  // 06644F
    g_58D0 = 0;                                                  // 066454
    g_58D1 = 0;                                                  // 066459
    g_58D2 = 0;                                                  // 06645E
    g_58D3 = 0;                                                  // 066463
    g_58D4 = 0;                                                  // 066468
    if (g_58B4 == 0) goto L_066477;     // 066471
    g_58D5 = 0;                                                  // 066476
    DS = 0;                                                      // 066476
L_066477:
    local_25 = 0xBAAD;                                           // 06647D
    local_24 = 9;                                                // 06647E
    R1 = F_078730();                                             // 06647F
    local_6 = R1;                                                // 066482
    if (R2 != 0xFFFF) goto L_06648A;     // 066485
    if (local_6 == 0xFFFF) goto L_066495;     // 066489
L_06648A:
    local_25 = 0xBAAD;                                           // 066490
    local_24 = 9;                                                // 066491
    R1 = F_0786F4(local_25, local_24);                           // 066492
L_066495:
    local_25 = 0xBAC2;                                           // 06649B
    local_24 = 9;                                                // 06649C
    R1 = F_078730();                                             // 06649D
    local_5 = R1;                                                // 0664A0
    if (R2 != 0xFFFF) goto L_0664A8;     // 0664A3
    if (local_5 == 0xFFFF) goto L_0664B3;     // 0664A7
L_0664A8:
    local_25 = 0xBAC2;                                           // 0664AE
    local_24 = 9;                                                // 0664AF
    R1 = F_0786F4(local_25, local_24);                           // 0664B0
L_0664B3:
    goto L_06652D;                                         // 0664B3
L_0664B5:
    local_4 = 0xAAA5;                                            // 0664B8
    local_3 = 9;                                                 // 0664BA
    t59 = arg_0;                                                 // 0664C0
    local_27 = ((s16)arg_0 >> 0xF);                              // 0664C0
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t59;                     // 0664C1
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1)] = 0;                   // 0664C4
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1)] = 0x31;            // 0664C4
    R1 = F_091EFB();                                             // 0664C5
    t62 = R1 + local_4;                                          // 0664CE
    t63 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 0664CE
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 0664CE
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 6)] = t63;     // 0664CF
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1 - 1 + 7)] = 0;       // 0664D3
    R1 = t62;                                                    // 0664D4
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0664D4
    R1 = F_069689();                                             // 0664D7
    g_58CD = 0;                                                  // 0664DD
    if (g_5408 == 0xFFFF) goto L_0664F0;     // 0664E4
    local_24 = g_5408;                                           // 0664EC
    R1 = F_091C93();                                             // 0664ED
L_0664F0:
    local_25 = 0xBAD7;                                           // 0664F6
    local_24 = 9;                                                // 0664F7
    R1 = F_078730();                                             // 0664F8
    local_2 = R1;                                                // 0664FB
    if (R2 != 0xFFFF) goto L_066503;     // 0664FE
    if (local_2 == 0xFFFF) goto L_06650E;     // 066502
L_066503:
    local_25 = 0xBAD7;                                           // 066509
    local_24 = 9;                                                // 06650A
    R1 = F_0786F4(local_25, local_24);                           // 06650B
L_06650E:
    local_25 = 0xBAEC;                                           // 066514
    local_24 = 9;                                                // 066515
    R1 = F_078730();                                             // 066516
    local_1 = R1;                                                // 066519
    if (R2 != 0xFFFF) goto L_066521;     // 06651C
    if (local_1 == 0xFFFF) goto L_06652C;     // 066520
L_066521:
    local_25 = 0xBAEC;                                           // 066527
    local_24 = 9;                                                // 066528
    R1 = F_0786F4(local_25, local_24);                           // 066529
L_06652C:
    goto L_06652D;                                         // 06652C
L_06652D:
    return;                                                     // 06652E
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06652F(void)
{
    frame_0 = BP;                                                // 06652F
    mem[(u16)(SP_entry - 1 - 0x13)] = 0;                         // 066535
    mem[(u16)(SP_entry - 1 - 0x12)] = 0x14;                      // 066536
    t2 = mem[(u16)(SP_entry - 1 - 0x12)];                        // 066539
    mem[(u16)(SP_entry - 1 - 0x11)] = mem[(u16)(SP_entry - 1 - 0x13)]; // 066539
    mem[(u16)(SP_entry - 1 - 0x10)] = t2;                        // 06653A
    t5 = mem[(u16)(SP_entry - 1 - 0x10)] + (mem[(u16)(SP_entry - 1 - 0x11)] >= 0xFFEE); // 066542
    mem[(u16)(SP_entry - 1 - 0x15)] = mem[(u16)(SP_entry - 1 - 0x11)] + 0x12; // 066542
    mem[(u16)(SP_entry - 1 - 0x14)] = t5;                        // 066543
    R1 = F_08FC17();                                             // 066544
    mem[(u16)(SP_entry - 1 - 0xF)] = R1;                         // 066546
    t7 = mem[(u16)(SP_entry - 1 - 0x10)] + (mem[(u16)(SP_entry - 1 - 0x11)] >= 0xFFED); // 06654D
    mem[(u16)(SP_entry - 1 - 0x15)] = mem[(u16)(SP_entry - 1 - 0x11)] + 0x13; // 06654D
    mem[(u16)(SP_entry - 1 - 0x14)] = t7;                        // 06654E
    R1 = F_08FC17();                                             // 06654F
    mem[(u16)(SP_entry - 1 - 0xE)] = R1;                         // 066552
    if (mem[(u16)(SP_entry - 1 - 0xF)] != 5) goto L_066584;     // 066555
    t9 = local_19;                                               // 06655B
    local_23 = local_20;                                         // 06655B
    local_22 = t9;                                               // 06655C
    local_21 = g_4FDF;                                           // 066563
    R1 = F_0667CC(local_23, local_22);                           // 066564
    local_20 = R1;                                               // 066567
    local_19 = R2;                                               // 066568
    t14 = local_19;                                              // 06656B
    local_18 = local_20;                                         // 06656B
    local_17 = t14;                                              // 06656C
    t17 = local_17 + (local_18 >= 0xFFEE);                       // 066573
    local_22 = local_18 + 0x12;                                  // 066573
    local_21 = t17;                                              // 066574
    R1 = F_08FC17();                                             // 066575
    local_16 = R1;                                               // 066577
    t19 = local_17 + (local_18 >= 0xFFED);                       // 06657E
    local_22 = local_18 + 0x13;                                  // 06657E
    local_21 = t19;                                              // 06657F
    R1 = F_08FC17();                                             // 066580
    local_15 = R1;                                               // 066583
L_066584:
    g_57B2 = 1;                                                  // 066588
    g_57B3 = local_16;                                           // 06658D
    g_57B4 = local_15;                                           // 066592
    local_14 = g_534B;                                           // 066597
    local_12 = 0xAAA1;                                           // 06659B
    local_11 = 9;                                                // 06659D
    t28 = local_14;                                              // 0665A3
    local_23 = ((s16)local_14 >> 0xF);                           // 0665A3
    mem[(u16)(SP_entry + 0xFFE9 - 1)] = t28;                     // 0665A4
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1)] = 0;                   // 0665A7
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1)] = 0x31;            // 0665A7
    R1 = F_091EFB();                                             // 0665A8
    t32 = R2 + local_11 + (((R1 + local_12 >> 16) & 1));         // 0665B1
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 5)] = R1 + local_12; // 0665B1
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 6)] = t32;     // 0665B2
    R1 = F_08FC17();                                             // 0665B3
    local_13 = R1;                                               // 0665B6
    local_10 = 0xAA75;                                           // 0665B9
    local_9 = 9;                                                 // 0665BB
    t36 = local_14;                                              // 0665C1
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 6)] = ((s16)local_14 >> 0xF); // 0665C1
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 6 - 1)] = t36; // 0665C2
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 6 - 1 - 1)] = 0; // 0665C5
    mem[(u16)(SP_entry + 0xFFE9 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1)] = 0x31; // 0665C5
    R1 = F_091EFB();                                             // 0665C6
    t40 = R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFD1) & 0x3F; // 0665D1
    local_16 = mem[((R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFD1) & 0x3F) << 0x10) + (u16)(R1 + local_10 + 0x2F)]; // 0665D1
    DS = t40;                                                    // 0665D4
    if (local_13 == 0) goto L_0665D8;     // 0665D4
    if (local_13 != 1) goto L_0665E6;     // 0665D7
L_0665D8:
    local_22 = local_14;                                         // 0665DC
    local_21 = 4;                                                // 0665E0
    R1 = F_05DA1A();                                             // 0665E1
    R1 = 0;                                                      // 0665E5
    return;                                                     // 0665E5
L_0665E6:
    local_22 = local_14;                                         // 0665EA
    local_21 = 2;                                                // 0665EE
    R1 = F_05DA1A();                                             // 0665EF
    if (local_16 == 0) goto L_06660B;     // 0665F4
    if (local_16 != 1) goto L_0665FA;     // 0665F7
    goto L_06665D;                                         // 0665F8
L_0665FA:
    if (local_16 != 5) goto L_0665FF;     // 0665FC
    goto L_0666EE;                                         // 0665FD
L_0665FF:
    if (local_16 != 2) goto L_066604;     // 066601
    goto L_0666EE;                                         // 066602
L_066604:
    if (local_16 != 3) goto L_066609;     // 066606
    goto L_06672E;                                         // 066607
L_066609:
    goto L_066756;                                         // 066609
L_06660B:
    local_8 = 0xAAA5;                                            // 06660E
    local_7 = 9;                                                 // 066610
    t54 = local_14;                                              // 066616
    local_24 = ((s16)local_14 >> 0xF);                           // 066616
    mem[(u16)(SP_entry + 0xFFE8 - 1)] = t54;                     // 066617
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1)] = 0;                   // 06661A
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1)] = 0x31;            // 06661A
    R1 = F_091EFB();                                             // 06661B
    t57 = R1 + local_8;                                          // 066624
    t58 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 066624
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 066624
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = t58;     // 066625
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 1;       // 066629
    R1 = t57;                                                    // 06662A
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06662A
    R1 = F_069689();                                             // 06662D
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 2)] = 0xBA6A;  // 066635
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 3)] = 9;       // 066636
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 4)] = 0;       // 06663B
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = 5;       // 06663C
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = 1;       // 066641
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066642
    R1 = F_07868E(local_26, local_25, local_24, local_23, local_22, local_21); // 066643
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066649
    F_08E64F();                                                  // 06664A
    P_Watchdog_Ctrl = 0x8000;                                    // 066653
    P_Watchdog_Clear = 0xA000;                                   // 06665A
    goto L_066756;                                         // 06665B
L_06665D:
    local_6 = 0xAAA5;                                            // 066660
    local_5 = 9;                                                 // 066662
    t62 = local_14;                                              // 066668
    local_24 = ((s16)local_14 >> 0xF);                           // 066668
    mem[(u16)(SP_entry + 0xFFE8 - 1)] = t62;                     // 066669
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1)] = 0;                   // 06666C
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1)] = 0x31;            // 06666C
    R1 = F_091EFB();                                             // 06666D
    t65 = R1 + local_6;                                          // 066676
    t66 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));           // 066676
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 066676
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = t66;     // 066677
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 1;       // 06667B
    R1 = t65;                                                    // 06667C
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06667C
    R1 = F_07B9E8();                                             // 06667F
    R1 = F_06F9A9();                                             // 066681
    R1 = F_083D4D();                                             // 066683
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066689
    R1 = F_06FD32(local_21);                                     // 06668A
    F_06F90A();                                                  // 06668D
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = 0x537A;  // 066695
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 0;       // 066696
    R1 = F_07BED1(local_22, local_21);                           // 066697
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 4)] = 0;       // 06669D
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = 0;       // 0666A1
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = 0x53AC;  // 0666A7
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 0;       // 0666A8
    R1 = F_06FCA5(local_24, local_23, local_22, local_21);       // 0666A9
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = g_4FD4;  // 0666B2
    R1 = F_08B703();                                             // 0666B3
    g_4FD4 = 2;                                                  // 0666BA
    g_4FDF = g_4FD4;                                             // 0666C2
    DS = 0;                                                      // 0666C9
    if (g_5403 == 0xFFFF) goto L_0666CC;     // 0666C9
    R1 = F_064A39();                                             // 0666CA
L_0666CC:
    local_23 = 0xBA81;                                           // 0666D2
    local_22 = 9;                                                // 0666D3
    local_21 = 0;                                                // 0666D7
    R1 = F_090F7F(local_23, local_22, local_21);                 // 0666D8
    g_5403 = R1;                                                 // 0666DE
    local_21 = 1;                                                // 0666E2
    R1 = F_088D3D();                                             // 0666E3
    local_21 = 1;                                                // 0666E8
    R1 = F_088DD9();                                             // 0666E9
    goto L_066756;                                         // 0666EC
L_0666EE:
    local_4 = 0xAAA5;                                            // 0666F1
    local_3 = 9;                                                 // 0666F3
    t74 = local_14;                                              // 0666F9
    local_24 = ((s16)local_14 >> 0xF);                           // 0666F9
    mem[(u16)(SP_entry + 0xFFE8 - 1)] = t74;                     // 0666FA
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1)] = 0;                   // 0666FD
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1)] = 0x31;            // 0666FD
    R1 = F_091EFB();                                             // 0666FE
    t77 = R1 + local_4;                                          // 066707
    t78 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 066707
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 066707
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = t78;     // 066708
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 1;       // 06670C
    R1 = t77;                                                    // 06670D
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06670D
    R1 = F_069689();                                             // 066710
    mem[(((u16)(((s16)local_15 >> 0xF)) + (local_15 >= 0xA73A) & 0x3F) << 0x10) + (u16)(local_15 + 0x58C6)] = 1; // 06671E
    if (g_58B4 == 0) goto L_06672D;     // 066727
    g_58D5 = 1;                                                  // 06672C
L_06672D:
    goto L_066756;                                         // 06672D
L_06672E:
    local_2 = 0xAAA5;                                            // 066731
    local_1 = 9;                                                 // 066733
    t87 = local_14;                                              // 066739
    local_24 = ((s16)local_14 >> 0xF);                           // 066739
    mem[(u16)(SP_entry + 0xFFE8 - 1)] = t87;                     // 06673A
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1)] = 0;                   // 06673D
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1)] = 0x31;            // 06673D
    R1 = F_091EFB();                                             // 06673E
    t90 = R1 + local_2;                                          // 066747
    t91 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 066747
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 066747
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 6)] = t91;     // 066748
    mem[(u16)(SP_entry + 0xFFE8 - 1 - 1 - 1 - 1 + 7)] = 1;       // 06674C
    R1 = t90;                                                    // 06674D
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06674D
    g_58CD = 1;                                                  // 066754
    goto L_066756;                                         // 066755
L_066756:
    g_57B2 = 0;                                                  // 06675A
    R1 = 1;                                                      // 06675D
    return;                                                     // 06675D
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06675E(void)
{
    frame_0 = BP;                                                // 06675E
    if (mem[(u16)(SP_entry - 1 + 4)] != 0) goto L_06676F;     // 066764
    local_14 = 0;                                                // 066767
    local_13 = 0x14;                                             // 066768
    g_57B2 = 1;                                                  // 06676D
    goto L_066773;                                         // 06676E
L_06676F:
    local_14 = 0;                                                // 066771
    local_13 = 0x14;                                             // 066772
L_066773:
    t2 = local_13;                                               // 066775
    local_12 = local_14;                                         // 066775
    local_11 = t2;                                               // 066776
    t6 = local_13;                                               // 066779
    local_10 = local_14;                                         // 066779
    local_9 = t6;                                                // 06677A
    local_8 = 0;                                                 // 06677D
    local_7 = 0;                                                 // 06677E
    local_6 = 0;                                                 // 066781
    local_5 = 0;                                                 // 066782
    local_4 = 0;                                                 // 066784
L_066785:
    if ((s16)local_4 > (s16)0xF) goto L_0667C4;     // 066787
    t10 = local_4;                                               // 06678D
    local_15 = ((s16)local_4 >> 0xF);                            // 06678D
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t10;                     // 06678E
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 066791
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x13;            // 066791
    R1 = F_091EFB();                                             // 066792
    t16 = R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFEC); // 066799
    local_3 = R1 + local_10 + 0x14;                              // 066799
    local_2 = t16;                                               // 06679A
    t20 = local_2 + (local_3 >= 0xFFF3);                         // 0667A1
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 3)] = local_3 + 0xD; // 0667A1
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 4)] = t20;     // 0667A2
    R1 = F_08FC29();                                             // 0667A3
    local_1 = R1;                                                // 0667A6
    if (R2 != 0) goto L_0667AC;     // 0667A8
    if (local_1 == 0) goto L_0667C0;     // 0667AB
L_0667AC:
    t22 = local_2 + (local_3 >= 0xFFF1);                         // 0667B3
    local_16 = local_3 + 0xF;                                    // 0667B3
    local_15 = t22;                                              // 0667B4
    R1 = F_08FC29();                                             // 0667B5
    local_6 = R1;                                                // 0667B8
    local_5 = R2;                                                // 0667B9
    t26 = local_5 + local_7 + (((local_6 + local_8 >> 16) & 1)); // 0667BE
    local_8 = local_6 + local_8;                                 // 0667BE
    local_7 = t26;                                               // 0667BF
L_0667C0:
    local_4 = local_4 + 1;                                       // 0667C2
    goto L_066785;                                         // 0667C3
L_0667C4:
    R1 = local_8;                                                // 0667C7
    R2 = local_7;                                                // 0667C7
    return;                                                     // 0667C7
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0667C8(void)
{
    frame_0 = BP;                                                // 0667C8
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0667CB
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0667CB
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0667CC(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0667CC
    mem[(u16)(SP_entry - 1 + 4)] = 0;                            // 0667D2
    mem[(u16)(SP_entry - 1 + 5)] = 0x14;                         // 0667D3
    t2 = mem[(u16)(SP_entry - 1 + 5)];                           // 0667D6
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1 + 4)]; // 0667D6
    mem[(u16)(SP_entry - 1 - 0xD)] = t2;                         // 0667D7
    t6 = mem[(u16)(SP_entry - 1 + 5)];                           // 0667DA
    mem[(u16)(SP_entry - 1 - 0xC)] = mem[(u16)(SP_entry - 1 + 4)]; // 0667DA
    mem[(u16)(SP_entry - 1 - 0xB)] = t6;                         // 0667DB
    mem[(u16)(SP_entry - 1 - 0xA)] = 0;                          // 0667DE
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 0667DF
    mem[(u16)(SP_entry - 1 - 0xA)] = 0x288;                      // 0667E3
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 0667E4
    t10 = mem[(u16)(SP_entry - 1 + 6)];                          // 0667EA
    mem[(u16)(SP_entry - 1 - 0xF)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 0667EA
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1)] = t10;                 // 0667EB
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1)] = 0;               // 0667EE
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1)] = 0x13;        // 0667EE
    R1 = F_091EFB();                                             // 0667EF
    t16 = R2 + mem[(u16)(SP_entry - 1 - 0xB)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xC)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xC)]) >= 0xFFEC); // 0667F6
    mem[(u16)(SP_entry - 1 - 8)] = R1 + mem[(u16)(SP_entry - 1 - 0xC)] + 0x14; // 0667F6
    mem[(u16)(SP_entry - 1 - 7)] = t16;                          // 0667F7
    t20 = mem[(u16)(SP_entry - 1 - 7)] + (mem[(u16)(SP_entry - 1 - 8)] >= 0xFFF3); // 0667FE
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 8)] + 0xD; // 0667FE
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1 - 1 + 4)] = t20; // 0667FF
    R1 = F_08FC29();                                             // 066800
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 066803
    if (R2 != 0) goto L_06680B;     // 066805
    if (local_2 != 0) goto L_06680B;     // 066808
    goto L_06685C;                                         // 066809
L_06680B:
    local_7 = 0;                                                 // 06680C
L_06680D:
    if ((s16)arg_2 <= (s16)local_7) goto L_06684E;     // 066810
    t23 = local_7;                                               // 066816
    local_16 = ((s16)local_7 >> 0xF);                            // 066816
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t23;                     // 066817
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 06681A
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x13;            // 06681A
    R1 = F_091EFB();                                             // 06681B
    t29 = R2 + local_12 + (((R1 + local_13 >> 16) & 1)) + ((u16)(R1 + local_13) >= 0xFFEC); // 066822
    local_9 = R1 + local_13 + 0x14;                              // 066822
    local_8 = t29;                                               // 066823
    t33 = local_8 + (local_9 >= 0xFFF3);                         // 06682A
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 3)] = local_9 + 0xD; // 06682A
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4)] = t33;     // 06682B
    R1 = F_08FC29();                                             // 06682C
    local_1 = R1;                                                // 06682F
    if (R2 != 0) goto L_066835;     // 066831
    if (local_1 == 0) goto L_066849;     // 066834
L_066835:
    t35 = local_8 + (local_9 >= 0xFFF1);                         // 06683C
    local_17 = local_9 + 0xF;                                    // 06683C
    local_16 = t35;                                              // 06683D
    R1 = F_08FC29();                                             // 06683E
    local_6 = R1;                                                // 066841
    local_5 = R2;                                                // 066842
    t39 = local_5 + local_10 + (((local_6 + local_11 >> 16) & 1)); // 066847
    local_11 = local_6 + local_11;                               // 066847
    local_10 = t39;                                              // 066848
L_066849:
    local_7 = local_7 + 1;                                       // 06684B
    goto L_06680D;                                         // 06684C
L_06684E:
    t49 = local_14;                                              // 066850
    local_4 = local_15;                                          // 066850
    local_3 = t49;                                               // 066851
    t54 = (local_10 >> 1) + local_3 + ((((local_11 >> 1 | ((local_10 & 0xF | SB >> 4) & 1) << 0xF) + local_4 >> 16) & 1)); // 066859
    local_4 = (local_11 >> 1 | ((local_10 & 0xF | SB >> 4) & 1) << 0xF) + local_4; // 066859
    local_3 = t54;                                               // 06685A
    goto L_066860;                                         // 06685B
L_06685C:
    t60 = arg_1;                                                 // 06685E
    local_4 = arg_0;                                             // 06685E
    local_3 = t60;                                               // 06685F
L_066860:
    R1 = local_4;                                                // 066863
    R2 = local_3;                                                // 066863
    return;                                                     // 066863
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_066864(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 066864
    if (mem[(u16)(SP_entry - 1 + 6)] != 0) goto L_066870;     // 06686A
    arg_0 = 0;                                                   // 06686D
    arg_1 = 0x14;                                                // 06686E
    goto L_066874;                                         // 06686F
L_066870:
    arg_0 = 0;                                                   // 066872
    arg_1 = 0x14;                                                // 066873
L_066874:
    t2 = arg_1;                                                  // 066876
    local_3 = arg_0;                                             // 066876
    local_2 = t2;                                                // 066877
    t5 = local_2 + (local_3 >= 0xFFEE);                          // 06687F
    local_5 = local_3 + 0x12;                                    // 06687F
    local_4 = t5;                                                // 066880
    R1 = F_08FC17();                                             // 066881
    local_1 = R1;                                                // 066884
    if (local_1 == 5) goto L_066897;     // 066887
    t7 = arg_1;                                                  // 06688D
    local_6 = arg_0;                                             // 06688D
    local_5 = t7;                                                // 06688E
    local_4 = arg_2;                                             // 066892
    R1 = F_066904(local_6, local_5);                             // 066893
    return;                                                     // 066896
L_066897:
    t11 = arg_1;                                                 // 06689C
    local_6 = arg_0;                                             // 06689C
    local_5 = t11;                                               // 06689D
    local_4 = 0;                                                 // 0668A1
    R1 = F_0667CC(local_6, local_5);                             // 0668A2
    arg_0 = R1;                                                  // 0668A4
    arg_1 = R2;                                                  // 0668A5
    t13 = arg_1;                                                 // 0668AA
    local_6 = arg_0;                                             // 0668AA
    local_5 = t13;                                               // 0668AB
    local_4 = arg_2;                                             // 0668AF
    R1 = F_066904(local_6, local_5);                             // 0668B0
    return;                                                     // 0668B3
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0668B4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0668B4
    if (mem[(u16)(SP_entry - 1 + 6)] != 0) goto L_0668C0;     // 0668BA
    arg_0 = 0;                                                   // 0668BD
    arg_1 = 0x14;                                                // 0668BE
    goto L_0668C4;                                         // 0668BF
L_0668C0:
    arg_0 = 0;                                                   // 0668C2
    arg_1 = 0x14;                                                // 0668C3
L_0668C4:
    t2 = arg_1;                                                  // 0668C6
    local_3 = arg_0;                                             // 0668C6
    local_2 = t2;                                                // 0668C7
    t5 = local_2 + (local_3 >= 0xFFEE);                          // 0668CF
    local_5 = local_3 + 0x12;                                    // 0668CF
    local_4 = t5;                                                // 0668D0
    R1 = F_08FC17();                                             // 0668D1
    local_1 = R1;                                                // 0668D4
    if (local_1 == 5) goto L_0668E7;     // 0668D7
    t7 = arg_1;                                                  // 0668DD
    local_6 = arg_0;                                             // 0668DD
    local_5 = t7;                                                // 0668DE
    local_4 = arg_2;                                             // 0668E2
    R1 = F_066904(local_6, local_5);                             // 0668E3
    return;                                                     // 0668E6
L_0668E7:
    t11 = arg_1;                                                 // 0668EC
    local_6 = arg_0;                                             // 0668EC
    local_5 = t11;                                               // 0668ED
    local_4 = arg_3;                                             // 0668F1
    R1 = F_0667CC(local_6, local_5);                             // 0668F2
    arg_0 = R1;                                                  // 0668F4
    arg_1 = R2;                                                  // 0668F5
    t14 = arg_1;                                                 // 0668FA
    local_6 = arg_0;                                             // 0668FA
    local_5 = t14;                                               // 0668FB
    local_4 = arg_2;                                             // 0668FF
    R1 = F_066904(local_6, local_5);                             // 066900
    return;                                                     // 066903
}

// call, 5 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_066904(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 066904
    if (mem[(u16)(SP_entry - 1 + 6)] == 0) goto L_06690E;     // 06690A
    if ((s16)arg_2 <= (s16)1) goto L_066914;     // 06690D
L_06690E:
    g_57B2 = 1;                                                  // 066912
    goto L_066918;                                         // 066913
L_066914:
    arg_0 = 0;                                                   // 066916
    arg_1 = 0x14;                                                // 066917
L_066918:
    t2 = arg_1;                                                  // 06691A
    local_26 = arg_0;                                            // 06691A
    local_25 = t2;                                               // 06691B
    t6 = arg_1;                                                  // 06691E
    local_24 = arg_0;                                            // 06691E
    local_23 = t6;                                               // 06691F
    local_22 = 0;                                                // 066922
    local_21 = 0;                                                // 066923
    local_22 = 0x288;                                            // 066927
    local_21 = 0;                                                // 066928
    t9 = local_23 + (local_24 >= 0xFFEE);                        // 066930
    local_28 = local_24 + 0x12;                                  // 066930
    local_27 = t9;                                               // 066931
    R1 = F_08FC17();                                             // 066932
    local_20 = R1;                                               // 066934
    g_57B3 = local_20;                                           // 066939
    t12 = local_23 + (local_24 >= 0xFFED);                       // 066940
    local_28 = local_24 + 0x13;                                  // 066940
    local_27 = t12;                                              // 066941
    R1 = F_08FC17();                                             // 066942
    local_19 = R1;                                               // 066945
    g_57B4 = local_19;                                           // 06694A
    if (arg_2 != 1) goto L_06695E;     // 06694D
    if (local_20 != 1) goto L_06695E;     // 066950
    g_4FD4 = 2;                                                  // 066955
    g_4FDF = g_4FD4;                                             // 06695D
L_06695E:
    if (arg_2 != 0) goto L_066971;     // 066960
    if (local_20 != 1) goto L_066971;     // 066963
    g_4FD4 = 2;                                                  // 066968
    g_4FDF = g_4FD4;                                             // 066970
L_066971:
    if (local_20 == 2) goto L_066977;     // 066973
    if (local_20 != 3) goto L_066984;     // 066976
L_066977:
    t22 = ((s16)local_19 >> 0xC) & 0xF | (((s16)local_19 >> 8) & 0xF | (((s16)local_19 >> 4) & 0xF | ((local_19 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 066983
    mem[(((u16)(((s16)local_19 >> 0xF)) + (local_19 >= 0xA73A) & 0x3F) << 0x10) + (u16)(local_19 + 0x58C6)] = 1; // 066983
    SB = t22;                                                    // 066983
L_066984:
    local_18 = 0;                                                // 066985
L_066986:
    if ((s16)local_18 <= (s16)0xF) goto L_06698B;     // 066988
    goto L_067183;                                         // 066989
L_06698B:
    t25 = local_18;                                              // 066990
    t26 = ((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 066990
    local_27 = ((s16)local_18 >> 0xF);                           // 066990
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t25;                     // 066991
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1)] = 0;                   // 066994
    mem[(u16)(SP_entry + 0xFFE5 - 1 - 1 - 1)] = 0x13;            // 066994
    R1 = F_091EFB();                                             // 066995
    t31 = R2 + local_23 + (((R1 + local_24 >> 16) & 1)) + ((u16)(R1 + local_24) >= 0xFFEC); // 06699C
    local_17 = R1 + local_24 + 0x14;                             // 06699C
    local_16 = t31;                                              // 06699D
    SB = t26;                                                    // 0669A0
    if (local_20 == 2) goto L_0669A4;     // 0669A0
    if (local_20 != 3) goto L_0669BE;     // 0669A3
L_0669A4:
    t36 = local_18;                                              // 0669A9
    t37 = ((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0669A9
    local_2 = ((s16)local_18 >> 0xF);                            // 0669A9
    local_1 = t36;                                               // 0669AA
    mem[((local_2 + ((u16)((u16)(((s16)local_19 >> 0xF)) << 4 | (((((s16)local_19 >> 0xC) & 0xF | (((s16)local_19 >> 8) & 0xF | (((s16)local_19 >> 4) & 0xF | ((local_19 & 0xF | t37 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_19 >> 0xC) & 0xF) >> 0) + ((u16)(local_19 << 4) >= 0xA84A)) + (((local_1 + (u16)((u16)(local_19 << 4) + 0x57B6) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + ((u16)(local_19 << 4) + 0x57B6))] = 0; // 0669BD
L_0669BE:
    t47 = local_16 + (local_17 >= 0xFFF3);                       // 0669C5
    local_28 = local_17 + 0xD;                                   // 0669C5
    local_27 = t47;                                              // 0669C6
    R1 = F_08FC29();                                             // 0669C7
    local_11 = R1;                                               // 0669CA
    if (R2 != 0) goto L_0669D2;     // 0669CC
    if (local_11 != 0) goto L_0669D2;     // 0669CF
    goto L_06717E;                                         // 0669D0
L_0669D2:
    t49 = local_16;                                              // 0669D7
    local_28 = local_17;                                         // 0669D7
    local_27 = t49;                                              // 0669D8
    R1 = F_078751(local_28, local_27);                           // 0669D9
    t51 = local_16 + (local_17 >= 0xFFF1);                       // 0669E1
    local_28 = local_17 + 0xF;                                   // 0669E1
    local_27 = t51;                                              // 0669E2
    R1 = F_08FC29();                                             // 0669E3
    local_15 = R1;                                               // 0669E6
    local_14 = R2;                                               // 0669E7
    t53 = ((s16)local_18 >> 0xF);                                // 0669ED
    t54 = local_18;                                              // 0669ED
    t55 = ((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0669ED
    local_10 = ((s16)local_18 >> 0xF);                           // 0669ED
    local_10 = t53;                                              // 0669EE
    local_9 = t54;                                               // 0669EF
    local_7 = (u16)(t53 << 1 | ((t55 << 4 | t54 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t54 << 1) >= 0x44FF); // 0669F8
    local_8 = (u16)(t54 << 1) - 0x44FF;                          // 0669F9
    R1 = t53 << 1 | ((t55 << 4 | t54 >> 0xC) & 0xF) >> 3;        // 0669FC
    SB = (((((t55 << 4 | t54 >> 0xC) & 0xF) << 1 | t53 >> 0xF) & 0xF) << 1 | t54 >> 0xF) & 0xF; // 0669FC
    if (local_10 <= 0) goto L_0669FF;     // 0669FC
    goto L_06717E;                                         // 0669FD
L_0669FF:
    if (local_10 != 0) goto L_066A07;     // 066A01
    if (local_9 < 0x10) goto L_066A07;     // 066A04
    goto L_06717E;                                         // 066A05
L_066A07:
    t59 = mem[((local_7 & 0x3F) << 0x10) + local_8];             // 066A0C
    t61 = mem[(((local_7 & 0x3F) + (local_8 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_8 + 1)]; // 066A0C
    local_27 = mem[((local_7 & 0x3F) << 0x10) + local_8];        // 066A0C
    mem[(u16)(SP_entry + 0xFFE5 - 1)] = t61;                     // 066A0D
    R2 = t59;                                                    // 066A0E
    return;                                                     // 066A0E
L_06717E:
    local_18 = local_18 + 1;                                     // 067180
    goto L_066986;                                         // 067181
L_067183:
    if (local_20 == 2) goto L_067189;     // 067185
    if (local_20 != 3) goto L_067196;     // 067188
L_067189:
    mem[(((u16)(((s16)local_19 >> 0xF)) + (local_19 >= 0xA73A) & 0x3F) << 0x10) + (u16)(local_19 + 0x58C6)] = 0; // 067195
L_067196:
    return;                                                     // 067197
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_067198(void)
{
    frame_0 = BP;                                                // 067198
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0671A0
    g_4FDD = mem[(u16)(SP_entry - 1 + 4)];                       // 0671A0
    g_4FDE = t1;                                                 // 0671A1
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 0671A2
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0671A2
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0671A3(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 0671A3
    mem[(u16)(SP_entry - 1 - 0xD)] = 0;                          // 0671A8
    if (g_58CD == 0) goto L_0671BD;     // 0671AE
    if (g_582A == 0) goto L_0671BD;     // 0671B7
    local_13 = 0xFFFF;                                           // 0671BA
    local_12 = 0xFFFF;                                           // 0671BB
    goto L_0671C4;                                         // 0671BC
L_0671BD:
    t2 = g_4FDE;                                                 // 0671C2
    local_13 = g_4FDD;                                           // 0671C2
    local_12 = t2;                                               // 0671C3
L_0671C4:
    local_4 = local_13;                                          // 0671C5
    if (local_12 != 0) goto L_0671CF;     // 0671C8
    if (local_4 != 0) goto L_0671CF;     // 0671CB
    R1 = 0xFFFF;                                                 // 0671CE
    return;                                                     // 0671CE
L_0671CF:
    local_11 = 0;                                                // 0671D0
    local_10 = 0;                                                // 0671D2
L_0671D3:
    if (arg_0 <= local_10) goto L_067212;     // 0671D6
    t9 = local_10;                                               // 0671D9
    local_15 = 0;                                                // 0671D9
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t9;                      // 0671DA
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 0671DD
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 5;               // 0671DD
    R1 = F_091EFB();                                             // 0671DE
    t13 = R2 + arg_2 + (((R1 + arg_1 >> 16) & 1));               // 0671E3
    local_9 = R1 + arg_1;                                        // 0671E3
    local_8 = t13;                                               // 0671E4
    t21 = mem[(((local_8 + (local_9 >= 0xFFFD) & 0x3F) + (local_9 == 0xFFFC) & 0x3F) << 0x10) + (u16)(local_9 + 4)]; // 0671EC
    local_7 = mem[((local_8 + (local_9 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_9 + 3)]; // 0671EC
    local_6 = t21;                                               // 0671ED
    t26 = local_6;                                               // 0671F1
    local_3 = local_7 & local_13;                                // 0671F1
    if ((t26 & local_12) != 0) goto L_0671F8;     // 0671F4
    if (local_3 == 0) goto L_06720E;     // 0671F7
L_0671F8:
    local_11 = local_11 + 1;                                     // 0671FA
    t35 = local_8 + (local_9 >= 0xFFFE);                         // 067202
    local_16 = local_9 + 2;                                      // 067202
    local_15 = t35;                                              // 067203
    R1 = F_08FC17();                                             // 067204
    if ((R1 & 0x8000) == 0) goto L_06720E;     // 06720A
    local_14 = local_14 + 1;                                     // 06720D
L_06720E:
    local_10 = local_10 + 1;                                     // 067210
    goto L_0671D3;                                         // 067211
L_067212:
    if (local_11 == local_14) goto L_067218;     // 067215
    goto L_067262;                                         // 067216
L_067218:
    local_10 = 0;                                                // 067219
L_06721A:
    if (arg_0 > local_10) goto L_067220;     // 06721D
    goto L_067262;                                         // 06721E
L_067220:
    t46 = local_10;                                              // 067222
    local_15 = 0;                                                // 067222
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t46;                     // 067223
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 067226
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 5;               // 067226
    R1 = F_091EFB();                                             // 067227
    t50 = R2 + arg_2 + (((R1 + arg_1 >> 16) & 1));               // 06722C
    local_9 = R1 + arg_1;                                        // 06722C
    local_8 = t50;                                               // 06722D
    t58 = mem[(((local_8 + (local_9 >= 0xFFFD) & 0x3F) + (local_9 == 0xFFFC) & 0x3F) << 0x10) + (u16)(local_9 + 4)]; // 067235
    local_7 = mem[((local_8 + (local_9 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_9 + 3)]; // 067235
    local_6 = t58;                                               // 067236
    t63 = local_6;                                               // 06723A
    local_2 = local_7 & local_13;                                // 06723A
    if ((t63 & local_12) != 0) goto L_067241;     // 06723D
    if (local_2 == 0) goto L_06725D;     // 067240
L_067241:
    t67 = local_8 + (local_9 >= 0xFFFE);                         // 067248
    local_16 = local_9 + 2;                                      // 067248
    local_15 = t67;                                              // 067249
    R1 = F_08FC17();                                             // 06724A
    t68 = local_8 + (local_9 >= 0xFFFE);                         // 067253
    local_17 = local_9 + 2;                                      // 067253
    local_16 = t68;                                              // 067254
    local_15 = R1 & 0x7FFF;                                      // 067259
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06725A
L_06725D:
    local_10 = local_10 + 1;                                     // 06725F
    goto L_06721A;                                         // 067260
L_067262:
    if ((local_11 != 0) && (!((s16)local_11 < 0))) goto L_067267;     // 067264
    goto L_0672C2;                                         // 067265
L_067267:
    local_15 = arg_0;                                            // 06726B
    R1 = F_084859();                                             // 06726C
    local_5 = R1;                                                // 06726F
    t76 = local_5;                                               // 067272
    local_15 = 0;                                                // 067272
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t76;                     // 067273
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 067276
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 5;               // 067276
    R1 = F_091EFB();                                             // 067277
    t80 = R2 + arg_2 + (((R1 + arg_1 >> 16) & 1));               // 06727C
    local_9 = R1 + arg_1;                                        // 06727C
    local_8 = t80;                                               // 06727D
    t88 = mem[(((local_8 + (local_9 >= 0xFFFD) & 0x3F) + (local_9 == 0xFFFC) & 0x3F) << 0x10) + (u16)(local_9 + 4)]; // 067285
    local_7 = mem[((local_8 + (local_9 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_9 + 3)]; // 067285
    local_6 = t88;                                               // 067286
    t93 = local_6;                                               // 06728A
    local_1 = local_7 & local_13;                                // 06728A
    if ((t93 & local_12) != 0) goto L_067291;     // 06728D
    if (local_1 == 0) goto L_0672C0;     // 067290
L_067291:
    t97 = local_8 + (local_9 >= 0xFFFE);                         // 067298
    local_16 = local_9 + 2;                                      // 067298
    local_15 = t97;                                              // 067299
    R1 = F_08FC17();                                             // 06729A
    if ((R1 & 0x8000) != 0) goto L_0672C0;     // 0672A0
    t99 = local_8 + (local_9 >= 0xFFFE);                         // 0672A8
    local_16 = local_9 + 2;                                      // 0672A8
    local_15 = t99;                                              // 0672A9
    R1 = F_08FC17();                                             // 0672AA
    t100 = local_8 + (local_9 >= 0xFFFE);                        // 0672B3
    local_17 = local_9 + 2;                                      // 0672B3
    local_16 = t100;                                             // 0672B4
    local_15 = R1 | 0x8000;                                      // 0672B9
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0672BA
    R1 = local_5;                                                // 0672BF
    return;                                                     // 0672BF
L_0672C0:
    goto L_067262;                                         // 0672C0
L_0672C2:
    R1 = 0xFFFF;                                                 // 0672C4
    return;                                                     // 0672C4
}

// prologue, 4 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0672C5(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0672C5
    if (g_53FC != 8) goto L_0672D0;     // 0672CD
    goto L_06733B;                                         // 0672CE
L_0672D0:
    if (g_54CD == 0) goto L_0672D8;     // 0672D5
    goto L_06733B;                                         // 0672D6
L_0672D8:
    if (g_50ED != 0) goto L_0672F6;     // 0672DD
    if (g_50EC != 0) goto L_0672F6;     // 0672E3
    t1 = arg_1 + (arg_0 >= 0xFFF8);                              // 0672EB
    local_2 = arg_0 + 8;                                         // 0672EB
    local_1 = t1;                                                // 0672EC
    R1 = F_08FC17();                                             // 0672ED
    local_1 = R1;                                                // 0672F2
    F_0629BF(local_1);                                           // 0672F3
L_0672F6:
    t3 = arg_1 + (arg_0 >= 0xFFF7);                              // 0672FD
    local_2 = arg_0 + 9;                                         // 0672FD
    local_1 = t3;                                                // 0672FE
    R1 = F_08FC17();                                             // 0672FF
    local_1 = R1;                                                // 067304
    F_0629E4(local_1);                                           // 067305
    t5 = arg_1 + (arg_0 >= 0xFFFA);                              // 06730E
    local_2 = arg_0 + 6;                                         // 06730E
    local_1 = t5;                                                // 06730F
    R1 = F_08FC17();                                             // 067310
    local_1 = R1;                                                // 067315
    F_08003F(local_1);                                           // 067316
    t7 = arg_1 + (arg_0 >= 0xFFF9);                              // 06731F
    local_2 = arg_0 + 7;                                         // 06731F
    local_1 = t7;                                                // 067320
    R1 = F_08FC17();                                             // 067321
    local_1 = R1;                                                // 067326
    F_080064(local_1);                                           // 067327
    t9 = arg_1 + (arg_0 >= 0xFFFB);                              // 067330
    local_2 = arg_0 + 5;                                         // 067330
    local_1 = t9;                                                // 067331
    R1 = F_08FC17();                                             // 067332
    local_1 = R1;                                                // 067337
    F_080089(local_1);                                           // 067338
L_06733B:
    return;                                                     // 06733B
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06733C(void)
{
    frame_0 = BP;                                                // 06733C
    if (g_58CD == 0) goto L_06735B;     // 067344
    if (g_582A == 0) goto L_06735B;     // 06734D
    local_2 = 0x54D0;                                            // 067355
    local_1 = 0x63;                                              // 067356
    R1 = F_08FC17();                                             // 067357
    return;                                                     // 06735A
L_06735B:
    if (g_4FDF == 0) goto L_067362;     // 067360
    goto L_06738D;                                         // 067361
L_067362:
    if (g_58CE == 0) goto L_06737E;     // 067367
    if (g_583A == 0) goto L_06737E;     // 067370
    local_2 = 0xF110;                                            // 067378
    local_1 = 0x63;                                              // 067379
    R1 = F_08FC17();                                             // 06737A
    return;                                                     // 06737D
L_06737E:
    local_2 = 0x8D50;                                            // 067385
    local_1 = 0x64;                                              // 067386
    R1 = F_08FC17();                                             // 067387
    return;                                                     // 06738A
L_06738D:
    SB = ((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06739E
    if (mem[(((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) + ((u16)(g_4FDF + 8) >= 0xA73A) & 0x3F) << 0x10) + (u16)(g_4FDF + 0x58CE)] == 0) goto L_0673C2;     // 06739E
    if (mem[(((u16)((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) << 4 | (((((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | (u16)(g_4FDF + 8) >> 0xC) & 0xF) >> 0) + ((u16)((u16)(g_4FDF + 8) << 4) >= 0xA84A) + ((u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57B6) >= 0xFFFC) & 0x3F) << 0x10) + (u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57BA)] == 0) goto L_0673C2;     // 0673B4
    local_2 = 0xA2F0;                                            // 0673BC
    local_1 = 0x63;                                              // 0673BD
    R1 = F_08FC17();                                             // 0673BE
    return;                                                     // 0673C1
L_0673C2:
    local_2 = 0x3F30;                                            // 0673C9
    local_1 = 0x64;                                              // 0673CA
    R1 = F_08FC17();                                             // 0673CB
    return;                                                     // 0673CE
}

// prologue, 10 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0673D2(void)
{
    frame_0 = BP;                                                // 0673D2
    if (g_58CD == 0) goto L_0673E9;     // 0673DA
    if (g_582A == 0) goto L_0673E9;     // 0673E3
    R1 = 0x54D3;                                                 // 0673E8
    R2 = 0x63;                                                   // 0673E8
    return;                                                     // 0673E8
L_0673E9:
    if (g_4FDF == 0) goto L_0673F0;     // 0673EE
    goto L_06740A;                                         // 0673EF
L_0673F0:
    if (g_58CE == 0) goto L_067404;     // 0673F5
    if (g_583A == 0) goto L_067404;     // 0673FE
    R1 = 0xF113;                                                 // 067403
    R2 = 0x63;                                                   // 067403
    return;                                                     // 067403
L_067404:
    R1 = 0x8D53;                                                 // 067408
    R2 = 0x64;                                                   // 067408
    return;                                                     // 067408
L_06740A:
    SB = ((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06741B
    if (mem[(((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) + ((u16)(g_4FDF + 8) >= 0xA73A) & 0x3F) << 0x10) + (u16)(g_4FDF + 0x58CE)] == 0) goto L_067437;     // 06741B
    if (mem[(((u16)((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) << 4 | (((((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | (u16)(g_4FDF + 8) >> 0xC) & 0xF) >> 0) + ((u16)((u16)(g_4FDF + 8) << 4) >= 0xA84A) + ((u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57B6) >= 0xFFFC) & 0x3F) << 0x10) + (u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57BA)] == 0) goto L_067437;     // 067431
    R1 = 0xA2F3;                                                 // 067436
    R2 = 0x63;                                                   // 067436
    return;                                                     // 067436
L_067437:
    R1 = 0x3F33;                                                 // 06743B
    R2 = 0x64;                                                   // 06743B
    return;                                                     // 06743B
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06743F(void)
{
    frame_0 = BP;                                                // 06743F
    if (g_58CD == 0) goto L_067456;     // 067447
    if (g_582A == 0) goto L_067456;     // 067450
    R1 = 0x54D0;                                                 // 067455
    R2 = 0x63;                                                   // 067455
    return;                                                     // 067455
L_067456:
    if (g_4FDF == 0) goto L_06745D;     // 06745B
    goto L_067477;                                         // 06745C
L_06745D:
    if (g_58CE == 0) goto L_067471;     // 067462
    if (g_583A == 0) goto L_067471;     // 06746B
    R1 = 0xF110;                                                 // 067470
    R2 = 0x63;                                                   // 067470
    return;                                                     // 067470
L_067471:
    R1 = 0x8D50;                                                 // 067475
    R2 = 0x64;                                                   // 067475
    return;                                                     // 067475
L_067477:
    SB = ((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 067488
    if (mem[(((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) + ((u16)(g_4FDF + 8) >= 0xA73A) & 0x3F) << 0x10) + (u16)(g_4FDF + 0x58CE)] == 0) goto L_0674A4;     // 067488
    if (mem[(((u16)((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) << 4 | (((((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | (u16)(g_4FDF + 8) >> 0xC) & 0xF) >> 0) + ((u16)((u16)(g_4FDF + 8) << 4) >= 0xA84A) + ((u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57B6) >= 0xFFFC) & 0x3F) << 0x10) + (u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57BA)] == 0) goto L_0674A4;     // 06749E
    R1 = 0xA2F0;                                                 // 0674A3
    R2 = 0x63;                                                   // 0674A3
    return;                                                     // 0674A3
L_0674A4:
    R1 = 0x3F30;                                                 // 0674A8
    R2 = 0x64;                                                   // 0674A8
    return;                                                     // 0674A8
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0674AC(void)
{
    frame_0 = BP;                                                // 0674AC
    R1 = F_0673D2();                                             // 0674B0
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 0674B2
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 0674B3
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 0674B9
    mem[(u16)(SP_entry - 1 - 7)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 0674B9
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1)] = t2;                  // 0674BA
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1)] = 0;               // 0674BD
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1)] = 3;           // 0674BD
    R1 = F_091EFB();                                             // 0674BE
    t9 = R2 + mem[(u16)(SP_entry - 1 - 5)] + (((R1 + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 6)]) >= 3); // 0674C6
    mem[(u16)(SP_entry - 1 - 6)] = R1 + mem[(u16)(SP_entry - 1 - 6)] - 3; // 0674C6
    mem[(u16)(SP_entry - 1 - 5)] = t9;                           // 0674C7
    t13 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFF); // 0674CE
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 1; // 0674CE
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t13; // 0674CF
    R1 = F_08FC29();                                             // 0674D0
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 0674D3
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 0674D4
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 0674DA
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 0674DA
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 0674DB
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0674DE
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 0674DE
    R1 = F_091EFB();                                             // 0674DF
    t22 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 0674E4
    mem[(u16)(SP_entry - 1 - 4)] = R1 + mem[(u16)(SP_entry - 1 - 4)]; // 0674E4
    mem[(u16)(SP_entry - 1 - 3)] = t22;                          // 0674E5
    t26 = mem[(u16)(SP_entry - 1 - 3)] + (mem[(u16)(SP_entry - 1 - 4)] >= 0xFFFF); // 0674EC
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 4)] + 1; // 0674EC
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 0674ED
    R1 = F_08FC29();                                             // 0674EE
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0674F1
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0674F2
    t29 = mem[(u16)(SP_entry - 1 + 6)];                          // 0674F8
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 0674F8
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 0674F9
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0674FC
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 0674FC
    R1 = F_091EFB();                                             // 0674FD
    t35 = R2 + mem[(u16)(SP_entry - 1 - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 067502
    mem[(u16)(SP_entry - 1 - 2)] = R1 + mem[(u16)(SP_entry - 1 - 2)]; // 067502
    mem[(u16)(SP_entry - 1 - 1)] = t35;                          // 067503
    t39 = mem[(u16)(SP_entry - 1 - 1)];                          // 067508
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 2)]; // 067508
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t39; // 067509
    R1 = F_08FC17();                                             // 06750A
    mem[(u16)(SP_entry - 1)] = R1;                               // 06750D
    t40 = mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]; // 067510
    goto *(((t40 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xE)]);  /* computed jump */ // 067510
}

// call, 10 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067511(void)
{
    frame_0 = BP;                                                // 067511
    R1 = F_0673D2();                                             // 067515
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 067517
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 067518
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06751E
    mem[(u16)(SP_entry - 1 - 7)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06751E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1)] = t2;                  // 06751F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1)] = 0;               // 067522
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1)] = 3;           // 067522
    R1 = F_091EFB();                                             // 067523
    t9 = R2 + mem[(u16)(SP_entry - 1 - 5)] + (((R1 + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 6)]) >= 3); // 06752B
    mem[(u16)(SP_entry - 1 - 6)] = R1 + mem[(u16)(SP_entry - 1 - 6)] - 3; // 06752B
    mem[(u16)(SP_entry - 1 - 5)] = t9;                           // 06752C
    t13 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFF); // 067533
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 1; // 067533
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t13; // 067534
    R1 = F_08FC29();                                             // 067535
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 067538
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 067539
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 06753F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 06753F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 067540
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067543
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 067543
    R1 = F_091EFB();                                             // 067544
    t22 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 067549
    mem[(u16)(SP_entry - 1 - 4)] = R1 + mem[(u16)(SP_entry - 1 - 4)]; // 067549
    mem[(u16)(SP_entry - 1 - 3)] = t22;                          // 06754A
    t26 = mem[(u16)(SP_entry - 1 - 3)] + (mem[(u16)(SP_entry - 1 - 4)] >= 0xFFFF); // 067551
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 4)] + 1; // 067551
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 067552
    R1 = F_08FC29();                                             // 067553
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 067556
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 067557
    t29 = mem[(u16)(SP_entry - 1 + 6)];                          // 06755D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 06755D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 06755E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067561
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 067561
    R1 = F_091EFB();                                             // 067562
    t35 = R2 + mem[(u16)(SP_entry - 1 - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 067567
    mem[(u16)(SP_entry - 1 - 2)] = R1 + mem[(u16)(SP_entry - 1 - 2)]; // 067567
    mem[(u16)(SP_entry - 1 - 1)] = t35;                          // 067568
    t39 = mem[(u16)(SP_entry - 1 - 1)] + (mem[(u16)(SP_entry - 1 - 2)] >= 0xFFFF); // 06756F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 2)] + 1; // 06756F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t39; // 067570
    R1 = F_08FC17();                                             // 067571
    mem[(u16)(SP_entry - 1)] = R1;                               // 067574
    t40 = mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]; // 067577
    goto *(((t40 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xE)]);  /* computed jump */ // 067577
}

// call, 5 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067578(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 067578
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 06757D
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_067586;     // 067580
    if (local_3 != 0) goto L_067586;     // 067583
    goto L_067650;                                         // 067584
L_067586:
    t4 = arg_1 + (arg_0 >= 0xFFFE);                              // 06758D
    local_5 = arg_0 + 2;                                         // 06758D
    local_4 = t4;                                                // 06758E
    R1 = F_08FC17();                                             // 06758F
    if ((R1 & 0x7FFF) == 6) goto L_0675D2;     // 067595
    if (g_53FC == 8) goto L_0675D2;     // 06759B
    if (g_4FE7 == 0xFF) goto L_0675D2;     // 0675A2
    if (g_4370 == 7) goto L_0675D2;     // 0675A8
    local_4 = 0x64;                                              // 0675AE
    R1 = F_084859();                                             // 0675AF
    if (R1 > 0x18) goto L_0675D2;     // 0675B3
    t6 = arg_1 + (arg_0 >= 0xFFFE);                              // 0675BB
    local_5 = arg_0 + 2;                                         // 0675BB
    local_4 = t6;                                                // 0675BC
    R1 = F_08FC17();                                             // 0675BD
    local_6 = 0x20;                                              // 0675C3
    local_5 = 0;                                                 // 0675C7
    local_4 = R1 & 0x7FFF;                                       // 0675CC
    R1 = F_067BAE();                                             // 0675CD
    arg_0 = R1;                                                  // 0675D0
    arg_1 = R2;                                                  // 0675D1
L_0675D2:
    t8 = arg_1;                                                  // 0675D7
    local_5 = arg_0;                                             // 0675D7
    local_4 = t8;                                                // 0675D8
    R1 = F_08FC17();                                             // 0675D9
    if (R1 == 0xFFFF) goto L_06760A;     // 0675DE
    t10 = arg_1;                                                 // 0675E4
    local_5 = arg_0;                                             // 0675E4
    local_4 = t10;                                               // 0675E5
    R1 = F_08FC17();                                             // 0675E6
    local_4 = R1;                                                // 0675EB
    R1 = F_068190();                                             // 0675EC
    local_2 = R1;                                                // 0675EF
    local_1 = R2;                                                // 0675F0
    t12 = arg_1 + (arg_0 >= 0xFFFF);                             // 0675F7
    local_5 = arg_0 + 1;                                         // 0675F7
    local_4 = t12;                                               // 0675F8
    R1 = F_08FC17();                                             // 0675F9
    local_6 = local_2;                                           // 0675FF
    local_5 = local_1;                                           // 067601
    local_4 = R1 >> 4 >> 4;                                      // 067606
    R1 = F_07B907(local_6, local_5, local_4);                    // 067607
L_06760A:
    local_4 = 8;                                                 // 06760E
    R1 = F_08D0BC();                                             // 06760F
    if (R1 != 0) goto L_06761E;     // 067613
    local_4 = 9;                                                 // 067618
    R1 = F_08D0BC();                                             // 067619
    if (R1 == 0) goto L_067650;     // 06761D
L_06761E:
    local_4 = 0xC;                                               // 067622
    R1 = F_05D2E5(local_4);                                      // 067623
    t20 = arg_1 + (arg_0 >= 0xFFFF);                             // 06762C
    local_5 = arg_0 + 1;                                         // 06762C
    local_4 = t20;                                               // 06762D
    R1 = F_08FC17();                                             // 06762E
    if ((R1 & 0xFF) == 0xFF) goto L_067650;     // 067635
    if (g_54CC == 0) goto L_067650;     // 06763B
    t22 = arg_1 + (arg_0 >= 0xFFFF);                             // 067643
    local_5 = arg_0 + 1;                                         // 067643
    local_4 = t22;                                               // 067644
    R1 = F_08FC17();                                             // 067645
    local_4 = R1 & 0xFF;                                         // 06764C
    R1 = F_05D9D0();                                             // 06764D
L_067650:
    return;                                                     // 067651
}

// call, 4 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067652(void)
{
    frame_0 = BP;                                                // 067652
    R1 = F_06743F();                                             // 067656
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 067658
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 067659
    t1 = mem[(u16)(SP_entry - 1 - 1)];                           // 06765F
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 - 2)]; // 06765F
    mem[(u16)(SP_entry - 1 - 3)] = t1;                           // 067660
    R1 = F_08FC17();                                             // 067661
    mem[(u16)(SP_entry - 1)] = R1;                               // 067664
    if ((mem[(u16)(SP_entry - 1 + 4)] == 0) || ((s16)mem[(u16)(SP_entry - 1 + 4)] < 0)) goto L_06766C;     // 067667
    if ((s16)arg_0 <= (s16)local_1) goto L_067676;     // 06766B
L_06766C:
    local_4 = 0xF;                                               // 067670
    R1 = F_05D2E5(local_4);                                      // 067671
    R1 = 0;                                                      // 067675
    return;                                                     // 067675
L_067676:
    R1 = 1;                                                      // 067678
    return;                                                     // 067678
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06767B(void)
{
    frame_0 = BP;                                                // 06767B
    R1 = F_0673D2();                                             // 06767F
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 067681
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 067682
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 067688
    mem[(u16)(SP_entry - 1 - 3)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 067688
    mem[(u16)(SP_entry - 1 + 0xFFFD - 1)] = t2;                  // 067689
    mem[(u16)(SP_entry - 1 + 0xFFFD - 1 - 1)] = 0;               // 06768C
    mem[(u16)(SP_entry - 1 + 0xFFFD - 1 - 1 - 1)] = 3;           // 06768C
    R1 = F_091EFB();                                             // 06768D
    t9 = R2 + mem[(u16)(SP_entry - 1 - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 2)]) >= 3); // 067695
    mem[(u16)(SP_entry - 1 - 2)] = R1 + mem[(u16)(SP_entry - 1 - 2)] - 3; // 067695
    mem[(u16)(SP_entry - 1 - 1)] = t9;                           // 067696
    t13 = mem[(u16)(SP_entry - 1 - 1)];                          // 06769B
    mem[(u16)(SP_entry - 1 + 0xFFFD - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 2)]; // 06769B
    mem[(u16)(SP_entry - 1 + 0xFFFD - 1 - 1 - 1 - 1 + 4)] = t13; // 06769C
    R1 = F_08FC17();                                             // 06769D
    mem[(u16)(SP_entry - 1)] = R1;                               // 0676A0
    if ((s16)mem[(u16)(SP_entry - 1 + 5)] >= (s16)mem[(u16)(SP_entry - 1)]) goto L_0676A8;     // 0676A4
    if (!((s16)arg_1 < 0)) goto L_0676B2;     // 0676A7
L_0676A8:
    local_4 = 0x10;                                              // 0676AC
    R1 = F_05D2E5(local_4);                                      // 0676AD
    R1 = 0;                                                      // 0676B1
    return;                                                     // 0676B1
L_0676B2:
    R1 = 1;                                                      // 0676B4
    return;                                                     // 0676B4
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0676B7(void)
{
    frame_0 = BP;                                                // 0676B7
    R1 = F_0673D2();                                             // 0676BB
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 0676BD
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 0676BE
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 0676C4
    mem[(u16)(SP_entry - 1 - 5)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 0676C4
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1)] = t2;                  // 0676C5
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1)] = 0;               // 0676C8
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1)] = 3;           // 0676C8
    R1 = F_091EFB();                                             // 0676C9
    t9 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 3); // 0676D1
    mem[(u16)(SP_entry - 1 - 4)] = R1 + mem[(u16)(SP_entry - 1 - 4)] - 3; // 0676D1
    mem[(u16)(SP_entry - 1 - 3)] = t9;                           // 0676D2
    t13 = mem[(u16)(SP_entry - 1 - 3)] + (mem[(u16)(SP_entry - 1 - 4)] >= 0xFFFF); // 0676D9
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 4)] + 1; // 0676D9
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4)] = t13; // 0676DA
    R1 = F_08FC29();                                             // 0676DB
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0676DE
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0676DF
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 0676E5
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 0676E5
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 0676E6
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0676E9
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 0676E9
    R1 = F_091EFB();                                             // 0676EA
    t22 = R2 + mem[(u16)(SP_entry - 1 - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 0676EF
    mem[(u16)(SP_entry - 1 - 2)] = R1 + mem[(u16)(SP_entry - 1 - 2)]; // 0676EF
    mem[(u16)(SP_entry - 1 - 1)] = t22;                          // 0676F0
    t26 = mem[(u16)(SP_entry - 1 - 1)];                          // 0676F5
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 2)]; // 0676F5
    mem[(u16)(SP_entry - 1 + 0xFFFB - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 0676F6
    R1 = F_08FC17();                                             // 0676F7
    mem[(u16)(SP_entry - 1)] = R1;                               // 0676FA
    if ((s16)mem[(u16)(SP_entry - 1 + 6)] >= (s16)mem[(u16)(SP_entry - 1)]) goto L_067702;     // 0676FE
    if (!((s16)arg_2 < 0)) goto L_06770C;     // 067701
L_067702:
    local_6 = 0x11;                                              // 067706
    R1 = F_05D2E5(local_6);                                      // 067707
    R1 = 0;                                                      // 06770B
    return;                                                     // 06770B
L_06770C:
    R1 = 1;                                                      // 06770E
    return;                                                     // 06770E
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067711(void)
{
    frame_0 = BP;                                                // 067711
    R1 = F_0673D2();                                             // 067715
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 067717
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 067718
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06771E
    mem[(u16)(SP_entry - 1 - 7)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06771E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1)] = t2;                  // 06771F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1)] = 0;               // 067722
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1)] = 3;           // 067722
    R1 = F_091EFB();                                             // 067723
    t9 = R2 + mem[(u16)(SP_entry - 1 - 5)] + (((R1 + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 6)]) >= 3); // 06772B
    mem[(u16)(SP_entry - 1 - 6)] = R1 + mem[(u16)(SP_entry - 1 - 6)] - 3; // 06772B
    mem[(u16)(SP_entry - 1 - 5)] = t9;                           // 06772C
    t13 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFF); // 067733
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 1; // 067733
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t13; // 067734
    R1 = F_08FC29();                                             // 067735
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 067738
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 067739
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 06773F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 06773F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 067740
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067743
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 067743
    R1 = F_091EFB();                                             // 067744
    t22 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 067749
    mem[(u16)(SP_entry - 1 - 4)] = R1 + mem[(u16)(SP_entry - 1 - 4)]; // 067749
    mem[(u16)(SP_entry - 1 - 3)] = t22;                          // 06774A
    t26 = mem[(u16)(SP_entry - 1 - 3)] + (mem[(u16)(SP_entry - 1 - 4)] >= 0xFFFF); // 067751
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 4)] + 1; // 067751
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 067752
    R1 = F_08FC29();                                             // 067753
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 067756
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 067757
    t29 = mem[(u16)(SP_entry - 1 + 6)];                          // 06775D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 06775D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 06775E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067761
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 067761
    R1 = F_091EFB();                                             // 067762
    t35 = R2 + mem[(u16)(SP_entry - 1 - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 067767
    mem[(u16)(SP_entry - 1 - 2)] = R1 + mem[(u16)(SP_entry - 1 - 2)]; // 067767
    mem[(u16)(SP_entry - 1 - 1)] = t35;                          // 067768
    t39 = mem[(u16)(SP_entry - 1 - 1)] + (mem[(u16)(SP_entry - 1 - 2)] >= 0xFFFE); // 06776F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 2)] + 2; // 06776F
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t39; // 067770
    R1 = F_08FC17();                                             // 067771
    mem[(u16)(SP_entry - 1)] = R1;                               // 067774
    if ((s16)mem[(u16)(SP_entry - 1 + 7)] >= (s16)mem[(u16)(SP_entry - 1)]) goto L_06777C;     // 067778
    if (!((s16)arg_3 < 0)) goto L_067786;     // 06777B
L_06777C:
    local_8 = 0x12;                                              // 067780
    R1 = F_05D2E5(local_8);                                      // 067781
    R1 = 0;                                                      // 067785
    return;                                                     // 067785
L_067786:
    R1 = 1;                                                      // 067788
    return;                                                     // 067788
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06778B(void)
{
    frame_0 = BP;                                                // 06778B
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 067792
    R1 = F_067652();                                             // 067793
    if (R1 != 0) goto L_06779A;     // 067797
    R1 = 0;                                                      // 067799
    return;                                                     // 067799
L_06779A:
    R1 = 1;                                                      // 06779B
    return;                                                     // 06779B
}

// prologue, 4 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06779C(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06779C
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 0677A3
    R1 = F_067652();                                             // 0677A4
    if (R1 != 0) goto L_0677AB;     // 0677A8
    R1 = 0;                                                      // 0677AA
    return;                                                     // 0677AA
L_0677AB:
    local_2 = arg_0;                                             // 0677AF
    local_1 = arg_1;                                             // 0677B3
    R1 = F_06767B();                                             // 0677B4
    if (R1 != 0) goto L_0677BB;     // 0677B8
    R1 = 0;                                                      // 0677BA
    return;                                                     // 0677BA
L_0677BB:
    R1 = 1;                                                      // 0677BC
    return;                                                     // 0677BC
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0677BD(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 0677BD
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 0677C4
    R1 = F_067652();                                             // 0677C5
    if (R1 != 0) goto L_0677CC;     // 0677C9
    R1 = 0;                                                      // 0677CB
    return;                                                     // 0677CB
L_0677CC:
    local_2 = arg_0;                                             // 0677D0
    local_1 = arg_1;                                             // 0677D4
    R1 = F_06767B();                                             // 0677D5
    if (R1 != 0) goto L_0677DC;     // 0677D9
    R1 = 0;                                                      // 0677DB
    return;                                                     // 0677DB
L_0677DC:
    local_3 = arg_0;                                             // 0677E0
    local_2 = arg_1;                                             // 0677E4
    local_1 = arg_2;                                             // 0677E8
    R1 = F_0676B7();                                             // 0677E9
    if (R1 != 0) goto L_0677F0;     // 0677ED
    R1 = 0;                                                      // 0677EF
    return;                                                     // 0677EF
L_0677F0:
    R1 = 1;                                                      // 0677F1
    return;                                                     // 0677F1
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0677F2(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0677F2
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 0677F9
    R1 = F_067652();                                             // 0677FA
    if (R1 != 0) goto L_067801;     // 0677FE
    R1 = 0;                                                      // 067800
    return;                                                     // 067800
L_067801:
    local_2 = arg_0;                                             // 067805
    local_1 = arg_1;                                             // 067809
    R1 = F_06767B();                                             // 06780A
    if (R1 != 0) goto L_067811;     // 06780E
    R1 = 0;                                                      // 067810
    return;                                                     // 067810
L_067811:
    local_3 = arg_0;                                             // 067815
    local_2 = arg_1;                                             // 067819
    local_1 = arg_2;                                             // 06781D
    R1 = F_0676B7();                                             // 06781E
    if (R1 != 0) goto L_067825;     // 067822
    R1 = 0;                                                      // 067824
    return;                                                     // 067824
L_067825:
    local_4 = arg_0;                                             // 067829
    local_3 = arg_1;                                             // 06782D
    local_2 = arg_2;                                             // 067831
    local_1 = arg_3;                                             // 067835
    R1 = F_067711();                                             // 067836
    if (R1 != 0) goto L_06783D;     // 06783A
    R1 = 0;                                                      // 06783C
    return;                                                     // 06783C
L_06783D:
    R1 = 1;                                                      // 06783E
    return;                                                     // 06783E
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06783F(void)
{
    frame_0 = BP;                                                // 06783F
    R1 = F_0673D2();                                             // 067843
    mem[(u16)(SP_entry - 1 - 0xA)] = R1;                         // 067845
    mem[(u16)(SP_entry - 1 - 9)] = R2;                           // 067846
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06784C
    mem[(u16)(SP_entry - 1 - 0xB)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06784C
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1)] = t2;                  // 06784D
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1)] = 0;               // 067850
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1)] = 3;           // 067850
    R1 = F_091EFB();                                             // 067851
    t9 = R2 + mem[(u16)(SP_entry - 1 - 9)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xA)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xA)]) >= 3); // 067859
    mem[(u16)(SP_entry - 1 - 0xA)] = R1 + mem[(u16)(SP_entry - 1 - 0xA)] - 3; // 067859
    mem[(u16)(SP_entry - 1 - 9)] = t9;                           // 06785A
    t13 = mem[(u16)(SP_entry - 1 - 9)] + (mem[(u16)(SP_entry - 1 - 0xA)] >= 0xFFFF); // 067861
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 0xA)] + 1; // 067861
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4)] = t13; // 067862
    R1 = F_08FC29();                                             // 067863
    mem[(u16)(SP_entry - 1 - 8)] = R1;                           // 067866
    mem[(u16)(SP_entry - 1 - 7)] = R2;                           // 067867
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 06786D
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 06786D
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 06786E
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067871
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 067871
    R1 = F_091EFB();                                             // 067872
    t22 = R2 + mem[(u16)(SP_entry - 1 - 7)] + (((R1 + mem[(u16)(SP_entry - 1 - 8)] >> 16) & 1)); // 067877
    mem[(u16)(SP_entry - 1 - 8)] = R1 + mem[(u16)(SP_entry - 1 - 8)]; // 067877
    mem[(u16)(SP_entry - 1 - 7)] = t22;                          // 067878
    t26 = mem[(u16)(SP_entry - 1 - 7)] + (mem[(u16)(SP_entry - 1 - 8)] >= 0xFFFF); // 06787F
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 8)] + 1; // 06787F
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 067880
    R1 = F_08FC29();                                             // 067881
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 067883
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 067884
    t28 = mem[(u16)(SP_entry - 1 - 7)];                          // 067889
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 8)]; // 067889
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t28; // 06788A
    R1 = F_08FC17();                                             // 06788B
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 06788D
    t30 = mem[(u16)(SP_entry - 1 - 5)];                          // 067893
    g_54CE = mem[(u16)(SP_entry - 1 - 6)];                       // 067893
    g_54CF = t30;                                                // 067894
    t32 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFD); // 06789B
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 3; // 06789B
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t32; // 06789C
    R1 = F_08FC29();                                             // 06789D
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 06789F
    mem[(u16)(SP_entry - 1 - 2)] = R2;                           // 0678A0
    t34 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFE); // 0678A7
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 2; // 0678A7
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t34; // 0678A8
    R1 = F_08FC17();                                             // 0678A9
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 0678AC
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = mem[(u16)(SP_entry - 1 - 1)]; // 0678B0
    t37 = mem[(u16)(SP_entry - 1 - 2)];                          // 0678B5
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 3)]; // 0678B5
    mem[(u16)(SP_entry - 1 + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t37; // 0678B6
    R1 = F_0671A3(local_14, local_13, local_12);                 // 0678B7
    mem[(u16)(SP_entry - 1)] = R1;                               // 0678BA
    if (mem[(u16)(SP_entry - 1)] != 0xFFFF) goto L_0678C3;     // 0678BE
    R1 = 0;                                                      // 0678C2
    R2 = 0;                                                      // 0678C2
    return;                                                     // 0678C2
L_0678C3:
    t41 = local_1;                                               // 0678C8
    local_12 = ((s16)local_1 >> 0xF);                            // 0678C8
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t41;                     // 0678C9
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 0678CC
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 5;               // 0678CC
    R1 = F_091EFB();                                             // 0678CD
    t47 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 0678D2
    local_4 = R1 + local_4;                                      // 0678D2
    local_3 = t47;                                               // 0678D3
    if (g_53FC == 4) goto L_0678E0;     // 0678D9
    if (g_53FC != 5) goto L_0678F2;     // 0678DF
L_0678E0:
    t51 = local_3 + (local_4 >= 0xFFFF);                         // 0678E7
    local_13 = local_4 + 1;                                      // 0678E7
    local_12 = t51;                                              // 0678E8
    R1 = F_08FC17();                                             // 0678E9
    g_5320 = R1 & 0xFF;                                          // 0678F1
L_0678F2:
    R1 = local_4;                                                // 0678F5
    R2 = local_3;                                                // 0678F5
    return;                                                     // 0678F5
}

// call, 26 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0678F6(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0678F6
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0678FC
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0678FD
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 067902
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 5)]; // 067906
    R1 = F_06779C(local_5, local_4);                             // 067907
    if (R1 == 0) goto L_067937;     // 06790B
    local_5 = arg_0;                                             // 067910
    local_4 = arg_1;                                             // 067914
    R1 = F_06783F();                                             // 067915
    local_3 = R1;                                                // 067918
    local_2 = R2;                                                // 067919
    local_1 = local_3;                                           // 06791B
    if (local_2 != 0) goto L_067922;     // 06791E
    if (local_1 == 0) goto L_067937;     // 067921
L_067922:
    t8 = g_54CF;                                                 // 06792A
    local_5 = g_54CE;                                            // 06792A
    local_4 = t8;                                                // 06792B
    R1 = F_0672C5(local_5, local_4);                             // 06792C
    t11 = local_2;                                               // 067932
    local_5 = local_3;                                           // 067932
    local_4 = t11;                                               // 067933
    R1 = F_067578(local_5, local_4);                             // 067934
L_067937:
    R1 = local_3;                                                // 06793A
    R2 = local_2;                                                // 06793A
    return;                                                     // 06793A
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06793B(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06793B
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067941
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067942
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 067947
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 5)]; // 06794B
    R1 = F_06779C(local_5, local_4);                             // 06794C
    if (R1 == 0) goto L_067973;     // 067950
    local_5 = arg_0;                                             // 067955
    local_4 = arg_1;                                             // 067959
    R1 = F_06783F();                                             // 06795A
    local_3 = R1;                                                // 06795D
    local_2 = R2;                                                // 06795E
    local_1 = local_3;                                           // 067960
    if (local_2 != 0) goto L_067967;     // 067963
    if (local_1 == 0) goto L_067973;     // 067966
L_067967:
    g_54D0 = 1;                                                  // 06796B
    t8 = local_2;                                                // 067971
    g_54D1 = local_3;                                            // 067971
    g_54D2 = t8;                                                 // 067972
L_067973:
    return;                                                     // 067974
}

// prologue, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067975(void)
{
    frame_0 = BP;                                                // 067975
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 067978
    if (R1 != 0) goto L_067998;     // 06797B
    if (g_54D0 == 0) goto L_067996;     // 067981
    g_54D0 = 0;                                                  // 067986
    t1 = g_54D2;                                                 // 06798F
    local_2 = g_54D1;                                            // 06798F
    local_1 = t1;                                                // 067990
    R1 = F_067578(local_2, local_1);                             // 067991
    R1 = 1;                                                      // 067995
    return;                                                     // 067995
L_067996:
    R1 = 0;                                                      // 067997
    return;                                                     // 067997
L_067998:
    return;                                                     // 067998
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067999(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 067999
    R1 = F_0673D2();                                             // 06799D
    mem[(u16)(SP_entry - 1 - 0xD)] = R1;                         // 06799F
    mem[(u16)(SP_entry - 1 - 0xC)] = R2;                         // 0679A0
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 0679A6
    mem[(u16)(SP_entry - 1 - 0xE)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 0679A6
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1)] = t2;                  // 0679A7
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1)] = 0;               // 0679AA
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1)] = 3;           // 0679AA
    R1 = F_091EFB();                                             // 0679AB
    t9 = R2 + mem[(u16)(SP_entry - 1 - 0xC)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xD)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xD)]) >= 3); // 0679B3
    mem[(u16)(SP_entry - 1 - 0xD)] = R1 + mem[(u16)(SP_entry - 1 - 0xD)] - 3; // 0679B3
    mem[(u16)(SP_entry - 1 - 0xC)] = t9;                         // 0679B4
    t13 = mem[(u16)(SP_entry - 1 - 0xC)] + (mem[(u16)(SP_entry - 1 - 0xD)] >= 0xFFFF); // 0679BB
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 0xD)] + 1; // 0679BB
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4)] = t13; // 0679BC
    R1 = F_08FC29();                                             // 0679BD
    mem[(u16)(SP_entry - 1 - 0xB)] = R1;                         // 0679C0
    mem[(u16)(SP_entry - 1 - 0xA)] = R2;                         // 0679C1
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 0679C7
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 0679C7
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 0679C8
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0679CB
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 0679CB
    R1 = F_091EFB();                                             // 0679CC
    t22 = R2 + mem[(u16)(SP_entry - 1 - 0xA)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xB)] >> 16) & 1)); // 0679D1
    mem[(u16)(SP_entry - 1 - 0xB)] = R1 + mem[(u16)(SP_entry - 1 - 0xB)]; // 0679D1
    mem[(u16)(SP_entry - 1 - 0xA)] = t22;                        // 0679D2
    t26 = mem[(u16)(SP_entry - 1 - 0xC)];                        // 0679D7
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 0xD)]; // 0679D7
    mem[(u16)(SP_entry - 1 + 0xFFF2 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 0679D8
    R1 = F_08FC17();                                             // 0679D9
    mem[(u16)(SP_entry - 1 - 9)] = R1;                           // 0679DC
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 0679DE
L_0679DF:
    if ((s16)local_9 < (s16)local_10) goto L_0679E5;     // 0679E2
    goto L_067A99;                                         // 0679E3
L_0679E5:
    t28 = local_11 + (local_12 >= 0xFFFF);                       // 0679EC
    local_16 = local_12 + 1;                                     // 0679EC
    local_15 = t28;                                              // 0679ED
    R1 = F_08FC29();                                             // 0679EE
    local_8 = R1;                                                // 0679F1
    local_7 = R2;                                                // 0679F2
    t31 = local_9;                                               // 0679F8
    t32 = ((s16)local_9 >> 0xC) & 0xF | (((s16)local_9 >> 8) & 0xF | (((s16)local_9 >> 4) & 0xF | ((local_9 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0679F8
    local_15 = ((s16)local_9 >> 0xF);                            // 0679F8
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t31;                     // 0679F9
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 0679FC
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0xA;             // 0679FC
    R1 = F_091EFB();                                             // 0679FD
    t37 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 067A02
    local_8 = R1 + local_8;                                      // 067A02
    local_7 = t37;                                               // 067A03
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2)] = arg_0;   // 067A07
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 3)] = arg_1;   // 067A0B
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 4)] = local_9; // 067A0F
    SB = t32;                                                    // 067A10
    R1 = F_0674AC();                                             // 067A10
    local_6 = R1;                                                // 067A12
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2)] = arg_0;   // 067A16
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 3)] = arg_1;   // 067A1A
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 4)] = local_9; // 067A1E
    R1 = F_067511();                                             // 067A1F
    local_5 = R1;                                                // 067A22
    if ((s16)arg_2 >= (s16)local_6) goto L_067A29;     // 067A26
    goto L_067A94;                                         // 067A27
L_067A29:
    if ((s16)arg_2 <= (s16)local_5) goto L_067A2F;     // 067A2C
    goto L_067A94;                                         // 067A2D
L_067A2F:
    t47 = local_7;                                               // 067A34
    g_54CE = local_8;                                            // 067A34
    g_54CF = t47;                                                // 067A35
    t49 = local_7 + (local_8 >= 0xFFFD);                         // 067A3D
    local_16 = local_8 + 3;                                      // 067A3D
    local_15 = t49;                                              // 067A3E
    R1 = F_08FC29();                                             // 067A3F
    local_4 = R1;                                                // 067A41
    local_3 = R2;                                                // 067A42
    t51 = local_7 + (local_8 >= 0xFFFE);                         // 067A49
    local_16 = local_8 + 2;                                      // 067A49
    local_15 = t51;                                              // 067A4A
    R1 = F_08FC17();                                             // 067A4B
    local_2 = R1;                                                // 067A4E
    local_17 = local_2;                                          // 067A52
    t54 = local_3;                                               // 067A57
    local_16 = local_4;                                          // 067A57
    local_15 = t54;                                              // 067A58
    R1 = F_0671A3(local_17, local_16, local_15);                 // 067A59
    local_1 = R1;                                                // 067A5C
    if (local_1 == 0xFFFF) goto L_067A94;     // 067A60
    t57 = local_1;                                               // 067A66
    local_15 = ((s16)local_1 >> 0xF);                            // 067A66
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t57;                     // 067A67
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 067A6A
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 5;               // 067A6A
    R1 = F_091EFB();                                             // 067A6B
    t63 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 067A70
    local_4 = R1 + local_4;                                      // 067A70
    local_3 = t63;                                               // 067A71
    if (g_53FC == 4) goto L_067A7E;     // 067A77
    if (g_53FC != 5) goto L_067A90;     // 067A7D
L_067A7E:
    t67 = local_3 + (local_4 >= 0xFFFF);                         // 067A85
    local_16 = local_4 + 1;                                      // 067A85
    local_15 = t67;                                              // 067A86
    R1 = F_08FC17();                                             // 067A87
    g_5320 = R1 & 0xFF;                                          // 067A8F
L_067A90:
    R1 = local_4;                                                // 067A93
    R2 = local_3;                                                // 067A93
    return;                                                     // 067A93
L_067A94:
    local_9 = local_9 + 1;                                       // 067A96
    goto L_0679DF;                                         // 067A97
L_067A99:
    R1 = 0;                                                      // 067A9C
    R2 = 0;                                                      // 067A9C
    return;                                                     // 067A9C
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067A9D(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 067A9D
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067AA3
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067AA4
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 067AA9
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 5)]; // 067AAD
    R1 = F_06779C(local_5, local_4);                             // 067AAE
    if (R1 == 0) goto L_067AE2;     // 067AB2
    local_6 = arg_0;                                             // 067AB7
    local_5 = arg_1;                                             // 067ABB
    local_4 = arg_2;                                             // 067ABF
    R1 = F_067999(local_6, local_5);                             // 067AC0
    local_3 = R1;                                                // 067AC3
    local_2 = R2;                                                // 067AC4
    local_1 = local_3;                                           // 067AC6
    if (local_2 != 0) goto L_067ACD;     // 067AC9
    if (local_1 == 0) goto L_067AE2;     // 067ACC
L_067ACD:
    t9 = g_54CF;                                                 // 067AD5
    local_5 = g_54CE;                                            // 067AD5
    local_4 = t9;                                                // 067AD6
    R1 = F_0672C5(local_5, local_4);                             // 067AD7
    t12 = local_2;                                               // 067ADD
    local_5 = local_3;                                           // 067ADD
    local_4 = t12;                                               // 067ADE
    R1 = F_067578(local_5, local_4);                             // 067ADF
L_067AE2:
    R1 = local_3;                                                // 067AE5
    R2 = local_2;                                                // 067AE5
    return;                                                     // 067AE5
}

// call, 14 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067AE6(u16 arg_0)
{
    frame_0 = BP;                                                // 067AE6
    if (g_4FE1 == 0) goto L_067B03;     // 067AEF
    if (g_4FE1 == 1) goto L_067B09;     // 067AF5
    if (g_4FE1 == 2) goto L_067B0F;     // 067AFB
    if (g_4FE1 == 3) goto L_067B15;     // 067B01
    goto L_067B18;                                         // 067B02
L_067B03:
    local_1 = g_5084;                                            // 067B07
    goto L_067B18;                                         // 067B08
L_067B09:
    local_1 = g_5082;                                            // 067B0D
    goto L_067B18;                                         // 067B0E
L_067B0F:
    local_1 = g_5083;                                            // 067B13
    goto L_067B18;                                         // 067B14
L_067B15:
    local_1 = 0;                                                 // 067B16
    goto L_067B18;                                         // 067B17
L_067B18:
    local_4 = arg_0;                                             // 067B1C
    local_3 = g_4FE1;                                            // 067B23
    local_2 = local_1;                                           // 067B27
    R1 = F_067A9D(local_4, local_3, local_2);                    // 067B28
    return;                                                     // 067B2B
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067B2C(u16 arg_0)
{
    frame_0 = BP;                                                // 067B2C
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 067B32
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067B33
    if (g_4FE1 == 0) goto L_067B4D;     // 067B39
    if (g_4FE1 == 1) goto L_067B53;     // 067B3F
    if (g_4FE1 == 2) goto L_067B59;     // 067B45
    if (g_4FE1 == 3) goto L_067B5F;     // 067B4B
    goto L_067B62;                                         // 067B4C
L_067B4D:
    local_2 = g_5084;                                            // 067B51
    goto L_067B62;                                         // 067B52
L_067B53:
    local_2 = g_5082;                                            // 067B57
    goto L_067B62;                                         // 067B58
L_067B59:
    local_2 = g_5083;                                            // 067B5D
    goto L_067B62;                                         // 067B5E
L_067B5F:
    local_2 = 0;                                                 // 067B60
    goto L_067B62;                                         // 067B61
L_067B62:
    local_6 = arg_0;                                             // 067B66
    local_5 = g_4FE1;                                            // 067B6D
    R1 = F_06779C(local_6, local_5);                             // 067B6E
    if (R1 == 0) goto L_067B9C;     // 067B72
    local_7 = arg_0;                                             // 067B77
    local_6 = g_4FE1;                                            // 067B7E
    local_5 = local_2;                                           // 067B82
    R1 = F_067999(local_7, local_6);                             // 067B83
    local_4 = R1;                                                // 067B86
    local_3 = R2;                                                // 067B87
    local_1 = local_4;                                           // 067B89
    if (local_3 != 0) goto L_067B90;     // 067B8C
    if (local_1 == 0) goto L_067B9C;     // 067B8F
L_067B90:
    g_54D0 = 1;                                                  // 067B94
    t23 = local_3;                                               // 067B9A
    g_54D1 = local_4;                                            // 067B9A
    g_54D2 = t23;                                                // 067B9B
L_067B9C:
    return;                                                     // 067B9D
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_067B9E(void)
{
    frame_0 = BP;                                                // 067B9E
    g_54D0 = 0;                                                  // 067BA5
    g_54D1 = 0;                                                  // 067BAB
    g_54D2 = 0;                                                  // 067BAC
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 067BAD
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 067BAD
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067BAE(void)
{
    frame_0 = BP;                                                // 067BAE
    R1 = F_0673D2();                                             // 067BB2
    mem[(u16)(SP_entry - 1 - 9)] = R1;                           // 067BB4
    mem[(u16)(SP_entry - 1 - 8)] = R2;                           // 067BB5
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 067BBB
    mem[(u16)(SP_entry - 1 - 0xA)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 067BBB
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1)] = t2;                  // 067BBC
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1)] = 0;               // 067BBF
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1)] = 3;           // 067BBF
    R1 = F_091EFB();                                             // 067BC0
    t9 = R2 + mem[(u16)(SP_entry - 1 - 8)] + (((R1 + mem[(u16)(SP_entry - 1 - 9)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 9)]) >= 3); // 067BC8
    mem[(u16)(SP_entry - 1 - 9)] = R1 + mem[(u16)(SP_entry - 1 - 9)] - 3; // 067BC8
    mem[(u16)(SP_entry - 1 - 8)] = t9;                           // 067BC9
    t13 = mem[(u16)(SP_entry - 1 - 8)] + (mem[(u16)(SP_entry - 1 - 9)] >= 0xFFFF); // 067BD0
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 9)] + 1; // 067BD0
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4)] = t13; // 067BD1
    R1 = F_08FC29();                                             // 067BD2
    mem[(u16)(SP_entry - 1 - 7)] = R1;                           // 067BD5
    mem[(u16)(SP_entry - 1 - 6)] = R2;                           // 067BD6
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 067BDC
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 067BDC
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 067BDD
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067BE0
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 067BE0
    R1 = F_091EFB();                                             // 067BE1
    t22 = R2 + mem[(u16)(SP_entry - 1 - 6)] + (((R1 + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)); // 067BE6
    mem[(u16)(SP_entry - 1 - 7)] = R1 + mem[(u16)(SP_entry - 1 - 7)]; // 067BE6
    mem[(u16)(SP_entry - 1 - 6)] = t22;                          // 067BE7
    t26 = mem[(u16)(SP_entry - 1 - 6)] + (mem[(u16)(SP_entry - 1 - 7)] >= 0xFFFF); // 067BEE
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 7)] + 1; // 067BEE
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 067BEF
    R1 = F_08FC29();                                             // 067BF0
    mem[(u16)(SP_entry - 1 - 5)] = R1;                           // 067BF3
    mem[(u16)(SP_entry - 1 - 4)] = R2;                           // 067BF4
    t29 = mem[(u16)(SP_entry - 1 + 6)];                          // 067BFA
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 067BFA
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 067BFB
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067BFE
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 067BFE
    R1 = F_091EFB();                                             // 067BFF
    t35 = R2 + mem[(u16)(SP_entry - 1 - 4)] + (((R1 + mem[(u16)(SP_entry - 1 - 5)] >> 16) & 1)); // 067C04
    mem[(u16)(SP_entry - 1 - 5)] = R1 + mem[(u16)(SP_entry - 1 - 5)]; // 067C04
    mem[(u16)(SP_entry - 1 - 4)] = t35;                          // 067C05
    t39 = mem[(u16)(SP_entry - 1 - 4)];                          // 067C0B
    g_54CE = mem[(u16)(SP_entry - 1 - 5)];                       // 067C0B
    g_54CF = t39;                                                // 067C0C
    t41 = mem[(u16)(SP_entry - 1 - 4)] + (mem[(u16)(SP_entry - 1 - 5)] >= 0xFFFD); // 067C13
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 5)] + 3; // 067C13
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t41; // 067C14
    R1 = F_08FC29();                                             // 067C15
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 067C17
    mem[(u16)(SP_entry - 1 - 2)] = R2;                           // 067C18
    t43 = mem[(u16)(SP_entry - 1 - 4)] + (mem[(u16)(SP_entry - 1 - 5)] >= 0xFFFE); // 067C1F
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 5)] + 2; // 067C1F
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t43; // 067C20
    R1 = F_08FC17();                                             // 067C21
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 067C24
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = mem[(u16)(SP_entry - 1 - 1)]; // 067C28
    t46 = mem[(u16)(SP_entry - 1 - 2)];                          // 067C2D
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 3)]; // 067C2D
    mem[(u16)(SP_entry - 1 + 0xFFF6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t46; // 067C2E
    R1 = F_0671A3(local_13, local_12, local_11);                 // 067C2F
    mem[(u16)(SP_entry - 1)] = R1;                               // 067C32
    if (mem[(u16)(SP_entry - 1)] != 0xFFFF) goto L_067C3B;     // 067C36
    R1 = 0;                                                      // 067C3A
    R2 = 0;                                                      // 067C3A
    return;                                                     // 067C3A
L_067C3B:
    t50 = local_1;                                               // 067C40
    local_11 = ((s16)local_1 >> 0xF);                            // 067C40
    mem[(u16)(SP_entry + 0xFFF5 - 1)] = t50;                     // 067C41
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1)] = 0;                   // 067C44
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1)] = 5;               // 067C44
    R1 = F_091EFB();                                             // 067C45
    t56 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 067C4A
    local_4 = R1 + local_4;                                      // 067C4A
    local_3 = t56;                                               // 067C4B
    if (g_53FC == 4) goto L_067C58;     // 067C51
    if (g_53FC != 5) goto L_067C6A;     // 067C57
L_067C58:
    t60 = local_3 + (local_4 >= 0xFFFF);                         // 067C5F
    local_12 = local_4 + 1;                                      // 067C5F
    local_11 = t60;                                              // 067C60
    R1 = F_08FC17();                                             // 067C61
    g_5320 = R1 & 0xFF;                                          // 067C69
L_067C6A:
    R1 = local_4;                                                // 067C6D
    R2 = local_3;                                                // 067C6D
    return;                                                     // 067C6D
}

// call, 50 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067C6E(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 067C6E
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067C74
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067C75
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 067C7A
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 5)]; // 067C7E
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 6)]; // 067C82
    R1 = F_0677BD(local_6, local_5, local_4);                    // 067C83
    if (R1 == 0) goto L_067CB7;     // 067C87
    local_6 = arg_0;                                             // 067C8C
    local_5 = arg_1;                                             // 067C90
    local_4 = arg_2;                                             // 067C94
    R1 = F_067BAE();                                             // 067C95
    local_3 = R1;                                                // 067C98
    local_2 = R2;                                                // 067C99
    local_1 = local_3;                                           // 067C9B
    if (local_2 != 0) goto L_067CA2;     // 067C9E
    if (local_1 == 0) goto L_067CB7;     // 067CA1
L_067CA2:
    t10 = g_54CF;                                                // 067CAA
    local_5 = g_54CE;                                            // 067CAA
    local_4 = t10;                                               // 067CAB
    R1 = F_0672C5(local_5, local_4);                             // 067CAC
    t13 = local_2;                                               // 067CB2
    local_5 = local_3;                                           // 067CB2
    local_4 = t13;                                               // 067CB3
    R1 = F_067578(local_5, local_4);                             // 067CB4
L_067CB7:
    R1 = local_3;                                                // 067CBA
    R2 = local_2;                                                // 067CBA
    return;                                                     // 067CBA
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067CBB(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 067CBB
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067CC1
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067CC2
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 067CC7
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 5)]; // 067CCB
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 6)]; // 067CCF
    R1 = F_0677BD(local_6, local_5, local_4);                    // 067CD0
    if (R1 == 0) goto L_067CFB;     // 067CD4
    local_6 = arg_0;                                             // 067CD9
    local_5 = arg_1;                                             // 067CDD
    local_4 = arg_2;                                             // 067CE1
    R1 = F_067BAE();                                             // 067CE2
    local_3 = R1;                                                // 067CE5
    local_2 = R2;                                                // 067CE6
    local_1 = local_3;                                           // 067CE8
    if (local_2 != 0) goto L_067CEF;     // 067CEB
    if (local_1 == 0) goto L_067CFB;     // 067CEE
L_067CEF:
    g_54D0 = 1;                                                  // 067CF3
    t10 = local_2;                                               // 067CF9
    g_54D1 = local_3;                                            // 067CF9
    g_54D2 = t10;                                                // 067CFA
L_067CFB:
    return;                                                     // 067CFC
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067CFD(void)
{
    frame_0 = BP;                                                // 067CFD
    R1 = F_0673D2();                                             // 067D01
    mem[(u16)(SP_entry - 1 - 0xC)] = R1;                         // 067D03
    mem[(u16)(SP_entry - 1 - 0xB)] = R2;                         // 067D04
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 067D0A
    mem[(u16)(SP_entry - 1 - 0xD)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 067D0A
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1)] = t2;                  // 067D0B
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1)] = 0;               // 067D0E
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1)] = 3;           // 067D0E
    R1 = F_091EFB();                                             // 067D0F
    t9 = R2 + mem[(u16)(SP_entry - 1 - 0xB)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xC)] >> 16) & 1)) + 0xFFFF + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xC)]) >= 3); // 067D17
    mem[(u16)(SP_entry - 1 - 0xC)] = R1 + mem[(u16)(SP_entry - 1 - 0xC)] - 3; // 067D17
    mem[(u16)(SP_entry - 1 - 0xB)] = t9;                         // 067D18
    t13 = mem[(u16)(SP_entry - 1 - 0xB)] + (mem[(u16)(SP_entry - 1 - 0xC)] >= 0xFFFF); // 067D1F
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 0xC)] + 1; // 067D1F
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4)] = t13; // 067D20
    R1 = F_08FC29();                                             // 067D21
    mem[(u16)(SP_entry - 1 - 0xA)] = R1;                         // 067D24
    mem[(u16)(SP_entry - 1 - 9)] = R2;                           // 067D25
    t16 = mem[(u16)(SP_entry - 1 + 5)];                          // 067D2B
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 5)] >> 0xF); // 067D2B
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 067D2C
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067D2F
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 3; // 067D2F
    R1 = F_091EFB();                                             // 067D30
    t22 = R2 + mem[(u16)(SP_entry - 1 - 9)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xA)] >> 16) & 1)); // 067D35
    mem[(u16)(SP_entry - 1 - 0xA)] = R1 + mem[(u16)(SP_entry - 1 - 0xA)]; // 067D35
    mem[(u16)(SP_entry - 1 - 9)] = t22;                          // 067D36
    t26 = mem[(u16)(SP_entry - 1 - 9)] + (mem[(u16)(SP_entry - 1 - 0xA)] >= 0xFFFF); // 067D3D
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 0xA)] + 1; // 067D3D
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t26; // 067D3E
    R1 = F_08FC29();                                             // 067D3F
    mem[(u16)(SP_entry - 1 - 8)] = R1;                           // 067D42
    mem[(u16)(SP_entry - 1 - 7)] = R2;                           // 067D43
    t29 = mem[(u16)(SP_entry - 1 + 6)];                          // 067D49
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 6)] >> 0xF); // 067D49
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 067D4A
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067D4D
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 067D4D
    R1 = F_091EFB();                                             // 067D4E
    t35 = R2 + mem[(u16)(SP_entry - 1 - 7)] + (((R1 + mem[(u16)(SP_entry - 1 - 8)] >> 16) & 1)); // 067D53
    mem[(u16)(SP_entry - 1 - 8)] = R1 + mem[(u16)(SP_entry - 1 - 8)]; // 067D53
    mem[(u16)(SP_entry - 1 - 7)] = t35;                          // 067D54
    t39 = mem[(u16)(SP_entry - 1 - 7)] + (mem[(u16)(SP_entry - 1 - 8)] >= 0xFFFD); // 067D5B
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 8)] + 3; // 067D5B
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = t39; // 067D5C
    R1 = F_08FC29();                                             // 067D5D
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 067D60
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 067D61
    t41 = mem[(u16)(SP_entry - 1 - 7)];                          // 067D67
    g_54CE = mem[(u16)(SP_entry - 1 - 8)];                       // 067D67
    g_54CF = t41;                                                // 067D68
    t44 = mem[(u16)(SP_entry - 1 + 7)];                          // 067D6E
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 7)] >> 0xF); // 067D6E
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t44; // 067D6F
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 067D72
    mem[(u16)(SP_entry - 1 + 0xFFF3 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 5; // 067D72
    R1 = F_091EFB();                                             // 067D73
    t50 = R2 + mem[(u16)(SP_entry - 1 - 5)] + (((R1 + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)); // 067D78
    mem[(u16)(SP_entry - 1 - 6)] = R1 + mem[(u16)(SP_entry - 1 - 6)]; // 067D78
    mem[(u16)(SP_entry - 1 - 5)] = t50;                          // 067D79
    t58 = mem[(((mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFD) & 0x3F) + (mem[(u16)(SP_entry - 1 - 6)] == 0xFFFC) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 6)] + 4)]; // 067D81
    mem[(u16)(SP_entry - 1 - 4)] = mem[((mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 6)] + 3)]; // 067D81
    mem[(u16)(SP_entry - 1 - 3)] = t58;                          // 067D82
    t64 = g_4FDE;                                                // 067D88
    mem[(u16)(SP_entry - 1 - 2)] = g_4FDD;                       // 067D88
    mem[(u16)(SP_entry - 1 - 1)] = t64;                          // 067D89
    t68 = mem[(u16)(SP_entry - 1 - 3)];                          // 067D8D
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 - 4)] & mem[(u16)(SP_entry - 1 - 2)]; // 067D8D
    if ((t68 & mem[(u16)(SP_entry - 1 - 1)]) != 0) goto L_067D9F;     // 067D90
    if (local_1 != 0) goto L_067D9F;     // 067D93
    local_14 = 0x19;                                             // 067D98
    R1 = F_05D2E5(local_14);                                     // 067D99
    R1 = 0;                                                      // 067D9E
    R2 = 0;                                                      // 067D9E
    return;                                                     // 067D9E
L_067D9F:
    if (g_53FC == 4) goto L_067DAB;     // 067DA4
    if (g_53FC != 5) goto L_067DBD;     // 067DAA
L_067DAB:
    t73 = local_6 + (local_7 >= 0xFFFF);                         // 067DB2
    local_15 = local_7 + 1;                                      // 067DB2
    local_14 = t73;                                              // 067DB3
    R1 = F_08FC17();                                             // 067DB4
    g_5320 = R1 & 0xFF;                                          // 067DBC
L_067DBD:
    R1 = local_7;                                                // 067DC0
    R2 = local_6;                                                // 067DC0
    return;                                                     // 067DC0
}

// call, 4 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067DC1(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 067DC1
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067DC7
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067DC8
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 4)]; // 067DCD
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 067DD1
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 6)]; // 067DD5
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 7)]; // 067DD9
    R1 = F_0677F2(local_7, local_6, local_5, local_4);           // 067DDA
    if (R1 == 0) goto L_067E12;     // 067DDE
    local_7 = arg_0;                                             // 067DE3
    local_6 = arg_1;                                             // 067DE7
    local_5 = arg_2;                                             // 067DEB
    local_4 = arg_3;                                             // 067DEF
    R1 = F_067CFD();                                             // 067DF0
    local_3 = R1;                                                // 067DF3
    local_2 = R2;                                                // 067DF4
    local_1 = local_3;                                           // 067DF6
    if (local_2 != 0) goto L_067DFD;     // 067DF9
    if (local_1 == 0) goto L_067E12;     // 067DFC
L_067DFD:
    t12 = g_54CF;                                                // 067E05
    local_5 = g_54CE;                                            // 067E05
    local_4 = t12;                                               // 067E06
    R1 = F_0672C5(local_5, local_4);                             // 067E07
    t15 = local_2;                                               // 067E0D
    local_5 = local_3;                                           // 067E0D
    local_4 = t15;                                               // 067E0E
    R1 = F_067578(local_5, local_4);                             // 067E0F
L_067E12:
    R1 = local_3;                                                // 067E15
    R2 = local_2;                                                // 067E15
    return;                                                     // 067E15
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067E16(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 067E16
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 067E1C
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 067E1D
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 4)]; // 067E22
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 067E26
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 6)]; // 067E2A
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 7)]; // 067E2E
    R1 = F_0677F2(local_7, local_6, local_5, local_4);           // 067E2F
    if (R1 == 0) goto L_067E5E;     // 067E33
    local_7 = arg_0;                                             // 067E38
    local_6 = arg_1;                                             // 067E3C
    local_5 = arg_2;                                             // 067E40
    local_4 = arg_3;                                             // 067E44
    R1 = F_067CFD();                                             // 067E45
    local_3 = R1;                                                // 067E48
    local_2 = R2;                                                // 067E49
    local_1 = local_3;                                           // 067E4B
    if (local_2 != 0) goto L_067E52;     // 067E4E
    if (local_1 == 0) goto L_067E5E;     // 067E51
L_067E52:
    g_54D0 = 1;                                                  // 067E56
    t12 = local_2;                                               // 067E5C
    g_54D1 = local_3;                                            // 067E5C
    g_54D2 = t12;                                                // 067E5D
L_067E5E:
    return;                                                     // 067E5F
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_067E60(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 067E60
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 067E69
    mem[(u16)(SP_entry - 1 - 0xC)] = mem[(u16)(SP_entry - 1 + 4)]; // 067E69
    mem[(u16)(SP_entry - 1 - 0xB)] = t1;                         // 067E6A
    mem[(u16)(SP_entry - 1 - 0xA)] = 0x402;                      // 067E6F
    R1 = F_090F7F(local_13, local_12, local_11);                 // 067E70
    mem[(u16)(SP_entry - 1 - 9)] = R1;                           // 067E73
    if (mem[(u16)(SP_entry - 1 - 9)] == 0xFFFF) goto L_067EAE;     // 067E77
    t3 = arg_1;                                                  // 067E7D
    local_14 = arg_0;                                            // 067E7D
    local_13 = t3;                                               // 067E7E
    local_12 = SP_entry - 9;                                     // 067E84
    local_11 = 0;                                                // 067E85
    R1 = F_08EC8C(local_14, local_13, local_12, local_11);       // 067E86
    t6 = arg_3 << 1 | ((SB << 4 | arg_2 >> 0xC) & 0xF) >> 3;     // 067E8E
    local_4 = arg_2 << 1;                                        // 067E8E
    local_3 = t6;                                                // 067E8F
    t12 = local_7;                                               // 067E92
    local_2 = local_8;                                           // 067E92
    local_1 = t12;                                               // 067E93
    local_15 = local_10;                                         // 067E97
    t16 = local_3;                                               // 067E9C
    local_14 = local_4;                                          // 067E9C
    local_13 = t16;                                              // 067E9D
    t18 = local_1;                                               // 067EA2
    local_12 = local_2;                                          // 067EA2
    local_11 = t18;                                              // 067EA3
    R1 = F_090000(local_15, local_14, local_13, local_12);       // 067EA4
    local_11 = local_10;                                         // 067EAA
    R1 = F_091C93();                                             // 067EAB
L_067EAE:
    return;                                                     // 067EAF
}

// prologue, 5 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067EB0(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 067EB0
    if (mem[(u16)(SP_entry - 1 + 8)] != 0) goto L_067EBD;     // 067EB5
    t3 = arg_1 + (u16)~arg_3 + (arg_0 >= arg_2);                 // 067EBA
    arg_0 = arg_0 - arg_2;                                       // 067EBA
    arg_1 = t3;                                                  // 067EBB
    goto L_067EC3;                                         // 067EBC
L_067EBD:
    t9 = arg_1 + arg_3 + (((arg_0 + arg_2 >> 16) & 1));          // 067EC1
    arg_0 = arg_0 + arg_2;                                       // 067EC1
    arg_1 = t9;                                                  // 067EC2
L_067EC3:
    R1 = arg_0;                                                  // 067EC5
    R2 = arg_1;                                                  // 067EC5
    return;                                                     // 067EC5
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_067EC6(u16 arg_0)
{
    frame_0 = BP;                                                // 067EC6
    R1 = F_0673D2();                                             // 067ECA
    mem[(u16)(SP_entry - 1 - 0x11)] = R1;                        // 067ECC
    mem[(u16)(SP_entry - 1 - 0x10)] = R2;                        // 067ECD
    R1 = F_06743F();                                             // 067ECE
    mem[(u16)(SP_entry - 1 - 0xF)] = R1;                         // 067ED0
    mem[(u16)(SP_entry - 1 - 0xE)] = R2;                         // 067ED1
    t1 = mem[(u16)(SP_entry - 1 - 0xE)];                         // 067ED7
    mem[(u16)(SP_entry - 1 - 0x13)] = mem[(u16)(SP_entry - 1 - 0xF)]; // 067ED7
    mem[(u16)(SP_entry - 1 - 0x12)] = t1;                        // 067ED8
    R1 = F_08FC17();                                             // 067ED9
    mem[(u16)(SP_entry - 1 - 0xD)] = R1;                         // 067EDC
    t4 = mem[(u16)(SP_entry - 1 - 0x10)];                        // 067EDF
    mem[(u16)(SP_entry - 1 - 0xC)] = mem[(u16)(SP_entry - 1 - 0x11)]; // 067EDF
    mem[(u16)(SP_entry - 1 - 0xB)] = t4;                         // 067EE0
    mem[(u16)(SP_entry - 1 - 0xA)] = 0;                          // 067EE2
L_067EE3:
    if ((s16)local_11 < (s16)local_14) goto L_067EE9;     // 067EE6
    goto L_06803A;                                         // 067EE7
L_067EE9:
    t8 = local_11;                                               // 067EEE
    local_19 = ((s16)local_11 >> 0xF);                           // 067EEE
    mem[(u16)(SP_entry + 0xFFED - 1)] = t8;                      // 067EEF
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 067EF2
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 3;               // 067EF2
    R1 = F_091EFB();                                             // 067EF3
    t14 = R2 + local_17 + (((R1 + local_18 >> 16) & 1));         // 067EF8
    local_13 = R1 + local_18;                                    // 067EF8
    local_12 = t14;                                              // 067EF9
    t18 = local_12;                                              // 067EFE
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 3)] = local_13; // 067EFE
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 4)] = t18;     // 067EFF
    R1 = F_08FC17();                                             // 067F00
    local_10 = R1;                                               // 067F03
    local_9 = 0;                                                 // 067F05
L_067F06:
    if ((s16)local_9 < (s16)local_10) goto L_067F0C;     // 067F09
    goto L_068001;                                         // 067F0A
L_067F0C:
    t20 = local_12 + (local_13 >= 0xFFFF);                       // 067F13
    local_20 = local_13 + 1;                                     // 067F13
    local_19 = t20;                                              // 067F14
    R1 = F_08FC29();                                             // 067F15
    local_8 = R1;                                                // 067F18
    local_7 = R2;                                                // 067F19
    t23 = local_9;                                               // 067F1F
    local_19 = ((s16)local_9 >> 0xF);                            // 067F1F
    mem[(u16)(SP_entry + 0xFFED - 1)] = t23;                     // 067F20
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 067F23
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 3;               // 067F23
    R1 = F_091EFB();                                             // 067F24
    t29 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 067F29
    local_8 = R1 + local_8;                                      // 067F29
    local_7 = t29;                                               // 067F2A
    if (arg_0 != 1) goto L_067F44;     // 067F2D
    t33 = local_7;                                               // 067F33
    local_23 = local_8;                                          // 067F33
    local_22 = t33;                                              // 067F34
    t35 = local_15;                                              // 067F39
    local_21 = local_16;                                         // 067F39
    local_20 = t35;                                              // 067F3A
    local_19 = 1;                                                // 067F3E
    R1 = F_067EB0(local_23, local_22, local_21, local_20);       // 067F3F
    local_8 = R1;                                                // 067F42
    local_7 = R2;                                                // 067F43
L_067F44:
    t37 = local_7;                                               // 067F49
    local_20 = local_8;                                          // 067F49
    local_19 = t37;                                              // 067F4A
    R1 = F_08FC17();                                             // 067F4B
    local_6 = R1;                                                // 067F4E
    local_5 = 0;                                                 // 067F50
L_067F51:
    if ((s16)local_5 < (s16)local_6) goto L_067F57;     // 067F54
    goto L_067FC8;                                         // 067F55
L_067F57:
    t39 = local_7 + (local_8 >= 0xFFFF);                         // 067F5E
    local_20 = local_8 + 1;                                      // 067F5E
    local_19 = t39;                                              // 067F5F
    R1 = F_08FC29();                                             // 067F60
    local_4 = R1;                                                // 067F63
    local_3 = R2;                                                // 067F64
    t42 = local_5;                                               // 067F6A
    local_19 = ((s16)local_5 >> 0xF);                            // 067F6A
    mem[(u16)(SP_entry + 0xFFED - 1)] = t42;                     // 067F6B
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 067F6E
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 0xA;             // 067F6E
    R1 = F_091EFB();                                             // 067F6F
    t48 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 067F74
    local_4 = R1 + local_4;                                      // 067F74
    local_3 = t48;                                               // 067F75
    if (arg_0 != 1) goto L_067F8F;     // 067F78
    t52 = local_3;                                               // 067F7E
    local_23 = local_4;                                          // 067F7E
    local_22 = t52;                                              // 067F7F
    t54 = local_15;                                              // 067F84
    local_21 = local_16;                                         // 067F84
    local_20 = t54;                                              // 067F85
    local_19 = 1;                                                // 067F89
    R1 = F_067EB0(local_23, local_22, local_21, local_20);       // 067F8A
    local_4 = R1;                                                // 067F8D
    local_3 = R2;                                                // 067F8E
L_067F8F:
    t56 = local_3 + (local_4 >= 0xFFFD);                         // 067F96
    local_20 = local_4 + 3;                                      // 067F96
    local_19 = t56;                                              // 067F97
    R1 = F_08FC29();                                             // 067F98
    local_2 = R1;                                                // 067F9B
    local_1 = R2;                                                // 067F9C
    t58 = local_1;                                               // 067FA1
    local_23 = local_2;                                          // 067FA1
    local_22 = t58;                                              // 067FA2
    t60 = local_15;                                              // 067FA7
    local_21 = local_16;                                         // 067FA7
    local_20 = t60;                                              // 067FA8
    local_19 = arg_0;                                            // 067FAC
    R1 = F_067EB0(local_23, local_22, local_21, local_20);       // 067FAD
    local_2 = R1;                                                // 067FB0
    local_1 = R2;                                                // 067FB1
    t63 = local_3 + (local_4 >= 0xFFFD);                         // 067FB8
    local_22 = local_4 + 3;                                      // 067FB8
    local_21 = t63;                                              // 067FB9
    t65 = local_1;                                               // 067FBE
    local_20 = local_2;                                          // 067FBE
    local_19 = t65;                                              // 067FBF
    R1 = F_08FC64();  /* register inputs: R1 */                  // 067FC0
    local_5 = local_5 + 1;                                       // 067FC5
    goto L_067F51;                                         // 067FC6
L_067FC8:
    t72 = local_7 + (local_8 >= 0xFFFF);                         // 067FCF
    local_20 = local_8 + 1;                                      // 067FCF
    local_19 = t72;                                              // 067FD0
    R1 = F_08FC29();                                             // 067FD1
    local_2 = R1;                                                // 067FD4
    local_1 = R2;                                                // 067FD5
    t74 = local_1;                                               // 067FDA
    local_23 = local_2;                                          // 067FDA
    local_22 = t74;                                              // 067FDB
    t76 = local_15;                                              // 067FE0
    local_21 = local_16;                                         // 067FE0
    local_20 = t76;                                              // 067FE1
    local_19 = arg_0;                                            // 067FE5
    R1 = F_067EB0(local_23, local_22, local_21, local_20);       // 067FE6
    local_2 = R1;                                                // 067FE9
    local_1 = R2;                                                // 067FEA
    t79 = local_7 + (local_8 >= 0xFFFF);                         // 067FF1
    local_22 = local_8 + 1;                                      // 067FF1
    local_21 = t79;                                              // 067FF2
    t81 = local_1;                                               // 067FF7
    local_20 = local_2;                                          // 067FF7
    local_19 = t81;                                              // 067FF8
    R1 = F_08FC64();  /* register inputs: R1 */                  // 067FF9
    local_9 = local_9 + 1;                                       // 067FFE
    goto L_067F06;                                         // 067FFF
L_068001:
    t88 = local_12 + (local_13 >= 0xFFFF);                       // 068008
    local_20 = local_13 + 1;                                     // 068008
    local_19 = t88;                                              // 068009
    R1 = F_08FC29();                                             // 06800A
    local_2 = R1;                                                // 06800D
    local_1 = R2;                                                // 06800E
    t90 = local_1;                                               // 068013
    local_23 = local_2;                                          // 068013
    local_22 = t90;                                              // 068014
    t92 = local_15;                                              // 068019
    local_21 = local_16;                                         // 068019
    local_20 = t92;                                              // 06801A
    local_19 = arg_0;                                            // 06801E
    R1 = F_067EB0(local_23, local_22, local_21, local_20);       // 06801F
    local_2 = R1;                                                // 068022
    local_1 = R2;                                                // 068023
    t95 = local_12 + (local_13 >= 0xFFFF);                       // 06802A
    local_22 = local_13 + 1;                                     // 06802A
    local_21 = t95;                                              // 06802B
    t97 = local_1;                                               // 068030
    local_20 = local_2;                                          // 068030
    local_19 = t97;                                              // 068031
    R1 = F_08FC64();  /* register inputs: R1 */                  // 068032
    local_11 = local_11 + 1;                                     // 068037
    goto L_067EE3;                                         // 068038
L_06803A:
    return;                                                     // 06803B
}

// prologue, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06803C(void)
{
    frame_0 = BP;                                                // 06803C
    R1 = F_08FE0B();  /* register inputs: R2 */                  // 06803F
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 068046
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 068046
    mem[(u16)(SP_entry - 1 - 2)] = t1;                           // 068047
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 06804C
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 6)]; // 06804C
    mem[(u16)(SP_entry - 1)] = t3;                               // 06804D
    R1 = F_067E60(local_4, local_3, local_2, local_1);           // 06804E
    mem[(u16)(SP_entry - 1)] = 1;                                // 068054
    R1 = F_067EC6(local_1);                                      // 068055
    R1 = F_08FE10();  /* register inputs: R2 */                  // 068058
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06805A
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06805A
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06805B(void)
{
    frame_0 = BP;                                                // 06805B
    g_54D4 = mem[(u16)(SP_entry - 1 + 4)];                       // 068063
    if (mem[(u16)(SP_entry - 1 + 4)] <= 0xDF5) goto L_068094;     // 068067
    if (g_54D5 == 0xDF6) goto L_068092;     // 06806E
    local_3 = 0;                                                 // 068073
    R1 = F_06FD32(local_3);                                      // 068074
    F_06F90A();                                                  // 068077
    local_6 = 0;                                                 // 06807D
    local_5 = 0;                                                 // 068081
    local_4 = 0xC78A;                                            // 068087
    local_3 = 9;                                                 // 068088
    R1 = F_06FCA5(local_6, local_5, local_4, local_3);           // 068089
    g_54D5 = 0xDF6;                                              // 068091
L_068092:
    goto L_068143;                                         // 068092
L_068094:
    if (arg_0 > 0x745) goto L_06809A;     // 068097
    goto L_0680EA;                                         // 068098
L_06809A:
    if (g_54D5 != 0x746) goto L_0680A3;     // 0680A0
    goto L_0680E8;                                         // 0680A1
L_0680A3:
    if (g_5A6E != 0) goto L_0680E8;     // 0680A8
    local_3 = 0;                                                 // 0680AD
    R1 = F_06FD32(local_3);                                      // 0680AE
    F_06F90A();                                                  // 0680B1
    local_6 = 0;                                                 // 0680B7
    local_5 = 0;                                                 // 0680BB
    local_2 = 0x7766;                                            // 0680BE
    local_1 = 9;                                                 // 0680C0
    t4 = g_4FDF + 2;                                             // 0680CA
    t6 = ((s16)((u16)(g_4FDF + 2)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 2)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 2)) >> 4) & 0xF | ((g_4FDF + 2 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0680CA
    local_7 = ((s16)((u16)(g_4FDF + 2)) >> 0xF);                 // 0680CA
    mem[(u16)(SP_entry + 0xFFF9 - 1)] = t4;                      // 0680CB
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1)] = 0;                   // 0680CE
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1)] = 0x1A;            // 0680CE
    R1 = F_091EFB();                                             // 0680CF
    t12 = mem[(((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFA) & 0x3F) + (R1 + local_2 == 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 7)]; // 0680DD
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1 - 1 + 7)] = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFFA) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 6)]; // 0680DD
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1 - 1 + 8)] = t12;     // 0680DE
    SB = t6;                                                     // 0680DF
    R1 = F_06FCA5(local_6, local_5, local_4, local_3);           // 0680DF
    g_54D5 = 0x746;                                              // 0680E7
L_0680E8:
    goto L_068143;                                         // 0680E8
L_0680EA:
    if (arg_0 <= 0x545) goto L_068119;     // 0680ED
    if (g_54D5 == 0x546) goto L_068118;     // 0680F4
    local_3 = 0;                                                 // 0680F9
    R1 = F_06FD32(local_3);                                      // 0680FA
    F_06F90A();                                                  // 0680FD
    local_6 = 0;                                                 // 068103
    local_5 = 0;                                                 // 068107
    local_4 = 0xC79F;                                            // 06810D
    local_3 = 9;                                                 // 06810E
    R1 = F_06FCA5(local_6, local_5, local_4, local_3);           // 06810F
    g_54D5 = 0x546;                                              // 068117
L_068118:
    goto L_068143;                                         // 068118
L_068119:
    if (g_54D5 == 0) goto L_068143;     // 06811E
    local_3 = 0;                                                 // 068123
    R1 = F_06FD32(local_3);                                      // 068124
    F_06F90A();                                                  // 068127
    local_6 = 0;                                                 // 06812D
    local_5 = 0;                                                 // 068131
    t15 = mem[0x0977A1];                                         // 068139
    local_4 = mem[0x0977A0];                                     // 068139
    local_3 = t15;                                               // 06813A
    R1 = F_06FCA5(local_6, local_5, local_4, local_3);           // 06813B
    g_54D5 = 0;                                                  // 068142
L_068143:
    R1 = 1;                                                      // 068145
    return;                                                     // 068145
}

// prologue, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_068146(void)
{
    frame_0 = BP;                                                // 068146
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 06814D
    R1 = F_06805B();                                             // 06814E
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 068153
    R1 = F_066134(local_1);                                      // 068154
    g_54D6 = R1;                                                 // 06815A
    F_06225C();                                                  // 06815B
    g_4F7B = 0;                                                  // 068161
    mem[(u16)(SP_entry - 1)] = 0;                                // 068166
    R1 = F_06FD70();                                             // 068167
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 06816C
    R1 = F_08659E();                                             // 06816D
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 068172
    mem[(u16)(SP_entry - 1)] = R2;                               // 068173
    R1 = F_06F99C();                                             // 068174
    t3 = mem[(u16)(SP_entry - 1 + 2)];                           // 068177
    goto *(((t3 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 068177
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_068190(void)
{
    frame_0 = BP;                                                // 068190
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 068196
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 068197
    mem[(u16)(SP_entry - 1)] = g_4FDF;                           // 06819C
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1)];     // 0681A1
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 0681A5
    R1 = F_0762DB();                                             // 0681A6
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0681A9
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0681AA
    t6 = mem[(u16)(SP_entry - 1 + 2)];                           // 0681AE
    goto *(((t6 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0681AE
}

// prologue, 0 caller(s); register inputs: -; may write: R1
void F_0690C2(void)
{
    frame_0 = BP;                                                // 0690C2
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690C6
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690C6
}

// prologue, 0 caller(s); register inputs: -; may write: R1
void F_0690C7(void)
{
    frame_0 = BP;                                                // 0690C7
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690CB
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690CB
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4 R8 R9
void F_0690CC(void)
{
    frame_0 = BP;                                                // 0690CC
    mem[(u16)(SP_entry - 1)] = 0x1A;                             // 0690D3
    R1 = F_05E789();                                             // 0690D4
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690D7
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690D7
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_0690D8(void)
{
    frame_0 = BP;                                                // 0690D8
    g_0C5B = 1;                                                  // 0690DF
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690E0
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690E0
}

// prologue, 7 caller(s); register inputs: -; may write: R1
void F_0690E1(void)
{
    frame_0 = BP;                                                // 0690E1
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690E5
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690E5
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_0690E6(void)
{
    frame_0 = BP;                                                // 0690E6
    P_TimerD_Preload = 0xD000;                                   // 0690EF
    P_TimerD_Ctrl = 0xE064;                                      // 0690F6
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0690F7
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0690F7
}

// prologue, 9 caller(s); register inputs: -; may write: R1
void F_069115(void)
{
    frame_0 = BP;                                                // 069115
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 069119
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 069119
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06911B(void)
{
    frame_0 = BP;                                                // 06911B
    R1 = F_0731B3();                                             // 06911F
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 069121
    mem[(u16)(SP_entry - 1)] = R2;                               // 069122
    t2 = mem[(((g_0C53 + (g_0C52 >= 0xFFFE) & 0x3F) + (g_0C52 == 0xFFFD) & 0x3F) << 0x10) + (u16)(g_0C52 + 3)]; // 069130
    mem[(u16)(SP_entry - 1 - 6)] = mem[((g_0C53 + (g_0C52 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(g_0C52 + 2)]; // 069130
    mem[(u16)(SP_entry - 1 - 5)] = t2;                           // 069131
    mem[(u16)(SP_entry - 1 - 4)] = 1;                            // 069135
    t5 = mem[(u16)(SP_entry - 1)];                               // 06913A
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 - 1)]; // 06913A
    mem[(u16)(SP_entry - 1 - 2)] = t5;                           // 06913B
    R1 = F_05405E();                                             // 06913C
    t6 = mem[(u16)(SP_entry - 1 + 2)];                           // 06913F
    goto *(((t6 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06913F
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069140(void)
{
    frame_0 = BP;                                                // 069140
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 069145
L_069146:
    if ((s16)local_9 <= (s16)0xD) goto L_06914B;     // 069148
    goto L_0691BA;                                         // 069149
L_06914B:
    local_6 = 0xAAA1;                                            // 06914E
    local_5 = 9;                                                 // 069150
    t2 = local_9;                                                // 069156
    local_12 = ((s16)local_9 >> 0xF);                            // 069156
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t2;                      // 069157
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 06915A
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 0x31;            // 06915A
    R1 = F_091EFB();                                             // 06915B
    t6 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));            // 069164
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 069164
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069165
    R1 = F_08FC17();                                             // 069166
    local_8 = R1;                                                // 069168
    local_4 = 0xAAA5;                                            // 06916B
    local_3 = 9;                                                 // 06916D
    t10 = local_9;                                               // 069173
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_9 >> 0xF); // 069173
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4 - 1)] = t10; // 069174
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 069177
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 069177
    R1 = F_091EFB();                                             // 069178
    t14 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 069181
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069181
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t14; // 069182
    R1 = F_08FC17();                                             // 069183
    local_7 = R1;                                                // 069186
    if (local_8 != 2) goto L_0691B5;     // 069189
    if (local_7 != 1) goto L_0691B5;     // 06918C
    local_2 = 0xAAA4;                                            // 069190
    local_1 = 9;                                                 // 069192
    t18 = local_9;                                               // 069198
    local_12 = ((s16)local_9 >> 0xF);                            // 069198
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t18;                     // 069199
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 06919C
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 0x31;            // 06919C
    R1 = F_091EFB();                                             // 06919D
    t22 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 0691A6
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 0691A6
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 6)] = t22;     // 0691A7
    R1 = F_08FC17();                                             // 0691A8
    if (R1 != 3) goto L_0691B5;     // 0691AC
    local_10 = local_9;                                          // 0691B1
    R1 = F_066292(local_10);                                     // 0691B2
L_0691B5:
    local_9 = local_9 + 1;                                       // 0691B7
    goto L_069146;                                         // 0691B8
L_0691BA:
    return;                                                     // 0691BB
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0691BC(void)
{
    frame_0 = BP;                                                // 0691BC
    mem[(u16)(SP_entry - 1 - 0xE)] = 0;                          // 0691C1
L_0691C2:
    if ((s16)local_15 <= (s16)0xD) goto L_0691C7;     // 0691C4
    goto L_06929D;                                         // 0691C5
L_0691C7:
    local_10 = 0xAAA1;                                           // 0691CA
    local_9 = 9;                                                 // 0691CC
    t2 = local_15;                                               // 0691D2
    local_18 = ((s16)local_15 >> 0xF);                           // 0691D2
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t2;                      // 0691D3
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 0691D6
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 0691D6
    R1 = F_091EFB();                                             // 0691D7
    t6 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));           // 0691E0
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 0691E0
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t6;      // 0691E1
    R1 = F_08FC17();                                             // 0691E2
    local_14 = R1;                                               // 0691E4
    local_8 = 0xAAA5;                                            // 0691E7
    local_7 = 9;                                                 // 0691E9
    t10 = local_15;                                              // 0691EF
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4)] = ((s16)local_15 >> 0xF); // 0691EF
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1)] = t10; // 0691F0
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0691F3
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 0691F3
    R1 = F_091EFB();                                             // 0691F4
    t14 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 0691FD
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 0691FD
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t14; // 0691FE
    R1 = F_08FC17();                                             // 0691FF
    local_13 = R1;                                               // 069202
    if (local_14 == 2) goto L_069208;     // 069205
    goto L_069298;                                         // 069206
L_069208:
    if (local_13 == 1) goto L_06920D;     // 06920A
    goto L_069298;                                         // 06920B
L_06920D:
    local_6 = 0xAAA4;                                            // 069210
    local_5 = 9;                                                 // 069212
    t18 = local_15;                                              // 069218
    local_18 = ((s16)local_15 >> 0xF);                           // 069218
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t18;                     // 069219
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 06921C
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 06921C
    R1 = F_091EFB();                                             // 06921D
    t22 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));           // 069226
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 069226
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t22;     // 069227
    R1 = F_08FC17();                                             // 069228
    if (R1 == 2) goto L_069250;     // 06922C
    local_4 = 0xAAA4;                                            // 069230
    local_3 = 9;                                                 // 069232
    t26 = local_15;                                              // 069238
    local_18 = ((s16)local_15 >> 0xF);                           // 069238
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t26;                     // 069239
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 06923C
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 06923C
    R1 = F_091EFB();                                             // 06923D
    t30 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 069246
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069246
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t30;     // 069247
    R1 = F_08FC17();                                             // 069248
    if (R1 == 5) goto L_06924F;     // 06924C
    goto L_069298;                                         // 06924D
L_06924F:
    goto L_069250;                                         // 06924F
L_069250:
    local_2 = 0xAA92;                                            // 069253
    local_1 = 9;                                                 // 069255
    t34 = local_15;                                              // 06925B
    local_20 = ((s16)local_15 >> 0xF);                           // 06925B
    mem[(u16)(SP_entry + 0xFFEC - 1)] = t34;                     // 06925C
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1)] = 0;                   // 06925F
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1)] = 0x31;            // 06925F
    R1 = F_091EFB();                                             // 069260
    t38 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069269
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069269
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 6)] = t38;     // 06926A
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 7)] = 0;       // 06926F
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 8)] = 0x14;    // 069270
    R1 = F_069A3C(local_19, local_18, local_17, local_16);       // 069271
    local_12 = R1;                                               // 069274
    local_11 = R2;                                               // 069275
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 7)] = 0;       // 06927A
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 8)] = 0x14;    // 06927B
    R1 = F_086983(local_17, local_16);                           // 06927C
    if (R1 == 0) goto L_069298;     // 069280
    g_534B = local_15;                                           // 069285
    local_18 = 0;                                                // 06928B
    local_17 = 0x14;                                             // 06928C
    local_16 = 0;                                                // 069290
    R1 = F_066864(local_18, local_17, local_16);                 // 069291
    R1 = F_06652F();                                             // 069294
    return;                                                     // 069297
L_069298:
    local_15 = local_15 + 1;                                     // 06929A
    goto L_0691C2;                                         // 06929B
L_06929D:
    return;                                                     // 06929E
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06929F(u16 arg_0)
{
    frame_0 = BP;                                                // 06929F
    mem[(u16)(SP_entry - 1 - 0xC)] = 0;                          // 0692A4
L_0692A5:
    if ((s16)local_13 <= (s16)0xD) goto L_0692AA;     // 0692A7
    goto L_069363;                                         // 0692A8
L_0692AA:
    local_8 = 0xAAA1;                                            // 0692AD
    local_7 = 9;                                                 // 0692AF
    t2 = local_13;                                               // 0692B5
    local_16 = ((s16)local_13 >> 0xF);                           // 0692B5
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t2;                      // 0692B6
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 0692B9
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x31;            // 0692B9
    R1 = F_091EFB();                                             // 0692BA
    t6 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));            // 0692C3
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 0692C3
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 6)] = t6;      // 0692C4
    R1 = F_08FC17();                                             // 0692C5
    local_12 = R1;                                               // 0692C7
    local_6 = 0xAAA5;                                            // 0692CA
    local_5 = 9;                                                 // 0692CC
    t10 = local_13;                                              // 0692D2
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_13 >> 0xF); // 0692D2
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1)] = t10; // 0692D3
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0692D6
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 0692D6
    R1 = F_091EFB();                                             // 0692D7
    t14 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));           // 0692E0
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 0692E0
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t14; // 0692E1
    R1 = F_08FC17();                                             // 0692E2
    local_11 = R1;                                               // 0692E5
    if (local_12 == 2) goto L_0692EB;     // 0692E8
    goto L_06935E;                                         // 0692E9
L_0692EB:
    if (local_11 == 1) goto L_0692F0;     // 0692ED
    goto L_06935E;                                         // 0692EE
L_0692F0:
    local_4 = 0xAAA4;                                            // 0692F3
    local_3 = 9;                                                 // 0692F5
    t18 = local_13;                                              // 0692FB
    local_16 = ((s16)local_13 >> 0xF);                           // 0692FB
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t18;                     // 0692FC
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 0692FF
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x31;            // 0692FF
    R1 = F_091EFB();                                             // 069300
    t22 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 069309
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069309
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 6)] = t22;     // 06930A
    R1 = F_08FC17();                                             // 06930B
    if (R1 == 5) goto L_069312;     // 06930F
    goto L_06935E;                                         // 069310
L_069312:
    local_2 = 0xAA92;                                            // 069315
    local_1 = 9;                                                 // 069317
    t26 = local_13;                                              // 06931D
    local_18 = ((s16)local_13 >> 0xF);                           // 06931D
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t26;                     // 06931E
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 069321
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 069321
    R1 = F_091EFB();                                             // 069322
    t30 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 06932B
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 06932B
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t30;     // 06932C
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 7)] = 0;       // 069331
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 8)] = 0x14;    // 069332
    R1 = F_069A3C(local_17, local_16, local_15, local_14);       // 069333
    local_10 = R1;                                               // 069336
    local_9 = R2;                                                // 069337
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 7)] = 0;       // 06933C
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 8)] = 0x14;    // 06933D
    R1 = F_086983(local_15, local_14);                           // 06933E
    if (R1 == 0) goto L_06935E;     // 069342
    g_534B = local_13;                                           // 069347
    local_17 = 0;                                                // 06934D
    local_16 = 0x14;                                             // 06934E
    local_15 = 0;                                                // 069352
    local_14 = arg_0;                                            // 069356
    R1 = F_0668B4(local_17, local_16, local_15, local_14);       // 069357
    R1 = F_06652F();                                             // 06935A
    return;                                                     // 06935D
L_06935E:
    local_13 = local_13 + 1;                                     // 069360
    goto L_0692A5;                                         // 069361
L_069363:
    return;                                                     // 069364
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069365(void)
{
    frame_0 = BP;                                                // 069365
    mem[(u16)(SP_entry - 1 - 0x2A)] = 0;                         // 06936A
L_06936B:
    if ((s16)local_43 <= (s16)0xD) goto L_069370;     // 06936D
    goto L_06956F;                                         // 06936E
L_069370:
    local_22 = 0xAA75;                                           // 069372
    local_21 = 9;                                                // 069374
    t2 = local_43;                                               // 06937A
    local_44 = ((s16)local_43 >> 0xF);                           // 06937A
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t2;                      // 06937B
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 06937E
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 06937E
    R1 = F_091EFB();                                             // 06937F
    local_42 = mem[((R2 + local_21 + (((R1 + local_22 >> 16) & 1)) + ((u16)(R1 + local_22) >= 0xFFD4) & 0x3F) << 0x10) + (u16)(R1 + local_22 + 0x2C)]; // 06938A
    t15 = local_43;                                              // 06938D
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4)] = 7;       // 06938D
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1)] = t15; // 06938D
    R1 = F_090396(local_45, local_44);                           // 06938E
    local_41 = R1 + (u16)(R1 << 2) + 1;                          // 069394
    t16 = local_43;                                              // 069397
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2)] = 7; // 069397
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2 - 1)] = t16; // 069397
    R1 = F_090075(local_45, local_44);                           // 069398
    local_40 = R1 + 4;                                           // 06939D
    local_20 = 0xAA75;                                           // 0693A0
    local_19 = 9;                                                // 0693A2
    t19 = local_43;                                              // 0693A8
    t20 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0693A8
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2 - 1 - 1 + 2)] = ((s16)local_43 >> 0xF); // 0693A8
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2 - 1 - 1 + 2 - 1)] = t19; // 0693A9
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2 - 1 - 1 + 2 - 1 - 1)] = 0; // 0693AC
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 + 2 - 1 - 1 + 2 - 1 - 1 - 1)] = 0x31; // 0693AC
    R1 = F_091EFB();                                             // 0693AD
    t23 = (R2 + local_19 + (((R1 + local_20 >> 16) & 1)) + ((u16)(R1 + local_20) >= 0xFFFF) & 0x3F) + (R1 + local_20 == 0xFFFE) & 0x3F; // 0693B8
    t25 = R1 + local_20 + 2;                                     // 0693B8
    local_18 = mem[((R2 + local_19 + (((R1 + local_20 >> 16) & 1)) + ((u16)(R1 + local_20) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_20 + 1)]; // 0693B8
    SB = t20;                                                    // 0693BB
    if (mem[(t23 << 0x10) + t25] != 0x20) goto L_0693C1;     // 0693BB
    if (local_18 != 0) goto L_0693C1;     // 0693BE
    goto L_06942C;                                         // 0693BF
L_0693C1:
    local_17 = 0xAA75;                                           // 0693C3
    local_16 = 9;                                                // 0693C5
    t34 = local_43;                                              // 0693CB
    t35 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0693CB
    local_44 = ((s16)local_43 >> 0xF);                           // 0693CB
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t34;                     // 0693CC
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 0693CF
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 0693CF
    R1 = F_091EFB();                                             // 0693D0
    t38 = (R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + ((u16)(R1 + local_17) >= 0xFFFF) & 0x3F) + (R1 + local_17 == 0xFFFE) & 0x3F; // 0693DB
    t40 = R1 + local_17 + 2;                                     // 0693DB
    local_15 = mem[((R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + ((u16)(R1 + local_17) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_17 + 1)]; // 0693DB
    SB = t35;                                                    // 0693DE
    if (mem[(t38 << 0x10) + t40] != 0x10) goto L_0693E4;     // 0693DE
    if (local_15 != 0) goto L_0693E4;     // 0693E1
    goto L_069477;                                         // 0693E2
L_0693E4:
    local_14 = 0xAA75;                                           // 0693E6
    local_13 = 9;                                                // 0693E8
    t49 = local_43;                                              // 0693EE
    t50 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0693EE
    local_44 = ((s16)local_43 >> 0xF);                           // 0693EE
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t49;                     // 0693EF
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 0693F2
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 0693F2
    R1 = F_091EFB();                                             // 0693F3
    t53 = (R2 + local_13 + (((R1 + local_14 >> 16) & 1)) + ((u16)(R1 + local_14) >= 0xFFFF) & 0x3F) + (R1 + local_14 == 0xFFFE) & 0x3F; // 0693FE
    t55 = R1 + local_14 + 2;                                     // 0693FE
    local_12 = mem[((R2 + local_13 + (((R1 + local_14 >> 16) & 1)) + ((u16)(R1 + local_14) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_14 + 1)]; // 0693FE
    SB = t50;                                                    // 069401
    if (mem[(t53 << 0x10) + t55] != 8) goto L_069407;     // 069401
    if (local_12 != 0) goto L_069407;     // 069404
    goto L_0694C2;                                         // 069405
L_069407:
    local_11 = 0xAA75;                                           // 069409
    local_10 = 9;                                                // 06940B
    t64 = local_43;                                              // 069411
    t65 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069411
    local_44 = ((s16)local_43 >> 0xF);                           // 069411
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t64;                     // 069412
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 069415
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 069415
    R1 = F_091EFB();                                             // 069416
    t68 = (R2 + local_10 + (((R1 + local_11 >> 16) & 1)) + ((u16)(R1 + local_11) >= 0xFFFF) & 0x3F) + (R1 + local_11 == 0xFFFE) & 0x3F; // 069421
    t70 = R1 + local_11 + 2;                                     // 069421
    local_9 = mem[((R2 + local_10 + (((R1 + local_11 >> 16) & 1)) + ((u16)(R1 + local_11) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_11 + 1)]; // 069421
    SB = t65;                                                    // 069424
    if (mem[(t68 << 0x10) + t70] != 1) goto L_06942A;     // 069424
    if (local_9 != 0) goto L_06942A;     // 069427
    goto L_06950D;                                         // 069428
L_06942A:
    goto L_069557;                                         // 06942A
L_06942C:
    local_8 = 0xAA75;                                            // 06942E
    local_7 = 9;                                                 // 069430
    t79 = local_43;                                              // 069436
    t80 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069436
    local_44 = ((s16)local_43 >> 0xF);                           // 069436
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t79;                     // 069437
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 06943A
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 06943A
    R1 = F_091EFB();                                             // 06943B
    SB = t80;                                                    // 069447
    if (mem[((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + ((u16)(R1 + local_8) >= 0xFFD0) & 0x3F) << 0x10) + (u16)(R1 + local_8 + 0x30)] == 0) goto L_06945F;     // 069447
    local_48 = SP_entry - 0x27;                                  // 06944E
    local_47 = 0;                                                // 06944F
    local_46 = 0xAD23;                                           // 069455
    local_45 = 9;                                                // 069456
    local_44 = 3;                                                // 06945A
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 06945B
    goto L_069475;                                         // 06945E
L_06945F:
    local_48 = SP_entry - 0x27;                                  // 069465
    local_47 = 0;                                                // 069466
    local_46 = 0xAD23;                                           // 06946C
    local_45 = 9;                                                // 06946D
    local_44 = local_42;                                         // 069471
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 069472
L_069475:
    goto L_069557;                                         // 069475
L_069477:
    local_6 = 0xAA75;                                            // 069479
    local_5 = 9;                                                 // 06947B
    t85 = local_43;                                              // 069481
    t86 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069481
    local_44 = ((s16)local_43 >> 0xF);                           // 069481
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t85;                     // 069482
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 069485
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 069485
    R1 = F_091EFB();                                             // 069486
    SB = t86;                                                    // 069492
    if (mem[((R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + ((u16)(R1 + local_6) >= 0xFFD0) & 0x3F) << 0x10) + (u16)(R1 + local_6 + 0x30)] == 0) goto L_0694AA;     // 069492
    local_48 = SP_entry - 0x27;                                  // 069499
    local_47 = 0;                                                // 06949A
    local_46 = 0xAD29;                                           // 0694A0
    local_45 = 9;                                                // 0694A1
    local_44 = 3;                                                // 0694A5
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 0694A6
    goto L_0694C0;                                         // 0694A9
L_0694AA:
    local_48 = SP_entry - 0x27;                                  // 0694B0
    local_47 = 0;                                                // 0694B1
    local_46 = 0xAD29;                                           // 0694B7
    local_45 = 9;                                                // 0694B8
    local_44 = local_42;                                         // 0694BC
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 0694BD
L_0694C0:
    goto L_069557;                                         // 0694C0
L_0694C2:
    local_4 = 0xAA75;                                            // 0694C4
    local_3 = 9;                                                 // 0694C6
    t91 = local_43;                                              // 0694CC
    t92 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 0694CC
    local_44 = ((s16)local_43 >> 0xF);                           // 0694CC
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t91;                     // 0694CD
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 0694D0
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 0694D0
    R1 = F_091EFB();                                             // 0694D1
    SB = t92;                                                    // 0694DD
    if (mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD0) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 0x30)] == 0) goto L_0694F5;     // 0694DD
    local_48 = SP_entry - 0x27;                                  // 0694E4
    local_47 = 0;                                                // 0694E5
    local_46 = 0xAD2F;                                           // 0694EB
    local_45 = 9;                                                // 0694EC
    local_44 = 3;                                                // 0694F0
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 0694F1
    goto L_06950B;                                         // 0694F4
L_0694F5:
    local_48 = SP_entry - 0x27;                                  // 0694FB
    local_47 = 0;                                                // 0694FC
    local_46 = 0xAD2F;                                           // 069502
    local_45 = 9;                                                // 069503
    local_44 = local_42;                                         // 069507
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 069508
L_06950B:
    goto L_069557;                                         // 06950B
L_06950D:
    local_2 = 0xAA75;                                            // 06950F
    local_1 = 9;                                                 // 069511
    t97 = local_43;                                              // 069517
    t98 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069517
    local_44 = ((s16)local_43 >> 0xF);                           // 069517
    mem[(u16)(SP_entry + 0xFFD4 - 1)] = t97;                     // 069518
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1)] = 0;                   // 06951B
    mem[(u16)(SP_entry + 0xFFD4 - 1 - 1 - 1)] = 0x31;            // 06951B
    R1 = F_091EFB();                                             // 06951C
    SB = t98;                                                    // 069528
    if (mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFD0) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 0x30)] == 0) goto L_069540;     // 069528
    local_48 = SP_entry - 0x27;                                  // 06952F
    local_47 = 0;                                                // 069530
    local_46 = 0xAD35;                                           // 069536
    local_45 = 9;                                                // 069537
    local_44 = 3;                                                // 06953B
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 06953C
    goto L_069556;                                         // 06953F
L_069540:
    local_48 = SP_entry - 0x27;                                  // 069546
    local_47 = 0;                                                // 069547
    local_46 = 0xAD35;                                           // 06954D
    local_45 = 9;                                                // 06954E
    local_44 = local_42;                                         // 069552
    R1 = F_081380(local_48, local_47, local_46, local_45);       // 069553
L_069556:
    goto L_069557;                                         // 069556
L_069557:
    local_47 = local_41;                                         // 06955B
    local_46 = local_40;                                         // 06955F
    local_45 = SP_entry - 0x27;                                  // 069565
    local_44 = 0;                                                // 069566
    R1 = F_091731(local_47, local_46, local_45, local_44);       // 069567
    local_43 = local_43 + 1;                                     // 06956C
    goto L_06936B;                                         // 06956D
L_06956F:
    return;                                                     // 069570
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069571(void)
{
    frame_0 = BP;                                                // 069571
    mem[(u16)(SP_entry - 1 - 0xB)] = 0;                          // 069576
L_069577:
    if ((s16)local_12 <= (s16)0xD) goto L_06957C;     // 069579
    goto L_06961D;                                         // 06957A
L_06957C:
    local_10 = 0xAAA1;                                           // 06957F
    local_9 = 9;                                                 // 069581
    t2 = local_12;                                               // 069587
    local_16 = ((s16)local_12 >> 0xF);                           // 069587
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t2;                      // 069588
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 06958B
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x31;            // 06958B
    R1 = F_091EFB();                                             // 06958C
    t5 = R1 + local_10;                                          // 069595
    t6 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));           // 069595
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 069595
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069596
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 7)] = 0;       // 06959A
    R1 = t5;                                                     // 06959B
    R1 = F_08FC52();  /* register inputs: R1 */                  // 06959B
    local_8 = 0xAAA5;                                            // 06959F
    local_7 = 9;                                                 // 0695A1
    t10 = local_12;                                              // 0695A7
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_12 >> 0xF); // 0695A7
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1)] = t10; // 0695A8
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0695AB
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 0695AB
    R1 = F_091EFB();                                             // 0695AC
    t13 = R1 + local_8;                                          // 0695B5
    t14 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 0695B5
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 0695B5
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t14; // 0695B6
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 7)] = 0; // 0695BA
    R1 = t13;                                                    // 0695BB
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0695BB
    local_11 = 0;                                                // 0695BF
L_0695C0:
    if ((s16)local_11 > (s16)0xC) goto L_0695F4;     // 0695C2
    t18 = local_11;                                              // 0695C9
    local_6 = ((s16)local_11 >> 0xF);                            // 0695C9
    local_5 = t18;                                               // 0695CA
    local_4 = 0xAA92;                                            // 0695CD
    local_3 = 9;                                                 // 0695CF
    t23 = local_12;                                              // 0695D5
    local_16 = ((s16)local_12 >> 0xF);                           // 0695D5
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t23;                     // 0695D6
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 0695D9
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x31;            // 0695D9
    R1 = F_091EFB();                                             // 0695DA
    t26 = R1 + local_4 + local_5;                                // 0695E7
    t27 = R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + local_6 + ((((u16)(R1 + local_4) + local_5 >> 16) & 1)); // 0695E7
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4 + local_5; // 0695E7
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 6)] = t27;     // 0695E8
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 7)] = 0;       // 0695EC
    R1 = t26;                                                    // 0695ED
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0695ED
    local_11 = local_11 + 1;                                     // 0695F2
    goto L_0695C0;                                         // 0695F3
L_0695F4:
    local_2 = 0xAA9F;                                            // 0695F7
    local_1 = 9;                                                 // 0695F9
    t36 = local_12;                                              // 0695FF
    local_17 = ((s16)local_12 >> 0xF);                           // 0695FF
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t36;                     // 069600
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1)] = 0;                   // 069603
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1)] = 0x31;            // 069603
    R1 = F_091EFB();                                             // 069604
    t39 = R1 + local_2;                                          // 06960D
    t40 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 06960D
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 06960D
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 6)] = t40;     // 06960E
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 7)] = 0;       // 069613
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 8)] = 0;       // 069614
    R1 = t39;                                                    // 069615
    R1 = F_08FC64();  /* register inputs: R1 */                  // 069615
    local_12 = local_12 + 1;                                     // 06961A
    goto L_069577;                                         // 06961B
L_06961D:
    return;                                                     // 06961E
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06961F(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06961F
    mem[(u16)(SP_entry - 1 - 0xB)] = 0xD;                        // 069624
L_069625:
    if (!((s16)local_12 < 0)) goto L_06962A;     // 069627
    goto L_069686;                                         // 069628
L_06962A:
    local_8 = 0xAAA1;                                            // 06962D
    local_7 = 9;                                                 // 06962F
    t2 = local_12;                                               // 069635
    local_15 = ((s16)local_12 >> 0xF);                           // 069635
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t2;                      // 069636
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 069639
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x31;            // 069639
    R1 = F_091EFB();                                             // 06963A
    t6 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));            // 069643
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 069643
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069644
    R1 = F_08FC17();                                             // 069645
    local_11 = R1;                                               // 069648
    if (local_11 != 0) goto L_069681;     // 06964B
    local_6 = 0xAA76;                                            // 06964F
    local_5 = 9;                                                 // 069651
    t10 = local_12;                                              // 069657
    local_15 = ((s16)local_12 >> 0xF);                           // 069657
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t10;                     // 069658
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 06965B
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x31;            // 06965B
    R1 = F_091EFB();                                             // 06965C
    t14 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));           // 069665
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 069665
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t14;     // 069666
    R1 = F_08FC29();                                             // 069667
    local_10 = R1;                                               // 06966A
    local_9 = R2;                                                // 06966B
    local_4 = arg_0;                                             // 06966D
    t20 = arg_1;                                                 // 06966F
    local_3 = arg_1;                                             // 06966F
    local_2 = local_10;                                          // 069671
    t26 = local_9;                                               // 069673
    local_1 = local_9;                                           // 069673
    if (t20 > t26) goto L_069681;     // 069675
    if (local_3 != local_1) goto L_06967E;     // 069679
    if (local_4 > local_2) goto L_069681;     // 06967D
L_06967E:
    R1 = local_12;                                               // 069680
    return;                                                     // 069680
L_069681:
    local_12 = local_12 - 1;                                     // 069683
    goto L_069625;                                         // 069684
L_069686:
    R1 = 0xFFFF;                                                 // 069688
    return;                                                     // 069688
}

// prologue, 11 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069689(void)
{
    frame_0 = BP;                                                // 069689
    mem[(u16)(SP_entry - 1 - 5)] = 0xAD3B;                       // 069692
    mem[(u16)(SP_entry - 1 - 4)] = 9;                            // 069693
    mem[(u16)(SP_entry - 1 - 3)] = 0xAA75;                       // 069699
    mem[(u16)(SP_entry - 1 - 2)] = 9;                            // 06969A
    mem[(u16)(SP_entry - 1 - 1)] = 0x55C;                        // 0696A0
    mem[(u16)(SP_entry - 1)] = 0;                                // 0696A1
    R1 = F_07868E(local_6, local_5, local_4, local_3, local_2, local_1); // 0696A2
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0696A5
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0696A5
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0696FF(void)
{
    frame_0 = BP;                                                // 0696FF
    mem[(u16)(SP_entry - 1 - 2)] = 0xAD3B;                       // 069709
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06970A
    R1 = F_078730();                                             // 06970B
    mem[(u16)(SP_entry - 1)] = R1;                               // 06970E
    if (R2 != 0xFFFF) goto L_069716;     // 069711
    if (local_1 == 0xFFFF) goto L_069729;     // 069715
L_069716:
    local_5 = 0xAD3B;                                            // 06971C
    local_4 = 9;                                                 // 06971D
    local_3 = 0xAA75;                                            // 069723
    local_2 = 9;                                                 // 069724
    R2 = 0xAA75;                                                 // 069725
    R1 = F_0785DE(local_5, local_4, local_3, local_2);  /* register inputs: R2 */ // 069725
    goto L_06972D;                                         // 069728
L_069729:
    R1 = F_069571();                                             // 069729
    R1 = F_069689();                                             // 06972B
L_06972D:
    return;                                                     // 06972E
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06972F(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7, u16 arg_8)
{
    frame_0 = BP;                                                // 06972F
    t2 = mem[(u16)(SP_entry - 1 + 7)];                           // 069735
    mem[(u16)(SP_entry - 1 - 0x1B)] = mem[(u16)(SP_entry - 1 + 6)]; // 069735
    mem[(u16)(SP_entry - 1 - 0x1A)] = t2;                        // 069736
    t5 = mem[(u16)(SP_entry - 1 + 5)];                           // 06973C
    mem[(u16)(SP_entry - 1 - 0x1D)] = mem[(u16)(SP_entry - 1 + 4)]; // 06973C
    mem[(u16)(SP_entry - 1 - 0x1C)] = t5;                        // 06973D
    R1 = F_069924(local_30, local_29);                           // 06973E
    mem[(u16)(SP_entry - 1 - 0x19)] = R1;                        // 069741
    if (mem[(u16)(SP_entry - 1 - 0x19)] != 0xFFFF) goto L_069751;     // 069745
    t7 = arg_7;                                                  // 06974B
    local_30 = arg_6;                                            // 06974B
    local_29 = t7;                                               // 06974C
    R1 = F_06961F(local_30, local_29);                           // 06974D
    local_26 = R1;                                               // 069750
L_069751:
    if (local_26 != 0xFFFF) goto L_069759;     // 069754
    R1 = 0xFFFF;                                                 // 069758
    R2 = 0xFFFF;                                                 // 069758
    return;                                                     // 069758
L_069759:
    local_22 = 0xAAA1;                                           // 06975C
    local_21 = 9;                                                // 06975E
    t11 = local_26;                                              // 069764
    local_32 = ((s16)local_26 >> 0xF);                           // 069764
    mem[(u16)(SP_entry + 0xFFE0 - 1)] = t11;                     // 069765
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1)] = 0;                   // 069768
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1)] = 0x31;            // 069768
    R1 = F_091EFB();                                             // 069769
    t14 = R1 + local_22;                                         // 069772
    t15 = R2 + local_21 + (((R1 + local_22 >> 16) & 1));         // 069772
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_22; // 069772
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 6)] = t15;     // 069773
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 7)] = arg_8;   // 069777
    R1 = t14;                                                    // 069778
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069778
    local_25 = 0;                                                // 06977C
L_06977D:
    if ((s16)local_25 <= (s16)0xC) goto L_069782;     // 06977F
    goto L_0697C4;                                         // 069780
L_069782:
    t20 = arg_1 + (arg_0 >= 0xFFFF);                             // 069788
    t22 = arg_0;                                                 // 069788
    t23 = arg_1;                                                 // 069788
    arg_0 = arg_0 + 1;                                           // 069788
    arg_1 = t20;                                                 // 069789
    local_30 = t22;                                              // 06978D
    local_29 = t23;                                              // 06978E
    R1 = F_08FC17();                                             // 06978F
    local_20 = R1;                                               // 069792
    t28 = local_25;                                              // 069798
    local_19 = ((s16)local_25 >> 0xF);                           // 069798
    local_18 = t28;                                              // 069799
    local_17 = 0xAA92;                                           // 06979C
    local_16 = 9;                                                // 06979E
    t33 = local_26;                                              // 0697A4
    local_32 = ((s16)local_26 >> 0xF);                           // 0697A4
    mem[(u16)(SP_entry + 0xFFE0 - 1)] = t33;                     // 0697A5
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1)] = 0;                   // 0697A8
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1)] = 0x31;            // 0697A8
    R1 = F_091EFB();                                             // 0697A9
    t36 = R1 + local_17 + local_18;                              // 0697B6
    t37 = R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + local_19 + ((((u16)(R1 + local_17) + local_18 >> 16) & 1)); // 0697B6
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_17 + local_18; // 0697B6
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 6)] = t37;     // 0697B7
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 7)] = local_20; // 0697BB
    R1 = t36;                                                    // 0697BC
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0697BC
    local_25 = local_25 + 1;                                     // 0697C1
    goto L_06977D;                                         // 0697C2
L_0697C4:
    local_15 = 0xAA9F;                                           // 0697C7
    local_14 = 9;                                                // 0697C9
    t49 = local_26;                                              // 0697CF
    local_33 = ((s16)local_26 >> 0xF);                           // 0697CF
    mem[(u16)(SP_entry + 0xFFDF - 1)] = t49;                     // 0697D0
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1)] = 0;                   // 0697D3
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1)] = 0x31;            // 0697D3
    R1 = F_091EFB();                                             // 0697D4
    t52 = R1 + local_15;                                         // 0697DD
    t53 = R2 + local_14 + (((R1 + local_15 >> 16) & 1));         // 0697DD
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5)] = R1 + local_15; // 0697DD
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 6)] = t53;     // 0697DE
    t56 = arg_5;                                                 // 0697E3
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 7)] = arg_4;   // 0697E3
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 8)] = t56;     // 0697E4
    R1 = t52;                                                    // 0697E5
    R1 = F_08FC64();  /* register inputs: R1 */                  // 0697E5
    t58 = local_27 + (local_28 >= 0xFFEE);                       // 0697EE
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 7)] = local_28 + 0x12; // 0697EE
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 8)] = t58;     // 0697EF
    R1 = F_08FC17();                                             // 0697F0
    local_13 = R1;                                               // 0697F3
    local_12 = 0xAAA4;                                           // 0697F6
    local_11 = 9;                                                // 0697F8
    t61 = local_26;                                              // 0697FE
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5)] = ((s16)local_26 >> 0xF); // 0697FE
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1)] = t61; // 0697FF
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1)] = 0; // 069802
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1)] = 0x31; // 069802
    R1 = F_091EFB();                                             // 069803
    t64 = R1 + local_12;                                         // 06980C
    t65 = R2 + local_11 + (((R1 + local_12 >> 16) & 1));         // 06980C
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_12; // 06980C
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 6)] = t65; // 06980D
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 7)] = local_13; // 069811
    R1 = t64;                                                    // 069812
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069812
    local_10 = 0xAAA5;                                           // 069816
    local_9 = 9;                                                 // 069818
    t72 = local_26;                                              // 06981E
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_26 >> 0xF); // 06981E
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1)] = t72; // 06981F
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 069822
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 069822
    R1 = F_091EFB();                                             // 069823
    t75 = R1 + local_10;                                         // 06982C
    t76 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));          // 06982C
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 06982C
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 6)] = t76; // 06982D
    mem[(u16)(SP_entry + 0xFFDF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 7)] = 0; // 069831
    R1 = t75;                                                    // 069832
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069832
    local_8 = arg_4;                                             // 069836
    if (arg_5 != 0) goto L_06983F;     // 069839
    if (local_8 != 0) goto L_06983F;     // 06983C
    goto L_0698B0;                                         // 06983D
L_06983F:
    local_7 = 0xAA78;                                            // 069842
    local_6 = 9;                                                 // 069844
    t83 = local_26;                                              // 06984A
    t84 = ((s16)local_26 >> 0xC) & 0xF | (((s16)local_26 >> 8) & 0xF | (((s16)local_26 >> 4) & 0xF | ((local_26 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06984A
    local_35 = ((s16)local_26 >> 0xF);                           // 06984A
    mem[(u16)(SP_entry + 0xFFDD - 1)] = t83;                     // 06984B
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1)] = 0;                   // 06984E
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1)] = 0x31;            // 06984E
    R1 = F_091EFB();                                             // 06984F
    t87 = R2 + local_6 + (((R1 + local_7 >> 16) & 1));           // 069858
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 5)] = R1 + local_7; // 069858
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 6)] = t87;     // 069859
    t90 = arg_3;                                                 // 06985E
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 7)] = arg_2;   // 06985E
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 8)] = t90;     // 06985F
    local_5 = 0xAA75;                                            // 069862
    local_4 = 9;                                                 // 069864
    t93 = local_26;                                              // 06986A
    t94 = ((s16)local_26 >> 0xC) & 0xF | (((s16)local_26 >> 8) & 0xF | (((s16)local_26 >> 4) & 0xF | ((local_26 & 0xF | t84 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06986A
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4)] = ((s16)local_26 >> 0xF); // 06986A
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4 - 1)] = t93; // 06986B
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06986E
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 06986E
    R1 = F_091EFB();                                             // 06986F
    t96 = (R2 + local_4 + (((R1 + local_5 >> 16) & 1)) + ((u16)(R1 + local_5) >= 0xFFFF) & 0x3F) + (R1 + local_5 == 0xFFFE) & 0x3F; // 06987D
    t99 = mem[(((R2 + local_4 + (((R1 + local_5 >> 16) & 1)) + ((u16)(R1 + local_5) >= 0xFFFF) & 0x3F) + (R1 + local_5 == 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_5 + 2)]; // 06987D
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 9)] = mem[((R2 + local_4 + (((R1 + local_5 >> 16) & 1)) + ((u16)(R1 + local_5) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_5 + 1)]; // 06987D
    mem[(u16)(SP_entry + 0xFFDD - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xA)] = t99; // 06987E
    DS = t96;                                                    // 06987F
    SB = t94;                                                    // 06987F
    R1 = F_07868E(local_34, local_33, local_32, local_31, local_30, local_29); // 06987F
    local_24 = R1;                                               // 069882
    local_23 = R2;                                               // 069883
    local_3 = local_24;                                          // 069885
    if (local_23 != 0xFFFF) goto L_0698B0;     // 069889
    if (local_3 != 0xFFFF) goto L_0698B0;     // 06988D
    local_2 = 0xAAA1;                                            // 069891
    local_1 = 9;                                                 // 069893
    t106 = local_26;                                             // 069899
    local_32 = ((s16)local_26 >> 0xF);                           // 069899
    mem[(u16)(SP_entry + 0xFFE0 - 1)] = t106;                    // 06989A
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1)] = 0;                   // 06989D
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1)] = 0x31;            // 06989D
    R1 = F_091EFB();                                             // 06989E
    t109 = R1 + local_2;                                         // 0698A7
    t110 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));          // 0698A7
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 0698A7
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 6)] = t110;    // 0698A8
    mem[(u16)(SP_entry + 0xFFE0 - 1 - 1 - 1 - 1 + 7)] = 0;       // 0698AC
    R1 = t109;                                                   // 0698AD
    R1 = F_08FC52();  /* register inputs: R1 */                  // 0698AD
L_0698B0:
    R1 = F_069689();                                             // 0698B0
    R1 = local_24;                                               // 0698B5
    R2 = local_23;                                               // 0698B5
    return;                                                     // 0698B5
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0698B8(void)
{
    frame_0 = BP;                                                // 0698B8
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0698C0
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 0698C0
    mem[(u16)(SP_entry - 1 - 7)] = t1;                           // 0698C1
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 0698C6
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 6)]; // 0698C6
    mem[(u16)(SP_entry - 1 - 5)] = t3;                           // 0698C7
    t5 = mem[(u16)(SP_entry - 1 + 9)];                           // 0698CC
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 8)]; // 0698CC
    mem[(u16)(SP_entry - 1 - 3)] = t5;                           // 0698CD
    t7 = mem[(u16)(SP_entry - 1 + 9)];                           // 0698D2
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 8)]; // 0698D2
    mem[(u16)(SP_entry - 1 - 1)] = t7;                           // 0698D3
    mem[(u16)(SP_entry - 1)] = 2;                                // 0698D7
    R1 = F_06972F(local_9, local_8, local_7, local_6, local_5, local_4, local_3, local_2, local_1); // 0698D8
    t8 = mem[(u16)(SP_entry - 1 + 2)];                           // 0698DB
    goto *(((t8 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0698DB
}

// prologue, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0698DC(void)
{
    frame_0 = BP;                                                // 0698DC
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0698E4
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 0698E4
    mem[(u16)(SP_entry - 1 - 7)] = t1;                           // 0698E5
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 0698EA
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 6)]; // 0698EA
    mem[(u16)(SP_entry - 1 - 5)] = t3;                           // 0698EB
    t5 = mem[(u16)(SP_entry - 1 + 9)];                           // 0698F0
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 8)]; // 0698F0
    mem[(u16)(SP_entry - 1 - 3)] = t5;                           // 0698F1
    t7 = mem[(u16)(SP_entry - 1 + 0xB)];                         // 0698F6
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 0xA)]; // 0698F6
    mem[(u16)(SP_entry - 1 - 1)] = t7;                           // 0698F7
    mem[(u16)(SP_entry - 1)] = 1;                                // 0698FB
    R1 = F_06972F(local_9, local_8, local_7, local_6, local_5, local_4, local_3, local_2, local_1); // 0698FC
    t8 = mem[(u16)(SP_entry - 1 + 2)];                           // 0698FF
    goto *(((t8 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0698FF
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069900(void)
{
    frame_0 = BP;                                                // 069900
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069908
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 069908
    mem[(u16)(SP_entry - 1 - 7)] = t1;                           // 069909
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 06990E
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 6)]; // 06990E
    mem[(u16)(SP_entry - 1 - 5)] = t3;                           // 06990F
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 069914
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 069915
    t5 = mem[(u16)(SP_entry - 1 + 9)];                           // 06991A
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 8)]; // 06991A
    mem[(u16)(SP_entry - 1 - 1)] = t5;                           // 06991B
    mem[(u16)(SP_entry - 1)] = 1;                                // 06991F
    R1 = F_06972F(local_9, local_8, local_7, local_6, local_5, local_4, local_3, local_2, local_1); // 069920
    t6 = mem[(u16)(SP_entry - 1 + 2)];                           // 069923
    goto *(((t6 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 069923
}

// call, 7 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069924(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 069924
    mem[(u16)(SP_entry - 1 - 0xB)] = 0;                          // 069929
L_06992A:
    if ((s16)local_12 <= (s16)0xD) goto L_06992F;     // 06992C
    goto L_0699AD;                                         // 06992D
L_06992F:
    local_6 = 0xAAA1;                                            // 069932
    local_5 = 9;                                                 // 069934
    t2 = local_12;                                               // 06993A
    local_15 = ((s16)local_12 >> 0xF);                           // 06993A
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t2;                      // 06993B
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 06993E
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x31;            // 06993E
    R1 = F_091EFB();                                             // 06993F
    t6 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));            // 069948
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 069948
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069949
    R1 = F_08FC17();                                             // 06994A
    if (R1 != 0) goto L_069951;     // 06994E
    goto L_0699A8;                                         // 06994F
L_069951:
    t10 = arg_1;                                                 // 069953
    local_11 = arg_0;                                            // 069953
    local_10 = t10;                                              // 069954
    local_9 = 0;                                                 // 069956
L_069957:
    if ((s16)local_9 <= (s16)0xC) goto L_06995C;     // 069959
    goto L_0699A8;                                         // 06995A
L_06995C:
    t14 = local_10 + (local_11 >= 0xFFFF);                       // 069962
    t16 = local_11;                                              // 069962
    t17 = local_10;                                              // 069962
    local_11 = local_11 + 1;                                     // 069962
    local_10 = t14;                                              // 069963
    local_14 = t16;                                              // 069967
    local_13 = t17;                                              // 069968
    R1 = F_08FC17();                                             // 069969
    local_8 = R1;                                                // 06996B
    t22 = local_9;                                               // 069971
    local_4 = ((s16)local_9 >> 0xF);                             // 069971
    local_3 = t22;                                               // 069972
    local_2 = 0xAA92;                                            // 069975
    local_1 = 9;                                                 // 069977
    t27 = local_12;                                              // 06997D
    local_15 = ((s16)local_12 >> 0xF);                           // 06997D
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t27;                     // 06997E
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 069981
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x31;            // 069981
    R1 = F_091EFB();                                             // 069982
    t31 = R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + local_4 + ((((u16)(R1 + local_2) + local_3 >> 16) & 1)); // 06998F
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2 + local_3; // 06998F
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t31;     // 069990
    R1 = F_08FC17();                                             // 069991
    local_7 = R1;                                                // 069994
    if (local_8 == local_7) goto L_06999A;     // 069998
    goto L_0699A8;                                         // 069999
L_06999A:
    if (local_8 != 0) goto L_0699A3;     // 06999C
    if (local_7 != 0) goto L_0699A3;     // 06999F
    R1 = local_12;                                               // 0699A2
    return;                                                     // 0699A2
L_0699A3:
    local_9 = local_9 + 1;                                       // 0699A5
    goto L_069957;                                         // 0699A6
L_0699A8:
    local_12 = local_12 + 1;                                     // 0699AA
    goto L_06992A;                                         // 0699AB
L_0699AD:
    R1 = 0xFFFF;                                                 // 0699AF
    return;                                                     // 0699AF
}

// call, 5 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069A3C(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 069A3C
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069A45
    mem[(u16)(SP_entry - 1 - 0xA)] = mem[(u16)(SP_entry - 1 + 4)]; // 069A45
    mem[(u16)(SP_entry - 1 - 9)] = t1;                           // 069A46
    R1 = F_069924(local_11, local_10);                           // 069A47
    mem[(u16)(SP_entry - 1 - 8)] = R1;                           // 069A4A
    if (mem[(u16)(SP_entry - 1 - 8)] != 0xFFFF) goto L_069A53;     // 069A4E
    R1 = 0xFFFF;                                                 // 069A52
    R2 = 0xFFFF;                                                 // 069A52
    return;                                                     // 069A52
L_069A53:
    local_6 = 0xAAA1;                                            // 069A56
    local_5 = 9;                                                 // 069A58
    t5 = local_9;                                                // 069A5E
    local_12 = ((s16)local_9 >> 0xF);                            // 069A5E
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t5;                      // 069A5F
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 069A62
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 0x31;            // 069A62
    R1 = F_091EFB();                                             // 069A63
    t9 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));            // 069A6C
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6; // 069A6C
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 6)] = t9;      // 069A6D
    R1 = F_08FC17();                                             // 069A6E
    if (R1 != 0) goto L_069A75;     // 069A72
    goto L_069ABE;                                         // 069A73
L_069A75:
    local_4 = 0xAA75;                                            // 069A77
    local_3 = 9;                                                 // 069A79
    t13 = local_9;                                               // 069A7F
    local_10 = ((s16)local_9 >> 0xF);                            // 069A7F
    mem[(u16)(SP_entry + 0xFFF6 - 1)] = t13;                     // 069A80
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1)] = 0;                   // 069A83
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1)] = 0x31;            // 069A83
    R1 = F_091EFB();                                             // 069A84
    t17 = (R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD6) & 0x3F) + (R1 + local_4 == 0xFFD5) & 0x3F; // 069A90
    t22 = mem[(((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD6) & 0x3F) + (R1 + local_4 == 0xFFD5) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 0x2B)]; // 069A90
    local_8 = mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD6) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 0x2A)]; // 069A90
    local_7 = t22;                                               // 069A91
    local_2 = 0xAA78;                                            // 069A94
    local_1 = 9;                                                 // 069A96
    t28 = local_9;                                               // 069A9C
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 - 2)] = ((s16)local_9 >> 0xF); // 069A9C
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1)] = t28; // 069A9D
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1)] = 0; // 069AA0
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1)] = 0x31; // 069AA0
    R1 = F_091EFB();                                             // 069AA1
    t32 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069AAA
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069AAA
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 6)] = t32; // 069AAB
    t35 = arg_3;                                                 // 069AB0
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 7)] = arg_2; // 069AB0
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 8)] = t35; // 069AB1
    t36 = local_8;                                               // 069AB6
    t37 = local_7;                                               // 069AB6
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 9)] = local_8; // 069AB6
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 0xA)] = t37; // 069AB7
    R2 = t36;                                                    // 069AB8
    DS = t17;                                                    // 069AB8
    R1 = F_078636(local_15, local_14, local_13, local_12, local_11, local_10);  /* register inputs: R2 */ // 069AB8
    local_8 = R1;                                                // 069ABB
    local_7 = R2;                                                // 069ABC
    goto L_069AC2;                                         // 069ABD
L_069ABE:
    R1 = 0xFFFF;                                                 // 069AC1
    R2 = 0xFFFF;                                                 // 069AC1
    return;                                                     // 069AC1
L_069AC2:
    R1 = local_8;                                                // 069AC5
    R2 = local_7;                                                // 069AC5
    return;                                                     // 069AC5
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069AC6(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 069AC6
    mem[(u16)(SP_entry - 1)] = 0;                                // 069ACB
L_069ACC:
    if ((s16)local_1 <= (s16)8) goto L_069AD1;     // 069ACE
    goto L_069B26;                                         // 069ACF
L_069AD1:
    t1 = (u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)); // 069ADB
    local_3 = local_1 + arg_0;                                   // 069ADB
    local_2 = t1;                                                // 069ADC
    R1 = F_08FC17();                                             // 069ADD
    if (R1 != 0x2E) goto L_069B21;     // 069AE1
    t4 = (u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)) + ((u16)(local_1 + arg_0) >= 0xFFFF); // 069AEE
    local_3 = local_1 + arg_0 + 1;                               // 069AEE
    local_2 = t4;                                                // 069AEF
    R1 = F_08FC17();                                             // 069AF0
    if (R1 != 0x44) goto L_069B21;     // 069AF5
    t7 = (u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)) + ((u16)(local_1 + arg_0) >= 0xFFFE); // 069B02
    local_3 = local_1 + arg_0 + 2;                               // 069B02
    local_2 = t7;                                                // 069B03
    R1 = F_08FC17();                                             // 069B04
    if (R1 != 0x4C) goto L_069B21;     // 069B09
    t10 = (u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)) + ((u16)(local_1 + arg_0) >= 0xFFFD); // 069B16
    local_3 = local_1 + arg_0 + 3;                               // 069B16
    local_2 = t10;                                               // 069B17
    R1 = F_08FC17();                                             // 069B18
    if (R1 != 0x43) goto L_069B21;     // 069B1D
    R1 = 1;                                                      // 069B20
    return;                                                     // 069B20
L_069B21:
    local_1 = local_1 + 1;                                       // 069B23
    goto L_069ACC;                                         // 069B24
L_069B26:
    R1 = 0;                                                      // 069B28
    return;                                                     // 069B28
}

// prologue, 7 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069B29(void)
{
    frame_0 = BP;                                                // 069B29
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069B31
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 069B31
    mem[(u16)(SP_entry - 1)] = t1;                               // 069B32
    R1 = F_069AC6(local_2, local_1);                             // 069B33
    if (R1 == 0) goto L_069B3A;     // 069B37
    R1 = 1;                                                      // 069B39
    return;                                                     // 069B39
L_069B3A:
    R1 = 0;                                                      // 069B3B
    return;                                                     // 069B3B
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069B3D(void)
{
    frame_0 = BP;                                                // 069B3D
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069B46
    mem[(u16)(SP_entry - 1 - 0xF)] = mem[(u16)(SP_entry - 1 + 4)]; // 069B46
    mem[(u16)(SP_entry - 1 - 0xE)] = t1;                         // 069B47
    R1 = F_069924(local_16, local_15);                           // 069B48
    mem[(u16)(SP_entry - 1 - 0xD)] = R1;                         // 069B4B
    if (mem[(u16)(SP_entry - 1 - 0xD)] != 0xFFFF) goto L_069B54;     // 069B4F
    R1 = 0xFFFF;                                                 // 069B53
    R2 = 0xFFFF;                                                 // 069B53
    return;                                                     // 069B53
L_069B54:
    local_10 = 0xAAA1;                                           // 069B57
    local_9 = 9;                                                 // 069B59
    t5 = local_14;                                               // 069B5F
    local_18 = ((s16)local_14 >> 0xF);                           // 069B5F
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t5;                      // 069B60
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 069B63
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 069B63
    R1 = F_091EFB();                                             // 069B64
    t8 = R1 + local_10;                                          // 069B6D
    t9 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));           // 069B6D
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 069B6D
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t9;      // 069B6E
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 7)] = 0;       // 069B72
    R1 = t8;                                                     // 069B73
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069B73
    local_13 = 0;                                                // 069B77
L_069B78:
    if ((s16)local_13 > (s16)0xC) goto L_069BAC;     // 069B7A
    t13 = local_13;                                              // 069B81
    local_8 = ((s16)local_13 >> 0xF);                            // 069B81
    local_7 = t13;                                               // 069B82
    local_6 = 0xAA92;                                            // 069B85
    local_5 = 9;                                                 // 069B87
    t18 = local_14;                                              // 069B8D
    local_18 = ((s16)local_14 >> 0xF);                           // 069B8D
    mem[(u16)(SP_entry + 0xFFEE - 1)] = t18;                     // 069B8E
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1)] = 0;                   // 069B91
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1)] = 0x31;            // 069B91
    R1 = F_091EFB();                                             // 069B92
    t21 = R1 + local_6 + local_7;                                // 069B9F
    t22 = R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + local_8 + ((((u16)(R1 + local_6) + local_7 >> 16) & 1)); // 069B9F
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 5)] = R1 + local_6 + local_7; // 069B9F
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 6)] = t22;     // 069BA0
    mem[(u16)(SP_entry + 0xFFEE - 1 - 1 - 1 - 1 + 7)] = 0;       // 069BA4
    R1 = t21;                                                    // 069BA5
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069BA5
    local_13 = local_13 + 1;                                     // 069BAA
    goto L_069B78;                                         // 069BAB
L_069BAC:
    local_4 = 0xAA9F;                                            // 069BAF
    local_3 = 9;                                                 // 069BB1
    t31 = local_14;                                              // 069BB7
    local_19 = ((s16)local_14 >> 0xF);                           // 069BB7
    mem[(u16)(SP_entry + 0xFFED - 1)] = t31;                     // 069BB8
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 069BBB
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 0x31;            // 069BBB
    R1 = F_091EFB();                                             // 069BBC
    t34 = R1 + local_4;                                          // 069BC5
    t35 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 069BC5
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069BC5
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 6)] = t35;     // 069BC6
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 7)] = 0;       // 069BCB
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 8)] = 0;       // 069BCC
    R1 = t34;                                                    // 069BCD
    R1 = F_08FC64();  /* register inputs: R1 */                  // 069BCD
    local_2 = 0xAAA5;                                            // 069BD2
    local_1 = 9;                                                 // 069BD4
    t39 = local_14;                                              // 069BDA
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5)] = ((s16)local_14 >> 0xF); // 069BDA
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1)] = t39; // 069BDB
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1)] = 0; // 069BDE
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1)] = 0x31; // 069BDE
    R1 = F_091EFB();                                             // 069BDF
    t42 = R1 + local_2;                                          // 069BE8
    t43 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069BE8
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069BE8
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 6)] = t43; // 069BE9
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 7)] = 0; // 069BED
    R1 = t42;                                                    // 069BEE
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069BEE
    R1 = F_069689();                                             // 069BF1
    t45 = mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 0x17)]; // 069BF6
    goto *(((t45 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 0x18)]);  /* computed jump */ // 069BF6
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069BF7(void)
{
    frame_0 = BP;                                                // 069BF7
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069C00
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 4)]; // 069C00
    mem[(u16)(SP_entry - 1 - 5)] = t1;                           // 069C01
    R1 = F_069924(local_7, local_6);                             // 069C02
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 069C05
    if (mem[(u16)(SP_entry - 1 - 4)] != 0xFFFF) goto L_069C0E;     // 069C09
    R1 = 0xFFFF;                                                 // 069C0D
    R2 = 0xFFFF;                                                 // 069C0D
    return;                                                     // 069C0D
L_069C0E:
    local_2 = 0xAA9F;                                            // 069C11
    local_1 = 9;                                                 // 069C13
    t5 = local_5;                                                // 069C19
    local_8 = ((s16)local_5 >> 0xF);                             // 069C19
    mem[(u16)(SP_entry + 0xFFF8 - 1)] = t5;                      // 069C1A
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1)] = 0;                   // 069C1D
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1)] = 0x31;            // 069C1D
    R1 = F_091EFB();                                             // 069C1E
    t9 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));            // 069C27
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069C27
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 6)] = t9;      // 069C28
    R1 = F_08FC29();                                             // 069C29
    local_4 = R1;                                                // 069C2C
    local_3 = R2;                                                // 069C2D
    t11 = mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 0xD)];   // 069C31
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 0xE)]);  /* computed jump */ // 069C31
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069C32(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 069C32
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 069C3B
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 069C3B
    mem[(u16)(SP_entry - 1 - 4)] = t1;                           // 069C3C
    R1 = F_069924(local_6, local_5);                             // 069C3D
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 069C40
    if (mem[(u16)(SP_entry - 1 - 3)] != 0xFFFF) goto L_069C49;     // 069C44
    R1 = 0xFFFF;                                                 // 069C48
    R2 = 0xFFFF;                                                 // 069C48
    return;                                                     // 069C48
L_069C49:
    t4 = arg_1;                                                  // 069C4E
    local_8 = arg_0;                                             // 069C4E
    local_7 = t4;                                                // 069C4F
    local_6 = 0;                                                 // 069C54
    local_5 = 0x14;                                              // 069C55
    R1 = F_069A3C(local_8, local_7, local_6, local_5);           // 069C56
    local_3 = R1;                                                // 069C59
    local_2 = R2;                                                // 069C5A
    local_1 = local_3;                                           // 069C5C
    if (local_2 != 0xFFFF) goto L_069C69;     // 069C60
    if (local_1 != 0xFFFF) goto L_069C69;     // 069C64
    R1 = local_3;                                                // 069C68
    R2 = local_2;                                                // 069C68
    return;                                                     // 069C68
L_069C69:
    local_8 = 0;                                                 // 069C6E
    local_7 = 0x14;                                              // 069C6F
    t10 = local_2;                                               // 069C74
    local_6 = local_3;                                           // 069C74
    local_5 = t10;                                               // 069C75
    R1 = F_078879(local_8, local_7, local_6, local_5);           // 069C76
    return;                                                     // 069C79
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069C7C(void)
{
    frame_0 = BP;                                                // 069C7C
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 069C82
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 069C83
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 069C85
L_069C86:
    if ((s16)local_3 > (s16)0xD) goto L_069CB3;     // 069C88
    local_2 = 0xAAA1;                                            // 069C8C
    local_1 = 9;                                                 // 069C8E
    t2 = local_3;                                                // 069C94
    local_8 = ((s16)local_3 >> 0xF);                             // 069C94
    mem[(u16)(SP_entry + 0xFFF8 - 1)] = t2;                      // 069C95
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1)] = 0;                   // 069C98
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1)] = 0x31;            // 069C98
    R1 = F_091EFB();                                             // 069C99
    t6 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));            // 069CA2
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069CA2
    mem[(u16)(SP_entry + 0xFFF8 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069CA3
    R1 = F_08FC17();                                             // 069CA4
    if (R1 == 0) goto L_069CAF;     // 069CA8
    t11 = local_4 + (local_5 >= 0xFFFF);                         // 069CAD
    local_5 = local_5 + 1;                                       // 069CAD
    local_4 = t11;                                               // 069CAE
L_069CAF:
    local_3 = local_3 + 1;                                       // 069CB1
    goto L_069C86;                                         // 069CB2
L_069CB3:
    R1 = local_5;                                                // 069CB6
    R2 = local_4;                                                // 069CB6
    return;                                                     // 069CB6
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069CB7(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 069CB7
    mem[(u16)(SP_entry - 1 - 0xF)] = 0;                          // 069CBC
    mem[(u16)(SP_entry - 1 - 0xE)] = 0;                          // 069CBE
L_069CBF:
    if ((s16)local_15 <= (s16)0xD) goto L_069CC4;     // 069CC1
    goto L_069D78;                                         // 069CC2
L_069CC4:
    local_10 = 0xAAA1;                                           // 069CC7
    local_9 = 9;                                                 // 069CC9
    t2 = local_15;                                               // 069CCF
    local_19 = ((s16)local_15 >> 0xF);                           // 069CCF
    mem[(u16)(SP_entry + 0xFFED - 1)] = t2;                      // 069CD0
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 069CD3
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 0x31;            // 069CD3
    R1 = F_091EFB();                                             // 069CD4
    t6 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));           // 069CDD
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 069CDD
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 6)] = t6;      // 069CDE
    R1 = F_08FC17();                                             // 069CDF
    if (R1 != 0) goto L_069CE6;     // 069CE3
    goto L_069D73;                                         // 069CE4
L_069CE6:
    t9 = ((s16)local_16 >> 0xF);                                 // 069CEB
    local_8 = local_16;                                          // 069CEB
    local_7 = arg_0;                                             // 069CED
    if (t9 == arg_1) goto L_069CF3;     // 069CF0
L_069CF1:
    goto L_069D70;                                         // 069CF1
L_069CF3:
    if (local_8 != local_7) goto L_069CF1;     // 069CF6
    t18 = arg_3;                                                 // 069CF9
    local_14 = arg_2;                                            // 069CF9
    local_13 = t18;                                              // 069CFA
    local_12 = 0;                                                // 069CFC
L_069CFD:
    if ((s16)local_12 > (s16)0xC) goto L_069D0D;     // 069CFF
    t21 = local_14;                                              // 069D04
    t22 = local_13;                                              // 069D04
    mem[((local_13 & 0x3F) << 0x10) + local_14] = 0;             // 069D04
    local_14 = t21 + 1;                                          // 069D07
    local_13 = t22 + (t21 >= 0xFFFF);                            // 069D08
    local_12 = local_12 + 1;                                     // 069D0B
    goto L_069CFD;                                         // 069D0C
L_069D0D:
    t30 = arg_3;                                                 // 069D0F
    local_14 = arg_2;                                            // 069D0F
    local_13 = t30;                                              // 069D10
    local_12 = 0;                                                // 069D12
L_069D13:
    if ((s16)local_12 > (s16)0xC) goto L_069D51;     // 069D15
    t34 = local_12;                                              // 069D1C
    local_6 = ((s16)local_12 >> 0xF);                            // 069D1C
    local_5 = t34;                                               // 069D1D
    local_4 = 0xAA92;                                            // 069D20
    local_3 = 9;                                                 // 069D22
    t39 = local_15;                                              // 069D28
    local_19 = ((s16)local_15 >> 0xF);                           // 069D28
    mem[(u16)(SP_entry + 0xFFED - 1)] = t39;                     // 069D29
    mem[(u16)(SP_entry + 0xFFED - 1 - 1)] = 0;                   // 069D2C
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1)] = 0x31;            // 069D2C
    R1 = F_091EFB();                                             // 069D2D
    t43 = R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + local_6 + ((((u16)(R1 + local_4) + local_5 >> 16) & 1)); // 069D3A
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 5)] = R1 + local_4 + local_5; // 069D3A
    mem[(u16)(SP_entry + 0xFFED - 1 - 1 - 1 - 1 + 6)] = t43;     // 069D3B
    R1 = F_08FC17();                                             // 069D3C
    local_11 = R1;                                               // 069D3F
    if (local_11 != 0) goto L_069D44;     // 069D42
    goto L_069D51;                                         // 069D43
L_069D44:
    t48 = local_14;                                              // 069D48
    t49 = local_13;                                              // 069D48
    mem[((local_13 & 0x3F) << 0x10) + local_14] = local_11;      // 069D48
    local_14 = t48 + 1;                                          // 069D4B
    local_13 = t49 + (t48 >= 0xFFFF);                            // 069D4C
    local_12 = local_12 + 1;                                     // 069D4F
    goto L_069D13;                                         // 069D50
L_069D51:
    local_2 = 0xAA75;                                            // 069D53
    local_1 = 9;                                                 // 069D55
    t58 = local_15;                                              // 069D5B
    local_17 = ((s16)local_15 >> 0xF);                           // 069D5B
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t58;                     // 069D5C
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1)] = 0;                   // 069D5F
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1)] = 0x31;            // 069D5F
    R1 = F_091EFB();                                             // 069D60
    t61 = mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 0x16)];  // 069D6F
    goto *(((t61 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 0x17)]);  /* computed jump */ // 069D6F
L_069D70:
    local_16 = local_16 + 1;                                     // 069D72
L_069D73:
    local_15 = local_15 + 1;                                     // 069D75
    goto L_069CBF;                                         // 069D76
L_069D78:
    R1 = 0xFFFF;                                                 // 069D7B
    R2 = 0xFFFF;                                                 // 069D7B
    return;                                                     // 069D7B
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069D7C(void)
{
    frame_0 = BP;                                                // 069D7C
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 069D82
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 069D83
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 069D85
L_069D86:
    if ((s16)local_5 <= (s16)0xD) goto L_069D8B;     // 069D88
    goto L_069DD2;                                         // 069D89
L_069D8B:
    local_4 = 0xAAA1;                                            // 069D8E
    local_3 = 9;                                                 // 069D90
    t2 = local_5;                                                // 069D96
    local_10 = ((s16)local_5 >> 0xF);                            // 069D96
    mem[(u16)(SP_entry + 0xFFF6 - 1)] = t2;                      // 069D97
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1)] = 0;                   // 069D9A
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1)] = 0x31;            // 069D9A
    R1 = F_091EFB();                                             // 069D9B
    t6 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));            // 069DA4
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069DA4
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069DA5
    R1 = F_08FC17();                                             // 069DA6
    if (R1 != 0) goto L_069DCD;     // 069DAA
    local_2 = 0xAA76;                                            // 069DAE
    local_1 = 9;                                                 // 069DB0
    t10 = local_5;                                               // 069DB6
    local_10 = ((s16)local_5 >> 0xF);                            // 069DB6
    mem[(u16)(SP_entry + 0xFFF6 - 1)] = t10;                     // 069DB7
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1)] = 0;                   // 069DBA
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1)] = 0x31;            // 069DBA
    R1 = F_091EFB();                                             // 069DBB
    t14 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069DC4
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069DC4
    mem[(u16)(SP_entry + 0xFFF6 - 1 - 1 - 1 - 1 + 6)] = t14;     // 069DC5
    R1 = F_08FC29();                                             // 069DC6
    t19 = R2 + local_6 + (((R1 + local_7 >> 16) & 1));           // 069DCB
    local_7 = R1 + local_7;                                      // 069DCB
    local_6 = t19;                                               // 069DCC
L_069DCD:
    local_5 = local_5 + 1;                                       // 069DCF
    goto L_069D86;                                         // 069DD0
L_069DD2:
    R1 = local_7;                                                // 069DD5
    R2 = local_6;                                                // 069DD5
    return;                                                     // 069DD5
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069DD6(void)
{
    frame_0 = BP;                                                // 069DD6
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 069DDC
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 069DDD
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 069DE0
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 069DE1
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 069DE3
L_069DE4:
    if ((s16)local_5 > (s16)0xD) goto L_069E17;     // 069DE6
    local_4 = 0xAAA1;                                            // 069DEA
    local_3 = 9;                                                 // 069DEC
    t2 = local_5;                                                // 069DF2
    local_12 = ((s16)local_5 >> 0xF);                            // 069DF2
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t2;                      // 069DF3
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 069DF6
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 0x31;            // 069DF6
    R1 = F_091EFB();                                             // 069DF7
    t6 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));            // 069E00
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069E00
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069E01
    R1 = F_08FC17();                                             // 069E02
    if (R1 == 0) goto L_069E13;     // 069E06
    t8 = 0;                                                      // 069E0A
    t9 = 1;                                                      // 069E0A
    t10 = local_5 & 0xF;                                         // 069E0A
    t11 = (local_5 & 0xF) == 0;                                  // 069E0A
    R3 = t9;                                                     // 069E0A
    R4 = t10;                                                    // 069E0A
    flag_N = t8;                                                 // 069E0A
    flag_Z = t11;                                                // 069E0A
    R3 = lsft_lsl(R3, R4);  /* exact: 069E0A */                  // 069E0A
    t14 = (u16)(((s16)R3 >> 0xF)) | local_8;                     // 069E11
    local_9 = R3 | local_9;                                      // 069E11
    local_8 = t14;                                               // 069E12
    SB = ((s16)R3 >> 0xC) & 0xF | (((s16)R3 >> 8) & 0xF | (((s16)R3 >> 4) & 0xF | ((R3 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069E12
L_069E13:
    local_5 = local_5 + 1;                                       // 069E15
    goto L_069DE4;                                         // 069E16
L_069E17:
    local_5 = 0;                                                 // 069E18
L_069E19:
    if ((s16)local_5 > (s16)0xD) goto L_069E4C;     // 069E1B
    local_2 = 0xAAA5;                                            // 069E1F
    local_1 = 9;                                                 // 069E21
    t23 = local_5;                                               // 069E27
    local_12 = ((s16)local_5 >> 0xF);                            // 069E27
    mem[(u16)(SP_entry + 0xFFF4 - 1)] = t23;                     // 069E28
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1)] = 0;                   // 069E2B
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1)] = 0x31;            // 069E2B
    R1 = F_091EFB();                                             // 069E2C
    t27 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069E35
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069E35
    mem[(u16)(SP_entry + 0xFFF4 - 1 - 1 - 1 - 1 + 6)] = t27;     // 069E36
    R1 = F_08FC17();                                             // 069E37
    if (R1 != 1) goto L_069E48;     // 069E3B
    t29 = 0;                                                     // 069E3F
    t30 = 1;                                                     // 069E3F
    t31 = local_5 & 0xF;                                         // 069E3F
    t32 = (local_5 & 0xF) == 0;                                  // 069E3F
    R3 = t30;                                                    // 069E3F
    R4 = t31;                                                    // 069E3F
    flag_N = t29;                                                // 069E3F
    flag_Z = t32;                                                // 069E3F
    R3 = lsft_lsl(R3, R4);  /* exact: 069E3F */                  // 069E3F
    t35 = (u16)(((s16)R3 >> 0xF)) | local_6;                     // 069E46
    local_7 = R3 | local_7;                                      // 069E46
    local_6 = t35;                                               // 069E47
    SB = ((s16)R3 >> 0xC) & 0xF | (((s16)R3 >> 8) & 0xF | (((s16)R3 >> 4) & 0xF | ((R3 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 069E47
L_069E48:
    local_5 = local_5 + 1;                                       // 069E4A
    goto L_069E19;                                         // 069E4B
L_069E4C:
    t43 = local_8;                                               // 069E51
    local_13 = local_9;                                          // 069E51
    local_12 = t43;                                              // 069E52
    t45 = local_6;                                               // 069E57
    local_11 = local_7;                                          // 069E57
    local_10 = t45;                                              // 069E58
    R1 = F_05E302();                                             // 069E59
    return;                                                     // 069E5C
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069E5D(u16 arg_0)
{
    frame_0 = BP;                                                // 069E5D
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_069E66;     // 069E63
    goto L_069EA9;                                         // 069E64
L_069E66:
    local_10 = 0xAA92;                                           // 069E69
    local_9 = 9;                                                 // 069E6B
    t2 = arg_0;                                                  // 069E71
    local_15 = ((s16)arg_0 >> 0xF);                              // 069E71
    mem[(u16)(SP_entry + 0xFFF1 - 1)] = t2;                      // 069E72
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1)] = 0;                   // 069E75
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1)] = 0x31;            // 069E75
    R1 = F_091EFB();                                             // 069E76
    t6 = R2 + local_9 + (((R1 + local_10 >> 16) & 1));           // 069E7F
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + local_10; // 069E7F
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t6;      // 069E80
    R1 = F_069C32(local_14, local_13);                           // 069E81
    local_12 = R1;                                               // 069E84
    local_11 = R2;                                               // 069E85
    local_8 = 0xAAA2;                                            // 069E88
    local_7 = 9;                                                 // 069E8A
    t10 = arg_0;                                                 // 069E90
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2)] = ((s16)arg_0 >> 0xF); // 069E90
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1)] = t10; // 069E91
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1)] = 0; // 069E94
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1)] = 0x31; // 069E94
    R1 = F_091EFB();                                             // 069E95
    t13 = R1 + local_8;                                          // 069E9E
    t14 = R2 + local_7 + (((R1 + local_8 >> 16) & 1));           // 069E9E
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 5)] = R1 + local_8; // 069E9E
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6)] = t14; // 069E9F
    t17 = local_11;                                              // 069EA4
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 7)] = local_12; // 069EA4
    mem[(u16)(SP_entry + 0xFFF1 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 8)] = t17; // 069EA5
    R1 = t13;                                                    // 069EA6
    R1 = F_08FC64();  /* register inputs: R1 */                  // 069EA6
L_069EA9:
    local_19 = arg_0;                                            // 069EAD
    local_6 = 0xAA92;                                            // 069EB0
    local_5 = 9;                                                 // 069EB2
    t21 = arg_0;                                                 // 069EB8
    local_20 = ((s16)arg_0 >> 0xF);                              // 069EB8
    mem[(u16)(SP_entry + 0xFFEC - 1)] = t21;                     // 069EB9
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1)] = 0;                   // 069EBC
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1)] = 0x31;            // 069EBC
    R1 = F_091EFB();                                             // 069EBD
    t25 = R2 + local_5 + (((R1 + local_6 >> 16) & 1));           // 069EC6
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 6)] = R1 + local_6; // 069EC6
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 7)] = t25;     // 069EC7
    local_4 = 0xAA75;                                            // 069ECA
    local_3 = 9;                                                 // 069ECC
    t29 = arg_0;                                                 // 069ED2
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 069ED2
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1)] = t29; // 069ED3
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 069ED6
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 069ED6
    R1 = F_091EFB();                                             // 069ED7
    t35 = mem[(((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD6) & 0x3F) + (R1 + local_4 == 0xFFD5) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 0x2B)]; // 069EE5
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 8)] = mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFD6) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 0x2A)]; // 069EE5
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 9)] = t35; // 069EE6
    local_2 = 0xAA75;                                            // 069EE9
    local_1 = 9;                                                 // 069EEB
    t39 = arg_0;                                                 // 069EF1
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 069EF1
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t39; // 069EF2
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 069EF5
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x31; // 069EF5
    R1 = F_091EFB();                                             // 069EF6
    t45 = mem[(((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFD3) & 0x3F) + (R1 + local_2 == 0xFFD2) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 0x2E)]; // 069F04
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xA)] = mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + ((u16)(R1 + local_2) >= 0xFFD3) & 0x3F) << 0x10) + (u16)(R1 + local_2 + 0x2D)]; // 069F04
    mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xB)] = t45; // 069F05
    R1 = F_05E415();                                             // 069F06
    t47 = mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x19)]; // 069F09
    goto *(((t47 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x1A)]);  /* computed jump */ // 069F09
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_069F0A(u16 arg_0)
{
    frame_0 = BP;                                                // 069F0A
    mem[(u16)(SP_entry - 1 - 0xB)] = 1;                          // 069F0F
    mem[(u16)(SP_entry - 1 - 9)] = 0xAAA1;                       // 069F13
    mem[(u16)(SP_entry - 1 - 8)] = 9;                            // 069F15
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 069F1B
    mem[(u16)(SP_entry - 1 - 0xF)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 069F1B
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1)] = t2;                  // 069F1C
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1)] = 0;               // 069F1F
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1)] = 0x31;        // 069F1F
    R1 = F_091EFB();                                             // 069F20
    t5 = R1 + mem[(u16)(SP_entry - 1 - 9)];                      // 069F29
    t6 = R2 + mem[(u16)(SP_entry - 1 - 8)] + (((R1 + mem[(u16)(SP_entry - 1 - 9)] >> 16) & 1)); // 069F29
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1 - 1 + 5)] = R1 + mem[(u16)(SP_entry - 1 - 9)]; // 069F29
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1 - 1 + 6)] = t6;  // 069F2A
    mem[(u16)(SP_entry - 1 + 0xFFF1 - 1 - 1 - 1 - 1 + 7)] = 0;   // 069F2E
    R1 = t5;                                                     // 069F2F
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069F2F
    mem[(u16)(SP_entry - 1 - 0xA)] = 0;                          // 069F33
L_069F34:
    if ((s16)local_11 > (s16)0xC) goto L_069F68;     // 069F36
    t10 = local_11;                                              // 069F3D
    local_8 = ((s16)local_11 >> 0xF);                            // 069F3D
    local_7 = t10;                                               // 069F3E
    local_6 = 0xAA92;                                            // 069F41
    local_5 = 9;                                                 // 069F43
    t15 = arg_0;                                                 // 069F49
    local_16 = ((s16)arg_0 >> 0xF);                              // 069F49
    mem[(u16)(SP_entry + 0xFFF0 - 1)] = t15;                     // 069F4A
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1)] = 0;                   // 069F4D
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1)] = 0x31;            // 069F4D
    R1 = F_091EFB();                                             // 069F4E
    t18 = R1 + local_6 + local_7;                                // 069F5B
    t19 = R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + local_8 + ((((u16)(R1 + local_6) + local_7 >> 16) & 1)); // 069F5B
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 5)] = R1 + local_6 + local_7; // 069F5B
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 6)] = t19;     // 069F5C
    mem[(u16)(SP_entry + 0xFFF0 - 1 - 1 - 1 - 1 + 7)] = 0;       // 069F60
    R1 = t18;                                                    // 069F61
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069F61
    local_11 = local_11 + 1;                                     // 069F66
    goto L_069F34;                                         // 069F67
L_069F68:
    local_4 = 0xAA9F;                                            // 069F6B
    local_3 = 9;                                                 // 069F6D
    t28 = arg_0;                                                 // 069F73
    local_17 = ((s16)arg_0 >> 0xF);                              // 069F73
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t28;                     // 069F74
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1)] = 0;                   // 069F77
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1)] = 0x31;            // 069F77
    R1 = F_091EFB();                                             // 069F78
    t31 = R1 + local_4;                                          // 069F81
    t32 = R2 + local_3 + (((R1 + local_4 >> 16) & 1));           // 069F81
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5)] = R1 + local_4; // 069F81
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 6)] = t32;     // 069F82
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 7)] = 0;       // 069F87
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 8)] = 0;       // 069F88
    R1 = t31;                                                    // 069F89
    R1 = F_08FC64();  /* register inputs: R1 */                  // 069F89
    local_2 = 0xAAA5;                                            // 069F8E
    local_1 = 9;                                                 // 069F90
    t36 = arg_0;                                                 // 069F96
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5)] = ((s16)arg_0 >> 0xF); // 069F96
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1)] = t36; // 069F97
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1)] = 0; // 069F9A
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1)] = 0x31; // 069F9A
    R1 = F_091EFB();                                             // 069F9B
    t39 = R1 + local_2;                                          // 069FA4
    t40 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));           // 069FA4
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 5)] = R1 + local_2; // 069FA4
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 6)] = t40; // 069FA5
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 7)] = 0; // 069FA9
    R1 = t39;                                                    // 069FAA
    R1 = F_08FC52();  /* register inputs: R1 */                  // 069FAA
    R1 = F_069689();                                             // 069FAD
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 6)] = arg_0; // 069FB3
    mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 7)] = local_12; // 069FB7
    R1 = F_05E507();                                             // 069FB8
    t44 = mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 0x15)]; // 069FBB
    goto *(((t44 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFEF - 1 - 1 - 1 - 1 + 5 - 1 - 1 - 1 - 1 + 0x16)]);  /* computed jump */ // 069FBB
}

// prologue, 9 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_069FBC(void)
{
    frame_0 = BP;                                                // 069FBC
    g_5325 = 0x2EE;                                              // 069FC4
    R1 = F_06A5CB();                                             // 069FC5
    g_5323 = 0xFF;                                               // 069FCC
    R1 = F_05DF71();                                             // 069FCD
    g_531E = 0;                                                  // 069FD3
    R1 = F_05D02A();                                             // 069FD4
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 069FD6
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 069FD6
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06A326(void)
{
    frame_0 = BP;                                                // 06A326
    R1 = F_069FBC();                                             // 06A329
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06A32B
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06A32B
}

// call, 10 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06A5CB(void)
{
    frame_0 = BP;                                                // 06A5CB
    mem[(u16)(SP_entry - 1)] = 0;                                // 06A5D0
    g_535C = 0;                                                  // 06A5D5
    g_531C = 0;                                                  // 06A5DA
    g_534D = 0;                                                  // 06A5DF
    mem[(u16)(SP_entry - 1)] = 0;                                // 06A5E1
L_06A5E2:
    if ((s16)local_1 > (s16)6) goto L_06A603;     // 06A5E4
    mem[(((u16)(((s16)local_1 >> 0xF)) + (local_1 >= 0xAC9D) & 0x3F) << 0x10) + (u16)(local_1 + 0x5363)] = 0; // 06A5F1
    mem[(((u16)(((s16)local_1 >> 0xF)) + (local_1 >= 0xACC3) & 0x3F) << 0x10) + (u16)(local_1 + 0x533D)] = 0; // 06A5FE
    local_1 = local_1 + 1;                                       // 06A601
    goto L_06A5E2;                                         // 06A602
L_06A603:
    g_4F99 = 0;                                                  // 06A607
    g_5324 = 0;                                                  // 06A60C
    g_531D = 0;                                                  // 06A611
    g_531F = 0;                                                  // 06A616
    g_5320 = 0xFF;                                               // 06A61C
    g_5321 = 0;                                                  // 06A621
    g_5322 = 0;                                                  // 06A626
    g_5357 = 0;                                                  // 06A62B
    g_5358 = 0;                                                  // 06A630
    return;                                                     // 06A632
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06A633(void)
{
    frame_0 = BP;                                                // 06A633
    t1 = ((s16)g_53FC >> 0xF);                                   // 06A63F
    t2 = g_53FC;                                                 // 06A63F
    t3 = ((s16)g_53FC >> 0xC) & 0xF | (((s16)g_53FC >> 8) & 0xF | (((s16)g_53FC >> 4) & 0xF | ((g_53FC & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06A63F
    mem[(u16)(SP_entry - 1 - 0xF)] = ((s16)g_53FC >> 0xF);       // 06A63F
    mem[(u16)(SP_entry - 1 - 0xF)] = t1;                         // 06A640
    mem[(u16)(SP_entry - 1 - 0xE)] = t2;                         // 06A641
    mem[(u16)(SP_entry - 1 - 0xC)] = (u16)(t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t2 << 1) >= 0x63CC); // 06A64A
    mem[(u16)(SP_entry - 1 - 0xD)] = (u16)(t2 << 1) - 0x63CC;    // 06A64B
    R1 = t1 << 1 | ((t3 << 4 | t2 >> 0xC) & 0xF) >> 3;           // 06A64E
    if (mem[(u16)(SP_entry - 1 - 0xF)] <= 0) goto L_06A651;     // 06A64E
    goto L_06A73A;                                         // 06A64F
L_06A651:
    if (local_16 != 0) goto L_06A659;     // 06A653
    if (local_15 < 0xB) goto L_06A659;     // 06A656
    goto L_06A73A;                                         // 06A657
L_06A659:
    t8 = mem[((local_13 & 0x3F) << 0x10) + local_14];            // 06A65E
    t10 = mem[(((local_13 & 0x3F) + (local_14 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_14 + 1)]; // 06A65E
    local_17 = mem[((local_13 & 0x3F) << 0x10) + local_14];      // 06A65E
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t10;                     // 06A65F
    R2 = t8;                                                     // 06A660
    return;                                                     // 06A660
L_06A73A:
    local_20 = 0x532A;                                           // 06A740
    local_19 = 0;                                                // 06A741
    local_18 = 0x9CAD;                                           // 06A747
    local_17 = 9;                                                // 06A748
    R1 = F_075D4F(local_20, local_19, local_18, local_17);       // 06A749
    goto L_06A74D;                                         // 06A74C
L_06A74D:
    local_20 = 0;                                                // 06A751
    local_19 = 2;                                                // 06A755
    local_18 = 0x532A;                                           // 06A75B
    local_17 = 0;                                                // 06A75C
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06A75D
    t13 = g_531E;                                                // 06A765
    local_12 = 0;                                                // 06A765
    local_11 = t13;                                              // 06A766
    local_9 = (((SB << 4 | t13 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t13 << 1) >= 0x634A); // 06A76F
    local_10 = (u16)(t13 << 1) - 0x634A;                         // 06A770
    R1 = ((SB << 4 | t13 >> 0xC) & 0xF) >> 3;                    // 06A773
    if (1) goto L_06A776;     // 06A773
    goto L_06A913;                                         // 06A774
L_06A776:
    if (local_12 != 0) goto L_06A77E;     // 06A778
    if (local_11 < 0x17) goto L_06A77E;     // 06A77B
    goto L_06A913;                                         // 06A77C
L_06A77E:
    t17 = mem[((local_9 & 0x3F) << 0x10) + local_10];            // 06A783
    t19 = mem[(((local_9 & 0x3F) + (local_10 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_10 + 1)]; // 06A783
    local_17 = mem[((local_9 & 0x3F) << 0x10) + local_10];       // 06A783
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t19;                     // 06A784
    R2 = t17;                                                    // 06A785
    return;                                                     // 06A785
L_06A913:
    local_20 = 0x532A;                                           // 06A919
    local_19 = 0;                                                // 06A91A
    local_18 = 0x9DD4;                                           // 06A920
    local_17 = 9;                                                // 06A921
    R1 = F_075D4F(local_20, local_19, local_18, local_17);       // 06A922
    goto L_06A926;                                         // 06A925
L_06A926:
    local_20 = 0;                                                // 06A92A
    local_19 = 3;                                                // 06A92E
    local_18 = 0x532A;                                           // 06A934
    local_17 = 0;                                                // 06A935
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06A936
    t22 = g_4F83;                                                // 06A93E
    local_8 = 0;                                                 // 06A93E
    local_7 = t22;                                               // 06A93F
    local_5 = (((SB << 4 | t22 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t22 << 1) >= 0x6220); // 06A948
    local_6 = (u16)(t22 << 1) - 0x6220;                          // 06A949
    R1 = ((SB << 4 | t22 >> 0xC) & 0xF) >> 3;                    // 06A94C
    if (1) goto L_06A94F;     // 06A94C
    goto L_06AA89;                                         // 06A94D
L_06A94F:
    if (local_8 != 0) goto L_06A957;     // 06A951
    if (local_7 < 0x1F) goto L_06A957;     // 06A954
    goto L_06AA89;                                         // 06A955
L_06A957:
    t26 = mem[((local_5 & 0x3F) << 0x10) + local_6];             // 06A95C
    t28 = mem[(((local_5 & 0x3F) + (local_6 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_6 + 1)]; // 06A95C
    local_17 = mem[((local_5 & 0x3F) << 0x10) + local_6];        // 06A95C
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t28;                     // 06A95D
    R2 = t26;                                                    // 06A95E
    return;                                                     // 06A95E
L_06AA89:
    local_20 = 0x532A;                                           // 06AA8F
    local_19 = 0;                                                // 06AA90
    local_18 = 0x9EF0;                                           // 06AA96
    local_17 = 9;                                                // 06AA97
    R1 = F_075D4F(local_20, local_19, local_18, local_17);       // 06AA98
    goto L_06AA9C;                                         // 06AA9B
L_06AA9C:
    local_20 = 0;                                                // 06AAA0
    local_19 = 4;                                                // 06AAA4
    local_18 = 0x532A;                                           // 06AAAA
    local_17 = 0;                                                // 06AAAB
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AAAC
    t31 = g_4F9A;                                                // 06AAB4
    local_4 = 0;                                                 // 06AAB4
    local_3 = t31;                                               // 06AAB5
    local_1 = (((SB << 4 | t31 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t31 << 1) >= 0x6100); // 06AABE
    local_2 = (u16)(t31 << 1) - 0x6100;                          // 06AABF
    R1 = ((SB << 4 | t31 >> 0xC) & 0xF) >> 3;                    // 06AAC2
    if (1) goto L_06AAC5;     // 06AAC2
    goto L_06AB87;                                         // 06AAC3
L_06AAC5:
    if (local_4 != 0) goto L_06AACD;     // 06AAC7
    if (local_3 < 0x13) goto L_06AACD;     // 06AACA
    goto L_06AB87;                                         // 06AACB
L_06AACD:
    t35 = mem[((local_1 & 0x3F) << 0x10) + local_2];             // 06AAD2
    t37 = mem[(((local_1 & 0x3F) + (local_2 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_2 + 1)]; // 06AAD2
    local_17 = mem[((local_1 & 0x3F) << 0x10) + local_2];        // 06AAD2
    mem[(u16)(SP_entry + 0xFFEF - 1)] = t37;                     // 06AAD3
    R2 = t35;                                                    // 06AAD4
    return;                                                     // 06AAD4
L_06AB87:
    local_20 = 0x532A;                                           // 06AB8D
    local_19 = 0;                                                // 06AB8E
    local_18 = 0x9F9B;                                           // 06AB94
    local_17 = 9;                                                // 06AB95
    R1 = F_075D4F(local_20, local_19, local_18, local_17);       // 06AB96
    goto L_06AB9A;                                         // 06AB99
L_06AB9A:
    local_20 = 0;                                                // 06AB9E
    local_19 = 5;                                                // 06ABA2
    local_18 = 0x532A;                                           // 06ABA8
    local_17 = 0;                                                // 06ABA9
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ABAA
    local_21 = 0x532A;                                           // 06ABB2
    local_20 = 0;                                                // 06ABB3
    local_19 = 0x9FAA;                                           // 06ABB9
    local_18 = 9;                                                // 06ABBA
    local_17 = g_531C;                                           // 06ABC1
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06ABC2
    local_20 = 0;                                                // 06ABC8
    local_19 = 6;                                                // 06ABCC
    local_18 = 0x532A;                                           // 06ABD2
    local_17 = 0;                                                // 06ABD3
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ABD4
    local_20 = 0;                                                // 06ABD9
    local_19 = 7;                                                // 06ABDD
    local_18 = 0x9FB9;                                           // 06ABE3
    local_17 = 9;                                                // 06ABE4
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ABE5
    local_21 = 0x532A;                                           // 06ABED
    local_20 = 0;                                                // 06ABEE
    local_19 = 0x9FC9;                                           // 06ABF4
    local_18 = 9;                                                // 06ABF5
    local_17 = g_533E;                                           // 06ABFC
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06ABFD
    local_20 = 0;                                                // 06AC03
    local_19 = 7;                                                // 06AC07
    local_18 = 0x532A;                                           // 06AC0D
    local_17 = 0;                                                // 06AC0E
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC0F
    local_20 = 0;                                                // 06AC14
    local_19 = 8;                                                // 06AC18
    local_18 = 0x9FB9;                                           // 06AC1E
    local_17 = 9;                                                // 06AC1F
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC20
    local_21 = 0x532A;                                           // 06AC28
    local_20 = 0;                                                // 06AC29
    local_19 = 0x9FD6;                                           // 06AC2F
    local_18 = 9;                                                // 06AC30
    local_17 = g_5364;                                           // 06AC37
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06AC38
    local_20 = 0;                                                // 06AC3E
    local_19 = 8;                                                // 06AC42
    local_18 = 0x532A;                                           // 06AC48
    local_17 = 0;                                                // 06AC49
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC4A
    local_20 = 0;                                                // 06AC4F
    local_19 = 9;                                                // 06AC53
    local_18 = 0x9FB9;                                           // 06AC59
    local_17 = 9;                                                // 06AC5A
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC5B
    local_21 = 0x532A;                                           // 06AC63
    local_20 = 0;                                                // 06AC64
    local_19 = 0x9FE3;                                           // 06AC6A
    local_18 = 9;                                                // 06AC6B
    local_17 = g_535C;                                           // 06AC72
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06AC73
    local_20 = 0;                                                // 06AC79
    local_19 = 9;                                                // 06AC7D
    local_18 = 0x532A;                                           // 06AC83
    local_17 = 0;                                                // 06AC84
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC85
    local_20 = 0;                                                // 06AC8A
    local_19 = 0xA;                                              // 06AC8E
    local_18 = 0x9FB9;                                           // 06AC94
    local_17 = 9;                                                // 06AC95
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AC96
    local_21 = 0x532A;                                           // 06AC9E
    local_20 = 0;                                                // 06AC9F
    local_19 = 0x9FEF;                                           // 06ACA5
    local_18 = 9;                                                // 06ACA6
    local_17 = g_533B;                                           // 06ACAD
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06ACAE
    local_20 = 0;                                                // 06ACB4
    local_19 = 0xA;                                              // 06ACB8
    local_18 = 0x532A;                                           // 06ACBE
    local_17 = 0;                                                // 06ACBF
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ACC0
    local_20 = 0;                                                // 06ACC5
    local_19 = 0xB;                                              // 06ACC9
    local_18 = 0x9FB9;                                           // 06ACCF
    local_17 = 9;                                                // 06ACD0
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ACD1
    local_21 = 0x532A;                                           // 06ACD9
    local_20 = 0;                                                // 06ACDA
    local_19 = 0x9FFB;                                           // 06ACE0
    local_18 = 9;                                                // 06ACE1
    local_17 = g_533C;                                           // 06ACE8
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06ACE9
    local_20 = 0;                                                // 06ACEF
    local_19 = 0xB;                                              // 06ACF3
    local_18 = 0x532A;                                           // 06ACF9
    local_17 = 0;                                                // 06ACFA
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ACFB
    local_20 = 0;                                                // 06AD00
    local_19 = 0xC;                                              // 06AD04
    local_18 = 0x9FB9;                                           // 06AD0A
    local_17 = 9;                                                // 06AD0B
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AD0C
    local_21 = 0x532A;                                           // 06AD14
    local_20 = 0;                                                // 06AD15
    local_19 = 0xA007;                                           // 06AD1B
    local_18 = 9;                                                // 06AD1C
    local_17 = g_5325;                                           // 06AD23
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06AD24
    local_20 = 0;                                                // 06AD2A
    local_19 = 0xC;                                              // 06AD2E
    local_18 = 0x532A;                                           // 06AD34
    local_17 = 0;                                                // 06AD35
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AD36
    local_20 = 0;                                                // 06AD3B
    local_19 = 0xD;                                              // 06AD3F
    local_18 = 0x9FB9;                                           // 06AD45
    local_17 = 9;                                                // 06AD46
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AD47
    local_21 = 0x532A;                                           // 06AD4F
    local_20 = 0;                                                // 06AD50
    local_19 = 0xA012;                                           // 06AD56
    local_18 = 9;                                                // 06AD57
    local_17 = g_5326;                                           // 06AD5E
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06AD5F
    local_20 = 0;                                                // 06AD65
    local_19 = 0xD;                                              // 06AD69
    local_18 = 0x532A;                                           // 06AD6F
    local_17 = 0;                                                // 06AD70
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AD71
    local_20 = 0;                                                // 06AD76
    local_19 = 0xE;                                              // 06AD7A
    local_18 = 0x9FB9;                                           // 06AD80
    local_17 = 9;                                                // 06AD81
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06AD82
    local_21 = 0x532A;                                           // 06AD8A
    local_20 = 0;                                                // 06AD8B
    local_19 = 0xA01D;                                           // 06AD91
    local_18 = 9;                                                // 06AD92
    local_17 = g_5356;                                           // 06AD99
    R1 = F_081380(local_21, local_20, local_19, local_18);       // 06AD9A
    local_20 = 0;                                                // 06ADA0
    local_19 = 0xE;                                              // 06ADA4
    local_18 = 0x532A;                                           // 06ADAA
    local_17 = 0;                                                // 06ADAB
    R1 = F_091731(local_20, local_19, local_18, local_17);       // 06ADAC
    return;                                                     // 06ADAF
}

// call, 17 caller(s); register inputs: -; may write: R3 R4
void F_06ADC3(void)
{
    frame_0 = BP;                                                // 06ADC3
    t0 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 0xC8);             // 06ADCA
    mem[(u16)(SP_entry - 1 - 7)] = t0;                           // 06ADD0
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)((u16)(t0)) >> 0xF);    // 06ADD1
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 06ADD4
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06ADD5
L_06ADD6:
    local_4 = local_6;                                           // 06ADD7
    t5 = local_5;                                                // 06ADD9
    local_3 = local_5;                                           // 06ADD9
    local_2 = local_8;                                           // 06ADDB
    t11 = local_7;                                               // 06ADDD
    local_1 = local_7;                                           // 06ADDD
    if (t5 > t11) goto L_06ADEF;     // 06ADDF
    if (local_3 != local_1) goto L_06ADE8;     // 06ADE3
    if (local_4 >= local_2) goto L_06ADEF;     // 06ADE7
L_06ADE8:
    t16 = local_5 + (local_6 >= 0xFFFF);                         // 06ADEC
    local_6 = local_6 + 1;                                       // 06ADEC
    local_5 = t16;                                               // 06ADED
    goto L_06ADD6;                                         // 06ADEE
L_06ADEF:
    return;                                                     // 06ADF0
}

// call, 28 caller(s); register inputs: -; may write: R2 R3 R4
void F_06ADF1(u16 arg_0)
{
    frame_0 = BP;                                                // 06ADF1
    mem[(u16)(SP_entry - 1)] = 0;                                // 06ADF6
    if (mem[(u16)(SP_entry - 1 + 4)] != 0xD) goto L_06AE01;     // 06ADF9
    local_1 = io_7880;                                           // 06ADFF
    goto L_06AE07;                                         // 06AE00
L_06AE01:
    local_1 = P_IOC_Data;                                        // 06AE06
L_06AE07:
    if ((s16)arg_0 <= (s16)0xF) goto L_06AE0C;     // 06AE09
    arg_0 = 0;                                                   // 06AE0B
L_06AE0C:
    if (arg_1 == 0) goto L_06AE16;     // 06AE0E
    t8 = 0;                                                      // 06AE12
    t9 = arg_0 & 0xF;                                            // 06AE12
    t10 = 1;                                                     // 06AE12
    t11 = (arg_0 & 0xF) == 0;                                    // 06AE12
    R3 = t9;                                                     // 06AE12
    R4 = t10;                                                    // 06AE12
    flag_N = t8;                                                 // 06AE12
    flag_Z = t11;                                                // 06AE12
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE12 */                  // 06AE12
    local_1 = R4 | local_1;                                      // 06AE14
    goto L_06AE1E;                                         // 06AE15
L_06AE16:
    t15 = 0;                                                     // 06AE19
    t16 = arg_0 & 0xF;                                           // 06AE19
    t17 = 1;                                                     // 06AE19
    t18 = (arg_0 & 0xF) == 0;                                    // 06AE19
    R3 = t16;                                                    // 06AE19
    R4 = t17;                                                    // 06AE19
    flag_N = t15;                                                // 06AE19
    flag_Z = t18;                                                // 06AE19
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE19 */                  // 06AE19
    local_1 = (R4 ^ 0xFFFF) & local_1;                           // 06AE1D
L_06AE1E:
    if (arg_0 != 0xD) goto L_06AE28;     // 06AE20
    io_7880 = local_1;                                           // 06AE26
    goto L_06AE2E;                                         // 06AE27
L_06AE28:
    P_IOC_Data = local_1;                                        // 06AE2D
L_06AE2E:
    return;                                                     // 06AE2F
}

// call, 8 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AE30(u16 arg_0)
{
    frame_0 = BP;                                                // 06AE30
    mem[(u16)(SP_entry - 1)] = P_IOC_Dir;                        // 06AE39
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x1F) goto L_06AE3F;     // 06AE3C
    arg_0 = 0;                                                   // 06AE3E
L_06AE3F:
    if (arg_1 == 0) goto L_06AE49;     // 06AE41
    t4 = 0;                                                      // 06AE45
    t5 = arg_0 & 0xF;                                            // 06AE45
    t6 = 1;                                                      // 06AE45
    t7 = (arg_0 & 0xF) == 0;                                     // 06AE45
    R3 = t5;                                                     // 06AE45
    R4 = t6;                                                     // 06AE45
    flag_N = t4;                                                 // 06AE45
    flag_Z = t7;                                                 // 06AE45
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE45 */                  // 06AE45
    local_1 = R4 | local_1;                                      // 06AE47
    goto L_06AE51;                                         // 06AE48
L_06AE49:
    t11 = 0;                                                     // 06AE4C
    t12 = arg_0 & 0xF;                                           // 06AE4C
    t13 = 1;                                                     // 06AE4C
    t14 = (arg_0 & 0xF) == 0;                                    // 06AE4C
    R3 = t12;                                                    // 06AE4C
    R4 = t13;                                                    // 06AE4C
    flag_N = t11;                                                // 06AE4C
    flag_Z = t14;                                                // 06AE4C
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE4C */                  // 06AE4C
    local_1 = (R4 ^ 0xFFFF) & local_1;                           // 06AE50
L_06AE51:
    t18 = local_1;                                               // 06AE56
    P_IOC_Dir = local_1;                                         // 06AE56
    R2 = t18;                                                    // 06AE58
    return;                                                     // 06AE58
}

// call, 8 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AE59(u16 arg_0)
{
    frame_0 = BP;                                                // 06AE59
    mem[(u16)(SP_entry - 1)] = P_IOC_Attrib;                     // 06AE62
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0xF) goto L_06AE68;     // 06AE65
    arg_0 = 0;                                                   // 06AE67
L_06AE68:
    if (arg_1 == 0) goto L_06AE72;     // 06AE6A
    t4 = 0;                                                      // 06AE6E
    t5 = arg_0 & 0xF;                                            // 06AE6E
    t6 = 1;                                                      // 06AE6E
    t7 = (arg_0 & 0xF) == 0;                                     // 06AE6E
    R3 = t5;                                                     // 06AE6E
    R4 = t6;                                                     // 06AE6E
    flag_N = t4;                                                 // 06AE6E
    flag_Z = t7;                                                 // 06AE6E
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE6E */                  // 06AE6E
    local_1 = R4 | local_1;                                      // 06AE70
    goto L_06AE7A;                                         // 06AE71
L_06AE72:
    t11 = 0;                                                     // 06AE75
    t12 = arg_0 & 0xF;                                           // 06AE75
    t13 = 1;                                                     // 06AE75
    t14 = (arg_0 & 0xF) == 0;                                    // 06AE75
    R3 = t12;                                                    // 06AE75
    R4 = t13;                                                    // 06AE75
    flag_N = t11;                                                // 06AE75
    flag_Z = t14;                                                // 06AE75
    R4 = lsft_lsl(R4, R3);  /* exact: 06AE75 */                  // 06AE75
    local_1 = (R4 ^ 0xFFFF) & local_1;                           // 06AE79
L_06AE7A:
    t18 = local_1;                                               // 06AE7F
    P_IOC_Attrib = local_1;                                      // 06AE7F
    R2 = t18;                                                    // 06AE81
    return;                                                     // 06AE81
}

// prologue, 78 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AEA0(void)
{
    frame_0 = BP;                                                // 06AEA0
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06AEA7
    mem[(u16)(SP_entry - 1)] = 0;                                // 06AEAB
    F_06ADF1(local_2);                                           // 06AEAC
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06AEB1
    mem[(u16)(SP_entry - 1)] = 0;                                // 06AEB5
    F_06ADF1(local_2);                                           // 06AEB6
    io_705B = 0;                                                 // 06AEBD
    io_7050 = 0x2087;                                            // 06AEC4
    io_705B = mem[(u16)(SP_entry - 1 + 4)];                      // 06AECA
    io_7050 = 0x2087;                                            // 06AED1
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06AED5
    mem[(u16)(SP_entry - 1)] = 1;                                // 06AED9
    F_06ADF1(local_2);                                           // 06AEDA
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06AEDF
    mem[(u16)(SP_entry - 1)] = 1;                                // 06AEE3
    F_06ADF1(local_2);                                           // 06AEE4
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AEE7
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AEE7
}

// prologue, 236 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AEE8(void)
{
    frame_0 = BP;                                                // 06AEE8
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06AEEF
    mem[(u16)(SP_entry - 1)] = 0;                                // 06AEF3
    F_06ADF1(local_2);                                           // 06AEF4
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06AEF9
    mem[(u16)(SP_entry - 1)] = 0;                                // 06AEFD
    F_06ADF1(local_2);                                           // 06AEFE
    io_705B = mem[(u16)(SP_entry - 1 + 4)];                      // 06AF05
    io_7050 = 0x20A3;                                            // 06AF0C
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06AF10
    mem[(u16)(SP_entry - 1)] = 1;                                // 06AF14
    F_06ADF1(local_2);                                           // 06AF15
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06AF1A
    mem[(u16)(SP_entry - 1)] = 1;                                // 06AF1E
    F_06ADF1(local_2);                                           // 06AF1F
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AF22
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AF22
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AF23(void)
{
    frame_0 = BP;                                                // 06AF23
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06AF35;     // 06AF28
    io_7050 = io_7050 | 1;                                       // 06AF33
    goto L_06AF41;                                         // 06AF34
L_06AF35:
    io_7050 = io_7050 & 0xFFFE;                                  // 06AF40
L_06AF41:
    return;                                                     // 06AF41
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AF42(void)
{
    frame_0 = BP;                                                // 06AF42
    io_7050 = io_7050 & 0xFFF1;                                  // 06AF50
    io_7050 = io_7050 | mem[(u16)(SP_entry - 1 + 4)];            // 06AF5B
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AF5C
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AF5C
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AF5D(void)
{
    frame_0 = BP;                                                // 06AF5D
    io_7050 = io_7050 & 0xFF0F;                                  // 06AF6B
    io_7050 = io_7050 | mem[(u16)(SP_entry - 1 + 4)];            // 06AF76
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AF77
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AF77
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AF78(void)
{
    frame_0 = BP;                                                // 06AF78
    io_7050 = io_7050 & 0xFF0F;                                  // 06AF86
    io_7050 = io_7050 | mem[(u16)(SP_entry - 1 + 4)] | 1;        // 06AF92
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AF93
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AF93
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AF94(void)
{
    frame_0 = BP;                                                // 06AF94
    io_7050 = (mem[(u16)(SP_entry - 1 + 4)] ^ 0xFFFF) & io_7050; // 06AFA4
    io_7050 = mem[(u16)(SP_entry - 1 + 4)] & mem[(u16)(SP_entry - 1 + 5)] | io_7050; // 06AFB1
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06AFB2
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06AFB2
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AFB3(void)
{
    frame_0 = BP;                                                // 06AFB3
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06AFC6;     // 06AFB8
    io_7050 = io_7050 | 0x1000;                                  // 06AFC4
    goto L_06AFD2;                                         // 06AFC5
L_06AFC6:
    io_7050 = io_7050 & 0xEFFF;                                  // 06AFD1
L_06AFD2:
    return;                                                     // 06AFD2
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AFD3(void)
{
    frame_0 = BP;                                                // 06AFD3
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06AFE6;     // 06AFD8
    io_7050 = io_7050 | 0x2000;                                  // 06AFE4
    goto L_06AFF2;                                         // 06AFE5
L_06AFE6:
    io_7050 = io_7050 & 0xDFFF;                                  // 06AFF1
L_06AFF2:
    return;                                                     // 06AFF2
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06AFF3(void)
{
    frame_0 = BP;                                                // 06AFF3
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06B006;     // 06AFF8
    io_7050 = io_7050 | 0x4000;                                  // 06B004
    goto L_06B012;                                         // 06B005
L_06B006:
    io_7050 = io_7050 & 0xBFFF;                                  // 06B011
L_06B012:
    return;                                                     // 06B012
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06B013(void)
{
    frame_0 = BP;                                                // 06B013
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06B026;     // 06B018
    io_7050 = io_7050 | 0x8000;                                  // 06B024
    goto L_06B032;                                         // 06B025
L_06B026:
    io_7050 = io_7050 & 0x7FFF;                                  // 06B031
L_06B032:
    return;                                                     // 06B032
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06B033(void)
{
    frame_0 = BP;                                                // 06B033
    io_7059 = io_7059 | 0x80;                                    // 06B041
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B046
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B04A
    F_06AE30(local_2);                                           // 06B04B
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B050
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B054
    F_06AE59(local_2);                                           // 06B055
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B05A
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B05E
    F_06ADF1(local_2);                                           // 06B05F
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B064
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B068
    F_06AE30(local_2);                                           // 06B069
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B06E
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B072
    F_06AE59(local_2);                                           // 06B073
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B078
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B07C
    F_06ADF1(local_2);                                           // 06B07D
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B083
    F_06ADC3();                                                  // 06B084
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B08A
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B08E
    F_06ADF1(local_2);                                           // 06B08F
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 06B095
    F_06ADC3();                                                  // 06B096
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B09C
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B0A0
    F_06ADF1(local_2);                                           // 06B0A1
    mem[(u16)(SP_entry - 1)] = 0x32;                             // 06B0A7
    F_06ADC3();                                                  // 06B0A8
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B0AD
    F_06AEA0();                                                  // 06B0AE
    io_7051 = 0xEF;                                              // 06B0B6
    io_7055 = 0x13F;                                             // 06B0BD
    io_7052 = 0x14;                                              // 06B0C3
    io_7053 = 5;                                                 // 06B0C9
    io_7056 = 3;                                                 // 06B0CF
    io_7057 = 3;                                                 // 06B0D5
    io_706C = 0;                                                 // 06B0DB
    io_706D = 0xA0;                                              // 06B0E2
    io_706E = 0;                                                 // 06B0E8
    io_706F = 0x7F;                                              // 06B0EF
    mem[(u16)(SP_entry - 1)] = 0x11;                             // 06B0F3
    F_06AEA0();                                                  // 06B0F4
    mem[(u16)(SP_entry - 1)] = 0x78;                             // 06B0FA
    F_06ADC3();                                                  // 06B0FB
    mem[(u16)(SP_entry - 1)] = 0x26;                             // 06B100
    F_06AEA0();                                                  // 06B101
    mem[(u16)(SP_entry - 1)] = 4;                                // 06B106
    F_06AEE8();                                                  // 06B107
    mem[(u16)(SP_entry - 1)] = 0xEC;                             // 06B10D
    F_06AEA0();                                                  // 06B10E
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 06B113
    F_06AEE8();                                                  // 06B114
    mem[(u16)(SP_entry - 1)] = 0xB1;                             // 06B11A
    F_06AEA0();                                                  // 06B11B
    mem[(u16)(SP_entry - 1)] = 8;                                // 06B120
    F_06AEE8();                                                  // 06B121
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B126
    F_06AEE8();                                                  // 06B127
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B12D
    F_06AEA0();                                                  // 06B12E
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B133
    F_06AEE8();                                                  // 06B134
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B139
    F_06AEE8();                                                  // 06B13A
    mem[(u16)(SP_entry - 1)] = 0xC1;                             // 06B140
    F_06AEA0();                                                  // 06B141
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B146
    F_06AEE8();                                                  // 06B147
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B14D
    F_06AEA0();                                                  // 06B14E
    mem[(u16)(SP_entry - 1)] = 0x4C;                             // 06B154
    F_06AEE8();                                                  // 06B155
    mem[(u16)(SP_entry - 1)] = 0x5E;                             // 06B15B
    F_06AEE8();                                                  // 06B15C
    mem[(u16)(SP_entry - 1)] = 0xC7;                             // 06B162
    F_06AEA0();                                                  // 06B163
    mem[(u16)(SP_entry - 1)] = 0xB8;                             // 06B169
    F_06AEE8();                                                  // 06B16A
    mem[(u16)(SP_entry - 1)] = 0x3A;                             // 06B16F
    F_06AEA0();                                                  // 06B170
    mem[(u16)(SP_entry - 1)] = 5;                                // 06B175
    F_06AEE8();                                                  // 06B176
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06B17B
    F_06AEA0();                                                  // 06B17C
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B181
    F_06AEE8();                                                  // 06B182
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B187
    F_06AEE8();                                                  // 06B188
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B18D
    F_06AEE8();                                                  // 06B18E
    mem[(u16)(SP_entry - 1)] = 0x7F;                             // 06B194
    F_06AEE8();                                                  // 06B195
    mem[(u16)(SP_entry - 1)] = 0x2B;                             // 06B19A
    F_06AEA0();                                                  // 06B19B
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B1A0
    F_06AEE8();                                                  // 06B1A1
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B1A6
    F_06AEE8();                                                  // 06B1A7
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B1AC
    F_06AEE8();                                                  // 06B1AD
    mem[(u16)(SP_entry - 1)] = 0x9F;                             // 06B1B3
    F_06AEE8();                                                  // 06B1B4
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B1B9
    F_06AEA0();                                                  // 06B1BA
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B1C0
    F_06AEE8();                                                  // 06B1C1
    mem[(u16)(SP_entry - 1)] = 0xB7;                             // 06B1C7
    F_06AEA0();                                                  // 06B1C8
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B1CD
    F_06AEE8();                                                  // 06B1CE
    mem[(u16)(SP_entry - 1)] = 0xF2;                             // 06B1D4
    F_06AEA0();                                                  // 06B1D5
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B1DA
    F_06AEE8();                                                  // 06B1DB
    mem[(u16)(SP_entry - 1)] = 0xE0;                             // 06B1E1
    F_06AEA0();                                                  // 06B1E2
    mem[(u16)(SP_entry - 1)] = 0x3F;                             // 06B1E7
    F_06AEE8();                                                  // 06B1E8
    mem[(u16)(SP_entry - 1)] = 0x22;                             // 06B1ED
    F_06AEE8();                                                  // 06B1EE
    mem[(u16)(SP_entry - 1)] = 0x20;                             // 06B1F3
    F_06AEE8();                                                  // 06B1F4
    mem[(u16)(SP_entry - 1)] = 0x30;                             // 06B1F9
    F_06AEE8();                                                  // 06B1FA
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06B1FF
    F_06AEE8();                                                  // 06B200
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 06B205
    F_06AEE8();                                                  // 06B206
    mem[(u16)(SP_entry - 1)] = 0x4E;                             // 06B20C
    F_06AEE8();                                                  // 06B20D
    mem[(u16)(SP_entry - 1)] = 0xB7;                             // 06B213
    F_06AEE8();                                                  // 06B214
    mem[(u16)(SP_entry - 1)] = 0x3C;                             // 06B219
    F_06AEE8();                                                  // 06B21A
    mem[(u16)(SP_entry - 1)] = 0x19;                             // 06B21F
    F_06AEE8();                                                  // 06B220
    mem[(u16)(SP_entry - 1)] = 0x22;                             // 06B225
    F_06AEE8();                                                  // 06B226
    mem[(u16)(SP_entry - 1)] = 0x1E;                             // 06B22B
    F_06AEE8();                                                  // 06B22C
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B231
    F_06AEE8();                                                  // 06B232
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B237
    F_06AEE8();                                                  // 06B238
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B23D
    F_06AEE8();                                                  // 06B23E
    mem[(u16)(SP_entry - 1)] = 0xE1;                             // 06B244
    F_06AEA0();                                                  // 06B245
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B24A
    F_06AEE8();                                                  // 06B24B
    mem[(u16)(SP_entry - 1)] = 0x1B;                             // 06B250
    F_06AEE8();                                                  // 06B251
    mem[(u16)(SP_entry - 1)] = 0x1F;                             // 06B256
    F_06AEE8();                                                  // 06B257
    mem[(u16)(SP_entry - 1)] = 0xF;                              // 06B25C
    F_06AEE8();                                                  // 06B25D
    mem[(u16)(SP_entry - 1)] = 0x16;                             // 06B262
    F_06AEE8();                                                  // 06B263
    mem[(u16)(SP_entry - 1)] = 0x13;                             // 06B268
    F_06AEE8();                                                  // 06B269
    mem[(u16)(SP_entry - 1)] = 0x31;                             // 06B26E
    F_06AEE8();                                                  // 06B26F
    mem[(u16)(SP_entry - 1)] = 0x84;                             // 06B275
    F_06AEE8();                                                  // 06B276
    mem[(u16)(SP_entry - 1)] = 0x43;                             // 06B27C
    F_06AEE8();                                                  // 06B27D
    mem[(u16)(SP_entry - 1)] = 6;                                // 06B282
    F_06AEE8();                                                  // 06B283
    mem[(u16)(SP_entry - 1)] = 0x1D;                             // 06B288
    F_06AEE8();                                                  // 06B289
    mem[(u16)(SP_entry - 1)] = 0x21;                             // 06B28E
    F_06AEE8();                                                  // 06B28F
    mem[(u16)(SP_entry - 1)] = 0x3D;                             // 06B294
    F_06AEE8();                                                  // 06B295
    mem[(u16)(SP_entry - 1)] = 0x3E;                             // 06B29A
    F_06AEE8();                                                  // 06B29B
    mem[(u16)(SP_entry - 1)] = 0x3F;                             // 06B2A0
    F_06AEE8();                                                  // 06B2A1
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06B2A6
    F_06AEA0();                                                  // 06B2A7
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06B2AC
    F_06AEA0();                                                  // 06B2AD
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06B2B0
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06B2B0
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06B2B1(void)
{
    frame_0 = BP;                                                // 06B2B1
    io_7059 = io_7059 | 0x80;                                    // 06B2BF
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B2C4
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2C8
    F_06AE30(local_2);                                           // 06B2C9
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B2CE
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2D2
    F_06AE59(local_2);                                           // 06B2D3
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B2D8
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2DC
    F_06ADF1(local_2);                                           // 06B2DD
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B2E2
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2E6
    F_06AE30(local_2);                                           // 06B2E7
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B2EC
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2F0
    F_06AE59(local_2);                                           // 06B2F1
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B2F6
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B2FA
    F_06ADF1(local_2);                                           // 06B2FB
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B301
    F_06ADC3();                                                  // 06B302
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B308
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B30C
    F_06ADF1(local_2);                                           // 06B30D
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 06B313
    F_06ADC3();                                                  // 06B314
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B31A
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B31E
    F_06ADF1(local_2);                                           // 06B31F
    mem[(u16)(SP_entry - 1)] = 0x32;                             // 06B325
    F_06ADC3();                                                  // 06B326
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B32B
    F_06AEA0();                                                  // 06B32C
    io_7051 = 0xEF;                                              // 06B334
    io_7055 = 0x13F;                                             // 06B33B
    io_7052 = 0x14;                                              // 06B341
    io_7053 = 5;                                                 // 06B347
    io_7056 = 3;                                                 // 06B34D
    io_7057 = 3;                                                 // 06B353
    io_706C = 0;                                                 // 06B359
    io_706D = 0xA0;                                              // 06B360
    io_706E = 0;                                                 // 06B366
    io_706F = 0x7F;                                              // 06B36D
    mem[(u16)(SP_entry - 1)] = 0x11;                             // 06B371
    F_06AEA0();                                                  // 06B372
    mem[(u16)(SP_entry - 1)] = 0x78;                             // 06B378
    F_06ADC3();                                                  // 06B379
    mem[(u16)(SP_entry - 1)] = 0x26;                             // 06B37E
    F_06AEA0();                                                  // 06B37F
    mem[(u16)(SP_entry - 1)] = 4;                                // 06B384
    F_06AEE8();                                                  // 06B385
    mem[(u16)(SP_entry - 1)] = 0xEC;                             // 06B38B
    F_06AEA0();                                                  // 06B38C
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 06B391
    F_06AEE8();                                                  // 06B392
    mem[(u16)(SP_entry - 1)] = 0xB1;                             // 06B398
    F_06AEA0();                                                  // 06B399
    mem[(u16)(SP_entry - 1)] = 8;                                // 06B39E
    F_06AEE8();                                                  // 06B39F
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B3A4
    F_06AEE8();                                                  // 06B3A5
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B3AB
    F_06AEA0();                                                  // 06B3AC
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B3B1
    F_06AEE8();                                                  // 06B3B2
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B3B7
    F_06AEE8();                                                  // 06B3B8
    mem[(u16)(SP_entry - 1)] = 0xC1;                             // 06B3BE
    F_06AEA0();                                                  // 06B3BF
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B3C4
    F_06AEE8();                                                  // 06B3C5
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B3CB
    F_06AEA0();                                                  // 06B3CC
    mem[(u16)(SP_entry - 1)] = 0x4C;                             // 06B3D2
    F_06AEE8();                                                  // 06B3D3
    mem[(u16)(SP_entry - 1)] = 0x5E;                             // 06B3D9
    F_06AEE8();                                                  // 06B3DA
    mem[(u16)(SP_entry - 1)] = 0xC7;                             // 06B3E0
    F_06AEA0();                                                  // 06B3E1
    mem[(u16)(SP_entry - 1)] = 0xB8;                             // 06B3E7
    F_06AEE8();                                                  // 06B3E8
    mem[(u16)(SP_entry - 1)] = 0x3A;                             // 06B3ED
    F_06AEA0();                                                  // 06B3EE
    mem[(u16)(SP_entry - 1)] = 5;                                // 06B3F3
    F_06AEE8();                                                  // 06B3F4
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06B3F9
    F_06AEA0();                                                  // 06B3FA
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B3FF
    F_06AEE8();                                                  // 06B400
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B405
    F_06AEE8();                                                  // 06B406
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B40B
    F_06AEE8();                                                  // 06B40C
    mem[(u16)(SP_entry - 1)] = 0x7F;                             // 06B412
    F_06AEE8();                                                  // 06B413
    mem[(u16)(SP_entry - 1)] = 0x2B;                             // 06B418
    F_06AEA0();                                                  // 06B419
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B41E
    F_06AEE8();                                                  // 06B41F
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B424
    F_06AEE8();                                                  // 06B425
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B42A
    F_06AEE8();                                                  // 06B42B
    mem[(u16)(SP_entry - 1)] = 0x9F;                             // 06B431
    F_06AEE8();                                                  // 06B432
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B437
    F_06AEA0();                                                  // 06B438
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B43E
    F_06AEE8();                                                  // 06B43F
    mem[(u16)(SP_entry - 1)] = 0xB7;                             // 06B445
    F_06AEA0();                                                  // 06B446
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B44B
    F_06AEE8();                                                  // 06B44C
    mem[(u16)(SP_entry - 1)] = 0xF2;                             // 06B452
    F_06AEA0();                                                  // 06B453
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B458
    F_06AEE8();                                                  // 06B459
    mem[(u16)(SP_entry - 1)] = 0xE0;                             // 06B45F
    F_06AEA0();                                                  // 06B460
    mem[(u16)(SP_entry - 1)] = 0x3F;                             // 06B465
    F_06AEE8();                                                  // 06B466
    mem[(u16)(SP_entry - 1)] = 0x22;                             // 06B46B
    F_06AEE8();                                                  // 06B46C
    mem[(u16)(SP_entry - 1)] = 0x20;                             // 06B471
    F_06AEE8();                                                  // 06B472
    mem[(u16)(SP_entry - 1)] = 0x30;                             // 06B477
    F_06AEE8();                                                  // 06B478
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06B47D
    F_06AEE8();                                                  // 06B47E
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 06B483
    F_06AEE8();                                                  // 06B484
    mem[(u16)(SP_entry - 1)] = 0x4E;                             // 06B48A
    F_06AEE8();                                                  // 06B48B
    mem[(u16)(SP_entry - 1)] = 0xB7;                             // 06B491
    F_06AEE8();                                                  // 06B492
    mem[(u16)(SP_entry - 1)] = 0x3C;                             // 06B497
    F_06AEE8();                                                  // 06B498
    mem[(u16)(SP_entry - 1)] = 0x19;                             // 06B49D
    F_06AEE8();                                                  // 06B49E
    mem[(u16)(SP_entry - 1)] = 0x22;                             // 06B4A3
    F_06AEE8();                                                  // 06B4A4
    mem[(u16)(SP_entry - 1)] = 0x1E;                             // 06B4A9
    F_06AEE8();                                                  // 06B4AA
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B4AF
    F_06AEE8();                                                  // 06B4B0
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B4B5
    F_06AEE8();                                                  // 06B4B6
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B4BB
    F_06AEE8();                                                  // 06B4BC
    mem[(u16)(SP_entry - 1)] = 0xE1;                             // 06B4C2
    F_06AEA0();                                                  // 06B4C3
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B4C8
    F_06AEE8();                                                  // 06B4C9
    mem[(u16)(SP_entry - 1)] = 0x1B;                             // 06B4CE
    F_06AEE8();                                                  // 06B4CF
    mem[(u16)(SP_entry - 1)] = 0x1F;                             // 06B4D4
    F_06AEE8();                                                  // 06B4D5
    mem[(u16)(SP_entry - 1)] = 0xF;                              // 06B4DA
    F_06AEE8();                                                  // 06B4DB
    mem[(u16)(SP_entry - 1)] = 0x16;                             // 06B4E0
    F_06AEE8();                                                  // 06B4E1
    mem[(u16)(SP_entry - 1)] = 0x13;                             // 06B4E6
    F_06AEE8();                                                  // 06B4E7
    mem[(u16)(SP_entry - 1)] = 0x31;                             // 06B4EC
    F_06AEE8();                                                  // 06B4ED
    mem[(u16)(SP_entry - 1)] = 0x84;                             // 06B4F3
    F_06AEE8();                                                  // 06B4F4
    mem[(u16)(SP_entry - 1)] = 0x43;                             // 06B4FA
    F_06AEE8();                                                  // 06B4FB
    mem[(u16)(SP_entry - 1)] = 6;                                // 06B500
    F_06AEE8();                                                  // 06B501
    mem[(u16)(SP_entry - 1)] = 0x1D;                             // 06B506
    F_06AEE8();                                                  // 06B507
    mem[(u16)(SP_entry - 1)] = 0x21;                             // 06B50C
    F_06AEE8();                                                  // 06B50D
    mem[(u16)(SP_entry - 1)] = 0x3D;                             // 06B512
    F_06AEE8();                                                  // 06B513
    mem[(u16)(SP_entry - 1)] = 0x3E;                             // 06B518
    F_06AEE8();                                                  // 06B519
    mem[(u16)(SP_entry - 1)] = 0x3F;                             // 06B51E
    F_06AEE8();                                                  // 06B51F
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06B524
    F_06AEA0();                                                  // 06B525
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06B52A
    F_06AEA0();                                                  // 06B52B
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06B52E
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06B52E
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06B52F(void)
{
    frame_0 = BP;                                                // 06B52F
    io_7059 = io_7059 | 0x80;                                    // 06B53D
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B542
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B546
    F_06AE30(local_2);                                           // 06B547
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B54C
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B550
    F_06AE59(local_2);                                           // 06B551
    mem[(u16)(SP_entry - 1 - 1)] = 5;                            // 06B556
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B55A
    F_06ADF1(local_2);                                           // 06B55B
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B560
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B564
    F_06AE30(local_2);                                           // 06B565
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B56A
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B56E
    F_06AE59(local_2);                                           // 06B56F
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B574
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B578
    F_06ADF1(local_2);                                           // 06B579
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B57F
    F_06ADC3();                                                  // 06B580
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B586
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B58A
    F_06ADF1(local_2);                                           // 06B58B
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 06B591
    F_06ADC3();                                                  // 06B592
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B598
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B59C
    F_06ADF1(local_2);                                           // 06B59D
    mem[(u16)(SP_entry - 1)] = 0x32;                             // 06B5A3
    F_06ADC3();                                                  // 06B5A4
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B5A9
    F_06AEA0();                                                  // 06B5AA
    io_7051 = 0xEF;                                              // 06B5B2
    io_7055 = 0x13F;                                             // 06B5B9
    io_7052 = 0x14;                                              // 06B5BF
    io_7053 = 5;                                                 // 06B5C5
    io_7056 = 3;                                                 // 06B5CB
    io_7057 = 3;                                                 // 06B5D1
    io_706C = 0;                                                 // 06B5D7
    io_706D = 0x80;                                              // 06B5DE
    io_706E = 0;                                                 // 06B5E4
    io_706F = 0x7F;                                              // 06B5EB
    mem[(u16)(SP_entry - 1)] = 0x11;                             // 06B5EF
    F_06AEA0();                                                  // 06B5F0
    mem[(u16)(SP_entry - 1)] = 0x78;                             // 06B5F6
    F_06ADC3();                                                  // 06B5F7
    mem[(u16)(SP_entry - 1)] = 0xB1;                             // 06B5FD
    F_06AEA0();                                                  // 06B5FE
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B603
    F_06AEE8();                                                  // 06B604
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B609
    F_06AEE8();                                                  // 06B60A
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B60F
    F_06AEE8();                                                  // 06B610
    mem[(u16)(SP_entry - 1)] = 0xB2;                             // 06B616
    F_06AEA0();                                                  // 06B617
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B61C
    F_06AEE8();                                                  // 06B61D
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B622
    F_06AEE8();                                                  // 06B623
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B628
    F_06AEE8();                                                  // 06B629
    mem[(u16)(SP_entry - 1)] = 0xB3;                             // 06B62F
    F_06AEA0();                                                  // 06B630
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B635
    F_06AEE8();                                                  // 06B636
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B63B
    F_06AEE8();                                                  // 06B63C
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B641
    F_06AEE8();                                                  // 06B642
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B647
    F_06AEE8();                                                  // 06B648
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B64D
    F_06AEE8();                                                  // 06B64E
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B653
    F_06AEE8();                                                  // 06B654
    mem[(u16)(SP_entry - 1)] = 0xB4;                             // 06B65A
    F_06AEA0();                                                  // 06B65B
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B660
    F_06AEE8();                                                  // 06B661
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B667
    F_06AEA0();                                                  // 06B668
    mem[(u16)(SP_entry - 1)] = 0xA2;                             // 06B66E
    F_06AEE8();                                                  // 06B66F
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B674
    F_06AEE8();                                                  // 06B675
    mem[(u16)(SP_entry - 1)] = 0x84;                             // 06B67B
    F_06AEE8();                                                  // 06B67C
    mem[(u16)(SP_entry - 1)] = 0xC1;                             // 06B682
    F_06AEA0();                                                  // 06B683
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B689
    F_06AEE8();                                                  // 06B68A
    mem[(u16)(SP_entry - 1)] = 0xC2;                             // 06B690
    F_06AEA0();                                                  // 06B691
    mem[(u16)(SP_entry - 1)] = 0xD;                              // 06B696
    F_06AEE8();                                                  // 06B697
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B69C
    F_06AEE8();                                                  // 06B69D
    mem[(u16)(SP_entry - 1)] = 0xC3;                             // 06B6A3
    F_06AEA0();                                                  // 06B6A4
    mem[(u16)(SP_entry - 1)] = 0x8D;                             // 06B6AA
    F_06AEE8();                                                  // 06B6AB
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06B6B0
    F_06AEE8();                                                  // 06B6B1
    mem[(u16)(SP_entry - 1)] = 0xC4;                             // 06B6B7
    F_06AEA0();                                                  // 06B6B8
    mem[(u16)(SP_entry - 1)] = 0x8D;                             // 06B6BE
    F_06AEE8();                                                  // 06B6BF
    mem[(u16)(SP_entry - 1)] = 0xEE;                             // 06B6C5
    F_06AEE8();                                                  // 06B6C6
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B6CC
    F_06AEA0();                                                  // 06B6CD
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B6D2
    F_06AEE8();                                                  // 06B6D3
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B6D8
    F_06AEA0();                                                  // 06B6D9
    mem[(u16)(SP_entry - 1)] = 0xC8;                             // 06B6DF
    F_06AEE8();                                                  // 06B6E0
    mem[(u16)(SP_entry - 1)] = 0xE0;                             // 06B6E6
    F_06AEA0();                                                  // 06B6E7
    mem[(u16)(SP_entry - 1)] = 0x12;                             // 06B6EC
    F_06AEE8();                                                  // 06B6ED
    mem[(u16)(SP_entry - 1)] = 0x1C;                             // 06B6F2
    F_06AEE8();                                                  // 06B6F3
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B6F8
    F_06AEE8();                                                  // 06B6F9
    mem[(u16)(SP_entry - 1)] = 0x18;                             // 06B6FE
    F_06AEE8();                                                  // 06B6FF
    mem[(u16)(SP_entry - 1)] = 0x33;                             // 06B704
    F_06AEE8();                                                  // 06B705
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06B70A
    F_06AEE8();                                                  // 06B70B
    mem[(u16)(SP_entry - 1)] = 0x25;                             // 06B710
    F_06AEE8();                                                  // 06B711
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B716
    F_06AEE8();                                                  // 06B717
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B71C
    F_06AEE8();                                                  // 06B71D
    mem[(u16)(SP_entry - 1)] = 0x27;                             // 06B722
    F_06AEE8();                                                  // 06B723
    mem[(u16)(SP_entry - 1)] = 0x2F;                             // 06B728
    F_06AEE8();                                                  // 06B729
    mem[(u16)(SP_entry - 1)] = 0x3C;                             // 06B72E
    F_06AEE8();                                                  // 06B72F
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B734
    F_06AEE8();                                                  // 06B735
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B73A
    F_06AEE8();                                                  // 06B73B
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B740
    F_06AEE8();                                                  // 06B741
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B746
    F_06AEE8();                                                  // 06B747
    mem[(u16)(SP_entry - 1)] = 0xE1;                             // 06B74D
    F_06AEA0();                                                  // 06B74E
    mem[(u16)(SP_entry - 1)] = 0x12;                             // 06B753
    F_06AEE8();                                                  // 06B754
    mem[(u16)(SP_entry - 1)] = 0x1C;                             // 06B759
    F_06AEE8();                                                  // 06B75A
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B75F
    F_06AEE8();                                                  // 06B760
    mem[(u16)(SP_entry - 1)] = 0x18;                             // 06B765
    F_06AEE8();                                                  // 06B766
    mem[(u16)(SP_entry - 1)] = 0x2D;                             // 06B76B
    F_06AEE8();                                                  // 06B76C
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B771
    F_06AEE8();                                                  // 06B772
    mem[(u16)(SP_entry - 1)] = 0x23;                             // 06B777
    F_06AEE8();                                                  // 06B778
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B77D
    F_06AEE8();                                                  // 06B77E
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B783
    F_06AEE8();                                                  // 06B784
    mem[(u16)(SP_entry - 1)] = 0x26;                             // 06B789
    F_06AEE8();                                                  // 06B78A
    mem[(u16)(SP_entry - 1)] = 0x2F;                             // 06B78F
    F_06AEE8();                                                  // 06B790
    mem[(u16)(SP_entry - 1)] = 0x3B;                             // 06B795
    F_06AEE8();                                                  // 06B796
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B79B
    F_06AEE8();                                                  // 06B79C
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B7A1
    F_06AEE8();                                                  // 06B7A2
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B7A7
    F_06AEE8();                                                  // 06B7A8
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B7AD
    F_06AEE8();                                                  // 06B7AE
    mem[(u16)(SP_entry - 1)] = 0x3A;                             // 06B7B3
    F_06AEA0();                                                  // 06B7B4
    mem[(u16)(SP_entry - 1)] = 5;                                // 06B7B9
    F_06AEE8();                                                  // 06B7BA
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06B7BF
    F_06AEA0();                                                  // 06B7C0
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06B7C5
    F_06AEA0();                                                  // 06B7C6
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B7CB
    F_06AEE8();                                                  // 06B7CC
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B7D1
    F_06AEE8();                                                  // 06B7D2
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B7D7
    F_06AEE8();                                                  // 06B7D8
    mem[(u16)(SP_entry - 1)] = 0x81;                             // 06B7DE
    F_06AEE8();                                                  // 06B7DF
    mem[(u16)(SP_entry - 1)] = 0x2B;                             // 06B7E4
    F_06AEA0();                                                  // 06B7E5
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B7EA
    F_06AEE8();                                                  // 06B7EB
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B7F0
    F_06AEE8();                                                  // 06B7F1
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B7F6
    F_06AEE8();                                                  // 06B7F7
    mem[(u16)(SP_entry - 1)] = 0x82;                             // 06B7FD
    F_06AEE8();                                                  // 06B7FE
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06B803
    F_06AEA0();                                                  // 06B804
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06B807
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06B807
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06B808(void)
{
    frame_0 = BP;                                                // 06B808
    io_7059 = io_7059 | 0x80;                                    // 06B816
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B81B
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B81F
    F_06AE30(local_2);                                           // 06B820
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B825
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B829
    F_06AE59(local_2);                                           // 06B82A
    mem[(u16)(SP_entry - 1 - 1)] = 9;                            // 06B82F
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B833
    F_06ADF1(local_2);                                           // 06B834
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B839
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B83D
    F_06AE30(local_2);                                           // 06B83E
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B843
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B847
    F_06AE59(local_2);                                           // 06B848
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B84D
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B851
    F_06ADF1(local_2);                                           // 06B852
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B858
    F_06ADC3();                                                  // 06B859
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B85F
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B863
    F_06ADF1(local_2);                                           // 06B864
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 06B86A
    F_06ADC3();                                                  // 06B86B
    mem[(u16)(SP_entry - 1 - 1)] = 0xD;                          // 06B871
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B875
    F_06ADF1(local_2);                                           // 06B876
    mem[(u16)(SP_entry - 1)] = 0x32;                             // 06B87C
    F_06ADC3();                                                  // 06B87D
    mem[(u16)(SP_entry - 1)] = 0x78;                             // 06B883
    F_06ADC3();                                                  // 06B884
    mem[(u16)(SP_entry - 1)] = 1;                                // 06B889
    F_06AEA0();                                                  // 06B88A
    io_7051 = 0xEF;                                              // 06B892
    io_7055 = 0x13F;                                             // 06B899
    io_7052 = 0x14;                                              // 06B89F
    io_7053 = 5;                                                 // 06B8A5
    io_7056 = 3;                                                 // 06B8AB
    io_7057 = 3;                                                 // 06B8B1
    io_706C = 0;                                                 // 06B8B7
    io_706D = 0x80;                                              // 06B8BE
    io_706E = 0;                                                 // 06B8C4
    io_706F = 0x7F;                                              // 06B8CB
    mem[(u16)(SP_entry - 1)] = 0x11;                             // 06B8CF
    F_06AEA0();                                                  // 06B8D0
    mem[(u16)(SP_entry - 1)] = 0x78;                             // 06B8D6
    F_06ADC3();                                                  // 06B8D7
    mem[(u16)(SP_entry - 1)] = 0xB1;                             // 06B8DD
    F_06AEA0();                                                  // 06B8DE
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B8E3
    F_06AEE8();                                                  // 06B8E4
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B8E9
    F_06AEE8();                                                  // 06B8EA
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B8EF
    F_06AEE8();                                                  // 06B8F0
    mem[(u16)(SP_entry - 1)] = 0xB2;                             // 06B8F6
    F_06AEA0();                                                  // 06B8F7
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B8FC
    F_06AEE8();                                                  // 06B8FD
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B902
    F_06AEE8();                                                  // 06B903
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B908
    F_06AEE8();                                                  // 06B909
    mem[(u16)(SP_entry - 1)] = 0xB3;                             // 06B90F
    F_06AEA0();                                                  // 06B910
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B915
    F_06AEE8();                                                  // 06B916
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B91B
    F_06AEE8();                                                  // 06B91C
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B921
    F_06AEE8();                                                  // 06B922
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B927
    F_06AEE8();                                                  // 06B928
    mem[(u16)(SP_entry - 1)] = 0x35;                             // 06B92D
    F_06AEE8();                                                  // 06B92E
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B933
    F_06AEE8();                                                  // 06B934
    mem[(u16)(SP_entry - 1)] = 0xB4;                             // 06B93A
    F_06AEA0();                                                  // 06B93B
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B940
    F_06AEE8();                                                  // 06B941
    mem[(u16)(SP_entry - 1)] = 0xC0;                             // 06B947
    F_06AEA0();                                                  // 06B948
    mem[(u16)(SP_entry - 1)] = 0xA2;                             // 06B94E
    F_06AEE8();                                                  // 06B94F
    mem[(u16)(SP_entry - 1)] = 2;                                // 06B954
    F_06AEE8();                                                  // 06B955
    mem[(u16)(SP_entry - 1)] = 0x84;                             // 06B95B
    F_06AEE8();                                                  // 06B95C
    mem[(u16)(SP_entry - 1)] = 0xC1;                             // 06B962
    F_06AEA0();                                                  // 06B963
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B969
    F_06AEE8();                                                  // 06B96A
    mem[(u16)(SP_entry - 1)] = 0xC2;                             // 06B970
    F_06AEA0();                                                  // 06B971
    mem[(u16)(SP_entry - 1)] = 0xD;                              // 06B976
    F_06AEE8();                                                  // 06B977
    mem[(u16)(SP_entry - 1)] = 0;                                // 06B97C
    F_06AEE8();                                                  // 06B97D
    mem[(u16)(SP_entry - 1)] = 0xC3;                             // 06B983
    F_06AEA0();                                                  // 06B984
    mem[(u16)(SP_entry - 1)] = 0x8D;                             // 06B98A
    F_06AEE8();                                                  // 06B98B
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06B990
    F_06AEE8();                                                  // 06B991
    mem[(u16)(SP_entry - 1)] = 0xC4;                             // 06B997
    F_06AEA0();                                                  // 06B998
    mem[(u16)(SP_entry - 1)] = 0x8D;                             // 06B99E
    F_06AEE8();                                                  // 06B99F
    mem[(u16)(SP_entry - 1)] = 0xEE;                             // 06B9A5
    F_06AEE8();                                                  // 06B9A6
    mem[(u16)(SP_entry - 1)] = 0xC5;                             // 06B9AC
    F_06AEA0();                                                  // 06B9AD
    mem[(u16)(SP_entry - 1)] = 3;                                // 06B9B2
    F_06AEE8();                                                  // 06B9B3
    mem[(u16)(SP_entry - 1)] = 0x36;                             // 06B9B8
    F_06AEA0();                                                  // 06B9B9
    mem[(u16)(SP_entry - 1)] = 0xC8;                             // 06B9BF
    F_06AEE8();                                                  // 06B9C0
    mem[(u16)(SP_entry - 1)] = 0xE0;                             // 06B9C6
    F_06AEA0();                                                  // 06B9C7
    mem[(u16)(SP_entry - 1)] = 0x12;                             // 06B9CC
    F_06AEE8();                                                  // 06B9CD
    mem[(u16)(SP_entry - 1)] = 0x1C;                             // 06B9D2
    F_06AEE8();                                                  // 06B9D3
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06B9D8
    F_06AEE8();                                                  // 06B9D9
    mem[(u16)(SP_entry - 1)] = 0x18;                             // 06B9DE
    F_06AEE8();                                                  // 06B9DF
    mem[(u16)(SP_entry - 1)] = 0x33;                             // 06B9E4
    F_06AEE8();                                                  // 06B9E5
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06B9EA
    F_06AEE8();                                                  // 06B9EB
    mem[(u16)(SP_entry - 1)] = 0x25;                             // 06B9F0
    F_06AEE8();                                                  // 06B9F1
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B9F6
    F_06AEE8();                                                  // 06B9F7
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06B9FC
    F_06AEE8();                                                  // 06B9FD
    mem[(u16)(SP_entry - 1)] = 0x27;                             // 06BA02
    F_06AEE8();                                                  // 06BA03
    mem[(u16)(SP_entry - 1)] = 0x2F;                             // 06BA08
    F_06AEE8();                                                  // 06BA09
    mem[(u16)(SP_entry - 1)] = 0x3C;                             // 06BA0E
    F_06AEE8();                                                  // 06BA0F
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BA14
    F_06AEE8();                                                  // 06BA15
    mem[(u16)(SP_entry - 1)] = 3;                                // 06BA1A
    F_06AEE8();                                                  // 06BA1B
    mem[(u16)(SP_entry - 1)] = 3;                                // 06BA20
    F_06AEE8();                                                  // 06BA21
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06BA26
    F_06AEE8();                                                  // 06BA27
    mem[(u16)(SP_entry - 1)] = 0xE1;                             // 06BA2D
    F_06AEA0();                                                  // 06BA2E
    mem[(u16)(SP_entry - 1)] = 0x12;                             // 06BA33
    F_06AEE8();                                                  // 06BA34
    mem[(u16)(SP_entry - 1)] = 0x1C;                             // 06BA39
    F_06AEE8();                                                  // 06BA3A
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06BA3F
    F_06AEE8();                                                  // 06BA40
    mem[(u16)(SP_entry - 1)] = 0x18;                             // 06BA45
    F_06AEE8();                                                  // 06BA46
    mem[(u16)(SP_entry - 1)] = 0x2D;                             // 06BA4B
    F_06AEE8();                                                  // 06BA4C
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06BA51
    F_06AEE8();                                                  // 06BA52
    mem[(u16)(SP_entry - 1)] = 0x23;                             // 06BA57
    F_06AEE8();                                                  // 06BA58
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06BA5D
    F_06AEE8();                                                  // 06BA5E
    mem[(u16)(SP_entry - 1)] = 0x28;                             // 06BA63
    F_06AEE8();                                                  // 06BA64
    mem[(u16)(SP_entry - 1)] = 0x26;                             // 06BA69
    F_06AEE8();                                                  // 06BA6A
    mem[(u16)(SP_entry - 1)] = 0x2F;                             // 06BA6F
    F_06AEE8();                                                  // 06BA70
    mem[(u16)(SP_entry - 1)] = 0x3B;                             // 06BA75
    F_06AEE8();                                                  // 06BA76
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BA7B
    F_06AEE8();                                                  // 06BA7C
    mem[(u16)(SP_entry - 1)] = 3;                                // 06BA81
    F_06AEE8();                                                  // 06BA82
    mem[(u16)(SP_entry - 1)] = 3;                                // 06BA87
    F_06AEE8();                                                  // 06BA88
    mem[(u16)(SP_entry - 1)] = 0x10;                             // 06BA8D
    F_06AEE8();                                                  // 06BA8E
    mem[(u16)(SP_entry - 1)] = 0x3A;                             // 06BA93
    F_06AEA0();                                                  // 06BA94
    mem[(u16)(SP_entry - 1)] = 5;                                // 06BA99
    F_06AEE8();                                                  // 06BA9A
    mem[(u16)(SP_entry - 1)] = 0x29;                             // 06BA9F
    F_06AEA0();                                                  // 06BAA0
    mem[(u16)(SP_entry - 1)] = 0x2A;                             // 06BAA5
    F_06AEA0();                                                  // 06BAA6
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BAAB
    F_06AEE8();                                                  // 06BAAC
    mem[(u16)(SP_entry - 1)] = 2;                                // 06BAB1
    F_06AEE8();                                                  // 06BAB2
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BAB7
    F_06AEE8();                                                  // 06BAB8
    mem[(u16)(SP_entry - 1)] = 0x81;                             // 06BABE
    F_06AEE8();                                                  // 06BABF
    mem[(u16)(SP_entry - 1)] = 0x2B;                             // 06BAC4
    F_06AEA0();                                                  // 06BAC5
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BACA
    F_06AEE8();                                                  // 06BACB
    mem[(u16)(SP_entry - 1)] = 3;                                // 06BAD0
    F_06AEE8();                                                  // 06BAD1
    mem[(u16)(SP_entry - 1)] = 0;                                // 06BAD6
    F_06AEE8();                                                  // 06BAD7
    mem[(u16)(SP_entry - 1)] = 0x82;                             // 06BADD
    F_06AEE8();                                                  // 06BADE
    mem[(u16)(SP_entry - 1)] = 0x2C;                             // 06BAE3
    F_06AEA0();                                                  // 06BAE4
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06BAE7
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06BAE7
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06BAE8(void)
{
    frame_0 = BP;                                                // 06BAE8
    io_7050 = 0;                                                 // 06BAF0
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06BAF1
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06BAF1
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06BAF2(void)
{
    frame_0 = BP;                                                // 06BAF2
    F_06BAE8();                                                  // 06BAF5
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06BAFE;     // 06BAF9
    if (arg_0 == 1) goto L_06BB03;     // 06BAFC
    goto L_06BB08;                                         // 06BAFD
L_06BAFE:
    F_06B033();                                                  // 06BAFE
    F_06B2B1();                                                  // 06BB00
    goto L_06BB09;                                         // 06BB02
L_06BB03:
    F_06B52F();                                                  // 06BB03
    F_06B808();                                                  // 06BB05
    goto L_06BB09;                                         // 06BB07
L_06BB08:
    return;                                                     // 06BB08
L_06BB09:
    io_7050 = 0x20C7;                                            // 06BB0F
    R2 = 0x20C7;                                                 // 06BB10
    return;                                                     // 06BB10
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06BB11(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06BB11
    mem[(u16)(SP_entry - 1 - 0x25)] = 0;                         // 06BB16
    mem[(u16)(SP_entry - 1 - 0x29)] = 0;                         // 06BB1B
    mem[(u16)(SP_entry - 1 - 0x28)] = 2;                         // 06BB1F
    mem[(u16)(SP_entry - 1 - 0x27)] = 0xAFFD;                    // 06BB25
    mem[(u16)(SP_entry - 1 - 0x26)] = 9;                         // 06BB26
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BB27
    mem[(u16)(SP_entry - 1 - 0x24)] = 0;                         // 06BB2C
    mem[(u16)(SP_entry - 1 - 0x23)] = 0x20;                      // 06BB2D
    t1 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F; // 06BB35
    t4 = mem[(u16)(SP_entry - 1 - 0x23)];                        // 06BB35
    t6 = mem[(u16)(SP_entry - 1 + 4)] + 1;                       // 06BB35
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BB35
    mem[((t1 + (t6 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t6 + 1)] = t4; // 06BB36
    t11 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 06BB40
    mem[(u16)(SP_entry - 1 - 0x2A)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)]; // 06BB40
    mem[(u16)(SP_entry - 1 - 0x29)] = t11;                       // 06BB41
    mem[(u16)(SP_entry - 1 - 0x28)] = SP_entry - 1 - 0x22;       // 06BB47
    mem[(u16)(SP_entry - 1 - 0x27)] = 0;                         // 06BB48
    mem[(u16)(SP_entry - 1 - 0x26)] = 1;                         // 06BB4C
    R1 = F_075B9A(local_43, local_42, local_41, local_40);       // 06BB4D
    mem[(u16)(SP_entry - 1 - 0x29)] = SP_entry - 1 - 0x11;       // 06BB55
    mem[(u16)(SP_entry - 1 - 0x28)] = 0;                         // 06BB56
    mem[(u16)(SP_entry - 1 - 0x27)] = 0xB00E;                    // 06BB5C
    mem[(u16)(SP_entry - 1 - 0x26)] = 9;                         // 06BB5D
    R1 = F_075D4F(local_42, local_41, local_40, local_39);       // 06BB5E
    mem[(u16)(SP_entry - 1 - 0x29)] = SP_entry - 1 - 0x11;       // 06BB65
    mem[(u16)(SP_entry - 1 - 0x28)] = 0;                         // 06BB66
    mem[(u16)(SP_entry - 1 - 0x27)] = SP_entry - 1 - 0x22;       // 06BB6C
    mem[(u16)(SP_entry - 1 - 0x26)] = 0;                         // 06BB6D
    R1 = F_075D72(local_42, local_41, local_40, local_39);       // 06BB6E
    mem[(u16)(SP_entry - 1 - 0x29)] = 0;                         // 06BB73
    mem[(u16)(SP_entry - 1 - 0x28)] = 3;                         // 06BB77
    mem[(u16)(SP_entry - 1 - 0x27)] = SP_entry - 1 - 0x11;       // 06BB7D
    mem[(u16)(SP_entry - 1 - 0x26)] = 0;                         // 06BB7E
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BB7F
    t14 = (mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFE) & 0x3F; // 06BB89
    t18 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 06BB89
    mem[(u16)(SP_entry - 1 - 0x24)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)]; // 06BB89
    mem[(u16)(SP_entry - 1 - 0x23)] = t18;                       // 06BB8A
    t23 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BB8F
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BB8F
    mem[(u16)(SP_entry - 1 - 0x26)] = t23;                       // 06BB90
    R1 = F_08FE15(local_40, local_39);                           // 06BB91
    mem[(u16)(SP_entry - 1 - 0x25)] = R1;                        // 06BB94
    R1 = F_08F254();  /* register inputs: R2 */                  // 06BB95
    mem[(u16)(SP_entry - 1 - 0x29)] = 0xB015;                    // 06BB9D
    mem[(u16)(SP_entry - 1 - 0x28)] = 9;                         // 06BB9E
    t24 = mem[(u16)(SP_entry - 1 - 0x24)];                       // 06BBA3
    t25 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BBA3
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BBA3
    mem[(u16)(SP_entry - 1 - 0x26)] = t25;                       // 06BBA4
    R2 = t24;                                                    // 06BBA5
    DS = t14;                                                    // 06BBA5
    R1 = F_0785DE(local_42, local_41, local_40, local_39);  /* register inputs: R2 */ // 06BBA5
    mem[(u16)(SP_entry - 1)] = R1;                               // 06BBA8
    R1 = F_08F254();  /* register inputs: R2 */                  // 06BBA9
    mem[(u16)(SP_entry - 1 - 0x29)] = 0xB020;                    // 06BBB1
    mem[(u16)(SP_entry - 1 - 0x28)] = 9;                         // 06BBB2
    t26 = mem[(u16)(SP_entry - 1 - 0x24)];                       // 06BBB7
    t27 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BBB7
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BBB7
    mem[(u16)(SP_entry - 1 - 0x26)] = t27;                       // 06BBB8
    R2 = t26;                                                    // 06BBB9
    R1 = F_0785DE(local_42, local_41, local_40, local_39);  /* register inputs: R2 */ // 06BBB9
    mem[(u16)(SP_entry - 1)] = R1;                               // 06BBBC
    R1 = F_08F254();  /* register inputs: R2 */                  // 06BBBD
    mem[(u16)(SP_entry - 1 - 0x29)] = 0xB02C;                    // 06BBC5
    mem[(u16)(SP_entry - 1 - 0x28)] = 9;                         // 06BBC6
    t28 = mem[(u16)(SP_entry - 1 - 0x24)];                       // 06BBCB
    t29 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BBCB
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BBCB
    mem[(u16)(SP_entry - 1 - 0x26)] = t29;                       // 06BBCC
    R2 = t28;                                                    // 06BBCD
    R1 = F_0785DE(local_42, local_41, local_40, local_39);  /* register inputs: R2 */ // 06BBCD
    mem[(u16)(SP_entry - 1)] = R1;                               // 06BBD0
    R1 = F_08F254();  /* register inputs: R2 */                  // 06BBD1
    mem[(u16)(SP_entry - 1 - 0x29)] = 0xB020;                    // 06BBD9
    mem[(u16)(SP_entry - 1 - 0x28)] = 9;                         // 06BBDA
    t30 = mem[(u16)(SP_entry - 1 - 0x24)];                       // 06BBDF
    t31 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BBDF
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BBDF
    mem[(u16)(SP_entry - 1 - 0x26)] = t31;                       // 06BBE0
    R2 = t30;                                                    // 06BBE1
    R1 = F_0785DE(local_42, local_41, local_40, local_39);  /* register inputs: R2 */ // 06BBE1
    mem[(u16)(SP_entry - 1)] = R1;                               // 06BBE4
    R1 = F_08F254();  /* register inputs: R2 */                  // 06BBE5
    mem[(u16)(SP_entry - 1 - 0x2A)] = SP_entry - 1 - 0x11;       // 06BBED
    mem[(u16)(SP_entry - 1 - 0x29)] = 0;                         // 06BBEE
    mem[(u16)(SP_entry - 1 - 0x28)] = 0xB037;                    // 06BBF4
    mem[(u16)(SP_entry - 1 - 0x27)] = 9;                         // 06BBF5
    mem[(u16)(SP_entry - 1 - 0x26)] = mem[(u16)(SP_entry - 1)];  // 06BBF9
    R1 = F_081380(local_43, local_42, local_41, local_40);       // 06BBFA
    mem[(u16)(SP_entry - 1 - 0x29)] = 0;                         // 06BC00
    mem[(u16)(SP_entry - 1 - 0x28)] = 4;                         // 06BC04
    mem[(u16)(SP_entry - 1 - 0x27)] = SP_entry - 1 - 0x11;       // 06BC0A
    mem[(u16)(SP_entry - 1 - 0x26)] = 0;                         // 06BC0B
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BC0C
    mem[(u16)(SP_entry - 1 - 0x29)] = SP_entry - 1 - 0x11;       // 06BC13
    mem[(u16)(SP_entry - 1 - 0x28)] = 0;                         // 06BC14
    mem[(u16)(SP_entry - 1 - 0x27)] = 0xB046;                    // 06BC1A
    mem[(u16)(SP_entry - 1 - 0x26)] = 9;                         // 06BC1B
    R1 = F_075D4F(local_42, local_41, local_40, local_39);       // 06BC1C
    t34 = mem[(u16)(SP_entry - 1 - 0x23)];                       // 06BC23
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)]; // 06BC23
    mem[(u16)(SP_entry - 1 - 0x26)] = t34;                       // 06BC24
    R1 = F_08FE15(local_40, local_39);                           // 06BC25
    mem[(u16)(SP_entry - 1 - 0x25)] = R1;                        // 06BC27
    mem[(u16)(SP_entry - 1 - 0x22)] = mem[(u16)(SP_entry - 1 - 0x25)] & 0xFF; // 06BC2B
    mem[(u16)(SP_entry - 1 - 0x21)] = mem[(u16)(SP_entry - 1 - 0x25)] >> 4 >> 4; // 06BC2F
    t41 = mem[(u16)(SP_entry - 1 - 0x23)] + (mem[(u16)(SP_entry - 1 - 0x24)] >= 0xFFFF); // 06BC36
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)] + 1; // 06BC36
    mem[(u16)(SP_entry - 1 - 0x26)] = t41;                       // 06BC37
    R1 = F_08FE15(local_40, local_39);                           // 06BC38
    mem[(u16)(SP_entry - 1 - 0x25)] = R1;                        // 06BC3A
    mem[(u16)(SP_entry - 1 - 0x20)] = mem[(u16)(SP_entry - 1 - 0x25)] & 0xFF; // 06BC3E
    mem[(u16)(SP_entry - 1 - 0x1F)] = mem[(u16)(SP_entry - 1 - 0x25)] >> 4 >> 4; // 06BC42
    t48 = mem[(u16)(SP_entry - 1 - 0x23)] + (mem[(u16)(SP_entry - 1 - 0x24)] >= 0xFFFE); // 06BC49
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)] + 2; // 06BC49
    mem[(u16)(SP_entry - 1 - 0x26)] = t48;                       // 06BC4A
    R1 = F_08FE15(local_40, local_39);                           // 06BC4B
    mem[(u16)(SP_entry - 1 - 0x25)] = R1;                        // 06BC4D
    mem[(u16)(SP_entry - 1 - 0x1E)] = mem[(u16)(SP_entry - 1 - 0x25)] & 0xFF; // 06BC51
    mem[(u16)(SP_entry - 1 - 0x1D)] = mem[(u16)(SP_entry - 1 - 0x25)] >> 4 >> 4; // 06BC55
    t55 = mem[(u16)(SP_entry - 1 - 0x23)] + (mem[(u16)(SP_entry - 1 - 0x24)] >= 0xFFFD); // 06BC5C
    mem[(u16)(SP_entry - 1 - 0x27)] = mem[(u16)(SP_entry - 1 - 0x24)] + 3; // 06BC5C
    mem[(u16)(SP_entry - 1 - 0x26)] = t55;                       // 06BC5D
    R1 = F_08FE15(local_40, local_39);                           // 06BC5E
    mem[(u16)(SP_entry - 1 - 0x25)] = R1;                        // 06BC61
    mem[(u16)(SP_entry - 1 - 0x1C)] = mem[(u16)(SP_entry - 1 - 0x25)] & 0xFF; // 06BC65
    mem[(u16)(SP_entry - 1 - 0x1B)] = mem[(u16)(SP_entry - 1 - 0x25)] >> 4 >> 4; // 06BC69
    mem[(u16)(SP_entry - 1 - 0x1A)] = 0;                         // 06BC6B
    mem[(u16)(SP_entry - 1 - 0x29)] = SP_entry - 1 - 0x11;       // 06BC71
    mem[(u16)(SP_entry - 1 - 0x28)] = 0;                         // 06BC72
    mem[(u16)(SP_entry - 1 - 0x27)] = SP_entry - 1 - 0x22;       // 06BC78
    mem[(u16)(SP_entry - 1 - 0x26)] = 0;                         // 06BC79
    R1 = F_075D72(local_42, local_41, local_40, local_39);       // 06BC7A
    mem[(u16)(SP_entry - 1 - 0x29)] = 0;                         // 06BC7F
    mem[(u16)(SP_entry - 1 - 0x28)] = 5;                         // 06BC83
    mem[(u16)(SP_entry - 1 - 0x27)] = SP_entry - 1 - 0x11;       // 06BC89
    mem[(u16)(SP_entry - 1 - 0x26)] = 0;                         // 06BC8A
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BC8B
    if (mem[(u16)(SP_entry - 1 - 0x22)] != 0x44) goto L_06BCBC;     // 06BC91
    if (local_34 != 0x45) goto L_06BCBC;     // 06BC95
    if (local_33 != 0x41) goto L_06BCBC;     // 06BC99
    if (local_32 != 0x44) goto L_06BCBC;     // 06BC9D
    if (local_31 != 0x42) goto L_06BCBC;     // 06BCA1
    if (local_30 != 0x45) goto L_06BCBC;     // 06BCA5
    if (local_29 != 0x45) goto L_06BCBC;     // 06BCA9
    if (local_28 != 0x46) goto L_06BCBC;     // 06BCAD
    mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] = mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)] + 1; // 06BCBA
    goto L_06BCC9;                                         // 06BCBB
L_06BCBC:
    mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)] = mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)] + 1; // 06BCC8
L_06BCC9:
    local_43 = SP_entry - 0x12;                                  // 06BCCF
    local_42 = 0;                                                // 06BCD0
    local_41 = 0xB04D;                                           // 06BCD6
    local_40 = 9;                                                // 06BCD7
    local_39 = mem[((arg_1 + (arg_0 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_0 + 3)]; // 06BCE0
    R1 = F_081380(local_43, local_42, local_41, local_40);       // 06BCE1
    local_42 = 0;                                                // 06BCE7
    local_41 = 0xA;                                              // 06BCEB
    local_40 = SP_entry - 0x12;                                  // 06BCF1
    local_39 = 0;                                                // 06BCF2
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BCF3
    local_43 = SP_entry - 0x12;                                  // 06BCFB
    local_42 = 0;                                                // 06BCFC
    local_41 = 0xB05A;                                           // 06BD02
    local_40 = 9;                                                // 06BD03
    local_39 = mem[((arg_1 + (arg_0 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(arg_0 + 4)]; // 06BD0C
    R1 = F_081380(local_43, local_42, local_41, local_40);       // 06BD0D
    local_42 = 0;                                                // 06BD13
    local_41 = 0xB;                                              // 06BD17
    local_40 = SP_entry - 0x12;                                  // 06BD1D
    local_39 = 0;                                                // 06BD1E
    R1 = F_091731(local_42, local_41, local_40, local_39);       // 06BD1F
    if (mem[((arg_1 + (arg_0 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(arg_0 + 5)] == 0) goto L_06BD3C;     // 06BD29
    t86 = arg_1 + (arg_0 >= 0xFFFF) & 0x3F;                      // 06BD39
    t90 = mem[(((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) + (arg_0 == 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] + (mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] >= 0xE000); // 06BD39
    t91 = arg_0 + 1;                                             // 06BD39
    mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] = mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] + 0x2000; // 06BD39
    mem[((t86 + (t91 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t91 + 1)] = t90; // 06BD3A
    goto L_06BD4E;                                         // 06BD3B
L_06BD3C:
    t96 = arg_1 + (arg_0 >= 0xFFFF) & 0x3F;                      // 06BD4C
    t98 = mem[(((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) + (arg_0 == 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] + 0xFFFF + (mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] >= 0x2000); // 06BD4C
    t101 = arg_0 + 1;                                            // 06BD4C
    mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] = mem[((arg_1 + (arg_0 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_0 + 1)] - 0x2000; // 06BD4C
    mem[((t96 + (t101 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t101 + 1)] = t98; // 06BD4D
L_06BD4E:
    return;                                                     // 06BD4F
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06BD50(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06BD50
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06BD57
    mem[(u16)(SP_entry - 1 - 2)] = 0xE;                          // 06BD5B
    mem[(u16)(SP_entry - 1 - 1)] = 0xB065;                       // 06BD61
    mem[(u16)(SP_entry - 1)] = 9;                                // 06BD62
    R1 = F_091731(local_4, local_3, local_2, local_1);           // 06BD63
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06BD68
    mem[(u16)(SP_entry - 1 - 2)] = 0xF;                          // 06BD6C
    mem[(u16)(SP_entry - 1 - 1)] = 0xB076;                       // 06BD72
    mem[(u16)(SP_entry - 1)] = 9;                                // 06BD73
    R1 = F_091731(local_4, local_3, local_2, local_1);           // 06BD74
    if (g_437E == 0) goto L_06BD8E;     // 06BD7C
    F_05744F();                                                  // 06BD7D
    g_4371 = g_4372;                                             // 06BD86
    mem[((arg_1 + (arg_0 >= 0xFFFA) & 0x3F) << 0x10) + (u16)(arg_0 + 6)] = 0; // 06BD8D
L_06BD8E:
    return;                                                     // 06BD8E
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06C567(void)
{
    frame_0 = BP;                                                // 06C567
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C56E
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C572
    mem[(u16)(SP_entry - 1 - 1)] = 0xB155;                       // 06C578
    mem[(u16)(SP_entry - 1)] = 9;                                // 06C579
    R1 = F_091731(local_4, local_3, local_2, local_1);           // 06C57A
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 06C581
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 06C581
    mem[(u16)(SP_entry - 1)] = t1;                               // 06C582
    R1 = F_06BB11(local_2, local_1);                             // 06C583
    t3 = mem[(u16)(SP_entry - 1 + 5)];                           // 06C589
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 06C589
    mem[(u16)(SP_entry - 1)] = t3;                               // 06C58A
    R1 = F_06BD50(local_2, local_1);                             // 06C58B
    F_05744F();                                                  // 06C58E
    g_4371 = g_4372;                                             // 06C597
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFA) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 6)] = 0; // 06C59E
    t13 = mem[(u16)(SP_entry - 1 + 2)];                          // 06C59F
    goto *(((t13 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06C59F
}

// call, 14 caller(s); register inputs: -; may write: R2 R3 R4
void F_06C838(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    frame_0 = BP;                                                // 06C838
    t0 = ((mem[(u16)(SP_entry - 1 + 6)] >> 15) & 1);             // 06C83D
    t1 = mem[(u16)(SP_entry - 1 + 6)];                           // 06C83D
    t2 = mem[(u16)(SP_entry - 1 + 6)] == 0;                      // 06C83D
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 6)];     // 06C83D
    t3 = (u16)(SP_entry - 1 - 1) >= 0xFFFF;                      // 06C83E
    t4 = t0;                                                     // 06C83E
    t5 = t1;                                                     // 06C83E
    t6 = (s16)(u16)(SP_entry - 1 - 1) < (s16)-1;                 // 06C83E
    t7 = t2;                                                     // 06C83E
    R4 = t5;                                                     // 06C83E
    flag_N = t4;                                                 // 06C83E
    flag_Z = t7;                                                 // 06C83E
    flag_S = t6;                                                 // 06C83E
    flag_C = t3;                                                 // 06C83E
    FR = FIQ-;  /* exact: 06C83E */                              // 06C83E
    FR = IRQ-;  /* exact: 06C83F */                              // 06C83F
    goto L_06C842;                                         // 06C840
L_06C842:
    io_7A80 = 0x200;                                             // 06C848
    io_7A81 = SP_entry - 1;                                      // 06C84F
    io_7A84 = 0;                                                 // 06C855
    io_7A82 = arg_0;                                             // 06C85B
    io_7A85 = arg_1;                                             // 06C861
    io_7A83 = arg_3;                                             // 06C867
    io_7A86 = arg_4;                                             // 06C86D
    io_7A80 = 0x89;                                              // 06C874
L_06C875:
    if ((io_7ABF & 1) != 0) goto L_06C87E;     // 06C87C
    goto L_06C875;                                         // 06C87D
L_06C87E:
    io_7ABF = 1;                                                 // 06C883
    t12 = 0;                                                     // 06C884
    t13 = 0;                                                     // 06C884
    t14 = 1;                                                     // 06C884
    t15 = 0x7ABF;                                                // 06C884
    t16 = 0;                                                     // 06C884
    t17 = 1;                                                     // 06C884
    R2 = t14;                                                    // 06C884
    R3 = t15;                                                    // 06C884
    R4 = t16;                                                    // 06C884
    flag_N = t13;                                                // 06C884
    flag_Z = t17;                                                // 06C884
    DS = t12;                                                    // 06C884
    FR = FIQ+;  /* exact: 06C884 */                              // 06C884
    FR = IRQ+;  /* exact: 06C885 */                              // 06C885
    return;                                                     // 06C887
}

// call, 6 caller(s); register inputs: -; may write: R2 R3 R4
void F_06C888(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    frame_0 = BP;                                                // 06C888
    t0 = (u16)(SP_entry - 1 - 3) >= 0xFFFF;                      // 06C88C
    t1 = (((u16)(SP_entry - 1 - 2) >> 15) & 1);                  // 06C88C
    t2 = (s16)(u16)(SP_entry - 1 - 3) < (s16)-1;                 // 06C88C
    t3 = SP_entry - 1 == 2;                                      // 06C88C
    flag_N = t1;                                                 // 06C88C
    flag_Z = t3;                                                 // 06C88C
    flag_S = t2;                                                 // 06C88C
    flag_C = t0;                                                 // 06C88C
    FR = FIQ-;  /* exact: 06C88C */                              // 06C88C
    FR = IRQ-;  /* exact: 06C88D */                              // 06C88D
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 5)]; // 06C88F
    if (mem[(u16)(SP_entry - 1 - 2)] != 0) goto L_06C8CB;     // 06C892
    if (g_0001 == 0) goto L_06C8CB;     // 06C898
    local_2 = P_MAPSEL;                                          // 06C89E
    local_1 = arg_0;                                             // 06C8A0
    if (!((s16)local_1 < 0)) goto L_06C8CB;     // 06C8A3
    if (local_2 != 3) goto L_06C8AF;     // 06C8A6
    if (local_1 <= 0xDFFF) goto L_06C8AE;     // 06C8AA
    local_3 = local_3 + 2;                                       // 06C8AD
L_06C8AE:
    goto L_06C8CB;                                         // 06C8AE
L_06C8AF:
    if (local_2 != 6) goto L_06C8BA;     // 06C8B1
    if (local_1 <= 0xBFFF) goto L_06C8B9;     // 06C8B5
    local_3 = local_3 + 2;                                       // 06C8B8
L_06C8B9:
    goto L_06C8CB;                                         // 06C8B9
L_06C8BA:
    if (local_2 != 7) goto L_06C8C4;     // 06C8BC
    if (!((s16)local_1 < 0)) goto L_06C8C3;     // 06C8BF
    local_3 = local_3 + 2;                                       // 06C8C2
L_06C8C3:
    goto L_06C8CB;                                         // 06C8C3
L_06C8C4:
    if (local_1 <= 0xEFFF) goto L_06C8CB;     // 06C8C7
    local_3 = local_3 + 2;                                       // 06C8CA
L_06C8CB:
    goto L_06C8CD;                                         // 06C8CB
L_06C8CD:
    io_7A80 = 0x200;                                             // 06C8D3
    io_7A81 = arg_0;                                             // 06C8D9
    io_7A84 = local_3;                                           // 06C8DF
    io_7A82 = arg_2;                                             // 06C8E5
    io_7A85 = arg_3;                                             // 06C8EB
    io_7A83 = arg_4;                                             // 06C8F1
    io_7A86 = arg_5;                                             // 06C8F7
    io_7A80 = 9;                                                 // 06C8FD
L_06C8FE:
    if ((io_7ABF & 1) != 0) goto L_06C907;     // 06C905
    goto L_06C8FE;                                         // 06C906
L_06C907:
    io_7ABF = 1;                                                 // 06C90C
    t40 = 0;                                                     // 06C90D
    t41 = 0;                                                     // 06C90D
    t42 = 1;                                                     // 06C90D
    t43 = 0x7ABF;                                                // 06C90D
    t44 = 0;                                                     // 06C90D
    t45 = 1;                                                     // 06C90D
    R2 = t42;                                                    // 06C90D
    R3 = t43;                                                    // 06C90D
    R4 = t44;                                                    // 06C90D
    flag_N = t41;                                                // 06C90D
    flag_Z = t45;                                                // 06C90D
    DS = t40;                                                    // 06C90D
    FR = FIQ+;  /* exact: 06C90D */                              // 06C90D
    FR = IRQ+;  /* exact: 06C90E */                              // 06C90E
    return;                                                     // 06C910
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06C911(void)
{
    frame_0 = BP;                                                // 06C911
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06C919
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C91A
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C91E
    mem[(u16)(SP_entry - 1 - 1)] = 0x7000;                       // 06C924
    mem[(u16)(SP_entry - 1)] = 0;                                // 06C925
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C926
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06C929
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06C929
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06C92A(void)
{
    frame_0 = BP;                                                // 06C92A
    R1 = F_06D5B7();                                             // 06C92D
    mem[(u16)(SP_entry - 1 - 4)] = 0x29BA;                       // 06C935
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C936
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C93A
    t0 = ((s16)g_5A38 >> 0xF);                                   // 06C945
    mem[(u16)(SP_entry - 1 - 1)] = g_5A38;                       // 06C945
    mem[(u16)(SP_entry - 1)] = t0;                               // 06C946
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C947
    mem[(u16)(SP_entry - 1 - 4)] = 0x29BC;                       // 06C94E
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C94F
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C953
    t4 = ((s16)g_5A39 >> 0xF);                                   // 06C95E
    mem[(u16)(SP_entry - 1 - 1)] = g_5A39;                       // 06C95E
    mem[(u16)(SP_entry - 1)] = t4;                               // 06C95F
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C960
    mem[(u16)(SP_entry - 1 - 4)] = 0x29BE;                       // 06C967
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C968
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C96C
    t8 = ((s16)g_5A3A >> 0xF);                                   // 06C977
    mem[(u16)(SP_entry - 1 - 1)] = g_5A3A;                       // 06C977
    mem[(u16)(SP_entry - 1)] = t8;                               // 06C978
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C979
    mem[(u16)(SP_entry - 1 - 4)] = 0x31BE;                       // 06C980
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C981
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C985
    t12 = ((s16)g_5A3B >> 0xF);                                  // 06C990
    mem[(u16)(SP_entry - 1 - 1)] = g_5A3B;                       // 06C990
    mem[(u16)(SP_entry - 1)] = t12;                              // 06C991
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C992
    mem[(u16)(SP_entry - 1 - 4)] = 0x31C0;                       // 06C999
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C99A
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C99E
    t16 = ((s16)g_5A38 >> 0xF);                                  // 06C9AA
    mem[(u16)(SP_entry - 1 - 1)] = ((s16)g_5A38 >> 1);           // 06C9AA
    mem[(u16)(SP_entry - 1)] = t16;                              // 06C9AB
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C9AC
    mem[(u16)(SP_entry - 1 - 4)] = 0x31C1;                       // 06C9B3
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C9B4
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C9B8
    t20 = ((s16)g_5A39 >> 0xF);                                  // 06C9C4
    mem[(u16)(SP_entry - 1 - 1)] = ((s16)g_5A39 >> 1);           // 06C9C4
    mem[(u16)(SP_entry - 1)] = t20;                              // 06C9C5
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C9C6
    mem[(u16)(SP_entry - 1 - 4)] = 0x31C2;                       // 06C9CD
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C9CE
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C9D2
    t24 = ((s16)g_5A3A >> 0xF);                                  // 06C9DE
    mem[(u16)(SP_entry - 1 - 1)] = ((s16)g_5A3A >> 1);           // 06C9DE
    mem[(u16)(SP_entry - 1)] = t24;                              // 06C9DF
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C9E0
    mem[(u16)(SP_entry - 1 - 4)] = 0x35C2;                       // 06C9E7
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06C9E8
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06C9EC
    t28 = ((s16)g_5A3B >> 0xF);                                  // 06C9F8
    mem[(u16)(SP_entry - 1 - 1)] = ((s16)g_5A3B >> 1);           // 06C9F8
    mem[(u16)(SP_entry - 1)] = t28;                              // 06C9F9
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06C9FA
    g_5A45 = 0;                                                  // 06CA01
    g_5A46 = 0;                                                  // 06CA06
    g_5A47 = 0;                                                  // 06CA0B
    g_5A49 = 0;                                                  // 06CA10
    g_5A48 = 1;                                                  // 06CA15
    g_5A4A = 0;                                                  // 06CA1A
    g_28C0 = 0;                                                  // 06CA1F
    g_5A0B = 0;                                                  // 06CA24
    g_5A0C = 0;                                                  // 06CA29
    g_5A0D = 0;                                                  // 06CA2E
    g_5A0E = 0;                                                  // 06CA33
    g_5A0F = 0;                                                  // 06CA38
    g_5A10 = 0;                                                  // 06CA3D
    g_5A11 = 0;                                                  // 06CA42
    g_5A12 = 0;                                                  // 06CA47
    g_5A13 = 0;                                                  // 06CA4C
    g_5A14 = 0;                                                  // 06CA51
    g_5A15 = 0;                                                  // 06CA56
    g_5A16 = 0;                                                  // 06CA5B
    g_5A17 = 0;                                                  // 06CA60
    g_5A18 = 0;                                                  // 06CA65
    g_58E3 = 0;                                                  // 06CA6A
    g_58E4 = 0;                                                  // 06CA6F
    g_58E5 = 0;                                                  // 06CA74
    g_58E6 = 0;                                                  // 06CA79
    g_5A1B = 0;                                                  // 06CA7E
    g_5A1C = 0;                                                  // 06CA83
    g_5A20 = 0;                                                  // 06CA88
    g_5A37 = 0;                                                  // 06CA8D
    g_5A24 = 0;                                                  // 06CA92
    g_5A25 = 0;                                                  // 06CA97
    g_5A26 = 0;                                                  // 06CA9C
    g_5A19 = 0;                                                  // 06CAA1
    g_5A1A = 0;                                                  // 06CAA6
    g_5A27 = 0;                                                  // 06CAAB
    g_5A28 = 0;                                                  // 06CAB0
    g_5A29 = 0;                                                  // 06CAB5
    g_5A2A = 0;                                                  // 06CABA
    g_5A2B = 0;                                                  // 06CABF
    g_5A2C = 0;                                                  // 06CAC4
    g_5A2D = 0;                                                  // 06CAC9
    g_5A2E = 0;                                                  // 06CACE
    g_58E7 = 0;                                                  // 06CAD3
    g_58E8 = 0;                                                  // 06CAD8
    g_58E9 = 0;                                                  // 06CADD
    g_5A4B = 0;                                                  // 06CAE2
    g_58EA = 0;                                                  // 06CAE7
    t32 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CAE8
    goto *(((t32 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CAE8
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06CAE9(void)
{
    frame_0 = BP;                                                // 06CAE9
    R1 = F_06C92A();                                             // 06CAEC
    mem[(u16)(SP_entry - 1)] = 0;                                // 06CAF2
    F_05792E();                                                  // 06CAF3
    mem[(u16)(SP_entry - 1)] = 1;                                // 06CAF8
    F_05792E();                                                  // 06CAF9
    mem[(u16)(SP_entry - 1)] = 2;                                // 06CAFE
    F_05792E();                                                  // 06CAFF
    mem[(u16)(SP_entry - 1)] = 3;                                // 06CB04
    F_05792E();                                                  // 06CB05
    io_707E = 1;                                                 // 06CB0D
    mem[(u16)(SP_entry - 1 - 4)] = 0x7400;                       // 06CB13
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06CB14
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06CB18
    mem[(u16)(SP_entry - 1 - 1)] = 0x400;                        // 06CB1E
    mem[(u16)(SP_entry - 1)] = 0;                                // 06CB1F
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06CB20
    io_707E = 0;                                                 // 06CB27
    mem[(u16)(SP_entry - 1 - 4)] = 0x7400;                       // 06CB2D
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06CB2E
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06CB32
    mem[(u16)(SP_entry - 1 - 1)] = 0x400;                        // 06CB38
    mem[(u16)(SP_entry - 1)] = 0;                                // 06CB39
    F_06C838(local_5, local_4, local_3, local_2, local_1);       // 06CB3A
    io_7042 = 0;                                                 // 06CB42
    io_7062 = 0;                                                 // 06CB48
    io_7063 = 0x3FF;                                             // 06CB4F
    io_702A = 0;                                                 // 06CB55
    io_7030 = 0;                                                 // 06CB5B
    io_703A = 0;                                                 // 06CB61
    io_707F = 0;                                                 // 06CB67
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CB68
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CB68
}

// prologue, 4 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CB69(void)
{
    frame_0 = BP;                                                // 06CB69
    t0 = io_7062 | 1;                                            // 06CB76
    io_7062 = io_7062 | 1;                                       // 06CB76
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CB77
    t3 = 0;                                                      // 06CB77
    t4 = 0;                                                      // 06CB77
    t5 = 0x7062;                                                 // 06CB77
    t6 = 0;                                                      // 06CB77
    t7 = t0;                                                     // 06CB77
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CB77
    t9 = 1;                                                      // 06CB77
    R2 = t5;                                                     // 06CB77
    R3 = t6;                                                     // 06CB77
    R4 = t7;                                                     // 06CB77
    flag_N = t4;                                                 // 06CB77
    flag_Z = t9;                                                 // 06CB77
    flag_S = t8;                                                 // 06CB77
    flag_C = t2;                                                 // 06CB77
    DS = t3;                                                     // 06CB77
    FR = IRQ+;  /* exact: 06CB77 */                              // 06CB77
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CB78
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CB78
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CB79(void)
{
    frame_0 = BP;                                                // 06CB79
    io_7062 = io_7062 & 0xFFFE;                                  // 06CB87
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CB88
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CB88
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CB89(void)
{
    frame_0 = BP;                                                // 06CB89
    t0 = io_7062 | 2;                                            // 06CB96
    io_7062 = io_7062 | 2;                                       // 06CB96
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CB97
    t3 = 0;                                                      // 06CB97
    t4 = 0;                                                      // 06CB97
    t5 = 0x7062;                                                 // 06CB97
    t6 = 0;                                                      // 06CB97
    t7 = t0;                                                     // 06CB97
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CB97
    t9 = 1;                                                      // 06CB97
    R2 = t5;                                                     // 06CB97
    R3 = t6;                                                     // 06CB97
    R4 = t7;                                                     // 06CB97
    flag_N = t4;                                                 // 06CB97
    flag_Z = t9;                                                 // 06CB97
    flag_S = t8;                                                 // 06CB97
    flag_C = t2;                                                 // 06CB97
    DS = t3;                                                     // 06CB97
    FR = IRQ+;  /* exact: 06CB97 */                              // 06CB97
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CB98
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CB98
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CB99(void)
{
    frame_0 = BP;                                                // 06CB99
    io_7062 = io_7062 & 0xFFFD;                                  // 06CBA7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CBA8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBA8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBA9(void)
{
    frame_0 = BP;                                                // 06CBA9
    t0 = io_7062 | 4;                                            // 06CBB6
    io_7062 = io_7062 | 4;                                       // 06CBB6
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CBB7
    t3 = 0;                                                      // 06CBB7
    t4 = 0;                                                      // 06CBB7
    t5 = 0x7062;                                                 // 06CBB7
    t6 = 0;                                                      // 06CBB7
    t7 = t0;                                                     // 06CBB7
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CBB7
    t9 = 1;                                                      // 06CBB7
    R2 = t5;                                                     // 06CBB7
    R3 = t6;                                                     // 06CBB7
    R4 = t7;                                                     // 06CBB7
    flag_N = t4;                                                 // 06CBB7
    flag_Z = t9;                                                 // 06CBB7
    flag_S = t8;                                                 // 06CBB7
    flag_C = t2;                                                 // 06CBB7
    DS = t3;                                                     // 06CBB7
    FR = IRQ+;  /* exact: 06CBB7 */                              // 06CBB7
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CBB8
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBB8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBB9(void)
{
    frame_0 = BP;                                                // 06CBB9
    io_7062 = io_7062 & 0xFFFB;                                  // 06CBC7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CBC8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBC8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBC9(void)
{
    frame_0 = BP;                                                // 06CBC9
    t0 = io_7062 | 8;                                            // 06CBD6
    io_7062 = io_7062 | 8;                                       // 06CBD6
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CBD7
    t3 = 0;                                                      // 06CBD7
    t4 = 0;                                                      // 06CBD7
    t5 = 0x7062;                                                 // 06CBD7
    t6 = 0;                                                      // 06CBD7
    t7 = t0;                                                     // 06CBD7
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CBD7
    t9 = 1;                                                      // 06CBD7
    R2 = t5;                                                     // 06CBD7
    R3 = t6;                                                     // 06CBD7
    R4 = t7;                                                     // 06CBD7
    flag_N = t4;                                                 // 06CBD7
    flag_Z = t9;                                                 // 06CBD7
    flag_S = t8;                                                 // 06CBD7
    flag_C = t2;                                                 // 06CBD7
    DS = t3;                                                     // 06CBD7
    FR = IRQ+;  /* exact: 06CBD7 */                              // 06CBD7
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CBD8
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBD8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBD9(void)
{
    frame_0 = BP;                                                // 06CBD9
    io_7062 = io_7062 & 0xFFF7;                                  // 06CBE7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CBE8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBE8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBE9(void)
{
    frame_0 = BP;                                                // 06CBE9
    t0 = io_7062 | 0x10;                                         // 06CBF6
    io_7062 = io_7062 | 0x10;                                    // 06CBF6
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CBF7
    t3 = 0;                                                      // 06CBF7
    t4 = 0;                                                      // 06CBF7
    t5 = 0x7062;                                                 // 06CBF7
    t6 = 0;                                                      // 06CBF7
    t7 = t0;                                                     // 06CBF7
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CBF7
    t9 = 1;                                                      // 06CBF7
    R2 = t5;                                                     // 06CBF7
    R3 = t6;                                                     // 06CBF7
    R4 = t7;                                                     // 06CBF7
    flag_N = t4;                                                 // 06CBF7
    flag_Z = t9;                                                 // 06CBF7
    flag_S = t8;                                                 // 06CBF7
    flag_C = t2;                                                 // 06CBF7
    DS = t3;                                                     // 06CBF7
    FR = IRQ+;  /* exact: 06CBF7 */                              // 06CBF7
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CBF8
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CBF8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CBF9(void)
{
    frame_0 = BP;                                                // 06CBF9
    io_7062 = io_7062 & 0xFFEF;                                  // 06CC07
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC08
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC08
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC09(void)
{
    frame_0 = BP;                                                // 06CC09
    t0 = io_7062 | 0x20;                                         // 06CC16
    io_7062 = io_7062 | 0x20;                                    // 06CC16
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CC17
    t3 = 0;                                                      // 06CC17
    t4 = 0;                                                      // 06CC17
    t5 = 0x7062;                                                 // 06CC17
    t6 = 0;                                                      // 06CC17
    t7 = t0;                                                     // 06CC17
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CC17
    t9 = 1;                                                      // 06CC17
    R2 = t5;                                                     // 06CC17
    R3 = t6;                                                     // 06CC17
    R4 = t7;                                                     // 06CC17
    flag_N = t4;                                                 // 06CC17
    flag_Z = t9;                                                 // 06CC17
    flag_S = t8;                                                 // 06CC17
    flag_C = t2;                                                 // 06CC17
    DS = t3;                                                     // 06CC17
    FR = IRQ+;  /* exact: 06CC17 */                              // 06CC17
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CC18
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC18
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC19(void)
{
    frame_0 = BP;                                                // 06CC19
    io_7062 = io_7062 & 0xFFDF;                                  // 06CC27
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC28
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC28
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC29(void)
{
    frame_0 = BP;                                                // 06CC29
    t0 = io_7062 | 0x400;                                        // 06CC37
    io_7062 = io_7062 | 0x400;                                   // 06CC37
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CC38
    t3 = 0;                                                      // 06CC38
    t4 = 0;                                                      // 06CC38
    t5 = t0;                                                     // 06CC38
    t6 = 0x7062;                                                 // 06CC38
    t7 = 0;                                                      // 06CC38
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CC38
    t9 = 1;                                                      // 06CC38
    R2 = t5;                                                     // 06CC38
    R3 = t6;                                                     // 06CC38
    R4 = t7;                                                     // 06CC38
    flag_N = t4;                                                 // 06CC38
    flag_Z = t9;                                                 // 06CC38
    flag_S = t8;                                                 // 06CC38
    flag_C = t2;                                                 // 06CC38
    DS = t3;                                                     // 06CC38
    FR = IRQ+;  /* exact: 06CC38 */                              // 06CC38
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CC39
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC39
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC3A(void)
{
    frame_0 = BP;                                                // 06CC3A
    io_7062 = io_7062 & 0xFBFF;                                  // 06CC48
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC49
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC49
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC4A(void)
{
    frame_0 = BP;                                                // 06CC4A
    t0 = io_7062 | 0x800;                                        // 06CC58
    io_7062 = io_7062 | 0x800;                                   // 06CC58
    t2 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 06CC59
    t3 = 0;                                                      // 06CC59
    t4 = 0;                                                      // 06CC59
    t5 = t0;                                                     // 06CC59
    t6 = 0x7062;                                                 // 06CC59
    t7 = 0;                                                      // 06CC59
    t8 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 06CC59
    t9 = 1;                                                      // 06CC59
    R2 = t5;                                                     // 06CC59
    R3 = t6;                                                     // 06CC59
    R4 = t7;                                                     // 06CC59
    flag_N = t4;                                                 // 06CC59
    flag_Z = t9;                                                 // 06CC59
    flag_S = t8;                                                 // 06CC59
    flag_C = t2;                                                 // 06CC59
    DS = t3;                                                     // 06CC59
    FR = IRQ+;  /* exact: 06CC59 */                              // 06CC59
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CC5A
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC5A
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC5B(void)
{
    frame_0 = BP;                                                // 06CC5B
    io_7062 = io_7062 & 0xF7FF;                                  // 06CC69
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC6A
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC6A
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC6B(void)
{
    frame_0 = BP;                                                // 06CC6B
    io_7063 = 1;                                                 // 06CC73
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC74
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC74
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC75(void)
{
    frame_0 = BP;                                                // 06CC75
    io_7063 = 2;                                                 // 06CC7D
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC7E
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC7E
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC7F(void)
{
    frame_0 = BP;                                                // 06CC7F
    io_7063 = 4;                                                 // 06CC87
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC88
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC88
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC89(void)
{
    frame_0 = BP;                                                // 06CC89
    io_7063 = 8;                                                 // 06CC91
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC92
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC92
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC93(void)
{
    frame_0 = BP;                                                // 06CC93
    io_7063 = 0x10;                                              // 06CC9B
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CC9C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CC9C
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CC9D(void)
{
    frame_0 = BP;                                                // 06CC9D
    io_7063 = 0x20;                                              // 06CCA5
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CCA6
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CCA6
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CCA7(void)
{
    frame_0 = BP;                                                // 06CCA7
    io_7063 = 0x400;                                             // 06CCB0
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CCB1
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CCB1
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CCB2(void)
{
    frame_0 = BP;                                                // 06CCB2
    io_7063 = 0x800;                                             // 06CCBB
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CCBC
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CCBC
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CCBD(void)
{
    frame_0 = BP;                                                // 06CCBD
    io_707F = mem[(u16)(SP_entry - 1 + 4)] & 1 | io_707F & 0xFFFE; // 06CCCD
    t3 = (SB << 2 | (mem[(u16)(SP_entry - 1 + 5)] & 1) >> 0xE) & 0xF; // 06CCDD
    io_707F = io_707F & 0xFFFB | (mem[(u16)(SP_entry - 1 + 5)] & 1) << 2; // 06CCDD
    t6 = (t3 << 3 | (mem[(u16)(SP_entry - 1 + 6)] & 1) >> 0xD) & 0xF; // 06CCED
    io_707F = io_707F & 0xFFF7 | (mem[(u16)(SP_entry - 1 + 6)] & 1) << 3; // 06CCED
    t9 = (t6 << 4 | (mem[(u16)(SP_entry - 1 + 7)] & 1) >> 0xC) & 0xF; // 06CCFD
    io_707F = io_707F & 0xFFEF | (mem[(u16)(SP_entry - 1 + 7)] & 1) << 4; // 06CCFD
    t12 = (((t9 << 4 | (mem[(u16)(SP_entry - 1 + 8)] & 1) >> 0xC) & 0xF) << 1 | (mem[(u16)(SP_entry - 1 + 8)] & 1) << 4 >> 0xF) & 0xF; // 06CD0E
    io_707F = io_707F & 0xFFDF | (mem[(u16)(SP_entry - 1 + 8)] & 1) << 4 << 1; // 06CD0E
    t15 = (((t12 << 4 | (mem[(u16)(SP_entry - 1 + 9)] & 1) >> 0xC) & 0xF) << 2 | (mem[(u16)(SP_entry - 1 + 9)] & 1) << 4 >> 0xE) & 0xF; // 06CD1F
    io_707F = io_707F & 0xFFBF | (mem[(u16)(SP_entry - 1 + 9)] & 1) << 4 << 2; // 06CD1F
    t18 = (((t15 << 4 | (mem[(u16)(SP_entry - 1 + 0xA)] & 1) >> 0xC) & 0xF) << 3 | (mem[(u16)(SP_entry - 1 + 0xA)] & 1) << 4 >> 0xD) & 0xF; // 06CD30
    io_707F = io_707F & 0xFF7F | (mem[(u16)(SP_entry - 1 + 0xA)] & 1) << 4 << 3; // 06CD30
    t21 = (((t18 << 4 | (mem[(u16)(SP_entry - 1 + 0xB)] & 1) >> 0xC) & 0xF) << 4 | (mem[(u16)(SP_entry - 1 + 0xB)] & 1) << 4 >> 0xC) & 0xF; // 06CD41
    io_707F = io_707F & 0xFEFF | (mem[(u16)(SP_entry - 1 + 0xB)] & 1) << 4 << 4; // 06CD41
    t23 = (u16)(SP_entry - 1) >= 0xFFFF;                         // 06CD4B
    t24 = 0;                                                     // 06CD4B
    t25 = 0;                                                     // 06CD4B
    t26 = 9;                                                     // 06CD4B
    t27 = mem[(u16)(SP_entry - 1 + 0xC)] & 1;                    // 06CD4B
    t28 = io_707F & 0xFDFF;                                      // 06CD4B
    t29 = (s16)(u16)(SP_entry - 1) < (s16)-1;                    // 06CD4B
    t30 = t21;                                                   // 06CD4B
    t31 = 0;                                                     // 06CD4B
    R2 = t26;                                                    // 06CD4B
    R3 = t27;                                                    // 06CD4B
    R4 = t28;                                                    // 06CD4B
    flag_N = t25;                                                // 06CD4B
    flag_Z = t31;                                                // 06CD4B
    flag_S = t29;                                                // 06CD4B
    flag_C = t23;                                                // 06CD4B
    DS = t24;                                                    // 06CD4B
    SB = t30;                                                    // 06CD4B
    R3 = lsft_lsl(R3, R2);  /* exact: 06CD4B */                  // 06CD4B
    io_707F = R4 | R3;                                           // 06CD51
    t33 = 0;                                                     // 06CD5C
    t34 = 0;                                                     // 06CD5C
    t35 = 0xA;                                                   // 06CD5C
    t36 = mem[(u16)(SP_entry - 1 + 0xD)] & 3;                    // 06CD5C
    t37 = io_707F & 0xF3FF;                                      // 06CD5C
    t38 = 0;                                                     // 06CD5C
    R2 = t35;                                                    // 06CD5C
    R3 = t36;                                                    // 06CD5C
    R4 = t37;                                                    // 06CD5C
    flag_N = t34;                                                // 06CD5C
    flag_Z = t38;                                                // 06CD5C
    DS = t33;                                                    // 06CD5C
    R3 = lsft_lsl(R3, R2);  /* exact: 06CD5C */                  // 06CD5C
    io_707F = R4 | R3;                                           // 06CD62
    t40 = mem[(u16)(SP_entry - 1 + 2)];                          // 06CD63
    goto *(((t40 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CD63
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CD64(void)
{
    frame_0 = BP;                                                // 06CD64
    io_707F = io_707F | 1;                                       // 06CD71
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CD72
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CD72
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CD73(void)
{
    frame_0 = BP;                                                // 06CD73
    io_707F = io_707F & 0xFFFE;                                  // 06CD81
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CD82
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CD82
}

// prologue, 2 caller(s); register inputs: -; may write: R3 R4
void F_06CD83(void)
{
    frame_0 = BP;                                                // 06CD83
    g_5A4B = 1;                                                  // 06CD8A
L_06CD8B:
    if (g_5A45 != g_5A46) goto L_06CD96;     // 06CD94
    goto L_06CD8B;                                         // 06CD95
L_06CD96:
    g_5A45 = g_5A46;                                             // 06CD9D
    return;                                                     // 06CD9E
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_06CD9F(void)
{
    frame_0 = BP;                                                // 06CD9F
    g_5A4B = 1;                                                  // 06CDA6
L_06CDA7:
    if (g_5A45 != g_5A46) goto L_06CDB2;     // 06CDB0
    goto L_06CDA7;                                         // 06CDB1
L_06CDB2:
    if (g_5A4B != 1) goto L_06CDB9;     // 06CDB7
    goto L_06CDB2;                                         // 06CDB8
L_06CDB9:
    g_5A45 = g_5A46;                                             // 06CDC0
    return;                                                     // 06CDC1
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CDC2(void)
{
    frame_0 = BP;                                                // 06CDC2
    io_7079 = mem[(u16)(SP_entry - 1 + 5)];                      // 06CDCA
    io_7078 = mem[(u16)(SP_entry - 1 + 4)] & 0xFFF0;             // 06CDD2
    io_707B = mem[(u16)(SP_entry - 1 + 7)];                      // 06CDD8
    io_707A = mem[(u16)(SP_entry - 1 + 6)] & 0xFFF8;             // 06CDE0
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 06CDE1
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06CDE1
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CDE2(void)
{
    frame_0 = BP;                                                // 06CDE2
    if ((io_707F >> 4 >> 3 & 1) != 1) goto L_06CDF5;     // 06CDEE
    io_707C = 1;                                                 // 06CDF4
L_06CDF5:
    return;                                                     // 06CDF5
}

// prologue, 4 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CDF6(void)
{
    frame_0 = BP;                                                // 06CDF6
    if ((io_707F >> 4 >> 3 & 1) != 1) goto L_06CE13;     // 06CE02
L_06CE03:
    if ((io_707C & 0x8000) != 0) goto L_06CE0D;     // 06CE0B
    goto L_06CE03;                                         // 06CE0C
L_06CE0D:
    io_707C = 1;                                                 // 06CE12
L_06CE13:
    return;                                                     // 06CE13
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CE3F(void)
{
    frame_0 = BP;                                                // 06CE3F
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06CE4F;     // 06CE44
    if (arg_0 == 1) goto L_06CE56;     // 06CE47
    if (arg_0 == 2) goto L_06CE5D;     // 06CE4A
    if (arg_0 == 3) goto L_06CE64;     // 06CE4D
    goto L_06CE6B;                                         // 06CE4E
L_06CE4F:
    io_7819 = 1;                                                 // 06CE54
    goto L_06CE6B;                                         // 06CE55
L_06CE56:
    io_7819 = 5;                                                 // 06CE5B
    goto L_06CE6B;                                         // 06CE5C
L_06CE5D:
    io_7819 = 9;                                                 // 06CE62
    goto L_06CE6B;                                         // 06CE63
L_06CE64:
    io_7819 = 0xD;                                               // 06CE69
    goto L_06CE6B;                                         // 06CE6A
L_06CE6B:
    if ((io_7819 & 1) != 0) goto L_06CE74;     // 06CE72
    goto L_06CE6B;                                         // 06CE73
L_06CE74:
    return;                                                     // 06CE74
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06CE76(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 06CE76
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06CE89;     // 06CE7B
    if (arg_0 == 1) goto L_06CE93;     // 06CE7E
    if (arg_0 == 2) goto L_06CE9D;     // 06CE81
    if (arg_0 == 3) goto L_06CEA7;     // 06CE84
    if (arg_0 == 4) goto L_06CEB1;     // 06CE87
    goto L_06CEBB;                                         // 06CE88
L_06CE89:
    io_7835 = (u16)((u16)(arg_2 - 1) << 2) | arg_1;              // 06CE91
    goto L_06CEBB;                                         // 06CE92
L_06CE93:
    io_7836 = (u16)((u16)(arg_2 - 1) << 2) | arg_1;              // 06CE9B
    goto L_06CEBB;                                         // 06CE9C
L_06CE9D:
    io_7837 = (u16)((u16)(arg_2 - 1) << 2) | arg_1;              // 06CEA5
    goto L_06CEBB;                                         // 06CEA6
L_06CEA7:
    io_7838 = (u16)((u16)(arg_2 - 1) << 2) | arg_1;              // 06CEAF
    goto L_06CEBB;                                         // 06CEB0
L_06CEB1:
    io_7839 = (u16)((u16)(arg_2 - 1) << 2) | arg_1;              // 06CEB9
    goto L_06CEBB;                                         // 06CEBA
L_06CEBB:
    return;                                                     // 06CEBB
}

// call, 3 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06CEBD(void)
{
    frame_0 = BP;                                                // 06CEBD
    SB = (io_707F >> 4 & 7) << 1 | ((io_707F & 0xF | SB >> 4) & 0xF) >> 3; // 06CECA
    if ((io_707F >> 4 >> 3 & 1) == 1) goto L_06CECD;     // 06CECA
    goto L_06CF3D;                                         // 06CECB
L_06CECD:
    if (g_5A47 != 0) goto L_06CF04;     // 06CED2
    local_2 = g_5A4C;                                            // 06CED7
    if (g_5A4D != 0) goto L_06CEDE;     // 06CEDA
    if (local_2 == 0) goto L_06CEED;     // 06CEDD
L_06CEDE:
    local_3 = g_5A3F;                                            // 06CEE5
    t6 = ((g_5A4D >> 15) & 1);                                   // 06CEEB
    t7 = g_5A4C;                                                 // 06CEEB
    t8 = g_5A4D;                                                 // 06CEEB
    t9 = g_5A4D == 0;                                            // 06CEEB
    R3 = t7;                                                     // 06CEEB
    R4 = t8;                                                     // 06CEEB
    flag_N = t6;                                                 // 06CEEB
    flag_Z = t9;                                                 // 06CEEB
    flag_S = (s16)(u16)(SP_entry - 4) < (s16)-1;                 // 06CEEB
    flag_C = (u16)(SP_entry - 4) >= 0xFFFF;                      // 06CEEB
    DS = 0;                                                      // 06CEEB
    R1 = (*((g_5A4D & 0x3F) << 0x10) + g_5A4C)();                // 06CEEB
L_06CEED:
    t12 = g_5A42;                                                // 06CEF5
    local_6 = g_5A41;                                            // 06CEF5
    local_5 = t12;                                               // 06CEF6
    t15 = g_5A40;                                                // 06CEFE
    local_4 = g_5A3F;                                            // 06CEFE
    local_3 = t15;                                               // 06CEFF
    F_06CDC2();                                                  // 06CF00
    goto L_06CF34;                                         // 06CF03
L_06CF04:
    local_1 = g_5A4C;                                            // 06CF08
    if (g_5A4D != 0) goto L_06CF0F;     // 06CF0B
    if (local_1 == 0) goto L_06CF1E;     // 06CF0E
L_06CF0F:
    local_3 = g_5A41;                                            // 06CF16
    t23 = ((g_5A4D >> 15) & 1);                                  // 06CF1C
    t24 = g_5A4C;                                                // 06CF1C
    t25 = g_5A4D;                                                // 06CF1C
    t26 = g_5A4D == 0;                                           // 06CF1C
    R3 = t24;                                                    // 06CF1C
    R4 = t25;                                                    // 06CF1C
    flag_N = t23;                                                // 06CF1C
    flag_Z = t26;                                                // 06CF1C
    flag_S = (s16)(u16)(SP_entry - 4) < (s16)-1;                 // 06CF1C
    flag_C = (u16)(SP_entry - 4) >= 0xFFFF;                      // 06CF1C
    DS = 0;                                                      // 06CF1C
    R1 = (*((g_5A4D & 0x3F) << 0x10) + g_5A4C)();                // 06CF1C
L_06CF1E:
    t29 = g_5A40;                                                // 06CF26
    local_6 = g_5A3F;                                            // 06CF26
    local_5 = t29;                                               // 06CF27
    t32 = g_5A42;                                                // 06CF2F
    local_4 = g_5A41;                                            // 06CF2F
    local_3 = t32;                                               // 06CF30
    F_06CDC2();                                                  // 06CF31
L_06CF34:
    g_5A47 = g_5A47 ^ 1;                                         // 06CF3C
L_06CF3D:
    return;                                                     // 06CF3E
}

// call, 5 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06CF3F(void)
{
    frame_0 = BP;                                                // 06CF3F
    g_58EA = g_58EA + 1;                                         // 06CF4B
    F_0793D7();                                                  // 06CF4C
    if (g_5A14 == 1) goto L_06CF56;     // 06CF53
    goto L_06CFAB;                                         // 06CF54
L_06CF56:
    io_7013 = io_7013 & 0xFF9F | (g_5A15 & 3) << 4 << 1;         // 06CF69
    io_7019 = io_7019 & 0xFF9F | (g_5A16 & 3) << 4 << 1;         // 06CF7D
    io_7005 = io_7005 & 0xFF9F | (g_5A17 & 3) << 4 << 1;         // 06CF91
    io_700D = io_700D & 0xFF9F | (g_5A18 & 3) << 4 << 1;         // 06CFA5
    g_5A14 = 0;                                                  // 06CFAA
L_06CFAB:
    if (g_5A0B == 1) goto L_06CFB3;     // 06CFB0
    goto L_06D000;                                         // 06CFB1
L_06CFB3:
    io_7010 = g_5A0C;                                            // 06CFBB
    io_7011 = g_5A0D;                                            // 06CFC4
    io_7016 = g_5A0E;                                            // 06CFCD
    io_7017 = g_5A0F;                                            // 06CFD6
    io_7000 = g_5A10;                                            // 06CFDF
    io_7001 = g_5A11;                                            // 06CFE8
    io_7008 = g_5A12;                                            // 06CFF1
    io_7009 = g_5A13;                                            // 06CFFA
    g_5A0B = 0;                                                  // 06CFFF
L_06D000:
    if (g_58E7 != 1) goto L_06D036;     // 06D005
    if (g_58E9 == 0) goto L_06D036;     // 06D00B
    t33 = g_58EA;                                                // 06D014
    local_2 = g_58E9;                                            // 06D014
    mem[(u16)(SP_entry + 0xFFFE - 1)] = t33;                     // 06D014
    R1 = F_090ABF(local_3, local_2);                             // 06D015
    if (R1 != 0) goto L_06D036;     // 06D019
    local_1 = io_7030 & 0xFF;                                    // 06D021
    if (local_1 == 0) goto L_06D02C;     // 06D024
    io_7030 = local_1 - 1;                                       // 06D02B
L_06D02C:
    g_58E7 = 0;                                                  // 06D030
    g_58E9 = 0;                                                  // 06D035
L_06D036:
    if (g_58E8 != 1) goto L_06D06D;     // 06D03B
    if (g_58E9 == 0) goto L_06D06D;     // 06D041
    t44 = g_58EA;                                                // 06D04A
    local_2 = g_58E9;                                            // 06D04A
    mem[(u16)(SP_entry + 0xFFFE - 1)] = t44;                     // 06D04A
    R1 = F_090ABF(local_3, local_2);                             // 06D04B
    if (R1 != 0) goto L_06D06D;     // 06D04F
    local_1 = io_7030 & 0xFF;                                    // 06D057
    if (local_1 == 0xFF) goto L_06D063;     // 06D05B
    io_7030 = local_1 + 1;                                       // 06D062
L_06D063:
    g_58E8 = 0;                                                  // 06D067
    g_58E9 = 0;                                                  // 06D06C
L_06D06D:
    if (g_28C0 == 1) goto L_06D075;     // 06D072
    goto L_06D0DD;                                         // 06D073
L_06D075:
    g_28C0 = 0;                                                  // 06D079
    io_707E = 1;                                                 // 06D07F
    io_7070 = 0x2992;                                            // 06D086
    io_7071 = 0x7400;                                            // 06D08D
    t54 = 0;                                                     // 06D094
    t55 = 0;                                                     // 06D094
    t56 = 0x7400;                                                // 06D094
    t57 = 9;                                                     // 06D094
    t58 = io_707F;                                               // 06D094
    t59 = 0;                                                     // 06D094
    R2 = t56;                                                    // 06D094
    R3 = t57;                                                    // 06D094
    R4 = t58;                                                    // 06D094
    flag_N = t55;                                                // 06D094
    flag_Z = t59;                                                // 06D094
    DS = t54;                                                    // 06D094
    R4 = lsft_lsr(R4, R3);  /* exact: 06D094 */                  // 06D094
    if ((R4 & 1) != 0) goto L_06D0A3;     // 06D097
    io_7072 = g_28C1 - 1;                                        // 06D0A1
    goto L_06D0AE;                                         // 06D0A2
L_06D0A3:
    io_7072 = (u16)(g_28C1 << 2) - 1;                            // 06D0AD
L_06D0AE:
    if (io_7072 == 0) goto L_06D0B6;     // 06D0B4
    goto L_06D0AE;                                         // 06D0B5
L_06D0B6:
    io_707E = 0;                                                 // 06D0BB
    io_7070 = 0x2912;                                            // 06D0C2
    io_7071 = 0x7400;                                            // 06D0C9
    io_7072 = (u16)(g_28C1 << 2) - 1;                            // 06D0D4
L_06D0D5:
    if (io_7072 == 0) goto L_06D0DD;     // 06D0DB
    goto L_06D0D5;                                         // 06D0DC
L_06D0DD:
    return;                                                     // 06D0DE
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D23A(void)
{
    frame_0 = BP;                                                // 06D23A
    io_703C = io_703C & 0xFFFE;                                  // 06D248
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D249
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D249
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D39A(void)
{
    frame_0 = BP;                                                // 06D39A
    io_7083 = io_7083 | 0x10;                                    // 06D3A7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D3A8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D3A8
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D3A9(void)
{
    frame_0 = BP;                                                // 06D3A9
    io_7083 = io_7083 & 0xFFEF;                                  // 06D3B7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D3B8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D3B8
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R3 R4
void F_06D3D7(void)
{
    frame_0 = BP;                                                // 06D3D7
    g_5A38 = mem[(u16)(SP_entry - 1 + 4)];                       // 06D3DE
    g_5A39 = mem[(u16)(SP_entry - 1 + 5)];                       // 06D3E3
    g_5A3A = mem[(u16)(SP_entry - 1 + 6)];                       // 06D3E8
    g_5A3B = mem[(u16)(SP_entry - 1 + 7)];                       // 06D3ED
    g_28C1 = mem[(u16)(SP_entry - 1 + 8)];                       // 06D3F2
    t5 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D3F7
    goto *(((t5 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D3F7
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D3F8(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06D3F8
    mem[(u16)(SP_entry - 1 - 1)] = 0xFFFF;                       // 06D3FD
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 06D3FF
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_06D406;     // 06D402
    if (local_1 == 0) goto L_06D40F;     // 06D405
L_06D406:
    t4 = arg_1;                                                  // 06D40B
    g_5A4C = arg_0;                                              // 06D40B
    g_5A4D = t4;                                                 // 06D40C
    local_2 = 0;                                                 // 06D40E
L_06D40F:
    R1 = local_2;                                                // 06D411
    return;                                                     // 06D411
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06D412(void)
{
    frame_0 = BP;                                                // 06D412
    g_5A46 = g_5A46 + 1;                                         // 06D41E
    g_5A3C = g_5A3C + 1;                                         // 06D427
    g_5A3D = g_5A3D + 1;                                         // 06D430
    F_06CC6B();                                                  // 06D431
    if ((io_707F >> 4 & 1) == 0) goto L_06D43E;     // 06D43B
    goto L_06D481;                                         // 06D43C
L_06D43E:
    if ((io_707F >> 4 >> 3 & 1) != 1) goto L_06D45B;     // 06D447
    R1 = F_06CF3F();                                             // 06D448
    R1 = F_06CEBD();  /* register inputs: R1 R2 */               // 06D44A
    if (g_5A4B != 0) goto L_06D455;     // 06D451
    F_06CDF6();                                                  // 06D452
    goto L_06D45A;                                         // 06D454
L_06D455:
    g_5A4B = 0;                                                  // 06D459
L_06D45A:
    goto L_06D47F;                                         // 06D45A
L_06D45B:
    R1 = F_06CF3F();                                             // 06D45B
    local_2 = g_5A4C;                                            // 06D461
    if (g_5A4D != 0) goto L_06D468;     // 06D464
    if (local_2 == 0) goto L_06D474;     // 06D467
L_06D468:
    local_3 = 0;                                                 // 06D46C
    t16 = ((g_5A4D >> 15) & 1);                                  // 06D472
    t17 = g_5A4C;                                                // 06D472
    t18 = g_5A4D;                                                // 06D472
    t19 = g_5A4D == 0;                                           // 06D472
    R3 = t17;                                                    // 06D472
    R4 = t18;                                                    // 06D472
    flag_N = t16;                                                // 06D472
    flag_Z = t19;                                                // 06D472
    flag_S = (s16)(u16)(SP_entry - 4) < (s16)-1;                 // 06D472
    flag_C = (u16)(SP_entry - 4) >= 0xFFFF;                      // 06D472
    DS = 0;                                                      // 06D472
    R1 = (*((g_5A4D & 0x3F) << 0x10) + g_5A4C)();                // 06D472
L_06D474:
    if (g_5A4B == 0) goto L_06D47F;     // 06D479
    g_5A4B = 0;                                                  // 06D47E
L_06D47F:
    goto L_06D4FC;                                         // 06D47F
L_06D481:
    if ((io_707F >> 4 >> 1 & 1) != 1) goto L_06D49F;     // 06D48A
    R1 = F_06CF3F();                                             // 06D48B
    R1 = F_06CEBD();  /* register inputs: R1 R2 */               // 06D48D
    if (g_5A4B != 0) goto L_06D498;     // 06D494
    F_06CDF6();                                                  // 06D495
    goto L_06D49D;                                         // 06D497
L_06D498:
    g_5A4B = 0;                                                  // 06D49C
L_06D49D:
    goto L_06D4FC;                                         // 06D49D
L_06D49F:
    if ((io_707F >> 4 >> 3 & 1) != 1) goto L_06D4C8;     // 06D4A8
    if ((io_707C & 0x4000) != 0) goto L_06D4C5;     // 06D4B1
    R1 = F_06CF3F();                                             // 06D4B2
    R1 = F_06CEBD();  /* register inputs: R1 R2 */               // 06D4B4
    if (g_5A4B != 0) goto L_06D4BF;     // 06D4BB
    F_06CDF6();                                                  // 06D4BC
    goto L_06D4C4;                                         // 06D4BE
L_06D4BF:
    g_5A4B = 0;                                                  // 06D4C3
L_06D4C4:
    goto L_06D4C7;                                         // 06D4C4
L_06D4C5:
    F_06CDE2();                                                  // 06D4C5
L_06D4C7:
    goto L_06D4FC;                                         // 06D4C7
L_06D4C8:
    if (io_7038 > 0x15D) goto L_06D4D8;     // 06D4CF
    if (io_7038 > 0x100) goto L_06D4FC;     // 06D4D7
L_06D4D8:
    R1 = F_06CF3F();                                             // 06D4D8
    local_1 = g_5A4C;                                            // 06D4DE
    if (g_5A4D != 0) goto L_06D4E5;     // 06D4E1
    if (local_1 == 0) goto L_06D4F1;     // 06D4E4
L_06D4E5:
    local_3 = 0;                                                 // 06D4E9
    t25 = ((g_5A4D >> 15) & 1);                                  // 06D4EF
    t26 = g_5A4C;                                                // 06D4EF
    t27 = g_5A4D;                                                // 06D4EF
    t28 = g_5A4D == 0;                                           // 06D4EF
    R3 = t26;                                                    // 06D4EF
    R4 = t27;                                                    // 06D4EF
    flag_N = t25;                                                // 06D4EF
    flag_Z = t28;                                                // 06D4EF
    flag_S = (s16)(u16)(SP_entry - 4) < (s16)-1;                 // 06D4EF
    flag_C = (u16)(SP_entry - 4) >= 0xFFFF;                      // 06D4EF
    DS = 0;                                                      // 06D4EF
    R1 = (*((g_5A4D & 0x3F) << 0x10) + g_5A4C)();                // 06D4EF
L_06D4F1:
    if (g_5A4B == 0) goto L_06D4FC;     // 06D4F6
    g_5A4B = 0;                                                  // 06D4FB
L_06D4FC:
    return;                                                     // 06D4FD
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D4FE(void)
{
    frame_0 = BP;                                                // 06D4FE
    mem[(u16)(SP_entry - 1 - 0x13)] = 0;                         // 06D503
    mem[(u16)(SP_entry - 1 - 0x12)] = 0x28C2;                    // 06D506
    mem[(u16)(SP_entry - 1 - 0x11)] = 0;                         // 06D508
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D50E
    mem[(u16)(SP_entry - 1 - 0x14)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D50E
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1)] = t2;                  // 06D50F
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1)] = 0;               // 06D512
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1)] = 0xA;         // 06D512
    R1 = F_091EFB();                                             // 06D513
    mem[((R2 + mem[(u16)(SP_entry - 1 - 0x11)] + (((R1 + mem[(u16)(SP_entry - 1 - 0x12)] >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 0x12)])] = mem[(u16)(SP_entry - 1 - 0x13)]; // 06D51C
    mem[(u16)(SP_entry - 1 - 0x10)] = 0;                         // 06D51E
    mem[(u16)(SP_entry - 1 - 0xF)] = 0;                          // 06D520
    mem[(u16)(SP_entry - 1 - 0xE)] = 0x28C5;                     // 06D523
    mem[(u16)(SP_entry - 1 - 0xD)] = 0;                          // 06D525
    t16 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D52B
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D52B
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1)] = t16; // 06D52C
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D52F
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D52F
    R1 = F_091EFB();                                             // 06D530
    t20 = R2 + mem[(u16)(SP_entry - 1 - 0xD)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xE)] >> 16) & 1)) & 0x3F; // 06D539
    t22 = R1 + mem[(u16)(SP_entry - 1 - 0xE)];                   // 06D539
    mem[((R2 + mem[(u16)(SP_entry - 1 - 0xD)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xE)] >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 0xE)])] = mem[(u16)(SP_entry - 1 - 0x10)]; // 06D539
    mem[((t20 + (t22 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t22 + 1)] = mem[(u16)(SP_entry - 1 - 0xF)]; // 06D53B
    mem[(u16)(SP_entry - 1 - 0xC)] = 0;                          // 06D53D
    mem[(u16)(SP_entry - 1 - 0xB)] = 0;                          // 06D53F
    mem[(u16)(SP_entry - 1 - 0xA)] = 0x28C5;                     // 06D542
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 06D544
    t33 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D54A
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D54A
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t33; // 06D54B
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D54E
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D54E
    R1 = F_091EFB();                                             // 06D54F
    t37 = R2 + mem[(u16)(SP_entry - 1 - 9)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xA)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xA)]) >= 0xFFFE) & 0x3F; // 06D55B
    t39 = R1 + mem[(u16)(SP_entry - 1 - 0xA)] + 2;               // 06D55B
    mem[((R2 + mem[(u16)(SP_entry - 1 - 9)] + (((R1 + mem[(u16)(SP_entry - 1 - 0xA)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 0xA)]) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 0xA)] + 2)] = mem[(u16)(SP_entry - 1 - 0xC)]; // 06D55B
    mem[((t37 + (t39 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t39 + 1)] = mem[(u16)(SP_entry - 1 - 0xB)]; // 06D55D
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 06D55F
    mem[(u16)(SP_entry - 1 - 7)] = 0x28C2;                       // 06D562
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 06D564
    t50 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D56A
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D56A
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t50; // 06D56B
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D56E
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D56E
    R1 = F_091EFB();                                             // 06D56F
    mem[((R2 + mem[(u16)(SP_entry - 1 - 6)] + (((R1 + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 7)]) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 7)] + 1)] = mem[(u16)(SP_entry - 1 - 8)]; // 06D57A
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 06D57C
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D57F
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D581
    t64 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D587
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D587
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t64; // 06D588
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D58B
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D58B
    R1 = F_091EFB();                                             // 06D58C
    mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 2)] = mem[(u16)(SP_entry - 1 - 5)]; // 06D597
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06D599
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D59C
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D59E
    t78 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D5A4
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D5A4
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t78; // 06D5A5
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D5A8
    mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D5A8
    R1 = F_091EFB();                                             // 06D5A9
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 7)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D5B4
    t90 = mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x1A)]; // 06D5B6
    goto *(((t90 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFEC - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x1B)]);  /* computed jump */ // 06D5B6
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D5B7(void)
{
    frame_0 = BP;                                                // 06D5B7
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D5BC
L_06D5BD:
    if ((s16)local_1 > (s16)7) goto L_06D5CC;     // 06D5BF
    local_2 = local_1;                                           // 06D5C4
    R1 = F_06D4FE();                                             // 06D5C5
    local_1 = local_1 + 1;                                       // 06D5CA
    goto L_06D5BD;                                         // 06D5CB
L_06D5CC:
    return;                                                     // 06D5CD
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D5CE(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    frame_0 = BP;                                                // 06D5CE
    io_7042 = mem[(u16)(SP_entry - 1 + 4)] & 1 | io_7042 & 0xFFFE; // 06D5DE
    io_7042 = io_7042 & 0xFFFD | (mem[(u16)(SP_entry - 1 + 5)] & 1) << 1; // 06D5EE
    io_7042 = io_7042 & 0xFFF7 | (mem[(u16)(SP_entry - 1 + 6)] & 1) << 3; // 06D5FE
    io_7042 = io_7042 & 0xFFEF | (mem[(u16)(SP_entry - 1 + 7)] & 1) << 4; // 06D60E
    if ((s16)mem[(u16)(SP_entry - 1 + 8)] <= (s16)0xFF) goto L_06D620;     // 06D612
    io_7042 = io_7042 & 0xFF;                                    // 06D61E
    goto L_06D630;                                         // 06D61F
L_06D620:
    io_7042 = io_7042 & 0xFF | (u16)((u16)(arg_4 << 4) << 4);    // 06D62F
L_06D630:
    return;                                                     // 06D630
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D631(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06D631
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_06D63E;     // 06D636
    if (arg_0 == 1) goto L_06D650;     // 06D639
    if (arg_0 == 2) goto L_06D662;     // 06D63C
    goto L_06D674;                                         // 06D63D
L_06D63E:
    io_7042 = io_7042 & 0xFFDF | (arg_1 & 1) << 4 << 1;          // 06D64E
    goto L_06D674;                                         // 06D64F
L_06D650:
    io_7042 = io_7042 & 0xFFBF | (arg_1 & 1) << 4 << 2;          // 06D660
    goto L_06D674;                                         // 06D661
L_06D662:
    io_7042 = io_7042 & 0xFF7F | (arg_1 & 1) << 4 << 3;          // 06D672
    goto L_06D674;                                         // 06D673
L_06D674:
    return;                                                     // 06D674
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D676(void)
{
    frame_0 = BP;                                                // 06D676
    io_7042 = io_7042 & 0xFFFB | (mem[(u16)(SP_entry - 1 + 4)] & 1) << 2; // 06D688
    t3 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D689
    goto *(((t3 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D689
}

// call, 16 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D68A(void)
{
    frame_0 = BP;                                                // 06D68A
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 06D68F
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D692
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D694
    t5 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D69A
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D69A
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1)] = t5;                  // 06D69B
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1)] = 0;               // 06D69E
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1)] = 0xA;         // 06D69E
    R1 = F_091EFB();                                             // 06D69F
    mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 1)] = mem[(u16)(SP_entry - 1 - 5)]; // 06D6AA
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 6)]; // 06D6AC
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D6AF
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D6B1
    t22 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D6B7
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D6B7
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1)] = t22; // 06D6B8
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D6BB
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D6BB
    R1 = F_091EFB();                                             // 06D6BC
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 2)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D6C7
    t34 = mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xC)]; // 06D6C9
    goto *(((t34 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]);  /* computed jump */ // 06D6C9
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_06D796(void)
{
    frame_0 = BP;                                                // 06D796
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D799
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D799
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_06D79A(void)
{
    frame_0 = BP;                                                // 06D79A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D79D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D79D
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D79E(void)
{
    frame_0 = BP;                                                // 06D79E
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D7A4
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D7A6
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D7AC
    t3 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xC) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 8) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 4) & 0xF | ((mem[(u16)(SP_entry - 1 + 4)] & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06D7AC
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D7AC
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1)] = t2;                  // 06D7AD
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1)] = 0;               // 06D7B0
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1)] = 0xA;         // 06D7B0
    R1 = F_091EFB();                                             // 06D7B1
    t5 = (((u16)(R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1))) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) >> 16) & 1); // 06D7BE
    t6 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) & 0x3F; // 06D7BE
    t8 = R1 + mem[(u16)(SP_entry - 1 - 4)] + 7;                  // 06D7BE
    t9 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9); // 06D7BE
    t12 = (s16)((u16)(R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)))) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) < 0; // 06D7BE
    mem[(u16)(SP_entry - 1 - 5)] = mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 7)] & 0xCFFF; // 06D7BE
    t15 = t5;                                                    // 06D7C1
    t16 = t6;                                                    // 06D7C1
    t17 = 0;                                                     // 06D7C1
    t18 = t8;                                                    // 06D7C1
    t19 = t9;                                                    // 06D7C1
    t20 = 0xC;                                                   // 06D7C1
    t21 = mem[(u16)(SP_entry - 1 + 5)];                          // 06D7C1
    t22 = t12;                                                   // 06D7C1
    t23 = t3;                                                    // 06D7C1
    t24 = 0;                                                     // 06D7C1
    R1 = t18;                                                    // 06D7C1
    R2 = t19;                                                    // 06D7C1
    R3 = t20;                                                    // 06D7C1
    R4 = t21;                                                    // 06D7C1
    flag_N = t17;                                                // 06D7C1
    flag_Z = t24;                                                // 06D7C1
    flag_S = t22;                                                // 06D7C1
    flag_C = t15;                                                // 06D7C1
    DS = t16;                                                    // 06D7C1
    SB = t23;                                                    // 06D7C1
    R4 = lsft_lsl(R4, R3);  /* exact: 06D7C1 */                  // 06D7C1
    mem[(u16)(SP_entry - 1 - 2)] = R4 | mem[(u16)(SP_entry - 1 - 5)]; // 06D7C3
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D7C6
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D7C8
    t31 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D7CE
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D7CE
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1)] = t31; // 06D7CF
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D7D2
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D7D2
    R1 = F_091EFB();                                             // 06D7D3
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 7)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D7DE
    t43 = mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xC)]; // 06D7E0
    goto *(((t43 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]);  /* computed jump */ // 06D7E0
}

// call, 18 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D7E1(void)
{
    frame_0 = BP;                                                // 06D7E1
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D7E7
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D7E9
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D7EF
    t3 = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xC) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 8) & 0xF | (((s16)mem[(u16)(SP_entry - 1 + 4)] >> 4) & 0xF | ((mem[(u16)(SP_entry - 1 + 4)] & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06D7EF
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D7EF
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1)] = t2;                  // 06D7F0
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1)] = 0;               // 06D7F3
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1)] = 0xA;         // 06D7F3
    R1 = F_091EFB();                                             // 06D7F4
    t5 = (((u16)(R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1))) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) >> 16) & 1); // 06D800
    t6 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) & 0x3F; // 06D800
    t8 = R1 + mem[(u16)(SP_entry - 1 - 4)] + 7;                  // 06D800
    t9 = R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9); // 06D800
    t12 = (s16)((u16)(R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)))) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) < 0; // 06D800
    mem[(u16)(SP_entry - 1 - 5)] = mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 7)] & 0xBFFF; // 06D800
    t15 = t5;                                                    // 06D803
    t16 = t6;                                                    // 06D803
    t17 = 0;                                                     // 06D803
    t18 = t8;                                                    // 06D803
    t19 = t9;                                                    // 06D803
    t20 = 0xE;                                                   // 06D803
    t21 = mem[(u16)(SP_entry - 1 + 5)];                          // 06D803
    t22 = t12;                                                   // 06D803
    t23 = t3;                                                    // 06D803
    t24 = 0;                                                     // 06D803
    R1 = t18;                                                    // 06D803
    R2 = t19;                                                    // 06D803
    R3 = t20;                                                    // 06D803
    R4 = t21;                                                    // 06D803
    flag_N = t17;                                                // 06D803
    flag_Z = t24;                                                // 06D803
    flag_S = t22;                                                // 06D803
    flag_C = t15;                                                // 06D803
    DS = t16;                                                    // 06D803
    SB = t23;                                                    // 06D803
    R4 = lsft_lsl(R4, R3);  /* exact: 06D803 */                  // 06D803
    mem[(u16)(SP_entry - 1 - 2)] = R4 | mem[(u16)(SP_entry - 1 - 5)]; // 06D805
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D808
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D80A
    t31 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D810
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D810
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1)] = t31; // 06D811
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D814
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D814
    R1 = F_091EFB();                                             // 06D815
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 7)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D820
    t43 = mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xC)]; // 06D822
    goto *(((t43 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]);  /* computed jump */ // 06D822
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_06D823(void)
{
    frame_0 = BP;                                                // 06D823
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06D826
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D826
}

// call, 9 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D827(void)
{
    frame_0 = BP;                                                // 06D827
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D82D
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D82F
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D835
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D835
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1)] = t2;                  // 06D836
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1)] = 0;               // 06D839
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1)] = 0xA;         // 06D839
    R1 = F_091EFB();                                             // 06D83A
    mem[(u16)(SP_entry - 1 - 5)] = mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 8)] & 0xC0FF; // 06D847
    mem[(u16)(SP_entry - 1 - 2)] = (u16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 4) << 4) | mem[(u16)(SP_entry - 1 - 5)]; // 06D84C
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D84F
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D851
    t21 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D857
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D857
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1)] = t21; // 06D858
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D85B
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D85B
    R1 = F_091EFB();                                             // 06D85C
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 8)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D867
    t33 = mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xC)]; // 06D869
    goto *(((t33 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]);  /* computed jump */ // 06D869
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D86A(void)
{
    frame_0 = BP;                                                // 06D86A
    mem[(u16)(SP_entry - 1 - 4)] = 0x28C2;                       // 06D870
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D872
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 06D878
    mem[(u16)(SP_entry - 1 - 6)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D878
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1)] = t2;                  // 06D879
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1)] = 0;               // 06D87C
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1)] = 0xA;         // 06D87C
    R1 = F_091EFB();                                             // 06D87D
    mem[(u16)(SP_entry - 1 - 5)] = mem[((R2 + mem[(u16)(SP_entry - 1 - 3)] + (((R1 + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 4)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 4)] + 7)] & 0xFFF3; // 06D88A
    mem[(u16)(SP_entry - 1 - 2)] = (u16)(mem[(u16)(SP_entry - 1 + 5)] << 2) | mem[(u16)(SP_entry - 1 - 5)]; // 06D88E
    mem[(u16)(SP_entry - 1 - 1)] = 0x28C2;                       // 06D891
    mem[(u16)(SP_entry - 1)] = 0;                                // 06D893
    t21 = mem[(u16)(SP_entry - 1 + 4)];                          // 06D899
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4)] = ((s16)mem[(u16)(SP_entry - 1 + 4)] >> 0xF); // 06D899
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1)] = t21; // 06D89A
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06D89D
    mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06D89D
    R1 = F_091EFB();                                             // 06D89E
    mem[((R2 + mem[(u16)(SP_entry - 1)] + (((R1 + mem[(u16)(SP_entry - 1 - 1)] >> 16) & 1)) + ((u16)(R1 + mem[(u16)(SP_entry - 1 - 1)]) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + mem[(u16)(SP_entry - 1 - 1)] + 7)] = mem[(u16)(SP_entry - 1 - 2)]; // 06D8A9
    t33 = mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xC)]; // 06D8AB
    goto *(((t33 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFA - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0xD)]);  /* computed jump */ // 06D8AB
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_06D8AC(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 06D8AC
    SB = (io_707F >> 4 & 3) << 2 | ((io_707F & 0xF | SB >> 4) & 0xF) >> 2; // 06D8B8
    if ((io_707F >> 4 >> 2 & 1) != 0) goto L_06D8C6;     // 06D8B8
    io_7022 = (arg_0 >> 4 | ((arg_1 & 0xF | SB >> 4) & 0xF) << 0xC) >> 2 | ((arg_1 >> 4 & 0xF | (arg_0 & 0xF | ((arg_1 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) & 3) << 0xE; // 06D8C4
    goto L_06D8D2;                                         // 06D8C5
L_06D8C6:
    io_702D = arg_1;                                             // 06D8CB
    io_7022 = arg_0;                                             // 06D8D1
L_06D8D2:
    return;                                                     // 06D8D2
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D8D3(void)
{
    frame_0 = BP;                                                // 06D8D3
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 06D8D9
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 06D8DA
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 06D8DD
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06D8DE
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D8E3
    R1 = F_07EB8A();                                             // 06D8E4
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 06D8E6
    mem[(u16)(SP_entry - 1 - 2)] = R2;                           // 06D8E7
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D8EB
    R1 = F_0641E9(local_9);                                      // 06D8EC
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 06D8EF
    t2 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 7);                // 06D8F2
    t6 = (u16)(((s16)((u16)(t2)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 6)] + ((((u16)(t2) + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)); // 06D8F9
    mem[(u16)(SP_entry - 1 - 7)] = (u16)(t2) + mem[(u16)(SP_entry - 1 - 7)]; // 06D8F9
    mem[(u16)(SP_entry - 1 - 6)] = t6;                           // 06D8FA
    t12 = mem[(u16)(SP_entry - 1 - 6)] + (mem[(u16)(SP_entry - 1 - 7)] >= 0xFFFF); // 06D8FF
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 - 7)] + 1; // 06D8FF
    mem[(u16)(SP_entry - 1 - 6)] = t12;                          // 06D900
    t16 = mem[(u16)(SP_entry - 1 - 6)] + mem[(u16)(SP_entry - 1 - 2)] + (((mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)]) >= 0xFFFF); // 06D909
    mem[(u16)(SP_entry - 1 - 9)] = mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)] + 1; // 06D909
    mem[(u16)(SP_entry - 1 - 8)] = t16;                          // 06D90A
    R1 = F_08FE15(local_10, local_9);                            // 06D90B
    mem[(u16)(SP_entry - 1 - 5)] = R1;                           // 06D90E
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06D90F
    t17 = mem[(u16)(SP_entry - 1 - 5)];                          // 06D912
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 06D912
    mem[(u16)(SP_entry - 1 - 4)] = t17;                          // 06D913
    t19 = mem[(u16)(SP_entry - 1 - 6)] + mem[(u16)(SP_entry - 1 - 2)] + (((mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)] >> 16) & 1)); // 06D91A
    mem[(u16)(SP_entry - 1 - 9)] = mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)]; // 06D91A
    mem[(u16)(SP_entry - 1 - 8)] = t19;                          // 06D91B
    R1 = F_08FE15(local_10, local_9);                            // 06D91C
    t22 = mem[(u16)(SP_entry - 1 - 4)];                          // 06D921
    mem[(u16)(SP_entry - 1 - 5)] = R1 | mem[(u16)(SP_entry - 1 - 5)]; // 06D921
    mem[(u16)(SP_entry - 1 - 4)] = t22;                          // 06D922
    t25 = (u16)(((s16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 1)) >> 0xF)) + (mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)] + (((mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)] >> 16) & 1))) + ((((u16)(mem[(u16)(SP_entry - 1 + 5)] << 1) + (u16)(mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)]) >> 16) & 1)) + ((u16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 1) + (mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)])) >= 0xFFFF); // 06D933
    mem[(u16)(SP_entry - 1 - 9)] = (u16)(mem[(u16)(SP_entry - 1 + 5)] << 1) + (mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)]) + 1; // 06D933
    mem[(u16)(SP_entry - 1 - 8)] = t25;                          // 06D934
    R1 = F_08FE15(local_10, local_9);                            // 06D935
    mem[(u16)(SP_entry - 1 - 7)] = R1;                           // 06D938
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 06D939
    t28 = mem[(u16)(SP_entry - 1 - 7)];                          // 06D93C
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 06D93C
    mem[(u16)(SP_entry - 1 - 6)] = t28;                          // 06D93D
    t30 = (u16)(((s16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 1)) >> 0xF)) + (mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)] + (((mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)] >> 16) & 1))) + ((((u16)(mem[(u16)(SP_entry - 1 + 5)] << 1) + (u16)(mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)]) >> 16) & 1)); // 06D94C
    mem[(u16)(SP_entry - 1 - 9)] = (u16)(mem[(u16)(SP_entry - 1 + 5)] << 1) + (mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 3)]); // 06D94C
    mem[(u16)(SP_entry - 1 - 8)] = t30;                          // 06D94D
    R1 = F_08FE15(local_10, local_9);                            // 06D94E
    t35 = mem[(u16)(SP_entry - 1 - 6)];                          // 06D955
    mem[(u16)(SP_entry - 1 - 7)] = R1 | mem[(u16)(SP_entry - 1 - 7)]; // 06D955
    mem[(u16)(SP_entry - 1 - 6)] = t35;                          // 06D956
    t40 = mem[(u16)(SP_entry - 1 - 6)] + mem[(u16)(SP_entry - 1 - 2)] + (((mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)] >> 16) & 1)); // 06D95B
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 - 7)] + mem[(u16)(SP_entry - 1 - 3)]; // 06D95B
    mem[(u16)(SP_entry - 1)] = t40;                              // 06D95C
    t43 = mem[(u16)(SP_entry - 1 + 2)];                          // 06D960
    goto *(((t43 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D960
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D961(void)
{
    frame_0 = BP;                                                // 06D961
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06D967
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06D968
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D96D
    R1 = F_07EB8A();                                             // 06D96E
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 06D970
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 06D971
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D975
    R1 = F_0641E9(local_6);                                      // 06D976
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 06D979
    t2 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 7);                // 06D97C
    t6 = (u16)(((s16)((u16)(t2)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 3)] + ((((u16)(t2) + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 06D983
    mem[(u16)(SP_entry - 1 - 4)] = (u16)(t2) + mem[(u16)(SP_entry - 1 - 4)]; // 06D983
    mem[(u16)(SP_entry - 1 - 3)] = t6;                           // 06D984
    t10 = mem[(u16)(SP_entry - 1 - 3)] + mem[(u16)(SP_entry - 1 - 1)] + (((mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)]) >= 0xFFFA); // 06D98D
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1 - 2)] + 6; // 06D98D
    mem[(u16)(SP_entry - 1 - 5)] = t10;                          // 06D98E
    R1 = F_08FE15(local_7, local_6);                             // 06D98F
    mem[(u16)(SP_entry - 1)] = R1;                               // 06D992
    t11 = mem[(u16)(SP_entry - 1 + 2)];                          // 06D995
    goto *(((t11 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06D995
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06D996(void)
{
    frame_0 = BP;                                                // 06D996
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 06D99C
    mem[(u16)(SP_entry - 1 - 8)] = 0;                            // 06D99D
    mem[(u16)(SP_entry - 1 - 0xA)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D9A2
    R1 = F_07EB8A();                                             // 06D9A3
    mem[(u16)(SP_entry - 1 - 7)] = R1;                           // 06D9A5
    mem[(u16)(SP_entry - 1 - 6)] = R2;                           // 06D9A6
    mem[(u16)(SP_entry - 1 - 0xA)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D9AA
    R1 = F_07EB5D();                                             // 06D9AB
    mem[(u16)(SP_entry - 1 - 5)] = R1;                           // 06D9AD
    mem[(u16)(SP_entry - 1 - 4)] = R2;                           // 06D9AE
    mem[(u16)(SP_entry - 1 - 0xA)] = mem[(u16)(SP_entry - 1 + 4)]; // 06D9B2
    R1 = F_0641E9(local_11);                                     // 06D9B3
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 06D9B6
    t3 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 7);                // 06D9B9
    t7 = (u16)(((s16)((u16)(t3)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 8)] + ((((u16)(t3) + mem[(u16)(SP_entry - 1 - 9)] >> 16) & 1)); // 06D9C0
    mem[(u16)(SP_entry - 1 - 9)] = (u16)(t3) + mem[(u16)(SP_entry - 1 - 9)]; // 06D9C0
    mem[(u16)(SP_entry - 1 - 8)] = t7;                           // 06D9C1
    t11 = mem[(u16)(SP_entry - 1 - 8)] + mem[(u16)(SP_entry - 1 - 6)] + (((mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)]) >= 0xFFFB); // 06D9CA
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] + 5; // 06D9CA
    mem[(u16)(SP_entry - 1 - 0xA)] = t11;                        // 06D9CB
    R1 = F_08FE15(local_12, local_11);                           // 06D9CC
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 06D9CE
    t13 = mem[(u16)(SP_entry - 1 - 8)] + mem[(u16)(SP_entry - 1 - 6)] + (((mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)]) >= 0xFFFC); // 06D9D7
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] + 4; // 06D9D7
    mem[(u16)(SP_entry - 1 - 0xA)] = t13;                        // 06D9D8
    R1 = F_08FE15(local_12, local_11);                           // 06D9D9
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 06D9DB
    t15 = mem[(u16)(SP_entry - 1 - 8)] + mem[(u16)(SP_entry - 1 - 6)] + (((mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)]) >= 0xFFFD); // 06D9E4
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] + 3; // 06D9E4
    mem[(u16)(SP_entry - 1 - 0xA)] = t15;                        // 06D9E5
    R1 = F_08FE15(local_12, local_11);                           // 06D9E6
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06D9E8
    t17 = mem[(u16)(SP_entry - 1 - 8)] + mem[(u16)(SP_entry - 1 - 6)] + (((mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)]) >= 0xFFFA); // 06D9F1
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 7)] + 6; // 06D9F1
    mem[(u16)(SP_entry - 1 - 0xA)] = t17;                        // 06D9F2
    R1 = F_08FE15(local_12, local_11);                           // 06D9F3
    mem[(u16)(SP_entry - 1)] = R1;                               // 06D9F5
    t19 = (u16)(((s16)mem[(u16)(SP_entry - 1 - 1)] >> 0xF)) + mem[(u16)(SP_entry - 1 - 4)] + (((mem[(u16)(SP_entry - 1 - 1)] + mem[(u16)(SP_entry - 1 - 5)] >> 16) & 1)); // 06D9FF
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 1)] + mem[(u16)(SP_entry - 1 - 5)]; // 06D9FF
    mem[(u16)(SP_entry - 1 - 0xA)] = t19;                        // 06DA00
    R1 = F_08FE15(local_12, local_11);                           // 06DA01
    mem[(u16)(SP_entry - 1 - 0xD)] = (u16)(((s16)mem[(u16)(SP_entry - 1 - 1)] >> 0xF)) + mem[(u16)(SP_entry - 1 - 4)] + (((mem[(u16)(SP_entry - 1 - 1)] + mem[(u16)(SP_entry - 1 - 5)] >> 16) & 1)); // 06DA0D
    mem[(u16)(SP_entry - 1 - 0xC)] = mem[(u16)(SP_entry - 1 - 5)] + mem[(u16)(SP_entry - 1 - 1)]; // 06DA12
    mem[(u16)(SP_entry - 1 - 0xB)] = mem[(u16)(SP_entry - 1 - 2)]; // 06DA16
    mem[(u16)(SP_entry - 1 - 0xA)] = mem[(u16)(SP_entry - 1 - 3)]; // 06DA1A
    R1 = F_0791CD(local_14, local_13, local_12, local_11);       // 06DA1B
    t26 = mem[(u16)(SP_entry - 1 + 2)];                          // 06DA1E
    goto *(((t26 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06DA1E
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06DA1F(void)
{
    frame_0 = BP;                                                // 06DA1F
    mem[(u16)(SP_entry - 1 - 0xC)] = 0;                          // 06DA25
    mem[(u16)(SP_entry - 1 - 0xB)] = 0;                          // 06DA26
    mem[(u16)(SP_entry - 1 - 0xA)] = 0;                          // 06DA29
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 06DA2A
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 4)]; // 06DA2F
    R1 = F_07EB8A();                                             // 06DA30
    mem[(u16)(SP_entry - 1 - 8)] = R1;                           // 06DA32
    mem[(u16)(SP_entry - 1 - 7)] = R2;                           // 06DA33
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 5)]; // 06DA37
    R1 = F_07EB8A();                                             // 06DA38
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 06DA3A
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 06DA3B
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 5)]; // 06DA3F
    R1 = F_07EB5D();                                             // 06DA40
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 06DA42
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 06DA43
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 4)]; // 06DA47
    R1 = F_0641E9(local_14);                                     // 06DA48
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 06DA4A
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 5)]; // 06DA4E
    R1 = F_0641E9(local_14);                                     // 06DA4F
    mem[(u16)(SP_entry - 1 + 5)] = R1;                           // 06DA52
    t5 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], 7);                // 06DA55
    t9 = (u16)(((s16)((u16)(t5)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 0xB)] + ((((u16)(t5) + mem[(u16)(SP_entry - 1 - 0xC)] >> 16) & 1)); // 06DA5C
    mem[(u16)(SP_entry - 1 - 0xC)] = (u16)(t5) + mem[(u16)(SP_entry - 1 - 0xC)]; // 06DA5C
    mem[(u16)(SP_entry - 1 - 0xB)] = t9;                         // 06DA5D
    t12 = mul_ss(mem[(u16)(SP_entry - 1 + 5)], 7);               // 06DA60
    t16 = (u16)(((s16)((u16)(t12)) >> 0xF)) + mem[(u16)(SP_entry - 1 - 9)] + ((((u16)(t12) + mem[(u16)(SP_entry - 1 - 0xA)] >> 16) & 1)); // 06DA67
    mem[(u16)(SP_entry - 1 - 0xA)] = (u16)(t12) + mem[(u16)(SP_entry - 1 - 0xA)]; // 06DA67
    mem[(u16)(SP_entry - 1 - 9)] = t16;                          // 06DA68
    t20 = mem[(u16)(SP_entry - 1 - 0xB)] + mem[(u16)(SP_entry - 1 - 7)] + (((mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)]) >= 0xFFFB); // 06DA71
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)] + 5; // 06DA71
    mem[(u16)(SP_entry - 1 - 0xD)] = t20;                        // 06DA72
    R1 = F_08FE15(local_15, local_14);                           // 06DA73
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 06DA75
    t22 = mem[(u16)(SP_entry - 1 - 0xB)] + mem[(u16)(SP_entry - 1 - 7)] + (((mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)]) >= 0xFFFC); // 06DA7E
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1 - 0xC)] + mem[(u16)(SP_entry - 1 - 8)] + 4; // 06DA7E
    mem[(u16)(SP_entry - 1 - 0xD)] = t22;                        // 06DA7F
    R1 = F_08FE15(local_15, local_14);                           // 06DA80
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06DA82
    t24 = mem[(u16)(SP_entry - 1 - 9)] + mem[(u16)(SP_entry - 1 - 5)] + (((mem[(u16)(SP_entry - 1 - 0xA)] + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)) + ((u16)(mem[(u16)(SP_entry - 1 - 0xA)] + mem[(u16)(SP_entry - 1 - 6)]) >= 0xFFFD); // 06DA8B
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1 - 0xA)] + mem[(u16)(SP_entry - 1 - 6)] + 3; // 06DA8B
    mem[(u16)(SP_entry - 1 - 0xD)] = t24;                        // 06DA8C
    R1 = F_08FE15(local_15, local_14);                           // 06DA8D
    mem[(u16)(SP_entry - 1)] = R1;                               // 06DA8F
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1)];         // 06DA91
    t29 = (u16)(((s16)mem[(u16)(SP_entry - 1)] >> 0xF)) + mem[(u16)(SP_entry - 1 - 3)] + (((mem[(u16)(SP_entry - 1)] + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 06DA9B
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1)] + mem[(u16)(SP_entry - 1 - 4)]; // 06DA9B
    mem[(u16)(SP_entry - 1 - 0xD)] = t29;                        // 06DA9C
    R1 = F_08FE15(local_15, local_14);                           // 06DA9D
    mem[(u16)(SP_entry - 1 - 0x10)] = (u16)(((s16)mem[(u16)(SP_entry - 1)] >> 0xF)) + mem[(u16)(SP_entry - 1 - 3)] + (((mem[(u16)(SP_entry - 1)] + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 06DAA9
    mem[(u16)(SP_entry - 1 - 0xF)] = mem[(u16)(SP_entry - 1 - 4)] + mem[(u16)(SP_entry - 1)]; // 06DAAE
    mem[(u16)(SP_entry - 1 - 0xE)] = mem[(u16)(SP_entry - 1 - 1)]; // 06DAB2
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 - 2)]; // 06DAB6
    R1 = F_0791CD(local_17, local_16, local_15, local_14);       // 06DAB7
    t36 = mem[(u16)(SP_entry - 1 + 2)];                          // 06DABA
    goto *(((t36 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06DABA
}

// prologue, 4 caller(s); register inputs: -; may write: R1
void F_06DABB(void)
{
    frame_0 = BP;                                                // 06DABB
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06DABF
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06DABF
}

// prologue, 3 caller(s); register inputs: -; may write: R1
void F_06DAC0(void)
{
    frame_0 = BP;                                                // 06DAC0
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06DAC4
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06DAC4
}

// call, 16 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06DAC5(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 06DAC5
    if (mem[(u16)(SP_entry - 1 + 7)] != 0) goto L_06DACE;     // 06DACB
    goto L_06DC81;                                         // 06DACC
L_06DACE:
    local_41 = arg_1;                                            // 06DAD2
    local_40 = arg_2;                                            // 06DAD6
    R1 = F_06D8D3();                                             // 06DAD7
    local_39 = R1;                                               // 06DADA
    local_38 = R2;                                               // 06DADB
    R1 = F_06DAC0();                                             // 06DADC
    local_34 = R1;                                               // 06DADE
    local_33 = local_39;                                         // 06DAE0
    local_32 = local_38;                                         // 06DAE2
    local_31 = 0x28C5;                                           // 06DAE5
    local_30 = 0;                                                // 06DAE7
    t10 = arg_0;                                                 // 06DAED
    t11 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DAED
    local_40 = ((s16)arg_0 >> 0xF);                              // 06DAED
    mem[(u16)(SP_entry + 0xFFD8 - 1)] = t10;                     // 06DAEE
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1)] = 0;                   // 06DAF1
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1)] = 0xA;             // 06DAF1
    R1 = F_091EFB();                                             // 06DAF2
    t14 = R2 + local_30 + (((R1 + local_31 >> 16) & 1)) + (u16)((u16)(((s16)local_34 >> 0xF)) << 1 | (((((s16)local_34 >> 0xC) & 0xF | (((s16)local_34 >> 8) & 0xF | (((s16)local_34 >> 4) & 0xF | ((local_34 & 0xF | t11 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_34 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_31) + (u16)(local_34 << 1) >> 16) & 1)) & 0x3F; // 06DB05
    t16 = R1 + local_31 + (u16)(local_34 << 1);                  // 06DB05
    mem[((R2 + local_30 + (((R1 + local_31 >> 16) & 1)) + (u16)((u16)(((s16)local_34 >> 0xF)) << 1 | (((((s16)local_34 >> 0xC) & 0xF | (((s16)local_34 >> 8) & 0xF | (((s16)local_34 >> 4) & 0xF | ((local_34 & 0xF | t11 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_34 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_31) + (u16)(local_34 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_31 + (u16)(local_34 << 1))] = local_33; // 06DB05
    mem[((t14 + (t16 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t16 + 1)] = local_32; // 06DB07
    local_29 = 0x28C2;                                           // 06DB0A
    local_28 = 0;                                                // 06DB0C
    t28 = arg_0;                                                 // 06DB12
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 06DB12
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1)] = t28; // 06DB13
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DB16
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DB16
    R1 = F_091EFB();                                             // 06DB17
    if ((mem[((R2 + local_28 + (((R1 + local_29 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_29)] & 1) == 0) goto L_06DB27;     // 06DB22
    local_37 = 0x7F00;                                           // 06DB25
    goto L_06DB2A;                                         // 06DB26
L_06DB27:
    local_37 = 0x7000;                                           // 06DB29
L_06DB2A:
    local_27 = 0x28C2;                                           // 06DB2C
    local_26 = 0;                                                // 06DB2E
    t33 = arg_0;                                                 // 06DB34
    local_40 = ((s16)arg_0 >> 0xF);                              // 06DB34
    mem[(u16)(SP_entry + 0xFFD8 - 1)] = t33;                     // 06DB35
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1)] = 0;                   // 06DB38
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1)] = 0xA;             // 06DB38
    R1 = F_091EFB();                                             // 06DB39
    if ((mem[((R2 + local_26 + (((R1 + local_27 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_27)] & 2) == 0) goto L_06DB6B;     // 06DB44
    local_41 = arg_1;                                            // 06DB49
    local_25 = 0x28C2;                                           // 06DB4C
    local_24 = 0;                                                // 06DB4E
    t39 = arg_0;                                                 // 06DB54
    local_42 = ((s16)arg_0 >> 0xF);                              // 06DB54
    mem[(u16)(SP_entry + 0xFFD6 - 1)] = t39;                     // 06DB55
    mem[(u16)(SP_entry + 0xFFD6 - 1 - 1)] = 0;                   // 06DB58
    mem[(u16)(SP_entry + 0xFFD6 - 1 - 1 - 1)] = 0xA;             // 06DB58
    R1 = F_091EFB();                                             // 06DB59
    mem[(u16)(SP_entry + 0xFFD6 - 1 - 1 - 1 - 1 + 6)] = mem[((R2 + local_24 + (((R1 + local_25 >> 16) & 1)) + ((u16)(R1 + local_25) >= 0xFFF7) & 0x3F) << 0x10) + (u16)(R1 + local_25 + 9)]; // 06DB66
    R1 = F_06DA1F();                                             // 06DB67
    goto L_06DB73;                                         // 06DB6A
L_06DB6B:
    local_40 = arg_1;                                            // 06DB6F
    R1 = F_06D996();                                             // 06DB70
L_06DB73:
    local_40 = arg_1;                                            // 06DB77
    R1 = F_06D961();                                             // 06DB78
    local_36 = R1;                                               // 06DB7B
    local_23 = 0x28C2;                                           // 06DB7E
    local_22 = 0;                                                // 06DB80
    t51 = arg_0;                                                 // 06DB86
    t52 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DB86
    local_40 = ((s16)arg_0 >> 0xF);                              // 06DB86
    mem[(u16)(SP_entry + 0xFFD8 - 1)] = t51;                     // 06DB87
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1)] = 0;                   // 06DB8A
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1)] = 0xA;             // 06DB8A
    R1 = F_091EFB();                                             // 06DB8B
    local_21 = mem[((R2 + local_22 + (((R1 + local_23 >> 16) & 1)) + ((u16)(R1 + local_23) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_23 + 7)] & local_37; // 06DB97
    local_20 = 0x28C2;                                           // 06DB9A
    local_19 = 0;                                                // 06DB9C
    t66 = arg_0;                                                 // 06DBA2
    t67 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | t52 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DBA2
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 06DBA2
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1)] = t66; // 06DBA3
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DBA6
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DBA6
    R1 = F_091EFB();                                             // 06DBA7
    mem[((R2 + local_19 + (((R1 + local_20 >> 16) & 1)) + ((u16)(R1 + local_20) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_20 + 7)] = local_21; // 06DBB2
    R1 = F_06DAC0();                                             // 06DBB3
    local_18 = R1;                                               // 06DBB5
    local_17 = 0x28C5;                                           // 06DBB9
    local_16 = 0;                                                // 06DBBB
    t80 = arg_0;                                                 // 06DBC1
    t81 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | t67 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DBC1
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2)] = ((s16)arg_0 >> 0xF); // 06DBC1
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1)] = t80; // 06DBC2
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1)] = 0; // 06DBC5
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1)] = 0xA; // 06DBC5
    R1 = F_091EFB();                                             // 06DBC6
    t85 = mem[(((R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + (u16)((u16)(((s16)local_18 >> 0xF)) << 1 | (((((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | t81 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_18 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_17) + (u16)(local_18 << 1) >> 16) & 1)) & 0x3F) + (R1 + local_17 + (u16)(local_18 << 1) == 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_17 + (u16)(local_18 << 1) + 1)] + (mem[((R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + (u16)((u16)(((s16)local_18 >> 0xF)) << 1 | (((((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | t81 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_18 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_17) + (u16)(local_18 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_17 + (u16)(local_18 << 1))] >= 0xFFFF); // 06DBDE
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_16 + (((R1 + local_17 >> 16) & 1)) + (u16)((u16)(((s16)local_18 >> 0xF)) << 1 | (((((s16)local_18 >> 0xC) & 0xF | (((s16)local_18 >> 8) & 0xF | (((s16)local_18 >> 4) & 0xF | ((local_18 & 0xF | t81 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_18 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_17) + (u16)(local_18 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_17 + (u16)(local_18 << 1))] + 1; // 06DBDE
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6)] = t85; // 06DBDF
    R1 = F_08FE15(local_41, local_40);                           // 06DBE0
    local_35 = R1;                                               // 06DBE3
    local_15 = 0x28C2;                                           // 06DBE6
    local_14 = 0;                                                // 06DBE8
    t91 = arg_0;                                                 // 06DBEE
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6)] = ((s16)arg_0 >> 0xF); // 06DBEE
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1)] = t91; // 06DBEF
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1)] = 0; // 06DBF2
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1)] = 0xA; // 06DBF2
    R1 = F_091EFB();                                             // 06DBF3
    local_13 = mem[((R2 + local_14 + (((R1 + local_15 >> 16) & 1)) + ((u16)(R1 + local_15) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_15 + 7)] | (local_37 ^ 0xFFFF) & local_35; // 06DC03
    local_12 = 0x28C2;                                           // 06DC06
    local_11 = 0;                                                // 06DC08
    t106 = arg_0;                                                // 06DC0E
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 06DC0E
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1)] = t106; // 06DC0F
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DC12
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 2 - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DC12
    R1 = F_091EFB();                                             // 06DC13
    mem[((R2 + local_11 + (((R1 + local_12 >> 16) & 1)) + ((u16)(R1 + local_12) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_12 + 7)] = local_13; // 06DC1E
    if ((local_36 == 0) || ((s16)local_36 < 0)) goto L_06DC2F;     // 06DC21
    local_41 = arg_0;                                            // 06DC26
    local_40 = 1;                                                // 06DC2A
    R1 = F_06D7E1();                                             // 06DC2B
    goto L_06DC3B;                                         // 06DC2E
L_06DC2F:
    local_41 = arg_0;                                            // 06DC33
    local_40 = 0;                                                // 06DC37
    R1 = F_06D7E1();                                             // 06DC38
L_06DC3B:
    local_10 = 0x28C2;                                           // 06DC3D
    local_9 = 0;                                                 // 06DC3F
    t122 = arg_0;                                                // 06DC45
    local_40 = ((s16)arg_0 >> 0xF);                              // 06DC45
    mem[(u16)(SP_entry + 0xFFD8 - 1)] = t122;                    // 06DC46
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1)] = 0;                   // 06DC49
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1)] = 0xA;             // 06DC49
    R1 = F_091EFB();                                             // 06DC4A
    local_35 = mem[((R2 + local_9 + (((R1 + local_10 >> 16) & 1)) + ((u16)(R1 + local_10) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + local_10 + 8)] & 0xFF00; // 06DC57
    local_8 = local_35;                                          // 06DC59
    local_7 = 0x28C2;                                            // 06DC5C
    local_6 = 0;                                                 // 06DC5E
    t140 = arg_0;                                                // 06DC64
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4)] = ((s16)arg_0 >> 0xF); // 06DC64
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1)] = t140; // 06DC65
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DC68
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DC68
    R1 = F_091EFB();                                             // 06DC69
    mem[((R2 + local_6 + (((R1 + local_7 >> 16) & 1)) + ((u16)(R1 + local_7) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + local_7 + 8)] = local_8; // 06DC74
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 3)] = arg_0; // 06DC78
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = local_36; // 06DC7C
    R1 = F_06D827();                                             // 06DC7D
    goto L_06DCAD;                                         // 06DC80
L_06DC81:
    R1 = F_06DAC0();                                             // 06DC81
    local_5 = R1;                                                // 06DC83
    local_4 = 0;                                                 // 06DC85
    local_3 = 0;                                                 // 06DC87
    local_2 = 0x28C5;                                            // 06DC8A
    local_1 = 0;                                                 // 06DC8C
    t156 = arg_0;                                                // 06DC92
    t157 = ((s16)arg_0 >> 0xC) & 0xF | (((s16)arg_0 >> 8) & 0xF | (((s16)arg_0 >> 4) & 0xF | ((arg_0 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DC92
    local_40 = ((s16)arg_0 >> 0xF);                              // 06DC92
    mem[(u16)(SP_entry + 0xFFD8 - 1)] = t156;                    // 06DC93
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1)] = 0;                   // 06DC96
    mem[(u16)(SP_entry + 0xFFD8 - 1 - 1 - 1)] = 0xA;             // 06DC96
    R1 = F_091EFB();                                             // 06DC97
    t160 = R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + (u16)((u16)(((s16)local_5 >> 0xF)) << 1 | (((((s16)local_5 >> 0xC) & 0xF | (((s16)local_5 >> 8) & 0xF | (((s16)local_5 >> 4) & 0xF | ((local_5 & 0xF | t157 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_5 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_2) + (u16)(local_5 << 1) >> 16) & 1)) & 0x3F; // 06DCAA
    t162 = R1 + local_2 + (u16)(local_5 << 1);                   // 06DCAA
    mem[((R2 + local_1 + (((R1 + local_2 >> 16) & 1)) + (u16)((u16)(((s16)local_5 >> 0xF)) << 1 | (((((s16)local_5 >> 0xC) & 0xF | (((s16)local_5 >> 8) & 0xF | (((s16)local_5 >> 4) & 0xF | ((local_5 & 0xF | t157 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_5 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_2) + (u16)(local_5 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_2 + (u16)(local_5 << 1))] = local_4; // 06DCAA
    mem[((t160 + (t162 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t162 + 1)] = local_3; // 06DCAC
L_06DCAD:
    return;                                                     // 06DCAE
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06DCAF(void)
{
    frame_0 = BP;                                                // 06DCAF
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 06DCB7
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 5)]; // 06DCBB
    R1 = F_06D8D3();                                             // 06DCBC
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06DCBF
    mem[(u16)(SP_entry - 1)] = R2;                               // 06DCC0
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06DCC4
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06DCC4
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06DCEC(void)
{
    frame_0 = BP;                                                // 06DCEC
    if (g_28C0 == 0) goto L_06DCF8;     // 06DCF5
    goto L_06E03E;                                         // 06DCF6
L_06DCF8:
    local_47 = 0x140;                                            // 06DCFA
    local_46 = 0xFE;                                             // 06DCFD
    local_52 = 0x2912;                                           // 06DD04
    local_51 = 0;                                                // 06DD05
    local_50 = 0;                                                // 06DD09
    t0 = ((s16)((u16)(g_28C1 << 2)) >> 0xF);                     // 06DD15
    t2 = ((s16)((u16)(g_28C1 << 2)) >> 0xC) & 0xF | (((s16)((u16)(g_28C1 << 2)) >> 8) & 0xF | (((s16)((u16)(g_28C1 << 2)) >> 4) & 0xF | (g_28C1 << 2 & 0xF | ((SB << 2 | g_28C1 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DD15
    local_49 = g_28C1 << 2;                                      // 06DD15
    local_48 = t0;                                               // 06DD16
    F_06C838(local_52, local_51, local_50, local_49, local_48);  // 06DD17
    local_52 = 0x2992;                                           // 06DD1E
    local_51 = 0;                                                // 06DD1F
    local_50 = 0;                                                // 06DD23
    t4 = ((s16)g_28C1 >> 0xF);                                   // 06DD2E
    t6 = ((s16)g_28C1 >> 0xC) & 0xF | (((s16)g_28C1 >> 8) & 0xF | (((s16)g_28C1 >> 4) & 0xF | ((g_28C1 & 0xF | t2 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DD2E
    local_49 = g_28C1;                                           // 06DD2E
    local_48 = t4;                                               // 06DD2F
    F_06C838(local_52, local_51, local_50, local_49, local_48);  // 06DD30
    local_45 = 0;                                                // 06DD34
    local_44 = 0;                                                // 06DD36
    local_43 = 0;                                                // 06DD38
    SB = t6;                                                     // 06DD38
L_06DD39:
    if ((s16)local_43 <= (s16)7) goto L_06DD3E;     // 06DD3B
    goto L_06E039;                                         // 06DD3C
L_06DD3E:
    R1 = F_06DABB();                                             // 06DD3E
    local_34 = R1;                                               // 06DD40
    local_33 = 0x28C5;                                           // 06DD43
    local_32 = 0;                                                // 06DD45
    t10 = local_43;                                              // 06DD4B
    t11 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DD4B
    local_48 = ((s16)local_43 >> 0xF);                           // 06DD4B
    mem[(u16)(SP_entry + 0xFFD0 - 1)] = t10;                     // 06DD4C
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1)] = 0;                   // 06DD4F
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1)] = 0xA;             // 06DD4F
    R1 = F_091EFB();                                             // 06DD50
    t14 = (R2 + local_32 + (((R1 + local_33 >> 16) & 1)) + (u16)((u16)(((s16)local_34 >> 0xF)) << 1 | (((((s16)local_34 >> 0xC) & 0xF | (((s16)local_34 >> 8) & 0xF | (((s16)local_34 >> 4) & 0xF | ((local_34 & 0xF | t11 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_34 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_33) + (u16)(local_34 << 1) >> 16) & 1)) & 0x3F) + (R1 + local_33 + (u16)(local_34 << 1) == 0xFFFF) & 0x3F; // 06DD63
    t16 = R1 + local_33 + (u16)(local_34 << 1) + 1;              // 06DD63
    t21 = ((((((((s16)local_34 >> 0xC) & 0xF | (((s16)local_34 >> 8) & 0xF | (((s16)local_34 >> 4) & 0xF | ((local_34 & 0xF | t11 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_34 >> 0xC) & 0xF) << 1 | (u16)(((s16)local_34 >> 0xF)) >> 0xF) & 0xF) << 1 | local_34 >> 0xF) & 0xF; // 06DD63
    local_31 = mem[((R2 + local_32 + (((R1 + local_33 >> 16) & 1)) + (u16)((u16)(((s16)local_34 >> 0xF)) << 1 | (((((s16)local_34 >> 0xC) & 0xF | (((s16)local_34 >> 8) & 0xF | (((s16)local_34 >> 4) & 0xF | ((local_34 & 0xF | t11 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_34 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_33) + (u16)(local_34 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_33 + (u16)(local_34 << 1))]; // 06DD63
    SB = t21;                                                    // 06DD66
    if (mem[(t14 << 0x10) + t16] != 0) goto L_06DD6C;     // 06DD66
    if (local_31 != 0) goto L_06DD6C;     // 06DD69
    goto L_06E034;                                         // 06DD6A
L_06DD6C:
    local_30 = 0x28C2;                                           // 06DD6E
    local_29 = 0;                                                // 06DD70
    t26 = local_43;                                              // 06DD76
    t27 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DD76
    local_48 = ((s16)local_43 >> 0xF);                           // 06DD76
    mem[(u16)(SP_entry + 0xFFD0 - 1)] = t26;                     // 06DD77
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1)] = 0;                   // 06DD7A
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1)] = 0xA;             // 06DD7A
    R1 = F_091EFB();                                             // 06DD7B
    t35 = ((s16)(((s16)mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] >> 4) & 3) >> 0xC) & 0xF | (((s16)(((s16)mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] >> 4) & 3) >> 8) & 0xF | (((s16)(((s16)mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] >> 4) & 3) >> 4) & 0xF | (((s16)mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] >> 4) & 3 | ((mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] & 0xF | t27 >> 4) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DD93
    local_42 = mem[0x09CAC3 + (s16)(((s16)mem[((R2 + local_29 + (((R1 + local_30 >> 16) & 1)) + ((u16)(R1 + local_30) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_30 + 7)] >> 4) & 3)]; // 06DD93
    local_28 = 0x28C2;                                           // 06DD96
    local_27 = 0;                                                // 06DD98
    t40 = local_43;                                              // 06DD9E
    t41 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t35 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DD9E
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_43 >> 0xF); // 06DD9E
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1)] = t40; // 06DD9F
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DDA2
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DDA2
    R1 = F_091EFB();                                             // 06DDA3
    t49 = ((s16)(((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 6) & 3) >> 0xC) & 0xF | (((s16)(((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 6) & 3) >> 8) & 0xF | (((s16)(((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 6) & 3) >> 4) & 0xF | (((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 6) & 3 | ((((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 4) & 3) << 2 | ((mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] & 0xF | t41 >> 4) & 0xF) >> 2) >> 4) >> 4) >> 4) >> 4; // 06DDBC
    local_41 = mem[0x09CAC3 + (s16)(((s16)mem[((R2 + local_27 + (((R1 + local_28 >> 16) & 1)) + ((u16)(R1 + local_28) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_28 + 7)] >> 6) & 3)]; // 06DDBC
    local_40 = 0;                                                // 06DDBE
    SB = t49;                                                    // 06DDBE
L_06DDBF:
    if ((s16)local_40 <= (s16)3) goto L_06DDC4;     // 06DDC1
    goto L_06E02E;                                         // 06DDC2
L_06DDC4:
    R1 = F_06DABB();                                             // 06DDC4
    local_26 = R1;                                               // 06DDC6
    t54 = local_40 << 1;                                         // 06DDCE
    t55 = ((s16)((u16)(local_40 << 1)) >> 0xC) & 0xF | (((s16)((u16)(local_40 << 1)) >> 8) & 0xF | (((s16)((u16)(local_40 << 1)) >> 4) & 0xF | (local_40 << 1 & 0xF | ((SB << 1 | local_40 >> 0xF) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DDCE
    local_25 = ((s16)((u16)(local_40 << 1)) >> 0xF);             // 06DDCE
    local_24 = t54;                                              // 06DDCF
    local_23 = 0x28C5;                                           // 06DDD2
    local_22 = 0;                                                // 06DDD4
    t59 = local_43;                                              // 06DDDA
    t60 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t55 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DDDA
    local_50 = ((s16)local_43 >> 0xF);                           // 06DDDA
    mem[(u16)(SP_entry + 0xFFCE - 1)] = t59;                     // 06DDDB
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1)] = 0;                   // 06DDDE
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1)] = 0xA;             // 06DDDE
    R1 = F_091EFB();                                             // 06DDDF
    t64 = mem[(((R2 + local_22 + (((R1 + local_23 >> 16) & 1)) + (u16)((u16)(((s16)local_26 >> 0xF)) << 1 | (((((s16)local_26 >> 0xC) & 0xF | (((s16)local_26 >> 8) & 0xF | (((s16)local_26 >> 4) & 0xF | ((local_26 & 0xF | t60 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_26 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_23) + (u16)(local_26 << 1) >> 16) & 1)) & 0x3F) + (R1 + local_23 + (u16)(local_26 << 1) == 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_23 + (u16)(local_26 << 1) + 1)] + local_25 + (((mem[((R2 + local_22 + (((R1 + local_23 >> 16) & 1)) + (u16)((u16)(((s16)local_26 >> 0xF)) << 1 | (((((s16)local_26 >> 0xC) & 0xF | (((s16)local_26 >> 8) & 0xF | (((s16)local_26 >> 4) & 0xF | ((local_26 & 0xF | t60 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_26 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_23) + (u16)(local_26 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_23 + (u16)(local_26 << 1))] + local_24 >> 16) & 1)); // 06DDF9
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_22 + (((R1 + local_23 >> 16) & 1)) + (u16)((u16)(((s16)local_26 >> 0xF)) << 1 | (((((s16)local_26 >> 0xC) & 0xF | (((s16)local_26 >> 8) & 0xF | (((s16)local_26 >> 4) & 0xF | ((local_26 & 0xF | t60 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_26 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_23) + (u16)(local_26 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_23 + (u16)(local_26 << 1))] + local_24; // 06DDF9
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6)] = t64;     // 06DDFA
    R1 = F_08FE15(local_49, local_48);                           // 06DDFB
    if (R1 != 0xFFFF) goto L_06DE0A;     // 06DE00
    t72 = (SB << 2 | local_40 >> 0xE) & 0xF;                     // 06DE04
    local_45 = (u16)(local_40 << 2) + local_45;                  // 06DE04
    local_44 = local_40 + local_44;                              // 06DE07
    SB = t72;                                                    // 06DE08
    goto L_06E02E;                                         // 06DE08
L_06DE0A:
    local_39 = 0xC;                                              // 06DE0B
    R1 = F_06DABB();                                             // 06DE0C
    local_21 = R1;                                               // 06DE0E
    t81 = local_40 << 1;                                         // 06DE16
    t82 = ((s16)((u16)(local_40 << 1)) >> 0xC) & 0xF | (((s16)((u16)(local_40 << 1)) >> 8) & 0xF | (((s16)((u16)(local_40 << 1)) >> 4) & 0xF | (local_40 << 1 & 0xF | ((SB << 1 | local_40 >> 0xF) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DE16
    local_20 = ((s16)((u16)(local_40 << 1)) >> 0xF);             // 06DE16
    local_19 = t81;                                              // 06DE17
    local_18 = 0x28C5;                                           // 06DE1A
    local_17 = 0;                                                // 06DE1C
    t86 = local_43;                                              // 06DE22
    t87 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t82 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DE22
    local_50 = ((s16)local_43 >> 0xF);                           // 06DE22
    mem[(u16)(SP_entry + 0xFFCE - 1)] = t86;                     // 06DE23
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1)] = 0;                   // 06DE26
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1)] = 0xA;             // 06DE26
    R1 = F_091EFB();                                             // 06DE27
    t91 = mem[(((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) + (u16)((u16)(((s16)local_21 >> 0xF)) << 1 | (((((s16)local_21 >> 0xC) & 0xF | (((s16)local_21 >> 8) & 0xF | (((s16)local_21 >> 4) & 0xF | ((local_21 & 0xF | t87 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_21 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_18) + (u16)(local_21 << 1) >> 16) & 1)) & 0x3F) + (R1 + local_18 + (u16)(local_21 << 1) == 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_18 + (u16)(local_21 << 1) + 1)] + local_20 + (((mem[((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) + (u16)((u16)(((s16)local_21 >> 0xF)) << 1 | (((((s16)local_21 >> 0xC) & 0xF | (((s16)local_21 >> 8) & 0xF | (((s16)local_21 >> 4) & 0xF | ((local_21 & 0xF | t87 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_21 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_18) + (u16)(local_21 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_18 + (u16)(local_21 << 1))] + local_19 >> 16) & 1)) + ((u16)(mem[((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) + (u16)((u16)(((s16)local_21 >> 0xF)) << 1 | (((((s16)local_21 >> 0xC) & 0xF | (((s16)local_21 >> 8) & 0xF | (((s16)local_21 >> 4) & 0xF | ((local_21 & 0xF | t87 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_21 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_18) + (u16)(local_21 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_18 + (u16)(local_21 << 1))] + local_19) >= 0xFFFF); // 06DE43
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_17 + (((R1 + local_18 >> 16) & 1)) + (u16)((u16)(((s16)local_21 >> 0xF)) << 1 | (((((s16)local_21 >> 0xC) & 0xF | (((s16)local_21 >> 8) & 0xF | (((s16)local_21 >> 4) & 0xF | ((local_21 & 0xF | t87 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_21 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_18) + (u16)(local_21 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_18 + (u16)(local_21 << 1))] + local_19 + 1; // 06DE43
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6)] = t91;     // 06DE44
    R1 = F_08FE15(local_49, local_48);                           // 06DE45
    local_2 = R1;                                                // 06DE48
    t101 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 3 & 0xF | ((SB << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DE58
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 3) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2915)] = local_2; // 06DE58
    t109 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 3 & 0xF | ((t101 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DE69
    local_1 = mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 3) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2915)] & local_39; // 06DE69
    t118 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 3 & 0xF | ((t109 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DE79
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 3) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2915)] = local_1; // 06DE79
    t126 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 3 & 0xF | ((t118 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DE89
    local_16 = mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 3) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2915)]; // 06DE89
    local_15 = 0x28C2;                                           // 06DE8C
    local_14 = 0;                                                // 06DE8E
    t131 = local_43;                                             // 06DE94
    t132 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t126 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DE94
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6)] = ((s16)local_43 >> 0xF); // 06DE94
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1)] = t131; // 06DE95
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1)] = 0; // 06DE98
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1)] = 0xA; // 06DE98
    R1 = F_091EFB();                                             // 06DE99
    local_1 = mem[((R2 + local_14 + (((R1 + local_15 >> 16) & 1)) + ((u16)(R1 + local_15) >= 0xFFF9) & 0x3F) << 0x10) + (u16)(R1 + local_15 + 7)] & (local_39 ^ 0xFFFF) | local_16; // 06DEAA
    t150 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 3 & 0xF | ((t132 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DEBA
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 3)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 3) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2915)] = local_1; // 06DEBA
    local_13 = 0x28C2;                                           // 06DEBD
    local_12 = 0;                                                // 06DEBF
    t154 = local_43;                                             // 06DEC5
    t155 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t150 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DEC5
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_43 >> 0xF); // 06DEC5
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1)] = t154; // 06DEC6
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DEC9
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DEC9
    R1 = F_091EFB();                                             // 06DECA
    local_2 = mem[((R2 + local_12 + (((R1 + local_13 >> 16) & 1)) + ((u16)(R1 + local_13) >= 0xFFF8) & 0x3F) << 0x10) + (u16)(R1 + local_13 + 8)]; // 06DED5
    t173 = ((s16)((u16)(local_40 + local_44)) >> 0xC) & 0xF | (((s16)((u16)(local_40 + local_44)) >> 8) & 0xF | (((s16)((u16)(local_40 + local_44)) >> 4) & 0xF | ((local_40 + local_44 & 0xF | t155 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DEE3
    mem[(((u16)(((s16)((u16)(local_40 + local_44)) >> 0xF)) + ((u16)(local_40 + local_44) >= 0xD66E) & 0x3F) << 0x10) + (u16)(local_40 + local_44 + 0x2992)] = local_2; // 06DEE3
    SB = t173;                                                   // 06DEE6
    if (local_40 == 0) goto L_06DEF1;     // 06DEE6
    if (local_40 == 1) goto L_06DEF6;     // 06DEE9
    if (local_40 == 2) goto L_06DEFC;     // 06DEEC
    if (local_40 == 3) goto L_06DF02;     // 06DEEF
    goto L_06DF09;                                         // 06DEF0
L_06DEF1:
    local_38 = 0;                                                // 06DEF2
    local_37 = 0;                                                // 06DEF4
    goto L_06DF09;                                         // 06DEF5
L_06DEF6:
    local_38 = 0x40;                                             // 06DEF8
    local_37 = 0;                                                // 06DEFA
    goto L_06DF09;                                         // 06DEFB
L_06DEFC:
    local_38 = 0;                                                // 06DEFD
    local_37 = 0x40;                                             // 06DF00
    goto L_06DF09;                                         // 06DF01
L_06DF02:
    local_38 = 0x40;                                             // 06DF04
    local_37 = 0x40;                                             // 06DF07
    goto L_06DF09;                                         // 06DF08
L_06DF09:
    if (g_58D7 != 0) goto L_06DF11;     // 06DF0E
    goto L_06DF5D;                                         // 06DF0F
L_06DF11:
    R1 = F_06DABB();                                             // 06DF11
    local_11 = R1;                                               // 06DF13
    t177 = local_40 << 1;                                        // 06DF1B
    t178 = ((s16)((u16)(local_40 << 1)) >> 0xC) & 0xF | (((s16)((u16)(local_40 << 1)) >> 8) & 0xF | (((s16)((u16)(local_40 << 1)) >> 4) & 0xF | (local_40 << 1 & 0xF | ((SB << 1 | local_40 >> 0xF) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DF1B
    local_10 = ((s16)((u16)(local_40 << 1)) >> 0xF);             // 06DF1B
    local_9 = t177;                                              // 06DF1C
    local_8 = 0x28C5;                                            // 06DF1F
    local_7 = 0;                                                 // 06DF21
    t182 = local_43;                                             // 06DF27
    t183 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t178 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DF27
    local_50 = ((s16)local_43 >> 0xF);                           // 06DF27
    mem[(u16)(SP_entry + 0xFFCE - 1)] = t182;                    // 06DF28
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1)] = 0;                   // 06DF2B
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1)] = 0xA;             // 06DF2B
    R1 = F_091EFB();                                             // 06DF2C
    t187 = mem[(((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + (u16)((u16)(((s16)local_11 >> 0xF)) << 1 | (((((s16)local_11 >> 0xC) & 0xF | (((s16)local_11 >> 8) & 0xF | (((s16)local_11 >> 4) & 0xF | ((local_11 & 0xF | t183 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_11 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_8) + (u16)(local_11 << 1) >> 16) & 1)) & 0x3F) + (R1 + local_8 + (u16)(local_11 << 1) == 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_8 + (u16)(local_11 << 1) + 1)] + local_10 + (((mem[((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + (u16)((u16)(((s16)local_11 >> 0xF)) << 1 | (((((s16)local_11 >> 0xC) & 0xF | (((s16)local_11 >> 8) & 0xF | (((s16)local_11 >> 4) & 0xF | ((local_11 & 0xF | t183 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_11 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_8) + (u16)(local_11 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_8 + (u16)(local_11 << 1))] + local_9 >> 16) & 1)); // 06DF46
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 5)] = mem[((R2 + local_7 + (((R1 + local_8 >> 16) & 1)) + (u16)((u16)(((s16)local_11 >> 0xF)) << 1 | (((((s16)local_11 >> 0xC) & 0xF | (((s16)local_11 >> 8) & 0xF | (((s16)local_11 >> 4) & 0xF | ((local_11 & 0xF | t183 >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_11 >> 0xC) & 0xF) >> 3) + ((((u16)(R1 + local_8) + (u16)(local_11 << 1) >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_8 + (u16)(local_11 << 1))] + local_9; // 06DF46
    mem[(u16)(SP_entry + 0xFFCE - 1 - 1 - 1 - 1 + 6)] = t187;    // 06DF47
    R1 = F_08FE15(local_49, local_48);                           // 06DF48
    local_1 = R1;                                                // 06DF4B
    t197 = ((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 & 0xF | ((SB << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DF5A
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2912)] = local_1; // 06DF5A
    SB = t197;                                                   // 06DF5B
    goto L_06DFC9;                                         // 06DF5B
L_06DF5D:
    if (local_38 != 0) goto L_06DF78;     // 06DF5F
    if (local_37 != 0) goto L_06DF78;     // 06DF62
    t203 = (SB << 2 | local_43 >> 0xE) & 0xF;                    // 06DF66
    local_2 = (u16)(local_43 << 2) + 1;                          // 06DF66
    t211 = ((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 & 0xF | ((t203 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DF75
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2912)] = local_2; // 06DF75
    SB = t211;                                                   // 06DF76
    goto L_06DFC9;                                         // 06DF76
L_06DF78:
    if (local_38 != 0x40) goto L_06DF93;     // 06DF7B
    if (local_37 != 0) goto L_06DF93;     // 06DF7E
    t217 = (SB << 2 | local_43 >> 0xE) & 0xF;                    // 06DF82
    local_1 = (u16)(local_43 << 2) + 2;                          // 06DF82
    t225 = ((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 & 0xF | ((t217 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DF91
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2912)] = local_1; // 06DF91
    SB = t225;                                                   // 06DF92
    goto L_06DFC9;                                         // 06DF92
L_06DF93:
    if (local_38 != 0) goto L_06DFAE;     // 06DF95
    if (local_37 != 0x40) goto L_06DFAE;     // 06DF99
    t231 = (SB << 2 | local_43 >> 0xE) & 0xF;                    // 06DF9D
    local_2 = (u16)(local_43 << 2) + 3;                          // 06DF9D
    t239 = ((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 & 0xF | ((t231 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DFAC
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2912)] = local_2; // 06DFAC
    SB = t239;                                                   // 06DFAD
    goto L_06DFC9;                                         // 06DFAD
L_06DFAE:
    if (local_38 != 0x40) goto L_06DFC9;     // 06DFB1
    if (local_37 != 0x40) goto L_06DFC9;     // 06DFB5
    t245 = (SB << 2 | local_43 >> 0xE) & 0xF;                    // 06DFB9
    local_1 = (u16)(local_43 << 2) + 4;                          // 06DFB9
    t253 = ((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 & 0xF | ((t245 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06DFC8
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2912)] = local_1; // 06DFC8
    SB = t253;                                                   // 06DFC8
L_06DFC9:
    local_6 = 0x28C2;                                            // 06DFCB
    local_5 = 0;                                                 // 06DFCD
    t257 = local_43;                                             // 06DFD3
    t258 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DFD3
    local_48 = ((s16)local_43 >> 0xF);                           // 06DFD3
    mem[(u16)(SP_entry + 0xFFD0 - 1)] = t257;                    // 06DFD4
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1)] = 0;                   // 06DFD7
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1)] = 0xA;             // 06DFD7
    R1 = F_091EFB();                                             // 06DFD8
    local_36 = mem[((R2 + local_5 + (((R1 + local_6 >> 16) & 1)) + ((u16)(R1 + local_6) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R1 + local_6 + 1)] + local_38; // 06DFE4
    local_4 = 0x28C2;                                            // 06DFE7
    local_3 = 0;                                                 // 06DFE9
    t272 = local_43;                                             // 06DFEF
    t273 = ((s16)local_43 >> 0xC) & 0xF | (((s16)local_43 >> 8) & 0xF | (((s16)local_43 >> 4) & 0xF | ((local_43 & 0xF | t258 >> 4) & 0xF) >> 4) >> 4) >> 4; // 06DFEF
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4)] = ((s16)local_43 >> 0xF); // 06DFEF
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1)] = t272; // 06DFF0
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 06DFF3
    mem[(u16)(SP_entry + 0xFFD0 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0xA; // 06DFF3
    R1 = F_091EFB();                                             // 06DFF4
    local_35 = mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) + ((u16)(R1 + local_4) >= 0xFFFE) & 0x3F) << 0x10) + (u16)(R1 + local_4 + 2)] + local_37; // 06E000
    local_2 = local_36 & 0x3FF;                                  // 06E004
    t293 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 1)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 1)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 1)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 1 & 0xF | ((t273 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06E014
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 1)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 1) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2913)] = local_2; // 06E014
    local_1 = local_35 & 0x3FF;                                  // 06E018
    t303 = ((s16)((u16)((u16)(local_40 << 2) + local_45 + 2)) >> 0xC) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 2)) >> 8) & 0xF | (((s16)((u16)((u16)(local_40 << 2) + local_45 + 2)) >> 4) & 0xF | ((u16)(local_40 << 2) + local_45 + 2 & 0xF | ((t293 << 2 | local_40 >> 0xE) & 0xF) >> 4) >> 4) >> 4) >> 4; // 06E028
    mem[(((u16)(((s16)((u16)((u16)(local_40 << 2) + local_45 + 2)) >> 0xF)) + ((u16)((u16)(local_40 << 2) + local_45 + 2) >= 0xD6EE) & 0x3F) << 0x10) + (u16)((u16)(local_40 << 2) + local_45 + 0x2914)] = local_1; // 06E028
    local_40 = local_40 + 1;                                     // 06E02B
    SB = t303;                                                   // 06E02C
    goto L_06DDBF;                                         // 06E02C
L_06E02E:
    local_45 = local_45 + 0x10;                                  // 06E030
    local_44 = local_44 + 4;                                     // 06E033
L_06E034:
    local_43 = local_43 + 1;                                     // 06E036
    goto L_06DD39;                                         // 06E037
L_06E039:
    g_28C0 = 1;                                                  // 06E03D
L_06E03E:
    return;                                                     // 06E03F
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06E1B6(void)
{
    frame_0 = BP;                                                // 06E1B6
    R1 = F_07976E();                                             // 06E1BA
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06E1BD
    mem[(u16)(SP_entry - 1)] = R2;                               // 06E1BE
    t1 = mem[(u16)(SP_entry - 1)];                               // 06E1C4
    g_50DB = mem[(u16)(SP_entry - 1 - 1)];                       // 06E1C4
    g_50DC = t1;                                                 // 06E1C5
    g_4FE8 = 0xFF;                                               // 06E1CB
    g_4F83 = 4;                                                  // 06E1D0
    g_4E88 = g_4E88 & 0xFEFF;                                    // 06E1DA
    t5 = mem[(u16)(SP_entry - 1)];                               // 06E1E0
    g_4F94 = mem[(u16)(SP_entry - 1 - 1)];                       // 06E1E0
    g_4F95 = t5;                                                 // 06E1E1
    t7 = mem[(u16)(SP_entry - 1)];                               // 06E1E7
    g_4F96 = mem[(u16)(SP_entry - 1 - 1)];                       // 06E1E7
    g_4F97 = t7;                                                 // 06E1E8
    g_531F = 0;                                                  // 06E1ED
    t8 = mem[(u16)(SP_entry - 1 + 2)];                           // 06E1EF
    goto *(((t8 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06E1EF
}

// table_09C4CE, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06E1F0(void)
{
    frame_0 = BP;                                                // 06E1F0
    mem[(u16)(SP_entry - 1 - 0x2C)] = 0;                         // 06E1F5
    R1 = F_07976E();                                             // 06E1F6
    mem[(u16)(SP_entry - 1 - 0x2B)] = R1;                        // 06E1F8
    mem[(u16)(SP_entry - 1 - 0x2A)] = R2;                        // 06E1F9
    R1 = F_0893B7();  /* register inputs: R2 */                  // 06E1FA
    R1 = F_062CA2();                                             // 06E1FC
    t2 = mem[(u16)(SP_entry - 1 - 0x2B)] - g_4F94;               // 06E205
    t3 = mem[(u16)(SP_entry - 1 - 0x2A)] + (u16)~g_4F95 + (mem[(u16)(SP_entry - 1 - 0x2B)] >= g_4F94); // 06E205
    mem[(u16)(SP_entry - 1 - 0x1E)] = mem[(u16)(SP_entry - 1 - 0x2A)] + (u16)~g_4F95 + (mem[(u16)(SP_entry - 1 - 0x2B)] >= g_4F94); // 06E205
    mem[(u16)(SP_entry - 1 - 0x1F)] = t2;                        // 06E206
    if (t3 < 0) goto L_06E21F;     // 06E208
    if (local_31 != 0) goto L_06E20F;     // 06E20B
    if (local_32 <= 9) goto L_06E21F;     // 06E20E
L_06E20F:
    t8 = local_43;                                               // 06E214
    g_4F94 = local_44;                                           // 06E214
    g_4F95 = t8;                                                 // 06E215
    local_46 = 0x99;                                             // 06E21B
    R1 = F_05D2E5(local_46);                                     // 06E21C
L_06E21F:
    t11 = local_44 - g_4F96;                                     // 06E226
    t12 = local_43 + (u16)~g_4F97 + (local_44 >= g_4F96);        // 06E226
    local_29 = local_43 + (u16)~g_4F97 + (local_44 >= g_4F96);   // 06E226
    local_30 = t11;                                              // 06E227
    if (t12 < 0) goto L_06E24B;     // 06E229
    if (local_29 != 0) goto L_06E230;     // 06E22C
    if (local_30 <= 0x18) goto L_06E24B;     // 06E22F
L_06E230:
    if (g_5351 != 0) goto L_06E23F;     // 06E235
    local_46 = 3;                                                // 06E23A
    F_08CFC4();                                                  // 06E23B
    goto L_06E24B;                                         // 06E23E
L_06E23F:
    g_5351 = 0;                                                  // 06E243
    t17 = local_43;                                              // 06E249
    g_4F96 = local_44;                                           // 06E249
    g_4F97 = t17;                                                // 06E24A
L_06E24B:
    if (g_4F8A != 1) goto L_06E284;     // 06E250
    if (g_50F1 == 0) goto L_06E284;     // 06E256
    g_4F84 = g_4F83;                                             // 06E25E
    if (g_4F8B != 0) goto L_06E267;     // 06E264
    R1 = F_06F9A9();                                             // 06E265
L_06E267:
    g_4F8B = 1;                                                  // 06E26B
    t21 = local_43;                                              // 06E271
    g_50DB = local_44;                                           // 06E271
    g_50DC = t21;                                                // 06E272
    local_46 = g_50F1;                                           // 06E27A
    R1 = F_061E3C();                                             // 06E27B
    g_4F83 = 0x1F;                                               // 06E282
    goto L_06E28F;                                         // 06E283
L_06E284:
    if (g_50F1 != 0) goto L_06E28F;     // 06E289
    g_4F8B = 0;                                                  // 06E28E
L_06E28F:
    g_50F2 = g_50F1;                                             // 06E296
    g_50F1 = 0;                                                  // 06E29B
    R1 = F_07E947();                                             // 06E29C
    R1 = F_08D3F7();                                             // 06E29E
    F_08EC5D();                                                  // 06E2A0
    if (g_5320 == 0xFF) goto L_06E2BF;     // 06E2A8
    g_5321 = 1;                                                  // 06E2AD
    local_46 = g_5320;                                           // 06E2B5
    R1 = F_05DE46();                                             // 06E2B6
    g_5320 = 0xFF;                                               // 06E2BE
L_06E2BF:
    t30 = local_44 - g_50DB;                                     // 06E2C6
    t31 = local_43 + (u16)~g_50DC + (local_44 >= g_50DB);        // 06E2C6
    local_27 = local_43 + (u16)~g_50DC + (local_44 >= g_50DB);   // 06E2C6
    local_28 = t30;                                              // 06E2C7
    R2 = 0x50DB;                                                 // 06E2C9
    if (t31 < 0) goto L_06E2EC;     // 06E2C9
    if (local_27 != 0) goto L_06E2D1;     // 06E2CC
    if (local_28 <= 0x4B0) goto L_06E2EC;     // 06E2D0
L_06E2D1:
    if (g_4F83 == 0x15) goto L_06E2EC;     // 06E2D6
    if (g_4F83 == 0x16) goto L_06E2EC;     // 06E2DC
    if (g_4F83 == 0x1E) goto L_06E2EC;     // 06E2E2
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06E2E3
    if (R1 != 0) goto L_06E2EC;     // 06E2E6
    g_4F83 = 0x15;                                               // 06E2EB
L_06E2EC:
    if ((g_531F & 0x2000) == 0) goto L_06E300;     // 06E2F3
    g_531F = g_531F & 0xDFFF;                                    // 06E2FD
    R1 = F_06EBE3();                                             // 06E2FE
L_06E300:
    R1 = F_0893B7();  /* register inputs: R2 */                  // 06E300
    t38 = g_4F83 - 4;                                            // 06E308
    local_26 = 0;                                                // 06E308
    local_25 = t38;                                              // 06E309
    local_23 = (((SB << 4 | t38 >> 0xC) & 0xF) >> 3) + 9 + ((u16)(t38 << 1) >= 0x41F8); // 06E312
    local_24 = (u16)(t38 << 1) - 0x41F8;                         // 06E313
    R1 = ((SB << 4 | t38 >> 0xC) & 0xF) >> 3;                    // 06E316
    if (1) goto L_06E319;     // 06E316
    goto L_06E9B3;                                         // 06E317
L_06E319:
    if (local_26 != 0) goto L_06E321;     // 06E31B
    if (local_25 < 0x1C) goto L_06E321;     // 06E31E
    goto L_06E9B3;                                         // 06E31F
L_06E321:
    t43 = mem[((local_23 & 0x3F) << 0x10) + local_24];           // 06E326
    t45 = mem[(((local_23 & 0x3F) + (local_24 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_24 + 1)]; // 06E326
    local_46 = mem[((local_23 & 0x3F) << 0x10) + local_24];      // 06E326
    mem[(u16)(SP_entry + 0xFFD2 - 1)] = t45;                     // 06E327
    R2 = t43;                                                    // 06E328
    return;                                                     // 06E328
L_06E9B3:
    return;                                                     // 06E9B4
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06E9B5(void)
{
    frame_0 = BP;                                                // 06E9B5
    g_5325 = 0x29C;                                              // 06E9BD
    R1 = F_06A5CB();                                             // 06E9BE
    if (g_53FD == 8) goto L_06E9CE;     // 06E9C5
    if (g_53FD == 9) goto L_06E9CE;     // 06E9CB
    R1 = F_05CF05();                                             // 06E9CC
L_06E9CE:
    g_4F83 = 0;                                                  // 06E9D2
    R1 = F_069FBC();                                             // 06E9D3
    return;                                                     // 06E9D5
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06EBE3(void)
{
    frame_0 = BP;                                                // 06EBE3
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 06EBE9
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 06EBEA
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 06EBED
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 06EBEE
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06EBF0
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06EBF2
    mem[(u16)(SP_entry - 1)] = 0;                                // 06EBF4
    R1 = F_06EC7B();                                             // 06EBF5
    mem[(u16)(SP_entry - 1 - 6)] = R1;                           // 06EBF7
    mem[(u16)(SP_entry - 1 - 5)] = R2;                           // 06EBF8
    mem[(u16)(SP_entry - 1 - 2)] = g_534E;                       // 06EBFD
    mem[(u16)(SP_entry - 1 - 7)] = 3;                            // 06EC02
    R1 = F_084859();                                             // 06EC03
    mem[(u16)(SP_entry - 1)] = R1;                               // 06EC06
    mem[(u16)(SP_entry - 1 - 9)] = mem[(u16)(SP_entry - 1 - 2)]; // 06EC0A
    mem[(u16)(SP_entry - 1 - 8)] = g_4FDF;                       // 06EC11
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1)];     // 06EC15
    R1 = F_08B406();                                             // 06EC16
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 06EC19
    t8 = mem[(u16)(SP_entry - 1 - 2)];                           // 06EC1C
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 06EC1C
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1)] = t8;                  // 06EC1D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1)] = 0;               // 06EC20
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1)] = 3;           // 06EC20
    R1 = F_091EFB();                                             // 06EC21
    t12 = R2 + mem[(u16)(SP_entry - 1 - 5)] + (((R1 + mem[(u16)(SP_entry - 1 - 6)] >> 16) & 1)); // 06EC26
    mem[(u16)(SP_entry - 1 - 6)] = R1 + mem[(u16)(SP_entry - 1 - 6)]; // 06EC26
    mem[(u16)(SP_entry - 1 - 5)] = t12;                          // 06EC27
    t16 = mem[(u16)(SP_entry - 1 - 5)] + (mem[(u16)(SP_entry - 1 - 6)] >= 0xFFFF); // 06EC2E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)] + 1; // 06EC2E
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t16; // 06EC2F
    R1 = F_08FC29();                                             // 06EC30
    mem[(u16)(SP_entry - 1 - 4)] = R1;                           // 06EC32
    mem[(u16)(SP_entry - 1 - 3)] = R2;                           // 06EC33
    t18 = mem[(u16)(SP_entry - 1 - 5)];                          // 06EC38
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 6)]; // 06EC38
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t18; // 06EC39
    R1 = F_08FC17();                                             // 06EC3A
    mem[(u16)(SP_entry - 1)] = R1;                               // 06EC3D
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = mem[(u16)(SP_entry - 1)]; // 06EC41
    R1 = F_084859();                                             // 06EC42
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06EC45
    t23 = (((SB << 4 | mem[(u16)(SP_entry - 1 - 1)] >> 0xC) & 0xF) >> 3) + mem[(u16)(SP_entry - 1 - 3)] + ((((u16)(mem[(u16)(SP_entry - 1 - 1)] << 1) + mem[(u16)(SP_entry - 1 - 4)] >> 16) & 1)); // 06EC4D
    mem[(u16)(SP_entry - 1 - 4)] = (u16)(mem[(u16)(SP_entry - 1 - 1)] << 1) + mem[(u16)(SP_entry - 1 - 4)]; // 06EC4D
    mem[(u16)(SP_entry - 1 - 3)] = t23;                          // 06EC4E
    t28 = mem[(u16)(SP_entry - 1 - 3)];                          // 06EC53
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = mem[(u16)(SP_entry - 1 - 4)]; // 06EC53
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = t28; // 06EC54
    R1 = F_08FC17();                                             // 06EC55
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = R1;  // 06EC5A
    R1 = F_068190();                                             // 06EC5B
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 2)] = R1;  // 06EC60
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 3)] = R2;  // 06EC61
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = 0;   // 06EC65
    R1 = F_07B907(local_10, local_9, local_8);                   // 06EC66
    g_4F83 = 0x1E;                                               // 06EC6D
    g_4F86 = 0xB;                                                // 06EC72
    mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 4)] = mem[(u16)(SP_entry - 1 - 2)]; // 06EC76
    R1 = F_05DE46();                                             // 06EC77
    t30 = mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 0xD)]; // 06EC7A
    goto *(((t30 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFF9 - 1 - 1 - 1 - 1 + 0xE)]);  /* computed jump */ // 06EC7A
}

// call, 4 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06EC7B(void)
{
    frame_0 = BP;                                                // 06EC7B
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06EC81
    mem[(u16)(SP_entry - 1)] = 0;                                // 06EC82
    if (g_58CD == 0) goto L_06EC98;     // 06EC88
    if (g_582C == 0) goto L_06EC98;     // 06EC91
    R1 = 0xF10;                                                  // 06EC97
    R2 = 0x5F;                                                   // 06EC97
    return;                                                     // 06EC97
L_06EC98:
    if (g_4FDF == 0) goto L_06EC9F;     // 06EC9D
    goto L_06ECBB;                                         // 06EC9E
L_06EC9F:
    if (g_58CE == 0) goto L_06ECB4;     // 06ECA4
    if (g_583C == 0) goto L_06ECB4;     // 06ECAD
    R1 = 0x2298;                                                 // 06ECB3
    R2 = 0x5F;                                                   // 06ECB3
    return;                                                     // 06ECB3
L_06ECB4:
    R1 = 0x3620;                                                 // 06ECB9
    R2 = 0x5F;                                                   // 06ECB9
    return;                                                     // 06ECB9
L_06ECBB:
    SB = ((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06ECCC
    if (mem[(((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) + ((u16)(g_4FDF + 8) >= 0xA73A) & 0x3F) << 0x10) + (u16)(g_4FDF + 0x58CE)] == 0) goto L_06ECE9;     // 06ECCC
    if (mem[(((u16)((u16)(((s16)((u16)(g_4FDF + 8)) >> 0xF)) << 4 | (((((s16)((u16)(g_4FDF + 8)) >> 0xC) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 8) & 0xF | (((s16)((u16)(g_4FDF + 8)) >> 4) & 0xF | ((g_4FDF + 8 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | (u16)(g_4FDF + 8) >> 0xC) & 0xF) >> 0) + ((u16)((u16)(g_4FDF + 8) << 4) >= 0xA84A) + ((u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57B6) >= 0xFFFA) & 0x3F) << 0x10) + (u16)((u16)((u16)(g_4FDF + 8) << 4) + 0x57BC)] == 0) goto L_06ECE9;     // 06ECE2
    R1 = 0x18D4;                                                 // 06ECE8
    R2 = 0x5F;                                                   // 06ECE8
    return;                                                     // 06ECE8
L_06ECE9:
    R1 = 0x2C5C;                                                 // 06ECEE
    R2 = 0x5F;                                                   // 06ECEE
    return;                                                     // 06ECEE
}

// prologue, 1 caller(s); register inputs: -; may write: R1
void F_06ECF4(void)
{
    frame_0 = BP;                                                // 06ECF4
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06ECF8
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06ECF8
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06ECF9(void)
{
    frame_0 = BP;                                                // 06ECF9
    R1 = F_06EC7B();                                             // 06ECFD
    mem[(u16)(SP_entry - 1 - 7)] = R1;                           // 06ECFF
    mem[(u16)(SP_entry - 1 - 6)] = R2;                           // 06ED00
    t2 = mem[(u16)(SP_entry - 1 - 6)];                           // 06ED03
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 - 7)]; // 06ED03
    mem[(u16)(SP_entry - 1 - 4)] = t2;                           // 06ED04
    R1 = F_06ECF4();                                             // 06ED05
    mem[(u16)(SP_entry - 1 - 3)] = R1;                           // 06ED07
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06ED09
L_06ED0A:
    if ((s16)local_3 < (s16)local_4) goto L_06ED10;     // 06ED0D
    goto L_06ED55;                                         // 06ED0E
L_06ED10:
    t5 = local_7 + (local_8 >= 0xFFFF);                          // 06ED17
    local_10 = local_8 + 1;                                      // 06ED17
    local_9 = t5;                                                // 06ED18
    R1 = F_08FC29();                                             // 06ED19
    local_2 = R1;                                                // 06ED1C
    local_1 = R2;                                                // 06ED1D
    if (arg_0 == 0) goto L_06ED36;     // 06ED20
    t7 = local_7 + (local_8 >= 0xFFFF);                          // 06ED28
    local_12 = local_8 + 1;                                      // 06ED28
    local_11 = t7;                                               // 06ED29
    t9 = local_5 + local_1 + (((local_6 + local_2 >> 16) & 1));  // 06ED30
    local_10 = local_6 + local_2;                                // 06ED30
    local_9 = t9;                                                // 06ED31
    R1 = F_08FC64();  /* register inputs: R1 */                  // 06ED32
    goto L_06ED4A;                                         // 06ED35
L_06ED36:
    t11 = local_7 + (local_8 >= 0xFFFF);                         // 06ED3D
    local_12 = local_8 + 1;                                      // 06ED3D
    local_11 = t11;                                              // 06ED3E
    t13 = local_1 + (u16)~local_5 + (local_2 >= local_6);        // 06ED45
    local_10 = local_2 - local_6;                                // 06ED45
    local_9 = t13;                                               // 06ED46
    R1 = F_08FC64();  /* register inputs: R1 */                  // 06ED47
L_06ED4A:
    t17 = local_7 + (local_8 >= 0xFFFD);                         // 06ED4E
    local_8 = local_8 + 3;                                       // 06ED4E
    local_7 = t17;                                               // 06ED4F
    local_3 = local_3 + 1;                                       // 06ED52
    goto L_06ED0A;                                         // 06ED53
L_06ED55:
    return;                                                     // 06ED56
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06ED57(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 06ED57
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 06ED60
    mem[(u16)(SP_entry - 1 - 0xD)] = mem[(u16)(SP_entry - 1 + 4)]; // 06ED60
    mem[(u16)(SP_entry - 1 - 0xC)] = t1;                         // 06ED61
    mem[(u16)(SP_entry - 1 - 0xB)] = 0x402;                      // 06ED66
    R1 = F_090F7F(local_14, local_13, local_12);                 // 06ED67
    mem[(u16)(SP_entry - 1 - 0xA)] = R1;                         // 06ED6A
    if (mem[(u16)(SP_entry - 1 - 0xA)] != 0xFFFF) goto L_06ED71;     // 06ED6E
    goto L_06EDB8;                                         // 06ED6F
L_06ED71:
    t3 = arg_1;                                                  // 06ED76
    local_15 = arg_0;                                            // 06ED76
    local_14 = t3;                                               // 06ED77
    local_13 = SP_entry - 0xA;                                   // 06ED7D
    local_12 = 0;                                                // 06ED7E
    R1 = F_08EC8C(local_15, local_14, local_13, local_12);       // 06ED7F
    t6 = arg_3 << 1 | ((SB << 4 | arg_2 >> 0xC) & 0xF) >> 3;     // 06ED87
    local_5 = arg_2 << 1;                                        // 06ED87
    local_4 = t6;                                                // 06ED88
    t12 = local_8;                                               // 06ED8B
    local_3 = local_9;                                           // 06ED8B
    local_2 = t12;                                               // 06ED8C
    local_16 = local_11;                                         // 06ED90
    t16 = local_4;                                               // 06ED95
    local_15 = local_5;                                          // 06ED95
    local_14 = t16;                                              // 06ED96
    t18 = local_2;                                               // 06ED9B
    local_13 = local_3;                                          // 06ED9B
    local_12 = t18;                                              // 06ED9C
    R1 = F_090000(local_16, local_15, local_14, local_13);       // 06ED9D
    local_1 = R1;                                                // 06EDA0
    if (R2 != 0xFFFF) goto L_06EDA8;     // 06EDA3
    if (local_1 == 0xFFFF) goto L_06EDB0;     // 06EDA7
L_06EDA8:
    local_12 = 1;                                                // 06EDAC
    R1 = F_06ECF9();                                             // 06EDAD
L_06EDB0:
    local_12 = local_11;                                         // 06EDB4
    R1 = F_091C93();                                             // 06EDB5
L_06EDB8:
    return;                                                     // 06EDB9
}

// call, 3 caller(s); register inputs: R2; may write: R1 R2 R3 R4
void F_06EDBA(void)
{
    frame_0 = BP;                                                // 06EDBA
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06EDBE
    if (R1 == 0) goto L_06EDC5;     // 06EDC1
    local_1 = 0;                                                 // 06EDC3
    goto L_06EDC7;                                         // 06EDC4
L_06EDC5:
    local_1 = 1;                                                 // 06EDC6
L_06EDC7:
    local_2 = local_1;                                           // 06EDC8
    R1 = local_2;                                                // 06EDCB
    return;                                                     // 06EDCB
}

// table_09C4CE, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06EDCC(void)
{
    frame_0 = BP;                                                // 06EDCC
    if (g_50F9 != 1) goto L_06EDDD;     // 06EDD4
    local_1 = 0x20;                                              // 06EDD9
    R1 = F_05D10A();                                             // 06EDDA
L_06EDDD:
    if (g_4FE5 == 2) goto L_06EDF9;     // 06EDE2
    R1 = F_07976E();                                             // 06EDE3
    g_50B1 = R1;                                                 // 06EDE8
    g_50B2 = R2;                                                 // 06EDE9
    g_50F2 = 0;                                                  // 06EDEE
    g_50F3 = 0;                                                  // 06EDF3
    g_50F1 = 0;                                                  // 06EDF8
L_06EDF9:
    local_1 = 1;                                                 // 06EDFD
    F_062C99();                                                  // 06EDFE
    g_50EF = 0;                                                  // 06EE05
    g_50CF = 0;                                                  // 06EE0B
    g_50D0 = 0;                                                  // 06EE0C
    R1 = F_07976E();                                             // 06EE0D
    g_50AF = R1;                                                 // 06EE12
    g_50B0 = R2;                                                 // 06EE13
    t1 = g_50B0;                                                 // 06EE1C
    g_50AD = g_50AF;                                             // 06EE1C
    g_50AE = t1;                                                 // 06EE1D
    t4 = g_50AE;                                                 // 06EE26
    g_50AB = g_50AD;                                             // 06EE26
    g_50AC = t4;                                                 // 06EE27
    t7 = g_50AC;                                                 // 06EE30
    g_50B7 = g_50AB;                                             // 06EE30
    g_50B8 = t7;                                                 // 06EE31
    t10 = g_50B8;                                                // 06EE3A
    g_50C1 = g_50B7;                                             // 06EE3A
    g_50C2 = t10;                                                // 06EE3B
    t13 = g_50C2;                                                // 06EE44
    g_50BF = g_50C1;                                             // 06EE44
    g_50C0 = t13;                                                // 06EE45
    t16 = g_50C0;                                                // 06EE4E
    g_50BD = g_50BF;                                             // 06EE4E
    g_50BE = t16;                                                // 06EE4F
    t19 = g_50BE;                                                // 06EE58
    g_50B3 = g_50BD;                                             // 06EE58
    g_50B4 = t19;                                                // 06EE59
    t22 = g_50B4;                                                // 06EE62
    g_50E1 = g_50B3;                                             // 06EE62
    g_50E2 = t22;                                                // 06EE63
    t25 = g_50E2;                                                // 06EE6C
    g_50BB = g_50E1;                                             // 06EE6C
    g_50BC = t25;                                                // 06EE6D
    t28 = g_50BC;                                                // 06EE76
    g_50A7 = g_50BB;                                             // 06EE76
    g_50A8 = t28;                                                // 06EE77
    t31 = g_50A8;                                                // 06EE80
    g_50CD = g_50A7;                                             // 06EE80
    g_50CE = t31;                                                // 06EE81
    t34 = g_50CE;                                                // 06EE8A
    g_50C9 = g_50CD;                                             // 06EE8A
    g_50CA = t34;                                                // 06EE8B
    t37 = g_50CA;                                                // 06EE94
    g_50CB = g_50C9;                                             // 06EE94
    g_50CC = t37;                                                // 06EE95
    g_50E5 = 0;                                                  // 06EE9A
    g_50E8 = g_50E5;                                             // 06EEA2
    t43 = g_50B0 + (g_50AF >= 0xFFFF);                           // 06EEAD
    g_50AF = g_50AF + 1;                                         // 06EEAD
    g_50B0 = t43;                                                // 06EEAE
    g_50EA = 0;                                                  // 06EEB3
    g_50EB = 0;                                                  // 06EEB8
    g_437B = 0;                                                  // 06EEBD
    g_4F7A = 0;                                                  // 06EEC2
    g_437C = 0;                                                  // 06EEC7
    R1 = F_071C4D();                                             // 06EEC8
    g_4E82 = R1;                                                 // 06EECD
    if ((g_4E82 & 1) == 0) goto L_06EEDB;     // 06EED4
    g_4E83 = 1;                                                  // 06EED9
    goto L_06EEE0;                                         // 06EEDA
L_06EEDB:
    g_4E83 = 0;                                                  // 06EEDF
L_06EEE0:
    g_4E8B = 0;                                                  // 06EEE4
    g_4E88 = 0xFFFF;                                             // 06EEE9
    g_4F74 = 1;                                                  // 06EEEE
    R1 = F_06F10F();                                             // 06EEEF
    return;                                                     // 06EEF1
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06EEF2(void)
{
    frame_0 = BP;                                                // 06EEF2
    if (g_50F1 == 8) goto L_06EF07;     // 06EEFA
    if (g_50F1 == 0x11) goto L_06EF07;     // 06EF00
    if (g_50F1 != 0x14) goto L_06EF08;     // 06EF06
L_06EF07:
    return;                                                     // 06EF07
L_06EF08:
    if (g_50F1 == 0) goto L_06EF30;     // 06EF0D
    if (g_50F1 == g_50F2) goto L_06EF30;     // 06EF17
    if (g_50F1 != g_50F3) goto L_06EF25;     // 06EF21
    F_0912BC();                                                  // 06EF22
    goto L_06EF30;                                         // 06EF24
L_06EF25:
    local_1 = g_50F1;                                            // 06EF2C
    R1 = F_091296();                                             // 06EF2D
L_06EF30:
    return;                                                     // 06EF30
}

// table_09C4CE, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06EF31(void)
{
    frame_0 = BP;                                                // 06EF31
    R1 = F_07976E();                                             // 06EF35
    mem[(u16)(SP_entry - 1 - 0x12)] = R1;                        // 06EF37
    mem[(u16)(SP_entry - 1 - 0x11)] = R2;                        // 06EF38
    R1 = F_062CA2();                                             // 06EF39
    R1 = F_06F10F();                                             // 06EF3B
    if (g_4FD3 == 0) goto L_06EF55;     // 06EF42
    t0 = local_19;                                               // 06EF48
    t1 = local_18;                                               // 06EF48
    g_50B1 = local_19;                                           // 06EF48
    g_50B2 = t1;                                                 // 06EF49
    R2 = t0;                                                     // 06EF4A
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06EF4A
    if (R1 == 0) goto L_06EF50;     // 06EF4D
    return;                                                     // 06EF4F
L_06EF50:
    g_4FD3 = 0;                                                  // 06EF54
L_06EF55:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06EF55
    if (R1 != 0) goto L_06EF70;     // 06EF58
    if (g_4F7B != 0) goto L_06EF70;     // 06EF5E
    g_4F7B = 1;                                                  // 06EF63
    t4 = local_18;                                               // 06EF69
    g_50B7 = local_19;                                           // 06EF69
    g_50B8 = t4;                                                 // 06EF6A
    g_54A9 = 0;                                                  // 06EF6F
L_06EF70:
    local_20 = g_50F1;                                           // 06EF77
    R1 = F_061E3C();                                             // 06EF78
    g_50F2 = g_50F1;                                             // 06EF82
    g_50F1 = 0;                                                  // 06EF87
    if ((s16)g_4E82 < (s16)0x10) goto L_06EF96;     // 06EF8D
    if ((s16)g_4E82 > (s16)0x10) goto L_06EFC5;     // 06EF93
    goto L_06F045;                                         // 06EF94
L_06EF96:
    if ((s16)g_4E82 < (s16)4) goto L_06EFA4;     // 06EF9B
    if ((s16)g_4E82 > (s16)4) goto L_06EFBC;     // 06EFA1
    goto L_06F045;                                         // 06EFA2
L_06EFA4:
    if ((s16)g_4E82 < (s16)2) goto L_06EFB3;     // 06EFA9
    if ((s16)g_4E82 <= (s16)2) goto L_06EFB2;     // 06EFAF
    goto L_06F045;                                         // 06EFB0
L_06EFB2:
    goto L_06EFE7;                                         // 06EFB2
L_06EFB3:
    if (g_4E82 == 1) goto L_06EFBB;     // 06EFB8
L_06EFB9:
    goto L_06F045;                                         // 06EFB9
L_06EFBB:
    goto L_06EFB9;                                         // 06EFBB
L_06EFBC:
    if (g_4E82 == 8) goto L_06EFC4;     // 06EFC1
L_06EFC2:
    goto L_06F045;                                         // 06EFC2
L_06EFC4:
    goto L_06EFC2;                                         // 06EFC4
L_06EFC5:
    if ((s16)g_4E82 < (s16)0x40) goto L_06EFD4;     // 06EFCB
    if ((s16)g_4E82 > (s16)0x40) goto L_06EFDD;     // 06EFD2
    goto L_06EFE7;                                         // 06EFD3
L_06EFD4:
    if (g_4E82 == 0x20) goto L_06EFDC;     // 06EFD9
L_06EFDA:
    goto L_06F045;                                         // 06EFDA
L_06EFDC:
    goto L_06EFDA;                                         // 06EFDC
L_06EFDD:
    if (g_4E82 == 0x80) goto L_06EFE6;     // 06EFE3
    goto L_06F045;                                         // 06EFE4
L_06EFE6:
    goto L_06EFE7;                                         // 06EFE6
L_06EFE7:
    R1 = F_07976E();                                             // 06EFE7
    t11 = R1 - g_50B1;                                           // 06EFEE
    t12 = R2 + (u16)~g_50B2 + (R1 >= g_50B1);                    // 06EFEE
    local_16 = R2 + (u16)~g_50B2 + (R1 >= g_50B1);               // 06EFEE
    local_17 = t11;                                              // 06EFEF
    R2 = t12;                                                    // 06EFF1
    if (t12 >= 0) goto L_06EFF4;     // 06EFF1
L_06EFF2:
    goto L_06F043;                                         // 06EFF2
L_06EFF4:
    if (local_16 != 0) goto L_06EFFB;     // 06EFF6
    if (local_17 <= 0x78) goto L_06EFF2;     // 06EFFA
L_06EFFB:
    local_15 = g_4F75;                                           // 06EFFF
    if (g_4F76 != 0) goto L_06F006;     // 06F002
    if (local_15 == 0) goto L_06F024;     // 06F005
L_06F006:
    local_14 = g_4F75;                                           // 06F00A
    if (g_4F76 != 0) goto L_06F011;     // 06F00D
    if (local_14 == 0) goto L_06F043;     // 06F010
L_06F011:
    R1 = F_07976E();                                             // 06F011
    t26 = R1 - g_4F77;                                           // 06F018
    t27 = R2 + (u16)~g_4F78 + (R1 >= g_4F77);                    // 06F018
    local_12 = R2 + (u16)~g_4F78 + (R1 >= g_4F77);               // 06F018
    local_13 = t26;                                              // 06F019
    R2 = t27;                                                    // 06F01B
    if (t27 < 0) goto L_06F043;     // 06F01B
    if (local_12 != 0) goto L_06F023;     // 06F01E
    if (local_13 <= 0x78) goto L_06F043;     // 06F022
L_06F023:
    goto L_06F024;                                         // 06F023
L_06F024:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F024
    if (R1 != 0) goto L_06F041;     // 06F027
    F_06225C();                                                  // 06F028
    local_22 = 0x1C;                                             // 06F02E
    local_21 = 0;                                                // 06F032
    local_20 = 0;                                                // 06F036
    R1 = F_067C6E(local_22, local_21, local_20);                 // 06F037
    local_20 = 1;                                                // 06F03D
    F_08CFC4();                                                  // 06F03E
L_06F041:
    return;                                                     // 06F042
L_06F043:
    goto L_06F0A1;                                         // 06F043
L_06F045:
    R1 = F_07976E();                                             // 06F045
    t34 = R1 - g_50B1;                                           // 06F04C
    t35 = R2 + (u16)~g_50B2 + (R1 >= g_50B1);                    // 06F04C
    local_10 = R2 + (u16)~g_50B2 + (R1 >= g_50B1);               // 06F04C
    local_11 = t34;                                              // 06F04D
    R2 = t35;                                                    // 06F04F
    if (t35 >= 0) goto L_06F052;     // 06F04F
    goto L_06F0A0;                                         // 06F050
L_06F052:
    if (local_10 != 0) goto L_06F05A;     // 06F054
    if (local_11 > 0x3C) goto L_06F05A;     // 06F057
    goto L_06F0A0;                                         // 06F058
L_06F05A:
    local_9 = g_4F75;                                            // 06F05E
    if (g_4F76 != 0) goto L_06F065;     // 06F061
    if (local_9 == 0) goto L_06F082;     // 06F064
L_06F065:
    local_8 = g_4F75;                                            // 06F069
    if (g_4F76 != 0) goto L_06F070;     // 06F06C
    if (local_8 == 0) goto L_06F0A0;     // 06F06F
L_06F070:
    R1 = F_07976E();                                             // 06F070
    t49 = R1 - g_4F77;                                           // 06F077
    t50 = R2 + (u16)~g_4F78 + (R1 >= g_4F77);                    // 06F077
    local_6 = R2 + (u16)~g_4F78 + (R1 >= g_4F77);                // 06F077
    local_7 = t49;                                               // 06F078
    R2 = t50;                                                    // 06F07A
    if (t50 < 0) goto L_06F0A0;     // 06F07A
    if (local_6 != 0) goto L_06F081;     // 06F07D
    if (local_7 <= 0x3C) goto L_06F0A0;     // 06F080
L_06F081:
    goto L_06F082;                                         // 06F081
L_06F082:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F082
    if (R1 != 0) goto L_06F0A0;     // 06F085
    F_06225C();                                                  // 06F086
    local_22 = 0x1C;                                             // 06F08C
    local_21 = 0;                                                // 06F090
    local_20 = 0;                                                // 06F094
    R1 = F_067C6E(local_22, local_21, local_20);                 // 06F095
    local_20 = 1;                                                // 06F09B
    F_08CFC4();                                                  // 06F09C
    return;                                                     // 06F09F
L_06F0A0:
    goto L_06F0A1;                                         // 06F0A0
L_06F0A1:
    local_5 = g_4F75;                                            // 06F0A5
    if (g_4F76 != 0) goto L_06F0AC;     // 06F0A8
    if (local_5 == 0) goto L_06F0DC;     // 06F0AB
L_06F0AC:
    t61 = local_19 - g_4F75;                                     // 06F0B3
    t62 = local_18 + (u16)~g_4F76 + (local_19 >= g_4F75);        // 06F0B3
    local_3 = local_18 + (u16)~g_4F76 + (local_19 >= g_4F75);    // 06F0B3
    local_4 = t61;                                               // 06F0B4
    R2 = 0x4F75;                                                 // 06F0B6
    if (t62 < 0) goto L_06F0DC;     // 06F0B6
    if (local_3 != 0) goto L_06F0BE;     // 06F0B9
    if (local_4 <= 0x4B0) goto L_06F0DC;     // 06F0BD
L_06F0BE:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F0BE
    if (R1 != 0) goto L_06F0DC;     // 06F0C1
    F_06225C();                                                  // 06F0C2
    local_22 = 0x1C;                                             // 06F0C8
    local_21 = 0;                                                // 06F0CC
    local_20 = 0;                                                // 06F0D0
    R1 = F_067C6E(local_22, local_21, local_20);                 // 06F0D1
    local_20 = 1;                                                // 06F0D7
    F_08CFC4();                                                  // 06F0D8
    return;                                                     // 06F0DB
L_06F0DC:
    t68 = local_18;                                              // 06F0E1
    local_21 = local_19;                                         // 06F0E1
    local_20 = t68;                                              // 06F0E2
    R1 = F_07E851(local_21, local_20);                           // 06F0E3
    if (g_4E8B != 0) goto L_06F109;     // 06F0EB
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F0EC
    if (R1 != 0) goto L_06F109;     // 06F0EF
    t71 = local_19 - g_50B7;                                     // 06F0F7
    t72 = local_18 + (u16)~g_50B8 + (local_19 >= g_50B7);        // 06F0F7
    local_1 = local_18 + (u16)~g_50B8 + (local_19 >= g_50B7);    // 06F0F7
    local_2 = t71;                                               // 06F0F8
    if (t72 < 0) goto L_06F109;     // 06F0FA
    if (local_1 != 0) goto L_06F101;     // 06F0FD
    if (local_2 <= 0xD) goto L_06F109;     // 06F100
L_06F101:
    if (g_4F7B == 0) goto L_06F109;     // 06F106
    R1 = F_06F70C();                                             // 06F107
L_06F109:
    return;                                                     // 06F10A
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: -
void F_06F10B(void)
{
    frame_0 = BP;                                                // 06F10B
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F10E
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F10E
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F10F(void)
{
    frame_0 = BP;                                                // 06F10F
    R1 = F_07976E();                                             // 06F113
    mem[(u16)(SP_entry - 1 - 0x2D)] = R1;                        // 06F115
    mem[(u16)(SP_entry - 1 - 0x2C)] = R2;                        // 06F116
    R1 = F_063810();                                             // 06F117
    R1 = F_063B26();                                             // 06F119
    if (g_4F79 == 0) goto L_06F133;     // 06F120
    if (g_4F79 != 1) goto L_06F129;     // 06F126
    goto L_06F37B;                                         // 06F127
L_06F129:
    if (g_4F79 != 2) goto L_06F131;     // 06F12E
    goto L_06F3A1;                                         // 06F12F
L_06F131:
    goto L_06F69F;                                         // 06F131
L_06F133:
    if ((g_4F71 & 1) == 0) goto L_06F167;     // 06F139
    local_44 = local_46;                                         // 06F13B
    t4 = local_45;                                               // 06F13D
    local_43 = local_45;                                         // 06F13D
    local_42 = g_5085;                                           // 06F142
    t11 = g_5086;                                                // 06F144
    local_41 = g_5086;                                           // 06F144
    if (t4 < t11) goto L_06F167;     // 06F146
    if (local_43 != local_41) goto L_06F14F;     // 06F14A
    if (local_44 < local_42) goto L_06F167;     // 06F14E
L_06F14F:
    g_4F71 = g_4F71 & 0xFFFE;                                    // 06F158
    g_4F72 = g_4F72 | 1;                                         // 06F161
    g_4F79 = 1;                                                  // 06F166
L_06F167:
    if ((g_4F71 & 2) == 0) goto L_06F19B;     // 06F16D
    local_40 = local_46;                                         // 06F16F
    t22 = local_45;                                              // 06F171
    local_39 = local_45;                                         // 06F171
    local_38 = g_5087;                                           // 06F176
    t29 = g_5088;                                                // 06F178
    local_37 = g_5088;                                           // 06F178
    if (t22 < t29) goto L_06F19B;     // 06F17A
    if (local_39 != local_37) goto L_06F183;     // 06F17E
    if (local_40 < local_38) goto L_06F19B;     // 06F182
L_06F183:
    g_4F71 = g_4F71 & 0xFFFD;                                    // 06F18C
    g_4F72 = g_4F72 | 2;                                         // 06F195
    g_4F79 = 1;                                                  // 06F19A
L_06F19B:
    if ((g_4F71 & 4) == 0) goto L_06F1CF;     // 06F1A1
    local_36 = local_46;                                         // 06F1A3
    t40 = local_45;                                              // 06F1A5
    local_35 = local_45;                                         // 06F1A5
    local_34 = g_5089;                                           // 06F1AA
    t47 = g_508A;                                                // 06F1AC
    local_33 = g_508A;                                           // 06F1AC
    if (t40 < t47) goto L_06F1CF;     // 06F1AE
    if (local_35 != local_33) goto L_06F1B7;     // 06F1B2
    if (local_36 < local_34) goto L_06F1CF;     // 06F1B6
L_06F1B7:
    g_4F71 = g_4F71 & 0xFFFB;                                    // 06F1C0
    g_4F72 = g_4F72 | 4;                                         // 06F1C9
    g_4F79 = 1;                                                  // 06F1CE
L_06F1CF:
    if ((g_4F71 & 8) == 0) goto L_06F203;     // 06F1D5
    local_32 = local_46;                                         // 06F1D7
    t58 = local_45;                                              // 06F1D9
    local_31 = local_45;                                         // 06F1D9
    local_30 = g_508B;                                           // 06F1DE
    t65 = g_508C;                                                // 06F1E0
    local_29 = g_508C;                                           // 06F1E0
    if (t58 < t65) goto L_06F203;     // 06F1E2
    if (local_31 != local_29) goto L_06F1EB;     // 06F1E6
    if (local_32 < local_30) goto L_06F203;     // 06F1EA
L_06F1EB:
    g_4F71 = g_4F71 & 0xFFF7;                                    // 06F1F4
    g_4F72 = g_4F72 | 8;                                         // 06F1FD
    g_4F79 = 1;                                                  // 06F202
L_06F203:
    if ((g_4F71 & 0x10) == 0) goto L_06F237;     // 06F209
    local_28 = local_46;                                         // 06F20B
    t76 = local_45;                                              // 06F20D
    local_27 = local_45;                                         // 06F20D
    local_26 = g_508D;                                           // 06F212
    t83 = g_508E;                                                // 06F214
    local_25 = g_508E;                                           // 06F214
    if (t76 < t83) goto L_06F237;     // 06F216
    if (local_27 != local_25) goto L_06F21F;     // 06F21A
    if (local_28 < local_26) goto L_06F237;     // 06F21E
L_06F21F:
    g_4F71 = g_4F71 & 0xFFEF;                                    // 06F228
    g_4F72 = g_4F72 | 0x10;                                      // 06F231
    g_4F79 = 1;                                                  // 06F236
L_06F237:
    if ((g_4F71 & 0x20) == 0) goto L_06F26B;     // 06F23D
    local_24 = local_46;                                         // 06F23F
    t94 = local_45;                                              // 06F241
    local_23 = local_45;                                         // 06F241
    local_22 = g_508F;                                           // 06F246
    t101 = g_5090;                                               // 06F248
    local_21 = g_5090;                                           // 06F248
    if (t94 < t101) goto L_06F26B;     // 06F24A
    if (local_23 != local_21) goto L_06F253;     // 06F24E
    if (local_24 < local_22) goto L_06F26B;     // 06F252
L_06F253:
    g_4F71 = g_4F71 & 0xFFDF;                                    // 06F25C
    g_4F72 = g_4F72 | 0x20;                                      // 06F265
    g_4F79 = 1;                                                  // 06F26A
L_06F26B:
    if ((g_4F71 & 0x40) == 0) goto L_06F2A1;     // 06F272
    local_20 = local_46;                                         // 06F274
    t112 = local_45;                                             // 06F276
    local_19 = local_45;                                         // 06F276
    local_18 = g_5091;                                           // 06F27B
    t119 = g_5092;                                               // 06F27D
    local_17 = g_5092;                                           // 06F27D
    if (t112 < t119) goto L_06F2A1;     // 06F27F
    if (local_19 != local_17) goto L_06F288;     // 06F283
    if (local_20 < local_18) goto L_06F2A1;     // 06F287
L_06F288:
    g_4F71 = g_4F71 & 0xFFBF;                                    // 06F291
    g_4F72 = g_4F72 | 0x40;                                      // 06F29B
    g_4F79 = 1;                                                  // 06F2A0
L_06F2A1:
    if ((g_4F71 & 0x80) == 0) goto L_06F2D7;     // 06F2A8
    local_16 = local_46;                                         // 06F2AA
    t130 = local_45;                                             // 06F2AC
    local_15 = local_45;                                         // 06F2AC
    local_14 = g_5093;                                           // 06F2B1
    t137 = g_5094;                                               // 06F2B3
    local_13 = g_5094;                                           // 06F2B3
    if (t130 < t137) goto L_06F2D7;     // 06F2B5
    if (local_15 != local_13) goto L_06F2BE;     // 06F2B9
    if (local_16 < local_14) goto L_06F2D7;     // 06F2BD
L_06F2BE:
    g_4F71 = g_4F71 & 0xFF7F;                                    // 06F2C7
    g_4F72 = g_4F72 | 0x80;                                      // 06F2D1
    g_4F79 = 1;                                                  // 06F2D6
L_06F2D7:
    if ((g_4F71 & 0x100) == 0) goto L_06F30D;     // 06F2DE
    local_12 = local_46;                                         // 06F2E0
    t148 = local_45;                                             // 06F2E2
    local_11 = local_45;                                         // 06F2E2
    local_10 = g_5095;                                           // 06F2E7
    t155 = g_5096;                                               // 06F2E9
    local_9 = g_5096;                                            // 06F2E9
    if (t148 < t155) goto L_06F30D;     // 06F2EB
    if (local_11 != local_9) goto L_06F2F4;     // 06F2EF
    if (local_12 < local_10) goto L_06F30D;     // 06F2F3
L_06F2F4:
    g_4F71 = g_4F71 & 0xFEFF;                                    // 06F2FD
    g_4F72 = g_4F72 | 0x100;                                     // 06F307
    g_4F79 = 1;                                                  // 06F30C
L_06F30D:
    if ((g_4F71 & 0x200) == 0) goto L_06F343;     // 06F314
    local_8 = local_46;                                          // 06F316
    t166 = local_45;                                             // 06F318
    local_7 = local_45;                                          // 06F318
    local_6 = g_5097;                                            // 06F31D
    t173 = g_5098;                                               // 06F31F
    local_5 = g_5098;                                            // 06F31F
    if (t166 < t173) goto L_06F343;     // 06F321
    if (local_7 != local_5) goto L_06F32A;     // 06F325
    if (local_8 < local_6) goto L_06F343;     // 06F329
L_06F32A:
    g_4F71 = g_4F71 & 0xFDFF;                                    // 06F333
    g_4F72 = g_4F72 | 0x200;                                     // 06F33D
    g_4F79 = 1;                                                  // 06F342
L_06F343:
    if ((g_4F71 & 0x400) == 0) goto L_06F379;     // 06F34A
    local_4 = local_46;                                          // 06F34C
    t184 = local_45;                                             // 06F34E
    local_3 = local_45;                                          // 06F34E
    local_2 = g_5099;                                            // 06F353
    t191 = g_509A;                                               // 06F355
    local_1 = g_509A;                                            // 06F355
    if (t184 < t191) goto L_06F379;     // 06F357
    if (local_3 != local_1) goto L_06F360;     // 06F35B
    if (local_4 < local_2) goto L_06F379;     // 06F35F
L_06F360:
    g_4F71 = g_4F71 & 0xFBFF;                                    // 06F369
    g_4F72 = g_4F72 | 0x400;                                     // 06F373
    g_4F79 = 1;                                                  // 06F378
L_06F379:
    goto L_06F69F;                                         // 06F379
L_06F37B:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F37B
    if (R1 != 0) goto L_06F39F;     // 06F37E
    g_4F79 = 2;                                                  // 06F383
    F_06225C();                                                  // 06F384
    g_4F7B = 0;                                                  // 06F38A
    local_47 = 1;                                                // 06F38F
    R1 = F_06FD70();                                             // 06F390
    local_47 = 0;                                                // 06F395
    R1 = F_06F921(local_47);  /* register inputs: R2 */          // 06F396
    local_47 = 8;                                                // 06F39B
    R1 = F_074C65();                                             // 06F39C
L_06F39F:
    goto L_06F69F;                                         // 06F39F
L_06F3A1:
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 06F3A1
    if (R1 == 0) goto L_06F3A7;     // 06F3A4
    goto L_06F69F;                                         // 06F3A5
L_06F3A7:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 06F3A7
    if (R1 == 0) goto L_06F3AD;     // 06F3AA
    goto L_06F69F;                                         // 06F3AB
L_06F3AD:
    if ((g_4F72 & 1) == 0) goto L_06F3F1;     // 06F3B3
    g_4F72 = g_4F72 & 0xFFFE;                                    // 06F3BD
    g_4F79 = 0;                                                  // 06F3C2
    F_06225C();                                                  // 06F3C3
    g_4F7B = 0;                                                  // 06F3C9
    if (g_53FC != 8) goto L_06F3E1;     // 06F3CF
    local_49 = 0x24;                                             // 06F3D4
    local_48 = 0;                                                // 06F3D8
    local_47 = 1;                                                // 06F3DC
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F3DD
    goto L_06F3F1;                                         // 06F3E0
L_06F3E1:
    local_49 = 0x24;                                             // 06F3E5
    local_48 = 0;                                                // 06F3E9
    local_47 = 0;                                                // 06F3ED
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F3EE
L_06F3F1:
    if ((g_4F72 & 2) == 0) goto L_06F435;     // 06F3F7
    g_4F72 = g_4F72 & 0xFFFD;                                    // 06F401
    g_4F79 = 0;                                                  // 06F406
    F_06225C();                                                  // 06F407
    g_4F7B = 0;                                                  // 06F40D
    if (g_53FC != 8) goto L_06F425;     // 06F413
    local_49 = 0x24;                                             // 06F418
    local_48 = 0;                                                // 06F41C
    local_47 = 3;                                                // 06F420
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F421
    goto L_06F435;                                         // 06F424
L_06F425:
    local_49 = 0x24;                                             // 06F429
    local_48 = 0;                                                // 06F42D
    local_47 = 2;                                                // 06F431
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F432
L_06F435:
    if ((g_4F72 & 4) == 0) goto L_06F479;     // 06F43B
    g_4F72 = g_4F72 & 0xFFFB;                                    // 06F445
    g_4F79 = 0;                                                  // 06F44A
    F_06225C();                                                  // 06F44B
    g_4F7B = 0;                                                  // 06F451
    if (g_53FC != 8) goto L_06F469;     // 06F457
    local_49 = 0x24;                                             // 06F45C
    local_48 = 0;                                                // 06F460
    local_47 = 5;                                                // 06F464
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F465
    goto L_06F479;                                         // 06F468
L_06F469:
    local_49 = 0x24;                                             // 06F46D
    local_48 = 0;                                                // 06F471
    local_47 = 4;                                                // 06F475
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F476
L_06F479:
    if ((g_4F72 & 8) == 0) goto L_06F4BD;     // 06F47F
    g_4F72 = g_4F72 & 0xFFF7;                                    // 06F489
    g_4F79 = 0;                                                  // 06F48E
    F_06225C();                                                  // 06F48F
    g_4F7B = 0;                                                  // 06F495
    if (g_53FC != 8) goto L_06F4AD;     // 06F49B
    local_49 = 0x24;                                             // 06F4A0
    local_48 = 0;                                                // 06F4A4
    local_47 = 7;                                                // 06F4A8
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F4A9
    goto L_06F4BD;                                         // 06F4AC
L_06F4AD:
    local_49 = 0x24;                                             // 06F4B1
    local_48 = 0;                                                // 06F4B5
    local_47 = 6;                                                // 06F4B9
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F4BA
L_06F4BD:
    if ((g_4F72 & 0x10) == 0) goto L_06F501;     // 06F4C3
    g_4F72 = g_4F72 & 0xFFEF;                                    // 06F4CD
    g_4F79 = 0;                                                  // 06F4D2
    F_06225C();                                                  // 06F4D3
    g_4F7B = 0;                                                  // 06F4D9
    if (g_53FC != 8) goto L_06F4F1;     // 06F4DF
    local_49 = 0x24;                                             // 06F4E4
    local_48 = 0;                                                // 06F4E8
    local_47 = 9;                                                // 06F4EC
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F4ED
    goto L_06F501;                                         // 06F4F0
L_06F4F1:
    local_49 = 0x24;                                             // 06F4F5
    local_48 = 0;                                                // 06F4F9
    local_47 = 8;                                                // 06F4FD
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F4FE
L_06F501:
    if ((g_4F72 & 0x20) == 0) goto L_06F545;     // 06F507
    g_4F72 = g_4F72 & 0xFFDF;                                    // 06F511
    g_4F79 = 0;                                                  // 06F516
    F_06225C();                                                  // 06F517
    g_4F7B = 0;                                                  // 06F51D
    if (g_53FC != 8) goto L_06F535;     // 06F523
    local_49 = 0x24;                                             // 06F528
    local_48 = 0;                                                // 06F52C
    local_47 = 0xB;                                              // 06F530
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F531
    goto L_06F545;                                         // 06F534
L_06F535:
    local_49 = 0x24;                                             // 06F539
    local_48 = 0;                                                // 06F53D
    local_47 = 0xA;                                              // 06F541
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F542
L_06F545:
    if ((g_4F72 & 0x40) == 0) goto L_06F58A;     // 06F54C
    g_4F72 = g_4F72 & 0xFFBF;                                    // 06F556
    g_4F79 = 0;                                                  // 06F55B
    F_06225C();                                                  // 06F55C
    g_4F7B = 0;                                                  // 06F562
    if (g_53FC != 8) goto L_06F57A;     // 06F568
    local_49 = 0x24;                                             // 06F56D
    local_48 = 0;                                                // 06F571
    local_47 = 0xD;                                              // 06F575
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F576
    goto L_06F58A;                                         // 06F579
L_06F57A:
    local_49 = 0x24;                                             // 06F57E
    local_48 = 0;                                                // 06F582
    local_47 = 0xC;                                              // 06F586
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F587
L_06F58A:
    if ((g_4F72 & 0x80) == 0) goto L_06F5CF;     // 06F591
    g_4F72 = g_4F72 & 0xFF7F;                                    // 06F59B
    g_4F79 = 0;                                                  // 06F5A0
    F_06225C();                                                  // 06F5A1
    g_4F7B = 0;                                                  // 06F5A7
    if (g_53FC != 8) goto L_06F5BF;     // 06F5AD
    local_49 = 0x24;                                             // 06F5B2
    local_48 = 0;                                                // 06F5B6
    local_47 = 0xF;                                              // 06F5BA
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F5BB
    goto L_06F5CF;                                         // 06F5BE
L_06F5BF:
    local_49 = 0x24;                                             // 06F5C3
    local_48 = 0;                                                // 06F5C7
    local_47 = 0xE;                                              // 06F5CB
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F5CC
L_06F5CF:
    if ((g_4F72 & 0x100) == 0) goto L_06F614;     // 06F5D6
    g_4F72 = g_4F72 & 0xFEFF;                                    // 06F5E0
    g_4F79 = 0;                                                  // 06F5E5
    F_06225C();                                                  // 06F5E6
    g_4F7B = 0;                                                  // 06F5EC
    if (g_53FC != 8) goto L_06F604;     // 06F5F2
    local_49 = 0x24;                                             // 06F5F7
    local_48 = 0;                                                // 06F5FB
    local_47 = 0x11;                                             // 06F5FF
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F600
    goto L_06F614;                                         // 06F603
L_06F604:
    local_49 = 0x24;                                             // 06F608
    local_48 = 0;                                                // 06F60C
    local_47 = 0x10;                                             // 06F610
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F611
L_06F614:
    if ((g_4F72 & 0x200) == 0) goto L_06F659;     // 06F61B
    g_4F72 = g_4F72 & 0xFDFF;                                    // 06F625
    g_4F79 = 0;                                                  // 06F62A
    F_06225C();                                                  // 06F62B
    g_4F7B = 0;                                                  // 06F631
    if (g_53FC != 8) goto L_06F649;     // 06F637
    local_49 = 0x24;                                             // 06F63C
    local_48 = 0;                                                // 06F640
    local_47 = 0x13;                                             // 06F644
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F645
    goto L_06F659;                                         // 06F648
L_06F649:
    local_49 = 0x24;                                             // 06F64D
    local_48 = 0;                                                // 06F651
    local_47 = 0x12;                                             // 06F655
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F656
L_06F659:
    if ((g_4F72 & 0x400) == 0) goto L_06F69E;     // 06F660
    g_4F72 = g_4F72 & 0xFBFF;                                    // 06F66A
    g_4F79 = 0;                                                  // 06F66F
    F_06225C();                                                  // 06F670
    g_4F7B = 0;                                                  // 06F676
    if (g_53FC != 8) goto L_06F68E;     // 06F67C
    local_49 = 0x24;                                             // 06F681
    local_48 = 0;                                                // 06F685
    local_47 = 0x15;                                             // 06F689
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F68A
    goto L_06F69E;                                         // 06F68D
L_06F68E:
    local_49 = 0x24;                                             // 06F692
    local_48 = 0;                                                // 06F696
    local_47 = 0x14;                                             // 06F69A
    R1 = F_067C6E(local_49, local_48, local_47);                 // 06F69B
L_06F69E:
    goto L_06F69F;                                         // 06F69E
L_06F69F:
    return;                                                     // 06F6A0
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F6A1(void)
{
    frame_0 = BP;                                                // 06F6A1
    mem[(u16)(SP_entry - 1 - 3)] = 3;                            // 06F6A9
    R1 = F_084859();                                             // 06F6AA
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 06F6AD
    R1 = F_07976E();                                             // 06F6AE
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06F6B0
    mem[(u16)(SP_entry - 1)] = R2;                               // 06F6B1
    F_06225C();                                                  // 06F6B2
    if (mem[(u16)(SP_entry - 1 - 2)] == 0) goto L_06F6BF;     // 06F6B6
    if (local_3 == 1) goto L_06F6D8;     // 06F6B9
    if (local_3 == 2) goto L_06F6F1;     // 06F6BC
    goto L_06F70A;                                         // 06F6BD
L_06F6BF:
    g_4F7B = 0;                                                  // 06F6C3
    t1 = local_1;                                                // 06F6C9
    g_50B7 = local_2;                                            // 06F6C9
    g_50B8 = t1;                                                 // 06F6CA
    local_5 = 0x19;                                              // 06F6CF
    local_4 = 0;                                                 // 06F6D3
    R1 = F_0678F6(local_5, local_4);                             // 06F6D4
    goto L_06F70A;                                         // 06F6D7
L_06F6D8:
    g_4F7B = 0;                                                  // 06F6DC
    t3 = local_1;                                                // 06F6E2
    g_50B7 = local_2;                                            // 06F6E2
    g_50B8 = t3;                                                 // 06F6E3
    local_5 = 0x19;                                              // 06F6E8
    local_4 = 1;                                                 // 06F6EC
    R1 = F_0678F6(local_5, local_4);                             // 06F6ED
    goto L_06F70A;                                         // 06F6F0
L_06F6F1:
    g_4F7B = 0;                                                  // 06F6F5
    t5 = local_1;                                                // 06F6FB
    g_50B7 = local_2;                                            // 06F6FB
    g_50B8 = t5;                                                 // 06F6FC
    local_5 = 0x19;                                              // 06F701
    local_4 = 2;                                                 // 06F705
    R1 = F_0678F6(local_5, local_4);                             // 06F706
    goto L_06F70A;                                         // 06F709
L_06F70A:
    return;                                                     // 06F70B
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F70C(void)
{
    frame_0 = BP;                                                // 06F70C
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06F711
    R1 = F_07976E();                                             // 06F712
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06F714
    mem[(u16)(SP_entry - 1)] = R2;                               // 06F715
    if ((s16)g_50EA <= (s16)3) goto L_06F73D;     // 06F71B
    g_50EA = 0;                                                  // 06F720
    t1 = local_1;                                                // 06F726
    g_50B7 = local_2;                                            // 06F726
    g_50B8 = t1;                                                 // 06F727
    F_06225C();                                                  // 06F728
    local_5 = 0x18;                                              // 06F72E
    local_4 = 7;                                                 // 06F732
    R1 = F_0678F6(local_5, local_4);                             // 06F733
    g_4F7B = 0;                                                  // 06F73A
    goto L_06F908;                                         // 06F73B
L_06F73D:
    g_50EA = g_50EA + 1;                                         // 06F745
    if ((s16)g_4E82 < (s16)0x10) goto L_06F754;     // 06F74B
    if ((s16)g_4E82 > (s16)0x10) goto L_06F785;     // 06F751
    goto L_06F8BC;                                         // 06F752
L_06F754:
    if ((s16)g_4E82 < (s16)4) goto L_06F762;     // 06F759
    if ((s16)g_4E82 > (s16)4) goto L_06F77B;     // 06F75F
    goto L_06F8EE;                                         // 06F760
L_06F762:
    if ((s16)g_4E82 < (s16)2) goto L_06F771;     // 06F767
    if ((s16)g_4E82 <= (s16)2) goto L_06F770;     // 06F76D
    goto L_06F908;                                         // 06F76E
L_06F770:
    goto L_06F7A8;                                         // 06F770
L_06F771:
    if (g_4E82 == 1) goto L_06F779;     // 06F776
    goto L_06F908;                                         // 06F777
L_06F779:
    goto L_06F8F1;                                         // 06F779
L_06F77B:
    if (g_4E82 == 8) goto L_06F783;     // 06F780
    goto L_06F908;                                         // 06F781
L_06F783:
    goto L_06F8EE;                                         // 06F783
L_06F785:
    if ((s16)g_4E82 < (s16)0x40) goto L_06F794;     // 06F78B
    if ((s16)g_4E82 > (s16)0x40) goto L_06F79E;     // 06F792
    goto L_06F7A8;                                         // 06F793
L_06F794:
    if (g_4E82 == 0x20) goto L_06F79C;     // 06F799
    goto L_06F908;                                         // 06F79A
L_06F79C:
    goto L_06F8EE;                                         // 06F79C
L_06F79E:
    if (g_4E82 == 0x80) goto L_06F7A7;     // 06F7A4
    goto L_06F908;                                         // 06F7A5
L_06F7A7:
    goto L_06F7A8;                                         // 06F7A7
L_06F7A8:
    local_4 = 0x32;                                              // 06F7AC
    R1 = F_084859();                                             // 06F7AD
    local_3 = R1;                                                // 06F7B0
    if ((s16)local_3 > (s16)9) goto L_06F7BD;     // 06F7B3
    local_4 = 6;                                                 // 06F7B8
    F_08CFC4();                                                  // 06F7B9
    return;                                                     // 06F7BC
L_06F7BD:
    if ((s16)local_3 > (s16)9) goto L_06F7C2;     // 06F7BF
L_06F7C0:
    goto L_06F852;                                         // 06F7C0
L_06F7C2:
    if ((s16)local_3 > (s16)0x13) goto L_06F7C0;     // 06F7C4
    if (g_4FE1 == 0) goto L_06F7E3;     // 06F7CA
    if (g_4FE1 == 1) goto L_06F7FF;     // 06F7D0
    if (g_4FE1 != 2) goto L_06F7D9;     // 06F7D6
    goto L_06F81A;                                         // 06F7D7
L_06F7D9:
    if (g_4FE1 != 3) goto L_06F7E1;     // 06F7DE
    goto L_06F835;                                         // 06F7DF
L_06F7E1:
    goto L_06F850;                                         // 06F7E1
L_06F7E3:
    F_06225C();                                                  // 06F7E3
    t8 = local_1;                                                // 06F7EA
    g_50B7 = local_2;                                            // 06F7EA
    g_50B8 = t8;                                                 // 06F7EB
    local_5 = 0x18;                                              // 06F7F0
    local_4 = 4;                                                 // 06F7F4
    R1 = F_0678F6(local_5, local_4);                             // 06F7F5
    g_4F7B = 0;                                                  // 06F7FC
    goto L_06F850;                                         // 06F7FD
L_06F7FF:
    F_06225C();                                                  // 06F7FF
    t10 = local_1;                                               // 06F806
    g_50B7 = local_2;                                            // 06F806
    g_50B8 = t10;                                                // 06F807
    local_5 = 0x18;                                              // 06F80C
    local_4 = 5;                                                 // 06F810
    R1 = F_0678F6(local_5, local_4);                             // 06F811
    g_4F7B = 0;                                                  // 06F818
    goto L_06F850;                                         // 06F819
L_06F81A:
    F_06225C();                                                  // 06F81A
    t12 = local_1;                                               // 06F821
    g_50B7 = local_2;                                            // 06F821
    g_50B8 = t12;                                                // 06F822
    local_5 = 0x18;                                              // 06F827
    local_4 = 6;                                                 // 06F82B
    R1 = F_0678F6(local_5, local_4);                             // 06F82C
    g_4F7B = 0;                                                  // 06F833
    goto L_06F850;                                         // 06F834
L_06F835:
    F_06225C();                                                  // 06F835
    t14 = local_1;                                               // 06F83C
    g_50B7 = local_2;                                            // 06F83C
    g_50B8 = t14;                                                // 06F83D
    local_5 = 0x18;                                              // 06F842
    local_4 = 3;                                                 // 06F846
    R1 = F_0678F6(local_5, local_4);                             // 06F847
    g_4F7B = 0;                                                  // 06F84E
    goto L_06F850;                                         // 06F84F
L_06F850:
    goto L_06F8BA;                                         // 06F850
L_06F852:
    if ((s16)local_3 <= (s16)0x13) goto L_06F878;     // 06F854
    if ((s16)local_3 > (s16)0x1D) goto L_06F878;     // 06F857
    F_06225C();                                                  // 06F858
    t16 = local_1;                                               // 06F85F
    g_50B7 = local_2;                                            // 06F85F
    g_50B8 = t16;                                                // 06F860
    local_6 = 0x18;                                              // 06F865
    local_5 = 2;                                                 // 06F869
    local_4 = 0;                                                 // 06F86D
    R1 = F_067C6E(local_6, local_5, local_4);                    // 06F86E
    g_4F7B = 0;                                                  // 06F875
    goto L_06F8BA;                                         // 06F876
L_06F878:
    if ((s16)local_3 <= (s16)0x1D) goto L_06F89D;     // 06F87A
    if ((s16)local_3 > (s16)0x27) goto L_06F89D;     // 06F87D
    F_06225C();                                                  // 06F87E
    t18 = local_1;                                               // 06F885
    g_50B7 = local_2;                                            // 06F885
    g_50B8 = t18;                                                // 06F886
    local_6 = 0x18;                                              // 06F88B
    local_5 = 2;                                                 // 06F88F
    local_4 = 1;                                                 // 06F893
    R1 = F_067C6E(local_6, local_5, local_4);                    // 06F894
    g_4F7B = 0;                                                  // 06F89B
    goto L_06F8BA;                                         // 06F89C
L_06F89D:
    if ((s16)local_3 <= (s16)0x27) goto L_06F8BA;     // 06F89F
    F_06225C();                                                  // 06F8A0
    t20 = local_1;                                               // 06F8A7
    g_50B7 = local_2;                                            // 06F8A7
    g_50B8 = t20;                                                // 06F8A8
    local_5 = 0x18;                                              // 06F8AD
    local_4 = 0;                                                 // 06F8B1
    R1 = F_0678F6(local_5, local_4);                             // 06F8B2
    g_4F7B = 0;                                                  // 06F8B9
L_06F8BA:
    goto L_06F908;                                         // 06F8BA
L_06F8BC:
    if (g_50EB == 0) goto L_06F8CA;     // 06F8C1
    R1 = F_06F6A1();                                             // 06F8C2
    g_50EB = 0;                                                  // 06F8C8
    goto L_06F8ED;                                         // 06F8C9
L_06F8CA:
    F_06225C();                                                  // 06F8CA
    t22 = local_1;                                               // 06F8D1
    g_50B7 = local_2;                                            // 06F8D1
    g_50B8 = t22;                                                // 06F8D2
    local_6 = 0x1A;                                              // 06F8D7
    local_5 = 0;                                                 // 06F8DB
    local_4 = 0;                                                 // 06F8DF
    R1 = F_067C6E(local_6, local_5, local_4);                    // 06F8E0
    g_4F7B = 0;                                                  // 06F8E7
    g_50EB = 1;                                                  // 06F8EC
L_06F8ED:
    goto L_06F908;                                         // 06F8ED
L_06F8EE:
    R1 = F_06F6A1();                                             // 06F8EE
    goto L_06F908;                                         // 06F8F0
L_06F8F1:
    F_06225C();                                                  // 06F8F1
    t24 = local_1;                                               // 06F8F8
    g_50B7 = local_2;                                            // 06F8F8
    g_50B8 = t24;                                                // 06F8F9
    local_4 = 0xA;                                               // 06F8FE
    R1 = F_067AE6(local_4);                                      // 06F8FF
    g_4F7B = 0;                                                  // 06F906
    goto L_06F908;                                         // 06F907
L_06F908:
    return;                                                     // 06F909
}

// prologue, 15 caller(s); register inputs: -; may write: R2 R3 R4
void F_06F90A(void)
{
    frame_0 = BP;                                                // 06F90A
    F_06F910();                                                  // 06F90D
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F90F
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F90F
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_06F910(void)
{
    frame_0 = BP;                                                // 06F910
    g_4E38 = 0xCAC9;                                             // 06F919
    g_4E39 = 9;                                                  // 06F91A
    g_4E37 = 0;                                                  // 06F91F
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F920
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F920
}

// call, 4 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F921(u16 arg_0)
{
    frame_0 = BP;                                                // 06F921
    F_081F3F();  /* register inputs: R2 */                       // 06F925
    if (g_4E45 > 1) goto L_06F96C;     // 06F92C
    t3 = (((SB << 4 | g_4E45 >> 0xC) & 0xF) >> 2) + ((u16)(g_4E45 << 2) >= 0xB1C3); // 06F93A
    local_2 = (u16)(g_4E45 << 2) + 0x4E3D;                       // 06F93A
    local_1 = t3;                                                // 06F93B
    if (mem[((local_1 & 0x3F) << 0x10) + local_2] == 2) goto L_06F96C;     // 06F941
    if (mem[((local_1 & 0x3F) << 0x10) + local_2] == 0) goto L_06F94F;     // 06F947
    if (mem[((local_1 & 0x3F) << 0x10) + local_2] == 1) goto L_06F96A;     // 06F94D
    goto L_06F96B;                                         // 06F94E
L_06F94F:
    local_5 = mem[((local_1 + (local_2 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_2 + 2)]; // 06F958
    local_4 = arg_0;                                             // 06F95C
    local_3 = mem[((local_1 + (local_2 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(local_2 + 1)]; // 06F965
    R1 = F_06FBCA(local_5, local_4, local_3);                    // 06F966
    goto L_06F96C;                                         // 06F969
L_06F96A:
    goto L_06F96C;                                         // 06F96A
L_06F96B:
    goto L_06F96C;                                         // 06F96B
L_06F96C:
    return;                                                     // 06F96D
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F96E(void)
{
    frame_0 = BP;                                                // 06F96E
    t3 = (((SB << 4 | g_4E45 >> 0xC) & 0xF) >> 2) + ((u16)(g_4E45 << 2) >= 0xB1C3); // 06F97F
    mem[(u16)(SP_entry - 1 - 1)] = (u16)(g_4E45 << 2) + 0x4E3D;  // 06F97F
    mem[(u16)(SP_entry - 1)] = t3;                               // 06F980
    mem[(u16)(SP_entry - 1 - 4)] = mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 2)]; // 06F98A
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 06F98E
    mem[(u16)(SP_entry - 1 - 2)] = mem[((mem[(u16)(SP_entry - 1)] + (mem[(u16)(SP_entry - 1 - 1)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 - 1)] + 1)]; // 06F997
    R1 = F_06FBCA(local_5, local_4, local_3);                    // 06F998
    t15 = mem[(u16)(SP_entry - 1 + 2)];                          // 06F99B
    goto *(((t15 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F99B
}

// prologue, 21 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F99C(void)
{
    frame_0 = BP;                                                // 06F99C
    R1 = F_06F9A9();                                             // 06F99F
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 06F9A6
    g_4E38 = mem[(u16)(SP_entry - 1 + 4)];                       // 06F9A6
    g_4E39 = t1;                                                 // 06F9A7
    t2 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F9A8
    goto *(((t2 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F9A8
}

// prologue, 10 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F9A9(void)
{
    frame_0 = BP;                                                // 06F9A9
    R1 = F_08B755();                                             // 06F9AC
    F_081F3F();  /* register inputs: R2 */                       // 06F9AE
    F_06F910();                                                  // 06F9B0
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F9B2
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F9B2
}

// prologue, 16 caller(s); register inputs: R2; may write: R1 R2 R3 R4
void F_06F9B3(void)
{
    frame_0 = BP;                                                // 06F9B3
    R1 = F_06F9D8();  /* register inputs: R2 */                  // 06F9B6
    if (R1 == 0) goto L_06F9BC;     // 06F9B9
    R1 = 1;                                                      // 06F9BB
    return;                                                     // 06F9BB
L_06F9BC:
    if (g_4E37 == 0) goto L_06F9C4;     // 06F9C1
    R1 = 1;                                                      // 06F9C3
    return;                                                     // 06F9C3
L_06F9C4:
    t3 = g_4E39;                                                 // 06F9CC
    local_2 = g_4E38;                                            // 06F9CC
    local_1 = t3;                                                // 06F9CD
    R1 = F_08FC17();                                             // 06F9CE
    if (R1 == 0xF000) goto L_06F9D6;     // 06F9D3
    R1 = 1;                                                      // 06F9D5
    return;                                                     // 06F9D5
L_06F9D6:
    R1 = 0;                                                      // 06F9D7
    return;                                                     // 06F9D7
}

// prologue, 2 caller(s); register inputs: R2; may write: R1 R4
void F_06F9D8(void)
{
    frame_0 = BP;                                                // 06F9D8
    R1 = F_065DF2();  /* register inputs: R2 */                  // 06F9DB
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 06F9DD
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06F9DD
}

// call, 6 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06F9DE(void)
{
    frame_0 = BP;                                                // 06F9DE
    R1 = F_06F9D8();  /* register inputs: R2 */                  // 06F9E2
    if (R1 == 0) goto L_06F9E8;     // 06F9E5
    goto L_06FB1C;                                         // 06F9E6
L_06F9E8:
    if (g_4E37 == 0) goto L_06FA0C;     // 06F9ED
    if (g_4E37 > g_436F) goto L_06F9FE;     // 06F9F7
    g_4E37 = 0;                                                  // 06F9FC
    goto L_06FA0C;                                         // 06F9FD
L_06F9FE:
    g_4E37 = g_4E37 - g_436F;                                    // 06FA09
    return;                                                     // 06FA0B
L_06FA0C:
    t6 = g_4E39;                                                 // 06FA14
    local_4 = g_4E38;                                            // 06FA14
    local_3 = t6;                                                // 06FA15
    R1 = F_08FC17();                                             // 06FA16
    local_2 = R1 & 0xF000;                                       // 06FA1A
    t9 = g_4E39;                                                 // 06FA22
    local_4 = g_4E38;                                            // 06FA22
    local_3 = t9;                                                // 06FA23
    R1 = F_08FC17();                                             // 06FA24
    local_1 = R1 & 0xFFF;                                        // 06FA29
    if (local_2 == 0xF000) goto L_06FA48;     // 06FA2D
    if (local_2 != 0x1000) goto L_06FA34;     // 06FA31
    goto L_06FA9F;                                         // 06FA32
L_06FA34:
    if (local_2 != 0x4000) goto L_06FA3A;     // 06FA37
    goto L_06FAB2;                                         // 06FA38
L_06FA3A:
    if (local_2 != 0x5000) goto L_06FA40;     // 06FA3D
    goto L_06FACB;                                         // 06FA3E
L_06FA40:
    if (local_2 != 0x6000) goto L_06FA46;     // 06FA43
    goto L_06FAD1;                                         // 06FA44
L_06FA46:
    goto L_06FB00;                                         // 06FA46
L_06FA48:
    if (local_1 == 1) goto L_06FA4D;     // 06FA4A
L_06FA4B:
    goto L_06FA9D;                                         // 06FA4B
L_06FA4D:
    if (g_4370 == 7) goto L_06FA4B;     // 06FA52
    if (g_4371 != 0x66) goto L_06FA5C;     // 06FA59
    goto L_06FA9D;                                         // 06FA5A
L_06FA5C:
    R1 = F_08B7A1();                                             // 06FA5C
    if (g_54D3 == 0xFFFF) goto L_06FA75;     // 06FA64
    local_3 = g_54D3;                                            // 06FA6C
    R1 = F_06805B();                                             // 06FA6D
    g_54D3 = 0xFFFF;                                             // 06FA74
L_06FA75:
    t14 = g_4E3B;                                                // 06FA7D
    g_4E38 = g_4E3A;                                             // 06FA7D
    g_4E39 = t14;                                                // 06FA7E
    t18 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FA89
    g_4E38 = g_4E38 + 1;                                         // 06FA89
    g_4E39 = t18;                                                // 06FA8A
    t22 = g_4E39;                                                // 06FA93
    local_4 = g_4E38;                                            // 06FA93
    local_3 = t22;                                               // 06FA94
    R1 = F_08FC17();                                             // 06FA95
    if (R1 != 0xF000) goto L_06FA9D;     // 06FA9A
    R1 = F_08B755();                                             // 06FA9B
L_06FA9D:
    goto L_06FB1C;                                         // 06FA9D
L_06FA9F:
    g_4E37 = local_1;                                            // 06FAA3
    t27 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FAAE
    g_4E38 = g_4E38 + 1;                                         // 06FAAE
    g_4E39 = t27;                                                // 06FAAF
    goto L_06FB1C;                                         // 06FAB0
L_06FAB2:
    g_4E35 = 0xFFFF;                                             // 06FAB6
    F_06225C();                                                  // 06FAB7
    if (g_4E36 != 1) goto L_06FAC7;     // 06FABE
    g_4E36 = 0;                                                  // 06FAC3
    R1 = F_06FE21();                                             // 06FAC4
    goto L_06FAC9;                                         // 06FAC6
L_06FAC7:
    R1 = F_06FDA3();                                             // 06FAC7
L_06FAC9:
    goto L_06FB1C;                                         // 06FAC9
L_06FACB:
    F_06225C();                                                  // 06FACB
    R1 = F_06FDA3();                                             // 06FACD
    goto L_06FB1C;                                         // 06FACF
L_06FAD1:
    t31 = g_4E39 + 0xFFFF + (g_4E38 >= 1);                       // 06FADC
    g_4E38 = g_4E38 - 1;                                         // 06FADC
    g_4E39 = t31;                                                // 06FADD
    t36 = g_4E39;                                                // 06FAE6
    local_4 = g_4E38;                                            // 06FAE6
    local_3 = t36;                                               // 06FAE7
    R1 = F_08FC17();                                             // 06FAE8
    local_3 = R1 & 0xFFF;                                        // 06FAEF
    R1 = F_06F96E();                                             // 06FAF0
    t40 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FAFD
    g_4E38 = g_4E38 + 1;                                         // 06FAFD
    g_4E39 = t40;                                                // 06FAFE
    goto L_06FB1C;                                         // 06FAFF
L_06FB00:
    g_4E35 = 0xFFFF;                                             // 06FB04
    F_06225C();                                                  // 06FB05
    local_3 = local_1;                                           // 06FB0B
    R1 = F_06F921(local_3);  /* register inputs: R2 */           // 06FB0C
    t46 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FB19
    g_4E38 = g_4E38 + 1;                                         // 06FB19
    g_4E39 = t46;                                                // 06FB1A
    goto L_06FB1C;                                         // 06FB1B
L_06FB1C:
    return;                                                     // 06FB1D
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FBCA(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 06FBCA
    if (mem[(u16)(SP_entry - 1 + 4)] != 0xFFFF) goto L_06FBD4;     // 06FBD1
    goto L_06FC6B;                                         // 06FBD2
L_06FBD4:
    local_13 = arg_0;                                            // 06FBD8
    t3 = (u16)(arg_1 << 2) + 4;                                  // 06FBE1
    t5 = ((s16)((u16)((u16)(arg_1 << 2) + 4)) >> 0xF);           // 06FBE1
    local_1 = ((s16)((u16)((u16)(arg_1 << 2) + 4)) >> 0xF);      // 06FBE1
    local_12 = t3;                                               // 06FBE5
    local_11 = t5;                                               // 06FBE6
    local_10 = local_1;                                          // 06FBE8
    local_9 = t5;                                                // 06FBE9
    local_8 = 0;                                                 // 06FBED
    R1 = F_09167E();                                             // 06FBEE
    local_12 = arg_0;                                            // 06FBF4
    local_11 = (u16)(SP_entry - 7) << 1;                         // 06FBFD
    local_10 = ((SB << 4 | (u16)(SP_entry - 7) >> 0xC) & 0xF) >> 3; // 06FBFE
    local_9 = 4;                                                 // 06FC03
    local_8 = 0;                                                 // 06FC04
    R1 = F_090000(local_12, local_11, local_10, local_9);        // 06FC05
    local_5 = R1;                                                // 06FC08
    local_4 = R2;                                                // 06FC09
    local_13 = arg_0;                                            // 06FC0D
    t15 = local_7;                                               // 06FC15
    t17 = local_6;                                               // 06FC15
    t18 = ((s16)local_6 >> 0xF);                                 // 06FC15
    local_1 = ((s16)local_6 >> 0xF);                             // 06FC15
    local_12 = t15;                                              // 06FC18
    local_11 = t17;                                              // 06FC19
    local_10 = t18;                                              // 06FC1A
    local_9 = local_1;                                           // 06FC1C
    local_8 = 0;                                                 // 06FC20
    R1 = F_09167E();                                             // 06FC21
    local_12 = arg_0;                                            // 06FC27
    local_11 = (u16)(SP_entry - 3) << 1;                         // 06FC30
    local_10 = ((SB << 4 | (u16)(SP_entry - 3) >> 0xC) & 0xF) >> 3; // 06FC31
    local_9 = 4;                                                 // 06FC36
    local_8 = 0;                                                 // 06FC37
    R1 = F_090000(local_12, local_11, local_10, local_9);        // 06FC38
    local_5 = R1;                                                // 06FC3B
    local_4 = R2;                                                // 06FC3C
    local_13 = arg_0;                                            // 06FC40
    local_12 = 0xFFFC;                                           // 06FC46
    local_11 = 0xFFFF;                                           // 06FC48
    local_10 = 0xFFFF;                                           // 06FC49
    local_9 = 0xFFFF;                                            // 06FC4A
    local_8 = 1;                                                 // 06FC4E
    R1 = F_09167E();                                             // 06FC4F
    local_9 = local_3;                                           // 06FC55
    t28 = ((s16)local_2 >> 0xC) & 0xF | (((s16)local_2 >> 8) & 0xF | (((s16)local_2 >> 4) & 0xF | ((local_2 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 06FC5D
    local_8 = local_2;                                           // 06FC5D
    R1 = F_08DE77();                                             // 06FC5E
    local_9 = arg_2;                                             // 06FC63
    local_8 = arg_0;                                             // 06FC67
    SB = t28;                                                    // 06FC68
    R1 = F_065CF6();  /* register inputs: R2 */                  // 06FC68
L_06FC6B:
    return;                                                     // 06FC6C
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06FC6D(void)
{
    frame_0 = BP;                                                // 06FC6D
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 06FC72
L_06FC73:
    if ((s16)local_3 > (s16)1) goto L_06FCA3;     // 06FC75
    t5 = (u16)((u16)(((s16)local_3 >> 0xF)) << 2 | (((((s16)local_3 >> 0xC) & 0xF | (((s16)local_3 >> 8) & 0xF | (((s16)local_3 >> 4) & 0xF | ((local_3 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_3 >> 0xC) & 0xF) >> 2) + ((u16)(local_3 << 2) >= 0xB1C3); // 06FC83
    t7 = ((((((((s16)local_3 >> 0xC) & 0xF | (((s16)local_3 >> 8) & 0xF | (((s16)local_3 >> 4) & 0xF | ((local_3 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4) << 4 | local_3 >> 0xC) & 0xF) << 2 | (u16)(((s16)local_3 >> 0xF)) >> 0xE) & 0xF) << 2 | local_3 >> 0xE) & 0xF; // 06FC83
    local_2 = (u16)(local_3 << 2) + 0x4E3D;                      // 06FC83
    local_1 = t5;                                                // 06FC84
    mem[((local_1 & 0x3F) << 0x10) + local_2] = 2;               // 06FC89
    mem[((local_1 + (local_2 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_2 + 2)] = 0xFFFF; // 06FC90
    mem[((local_1 + (local_2 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_2 + 3)] = 0; // 06FC97
    mem[((local_1 + (local_2 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(local_2 + 1)] = 0; // 06FC9E
    local_3 = local_3 + 1;                                       // 06FCA1
    SB = t7;                                                     // 06FCA2
    goto L_06FC73;                                         // 06FCA2
L_06FCA3:
    return;                                                     // 06FCA4
}

// call, 8 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FCA5(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 06FCA5
    mem[(u16)(SP_entry - 1 - 7)] = 0;                            // 06FCAB
    mem[(u16)(SP_entry - 1 - 6)] = 0;                            // 06FCAC
    if (mem[(u16)(SP_entry - 1 + 4)] <= 1) goto L_06FCB2;     // 06FCAF
    goto L_06FD2E;                                         // 06FCB0
L_06FCB2:
    t3 = (((SB << 4 | arg_0 >> 0xC) & 0xF) >> 2) + ((u16)(arg_0 << 2) >= 0xB1C3); // 06FCBC
    local_8 = (u16)(arg_0 << 2) + 0x4E3D;                        // 06FCBC
    local_7 = t3;                                                // 06FCBD
    DS = local_7 & 0x3F;                                         // 06FCC3
    if (mem[((local_7 & 0x3F) << 0x10) + local_8] == 2) goto L_06FCC6;     // 06FCC3
    goto L_06FD2C;                                         // 06FCC4
L_06FCC6:
    t8 = arg_3;                                                  // 06FCCB
    local_11 = arg_2;                                            // 06FCCB
    local_10 = t8;                                               // 06FCCC
    local_9 = 0;                                                 // 06FCD0
    R1 = F_090F7F(local_11, local_10, local_9);                  // 06FCD1
    local_6 = R1;                                                // 06FCD4
    if (local_6 != 0xFFFF) goto L_06FCDB;     // 06FCD8
    goto L_06FD27;                                         // 06FCD9
L_06FCDB:
    local_13 = local_6;                                          // 06FCDF
    local_12 = (u16)(SP_entry - 5) << 1;                         // 06FCE8
    local_11 = ((SB << 4 | (u16)(SP_entry - 5) >> 0xC) & 0xF) >> 3; // 06FCE9
    local_10 = 4;                                                // 06FCEE
    local_9 = 0;                                                 // 06FCEF
    R1 = F_090000(local_13, local_12, local_11, local_10);       // 06FCF0
    local_3 = R1;                                                // 06FCF3
    local_2 = R2;                                                // 06FCF4
    local_1 = local_3;                                           // 06FCF6
    if (local_2 != 0) goto L_06FD1A;     // 06FCF9
    if (local_1 != 4) goto L_06FD1A;     // 06FCFC
    mem[((local_7 + (local_8 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_8 + 2)] = local_6; // 06FD03
    mem[((local_7 + (local_8 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_8 + 3)] = local_5; // 06FD0A
    mem[((local_7 & 0x3F) << 0x10) + local_8] = arg_1;           // 06FD0F
    mem[((local_7 + (local_8 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(local_8 + 1)] = 0; // 06FD16
    R2 = 0;                                                      // 06FD17
    F_081E35();  /* register inputs: R1 R2 */                    // 06FD17
    goto L_06FD26;                                         // 06FD19
L_06FD1A:
    local_9 = local_6;                                           // 06FD1E
    R1 = F_091C93();                                             // 06FD1F
    local_8 = 0;                                                 // 06FD24
    local_7 = 0;                                                 // 06FD25
L_06FD26:
    goto L_06FD2B;                                         // 06FD26
L_06FD27:
    local_8 = 0;                                                 // 06FD29
    local_7 = 0;                                                 // 06FD2A
L_06FD2B:
    goto L_06FD2E;                                         // 06FD2B
L_06FD2C:
    local_6 = 0xFFFF;                                            // 06FD2D
L_06FD2E:
    R1 = local_8;                                                // 06FD31
    R2 = local_7;                                                // 06FD31
    return;                                                     // 06FD31
}

// call, 11 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FD32(u16 arg_0)
{
    frame_0 = BP;                                                // 06FD32
    if (mem[(u16)(SP_entry - 1 + 4)] > 1) goto L_06FD6E;     // 06FD38
    t3 = (((SB << 4 | arg_0 >> 0xC) & 0xF) >> 2) + ((u16)(arg_0 << 2) >= 0xB1C3); // 06FD43
    local_2 = (u16)(arg_0 << 2) + 0x4E3D;                        // 06FD43
    local_1 = t3;                                                // 06FD44
    if (mem[((local_1 + (local_2 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_2 + 2)] == 0xFFFF) goto L_06FD6E;     // 06FD4D
    local_3 = mem[((local_1 + (local_2 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_2 + 2)]; // 06FD57
    R1 = F_091C93();                                             // 06FD58
    mem[((local_1 & 0x3F) << 0x10) + local_2] = 2;               // 06FD5F
    mem[((local_1 + (local_2 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_2 + 2)] = 0xFFFF; // 06FD66
    mem[((local_1 + (local_2 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_2 + 3)] = 0; // 06FD6D
L_06FD6E:
    return;                                                     // 06FD6F
}

// prologue, 7 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FD70(void)
{
    frame_0 = BP;                                                // 06FD70
    R1 = F_06F9A9();                                             // 06FD73
    g_4E45 = mem[(u16)(SP_entry - 1 + 4)];                       // 06FD79
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 06FD7A
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06FD7A
}

// call, 4 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06FD7B(void)
{
    frame_0 = BP;                                                // 06FD7B
    mem[(u16)(SP_entry - 1)] = 0;                                // 06FD80
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 06FD85
    R1 = F_08661E();                                             // 06FD86
    mem[(u16)(SP_entry - 1)] = R1;                               // 06FD89
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 06FD8C
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06FD8C
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06FD8D(void)
{
    frame_0 = BP;                                                // 06FD8D
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 06FD93
    mem[(u16)(SP_entry - 1)] = 0;                                // 06FD94
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 5)]; // 06FD99
    R1 = F_08659E();                                             // 06FD9A
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 06FD9D
    mem[(u16)(SP_entry - 1)] = R2;                               // 06FD9E
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 06FDA2
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 06FDA2
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FDA3(void)
{
    frame_0 = BP;                                                // 06FDA3
    mem[(u16)(SP_entry - 1 - 1)] = g_4FDF;                       // 06FDAB
    if ((s16)mem[(u16)(SP_entry - 1 - 1)] <= (s16)0x1007) goto L_06FDB2;     // 06FDAF
    goto L_06FE13;                                         // 06FDB0
L_06FDB2:
    t5 = g_4E39;                                                 // 06FDBA
    g_4E3A = g_4E38;                                             // 06FDBA
    g_4E3B = t5;                                                 // 06FDBB
    if (g_4E35 != 0xFFFF) goto L_06FDE6;     // 06FDC2
    if (g_4FE7 != 0xFF) goto L_06FDD8;     // 06FDC9
    t9 = g_4E39 + (g_4E38 >= 0xFFFF);                            // 06FDD4
    g_4E38 = g_4E38 + 1;                                         // 06FDD4
    g_4E39 = t9;                                                 // 06FDD5
    R2 = 0x4E39;                                                 // 06FDD7
    return;                                                     // 06FDD7
L_06FDD8:
    local_3 = local_2;                                           // 06FDDC
    R1 = F_06FD7B();                                             // 06FDDD
    local_1 = R1 + g_4FE7;                                       // 06FDE4
    goto L_06FDF3;                                         // 06FDE5
L_06FDE6:
    local_3 = local_2;                                           // 06FDEA
    R1 = F_06FD7B();                                             // 06FDEB
    local_1 = R1 + g_4E35;                                       // 06FDF2
L_06FDF3:
    local_3 = local_1;                                           // 06FDF7
    R1 = F_06805B();                                             // 06FDF8
    local_4 = local_2;                                           // 06FDFE
    local_3 = local_1;                                           // 06FE02
    R1 = F_06FD8D();                                             // 06FE03
    g_4E38 = R1;                                                 // 06FE09
    g_4E39 = R2;                                                 // 06FE0A
    local_3 = local_1;                                           // 06FE0E
    R1 = F_08B76F();                                             // 06FE0F
    goto L_06FE1F;                                         // 06FE12
L_06FE13:
    t33 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FE1D
    g_4E38 = g_4E38 + 1;                                         // 06FE1D
    g_4E39 = t33;                                                // 06FE1E
L_06FE1F:
    return;                                                     // 06FE20
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_06FE21(void)
{
    frame_0 = BP;                                                // 06FE21
    mem[(u16)(SP_entry - 1 - 1)] = g_4FDF;                       // 06FE29
    if ((s16)mem[(u16)(SP_entry - 1 - 1)] <= (s16)0x1007) goto L_06FE30;     // 06FE2D
    goto L_06FE8A;                                         // 06FE2E
L_06FE30:
    t5 = g_4E39;                                                 // 06FE38
    g_4E3A = g_4E38;                                             // 06FE38
    g_4E3B = t5;                                                 // 06FE39
    if (g_4E35 != 0xFFFF) goto L_06FE64;     // 06FE40
    if (g_4FE8 != 0xFF) goto L_06FE56;     // 06FE47
    t9 = g_4E39 + (g_4E38 >= 0xFFFF);                            // 06FE52
    g_4E38 = g_4E38 + 1;                                         // 06FE52
    g_4E39 = t9;                                                 // 06FE53
    R2 = 0x4E39;                                                 // 06FE55
    return;                                                     // 06FE55
L_06FE56:
    local_3 = local_2;                                           // 06FE5A
    R1 = F_06FD7B();                                             // 06FE5B
    local_1 = R1 + g_4FE8;                                       // 06FE62
    goto L_06FE71;                                         // 06FE63
L_06FE64:
    local_3 = local_2;                                           // 06FE68
    R1 = F_06FD7B();                                             // 06FE69
    local_1 = R1 + g_4E35;                                       // 06FE70
L_06FE71:
    local_4 = local_2;                                           // 06FE75
    local_3 = local_1;                                           // 06FE79
    R1 = F_06FD8D();                                             // 06FE7A
    g_4E38 = R1;                                                 // 06FE80
    g_4E39 = R2;                                                 // 06FE81
    local_3 = local_1;                                           // 06FE85
    R1 = F_08B76F();                                             // 06FE86
    goto L_06FE96;                                         // 06FE89
L_06FE8A:
    t32 = g_4E39 + (g_4E38 >= 0xFFFF);                           // 06FE94
    g_4E38 = g_4E38 + 1;                                         // 06FE94
    g_4E39 = t32;                                                // 06FE95
L_06FE96:
    return;                                                     // 06FE97
}

// call, 1 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FE98(u16 arg_0)
{
    frame_0 = BP;                                                // 06FE98
    mem[(u16)(SP_entry - 1 - 0x10)] = 0;                         // 06FE9E
    mem[(u16)(SP_entry - 1 - 0xF)] = 0;                          // 06FE9F
    mem[(u16)(SP_entry - 1 - 0xE)] = 0;                          // 06FEA2
    mem[(u16)(SP_entry - 1 - 0xD)] = 0x12;                       // 06FEA3
    mem[(u16)(SP_entry - 1 - 0x11)] = 0x1F;                      // 06FEA8
    F_05CB2B();                                                  // 06FEA9
    if (R1 == 1) goto L_06FEB0;     // 06FEAD
    goto L_06FFA0;                                         // 06FEAE
L_06FEB0:
    if (g_4E3C == 0) goto L_06FEB8;     // 06FEB5
    goto L_06FF86;                                         // 06FEB6
L_06FEB8:
    F_081F3F();  /* register inputs: R2 */                       // 06FEB8
    local_13 = 0x4E3D;                                           // 06FEBD
    local_12 = 0;                                                // 06FEBE
    local_11 = mem[((local_12 + (local_13 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_13 + 2)]; // 06FEC5
    t11 = ((s16)mem[((local_12 + (local_13 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_13 + 3)] >> 0xF); // 06FED0
    local_10 = mem[((local_12 + (local_13 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(local_13 + 3)]; // 06FED0
    local_9 = t11;                                               // 06FED1
    t20 = (u16)(((s16)arg_0 >> 0xF)) + local_9 + (((arg_0 + local_10 >> 16) & 1)) + 0xFFFF + ((u16)(arg_0 + local_10) >= 4); // 06FEDD
    local_17 = arg_0 + local_10 - 4;                             // 06FEDD
    local_16 = t20;                                              // 06FEDE
    local_8 = (u16)(local_17 << 2) + 4;                          // 06FEE5
    local_23 = local_11;                                         // 06FEEA
    t33 = local_8;                                               // 06FEF1
    t35 = ((s16)local_8 >> 0xF);                                 // 06FEF1
    local_1 = ((s16)local_8 >> 0xF);                             // 06FEF1
    local_22 = t33;                                              // 06FEF5
    local_21 = t35;                                              // 06FEF6
    local_20 = local_1;                                          // 06FEF8
    local_19 = t35;                                              // 06FEF9
    local_18 = 0;                                                // 06FEFD
    R1 = F_09167E();                                             // 06FEFE
    local_22 = local_11;                                         // 06FF04
    local_21 = (u16)(SP_entry - 7) << 1;                         // 06FF0D
    local_20 = ((SB << 4 | (u16)(SP_entry - 7) >> 0xC) & 0xF) >> 3; // 06FF0E
    local_19 = 4;                                                // 06FF13
    local_18 = 0;                                                // 06FF14
    R1 = F_090000(local_22, local_21, local_20, local_19);       // 06FF15
    local_5 = R1;                                                // 06FF18
    local_4 = R2;                                                // 06FF19
    local_23 = local_11;                                         // 06FF1D
    t46 = local_7 + 0x14;                                        // 06FF27
    t47 = local_6 + (local_7 >= 0xFFEC);                         // 06FF27
    t48 = ((s16)((u16)(local_6 + (local_7 >= 0xFFEC))) >> 0xF);  // 06FF27
    local_1 = ((s16)((u16)(local_6 + (local_7 >= 0xFFEC))) >> 0xF); // 06FF27
    local_22 = t46;                                              // 06FF2A
    local_21 = t47;                                              // 06FF2B
    local_20 = t48;                                              // 06FF2C
    local_19 = local_1;                                          // 06FF2E
    local_18 = 0;                                                // 06FF32
    R1 = F_09167E();                                             // 06FF33
    local_22 = local_11;                                         // 06FF39
    local_21 = (u16)(SP_entry - 3) << 1;                         // 06FF42
    local_20 = ((SB << 4 | (u16)(SP_entry - 3) >> 0xC) & 0xF) >> 3; // 06FF43
    local_19 = 4;                                                // 06FF48
    local_18 = 0;                                                // 06FF49
    R1 = F_090000(local_22, local_21, local_20, local_19);       // 06FF4A
    local_5 = R1;                                                // 06FF4D
    local_4 = R2;                                                // 06FF4E
    local_23 = local_11;                                         // 06FF52
    local_22 = 0xFFE8;                                           // 06FF58
    local_21 = 0xFFFF;                                           // 06FF5A
    local_20 = 0xFFFF;                                           // 06FF5B
    local_19 = 0xFFFF;                                           // 06FF5C
    local_18 = 1;                                                // 06FF60
    R1 = F_09167E();                                             // 06FF61
    local_22 = local_11;                                         // 06FF67
    t58 = local_14 << 1 | ((SB << 4 | local_15 >> 0xC) & 0xF) >> 3; // 06FF6F
    t60 = (((((SB << 4 | local_15 >> 0xC) & 0xF) << 1 | local_14 >> 0xF) & 0xF) << 1 | local_15 >> 0xF) & 0xF; // 06FF6F
    local_21 = local_15 << 1;                                    // 06FF6F
    local_20 = t58;                                              // 06FF70
    t62 = (u16)(local_2 << 1 | ((t60 << 4 | local_3 >> 0xC) & 0xF) >> 3) + ((u16)(local_3 << 1) >= 0xFFD8); // 06FF7A
    local_19 = (u16)(local_3 << 1) + 0x28;                       // 06FF7A
    local_18 = t62;                                              // 06FF7B
    R1 = F_090000(local_22, local_21, local_20, local_19);       // 06FF7C
    local_5 = R1;                                                // 06FF7F
    local_4 = R2;                                                // 06FF80
    g_4E3C = 1;                                                  // 06FF85
L_06FF86:
    local_22 = 0x1F;                                             // 06FF8A
    local_21 = local_14;                                         // 06FF8E
    local_20 = local_15;                                         // 06FF92
    local_19 = 0x40;                                             // 06FF97
    local_18 = 0x7F;                                             // 06FF9C
    R3 = 0x7F;                                                   // 06FF9D
    R1 = F_05B891();  /* register inputs: R2 R3 */               // 06FF9D
L_06FFA0:
    return;                                                     // 06FFA1
}

// prologue, 1 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_06FFA2(u16 arg_0)
{
    frame_0 = BP;                                                // 06FFA2
    mem[(u16)(SP_entry - 1)] = 0x1F;                             // 06FFA9
    F_05CB2B();                                                  // 06FFAA
    if (R1 != 1) goto L_06FFB7;     // 06FFAE
    local_1 = arg_0;                                             // 06FFB3
    R1 = F_06FE98(local_1);  /* register inputs: R1 R2 */        // 06FFB4
L_06FFB7:
    return;                                                     // 06FFB7
}
