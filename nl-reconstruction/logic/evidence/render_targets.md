# render_targets

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## readRequestorTable · 0x413c75c0

Ghidra L92–1977

```cpp
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x413c7ce2) overlaps instruction at (ram,0x413c7cdf)
    */
/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: This function may have set the stack pointer */
/* WARNING: Removing unreachable block (ram,0x413c90da) */
/* WARNING: Removing unreachable block (ram,0x413c9093) */
/* WARNING: Removing unreachable block (ram,0x413c90dc) */
/* WARNING: Removing unreachable block (ram,0x413c8826) */
/* WARNING: Removing unreachable block (ram,0x413c882e) */
/* WARNING: Removing unreachable block (ram,0x413c88a7) */
/* WARNING: Removing unreachable block (ram,0x413c7f85) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

ulonglong FUN_413c75c0(void)

{
  byte *pbVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  ushort uVar8;
  short sVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  char cVar12;
  byte bVar20;
  uint uVar13;
  undefined4 uVar14;
  uint *puVar15;
  char *pcVar16;
  size_t sVar17;
  byte *pbVar18;
  int *piVar19;
  code *UNRECOVERED_JUMPTABLE;
  int iVar21;
  uint extraout_ECX;
  undefined2 uVar26;
  uint *puVar22;
  uint *puVar23;
  undefined4 *puVar24;
  uint uVar25;
  short sVar27;
  undefined4 unaff_EBX;
  uint *puVar28;
  uint *puVar29;
  undefined1 *puVar30;
  undefined1 *puVar31;
  undefined4 *puVar32;
  undefined4 *puVar33;
  uint *puVar34;
  uint **ppuVar35;
  uint *puVar36;
  undefined2 in_ES;
  uint *unaff_FS_OFFSET;
  bool bVar37;
  byte in_AF;
  byte in_TF;
  byte in_IF;
  byte bVar38;
  bool bVar39;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  undefined2 in_FPUStatusWord;
  uint uVar40;
  uint uVar41;
  uint uVar42;
  ulonglong uVar43;
  undefined8 uVar44;
  longlong lVar45;
  uint auStackY_399 [13];
  uint uStackY_365;
  undefined4 uStackY_360;
  uint *puStackY_35c;
  uint *puStackY_358;
  undefined4 uStackY_354;
  undefined4 uStackY_350;
  uint *puStackY_34c;
  uint *puStackY_348;
  size_t sStackY_344;
  uint *puStackY_340;
  uint *puStackY_33c;
  uint *puStack_334;
  uint *puStack_32c;
  uint *puStack_328;
  undefined4 uStack_324;
  uint uStack_320;
  uint *puStack_31c;
  uint *puStack_318;
  uint *puStack_314;
  uint *puStack_310;
  undefined4 uStack_30c;
  undefined4 uStack_308;
  uint *puStack_304;
  uint *puStack_300;
  uint *puStack_2fc;
  undefined4 uStack_2f8;
  uint *puStack_2f4;
  undefined4 *puStack_2f0;
  undefined4 *puStack_2ec;
  undefined4 uStack_2e8;
  undefined4 uStack_2e4;
  undefined4 *puStack_2e0;
  undefined4 *puStack_2dc;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  uint *local_2d0;
  undefined4 local_2cc;
  undefined4 local_2b0;
  undefined4 uStack_2ac;
  undefined4 uStack_2a8;
  undefined4 uStack_2a4;
  undefined4 *local_23c;
  uint local_230 [67];
  uint *local_124;
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  undefined4 uStack_f4;
  undefined1 *local_28;
  undefined1 *local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  bVar38 = 0;
  local_28 = &stack0xfffffffc;
  puVar34 = (uint *)&stack0xfffffffc;
  local_24 = (undefined1 *)&local_2d0;
  ppuVar35 = &local_2d0;
  local_18 = 0xffffffff;
  local_1c = &LAB_413cb890;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (uint)&local_20;
  uVar13 = unaff_FS_OFFSET[0xc];
  uVar8 = (ushort)((uint)unaff_EBX >> 0x10);
  local_230[0] = 0x20;
  if (*(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
      *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100) != 0x20) {
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_2d0;
                    /* WARNING: Could not recover jumptable at 0x413c7683. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)(uint)(ushort)((uVar8 >> 8 | (ushort)(((uVar8 & 0xff) << 0x10) >> 8)) ^
                                     0xe170))();
    return uVar43;
  }
  puVar28 = local_230;
  local_100 = 0x646e6552;
  uStack_fc = 0x61547265;
  uStack_f8 = 0x74656772;
  uStack_f4 = 0x73;
  local_230[1] = 0x7380ec7b;
  local_230[0] = 0x552fd411;
  local_230[3] = 0xbe4df872;
  local_230[2] = 0x24748d56;
  local_2cc = 0;
  local_2b0 = 0x5f74725f;
  uStack_2ac = 0x6c6c7546;
  uStack_2a8 = 0x6d617246;
  uStack_2a4 = 0x424665;
  if (_DAT_50fe2ac8 == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  puStack_2dc = &local_100;
  puStack_2e0 = &local_2b0;
  uStack_2d4 = 0;
  uStack_2d8 = 1;
  uStack_2e4 = 0x413c7876;
  local_2d0 = puVar28;
  local_23c = puStack_2e0;
  uVar13 = (**(code **)(_DAT_50fe2ac8 + 0x16c))();
  local_124[0xd] = uVar13;
  uVar13 = unaff_FS_OFFSET[0xc];
  uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
           *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
  local_230[0] = 0x20;
  if (uVar13 != 0x20) {
                    /* WARNING: Could not recover jumptable at 0x413c78fa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)(uVar13 & 0xffffff00))();
    return uVar43;
  }
  local_100 = 0x646e6552;
  uStack_fc = 0x61547265;
  uStack_f8 = 0x74656772;
  uStack_f4 = 0x73;
  local_230[1] = 0x7380ec7b;
  local_230[0] = 0x552fd411;
  local_230[3] = 0xbe4df872;
  local_230[2] = 0x24748d56;
  local_2cc = 0;
  local_2b0 = 0x5f74725f;
  uStack_2ac = 0x6c616d53;
  uStack_2a8 = 0x3042466c;
  uStack_2a4 = 0;
  if (_DAT_50fe2ac8 == 0) {
    return 0xe8e522a6;
  }
  uStack_2e4 = 0;
  uStack_2e8 = 1;
  puStack_2ec = &local_100;
  puStack_2f0 = &local_2b0;
  puStack_2f4 = (uint *)0x413c7ae8;
  local_2d0 = puVar28;
  uVar13 = (**(code **)(_DAT_50fe2ac8 + 0x16c))();
  local_124[0xe] = uVar13;
  uVar13 = unaff_FS_OFFSET[0xc];
  iVar21 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
           *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
  local_230[0] = 0x20;
  if (iVar21 != 0x20) {
                    /* WARNING: Could not recover jumptable at 0x413c7b63. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)CONCAT22((short)((uint)puVar28 >> 0x10),
                                (ushort)(CONCAT12(((ushort)iVar21 >> 0xc & 1) != 0,
                                                  CONCAT11((char)((uint)puVar28 >> 8) + '<',
                                                           (char)puVar28)) >> 2) &
                                (ushort)&puStack_2f0))();
    return uVar43;
  }
  while( true ) {
    ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
    puVar23 = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x12d49e1e;
    ppuVar35[0x28] = (uint *)0x3141b143;
    ppuVar35[0x75] = ppuVar35[0x29];
    ppuVar35[0x74] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4df801;
    ppuVar35[0x28] = (uint *)0x5011ea24;
    ppuVar35[0x77] = ppuVar35[0x29];
    ppuVar35[0x76] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[9] = (uint *)0xbe4df872;
    ppuVar35[8] = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[9];
    ppuVar35[0x2a] = ppuVar35[8];
    ppuVar35[8] = puVar28;
    ppuVar35[9] = (uint *)0x0;
    puVar15 = ppuVar35[8];
    uVar13 = puVar15[1];
    uVar40 = puVar15[2];
    uVar41 = puVar15[3];
    ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar15);
    ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
    ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
    ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
    ppuVar35[0x29] = (uint *)0x1fe18128;
    ppuVar35[0x28] = (uint *)0xa5ba64e;
    ppuVar35[9] = ppuVar35[0x29];
    ppuVar35[8] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4df872;
    ppuVar35[0x28] = (uint *)0x1536cb3a;
    ppuVar35[0xb] = ppuVar35[0x29];
    ppuVar35[10] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[1] = (uint *)0xbe4df872;
    *ppuVar35 = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar22 = *ppuVar35;
    puVar15 = ppuVar35[1];
    uVar13 = puVar22[1];
    uVar40 = puVar22[2];
    uVar41 = puVar22[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar22);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    uVar13 = *puVar23;
    if (uVar13 != 0) break;
    bVar38 = in_AF * -6;
    uVar13 = (uint)(byte)(bVar38 + (0x9f < bVar38 | in_AF * (bVar38 < 6)) * -0x60);
    out(0xd1,uVar13);
    bVar38 = 1;
    puVar28 = (uint *)((int)puVar28 + -1);
    if ((int)puVar28 < 0) goto LAB_413c7d4a;
    if ((POPCOUNT((uint)puVar28 & 0xff) & 1U) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    ppuVar35 = (uint **)&uStackY_365;
    puStack_2f0 = (undefined4 *)CONCAT22(puStack_2f0._2_2_,in_ES);
  }
  puStack_2fc = (uint *)(ppuVar35 + 0x74);
  puVar15 = (uint *)(ppuVar35 + 8);
LAB_413c7d4a:
  uStack_2f8 = 0x413c7d51;
  puStack_2f4 = puVar15;
  uVar13 = (**(code **)(uVar13 + 0x16c))();
  local_124[0xf] = uVar13;
  uVar13 = unaff_FS_OFFSET[0xc];
  uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
           *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
  ppuVar35[0x28] = (uint *)0x20;
  sVar27 = (short)puVar28;
  if (ppuVar35[0x28] != (uint *)uVar13) {
                    /* WARNING: Could not recover jumptable at 0x413c7dcf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)CONCAT22((short)(uVar13 >> 0x10),
                                (ushort)uVar13 | (short)&puStack_2f4 - sVar27 ^ 0x61b0U))();
    return uVar43;
  }
  ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
  piVar19 = (int *)ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x16f4cc09;
  ppuVar35[0x28] = (uint *)0x3047a05e;
  ppuVar35[0x75] = ppuVar35[0x29];
  ppuVar35[0x74] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d8b17;
  ppuVar35[0x28] = (uint *)0x5601f92e;
  ppuVar35[0x77] = ppuVar35[0x29];
  ppuVar35[0x76] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[9];
  ppuVar35[0x2a] = ppuVar35[8];
  ppuVar35[8] = puVar28;
  ppuVar35[9] = (uint *)0x0;
  puVar15 = ppuVar35[8];
  uVar13 = puVar15[1];
  uVar40 = puVar15[2];
  uVar41 = puVar15[3];
  ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar15);
  ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
  ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
  ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
  ppuVar35[0x29] = (uint *)0x4ef801c;
  ppuVar35[0x28] = (uint *)0x7a59b175;
  ppuVar35[9] = ppuVar35[0x29];
  ppuVar35[8] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d8a1d;
  ppuVar35[0x28] = (uint *)0x481bee09;
  ppuVar35[0xb] = ppuVar35[0x29];
  ppuVar35[10] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  while( true ) {
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar15 = *ppuVar35;
    uVar13 = puVar15[1];
    uVar40 = puVar15[2];
    uVar41 = puVar15[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar15);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    iVar21 = *piVar19;
    if (iVar21 != 0) break;
    puVar34 = (uint *)((int)puVar34 + -1);
    ppuVar35 = (uint **)0x8d5606c7;
    if (puVar34 == (uint *)0x0) {
      puStack_2f4 = local_124;
      *(char *)local_124 = (char)*local_124 + (char)piVar19;
    }
  }
  uStack_2f8 = 0;
  puStack_2fc = (uint *)0x1;
  puStack_300 = (uint *)(ppuVar35 + 0x74);
  puStack_304 = (uint *)(ppuVar35 + 8);
  uStack_308 = 0x413c7fc5;
  uVar13 = (**(code **)(iVar21 + 0x150))();
  local_124[0x10] = uVar13;
  uVar13 = unaff_FS_OFFSET[0xc];
  uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
           *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
  ppuVar35[0x28] = (uint *)0x20;
  uVar26 = (undefined2)((uint)puVar28 >> 0x10);
  if (ppuVar35[0x28] != (uint *)uVar13) {
                    /* WARNING: Could not recover jumptable at 0x413c803e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)CONCAT22(uVar26,sVar27 << ((byte)(uVar13 >> 8) >> 1 & 0x1f)))();
    return uVar43;
  }
  ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
  puVar15 = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x16f4cc09;
  ppuVar35[0x28] = (uint *)0x3047a05e;
  ppuVar35[0x75] = ppuVar35[0x29];
  ppuVar35[0x74] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d8b17;
  ppuVar35[0x28] = (uint *)0x5601f92e;
  ppuVar35[0x77] = ppuVar35[0x29];
  ppuVar35[0x76] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[9];
  ppuVar35[0x2a] = ppuVar35[8];
  ppuVar35[8] = puVar28;
  ppuVar35[9] = (uint *)0x0;
  puVar23 = ppuVar35[8];
  uVar13 = puVar23[1];
  uVar40 = puVar23[2];
  uVar41 = puVar23[3];
  ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar23);
  ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
  ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
  ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
  ppuVar35[0x29] = (uint *)0x4ef801c;
  ppuVar35[0x28] = (uint *)0x7a59b175;
  ppuVar35[9] = ppuVar35[0x29];
  ppuVar35[8] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d9c41;
  ppuVar35[0x28] = (uint *)0x491dff09;
  ppuVar35[0xb] = ppuVar35[0x29];
  ppuVar35[10] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[1];
  ppuVar35[0x2a] = *ppuVar35;
  *ppuVar35 = puVar28;
  ppuVar35[1] = (uint *)0x0;
  puVar23 = *ppuVar35;
  uVar13 = puVar23[1];
  uVar40 = puVar23[2];
  uVar41 = puVar23[3];
  ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar23);
  ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
  ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
  ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
  uVar13 = *puVar15;
  bVar39 = false;
  bVar37 = (POPCOUNT(uVar13 & 0xff) & 1U) == 0;
  if (uVar13 == 0) {
    UNRECOVERED_JUMPTABLE = (code *)swi(0xeb);
    uVar43 = (*UNRECOVERED_JUMPTABLE)();
    uVar13 = (uint)uVar43;
    if (bVar39) goto LAB_413c81f2_3;
    uVar13 = extraout_ECX;
    if (bVar37) {
      return uVar43;
    }
  }
  else {
    uStack_308 = 0;
    uStack_30c = 1;
LAB_413c81f2_3:
    *(uint *)(uVar13 + 0xe52c4a76) = *(uint *)(uVar13 + 0xe52c4a76) | uVar13 + 0xe3c24a0c;
    puStack_310 = (uint *)(ppuVar35 + 0x74);
    puStack_314 = (uint *)(ppuVar35 + 8);
    puStack_318 = (uint *)0x413c8211;
    uVar44 = (**(code **)(uVar13 + 0xe3c24b5c))();
    local_124[0x11] = (uint)uVar44;
    uVar13 = unaff_FS_OFFSET[0xc];
    uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
             *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
    uVar43 = CONCAT44((int)((ulonglong)uVar44 >> 0x20),0x80000);
  }
  ppuVar35[0x28] = (uint *)((uint)uVar43 >> 0xe | (uint)uVar43 << 0x12);
  bVar20 = (byte)((uint)puVar28 >> 8);
  if (ppuVar35[0x28] != (uint *)uVar13) {
                    /* WARNING: Could not recover jumptable at 0x413c828c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)(((int)(char)bVar20 << 0x16 |
                        (uint)(CONCAT14((byte)(uVar43 >> 0x28) < (byte)puVar34,(int)(char)bVar20) >>
                              0xb)) << 5 ^ 0x2753dfbc | 0x3ec25fc1))();
    return uVar43;
  }
  ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
  piVar19 = (int *)ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x16f4cc09;
  ppuVar35[0x28] = (uint *)0x3047a05e;
  ppuVar35[9] = ppuVar35[0x29];
  ppuVar35[8] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d8b17;
  ppuVar35[0x28] = (uint *)0x5601f92e;
  ppuVar35[0xb] = ppuVar35[0x29];
  ppuVar35[10] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[0x75] = (uint *)0xbe4df872;
  ppuVar35[0x74] = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[0x75];
  ppuVar35[0x2a] = ppuVar35[0x74];
  ppuVar35[0x74] = puVar28;
  ppuVar35[0x75] = (uint *)0x0;
  puVar15 = ppuVar35[0x74];
  uVar13 = puVar15[1];
  uVar40 = puVar15[2];
  uVar41 = puVar15[3];
  ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar15);
  ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
  ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
  ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
  ppuVar35[0x29] = (uint *)0x4ef801c;
  ppuVar35[0x28] = (uint *)0x7a59b175;
  ppuVar35[0x75] = ppuVar35[0x29];
  ppuVar35[0x74] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xd725a717;
  ppuVar35[0x28] = (uint *)&DAT_4310e809;
  ppuVar35[0x77] = ppuVar35[0x29];
  ppuVar35[0x76] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x54a3f0f2;
  ppuVar35[0x28] = (uint *)0xcafd6a0c;
  ppuVar35[0x79] = ppuVar35[0x29];
  ppuVar35[0x78] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xf19adca4;
  ppuVar35[0x28] = (uint *)0xf060f3d8;
  ppuVar35[0x7b] = ppuVar35[0x29];
  ppuVar35[0x7a] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[1];
  ppuVar35[0x2a] = *ppuVar35;
  ppuVar35[1] = (uint *)0x54d79895;
  *ppuVar35 = (uint *)0xa391026b;
  ppuVar35[0x2d] = ppuVar35[1];
  ppuVar35[0x2c] = *ppuVar35;
  ppuVar35[1] = (uint *)0xf19adca4;
  *ppuVar35 = (uint *)0xf060f3d8;
  ppuVar35[0x2f] = ppuVar35[1];
  ppuVar35[0x2e] = *ppuVar35;
  *ppuVar35 = puVar28;
  ppuVar35[1] = (uint *)0x0;
  puVar15 = *ppuVar35;
  uVar13 = puVar15[1];
  uVar40 = puVar15[2];
  uVar41 = puVar15[3];
  ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar15);
  ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
  ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
  ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
  uVar13 = puVar15[5];
  uVar40 = puVar15[6];
  uVar41 = puVar15[7];
  ppuVar35[0x78] = (uint *)((uint)ppuVar35[0x78] ^ puVar15[4]);
  ppuVar35[0x79] = (uint *)((uint)ppuVar35[0x79] ^ uVar13);
  ppuVar35[0x7a] = (uint *)((uint)ppuVar35[0x7a] ^ uVar40);
  ppuVar35[0x7b] = (uint *)((uint)ppuVar35[0x7b] ^ uVar41);
  if (*piVar19 == 0) {
    lVar45 = (longlong)*(int *)((int)ppuVar35[1] + 0x623de724) * -0x795b5e66;
    bVar37 = (int)lVar45 != lVar45;
    uVar13 = (uint)(byte)-bVar37;
    if (-1 < (int)((int)lVar45 + (int)ppuVar35[10] + (uint)bVar37)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    out(0xcb,uVar13);
    return CONCAT44(ppuVar35[1],uVar13);
  }
  puStack_310 = (uint *)0x0;
  puStack_314 = (uint *)0x1;
  puStack_318 = (uint *)(ppuVar35 + 8);
  puStack_31c = (uint *)(ppuVar35 + 0x74);
  uStack_320 = 0x413c853d;
  uVar13 = (**(code **)(*piVar19 + 0x150))();
  local_124[0x16] = uVar13;
  uVar13 = unaff_FS_OFFSET[0xc];
  uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
           *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
  ppuVar35[0x28] = (uint *)0x20;
  if (ppuVar35[0x28] != (uint *)uVar13) {
    uVar26 = (undefined2)(uVar13 >> 0x10);
    sVar9 = (char)(uVar13 >> 8) * 2;
    bVar20 = (byte)sVar9;
    bVar38 = bVar20 & 0x1f;
                    /* WARNING: Could not recover jumptable at 0x413c85b2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar43 = (*(code *)(CONCAT22(uVar26,(ushort)uVar13 >>
                                        ((bVar20 << bVar38 |
                                         (byte)(CONCAT22(uVar26,sVar9) >> 0x20 - bVar38)) & 0x1f))
                        << 6 | CONCAT22((short)((uint)local_124 >> 0x10),(short)local_124 - sVar27))
             )();
    return uVar43;
  }
  ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
  puVar24 = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x16f4cc09;
  ppuVar35[0x28] = (uint *)0x3047a05e;
  ppuVar35[9] = ppuVar35[0x29];
  ppuVar35[8] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4d8b17;
  ppuVar35[0x28] = (uint *)0x5601f92e;
  ppuVar35[0xb] = ppuVar35[0x29];
  ppuVar35[10] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[0x75] = (uint *)0xbe4df872;
  ppuVar35[0x74] = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[0x75];
  ppuVar35[0x2a] = ppuVar35[0x74];
  ppuVar35[0x74] = puVar28;
  ppuVar35[0x75] = (uint *)0x0;
  puVar15 = ppuVar35[0x74];
  uVar13 = puVar15[1];
  uVar40 = puVar15[2];
  uVar41 = puVar15[3];
  ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar15);
  ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
  ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
  ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
  ppuVar35[0x29] = (uint *)0x4ef801c;
  ppuVar35[0x28] = (uint *)0x7a59b175;
  ppuVar35[0x75] = ppuVar35[0x29];
  ppuVar35[0x74] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xd32c8b1c;
  ppuVar35[0x28] = (uint *)0x531be909;
  ppuVar35[0x77] = ppuVar35[0x29];
  ppuVar35[0x76] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x54d79895;
  ppuVar35[0x28] = (uint *)0xa3f46e1b;
  ppuVar35[0x79] = ppuVar35[0x29];
  ppuVar35[0x78] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xf19adca4;
  ppuVar35[0x28] = (uint *)0xf060f3d8;
  ppuVar35[0x7b] = ppuVar35[0x29];
  ppuVar35[0x7a] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[1];
  ppuVar35[0x2a] = *ppuVar35;
  ppuVar35[1] = (uint *)0x54d79895;
  *ppuVar35 = (uint *)0xa391026b;
  ppuVar35[0x2d] = ppuVar35[1];
  ppuVar35[0x2c] = *ppuVar35;
  ppuVar35[1] = (uint *)0xf19adca4;
  *ppuVar35 = (uint *)0xf060f3d8;
  ppuVar35[0x2f] = ppuVar35[1];
  ppuVar35[0x2e] = *ppuVar35;
  *ppuVar35 = puVar28;
  ppuVar35[1] = (uint *)0x0;
  puVar15 = *ppuVar35;
  uVar13 = puVar15[1];
  uVar40 = puVar15[2];
  uVar41 = puVar15[3];
  ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar15);
  ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
  ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
  ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
  uVar13 = puVar15[5];
  uVar40 = puVar15[6];
  uVar41 = puVar15[7];
  ppuVar35[0x78] = (uint *)((uint)ppuVar35[0x78] ^ puVar15[4]);
  ppuVar35[0x79] = (uint *)((uint)ppuVar35[0x79] ^ uVar13);
  ppuVar35[0x7a] = (uint *)((uint)ppuVar35[0x7a] ^ uVar40);
  ppuVar35[0x7b] = (uint *)((uint)ppuVar35[0x7b] ^ uVar41);
  puVar23 = (uint *)*puVar24;
  puVar15 = puVar34;
  if ((uint *)*puVar24 == (uint *)0x0) {
    uVar14 = in((short)ppuVar35[1]);
    LOCK();
    uVar13 = *puVar28;
    *(char *)puVar28 = (char)puVar28;
    UNLOCK();
    in_IF = 1;
    puVar15 = (uint *)CONCAT22((short)((uint)uVar14 >> 0x10),CONCAT11(0x7f,(char)uVar14));
    puVar28 = (uint *)CONCAT22(uVar26,CONCAT11(bVar20 ^ *(byte *)((int)local_124 + 0x386c49cd),
                                               (char)uVar13));
    puVar23 = puVar34;
  }
  uStack_320 = 0;
  uStack_324 = 1;
  puStack_328 = (uint *)(ppuVar35 + 8);
  puStack_32c = (uint *)(ppuVar35 + 0x74);
  uVar13 = (*(code *)puVar23[0x54])();
  local_124[0x12] = uVar13;
  uVar13 = *(uint *)(DAT_42501908 + 0x34ffb2c);
  if (uVar13 == 0) {
    uVar13 = 0;
    puVar34 = local_124;
  }
  else {
    ppuVar35[7] = (uint *)uVar13;
    if (uVar13 == 1) {
      uVar13 = 0xffffffff;
      puVar34 = (uint *)0x0;
    }
    else {
      local_124 = (uint *)(uVar13 & 0xfffffffe);
      uVar13 = 0xffffffff;
      puVar34 = (uint *)0x0;
      do {
        uVar13 = uVar13 >> 8 ^
                 *(uint *)(&DAT_420f2494 +
                          (uint)(byte)(*(byte *)(DAT_42501908 + 0x1000 + (int)puVar34) ^
                                      (byte)uVar13) * 4);
        uVar13 = uVar13 >> 8 ^
                 *(uint *)(&DAT_420f2494 +
                          (uint)(byte)(*(byte *)(DAT_42501908 + 0x1001 + (int)puVar34) ^
                                      (byte)uVar13) * 4);
        puVar34 = (uint *)((int)puVar34 + 2);
      } while (local_124 != puVar34);
    }
    if (((uint)ppuVar35[7] & 1) != 0) {
      uVar13 = uVar13 >> 8 ^
               *(uint *)(&DAT_420f2494 +
                        (uint)(byte)(*(byte *)(DAT_42501908 + 0x1000 + (int)puVar34) ^ (byte)uVar13)
                        * 4);
    }
    uVar13 = ~uVar13;
    puVar28 = (uint *)(ppuVar35 + 0x28);
    puVar34 = local_124;
  }
  if (uVar13 == *(uint *)(DAT_42501908 + 0x34ffb46)) {
    uVar13 = unaff_FS_OFFSET[0xc];
    uVar13 = *(int *)(uVar13 + 0xa8) + *(int *)(uVar13 + 0xa4) + *(int *)(uVar13 + 0xb8) +
             *(int *)(uVar13 + 0xbc) + *(int *)(uVar13 + 100);
    ppuVar35[0x28] = (uint *)0x20;
    if (ppuVar35[0x28] != (uint *)uVar13) {
      ppuVar35[0xae] = (uint *)0xffffffff;
      bVar38 = (byte)uVar13;
                    /* WARNING: Could not recover jumptable at 0x413c8986. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar43 = (*(code *)CONCAT22((short)(uVar13 >> 0x10),
                                  CONCAT11((byte)(uVar13 >> 8) &
                                           ((byte)((uVar13 >> (bVar38 & 0x1f) |
                                                   uVar13 << 0x20 - (bVar38 & 0x1f)) <<
                                                  (bVar38 & 0x1f)) | (byte)ppuVar35),bVar38)))();
      return uVar43;
    }
    ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
    piVar19 = (int *)ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x16f4cc09;
    ppuVar35[0x28] = (uint *)0x3047a05e;
    ppuVar35[0x75] = ppuVar35[0x29];
    ppuVar35[0x74] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4d8b17;
    ppuVar35[0x28] = (uint *)0x5601f92e;
    ppuVar35[0x77] = ppuVar35[0x29];
    ppuVar35[0x76] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[9] = (uint *)0xbe4df872;
    ppuVar35[8] = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[9];
    ppuVar35[0x2a] = ppuVar35[8];
    ppuVar35[8] = puVar28;
    ppuVar35[9] = (uint *)0x0;
    puVar23 = ppuVar35[8];
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar23);
    ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
    ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
    ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
    ppuVar35[0x29] = (uint *)0x4ef801c;
    ppuVar35[0x28] = (uint *)0x7a59b175;
    ppuVar35[9] = ppuVar35[0x29];
    ppuVar35[8] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe35a700;
    ppuVar35[0x28] = (uint *)0x5118ef09;
    ppuVar35[0xb] = ppuVar35[0x29];
    ppuVar35[10] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[1] = (uint *)0xbe4df872;
    *ppuVar35 = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar23 = *ppuVar35;
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar23);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    iVar21 = *piVar19;
    ppuVar35[0xae] = (uint *)0xffffffff;
    if (iVar21 == 0) {
      puVar28 = (uint *)&stack0xfffffcd1;
      puStack_32c._0_1_ = (undefined1)((uint)puVar15 >> 0x18);
      cVar12 = '\x13';
      do {
        puVar15 = puVar15 + -1;
        puVar28 = puVar28 + -1;
        *puVar28 = *puVar15;
        cVar12 = cVar12 + -1;
      } while ('\0' < cVar12);
      *(undefined2 *)((int)puVar34 + (uint)bVar38 * -2 + -0x1a) = in_FPUStatusWord;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    puStackY_33c = (uint *)(ppuVar35 + 8);
    puStack_334 = (uint *)0x1;
    puStackY_340 = (uint *)0x413c8b78;
    uVar13 = (**(code **)(iVar21 + 0x150))();
    puVar34 = ppuVar35[0x6b];
    puVar34[0x13] = uVar13;
    uVar13 = unaff_FS_OFFSET[0xc];
    iVar21 = *(int *)(uVar13 + 0xa8);
    iVar3 = *(int *)(uVar13 + 0xa4);
    iVar4 = *(int *)(uVar13 + 0xb8);
    iVar5 = *(int *)(uVar13 + 0xbc);
    iVar6 = *(int *)(uVar13 + 100);
    ppuVar35[0x28] = (uint *)0x20;
    if (ppuVar35[0x28] != (uint *)(iVar21 + iVar3 + iVar4 + iVar5 + iVar6)) {
                    /* WARNING: Could not recover jumptable at 0x413c8bfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar43 = (*(code *)CONCAT22((short)((uint)puVar34 >> 0x10),
                                  (ushort)puVar34 >> 0xb | (ushort)puVar34 << 5))();
      return uVar43;
    }
    ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
    piVar19 = (int *)ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x16f4cc09;
    ppuVar35[0x28] = (uint *)0x3047a05e;
    ppuVar35[0x75] = ppuVar35[0x29];
    ppuVar35[0x74] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4d8b17;
    ppuVar35[0x28] = (uint *)0x5601f92e;
    ppuVar35[0x77] = ppuVar35[0x29];
    ppuVar35[0x76] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[9] = (uint *)0xbe4df872;
    ppuVar35[8] = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[9];
    ppuVar35[0x2a] = ppuVar35[8];
    ppuVar35[8] = puVar28;
    ppuVar35[9] = (uint *)0x0;
    puVar23 = ppuVar35[8];
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar23);
    ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
    ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
    ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
    ppuVar35[0x29] = (uint *)0x4ef801c;
    ppuVar35[0x28] = (uint *)0x7a59b175;
    ppuVar35[9] = ppuVar35[0x29];
    ppuVar35[8] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe34a700;
    ppuVar35[0x28] = (uint *)0x5118ef09;
    ppuVar35[0xb] = ppuVar35[0x29];
    ppuVar35[10] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[1] = (uint *)0xbe4df872;
    *ppuVar35 = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar23 = *ppuVar35;
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar23);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    if (*piVar19 == 0) {
      UNRECOVERED_JUMPTABLE = (code *)swi(3);
      uVar43 = (*UNRECOVERED_JUMPTABLE)();
      return uVar43;
    }
    puStackY_340 = (uint *)0x0;
    sStackY_344 = 1;
    puStackY_348 = (uint *)(ppuVar35 + 0x74);
    puStackY_34c = (uint *)(ppuVar35 + 8);
    uStackY_350 = 0x413c8ddc;
    uVar44 = (**(code **)(*piVar19 + 0x150))();
    puVar34[0x14] = (uint)uVar44;
    uVar13 = unaff_FS_OFFSET[0xc];
    iVar21 = *(int *)(uVar13 + 0xa8);
    iVar3 = *(int *)(uVar13 + 0xa4);
    iVar4 = *(int *)(uVar13 + 0xb8);
    iVar5 = *(int *)(uVar13 + 0xbc);
    iVar6 = *(int *)(uVar13 + 100);
    ppuVar35[0x28] = (uint *)0x20;
    if (ppuVar35[0x28] != (uint *)(iVar21 + iVar3 + iVar4 + iVar5 + iVar6)) {
                    /* WARNING: Could not recover jumptable at 0x413c8e5e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar43 = (*(code *)CONCAT22((short)((ulonglong)uVar44 >> 0x30),
                                  (short)((ulonglong)uVar44 >> 0x20) << 3))();
      return uVar43;
    }
    ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
    puVar22 = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x16f4cc09;
    ppuVar35[0x28] = (uint *)0x3047a05e;
    ppuVar35[9] = ppuVar35[0x29];
    ppuVar35[8] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4d8b17;
    ppuVar35[0x28] = (uint *)0x5601f92e;
    ppuVar35[0xb] = ppuVar35[0x29];
    ppuVar35[10] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[0x75] = (uint *)0xbe4df872;
    ppuVar35[0x74] = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[0x75];
    ppuVar35[0x2a] = ppuVar35[0x74];
    ppuVar35[0x74] = puVar28;
    ppuVar35[0x75] = (uint *)0x0;
    puVar23 = ppuVar35[0x74];
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar23);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    ppuVar35[0x29] = (uint *)0x1cec8d13;
    ppuVar35[0x28] = (uint *)0x7a59b175;
    ppuVar35[0x75] = ppuVar35[0x29];
    ppuVar35[0x74] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xe1228c2d;
    ppuVar35[0x28] = (uint *)0x4010ec09;
    ppuVar35[0x77] = ppuVar35[0x29];
    ppuVar35[0x76] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x54d7f6f0;
    ppuVar35[0x28] = (uint *)0xc6e36118;
    ppuVar35[0x79] = ppuVar35[0x29];
    ppuVar35[0x78] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xf19adca4;
    ppuVar35[0x28] = (uint *)0xf060f3d8;
    ppuVar35[0x7b] = ppuVar35[0x29];
    ppuVar35[0x7a] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[1] = (uint *)0xbe4df872;
    *ppuVar35 = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    ppuVar35[1] = (uint *)0x54d79895;
    *ppuVar35 = (uint *)0xa391026b;
    ppuVar35[0x2d] = ppuVar35[1];
    ppuVar35[0x2c] = *ppuVar35;
    ppuVar35[1] = (uint *)0xf19adca4;
    *ppuVar35 = (uint *)0xf060f3d8;
    ppuVar35[0x2f] = ppuVar35[1];
    ppuVar35[0x2e] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar23 = *ppuVar35;
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar23);
    ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar13);
    ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar40);
    ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar41);
    uVar13 = (uint)ppuVar35[0x78];
    uVar40 = (uint)ppuVar35[0x79];
    uVar41 = (uint)ppuVar35[0x7a];
    uVar42 = (uint)ppuVar35[0x7b];
    while( true ) {
      uVar13 = uVar13 ^ puVar23[4];
      uVar40 = uVar40 ^ puVar23[5];
      uVar41 = uVar41 ^ puVar23[6];
      uVar42 = uVar42 ^ puVar23[7];
      ppuVar35[0x78] = (uint *)uVar13;
      ppuVar35[0x79] = (uint *)uVar40;
      ppuVar35[0x7a] = (uint *)uVar41;
      ppuVar35[0x7b] = (uint *)uVar42;
      puVar23 = (uint *)*puVar22;
      if (puVar23 != (uint *)0x0) break;
      puVar34 = puVar34 + (uint)bVar38 * -2 + 1;
      puVar23 = *ppuVar35;
      ppuVar35 = (uint **)(_DAT_b77f7baa * -0x583d105);
      while (bVar20 = (byte)((uint)puVar23 >> 8) & (byte)puVar23,
            puVar23 = (uint *)CONCAT22((short)((uint)puVar23 >> 0x10),CONCAT11(bVar20,(byte)puVar23)
                                      ), bVar20 == 0) {
        puVar22 = (uint *)((int)puVar22 + -1);
        if (puVar22 == (uint *)0x0) goto LAB_413c90e9;
      }
    }
LAB_413c90e9:
    uStackY_350 = 0;
    uStackY_354 = 1;
    puStackY_358 = (uint *)(ppuVar35 + 8);
    puStackY_35c = (uint *)(ppuVar35 + 0x74);
    uStackY_360 = 0x413c90fe;
    uVar44 = (*(code *)puVar23[0x54])();
    uVar40 = (uint)((ulonglong)uVar44 >> 0x20);
    puVar34[0x15] = (uint)uVar44;
    uVar13 = unaff_FS_OFFSET[0xc];
    iVar21 = *(int *)(uVar13 + 0xa8);
    iVar3 = *(int *)(uVar13 + 0xa4);
    iVar4 = *(int *)(uVar13 + 0xb8);
    iVar5 = *(int *)(uVar13 + 0xbc);
    iVar6 = *(int *)(uVar13 + 100);
    ppuVar35[0x28] = (uint *)0x20;
    if (ppuVar35[0x28] != (uint *)(iVar21 + iVar3 + iVar4 + iVar5 + iVar6)) {
                    /* WARNING: Could not recover jumptable at 0x413c9178. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar43 = (*(code *)(uVar40 >> 0x18 | (uVar40 & 0xff0000) >> 8 | (uVar40 & 0xff00) << 8 |
                         uVar40 << 0x18))();
      return uVar43;
    }
    ppuVar35[0x28] = (uint *)&DAT_50fe2ac8;
    puVar24 = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x16f4cc09;
    ppuVar35[0x28] = (uint *)0x3047a05e;
    ppuVar35[9] = ppuVar35[0x29];
    ppuVar35[8] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xbe4d8b17;
    ppuVar35[0x28] = (uint *)0x5601f92e;
    ppuVar35[0xb] = ppuVar35[0x29];
    ppuVar35[10] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[0x75] = (uint *)0xbe4df872;
    ppuVar35[0x74] = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[0x75];
    ppuVar35[0x2a] = ppuVar35[0x74];
    ppuVar35[0x74] = puVar28;
    ppuVar35[0x75] = (uint *)0x0;
    puVar23 = ppuVar35[0x74];
    uVar13 = puVar23[1];
    uVar40 = puVar23[2];
    uVar41 = puVar23[3];
    ppuVar35[8] = (uint *)((uint)ppuVar35[8] ^ *puVar23);
    ppuVar35[9] = (uint *)((uint)ppuVar35[9] ^ uVar13);
    ppuVar35[10] = (uint *)((uint)ppuVar35[10] ^ uVar40);
    ppuVar35[0xb] = (uint *)((uint)ppuVar35[0xb] ^ uVar41);
    ppuVar35[0x29] = (uint *)0x4ef801c;
    ppuVar35[0x28] = (uint *)0x7a59b175;
    ppuVar35[0x75] = ppuVar35[0x29];
    ppuVar35[0x74] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xe1258c1e;
    ppuVar35[0x28] = (uint *)0x4511e509;
    ppuVar35[0x77] = ppuVar35[0x29];
    ppuVar35[0x76] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x54d798e7;
    ppuVar35[0x28] = (uint *)0xccfd6d08;
    ppuVar35[0x79] = ppuVar35[0x29];
    ppuVar35[0x78] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0xf19adca4;
    ppuVar35[0x28] = (uint *)0xf060f3d8;
    ppuVar35[0x7b] = ppuVar35[0x29];
    ppuVar35[0x7a] = ppuVar35[0x28];
    ppuVar35[0x29] = (uint *)0x7380ec7b;
    ppuVar35[0x28] = (uint *)0x552fd411;
    ppuVar35[0x29] = ppuVar35[0x29];
    ppuVar35[0x28] = ppuVar35[0x28];
    ppuVar35[1] = (uint *)0xbe4df872;
    *ppuVar35 = (uint *)0x24748d56;
    ppuVar35[0x2b] = ppuVar35[1];
    ppuVar35[0x2a] = *ppuVar35;
    ppuVar35[1] = (uint *)0x54d79895;
    *ppuVar35 = (uint *)0xa391026b;
    ppuVar35[0x2d] = ppuVar35[1];
    ppuVar35[0x2c] = *ppuVar35;
    ppuVar35[1] = (uint *)0xf19adca4;
    *ppuVar35 = (uint *)0xf060f3d8;
    ppuVar35[0x2f] = ppuVar35[1];
    ppuVar35[0x2e] = *ppuVar35;
    *ppuVar35 = puVar28;
    ppuVar35[1] = (uint *)0x0;
    puVar23 = *ppuVar35;
    uVar13 = (uint)ppuVar35[1];
    while( true ) {
      uVar25 = _DAT_ca1a6e17;
      uVar40 = puVar23[1];
      uVar41 = puVar23[2];
      uVar42 = puVar23[3];
      ppuVar35[0x74] = (uint *)((uint)ppuVar35[0x74] ^ *puVar23);
      ppuVar35[0x75] = (uint *)((uint)ppuVar35[0x75] ^ uVar40);
      ppuVar35[0x76] = (uint *)((uint)ppuVar35[0x76] ^ uVar41);
      ppuVar35[0x77] = (uint *)((uint)ppuVar35[0x77] ^ uVar42);
      uVar40 = puVar23[5];
      uVar41 = puVar23[6];
      uVar42 = puVar23[7];
      ppuVar35[0x78] = (uint *)((uint)ppuVar35[0x78] ^ puVar23[4]);
      ppuVar35[0x79] = (uint *)((uint)ppuVar35[0x79] ^ uVar40);
      ppuVar35[0x7a] = (uint *)((uint)ppuVar35[0x7a] ^ uVar41);
      ppuVar35[0x7b] = (uint *)((uint)ppuVar35[0x7b] ^ uVar42);
      puVar23 = (uint *)*puVar24;
      uVar40 = 0;
      puVar22 = (uint *)ppuVar35;
      puVar36 = puVar34;
      if (puVar23 != (uint *)0x0) break;
      while( true ) {
        puVar34 = (uint *)((int)puVar36 + 1);
        puVar36 = (uint *)((int)puVar36 + (uint)bVar38 * -8 + 5);
        if ((POPCOUNT(uVar40 - *puVar34 & 0xff) & 1U) != 0) break;
        out((char)*puVar22,(short)uVar13);
        puVar24 = (undefined4 *)
                  CONCAT31((int3)((uint)puVar24 >> 8),
                           ((char)puVar24 - (char)uVar13) - (uVar40 < *puVar34));
        uVar40 = _DAT_ca1a6e17;
        puVar22 = (uint *)((int)puVar22 + (uint)bVar38 * -2 + 1);
      }
      pbVar1 = (byte *)(uVar13 + 0x5f);
      bVar20 = *pbVar1;
      *pbVar1 = (char)*pbVar1 >> 1;
      cVar12 = cRam56000000;
      puVar23 = (uint *)((int)puVar24 + (int)&uStack_320 + (uint)(bVar20 & 1));
      puVar34 = puVar36 + (uint)bVar38 * -2 + 1;
      ppuVar35 = (uint **)(puVar22 + (uint)bVar38 * -2 + 1);
      uVar41 = *puVar36;
      uVar40 = *puVar22;
      uVar42 = uVar40 - uVar41;
      puStack_32c = puVar15;
      if (!SBORROW4(uVar40,uVar41)) {
        ppuVar35 = (uint **)auStackY_399;
        LOCK();
        puVar7 = (undefined1 *)(CONCAT31((int3)(uVar25 >> 8),cRam56000000) + -0x75000000);
        uVar2 = *puVar7;
        *puVar7 = (char)(uVar25 >> 8);
        pcVar16 = (char *)CONCAT22((short)(uVar25 >> 0x10),CONCAT11(uVar2,cVar12));
        UNLOCK();
        puStack_328 = (uint *)((uint)(in_NT & 1) * 0x4000 | (uint)SBORROW4(uVar40,uVar41) * 0x800 |
                               (uint)bVar38 * 0x400 | (uint)(in_IF & 1) * 0x200 |
                               (uint)(in_TF & 1) * 0x100 | (uint)((int)uVar42 < 0) * 0x80 |
                               (uint)(uVar42 == 0) * 0x40 | (uint)(in_AF & 1) * 0x10 |
                               (uint)((POPCOUNT(uVar42 & 0xff) & 1U) == 0) * 4 |
                               (uint)(uVar40 < uVar41) | (uint)(in_ID & 1) * 0x200000 |
                               (uint)(in_VIP & 1) * 0x100000 | (uint)(in_VIF & 1) * 0x80000 |
                              (uint)(in_AC & 1) * 0x40000);
        cVar12 = cVar12 + *pcVar16;
        *(char *)((int)puVar23 + 0x29886) = *(char *)((int)puVar23 + 0x29886) + (char)puVar23;
        puVar28 = (uint *)CONCAT22((short)((uint)puVar28 >> 0x10),
                                   CONCAT11((char)((uint)puVar28 >> 8) + cVar12,(char)puVar28));
        LOCK();
        *(undefined1 *)(CONCAT31((int3)((uint)pcVar16 >> 8),cVar12) * 2 + -0x13850000) = uVar2;
        UNLOCK();
        *(byte *)((int)puVar28 + -0x39) = *(byte *)((int)puVar28 + -0x39) ^ 0x86;
        goto LAB_413c9431;
      }
      pbVar1 = (byte *)(uVar25 + (int)ppuVar35 * 4);
      *pbVar1 = *pbVar1 << 2 | *pbVar1 >> 6;
      uVar13 = CONCAT31((int3)(uVar13 >> 8),0x50);
      if (!SBORROW4((int)ppuVar35,*(int *)((uVar13 - 0x1e) + (int)puVar34 * 8))) goto LAB_413c9431;
      puVar24 = (undefined4 *)(uVar25 - 1);
      if (puVar24 == (undefined4 *)0x0) break;
      ppuVar35 = (uint **)((int)ppuVar35 + 1);
      *(char *)puVar23 = (char)*puVar23 + (char)puVar23;
      *(char *)((int)puVar28 + 0x4568b06) = *(char *)((int)puVar28 + 0x4568b06) + (char)puVar24;
    }
    uStack_324 = 0;
    puStack_328 = (uint *)0x1;
    puStack_32c = (uint *)(ppuVar35 + 8);
    puStack_334 = (uint *)0x413c941a;
    uVar13 = (*(code *)puVar23[0x54])();
    puVar34[0x17] = uVar13;
    uVar13 = (uint)ppuVar35[0xac];
    *unaff_FS_OFFSET = uVar13;
    return (ulonglong)uVar13;
  }
LAB_413c9431:
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd461;
  ppuVar35[0xa5] = ppuVar35[0x29];
  ppuVar35[0xa4] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0xbe4df872;
  ppuVar35[0x28] = (uint *)0x24748d56;
  ppuVar35[0xa7] = ppuVar35[0x29];
  ppuVar35[0xa6] = ppuVar35[0x28];
  ppuVar35[0x29] = (uint *)0x7380ec7b;
  ppuVar35[0x28] = (uint *)0x552fd411;
  ppuVar35[0x29] = ppuVar35[0x29];
  ppuVar35[0x28] = ppuVar35[0x28];
  ppuVar35[0x75] = (uint *)0xbe4df872;
  ppuVar35[0x74] = (uint *)0x24748d56;
  ppuVar35[0x2b] = ppuVar35[0x75];
  ppuVar35[0x2a] = ppuVar35[0x74];
  ppuVar35[0x74] = puVar28;
  ppuVar35[0x75] = (uint *)0x0;
  puVar34 = ppuVar35[0x74];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0xa4] = (uint *)((uint)ppuVar35[0xa4] ^ *puVar34);
  ppuVar35[0xa5] = (uint *)((uint)ppuVar35[0xa5] ^ uVar13);
  ppuVar35[0xa6] = (uint *)((uint)ppuVar35[0xa6] ^ uVar40);
  ppuVar35[0xa7] = (uint *)((uint)ppuVar35[0xa7] ^ uVar41);
  puStack_334 = (uint *)0x413c951a;
  sVar17 = _strlen((char *)(ppuVar35 + 0xa4));
  ppuVar35[0x6b] = (uint *)&puStack_32c;
  ppuVar35[0xa8] = (uint *)(ppuVar35 + 0xa4);
  ppuVar35[0xa9] = (uint *)sVar17;
  puStack_334 = puVar28;
  (*DAT_421b8e2c)();
  ppuVar35[0x75] = (uint *)0x5de78e1f;
  ppuVar35[0x74] = (uint *)0x671cac3e;
  ppuVar35[0x6d] = ppuVar35[0x75];
  ppuVar35[0x6c] = ppuVar35[0x74];
  ppuVar35[0x75] = (uint *)0xbe4df872;
  ppuVar35[0x74] = (uint *)0x241de33f;
  ppuVar35[0x6f] = ppuVar35[0x75];
  ppuVar35[0x6e] = ppuVar35[0x74];
  ppuVar35[0x75] = (uint *)0x7380ec7b;
  ppuVar35[0x74] = (uint *)0x552fd411;
  ppuVar35[0x75] = ppuVar35[0x75];
  ppuVar35[0x74] = ppuVar35[0x74];
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x77] = ppuVar35[1];
  ppuVar35[0x76] = *ppuVar35;
  *ppuVar35 = (uint *)(ppuVar35 + 0x74);
  ppuVar35[1] = (uint *)0x0;
  puVar34 = *ppuVar35;
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0x6c] = (uint *)((uint)ppuVar35[0x6c] ^ *puVar34);
  ppuVar35[0x6d] = (uint *)((uint)ppuVar35[0x6d] ^ uVar13);
  ppuVar35[0x6e] = (uint *)((uint)ppuVar35[0x6e] ^ uVar40);
  ppuVar35[0x6f] = (uint *)((uint)ppuVar35[0x6f] ^ uVar41);
  *ppuVar35 = (uint *)0x0;
  ppuVar35[1] = (uint *)0x0;
  ppuVar35[2] = (uint *)0x0;
  ppuVar35[3] = (uint *)0x0;
  ppuVar35[5] = (uint *)0x0;
  ppuVar35[4] = (uint *)0x0;
  puStackY_33c = (uint *)0x413c961c;
  sVar17 = _strlen((char *)puVar28);
  if ((int)sVar17 < 0) {
    ppuVar35[0xae] = (uint *)0xffffffff;
                    /* WARNING: Subroutine does not return */
    FUN_412cbf50();
  }
  if (sVar17 < 0x10) {
    ppuVar35[4] = (uint *)sVar17;
    ppuVar35[5] = (uint *)0xf;
    puStackY_33c = (uint *)(ppuVar35 + 0x28);
    sStackY_344 = 0x413c9653;
    puStackY_340 = (uint *)ppuVar35;
    FUN_4200c9a0();
    puVar34 = (uint *)ppuVar35;
  }
  else {
    ppuVar35[5] = (uint *)0xf;
    uVar13 = 0x16;
    if (0x16 < (sVar17 | 0xf)) {
      uVar13 = sVar17 | 0xf;
    }
    ppuVar35[0xae] = (uint *)0xffffffff;
    ppuVar35[7] = (uint *)uVar13;
    if (uVar13 < 0xfff) {
      puStackY_33c = (uint *)0x413c96ac;
      puVar34 = (uint *)__2_YAPAXI_Z();
    }
    else {
      puStackY_33c = (uint *)0x413c9692;
      uVar13 = __2_YAPAXI_Z();
      puVar34 = (uint *)(uVar13 + 0x23 & 0xffffffe0);
      puVar34[-1] = uVar13;
    }
    *ppuVar35 = puVar34;
    ppuVar35[4] = (uint *)sVar17;
    ppuVar35[5] = ppuVar35[7];
    puStackY_33c = (uint *)(ppuVar35 + 0x28);
    sStackY_344 = 0x413c96ca;
    puStackY_340 = puVar34;
    FUN_4200c9a0();
  }
  *(undefined1 *)(sVar17 + (int)puVar34) = 0;
  puStackY_33c = (uint *)0x413c96de;
  sStackY_344 = _strlen((char *)(ppuVar35 + 0x6c));
  uVar13 = (uint)ppuVar35[4];
  if ((int)ppuVar35[5] - uVar13 < sStackY_344) {
    ppuVar35[0xae] = (uint *)0x7;
    puStackY_340 = (uint *)CONCAT31(puStackY_340._1_3_,(char)ppuVar35[0x74]);
    puStackY_33c = (uint *)(ppuVar35 + 0x6c);
    puStackY_348 = (uint *)0x413c971f;
    puVar34 = (uint *)FUN_412b5500();
  }
  else {
    uVar40 = sStackY_344 + uVar13;
    ppuVar35[4] = (uint *)uVar40;
    ppuVar35[7] = (uint *)ppuVar35;
    if (0xf < ppuVar35[5]) {
      ppuVar35[7] = *ppuVar35;
    }
    puStackY_340 = (uint *)(uVar13 + (int)ppuVar35[7]);
    puStackY_33c = (uint *)(ppuVar35 + 0x6c);
    sStackY_344 = 0x413c974a;
    FUN_4200c9a0();
    *(undefined1 *)((int)ppuVar35[7] + uVar40) = 0;
    ppuVar35[0xae] = (uint *)0x8;
    puVar34 = (uint *)ppuVar35;
  }
  *(undefined8 *)(ppuVar35 + 0xc) = *(undefined8 *)(puVar34 + 4);
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[8] = (uint *)*puVar34;
  ppuVar35[9] = (uint *)uVar13;
  ppuVar35[10] = (uint *)uVar40;
  ppuVar35[0xb] = (uint *)uVar41;
  puVar34[4] = 0;
  puVar34[5] = 0xf;
  *(undefined1 *)puVar34 = 0;
  if (0xf < ppuVar35[0xd]) {
    ppuVar35[0x25] = ppuVar35[8];
  }
  ppuVar35[0xae] = (uint *)0x8;
  puStackY_33c = (uint *)0x40;
  puStackY_340 = (uint *)0x2;
  sStackY_344 = (size_t)ppuVar35[0x25];
  puStackY_348 = (uint *)0x413c97b0;
  FUN_413cf630();
  if (0xf < ppuVar35[0xd]) {
    uVar13 = (uint)ppuVar35[8];
    uVar40 = uVar13;
    if ((0xfff < (int)ppuVar35[0xd] + 1U) &&
       (uVar40 = *(uint *)(uVar13 - 4), 0x1f < (uVar13 - 4) - uVar40)) goto LAB_413ca2bc;
    puStackY_340 = (uint *)0x413c97e5;
    puStackY_33c = (uint *)uVar40;
    FUN_41da7be5();
  }
  ppuVar35[0xc] = (uint *)0x0;
  ppuVar35[0xd] = (uint *)0xf;
  *(undefined1 *)(ppuVar35 + 8) = 0;
  if (0xf < ppuVar35[5]) {
    uVar13 = (uint)*ppuVar35;
    uVar40 = uVar13;
    if ((0xfff < (int)ppuVar35[5] + 1U) &&
       (uVar40 = *(uint *)(uVar13 - 4), 0x1f < (uVar13 - 4) - uVar40)) goto LAB_413ca2bc;
    puStackY_340 = (uint *)0x413c982e;
    puStackY_33c = (uint *)uVar40;
    FUN_41da7be5();
  }
  ppuVar35[0xae] = (uint *)0x9;
  puStackY_33c = (uint *)0x1;
  puStackY_340 = (uint *)&DAT_4217ab99;
  sStackY_344 = 0x413c984f;
  FUN_412da840();
  FUN_413c7110();
  ppuVar35[0xa0] = (uint *)0x0;
  ppuVar35[0xa1] = (uint *)0x0;
  ppuVar35[0xa2] = (uint *)0x0;
  ppuVar35[0xae] = (uint *)0xa;
  puStackY_33c = (uint *)0x413c988e;
  FUN_41d9f9c0();
  ppuVar35[0x25] = (uint *)&puStack_334;
  *(undefined1 *)(ppuVar35 + 0x6c) = 0;
  ppuVar35[0x6e] = (uint *)0x0;
  sStackY_344 = CONCAT31(sStackY_344._1_3_,5);
  ppuVar35[7] = &sStackY_344;
  puStackY_33c = (uint *)0xd;
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x305fad65;
  ppuVar35[1] = ppuVar35[9];
  *ppuVar35 = ppuVar35[8];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[3] = ppuVar35[9];
  ppuVar35[2] = ppuVar35[8];
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x552fd411;
  ppuVar35[9] = ppuVar35[9];
  ppuVar35[8] = ppuVar35[8];
  ppuVar35[0x21] = (uint *)0xbe4df872;
  ppuVar35[0x20] = (uint *)0x24748d56;
  ppuVar35[0xb] = ppuVar35[0x21];
  ppuVar35[10] = ppuVar35[0x20];
  ppuVar35[0x20] = (uint *)(ppuVar35 + 8);
  ppuVar35[0x21] = (uint *)0x0;
  puVar34 = ppuVar35[0x20];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  *ppuVar35 = (uint *)((uint)*ppuVar35 ^ *puVar34);
  ppuVar35[1] = (uint *)((uint)ppuVar35[1] ^ uVar13);
  ppuVar35[2] = (uint *)((uint)ppuVar35[2] ^ uVar40);
  ppuVar35[3] = (uint *)((uint)ppuVar35[3] ^ uVar41);
  ppuVar35[0xae] = (uint *)0x11;
  ppuVar35[0x73] = (uint *)ppuVar35;
  puStackY_34c = (uint *)0x413c997b;
  puStackY_348 = (uint *)ppuVar35;
  pbVar18 = (byte *)FUN_413caa20();
  bVar38 = *pbVar18;
  puStackY_348 = (uint *)(uint)bVar38;
  pbVar1 = (byte *)ppuVar35[7];
  *pbVar18 = *pbVar1;
  *pbVar1 = bVar38;
  uVar44 = *(undefined8 *)(pbVar18 + 8);
  *(undefined8 *)(pbVar18 + 8) = *(undefined8 *)(pbVar1 + 8);
  *(undefined8 *)(pbVar1 + 8) = uVar44;
  ppuVar35[0xae] = (uint *)0x0;
  puStackY_34c = (uint *)0x413c99b1;
  uVar14 = FUN_4130ed20();
  uVar13 = (uint)ppuVar35[0x25];
  *(undefined4 *)(uVar13 - 4) = uVar14;
  *(undefined4 *)(uVar13 - 4) = 0;
  *(undefined4 *)(uVar13 - 8) = 0;
  ppuVar35[7] = (uint *)(uVar13 - 0x10);
  *(undefined1 *)(uVar13 - 0x10) = 3;
  ppuVar35[0xae] = (uint *)0xb;
  *(uint ***)(uVar13 - 0x14) = ppuVar35 + 0xa8;
  *(undefined4 *)(uVar13 - 0x18) = 0x413c99e7;
  uVar14 = FUN_413c3e60();
  ppuVar35[0x24] = (undefined4 *)((int)ppuVar35[7] + 8U);
  *(undefined4 *)((int)ppuVar35[7] + 8U) = uVar14;
  ppuVar35[9] = (uint *)0x73809f16;
  ppuVar35[8] = (uint *)0x345db561;
  ppuVar35[1] = ppuVar35[9];
  *ppuVar35 = ppuVar35[8];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[3] = ppuVar35[9];
  ppuVar35[2] = ppuVar35[8];
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x552fd411;
  ppuVar35[9] = ppuVar35[9];
  ppuVar35[8] = ppuVar35[8];
  ppuVar35[0x21] = (uint *)0xbe4df872;
  ppuVar35[0x20] = (uint *)0x24748d56;
  ppuVar35[0xb] = ppuVar35[0x21];
  ppuVar35[10] = ppuVar35[0x20];
  ppuVar35[0x20] = (uint *)(ppuVar35 + 8);
  ppuVar35[0x21] = (uint *)0x0;
  puVar34 = ppuVar35[0x20];
  uVar40 = puVar34[1];
  uVar41 = puVar34[2];
  uVar42 = puVar34[3];
  *ppuVar35 = (uint *)((uint)*ppuVar35 ^ *puVar34);
  ppuVar35[1] = (uint *)((uint)ppuVar35[1] ^ uVar40);
  ppuVar35[2] = (uint *)((uint)ppuVar35[2] ^ uVar41);
  ppuVar35[3] = (uint *)((uint)ppuVar35[3] ^ uVar42);
  ppuVar35[0xae] = (uint *)0x10;
  *(uint ***)(uVar13 - 0x14) = ppuVar35;
  *(undefined4 *)(uVar13 - 0x18) = 0x413c9aab;
  FUN_413caa20();
  ppuVar35[9] = (uint *)0x73808214;
  ppuVar35[8] = (uint *)0x264eb163;
  ppuVar35[0x21] = ppuVar35[9];
  ppuVar35[0x20] = ppuVar35[8];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[0x23] = ppuVar35[9];
  ppuVar35[0x22] = ppuVar35[8];
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x552fd411;
  ppuVar35[9] = ppuVar35[9];
  ppuVar35[8] = ppuVar35[8];
  ppuVar35[0x1d] = (uint *)0xbe4df872;
  ppuVar35[0x1c] = (uint *)0x24748d56;
  ppuVar35[0xb] = ppuVar35[0x1d];
  ppuVar35[10] = ppuVar35[0x1c];
  ppuVar35[0x1c] = (uint *)(ppuVar35 + 8);
  ppuVar35[0x1d] = (uint *)0x0;
  puVar34 = ppuVar35[0x1c];
  uVar40 = puVar34[1];
  uVar41 = puVar34[2];
  uVar42 = puVar34[3];
  ppuVar35[0x20] = (uint *)((uint)ppuVar35[0x20] ^ *puVar34);
  ppuVar35[0x21] = (uint *)((uint)ppuVar35[0x21] ^ uVar40);
  ppuVar35[0x22] = (uint *)((uint)ppuVar35[0x22] ^ uVar41);
  ppuVar35[0x23] = (uint *)((uint)ppuVar35[0x23] ^ uVar42);
  *(uint ***)(uVar13 - 0x14) = ppuVar35 + 0x20;
  *(undefined4 *)(uVar13 - 0x18) = 0x413c9b51;
  pbVar18 = (byte *)FUN_413caa20();
  bVar38 = *pbVar18;
  pbVar1 = (byte *)ppuVar35[7];
  *pbVar18 = *pbVar1;
  *pbVar1 = bVar38;
  uVar44 = *(undefined8 *)(pbVar18 + 8);
  *(undefined8 *)(pbVar18 + 8) = *(undefined8 *)(pbVar1 + 8);
  *(undefined8 *)(pbVar1 + 8) = uVar44;
  ppuVar35[0xae] = (uint *)0x1;
  *(uint *)(uVar13 - 0x14) = (uint)bVar38;
  *(undefined4 *)(uVar13 - 0x18) = 0x413c9b88;
  uVar14 = FUN_4130ed20();
  uVar13 = (uint)ppuVar35[0x25];
  *(undefined4 *)(uVar13 - 4) = uVar14;
  ppuVar35[7] = (uint *)(uVar13 - 0x10);
  ppuVar35[0xae] = (uint *)0xb;
  *(uint ***)(uVar13 - 0x14) = ppuVar35 + 8;
  puVar29 = (uint *)(uVar13 - 0x18);
  *(undefined4 *)(uVar13 - 0x18) = 0x413c9ba8;
  func_0x41d9fa50();
  puVar7 = (undefined1 *)ppuVar35[7];
  *(undefined4 *)(puVar7 + 0xc) = 0;
  *(undefined4 *)(puVar7 + 8) = 0;
  *puVar7 = 3;
  ppuVar35[0xae] = (uint *)0xe;
  *puVar29 = 0x18;
  puVar29[-1] = 0x413c9bd0;
  puVar34 = (uint *)__2_YAPAXI_Z();
  uVar13 = (uint)ppuVar35[7];
  *(undefined8 *)(puVar34 + 4) = *(undefined8 *)(ppuVar35 + 0xc);
  uVar40 = (uint)ppuVar35[9];
  uVar41 = (uint)ppuVar35[10];
  uVar42 = (uint)ppuVar35[0xb];
  *puVar34 = (uint)ppuVar35[8];
  puVar34[1] = uVar40;
  puVar34[2] = uVar41;
  puVar34[3] = uVar42;
  ppuVar35[0xc] = (uint *)0x0;
  ppuVar35[0xd] = (uint *)0xf;
  *(undefined1 *)(ppuVar35 + 8) = 0;
  ppuVar35[0x24] = (undefined4 *)(uVar13 + 8);
  *(undefined4 *)(uVar13 + 8) = puVar34;
  ppuVar35[1] = (uint *)0x73809f16;
  *ppuVar35 = (uint *)0x345db561;
  ppuVar35[0x21] = ppuVar35[1];
  ppuVar35[0x20] = *ppuVar35;
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x23] = ppuVar35[1];
  ppuVar35[0x22] = *ppuVar35;
  ppuVar35[1] = (uint *)0x7380ec7b;
  *ppuVar35 = (uint *)0x552fd411;
  ppuVar35[1] = ppuVar35[1];
  *ppuVar35 = *ppuVar35;
  ppuVar35[0x1d] = (uint *)0xbe4df872;
  ppuVar35[0x1c] = (uint *)0x24748d56;
  ppuVar35[3] = ppuVar35[0x1d];
  ppuVar35[2] = ppuVar35[0x1c];
  ppuVar35[0x1c] = (uint *)ppuVar35;
  ppuVar35[0x1d] = (uint *)0x0;
  puVar34 = ppuVar35[0x1c];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0x20] = (uint *)((uint)ppuVar35[0x20] ^ *puVar34);
  ppuVar35[0x21] = (uint *)((uint)ppuVar35[0x21] ^ uVar13);
  ppuVar35[0x22] = (uint *)((uint)ppuVar35[0x22] ^ uVar40);
  ppuVar35[0x23] = (uint *)((uint)ppuVar35[0x23] ^ uVar41);
  ppuVar35[0xae] = (uint *)0xf;
  *puVar29 = (uint)(ppuVar35 + 0x20);
  puVar29[-1] = 0x413c9cb0;
  FUN_413caa20();
  ppuVar35[1] = (uint *)0x7380ec7b;
  *ppuVar35 = (uint *)0x2542a175;
  ppuVar35[0x1d] = ppuVar35[1];
  ppuVar35[0x1c] = *ppuVar35;
  ppuVar35[1] = (uint *)0xbe4df872;
  *ppuVar35 = (uint *)0x24748d56;
  ppuVar35[0x1f] = ppuVar35[1];
  ppuVar35[0x1e] = *ppuVar35;
  ppuVar35[1] = (uint *)0x7380ec7b;
  *ppuVar35 = (uint *)0x552fd411;
  ppuVar35[1] = ppuVar35[1];
  *ppuVar35 = *ppuVar35;
  ppuVar35[0x27] = (uint *)0xbe4df872;
  ppuVar35[0x26] = (uint *)0x24748d56;
  ppuVar35[3] = ppuVar35[0x27];
  ppuVar35[2] = ppuVar35[0x26];
  ppuVar35[0x26] = (uint *)ppuVar35;
  ppuVar35[0x27] = (uint *)0x0;
  puVar34 = ppuVar35[0x26];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0x1c] = (uint *)((uint)ppuVar35[0x1c] ^ *puVar34);
  ppuVar35[0x1d] = (uint *)((uint)ppuVar35[0x1d] ^ uVar13);
  ppuVar35[0x1e] = (uint *)((uint)ppuVar35[0x1e] ^ uVar40);
  ppuVar35[0x1f] = (uint *)((uint)ppuVar35[0x1f] ^ uVar41);
  *puVar29 = (uint)(ppuVar35 + 0x1c);
  puVar29[-1] = 0x413c9d51;
  pbVar18 = (byte *)FUN_413caa20();
  bVar38 = *pbVar18;
  pbVar1 = (byte *)ppuVar35[7];
  *pbVar18 = *pbVar1;
  *pbVar1 = bVar38;
  uVar44 = *(undefined8 *)(pbVar18 + 8);
  *(undefined8 *)(pbVar18 + 8) = *(undefined8 *)(pbVar1 + 8);
  *(undefined8 *)(pbVar1 + 8) = uVar44;
  ppuVar35[0xae] = (uint *)0x2;
  *puVar29 = (uint)bVar38;
  puVar29[-1] = 0x413c9d88;
  FUN_4130ed20();
  uVar13 = (uint)ppuVar35[0x25];
  uVar40 = (uint)ppuVar35[0xd];
  if (0xf < uVar40) {
    uVar42 = (uint)ppuVar35[8];
    uVar41 = uVar40 + 1;
    uVar25 = uVar42;
    if (0xfff < uVar41) {
      uVar25 = *(uint *)(uVar42 - 4);
      if (0x1f < (uVar42 - 4) - uVar25) goto LAB_413ca2bc;
      uVar41 = uVar40 + 0x24;
    }
    *(uint *)(uVar13 - 4) = uVar41;
    *(uint *)(uVar13 - 8) = uVar25;
    *(undefined4 *)(uVar13 - 0xc) = 0x413c9dc3;
    uVar40 = FUN_41da7be5();
  }
  ppuVar35[0xa3] = (uint *)uVar13;
  *(uint *)(uVar13 - 4) = uVar40;
  ppuVar35[0x24] = (uint *)(uVar13 - 0x10);
  ppuVar35[7] = ppuVar35[0xa0];
  ppuVar35[0x25] = ppuVar35[0xa1];
  *ppuVar35 = (uint *)0x0;
  ppuVar35[1] = (uint *)0x0;
  ppuVar35[2] = (uint *)0x0;
  ppuVar35[3] = (uint *)0x0;
  ppuVar35[4] = (uint *)0x0;
  ppuVar35[5] = (uint *)0xf;
  ppuVar35[0xae] = (uint *)0x12;
  *(undefined4 *)(uVar13 - 0x14) = 0x48;
  *(undefined4 *)(uVar13 - 0x18) = 0;
  *(undefined4 *)(uVar13 - 0x1c) = 0;
  *(undefined4 *)(uVar13 - 0x20) = 0x413c9e17;
  FUN_413c5200();
  uVar40 = (uint)ppuVar35[7];
  uVar41 = (uint)ppuVar35[0x25];
  UNRECOVERED_JUMPTABLE = *(code **)((int)ppuVar35[8] + 0x18);
  ppuVar35[0xae] = (uint *)0x13;
  *(undefined4 *)(uVar13 - 0x14) = 1;
  *(undefined4 *)(uVar13 - 0x18) = 0;
  *(uint *)(uVar13 - 0x1c) = uVar41 - uVar40;
  *(uint *)(uVar13 - 0x20) = uVar40;
  puVar30 = (undefined1 *)(uVar13 - 0x24);
  *(undefined4 *)(uVar13 - 0x24) = 0x413c9e3d;
  (*UNRECOVERED_JUMPTABLE)();
  uVar11 = uRam4207095c;
  uVar10 = uRam42070958;
  uVar14 = uRam42070954;
  uVar13 = (uint)ppuVar35[8];
  *(undefined4 *)(puVar30 + -0x10) = _DAT_42070950;
  *(undefined4 *)(puVar30 + -0xc) = uVar14;
  *(undefined4 *)(puVar30 + -8) = uVar10;
  *(undefined4 *)(puVar30 + -4) = uVar11;
  UNRECOVERED_JUMPTABLE = *(code **)(uVar13 + 0x18);
  puVar31 = puVar30 + -0x14;
  *(undefined4 *)(puVar30 + -0x14) = 0x413c9e54;
  (*UNRECOVERED_JUMPTABLE)();
  *(undefined4 *)(puVar31 + -4) = 0x413c9e5c;
  lVar45 = FUN_41e53470();
  uVar13 = (uint)lVar45;
  if (lVar45 != 0) {
    if (uVar13 == 0) {
      ppuVar35[4] = (uint *)0x0;
      *(undefined1 *)ppuVar35 = 0;
      ppuVar35[0x73] = (uint *)ppuVar35;
      uVar13 = 0;
    }
    else {
      if (uVar13 < 0x10) {
        ppuVar35[4] = (uint *)uVar13;
        *(uint *)(puVar31 + -4) = uVar13;
        *(undefined4 *)(puVar31 + -8) = 0;
        *(uint ***)(puVar31 + -0xc) = ppuVar35;
        *(undefined4 *)(puVar31 + -0x10) = 0x413c9eb5;
        _memset(*(void **)(puVar31 + -0xc),*(int *)(puVar31 + -8),*(size_t *)(puVar31 + -4));
        *(undefined1 *)((int)ppuVar35 + uVar13) = 0;
      }
      else {
        puVar31[-0xc] = (char)ppuVar35[0x20];
        *(uint *)(puVar31 + -8) = uVar13;
        *(uint *)(puVar31 + -0x10) = uVar13;
        *(undefined4 *)(puVar31 + -4) = 0;
        *(undefined4 *)(puVar31 + -0x14) = 0x413c9ea5;
        FUN_413bb300();
      }
      if (0xf < ppuVar35[5]) {
        ppuVar35[0x73] = *ppuVar35;
      }
      uVar13 = (uint)ppuVar35[4];
    }
    *(uint *)(puVar31 + -4) = uVar13;
    *(uint **)(puVar31 + -8) = ppuVar35[0x73];
    *(undefined4 *)(puVar31 + -0xc) = 0x413c9edc;
    FUN_41e53550();
  }
  ppuVar35[8] = (uint *)&PTR_LAB_420717c4;
  ppuVar35[9] = (uint *)&PTR_LAB_42070d8c;
  if (ppuVar35[0x1b] != (undefined4 *)0x0) {
    puVar24 = (undefined4 *)*ppuVar35[0x1b];
    *(undefined4 *)(puVar31 + -4) = 1;
    UNRECOVERED_JUMPTABLE = (code *)*puVar24;
    puVar32 = (undefined4 *)(puVar31 + -8);
    puVar31 = puVar31 + -8;
    *puVar32 = 0x413c9ef7;
    (*UNRECOVERED_JUMPTABLE)();
  }
  ppuVar35[8] = (uint *)&PTR_LAB_42071244;
  ppuVar35[9] = (uint *)&PTR_LAB_420714d8;
  uVar13 = (uint)ppuVar35[0x16];
  if (uVar13 != 0) {
    uVar40 = (uint)ppuVar35[0x15];
    if (ppuVar35[0x14] < ppuVar35[0x15]) {
      uVar40 = (uint)ppuVar35[0x14];
    }
    *(uint *)(puVar31 + -4) = uVar40;
    *(undefined4 *)(puVar31 + -8) = 0;
    *(uint *)(puVar31 + -0xc) = uVar13;
    *(undefined4 *)(puVar31 + -0x10) = 0x413c9f20;
    _memset(*(void **)(puVar31 + -0xc),*(int *)(puVar31 + -8),*(size_t *)(puVar31 + -4));
    ppuVar35[0xae] = (uint *)0x3;
    *(uint *)(puVar31 + -4) = uVar13;
    *(undefined4 *)(puVar31 + -8) = 0x413c9f33;
    thunk_FUN_4203168a();
  }
  if (ppuVar35[0xc] != (undefined4 *)0x0) {
    puVar24 = (undefined4 *)*ppuVar35[0xc];
    *(undefined4 *)(puVar31 + -4) = 1;
    UNRECOVERED_JUMPTABLE = (code *)*puVar24;
    puVar33 = (undefined4 *)(puVar31 + -8);
    puVar31 = puVar31 + -8;
    *puVar33 = 0x413c9f43;
    (*UNRECOVERED_JUMPTABLE)();
    ppuVar35[0xae] = (uint *)0xc;
  }
  puVar7 = (undefined1 *)ppuVar35[0x24];
  *(undefined4 *)(puVar7 + 0xc) = 0;
  *(undefined4 *)(puVar7 + 8) = 0;
  *puVar7 = 3;
  ppuVar35[0xae] = (uint *)0xc;
  *(undefined4 *)(puVar31 + -4) = 0x18;
  *(undefined4 *)(puVar31 + -8) = 0x413c9f75;
  puVar34 = (uint *)__2_YAPAXI_Z();
  uVar13 = (uint)ppuVar35[0x24];
  *(undefined8 *)(puVar34 + 4) = *(undefined8 *)(ppuVar35 + 4);
  uVar40 = (uint)ppuVar35[1];
  uVar41 = (uint)ppuVar35[2];
  uVar42 = (uint)ppuVar35[3];
  *puVar34 = (uint)*ppuVar35;
  puVar34[1] = uVar40;
  puVar34[2] = uVar41;
  puVar34[3] = uVar42;
  ppuVar35[4] = (uint *)0x0;
  ppuVar35[5] = (uint *)0xf;
  *(undefined1 *)ppuVar35 = 0;
  ppuVar35[7] = (undefined4 *)(uVar13 + 8);
  *(undefined4 *)(uVar13 + 8) = puVar34;
  ppuVar35[9] = (uint *)0x73809f16;
  ppuVar35[8] = (uint *)0x345db561;
  ppuVar35[0x21] = ppuVar35[9];
  ppuVar35[0x20] = ppuVar35[8];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[0x23] = ppuVar35[9];
  ppuVar35[0x22] = ppuVar35[8];
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x552fd411;
  ppuVar35[9] = ppuVar35[9];
  ppuVar35[8] = ppuVar35[8];
  ppuVar35[0x1d] = (uint *)0xbe4df872;
  ppuVar35[0x1c] = (uint *)0x24748d56;
  ppuVar35[0xb] = ppuVar35[0x1d];
  ppuVar35[10] = ppuVar35[0x1c];
  ppuVar35[0x1c] = (uint *)(ppuVar35 + 8);
  ppuVar35[0x1d] = (uint *)0x0;
  puVar34 = ppuVar35[0x1c];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0x20] = (uint *)((uint)ppuVar35[0x20] ^ *puVar34);
  ppuVar35[0x21] = (uint *)((uint)ppuVar35[0x21] ^ uVar13);
  ppuVar35[0x22] = (uint *)((uint)ppuVar35[0x22] ^ uVar40);
  ppuVar35[0x23] = (uint *)((uint)ppuVar35[0x23] ^ uVar41);
  ppuVar35[0xae] = (uint *)0xd;
  *(uint ***)(puVar31 + -4) = ppuVar35 + 0x20;
  *(undefined4 *)(puVar31 + -8) = 0x413ca05b;
  FUN_413caa20();
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x555db762;
  ppuVar35[0x1d] = ppuVar35[9];
  ppuVar35[0x1c] = ppuVar35[8];
  ppuVar35[9] = (uint *)0xbe4df872;
  ppuVar35[8] = (uint *)0x24748d56;
  ppuVar35[0x1f] = ppuVar35[9];
  ppuVar35[0x1e] = ppuVar35[8];
  ppuVar35[9] = (uint *)0x7380ec7b;
  ppuVar35[8] = (uint *)0x552fd411;
  ppuVar35[9] = ppuVar35[9];
  ppuVar35[8] = ppuVar35[8];
  ppuVar35[0x27] = (uint *)0xbe4df872;
  ppuVar35[0x26] = (uint *)0x24748d56;
  ppuVar35[0xb] = ppuVar35[0x27];
  ppuVar35[10] = ppuVar35[0x26];
  ppuVar35[0x26] = (uint *)(ppuVar35 + 8);
  ppuVar35[0x27] = (uint *)0x0;
  puVar34 = ppuVar35[0x26];
  uVar13 = puVar34[1];
  uVar40 = puVar34[2];
  uVar41 = puVar34[3];
  ppuVar35[0x1c] = (uint *)((uint)ppuVar35[0x1c] ^ *puVar34);
  ppuVar35[0x1d] = (uint *)((uint)ppuVar35[0x1d] ^ uVar13);
  ppuVar35[0x1e] = (uint *)((uint)ppuVar35[0x1e] ^ uVar40);
  ppuVar35[0x1f] = (uint *)((uint)ppuVar35[0x1f] ^ uVar41);
  *(uint ***)(puVar31 + -4) = ppuVar35 + 0x1c;
  *(undefined4 *)(puVar31 + -8) = 0x413ca104;
  pbVar18 = (byte *)FUN_413caa20();
  bVar38 = *pbVar18;
  *pbVar18 = 3;
  pbVar1 = (byte *)ppuVar35[0x24];
  *pbVar1 = bVar38;
  uVar44 = *(undefined8 *)(pbVar18 + 8);
  *(undefined8 *)(pbVar18 + 8) = *(undefined8 *)(pbVar1 + 8);
  *(undefined8 *)(pbVar1 + 8) = uVar44;
  ppuVar35[0xae] = (uint *)0x4;
  *(uint *)(puVar31 + -4) = (uint)bVar38;
  *(undefined4 *)(puVar31 + -8) = 0x413ca139;
  FUN_4130ed20();
  uVar13 = (uint)ppuVar35[0xa3];
  uVar40 = (uint)ppuVar35[5];
  if (0xf < uVar40) {
    uVar42 = (uint)*ppuVar35;
    uVar41 = uVar40 + 1;
    uVar25 = uVar42;
    if (0xfff < uVar41) {
      uVar25 = *(uint *)(uVar42 - 4);
      if (0x1f < (uVar42 - 4) - uVar25) goto LAB_413ca2bc;
      uVar41 = uVar40 + 0x24;
    }
    *(uint *)(uVar13 - 4) = uVar41;
    *(uint *)(uVar13 - 8) = uVar25;
    *(undefined4 *)(uVar13 - 0xc) = 0x413ca173;
    FUN_41da7be5();
  }
  ppuVar35[0xae] = (uint *)0xb;
  *(undefined4 *)(uVar13 - 4) = 0x413ca185;
  piVar19 = (int *)Requestor_Instance();
  iVar21 = *piVar19;
  *(uint ***)(uVar13 - 4) = ppuVar35 + 0x6c;
  *(uint ***)(uVar13 - 8) = ppuVar35 + 8;
  (**(code **)(iVar21 + 0xc))();
  UNRECOVERED_JUMPTABLE = (code *)ppuVar35[0xd];
  if ((code *)0xf < UNRECOVERED_JUMPTABLE) {
    uVar13 = (uint)ppuVar35[8];
    uVar40 = uVar13;
    if (((code *)0xfff < UNRECOVERED_JUMPTABLE + 1) &&
       (uVar40 = *(uint *)(uVar13 - 4), 0x1f < (uVar13 - 4) - uVar40)) {
LAB_413ca2bc:
                    /* WARNING: Subroutine does not return */
      FUN_42028cef();
    }
    puStackY_340 = (uint *)0x413ca1cc;
    puStackY_33c = (uint *)uVar40;
    UNRECOVERED_JUMPTABLE = (code *)FUN_41da7be5();
  }
  ppuVar35[0xc] = (uint *)0x0;
  ppuVar35[0xd] = (uint *)0xf;
  *(undefined1 *)(ppuVar35 + 8) = 0;
                    /* WARNING: Could not recover jumptable at 0x413ca206. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar43 = (*UNRECOVERED_JUMPTABLE)();
  return uVar43;
}
```
