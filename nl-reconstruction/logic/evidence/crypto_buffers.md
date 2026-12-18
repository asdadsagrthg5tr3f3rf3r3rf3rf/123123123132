# crypto_buffers

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## bindStringSink · 0x41e51cc0

Ghidra L17846–17876

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e51cc0(int param_1,int *param_2)

{
  char cVar1;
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
  cVar1 = (**(code **)(*param_2 + 4))
                    (s_OutputStringPointer_421895f8,&PTR_PTR_424aeec0,param_1 + 0x10,local_14);
  if (cVar1 != '\0') {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_StringSink__OutputStringPointer_n_42198974);
  local_8 = 0;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## bindAlternateStringSink · 0x41e51f00

Ghidra L9468–9498

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e51f00(int param_1,int *param_2)

{
  char cVar1;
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
  cVar1 = (**(code **)(*param_2 + 4))
                    (s_OutputStringPointer_421895f8,&PTR_PTR_424aee88,param_1 + 0x10,local_14);
  if (cVar1 != '\0') {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_StringSink__OutputStringPointer_n_42198974);
  local_8 = 0;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## bindArraySink · 0x41e56fe0

Ghidra L18815–18850

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e56fe0(int param_1,int *param_2)

{
  char cVar1;
  int *unaff_FS_OFFSET;
  undefined4 local_5c;
  undefined4 local_58;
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
  local_5c = 0;
  local_58 = 0;
  cVar1 = (**(code **)(*param_2 + 4))(s_OutputBuffer_42189e98,&PTR_PTR_424af024,&local_5c,local_14);
  if (cVar1 != '\0') {
    *(undefined4 *)(param_1 + 0x10) = local_5c;
    *(undefined4 *)(param_1 + 0x14) = local_58;
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_4131bff0(s_ArraySink__missing_OutputBuffer_a_42183700);
  local_8 = 0;
  FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421d25f0);
}
```

## bindStringStore · 0x41e57200

Ghidra L12259–12326

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e57200(int param_1,int *param_2)

{
  char cVar1;
  undefined1 *puVar2;
  uint uVar3;
  int *unaff_FS_OFFSET;
  char local_70 [4];
  undefined1 *local_6c;
  uint local_68;
  uint local_60;
  uint local_5c;
  undefined1 *local_58;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_4205861d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  local_60 = 0xffffffff;
  local_5c = 0;
  local_58 = (undefined1 *)0x0;
  local_6c = (undefined1 *)0x0;
  local_68 = 0;
  local_70[0] = '\0';
  local_8 = 1;
  cVar1 = (**(code **)(*param_2 + 4))(s_InputBuffer_42189ea8,&PTR_PTR_424aede8,local_70,local_14);
  if (cVar1 == '\0') {
    FUN_4131bff0(s_StringStore__missing_InputBuffer_4218372c);
    local_8 = CONCAT31(local_8._1_3_,2);
    FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421d25f0);
  }
  puVar2 = local_6c;
  if (local_70[0] != '\0') {
    puVar2 = local_58;
  }
  *(undefined1 **)(param_1 + 0x18) = puVar2;
  uVar3 = local_68;
  if (local_70[0] != '\0') {
    uVar3 = local_5c;
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(uint *)(param_1 + 0x1c) = uVar3;
  local_8 = 3;
  if (local_58 != (undefined1 *)0x0) {
    uVar3 = local_5c;
    puVar2 = local_58;
    if (local_60 < local_5c) {
      uVar3 = local_60;
    }
    for (; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    thunk_FUN_4203168a(local_58);
  }
  *unaff_FS_OFFSET = local_10;
  return;
}
```

## resizeAndProcessBuffer · 0x41e57580

Ghidra L23495–23824

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_41e57580(int param_1,int param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  char cVar5;
  undefined1 *puVar6;
  uint uVar7;
  uint *puVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  undefined1 *puVar14;
  uint *puVar15;
  int *unaff_FS_OFFSET;
  uint *local_60;
  uint *local_5c;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_4205865d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  iVar10 = *(int *)(param_1 + 0x28);
  puVar6 = *(undefined1 **)(param_1 + 0x2c);
  if (iVar10 != 0x120c) {
    puVar14 = puVar6;
    if (puVar6 != (undefined1 *)0x0) {
      for (; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar14 = 0;
        puVar14 = puVar14 + 1;
      }
      thunk_FUN_4203168a(puVar6,local_14);
    }
    puVar6 = (undefined1 *)FUN_41e5bb70(0x120c);
  }
  *(undefined1 **)(param_1 + 0x2c) = puVar6;
  uVar7 = param_3 >> 2;
  *(undefined4 *)(param_1 + 0x28) = 0x120c;
  *(undefined4 *)(param_1 + 0x24) = 0;
  *(uint *)(param_1 + 0xc) = uVar7 + 6;
  iVar11 = *(int *)(param_1 + 0x18);
  iVar10 = (uVar7 + 6) * 4 + 4;
  puVar8 = *(uint **)(param_1 + 0x1c);
  if (iVar11 != iVar10) {
    puVar15 = puVar8;
    if (puVar8 != (uint *)0x0) {
      for (; iVar11 != 0; iVar11 = iVar11 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      FUN_41e5bb50(puVar8);
    }
    puVar8 = (uint *)FUN_41e51210(iVar10,0);
  }
  *(uint **)(param_1 + 0x1c) = puVar8;
  *(int *)(param_1 + 0x18) = iVar10;
  *(undefined4 *)(param_1 + 0x14) = 0x3fffffff;
  if (DAT_42527ec4 == '\0') {
    FUN_41eb9bf0();
  }
  if (DAT_42527eca != '\0') {
    if (DAT_42527ec4 == '\0') {
      FUN_41eb9bf0();
    }
    if (DAT_42527ec7 != '\0') {
      FUN_41ebb000(param_2,param_3,puVar8);
      cVar5 = (**(code **)(*(int *)(param_1 + 4) + 0x20))();
      if (cVar5 == '\0') {
        FUN_41ebb170(*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(param_1 + 0xc));
      }
      goto LAB_41e57ef9;
    }
  }
  uVar12 = param_3 & 0xfffffffc;
  if (param_3 != 0) {
    if (puVar8 == (uint *)0x0) {
      puVar9 = (undefined4 *)FUN_42026fb4();
      *puVar9 = 0x16;
    }
    else {
      if ((param_2 != 0) && (param_3 <= uVar12)) {
        FUN_4200c9a0(puVar8,param_2,param_3);
        goto LAB_41e57729;
      }
      _memset(puVar8,0,uVar12);
      if (param_2 == 0) {
        puVar9 = (undefined4 *)FUN_42026fb4();
        *puVar9 = 0x16;
      }
      else {
        if (param_3 <= uVar12) goto LAB_41e57729;
        puVar9 = (undefined4 *)FUN_42026fb4();
        *puVar9 = 0x22;
      }
    }
    FUN_42028cdf();
  }
LAB_41e57729:
  _memset((void *)(param_3 + (int)puVar8),0,uVar12 - param_3);
  if (0xfffffffc < param_3) {
    FUN_4131bff0(s_RoundUpToMultipleOf__integer_ove_421813a8);
    local_8 = 0;
    FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421d25f0);
  }
  FUN_41e59460(1,puVar8,puVar8,param_3 + 3 & 0xfffffffc);
  local_60 = &DAT_42113c44;
  uVar12 = puVar8[uVar7 - 1];
  uVar12 = CONCAT31(CONCAT21(CONCAT11((&DAT_42113a40)[uVar12 >> 0x10 & 0xff],
                                      (&DAT_42113a40)[uVar12 >> 8 & 0xff]),
                             (&DAT_42113a40)[uVar12 & 0xff]),(&DAT_42113a40)[uVar12 >> 0x18]) ^
           *puVar8 ^ _DAT_42113c40;
  puVar8[uVar7] = uVar12;
  uVar12 = puVar8[1] ^ uVar12;
  puVar8[uVar7 + 1] = uVar12;
  uVar12 = puVar8[2] ^ uVar12;
  puVar8[uVar7 + 2] = uVar12;
  puVar8[uVar7 + 3] = puVar8[3] ^ uVar12;
  local_5c = *(uint **)(param_1 + 0x1c);
  if (puVar8 + uVar7 + 4 != local_5c + *(int *)(param_1 + 0x18)) {
    do {
      if (param_3 == 0x18) {
        puVar8[10] = puVar8[9] ^ puVar8[4];
        puVar8[0xb] = puVar8[5] ^ puVar8[9] ^ puVar8[4];
      }
      else if (param_3 == 0x20) {
        uVar12 = puVar8[0xb];
        uVar13 = CONCAT31(CONCAT21(CONCAT11((&DAT_42113a40)[uVar12 >> 0x18],
                                            (&DAT_42113a40)[uVar12 >> 0x10 & 0xff]),
                                   (&DAT_42113a40)[uVar12 >> 8 & 0xff]),
                          (&DAT_42113a40)[uVar12 & 0xff]) ^ puVar8[4];
        uVar12 = puVar8[5] ^ uVar13;
        puVar8[0xc] = uVar13;
        uVar13 = puVar8[6] ^ uVar12;
        puVar8[0xd] = uVar12;
        puVar8[0xe] = uVar13;
        puVar8[0xf] = puVar8[7] ^ uVar13;
      }
      puVar8 = puVar8 + uVar7;
      uVar12 = puVar8[uVar7 - 1];
      uVar13 = *local_60;
      local_60 = local_60 + 1;
      uVar12 = CONCAT31(CONCAT21(CONCAT11((&DAT_42113a40)[uVar12 >> 0x10 & 0xff],
                                          (&DAT_42113a40)[uVar12 >> 8 & 0xff]),
                                 (&DAT_42113a40)[uVar12 & 0xff]),(&DAT_42113a40)[uVar12 >> 0x18]) ^
               uVar13 ^ *puVar8;
      puVar8[uVar7] = uVar12;
      uVar12 = puVar8[1] ^ uVar12;
      puVar8[uVar7 + 1] = uVar12;
      uVar12 = puVar8[2] ^ uVar12;
      puVar8[uVar7 + 2] = uVar12;
      puVar8[uVar7 + 3] = puVar8[3] ^ uVar12;
      local_5c = *(uint **)(param_1 + 0x1c);
    } while (puVar8 + uVar7 + 4 != local_5c + *(int *)(param_1 + 0x18));
  }
  cVar5 = (**(code **)(*(int *)(param_1 + 4) + 0x20))();
  if (cVar5 == '\0') {
    if (DAT_42527101 == '\0') {
      FUN_41e58050();
    }
    uVar12 = 4;
    local_60 = (uint *)0x4;
    iVar10 = *(int *)(param_1 + 0xc) * 4;
    uVar7 = iVar10 - 4;
    if (4 < uVar7) {
      puVar15 = local_5c + iVar10 + -2;
      puVar8 = local_5c + 6;
      do {
        uVar12 = puVar8[-2];
        uVar13 = *(uint *)((int)&DAT_42526900 +
                          (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x10 & 0xff] * 8 + 1);
        uVar2 = *(uint *)((int)&DAT_42526900 +
                         (uint)(byte)(&DAT_42113a40)[uVar12 >> 8 & 0xff] * 8 + 2);
        uVar3 = *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x18] * 8);
        uVar4 = puVar15[-2];
        uVar12 = *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar12 & 0xff] * 8 + 3);
        puVar8[-2] = *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x10 & 0xff] * 8 + 1) ^
                     *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 >> 8 & 0xff] * 8 + 2) ^
                     *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x18] * 8) ^
                     *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 & 0xff] * 8 + 3);
        puVar15[-2] = uVar13 ^ uVar2 ^ uVar3 ^ uVar12;
        uVar12 = puVar8[-1];
        uVar13 = *(uint *)((int)&DAT_42526900 +
                          (uint)(byte)(&DAT_42113a40)[uVar12 >> 8 & 0xff] * 8 + 2);
        uVar2 = *(uint *)((int)&DAT_42526900 +
                         (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x10 & 0xff] * 8 + 1);
        uVar3 = *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x18] * 8);
        uVar4 = puVar15[-1];
        uVar12 = *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar12 & 0xff] * 8 + 3);
        puVar8[-1] = *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 >> 8 & 0xff] * 8 + 2) ^
                     *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x10 & 0xff] * 8 + 1) ^
                     *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x18] * 8) ^
                     *(uint *)((int)&DAT_42526900 +
                              (uint)(byte)(&DAT_42113a40)[uVar4 & 0xff] * 8 + 3);
        puVar15[-1] = uVar13 ^ uVar2 ^ uVar3 ^ uVar12;
        uVar12 = *puVar8;
        uVar13 = *(uint *)((int)&DAT_42526900 +
                          (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x10 & 0xff] * 8 + 1);
        uVar2 = *(uint *)((int)&DAT_42526900 +
                         (uint)(byte)(&DAT_42113a40)[uVar12 >> 8 & 0xff] * 8 + 2);
        uVar3 = *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x18] * 8);
        uVar4 = *puVar15;
        uVar12 = *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar12 & 0xff] * 8 + 3);
        *puVar8 = *(uint *)((int)&DAT_42526900 +
                           (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x10 & 0xff] * 8 + 1) ^
                  *(uint *)((int)&DAT_42526900 +
                           (uint)(byte)(&DAT_42113a40)[uVar4 >> 8 & 0xff] * 8 + 2) ^
                  *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x18] * 8) ^
                  *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar4 & 0xff] * 8 + 3);
        *puVar15 = uVar13 ^ uVar2 ^ uVar3 ^ uVar12;
        uVar12 = puVar8[1];
        uVar13 = *(uint *)((int)&DAT_42526900 +
                          (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x10 & 0xff] * 8 + 1);
        uVar2 = *(uint *)((int)&DAT_42526900 +
                         (uint)(byte)(&DAT_42113a40)[uVar12 >> 8 & 0xff] * 8 + 2);
        uVar3 = *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar12 >> 0x18] * 8);
        uVar4 = puVar15[1];
        uVar12 = *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar12 & 0xff] * 8 + 3);
        puVar8[1] = *(uint *)((int)&DAT_42526900 +
                             (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x10 & 0xff] * 8 + 1) ^
                    *(uint *)((int)&DAT_42526900 +
                             (uint)(byte)(&DAT_42113a40)[uVar4 >> 8 & 0xff] * 8 + 2) ^
                    *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar4 >> 0x18] * 8) ^
                    *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar4 & 0xff] * 8 + 3
                             );
        puVar8 = puVar8 + 4;
        puVar15[1] = uVar13 ^ uVar2 ^ uVar3 ^ uVar12;
        uVar12 = (int)local_60 + 4;
        uVar7 = uVar7 - 4;
        puVar15 = puVar15 + -4;
        local_60 = (uint *)uVar12;
      } while (uVar12 < uVar7);
    }
    uVar7 = local_5c[uVar12];
    uVar13 = local_5c[uVar12 + 1];
    local_5c[uVar12] =
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 0x10 & 0xff] * 8 + 1) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 8 & 0xff] * 8 + 2) ^
         *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 0x18] * 8) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 & 0xff] * 8 + 3);
    uVar7 = local_5c[uVar12 + 2];
    local_5c[uVar12 + 1] =
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 8 & 0xff] * 8 + 2) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 0x10 & 0xff] * 8 + 1)
         ^ *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 0x18] * 8) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 & 0xff] * 8 + 3);
    uVar13 = local_5c[uVar12 + 3];
    local_5c[uVar12 + 2] =
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 0x10 & 0xff] * 8 + 1) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 8 & 0xff] * 8 + 2) ^
         *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar7 >> 0x18] * 8) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar7 & 0xff] * 8 + 3);
    local_5c[uVar12 + 3] =
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 0x10 & 0xff] * 8 + 1)
         ^ *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 8 & 0xff] * 8 + 2) ^
         *(uint *)(&DAT_42526904 + (uint)(byte)(&DAT_42113a40)[uVar13 >> 0x18] * 8) ^
         *(uint *)((int)&DAT_42526900 + (uint)(byte)(&DAT_42113a40)[uVar13 & 0xff] * 8 + 3);
    uVar7 = *local_5c;
    uVar12 = local_5c[*(int *)(param_1 + 0xc) * 4];
    *local_5c = uVar12 >> 0x18 | (uVar12 & 0xff0000) >> 8 | (uVar12 & 0xff00) << 8 | uVar12 << 0x18;
    local_5c[*(int *)(param_1 + 0xc) * 4] =
         uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8 | uVar7 << 0x18;
    uVar7 = local_5c[1];
    uVar12 = local_5c[*(int *)(param_1 + 0xc) * 4 + 1];
    local_5c[1] = uVar12 >> 0x18 | (uVar12 & 0xff0000) >> 8 | (uVar12 & 0xff00) << 8 |
                  uVar12 << 0x18;
    local_5c[*(int *)(param_1 + 0xc) * 4 + 1] =
         uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8 | uVar7 << 0x18;
    uVar7 = local_5c[2];
    uVar12 = local_5c[*(int *)(param_1 + 0xc) * 4 + 2];
    local_5c[2] = uVar12 >> 0x18 | (uVar12 & 0xff0000) >> 8 | (uVar12 & 0xff00) << 8 |
                  uVar12 << 0x18;
    local_5c[*(int *)(param_1 + 0xc) * 4 + 2] =
         uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8 | uVar7 << 0x18;
    uVar7 = local_5c[3];
    uVar12 = local_5c[*(int *)(param_1 + 0xc) * 4 + 3];
    local_5c[3] = uVar12 >> 0x18 | (uVar12 & 0xff0000) >> 8 | (uVar12 & 0xff00) << 8 |
                  uVar12 << 0x18;
    local_5c[*(int *)(param_1 + 0xc) * 4 + 3] =
         uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8 | uVar7 << 0x18;
  }
  else {
    if (DAT_42527100 == '\0') {
      iVar10 = 0;
      do {
        bVar1 = (&DAT_42113a40)[iVar10];
        uVar7 = (uint)bVar1;
        uVar12 = uVar7 << 0x19 ^ (uint)(bVar1 >> 7) * 0x1b000000 | (uint)CONCAT11(bVar1,bVar1) << 8;
        (&DAT_425260f0)[iVar10 * 2] = uVar12;
        (&DAT_425260f4)[iVar10 * 2] = uVar7 * 2 ^ (uint)(bVar1 >> 7) * 0x11b ^ uVar7 | uVar12;
        iVar10 = iVar10 + 1;
      } while (iVar10 < 0x100);
      _DAT_425268f8 = 0;
      _DAT_425268f0 = 0;
      DAT_42527100 = '\x01';
    }
    FUN_41e59460(1,local_5c,local_5c,0x10);
    FUN_41e59460(1,local_5c + *(int *)(param_1 + 0xc) * 4,local_5c + *(int *)(param_1 + 0xc) * 4,
                 0x10);
  }
  if (DAT_42527ec4 == '\0') {
    FUN_41eb9bf0();
  }
  if (DAT_42527eca != '\0') {
    FUN_41e59460(1,local_5c + 4,local_5c + 4,*(int *)(param_1 + 0xc) * 0x10 + -0x10);
  }
LAB_41e57ef9:
  *unaff_FS_OFFSET = local_10;
  return;
}
```

## accumulateBlockBytes · 0x41e678c0

Ghidra L15245–15337

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e678c0(int *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  int *unaff_FS_OFFSET;
  uint local_64;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_4205882d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (param_3 == 0) goto LAB_41e679af;
  uVar1 = param_1[1];
  uVar4 = param_1[2];
  param_1[1] = uVar1 + param_3;
  uVar3 = uVar4;
  if (uVar1 + param_3 < uVar1) {
    uVar3 = uVar4 + 1;
  }
  param_1[2] = uVar3;
  if (uVar3 < uVar4) {
    uVar5 = (**(code **)(*param_1 + 8))(local_54,local_14);
    local_8 = 0;
    FUN_41e67730(uVar5);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_3c,&DAT_422372a0);
  }
  uVar3 = (**(code **)(*param_1 + 0x24))();
  uVar1 = uVar1 & -(uint)(1 < uVar3) & uVar3 - 1;
  uVar4 = (**(code **)(*param_1 + 0x5c))();
  if (uVar1 == 0) {
LAB_41e679d0:
    local_64 = param_3;
    if (uVar3 <= param_3) {
      if (param_2 == uVar4) {
        iVar2 = *param_1;
        uVar5 = (**(code **)(iVar2 + 0x24))();
        (**(code **)(iVar2 + 0x58))(uVar4,uVar5);
        goto LAB_41e679af;
      }
      if ((param_2 & 3) == 0) {
        local_64 = (**(code **)(*param_1 + 0x58))(param_2,param_3);
        param_2 = param_2 + (param_3 - local_64);
      }
      else {
        do {
          if (param_2 != 0) {
            FUN_4200c9a0(uVar4,param_2,uVar3);
          }
          iVar2 = *param_1;
          uVar5 = (**(code **)(iVar2 + 0x24))();
          (**(code **)(iVar2 + 0x58))(uVar4,uVar5);
          param_2 = param_2 + uVar3;
          local_64 = local_64 - uVar3;
        } while (uVar3 <= local_64);
      }
    }
    if ((param_2 == 0) || (uVar4 == param_2)) goto LAB_41e679af;
  }
  else {
    if (uVar3 <= param_3 + uVar1) {
      if (param_2 != 0) {
        FUN_4200c9a0(uVar4 + uVar1,param_2,uVar3 - uVar1);
      }
      iVar2 = *param_1;
      uVar5 = (**(code **)(iVar2 + 0x24))();
      (**(code **)(iVar2 + 0x58))(uVar4,uVar5);
      param_2 = param_2 + (uVar3 - uVar1);
      param_3 = param_3 + (uVar1 - uVar3);
      goto LAB_41e679d0;
    }
    if (param_2 == 0) goto LAB_41e679af;
    uVar4 = uVar1 + uVar4;
    local_64 = param_3;
  }
  FUN_4200c9a0(uVar4,param_2,local_64);
LAB_41e679af:
  *unaff_FS_OFFSET = local_10;
  return;
}
```
