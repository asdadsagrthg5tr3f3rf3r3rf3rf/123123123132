# json_iterators

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## checkedValueAddress · 0x412bd370

Ghidra L9708–9754

```cpp
char * __fastcall FUN_412bd370(undefined4 *param_1)

{
  char cVar1;
  char *pcVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_70 [28];
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_70;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132bc00;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar2 = (char *)*param_1;
  cVar1 = *pcVar2;
  if (cVar1 == '\x01') {
    pcVar2 = (char *)(param_1[1] + 0x28);
  }
  else if (cVar1 == '\x02') {
    pcVar2 = (char *)param_1[2];
  }
  else {
    if (cVar1 == '\0') {
      FUN_4131bff0(s_cannot_get_value_421790ab);
      local_14 = 0;
      FUN_412c18b0(local_70,0xd6,local_38,pcVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_70,&DAT_421bb064);
    }
    if (param_1[3] != 0) {
      local_20 = local_70;
      FUN_4131bff0(s_cannot_get_value_421790ab);
      local_14 = 1;
      FUN_412c18b0(local_54,0xd6,local_38,pcVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_54,&DAT_421bb064);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return pcVar2;
}
```

## eraseIterator · 0x41585d40

Ghidra L19483–19630

```cpp
undefined4 * __thiscall
FUN_41585d40(byte *param_1,undefined4 *param_2,byte *param_3,undefined4 param_4,int param_5,
            int param_6)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int *unaff_FS_OFFSET;
  undefined4 uVar6;
  undefined1 local_9c [28];
  undefined1 local_80 [28];
  undefined1 local_64 [28];
  undefined1 local_48 [24];
  undefined4 local_30;
  undefined4 *local_2c;
  int local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_9c;
  local_14 = 0xffffffff;
  local_18 = &LAB_415901f0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_3 != param_1) {
    FUN_4131bff0(s_iterator_does_not_fit_current_va_42179087);
    local_14 = 0;
    FUN_412c18b0(local_9c,0xca,local_48,param_1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_9c,&DAT_421bb064);
  }
  *param_2 = param_1;
  param_2[2] = 0;
  param_2[1] = 0;
  param_2[3] = 0x80000000;
  if (*param_1 == 2) {
    param_2[2] = *(undefined4 *)(*(int *)(param_1 + 8) + 4);
  }
  else if (*param_1 == 1) {
    param_2[1] = **(undefined4 **)(param_1 + 8);
  }
  else {
    param_2[3] = 1;
  }
  uVar2 = (uint)*param_1;
  if (5 < uVar2 - 3) {
    if (uVar2 == 1) {
      local_20 = local_9c;
      uVar6 = FUN_41585aa0(param_4);
      param_2[1] = uVar6;
    }
    else {
      local_2c = param_2;
      if (uVar2 != 2) {
        local_20 = local_9c;
        local_30 = FUN_41313f00();
        FUN_412abcd0(local_48,s_cannot_use_erase___with_4217bc82,&local_30);
        local_14 = 3;
        FUN_412fff10(local_64,0x133,local_48,param_1);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_64,&DAT_421bb0a4);
      }
      iVar1 = *(int *)(param_1 + 8);
      local_24 = param_5;
      local_20 = local_9c;
      FUN_415864f0(param_5 + 0x10,*(undefined4 *)(iVar1 + 4),param_5);
      local_14 = 2;
      local_28 = iVar1;
      FUN_4130ed20(*(undefined1 *)(*(int *)(iVar1 + 4) + -0x10));
      *(int *)(local_28 + 4) = *(int *)(local_28 + 4) + -0x10;
      local_2c[2] = local_24;
    }
    goto LAB_41585f01;
  }
  if (param_6 != 0) {
    local_20 = local_9c;
    FUN_4131bff0(s_iterator_out_of_range_42179a4d);
    local_14 = 1;
    FUN_412c18b0(local_80,0xcd,local_48,param_1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_80,&DAT_421bb064);
  }
  if (uVar2 == 8) {
    piVar5 = *(int **)(param_1 + 8);
    iVar1 = *piVar5;
    local_20 = local_9c;
    if (iVar1 != 0) {
      uVar2 = piVar5[2] - iVar1;
      iVar4 = iVar1;
      if (0xfff < uVar2) {
        iVar4 = *(int *)(iVar1 + -4);
        if (0x1f < (uint)((iVar1 + -4) - iVar4)) {
LAB_41585fab:
          local_20 = local_9c;
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar2 = uVar2 + 0x23;
      }
      local_20 = local_9c;
      FUN_41da7be5(iVar4,uVar2);
      *piVar5 = 0;
      piVar5[1] = 0;
      piVar5[2] = 0;
      piVar5 = *(int **)(param_1 + 8);
    }
    uVar6 = 0x20;
LAB_41585eed:
    FUN_41da7be5(piVar5,uVar6);
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  else if (uVar2 == 3) {
    piVar5 = *(int **)(param_1 + 8);
    uVar2 = piVar5[5];
    local_20 = local_9c;
    if (0xf < uVar2) {
      iVar1 = *piVar5;
      uVar3 = uVar2 + 1;
      iVar4 = iVar1;
      if (0xfff < uVar3) {
        iVar4 = *(int *)(iVar1 + -4);
        if (0x1f < (uint)((iVar1 + -4) - iVar4)) goto LAB_41585fab;
        uVar3 = uVar2 + 0x24;
      }
      local_20 = local_9c;
      FUN_41da7be5(iVar4,uVar3);
    }
    piVar5[4] = 0;
    piVar5[5] = 0xf;
    *(undefined1 *)piVar5 = 0;
    uVar6 = 0x18;
    piVar5 = *(int **)(param_1 + 8);
    goto LAB_41585eed;
  }
  *param_1 = 0;
LAB_41585f01:
  *unaff_FS_OFFSET = local_1c;
  return param_2;
}
```

## positionValueAddress · 0x41ac3270

Ghidra L23388–23421

```cpp
char * __fastcall FUN_41ac3270(undefined4 *param_1)

{
  char *pcVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_54;
  local_14 = 0xffffffff;
  local_18 = &LAB_41af6a30;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar1 = (char *)*param_1;
  if (*pcVar1 == '\x02') {
    pcVar1 = (char *)param_1[2];
  }
  else if (*pcVar1 == '\x01') {
    pcVar1 = (char *)(param_1[1] + 0x28);
  }
  else if (param_1[3] != 0) {
    FUN_4131bff0(s_cannot_get_value_421790ab);
    local_14 = 0;
    FUN_412c18b0(local_54,0xd6,local_38,pcVar1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421bb064);
  }
  *unaff_FS_OFFSET = local_1c;
  return pcVar1;
}
```

## equalPositions · 0x41af4190

Ghidra L22528–22565

```cpp
bool __thiscall FUN_41af4190(undefined4 *param_1,int *param_2)

{
  char *pcVar1;
  int *unaff_FS_OFFSET;
  bool bVar2;
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_54;
  local_14 = 0xffffffff;
  local_18 = &LAB_41af7e10;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar1 = (char *)*param_1;
  if (pcVar1 == (char *)*param_2) {
    if (*pcVar1 == '\x02') {
      bVar2 = param_1[2] == param_2[2];
    }
    else if (*pcVar1 == '\x01') {
      bVar2 = param_1[1] == param_2[1];
    }
    else {
      bVar2 = param_1[3] == param_2[3];
    }
    *unaff_FS_OFFSET = local_1c;
    return bVar2;
  }
  FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
  local_14 = 0;
  FUN_412c18b0(local_54,0xd4,local_38,pcVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421bb064);
}
```
