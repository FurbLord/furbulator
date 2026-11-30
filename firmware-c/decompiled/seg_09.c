// Furby Connect firmware (GameCode.bin), decompiled by tools/unsp_decompile.py - see README.md.
// u16 = 16-bit word. mem[a] = word at address a (D: accesses resolved with the known DS).
// g_XXXX = RAM word, local_N / arg_N = stack slots, R1-R4 / flag_* = CPU registers and flags.

// call, 21 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090000(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090000
    F_090624();                                                  // 090004
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 4)]; // 09000A
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 09000F
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 09000F
    mem[(u16)(SP_entry - 1 - 4)] = t2;                           // 090010
    t4 = mem[(u16)(SP_entry - 1 + 8)];                           // 090015
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 7)]; // 090015
    mem[(u16)(SP_entry - 1 - 2)] = t4;                           // 090016
    R1 = F_091761();                                             // 090017
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 09001A
    mem[(u16)(SP_entry - 1)] = R2;                               // 09001B
    F_090628();                                                  // 09001C
    R3 = mem[(u16)(SP_entry - 1)];                               // 090021
    R4 = mem[(u16)(SP_entry - 1 - 1)];                           // 090021
    if ((mem[(u16)(SP_entry - 1)] != 0) && (!((s16)mem[(u16)(SP_entry - 1)] < 0))) goto L_090031;     // 090021
    if (R3 != 0) goto L_090026;     // 090023
    if (R4 >= 0) goto L_090031;     // 090025
L_090026:
    local_3 = local_2;                                           // 09002A
    R1 = F_091DFE(local_3);                                      // 09002B
    R1 = 0xFFFF;                                                 // 090030
    R2 = 0xFFFF;                                                 // 090030
    return;                                                     // 090030
L_090031:
    R3 = arg_3;                                                  // 090036
    R4 = local_2;                                                // 090036
    if (local_1 != arg_4) goto L_090039;     // 090036
    if (R4 == R3) goto L_090044;     // 090038
L_090039:
    local_3 = g_403A;                                            // 090040
    R1 = F_091DFE(local_3);                                      // 090041
L_090044:
    R1 = local_2;                                                // 090047
    R2 = local_1;                                                // 090047
    return;                                                     // 090047
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090075(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090075
    t1 = mem[(u16)(SP_entry - 1 + 4)] & 0x8000;                  // 09007C
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 4)] & 0x8000; // 09007C
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 09007F
    R3 = t1;                                                     // 09007F
    if (!((s16)mem[(u16)(SP_entry - 1 + 4)] < 0)) goto L_090082;     // 09007F
    arg_0 = (u16)~R1 + 1;                                        // 090081
L_090082:
    R2 = arg_1;                                                  // 090084
    if (!((s16)arg_1 < 0)) goto L_090087;     // 090084
    arg_1 = (u16)~R2 + 1;                                        // 090086
L_090087:
    R2 = arg_1;                                                  // 090089
    if (arg_1 != 0) goto L_090094;     // 090089
    if (!((s16)R3 < 0)) goto L_090090;     // 09008B
    R1 = 0x8000;                                                 // 09008E
    goto L_0900E7;                                         // 09008E
L_090090:
    R1 = 0x7FFF;                                                 // 090092
    goto L_0900E7;                                         // 090092
L_090094:
    local_4 = arg_0;                                             // 090095
    R1 = F_091F4F(local_4);                                      // 090096
    local_1 = R1;                                                // 090098
    mem[(u16)(SP_entry + 0xFFFC - 1)] = arg_1;                   // 09009A
    R1 = F_091F4F(local_5);                                      // 09009B
    local_2 = R1;                                                // 09009D
    R1 = arg_0;                                                  // 0900A1
    if (!((s16)arg_0 < 0)) goto L_0900C1;     // 0900A1
    R2 = arg_1;                                                  // 0900A4
    if (!((s16)arg_1 < 0)) goto L_0900A9;     // 0900A4
    if (R1 < R2) goto L_0900E2;     // 0900A6
    R1 = R1 - R2;                                                // 0900A8
    goto L_0900E7;                                         // 0900A8
L_0900A9:
    t10 = arg_1;                                                 // 0900AB
    local_4 = local_2;                                           // 0900AB
    mem[(u16)(SP_entry + 0xFFFC - 1)] = t10;                     // 0900AB
    R1 = F_091F78(local_5, local_4);                             // 0900AC
    t13 = R1;                                                    // 0900B2
    cond_0900A9 = arg_0 < R1;                                    // 0900B2
    R1 = arg_0;                                                  // 0900B2
    R2 = t13;                                                    // 0900B2
    if (cond_0900A9) goto L_0900B6;     // 0900B2
    R1 = R1 - R2;                                                // 0900B5
    R4 = 1;                                                      // 0900B5
    goto L_0900B7;                                         // 0900B5
L_0900B6:
    R4 = 0;                                                      // 0900B6
L_0900B7:
    t14 = local_2;                                               // 0900B9
    R2 = R2 >> 1;                                                // 0900B9
    R3 = t14;                                                    // 0900B9
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 0900B9
    local_4 = local_2;                                           // 0900BC
    mem[(u16)(SP_entry + 0xFFFC - 1)] = R1;                      // 0900BC
    R1 = F_091F80(local_5, local_4);                             // 0900BD
    goto L_0900E3;                                         // 0900C0
L_0900C1:
    R1 = local_1;                                                // 0900C4
    R2 = local_2;                                                // 0900C4
    if (local_1 > local_2) goto L_0900E2;     // 0900C4
    local_2 = R2 - R1;                                           // 0900C6
    cond_0900C5 = (u16)(R2 - R1) >= 0;                           // 0900C8
    R2 = R2 - R1;                                                // 0900C8
    if (cond_0900C5) goto L_0900CF;     // 0900C8
    goto L_0900E7;                                         // 0900C9
L_0900CF:
    t19 = arg_1;                                                 // 0900D0
    local_4 = R2;                                                // 0900D0
    mem[(u16)(SP_entry + 0xFFFC - 1)] = t19;                     // 0900D0
    R1 = F_091F78(local_5, local_4);                             // 0900D1
    t22 = arg_0;                                                 // 0900D9
    t24 = R1;                                                    // 0900D9
    R1 = t22;                                                    // 0900D9
    t25 = R2;                                                    // 0900D9
    R2 = t24;                                                    // 0900D9
    R3 = t25 + 1;                                                // 0900D9
    R4 = 0;                                                      // 0900D9
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 0900D9
    mem[(u16)(SP_entry + 0xFFFC - 1 - 1 + 2)] = local_2 + 1;     // 0900DD
    mem[(u16)(SP_entry + 0xFFFC - 1 - 1 + 2 - 1)] = R1;          // 0900DD
    R1 = F_091F80(local_5, local_4);                             // 0900DE
    goto L_0900E3;                                         // 0900E1
L_0900E2:
    R1 = arg_0;                                                  // 0900E2
L_0900E3:
    R2 = local_3;                                                // 0900E5
    if (!((s16)local_3 < 0)) goto L_0900E7;     // 0900E5
    R1 = (u16)~R1 + 1;                                           // 0900E6
L_0900E7:
    return;                                                     // 0900E9
}

// call, 13 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0900EA(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0900EA
    F_090624();                                                  // 0900EE
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 4)]; // 0900F4
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 0900F9
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 5)]; // 0900F9
    mem[(u16)(SP_entry - 1 - 4)] = t2;                           // 0900FA
    t4 = mem[(u16)(SP_entry - 1 + 8)];                           // 0900FF
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 7)]; // 0900FF
    mem[(u16)(SP_entry - 1 - 2)] = t4;                           // 090100
    R1 = F_091414();                                             // 090101
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 090104
    mem[(u16)(SP_entry - 1)] = R2;                               // 090105
    F_090628();                                                  // 090106
    R3 = mem[(u16)(SP_entry - 1)];                               // 09010B
    R4 = mem[(u16)(SP_entry - 1 - 1)];                           // 09010B
    if ((mem[(u16)(SP_entry - 1)] != 0) && (!((s16)mem[(u16)(SP_entry - 1)] < 0))) goto L_09011B;     // 09010B
    if (R3 != 0) goto L_090110;     // 09010D
    if (R4 >= 0) goto L_09011B;     // 09010F
L_090110:
    local_3 = local_2;                                           // 090114
    R1 = F_091DFE(local_3);                                      // 090115
    R1 = 0xFFFF;                                                 // 09011A
    R2 = 0xFFFF;                                                 // 09011A
    return;                                                     // 09011A
L_09011B:
    R3 = arg_3;                                                  // 090120
    R4 = local_2;                                                // 090120
    if (local_1 != arg_4) goto L_090123;     // 090120
    if (R4 == R3) goto L_09012E;     // 090122
L_090123:
    local_3 = g_403A;                                            // 09012A
    R1 = F_091DFE(local_3);                                      // 09012B
L_09012E:
    R1 = local_2;                                                // 090131
    R2 = local_1;                                                // 090131
    return;                                                     // 090131
}

// call, 3 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_09015F(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 09015F
    t2 = g_36E5;                                                 // 090168
    mem[(u16)(SP_entry - 1 - 5)] = g_36E4;                       // 090168
    mem[(u16)(SP_entry - 1 - 4)] = t2;                           // 090169
L_09016A:
    t6 = (local_5 + (local_6 >= 0xFFFA) & 0x3F) + (local_6 == 0xFFF9) & 0x3F; // 090170
    t8 = local_6 + 7;                                            // 090170
    local_1 = mem[((local_5 + (local_6 >= 0xFFFA) & 0x3F) << 0x10) + (u16)(local_6 + 6)]; // 090170
    t15 = mem[(t6 << 0x10) + t8];                                // 090173
    local_2 = arg_0;                                             // 090173
    R3 = arg_1;                                                  // 090176
    R4 = t15;                                                    // 090176
    if (t15 >= arg_1) goto L_090179;     // 090176
    goto L_0901B9;                                         // 090177
L_090179:
    if (R4 != R3) goto L_09017F;     // 09017A
    if (local_1 < local_2) goto L_0901B9;     // 09017E
L_09017F:
    t19 = (local_5 + (local_6 >= 0xFFFA) & 0x3F) + (local_6 == 0xFFF9) & 0x3F; // 090185
    t21 = local_6 + 7;                                           // 090185
    local_4 = mem[((local_5 + (local_6 >= 0xFFFA) & 0x3F) << 0x10) + (u16)(local_6 + 6)]; // 090185
    t28 = mem[(t19 << 0x10) + t21];                              // 090188
    local_3 = arg_2;                                             // 090188
    R3 = arg_3;                                                  // 09018B
    R4 = t28;                                                    // 09018B
    if (t28 > arg_3) goto L_0901B9;     // 09018B
    if (R4 != R3) goto L_090192;     // 09018D
    if (local_4 > local_3) goto L_0901B9;     // 090191
L_090192:
    if ((mem[((local_5 + (local_6 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(local_6 + 5)] & 0x20) == 0) goto L_0901B9;     // 09019A
    if (mem[((local_5 + (local_6 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(local_6 + 4)] != arg_4) goto L_0901B9;     // 0901A3
    if (arg_5 != 1) goto L_0901B2;     // 0901A6
    t32 = local_5;                                               // 0901AC
    local_8 = local_6;                                           // 0901AC
    local_7 = t32;                                               // 0901AD
    R1 = F_08EA57(local_8, local_7);  /* register inputs: R1 */  // 0901AE
    goto L_0901B9;                                         // 0901B1
L_0901B2:
    mem[((local_5 + (local_6 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(local_6 + 5)] = 0; // 0901B8
L_0901B9:
    t42 = mem[((local_5 & 0x3F) << 0x10) + local_6];             // 0901BE
    t44 = mem[(((local_5 & 0x3F) + (local_6 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_6 + 1)]; // 0901BE
    local_6 = mem[((local_5 & 0x3F) << 0x10) + local_6];         // 0901BE
    local_5 = t44;                                               // 0901BF
    R1 = g_36E5;                                                 // 0901C8
    R3 = g_36E4;                                                 // 0901C8
    R4 = t42;                                                    // 0901C8
    if (local_5 == g_36E5) goto L_0901CB;     // 0901C8
    goto L_09016A;                                         // 0901C9
L_0901CB:
    if (R4 == R3) goto L_0901CF;     // 0901CC
    goto L_09016A;                                         // 0901CD
L_0901CF:
    R1 = 0;                                                      // 0901D1
    return;                                                     // 0901D1
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0901D2(void)
{
    frame_0 = BP;                                                // 0901D2
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 0901DA
    R1 = F_091B7C(local_4);                                      // 0901DB
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0901DE
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0901DF
    mem[(u16)(SP_entry - 1)] = R1;                               // 0901E0
    if (R2 != 0) goto L_0901E9;     // 0901E2
    if (local_1 != 0) goto L_0901E9;     // 0901E5
    R1 = 0xFFFA;                                                 // 0901E8
    return;                                                     // 0901E8
L_0901E9:
    if (mem[((local_2 & 0x3F) << 0x10) + local_3] != 0) goto L_0901F2;     // 0901EE
    R1 = 0xFFFA;                                                 // 0901F1
    return;                                                     // 0901F1
L_0901F2:
    if ((mem[((local_2 + (local_3 >= 0xFFDB) & 0x3F) << 0x10) + (u16)(local_3 + 0x25)] & 1) == 0) goto L_090209;     // 0901FA
    mem[((local_2 + (local_3 >= 0xFFDB) & 0x3F) << 0x10) + (u16)(local_3 + 0x25)] = mem[((local_2 + (local_3 >= 0xFFDB) & 0x3F) << 0x10) + (u16)(local_3 + 0x25)] & 0xFFFE; // 090208
L_090209:
    if ((mem[((local_2 + (local_3 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_3 + 2)] & 1) == 0) goto L_09022B;     // 090211
    if ((mem[((local_2 + (local_3 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_3 + 2)] & 4) != 0) goto L_09022B;     // 09021A
    R1 = F_091804();                                             // 09021B
    mem[((local_2 + (local_3 >= 0xFFEB) & 0x3F) << 0x10) + (u16)(local_3 + 0x15)] = R1; // 090222
    R1 = F_0916F0();                                             // 090223
    mem[((local_2 + (local_3 >= 0xFFEA) & 0x3F) << 0x10) + (u16)(local_3 + 0x16)] = R1; // 09022A
L_09022B:
    mem[((local_2 + (local_3 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_3 + 2)] = mem[((local_2 + (local_3 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(local_3 + 2)] | 2; // 090237
    t36 = local_2;                                               // 09023D
    local_5 = local_3;                                           // 09023D
    local_4 = t36;                                               // 09023E
    R1 = F_0904E0(local_5, local_4);                             // 09023F
    R1 = 0;                                                      // 090243
    return;                                                     // 090243
}

// call, 11 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090244(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 090244
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 09024D
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 09024D
    mem[(u16)(SP_entry - 1 - 3)] = t1;                           // 09024E
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 6)]; // 090252
    R1 = F_08DEEB(local_5);                                      // 090253
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 090256
    mem[(u16)(SP_entry - 1)] = R2;                               // 090257
    cond_090244 = (mem[((R2 + (R1 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(R1 + 5)] & 1) != 0; // 09025E
    R1 = R1 + 5;                                                 // 09025E
    if (cond_090244) goto L_090263;     // 09025E
    R1 = local_2;                                                // 090262
    R2 = local_1;                                                // 090262
    return;                                                     // 090262
L_090263:
    t5 = local_1;                                                // 090268
    local_4 = local_2;                                           // 090268
    local_3 = t5;                                                // 090269
    R1 = F_08EA57(local_4, local_3);  /* register inputs: R1 */  // 09026A
    if (R1 != 0) goto L_090273;     // 09026E
    R1 = 0;                                                      // 090272
    R2 = 0;                                                      // 090272
    return;                                                     // 090272
L_090273:
    if (arg_3 != 0) goto L_09029A;     // 090275
    local_9 = arg_2;                                             // 09027A
    t9 = arg_1;                                                  // 09027F
    local_8 = arg_0;                                             // 09027F
    local_7 = t9;                                                // 090280
    t11 = local_1 + (local_2 >= 0xFFF4);                         // 090287
    local_6 = local_2 + 0xC;                                     // 090287
    local_5 = t11;                                               // 090288
    local_4 = 1;                                                 // 09028C
    local_3 = 2;                                                 // 090290
    R1 = F_08EE9A(local_9, local_8, local_7, local_6, local_5, local_4);  /* register inputs: R1 */ // 090291
    if (R1 == 0) goto L_09029A;     // 090295
    R1 = 0;                                                      // 090299
    R2 = 0;                                                      // 090299
    return;                                                     // 090299
L_09029A:
    mem[((local_1 + (local_2 >= 0xFFFB) & 0x3F) << 0x10) + (u16)(local_2 + 5)] = 0x28; // 0902A0
    mem[((local_1 + (local_2 >= 0xFFFC) & 0x3F) << 0x10) + (u16)(local_2 + 4)] = arg_2; // 0902A7
    t29 = local_1 + (local_2 >= 0xFFFA) & 0x3F;                  // 0902AF
    t32 = arg_1;                                                 // 0902AF
    t34 = local_2 + 6;                                           // 0902AF
    mem[((local_1 + (local_2 >= 0xFFFA) & 0x3F) << 0x10) + (u16)(local_2 + 6)] = arg_0; // 0902AF
    mem[((t29 + (t34 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t34 + 1)] = t32; // 0902B0
    R1 = local_2;                                                // 0902B4
    R2 = local_1;                                                // 0902B4
    return;                                                     // 0902B4
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0902B5(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0902B5
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0902BA
    mem[(u16)(SP_entry - 1)] = 0;                                // 0902BB
L_0902BC:
    if ((s16)local_1 > (s16)0xA) goto L_0902D7;     // 0902BE
    local_2 = mem[(((u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + arg_0)] + (((s16)local_2 >> 1) & 0x7F | (local_2 & 1) << 4 << 3); // 0902D2
    local_1 = local_1 + 1;                                       // 0902D5
    goto L_0902BC;                                         // 0902D6
L_0902D7:
    R1 = local_2 & 0xFF;                                         // 0902DB
    return;                                                     // 0902DB
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0902DC(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0902DC
    if (mem[((mem[(u16)(SP_entry - 1 + 7)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 6)]] != 5) goto L_0902F1;     // 0902E5
    t1 = arg_0;                                                  // 0902EB
    t2 = arg_1;                                                  // 0902EB
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = 0xE5;                // 0902EB
    arg_0 = t1 + 1;                                              // 0902EE
    arg_1 = t2 + (t1 >= 0xFFFF);                                 // 0902EF
    goto L_0902FD;                                         // 0902F0
L_0902F1:
    t7 = arg_0;                                                  // 0902F8
    t8 = arg_1;                                                  // 0902F8
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = mem[((arg_3 & 0x3F) << 0x10) + arg_2]; // 0902F8
    arg_0 = t7 + 1;                                              // 0902FB
    arg_1 = t8 + (t7 >= 0xFFFF);                                 // 0902FC
L_0902FD:
    t14 = arg_3 + (arg_2 >= 0xFFFF);                             // 090301
    arg_2 = arg_2 + 1;                                           // 090301
    arg_3 = t14;                                                 // 090302
    local_1 = 1;                                                 // 090304
L_090305:
    if ((s16)local_1 > (s16)0xA) goto L_09031E;     // 090307
    t19 = arg_3 + (arg_2 >= 0xFFFF);                             // 09030E
    t21 = arg_2;                                                 // 09030E
    t22 = arg_3;                                                 // 09030E
    arg_2 = arg_2 + 1;                                           // 09030E
    arg_3 = t19;                                                 // 09030F
    t27 = arg_0;                                                 // 090315
    t28 = arg_1;                                                 // 090315
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = mem[((t22 & 0x3F) << 0x10) + t21]; // 090315
    arg_0 = t27 + 1;                                             // 090318
    arg_1 = t28 + (t27 >= 0xFFFF);                               // 090319
    local_1 = local_1 + 1;                                       // 09031C
    goto L_090305;                                         // 09031D
L_09031E:
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = 0;                   // 090322
    R1 = 0;                                                      // 090325
    R2 = 0;                                                      // 090325
    return;                                                     // 090325
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R4
void F_090326(u16 arg_0)
{
    frame_0 = BP;                                                // 090326
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x60) goto L_090334;     // 09032C
    if ((s16)arg_0 > (s16)0x7A) goto L_090334;     // 090330
    R1 = arg_0 - 0x20;                                           // 090333
    return;                                                     // 090333
L_090334:
    R1 = arg_0;                                                  // 090335
    return;                                                     // 090335
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R4
void F_090336(u16 arg_0)
{
    frame_0 = BP;                                                // 090336
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] <= (s16)0x40) goto L_090344;     // 09033C
    if ((s16)arg_0 > (s16)0x5A) goto L_090344;     // 090340
    R1 = arg_0 + 0x20;                                           // 090343
    return;                                                     // 090343
L_090344:
    R1 = arg_0;                                                  // 090345
    return;                                                     // 090345
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090396(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090396
    t1 = (mem[(u16)(SP_entry - 1 + 4)] ^ mem[(u16)(SP_entry - 1 + 5)]) & 0x8000; // 09039E
    mem[(u16)(SP_entry - 1 - 2)] = (mem[(u16)(SP_entry - 1 + 4)] ^ mem[(u16)(SP_entry - 1 + 5)]) & 0x8000; // 09039E
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 0903A1
    R3 = t1;                                                     // 0903A1
    if (!((s16)mem[(u16)(SP_entry - 1 + 4)] < 0)) goto L_0903A4;     // 0903A1
    arg_0 = (u16)~R1 + 1;                                        // 0903A3
L_0903A4:
    R2 = arg_1;                                                  // 0903A6
    if (!((s16)arg_1 < 0)) goto L_0903A9;     // 0903A6
    arg_1 = (u16)~R2 + 1;                                        // 0903A8
L_0903A9:
    R2 = arg_1;                                                  // 0903AB
    if (arg_1 != 0) goto L_0903B6;     // 0903AB
    if (!((s16)R3 < 0)) goto L_0903B2;     // 0903AD
    R1 = 0x8000;                                                 // 0903B0
    goto L_090402;                                         // 0903B0
L_0903B2:
    R1 = 0x7FFF;                                                 // 0903B4
    goto L_090402;                                         // 0903B4
L_0903B6:
    local_4 = arg_0;                                             // 0903B7
    R1 = F_091F4F(local_4);                                      // 0903B8
    local_1 = R1;                                                // 0903BA
    mem[(u16)(SP_entry + 0xFFFC - 1)] = arg_1;                   // 0903BC
    R1 = F_091F4F(local_5);                                      // 0903BD
    local_2 = R1;                                                // 0903BF
    R1 = arg_0;                                                  // 0903C3
    if (!((s16)arg_0 < 0)) goto L_0903DF;     // 0903C3
    R2 = arg_1;                                                  // 0903C6
    if (!((s16)arg_1 < 0)) goto L_0903CB;     // 0903C6
    if (R1 < R2) goto L_0903FA;     // 0903C8
    R1 = 1;                                                      // 0903CA
    goto L_090402;                                         // 0903CA
L_0903CB:
    t10 = arg_1;                                                 // 0903CD
    local_4 = local_2;                                           // 0903CD
    mem[(u16)(SP_entry + 0xFFFC - 1)] = t10;                     // 0903CD
    R1 = F_091F78(local_5, local_4);                             // 0903CE
    t13 = R1;                                                    // 0903D4
    cond_0903CB = arg_0 < R1;                                    // 0903D4
    R1 = arg_0;                                                  // 0903D4
    R2 = t13;                                                    // 0903D4
    if (cond_0903CB) goto L_0903D8;     // 0903D4
    R1 = R1 - R2;                                                // 0903D7
    R4 = 1;                                                      // 0903D7
    goto L_0903D9;                                         // 0903D7
L_0903D8:
    R4 = 0;                                                      // 0903D8
L_0903D9:
    t14 = local_2;                                               // 0903DB
    R2 = R2 >> 1;                                                // 0903DB
    R3 = t14;                                                    // 0903DB
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 0903DB
    R1 = R4;                                                     // 0903DE
    goto L_0903FE;                                         // 0903DE
L_0903DF:
    R1 = local_1;                                                // 0903E2
    R2 = local_2;                                                // 0903E2
    if (local_1 > local_2) goto L_0903FA;     // 0903E2
    cond_0903E3 = (u16)(R2 - R1) >= 0;                           // 0903E5
    R2 = R2 - R1;                                                // 0903E5
    if (cond_0903E3) goto L_0903EC;     // 0903E5
    goto L_090402;                                         // 0903E6
L_0903EC:
    t16 = arg_1;                                                 // 0903ED
    local_4 = R2;                                                // 0903ED
    mem[(u16)(SP_entry + 0xFFFC - 1)] = t16;                     // 0903ED
    R1 = F_091F78(local_5, local_4);                             // 0903EE
    t19 = arg_0;                                                 // 0903F6
    t21 = R1;                                                    // 0903F6
    R1 = t19;                                                    // 0903F6
    t22 = R2;                                                    // 0903F6
    R2 = t21;                                                    // 0903F6
    R3 = t22 + 1;                                                // 0903F6
    R4 = 0;                                                      // 0903F6
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 0903F6
    R1 = R4;                                                     // 0903F9
    goto L_0903FE;                                         // 0903F9
L_0903FA:
    R1 = 0;                                                      // 0903FD
    return;                                                     // 0903FD
L_0903FE:
    R2 = local_3;                                                // 090400
    if (!((s16)local_3 < 0)) goto L_090402;     // 090400
    R1 = (u16)~R1 + 1;                                           // 090401
L_090402:
    return;                                                     // 090404
}

// call, 6 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090405(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090405
    if (mem[((mem[(u16)(SP_entry - 1 + 7)] + (mem[(u16)(SP_entry - 1 + 6)] >= 0xFFF5) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 6)] + 0xB)] != 0) goto L_09041B;     // 090410
    t1 = (arg_3 + (arg_2 >= 0xFFEA) & 0x3F) + (arg_2 == 0xFFE9) & 0x3F; // 090417
    t3 = arg_2 + 0x17;                                           // 090417
    local_2 = mem[((arg_3 + (arg_2 >= 0xFFEA) & 0x3F) << 0x10) + (u16)(arg_2 + 0x16)]; // 090417
    local_1 = mem[(t1 << 0x10) + t3];                            // 090419
    goto L_090424;                                         // 09041A
L_09041B:
    t13 = (arg_3 + (arg_2 >= 0xFFF8) & 0x3F) + (arg_2 == 0xFFF7) & 0x3F; // 090421
    t15 = arg_2 + 9;                                             // 090421
    local_2 = mem[((arg_3 + (arg_2 >= 0xFFF8) & 0x3F) << 0x10) + (u16)(arg_2 + 8)]; // 090421
    local_1 = mem[(t13 << 0x10) + t15];                          // 090423
L_090424:
    local_4 = local_2;                                           // 090425
    local_3 = local_1;                                           // 090427
    t30 = ((arg_3 + (arg_2 >= 0xFFFD) >> 16) & 1);               // 090433
    t31 = arg_3 + (arg_2 >= 0xFFFD) & 0x3F;                      // 090433
    t32 = (((u16)(arg_0 - 2) >> 15) & 1);                        // 090433
    t33 = arg_0 - 2;                                             // 090433
    t34 = mem[((arg_3 + (arg_2 >= 0xFFFD) & 0x3F) << 0x10) + (u16)(arg_2 + 3)]; // 090433
    t35 = arg_0 - 2;                                             // 090433
    t36 = arg_1 + 0xFFFF + (arg_0 >= 2);                         // 090433
    t37 = (s16)arg_3 + (arg_2 >= 0xFFFD) < 0;                    // 090433
    t38 = arg_0 == 2;                                            // 090433
    R1 = t33;                                                    // 090433
    R2 = t34;                                                    // 090433
    R3 = t35;                                                    // 090433
    R4 = t36;                                                    // 090433
    flag_N = t32;                                                // 090433
    flag_Z = t38;                                                // 090433
    flag_S = t37;                                                // 090433
    flag_C = t30;                                                // 090433
    DS = t31;                                                    // 090433
    R4 = lsft_lsl(R4, R2);  /* exact: 090433 */                  // 090433
    R3 = lsft_lslor(R3, R2);  /* exact: 090434 */                // 090434
    R1 = R3 + local_2;                                           // 09043C
    R2 = R4 + local_1 + (((R3 + local_2 >> 16) & 1));            // 09043C
    return;                                                     // 09043C
}

// call, 27 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0904E0(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0904E0
    R3 = mem[(u16)(SP_entry - 1 + 4)];                           // 0904E7
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_0904EA;     // 0904E7
    if (R3 == 0) goto L_0904F3;     // 0904E9
L_0904EA:
    if ((mem[((arg_1 + (arg_0 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] & 2) != 0) goto L_0904F5;     // 0904F2
L_0904F3:
    return;                                                     // 0904F4
L_0904F5:
    if (mem[((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] >= 0xFFDF) & 0x3F) << 0x10) + (u16)(mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] + 0x21)] != 0) goto L_090504;     // 090501
    return;                                                     // 090503
L_090504:
    if ((mem[((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] >= 0xFFE0) & 0x3F) << 0x10) + (u16)(mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] + 0x20)] & 1) == 0) goto L_090521;     // 090511
    t4 = mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)]; // 09051C
    local_3 = mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)]; // 09051C
    local_2 = t4;                                                // 09051D
    R1 = F_08FC97(local_3, local_2);                             // 09051E
L_090521:
    t7 = arg_1;                                                  // 090526
    local_3 = arg_0;                                             // 090526
    local_2 = t7;                                                // 090527
    R1 = F_091E92();                                             // 090528
    local_1 = R1;                                                // 09052B
    if (R1 != 1) goto L_09053E;     // 09052D
    local_2 = mem[((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] & 0x3F) << 0x10) + mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)]]; // 09053A
    R1 = F_08EF44();  /* register inputs: R1 */                  // 09053B
L_09053E:
    t13 = arg_1;                                                 // 090543
    local_3 = arg_0;                                             // 090543
    local_2 = t13;                                               // 090544
    F_090D94(local_3, local_2);                                  // 090545
    return;                                                     // 090548
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090549(u16 arg_0)
{
    frame_0 = BP;                                                // 090549
    if (mem[(u16)(SP_entry - 1 + 4)] <= 2) goto L_090554;     // 09054F
    R1 = 0;                                                      // 090553
    R2 = 0;                                                      // 090553
    return;                                                     // 090553
L_090554:
    cond_090554 = mem[((((SB << 4 | arg_0 >> 0xC) & 0xF) >> 3) + ((u16)(arg_0 << 1) >= 0xBA66) + ((u16)(arg_0 << 1) == 0xBA65) << 0x10) + (u16)((u16)(arg_0 << 1) + 0x459B)] != 0; // 090562
    R3 = mem[((((SB << 4 | arg_0 >> 0xC) & 0xF) >> 3) + ((u16)(arg_0 << 1) >= 0xBA66) << 0x10) + (u16)((u16)(arg_0 << 1) + 0x459A)]; // 090562
    SB = ((((SB << 4 | arg_0 >> 0xC) & 0xF) << 1 & 0xF) << 1 | arg_0 >> 0xF) & 0xF; // 090562
    if (cond_090554) goto L_090565;     // 090562
    if (R3 == 0) goto L_090578;     // 090564
L_090565:
    if (mem[((mem[((((SB << 4 | arg_0 >> 0xC) & 0xF) >> 3) + ((u16)(arg_0 << 1) >= 0xBA66) + ((u16)(arg_0 << 1) == 0xBA65) << 0x10) + (u16)((u16)(arg_0 << 1) + 0x459B)] + (mem[((((SB << 4 | arg_0 >> 0xC) & 0xF) >> 3) + ((u16)(arg_0 << 1) >= 0xBA66) << 0x10) + (u16)((u16)(arg_0 << 1) + 0x459A)] >= 0xFFF8) & 0x3F) << 0x10) + (u16)(mem[((((SB << 4 | arg_0 >> 0xC) & 0xF) >> 3) + ((u16)(arg_0 << 1) >= 0xBA66) << 0x10) + (u16)((u16)(arg_0 << 1) + 0x459A)] + 8)] != 0) goto L_09057C;     // 090577
L_090578:
    R1 = 0;                                                      // 09057B
    R2 = 0;                                                      // 09057B
    return;                                                     // 09057B
L_09057C:
    local_2 = 0x38E7;                                            // 09057E
    local_1 = 0;                                                 // 090580
    t2 = arg_0;                                                  // 090583
    local_6 = 0;                                                 // 090583
    mem[(u16)(SP_entry + 0xFFFA - 1)] = t2;                      // 090583
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1)] = 0;                   // 090586
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 - 1)] = 0x109;           // 090586
    R1 = F_091EFB();                                             // 090587
    t5 = R1 + local_2;                                           // 09058E
    t6 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));            // 09058E
    local_5 = R1 + local_2;                                      // 09058E
    local_4 = t6;                                                // 09058F
    t12 = mem[((t6 + (t5 >= 0xFEFC) & 0x3F) << 0x10) + (u16)(t5 + 0x104)]; // 090595
    local_3 = mem[((t6 + (t5 >= 0xFEFC) & 0x3F) << 0x10) + (u16)(t5 + 0x104)]; // 090595
    if ((t12 & 0xC000) != 0) goto L_09059E;     // 090599
    R1 = 0;                                                      // 09059D
    R2 = 0;                                                      // 09059D
    return;                                                     // 09059D
L_09059E:
    R3 = mem[((local_4 + (local_5 >= 0xFEFB) & 0x3F) << 0x10) + (u16)(local_5 + 0x105)]; // 0905A7
    if (mem[(((local_4 + (local_5 >= 0xFEFB) & 0x3F) + (local_5 == 0xFEFA) & 0x3F) << 0x10) + (u16)(local_5 + 0x106)] != 0) goto L_0905AE;     // 0905A7
    if (R3 != 0) goto L_0905AE;     // 0905A9
    R1 = 0;                                                      // 0905AD
    R2 = 0;                                                      // 0905AD
    return;                                                     // 0905AD
L_0905AE:
    R1 = local_5;                                                // 0905B1
    R2 = local_4;                                                // 0905B1
    return;                                                     // 0905B1
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_0905B2(void)
{
    frame_0 = BP;                                                // 0905B2
    mem[(u16)(SP_entry - 1)] = 2;                                // 0905B9
    F_062CBE();                                                  // 0905BA
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0905BD
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0905BD
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0905BE(void)
{
    frame_0 = BP;                                                // 0905BE
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0905C1
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0905C1
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090612(void)
{
    frame_0 = BP;                                                // 090612
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090615
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090615
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090616(void)
{
    frame_0 = BP;                                                // 090616
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090619
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090619
}

// prologue, 1 caller(s); register inputs: -; may write: R1
void F_09061A(void)
{
    frame_0 = BP;                                                // 09061A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09061E
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09061E
}

// prologue, 0 caller(s); register inputs: -; may write: R1
void F_09061F(void)
{
    frame_0 = BP;                                                // 09061F
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090623
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090623
}

// prologue, 13 caller(s); register inputs: -; may write: -
void F_090624(void)
{
    frame_0 = BP;                                                // 090624
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090627
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090627
}

// prologue, 20 caller(s); register inputs: -; may write: -
void F_090628(void)
{
    frame_0 = BP;                                                // 090628
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09062B
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09062B
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_09062C(void)
{
    frame_0 = BP;                                                // 09062C
    if (g_4384 != 0x5566) goto L_090639;     // 090635
    R1 = 0;                                                      // 090638
    R2 = 0;                                                      // 090638
    return;                                                     // 090638
L_090639:
    g_4384 = 0x5566;                                             // 09063E
    R1 = 0x4385;                                                 // 090642
    R2 = 0;                                                      // 090642
    return;                                                     // 090642
}

// prologue, 2 caller(s); register inputs: -; may write: R3 R4
void F_090643(void)
{
    frame_0 = BP;                                                // 090643
    g_4384 = 0;                                                  // 09064A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09064B
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09064B
}

// prologue, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_09064C(void)
{
    frame_0 = BP;                                                // 09064C
    mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] = 0x7D4; // 090654
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)] = 8; // 09065B
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] = 0x17; // 090662
    t19 = mem[(u16)(SP_entry - 1 + 2)];                          // 090663
    goto *(((t19 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090663
}

// prologue, 2 caller(s); register inputs: -; may write: R2 R3 R4
void F_090664(void)
{
    frame_0 = BP;                                                // 090664
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] = 0x10; // 09066D
    mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] = 0x36; // 090672
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)] = 0x25; // 090679
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)] = 0; // 090680
    t26 = mem[(u16)(SP_entry - 1 + 2)];                          // 090681
    goto *(((t26 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090681
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090682(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090682
    F_090624();                                                  // 090686
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 09068D
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 4)]; // 09068D
    mem[(u16)(SP_entry - 1 - 3)] = t1;                           // 09068E
    R1 = F_087FF9();                                             // 09068F
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 090692
    mem[(u16)(SP_entry - 1 + 5)] = R2;                           // 090693
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 090694
    if (R2 != 0) goto L_09069F;     // 090696
    if (local_2 != 0) goto L_09069F;     // 090699
    F_090628();                                                  // 09069A
    R1 = 0xFFFF;                                                 // 09069E
    return;                                                     // 09069E
L_09069F:
    t4 = arg_3;                                                  // 0906A4
    local_5 = arg_2;                                             // 0906A4
    local_4 = t4;                                                // 0906A5
    R1 = F_087FF9();                                             // 0906A6
    arg_2 = R1;                                                  // 0906A9
    arg_3 = R2;                                                  // 0906AA
    local_1 = R1;                                                // 0906AB
    if (R2 != 0) goto L_0906B6;     // 0906AD
    if (local_1 != 0) goto L_0906B6;     // 0906B0
    F_090628();                                                  // 0906B1
    R1 = 0xFFFF;                                                 // 0906B5
    return;                                                     // 0906B5
L_0906B6:
    t7 = arg_1;                                                  // 0906BB
    local_7 = arg_0;                                             // 0906BB
    local_6 = t7;                                                // 0906BC
    t9 = arg_3;                                                  // 0906C1
    local_5 = arg_2;                                             // 0906C1
    local_4 = t9;                                                // 0906C2
    R1 = F_05FD26(local_7, local_6, local_5, local_4);           // 0906C3
    local_3 = R1;                                                // 0906C6
    t10 = arg_0;                                                 // 0906CB
    t11 = arg_1;                                                 // 0906CB
    local_5 = arg_0;                                             // 0906CB
    local_4 = t11;                                               // 0906CC
    R2 = t10;                                                    // 0906CD
    F_087FFF();  /* register inputs: R1 R2 */                    // 0906CD
    t12 = arg_2;                                                 // 0906D3
    t13 = arg_3;                                                 // 0906D3
    local_5 = arg_2;                                             // 0906D3
    local_4 = t13;                                               // 0906D4
    R2 = t12;                                                    // 0906D5
    F_087FFF();  /* register inputs: R1 R2 */                    // 0906D5
    F_090628();                                                  // 0906D8
    if (local_3 == 0) goto L_0906E7;     // 0906DC
    local_4 = local_3;                                           // 0906E1
    R1 = F_091DFE(local_4);                                      // 0906E2
    R1 = 0xFFFF;                                                 // 0906E6
    return;                                                     // 0906E6
L_0906E7:
    R1 = 0;                                                      // 0906E9
    return;                                                     // 0906E9
}

// call, 1 caller(s); register inputs: -; may write: R2 R3 R4
void F_0906EA(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7)
{
    frame_0 = BP;                                                // 0906EA
    mem[(u16)(SP_entry - 1)] = 0;                                // 0906EF
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0906F0
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 0906F1
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0906F2
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 0906F3
    mem[(u16)(SP_entry - 1 - 4)] = 1;                            // 0906F5
    R1 = 1;                                                      // 0906F5
L_0906F6:
    if (R1 == 0) goto L_090701;     // 0906F7
    R1 = arg_3 + (u16)~arg_7 + (((arg_2 + (u16)~arg_6 + (((arg_1 + (u16)~arg_5 + (arg_0 >= arg_4) >> 16) & 1)) >> 16) & 1)); // 090700
    R2 = arg_2 + (u16)~arg_6 + (((arg_1 + (u16)~arg_5 + (arg_0 >= arg_4) >> 16) & 1)); // 090700
    R3 = arg_1 + (u16)~arg_5 + (arg_0 >= arg_4);                 // 090700
    R4 = arg_0 - arg_4;                                          // 090700
    goto L_090709;                                         // 090700
L_090701:
    R1 = arg_3 + arg_7 + (((arg_2 + arg_6 + (((arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1)) >> 16) & 1)) >> 16) & 1)); // 090708
    R2 = arg_2 + arg_6 + (((arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1)) >> 16) & 1)); // 090708
    R3 = arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1));          // 090708
    R4 = arg_0 + arg_4;                                          // 090708
L_090709:
    local_8 = R1;                                                // 090709
    if ((s16)R1 < 0) goto L_09070F;     // 09070B
    local_5 = 1;                                                 // 09070D
    goto L_090711;                                         // 09070E
L_09070F:
    local_5 = 0;                                                 // 090710
L_090711:
    t2 = local_8 + local_8 + (((R2 + R2 + (((R3 + R3 + (((R4 + R4 >> 16) & 1)) >> 16) & 1)) >> 16) & 1)); // 090716
    arg_0 = R4 + R4;                                             // 090716
    arg_1 = R3 + R3 + (((R4 + R4 >> 16) & 1));                   // 090717
    arg_2 = R2 + R2 + (((R3 + R3 + (((R4 + R4 >> 16) & 1)) >> 16) & 1)); // 090718
    arg_3 = t2;                                                  // 090719
    t8 = local_2 + local_2 + (((local_3 + local_3 + (((local_4 + local_4 >> 16) & 1)) >> 16) & 1)); // 090723
    t9 = local_3 + local_3 + (((local_4 + local_4 >> 16) & 1));  // 090723
    t10 = (u16)(local_4 + local_4) | local_5;                    // 090723
    local_1 = local_1 + local_1 + (((local_2 + local_2 + (((local_3 + local_3 + (((local_4 + local_4 >> 16) & 1)) >> 16) & 1)) >> 16) & 1)); // 090723
    local_2 = t8;                                                // 090724
    local_3 = t9;                                                // 090725
    local_4 = t10;                                               // 090726
    t15 = local_6 + 1;                                           // 090729
    local_6 = local_6 + 1;                                       // 090729
    R3 = t9;                                                     // 09072B
    if (t15 > 0x37) goto L_09072F;     // 09072B
    R1 = local_5;                                                // 09072D
    goto L_0906F6;                                         // 09072D
L_09072F:
    R4 = arg_3;                                                  // 090731
    if (!((s16)arg_3 < 0)) goto L_09073D;     // 090731
    R3 = arg_2 + arg_6 + (((arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1)) >> 16) & 1)) + arg_6 + ((((u16)(arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1))) + arg_5 + ((((u16)(arg_0 + arg_4) + arg_4 >> 16) & 1)) >> 16) & 1)); // 09073C
    R4 = R4 + arg_7 + (((arg_2 + arg_6 + (((arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1)) >> 16) & 1)) >> 16) & 1)) + arg_7 + ((((u16)(arg_2 + arg_6 + (((arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1)) >> 16) & 1))) + arg_6 + ((((u16)(arg_1 + arg_5 + (((arg_0 + arg_4 >> 16) & 1))) + arg_5 + ((((u16)(arg_0 + arg_4) + arg_4 >> 16) & 1)) >> 16) & 1)) >> 16) & 1)); // 09073C
L_09073D:
    if (R4 != 0) goto L_090741;     // 09073E
    if (R3 == 0) goto L_090749;     // 090740
L_090741:
    R1 = local_4 | 1;                                            // 090748
    R2 = local_3;                                                // 090748
    return;                                                     // 090748
L_090749:
    R1 = local_4;                                                // 09074F
    R2 = local_3;                                                // 09074F
    return;                                                     // 09074F
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090750(void)
{
    frame_0 = BP;                                                // 090750
    mem[(u16)(SP_entry - 1 - 9)] = 0;                            // 090755
L_090756:
    if (local_10 <= 7) goto L_09075B;     // 090758
    goto L_0907B1;                                         // 090759
L_09075B:
    local_1 = 0x36E6;                                            // 09075D
    local_2 = 0;                                                 // 09075F
    t0 = local_10;                                               // 090762
    local_11 = 0;                                                // 090762
    mem[(u16)(SP_entry + 0xFFF5 - 1)] = t0;                      // 090762
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1)] = 0;                   // 090764
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1)] = 0x33;            // 090764
    R1 = F_091EFB();                                             // 090765
    if (mem[((R2 + local_2 + (((R1 + local_1 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_1)] != 0) goto L_0907AC;     // 09076F
    local_9 = 0x36E6;                                            // 090772
    local_8 = 0;                                                 // 090774
    t1 = local_10;                                               // 090777
    local_11 = 0;                                                // 090777
    mem[(u16)(SP_entry + 0xFFF5 - 1)] = t1;                      // 090777
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1)] = 0;                   // 090779
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1)] = 0x33;            // 090779
    R1 = F_091EFB();                                             // 09077A
    local_5 = mem[((R2 + local_8 + (((R1 + local_9 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_9)] + 1; // 090784
    local_4 = 0x36E6;                                            // 090787
    local_3 = 0;                                                 // 090789
    t12 = local_10;                                              // 09078C
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4)] = 0;       // 09078C
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1)] = t12; // 09078C
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 09078E
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x33; // 09078E
    R1 = F_091EFB();                                             // 09078F
    mem[((R2 + local_3 + (((R1 + local_4 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(R1 + local_4)] = local_5; // 090798
    local_6 = 0x36E6;                                            // 09079B
    local_7 = 0;                                                 // 09079D
    t22 = local_10;                                              // 0907A0
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4)] = 0; // 0907A0
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1)] = t22; // 0907A0
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1)] = 0; // 0907A2
    mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1)] = 0x33; // 0907A2
    R1 = F_091EFB();                                             // 0907A3
    t23 = mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x10)]; // 0907AB
    goto *(((t23 & 0x3F) << 0x10) + mem[(u16)(SP_entry + 0xFFF5 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 4 - 1 - 1 - 1 - 1 + 0x11)]);  /* computed jump */ // 0907AB
L_0907AC:
    local_10 = local_10 + 1;                                     // 0907AE
    goto L_090756;                                         // 0907AF
L_0907B1:
    R1 = 0;                                                      // 0907B4
    R2 = 0;                                                      // 0907B4
    return;                                                     // 0907B4
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_0907B5(void)
{
    frame_0 = BP;                                                // 0907B5
    mem[(u16)(SP_entry - 1)] = 3;                                // 0907BC
    F_062CBE();                                                  // 0907BD
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0907C0
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0907C0
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090811(void)
{
    frame_0 = BP;                                                // 090811
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090814
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090814
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090815(void)
{
    frame_0 = BP;                                                // 090815
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090818
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090818
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_090819(void)
{
    frame_0 = BP;                                                // 090819
    mem[(u16)(SP_entry - 1)] = 5;                                // 090820
    F_062CBE();                                                  // 090821
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090824
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090824
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090875(void)
{
    frame_0 = BP;                                                // 090875
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090878
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090878
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_090879(void)
{
    frame_0 = BP;                                                // 090879
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09087C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09087C
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_09087D(void)
{
    frame_0 = BP;                                                // 09087D
    mem[(u16)(SP_entry - 1)] = 4;                                // 090884
    F_062CBE();                                                  // 090885
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 090888
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090888
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0908D9(void)
{
    frame_0 = BP;                                                // 0908D9
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0908DC
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0908DC
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0908DD(void)
{
    frame_0 = BP;                                                // 0908DD
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0908E0
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0908E0
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0908E1(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0908E1
L_0908E5:
    if ((mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0x80) != 0) goto L_090908;     // 0908EC
    t2 = arg_0;                                                  // 0908F3
    t3 = arg_1;                                                  // 0908F3
    t4 = arg_1 + (arg_0 >= 0xFFFF);                              // 0908F3
    arg_0 = arg_0 + 1;                                           // 0908F3
    arg_1 = t4;                                                  // 0908F4
    t11 = arg_2;                                                 // 0908FA
    t12 = arg_3;                                                 // 0908FA
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = mem[((t3 & 0x3F) << 0x10) + t2]; // 0908FA
    arg_2 = t11 + 1;                                             // 0908FF
    arg_3 = t12 + (t11 >= 0xFFFF);                               // 090900
    if (mem[((t12 & 0x3F) << 0x10) + t11] != 0) goto L_0908E5;     // 090904
    R1 = 0;                                                      // 090907
    return;                                                     // 090907
L_090908:
    t17 = arg_1;                                                 // 09090D
    local_7 = arg_0;                                             // 09090D
    local_6 = t17;                                               // 09090E
    local_5 = SP_entry - 3;                                      // 090914
    local_4 = 0;                                                 // 090915
    R1 = F_08C99A(local_7, local_6, local_5, local_4);           // 090916
    local_1 = R1;                                                // 090919
    if (!((s16)R1 < 0)) goto L_090920;     // 09091B
    R1 = 0xFEFF;                                                 // 09091F
    return;                                                     // 09091F
L_090920:
    t22 = (u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)); // 090927
    t24 = ((s16)local_1 >> 0xC) & 0xF | (((s16)local_1 >> 8) & 0xF | (((s16)local_1 >> 4) & 0xF | ((local_1 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 090927
    arg_0 = local_1 + arg_0;                                     // 090927
    arg_1 = t22;                                                 // 090928
    t27 = local_2;                                               // 09092E
    local_7 = local_3;                                           // 09092E
    local_6 = t27;                                               // 09092F
    t29 = arg_3;                                                 // 090934
    local_5 = arg_2;                                             // 090934
    local_4 = t29;                                               // 090935
    SB = t24;                                                    // 090936
    R1 = F_0915CB(local_7, local_6, local_5, local_4);           // 090936
    t33 = (u16)(((s16)R1 >> 0xF)) + arg_3 + (((R1 + arg_2 >> 16) & 1)); // 09093F
    arg_2 = R1 + arg_2;                                          // 09093F
    arg_3 = t33;                                                 // 090940
    SB = ((s16)R1 >> 0xC) & 0xF | (((s16)R1 >> 8) & 0xF | (((s16)R1 >> 4) & 0xF | ((R1 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 090941
    goto L_0908E5;                                         // 090941
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090943(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090943
L_090947:
    if ((mem[((arg_3 & 0x3F) << 0x10) + arg_2] & 0x80) != 0) goto L_090980;     // 09094E
    local_2 = mem[((arg_1 & 0x3F) << 0x10) + arg_0];             // 090956
    R1 = F_090326(local_2);                                      // 090957
    local_1 = R1;                                                // 090959
    local_2 = mem[((arg_3 & 0x3F) << 0x10) + arg_2];             // 090960
    R1 = F_090326(local_2);                                      // 090961
    if (local_1 == R1) goto L_09096A;     // 090966
    R1 = 1;                                                      // 090969
    return;                                                     // 090969
L_09096A:
    if (mem[((arg_1 & 0x3F) << 0x10) + arg_0] != 0) goto L_090973;     // 09096F
    R1 = 0;                                                      // 090972
    return;                                                     // 090972
L_090973:
    t11 = arg_1 + (arg_0 >= 0xFFFF);                             // 090977
    arg_0 = arg_0 + 1;                                           // 090977
    arg_1 = t11;                                                 // 090978
    t17 = arg_3 + (arg_2 >= 0xFFFF);                             // 09097D
    arg_2 = arg_2 + 1;                                           // 09097D
    arg_3 = t17;                                                 // 09097E
    goto L_090947;                                         // 09097F
L_090980:
    if (mem[((arg_1 & 0x3F) << 0x10) + arg_0] == mem[((arg_3 & 0x3F) << 0x10) + arg_2]) goto L_09098D;     // 090989
    R1 = 1;                                                      // 09098C
    return;                                                     // 09098C
L_09098D:
    if (mem[((arg_1 & 0x3F) << 0x10) + arg_0] != 0) goto L_090996;     // 090992
    R1 = 0;                                                      // 090995
    return;                                                     // 090995
L_090996:
    t25 = arg_1 + (arg_0 >= 0xFFFF);                             // 09099A
    arg_0 = arg_0 + 1;                                           // 09099A
    arg_1 = t25;                                                 // 09099B
    t31 = arg_3 + (arg_2 >= 0xFFFF);                             // 0909A0
    arg_2 = arg_2 + 1;                                           // 0909A0
    arg_3 = t31;                                                 // 0909A1
    goto L_090947;                                         // 0909A2
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0909A4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0909A4
    R1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0909AE
    R2 = mem[(u16)(SP_entry - 1 + 5)] & 0x7F80;                  // 0909AE
    R3 = 0;                                                      // 0909AE
    if ((mem[(u16)(SP_entry - 1 + 5)] & 0x7F80) != 0x7F80) goto L_0909B5;     // 0909AE
    if ((R1 & 0x3F) != 0) goto L_0909C1;     // 0909B1
    if (arg_0 != 0) goto L_0909C1;     // 0909B4
L_0909B5:
    R1 = arg_3;                                                  // 0909BA
    R2 = arg_3 & 0x7F80;                                         // 0909BA
    if ((arg_3 & 0x7F80) != 0x7F80) goto L_0909C5;     // 0909BA
    if ((R1 & 0x3F) != 0) goto L_0909C1;     // 0909BD
    if (arg_2 == 0) goto L_0909C5;     // 0909C0
L_0909C1:
    R1 = 1;                                                      // 0909C4
    return;                                                     // 0909C4
L_0909C5:
    R1 = arg_1;                                                  // 0909CA
    if ((arg_1 & 0x8000) != 0x8000) goto L_0909CD;     // 0909CA
    R3 = 0xFFFE;                                                 // 0909CB
L_0909CD:
    if ((R1 & 0x7FFF) != 0) goto L_0909E5;     // 0909D0
    if (arg_0 != 0) goto L_0909E5;     // 0909D3
    R1 = arg_3;                                                  // 0909D9
    R2 = arg_3 & 0x8000;                                         // 0909D9
    if ((arg_3 & 0x8000) != 0x8000) goto L_0909DC;     // 0909D9
    R3 = 0xFFFE;                                                 // 0909DA
L_0909DC:
    if ((R1 & 0x7FFF) != 0) goto L_0909E5;     // 0909DF
    if (arg_2 != 0) goto L_0909E5;     // 0909E2
    R1 = 0;                                                      // 0909E4
    goto L_090A00;                                         // 0909E4
L_0909E5:
    R2 = arg_3;                                                  // 0909E9
    if ((s16)(arg_1 ^ arg_3) < 0) goto L_0909F6;     // 0909E9
    R2 = arg_3;                                                  // 0909ED
    flag_C = arg_1 >= arg_3;                                     // 0909ED
    if (arg_1 > arg_3) goto L_0909FC;     // 0909ED
    if (flag_C == 0) goto L_0909FA;     // 0909EE
    R2 = arg_2;                                                  // 0909F2
    flag_C = arg_0 >= arg_2;                                     // 0909F2
    if (arg_0 > arg_2) goto L_0909FC;     // 0909F2
    if (flag_C == 0) goto L_0909FA;     // 0909F3
    R1 = 0;                                                      // 0909F5
    goto L_090A00;                                         // 0909F5
L_0909F6:
    R3 = 0;                                                      // 0909F9
    if (arg_1 <= R2) goto L_0909FC;     // 0909F9
L_0909FA:
    R4 = 0xFFFF;                                                 // 0909FB
    goto L_0909FE;                                         // 0909FB
L_0909FC:
    R4 = 1;                                                      // 0909FD
    goto L_0909FE;                                         // 0909FD
L_0909FE:
    R1 = R3 ^ R4;                                                // 0909FF
L_090A00:
    return;                                                     // 090A02
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090A03(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090A03
    mem[(u16)(SP_entry - 1 - 0x1C)] = SP_entry - 1 - 0x17;       // 090A0D
    mem[(u16)(SP_entry - 1 - 0x1B)] = 0;                         // 090A0E
    mem[(u16)(SP_entry - 1 - 0x1A)] = 0;                         // 090A11
    mem[(u16)(SP_entry - 1 - 0x19)] = 0x17;                      // 090A15
    mem[(u16)(SP_entry - 1 - 0x18)] = 0;                         // 090A16
    R1 = F_091C72();                                             // 090A17
    mem[(u16)(SP_entry - 1 - 0x1C)] = SP_entry - 1 - 0x17;       // 090A1E
    mem[(u16)(SP_entry - 1 - 0x1B)] = 0;                         // 090A1F
    mem[(u16)(SP_entry - 1 - 0x1A)] = mem[(u16)(SP_entry - 1 + 8)]; // 090A23
    mem[(u16)(SP_entry - 1 - 0x19)] = 0;                         // 090A27
    mem[(u16)(SP_entry - 1 - 0x18)] = 0;                         // 090A28
    R1 = F_08F8F5(local_29, local_28);                           // 090A29
    t2 = mem[(u16)(SP_entry - 1 + 5)];                           // 090A30
    mem[(u16)(SP_entry - 1 - 0x1D)] = mem[(u16)(SP_entry - 1 + 4)]; // 090A30
    mem[(u16)(SP_entry - 1 - 0x1C)] = t2;                        // 090A31
    mem[(u16)(SP_entry - 1 - 0x1B)] = SP_entry - 1 - 0x17;       // 090A37
    mem[(u16)(SP_entry - 1 - 0x1A)] = 0;                         // 090A38
    t4 = mem[(u16)(SP_entry - 1 + 7)];                           // 090A3D
    mem[(u16)(SP_entry - 1 - 0x19)] = mem[(u16)(SP_entry - 1 + 6)]; // 090A3D
    mem[(u16)(SP_entry - 1 - 0x18)] = t4;                        // 090A3E
    R1 = F_08CAD1(local_30, local_29, local_28, local_27, local_26, local_25); // 090A3F
    mem[(u16)(SP_entry - 1)] = R1;                               // 090A42
    if (!((s16)R1 < 0)) goto L_090A48;     // 090A44
    R1 = local_1;                                                // 090A47
    return;                                                     // 090A47
L_090A48:
    t7 = arg_1 + (arg_0 >= 0xFFFD);                              // 090A4F
    local_30 = arg_0 + 3;                                        // 090A4F
    local_29 = t7;                                               // 090A50
    local_28 = SP_entry - 0x18;                                  // 090A56
    local_27 = 0;                                                // 090A57
    local_26 = 0x17;                                             // 090A5B
    local_25 = 0;                                                // 090A5C
    R1 = F_091A25(local_30, local_29, local_28, local_27, local_26, local_25); // 090A5D
    R1 = 0;                                                      // 090A61
    return;                                                     // 090A61
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3
void F_090A62(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7)
{
    frame_0 = BP;                                                // 090A62
    R2 = mem[(u16)(SP_entry - 1 + 0xB)];                         // 090A68
    if (mem[(u16)(SP_entry - 1 + 7)] != mem[(u16)(SP_entry - 1 + 0xB)]) goto L_090A9C;     // 090A68
    R2 = arg_6;                                                  // 090A6C
    if (arg_2 != arg_6) goto L_090A9C;     // 090A6C
    R2 = arg_5;                                                  // 090A70
    if (arg_1 != arg_5) goto L_090A9C;     // 090A70
    R2 = arg_4;                                                  // 090A74
    if (arg_0 != arg_4) goto L_090A9C;     // 090A74
    R2 = arg_3 & 0x7FF0;                                         // 090A7A
    if ((arg_3 & 0x7FF0) != 0x7FF0) goto L_090A88;     // 090A7A
    if ((R2 & 0xF) != 0) goto L_090AB9;     // 090A7E
    if (arg_2 != 0) goto L_090AB9;     // 090A81
    if (arg_1 != 0) goto L_090AB9;     // 090A84
    if (arg_0 != 0) goto L_090AB9;     // 090A87
L_090A88:
    R2 = arg_7 & 0x7FF0;                                         // 090A8D
    if ((arg_7 & 0x7FF0) != 0x7FF0) goto L_090ABC;     // 090A8D
    if ((R2 & 0xF) != 0) goto L_090AB9;     // 090A91
    if (arg_6 != 0) goto L_090AB9;     // 090A94
    if (arg_5 != 0) goto L_090AB9;     // 090A97
    if (arg_4 != 0) goto L_090AB9;     // 090A9A
    goto L_090ABC;                                         // 090A9B
L_090A9C:
    if ((arg_3 & 0x7FFF) != 0) goto L_090AB9;     // 090AA0
    if ((arg_7 & 0x7FFF) != 0) goto L_090AB9;     // 090AA5
    if (arg_2 != 0) goto L_090AB9;     // 090AA8
    if (arg_6 != 0) goto L_090AB9;     // 090AAB
    if (arg_1 != 0) goto L_090AB9;     // 090AAE
    if (arg_5 != 0) goto L_090AB9;     // 090AB1
    if (arg_0 != 0) goto L_090AB9;     // 090AB4
    if (arg_4 != 0) goto L_090AB9;     // 090AB7
    goto L_090ABC;                                         // 090AB8
L_090AB9:
    R1 = 1;                                                      // 090ABB
    return;                                                     // 090ABB
L_090ABC:
    R1 = 0;                                                      // 090ABE
    return;                                                     // 090ABE
}

// call, 16 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090ABF(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090ABF
    R2 = mem[(u16)(SP_entry - 1 + 5)];                           // 090AC5
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_090ACA;     // 090AC5
    R1 = 0xFFFF;                                                 // 090AC8
    goto L_090B19;                                         // 090AC8
L_090ACA:
    local_3 = arg_0;                                             // 090ACB
    R1 = F_091F4F(local_3);                                      // 090ACC
    local_1 = R1;                                                // 090ACE
    mem[(u16)(SP_entry + 0xFFFD - 1)] = arg_1;                   // 090AD0
    R1 = F_091F4F(local_4);                                      // 090AD1
    local_2 = R1;                                                // 090AD3
    R1 = arg_0;                                                  // 090AD7
    if (!((s16)arg_0 < 0)) goto L_090AF7;     // 090AD7
    R2 = arg_1;                                                  // 090ADA
    if (!((s16)arg_1 < 0)) goto L_090ADF;     // 090ADA
    if (R1 < R2) goto L_090B18;     // 090ADC
    R1 = R1 - R2;                                                // 090ADE
    goto L_090B19;                                         // 090ADE
L_090ADF:
    t7 = arg_1;                                                  // 090AE1
    local_3 = local_2;                                           // 090AE1
    mem[(u16)(SP_entry + 0xFFFD - 1)] = t7;                      // 090AE1
    R1 = F_091F78(local_4, local_3);                             // 090AE2
    t10 = R1;                                                    // 090AE8
    cond_090ADF = arg_0 < R1;                                    // 090AE8
    R1 = arg_0;                                                  // 090AE8
    R2 = t10;                                                    // 090AE8
    if (cond_090ADF) goto L_090AEC;     // 090AE8
    R1 = R1 - R2;                                                // 090AEB
    R4 = 1;                                                      // 090AEB
    goto L_090AED;                                         // 090AEB
L_090AEC:
    R4 = 0;                                                      // 090AEC
L_090AED:
    t11 = local_2;                                               // 090AEF
    R2 = R2 >> 1;                                                // 090AEF
    R3 = t11;                                                    // 090AEF
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 090AEF
    local_3 = local_2;                                           // 090AF2
    mem[(u16)(SP_entry + 0xFFFD - 1)] = R1;                      // 090AF2
    R1 = F_091F80(local_4, local_3);                             // 090AF3
    goto L_090B19;                                         // 090AF6
L_090AF7:
    R1 = local_1;                                                // 090AFA
    R2 = local_2;                                                // 090AFA
    if (local_1 > local_2) goto L_090B18;     // 090AFA
    local_2 = R2 - R1;                                           // 090AFC
    cond_090AFB = (u16)(R2 - R1) >= 0;                           // 090AFE
    R2 = R2 - R1;                                                // 090AFE
    if (cond_090AFB) goto L_090B05;     // 090AFE
    goto L_090B19;                                         // 090AFF
L_090B05:
    t16 = arg_1;                                                 // 090B06
    local_3 = R2;                                                // 090B06
    mem[(u16)(SP_entry + 0xFFFD - 1)] = t16;                     // 090B06
    R1 = F_091F78(local_4, local_3);                             // 090B07
    t19 = arg_0;                                                 // 090B0F
    t21 = R1;                                                    // 090B0F
    R1 = t19;                                                    // 090B0F
    t22 = R2;                                                    // 090B0F
    R2 = t21;                                                    // 090B0F
    R3 = t22 + 1;                                                // 090B0F
    R4 = 0;                                                      // 090B0F
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 090B0F
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1 + 2)] = local_2 + 1;     // 090B13
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1 + 2 - 1)] = R1;          // 090B13
    R1 = F_091F80(local_4, local_3);                             // 090B14
    goto L_090B19;                                         // 090B17
L_090B18:
    R1 = arg_0;                                                  // 090B18
L_090B19:
    return;                                                     // 090B1B
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090B1C(void)
{
    frame_0 = BP;                                                // 090B1C
    F_06F90A();                                                  // 090B1F
    g_4371 = 0;                                                  // 090B25
L_090B26:
    if (g_4370 == 0x15) goto L_090B2E;     // 090B2B
    goto L_090B76;                                         // 090B2C
L_090B2E:
    R1 = F_08DB8C();                                             // 090B2E
    g_4E57 = R1;                                                 // 090B33
    if (g_4371 == 0) goto L_090B47;     // 090B39
    if (g_4371 == 1) goto L_090B5D;     // 090B3F
    if (g_4371 == 2) goto L_090B6A;     // 090B45
    goto L_090B70;                                         // 090B46
L_090B47:
    local_2 = 0xAD97;                                            // 090B4D
    local_1 = 9;                                                 // 090B4E
    R1 = F_06F99C();                                             // 090B4F
    g_4371 = 1;                                                  // 090B56
    g_4372 = 2;                                                  // 090B5B
    goto L_090B70;                                         // 090B5C
L_090B5D:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 090B5D
    if (R1 != 0) goto L_090B69;     // 090B60
    g_4371 = g_4372;                                             // 090B68
L_090B69:
    goto L_090B70;                                         // 090B69
L_090B6A:
    g_4370 = 0xA;                                                // 090B6E
    goto L_090B70;                                         // 090B6F
L_090B70:
    R1 = F_06F9DE();  /* register inputs: R2 */                  // 090B70
    R1 = F_08DB10();  /* register inputs: R2 */                  // 090B72
    goto L_090B26;                                         // 090B74
L_090B76:
    R1 = 0;                                                      // 090B77
    return;                                                     // 090B77
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090B78(void)
{
    frame_0 = BP;                                                // 090B78
    F_06F90A();                                                  // 090B7B
    g_4371 = 0;                                                  // 090B81
L_090B82:
    if (g_4370 == 0x10) goto L_090B8A;     // 090B87
    goto L_090BD2;                                         // 090B88
L_090B8A:
    R1 = F_08DB8C();                                             // 090B8A
    g_4E57 = R1;                                                 // 090B8F
    if (g_4371 == 0) goto L_090BA3;     // 090B95
    if (g_4371 == 1) goto L_090BB9;     // 090B9B
    if (g_4371 == 2) goto L_090BC6;     // 090BA1
    goto L_090BCC;                                         // 090BA2
L_090BA3:
    local_2 = 0xAD93;                                            // 090BA9
    local_1 = 9;                                                 // 090BAA
    R1 = F_06F99C();                                             // 090BAB
    g_4371 = 1;                                                  // 090BB2
    g_4372 = 2;                                                  // 090BB7
    goto L_090BCC;                                         // 090BB8
L_090BB9:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 090BB9
    if (R1 != 0) goto L_090BC5;     // 090BBC
    g_4371 = g_4372;                                             // 090BC4
L_090BC5:
    goto L_090BCC;                                         // 090BC5
L_090BC6:
    g_4370 = 0xA;                                                // 090BCA
    goto L_090BCC;                                         // 090BCB
L_090BCC:
    R1 = F_06F9DE();  /* register inputs: R2 */                  // 090BCC
    R1 = F_08DB10();  /* register inputs: R2 */                  // 090BCE
    goto L_090B82;                                         // 090BD0
L_090BD2:
    R1 = 0;                                                      // 090BD3
    return;                                                     // 090BD3
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090BD4(void)
{
    frame_0 = BP;                                                // 090BD4
    F_06F90A();                                                  // 090BD7
    g_4371 = 0;                                                  // 090BDD
L_090BDE:
    if (g_4370 == 0x14) goto L_090BE6;     // 090BE3
    goto L_090C2E;                                         // 090BE4
L_090BE6:
    R1 = F_08DB8C();                                             // 090BE6
    g_4E57 = R1;                                                 // 090BEB
    if (g_4371 == 0) goto L_090BFF;     // 090BF1
    if (g_4371 == 1) goto L_090C15;     // 090BF7
    if (g_4371 == 2) goto L_090C22;     // 090BFD
    goto L_090C28;                                         // 090BFE
L_090BFF:
    local_2 = 0xADA7;                                            // 090C05
    local_1 = 9;                                                 // 090C06
    R1 = F_06F99C();                                             // 090C07
    g_4371 = 1;                                                  // 090C0E
    g_4372 = 2;                                                  // 090C13
    goto L_090C28;                                         // 090C14
L_090C15:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 090C15
    if (R1 != 0) goto L_090C21;     // 090C18
    g_4371 = g_4372;                                             // 090C20
L_090C21:
    goto L_090C28;                                         // 090C21
L_090C22:
    g_4370 = 0xA;                                                // 090C26
    goto L_090C28;                                         // 090C27
L_090C28:
    R1 = F_06F9DE();  /* register inputs: R2 */                  // 090C28
    R1 = F_08DB10();  /* register inputs: R2 */                  // 090C2A
    goto L_090BDE;                                         // 090C2C
L_090C2E:
    R1 = 0;                                                      // 090C2F
    return;                                                     // 090C2F
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090C30(void)
{
    frame_0 = BP;                                                // 090C30
    F_06F90A();                                                  // 090C33
    g_4371 = 0;                                                  // 090C39
L_090C3A:
    if (g_4370 == 0x13) goto L_090C42;     // 090C3F
    goto L_090C8A;                                         // 090C40
L_090C42:
    R1 = F_08DB8C();                                             // 090C42
    g_4E57 = R1;                                                 // 090C47
    if (g_4371 == 0) goto L_090C5B;     // 090C4D
    if (g_4371 == 1) goto L_090C71;     // 090C53
    if (g_4371 == 2) goto L_090C7E;     // 090C59
    goto L_090C84;                                         // 090C5A
L_090C5B:
    local_2 = 0xADA1;                                            // 090C61
    local_1 = 9;                                                 // 090C62
    R1 = F_06F99C();                                             // 090C63
    g_4371 = 1;                                                  // 090C6A
    g_4372 = 2;                                                  // 090C6F
    goto L_090C84;                                         // 090C70
L_090C71:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 090C71
    if (R1 != 0) goto L_090C7D;     // 090C74
    g_4371 = g_4372;                                             // 090C7C
L_090C7D:
    goto L_090C84;                                         // 090C7D
L_090C7E:
    g_4370 = 0xA;                                                // 090C82
    goto L_090C84;                                         // 090C83
L_090C84:
    R1 = F_06F9DE();  /* register inputs: R2 */                  // 090C84
    R1 = F_08DB10();  /* register inputs: R2 */                  // 090C86
    goto L_090C3A;                                         // 090C88
L_090C8A:
    R1 = 0;                                                      // 090C8B
    return;                                                     // 090C8B
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090C8C(void)
{
    frame_0 = BP;                                                // 090C8C
    F_06F90A();                                                  // 090C8F
    g_4371 = 0;                                                  // 090C95
L_090C96:
    if (g_4370 == 0xD) goto L_090C9E;     // 090C9B
    goto L_090CE6;                                         // 090C9C
L_090C9E:
    R1 = F_08DB8C();                                             // 090C9E
    g_4E57 = R1;                                                 // 090CA3
    if (g_4371 == 0) goto L_090CB7;     // 090CA9
    if (g_4371 == 1) goto L_090CCD;     // 090CAF
    if (g_4371 == 2) goto L_090CDA;     // 090CB5
    goto L_090CE0;                                         // 090CB6
L_090CB7:
    local_2 = 0xAD9B;                                            // 090CBD
    local_1 = 9;                                                 // 090CBE
    R1 = F_06F99C();                                             // 090CBF
    g_4371 = 1;                                                  // 090CC6
    g_4372 = 2;                                                  // 090CCB
    goto L_090CE0;                                         // 090CCC
L_090CCD:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 090CCD
    if (R1 != 0) goto L_090CD9;     // 090CD0
    g_4371 = g_4372;                                             // 090CD8
L_090CD9:
    goto L_090CE0;                                         // 090CD9
L_090CDA:
    g_4370 = 0xA;                                                // 090CDE
    goto L_090CE0;                                         // 090CDF
L_090CE0:
    R1 = F_06F9DE();  /* register inputs: R2 */                  // 090CE0
    R1 = F_08DB10();  /* register inputs: R2 */                  // 090CE2
    goto L_090C96;                                         // 090CE4
L_090CE6:
    R1 = 0;                                                      // 090CE7
    return;                                                     // 090CE7
}

// prologue, 6 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090CE8(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090CE8
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)] = 2; // 090CF1
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE6) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1A)] = 0; // 090CF8
    t15 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F; // 090CFE
    t17 = mem[(u16)(SP_entry - 1 + 4)] + 0x1F;                   // 090CFE
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1F)] = 0; // 090CFE
    mem[((t15 + (t17 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t17 + 1)] = 0; // 090CFF
    t22 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFDF) & 0x3F; // 090D05
    t24 = mem[(u16)(SP_entry - 1 + 4)] + 0x21;                   // 090D05
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFDF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x21)] = 0; // 090D05
    mem[((t22 + (t24 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t24 + 1)] = 0; // 090D06
    R3 = mem[(u16)(SP_entry - 1 + 6)];                           // 090D0A
    if (mem[(u16)(SP_entry - 1 + 7)] != 0) goto L_090D28;     // 090D0A
    if (R3 != 0) goto L_090D28;     // 090D0C
    if (mem[((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] >= 0xFFF5) & 0x3F) << 0x10) + (u16)(mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] + 0xB)] != 0) goto L_090D28;     // 090D19
    t33 = mem[(((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] >= 0xFFE4) & 0x3F) + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] == 0xFFE3) & 0x3F) << 0x10) + (u16)(mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] + 0x1D)]; // 090D26
    arg_2 = mem[((mem[(((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) + (arg_0 == 0xFFE2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1E)] + (mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] >= 0xFFE4) & 0x3F) << 0x10) + (u16)(mem[((arg_1 + (arg_0 >= 0xFFE3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1D)] + 0x1C)]; // 090D26
    arg_3 = t33;                                                 // 090D27
L_090D28:
    t38 = arg_1 + (arg_0 >= 0xFFE5) & 0x3F;                      // 090D2F
    t41 = arg_3;                                                 // 090D2F
    t43 = arg_0 + 0x1B;                                          // 090D2F
    mem[((arg_1 + (arg_0 >= 0xFFE5) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1B)] = arg_2; // 090D2F
    mem[((t38 + (t43 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t43 + 1)] = t41; // 090D30
    t47 = arg_1 + (arg_0 >= 0xFFDD) & 0x3F;                      // 090D3D
    t49 = mem[((arg_1 + (arg_0 >= 0xFFE5) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1B)]; // 090D3D
    t50 = mem[(((arg_1 + (arg_0 >= 0xFFE5) & 0x3F) + (arg_0 == 0xFFE4) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1C)]; // 090D3D
    t52 = arg_0 + 0x23;                                          // 090D3D
    mem[((arg_1 + (arg_0 >= 0xFFDD) & 0x3F) << 0x10) + (u16)(arg_0 + 0x23)] = mem[((arg_1 + (arg_0 >= 0xFFE5) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1B)]; // 090D3D
    mem[((t47 + (t52 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t52 + 1)] = t50; // 090D3E
    R1 = t49;                                                    // 090D3F
    R2 = t50;                                                    // 090D3F
    return;                                                     // 090D3F
}

// call, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090D40(void)
{
    frame_0 = BP;                                                // 090D40
    mem[(u16)(SP_entry - 1)] = mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE2) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1E)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1D)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1D)] + 2)]; // 090D4F
    t10 = mem[(u16)(SP_entry - 1 + 6)];                          // 090D59
    t11 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE0) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x20)]; // 090D59
    t12 = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1F)]; // 090D59
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 090D59
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1)] = t10;                 // 090D5A
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1)] = t11;             // 090D5B
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1)] = t12;         // 090D5C
    R1 = F_08FE84(local_6, local_5, local_4, local_3);           // 090D5D
    mem[(u16)(SP_entry - 1 - 1)] = R1 & mem[(u16)(SP_entry - 1)]; // 090D60
    t20 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFDD) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFDC) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x24)]; // 090D6A
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 1)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFDD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x23)]; // 090D6A
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 2)] = t20; // 090D6B
    t24 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE2) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1E)]; // 090D75
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 3)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1D)]; // 090D75
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 4)] = t24; // 090D76
    R1 = F_090405(local_6, local_5, local_4, local_3);           // 090D77
    t26 = R2 + (((mem[(u16)(SP_entry - 1 - 1)] + R1 >> 16) & 1)); // 090D7E
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 1)] = mem[(u16)(SP_entry - 1 - 1)] + R1; // 090D7E
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 2)] = t26; // 090D7F
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 3)] = mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE2) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1E)] & 0x3F) << 0x10) + mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE3) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1D)]]; // 090D8B
    mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 4)] = 0;   // 090D8F
    R1 = F_090244(local_6, local_5, local_4);                    // 090D90
    t32 = mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 8)]; // 090D93
    goto *(((t32 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 0xFFFE - 1 - 1 - 1 - 1 + 9)]);  /* computed jump */ // 090D93
}

// prologue, 9 caller(s); register inputs: -; may write: R2 R3 R4
void F_090D94(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090D94
    R3 = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFD5) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x2B)]; // 090D9F
    if (mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFD5) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFD4) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x2C)] != 0) goto L_090DA2;     // 090D9F
    if (R3 == 0) goto L_090DB9;     // 090DA1
L_090DA2:
    t2 = mem[(((arg_1 + (arg_0 >= 0xFFD5) & 0x3F) + (arg_0 == 0xFFD4) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2C)]; // 090DAC
    local_2 = mem[((arg_1 + (arg_0 >= 0xFFD5) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2B)]; // 090DAC
    local_1 = t2;                                                // 090DAD
    F_090643();                                                  // 090DAE
    t5 = arg_1 + (arg_0 >= 0xFFD5) & 0x3F;                       // 090DB7
    t7 = arg_0 + 0x2B;                                           // 090DB7
    mem[((arg_1 + (arg_0 >= 0xFFD5) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2B)] = 0; // 090DB7
    mem[((t5 + (t7 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t7 + 1)] = 0; // 090DB8
L_090DB9:
    R3 = mem[((arg_1 + (arg_0 >= 0xFFD3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2D)]; // 090DC1
    if (mem[(((arg_1 + (arg_0 >= 0xFFD3) & 0x3F) + (arg_0 == 0xFFD2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2E)] != 0) goto L_090DC4;     // 090DC1
    if (R3 == 0) goto L_090DDB;     // 090DC3
L_090DC4:
    t13 = mem[(((arg_1 + (arg_0 >= 0xFFD3) & 0x3F) + (arg_0 == 0xFFD2) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2E)]; // 090DCE
    local_2 = mem[((arg_1 + (arg_0 >= 0xFFD3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2D)]; // 090DCE
    local_1 = t13;                                               // 090DCF
    F_090643();                                                  // 090DD0
    t16 = arg_1 + (arg_0 >= 0xFFD3) & 0x3F;                      // 090DD9
    t18 = arg_0 + 0x2D;                                          // 090DD9
    mem[((arg_1 + (arg_0 >= 0xFFD3) & 0x3F) << 0x10) + (u16)(arg_0 + 0x2D)] = 0; // 090DD9
    mem[((t16 + (t18 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t18 + 1)] = 0; // 090DDA
L_090DDB:
    mem[((arg_1 + (arg_0 >= 0xFFDA) & 0x3F) << 0x10) + (u16)(arg_0 + 0x26)] = 0; // 090DE1
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = 0;                   // 090DE5
    R2 = 0;                                                      // 090DE6
    return;                                                     // 090DE6
}

// call, 11 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090DE7(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 090DE7
    R2 = mem[(u16)(SP_entry - 1 + 5)];                           // 090DED
    if (mem[(u16)(SP_entry - 1 + 5)] != 0) goto L_090DF2;     // 090DED
    R1 = 0xFFFF;                                                 // 090DF0
    goto L_090E37;                                         // 090DF0
L_090DF2:
    local_3 = arg_0;                                             // 090DF3
    R1 = F_091F4F(local_3);                                      // 090DF4
    local_1 = R1;                                                // 090DF6
    mem[(u16)(SP_entry + 0xFFFD - 1)] = arg_1;                   // 090DF8
    R1 = F_091F4F(local_4);                                      // 090DF9
    local_2 = R1;                                                // 090DFB
    R1 = arg_0;                                                  // 090DFF
    if (!((s16)arg_0 < 0)) goto L_090E1B;     // 090DFF
    R2 = arg_1;                                                  // 090E02
    if (!((s16)arg_1 < 0)) goto L_090E07;     // 090E02
    if (R1 < R2) goto L_090E36;     // 090E04
    R1 = 1;                                                      // 090E06
    goto L_090E37;                                         // 090E06
L_090E07:
    t7 = arg_1;                                                  // 090E09
    local_3 = local_2;                                           // 090E09
    mem[(u16)(SP_entry + 0xFFFD - 1)] = t7;                      // 090E09
    R1 = F_091F78(local_4, local_3);                             // 090E0A
    t10 = R1;                                                    // 090E10
    cond_090E07 = arg_0 < R1;                                    // 090E10
    R1 = arg_0;                                                  // 090E10
    R2 = t10;                                                    // 090E10
    if (cond_090E07) goto L_090E14;     // 090E10
    R1 = R1 - R2;                                                // 090E13
    R4 = 1;                                                      // 090E13
    goto L_090E15;                                         // 090E13
L_090E14:
    R4 = 0;                                                      // 090E14
L_090E15:
    t11 = local_2;                                               // 090E17
    R2 = R2 >> 1;                                                // 090E17
    R3 = t11;                                                    // 090E17
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 090E17
    R1 = R4;                                                     // 090E1A
    goto L_090E37;                                         // 090E1A
L_090E1B:
    R1 = local_1;                                                // 090E1E
    R2 = local_2;                                                // 090E1E
    if (local_1 > local_2) goto L_090E36;     // 090E1E
    cond_090E1F = (u16)(R2 - R1) >= 0;                           // 090E21
    R2 = R2 - R1;                                                // 090E21
    if (cond_090E1F) goto L_090E28;     // 090E21
    goto L_090E37;                                         // 090E22
L_090E28:
    t13 = arg_1;                                                 // 090E29
    local_3 = R2;                                                // 090E29
    mem[(u16)(SP_entry + 0xFFFD - 1)] = t13;                     // 090E29
    R1 = F_091F78(local_4, local_3);                             // 090E2A
    t16 = arg_0;                                                 // 090E32
    t18 = R1;                                                    // 090E32
    R1 = t16;                                                    // 090E32
    t19 = R2;                                                    // 090E32
    R2 = t18;                                                    // 090E32
    R3 = t19 + 1;                                                // 090E32
    R4 = 0;                                                      // 090E32
    R1 = F_091F5A();  /* register inputs: R1 R2 R3 R4 */         // 090E32
    R1 = R4;                                                     // 090E35
    goto L_090E37;                                         // 090E35
L_090E36:
    R1 = 0;                                                      // 090E36
L_090E37:
    return;                                                     // 090E39
}

// call, 6 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090E8C(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 090E8C
    mem[(u16)(SP_entry - 1 - 2)] = SP_entry - 1 + 4;             // 090E93
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 090E94
L_090E95:
    if (mem[((mem[(((local_2 & 0x3F) + (local_3 == 0xFFFF) & 0x3F) << 0x10) + (u16)(local_3 + 1)] & 0x3F) << 0x10) + mem[((local_2 & 0x3F) << 0x10) + local_3]] == 0) goto L_090ED3;     // 090E9D
    t1 = local_2;                                                // 090EA3
    local_7 = local_3;                                           // 090EA3
    local_6 = t1;                                                // 090EA4
    local_5 = SP_entry - 1;                                      // 090EAA
    local_4 = 0;                                                 // 090EAB
    R1 = F_08D17B(local_7, local_6, local_5, local_4);  /* register inputs: R1 */ // 090EAC
    if (R1 == 0) goto L_090EBA;     // 090EB0
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = 0;                   // 090EB5
    R1 = 0xFFA8;                                                 // 090EB9
    R2 = 0;                                                      // 090EB9
    return;                                                     // 090EB9
L_090EBA:
    local_7 = local_1;                                           // 090EBF
    local_6 = 0;                                                 // 090EC0
    t10 = arg_3;                                                 // 090EC5
    local_5 = arg_2;                                             // 090EC5
    local_4 = t10;                                               // 090EC6
    R1 = F_08EFED(local_7, local_6, local_5, local_4);           // 090EC7
    t13 = R1 + arg_2;                                            // 090ED0
    t14 = (u16)(((s16)R1 >> 0xF)) + arg_3 + (((R1 + arg_2 >> 16) & 1)); // 090ED0
    arg_2 = R1 + arg_2;                                          // 090ED0
    arg_3 = t14;                                                 // 090ED1
    t17 = R1;                                                    // 090ED2
    R1 = t13;                                                    // 090ED2
    SB = ((s16)t17 >> 0xC) & 0xF | (((s16)t17 >> 8) & 0xF | (((s16)t17 >> 4) & 0xF | ((t17 & 0xF | SB >> 4) & 0xF) >> 4) >> 4) >> 4; // 090ED2
    goto L_090E95;                                         // 090ED2
L_090ED3:
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = 0;                   // 090ED7
    R1 = 0;                                                      // 090EDA
    R2 = 0;                                                      // 090EDA
    return;                                                     // 090EDA
}

// call, 2 caller(s); register inputs: R2; may write: R1
void F_090EDB(void)
{
    R1 = 1;                                                      // 090EDC
    return;                                                     // 090EDC
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_090EDD(void)
{
    frame_0 = BP;                                                // 090EDD
    t1 = mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >= 0xFFFE) & 0x3F; // 090EEF
    t4 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)]; // 090EEF
    t6 = mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] + 2; // 090EEF
    mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] + 2)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 090EEF
    mem[((t1 + (t6 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t6 + 1)] = t4; // 090EF0
    t11 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)] & 0x3F; // 090EFE
    t14 = mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)]; // 090EFE
    t16 = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 090EFE
    mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)] & 0x3F) << 0x10) + mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]] = mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]]; // 090EFE
    mem[((t11 + (t16 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t16 + 1)] = t14; // 090EFF
    t21 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F; // 090F0C
    t24 = mem[(((mem[(u16)(SP_entry - 1 + 7)] + (mem[(u16)(SP_entry - 1 + 6)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 6)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 6)] + 3)]; // 090F0C
    t26 = mem[(u16)(SP_entry - 1 + 4)] + 2;                      // 090F0C
    mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)] = mem[((mem[(u16)(SP_entry - 1 + 7)] + (mem[(u16)(SP_entry - 1 + 6)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 6)] + 2)]; // 090F0C
    mem[((t21 + (t26 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t26 + 1)] = t24; // 090F0D
    t30 = mem[(u16)(SP_entry - 1 + 5)] & 0x3F;                   // 090F13
    t33 = mem[(u16)(SP_entry - 1 + 7)];                          // 090F13
    t35 = mem[(u16)(SP_entry - 1 + 4)];                          // 090F13
    mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] = mem[(u16)(SP_entry - 1 + 6)]; // 090F13
    mem[((t30 + (t35 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t35 + 1)] = t33; // 090F14
    t38 = mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >= 0xFFFE) & 0x3F; // 090F1F
    t41 = mem[(u16)(SP_entry - 1 + 5)];                          // 090F1F
    t43 = mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] + 2; // 090F1F
    mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] + 2)] = mem[(u16)(SP_entry - 1 + 4)]; // 090F1F
    mem[((t38 + (t43 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t43 + 1)] = t41; // 090F20
    t48 = mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)] & 0x3F; // 090F2B
    t51 = mem[(u16)(SP_entry - 1 + 5)];                          // 090F2B
    t53 = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]; // 090F2B
    mem[((mem[(((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFD) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 3)] & 0x3F) << 0x10) + mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFE) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 2)]] = mem[(u16)(SP_entry - 1 + 4)]; // 090F2B
    mem[((t48 + (t53 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t53 + 1)] = t51; // 090F2C
    t57 = mem[(u16)(SP_entry - 1 + 2)];                          // 090F2D
    goto *(((t57 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 090F2D
}

// call, 27 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_090F7F(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 090F7F
    F_090624();                                                  // 090F83
    if ((mem[(u16)(SP_entry - 1 + 6)] & 0x4400) != 0x4400) goto L_090F8F;     // 090F8A
    arg_2 = 0x400;                                               // 090F8D
    goto L_090F92;                                         // 090F8E
L_090F8F:
    arg_2 = arg_2 | 0x100;                                       // 090F91
L_090F92:
    t4 = arg_1;                                                  // 090F97
    local_4 = arg_0;                                             // 090F97
    local_3 = t4;                                                // 090F98
    R1 = F_087FF9();                                             // 090F99
    arg_0 = R1;                                                  // 090F9C
    arg_1 = R2;                                                  // 090F9D
    local_1 = R1;                                                // 090F9E
    if (R2 != 0) goto L_090FA9;     // 090FA0
    if (local_1 != 0) goto L_090FA9;     // 090FA3
    F_090628();                                                  // 090FA4
    R1 = 0xFFFF;                                                 // 090FA8
    return;                                                     // 090FA8
L_090FA9:
    t7 = arg_1;                                                  // 090FAE
    local_6 = arg_0;                                             // 090FAE
    local_5 = t7;                                                // 090FAF
    local_4 = arg_2;                                             // 090FB3
    local_3 = 0;                                                 // 090FB7
    R1 = F_082505(local_6, local_5, local_4, local_3);           // 090FB8
    local_2 = R1;                                                // 090FBB
    t9 = arg_0;                                                  // 090FC0
    t10 = arg_1;                                                 // 090FC0
    local_4 = arg_0;                                             // 090FC0
    local_3 = t10;                                               // 090FC1
    R2 = t9;                                                     // 090FC2
    F_087FFF();  /* register inputs: R1 R2 */                    // 090FC2
    F_090628();                                                  // 090FC5
    local_3 = local_2;                                           // 090FCB
    R1 = F_091DFE(local_3);                                      // 090FCC
    return;                                                     // 090FCF
}

// call, 11 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_09106F(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 09106F
    t0 = mem[(u16)(SP_entry - 1 + 5)];                           // 091076
    t1 = mem[(u16)(SP_entry - 1 + 5)] & 0x7F;                    // 091076
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)] & 0x7F; // 091076
    mem[(u16)(SP_entry - 1 - 4)] = t0 & 0x8000;                  // 091079
    mem[(u16)(SP_entry - 1 - 3)] = t0 & 0x7F80;                  // 09107C
    R2 = t1;                                                     // 09107E
    if ((t0 & 0x7F80) != 0) goto L_09108A;     // 09107E
    if (R2 != 0) goto L_0910A5;     // 091080
    if (arg_0 != 0) goto L_0910A5;     // 091083
    R1 = R2;                                                     // 091088
    goto L_0910BA;                                         // 091088
L_09108A:
    R1 = arg_1 & 0x7F80;                                         // 09108F
    R2 = arg_1;                                                  // 09108F
    if ((arg_1 & 0x7F80) != 0x7F80) goto L_091095;     // 09108F
    local_3 = R2 | 0xF0;                                         // 091092
    goto L_091099;                                         // 091093
L_091095:
    local_3 = (R1 >> 3) + 0x3800;                                // 091098
L_091099:
    local_6 = 0xD;                                               // 09109A
L_09109B:
    t3 = arg_0;                                                  // 09109F
    t4 = local_1;                                                // 09109F
    local_7 = 0;                                                 // 09109F
    mem[(u16)(SP_entry + 0xFFF9 - 1)] = t4;                      // 09109F
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1)] = t3;                  // 09109F
    mem[(u16)(SP_entry + 0xFFF9 - 1 - 1 - 1)] = 0;               // 09109F
    F_0916B7();                                                  // 0910A0
    R1 = 0;                                                      // 0910A3
    R4 = 0;                                                      // 0910A3
    goto L_0910B7;                                         // 0910A3
L_0910A5:
    t6 = arg_0;                                                  // 0910A7
    t7 = local_1;                                                // 0910A7
    local_6 = local_1;                                           // 0910A7
    mem[(u16)(SP_entry + 0xFFFA - 1)] = t6;                      // 0910A7
    R2 = t7;                                                     // 0910A8
    R1 = F_091EA8(local_7);  /* register inputs: R2 */           // 0910A8
    mem[(u16)(SP_entry + 0xFFFA - 1 - 1 + 2)] = R1 + 4;          // 0910AD
    local_3 = (u16)~((u16)((u16)(R1 - 9) << 4)) + 0x3811;        // 0910B4
    goto L_09109B;                                         // 0910B5
L_0910B7:
L_0910BA:
    return;                                                     // 0910BC
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_09110A(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7)
{
    frame_0 = BP;                                                // 09110A
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 091110
    if (mem[(u16)(SP_entry - 1 + 4)] != 0) goto L_091116;     // 091110
    local_4 = R1;                                                // 091111
    local_3 = R1;                                                // 091112
    local_2 = R1;                                                // 091113
    local_1 = R1;                                                // 091114
    goto L_09112D;                                         // 091115
L_091116:
    t0 = mul_uu(R1, arg_4);                                      // 091117
    local_4 = t0;                                                // 091118
    local_3 = t0 >> 0x10;                                        // 091119
    t4 = mul_uu(R1, arg_5);                                      // 09111B
    t5 = (((u16)(t4 >> 0x10) + ((((u16)(t4) + local_3 >> 16) & 1)) >> 16) & 1); // 091120
    t7 = (u16)(t4 >> 0x10) + ((((u16)(t4) + local_3 >> 16) & 1)); // 091120
    local_3 = (u16)(t4) + local_3;                               // 091120
    local_2 = t7;                                                // 091121
    local_1 = t5;                                                // 091122
    t10 = mul_uu(R1, arg_6);                                     // 091124
    t15 = (u16)(t10 >> 0x10) + ((((u16)(t10) + local_2 >> 16) & 1)); // 091127
    local_2 = (u16)(t10) + local_2;                              // 091127
    local_1 = t15;                                               // 091128
    t18 = mul_ss(R1, arg_7);                                     // 09112A
    local_1 = (u16)(t18) + local_1;                              // 09112C
L_09112D:
    R1 = arg_1;                                                  // 09112F
    if (arg_1 == 0) goto L_091143;     // 09112F
    t25 = mul_uu(R1, arg_4);                                     // 091131
    t28 = local_1 + ((((u16)(t25 >> 0x10) + local_2 + ((((u16)(t25) + local_3 >> 16) & 1)) >> 16) & 1)); // 091136
    t30 = (u16)(t25 >> 0x10) + local_2 + ((((u16)(t25) + local_3 >> 16) & 1)); // 091136
    local_3 = (u16)(t25) + local_3;                              // 091136
    local_2 = t30;                                               // 091137
    local_1 = t28;                                               // 091138
    t33 = mul_uu(R1, arg_5);                                     // 09113A
    t38 = (u16)(t33 >> 0x10) + local_1 + ((((u16)(t33) + local_2 >> 16) & 1)); // 09113D
    local_2 = (u16)(t33) + local_2;                              // 09113D
    local_1 = t38;                                               // 09113E
    t41 = mul_ss(R1, arg_6);                                     // 091140
    local_1 = (u16)(t41) + local_1;                              // 091142
L_091143:
    R1 = arg_2;                                                  // 091145
    if (arg_2 == 0) goto L_091150;     // 091145
    t48 = mul_uu(R1, arg_4);                                     // 091147
    t53 = (u16)(t48 >> 0x10) + local_1 + ((((u16)(t48) + local_2 >> 16) & 1)); // 09114A
    local_2 = (u16)(t48) + local_2;                              // 09114A
    local_1 = t53;                                               // 09114B
    t56 = mul_ss(R1, arg_5);                                     // 09114D
    local_1 = (u16)(t56) + local_1;                              // 09114F
L_091150:
    t63 = mul_ss(arg_3, arg_4);                                  // 091152
    local_1 = (u16)(t63) + local_1;                              // 091154
    R1 = local_4;                                                // 091156
    R2 = local_3;                                                // 091156
    return;                                                     // 091156
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091157(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 091157
    t1 = mem[(u16)(SP_entry - 1 + 7)];                           // 091160
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 6)]; // 091160
    mem[(u16)(SP_entry - 1 - 4)] = t1;                           // 091161
    t3 = mem[(u16)(SP_entry - 1 + 9)];                           // 091166
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 8)]; // 091166
    mem[(u16)(SP_entry - 1 - 2)] = t3;                           // 091167
    R1 = F_088675(local_6, local_5, local_4, local_3);           // 091168
    if (R1 == 0) goto L_091170;     // 09116C
    R1 = 0xFFF5;                                                 // 09116F
    return;                                                     // 09116F
L_091170:
    t6 = arg_1;                                                  // 091175
    local_5 = arg_0;                                             // 091175
    local_4 = t6;                                                // 091176
    local_3 = 1;                                                 // 09117A
    R1 = F_08FD90(local_5, local_4);                             // 09117B
    local_2 = R1;                                                // 09117E
    mem[((arg_1 + (arg_0 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] = mem[((arg_1 + (arg_0 >= 0xFFFE) & 0x3F) << 0x10) + (u16)(arg_0 + 2)] | 1; // 09118B
    t17 = arg_1;                                                 // 091190
    local_6 = arg_0;                                             // 091190
    local_5 = t17;                                               // 091191
    t19 = arg_3;                                                 // 091196
    local_4 = arg_2;                                             // 091196
    local_3 = t19;                                               // 091197
    R1 = F_08747E(local_6, local_5, local_4, local_3);           // 091198
    local_1 = R1;                                                // 09119B
    if (!((s16)R1 < 0)) goto L_0911A1;     // 09119D
    R1 = local_1;                                                // 0911A0
    return;                                                     // 0911A0
L_0911A1:
    R1 = 0;                                                      // 0911A3
    return;                                                     // 0911A3
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0911A4(void)
{
    frame_0 = BP;                                                // 0911A4
    mem[(u16)(SP_entry - 1 - 8)] = 0xC9CF;                       // 0911AA
    mem[(u16)(SP_entry - 1 - 7)] = 9;                            // 0911AC
    mem[(u16)(SP_entry - 1 - 6)] = 0x45A0;                       // 0911AF
    mem[(u16)(SP_entry - 1 - 5)] = 0;                            // 0911B1
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 0911B3
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0911B5
    mem[(u16)(SP_entry - 1 - 2)] = 0x13;                         // 0911B7
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0911B9
L_0911BA:
    local_1 = mem[((local_8 + local_4 + (((local_9 + local_5 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_9 + local_5)]; // 0911C2
    t13 = local_5;                                               // 0911CB
    t14 = local_4;                                               // 0911CB
    mem[((local_6 + local_4 + (((local_7 + local_5 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_7 + local_5)] = local_1; // 0911CB
    local_4 = t14 + (t13 >= 0xFFFF);                             // 0911CE
    local_5 = t13 + 1;                                           // 0911CF
    t21 = local_3 - 1;                                           // 0911D4
    t22 = local_2 + 0xFFFF + (local_3 >= 1);                     // 0911D4
    local_2 = local_2 + 0xFFFF + (local_3 >= 1);                 // 0911D4
    local_3 = t21;                                               // 0911D5
    if ((u16)(t22) != 0) goto L_0911BA;     // 0911D7
    if (local_3 != 0) goto L_0911BA;     // 0911DA
    g_459A = 0x45A0;                                             // 0911E1
    g_459B = 0;                                                  // 0911E2
    g_4598 = 0xFFFF;                                             // 0911E7
    g_4599 = 0xFFFF;                                             // 0911EC
    R2 = 0x45A0;                                                 // 0911EE
    return;                                                     // 0911EE
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0911EF(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0911EF
    if ((mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] & 0xFC00) == 0xD800) goto L_091207;     // 0911FA
    t0 = arg_3 & 0x3F;                                           // 091203
    t4 = arg_2;                                                  // 091203
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = mem[((arg_1 & 0x3F) << 0x10) + arg_0]; // 091203
    mem[((t0 + (t4 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t4 + 1)] = 0; // 091204
    R1 = 1;                                                      // 091206
    R2 = 0;                                                      // 091206
    return;                                                     // 091206
L_091207:
    t8 = ((arg_1 + (arg_0 >= 0xFFFF) >> 16) & 1);                // 09120D
    t10 = arg_0;                                                 // 09120D
    t11 = arg_1;                                                 // 09120D
    t13 = arg_1 + (arg_0 >= 0xFFFF);                             // 09120D
    t14 = (s16)arg_1 + (arg_0 >= 0xFFFF) < 0;                    // 09120D
    arg_0 = arg_0 + 1;                                           // 09120D
    arg_1 = t13;                                                 // 09120E
    t16 = t8;                                                    // 091212
    t17 = t11 & 0x3F;                                            // 091212
    t18 = 0;                                                     // 091212
    t19 = t10;                                                   // 091212
    t20 = t11;                                                   // 091212
    t21 = mem[((t11 & 0x3F) << 0x10) + t10];                     // 091212
    t22 = 0xA;                                                   // 091212
    t23 = t14;                                                   // 091212
    t24 = 0;                                                     // 091212
    R1 = t19;                                                    // 091212
    R2 = t20;                                                    // 091212
    R3 = t21;                                                    // 091212
    R4 = t22;                                                    // 091212
    flag_N = t18;                                                // 091212
    flag_Z = t24;                                                // 091212
    flag_S = t23;                                                // 091212
    flag_C = t16;                                                // 091212
    DS = t17;                                                    // 091212
    R3 = lsft_lsl(R3, R4);  /* exact: 091212 */                  // 091212
    t26 = arg_3 & 0x3F;                                          // 091217
    t29 = arg_2;                                                 // 091217
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = R3;                  // 091217
    mem[((t26 + (t29 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t29 + 1)] = 1; // 091218
    if ((mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0xFC00) == 0xDC00) goto L_091225;     // 091221
    R1 = 0xFEFE;                                                 // 091224
    return;                                                     // 091224
L_091225:
    t33 = arg_3 & 0x3F;                                          // 091235
    t36 = (mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0x3FF) + mem[((arg_3 & 0x3F) << 0x10) + arg_2]; // 091235
    t37 = mem[(((arg_3 & 0x3F) + (arg_2 == 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_2 + 1)] + ((((mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0x3FF) + mem[((arg_3 & 0x3F) << 0x10) + arg_2] >> 16) & 1)); // 091235
    t38 = arg_2;                                                 // 091235
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = (mem[((arg_1 & 0x3F) << 0x10) + arg_0] & 0x3FF) + mem[((arg_3 & 0x3F) << 0x10) + arg_2]; // 091235
    mem[((t33 + (t38 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t38 + 1)] = t37; // 091236
    R1 = 2;                                                      // 091238
    R2 = t36;                                                    // 091238
    return;                                                     // 091238
}

// prologue, 5 caller(s); register inputs: -; may write: R2
void F_091239(void)
{
    frame_0 = BP;                                                // 091239
    goto *((CS << 0x10) + ((mem[(u16)(SP_entry - 1 + 8)] >> 4) + 0x123E));  /* computed jump */ // 09123D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091282(void)
{
    frame_0 = BP;                                                // 091282
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091285
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091285
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091286(void)
{
    frame_0 = BP;                                                // 091286
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091289
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091289
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_09128A(void)
{
    frame_0 = BP;                                                // 09128A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09128D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09128D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_09128E(void)
{
    frame_0 = BP;                                                // 09128E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091291
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091291
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091292(void)
{
    frame_0 = BP;                                                // 091292
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091295
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091295
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091296(void)
{
    frame_0 = BP;                                                // 091296
    g_50F3 = mem[(u16)(SP_entry - 1 + 4)];                       // 09129D
    g_50F4 = 1;                                                  // 0912A2
    R1 = F_07976E();                                             // 0912A3
    g_50E3 = R1;                                                 // 0912A8
    g_50E4 = R2;                                                 // 0912A9
    t1 = mem[(u16)(SP_entry - 1 + 2)];                           // 0912AA
    goto *(((t1 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0912AA
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R4
void F_0912AB(void)
{
    frame_0 = BP;                                                // 0912AB
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0912B2
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0912B2
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_0912B3(void)
{
    frame_0 = BP;                                                // 0912B3
    g_50F4 = 0;                                                  // 0912BA
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0912BB
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0912BB
}

// prologue, 1 caller(s); register inputs: -; may write: R3 R4
void F_0912BC(void)
{
    frame_0 = BP;                                                // 0912BC
    g_50F4 = g_50F4 + 1;                                         // 0912C7
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 0912C8
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0912C8
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0912C9(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 0912C9
    t1 = (mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE8) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE7) & 0x3F; // 0912D3
    t3 = mem[(u16)(SP_entry - 1 + 4)] + 0x19;                    // 0912D3
    mem[(u16)(SP_entry - 1 - 1)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE8) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x18)]; // 0912D3
    t9 = (mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFE0) & 0x3F; // 0912DB
    t12 = mem[(u16)(SP_entry - 1 + 4)] + 0x20;                   // 0912DB
    t13 = mem[(t1 << 0x10) + t3];                                // 0912DB
    mem[(u16)(SP_entry - 1)] = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFE1) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0x1F)]; // 0912DB
    R3 = mem[(t9 << 0x10) + t12];                                // 0912DE
    R4 = t13;                                                    // 0912DE
    if (t13 < mem[(t9 << 0x10) + t12]) goto L_0912E8;     // 0912DE
    if (R4 != R3) goto L_0912E5;     // 0912E0
    if (local_2 < local_1) goto L_0912E8;     // 0912E4
L_0912E5:
    R1 = 0;                                                      // 0912E7
    return;                                                     // 0912E7
L_0912E8:
    t19 = arg_1;                                                 // 0912ED
    local_5 = arg_0;                                             // 0912ED
    local_4 = t19;                                               // 0912EE
    local_3 = 2;                                                 // 0912F2
    R1 = F_07F7CF(local_5, local_4);                             // 0912F3
    if (R1 == 0) goto L_0912FB;     // 0912F7
    R1 = 0xFFE4;                                                 // 0912FA
    return;                                                     // 0912FA
L_0912FB:
    t22 = arg_1 + (arg_0 >= 0xFFE8) & 0x3F;                      // 091307
    t25 = mem[(((arg_1 + (arg_0 >= 0xFFE1) & 0x3F) + (arg_0 == 0xFFE0) & 0x3F) << 0x10) + (u16)(arg_0 + 0x20)]; // 091307
    t27 = arg_0 + 0x18;                                          // 091307
    mem[((arg_1 + (arg_0 >= 0xFFE8) & 0x3F) << 0x10) + (u16)(arg_0 + 0x18)] = mem[((arg_1 + (arg_0 >= 0xFFE1) & 0x3F) << 0x10) + (u16)(arg_0 + 0x1F)]; // 091307
    mem[((t22 + (t27 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t27 + 1)] = t25; // 091308
    R1 = 0;                                                      // 09130B
    R2 = t25;                                                    // 09130B
    return;                                                     // 09130B
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_09130C(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 09130C
    F_090624();                                                  // 091310
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091317
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091317
    mem[(u16)(SP_entry - 1 - 2)] = t1;                           // 091318
    R1 = F_087FF9();                                             // 091319
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 09131C
    mem[(u16)(SP_entry - 1 + 5)] = R2;                           // 09131D
    mem[(u16)(SP_entry - 1)] = R1;                               // 09131E
    if (R2 != 0) goto L_091329;     // 091320
    if (local_1 != 0) goto L_091329;     // 091323
    F_090628();                                                  // 091324
    R1 = 0xFFFF;                                                 // 091328
    return;                                                     // 091328
L_091329:
    t4 = arg_1;                                                  // 09132E
    local_4 = arg_0;                                             // 09132E
    local_3 = t4;                                                // 09132F
    R1 = F_0779F0(local_4, local_3);                             // 091330
    local_2 = R1;                                                // 091332
    t5 = arg_0;                                                  // 091337
    t6 = arg_1;                                                  // 091337
    local_4 = arg_0;                                             // 091337
    local_3 = t6;                                                // 091338
    R2 = t5;                                                     // 091339
    F_087FFF();  /* register inputs: R1 R2 */                    // 091339
    F_090628();                                                  // 09133C
    if (!((s16)local_2 < 0)) goto L_09134B;     // 091340
    local_3 = local_2;                                           // 091345
    R1 = F_091DFE(local_3);                                      // 091346
    R1 = 0xFFFF;                                                 // 09134A
    return;                                                     // 09134A
L_09134B:
    R1 = 0;                                                      // 09134D
    return;                                                     // 09134D
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_09134E(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 09134E
    F_090624();                                                  // 091352
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091359
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091359
    mem[(u16)(SP_entry - 1 - 2)] = t1;                           // 09135A
    R1 = F_087FF9();                                             // 09135B
    mem[(u16)(SP_entry - 1 + 4)] = R1;                           // 09135E
    mem[(u16)(SP_entry - 1 + 5)] = R2;                           // 09135F
    mem[(u16)(SP_entry - 1)] = R1;                               // 091360
    if (R2 != 0) goto L_09136B;     // 091362
    if (local_1 != 0) goto L_09136B;     // 091365
    F_090628();                                                  // 091366
    R1 = 0xFFFF;                                                 // 09136A
    return;                                                     // 09136A
L_09136B:
    t4 = arg_1;                                                  // 091370
    local_4 = arg_0;                                             // 091370
    local_3 = t4;                                                // 091371
    R1 = F_089C36(local_4, local_3);                             // 091372
    local_2 = R1;                                                // 091374
    t5 = arg_0;                                                  // 091379
    t6 = arg_1;                                                  // 091379
    local_4 = arg_0;                                             // 091379
    local_3 = t6;                                                // 09137A
    R2 = t5;                                                     // 09137B
    F_087FFF();  /* register inputs: R1 R2 */                    // 09137B
    F_090628();                                                  // 09137E
    if (!((s16)local_2 < 0)) goto L_09138D;     // 091382
    local_3 = local_2;                                           // 091387
    R1 = F_091DFE(local_3);                                      // 091388
    R1 = 0xFFFF;                                                 // 09138C
    return;                                                     // 09138C
L_09138D:
    R1 = 0;                                                      // 09138F
    return;                                                     // 09138F
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0913D2(void)
{
    frame_0 = BP;                                                // 0913D2
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 0913DA
    R1 = F_091B7C(local_4);                                      // 0913DB
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 0913DE
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 0913DF
    mem[(u16)(SP_entry - 1)] = R1;                               // 0913E0
    if (R2 != 0) goto L_0913EA;     // 0913E2
    if (local_1 != 0) goto L_0913EA;     // 0913E5
    R1 = 0xFFFA;                                                 // 0913E9
    R2 = 0xFFFF;                                                 // 0913E9
    return;                                                     // 0913E9
L_0913EA:
    R1 = mem[((local_2 + (local_3 >= 0xFFE8) & 0x3F) << 0x10) + (u16)(local_3 + 0x18)]; // 0913F2
    R2 = mem[(((local_2 + (local_3 >= 0xFFE8) & 0x3F) + (local_3 == 0xFFE7) & 0x3F) << 0x10) + (u16)(local_3 + 0x19)]; // 0913F2
    return;                                                     // 0913F2
}

// call, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091414(void)
{
    frame_0 = BP;                                                // 091414
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 + 4)]; // 09141C
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 091421
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1 + 5)]; // 091421
    mem[(u16)(SP_entry - 1 - 5)] = t2;                           // 091422
    t4 = mem[(u16)(SP_entry - 1 + 8)];                           // 091427
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 7)]; // 091427
    mem[(u16)(SP_entry - 1 - 3)] = t4;                           // 091428
    mem[(u16)(SP_entry - 1 - 2)] = 6;                            // 09142C
    R1 = F_07112A(local_8, local_7, local_6, local_5, local_4);  // 09142D
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 091430
    mem[(u16)(SP_entry - 1)] = R2;                               // 091431
    t5 = mem[(u16)(SP_entry - 1 + 2)];                           // 091433
    goto *(((t5 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091433
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R4
void F_09148C(void)
{
    frame_0 = BP;                                                // 09148C
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091493
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091493
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091494(void)
{
    frame_0 = BP;                                                // 091494
    if (g_4EE4 != 0) goto L_0914B6;     // 09149C
    g_4EE4 = 1;                                                  // 0914A1
    local_2 = 0xAE45;                                            // 0914A8
    local_1 = 9;                                                 // 0914A9
    R1 = F_06F99C();                                             // 0914AA
    local_2 = 0xCAAC;                                            // 0914B1
    local_1 = 9;                                                 // 0914B2
    R1 = F_07C33E(local_2, local_1);                             // 0914B3
L_0914B6:
    R1 = F_06F9B3();  /* register inputs: R2 */                  // 0914B6
    if (R1 != 0) goto L_0914C5;     // 0914B9
    local_2 = 0xADF9;                                            // 0914C0
    local_1 = 9;                                                 // 0914C1
    R1 = F_06F99C();                                             // 0914C2
L_0914C5:
    if (g_437E != 0x1000) goto L_0914D3;     // 0914CB
    R1 = F_06F9A9();                                             // 0914CC
    g_4371 = 0x16;                                               // 0914D2
L_0914D3:
    return;                                                     // 0914D3
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0914D4(u16 arg_0)
{
    frame_0 = BP;                                                // 0914D4
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0914DB
    t2 = mem[(u16)(SP_entry - 1 + 5)] & 0x8000;                  // 0914DB
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)] & 0x8000; // 0914DB
    mem[(u16)(SP_entry - 1 - 1)] = t1 & 0x7F | 0x80;             // 0914E0
    R2 = t2;                                                     // 0914E5
    R3 = t1 & 0x7F80;                                            // 0914E5
    if ((t1 & 0x7F80) > 0x4680) goto L_091505;     // 0914E5
    if (R3 < 0x3F80) goto L_09150F;     // 0914E8
    R2 = local_2;                                                // 0914F0
    R4 = ((s16)((u16)((u16)~R3 + 0x4B01)) >> 7);                 // 0914F0
    if ((s16)((u16)(((s16)((u16)((u16)~R3 + 0x4B01)) >> 7))) < 0) goto L_0914F8;     // 0914F0
    local_3 = R4;                                                // 0914F1
    t5 = arg_0;                                                  // 0914F3
    mem[(u16)(SP_entry + 0xFFFD - 1)] = R2;                      // 0914F3
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1)] = t5;                  // 0914F3
    R1 = F_091F6E(local_5, local_4, local_3);                    // 0914F4
    goto L_0914FF;                                         // 0914F7
L_0914F8:
    local_3 = (u16)~R4 + 1;                                      // 0914F9
    t8 = arg_0;                                                  // 0914FB
    mem[(u16)(SP_entry + 0xFFFD - 1)] = R2;                      // 0914FB
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1)] = t8;                  // 0914FB
    R1 = F_091F64(local_5, local_4, local_3);                    // 0914FC
L_0914FF:
    if (local_1 != 0x8000) goto L_091510;     // 091502
    R1 = (u16)~R1 + 1;                                           // 091504
    goto L_091510;                                         // 091504
L_091505:
    if (local_1 == 0x8000) goto L_09150C;     // 091508
    R1 = 0x7FFF;                                                 // 09150B
    goto L_091510;                                         // 09150B
L_09150C:
    R1 = 0x8000;                                                 // 09150E
    goto L_091510;                                         // 09150E
L_09150F:
    R1 = 0;                                                      // 09150F
L_091510:
    return;                                                     // 091512
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_091513(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 091513
    if ((s16)mem[(u16)(SP_entry - 1 + 6)] < 0) goto L_091529;     // 091518
    if ((s16)arg_2 > (s16)4) goto L_091529;     // 09151B
    mem[(((u16)(((s16)arg_2 >> 0xF)) + arg_1 + (((arg_2 + arg_0 >> 16) & 1)) + ((u16)(arg_2 + arg_0) >= 0xFFFF) & 0x3F) << 0x10) + (u16)(arg_2 + arg_0 + 1)] = arg_3; // 091527
    goto L_091550;                                         // 091528
L_091529:
    if ((s16)arg_2 <= (s16)4) goto L_09153D;     // 09152B
    if ((s16)arg_2 > (s16)0xA) goto L_09153D;     // 09152E
    mem[(((u16)(((s16)((u16)(arg_2 - 5)) >> 0xF)) + arg_1 + ((((u16)(arg_2 - 5) + arg_0 >> 16) & 1)) + ((u16)(arg_2 + 0xFFFB + arg_0) >= 0xFFF7) & 0x3F) << 0x10) + (u16)(arg_2 + 0xFFFB + arg_0 + 9)] = arg_3; // 09153B
    goto L_091550;                                         // 09153C
L_09153D:
    if ((s16)arg_2 <= (s16)0xA) goto L_091550;     // 09153F
    if ((s16)arg_2 > (s16)0xC) goto L_091550;     // 091542
    mem[(((u16)(((s16)((u16)(arg_2 - 0xB)) >> 0xF)) + arg_1 + ((((u16)(arg_2 - 0xB) + arg_0 >> 16) & 1)) + ((u16)(arg_2 + 0xFFF5 + arg_0) >= 0xFFF0) & 0x3F) << 0x10) + (u16)(arg_2 + 0xFFF5 + arg_0 + 0x10)] = arg_3; // 09154F
L_091550:
    return;                                                     // 091550
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0915CB(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 0915CB
    R3 = mem[(u16)(SP_entry - 1 + 5)];                           // 0915D1
    R4 = mem[(u16)(SP_entry - 1 + 4)];                           // 0915D1
    if (mem[(u16)(SP_entry - 1 + 5)] > 0) goto L_0915DE;     // 0915D1
    if (R3 != 0) goto L_0915D7;     // 0915D3
    if (R4 > 0xFFFF) goto L_0915DE;     // 0915D6
L_0915D7:
    t2 = arg_0;                                                  // 0915DB
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = arg_0;               // 0915DB
    R1 = 1;                                                      // 0915DD
    R2 = t2;                                                     // 0915DD
    return;                                                     // 0915DD
L_0915DE:
    R3 = arg_1;                                                  // 0915E1
    R4 = arg_0;                                                  // 0915E1
    if (arg_1 > 0x1F) goto L_091605;     // 0915E1
    if (R3 != 0x1F) goto L_0915E7;     // 0915E3
    if (R4 > 0xFFFF) goto L_091605;     // 0915E6
L_0915E7:
    t12 = arg_2;                                                 // 0915F7
    t13 = arg_3;                                                 // 0915F7
    mem[((arg_3 & 0x3F) << 0x10) + arg_2] = ((arg_0 >> 2 | ((arg_1 & 0xF | SB >> 4) & 3) << 0xE) & 0x3F00) + (u16)((u16)((u16)(arg_1 - 1) << 4) << 2) - 0x2800; // 0915F7
    arg_2 = t12 + 1;                                             // 0915FA
    arg_3 = t13 + (t12 >= 0xFFFF);                               // 0915FB
    t19 = (arg_0 & 0x3FF) - 0x2400;                              // 091602
    mem[((t13 + (t12 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(t12 + 1)] = (arg_0 & 0x3FF) - 0x2400; // 091602
    R1 = 2;                                                      // 091604
    R2 = t19;                                                    // 091604
    return;                                                     // 091604
L_091605:
    R1 = 0xFEFD;                                                 // 091607
    return;                                                     // 091607
}

// table_09CA09, 0 caller(s); register inputs: -; may write: R1
void F_091608(void)
{
    frame_0 = BP;                                                // 091608
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09160C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09160C
}

// table_09CA09, 0 caller(s); register inputs: -; may write: R1
void F_09160D(void)
{
    frame_0 = BP;                                                // 09160D
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091611
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091611
}

// table_09CA09, 0 caller(s); register inputs: -; may write: R1 R4
void F_091612(u16 arg_0)
{
    frame_0 = BP;                                                // 091612
    if (mem[(u16)(SP_entry - 1 + 4)] <= 0x7F) goto L_09161B;     // 091618
    R1 = 0;                                                      // 09161A
    return;                                                     // 09161A
L_09161B:
    R1 = arg_0;                                                  // 09161C
    return;                                                     // 09161C
}

// table_09CA09, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_09161D(void)
{
    frame_0 = BP;                                                // 09161D
    t4 = mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)]; // 091626
    mem[(u16)(SP_entry - 1 - 1)] = mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]]; // 091626
    mem[(u16)(SP_entry - 1)] = t4;                               // 091627
    t8 = mem[(u16)(SP_entry - 1 + 5)] & 0x3F;                    // 091632
    t12 = mem[(((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) + (mem[(u16)(SP_entry - 1 + 4)] == 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)] + (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >= 0xFFFF); // 091632
    t13 = mem[(u16)(SP_entry - 1 + 4)];                          // 091632
    mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] = mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] + 1; // 091632
    mem[((t8 + (t13 == 0xFFFF) & 0x3F) << 0x10) + (u16)(t13 + 1)] = t12; // 091633
    if (mem[((mem[(u16)(SP_entry - 1)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1)]] <= 0x7F) goto L_09163E;     // 09163A
    R1 = 0;                                                      // 09163D
    return;                                                     // 09163D
L_09163E:
    R1 = mem[((local_1 & 0x3F) << 0x10) + local_2];              // 091643
    return;                                                     // 091643
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091644(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 091644
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 09164C
    R2 = mem[(u16)(SP_entry - 1 + 5)];                           // 09164C
    if (mem[(u16)(SP_entry - 1 + 6)] == 0) goto L_09166C;     // 09164C
    local_2 = 0;                                                 // 09164E
    local_1 = 0;                                                 // 09164F
    arg_1 = R2;                                                  // 091650
    arg_0 = R1;                                                  // 091651
L_091652:
    local_5 = arg_0;                                             // 091656
    local_4 = arg_1;                                             // 091658
    local_3 = arg_2;                                             // 09165C
    R1 = F_091C51(local_5, local_4, local_3);                    // 09165D
    if (R2 != 0) goto L_091664;     // 091661
    if (R1 == 0) goto L_09167A;     // 091663
L_091664:
    local_2 = R1;                                                // 091664
    local_1 = R2;                                                // 091665
    arg_1 = R2 + (R1 >= 0xFFFF);                                 // 091669
    arg_0 = R1 + 1;                                              // 09166A
    goto L_091652;                                         // 09166B
L_09166C:
    local_5 = R1;                                                // 09166F
    local_4 = R2;                                                // 091670
    local_3 = arg_2;                                             // 091674
    R1 = F_091C51(local_5, local_4, local_3);                    // 091675
    local_2 = R1;                                                // 091678
    local_1 = R2;                                                // 091679
L_09167A:
    R1 = local_2;                                                // 09167D
    R2 = local_1;                                                // 09167D
    return;                                                     // 09167D
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_09167E(void)
{
    frame_0 = BP;                                                // 09167E
    F_090624();                                                  // 091682
    mem[(u16)(SP_entry - 1 - 8)] = mem[(u16)(SP_entry - 1 + 4)]; // 091688
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 6)];     // 09168A
    t6 = mem[(u16)(SP_entry - 1 + 7)];                           // 091690
    t7 = mem[(u16)(SP_entry - 1 + 8)];                           // 091690
    mem[(u16)(SP_entry - 1 - 7)] = mem[(u16)(SP_entry - 1 + 5)]; // 091690
    mem[(u16)(SP_entry - 1 - 6)] = mem[(u16)(SP_entry - 1)];     // 091692
    mem[(u16)(SP_entry - 1 - 5)] = t6;                           // 091693
    mem[(u16)(SP_entry - 1 - 4)] = t7;                           // 091694
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 9)]; // 091698
    R1 = F_08E280(local_9, local_8, local_7, local_6, local_5);  // 091699
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 09169C
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 09169D
    F_090628();                                                  // 09169E
    R3 = mem[(u16)(SP_entry - 1 - 1)];                           // 0916A3
    R4 = mem[(u16)(SP_entry - 1 - 2)];                           // 0916A3
    if ((mem[(u16)(SP_entry - 1 - 1)] != 0) && (!((s16)mem[(u16)(SP_entry - 1 - 1)] < 0))) goto L_0916B3;     // 0916A3
    if (R3 != 0) goto L_0916A8;     // 0916A5
    if (R4 >= 0) goto L_0916B3;     // 0916A7
L_0916A8:
    local_4 = local_3;                                           // 0916AC
    R1 = F_091DFE(local_4);                                      // 0916AD
    R1 = 0xFFFF;                                                 // 0916B2
    R2 = 0xFFFF;                                                 // 0916B2
    return;                                                     // 0916B2
L_0916B3:
    R1 = local_3;                                                // 0916B6
    R2 = local_2;                                                // 0916B6
    return;                                                     // 0916B6
}

// call, 9 caller(s); register inputs: -; may write: R2
void F_0916B7(void)
{
    frame_0 = BP;                                                // 0916B7
    t0 = mem[(u16)(SP_entry - 1 + 8)] & 0x3F;                    // 0916BD
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 8)] & 0x3F; // 0916BD
    goto *((CS << 0x10) + (u16)((t0 >> 4) + 0x16BF));  /* computed jump */ // 0916BE
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0916F0(void)
{
    frame_0 = BP;                                                // 0916F0
    mem[(u16)(SP_entry - 1 - 4)] = SP_entry - 1 - 2;             // 0916FA
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 0916FB
    F_09064C();                                                  // 0916FC
    t0 = mem[(u16)(SP_entry - 1 - 2)] >= 0x7BC;                  // 09170A
    t1 = 0;                                                      // 09170A
    t2 = mem[(u16)(SP_entry - 1 - 1)] & 0x1F | (mem[(u16)(SP_entry - 1)] & 0xF) << 4 << 1; // 09170A
    t3 = 9;                                                      // 09170A
    t4 = mem[(u16)(SP_entry - 1 - 2)] - 0x7BC;                   // 09170A
    t5 = (s16)mem[(u16)(SP_entry - 1 - 2)] < (s16)0x7BC;         // 09170A
    t6 = (((SB << 4 | (mem[(u16)(SP_entry - 1)] & 0xF) >> 0xC) & 0xF) << 1 | (mem[(u16)(SP_entry - 1)] & 0xF) << 4 >> 0xF) & 0xF; // 09170A
    t7 = 0;                                                      // 09170A
    R1 = t2;                                                     // 09170A
    R3 = t3;                                                     // 09170A
    R4 = t4;                                                     // 09170A
    flag_N = t1;                                                 // 09170A
    flag_Z = t7;                                                 // 09170A
    flag_S = t5;                                                 // 09170A
    flag_C = t0;                                                 // 09170A
    SB = t6;                                                     // 09170A
    R4 = lsft_lsl(R4, R3);  /* exact: 09170A */                  // 09170A
    t8 = mem[(u16)(SP_entry - 1 + 2)];                           // 09170D
    goto *(((t8 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09170D
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_09170E(void)
{
    frame_0 = BP;                                                // 09170E
    t0 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 091713
    t1 = 0;                                                      // 091713
    t2 = 9;                                                      // 091713
    t3 = mem[(u16)(SP_entry - 1 + 4)];                           // 091713
    t4 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 091713
    t5 = 0;                                                      // 091713
    R3 = t2;                                                     // 091713
    R4 = t3;                                                     // 091713
    flag_N = t1;                                                 // 091713
    flag_Z = t5;                                                 // 091713
    flag_S = t4;                                                 // 091713
    flag_C = t0;                                                 // 091713
    R4 = lsft_lsr(R4, R3);  /* exact: 091713 */                  // 091713
    mem[((mem[(u16)(SP_entry - 1 + 6)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 5)]] = R4 + 0x7BC; // 091719
    mem[((mem[(u16)(SP_entry - 1 + 8)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 7)]] = mem[(u16)(SP_entry - 1 + 4)] >> 4 >> 1 & 0xF; // 091721
    mem[((mem[(u16)(SP_entry - 1 + 0xA)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 9)]] = mem[(u16)(SP_entry - 1 + 4)] & 0x1F; // 091727
    t24 = mem[(u16)(SP_entry - 1 + 2)];                          // 091728
    goto *(((t24 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091728
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091729(void)
{
    frame_0 = BP;                                                // 091729
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09172C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09172C
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_09172D(void)
{
    frame_0 = BP;                                                // 09172D
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091730
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091730
}

// call, 94 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091731(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 091731
    mem[(u16)(SP_entry - 1 - 2)] = 0x29BE;                       // 091738
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 091739
    t3 = (u16)(((s16)((u16)((u16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 4) << 2) + mem[(u16)(SP_entry - 1 + 4)])) >> 0xF)) + mem[(u16)(SP_entry - 1 - 1)] + ((((u16)((u16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 4) << 2) + mem[(u16)(SP_entry - 1 + 4)]) + mem[(u16)(SP_entry - 1 - 2)] >> 16) & 1)); // 091744
    mem[(u16)(SP_entry - 1 - 2)] = (u16)((u16)(mem[(u16)(SP_entry - 1 + 5)] << 4) << 2) + mem[(u16)(SP_entry - 1 + 4)] + mem[(u16)(SP_entry - 1 - 2)]; // 091744
    mem[(u16)(SP_entry - 1 - 1)] = t3;                           // 091745
L_091746:
    t9 = arg_2;                                                  // 09174C
    t10 = arg_3;                                                 // 09174C
    t12 = arg_3 + (arg_2 >= 0xFFFF);                             // 09174C
    arg_2 = arg_2 + 1;                                           // 09174C
    arg_3 = t12;                                                 // 09174D
    local_1 = mem[((t10 & 0x3F) << 0x10) + t9];                  // 091750
    if (local_1 == 0) goto L_09175F;     // 091753
    t22 = local_3;                                               // 091759
    t24 = local_2;                                               // 091759
    mem[((local_2 & 0x3F) << 0x10) + local_3] = local_1 - 0x20;  // 091759
    local_3 = t22 + 1;                                           // 09175C
    local_2 = t24 + (t22 >= 0xFFFF);                             // 09175D
    goto L_091746;                                         // 09175E
L_09175F:
    return;                                                     // 091760
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091761(void)
{
    frame_0 = BP;                                                // 091761
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 091768
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 09176D
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 5)]; // 09176D
    mem[(u16)(SP_entry - 1 - 3)] = t2;                           // 09176E
    t4 = mem[(u16)(SP_entry - 1 + 8)];                           // 091773
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 7)]; // 091773
    mem[(u16)(SP_entry - 1 - 1)] = t4;                           // 091774
    mem[(u16)(SP_entry - 1)] = 5;                                // 091778
    R1 = F_070BBE(local_6, local_5, local_4, local_3, local_2, local_1); // 091779
    t5 = mem[(u16)(SP_entry - 1 + 2)];                           // 09177C
    goto *(((t5 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09177C
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_09177D(void)
{
    frame_0 = BP;                                                // 09177D
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 091784
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 091789
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 5)]; // 091789
    mem[(u16)(SP_entry - 1 - 3)] = t2;                           // 09178A
    t4 = mem[(u16)(SP_entry - 1 + 8)];                           // 09178F
    mem[(u16)(SP_entry - 1 - 2)] = mem[(u16)(SP_entry - 1 + 7)]; // 09178F
    mem[(u16)(SP_entry - 1 - 1)] = t4;                           // 091790
    mem[(u16)(SP_entry - 1)] = 9;                                // 091794
    R1 = F_0832B9(local_6, local_5, local_4, local_3, local_2, local_1); // 091795
    t5 = mem[(u16)(SP_entry - 1 + 2)];                           // 091798
    goto *(((t5 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091798
}

// call, 18 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0917CF(u16 arg_0)
{
    frame_0 = BP;                                                // 0917CF
    R1 = mem[(u16)(SP_entry - 1 + 5)];                           // 0917D8
    R2 = mem[(u16)(SP_entry - 1 + 5)] & 0x8000;                  // 0917D8
    if ((mem[(u16)(SP_entry - 1 + 5)] & 0x8000) == 0x8000) goto L_091800;     // 0917D8
    local_2 = R1 & 0x7F | 0x80;                                  // 0917DD
    R3 = R1 & 0x7F80;                                            // 0917E2
    if ((R1 & 0x7F80) > 0x4700) goto L_0917FD;     // 0917E2
    if (R3 < 0x3F80) goto L_091800;     // 0917E5
    R2 = local_2;                                                // 0917ED
    R4 = ((s16)((u16)((u16)~R3 + 0x4B01)) >> 7);                 // 0917ED
    if ((s16)((u16)(((s16)((u16)((u16)~R3 + 0x4B01)) >> 7))) < 0) goto L_0917F5;     // 0917ED
    local_3 = R4;                                                // 0917EE
    t1 = arg_0;                                                  // 0917F0
    mem[(u16)(SP_entry + 0xFFFD - 1)] = R2;                      // 0917F0
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1)] = t1;                  // 0917F0
    R1 = F_091F6E(local_5, local_4, local_3);                    // 0917F1
    goto L_091801;                                         // 0917F4
L_0917F5:
    local_3 = (u16)~R4 + 1;                                      // 0917F6
    t4 = arg_0;                                                  // 0917F8
    mem[(u16)(SP_entry + 0xFFFD - 1)] = R2;                      // 0917F8
    mem[(u16)(SP_entry + 0xFFFD - 1 - 1)] = t4;                  // 0917F8
    R1 = F_091F64(local_5, local_4, local_3);                    // 0917F9
    goto L_091801;                                         // 0917FC
L_0917FD:
    R1 = 0xFFFF;                                                 // 0917FF
    goto L_091801;                                         // 0917FF
L_091800:
    R1 = 0;                                                      // 091800
L_091801:
    return;                                                     // 091803
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091804(void)
{
    frame_0 = BP;                                                // 091804
    mem[(u16)(SP_entry - 1 - 5)] = SP_entry - 1 - 3;             // 09180E
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 09180F
    F_090664();                                                  // 091810
    mem[(u16)(SP_entry - 1 - 5)] = SP_entry - 1 - 3;             // 091817
    mem[(u16)(SP_entry - 1 - 4)] = 0;                            // 091818
    R1 = F_091E28();                                             // 091819
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09181C
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09181C
}

// prologue, 0 caller(s); register inputs: -; may write: R2 R3 R4
void F_09181D(void)
{
    frame_0 = BP;                                                // 09181D
    t0 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 091822
    t1 = 0;                                                      // 091822
    t2 = 0xB;                                                    // 091822
    t3 = mem[(u16)(SP_entry - 1 + 4)];                           // 091822
    t4 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 091822
    t5 = 0;                                                      // 091822
    R3 = t2;                                                     // 091822
    R4 = t3;                                                     // 091822
    flag_N = t1;                                                 // 091822
    flag_Z = t5;                                                 // 091822
    flag_S = t4;                                                 // 091822
    flag_C = t0;                                                 // 091822
    R4 = lsft_lsr(R4, R3);  /* exact: 091822 */                  // 091822
    mem[((mem[(u16)(SP_entry - 1 + 6)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 5)]] = R4; // 091826
    mem[((mem[(u16)(SP_entry - 1 + 8)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 7)]] = mem[(u16)(SP_entry - 1 + 4)] >> 4 >> 1 & 0x3F; // 09182E
    mem[((mem[(u16)(SP_entry - 1 + 0xA)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 9)]] = (mem[(u16)(SP_entry - 1 + 4)] & 0x1F) << 1; // 091835
    t25 = mem[(u16)(SP_entry - 1 + 2)];                          // 091836
    goto *(((t25 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091836
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091869(void)
{
    frame_0 = BP;                                                // 091869
    mem[(u16)(SP_entry - 1)] = 0xD;                              // 091870
    F_062CBE();                                                  // 091871
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091874
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091874
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091893(void)
{
    frame_0 = BP;                                                // 091893
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091896
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091896
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091897(void)
{
    frame_0 = BP;                                                // 091897
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 09189A
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 09189A
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_09189B(void)
{
    frame_0 = BP;                                                // 09189B
    mem[(u16)(SP_entry - 1)] = 0xB;                              // 0918A2
    F_062CBE();                                                  // 0918A3
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0918A6
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0918A6
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0918C5(void)
{
    frame_0 = BP;                                                // 0918C5
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0918C8
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0918C8
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_0918C9(void)
{
    frame_0 = BP;                                                // 0918C9
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 0918CC
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 0918CC
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091931(void)
{
    frame_0 = BP;                                                // 091931
    mem[(u16)(SP_entry - 1)] = 0;                                // 091936
L_091937:
    if ((s16)local_1 > (s16)0xA) goto L_091960;     // 091939
    if (mem[(((u16)(((s16)local_1 >> 0xF)) + arg_3 + (((local_1 + arg_2 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + arg_2)] == 0x3F) goto L_09195C;     // 091944
    if (mem[(((u16)(((s16)local_1 >> 0xF)) + arg_1 + (((local_1 + arg_0 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + arg_0)] == mem[(((u16)(((s16)local_1 >> 0xF)) + arg_3 + (((local_1 + arg_2 >> 16) & 1)) & 0x3F) << 0x10) + (u16)(local_1 + arg_2)]) goto L_09195C;     // 091958
    R1 = 0xFFFF;                                                 // 09195B
    return;                                                     // 09195B
L_09195C:
    local_1 = local_1 + 1;                                       // 09195E
    goto L_091937;                                         // 09195F
L_091960:
    R1 = 0;                                                      // 091962
    return;                                                     // 091962
}

// prologue, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_0919C5(void)
{
    frame_0 = BP;                                                // 0919C5
    R1 = F_083D1A();                                             // 0919C8
    mem[(u16)(SP_entry - 1)] = 0;                                // 0919CE
    R1 = F_06FD32(local_1);                                      // 0919CF
    mem[(u16)(SP_entry - 1)] = 1;                                // 0919D4
    R1 = F_06FD32(local_1);                                      // 0919D5
    R1 = F_08E687();                                             // 0919D8
    R1 = F_091DD3();                                             // 0919DA
    R1 = F_083F03();                                             // 0919DC
    g_551B = R1;                                                 // 0919E1
    mem[(u16)(SP_entry - 1)] = g_551B;                           // 0919E9
    R1 = F_05DEF5();                                             // 0919EA
    if (mem[(u16)(SP_entry - 1 + 4)] == 0) goto L_0919F3;     // 0919EF
    R1 = F_05D1D2();                                             // 0919F0
    goto L_0919F5;                                         // 0919F2
L_0919F3:
    R1 = F_05DECB();                                             // 0919F3
L_0919F5:
    return;                                                     // 0919F5
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_0919F6(void)
{
    frame_0 = BP;                                                // 0919F6
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 0919FB
    R4 = mem[(u16)(SP_entry - 1 + 4)];                           // 0919FE
    flag_Z = mem[(u16)(SP_entry - 1 + 4)] == 0;                  // 0919FE
    if ((mem[(u16)(SP_entry - 1 + 4)] != 0) && (!((s16)mem[(u16)(SP_entry - 1 + 4)] < 0))) goto L_091A07;     // 0919FE
    if (flag_Z) goto L_091A20;     // 0919FF
    cond_091A00 = (u16)~R4 == 0x7FFF;                            // 091A03
    R4 = (u16)~R4 + 1;                                           // 091A03
    if (cond_091A00) goto L_091A1C;     // 091A03
    local_2 = 0x8000;                                            // 091A06
L_091A07:
    R2 = exp(R4);  /* exact: 091A07 */                           // 091A07
    local_1 = (u16)((u16)((u16)((u16)~R2 + 0xF) << 4) << 3) + 0x3F80; // 091A10
    t0 = (u16)((u16)((u16)((u16)~R2 + 0xF) << 4) << 3) >= 0xC080; // 091A13
    t1 = 0;                                                      // 091A13
    t2 = R2 + 9;                                                 // 091A13
    t3 = R4;                                                     // 091A13
    t4 = 0;                                                      // 091A13
    t5 = (s16)(u16)((u16)((u16)((u16)~R2 + 0xF) << 4) << 3) < (s16)-0x3F80; // 091A13
    t6 = (((SB << 4 | (u16)((u16)~R2 + 0xF) >> 0xC) & 0xF) << 3 | (u16)((u16)((u16)~R2 + 0xF) << 4) >> 0xD) & 0xF; // 091A13
    t7 = 1;                                                      // 091A13
    R1 = t2;                                                     // 091A13
    R3 = t3;                                                     // 091A13
    R4 = t4;                                                     // 091A13
    flag_N = t1;                                                 // 091A13
    flag_Z = t7;                                                 // 091A13
    flag_S = t5;                                                 // 091A13
    flag_C = t0;                                                 // 091A13
    SB = t6;                                                     // 091A13
    R4 = lsft_lsl(R4, R1);  /* exact: 091A13 */                  // 091A13
    R3 = lsft_lslor(R3, R1);  /* exact: 091A14 */                // 091A14
    R1 = R3;                                                     // 091A1B
    R2 = R4 & 0x7F | local_1 | local_2;                          // 091A1B
    goto L_091A22;                                         // 091A1B
L_091A1C:
    R1 = 0;                                                      // 091A1F
    R2 = 0xC700;                                                 // 091A1F
    goto L_091A22;                                         // 091A1F
L_091A20:
    R1 = 0;                                                      // 091A21
    R2 = 0;                                                      // 091A21
L_091A22:
    return;                                                     // 091A24
}

// call, 14 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091A25(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    frame_0 = BP;                                                // 091A25
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091A2B
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 4)];     // 091A2B
    t7 = mem[(u16)(SP_entry - 1 + 6)] - 1;                       // 091A33
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 7)] + 0xFFFF + (mem[(u16)(SP_entry - 1 + 6)] >= 1); // 091A33
    R3 = t7;                                                     // 091A33
    R4 = t1;                                                     // 091A33
L_091A34:
    t12 = arg_5 + 0xFFFF + (arg_4 >= 1);                         // 091A3A
    arg_4 = arg_4 - 1;                                           // 091A3A
    arg_5 = t12;                                                 // 091A3B
    if (t12 != 0xFFFF) goto L_091A43;     // 091A3E
    if (arg_4 == 0xFFFF) goto L_091A50;     // 091A42
L_091A43:
    t18 = local_2 + (R3 >= 0xFFFF);                              // 091A46
    local_2 = local_2 + (R3 >= 0xFFFF);                          // 091A46
    t23 = local_1;                                               // 091A4B
    mem[((R4 & 0x3F) << 0x10) + local_1] = mem[((t18 & 0x3F) << 0x10) + (u16)(R3 + 1)]; // 091A4B
    local_1 = t23 + 1;                                           // 091A4E
    R3 = R3 + 1;                                                 // 091A4F
    R4 = R4 + (t23 >= 0xFFFF);                                   // 091A4F
    goto L_091A34;                                         // 091A4F
L_091A50:
    R1 = arg_0;                                                  // 091A53
    R2 = arg_1;                                                  // 091A53
    return;                                                     // 091A53
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091A54(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    frame_0 = BP;                                                // 091A54
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091A5C
    R1 = F_091B7C(local_4);                                      // 091A5D
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 091A60
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 091A61
    mem[(u16)(SP_entry - 1)] = R1;                               // 091A62
    if (R2 != 0) goto L_091A6B;     // 091A64
    if (local_1 != 0) goto L_091A6B;     // 091A67
    R1 = 0xFFFA;                                                 // 091A6A
    return;                                                     // 091A6A
L_091A6B:
    mem[((arg_2 & 0x3F) << 0x10) + arg_1] = mem[((local_2 + (local_3 >= 0xFFEA) & 0x3F) << 0x10) + (u16)(local_3 + 0x16)]; // 091A74
    t14 = mem[((local_2 + (local_3 >= 0xFFEB) & 0x3F) << 0x10) + (u16)(local_3 + 0x15)]; // 091A7E
    mem[((arg_4 & 0x3F) << 0x10) + arg_3] = mem[((local_2 + (local_3 >= 0xFFEB) & 0x3F) << 0x10) + (u16)(local_3 + 0x15)]; // 091A7E
    R1 = 0;                                                      // 091A81
    R2 = t14;                                                    // 091A81
    return;                                                     // 091A81
}

// call, 2 caller(s); register inputs: R1 R2; may write: R1 R2 R3 R4
void F_091A82(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    frame_0 = BP;                                                // 091A82
    mem[(u16)(SP_entry - 1)] = R2;                               // 091A86
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 091A87
    t2 = mem[(u16)(SP_entry - 1 + 4)];                           // 091A8C
    t3 = mem[(u16)(SP_entry - 1 + 5)];                           // 091A8C
    mem[(u16)(SP_entry - 1 - 4)] = mem[(u16)(SP_entry - 1 + 8)] + 1; // 091A8C
    R1 = t2;                                                     // 091A8C
    R2 = t3;                                                     // 091A8C
L_091A8D:
    t8 = local_2 << 1;                                           // 091A92
    t10 = (((((SB << 1 | local_2 >> 0xF) & 0xF) << 3 | local_1 >> 0xD) & 0xF) << 1 | local_1 >> 0xF) & 0xF; // 091A92
    local_1 = local_1 << 1 | ((((SB << 1 | local_2 >> 0xF) & 0xF) << 3 | local_1 >> 0xD) & 0xF) >> 3; // 091A92
    local_2 = t8;                                                // 091A93
    R3 = arg_2;                                                  // 091A97
    R4 = arg_3;                                                  // 091A97
    flag_Z = R2 == arg_3;                                        // 091A97
    flag_C = R2 >= arg_3;                                        // 091A97
    SB = t10;                                                    // 091A97
    if (R2 < arg_3) goto L_091AA0;     // 091A97
    if ((flag_Z == 0) && (flag_C)) goto L_091A9B;     // 091A98
    if (R1 < R3) goto L_091AA0;     // 091A9A
L_091A9B:
    local_2 = local_2 | 1;                                       // 091A9F
    t15 = R1;                                                    // 091A9F
    R1 = t15 - R3;                                               // 091A9F
    R2 = R2 + (u16)~R4 + (t15 >= R3);                            // 091A9F
L_091AA0:
    t18 = arg_4 - 1;                                             // 091AA5
    arg_4 = arg_4 - 1;                                           // 091AA5
    t21 = R1;                                                    // 091AA7
    R1 = t21 << 1;                                               // 091AA7
    t22 = R2;                                                    // 091AA7
    R2 = t22 << 1 | ((((SB << 1 | t21 >> 0xF) & 0xF) << 3 | R4 >> 0xD) & 0xF) >> 3; // 091AA7
    SB = (((((SB << 1 | t21 >> 0xF) & 0xF) << 3 | R4 >> 0xD) & 0xF) << 1 | t22 >> 0xF) & 0xF; // 091AA7
    if (!((s16)t18 < 0)) goto L_091A8D;     // 091AA7
    local_6 = R2;                                                // 091AA8
    mem[(u16)(SP_entry + 0xFFFA - 1)] = R1;                      // 091AA8
    R1 = F_091F6E(local_7, local_6, local_5);                    // 091AA9
    return;                                                     // 091AAD
}

// prologue, 1 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091B06(void)
{
    frame_0 = BP;                                                // 091B06
    mem[(u16)(SP_entry - 1 - 1)] = 0xC6D4;                       // 091B0F
    mem[(u16)(SP_entry - 1)] = 9;                                // 091B10
    R1 = F_0786F4(local_2, local_1);                             // 091B11
    R1 = F_07DC4A();                                             // 091B14
    mem[(u16)(SP_entry - 1 - 1)] = 0xC6E5;                       // 091B1C
    mem[(u16)(SP_entry - 1)] = 9;                                // 091B1D
    R1 = F_09130C(local_2, local_1);                             // 091B1E
    R1 = F_07DC5E();                                             // 091B21
    mem[(u16)(SP_entry - 1 - 1)] = 0xC6F2;                       // 091B29
    mem[(u16)(SP_entry - 1)] = 9;                                // 091B2A
    R1 = F_0786F4(local_2, local_1);                             // 091B2B
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091B2E
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091B2E
}

// call, 4 caller(s); register inputs: R1 R2; may write: R1 R2 R3 R4
void F_091B2F(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    frame_0 = BP;                                                // 091B2F
    mem[(u16)(SP_entry - 1)] = R2;                               // 091B33
    mem[(u16)(SP_entry - 1 - 1)] = R1;                           // 091B34
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 091B36
    R2 = mem[(u16)(SP_entry - 1 + 5)];                           // 091B36
L_091B37:
    t1 = local_2 << 1;                                           // 091B3C
    t3 = (((((SB << 1 | local_2 >> 0xF) & 0xF) << 3 | local_1 >> 0xD) & 0xF) << 1 | local_1 >> 0xF) & 0xF; // 091B3C
    local_1 = local_1 << 1 | ((((SB << 1 | local_2 >> 0xF) & 0xF) << 3 | local_1 >> 0xD) & 0xF) >> 3; // 091B3C
    local_2 = t1;                                                // 091B3D
    R3 = arg_2;                                                  // 091B41
    R4 = arg_3;                                                  // 091B41
    flag_Z = R2 == arg_3;                                        // 091B41
    flag_C = R2 >= arg_3;                                        // 091B41
    SB = t3;                                                     // 091B41
    if (R2 < arg_3) goto L_091B4A;     // 091B41
    if ((flag_Z == 0) && (flag_C)) goto L_091B45;     // 091B42
    if (R1 < R3) goto L_091B4A;     // 091B44
L_091B45:
    local_2 = local_2 | 1;                                       // 091B49
    t8 = R1;                                                     // 091B49
    R1 = t8 - R3;                                                // 091B49
    R2 = R2 + (u16)~R4 + (t8 >= R3);                             // 091B49
L_091B4A:
    t11 = arg_4 - 1;                                             // 091B4F
    arg_4 = arg_4 - 1;                                           // 091B4F
    t14 = R1;                                                    // 091B51
    R1 = t14 << 1;                                               // 091B51
    t15 = R2;                                                    // 091B51
    R2 = t15 << 1 | ((((SB << 1 | t14 >> 0xF) & 0xF) << 3 | R4 >> 0xD) & 0xF) >> 3; // 091B51
    SB = (((((SB << 1 | t14 >> 0xF) & 0xF) << 3 | R4 >> 0xD) & 0xF) << 1 | t15 >> 0xF) & 0xF; // 091B51
    if (!((s16)t11 < 0)) goto L_091B37;     // 091B51
    R1 = local_2;                                                // 091B56
    R2 = local_1;                                                // 091B56
    return;                                                     // 091B56
}

// call, 1 caller(s); register inputs: -; may write: -
void F_091B57(void)
{
    frame_0 = R2;                                                // 091B57
    mem[(u16)(SP_entry - 1)] = R1;                               // 091B57
    g_0040 = 0xFE88;                                             // 091B5D
    g_0041 = 0x1F3F;                                             // 091B60
    g_0042 = 0;                                                  // 091B62
    g_0043 = 0;                                                  // 091B64
    g_0044 = 0xFE88;                                             // 091B68
    g_0045 = 0xCE0D;                                             // 091B6B
    g_0046 = 0xFE88;                                             // 091B6F
    g_0047 = 0xCD9B;                                             // 091B72
    g_0048 = 0xFE88;                                             // 091B76
    g_0049 = 0xDED3;                                             // 091B79
    R1 = mem[(u16)(SP_entry - 1 - 1 + 1)];                       // 091B7B
    R2 = mem[(u16)(SP_entry - 1 - 1 + 2)];                       // 091B7B
    return;                                                     // 091B7B
}

// call, 9 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091B7C(u16 arg_0)
{
    frame_0 = BP;                                                // 091B7C
    mem[(u16)(SP_entry - 1 - 3)] = 0;                            // 091B81
    mem[(u16)(SP_entry - 1 - 2)] = 0;                            // 091B82
    if (mem[(u16)(SP_entry - 1 + 4)] > 7) goto L_091B9D;     // 091B85
    local_2 = 0x36E6;                                            // 091B88
    local_1 = 0;                                                 // 091B8A
    t1 = arg_0;                                                  // 091B90
    local_5 = ((s16)arg_0 >> 0xF);                               // 091B90
    mem[(u16)(SP_entry + 0xFFFB - 1)] = t1;                      // 091B90
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1)] = 0;                   // 091B93
    mem[(u16)(SP_entry + 0xFFFB - 1 - 1 - 1)] = 0x33;            // 091B93
    R1 = F_091EFB();                                             // 091B94
    t8 = R2 + local_1 + (((R1 + local_2 >> 16) & 1));            // 091B9B
    local_4 = R1 + local_2;                                      // 091B9B
    local_3 = t8;                                                // 091B9C
L_091B9D:
    R1 = local_4;                                                // 091BA0
    R2 = local_3;                                                // 091BA0
    return;                                                     // 091BA0
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091BA1(void)
{
    frame_0 = BP;                                                // 091BA1
    mem[(u16)(SP_entry - 1)] = 0x15;                             // 091BA8
    F_062CBE();                                                  // 091BA9
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BAC
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BAC
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091BAD(void)
{
    frame_0 = BP;                                                // 091BAD
    mem[(u16)(SP_entry - 1 - 1)] = 0x15;                         // 091BB4
    mem[(u16)(SP_entry - 1)] = 0;                                // 091BB8
    R1 = F_0678F6(local_2, local_1);                             // 091BB9
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BBC
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BBC
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091BBD(void)
{
    frame_0 = BP;                                                // 091BBD
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BC0
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BC0
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091BC1(void)
{
    frame_0 = BP;                                                // 091BC1
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BC4
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BC4
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091BC5(void)
{
    frame_0 = BP;                                                // 091BC5
    mem[(u16)(SP_entry - 1)] = 8;                                // 091BCC
    F_062CBE();                                                  // 091BCD
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BD0
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BD0
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R2 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091BD1(void)
{
    frame_0 = BP;                                                // 091BD1
    R1 = F_07B9F4();  /* register inputs: R2 */                  // 091BD4
    if (R1 != 0) goto L_091BE0;     // 091BD7
    local_1 = 8;                                                 // 091BDC
    R1 = F_067AE6(local_1);                                      // 091BDD
L_091BE0:
    return;                                                     // 091BE0
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091BE1(void)
{
    frame_0 = BP;                                                // 091BE1
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BE4
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BE4
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091BE5(void)
{
    frame_0 = BP;                                                // 091BE5
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091BE8
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091BE8
}

// call, 6 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091BE9(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 091BE9
    R3 = mem[(u16)(SP_entry - 1 + 6)];                           // 091BEE
    R4 = mem[(u16)(SP_entry - 1 + 7)];                           // 091BEE
L_091BEF:
    t2 = mem[((arg_1 & 0x3F) << 0x10) + arg_0];                  // 091BF3
    local_1 = mem[((arg_1 & 0x3F) << 0x10) + arg_0];             // 091BF3
    if ((u16)(t2) == 0) goto L_091C05;     // 091BF5
    t6 = mem[((R4 & 0x3F) << 0x10) + R3];                        // 091BF8
    local_2 = mem[((R4 & 0x3F) << 0x10) + R3];                   // 091BF8
    if (local_1 != t6) goto L_091C08;     // 091BFB
    t11 = arg_1 + (arg_0 >= 0xFFFF);                             // 091C00
    arg_0 = arg_0 + 1;                                           // 091C00
    arg_1 = t11;                                                 // 091C01
    t15 = R3;                                                    // 091C04
    R3 = t15 + 1;                                                // 091C04
    R4 = R4 + (t15 >= 0xFFFF);                                   // 091C04
    goto L_091BEF;                                         // 091C04
L_091C05:
    local_2 = mem[((R4 & 0x3F) << 0x10) + R3];                   // 091C07
L_091C08:
    R1 = local_1 - local_2;                                      // 091C0B
    return;                                                     // 091C0B
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091C2F(void)
{
    frame_0 = BP;                                                // 091C2F
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091C37
    R1 = F_090549(local_4);                                      // 091C38
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 091C3B
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 091C3C
    mem[(u16)(SP_entry - 1)] = R1;                               // 091C3D
    if (R2 != 0) goto L_091C47;     // 091C3F
    if (local_1 != 0) goto L_091C47;     // 091C42
    R1 = 0;                                                      // 091C46
    R2 = 0;                                                      // 091C46
    return;                                                     // 091C46
L_091C47:
    R1 = mem[((local_2 + (local_3 >= 0xFEFB) & 0x3F) << 0x10) + (u16)(local_3 + 0x105)]; // 091C50
    R2 = mem[(((local_2 + (local_3 >= 0xFEFB) & 0x3F) + (local_3 == 0xFEFA) & 0x3F) << 0x10) + (u16)(local_3 + 0x106)]; // 091C50
    return;                                                     // 091C50
}

// call, 5 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091C51(u16 arg_0, u16 arg_1, u16 arg_2)
{
    frame_0 = BP;                                                // 091C51
    R3 = mem[(u16)(SP_entry - 1 + 5)];                           // 091C56
    R4 = mem[(u16)(SP_entry - 1 + 4)];                           // 091C56
L_091C57:
    t1 = mem[((R3 & 0x3F) << 0x10) + R4];                        // 091C59
    local_1 = mem[((R3 & 0x3F) << 0x10) + R4];                   // 091C59
    if ((u16)(t1) == 0) goto L_091C65;     // 091C5B
    t5 = arg_2;                                                  // 091C5E
    t6 = local_1;                                                // 091C5E
    local_3 = R4;                                                // 091C5E
    local_2 = R3;                                                // 091C5F
    if (t5 == t6) goto L_091C6E;     // 091C61
    R3 = R3 + (R4 >= 0xFFFF);                                    // 091C64
    R4 = R4 + 1;                                                 // 091C64
    goto L_091C57;                                         // 091C64
L_091C65:
    t9 = arg_2;                                                  // 091C67
    t10 = local_1;                                               // 091C67
    local_3 = R4;                                                // 091C67
    local_2 = R3;                                                // 091C68
    if (t9 == t10) goto L_091C6E;     // 091C6A
    local_3 = 0;                                                 // 091C6C
    local_2 = 0;                                                 // 091C6D
L_091C6E:
    R1 = local_3;                                                // 091C71
    R2 = local_2;                                                // 091C71
    return;                                                     // 091C71
}

// prologue, 10 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091C72(void)
{
    frame_0 = BP;                                                // 091C72
    t0 = (DS << 0xA | ((mem[(u16)(SP_entry - 1 + 4)] >> 15) & 1) << 9 | (mem[(u16)(SP_entry - 1 + 4)] == 0) << 8 | ((s16)(u16)(SP_entry - 1) < (s16)-1) << 7 | ((u16)(SP_entry - 1) >= 0xFFFF) << 6 | CS) & 0x3F; // 091C77
    R1 = mem[(u16)(SP_entry - 1 + 7)];                           // 091C7E
    R2 = mem[(u16)(SP_entry - 1 + 8)];                           // 091C7E
    R3 = mem[(u16)(SP_entry - 1 + 4)];                           // 091C7E
    R4 = mem[(u16)(SP_entry - 1 + 6)];                           // 091C7E
    DS = t0 >> 0xA & 0x3F;                                       // 091C7E
    goto L_091C85;                                         // 091C7E
L_091C7F:
    mem[(DS << 0x10) + R3] = R4;                                 // 091C7F
    mem[((DS + (R3 == 0xFFFF) & 0x3F) << 0x10) + (u16)(R3 + 1)] = R4; // 091C80
    mem[(((DS + (R3 == 0xFFFF) & 0x3F) + (R3 == 0xFFFE) & 0x3F) << 0x10) + (u16)(R3 + 2)] = R4; // 091C81
    mem[((((DS + (R3 == 0xFFFF) & 0x3F) + (R3 == 0xFFFE) & 0x3F) + (R3 == 0xFFFD) & 0x3F) << 0x10) + (u16)(R3 + 3)] = R4; // 091C82
    t1 = R1;                                                     // 091C84
    R1 = t1 - 4;                                                 // 091C84
    R2 = R2 + 0xFFFF + (t1 >= 4);                                // 091C84
    t2 = R3;                                                     // 091C84
    R3 = t2 + 4;                                                 // 091C84
    DS = (((DS + (t2 == 0xFFFF) & 0x3F) + (t2 == 0xFFFE) & 0x3F) + (t2 == 0xFFFD) & 0x3F) + (t2 == 0xFFFC) & 0x3F; // 091C84
L_091C85:
    if (R1 >= 4) goto L_091C7F;     // 091C86
    if (R2 != 0) goto L_091C7F;     // 091C88
    goto *((CS << 0x10) + (u16)(R1 + 0x1C8A));  /* computed jump */ // 091C89
}

// call, 32 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091C93(void)
{
    frame_0 = BP;                                                // 091C93
    F_090624();                                                  // 091C97
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 091C9D
    R1 = F_0901D2();                                             // 091C9E
    mem[(u16)(SP_entry - 1)] = R1;                               // 091CA1
    F_090628();                                                  // 091CA2
    if (mem[(u16)(SP_entry - 1)] == 0) goto L_091CB1;     // 091CA6
    local_2 = local_1;                                           // 091CAB
    R1 = F_091DFE(local_2);                                      // 091CAC
    R1 = 0xFFFF;                                                 // 091CB0
    return;                                                     // 091CB0
L_091CB1:
    R1 = 0;                                                      // 091CB3
    return;                                                     // 091CB3
}

// call, 1 caller(s); register inputs: R1 R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091CB4(void)
{
    frame_0 = BP;                                                // 091CB4
    F_090624();                                                  // 091CB8
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 091CBE
    R1 = F_08C725(local_2);  /* register inputs: R1 */           // 091CBF
    mem[(u16)(SP_entry - 1)] = R1;                               // 091CC2
    F_090628();                                                  // 091CC3
    if (mem[(u16)(SP_entry - 1)] == 0) goto L_091CD2;     // 091CC7
    local_2 = local_1;                                           // 091CCC
    R1 = F_091DFE(local_2);                                      // 091CCD
    R1 = 0xFFFF;                                                 // 091CD1
    return;                                                     // 091CD1
L_091CD2:
    R1 = 0;                                                      // 091CD4
    return;                                                     // 091CD4
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091CF6(void)
{
    frame_0 = BP;                                                // 091CF6
    mem[(u16)(SP_entry - 1)] = 9;                                // 091CFD
    F_062CBE();                                                  // 091CFE
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D01
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D01
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091D02(void)
{
    frame_0 = BP;                                                // 091D02
    mem[(u16)(SP_entry - 1)] = 9;                                // 091D09
    R1 = F_067AE6(local_1);                                      // 091D0A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D0D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D0D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D0E(void)
{
    frame_0 = BP;                                                // 091D0E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D11
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D11
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D12(void)
{
    frame_0 = BP;                                                // 091D12
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D15
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D15
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091D16(void)
{
    frame_0 = BP;                                                // 091D16
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 091D1D
    F_062CBE();                                                  // 091D1E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D21
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D21
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091D22(void)
{
    frame_0 = BP;                                                // 091D22
    mem[(u16)(SP_entry - 1)] = 0xA;                              // 091D29
    R1 = F_067AE6(local_1);                                      // 091D2A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D2D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D2D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D2E(void)
{
    frame_0 = BP;                                                // 091D2E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D31
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D31
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D32(void)
{
    frame_0 = BP;                                                // 091D32
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D35
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D35
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091D36(void)
{
    frame_0 = BP;                                                // 091D36
    mem[(u16)(SP_entry - 1)] = 1;                                // 091D3D
    F_062CBE();                                                  // 091D3E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D41
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D41
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091D42(void)
{
    frame_0 = BP;                                                // 091D42
    mem[(u16)(SP_entry - 1)] = 1;                                // 091D49
    R1 = F_067AE6(local_1);                                      // 091D4A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D4D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D4D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D4E(void)
{
    frame_0 = BP;                                                // 091D4E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D51
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D51
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D52(void)
{
    frame_0 = BP;                                                // 091D52
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D55
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D55
}

// prologue, 9 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091D56(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    frame_0 = BP;                                                // 091D56
    if (mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFF5) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0xB)] == 0) goto L_091D69;     // 091D60
    R1 = mem[((arg_3 + (arg_2 >= 0xFFEC) & 0x3F) << 0x10) + (u16)(arg_2 + 0x14)]; // 091D68
    R2 = 0;                                                      // 091D68
    return;                                                     // 091D68
L_091D69:
    R1 = mem[((arg_3 + (arg_2 >= 0xFFEC) & 0x3F) << 0x10) + (u16)(arg_2 + 0x14)]; // 091D75
    R2 = mem[((arg_3 + (arg_2 >= 0xFFEF) & 0x3F) << 0x10) + (u16)(arg_2 + 0x11)]; // 091D75
    return;                                                     // 091D75
}

// prologue, 0 caller(s); register inputs: -; may write: R3 R4
void F_091D76(void)
{
    frame_0 = BP;                                                // 091D76
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 091D7D
    F_062CBE();                                                  // 091D7E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D81
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D81
}

// prologue, 0 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091D82(void)
{
    frame_0 = BP;                                                // 091D82
    mem[(u16)(SP_entry - 1)] = 0xC;                              // 091D89
    R1 = F_067AE6(local_1);                                      // 091D8A
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D8D
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D8D
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D8E(void)
{
    frame_0 = BP;                                                // 091D8E
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D91
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D91
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091D92(void)
{
    frame_0 = BP;                                                // 091D92
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091D95
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091D95
}

// call, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091D96(void)
{
    frame_0 = BP;                                                // 091D96
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091D9E
    R1 = F_091B7C(local_4);                                      // 091D9F
    mem[(u16)(SP_entry - 1 - 2)] = R1;                           // 091DA2
    mem[(u16)(SP_entry - 1 - 1)] = R2;                           // 091DA3
    mem[(u16)(SP_entry - 1)] = R1;                               // 091DA4
    if (R2 != 0) goto L_091DAD;     // 091DA6
    if (local_1 != 0) goto L_091DAD;     // 091DA9
    R1 = 0xFFFC;                                                 // 091DAC
    return;                                                     // 091DAC
L_091DAD:
    R1 = mem[((local_2 + (local_3 >= 0xFFF2) & 0x3F) << 0x10) + (u16)(local_3 + 0xE)]; // 091DB4
    return;                                                     // 091DB4
}

// call, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091DB5(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 091DB5
    t1 = mem[(u16)(SP_entry - 1 + 4)];                           // 091DBC
    t2 = mem[(u16)(SP_entry - 1 + 5)];                           // 091DBC
    t3 = mem[(u16)(SP_entry - 1 + 4)];                           // 091DBC
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)]; // 091DBC
    mem[(u16)(SP_entry - 1)] = t2;                               // 091DBE
    R3 = t2;                                                     // 091DC2
    R4 = t3;                                                     // 091DC2
    if (mem[((t2 & 0x3F) << 0x10) + t1] == 0) goto L_091DCB;     // 091DC2
L_091DC3:
    arg_1 = R3 + (R4 >= 0xFFFF);                                 // 091DC5
    arg_0 = R4 + 1;                                              // 091DC6
    cond_091DC3 = mem[((R3 + (R4 >= 0xFFFF) & 0x3F) << 0x10) + (u16)(R4 + 1)] != 0; // 091DCA
    R3 = R3 + (R4 >= 0xFFFF);                                    // 091DCA
    R4 = R4 + 1;                                                 // 091DCA
    if (cond_091DC3) goto L_091DC3;     // 091DCA
L_091DCB:
    R1 = arg_0 - local_2;                                        // 091DD2
    R2 = arg_1 + (u16)~local_1 + (arg_0 >= local_2);             // 091DD2
    return;                                                     // 091DD2
}

// call, 2 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091DD3(void)
{
    frame_0 = BP;                                                // 091DD3
    mem[(u16)(SP_entry - 1 - 1)] = 0;                            // 091DD8
L_091DD9:
    if ((s16)local_2 > (s16)2) goto L_091DEE;     // 091DDB
    local_3 = local_2;                                           // 091DE0
    R1 = F_08DFDE(local_3);                                      // 091DE1
    local_1 = R1;                                                // 091DE4
    if (R1 == 0) goto L_091DEA;     // 091DE6
    R1 = 0xFFFF;                                                 // 091DE9
    return;                                                     // 091DE9
L_091DEA:
    local_2 = local_2 + 1;                                       // 091DEC
    goto L_091DD9;                                         // 091DED
L_091DEE:
    R1 = 0;                                                      // 091DF0
    return;                                                     // 091DF0
}

// prologue, 12 caller(s); register inputs: -; may write: R1 R3 R4
void F_091DFE(u16 arg_0)
{
    frame_0 = BP;                                                // 091DFE
    if ((s16)mem[(u16)(SP_entry - 1 + 4)] < 0) goto L_091E06;     // 091E03
    R1 = arg_0;                                                  // 091E05
    return;                                                     // 091E05
L_091E06:
    g_403A = arg_0;                                              // 091E0A
    R1 = 0xFFFF;                                                 // 091E0C
    return;                                                     // 091E0C
}

// call, 4 caller(s); register inputs: -; may write: R3 R4
void F_091E0D(void)
{
    frame_0 = BP;                                                // 091E0D
    t0 = mem[(u16)(SP_entry - 1 + 4)];                           // 091E11
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091E11
    t2 = mem[(u16)(SP_entry - 1 + 6)];                           // 091E11
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 091E11
    mem[(u16)(SP_entry - 1)] = mem[(u16)(SP_entry - 1 + 5)];     // 091E11
    mem[(u16)(SP_entry - 1 - 1)] = t0;                           // 091E11
    R1 = t0;                                                     // 091E17
    R2 = (u16)((u16)(t1 << 4) << 4) << 2;                        // 091E17
    R3 = t2;                                                     // 091E17
    R4 = (u16)((u16)(t3 << 4) << 4) << 2;                        // 091E17
    flag_N = (((u16)((u16)((u16)(t1 << 4) << 4) << 2) >> 15) & 1); // 091E17
    flag_Z = (u16)((u16)((u16)(t1 << 4) << 4) << 2) == 0;        // 091E17
    flag_S = (s16)(u16)(SP_entry - 1) < (s16)-3;                 // 091E17
    flag_C = (u16)(SP_entry - 1) >= 0xFFFD;                      // 091E17
L_091E18:
    t4 = (DS << 0xA | flag_N << 9 | flag_Z << 8 | flag_S << 7 | flag_C << 6 | CS) & 0x3F; // 091E18
    t5 = (t4 >> 0xA & 0x3F) << 0xA | ((t4 >> 9) & 1) << 9 | ((t4 >> 8) & 1) << 8 | ((t4 >> 7) & 1) << 7 | ((t4 >> 6) & 1) << 6 | CS | R4; // 091E19
    t6 = (((t5 >> 0xA & 0x3F) + (R3 == 0xFFFF) & 0x3F) << 0xA | ((((((t5 >> 0xA & 0x3F) + (R3 == 0xFFFF) & 0x3F) << 0xA | ((mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] >> 15) & 1) << 9 | (mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] == 0) << 8 | ((t5 >> 7) & 1) << 7 | ((t5 >> 6) & 1) << 6 | CS) & 0xFC00) >> 15) & 1) << 9 | (((((t5 >> 0xA & 0x3F) + (R3 == 0xFFFF) & 0x3F) << 0xA | ((mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] >> 15) & 1) << 9 | (mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] == 0) << 8 | ((t5 >> 7) & 1) << 7 | ((t5 >> 6) & 1) << 6 | CS) & 0xFC00) == 0) << 8 | ((t5 >> 7) & 1) << 7 | ((t5 >> 6) & 1) << 6 | CS) & 0x3F; // 091E1D
    t7 = (t6 >> 0xA & 0x3F) << 0xA | ((t6 >> 9) & 1) << 9 | ((t6 >> 8) & 1) << 8 | ((t6 >> 7) & 1) << 7 | ((t6 >> 6) & 1) << 6 | CS | R2; // 091E1E
    t8 = (((t5 >> 0xA & 0x3F) + (R3 == 0xFFFF) & 0x3F) << 0xA | ((mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] >> 15) & 1) << 9 | (mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] == 0) << 8 | ((t5 >> 7) & 1) << 7 | ((t5 >> 6) & 1) << 6 | CS) & 0xFC00; // 091E1F
    mem[((t7 >> 0xA & 0x3F) << 0x10) + R1] = mem[((t5 >> 0xA & 0x3F) << 0x10) + R3]; // 091E1F
    t10 = R1;                                                    // 091E21
    cond_091E18 = mem[((t5 >> 0xA & 0x3F) << 0x10) + R3] == 0;   // 091E21
    R1 = t10 + 1;                                                // 091E21
    t11 = R3;                                                    // 091E21
    R3 = t11 + 1;                                                // 091E21
    R4 = t8;                                                     // 091E21
    flag_N = ((mem[((t5 >> 0xA & 0x3F) << 0x10) + t11] >> 15) & 1); // 091E21
    flag_Z = mem[((t5 >> 0xA & 0x3F) << 0x10) + t11] == 0;       // 091E21
    flag_S = (s16)mem[((t5 >> 0xA & 0x3F) << 0x10) + t11] < 0;   // 091E21
    flag_C = mem[((t5 >> 0xA & 0x3F) << 0x10) + t11] >= 0;       // 091E21
    DS = (t7 >> 0xA & 0x3F) + (t10 == 0xFFFF) & 0x3F;            // 091E21
    if (cond_091E18) goto L_091E25;     // 091E21
    R2 = (DS << 0xA | flag_N << 9 | flag_Z << 8 | flag_S << 7 | flag_C << 6 | CS) & 0xFC00; // 091E24
    t12 = flag_N;                                                // 091E24
    flag_N = ((((DS << 0xA | t12 << 9 | flag_Z << 8 | flag_S << 7 | flag_C << 6 | CS) & 0xFC00) >> 15) & 1); // 091E24
    flag_Z = ((DS << 0xA | t12 << 9 | flag_Z << 8 | flag_S << 7 | flag_C << 6 | CS) & 0xFC00) == 0; // 091E24
    goto L_091E18;                                         // 091E24
L_091E25:
    R1 = local_2;                                                // 091E27
    R2 = local_1;                                                // 091E27
    return;                                                     // 091E27
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R3 R4
void F_091E28(void)
{
    frame_0 = BP;                                                // 091E28
    t0 = ((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) >> 16) & 1); // 091E38
    t1 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F; // 091E38
    t2 = 0;                                                      // 091E38
    t3 = (u16)(mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] << 4) << 1; // 091E38
    t4 = 0xB;                                                    // 091E38
    t5 = mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 1)]; // 091E38
    t6 = (s16)mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFF) < 0; // 091E38
    t7 = (((SB << 4 | mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] >> 0xC) & 0xF) << 1 | (u16)(mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] << 4) >> 0xF) & 0xF; // 091E38
    t8 = 0;                                                      // 091E38
    R1 = t3;                                                     // 091E38
    R3 = t4;                                                     // 091E38
    R4 = t5;                                                     // 091E38
    flag_N = t2;                                                 // 091E38
    flag_Z = t8;                                                 // 091E38
    flag_S = t6;                                                 // 091E38
    flag_C = t0;                                                 // 091E38
    DS = t1;                                                     // 091E38
    SB = t7;                                                     // 091E38
    R4 = lsft_lsl(R4, R3);  /* exact: 091E38 */                  // 091E38
    t10 = mem[(u16)(SP_entry - 1 + 2)];                          // 091E42
    goto *(((t10 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091E42
}

// prologue, 4 caller(s); register inputs: -; may write: R2 R3 R4
void F_091E43(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 091E43
    if (mem[((mem[(u16)(SP_entry - 1 + 5)] & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 4)]] == 5) goto L_091E53;     // 091E4B
    if (mem[((arg_1 & 0x3F) << 0x10) + arg_0] != 0xE5) goto L_091E5D;     // 091E52
L_091E53:
    mem[((arg_1 & 0x3F) << 0x10) + arg_0] = mem[((arg_1 & 0x3F) << 0x10) + arg_0] ^ 0xE0; // 091E5C
L_091E5D:
    return;                                                     // 091E5D
}

// prologue, 9 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091E5E(void)
{
    frame_0 = BP;                                                // 091E5E
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091E66
    mem[(u16)(SP_entry - 1 - 5)] = mem[(u16)(SP_entry - 1 + 4)]; // 091E66
    mem[(u16)(SP_entry - 1 - 4)] = t1;                           // 091E67
    t3 = mem[(u16)(SP_entry - 1 + 7)];                           // 091E6C
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 6)]; // 091E6C
    mem[(u16)(SP_entry - 1 - 2)] = t3;                           // 091E6D
    mem[(u16)(SP_entry - 1 - 1)] = 1;                            // 091E72
    mem[(u16)(SP_entry - 1)] = 0;                                // 091E73
    R1 = F_07D2EE(local_6, local_5, local_4, local_3, local_2, local_1); // 091E74
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 091E77
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091E77
}

// prologue, 3 caller(s); register inputs: -; may write: R2 R3 R4
void F_091E78(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    frame_0 = BP;                                                // 091E78
    mem[((mem[(u16)(SP_entry - 1 + 7)] + (mem[(u16)(SP_entry - 1 + 6)] >= 0xFFEC) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 6)] + 0x14)] = mem[(u16)(SP_entry - 1 + 8)]; // 091E81
    if (mem[((mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFF5) & 0x3F) << 0x10) + (u16)(mem[(u16)(SP_entry - 1 + 4)] + 0xB)] != 0) goto L_091E91;     // 091E89
    mem[((arg_3 + (arg_2 >= 0xFFEF) & 0x3F) << 0x10) + (u16)(arg_2 + 0x11)] = arg_5; // 091E90
L_091E91:
    return;                                                     // 091E91
}

// prologue, 3 caller(s); register inputs: R10 R11 R12 R13 R14 R15 R8 R9; may write: R1 R10 R11 R12 R13 R14 R15 R2 R3 R4 R8 R9
void F_091E92(void)
{
    frame_0 = BP;                                                // 091E92
    t1 = mem[(u16)(SP_entry - 1 + 5)];                           // 091E9A
    mem[(u16)(SP_entry - 1 - 3)] = mem[(u16)(SP_entry - 1 + 4)]; // 091E9A
    mem[(u16)(SP_entry - 1 - 2)] = t1;                           // 091E9B
    t3 = mem[(u16)(SP_entry - 1 + 5)] + (mem[(u16)(SP_entry - 1 + 4)] >= 0xFFFD); // 091EA2
    mem[(u16)(SP_entry - 1 - 1)] = mem[(u16)(SP_entry - 1 + 4)] + 3; // 091EA2
    mem[(u16)(SP_entry - 1)] = t3;                               // 091EA3
    R1 = F_08747E(local_4, local_3, local_2, local_1);           // 091EA4
    t4 = mem[(u16)(SP_entry - 1 + 2)];                           // 091EA7
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091EA7
}

// prologue, 1 caller(s); register inputs: R2; may write: R1 R2 R4
void F_091EA8(u16 arg_0)
{
    frame_0 = BP;                                                // 091EA8
    R1 = 2;                                                      // 091EAF
    R4 = mem[(u16)(SP_entry - 1 + 5)];                           // 091EAF
    if (mem[(u16)(SP_entry - 1 + 5)] >= 0x8000) goto L_091EBB;     // 091EAF
    R2 = exp(R4);  /* exact: 091EB0 */                           // 091EB0
    if (R2 != 0xF) goto L_091EB9;     // 091EB2
    R1 = R1 + 0x10;                                              // 091EB7
    R4 = arg_0;                                                  // 091EB7
    if (arg_0 >= 0x8000) goto L_091EBB;     // 091EB7
    R2 = exp(R4);  /* exact: 091EB8 */                           // 091EB8
L_091EB9:
    R1 = R1 + R2;                                                // 091EBA
    goto L_091EBC;                                         // 091EBA
L_091EBB:
    R1 = R1 - 1;                                                 // 091EBB
L_091EBC:
    return;                                                     // 091EBD
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091EBE(void)
{
    frame_0 = BP;                                                // 091EBE
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091EC1
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091EC1
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091EC2(void)
{
    frame_0 = BP;                                                // 091EC2
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091EC5
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091EC5
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091EC6(void)
{
    frame_0 = BP;                                                // 091EC6
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091EC9
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091EC9
}

// prologue, 0 caller(s); register inputs: -; may write: R1
void F_091ECA(void)
{
    frame_0 = BP;                                                // 091ECA
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091ECE
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091ECE
}

// prologue, 0 caller(s); register inputs: -; may write: -
void F_091ECF(void)
{
    frame_0 = BP;                                                // 091ECF
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091ED2
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091ED2
}

// prologue, 6 caller(s); register inputs: R2; may write: R1 R2 R4
void F_091ED3(u16 arg_0)
{
    frame_0 = BP;                                                // 091ED3
    R1 = 1;                                                      // 091ED9
    R4 = mem[(u16)(SP_entry - 1 + 5)];                           // 091ED9
    if ((s16)mem[(u16)(SP_entry - 1 + 5)] < 0) goto L_091EE4;     // 091ED9
    R2 = exp(R4);  /* exact: 091EDA */                           // 091EDA
    if (R2 != 0xF) goto L_091EE2;     // 091EDC
    R1 = R1 + 0x10;                                              // 091EE0
    R4 = arg_0;                                                  // 091EE0
    if ((s16)arg_0 < 0) goto L_091EE4;     // 091EE0
    R2 = exp(R4);  /* exact: 091EE1 */                           // 091EE1
L_091EE2:
    R1 = R1 + R2;                                                // 091EE3
    goto L_091EE5;                                         // 091EE3
L_091EE4:
    R1 = R1 - 1;                                                 // 091EE4
L_091EE5:
    return;                                                     // 091EE6
}

// prologue, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091EE7(u16 arg_0, u16 arg_1)
{
    frame_0 = BP;                                                // 091EE7
    t0 = (u16)(SP_entry - 1) >= 0xFFFF;                          // 091EEE
    t1 = 0;                                                      // 091EEE
    t2 = 0;                                                      // 091EEE
    t3 = mem[(u16)(SP_entry - 1 + 6)];                           // 091EEE
    t4 = 0;                                                      // 091EEE
    t5 = mem[(u16)(SP_entry - 1 + 4)];                           // 091EEE
    t6 = (s16)(u16)(SP_entry - 1) < (s16)-1;                     // 091EEE
    t7 = 1;                                                      // 091EEE
    R1 = t2;                                                     // 091EEE
    R2 = t3;                                                     // 091EEE
    R3 = t4;                                                     // 091EEE
    R4 = t5;                                                     // 091EEE
    flag_N = t1;                                                 // 091EEE
    flag_Z = t7;                                                 // 091EEE
    flag_S = t6;                                                 // 091EEE
    flag_C = t0;                                                 // 091EEE
    R3 = lsft_lsr(R3, R2);  /* exact: 091EEE */                  // 091EEE
    R4 = lsft_lsror(R4, R2);  /* exact: 091EEF */                // 091EEF
    if (R3 == 0) goto L_091EF3;     // 091EF1
    R1 = 1;                                                      // 091EF2
L_091EF3:
    t8 = ((arg_1 >> 15) & 1);                                    // 091EF5
    t9 = arg_0;                                                  // 091EF5
    t10 = arg_1;                                                 // 091EF5
    t11 = arg_1 == 0;                                            // 091EF5
    R3 = t9;                                                     // 091EF5
    R4 = t10;                                                    // 091EF5
    flag_N = t8;                                                 // 091EF5
    flag_Z = t11;                                                // 091EF5
    R3 = lsft_lsr(R3, R2);  /* exact: 091EF5 */                  // 091EF5
    R4 = lsft_lsror(R4, R2);  /* exact: 091EF6 */                // 091EF6
    R1 = R1 | R3;                                                // 091EFA
    R2 = R4;                                                     // 091EFA
    return;                                                     // 091EFA
}

// prologue, 494 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091EFB(void)
{
    frame_0 = BP;                                                // 091EFB
    t0 = mul_uu(mem[(u16)(SP_entry - 1 + 4)], mem[(u16)(SP_entry - 1 + 6)]); // 091F00
    t1 = mul_ss(mem[(u16)(SP_entry - 1 + 4)], mem[(u16)(SP_entry - 1 + 7)]); // 091F05
    t2 = mul_ss(mem[(u16)(SP_entry - 1 + 5)], mem[(u16)(SP_entry - 1 + 6)]); // 091F09
    R1 = t0;                                                     // 091F0C
    R2 = (u16)(t0 >> 0x10) + (u16)(t1) + (u16)(t2);              // 091F0C
    return;                                                     // 091F0C
}

// prologue, 1 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091F0D(void)
{
    frame_0 = BP;                                                // 091F0D
    t1 = mem[(u16)(SP_entry - 1 + 5)] + 0xFFFF + (mem[(u16)(SP_entry - 1 + 4)] >= 0x36E6); // 091F17
    t2 = mem[(u16)(SP_entry - 1 + 4)] - 0x36E6;                  // 091F17
    mem[(u16)(SP_entry - 1)] = 0;                                // 091F17
    mem[(u16)(SP_entry - 1 - 1)] = 0x33;                         // 091F17
    mem[(u16)(SP_entry - 1 - 1 - 1)] = t1;                       // 091F18
    mem[(u16)(SP_entry - 1 - 1 - 1 - 1)] = t2;                   // 091F19
    R1 = F_08F27D(local_4, local_3, local_2, local_1);           // 091F1A
    t4 = mem[(u16)(SP_entry - 1 - 1 - 1 - 1 - 1 + 6)];           // 091F1D
    goto *(((t4 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 - 1 - 1 - 1 - 1 + 7)]);  /* computed jump */ // 091F1D
}

// prologue, 2 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091F1E(void)
{
    frame_0 = BP;                                                // 091F1E
    R1 = mem[(u16)(SP_entry - 1 + 4)] + mem[(u16)(SP_entry - 1 + 8)]; // 091F2A
    R2 = mem[(u16)(SP_entry - 1 + 5)] + mem[(u16)(SP_entry - 1 + 9)] + (((mem[(u16)(SP_entry - 1 + 4)] + mem[(u16)(SP_entry - 1 + 8)] >> 16) & 1)); // 091F2A
    return;                                                     // 091F2A
}

// prologue, 0 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091F2B(void)
{
    frame_0 = BP;                                                // 091F2B
    R1 = mem[(u16)(SP_entry - 1 + 4)];                           // 091F37
    R2 = mem[(u16)(SP_entry - 1 + 5)];                           // 091F37
    return;                                                     // 091F37
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: -
void F_091F38(void)
{
    frame_0 = BP;                                                // 091F38
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091F3B
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091F3B
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: -
void F_091F3C(void)
{
    frame_0 = BP;                                                // 091F3C
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091F3F
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091F3F
}

// table_09C4CE, 0 caller(s); register inputs: -; may write: -
void F_091F40(void)
{
    frame_0 = BP;                                                // 091F40
    t0 = mem[(u16)(SP_entry - 1 + 2)];                           // 091F43
    goto *(((t0 & 0x3F) << 0x10) + mem[(u16)(SP_entry - 1 + 3)]);  /* computed jump */ // 091F43
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R4
void F_091F4F(u16 arg_0)
{
    R1 = 1;                                                      // 091F54
    R2 = SP_entry + 3;                                           // 091F54
    R4 = arg_0;                                                  // 091F54
    if ((s16)arg_0 < 0) goto L_091F58;     // 091F54
    R2 = exp(R4);  /* exact: 091F55 */                           // 091F55
    R1 = R1 + R2;                                                // 091F57
    return;                                                     // 091F57
L_091F58:
    R1 = 0;                                                      // 091F59
    return;                                                     // 091F59
}

// call, 8 caller(s); register inputs: R1 R2 R3 R4; may write: R1 R3 R4
void F_091F5A(void)
{
L_091F5A:
    R4 = R4 << 1;                                                // 091F5C
    if (R1 < R2) goto L_091F5F;     // 091F5C
    R1 = R1 - R2;                                                // 091F5E
    R4 = R4 | 1;                                                 // 091F5E
L_091F5F:
    cond_091F5F = (R3 != 1) && ((u16)(R3 - 1) >= 0);             // 091F62
    R1 = R1 << 1;                                                // 091F62
    R3 = R3 - 1;                                                 // 091F62
    if (cond_091F5F) goto L_091F5A;     // 091F62
    return;                                                     // 091F63
}

// call, 12 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091F64(u16 arg_0, u16 arg_1, u16 arg_2)
{
    t0 = SP_entry >= 0xFFFD;                                     // 091F69
    t1 = ((arg_2 >> 15) & 1);                                    // 091F69
    t2 = SP_entry + 5;                                           // 091F69
    t3 = arg_2;                                                  // 091F69
    t4 = arg_0;                                                  // 091F69
    t5 = arg_1;                                                  // 091F69
    t6 = (s16)SP_entry < (s16)-3;                                // 091F69
    t7 = arg_2 == 0;                                             // 091F69
    R1 = t2;                                                     // 091F69
    R2 = t3;                                                     // 091F69
    R3 = t4;                                                     // 091F69
    R4 = t5;                                                     // 091F69
    flag_N = t1;                                                 // 091F69
    flag_Z = t7;                                                 // 091F69
    flag_S = t6;                                                 // 091F69
    flag_C = t0;                                                 // 091F69
    R4 = lsft_lsl(R4, R2);  /* exact: 091F69 */                  // 091F69
    R3 = lsft_lslor(R3, R2);  /* exact: 091F6A */                // 091F6A
    R1 = R3;                                                     // 091F6D
    R2 = R4;                                                     // 091F6D
    return;                                                     // 091F6D
}

// call, 3 caller(s); register inputs: -; may write: R1 R2 R3 R4
void F_091F6E(u16 arg_0, u16 arg_1, u16 arg_2)
{
    t0 = SP_entry >= 0xFFFD;                                     // 091F73
    t1 = ((arg_2 >> 15) & 1);                                    // 091F73
    t2 = SP_entry + 5;                                           // 091F73
    t3 = arg_2;                                                  // 091F73
    t4 = arg_0;                                                  // 091F73
    t5 = arg_1;                                                  // 091F73
    t6 = (s16)SP_entry < (s16)-3;                                // 091F73
    t7 = arg_2 == 0;                                             // 091F73
    R1 = t2;                                                     // 091F73
    R2 = t3;                                                     // 091F73
    R3 = t4;                                                     // 091F73
    R4 = t5;                                                     // 091F73
    flag_N = t1;                                                 // 091F73
    flag_Z = t7;                                                 // 091F73
    flag_S = t6;                                                 // 091F73
    flag_C = t0;                                                 // 091F73
    R3 = lsft_lsr(R3, R2);  /* exact: 091F73 */                  // 091F73
    R4 = lsft_lsror(R4, R2);  /* exact: 091F74 */                // 091F74
    R1 = R3;                                                     // 091F77
    R2 = R4;                                                     // 091F77
    return;                                                     // 091F77
}

// call, 8 caller(s); register inputs: -; may write: R1 R2 R4
void F_091F78(u16 arg_0, u16 arg_1)
{
    t0 = SP_entry >= 0xFFFD;                                     // 091F7D
    t1 = 0;                                                      // 091F7D
    t2 = SP_entry + 4;                                           // 091F7D
    t3 = arg_1 & 0xF;                                            // 091F7D
    t4 = arg_0;                                                  // 091F7D
    t5 = (s16)SP_entry < (s16)-3;                                // 091F7D
    t6 = (arg_1 & 0xF) == 0;                                     // 091F7D
    R1 = t2;                                                     // 091F7D
    R2 = t3;                                                     // 091F7D
    R4 = t4;                                                     // 091F7D
    flag_N = t1;                                                 // 091F7D
    flag_Z = t6;                                                 // 091F7D
    flag_S = t5;                                                 // 091F7D
    flag_C = t0;                                                 // 091F7D
    R4 = lsft_lsl(R4, R2);  /* exact: 091F7D */                  // 091F7D
    R1 = R4;                                                     // 091F7F
    return;                                                     // 091F7F
}

// call, 4 caller(s); register inputs: -; may write: R1 R2 R4
void F_091F80(u16 arg_0, u16 arg_1)
{
    t0 = SP_entry >= 0xFFFD;                                     // 091F85
    t1 = 0;                                                      // 091F85
    t2 = SP_entry + 4;                                           // 091F85
    t3 = arg_1 & 0xF;                                            // 091F85
    t4 = arg_0;                                                  // 091F85
    t5 = (s16)SP_entry < (s16)-3;                                // 091F85
    t6 = (arg_1 & 0xF) == 0;                                     // 091F85
    R1 = t2;                                                     // 091F85
    R2 = t3;                                                     // 091F85
    R4 = t4;                                                     // 091F85
    flag_N = t1;                                                 // 091F85
    flag_Z = t6;                                                 // 091F85
    flag_S = t5;                                                 // 091F85
    flag_C = t0;                                                 // 091F85
    R4 = lsft_lsr(R4, R2);  /* exact: 091F85 */                  // 091F85
    R1 = R4;                                                     // 091F87
    return;                                                     // 091F87
}
