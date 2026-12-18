# buffered_filter

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## configureFilterSizes · 0x41e55410

Ghidra L16955–16987

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e55410(int *param_1,undefined4 param_2)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420584ed;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  (**(code **)(*param_1 + 0xd0))(param_2,param_1 + 7,param_1 + 8,param_1 + 9,local_14);
  iVar1 = param_1[7];
  if (((iVar1 != -1) && (param_1[8] != 0)) && (param_1[9] != -1)) {
    FUN_41e55b60(1,iVar1);
    *(undefined1 *)(param_1 + 10) = 0;
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_FilterWithBufferedInput__invalid_42191210);
  local_8 = 0;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## flushBlockingFilter · 0x41e554d0

Ghidra L7858–7890

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

uint __thiscall FUN_41e554d0(int *param_1,char param_2,char param_3)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057ced;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (param_3 != '\0') {
    if (param_2 != '\0') {
      FUN_41e55570(local_14);
    }
    uVar1 = (**(code **)(*param_1 + 0xec))();
    *unaff_FS_OFFSET = local_10;
    return uVar1 & 0xffffff00;
  }
  FUN_4131bff0(s_FilterWithBufferedInput_42181e40);
  local_8 = 0;
  FUN_41e54ce0(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_42236e20);
}
```

## feedBufferedFilter · 0x41e556a0

Ghidra L17522–17773

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall
FUN_41e556a0(int *param_1,int param_2,int param_3,int param_4,undefined4 param_5,undefined4 param_6)

{
  uint uVar1;
  code *pcVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  undefined4 uVar6;
  int *piVar7;
  uint uVar8;
  uint *puVar9;
  uint uVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined1 *puVar13;
  int *unaff_FS_OFFSET;
  uint local_84;
  uint local_80;
  uint local_7c;
  uint local_78;
  uint local_74;
  int *local_70;
  uint local_6c;
  code *local_68;
  uint local_64;
  int local_60;
  uint *local_5c;
  uint local_58;
  undefined1 local_54 [40];
  undefined1 local_2c [12];
  undefined4 local_20;
  int local_1c;
  undefined1 *local_18;
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420585d5;
  local_10 = *unaff_FS_OFFSET;
  uVar3 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  local_14 = uVar3;
  *unaff_FS_OFFSET = (int)&local_10;
  local_60 = param_2;
  if ((char)param_5 == '\0') {
    FUN_4131bff0(s_FilterWithBufferedInput_42181e40);
    local_8 = 0;
    FUN_41e54ce0(local_2c);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_42236e20);
  }
  local_70 = param_1 + 10;
  if (param_3 == 0) {
    goto LAB_41e55983;
  }
  uVar10 = param_1[0x11] + param_3;
  if ((char)param_1[10] == '\0') {
    if ((uint)param_1[7] <= uVar10) {
      local_5c = (uint *)(param_1[7] - param_1[0x11]);
      FUN_41e55c20(param_2,local_5c);
      uVar8 = param_1[0x11];
      local_64 = param_1[0x12];
      local_68 = *(code **)(*param_1 + 0xd8);
      local_58 = param_1[0xd] + param_1[0xe];
      local_74 = local_58 - local_64;
      puVar9 = &local_74;
      if (uVar8 < local_58 - local_64) {
        puVar9 = (uint *)(param_1 + 0x11);
      }
      puVar4 = (uint *)(param_1 + 7);
      if (*puVar9 < (uint)param_1[7]) {
        puVar4 = puVar9;
      }
      uVar5 = *puVar4;
      iVar12 = uVar8 - uVar5;
      param_1[7] = uVar5;
      param_1[0x11] = iVar12;
      param_1[0x12] = uVar5 + local_64;
      if ((iVar12 == 0) || (uVar5 + local_64 == local_58)) {
        param_1[0x12] = param_1[0xe];
      }
      (*local_68)(local_64);
      uVar8 = param_1[8];
      FUN_41e55b60(uVar8,((param_1[9] + uVar8 * 2) - 2) / uVar8);
      param_2 = local_60 + (int)local_5c;
      uVar10 = uVar10 - param_1[7];
      *(undefined1 *)(param_1 + 10) = 1;
      goto LAB_41e557a1;
    }
  }
  else {
LAB_41e557a1:
    uVar5 = param_1[8];
    uVar8 = param_1[9];
    local_60 = param_2;
    if (uVar5 == 1) {
      param_2 = local_60;
      local_58 = uVar10;
      if (uVar8 < uVar10) {
        do {
          local_58 = param_1[0x11];
          if (local_58 == 0) break;
          local_6c = param_1[0xe];
          local_5c = (uint *)param_1[0x12];
          local_68 = (code *)(param_1[0xd] + local_6c);
          puVar9 = &local_78;
          if (local_58 < (uint)((int)local_68 - (int)local_5c)) {
            puVar9 = (uint *)(param_1 + 0x11);
          }
          local_78 = (int)local_68 - (int)local_5c;
          local_7c = uVar10 - uVar8;
          puVar4 = &local_7c;
          if (*puVar9 < uVar10 - uVar8) {
            puVar4 = puVar9;
          }
          local_64 = *puVar4;
          param_1[0x12] = (int)local_5c + local_64;
          param_1[0x11] = local_58 - local_64;
          if ((local_58 - local_64 == 0) || ((code *)((int)local_5c + local_64) == local_68)) {
            param_1[0x12] = local_6c;
          }
          (**(code **)(*param_1 + 0xe4))(local_5c,local_64);
          uVar10 = uVar10 - local_64;
          uVar8 = param_1[9];
        } while (uVar8 < uVar10);
        param_2 = local_60;
        if (uVar8 < uVar10) {
          FUN_41e55b30(local_60,uVar10 - uVar8,param_6);
          param_2 = local_60 + (uVar10 - uVar8);
          uVar10 = uVar8;
        }
      }
    }
    else {
      if (uVar5 + uVar8 <= uVar10) {
        do {
          uVar1 = param_1[0x11];
          if (uVar1 < uVar5) break;
          uVar8 = param_1[0xf];
          local_68 = *(code **)(*param_1 + 0xe4);
          if (uVar1 < uVar8) {
            puVar9 = (uint *)0x0;
          }
          else {
            puVar9 = (uint *)param_1[0x12];
            param_1[0x12] = (int)puVar9 + uVar8;
            local_64 = param_1[0xe];
            if ((int)puVar9 + uVar8 == param_1[0xd] + local_64) {
              param_1[0x12] = local_64;
            }
            param_1[0x11] = uVar1 - uVar8;
            local_5c = puVar9;
          }
          local_58 = uVar5;
          (*local_68)(puVar9,uVar5,uVar3);
          uVar5 = param_1[8];
          uVar10 = uVar10 - uVar5;
          uVar8 = param_1[9];
        } while (uVar5 + uVar8 <= uVar10);
      }
      iVar12 = local_60;
      local_58 = uVar10;
      if ((uVar5 + uVar8 <= uVar10) && (param_1[0x11] != 0)) {
        local_5c = (uint *)(uVar5 - param_1[0x11]);
        FUN_41e55c20(local_60,local_5c);
        local_60 = iVar12 + (int)local_5c;
        iVar12 = param_1[8];
        pcVar2 = *(code **)(*param_1 + 0xe4);
        uVar6 = FUN_41e55bd0();
        (*pcVar2)(uVar6,iVar12);
        uVar5 = param_1[8];
        uVar10 = local_58 - uVar5;
      }
      param_2 = local_60;
      if (param_1[9] + uVar5 <= uVar10) {
        local_5c = (uint *)(uVar10 - param_1[9]);
        iVar12 = FUN_41e57310(&local_5c,param_1 + 8);
        FUN_41e55b30(local_60,iVar12,param_6);
        param_2 = local_60 + iVar12;
        uVar10 = uVar10 - iVar12;
      }
    }
  }
  FUN_41e55c20(param_2,uVar10 - param_1[0x11]);
LAB_41e55983:
  if (param_4 != 0) {
    if (((char)param_1[10] == '\0') && (param_1[7] == 0)) {
      (**(code **)(*param_1 + 0xd8))(0);
    }
    local_60 = param_1[0x11];
    local_20 = 0xffffffff;
    local_1c = local_60;
    if (local_60 == 0) {
      puVar11 = (undefined1 *)0x0;
    }
    else {
      puVar11 = (undefined1 *)FUN_41e5bb70(local_60);
    }
    local_18 = puVar11;
    local_8 = 1;
    if (puVar11 != (undefined1 *)0x0) {
      local_64 = param_1[0xe];
      local_58 = param_1[0x12];
      local_84 = param_1[0x10] * param_1[0xf];
      local_5c = (uint *)(param_1 + 0x11);
      local_68 = (code *)(param_1[0xd] + local_64);
      puVar9 = &local_80;
      if (*local_5c < (int)local_68 - local_58) {
        puVar9 = local_5c;
      }
      local_80 = (int)local_68 - local_58;
      puVar4 = &local_84;
      if (*puVar9 < local_84) {
        puVar4 = puVar9;
      }
      local_6c = *puVar4;
      iVar12 = *local_5c - local_6c;
      param_1[0x12] = (int)(local_58 + local_6c);
      param_1[0x11] = iVar12;
      if ((iVar12 == 0) || ((code *)(local_58 + local_6c) == local_68)) {
        param_1[0x12] = local_64;
      }
      FUN_4200c9a0(puVar11,local_58,local_6c);
      FUN_4200c9a0(puVar11 + local_6c,param_1[0x12],param_1[0x11]);
      param_1[0x11] = 0;
    }
    (**(code **)(*param_1 + 0xe8))(puVar11,local_60);
    iVar12 = param_1[7];
    *(undefined1 *)local_70 = 0;
    FUN_41e55b60(1,iVar12);
    piVar7 = (int *)(**(code **)(*param_1 + 0xa8))();
    iVar12 = (**(code **)(*piVar7 + 0x8c))(&DAT_424aa7a0,0,0,param_4 + -1,param_5);
    param_1[6] = (uint)(iVar12 != 0);
    local_8 = 2;
    iVar12 = local_60;
    puVar13 = puVar11;
    if (puVar11 != (undefined1 *)0x0) {
      for (; iVar12 != 0; iVar12 = iVar12 + -1) {
        *puVar13 = 0;
        puVar13 = puVar13 + 1;
      }
      thunk_FUN_4203168a(puVar11);
    }
  }
  *unaff_FS_OFFSET = local_10;
  return 0;
}
```

## initializeStreamFilter · 0x41e55d10

Ghidra L11999–12079

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 * __thiscall FUN_41e55d10(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 **ppuVar1;
  char cVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 **ppuVar8;
  int *unaff_FS_OFFSET;
  undefined4 *local_58;
  undefined1 local_54 [40];
  undefined1 local_2c [12];
  undefined1 local_20 [4];
  undefined4 *local_1c;
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058448;
  local_10 = *unaff_FS_OFFSET;
  uVar4 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  local_58 = param_1;
  local_14 = uVar4;
  FUN_41e55370(param_3);
  local_58 = param_1 + 0x13;
  *local_58 = &PTR_LAB_420ed920;
  param_1[0x15] = 0xffffffff;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  local_8._0_1_ = 1;
  local_8._1_3_ = 0;
  *param_1 = &PTR_FUN_421024ec;
  param_1[1] = &PTR_LAB_421025e4;
  *local_58 = &PTR_LAB_421025f4;
  param_1[0x19] = param_2;
  param_1[0x1a] = 5;
  iVar5 = FUN_4200a6db(param_2,0,&PTR_PTR_4224a320,&PTR_PTR_424aeff0,0,uVar4);
  if (iVar5 == 0) {
    uVar6 = (**(code **)(*(int *)param_1[0x19] + 0x10))();
    ppuVar1 = (undefined4 **)(param_1 + 0x1c);
    param_1[0x1b] = uVar6;
    puVar7 = (undefined4 *)(**(code **)(*(int *)param_1[0x19] + 0x14))();
    *ppuVar1 = puVar7;
    cVar2 = (**(code **)(*(int *)param_1[0x19] + 0x2c))();
    if ((cVar2 == '\0') || ((uint)param_1[0x1b] < 2)) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    *(undefined1 *)(param_1 + 0x1e) = uVar3;
    local_58 = (undefined4 *)(param_1[0x1b] * 2);
    ppuVar8 = &local_58;
    if ((undefined4 *)(param_1[0x1b] * 2) < *ppuVar1) {
      ppuVar8 = ppuVar1;
    }
    param_1[0x1d] = *ppuVar8;
    uVar6 = FUN_41e57350(local_20,s_BlockPaddingScheme_42193e54,&stack0x0000000c,1);
    local_8._0_1_ = 3;
    FUN_41e55410(uVar6);
    local_8 = CONCAT31(local_8._1_3_,4);
    if (local_1c != (undefined4 *)0x0) {
      (**(code **)*local_1c)(1);
    }
    *unaff_FS_OFFSET = local_10;
    return param_1;
  }
  FUN_4131bff0(s_StreamTransformationFilter__plea_421aa270);
  local_8 = CONCAT31(local_8._1_3_,2);
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## chooseBlockPadding · 0x41e55ea0

Ghidra L16019–16124

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall
FUN_41e55ea0(int param_1,int *param_2,undefined4 *param_3,undefined4 *param_4,undefined4 *param_5)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined1 *puVar6;
  int iVar7;
  int *unaff_FS_OFFSET;
  int local_c8;
  undefined1 local_c4 [24];
  undefined1 local_ac [24];
  undefined1 local_94 [40];
  undefined1 local_6c [24];
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420584ab;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar2 = (**(code **)(*param_2 + 4))
                    (s_BlockPaddingScheme_42193e54,&PTR_PTR_424af050,&local_c8,local_14);
  iVar7 = 5;
  if (cVar2 != '\0') {
    iVar7 = local_c8;
  }
  if (*(uint *)(param_1 + 0x6c) < 2) {
LAB_41e55f24:
    iVar3 = 0;
  }
  else {
    iVar3 = (**(code **)(**(int **)(param_1 + 100) + 0x28))();
    if (iVar3 != 0) goto LAB_41e55f24;
    iVar3 = 1;
  }
  if (iVar7 == 5) {
    iVar7 = iVar3 * 2;
  }
  *(int *)(param_1 + 0x68) = iVar7;
  if ((char)iVar3 == '\0') {
    if (iVar7 == 2) {
      uVar4 = (**(code **)(**(int **)(param_1 + 100) + 8))(local_54);
      local_8 = 0;
      uVar4 = FUN_41dda5e0(local_6c,s_StreamTransformationFilter__PKCS_421a64e4,uVar4);
      local_8 = CONCAT31(local_8._1_3_,1);
    }
    else {
      if (iVar7 != 4) {
        if (iVar7 == 3) {
          uVar4 = (**(code **)(**(int **)(param_1 + 100) + 8))(local_ac);
          local_8 = 4;
          uVar4 = FUN_41dda5e0(local_c4,s_StreamTransformationFilter__ONE__421abf30,uVar4);
          local_8 = CONCAT31(local_8._1_3_,5);
          FUN_41e50c80(uVar4);
          puVar6 = local_94;
          goto LAB_41e5607b;
        }
        goto LAB_41e55fc7;
      }
      uVar4 = (**(code **)(**(int **)(param_1 + 100) + 8))(local_6c);
      local_8 = 2;
      uVar4 = FUN_41dda5e0(local_54,s_StreamTransformationFilter__W3C__421a6524,uVar4);
      local_8 = CONCAT31(local_8._1_3_,3);
    }
    FUN_41e50c80(uVar4);
    puVar6 = local_3c;
LAB_41e5607b:
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(puVar6,&DAT_421d25f0);
  }
LAB_41e55fc7:
  *param_3 = 0;
  *param_4 = *(undefined4 *)(param_1 + 0x6c);
  piVar1 = *(int **)(param_1 + 100);
  iVar7 = *(int *)(param_1 + 0x68);
  iVar3 = (**(code **)(*piVar1 + 0x28))();
  if (iVar3 == 0) {
    uVar5 = (**(code **)(*piVar1 + 0x10))();
    if (1 < uVar5) {
      cVar2 = (**(code **)(*piVar1 + 0x3c))();
      if (((cVar2 == '\0') && (iVar7 != 0)) && (iVar7 != 1)) {
        uVar4 = (**(code **)(*piVar1 + 0x10))();
        goto LAB_41e5601b;
      }
    }
    uVar4 = 0;
  }
  else {
    uVar4 = (**(code **)(*piVar1 + 0x28))();
  }
LAB_41e5601b:
  *param_5 = uVar4;
  *unaff_FS_OFFSET = local_10;
  return;
}
```

## processFinalBlock · 0x41e56220

Ghidra L17100–17328

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e56220(int *param_1,int param_2,int *param_3)

{
  undefined1 *__s;
  byte bVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  int *piVar5;
  uint __c;
  byte *pbVar6;
  size_t __n;
  int iVar7;
  int *unaff_FS_OFFSET;
  undefined1 *__s_00;
  undefined4 *puVar8;
  int *local_88;
  int *local_84;
  int *local_80;
  undefined1 local_7c [40];
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058555;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if ((char)param_1[0x1e] == '\0') {
    local_88 = param_1;
    switch(param_1[0x1a]) {
    case 0:
    case 1:
      if (param_3 == (int *)0x0) goto switchD_41e56362_default;
      piVar3 = (int *)(**(code **)(*(int *)param_1[0x19] + 0x28))();
      cVar2 = (**(code **)(*(int *)param_1[0x19] + 0x3c))();
      if ((cVar2 == '\0') || (param_1[0x1a] != 1)) {
        if (piVar3 == (int *)0x0) {
          if (cVar2 != '\0') {
            FUN_4131bff0(s_StreamTransformationFilter__plai_421aa620);
            local_8 = 0;
            FUN_41e50cf0(local_2c);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(local_54,&DAT_422366c8);
          }
          FUN_4131bff0(s_StreamTransformationFilter__ciph_421aa380);
          local_8 = 1;
          FUN_41e526c0(local_2c);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_54,&DAT_422369b0);
        }
LAB_41e56436:
        iVar7 = param_1[0x1c];
        uVar4 = (**(code **)(*param_1 + 0xa8))();
        piVar5 = (int *)FUN_41e552b0(uVar4,&DAT_424aa7a0,param_3,iVar7);
        param_3 = (int *)(**(code **)(*(int *)local_88[0x19] + 0x24))
                                   (piVar5,param_3,param_2,param_3);
        piVar3 = (int *)(**(code **)(*local_88 + 0xa8))();
      }
      else {
        if ((piVar3 != (int *)0x0) && (piVar3 <= param_3)) goto LAB_41e56436;
        if (piVar3 < (int *)param_1[0x1b]) {
          piVar3 = (int *)param_1[0x1b];
        }
        puVar8 = &DAT_424aa7a0;
        piVar5 = piVar3;
        uVar4 = (**(code **)(*param_1 + 0xa8))(&DAT_424aa7a0,piVar3);
        local_88 = (int *)FUN_41e55270(uVar4,puVar8,piVar5);
        if (param_2 != 0) {
          FUN_4200c9a0(local_88,param_2,param_3);
        }
        _memset((void *)((int)param_3 + (int)local_88),0,(int)piVar3 - (int)param_3);
        piVar5 = local_88;
        param_3 = (int *)(**(code **)(*(int *)param_1[0x19] + 0x24))
                                   (local_88,piVar3,local_88,piVar3);
        piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
      }
      break;
    case 2:
    case 3:
    case 4:
      local_84 = (int *)param_1[0x1b];
      iVar7 = param_1[0x1c];
      piVar5 = (int *)(**(code **)(*param_1 + 0xa8))(local_14);
      local_88 = local_84;
      piVar3 = local_84;
      if ((int *)param_1[0x16] < local_84) {
        local_80 = (int *)(**(code **)(*piVar5 + 0x88))(&DAT_424aa7a0,&local_88);
        piVar3 = local_84;
        if (local_88 < local_84) {
          FUN_41e51350(iVar7);
          goto LAB_41e564e9;
        }
      }
      else {
LAB_41e564e9:
        local_80 = (int *)param_1[0x17];
      }
      cVar2 = (**(code **)(*(int *)param_1[0x19] + 0x3c))();
      piVar5 = local_80;
      if (cVar2 == '\0') {
        if (param_3 != piVar3) {
          FUN_4131bff0(s_StreamTransformationFilter__ciph_421aa380);
          local_8 = 2;
          FUN_41e526c0(local_2c);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_54,&DAT_422369b0);
        }
        (**(code **)(*(int *)param_1[0x19] + 0x20))(local_80,param_2,piVar3);
        if (param_1[0x1a] == 2) {
          bVar1 = *(byte *)((int)piVar5 + -1 + (int)local_84);
          if ((bVar1 == 0) || (param_3 = (int *)(uint)bVar1, local_84 < param_3)) {
LAB_41e5671b:
            FUN_4131bff0(s_StreamTransformationFilter__inva_421aa540);
            local_8 = 3;
            FUN_41e526c0(local_2c);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(local_54,&DAT_422369b0);
          }
          for (pbVar6 = (byte *)(((int)piVar5 - (int)param_3) + (int)local_84);
              pbVar6 != (byte *)((int)piVar5 + (int)local_84); pbVar6 = pbVar6 + 1) {
            if (bVar1 != *pbVar6) goto LAB_41e5671b;
          }
          param_3 = (int *)((int)local_84 - (int)param_3);
        }
        else if (param_1[0x1a] == 4) {
          bVar1 = *(byte *)((int)piVar5 + -1 + (int)local_84);
          if ((bVar1 == 0) || (local_84 < (int *)(uint)bVar1)) {
            FUN_4131bff0(s_StreamTransformationFilter__inva_421966f4);
            local_8 = 4;
            FUN_41e526c0(local_2c);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(local_54,&DAT_422369b0);
          }
          param_3 = (int *)((int)local_84 - (int)(uint)bVar1);
        }
        else {
          for (; ((int *)0x1 < param_3 && (*(char *)((int)piVar5 + -1 + (int)param_3) == '\0'));
              param_3 = (int *)((int)param_3 + -1)) {
          }
          param_3 = (int *)((int)param_3 - 1);
          if (*(char *)((int)piVar5 + (int)param_3) != -0x80) {
            FUN_4131bff0(s_StreamTransformationFilter__inva_421aa4f8);
            local_8 = 5;
            FUN_41e526c0(local_2c);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(local_7c,&DAT_422369b0);
          }
        }
        piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
      }
      else {
        if (param_2 != 0) {
          FUN_4200c9a0(local_80,param_2,param_3);
        }
        __s = (undefined1 *)((int)piVar5 + (int)param_3);
        __n = (int)local_84 - (int)param_3;
        if (param_1[0x1a] == 2) {
          __c = (uint)(byte)((char)local_84 - (char)param_3);
          __s_00 = __s;
LAB_41e5655e:
          _memset(__s_00,__c,__n);
        }
        else {
          __n = __n - 1;
          __c = 0;
          if (param_1[0x1a] != 4) {
            __s_00 = __s + 1;
            *__s = 0x80;
            goto LAB_41e5655e;
          }
          _memset(__s,0,__n);
          *(char *)((int)local_80 + -1 + (int)local_84) = (char)local_84 - (char)param_3;
        }
        piVar5 = local_80;
        param_3 = local_84;
        (**(code **)(*(int *)param_1[0x19] + 0x20))(local_80,local_80,local_84);
        piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
      }
      break;
    default:
      goto switchD_41e56362_default;
    }
  }
  else {
    local_88 = (int *)((uint)param_3 % (uint)param_1[0x1b]);
    piVar3 = (int *)param_1[0x1d];
    local_80 = (int *)(**(code **)(*param_1 + 0xa8))();
    local_84 = piVar3;
    if ((int *)param_1[0x16] < piVar3) {
      local_80 = (int *)(**(code **)(*local_80 + 0x88))(&DAT_424aa7a0,&local_84);
      if (local_84 < piVar3) {
        FUN_41e51350(piVar3);
        goto LAB_41e562cc;
      }
    }
    else {
LAB_41e562cc:
      local_80 = (int *)param_1[0x17];
    }
    iVar7 = (int)param_3 - (int)local_88;
    if (iVar7 != 0) {
      (**(code **)(*(int *)param_1[0x19] + 0x20))(local_80,param_2,iVar7);
      piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
      (**(code **)(*piVar3 + 0x18))(local_80,iVar7,0,1);
      param_2 = param_2 + iVar7;
    }
    piVar5 = local_80;
    if (local_88 == (int *)0x0) {
      param_3 = (int *)(**(code **)(*(int *)param_1[0x19] + 0x24))(local_80,param_1[0x1d],0,0);
      piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
    }
    else {
      param_3 = (int *)(**(code **)(*(int *)param_1[0x19] + 0x24))
                                 (local_80,param_1[0x1d],param_2,local_88);
      piVar3 = (int *)(**(code **)(*param_1 + 0xa8))();
    }
  }
  (**(code **)(*piVar3 + 0x18))(piVar5,param_3,0,1);
switchD_41e56362_default:
  *unaff_FS_OFFSET = local_10;
  return;
}
```

## constructBufferedFilter · 0x41e56df0

Ghidra L19992–20063

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 * __thiscall
FUN_41e56df0(undefined4 *param_1,int *param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  code *pcVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420583f2;
  local_10 = *unaff_FS_OFFSET;
  uVar2 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  local_14 = uVar2;
  FUN_41e527c0(0);
  param_1[4] = param_5;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = param_3;
  *param_1 = &PTR_LAB_42071244;
  param_1[1] = &PTR_LAB_420714d8;
  param_1[8] = 1;
  param_1[9] = param_4;
  *(undefined1 *)(param_1 + 10) = 0;
  param_1[0xc] = 0xffffffff;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  local_8._0_1_ = 1;
  local_8._1_3_ = 0;
  if (((param_1[7] != -1) && (param_1[8] != 0)) && (param_1[9] != -1)) {
    FUN_41e55b60(1,param_1[7]);
    *param_1 = &PTR_LAB_420717c4;
    param_1[1] = &PTR_LAB_42070d8c;
    param_1[0x13] = param_2;
    local_8._0_1_ = 4;
    local_8._1_3_ = 0;
    if (param_2 != (int *)0x0) {
      pcVar1 = *(code **)(*param_2 + 0xb0);
      puVar3 = (undefined4 *)__2_YAPAXI_Z(0x18,uVar2);
      local_8._0_1_ = 5;
      if (puVar3 == (undefined4 *)0x0) {
        puVar3 = (undefined4 *)0x0;
      }
      else {
        FUN_41e527c0(0);
        *puVar3 = &PTR_FUN_421026d8;
        puVar3[1] = &PTR_LAB_42102790;
        puVar3[4] = param_1;
        *(undefined1 *)(puVar3 + 5) = 0;
      }
      local_8 = CONCAT31(local_8._1_3_,4);
      (*pcVar1)(puVar3);
    }
    *unaff_FS_OFFSET = local_10;
    return param_1;
  }
  FUN_4131bff0(s_FilterWithBufferedInput__invalid_42191210);
  local_8 = CONCAT31(local_8._1_3_,2);
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```
