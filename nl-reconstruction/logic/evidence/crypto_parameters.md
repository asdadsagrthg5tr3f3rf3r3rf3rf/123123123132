# crypto_parameters

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## checkFeedbackSize · 0x4158e900

Ghidra L15213–15239

```cpp
void __thiscall FUN_4158e900(int param_1,int param_2)

{
  int *unaff_FS_OFFSET;
  undefined **local_60 [10];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_60;
  local_14 = 0xffffffff;
  local_18 = &LAB_41590200;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if ((param_2 != 0) && (*(int *)(param_1 + 0x14) != param_2)) {
    FUN_4131bff0(s_CipherModeBase__feedback_size_ca_42179b15);
    local_14 = 0;
    FUN_413cf330(1,local_38);
    local_60[0] = &PTR_LAB_4209e6f0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_60,&DAT_421d25f0);
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## checkParameterType · 0x41e50eb0

Ghidra L17065–17094

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_41e50eb0(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_5c [48];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057d9d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  iVar1 = ___std_type_info_compare(param_2 + 4,param_3 + 4,local_14);
  if (iVar1 == 0) {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(param_1);
  local_8 = 0;
  FUN_4154a810(local_2c,param_2,param_3);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_5c,&DAT_421d083c);
}
```

## checkWordCount · 0x41e51160

Ghidra L15614–15641

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_41e51160(uint param_1)

{
  int *unaff_FS_OFFSET;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057cad;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (param_1 < 0x40000000) {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_AllocatorBase__requested_size_wo_4218136c);
  local_8 = 0;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## checkAlgorithmAvailability · 0x41e527c0

Ghidra L17348–17397

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall FUN_41e527c0(undefined4 param_1,char param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_7c [40];
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057e25;
  local_10 = *unaff_FS_OFFSET;
  uVar2 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (param_2 != '\0') {
    local_14 = uVar2;
    cVar1 = FUN_41eaceb0(uVar2);
    if (cVar1 != '\0') {
      iVar3 = FUN_41eb9b10();
      if (iVar3 == 0) {
        cVar1 = FUN_41eaceb0(uVar2);
        if (cVar1 == '\0') {
          FUN_4131bff0(s_Cryptographic_algorithms_are_dis_421ab620);
          local_8 = 0;
          FUN_41e52050(local_2c);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_54,&DAT_4223668c);
        }
      }
      iVar3 = FUN_41eb9b10();
      if (iVar3 == 1) {
        FUN_4131bff0(s_Cryptographic_algorithms_are_dis_421ab678);
        local_8 = 1;
        FUN_41e52050(local_2c);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_7c,&DAT_4223668c);
      }
    }
  }
  *unaff_FS_OFFSET = local_10;
  return param_1;
}
```

## setKeyIfValid · 0x41e528a0

Ghidra L8964–8997

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e528a0(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_4205803d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  cVar1 = (**(code **)(*param_1 + 0x14))(param_3,local_14);
  if (cVar1 != '\0') {
    (**(code **)(*param_1 + 0x38))(param_2,param_3,param_4);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x34))();
  uVar3 = (**(code **)(*piVar2 + 8))(local_54);
  local_8 = 0;
  FUN_41e54100(uVar3,param_3);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_42236930);
}
```

## checkNullIv · 0x41e52a40

Ghidra L19949–19986

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e52a40(int *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_6c [24];
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420580c5;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (param_2 == 0) {
    iVar1 = (**(code **)(*param_1 + 0x1c))(local_14);
    if (iVar1 == 2) {
      piVar2 = (int *)(**(code **)(*param_1 + 0x34))();
      uVar3 = (**(code **)(*piVar2 + 8))(local_54);
      local_8 = 0;
      uVar3 = FUN_41472940(local_6c,uVar3,s___this_object_cannot_use_a_null_I_4219b3e4);
      local_8 = CONCAT31(local_8._1_3_,1);
      FUN_41e50c80(uVar3);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_3c,&DAT_421d25f0);
    }
  }
  *unaff_FS_OFFSET = local_10;
  return;
}
```

## resolveIvLength · 0x41e52ae0

Ghidra L9065–9153

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

uint __thiscall FUN_41e52ae0(int *param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  int *unaff_FS_OFFSET;
  undefined1 local_1b4 [24];
  undefined1 local_19c [24];
  undefined1 local_184 [24];
  undefined1 local_16c [24];
  undefined1 local_154 [24];
  undefined1 local_13c [24];
  undefined1 local_124 [24];
  undefined1 local_10c [24];
  undefined1 local_f4 [24];
  undefined1 local_dc [24];
  undefined1 local_c4 [24];
  undefined1 local_ac [24];
  undefined1 local_94 [24];
  undefined1 local_7c [24];
  undefined1 local_64 [40];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_4205818c;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if ((int)param_2 < 0) {
    param_2 = (**(code **)(*param_1 + 0x20))();
  }
  else {
    uVar1 = (**(code **)(*param_1 + 0x24))(local_14);
    if (param_2 < uVar1) {
      uVar2 = (**(code **)(*param_1 + 0x24))(10);
      uVar2 = FUN_41e543a0(local_7c,uVar2);
      local_8 = 0;
      uVar3 = FUN_41e545e0(local_94,param_2,10);
      local_8._0_1_ = 1;
      piVar4 = (int *)(**(code **)(*param_1 + 0x34))();
      uVar5 = (**(code **)(*piVar4 + 8))(local_ac);
      local_8._0_1_ = 2;
      uVar5 = FUN_41472940(local_c4,uVar5,s___IV_length_421a656c);
      local_8._0_1_ = 3;
      uVar3 = FUN_41e54080(local_dc,uVar5,uVar3);
      local_8._0_1_ = 4;
      uVar3 = FUN_41472940(local_f4,uVar3,s_is_less_than_the_minimum_of_421a65a0);
      local_8._0_1_ = 5;
      uVar2 = FUN_41e54080(local_10c,uVar3,uVar2);
      local_8 = CONCAT31(local_8._1_3_,6);
      FUN_41e50c80(uVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_3c,&DAT_421d25f0);
    }
    uVar1 = (**(code **)(*param_1 + 0x28))();
    if (uVar1 < param_2) {
      uVar2 = (**(code **)(*param_1 + 0x28))(10);
      uVar2 = FUN_41e543a0(local_124,uVar2);
      local_8 = 7;
      uVar3 = FUN_41e545e0(local_13c,param_2,10);
      local_8._0_1_ = 8;
      piVar4 = (int *)(**(code **)(*param_1 + 0x34))();
      uVar5 = (**(code **)(*piVar4 + 8))(local_154);
      local_8._0_1_ = 9;
      uVar5 = FUN_41472940(local_16c,uVar5,s___IV_length_421a656c);
      local_8._0_1_ = 10;
      uVar3 = FUN_41e54080(local_184,uVar5,uVar3);
      local_8._0_1_ = 0xb;
      uVar3 = FUN_41472940(local_19c,uVar3,s_exceeds_the_maximum_of_421a6584);
      local_8._0_1_ = 0xc;
      uVar2 = FUN_41e54080(local_1b4,uVar3,uVar2);
      local_8 = CONCAT31(local_8._1_3_,0xd);
      FUN_41e50c80(uVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_64,&DAT_421d25f0);
    }
  }
  *unaff_FS_OFFSET = local_10;
  return param_2;
}
```

## readIvOption · 0x41e52cd0

Ghidra L22285–22406

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 * __thiscall FUN_41e52cd0(int *param_1,int *param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined1 *puVar7;
  int *unaff_FS_OFFSET;
  uint uStack_fc;
  char local_e0 [4];
  undefined1 *local_dc;
  uint local_d8;
  uint local_d0;
  uint local_cc;
  undefined1 *local_c8;
  undefined1 *local_c4;
  undefined1 local_c0 [40];
  undefined1 local_98 [40];
  undefined1 local_70 [40];
  undefined1 local_48 [24];
  undefined1 local_30 [24];
  uint local_18;
  undefined1 *local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_42057fbb;
  local_10 = *unaff_FS_OFFSET;
  uStack_fc = DAT_42262700 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_fc;
  *unaff_FS_OFFSET = (int)&local_10;
  local_d0 = 0xffffffff;
  local_cc = 0;
  local_c8 = (undefined1 *)0x0;
  local_dc = (undefined1 *)0x0;
  local_d8 = 0;
  local_e0[0] = '\0';
  local_c4 = (undefined1 *)0x0;
  local_8 = 2;
  local_18 = uStack_fc;
  cVar2 = (**(code **)(*param_2 + 4))
                    (s___this_object_cannot_use_a_null_I_4219b3e4 + 0x20,&PTR_PTR_424aede8,local_e0)
  ;
  local_8 = 1;
  if (cVar2 == '\0') {
    cVar2 = (**(code **)(*param_2 + 4))
                      (s___this_object_cannot_use_a_null_I_4219b3e4 + 0x20,&PTR_PTR_424aefa0,
                       &local_c4);
    if (cVar2 == '\0') {
      iVar3 = (**(code **)(*param_1 + 0x1c))();
      if (iVar3 < 4) {
        piVar6 = (int *)(**(code **)(*param_1 + 0x34))();
        uVar5 = (**(code **)(*piVar6 + 8))(local_48);
        local_8._0_1_ = 8;
        uVar5 = FUN_41472940(local_30,uVar5,s___this_object_requires_an_IV_4219b3c4);
        local_8 = CONCAT31(local_8._1_3_,9);
        FUN_41e50c80(uVar5);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_c0,&DAT_421d25f0);
      }
      uVar5 = 0;
    }
    else {
      if ((local_c4 == (undefined1 *)0x0) && (iVar3 = (**(code **)(*param_1 + 0x1c))(), iVar3 == 2))
      {
        piVar6 = (int *)(**(code **)(*param_1 + 0x34))();
        uVar5 = (**(code **)(*piVar6 + 8))(local_48);
        local_8._0_1_ = 6;
        uVar5 = FUN_41472940(local_30,uVar5,s___this_object_cannot_use_a_null_I_4219b3e4);
        local_8 = CONCAT31(local_8._1_3_,7);
        FUN_41e50c80(uVar5);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_98,&DAT_421d25f0);
      }
      uVar5 = (**(code **)(*param_1 + 0x20))();
    }
  }
  else {
    local_c4 = local_c8;
    if (local_e0[0] == '\0') {
      local_c4 = local_dc;
    }
    if ((local_c4 == (undefined1 *)0x0) && (iVar3 = (**(code **)(*param_1 + 0x1c))(), iVar3 == 2)) {
      piVar6 = (int *)(**(code **)(*param_1 + 0x34))();
      uVar5 = (**(code **)(*piVar6 + 8))(local_30);
      local_8._0_1_ = 4;
      uVar5 = FUN_41472940(local_48,uVar5,s___this_object_cannot_use_a_null_I_4219b3e4);
      local_8 = CONCAT31(local_8._1_3_,5);
      FUN_41e50c80(uVar5);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_70,&DAT_421d25f0);
    }
    uVar4 = local_d8;
    if (local_e0[0] != '\0') {
      uVar4 = local_cc;
    }
    uVar5 = FUN_41e52ae0(uVar4);
  }
  puVar1 = local_c4;
  *param_3 = uVar5;
  local_8 = 10;
  if (local_c8 != (undefined1 *)0x0) {
    uVar4 = local_cc;
    puVar7 = local_c8;
    if (local_d0 < local_cc) {
      uVar4 = local_d0;
    }
    for (; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    thunk_FUN_4203168a(local_c8);
  }
  *unaff_FS_OFFSET = local_10;
  return puVar1;
}
```

## transformWithOptionalSpecialBlock · 0x41e53090

Ghidra L9832–9874

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int __thiscall
FUN_41e53090(int *param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  bool bVar3;
  undefined1 local_6c [24];
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058005;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  iVar1 = (**(code **)(*param_1 + 0x10))(local_14);
  if (param_5 == iVar1) {
    (**(code **)(*param_1 + 0x20))(param_2,param_4,param_5);
  }
  else {
    bVar3 = param_5 != 0;
    param_5 = param_3;
    if (bVar3) {
      uVar2 = (**(code **)(*param_1 + 8))(local_54);
      local_8 = 0;
      uVar2 = FUN_41472940(local_6c,uVar2,s___this_object_doesn_t_support_a_s_4218ec28);
      local_8 = CONCAT31(local_8._1_3_,1);
      FUN_41e50e30(uVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_3c,&DAT_421c641c);
    }
  }
  *unaff_FS_OFFSET = local_10;
  return param_5;
}
```

## compareTruncatedDigest · 0x41e53150

Ghidra L9211–9283

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 __thiscall FUN_41e53150(int *param_1,undefined4 param_2,uint param_3)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int *unaff_FS_OFFSET;
  undefined1 local_cc [24];
  undefined1 local_b4 [24];
  undefined1 local_9c [24];
  undefined1 local_84 [24];
  undefined1 local_6c [24];
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42058279;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  uVar2 = (**(code **)(*param_1 + 0x20))(local_14);
  if (uVar2 < param_3) {
    uVar3 = FUN_41e543a0(local_54,param_3,10);
    local_8 = 0;
    uVar4 = (**(code **)(*param_1 + 0x20))(10);
    uVar4 = FUN_41e543a0(local_6c,uVar4);
    local_8._0_1_ = 1;
    uVar4 = FUN_41dda5e0(local_84,s_HashTransformation__can_t_trunca_421a6700,uVar4);
    local_8._0_1_ = 2;
    uVar4 = FUN_41472940(local_9c,uVar4,s_byte_digest_to_421a6484);
    local_8._0_1_ = 3;
    uVar3 = FUN_41e54080(local_b4,uVar4,uVar3);
    local_8._0_1_ = 4;
    uVar3 = FUN_41472940(local_cc,uVar3,s_bytes_42186d3c);
    local_8 = CONCAT31(local_8._1_3_,5);
    FUN_41e50c80(uVar3);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_3c,&DAT_421d25f0);
  }
  uVar2 = 1;
  if (param_3 != 0) {
    uVar2 = param_3;
  }
  if (uVar2 == 0) {
    puVar5 = (undefined1 *)0x0;
  }
  else {
    puVar5 = (undefined1 *)FUN_41e5bb70(uVar2);
  }
  local_8 = 6;
  (**(code **)(*param_1 + 0x3c))(puVar5,param_3);
  uVar1 = FUN_41e696a0(puVar5,param_2,param_3);
  local_8 = 7;
  puVar6 = puVar5;
  if (puVar5 != (undefined1 *)0x0) {
    for (; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    thunk_FUN_4203168a(puVar5);
  }
  *unaff_FS_OFFSET = local_10;
  return uVar1;
}
```

## validateDigestLength · 0x41e532e0

Ghidra L22571–22618

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e532e0(int *param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_cc [24];
  undefined1 local_b4 [24];
  undefined1 local_9c [24];
  undefined1 local_84 [24];
  undefined1 local_6c [24];
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420581fe;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  uVar1 = (**(code **)(*param_1 + 0x20))(local_14);
  if (param_2 <= uVar1) {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar2 = FUN_41e543a0(local_54,param_2,10);
  local_8 = 0;
  uVar3 = (**(code **)(*param_1 + 0x20))(10);
  uVar3 = FUN_41e543a0(local_6c,uVar3);
  local_8._0_1_ = 1;
  uVar3 = FUN_41dda5e0(local_84,s_HashTransformation__can_t_trunca_421a6700,uVar3);
  local_8._0_1_ = 2;
  uVar3 = FUN_41472940(local_9c,uVar3,s_byte_digest_to_421a6484);
  local_8._0_1_ = 3;
  uVar2 = FUN_41e54080(local_b4,uVar3,uVar2);
  local_8._0_1_ = 4;
  uVar2 = FUN_41472940(local_cc,uVar2,s_bytes_42186d3c);
  local_8 = CONCAT31(local_8._1_3_,5);
  FUN_41e50c80(uVar2);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_421d25f0);
}
```
