# stream_lifetime

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## initializeStreamFields · 0x413a47d0

Ghidra L18695–18786

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_413a47d0(int param_1,undefined4 param_2,char param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  int *piVar5;
  undefined4 *puVar6;
  uint uVar7;
  char *pcVar8;
  char *pcVar9;
  int *unaff_FS_OFFSET;
  undefined1 local_44 [4];
  int *local_40;
  undefined4 local_30;
  undefined **local_2c;
  int local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_44;
  local_14 = 0xffffffff;
  local_18 = &LAB_413c0860;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x18) = 6;
  uVar3 = uRam4206fbac;
  uVar2 = uRam4206fba8;
  uVar1 = uRam4206fba4;
  *(undefined4 *)(param_1 + 8) = _DAT_4206fba0;
  *(undefined4 *)(param_1 + 0xc) = uVar1;
  *(undefined4 *)(param_1 + 0x10) = uVar2;
  *(undefined4 *)(param_1 + 0x14) = uVar3;
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  local_24 = param_1;
  local_28 = __2_YAPAXI_Z(8);
  local_14 = 0;
  local_40 = (int *)FUN_41da865c(1);
  *(int **)(local_28 + 4) = local_40;
  *(int *)(local_24 + 0x30) = local_28;
  *(undefined4 *)(local_24 + 0x38) = param_2;
  *(undefined4 *)(local_24 + 0x3c) = 0;
  (**(code **)(*local_40 + 4))();
  local_14 = 1;
  piVar5 = (int *)FUN_41300760(local_44);
  uVar4 = (**(code **)(*piVar5 + 0x20))(0x20);
  if (local_40 != (int *)0x0) {
    puVar6 = (undefined4 *)(**(code **)(*local_40 + 8))();
    if (puVar6 != (undefined4 *)0x0) {
      (**(code **)*puVar6)(1);
    }
  }
  *(undefined1 *)(local_24 + 0x40) = uVar4;
  if (*(int *)(local_24 + 0x38) == 0) {
    uVar7 = *(uint *)(local_24 + 0xc) & 0x13 | 4;
    *(uint *)(local_24 + 0xc) = uVar7;
    uVar7 = uVar7 & *(uint *)(local_24 + 0x10);
    if (uVar7 != 0) {
      pcVar9 = s_ios_base__failbit_set_42177af2;
      if ((uVar7 & 2) == 0) {
        pcVar9 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar8 = s_ios_base__badbit_set_42177b1d;
      if ((*(uint *)(local_24 + 0x10) & 4) == 0) {
        pcVar8 = pcVar9;
      }
      local_30 = 1;
      local_2c = &PTR_PTR_42066b0c;
      local_14 = 0xffffffff;
      FUN_412e9150(pcVar8,&local_30);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_44,&DAT_421bb094);
    }
  }
  if (param_3 != '\0') {
    local_14 = 0xffffffff;
    FUN_41da82a6(local_24);
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## checkStreamState · 0x413c7110

Ghidra L19401–19477

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __fastcall FUN_413c7110(int *param_1)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined4 local_2c;
  undefined **local_28;
  undefined1 local_24 [20];
  uint local_10;
  
  local_10 = DAT_42262700 ^ (uint)&local_2c;
  if (param_1[0x14] == 0) {
    bVar3 = 1;
  }
  else {
    if (*(int **)param_1[4] == param_1 + 0x10) {
      iVar4 = param_1[0x15];
      iVar1 = param_1[0x16];
      *(int *)param_1[4] = iVar4;
      *(int *)param_1[8] = iVar4;
      *(int *)param_1[0xc] = iVar1 - iVar4;
    }
    bVar3 = FUN_413cfc60();
    iVar4 = FUN_42030751(param_1[0x14]);
    bVar3 = iVar4 != 0 | bVar3 ^ 1;
  }
  *(undefined1 *)(param_1 + 0x13) = 0;
  *(undefined1 *)((int)param_1 + 0x41) = 0;
  param_1[4] = (int)(param_1 + 2);
  param_1[5] = (int)(param_1 + 3);
  param_1[8] = (int)(param_1 + 6);
  param_1[9] = (int)(param_1 + 7);
  param_1[0xc] = (int)(param_1 + 10);
  param_1[0xd] = (int)(param_1 + 0xb);
  param_1[3] = 0;
  param_1[7] = 0;
  param_1[0xb] = 0;
  param_1[2] = 0;
  param_1[6] = 0;
  param_1[10] = 0;
  param_1[0x14] = 0;
  iVar4 = DAT_425018f8;
  param_1[0x12] = DAT_425018fc;
  param_1[0x11] = iVar4;
  param_1[0xf] = 0;
  if (bVar3 != 0) {
    iVar4 = *(int *)(*param_1 + 4);
    uVar5 = *(uint *)((int)param_1 + iVar4 + 0xc) & 0x15 |
            (uint)(*(int *)((int)param_1 + iVar4 + 0x38) == 0) << 2 | 2;
    *(uint *)((int)param_1 + iVar4 + 0xc) = uVar5;
    uVar2 = *(uint *)((int)param_1 + iVar4 + 0x10);
    uVar5 = uVar5 & uVar2;
    if (uVar5 != 0) {
      pcVar7 = s_ios_base__failbit_set_42177af2;
      if ((uVar2 & 2) == 0) {
        pcVar7 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar6 = s_ios_base__badbit_set_42177b1d;
      if ((uVar5 & 4) == 0) {
        pcVar6 = pcVar7;
      }
      local_2c = 1;
      local_28 = &PTR_PTR_42066b0c;
      FUN_412e9150(pcVar6,&local_2c);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_24,&DAT_421bb094);
    }
  }
  return;
}
```

## initBufferView · 0x413cf630

Ghidra L12332–12454

```cpp
void __thiscall
FUN_413cf630(int *param_1,undefined4 param_2,uint param_3,undefined4 param_4,int param_5)

{
  uint uVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  int *unaff_FS_OFFSET;
  undefined **local_40 [5];
  int local_2c;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_40;
  local_18 = &LAB_413d0020;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 == 0) {
    puVar2 = (undefined *)*param_1;
  }
  else {
    *param_1 = (int)&DAT_42071668;
    puVar2 = &DAT_42071668;
    param_1[0x1c] = 0;
    param_1[0x1d] = 0;
    param_1[0x1e] = 0;
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    param_1[0x1a] = (int)&PTR_LAB_42070008;
    param_1[0x28] = 0;
    param_1[0x29] = 0;
    *(undefined1 *)(param_1 + 0x2a) = 0;
  }
  *(undefined ***)((int)param_1 + *(int *)(puVar2 + 4)) = &PTR_LAB_42070b60;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -0x68;
  local_28 = param_1 + 1;
  *(undefined ***)((int)param_1 + *(int *)(*param_1 + 4)) = &PTR_LAB_4206fe80;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -8;
  local_14 = 1;
  local_24 = param_1;
  FUN_413a47d0(local_28,0);
  *(undefined ***)((int)local_24 + *(int *)(*local_24 + 4)) = &PTR_LAB_42070b60;
  *(int *)((int)local_24 + *(int *)(*local_24 + 4) + -4) = *(int *)(*local_24 + 4) + -0x68;
  local_24[1] = (int)&PTR_LAB_4206fdd4;
  local_24[2] = 0;
  local_24[3] = 0;
  local_24[4] = 0;
  local_24[5] = 0;
  local_24[6] = 0;
  local_24[7] = 0;
  local_24[8] = 0;
  local_24[9] = 0;
  local_24[10] = 0;
  local_24[0xb] = 0;
  local_24[0xc] = 0;
  local_24[0xd] = 0;
  local_2c = __2_YAPAXI_Z(8);
  local_14 = 0;
  uVar3 = FUN_41da865c(1);
  *(undefined4 *)(local_2c + 4) = uVar3;
  local_24[0xe] = local_2c;
  local_24[1] = (int)&PTR_LAB_42071374;
  *(undefined1 *)(local_24 + 0x13) = 0;
  *(undefined1 *)((int)local_24 + 0x41) = 0;
  local_24[4] = (int)(local_24 + 2);
  local_24[5] = (int)(local_24 + 3);
  local_24[8] = (int)(local_24 + 6);
  local_24[9] = (int)(local_24 + 7);
  local_24[0xc] = (int)(local_24 + 10);
  local_24[0xd] = (int)(local_24 + 0xb);
  local_24[3] = 0;
  local_24[7] = 0;
  local_24[0xb] = 0;
  local_24[2] = 0;
  local_24[6] = 0;
  local_24[10] = 0;
  local_24[0x14] = 0;
  iVar4 = DAT_425018f8;
  local_24[0x12] = DAT_425018fc;
  local_24[0x11] = iVar4;
  local_24[0xf] = 0;
  local_14 = 2;
  iVar4 = FUN_413cc010(param_2,param_3 | 2,param_4);
  if (iVar4 == 0) {
    iVar4 = *(int *)(*local_24 + 4);
    uVar7 = *(uint *)((int)local_24 + iVar4 + 0xc) & 0x15 |
            (uint)(*(int *)((int)local_24 + iVar4 + 0x38) == 0) << 2 | 2;
    *(uint *)((int)local_24 + iVar4 + 0xc) = uVar7;
    uVar1 = *(uint *)((int)local_24 + iVar4 + 0x10);
    uVar7 = uVar7 & uVar1;
    if (uVar7 != 0) {
      pcVar6 = s_ios_base__failbit_set_42177af2;
      if ((uVar1 & 2) == 0) {
        pcVar6 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar5 = s_ios_base__badbit_set_42177b1d;
      if ((uVar7 & 4) == 0) {
        pcVar5 = pcVar6;
      }
      FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar5);
      local_40[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_40,&DAT_421bb094);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## initExtendedBufferView · 0x415e9400

Ghidra L16743–16867

```cpp
void __thiscall
FUN_415e9400(int *param_1,undefined4 param_2,uint param_3,undefined4 param_4,int param_5)

{
  uint uVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  int *unaff_FS_OFFSET;
  undefined **local_40 [5];
  int local_2c;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_40;
  local_18 = &LAB_415f2760;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 == 0) {
    puVar2 = (undefined *)*param_1;
  }
  else {
    *param_1 = (int)&DAT_420a2c80;
    puVar2 = &DAT_420a2c80;
    param_1[0x1e] = 0;
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    param_1[0x25] = 0;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    param_1[0x27] = 0;
    param_1[0x28] = 0;
    param_1[0x1c] = (int)&PTR_LAB_42070008;
    param_1[0x2a] = 0;
    param_1[0x2b] = 0;
    *(undefined1 *)(param_1 + 0x2c) = 0;
  }
  *(undefined ***)((int)param_1 + *(int *)(puVar2 + 4)) = &PTR_LAB_420a2d08;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -0x70;
  local_28 = param_1 + 4;
  *(undefined ***)((int)param_1 + *(int *)(*param_1 + 4)) = &PTR_LAB_420751d8;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -0x18;
  param_1[3] = 0;
  param_1[2] = 0;
  local_14 = 1;
  local_24 = param_1;
  FUN_413a47d0(local_28,0);
  *(undefined ***)((int)local_24 + *(int *)(*local_24 + 4)) = &PTR_LAB_420a2d08;
  *(int *)((int)local_24 + *(int *)(*local_24 + 4) + -4) = *(int *)(*local_24 + 4) + -0x70;
  local_24[4] = (int)&PTR_LAB_4206fdd4;
  local_24[5] = 0;
  local_24[6] = 0;
  local_24[7] = 0;
  local_24[8] = 0;
  local_24[9] = 0;
  local_24[10] = 0;
  local_24[0xb] = 0;
  local_24[0xc] = 0;
  local_24[0xd] = 0;
  local_24[0xe] = 0;
  local_24[0xf] = 0;
  local_24[0x10] = 0;
  local_2c = __2_YAPAXI_Z(8);
  local_14 = 0;
  uVar3 = FUN_41da865c(1);
  *(undefined4 *)(local_2c + 4) = uVar3;
  local_24[0x11] = local_2c;
  local_24[4] = (int)&PTR_LAB_42071374;
  *(undefined1 *)(local_24 + 0x16) = 0;
  *(undefined1 *)((int)local_24 + 0x4d) = 0;
  local_24[7] = (int)(local_24 + 5);
  local_24[8] = (int)(local_24 + 6);
  local_24[0xb] = (int)(local_24 + 9);
  local_24[0xc] = (int)(local_24 + 10);
  local_24[0xf] = (int)(local_24 + 0xd);
  local_24[0x10] = (int)(local_24 + 0xe);
  local_24[6] = 0;
  local_24[10] = 0;
  local_24[0xe] = 0;
  local_24[5] = 0;
  local_24[9] = 0;
  local_24[0xd] = 0;
  local_24[0x17] = 0;
  iVar4 = DAT_425018f8;
  local_24[0x15] = DAT_425018fc;
  local_24[0x14] = iVar4;
  local_24[0x12] = 0;
  local_14 = 2;
  iVar4 = FUN_415e5a70(param_2,param_3 | 1,param_4);
  if (iVar4 == 0) {
    iVar4 = *(int *)(*local_24 + 4);
    uVar7 = *(uint *)((int)local_24 + iVar4 + 0xc) & 0x15 |
            (uint)(*(int *)((int)local_24 + iVar4 + 0x38) == 0) << 2 | 2;
    *(uint *)((int)local_24 + iVar4 + 0xc) = uVar7;
    uVar1 = *(uint *)((int)local_24 + iVar4 + 0x10);
    uVar7 = uVar7 & uVar1;
    if (uVar7 != 0) {
      pcVar6 = s_ios_base__failbit_set_42177af2;
      if ((uVar1 & 2) == 0) {
        pcVar6 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar5 = s_ios_base__badbit_set_42177b1d;
      if ((uVar7 & 4) == 0) {
        pcVar5 = pcVar6;
      }
      FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar5);
      local_40[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_40,&DAT_421bb094);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## checkExtendedStreamState · 0x415f2300

Ghidra L16237–16313

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __fastcall FUN_415f2300(int *param_1)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined4 local_2c;
  undefined **local_28;
  undefined1 local_24 [20];
  uint local_10;
  
  local_10 = DAT_42262700 ^ (uint)&local_2c;
  if (param_1[0x17] == 0) {
    bVar3 = 1;
  }
  else {
    if (*(int **)param_1[7] == param_1 + 0x13) {
      iVar4 = param_1[0x18];
      iVar1 = param_1[0x19];
      *(int *)param_1[7] = iVar4;
      *(int *)param_1[0xb] = iVar4;
      *(int *)param_1[0xf] = iVar1 - iVar4;
    }
    bVar3 = FUN_413cfc60();
    iVar4 = FUN_42030751(param_1[0x17]);
    bVar3 = iVar4 != 0 | bVar3 ^ 1;
  }
  *(undefined1 *)(param_1 + 0x16) = 0;
  *(undefined1 *)((int)param_1 + 0x4d) = 0;
  param_1[7] = (int)(param_1 + 5);
  param_1[8] = (int)(param_1 + 6);
  param_1[0xb] = (int)(param_1 + 9);
  param_1[0xc] = (int)(param_1 + 10);
  param_1[0xf] = (int)(param_1 + 0xd);
  param_1[0x10] = (int)(param_1 + 0xe);
  param_1[6] = 0;
  param_1[10] = 0;
  param_1[0xe] = 0;
  param_1[5] = 0;
  param_1[9] = 0;
  param_1[0xd] = 0;
  param_1[0x17] = 0;
  iVar4 = DAT_425018f8;
  param_1[0x15] = DAT_425018fc;
  param_1[0x14] = iVar4;
  param_1[0x12] = 0;
  if (bVar3 != 0) {
    iVar4 = *(int *)(*param_1 + 4);
    uVar5 = *(uint *)((int)param_1 + iVar4 + 0xc) & 0x15 |
            (uint)(*(int *)((int)param_1 + iVar4 + 0x38) == 0) << 2 | 2;
    *(uint *)((int)param_1 + iVar4 + 0xc) = uVar5;
    uVar2 = *(uint *)((int)param_1 + iVar4 + 0x10);
    uVar5 = uVar5 & uVar2;
    if (uVar5 != 0) {
      pcVar7 = s_ios_base__failbit_set_42177af2;
      if ((uVar2 & 2) == 0) {
        pcVar7 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar6 = s_ios_base__badbit_set_42177b1d;
      if ((uVar5 & 4) == 0) {
        pcVar6 = pcVar7;
      }
      local_2c = 1;
      local_28 = &PTR_PTR_42066b0c;
      FUN_412e9150(pcVar6,&local_2c);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_24,&DAT_421bb094);
    }
  }
  return;
}
```

## initConsoleBuffer · 0x419951e0

Ghidra L15343–15465

```cpp
void __thiscall
FUN_419951e0(int *param_1,undefined4 param_2,uint param_3,undefined4 param_4,int param_5)

{
  uint uVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  int *unaff_FS_OFFSET;
  undefined **local_40 [5];
  int local_2c;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_40;
  local_18 = &LAB_41a71410;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 == 0) {
    puVar2 = (undefined *)*param_1;
  }
  else {
    *param_1 = (int)&DAT_42071668;
    puVar2 = &DAT_42071668;
    param_1[0x1c] = 0;
    param_1[0x1d] = 0;
    param_1[0x1e] = 0;
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    param_1[0x1a] = (int)&PTR_LAB_42070008;
    param_1[0x28] = 0;
    param_1[0x29] = 0;
    *(undefined1 *)(param_1 + 0x2a) = 0;
  }
  *(undefined ***)((int)param_1 + *(int *)(puVar2 + 4)) = &PTR_LAB_42070b60;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -0x68;
  local_28 = param_1 + 1;
  *(undefined ***)((int)param_1 + *(int *)(*param_1 + 4)) = &PTR_LAB_4206fe80;
  *(int *)((int)param_1 + *(int *)(*param_1 + 4) + -4) = *(int *)(*param_1 + 4) + -8;
  local_14 = 1;
  local_24 = param_1;
  FUN_413a47d0(local_28,0);
  *(undefined ***)((int)local_24 + *(int *)(*local_24 + 4)) = &PTR_LAB_42070b60;
  *(int *)((int)local_24 + *(int *)(*local_24 + 4) + -4) = *(int *)(*local_24 + 4) + -0x68;
  local_24[1] = (int)&PTR_LAB_4206fdd4;
  local_24[2] = 0;
  local_24[3] = 0;
  local_24[4] = 0;
  local_24[5] = 0;
  local_24[6] = 0;
  local_24[7] = 0;
  local_24[8] = 0;
  local_24[9] = 0;
  local_24[10] = 0;
  local_24[0xb] = 0;
  local_24[0xc] = 0;
  local_24[0xd] = 0;
  local_2c = __2_YAPAXI_Z(8);
  local_14 = 0;
  uVar3 = FUN_41da865c(1);
  *(undefined4 *)(local_2c + 4) = uVar3;
  local_24[0xe] = local_2c;
  local_24[1] = (int)&PTR_LAB_42071374;
  *(undefined1 *)(local_24 + 0x13) = 0;
  *(undefined1 *)((int)local_24 + 0x41) = 0;
  local_24[4] = (int)(local_24 + 2);
  local_24[5] = (int)(local_24 + 3);
  local_24[8] = (int)(local_24 + 6);
  local_24[9] = (int)(local_24 + 7);
  local_24[0xc] = (int)(local_24 + 10);
  local_24[0xd] = (int)(local_24 + 0xb);
  local_24[3] = 0;
  local_24[7] = 0;
  local_24[0xb] = 0;
  local_24[2] = 0;
  local_24[6] = 0;
  local_24[10] = 0;
  local_24[0x14] = 0;
  iVar4 = DAT_425018f8;
  local_24[0x12] = DAT_425018fc;
  local_24[0x11] = iVar4;
  local_24[0xf] = 0;
  local_14 = 2;
  iVar4 = FUN_415e5a70(param_2,param_3 | 2,param_4);
  if (iVar4 == 0) {
    iVar4 = *(int *)(*local_24 + 4);
    uVar7 = *(uint *)((int)local_24 + iVar4 + 0xc) & 0x15 |
            (uint)(*(int *)((int)local_24 + iVar4 + 0x38) == 0) << 2 | 2;
    *(uint *)((int)local_24 + iVar4 + 0xc) = uVar7;
    uVar1 = *(uint *)((int)local_24 + iVar4 + 0x10);
    uVar7 = uVar7 & uVar1;
    if (uVar7 != 0) {
      pcVar6 = s_ios_base__failbit_set_42177af2;
      if ((uVar1 & 2) == 0) {
        pcVar6 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar5 = s_ios_base__badbit_set_42177b1d;
      if ((uVar7 & 4) == 0) {
        pcVar5 = pcVar6;
      }
      FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar5);
      local_40[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_40,&DAT_421bb094);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```
