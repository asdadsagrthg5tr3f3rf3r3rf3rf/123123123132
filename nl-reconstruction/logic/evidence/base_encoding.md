# base_encoding

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## requireParameter · 0x41e68320

Ghidra L20865–20903

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e68320(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_9c [24];
  undefined1 local_84 [24];
  undefined1 local_6c [48];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058958;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar1 = (**(code **)(*param_1 + 4))(param_3,&PTR_PTR_422499e8,param_4,local_14);
  if (cVar1 != '\0') {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar2 = FUN_4131bff0(param_2);
  local_8 = 0;
  uVar2 = FUN_41472940(local_6c,uVar2,s___missing_required_parameter___421a5a9c);
  local_8._0_1_ = 1;
  uVar2 = FUN_41472940(local_84,uVar2,param_3);
  local_8._0_1_ = 2;
  uVar2 = FUN_41472940(local_9c,uVar2,&DAT_421a5ad8);
  local_8 = CONCAT31(local_8._1_3_,3);
  FUN_41e50c80(uVar2);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_421d25f0);
}
```

## configureBaseEncoder · 0x41e683f0

Ghidra L8732–8810

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e683f0(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  int iVar7;
  int iVar8;
  int *unaff_FS_OFFSET;
  byte local_9e;
  char local_9d;
  undefined1 local_9c [24];
  undefined1 local_84 [24];
  undefined1 local_6c [24];
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058a20;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar3 = (**(code **)(*param_2 + 4))
                    (s_EncodingLookupArray_42180cac,&PTR_PTR_424aefa0,param_1 + 0x1c,local_14);
  if (cVar3 == '\0') {
    uVar5 = FUN_4131bff0(s_BaseN_Encoder_42189f20);
    local_8 = 0;
    uVar5 = FUN_41472940(local_6c,uVar5,s___missing_required_parameter___421a5a9c);
    local_8._0_1_ = 1;
    uVar5 = FUN_41472940(local_84,uVar5,s_EncodingLookupArray_42180cac);
    local_8._0_1_ = 2;
    puVar6 = (undefined1 *)FUN_41472940(local_9c,uVar5,&DAT_421a5ad8);
    local_8 = CONCAT31(local_8._1_3_,3);
  }
  else {
    piVar1 = (int *)(param_1 + 0x24);
    FUN_41e68320(s_BaseN_Encoder_42189f20,s_Log2Base_421927a4,piVar1);
    if (*piVar1 - 1U < 7) {
      cVar3 = (**(code **)(*param_2 + 4))(s_PaddingByte_421919cc,&PTR_PTR_424af0bc,&local_9e);
      if ((cVar3 == '\0') ||
         ((cVar3 = (**(code **)(*param_2 + 4))(&DAT_42199084,&PTR_PTR_424aee18,&local_9d),
          cVar3 != '\0' && (local_9d == '\0')))) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)local_9e;
      }
      iVar2 = *piVar1;
      iVar7 = 8;
      *(uint *)(param_1 + 0x20) = uVar4;
      *(undefined4 *)(param_1 + 0x30) = 0;
      *(undefined4 *)(param_1 + 0x2c) = 0;
      iVar8 = (int)(8 % (longlong)iVar2);
      while (iVar8 != 0) {
        iVar7 = iVar7 + 8;
        iVar8 = iVar7 % iVar2;
      }
      *(int *)(param_1 + 0x28) = iVar7 / iVar2;
      FUN_41e51350(iVar7 / iVar2);
      *unaff_FS_OFFSET = local_10;
      return;
    }
    FUN_4131bff0(s_BaseN_Encoder__Log2Base_must_be_b_42191558);
    local_8 = 4;
    puVar6 = local_2c;
  }
  FUN_41e50c80(puVar6);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## configureBaseDecoder · 0x41e687a0

Ghidra L9289–9363

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e687a0(int param_1,int *param_2)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  int *unaff_FS_OFFSET;
  bool bVar7;
  undefined1 local_c4 [24];
  undefined1 local_ac [24];
  undefined1 local_94 [24];
  undefined1 local_7c [40];
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420589c6;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar2 = (**(code **)(*param_2 + 4))
                    (s_DecodingLookupArray_42180cc0,&PTR_PTR_42249a88,param_1 + 0x1c,local_14);
  if (cVar2 == '\0') {
    uVar5 = FUN_4131bff0(s_BaseN_Decoder_42189f30);
    local_8 = 0;
    uVar5 = FUN_41472940(local_94,uVar5,s___missing_required_parameter___421a5a9c);
    local_8._0_1_ = 1;
    uVar5 = FUN_41472940(local_ac,uVar5,s_DecodingLookupArray_42180cc0);
    local_8._0_1_ = 2;
    uVar5 = FUN_41472940(local_c4,uVar5,&DAT_421a5ad8);
    local_8 = CONCAT31(local_8._1_3_,3);
    FUN_41e50c80(uVar5);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421d25f0);
  }
  FUN_41e68320(s_BaseN_Decoder_42189f30,s_Log2Base_421927a4,(uint *)(param_1 + 0x20));
  uVar1 = *(uint *)(param_1 + 0x20);
  if (uVar1 - 1 < 7) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x28) = 0;
    uVar3 = uVar1 & 0x80000007;
    bVar7 = uVar3 == 0;
    uVar6 = uVar1;
    if ((int)uVar3 < 0) {
      bVar7 = (uVar3 - 1 | 0xfffffff8) == 0xffffffff;
    }
    while (!bVar7) {
      uVar6 = uVar6 + uVar1;
      uVar3 = uVar6 & 0x80000007;
      bVar7 = uVar3 == 0;
      if ((int)uVar3 < 0) {
        bVar7 = (uVar3 - 1 | 0xfffffff8) == 0xffffffff;
      }
    }
    iVar4 = (int)(uVar6 + ((int)uVar6 >> 0x1f & 7U)) >> 3;
    *(int *)(param_1 + 0x24) = iVar4;
    FUN_41e51350(iVar4);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_BaseN_Decoder__Log2Base_must_be_b_42191594);
  local_8 = 4;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_7c,&DAT_421d25f0);
}
```

## configureGrouping · 0x41e68ab0

Ghidra L12085–12253

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e68ab0(int param_1,int *param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int *unaff_FS_OFFSET;
  char local_d8 [4];
  undefined1 *local_d4;
  uint local_d0;
  uint local_c8;
  uint local_c4;
  undefined1 *local_c0;
  char local_bc [4];
  undefined1 *local_b8;
  uint local_b4;
  uint local_ac;
  uint local_a8;
  undefined1 *local_a4;
  undefined1 *local_a0;
  undefined1 local_9c [24];
  undefined1 local_84 [24];
  undefined1 local_6c [48];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058aa4;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar1 = (**(code **)(*param_2 + 4))(s_GroupSize_421912e4,&PTR_PTR_422499e8,&local_a0,local_14);
  local_ac = 0xffffffff;
  local_a8 = 0;
  local_a4 = (undefined1 *)0x0;
  puVar5 = (undefined1 *)0x0;
  if (cVar1 != '\0') {
    puVar5 = local_a0;
  }
  *(undefined1 **)(param_1 + 0x3c) = puVar5;
  local_b8 = (undefined1 *)0x0;
  local_b4 = 0;
  local_bc[0] = '\0';
  local_c8 = 0xffffffff;
  local_c4 = 0;
  local_c0 = (undefined1 *)0x0;
  local_d4 = (undefined1 *)0x0;
  local_d0 = 0;
  local_d8[0] = '\0';
  local_8._0_1_ = 3;
  local_8._1_3_ = 0;
  if (puVar5 == (undefined1 *)0x0) {
    (**(code **)(*param_2 + 4))(s_Separator_421887c8,&PTR_PTR_424aede8,local_bc);
  }
  else {
    cVar1 = (**(code **)(*param_2 + 4))(s_Separator_421887c8,&PTR_PTR_424aede8,local_bc);
    if (cVar1 == '\0') {
      uVar2 = FUN_4131bff0(s_Grouper_421897b4);
      local_8._0_1_ = 4;
      uVar2 = FUN_41472940(local_6c,uVar2,s___missing_required_parameter___421a5a9c);
      local_8._0_1_ = 5;
      uVar2 = FUN_41472940(local_84,uVar2,s_Separator_421887c8);
      local_8._0_1_ = 6;
      uVar2 = FUN_41472940(local_9c,uVar2,&DAT_421a5ad8);
      local_8 = CONCAT31(local_8._1_3_,7);
      FUN_41e50c80(uVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_3c,&DAT_421d25f0);
    }
  }
  (**(code **)(*param_2 + 4))(s_Terminator_421887d4,&PTR_PTR_424aede8,local_d8);
  local_a0 = local_b8;
  uVar4 = local_b4;
  if (local_bc[0] != '\0') {
    local_a0 = local_a4;
    uVar4 = local_a8;
  }
  puVar5 = *(undefined1 **)(param_1 + 0x28);
  if (*(uint *)(param_1 + 0x24) != uVar4) {
    if (puVar5 != (undefined1 *)0x0) {
      puVar6 = puVar5;
      for (iVar3 = *(int *)(param_1 + 0x24); iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = 0;
        puVar6 = puVar6 + 1;
      }
      thunk_FUN_4203168a(puVar5);
    }
    if (uVar4 == 0) {
      puVar5 = (undefined1 *)0x0;
    }
    else {
      puVar5 = (undefined1 *)FUN_41e5bb70(uVar4);
    }
  }
  *(undefined1 **)(param_1 + 0x28) = puVar5;
  *(uint *)(param_1 + 0x24) = uVar4;
  *(undefined4 *)(param_1 + 0x20) = 0xffffffff;
  if (((puVar5 != (undefined1 *)0x0) && (local_a0 != (undefined1 *)0x0)) && (uVar4 != 0)) {
    FUN_4200c9a0(puVar5,local_a0,uVar4);
  }
  local_a0 = local_d4;
  uVar4 = local_d0;
  if (local_d8[0] != '\0') {
    local_a0 = local_c0;
    uVar4 = local_c4;
  }
  *(undefined4 *)(param_1 + 0x20) = 0xffffffff;
  puVar5 = *(undefined1 **)(param_1 + 0x38);
  if (*(uint *)(param_1 + 0x34) != uVar4) {
    if (puVar5 != (undefined1 *)0x0) {
      puVar6 = puVar5;
      for (iVar3 = *(int *)(param_1 + 0x34); iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = 0;
        puVar6 = puVar6 + 1;
      }
      thunk_FUN_4203168a(puVar5);
    }
    if (uVar4 == 0) {
      puVar5 = (undefined1 *)0x0;
    }
    else {
      puVar5 = (undefined1 *)FUN_41e5bb70(uVar4);
    }
  }
  *(undefined1 **)(param_1 + 0x38) = puVar5;
  *(uint *)(param_1 + 0x34) = uVar4;
  *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
  if (((puVar5 != (undefined1 *)0x0) && (local_a0 != (undefined1 *)0x0)) && (uVar4 != 0)) {
    FUN_4200c9a0(puVar5,local_a0,uVar4);
  }
  *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x40) = 0;
  uVar4 = local_c4;
  if (local_c8 < local_c4) {
    uVar4 = local_c8;
  }
  local_8 = CONCAT31(local_8._1_3_,8);
  puVar5 = local_c0;
  if (local_c0 != (undefined1 *)0x0) {
    for (; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    thunk_FUN_4203168a(local_c0);
  }
  local_8 = 9;
  if (local_a4 != (undefined1 *)0x0) {
    uVar4 = local_a8;
    puVar5 = local_a4;
    if (local_ac < local_a8) {
      uVar4 = local_ac;
    }
    for (; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    thunk_FUN_4203168a(local_a4);
  }
  *unaff_FS_OFFSET = local_10;
  return;
}
```
