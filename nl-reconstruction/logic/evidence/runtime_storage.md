# runtime_storage

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## parseHexAndWildcards · 0x412a3310

Ghidra L24691–24791

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_412a3310(undefined4 param_1,char *param_2,int param_3)

{
  size_t sVar1;
  int iVar2;
  char *pcVar3;
  int *unaff_FS_OFFSET;
  char *local_3c;
  char *local_38;
  char *local_34;
  int local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 local_21;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_3c;
  local_14 = 0xffffffff;
  local_18 = &LAB_412a3700;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_30 = 0;
  local_2c = (undefined1 *)0x0;
  local_28 = (undefined1 *)0x0;
  sVar1 = _strlen(param_2);
  pcVar3 = param_2 + sVar1;
  local_34 = pcVar3;
  while (local_38 = param_2, param_2 < pcVar3) {
    if (*param_2 == '?') {
      local_38 = param_2 + 1;
      if (param_2[1] == '?') {
        local_38 = param_2 + 2;
      }
      local_21 = 0xcc;
      if (local_2c == local_28) {
        local_14 = 0;
        local_3c = local_38;
        FUN_412a1180(local_2c,&local_21);
        local_38 = local_3c;
        pcVar3 = local_34;
      }
      else {
        *local_2c = 0xcc;
        local_2c = local_2c + 1;
      }
      param_2 = local_38 + 1;
    }
    else {
      local_21 = FUN_4202c9c4(param_2,&local_38,0x10);
      if (local_2c == local_28) {
        local_14 = 0;
        FUN_412a1180(local_2c,&local_21);
        pcVar3 = local_34;
      }
      else {
        *local_2c = local_21;
        local_2c = local_2c + 1;
      }
      param_2 = local_38 + 1;
    }
  }
  local_14 = 0;
  local_34 = (char *)FUN_41b8ef30(_DAT_4205a000,uRam4205a004,uRam4205a008,uRam4205a00c);
  *(undefined4 *)((int)local_34 + 4) = 0;
  *(undefined4 *)((int)local_34 + 8) = 0;
  *(undefined4 *)((int)local_34 + 0xc) = 0;
  *(undefined4 *)((int)local_34 + 0x10) = 0;
  *(undefined4 *)((int)local_34 + 0x18) = 0;
  *(undefined4 *)((int)local_34 + 0x14) = 0;
  *(undefined4 *)local_34 = param_1;
  *(int *)((int)local_34 + 8) = local_30;
  *(int *)((int)local_34 + 0x10) = (int)local_2c - local_30;
  mem_dispatcher(6);
  local_3c = (char *)0x8000;
  FUN_41b8f360(local_34,0);
  if (local_30 != 0) {
    local_3c = local_28 + -local_30;
    iVar2 = local_30;
    if ((char *)0xfff < local_3c) {
      iVar2 = *(int *)(local_30 + -4);
      if (0x1f < (uint)((local_30 + -4) - iVar2)) {
                    /* WARNING: Subroutine does not return */
        local_3c = (char *)0x412a34d1;
        FUN_42028cef();
      }
      local_3c = local_3c + 0x23;
    }
    FUN_41da7be5(iVar2);
  }
  pcVar3 = local_3c + param_3;
  if (local_3c == (char *)0x0) {
    pcVar3 = (char *)0x0;
  }
  *unaff_FS_OFFSET = local_1c;
  return pcVar3;
}
```

## releaseGlobalRange · 0x41391230

Ghidra L24650–24685

```cpp
void FUN_41391230(void)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_20;
  local_18 = &LAB_4138b3d0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_14 = 0;
  mem_dispatcher(2);
  if (DAT_42500c44 != 0) {
    local_20 = (undefined1 *)(DAT_42500c4c - DAT_42500c44);
    iVar1 = DAT_42500c44;
    if ((undefined1 *)0xfff < local_20) {
      iVar1 = *(int *)(DAT_42500c44 + -4);
      if (0x1f < (uint)((DAT_42500c44 + -4) - iVar1)) {
                    /* WARNING: Subroutine does not return */
        local_20 = (undefined1 *)0x413912d8;
        FUN_42028cef();
      }
      local_20 = local_20 + 0x23;
    }
    FUN_41da7be5(iVar1);
    DAT_42500c44 = 0;
    DAT_42500c48 = 0;
    DAT_42500c4c = 0;
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## releaseGuardedObject · 0x413c7290

Ghidra L8590–8620

```cpp
void __fastcall FUN_413c7290(undefined4 *param_1)

{
  int *unaff_FS_OFFSET;
  undefined1 local_4c [40];
  undefined4 *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_4c;
  local_18 = &LAB_413d0080;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  *param_1 = &PTR_LAB_420719fc;
  if ((*(char *)(param_1 + 2) != '\0') && (*(char *)((int)param_1 + 9) == '\0')) {
    local_14 = 2;
    local_24 = param_1;
    FUN_413ce1b0(param_1[1]);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_4c,&DAT_421c648c);
  }
  if ((undefined4 *)param_1[3] != (undefined4 *)0x0) {
    local_14 = 0;
    local_20 = local_4c;
    (*(code *)**(undefined4 **)param_1[3])(1);
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## initializeAndDispatch · 0x415bb670

Ghidra L24325–24644

```cpp
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x415bbaa9) overlaps instruction at (ram,0x415bbaa6)
    */
/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Removing unreachable block (ram,0x415bbaa9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_415bb670(void)

{
  uint *puVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  undefined **ppuVar8;
  undefined1 *puVar9;
  undefined **ppuVar10;
  char cVar11;
  undefined1 *puVar12;
  int iVar13;
  byte *pbVar14;
  uint uVar15;
  undefined3 uVar16;
  int *piVar17;
  undefined1 *extraout_ECX;
  byte bVar18;
  undefined1 *unaff_EBX;
  undefined4 *puVar19;
  byte *unaff_EDI;
  int *unaff_FS_OFFSET;
  bool bVar20;
  longlong lVar21;
  undefined4 *puVar22;
  undefined **local_a0;
  undefined **local_9c;
  int local_98;
  int local_94;
  undefined4 *local_90;
  int local_8c;
  uint local_70;
  uint local_6c;
  byte *local_68;
  undefined4 *local_54;
  int local_50;
  undefined4 local_4c;
  int local_48;
  int local_44;
  undefined4 local_40;
  uint local_3c [7];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  puVar19 = (undefined4 *)&stack0xfffffffc;
  local_20 = (undefined1 *)&local_a0;
  local_14 = 0xffffffff;
  local_18 = &LAB_415d6360;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (DAT_4250827c != '\0') goto LAB_415bbd61;
  DAT_4250827c = '\x01';
  FUN_413f2ea0();
  FUN_41572800();
  mem_dispatcher();
  puVar9 = DAT_42500c48;
  for (puVar12 = DAT_42500c44; puVar12 != puVar9; puVar12 = puVar12 + 0x10) {
    *puVar12 = 0;
  }
  local_14 = 0xffffffff;
  FUN_41b5a0f0();
  iVar13 = FUN_41daa472();
  if (iVar13 != 0) {
                    /* WARNING: Subroutine does not return */
    FUN_41da8afc();
  }
  if (DAT_424fdb5c == 0x7fffffff) {
    DAT_424fdb5c = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
    FUN_41da8afc();
  }
  FUN_41346fe0();
  local_14 = 3;
  FUN_4134bc40();
  DAT_42500694 = local_9c;
  local_14 = 0;
  FUN_4145a980();
  local_14 = 1;
  FUN_4145a980();
  ppuVar10 = local_a0;
  ppuVar8 = DAT_42500690;
  local_a0 = (undefined **)0x0;
  DAT_42500690 = ppuVar10;
  if (ppuVar8 != (undefined **)0x0) {
    FUN_41dbe000();
  }
  if ((local_8c != 0) && (local_90 != (undefined4 *)0xfffffffe)) {
    FUN_41dbd620();
  }
  if ((local_94 != 0) && (local_98 != -2)) {
    FUN_41dbd620();
  }
  if (local_a0 != (undefined **)0x0) {
    FUN_41dbe000();
  }
  FUN_41daa4a4();
  local_14 = 0xffffffff;
  FUN_416155f0();
  local_44 = local_50;
  local_40 = local_4c;
  local_3c[0] = 0;
  local_3c[1] = 0;
  local_3c[2] = 0;
  local_3c[3] = 0;
  local_3c[4] = 0;
  local_3c[5] = 0xf;
  local_14 = 5;
  FUN_413c5200();
  local_14 = 6;
  (*(code *)local_a0[6])();
  (*(code *)local_a0[6])();
  lVar21 = FUN_41e53470();
  uVar15 = (uint)lVar21;
  if (lVar21 != 0) {
    if (uVar15 == 0) {
      local_3c[4] = 0;
      local_3c[0] = local_3c[0] & 0xffffff00;
    }
    else if (uVar15 < 0x10) {
      local_3c[4] = uVar15;
      _memset(local_3c,0,uVar15);
      *(undefined1 *)((int)local_3c + uVar15) = 0;
    }
    else {
      FUN_413bb300();
    }
    FUN_41e53550();
  }
  local_a0 = &PTR_LAB_420717c4;
  local_9c = &PTR_LAB_42070d8c;
  if (local_54 != (undefined4 *)0x0) {
    (**(code **)*local_54)();
  }
  local_a0 = &PTR_LAB_42071244;
  local_9c = &PTR_LAB_420714d8;
  if (local_68 != (byte *)0x0) {
    if (local_70 < local_6c) {
      local_6c = local_70;
    }
    _memset(local_68,0,local_6c);
    local_14 = 2;
    thunk_FUN_4203168a();
  }
  if (local_90 != (undefined4 *)0x0) {
    (**(code **)*local_90)();
  }
  local_14 = 7;
  FUN_41bc4f50();
  pbVar14 = local_68;
  if (0xf < local_3c[5]) {
    pbVar14 = (byte *)(local_3c[5] + 1);
    if ((byte *)0xfff < pbVar14) {
      if (0x1f < (local_3c[0] - 4) - *(int *)(local_3c[0] - 4)) goto LAB_415bbd8d;
      pbVar14 = (byte *)(local_3c[5] + 0x24);
    }
    FUN_41da7be5();
  }
  if (local_50 != 0) {
    if ((0xfff < (uint)(local_48 - local_50)) &&
       (0x1f < (uint)((local_50 + -4) - *(int *)(local_50 + -4)))) {
LAB_415bbd8d:
                    /* WARNING: Subroutine does not return */
      FUN_42028cef();
    }
    FUN_41da7be5();
  }
  FUN_4134e510();
  iVar13 = unaff_FS_OFFSET[0xc];
  local_a0 = (undefined **)0x20;
                    /* WARNING: Bad instruction - Truncating control flow here */
  if (*(int *)(iVar13 + 0xa8) + *(int *)(iVar13 + 0xa4) + *(int *)(iVar13 + 0xb8) +
      *(int *)(iVar13 + 0xbc) + *(int *)(iVar13 + 100) != 0x20) {
    local_14 = 0xffffffff;
    (*(code *)0x0)();
    return;
  }
  local_a0 = (undefined **)&DAT_50fe2ac8;
  puVar12 = &DAT_50fe2ac8;
  iVar13 = _DAT_50fe2ac8;
  puVar19 = (undefined4 *)&stack0xfffffffc;
  while (puVar19[-4] = 0xffffffff, iVar13 == 0) {
    puVar22 = (undefined4 *)&stack0x00007b00;
    cVar11 = '\x19';
    do {
      puVar19 = puVar19 + -1;
      puVar22 = puVar22 + -1;
      *puVar22 = *puVar19;
      cVar11 = cVar11 + -1;
    } while ('\0' < cVar11);
    pcVar2 = (char *)((int)unaff_EDI * 2 + 0x7c80e17d);
    *pcVar2 = *pcVar2 + -0x19;
    piVar17 = (int *)(puVar12 + -1);
    if (piVar17 != (int *)0x0 && *pcVar2 != '\0') {
      *piVar17 = *piVar17 + 1;
      goto code_r0x415bbba3;
    }
    bVar20 = true;
    iVar13 = func_0x188b5657();
    puVar12 = extraout_ECX;
    puVar19 = (undefined4 *)&stack0x00007b00;
    if (bVar20) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  puVar12 = &LAB_41391e20;
  puVar22 = (undefined4 *)0x415bbb4e;
  (**(code **)(iVar13 + 0x25c))();
  iVar13 = unaff_FS_OFFSET[0xc];
  iVar3 = *(int *)(iVar13 + 0xa8);
  iVar4 = *(int *)(iVar13 + 0xa4);
  iVar5 = *(int *)(iVar13 + 0xb8);
  iVar6 = *(int *)(iVar13 + 0xbc);
  iVar13 = *(int *)(iVar13 + 100);
  puVar19[-0x27] = 0x20;
  if (puVar19[-0x27] != iVar3 + iVar4 + iVar5 + iVar6 + iVar13) {
code_r0x415bbba3:
                    /* WARNING: Could not recover jumptable at 0x415bbbc8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)CONCAT22((short)((uint)unaff_EDI >> 0x10),
                       (ushort)unaff_EDI << 3 | (ushort)unaff_EDI >> 0xd))();
    return;
  }
  puVar19[-0x27] = &DAT_50fe2ac8;
  puVar7 = (uint *)puVar19[-0x27];
  uVar15 = *puVar7;
  if (uVar15 == 0) {
    while( true ) {
      puVar1 = (uint *)(unaff_EDI + 0x5b);
      *puVar1 = *puVar1 & uVar15;
      if ((int)*puVar1 < 0) break;
      *(int *)(unaff_EBX + -0x9b73) = *(int *)(unaff_EBX + -0x9b73) + -1;
      *(int *)(unaff_EBX + 0x75c08501) = *(int *)(unaff_EBX + 0x75c08501) + -1;
      uVar15 = CONCAT22((short)(uVar15 >> 0x10),
                        CONCAT11((byte)(uVar15 >> 8) & (byte)*puVar7,(char)uVar15));
      unaff_EDI = unaff_EDI + 1;
      unaff_EBX = puVar12;
    }
    bVar18 = (byte)((uint)unaff_EBX >> 8);
    unaff_EBX = (undefined1 *)
                CONCAT22((short)((uint)unaff_EBX >> 0x10),CONCAT11(bVar18 >> 1,(char)unaff_EBX));
    if (-1 < (char)bVar18) goto code_r0x415bbc10;
  }
  else {
    puVar22 = (undefined4 *)0x415fb400;
code_r0x415bbc10:
    puVar19 = puVar22;
    uVar16 = (undefined3)(uVar15 >> 8);
    cVar11 = (char)uVar15 + 'l';
    LOCK();
    *(uint *)(pbVar14 + -0x2c07d6a) =
         *(uint *)(pbVar14 + -0x2c07d6a) & ((uint)unaff_EBX ^ (uint)&stack0x00007afc);
    UNLOCK();
    (**(code **)(CONCAT31(uVar16,(cVar11 - *(char *)(CONCAT31(uVar16,cVar11) + 0x61)) -
                                 (*pbVar14 < *unaff_EDI)) + 0x25c))();
    func_0x415dcd80();
    if (piRam425084e4 != (int *)0x0) {
      *(int *)(*piRam425084e4 + 0x20) = piRam425084e4[1];
      thunk_FUN_4203168a();
    }
    if (piRam4250593c != (int *)0x0) {
      *(int *)(*piRam4250593c + 0x20) = piRam4250593c[1];
      thunk_FUN_4203168a();
    }
    if (piRam42508424 != (int *)0x0) {
      *(int *)(*piRam42508424 + 0x20) = piRam42508424[1];
      thunk_FUN_4203168a();
    }
  }
  if (piRam425087a8 != (int *)0x0) {
    *(int *)(*piRam425087a8 + 0x20) = piRam425087a8[1];
    thunk_FUN_4203168a();
  }
  if (piRam42508588 != (int *)0x0) {
    *(int *)(*piRam42508588 + 0x20) = piRam42508588[1];
    thunk_FUN_4203168a();
  }
  if (piRam42508820 != (int *)0x0) {
    *(int *)(*piRam42508820 + 0x20) = piRam42508820[1];
    thunk_FUN_4203168a();
  }
  if (piRam42508578 != (int *)0x0) {
    *(int *)(*piRam42508578 + 0x20) = piRam42508578[1];
    thunk_FUN_4203168a();
  }
  if (piRam425084d4 != (int *)0x0) {
    *(int *)(*piRam425084d4 + 0x20) = piRam425084d4[1];
    thunk_FUN_4203168a();
  }
  if (piRam4250876c != (int *)0x0) {
    *(int *)(*piRam4250876c + 0x20) = piRam4250876c[1];
    thunk_FUN_4203168a();
  }
  if (piRam425084a8 != (int *)0x0) {
    *(int *)(*piRam425084a8 + 0x20) = piRam425084a8[1];
    thunk_FUN_4203168a();
  }
  func_0x415f2460();
  (*DAT_421b8f60)();
  piVar17 = (int *)FUN_41c05580();
  (**(code **)(*piVar17 + 0x30))();
  func_0x41590390();
LAB_415bbd61:
  *unaff_FS_OFFSET = puVar19[-6];
  return;
}
```

## mem_dispatcher · 0x41da0ba0

r2 / SDK / traces

```cpp
WARN: Basic block at 0x43c5baf0 is too large
ERROR: Linear size differs too much from the bbsum, please use pdr instead
```
