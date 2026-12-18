# stream_output

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## putByte · 0x412cdf20

Ghidra L22659–22767

```cpp
int * __thiscall FUN_412cdf20(int *param_1,byte param_2)

{
  byte *pbVar1;
  int *piVar2;
  undefined ***pppuVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  uint uVar8;
  int *piVar9;
  int *unaff_FS_OFFSET;
  undefined **local_40 [5];
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132c4c0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar4 = *param_1;
  iVar5 = *(int *)(iVar4 + 4);
  piVar9 = *(int **)((int)param_1 + iVar5 + 0x38);
  local_2c = param_1;
  pppuVar3 = local_40;
  if (piVar9 != (int *)0x0) {
    (**(code **)(*piVar9 + 4))();
    iVar4 = *param_1;
    iVar5 = *(int *)(iVar4 + 4);
    pppuVar3 = (undefined ***)local_20;
  }
  local_20 = (undefined1 *)pppuVar3;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar5 + 0xc) != 0) {
    local_28 = false;
    uVar8 = 4;
    goto LAB_412ce007;
  }
  piVar9 = *(int **)((int)param_1 + iVar5 + 0x3c);
  if ((piVar9 == (int *)0x0) || (piVar9 == param_1)) {
    local_28 = true;
  }
  else {
    local_14 = 0;
    FUN_412f6a60();
    iVar4 = *local_24;
    local_28 = *(int *)((int)local_24 + *(int *)(iVar4 + 4) + 0xc) == 0;
    uVar8 = 4;
    if (!local_28) goto LAB_412ce007;
  }
  piVar9 = *(int **)((int)local_24 + *(int *)(iVar4 + 4) + 0x38);
  if (*(int *)piVar9[8] == 0) {
LAB_412cdfe7:
    local_14 = 3;
    uVar8 = (**(code **)(*piVar9 + 0xc))(param_2);
  }
  else {
    iVar5 = *(int *)piVar9[0xc];
    if (iVar5 < 1) goto LAB_412cdfe7;
    *(int *)piVar9[0xc] = iVar5 + -1;
    pbVar1 = *(byte **)piVar9[8];
    *(byte **)piVar9[8] = pbVar1 + 1;
    *pbVar1 = param_2;
    uVar8 = (uint)param_2;
  }
  uVar8 = (uint)(uVar8 == 0xffffffff) << 2;
LAB_412ce007:
  piVar9 = local_24;
  iVar5 = *(int *)(*local_24 + 4);
  uVar8 = *(uint *)((int)local_24 + iVar5 + 0xc) & 0x17 | uVar8 |
          (uint)(*(int *)((int)local_24 + iVar5 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar5 + 0xc) = uVar8;
  uVar8 = uVar8 & *(uint *)((int)local_24 + iVar5 + 0x10);
  if (uVar8 != 0) {
    pcVar7 = s_ios_base__failbit_set_42177af2;
    if ((uVar8 & 2) == 0) {
      pcVar7 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar6 = s_ios_base__badbit_set_42177b1d;
    if ((uVar8 & 4) == 0) {
      pcVar6 = pcVar7;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar6);
    local_40[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_421bb094);
  }
  iVar5 = ___uncaught_exceptions();
  piVar2 = local_2c;
  if (iVar5 == 0) {
    FUN_412f8740();
  }
  piVar2 = *(int **)((int)piVar2 + *(int *)(*piVar2 + 4) + 0x38);
  if (piVar2 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar2 + 8))();
    piVar9 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar9;
}
```

## writeSpan · 0x412da840

Ghidra L15471–15571

```cpp
int * __thiscall FUN_412da840(int *param_1,undefined4 param_2,int param_3,int param_4)

{
  int *piVar1;
  undefined ***pppuVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  int *piVar8;
  int *unaff_FS_OFFSET;
  longlong lVar9;
  undefined **local_40 [5];
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132b480;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar4 = *(int *)(iVar3 + 4);
  piVar8 = *(int **)((int)param_1 + iVar4 + 0x38);
  local_2c = param_1;
  pppuVar2 = local_40;
  if (piVar8 != (int *)0x0) {
    (**(code **)(*piVar8 + 4))();
    iVar3 = *param_1;
    iVar4 = *(int *)(iVar3 + 4);
    pppuVar2 = (undefined ***)local_20;
  }
  local_20 = (undefined1 *)pppuVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar4 + 0xc) == 0) {
    piVar8 = *(int **)((int)param_1 + iVar4 + 0x3c);
    if ((piVar8 == (int *)0x0) || (piVar8 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      uVar7 = 4;
      if (!local_28) goto LAB_412da914;
    }
    uVar7 = 0;
    if ((int)(uint)(param_3 == 0) <= param_4) {
      local_14 = 3;
      lVar9 = (**(code **)(**(int **)((int)local_24 + *(int *)(iVar3 + 4) + 0x38) + 0x24))
                        (param_2,param_3,param_4);
      uVar7 = (uint)(lVar9 != CONCAT44(param_4,param_3)) << 2;
    }
  }
  else {
    local_28 = false;
    uVar7 = 4;
  }
LAB_412da914:
  piVar8 = local_24;
  iVar4 = *(int *)(*local_24 + 4);
  uVar7 = *(uint *)((int)local_24 + iVar4 + 0xc) & 0x17 | uVar7 |
          (uint)(*(int *)((int)local_24 + iVar4 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar4 + 0xc) = uVar7;
  uVar7 = uVar7 & *(uint *)((int)local_24 + iVar4 + 0x10);
  if (uVar7 != 0) {
    pcVar6 = s_ios_base__failbit_set_42177af2;
    if ((uVar7 & 2) == 0) {
      pcVar6 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar5 = s_ios_base__badbit_set_42177b1d;
    if ((uVar7 & 4) == 0) {
      pcVar5 = pcVar6;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar5);
    local_40[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_421bb094);
  }
  iVar4 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar4 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar8 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar8;
}
```

## flushBuffer · 0x412f6a60

Ghidra L7764–7852

```cpp
int * __fastcall FUN_412f6a60(int *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  int *piVar6;
  int *piVar7;
  int *unaff_FS_OFFSET;
  undefined **local_44 [5];
  int *local_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_44;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132b880;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  piVar6 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
  piVar7 = param_1;
  if (piVar6 == (int *)0x0) goto LAB_412f6b73;
  local_2c = param_1;
  (**(code **)(*piVar6 + 4))();
  local_24 = param_1;
  if (*(int *)((int)param_1 + *(int *)(*param_1 + 4) + 0xc) == 0) {
    piVar7 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x3c);
    if ((piVar7 == (int *)0x0) || (piVar7 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      local_30 = piVar6;
      FUN_412f6a60();
      local_28 = *(int *)((int)local_24 + *(int *)(*local_24 + 4) + 0xc) == 0;
      piVar6 = local_30;
      param_1 = local_24;
      if (!local_28) goto LAB_412f6b45;
    }
    local_14 = 2;
    iVar1 = (**(code **)(*piVar6 + 0x34))();
    iVar3 = *(int *)(*local_24 + 4);
    uVar2 = *(uint *)((int)local_24 + iVar3 + 0xc) & 0x17 |
            (uint)(*(int *)((int)local_24 + iVar3 + 0x38) == 0 || iVar1 == -1) << 2;
    *(uint *)((int)local_24 + iVar3 + 0xc) = uVar2;
    uVar2 = uVar2 & *(uint *)((int)local_24 + iVar3 + 0x10);
    param_1 = local_2c;
    if (uVar2 != 0) {
      pcVar5 = s_ios_base__failbit_set_42177af2;
      if ((uVar2 & 2) == 0) {
        pcVar5 = s_ios_base__eofbit_set_42177b08;
      }
      pcVar4 = s_ios_base__badbit_set_42177b1d;
      if ((uVar2 & 4) == 0) {
        pcVar4 = pcVar5;
      }
      local_14 = 1;
      FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar4);
      local_44[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_44,&DAT_421bb094);
    }
  }
  else {
    local_28 = false;
  }
LAB_412f6b45:
  piVar7 = local_24;
  iVar3 = ___uncaught_exceptions();
  if (iVar3 == 0) {
    FUN_412f8740();
  }
  piVar6 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
  if (piVar6 != (int *)0x0) {
    local_14 = 4;
    (**(code **)(*piVar6 + 8))();
    piVar7 = local_24;
  }
LAB_412f6b73:
  *unaff_FS_OFFSET = local_1c;
  return piVar7;
}
```

## syncWhenGood · 0x412f8740

Ghidra L18856–18906

```cpp
void __fastcall FUN_412f8740(int *param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  int *unaff_FS_OFFSET;
  undefined **local_38 [5];
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_38;
  local_18 = &LAB_4132ba00;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar2 = *(int *)(*param_1 + 4);
  if ((*(int *)((int)param_1 + iVar2 + 0xc) == 0) &&
     ((*(byte *)((int)param_1 + iVar2 + 0x14) & 2) != 0)) {
    local_14 = 1;
    local_24 = param_1;
    iVar2 = (**(code **)(**(int **)((int)param_1 + iVar2 + 0x38) + 0x34))();
    if (iVar2 == -1) {
      iVar2 = *(int *)(*local_24 + 4);
      uVar3 = *(uint *)((int)local_24 + iVar2 + 0xc) & 0x13 | 4;
      *(uint *)((int)local_24 + iVar2 + 0xc) = uVar3;
      uVar1 = *(uint *)((int)local_24 + iVar2 + 0x10);
      uVar3 = uVar3 & uVar1;
      if (uVar3 != 0) {
        pcVar5 = s_ios_base__failbit_set_42177af2;
        if ((uVar3 & 2) == 0) {
          pcVar5 = s_ios_base__eofbit_set_42177b08;
        }
        pcVar4 = s_ios_base__badbit_set_42177b1d;
        if ((uVar1 & 4) == 0) {
          pcVar4 = pcVar5;
        }
        FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar4);
        local_38[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_38,&DAT_421bb094);
      }
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## writePaddedCString · 0x412ff910

Ghidra L23187–23382

```cpp
uint * FUN_412ff910(uint *param_1,char *param_2)

{
  undefined1 uVar1;
  int iVar2;
  int *piVar3;
  uint *puVar4;
  undefined1 *puVar5;
  int iVar6;
  char *pcVar7;
  uint uVar8;
  char *pcVar9;
  uint uVar10;
  uint uVar11;
  int *unaff_FS_OFFSET;
  bool bVar12;
  bool bVar13;
  undefined8 uVar14;
  undefined **local_54 [5];
  size_t local_40;
  uint *local_3c;
  bool local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_54;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132b500;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_40 = _strlen(param_2);
  local_28 = *param_1;
  iVar6 = *(int *)(local_28 + 4);
  uVar11 = *(uint *)((int)param_1 + iVar6 + 0x20);
  iVar2 = *(int *)((int)param_1 + iVar6 + 0x24);
  local_30 = uVar11 - local_40;
  local_24 = iVar2 - (uint)(uVar11 < local_40);
  bVar12 = (SBORROW4(0,iVar2) != SBORROW4(-iVar2,(uint)(uVar11 != 0))) !=
           (int)(-iVar2 - (uint)(uVar11 != 0)) < 0 &&
           (iVar2 != 0 || (uint)-iVar2 < (uint)(local_40 < uVar11));
  local_2c = 0;
  if (bVar12) {
    local_2c = local_24;
  }
  uVar11 = 0;
  if (bVar12) {
    uVar11 = local_30;
  }
  local_3c = param_1;
  piVar3 = *(int **)((int)param_1 + iVar6 + 0x38);
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
    local_28 = *param_1;
    iVar6 = *(int *)(local_28 + 4);
  }
  if (*(int *)((int)param_1 + iVar6 + 0xc) != 0) {
    local_38 = false;
    uVar10 = 4;
    goto LAB_412ffbc8;
  }
  puVar4 = *(uint **)((int)param_1 + iVar6 + 0x3c);
  if ((puVar4 == (uint *)0x0) || (puVar4 == param_1)) {
    local_38 = true;
    uVar8 = local_28;
  }
  else {
    local_14 = 0;
    local_28 = uVar11;
    FUN_412f6a60();
    uVar8 = *param_1;
    local_38 = *(int *)((int)param_1 + *(int *)(uVar8 + 4) + 0xc) == 0;
    uVar10 = 4;
    uVar11 = local_28;
    if (!local_38) goto LAB_412ffbc8;
  }
  iVar6 = *(int *)(uVar8 + 4);
  if (((*(uint *)((int)param_1 + iVar6 + 0x14) & 0x1c0) != 0x40) &&
     (uVar10 = local_30, (int)(uint)(uVar11 == 0) <= (int)local_2c)) {
    do {
      piVar3 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
      uVar1 = *(undefined1 *)((int)param_1 + *(int *)(*param_1 + 4) + 0x40);
      if (*(int *)piVar3[8] == 0) {
LAB_412ffa90:
        local_34 = 0;
        local_14 = 3;
        local_30 = uVar10;
        iVar6 = (**(code **)(*piVar3 + 0xc))(uVar1);
        uVar10 = local_30;
        if (iVar6 == -1) goto LAB_412ffba6;
      }
      else {
        iVar6 = *(int *)piVar3[0xc];
        if (iVar6 < 1) goto LAB_412ffa90;
        *(int *)piVar3[0xc] = iVar6 + -1;
        puVar5 = *(undefined1 **)piVar3[8];
        *(undefined1 **)piVar3[8] = puVar5 + 1;
        *puVar5 = uVar1;
      }
      uVar8 = (local_24 - 1) + (uint)(uVar10 != 0);
      bVar12 = 1 < uVar10;
      bVar13 = SBORROW4(0,local_24);
      iVar6 = -local_24;
      uVar10 = uVar10 - 1;
      local_24 = uVar8;
    } while ((bVar13 != SBORROW4(iVar6,(uint)bVar12)) != (int)(iVar6 - (uint)bVar12) < 0);
    iVar6 = *(int *)(*param_1 + 4);
    uVar11 = 0;
    local_2c = 0;
  }
  local_34 = 0;
  local_14 = 3;
  local_28 = uVar11;
  uVar14 = (**(code **)(**(int **)((int)param_1 + iVar6 + 0x38) + 0x24))(param_2,local_40,0);
  iVar6 = (int)((ulonglong)uVar14 >> 0x20);
  uVar11 = (uint)uVar14 ^ local_40;
  uVar10 = (uint)(uVar11 != 0 || iVar6 != 0) << 2;
  local_24 = uVar10;
  if ((uVar11 == 0 && iVar6 == 0) &&
     (uVar11 = local_28, (int)(uint)(local_28 == 0) <= (int)local_2c)) {
    do {
      piVar3 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
      uVar1 = *(undefined1 *)((int)param_1 + *(int *)(*param_1 + 4) + 0x40);
      if (*(int *)piVar3[8] == 0) {
LAB_412ffb80:
        local_34 = local_24;
        local_14 = 3;
        local_28 = uVar11;
        iVar6 = (**(code **)(*piVar3 + 0xc))(uVar1);
        uVar11 = local_28;
        if (iVar6 == -1) goto LAB_412ffba6;
      }
      else {
        iVar6 = *(int *)piVar3[0xc];
        if (iVar6 < 1) goto LAB_412ffb80;
        *(int *)piVar3[0xc] = iVar6 + -1;
        puVar5 = *(undefined1 **)piVar3[8];
        *(undefined1 **)piVar3[8] = puVar5 + 1;
        *puVar5 = uVar1;
      }
      uVar8 = (local_2c - 1) + (uint)(uVar11 != 0);
      bVar12 = 1 < uVar11;
      bVar13 = SBORROW4(0,local_2c);
      iVar6 = -local_2c;
      uVar10 = local_24;
      uVar11 = uVar11 - 1;
      local_2c = uVar8;
    } while ((bVar13 != SBORROW4(iVar6,(uint)bVar12)) != (int)(iVar6 - (uint)bVar12) < 0);
  }
LAB_412ffbb3:
  iVar6 = *(int *)(*param_1 + 4);
  *(undefined4 *)((int)param_1 + iVar6 + 0x24) = 0;
  *(undefined4 *)((int)param_1 + iVar6 + 0x20) = 0;
LAB_412ffbc8:
  iVar6 = *(int *)(*param_1 + 4);
  uVar11 = (uVar10 | *(uint *)((int)param_1 + iVar6 + 0xc)) & 0x17 |
           (uint)(*(int *)((int)param_1 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)param_1 + iVar6 + 0xc) = uVar11;
  uVar11 = uVar11 & *(uint *)((int)param_1 + iVar6 + 0x10);
  if (uVar11 != 0) {
    pcVar9 = s_ios_base__failbit_set_42177af2;
    if ((uVar11 & 2) == 0) {
      pcVar9 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar11 & 4) == 0) {
      pcVar7 = pcVar9;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_54[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  puVar4 = local_3c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar3 = *(int **)((int)puVar4 + *(int *)(*puVar4 + 4) + 0x38);
  if (piVar3 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar3 + 8))();
  }
  *unaff_FS_OFFSET = local_1c;
  return param_1;
LAB_412ffba6:
  uVar10 = 4;
  goto LAB_412ffbb3;
}
```

## writePaddedRange · 0x4133b4a0

Ghidra L23830–24009

```cpp
int * FUN_4133b4a0(int *param_1,undefined4 param_2,uint param_3)

{
  undefined1 uVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined ***pppuVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  uint uVar8;
  char *pcVar9;
  int iVar10;
  int iVar11;
  int *unaff_FS_OFFSET;
  bool bVar12;
  undefined8 uVar13;
  undefined **local_4c [5];
  int *local_38;
  bool local_34;
  uint local_30;
  int local_2c;
  uint local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_4c;
  local_14 = 0xffffffff;
  local_18 = &LAB_41360270;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar5 = *param_1;
  iVar6 = *(int *)(iVar5 + 4);
  uVar8 = *(uint *)((int)param_1 + iVar6 + 0x20);
  iVar10 = uVar8 - param_3;
  if (uVar8 < param_3) {
    iVar10 = 0;
  }
  iVar11 = 0;
  if ((int)(uint)(uVar8 == 0) <= *(int *)((int)param_1 + iVar6 + 0x24)) {
    iVar11 = iVar10;
  }
  local_38 = param_1;
  piVar2 = *(int **)((int)param_1 + iVar6 + 0x38);
  pppuVar4 = local_4c;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
    iVar5 = *param_1;
    iVar6 = *(int *)(iVar5 + 4);
    pppuVar4 = (undefined ***)local_20;
  }
  local_20 = (undefined1 *)pppuVar4;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar2 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar2 == (int *)0x0) || (piVar2 == param_1)) {
      local_34 = true;
    }
    else {
      local_14 = 0;
      local_2c = iVar10;
      local_24 = iVar11;
      FUN_412f6a60();
      iVar5 = *param_1;
      local_34 = *(int *)((int)param_1 + *(int *)(iVar5 + 4) + 0xc) == 0;
      uVar8 = 4;
      iVar10 = local_2c;
      iVar11 = local_24;
      if (!local_34) goto LAB_4133b6a8;
    }
    iVar6 = *(int *)(iVar5 + 4);
    if ((iVar11 != 0) && ((*(uint *)((int)param_1 + iVar6 + 0x14) & 0x1c0) != 0x40)) {
      do {
        piVar2 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
        uVar1 = *(undefined1 *)((int)param_1 + *(int *)(*param_1 + 4) + 0x40);
        if (*(int *)piVar2[8] == 0) {
LAB_4133b5b1:
          local_30 = 0;
          local_14 = 3;
          local_2c = iVar10;
          iVar6 = (**(code **)(*piVar2 + 0xc))(uVar1);
          iVar10 = local_2c;
          if (iVar6 == -1) {
            local_28 = 4;
            iVar6 = local_2c;
            goto LAB_4133b63f;
          }
        }
        else {
          iVar6 = *(int *)piVar2[0xc];
          if (iVar6 < 1) goto LAB_4133b5b1;
          *(int *)piVar2[0xc] = iVar6 + -1;
          puVar3 = *(undefined1 **)piVar2[8];
          *(undefined1 **)piVar2[8] = puVar3 + 1;
          *puVar3 = uVar1;
        }
        iVar10 = iVar10 + -1;
      } while (iVar10 != 0);
      iVar6 = *(int *)(*param_1 + 4);
      iVar11 = 0;
    }
    local_30 = 0;
    local_14 = 3;
    local_24 = iVar11;
    uVar13 = (**(code **)(**(int **)((int)param_1 + iVar6 + 0x38) + 0x24))(param_2,param_3,0);
    uVar8 = 4;
    local_28 = 0;
    iVar6 = local_24;
    if ((uint)uVar13 == param_3 && (int)((ulonglong)uVar13 >> 0x20) == 0) {
LAB_4133b63f:
      do {
        bVar12 = iVar6 == 0;
        iVar6 = iVar6 + -1;
        uVar8 = local_28;
        if (bVar12) goto LAB_4133b693;
        piVar2 = *(int **)((int)param_1 + *(int *)(*param_1 + 4) + 0x38);
        uVar1 = *(undefined1 *)((int)param_1 + *(int *)(*param_1 + 4) + 0x40);
        if (*(int *)piVar2[8] != 0) {
          iVar5 = *(int *)piVar2[0xc];
          if (0 < iVar5) {
            *(int *)piVar2[0xc] = iVar5 + -1;
            puVar3 = *(undefined1 **)piVar2[8];
            *(undefined1 **)piVar2[8] = puVar3 + 1;
            *puVar3 = uVar1;
            goto LAB_4133b63f;
          }
        }
        local_30 = local_28;
        local_14 = 3;
        local_24 = iVar6;
        iVar5 = (**(code **)(*piVar2 + 0xc))(uVar1);
        iVar6 = local_24;
      } while (iVar5 != -1);
      uVar8 = 4;
    }
LAB_4133b693:
    iVar6 = *(int *)(*param_1 + 4);
    *(undefined4 *)((int)param_1 + iVar6 + 0x24) = 0;
    *(undefined4 *)((int)param_1 + iVar6 + 0x20) = 0;
  }
  else {
    local_34 = false;
    uVar8 = 4;
  }
LAB_4133b6a8:
  iVar6 = *(int *)(*param_1 + 4);
  uVar8 = (uVar8 | *(uint *)((int)param_1 + iVar6 + 0xc)) & 0x17 |
          (uint)(*(int *)((int)param_1 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)param_1 + iVar6 + 0xc) = uVar8;
  uVar8 = uVar8 & *(uint *)((int)param_1 + iVar6 + 0x10);
  if (uVar8 != 0) {
    pcVar9 = s_ios_base__failbit_set_42177af2;
    if ((uVar8 & 2) == 0) {
      pcVar9 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar8 & 4) == 0) {
      pcVar7 = pcVar9;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_4c[0] = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_4c,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar2 = local_38;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar2 = *(int **)((int)piVar2 + *(int *)(*piVar2 + 4) + 0x38);
  if (piVar2 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar2 + 8))();
  }
  *unaff_FS_OFFSET = local_1c;
  return param_1;
}
```

## insertFloat · 0x413ab410

Ghidra L22114–22227

```cpp
int * __thiscall FUN_413ab410(int *param_1,float param_2)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  byte local_50 [8];
  undefined **local_48;
  int *local_44;
  undefined4 local_34;
  uint uStack_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_413c08d0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar6 = *(int *)(iVar3 + 4);
  piVar4 = *(int **)((int)param_1 + iVar6 + 0x38);
  local_2c = param_1;
  pbVar2 = local_50;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
    iVar3 = *param_1;
    iVar6 = *(int *)(iVar3 + 4);
    pbVar2 = local_20;
  }
  local_20 = pbVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar4 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar4 == (int *)0x0) || (piVar4 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      uVar9 = 0;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      if (!local_28) goto LAB_413ab547;
    }
    local_44 = *(int **)(*(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0x30) + 4);
    (**(code **)(*local_44 + 4))();
    local_14 = 3;
    piVar4 = (int *)FUN_413b60c0();
    if ((local_44 != (int *)0x0) &&
       (puVar5 = (undefined4 *)(**(code **)(*local_44 + 8))(), puVar5 != (undefined4 *)0x0)) {
      (**(code **)*puVar5)();
    }
    iVar6 = *(int *)(*local_24 + 4);
    uStack_30 = *(uint *)((int)local_24 + iVar6 + 0x38);
    local_34 = 0;
    local_14 = 4;
    (**(code **)(*piVar4 + 0x14))
              (local_50,(ulonglong)uStack_30 << 0x20,(int)local_24 + iVar6,
               (int)*(char *)((int)local_24 + iVar6 + 0x40),(double)param_2);
    uVar9 = (uint)local_50[0] << 2;
  }
  else {
    local_28 = false;
    uVar9 = 0;
  }
LAB_413ab547:
  piVar4 = local_24;
  iVar6 = *(int *)(*local_24 + 4);
  uVar9 = *(uint *)((int)local_24 + iVar6 + 0xc) & 0x17 | uVar9 |
          (uint)(*(int *)((int)local_24 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar6 + 0xc) = uVar9;
  uVar9 = uVar9 & *(uint *)((int)local_24 + iVar6 + 0x10);
  if (uVar9 != 0) {
    pcVar8 = s_ios_base__failbit_set_42177af2;
    if ((uVar9 & 2) == 0) {
      pcVar8 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar9 & 4) == 0) {
      pcVar7 = pcVar8;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_48 = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_48,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar4 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar4;
}
```

## insertByteFacet · 0x413ea9d0

Ghidra L17403–17516

```cpp
int * __thiscall FUN_413ea9d0(int *param_1,undefined1 param_2)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  byte local_50 [8];
  undefined **local_48;
  int *local_44;
  undefined4 local_34;
  uint uStack_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_413effa0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar6 = *(int *)(iVar3 + 4);
  piVar4 = *(int **)((int)param_1 + iVar6 + 0x38);
  local_2c = param_1;
  pbVar2 = local_50;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
    iVar3 = *param_1;
    iVar6 = *(int *)(iVar3 + 4);
    pbVar2 = local_20;
  }
  local_20 = pbVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar4 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar4 == (int *)0x0) || (piVar4 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      uVar9 = 0;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      if (!local_28) goto LAB_413eab03;
    }
    local_44 = *(int **)(*(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0x30) + 4);
    (**(code **)(*local_44 + 4))();
    local_14 = 3;
    piVar4 = (int *)FUN_413b60c0(&local_48);
    if ((local_44 != (int *)0x0) &&
       (puVar5 = (undefined4 *)(**(code **)(*local_44 + 8))(), puVar5 != (undefined4 *)0x0)) {
      (**(code **)*puVar5)(1);
    }
    iVar6 = *(int *)(*local_24 + 4);
    uStack_30 = *(uint *)((int)local_24 + iVar6 + 0x38);
    local_34 = 0;
    local_14 = 4;
    (**(code **)(*piVar4 + 0x28))
              (local_50,(ulonglong)uStack_30 << 0x20,(int)local_24 + iVar6,
               (int)*(char *)((int)local_24 + iVar6 + 0x40),param_2);
    uVar9 = (uint)local_50[0] << 2;
  }
  else {
    local_28 = false;
    uVar9 = 0;
  }
LAB_413eab03:
  piVar4 = local_24;
  iVar6 = *(int *)(*local_24 + 4);
  uVar9 = *(uint *)((int)local_24 + iVar6 + 0xc) & 0x17 | uVar9 |
          (uint)(*(int *)((int)local_24 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar6 + 0xc) = uVar9;
  uVar9 = uVar9 & *(uint *)((int)local_24 + iVar6 + 0x10);
  if (uVar9 != 0) {
    pcVar8 = s_ios_base__failbit_set_42177af2;
    if ((uVar9 & 2) == 0) {
      pcVar8 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar9 & 4) == 0) {
      pcVar7 = pcVar8;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_48 = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_48,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar4 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar4;
}
```

## insertWordFacet · 0x41417e70

Ghidra L20909–21022

```cpp
int * __thiscall FUN_41417e70(int *param_1,undefined4 param_2)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  byte local_50 [8];
  undefined **local_48;
  int *local_44;
  undefined4 local_34;
  uint uStack_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_4141a6a0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar6 = *(int *)(iVar3 + 4);
  piVar4 = *(int **)((int)param_1 + iVar6 + 0x38);
  local_2c = param_1;
  pbVar2 = local_50;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
    iVar3 = *param_1;
    iVar6 = *(int *)(iVar3 + 4);
    pbVar2 = local_20;
  }
  local_20 = pbVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar4 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar4 == (int *)0x0) || (piVar4 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      uVar9 = 0;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      if (!local_28) goto LAB_41417f9f;
    }
    local_44 = *(int **)(*(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0x30) + 4);
    (**(code **)(*local_44 + 4))();
    local_14 = 5;
    piVar4 = (int *)FUN_413b60c0(&local_48);
    if ((local_44 != (int *)0x0) &&
       (puVar5 = (undefined4 *)(**(code **)(*local_44 + 8))(), puVar5 != (undefined4 *)0x0)) {
      (**(code **)*puVar5)(1);
    }
    iVar6 = *(int *)(*local_24 + 4);
    uStack_30 = *(uint *)((int)local_24 + iVar6 + 0x38);
    local_34 = 0;
    local_14 = 3;
    (**(code **)(*piVar4 + 0x24))
              (local_50,(ulonglong)uStack_30 << 0x20,(int)local_24 + iVar6,
               (int)*(char *)((int)local_24 + iVar6 + 0x40),param_2);
    uVar9 = (uint)local_50[0] << 2;
  }
  else {
    local_28 = false;
    uVar9 = 0;
  }
LAB_41417f9f:
  piVar4 = local_24;
  iVar6 = *(int *)(*local_24 + 4);
  uVar9 = *(uint *)((int)local_24 + iVar6 + 0xc) & 0x17 | uVar9 |
          (uint)(*(int *)((int)local_24 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar6 + 0xc) = uVar9;
  uVar9 = uVar9 & *(uint *)((int)local_24 + iVar6 + 0x10);
  if (uVar9 != 0) {
    pcVar8 = s_ios_base__failbit_set_42177af2;
    if ((uVar9 & 2) == 0) {
      pcVar8 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar9 & 4) == 0) {
      pcVar7 = pcVar8;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_48 = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_48,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar4 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar4;
}
```

## insertNumericFacet · 0x415e8b60

Ghidra L9504–9617

```cpp
int * __thiscall FUN_415e8b60(int *param_1,undefined4 param_2)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  byte local_50 [8];
  undefined **local_48;
  int *local_44;
  undefined4 local_34;
  uint uStack_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_415f2740;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar6 = *(int *)(iVar3 + 4);
  piVar4 = *(int **)((int)param_1 + iVar6 + 0x38);
  local_2c = param_1;
  pbVar2 = local_50;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
    iVar3 = *param_1;
    iVar6 = *(int *)(iVar3 + 4);
    pbVar2 = local_20;
  }
  local_20 = pbVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar4 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar4 == (int *)0x0) || (piVar4 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      uVar9 = 0;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      if (!local_28) goto LAB_415e8c8f;
    }
    local_44 = *(int **)(*(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0x30) + 4);
    (**(code **)(*local_44 + 4))();
    local_14 = 3;
    piVar4 = (int *)FUN_413b60c0(&local_48);
    if ((local_44 != (int *)0x0) &&
       (puVar5 = (undefined4 *)(**(code **)(*local_44 + 8))(), puVar5 != (undefined4 *)0x0)) {
      (**(code **)*puVar5)(1);
    }
    iVar6 = *(int *)(*local_24 + 4);
    uStack_30 = *(uint *)((int)local_24 + iVar6 + 0x38);
    local_34 = 0;
    local_14 = 4;
    (**(code **)(*piVar4 + 0x20))
              (local_50,(ulonglong)uStack_30 << 0x20,(int)local_24 + iVar6,
               (int)*(char *)((int)local_24 + iVar6 + 0x40),param_2);
    uVar9 = (uint)local_50[0] << 2;
  }
  else {
    local_28 = false;
    uVar9 = 0;
  }
LAB_415e8c8f:
  piVar4 = local_24;
  iVar6 = *(int *)(*local_24 + 4);
  uVar9 = *(uint *)((int)local_24 + iVar6 + 0xc) & 0x17 | uVar9 |
          (uint)(*(int *)((int)local_24 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar6 + 0xc) = uVar9;
  uVar9 = uVar9 & *(uint *)((int)local_24 + iVar6 + 0x10);
  if (uVar9 != 0) {
    pcVar8 = s_ios_base__failbit_set_42177af2;
    if ((uVar9 & 2) == 0) {
      pcVar8 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar9 & 4) == 0) {
      pcVar7 = pcVar8;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_48 = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_48,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar4 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar4;
}
```

## insertScalarFacet · 0x415e90d0

Ghidra L14566–14679

```cpp
int * __thiscall FUN_415e90d0(int *param_1,undefined4 param_2)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  byte local_50 [8];
  undefined **local_48;
  int *local_44;
  undefined4 local_34;
  uint uStack_30;
  int *local_2c;
  bool local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_415f27a0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  iVar3 = *param_1;
  iVar6 = *(int *)(iVar3 + 4);
  piVar4 = *(int **)((int)param_1 + iVar6 + 0x38);
  local_2c = param_1;
  pbVar2 = local_50;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
    iVar3 = *param_1;
    iVar6 = *(int *)(iVar3 + 4);
    pbVar2 = local_20;
  }
  local_20 = pbVar2;
  local_24 = param_1;
  if (*(int *)((int)param_1 + iVar6 + 0xc) == 0) {
    piVar4 = *(int **)((int)param_1 + iVar6 + 0x3c);
    if ((piVar4 == (int *)0x0) || (piVar4 == param_1)) {
      local_28 = true;
    }
    else {
      local_14 = 0;
      FUN_412f6a60();
      iVar3 = *local_24;
      uVar9 = 0;
      local_28 = *(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0xc) == 0;
      if (!local_28) goto LAB_415e91ff;
    }
    local_44 = *(int **)(*(int *)((int)local_24 + *(int *)(iVar3 + 4) + 0x30) + 4);
    (**(code **)(*local_44 + 4))();
    local_14 = 3;
    piVar4 = (int *)FUN_413b60c0(&local_48);
    if ((local_44 != (int *)0x0) &&
       (puVar5 = (undefined4 *)(**(code **)(*local_44 + 8))(), puVar5 != (undefined4 *)0x0)) {
      (**(code **)*puVar5)(1);
    }
    iVar6 = *(int *)(*local_24 + 4);
    uStack_30 = *(uint *)((int)local_24 + iVar6 + 0x38);
    local_34 = 0;
    local_14 = 4;
    (**(code **)(*piVar4 + 0xc))
              (local_50,(ulonglong)uStack_30 << 0x20,(int)local_24 + iVar6,
               (int)*(char *)((int)local_24 + iVar6 + 0x40),param_2);
    uVar9 = (uint)local_50[0] << 2;
  }
  else {
    local_28 = false;
    uVar9 = 0;
  }
LAB_415e91ff:
  piVar4 = local_24;
  iVar6 = *(int *)(*local_24 + 4);
  uVar9 = *(uint *)((int)local_24 + iVar6 + 0xc) & 0x17 | uVar9 |
          (uint)(*(int *)((int)local_24 + iVar6 + 0x38) == 0) << 2;
  *(uint *)((int)local_24 + iVar6 + 0xc) = uVar9;
  uVar9 = uVar9 & *(uint *)((int)local_24 + iVar6 + 0x10);
  if (uVar9 != 0) {
    pcVar8 = s_ios_base__failbit_set_42177af2;
    if ((uVar9 & 2) == 0) {
      pcVar8 = s_ios_base__eofbit_set_42177b08;
    }
    pcVar7 = s_ios_base__badbit_set_42177b1d;
    if ((uVar9 & 4) == 0) {
      pcVar7 = pcVar8;
    }
    local_14 = 2;
    FUN_4131c0b0(1,&PTR_PTR_42066b0c,pcVar7);
    local_48 = &PTR_LAB_4205b5c0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_48,&DAT_421bb094);
  }
  iVar6 = ___uncaught_exceptions();
  piVar1 = local_2c;
  if (iVar6 == 0) {
    FUN_412f8740();
  }
  piVar1 = *(int **)((int)piVar1 + *(int *)(*piVar1 + 4) + 0x38);
  if (piVar1 != (int *)0x0) {
    local_14 = 1;
    (**(code **)(*piVar1 + 8))();
    piVar4 = local_24;
  }
  *unaff_FS_OFFSET = local_1c;
  return piVar4;
}
```
