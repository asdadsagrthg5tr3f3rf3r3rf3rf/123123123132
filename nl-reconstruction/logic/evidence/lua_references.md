# lua_references

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## checkCallbackAndResolve · 0x41a3e750

Ghidra L14979–15164

```cpp
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_41a3e750(undefined4 param_1,int param_2,int param_3,char param_4,undefined4 param_5,
                 int param_6,int param_7)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int *unaff_FS_OFFSET;
  undefined ***local_b0;
  undefined4 local_ac;
  char *local_a4;
  undefined **local_a0;
  int iStack_9c;
  int iStack_98;
  int iStack_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int *local_6c;
  uint local_68;
  uint local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_b0;
  local_18 = 0xffffffff;
  local_1c = &LAB_41a6e120;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  iVar2 = FUN_414655b0(param_7);
  if (iVar2 != 6) {
    iStack_9c = -0x3696f878;
    local_a0 = (undefined **)0x7627aaab;
    iStack_94 = -0x300ca363;
    iStack_98 = 0x3f1686d0;
    uStack_8c = 0x3192f3e6;
    local_90 = 0xfc3c677d;
    uStack_84 = 0x84f496b;
    uStack_88 = 0x2625560a;
    uStack_7c = 0xf233d1dc;
    local_80 = 0x489b86cf;
    uStack_74 = 0x9cf19bc1;
    uStack_78 = 0xf89b0064;
    local_b0 = &local_a0;
    local_ac = 0;
    local_60 = 0x20646162;
    uStack_5c = 0x75677261;
    uStack_58 = 0x746e656d;
    uStack_54 = 0x20312320;
    local_50 = 0x6e756628;
    uStack_4c = 0x6f697463;
    uStack_48 = 0x7865206e;
    uStack_44 = 0x74636570;
    local_40 = 0x296465;
    uStack_3c = 0;
    uStack_38 = 0;
    uStack_34 = 0;
    local_18 = 0;
    FUN_41b62510(&local_60);
  }
  local_18 = 0;
  if (param_4 == '\0') {
    iStack_98 = 0;
    iStack_9c = 0;
    local_a0 = &PTR_LAB_4206d2f8;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_a0,&DAT_421c9fc8);
  }
  FUN_41b57450(&param_2);
  uVar6 = *(uint *)(local_a4 + 0x10);
  if (0xf < *(uint *)(local_a4 + 0x14)) {
    local_a4 = *(char **)local_a4;
  }
  if (uVar6 == 0) {
    uVar3 = 0x1505;
  }
  else {
    if (uVar6 < 8) {
      uVar3 = 0x1505;
    }
    else {
      uVar4 = uVar6 & 0xfffffff8;
      uVar3 = 0x1505;
      do {
        uVar3 = (int)local_a4[7] +
                ((int)local_a4[6] +
                ((int)local_a4[5] +
                ((int)local_a4[4] +
                ((int)local_a4[3] +
                ((int)local_a4[2] +
                ((int)local_a4[1] + ((int)*local_a4 + uVar3 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21)
                * 0x21) * 0x21) * 0x21;
        local_a4 = local_a4 + 8;
        uVar4 = uVar4 - 8;
      } while (uVar4 != 0);
    }
    if ((uVar6 & 7) != 0) {
      uVar4 = 0;
      do {
        uVar3 = (int)local_a4[uVar4] + uVar3 * 0x21;
        uVar4 = uVar4 + 1;
      } while ((uVar6 & 7) != uVar4);
    }
  }
  local_a4 = (char *)(uVar3 & 0xff);
  uVar4 = uVar3 >> 8 & 0xff;
  uVar5 = uVar3 >> 0x10 & 0xff;
  local_68 = (((((uint)local_a4 ^ 0x811c9dc5) * 0x1000193 ^ uVar4) * 0x1000193 ^ uVar5) * 0x1000193
             ^ uVar3 >> 0x18) * 0x1000193 & DAT_42500870;
  local_6c = DAT_42500864;
  uVar6 = DAT_42500864[local_68 * 2 + 1];
  local_64 = DAT_4250085c;
  if (uVar6 != DAT_4250085c) {
    iVar2 = (uVar4 << 8 | uVar5 << 0x10 | uVar3 & 0xff000000) + (int)local_a4;
    if (iVar2 != *(int *)(uVar6 + 8)) {
      do {
        if (uVar6 == DAT_42500864[local_68 * 2]) goto LAB_41a3eb7a;
        uVar6 = *(uint *)(uVar6 + 4);
      } while (iVar2 != *(int *)(uVar6 + 8));
    }
    if ((uVar6 != DAT_4250085c) && (*(int *)(uVar6 + 0x10) != *(int *)(uVar6 + 0xc))) {
      local_6c = (int *)(uVar6 + 0xc);
      local_18 = 1;
      uVar3 = 0;
      uVar4 = 0;
      local_68 = uVar6;
      do {
        local_a4 = (char *)uVar3;
        local_64 = uVar4;
        FUN_4193e160(&param_6);
        cVar1 = FUN_41987150(&local_a0);
        if ((iStack_94 != 0) && (iStack_98 != -2)) {
          FUN_41dbd620(iStack_94,0xffffd8f0,iStack_98);
        }
        if ((iStack_9c != 0) && (local_a0 != (undefined **)0xfffffffe)) {
          FUN_41dbd620(iStack_9c,0xffffd8f0,local_a0);
        }
        if (cVar1 != '\0') {
          FUN_419e7400(&local_a0,(int)local_a4 + *local_6c);
          break;
        }
        uVar4 = local_64 + 1;
        uVar3 = (int)local_a4 + 0x14;
      } while (uVar4 < (uint)((*(int *)(local_68 + 0x10) - *(int *)(local_68 + 0xc) >> 2) *
                             -0x33333333));
    }
  }
LAB_41a3eb7a:
  if (param_4 != '\0') {
    if ((param_3 != 0) && (param_2 != -2)) {
      FUN_41dbd620(param_3,0xffffd8f0,param_2);
    }
    param_4 = '\0';
  }
  if ((param_7 != 0) && (param_6 != -2)) {
    FUN_41dbd620(param_7,0xffffd8f0,param_6);
  }
  *unaff_FS_OFFSET = local_20;
  return;
}
```

## checkCallbackAndCopy · 0x41a5d960

Ghidra L9900–10055

```cpp
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_41a5d960(undefined4 param_1,int param_2,int param_3,char param_4,undefined4 param_5,
                 int param_6,int param_7)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  char *pcVar4;
  undefined **ppuVar5;
  int *unaff_FS_OFFSET;
  undefined ***local_b0;
  undefined4 local_ac;
  undefined **local_a4;
  undefined **local_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int local_64;
  int local_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_b0;
  local_18 = 0xffffffff;
  local_1c = &LAB_41a718d0;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  iVar1 = FUN_414655b0(param_7);
  if (iVar1 != 6) {
    uStack_9c = 0xc9690788;
    local_a0 = (undefined **)0x7627aaab;
    uStack_94 = 0xcff35c9d;
    uStack_98 = 0x3f1686d0;
    uStack_8c = 0x3192f3e6;
    local_90 = 0xfc3c677d;
    uStack_84 = 0x84f496b;
    uStack_88 = 0x2625560a;
    uStack_7c = 0xf233d1dc;
    local_80 = 0x489b86cf;
    uStack_74 = 0x9cf19bc1;
    uStack_78 = 0xf89b0064;
    local_b0 = &local_a0;
    local_ac = 0;
    local_60 = 0x20646162;
    uStack_5c = 0x75677261;
    uStack_58 = 0x746e656d;
    uStack_54 = 0x20312320;
    local_50 = 0x6e756628;
    uStack_4c = 0x6f697463;
    uStack_48 = 0x7865206e;
    uStack_44 = 0x74636570;
    local_40 = 0x296465;
    uStack_3c = 0;
    uStack_38 = 0;
    uStack_34 = 0;
    local_18 = 0;
    FUN_41b62510(&local_60);
  }
  local_18 = 0;
  if (param_4 != '\0') {
    local_64 = FUN_41b57450(&param_2);
    uVar3 = *(uint *)((int)local_a4 + 0x10);
    ppuVar5 = local_a4;
    if (0xf < *(uint *)((int)local_a4 + 0x14)) {
      ppuVar5 = (undefined **)*local_a4;
    }
    if (uVar3 == 0) {
      local_60 = 0x1505;
    }
    else {
      local_a4 = (undefined **)(uVar3 & 7);
      if (uVar3 < 8) {
        local_60 = 0x1505;
      }
      else {
        uVar3 = uVar3 & 0xfffffff8;
        local_60 = 0x1505;
        do {
          local_60 = (int)*(char *)((int)ppuVar5 + 7) +
                     ((int)*(char *)((int)ppuVar5 + 6) +
                     ((int)*(char *)((int)ppuVar5 + 5) +
                     ((int)*(char *)((int)ppuVar5 + 4) +
                     ((int)*(char *)((int)ppuVar5 + 3) +
                     ((int)*(char *)((int)ppuVar5 + 2) +
                     ((int)*(char *)((int)ppuVar5 + 1) +
                     ((int)*(char *)ppuVar5 + local_60 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) *
                     0x21) * 0x21) * 0x21;
          ppuVar5 = (undefined **)((int)ppuVar5 + 8);
          uVar3 = uVar3 - 8;
        } while (uVar3 != 0);
      }
      if (local_a4 != (undefined **)0x0) {
        pcVar4 = (char *)0x0;
        do {
          local_60 = (int)*(char *)((int)ppuVar5 + (int)pcVar4) + local_60 * 0x21;
          pcVar4 = pcVar4 + 1;
        } while (local_a4 != (undefined **)pcVar4);
      }
    }
    local_18 = 0;
    FUN_41915e40(&local_a0,&local_60);
    local_a4 = local_a0;
    puVar2 = (undefined *)FUN_41944070(local_a0[3],local_a0[4],&param_6);
    if (puVar2 == local_a4[4]) {
      local_a0 = *(undefined ***)(local_64 + 8);
      if (puVar2 == local_a4[5]) {
        FUN_419a0310(puVar2,&local_a0,&param_6);
      }
      else {
        FUN_41a5efd0(puVar2,&local_a0,&param_6);
        local_a4[4] = local_a4[4] + 0x14;
      }
    }
    if (param_4 != '\0') {
      if ((param_3 != 0) && (param_2 != -2)) {
        FUN_41dbd620(param_3,0xffffd8f0,param_2);
      }
      param_4 = '\0';
    }
    if ((param_7 != 0) && (param_6 != -2)) {
      FUN_41dbd620(param_7,0xffffd8f0,param_6);
    }
    *unaff_FS_OFFSET = local_20;
    return;
  }
  uStack_98 = 0;
  uStack_9c = 0;
  local_a0 = &PTR_LAB_4206d2f8;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_a0,&DAT_421c9fc8);
}
```

## invokeWithStackTail · 0x41a81bd0

Ghidra L10876–10914

```cpp
undefined4
FUN_41a81bd0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_34;
  local_18 = &LAB_41accf30;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 != '\0') {
    local_24 = param_1;
    local_14 = 0;
    local_20 = (undefined1 *)&local_34;
    uVar1 = FUN_41b57450(&param_3);
    FUN_41a94840(local_24,uVar1,param_7,param_8,&stack0x00000024);
    if (((param_5 != '\0') && (param_4 != 0)) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    *unaff_FS_OFFSET = local_1c;
    return param_1;
  }
  local_2c = 0;
  local_30 = 0;
  local_34 = &PTR_LAB_4206d2f8;
  local_14 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_34,&DAT_421c9fc8);
}
```

## invokeWithLocalDescriptor · 0x41a82d00

Ghidra L16993–17032

```cpp
undefined4
FUN_41a82d00(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_34;
  local_18 = &LAB_41ade5d0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 != '\0') {
    local_24 = param_1;
    local_14 = 0;
    local_20 = (undefined1 *)&local_34;
    uVar1 = FUN_41b57450(&param_3);
    local_34 = (undefined **)0x200;
    FUN_41aab960(local_24,uVar1,param_7,param_8,param_9,&local_34);
    if (((param_5 != '\0') && (param_4 != 0)) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    *unaff_FS_OFFSET = local_1c;
    return param_1;
  }
  local_2c = 0;
  local_30 = 0;
  local_34 = &PTR_LAB_4206d2f8;
  local_14 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_34,&DAT_421c9fc8);
}
```

## checkReferenceRange · 0x41a88b80

Ghidra L21042–21295

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4
FUN_41a88b80(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8,float param_9,float param_10,
            undefined4 param_11,uint param_12,int param_13,uint param_14,int param_15)

{
  undefined1 *puVar1;
  char cVar2;
  size_t sVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *puVar7;
  int *unaff_FS_OFFSET;
  float10 fVar8;
  undefined1 auStack_100 [4];
  size_t local_fc;
  undefined ***local_f8;
  undefined4 local_f4;
  uint *local_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined **local_d0;
  int iStack_cc;
  int iStack_c8;
  int iStack_c4;
  undefined4 local_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 local_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  uint local_a0 [4];
  size_t local_90;
  uint uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  uint local_70;
  int local_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  undefined4 local_48;
  float local_44;
  float local_40;
  float local_3c;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = auStack_100;
  local_18 = 0xffffffff;
  local_1c = &LAB_41aed000;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_48 = param_1;
  puVar7 = &stack0xfffffffc;
  puVar1 = auStack_100;
  if (param_10 <= param_9) {
    local_a0[1] = 0xef6b81f1;
    local_a0[0] = 0x805bb2dd;
    local_a0[3] = 0xa9f0e234;
    local_a0[2] = 0x11cfd3ee;
    uStack_8c = 0x57956e4f;
    local_90 = 0x81dce8c7;
    uStack_84 = 0xe24ccf02;
    uStack_88 = 0xb3e599a0;
    uStack_7c = 0x18364c45;
    local_80 = 0x33ac2571;
    uStack_74 = 0x76ef2158;
    uStack_78 = 0xc8a65cb2;
    local_f0 = local_a0;
    uStack_ec = 0;
    local_d0 = (undefined **)0x2078616d;
    iStack_cc = 0x756c6176;
    iStack_c8 = 0x68732065;
    iStack_c4 = 0x646c756f;
    local_c0 = 0x20656220;
    uStack_bc = 0x61657267;
    uStack_b8 = 0x20726574;
    uStack_b4 = 0x6e616874;
    local_b0 = 0x65687420;
    uStack_ac = 0x6e696d20;
    uStack_a8 = 0x6c617620;
    uStack_a4 = 0x6575;
    local_18 = 2;
    FUN_41b62510(&local_d0);
    puVar7 = local_28;
    puVar1 = local_24;
  }
  local_24 = puVar1;
  local_28 = puVar7;
  local_68 = _DAT_4205afb0;
  iStack_60 = iRam4205afb8;
  iStack_64 = 0;
  iStack_5c = 0;
  iStack_cc = -0x10947e0f;
  local_d0 = (undefined **)0x805bb2dd;
  iStack_c4 = -0x560f1dcc;
  iStack_c8 = 0x11cfd3ee;
  local_f8 = &local_d0;
  local_f4 = 0;
  local_f0 = (uint *)0x6725;
  uStack_ec = 0;
  uStack_e8 = 0;
  uStack_e4 = 0;
  local_a0[0] = 0;
  local_a0[1] = 0;
  local_a0[2] = 0;
  local_a0[3] = 0;
  local_90 = 0;
  uStack_8c = 0;
  sVar3 = _strlen((char *)&local_f0);
  if ((int)sVar3 < 0) {
    local_18 = 3;
                    /* WARNING: Subroutine does not return */
    FUN_412cbf50();
  }
  if (sVar3 < 0x10) {
    uStack_8c = 0xf;
    local_90 = sVar3;
    FUN_4200c9a0(local_a0,&local_f0,sVar3);
    puVar7 = (undefined1 *)((int)local_a0 + sVar3);
  }
  else {
    uStack_8c = 0xf;
    local_70 = 0x16;
    if (0x16 < (sVar3 | 0xf)) {
      local_70 = sVar3 | 0xf;
    }
    local_18 = 3;
    local_fc = sVar3;
    if (local_70 < 0xfff) {
      uVar5 = __2_YAPAXI_Z(local_70 + 1);
    }
    else {
      iVar4 = __2_YAPAXI_Z(local_70 + 0x24);
      uVar5 = iVar4 + 0x23U & 0xffffffe0;
      *(int *)(uVar5 - 4) = iVar4;
    }
    sVar3 = local_fc;
    local_90 = local_fc;
    uStack_8c = local_70;
    local_a0[0] = uVar5;
    FUN_4200c9a0(uVar5,&local_f0,local_fc);
    puVar7 = (undefined1 *)(sVar3 + uVar5);
  }
  *puVar7 = 0;
  local_18 = 4;
  cVar2 = FUN_417bc1c0((uint)local_d0 & 0xff);
  if (cVar2 == '\0') {
    if (param_14 < 0xfffffffe) {
      iVar4 = FUN_4135f5f0(param_15);
      if (iVar4 - 1U < 9999) {
        FUN_41db9040(param_15);
      }
                    /* WARNING: Subroutine does not return */
      FUN_41db9350(param_15,0xffffffff);
    }
  }
  else {
    FUN_4193e160(&param_14);
    local_18 = 0;
    FUN_4145a980(&local_d0);
    local_18 = 1;
    FUN_4145a980(&iStack_c8);
    if ((iStack_c4 != 0) && (iStack_c8 != -2)) {
      FUN_41dbd620(iStack_c4,0xffffd8f0,iStack_c8);
    }
    if ((iStack_cc != 0) && (local_d0 != (undefined **)0xfffffffe)) {
      FUN_41dbd620(iStack_cc,0xffffd8f0,local_d0);
    }
  }
  local_f0 = (uint *)0x3f800000;
  if (param_12 < 0xfffffffe) {
    iVar4 = FUN_4135f5f0(param_13);
    if (iVar4 - 1U < 9999) {
      FUN_41db9040(param_13);
    }
                    /* WARNING: Subroutine does not return */
    FUN_41db9350(param_13,0xffffffff);
  }
  local_18 = 4;
  if (param_5 == '\0') {
    iStack_c8 = 0;
    iStack_cc = 0;
    local_d0 = &PTR_LAB_4206d2f8;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_d0,&DAT_421c9fc8);
  }
  local_fc = FUN_41b57450(&param_3);
  fVar8 = (float10)FUN_420333f1(param_11);
  local_44 = (float)fVar8;
  local_d0 = (undefined **)(int)fVar8;
  fVar8 = (float10)FUN_420333f1(param_9);
  local_40 = (float)fVar8;
  local_f8 = (undefined ***)(int)fVar8;
  fVar8 = (float10)FUN_420333f1(param_10);
  local_3c = (float)fVar8;
  local_2c = (int)fVar8;
  local_30 = 0;
  local_34 = 0;
  FUN_41aa4f00(local_48,local_fc,param_7,param_8,&local_d0,&local_f8,&local_2c,&local_68,&local_34,
               &local_30,&local_f0,local_a0);
  if (0xf < uStack_8c) {
    uVar5 = uStack_8c + 1;
    uVar6 = local_a0[0];
    if (0xfff < uVar5) {
      uVar6 = *(uint *)(local_a0[0] - 4);
      if (0x1f < (local_a0[0] - 4) - uVar6) {
                    /* WARNING: Subroutine does not return */
        FUN_42028cef();
      }
      uVar5 = uStack_8c + 0x24;
    }
    FUN_41da7be5(uVar6,uVar5);
  }
  if ((iStack_5c != 0) && (iStack_60 != -2)) {
    FUN_41dbd620(iStack_5c,0xffffd8f0,iStack_60);
  }
  if ((iStack_64 != 0) && (local_68 != -2)) {
    FUN_41dbd620(iStack_64,0xffffd8f0,local_68);
  }
  if (param_5 != '\0') {
    if ((param_4 != 0) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    param_5 = '\0';
  }
  if ((param_13 != 0) && (param_12 != 0xfffffffe)) {
    FUN_41dbd620(param_13,0xffffd8f0,param_12);
  }
  if ((param_15 != 0) && (param_14 != 0xfffffffe)) {
    FUN_41dbd620(param_15,0xffffd8f0,param_14);
  }
  *unaff_FS_OFFSET = local_20;
  return param_1;
}
```

## invokeWithStackCheck · 0x41aa60c0

Ghidra L18494–18583

```cpp
undefined4
FUN_41aa60c0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8,int param_9,int param_10)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *unaff_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined **local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_38;
  local_18 = &LAB_41a78630;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 == '\0') {
    local_30 = 0;
    local_34 = 0;
    local_38 = &PTR_LAB_4206d2f8;
    local_14 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_38,&DAT_421c9fc8);
  }
  local_28 = param_1;
  local_14 = 0;
  local_20 = (undefined1 *)&local_38;
  uVar2 = FUN_41b57450(&param_3);
  local_38 = (undefined **)0x0;
  uVar6 = param_8;
  FUN_41a83e40(local_28,uVar2,param_7,param_8,&local_38,&stack0x0000002c);
  cVar1 = FUN_417bc1c0((uint)local_38 & 0xff);
  iVar4 = param_10;
  iVar3 = param_4;
  if (cVar1 != '\0') {
    if (param_9 != -2) {
      local_24 = (undefined1 *)&local_38;
      iVar3 = FUN_41db91f0(param_10,0x15);
      if (iVar3 == 0) {
        FUN_41dac0c0(iVar4,s_stack_overflow___s__4217b65c,
                     s_not_enough_Lua_stack_space_to_pu_421790f6);
      }
      FUN_41db9b80(iVar4,0xffffd8f0,param_9);
                    /* WARNING: Subroutine does not return */
      FUN_41db9350(iVar4,0xffffffff);
    }
    uVar2 = 0;
    uVar5 = 0;
    iVar4 = 0;
    if (param_5 != '\0') {
      if (param_3 != -2) {
        local_24 = (undefined1 *)&local_38;
        iVar4 = FUN_41db91f0(param_4,0x15);
        if (iVar4 == 0) {
          FUN_41dac0c0(iVar3,s_stack_overflow___s__4217b65c,
                       s_not_enough_Lua_stack_space_to_pu_421790f6);
        }
        FUN_41db9b80(iVar3,0xffffd8f0,param_3);
                    /* WARNING: Subroutine does not return */
        FUN_41db9350(iVar3,0xffffffff);
      }
      uVar2 = 0xfffffffe;
      uVar5 = 1;
      iVar4 = param_4;
    }
    local_24 = (undefined1 *)&local_38;
    FUN_41a7fa70(&local_38,param_2,uVar2,iVar4,uVar5,uVar6,0xfffffffe,param_10);
  }
  if (param_5 != '\0') {
    if ((param_4 != 0) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    param_5 = '\0';
  }
  if ((param_10 != 0) && (param_9 != -2)) {
    FUN_41dbd620(param_10,0xffffd8f0,param_9);
  }
  *unaff_FS_OFFSET = local_1c;
  return param_1;
}
```

## visitJsonReference · 0x41ab9330

Ghidra L12620–13948

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_41ab9330(undefined4 *param_1,undefined4 param_2,int *param_3,char param_4)

{
  char cVar1;
  undefined4 uVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  char ****ppppcVar7;
  undefined4 extraout_EDX;
  char *pcVar8;
  int iVar9;
  undefined4 uVar10;
  char cVar11;
  uint uVar12;
  char *pcVar13;
  char *pcVar14;
  int iVar15;
  int *unaff_FS_OFFSET;
  bool bVar16;
  char *local_b0;
  undefined8 local_ac;
  int local_a4;
  undefined4 local_a0;
  int local_9c;
  int *local_98;
  int local_94;
  char *local_90;
  char *local_8c;
  char *local_88;
  int local_84;
  char *local_80;
  char *local_7c;
  char *local_78;
  undefined8 uStack_74;
  int iStack_6c;
  char ***local_68 [4];
  uint local_58;
  uint local_54;
  char *local_50;
  int local_4c;
  char *local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  uint local_34;
  char *local_2c;
  char *local_28;
  char *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_b0;
  local_14 = 0xffffffff;
  local_18 = &LAB_41a8c8a0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_3 == (int *)0x0) goto LAB_41aba816;
  local_78 = _DAT_420e8af0;
  uStack_74 = CONCAT44(uRam420e8af8,uRam420e8af4);
  iStack_6c = iRam420e8afc;
  pcVar8 = (char *)*param_1;
  piVar6 = *(int **)(pcVar8 + 0x5c);
  uVar2 = FUN_41ba2920();
  if (piVar6 == (int *)0x0) {
    pcVar3 = (char *)0x0;
LAB_41ab9573:
    FUN_412bc730(&local_48,uVar2);
    local_2c = pcVar3;
    local_28 = pcVar8;
    if (pcVar8[0x98] == '\x01') {
      local_14 = 0x1f;
      uVar10 = FUN_41301510(&local_48);
      iStack_6c = -0x80000000;
      uVar2 = 0;
    }
    else {
      iStack_6c = 1;
      uVar10 = 0;
      if (pcVar8[0x98] == '\x02') {
        uVar2 = *(undefined4 *)(*(int *)(pcVar8 + 0xa0) + 4);
        iStack_6c = -0x80000000;
      }
      else {
        uVar2 = 0;
      }
    }
    pcVar3 = local_28;
    pcVar8 = local_28 + 0x98;
    uStack_74 = CONCAT44(uVar2,uVar10);
    local_78 = pcVar8;
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar14 = local_48;
      if (0xfff < uVar12) {
        pcVar14 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar14)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar14,uVar12);
    }
    pcVar14 = local_78;
    cVar1 = *pcVar8;
    iVar5 = 0;
    if (cVar1 == '\x02') {
      iVar15 = *(int *)(*(int *)(pcVar3 + 0xa0) + 4);
      iVar9 = -0x80000000;
    }
    else {
      iVar9 = 1;
      if (cVar1 == '\x01') {
        iVar5 = **(int **)(pcVar3 + 0xa0);
        iVar9 = -0x80000000;
      }
      iVar15 = 0;
    }
    if (local_78 != pcVar8) {
      local_14 = 0xffffffff;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 0x1d;
      FUN_412c18b0(&local_48,0xd4,local_68,pcVar14);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_48,&DAT_421bb064);
    }
    if (cVar1 == '\x01') {
      cVar1 = '\x01';
      if ((int)uStack_74 == iVar5) goto LAB_41ab9687;
    }
    else if (cVar1 == '\x02') {
      cVar1 = '\x02';
      if (uStack_74._4_4_ == (char *)iVar15) {
LAB_41ab9687:
        local_14 = 0xffffffff;
        FUN_41ba3ff0(local_68,0);
        ppppcVar7 = local_68;
        if (0xf < local_54) {
          ppppcVar7 = (char ****)local_68[0];
        }
        local_24 = pcVar8;
        if (local_58 == 0) {
          iVar5 = 0x1505;
        }
        else {
          if (local_58 < 8) {
            iVar5 = 0x1505;
          }
          else {
            uVar12 = local_58 & 0xfffffff8;
            iVar5 = 0x1505;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + 7) +
                      ((int)*(char *)((int)ppppcVar7 + 6) +
                      ((int)*(char *)((int)ppppcVar7 + 5) +
                      ((int)*(char *)(ppppcVar7 + 1) +
                      ((int)*(char *)((int)ppppcVar7 + 3) +
                      ((int)*(char *)((int)ppppcVar7 + 2) +
                      ((int)*(char *)((int)ppppcVar7 + 1) +
                      ((int)*(char *)ppppcVar7 + iVar5 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) *
                      0x21) * 0x21) * 0x21;
              ppppcVar7 = ppppcVar7 + 2;
              uVar12 = uVar12 - 8;
            } while (uVar12 != 0);
          }
          if ((local_58 & 7) != 0) {
            uVar12 = 0;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + uVar12) + iVar5 * 0x21;
              uVar12 = uVar12 + 1;
            } while ((local_58 & 7) != uVar12);
          }
        }
        local_14 = 0x20;
        FUN_412bc730(&local_48,iVar5);
        uVar2 = 0;
        if (*local_24 == '\x01') {
          local_14 = 0x21;
          uVar2 = FUN_41301510(&local_48);
          iStack_6c = -0x80000000;
          uVar10 = 0;
        }
        else {
          iStack_6c = 1;
          if (*local_24 == '\x02') {
            uVar10 = *(undefined4 *)(*(int *)(local_28 + 0xa0) + 4);
            iStack_6c = -0x80000000;
          }
          else {
            uVar10 = 0;
          }
        }
        pcVar8 = local_24;
        pcVar3 = local_28;
        uStack_74 = CONCAT44(uVar10,uVar2);
        local_78 = local_24;
        if (0xf < local_34) {
          uVar12 = local_34 + 1;
          pcVar14 = local_48;
          if (0xfff < uVar12) {
            pcVar14 = *(char **)(local_48 + -4);
            if ((char *)0x1f < local_48 + (-4 - (int)pcVar14)) goto LAB_41abad86;
            uVar12 = local_34 + 0x24;
          }
          FUN_41da7be5(pcVar14,uVar12);
        }
        local_38 = 0;
        local_34 = 0xf;
        local_48 = (char *)((uint)local_48 & 0xffffff00);
        if (0xf < local_54) {
          uVar12 = local_54 + 1;
          ppppcVar7 = (char ****)local_68[0];
          if (0xfff < uVar12) {
            ppppcVar7 = (char ****)local_68[0][-1];
            if ((char *)0x1f < (char *)((int)local_68[0] + (-4 - (int)ppppcVar7)))
            goto LAB_41abad86;
            uVar12 = local_54 + 0x24;
          }
          FUN_41da7be5(ppppcVar7,uVar12);
        }
        pcVar14 = local_78;
        cVar1 = *pcVar8;
        iVar5 = 0;
        if (cVar1 == '\x02') {
          iVar15 = *(int *)(*(int *)(pcVar3 + 0xa0) + 4);
          iVar9 = -0x80000000;
        }
        else {
          iVar9 = 1;
          if (cVar1 == '\x01') {
            iVar5 = **(int **)(pcVar3 + 0xa0);
            iVar9 = -0x80000000;
          }
          iVar15 = 0;
        }
        if (local_78 != pcVar8) {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
          local_14 = 0x1e;
          FUN_412c18b0(&local_48,0xd4,local_68,pcVar14);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        if (cVar1 == '\x01') {
          cVar1 = '\x01';
          if ((int)uStack_74 == iVar5) goto LAB_41aba816;
        }
        else if (cVar1 == '\x02') {
          cVar1 = '\x02';
          if (uStack_74._4_4_ == (char *)iVar15) goto LAB_41aba816;
        }
        else if (iStack_6c == iVar9) goto LAB_41aba816;
      }
    }
    else if (iStack_6c == iVar9) goto LAB_41ab9687;
    if ((char)local_2c != '\0') {
      if (cVar1 == '\x02') goto LAB_41aba520;
LAB_41ab98d0:
      if (cVar1 == '\x01') {
        pcVar8 = (char *)((int)uStack_74 + 0x28);
      }
      else {
        local_14 = 0xffffffff;
        if (iStack_6c != 0) {
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x22;
          FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
      }
LAB_41aba52a:
      local_14 = 0xffffffff;
      FUN_412bc730(&local_48,0xf16d73e6);
      local_28 = (char *)0x0;
      if (*pcVar8 == '\x01') {
        local_14 = 0x25;
        local_24 = pcVar8;
        local_28 = (char *)FUN_41301510(&local_48);
        iVar5 = -0x80000000;
        local_2c = (char *)0x0;
        pcVar8 = local_24;
      }
      else {
        iVar5 = 1;
        if (*pcVar8 == '\x02') {
          local_2c = *(char **)(*(int *)(pcVar8 + 8) + 4);
          iVar5 = -0x80000000;
        }
        else {
          local_2c = (char *)0x0;
        }
      }
      if (0xf < local_34) {
        uVar12 = local_34 + 1;
        pcVar3 = local_48;
        if (0xfff < uVar12) {
          pcVar3 = *(char **)(local_48 + -4);
          if ((char *)0x1f < local_48 + (-4 - (int)pcVar3)) goto LAB_41abad86;
          uVar12 = local_34 + 0x24;
        }
        FUN_41da7be5(pcVar3,uVar12);
      }
      pcVar3 = local_78;
      if (*local_78 == '\x02') {
        pcVar3 = uStack_74._4_4_;
      }
      else if (*local_78 == '\x01') {
        pcVar3 = (char *)((int)uStack_74 + 0x28);
      }
      else if (iStack_6c != 0) {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 0x23;
        FUN_412c18b0(&local_48,0xd6,local_68,pcVar3);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar14 = (char *)0x0;
      if (*pcVar3 == '\x02') {
        pcVar4 = *(char **)(*(int *)(pcVar3 + 8) + 4);
        iVar15 = -0x80000000;
      }
      else {
        iVar15 = 1;
        if (*pcVar3 == '\x01') {
          pcVar14 = (char *)**(undefined4 **)(pcVar3 + 8);
          iVar15 = -0x80000000;
        }
        pcVar4 = (char *)0x0;
      }
      if (pcVar8 != pcVar3) {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
        local_14 = 0x24;
        FUN_412c18b0(&local_48,0xd4,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      if (*pcVar8 == '\x01') {
        if (local_28 == pcVar14) goto LAB_41aba816;
      }
      else if (*pcVar8 == '\x02') {
        if (local_2c == pcVar4) goto LAB_41aba816;
      }
      else if (iVar5 == iVar15) goto LAB_41aba816;
      pcVar3 = local_2c;
      if (*pcVar8 != '\x02') {
        if (*pcVar8 != '\x01') {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x26;
          FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        pcVar3 = local_28 + 0x28;
      }
      local_14 = 0xffffffff;
      FUN_41ba3fa0(&local_48);
      uVar2 = 0;
      if (*pcVar3 == '\x01') {
        local_14 = 0x29;
        local_50 = pcVar3;
        local_24 = pcVar8;
        uVar2 = FUN_41301510(&local_48);
        iStack_6c = -0x80000000;
        uVar10 = 0;
        pcVar8 = local_24;
        local_78 = local_50;
      }
      else {
        iStack_6c = 1;
        local_78 = pcVar3;
        if (*pcVar3 == '\x02') {
          uVar10 = *(undefined4 *)(*(int *)(pcVar3 + 8) + 4);
          iStack_6c = -0x80000000;
        }
        else {
          uVar10 = 0;
        }
      }
      uStack_74 = CONCAT44(uVar10,uVar2);
      if (0xf < local_34) {
        uVar12 = local_34 + 1;
        pcVar3 = local_48;
        if (0xfff < uVar12) {
          pcVar3 = *(char **)(local_48 + -4);
          if ((char *)0x1f < local_48 + (-4 - (int)pcVar3)) goto LAB_41abad86;
          uVar12 = local_34 + 0x24;
        }
        FUN_41da7be5(pcVar3,uVar12);
      }
      pcVar3 = local_78;
      if (*pcVar8 != '\x02') {
        if (*pcVar8 != '\x01') {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x27;
          FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        local_2c = local_28 + 0x28;
      }
      cVar1 = *local_2c;
      iVar5 = 0;
      if (cVar1 == '\x02') {
        iVar15 = *(int *)(*(int *)(local_2c + 8) + 4);
        iVar9 = -0x80000000;
      }
      else {
        iVar9 = 1;
        if (cVar1 == '\x01') {
          iVar5 = **(int **)(local_2c + 8);
          iVar9 = -0x80000000;
        }
        iVar15 = 0;
      }
      if (local_78 != local_2c) {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
        local_14 = 0x28;
        FUN_412c18b0(&local_48,0xd4,local_68,pcVar3);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      if (cVar1 == '\x01') {
        if ((int)uStack_74 == iVar5) goto LAB_41aba816;
      }
      else if (cVar1 == '\x02') {
        if (uStack_74._4_4_ == (char *)iVar15) goto LAB_41aba816;
      }
      else if (iStack_6c == iVar9) goto LAB_41aba816;
    }
  }
  else {
    local_2c = (char *)(**(code **)(*piVar6 + 0x10))();
    if ((char)local_2c == '\0') {
      uVar2 = FUN_41ba2920();
      pcVar8 = (char *)FUN_4200a6db(*(undefined4 *)(*(int *)(pcVar8 + 0x5c) + 0x5c),0,
                                    &PTR_PTR_42239ab0,&PTR_PTR_4223b2f0,0);
      if (pcVar8 == (char *)0x0) goto LAB_41aba816;
      piVar6 = *(int **)(pcVar8 + 0x5c);
      if (piVar6 == (int *)0x0) {
        pcVar3 = (char *)CONCAT31((int3)((uint)uVar2 >> 8),1);
        goto LAB_41ab9573;
      }
    }
    if (piVar6[0x11] == 0) {
      pcVar3 = (char *)((uint)local_2c ^ 1);
      goto LAB_41ab9573;
    }
    local_a0 = uVar2;
    local_98 = piVar6;
    FUN_41b530f0(&local_48);
    local_28 = pcVar8;
    if (DAT_42500680 == '\x01') {
      local_14 = 0;
      pcVar3 = (char *)FUN_41301510(&local_48);
      pcVar8 = (char *)0x0;
LAB_41ab9449:
      pcVar14 = (char *)0x0;
    }
    else {
      if (DAT_42500680 != '\x02') {
        pcVar3 = (char *)0x0;
        pcVar8 = (char *)CONCAT31((int3)((uint)extraout_EDX >> 8),1);
        goto LAB_41ab9449;
      }
      pcVar14 = (char *)DAT_42500688[1];
      pcVar8 = (char *)0x0;
      pcVar3 = (char *)0x0;
    }
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar4 = local_48;
      local_24 = pcVar8;
      if (0xfff < uVar12) {
        pcVar4 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar4)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar4,uVar12);
      pcVar8 = local_24;
    }
    if (DAT_42500680 == '\x02') {
      pcVar8 = pcVar14;
      if (pcVar14 == (char *)DAT_42500688[1]) goto LAB_41aba816;
    }
    else {
      if (DAT_42500680 != '\x01') {
        if ((char)pcVar8 == '\0') {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 1;
          FUN_412c18b0(&local_48,0xd6,local_68,&DAT_42500680);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        goto LAB_41aba816;
      }
      if (pcVar3 == (char *)*DAT_42500688) goto LAB_41aba816;
      pcVar8 = pcVar3 + 0x28;
    }
    local_14 = 0xffffffff;
    local_80 = pcVar3;
    local_24 = pcVar14;
    FUN_412bc730(&local_48,0x1ec4a442);
    local_7c = (char *)0x0;
    local_50 = pcVar8;
    if (*pcVar8 == '\x01') {
      local_14 = 4;
      local_94 = FUN_41301510(&local_48);
      local_4c = -0x80000000;
    }
    else {
      if (*pcVar8 == '\x02') {
        local_7c = *(char **)(*(int *)(pcVar8 + 8) + 4);
        local_4c = -0x80000000;
      }
      else {
        local_4c = 1;
      }
      local_94 = 0;
    }
    pcVar8 = local_24;
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar3 = local_48;
      if (0xfff < uVar12) {
        pcVar3 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar3)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar3,uVar12);
    }
    pcVar14 = local_50;
    pcVar3 = local_7c;
    if (DAT_42500680 != '\x02') {
      if (DAT_42500680 != '\x01') {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 2;
        FUN_412c18b0(&local_48,0xd6,local_68,&DAT_42500680);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar8 = local_80 + 0x28;
    }
    pcVar4 = (char *)0x0;
    if (*pcVar8 == '\x02') {
      pcVar4 = *(char **)(*(int *)(pcVar8 + 8) + 4);
      iVar5 = -0x80000000;
LAB_41ab99e8:
      iVar15 = 0;
    }
    else {
      iVar5 = 1;
      if (*pcVar8 != '\x01') goto LAB_41ab99e8;
      iVar15 = **(int **)(pcVar8 + 8);
      iVar5 = -0x80000000;
    }
    if (local_50 != pcVar8) {
      local_14 = 0xffffffff;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 3;
      FUN_412c18b0(&local_48,0xd4,local_68,pcVar14);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_48,&DAT_421bb064);
    }
    if (*local_50 == '\x01') {
      if (local_94 == iVar15) goto LAB_41aba816;
    }
    else if (*local_50 == '\x02') {
      if (local_7c == pcVar4) goto LAB_41aba816;
    }
    else if (local_4c == iVar5) goto LAB_41aba816;
    pcVar8 = local_7c;
    if (*local_50 != '\x02') {
      if (*local_50 != '\x01') {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 5;
        FUN_412c18b0(&local_48,0xd6,local_68,local_50);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar8 = (char *)(local_94 + 0x28);
    }
    local_14 = 0xffffffff;
    FUN_41ba3fa0(&local_48);
    local_80 = (char *)0x0;
    local_24 = pcVar8;
    if (*pcVar8 == '\x01') {
      local_14 = 0xb;
      local_4c = FUN_41301510(&local_48);
      local_9c = -0x80000000;
      pcVar3 = local_7c;
    }
    else {
      if (*pcVar8 == '\x02') {
        local_80 = *(char **)(*(int *)(pcVar8 + 8) + 4);
        local_9c = -0x80000000;
      }
      else {
        local_9c = 1;
      }
      local_4c = 0;
    }
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar8 = local_48;
      if (0xfff < uVar12) {
        pcVar8 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar8)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar8,uVar12);
    }
    pcVar14 = local_24;
    pcVar8 = local_50;
    if (*local_50 != '\x02') {
      if (*local_50 != '\x01') {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 6;
        FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar3 = (char *)(local_94 + 0x28);
    }
    pcVar8 = (char *)0x0;
    if (*pcVar3 == '\x02') {
      pcVar8 = *(char **)(*(int *)(pcVar3 + 8) + 4);
      iVar5 = -0x80000000;
LAB_41ab9b4c:
      iVar15 = 0;
    }
    else {
      iVar5 = 1;
      if (*pcVar3 != '\x01') goto LAB_41ab9b4c;
      iVar15 = **(int **)(pcVar3 + 8);
      iVar5 = -0x80000000;
    }
    if (local_24 != pcVar3) {
      local_14 = 0xffffffff;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 7;
      FUN_412c18b0(&local_48,0xd4,local_68,pcVar14);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_48,&DAT_421bb064);
    }
    if (*local_24 == '\x01') {
      if (iVar15 == local_4c) goto LAB_41ab9b94;
    }
    else {
      if (*local_24 == '\x02') {
        bVar16 = pcVar8 == local_80;
      }
      else {
        bVar16 = local_9c == iVar5;
      }
      if (bVar16) {
LAB_41ab9b94:
        pcVar8 = local_7c;
        if (*local_50 != '\x02') {
          if (*local_50 != '\x01') {
            local_14 = 0xffffffff;
            FUN_4131bff0(s_cannot_get_value_421790ab);
            local_14 = 8;
            FUN_412c18b0(&local_48,0xd6,local_68,local_50);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_48,&DAT_421bb064);
          }
          pcVar8 = (char *)(local_94 + 0x28);
        }
        local_14 = 0xffffffff;
        FUN_41ba3ff0(local_68,0);
        ppppcVar7 = local_68;
        if (0xf < local_54) {
          ppppcVar7 = (char ****)local_68[0];
        }
        local_24 = pcVar8;
        if (local_58 == 0) {
          iVar5 = 0x1505;
        }
        else {
          if (local_58 < 8) {
            iVar5 = 0x1505;
          }
          else {
            uVar12 = local_58 & 0xfffffff8;
            iVar5 = 0x1505;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + 7) +
                      ((int)*(char *)((int)ppppcVar7 + 6) +
                      ((int)*(char *)((int)ppppcVar7 + 5) +
                      ((int)*(char *)(ppppcVar7 + 1) +
                      ((int)*(char *)((int)ppppcVar7 + 3) +
                      ((int)*(char *)((int)ppppcVar7 + 2) +
                      ((int)*(char *)((int)ppppcVar7 + 1) +
                      ((int)*(char *)ppppcVar7 + iVar5 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) *
                      0x21) * 0x21) * 0x21;
              ppppcVar7 = ppppcVar7 + 2;
              uVar12 = uVar12 - 8;
            } while (uVar12 != 0);
          }
          if ((local_58 & 7) != 0) {
            uVar12 = 0;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + uVar12) + iVar5 * 0x21;
              uVar12 = uVar12 + 1;
            } while ((local_58 & 7) != uVar12);
          }
        }
        local_14 = 0xc;
        FUN_412bc730(&local_48,iVar5);
        local_80 = (char *)0x0;
        if (*local_24 == '\x01') {
          local_14 = 0xd;
          local_4c = FUN_41301510(&local_48);
          local_98 = (int *)0x80000000;
        }
        else {
          local_98 = (int *)0x1;
          if (*local_24 == '\x02') {
            local_80 = *(char **)(*(int *)(local_24 + 8) + 4);
            local_98 = (int *)0x80000000;
          }
          local_4c = 0;
        }
        if (0xf < local_34) {
          uVar12 = local_34 + 1;
          pcVar8 = local_48;
          if (0xfff < uVar12) {
            pcVar8 = *(char **)(local_48 + -4);
            if ((char *)0x1f < local_48 + (-4 - (int)pcVar8)) goto LAB_41abad86;
            uVar12 = local_34 + 0x24;
          }
          FUN_41da7be5(pcVar8,uVar12);
        }
        local_38 = 0;
        local_34 = 0xf;
        local_48 = (char *)((uint)local_48 & 0xffffff00);
        if (0xf < local_54) {
          uVar12 = local_54 + 1;
          ppppcVar7 = (char ****)local_68[0];
          if (0xfff < uVar12) {
            ppppcVar7 = (char ****)local_68[0][-1];
            if ((char *)0x1f < (char *)((int)local_68[0] + (-4 - (int)ppppcVar7)))
            goto LAB_41abad86;
            uVar12 = local_54 + 0x24;
          }
          FUN_41da7be5(ppppcVar7,uVar12);
        }
        pcVar8 = local_24;
        if (*local_50 != '\x02') {
          if (*local_50 != '\x01') {
            local_14 = 0xffffffff;
            FUN_4131bff0(s_cannot_get_value_421790ab);
            local_14 = 9;
            FUN_412c18b0(&local_48,0xd6,local_68,local_50);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_48,&DAT_421bb064);
          }
          local_7c = (char *)(local_94 + 0x28);
        }
        iVar5 = 0;
        if (*local_7c == '\x02') {
          pcVar3 = *(char **)(*(int *)(local_7c + 8) + 4);
          piVar6 = (int *)0x80000000;
        }
        else {
          piVar6 = (int *)0x1;
          if (*local_7c == '\x01') {
            iVar5 = **(int **)(local_7c + 8);
            piVar6 = (int *)0x80000000;
            pcVar3 = (char *)0x0;
          }
          else {
            pcVar3 = (char *)0x0;
          }
        }
        if (local_24 != local_7c) {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
          local_14 = 10;
          FUN_412c18b0(&local_48,0xd4,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        if (*local_24 == '\x01') {
          bVar16 = iVar5 == local_4c;
        }
        else if (*local_24 == '\x02') {
          bVar16 = pcVar3 == local_80;
        }
        else {
          bVar16 = local_98 == piVar6;
        }
        if (bVar16) goto LAB_41aba816;
      }
    }
    pcVar8 = local_24;
    pcVar3 = local_80;
    if (*local_24 != '\x02') {
      if (*local_24 != '\x01') {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 0xe;
        FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar3 = (char *)(local_4c + 0x28);
    }
    local_14 = 0xffffffff;
    FUN_41ba3fa0(&local_48);
    local_88 = (char *)0x0;
    local_8c = (char *)0x0;
    local_84 = -0x80000000;
    local_90 = pcVar3;
    local_24 = pcVar8;
    if (*pcVar3 == '\x01') {
      local_8c = (char *)**(undefined4 **)(pcVar3 + 8);
      local_14 = 0x14;
      local_8c = (char *)FUN_41301510(&local_48);
    }
    else if (*pcVar3 == '\x02') {
      local_88 = *(char **)(*(int *)(pcVar3 + 8) + 4);
    }
    else {
      local_84 = 1;
    }
    pcVar8 = local_24;
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar3 = local_48;
      if (0xfff < uVar12) {
        pcVar3 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar3)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar3,uVar12);
    }
    pcVar14 = local_24;
    pcVar3 = local_90;
    cVar1 = *pcVar8;
    pcVar4 = local_80;
    if (cVar1 != '\x02') {
      if (cVar1 != '\x01') {
        local_14 = 0xffffffff;
        FUN_4131bff0(s_cannot_get_value_421790ab);
        local_14 = 0xf;
        FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      pcVar4 = (char *)(local_4c + 0x28);
    }
    cVar1 = *pcVar4;
    pcVar8 = (char *)0x0;
    if (cVar1 == '\x02') {
      pcVar13 = *(char **)(*(int *)(pcVar4 + 8) + 4);
      iVar5 = -0x80000000;
    }
    else {
      iVar5 = 1;
      if (cVar1 == '\x01') {
        pcVar8 = (char *)**(undefined4 **)(pcVar4 + 8);
        iVar5 = -0x80000000;
      }
      pcVar13 = (char *)0x0;
    }
    if (local_90 != pcVar4) {
      local_14 = 0xffffffff;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 0x10;
      FUN_412c18b0(&local_48,0xd4,local_68,pcVar3);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_48,&DAT_421bb064);
    }
    if (cVar1 == '\x01') {
      if (local_8c == pcVar8) goto LAB_41ab9f85;
    }
    else if (cVar1 == '\x02') {
      if (local_88 == pcVar13) {
LAB_41ab9f85:
        if (*local_24 == '\x02') {
          local_28 = local_80;
        }
        else {
          if (*local_24 != '\x01') {
            local_14 = 0xffffffff;
            FUN_4131bff0(s_cannot_get_value_421790ab);
            local_14 = 0x11;
            FUN_412c18b0(&local_48,0xd6,local_68,pcVar14);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_48,&DAT_421bb064);
          }
          local_28 = (char *)(local_4c + 0x28);
        }
        local_14 = 0xffffffff;
        FUN_41ba3ff0(local_68,0);
        ppppcVar7 = local_68;
        if (0xf < local_54) {
          ppppcVar7 = (char ****)local_68[0];
        }
        if (local_58 == 0) {
          iVar5 = 0x1505;
        }
        else {
          if (local_58 < 8) {
            iVar5 = 0x1505;
          }
          else {
            uVar12 = local_58 & 0xfffffff8;
            iVar5 = 0x1505;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + 7) +
                      ((int)*(char *)((int)ppppcVar7 + 6) +
                      ((int)*(char *)((int)ppppcVar7 + 5) +
                      ((int)*(char *)(ppppcVar7 + 1) +
                      ((int)*(char *)((int)ppppcVar7 + 3) +
                      ((int)*(char *)((int)ppppcVar7 + 2) +
                      ((int)*(char *)((int)ppppcVar7 + 1) +
                      ((int)*(char *)ppppcVar7 + iVar5 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) *
                      0x21) * 0x21) * 0x21;
              ppppcVar7 = ppppcVar7 + 2;
              uVar12 = uVar12 - 8;
            } while (uVar12 != 0);
          }
          if ((local_58 & 7) != 0) {
            uVar12 = 0;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + uVar12) + iVar5 * 0x21;
              uVar12 = uVar12 + 1;
            } while ((local_58 & 7) != uVar12);
          }
        }
        local_14 = 0x15;
        FUN_412bc730(&local_48,iVar5);
        pcVar8 = (char *)0x0;
        if (*local_28 == '\x01') {
          local_14 = 0x16;
          pcVar8 = (char *)FUN_41301510(&local_48);
          local_84 = -0x80000000;
          local_88 = (char *)0x0;
        }
        else {
          local_84 = 1;
          if (*local_28 == '\x02') {
            local_88 = *(char **)(*(int *)(local_28 + 8) + 4);
            local_84 = -0x80000000;
          }
          else {
            local_88 = (char *)0x0;
          }
        }
        pcVar3 = local_24;
        local_90 = local_28;
        local_8c = pcVar8;
        if (0xf < local_34) {
          uVar12 = local_34 + 1;
          pcVar8 = local_48;
          if (0xfff < uVar12) {
            pcVar8 = *(char **)(local_48 + -4);
            if ((char *)0x1f < local_48 + (-4 - (int)pcVar8)) goto LAB_41abad86;
            uVar12 = local_34 + 0x24;
          }
          FUN_41da7be5(pcVar8,uVar12);
        }
        local_38 = 0;
        local_34 = 0xf;
        local_48 = (char *)((uint)local_48 & 0xffffff00);
        if (0xf < local_54) {
          uVar12 = local_54 + 1;
          ppppcVar7 = (char ****)local_68[0];
          if (0xfff < uVar12) {
            ppppcVar7 = (char ****)local_68[0][-1];
            if ((char *)0x1f < (char *)((int)local_68[0] + (-4 - (int)ppppcVar7)))
            goto LAB_41abad86;
            uVar12 = local_54 + 0x24;
          }
          FUN_41da7be5(ppppcVar7,uVar12);
        }
        pcVar8 = local_90;
        cVar1 = *pcVar3;
        pcVar4 = local_80;
        if (cVar1 != '\x02') {
          if (cVar1 != '\x01') {
            local_14 = 0xffffffff;
            FUN_4131bff0(s_cannot_get_value_421790ab);
            local_14 = 0x12;
            FUN_412c18b0(&local_48,0xd6,local_68,pcVar3);
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_48,&DAT_421bb064);
          }
          pcVar4 = (char *)(local_4c + 0x28);
        }
        cVar1 = *pcVar4;
        pcVar3 = (char *)0x0;
        if (cVar1 == '\x02') {
          pcVar14 = *(char **)(*(int *)(pcVar4 + 8) + 4);
          iVar5 = -0x80000000;
        }
        else {
          iVar5 = 1;
          if (cVar1 == '\x01') {
            pcVar3 = (char *)**(undefined4 **)(pcVar4 + 8);
            iVar5 = -0x80000000;
          }
          pcVar14 = (char *)0x0;
        }
        if (local_90 != pcVar4) {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
          local_14 = 0x13;
          FUN_412c18b0(&local_48,0xd4,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
        if (cVar1 == '\x01') {
          if (local_8c == pcVar3) goto LAB_41aba816;
        }
        else if (cVar1 == '\x02') {
          if (local_88 == pcVar14) goto LAB_41aba816;
        }
        else if (local_84 == iVar5) goto LAB_41aba816;
      }
    }
    else if (local_84 == iVar5) goto LAB_41ab9f85;
    pcVar8 = local_88;
    if (*pcVar4 != '\x02') {
      if (*pcVar4 == '\x01') {
        pcVar8 = local_8c + 0x28;
      }
      else {
        local_14 = 0xffffffff;
        pcVar8 = pcVar4;
        if (local_84 != 0) {
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x17;
          FUN_412c18b0(&local_48,0xd6,local_68,pcVar4);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
      }
    }
    local_14 = 0xffffffff;
    FUN_412bc730(&local_48,local_a0);
    uVar2 = 0;
    local_28 = pcVar8;
    if (*pcVar8 == '\x01') {
      local_14 = 0x1a;
      uVar2 = FUN_41301510(&local_48);
      iStack_6c = -0x80000000;
      uVar10 = 0;
    }
    else {
      iStack_6c = 1;
      if (*pcVar8 == '\x02') {
        uVar10 = *(undefined4 *)(*(int *)(pcVar8 + 8) + 4);
        iStack_6c = -0x80000000;
      }
      else {
        uVar10 = 0;
      }
    }
    local_78 = local_28;
    uStack_74 = CONCAT44(uVar10,uVar2);
    if (0xf < local_34) {
      uVar12 = local_34 + 1;
      pcVar8 = local_48;
      if (0xfff < uVar12) {
        pcVar8 = *(char **)(local_48 + -4);
        if ((char *)0x1f < local_48 + (-4 - (int)pcVar8)) goto LAB_41abad86;
        uVar12 = local_34 + 0x24;
      }
      FUN_41da7be5(pcVar8,uVar12);
    }
    pcVar3 = local_78;
    pcVar8 = local_90;
    pcVar14 = local_88;
    if (*local_90 != '\x02') {
      if (*local_90 == '\x01') {
        pcVar14 = local_8c + 0x28;
      }
      else {
        pcVar14 = local_90;
        if (local_84 != 0) {
          local_14 = 0xffffffff;
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x18;
          FUN_412c18b0(&local_48,0xd6,local_68,pcVar8);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
      }
    }
    cVar1 = *pcVar14;
    iVar5 = 0;
    if (cVar1 == '\x02') {
      iVar15 = *(int *)(*(int *)(pcVar14 + 8) + 4);
      iVar9 = -0x80000000;
    }
    else {
      iVar9 = 1;
      if (cVar1 == '\x01') {
        iVar5 = **(int **)(pcVar14 + 8);
        iVar9 = -0x80000000;
      }
      iVar15 = 0;
    }
    if (local_78 != pcVar14) {
      local_14 = 0xffffffff;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 0x19;
      FUN_412c18b0(&local_48,0xd4,local_68,pcVar3);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_48,&DAT_421bb064);
    }
    cVar11 = (char)local_2c;
    if (cVar1 == '\x01') {
      if ((int)uStack_74 == iVar5) goto LAB_41aba370;
    }
    else if (cVar1 == '\x02') {
      if (uStack_74._4_4_ == (char *)iVar15) {
LAB_41aba370:
        local_14 = 0xffffffff;
        local_28 = (char *)FUN_41ac3270();
        FUN_41ba3ff0(local_68,0);
        ppppcVar7 = local_68;
        if (0xf < local_54) {
          ppppcVar7 = (char ****)local_68[0];
        }
        if (local_58 == 0) {
          iVar5 = 0x1505;
        }
        else {
          if (local_58 < 8) {
            iVar5 = 0x1505;
          }
          else {
            uVar12 = local_58 & 0xfffffff8;
            iVar5 = 0x1505;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + 7) +
                      ((int)*(char *)((int)ppppcVar7 + 6) +
                      ((int)*(char *)((int)ppppcVar7 + 5) +
                      ((int)*(char *)(ppppcVar7 + 1) +
                      ((int)*(char *)((int)ppppcVar7 + 3) +
                      ((int)*(char *)((int)ppppcVar7 + 2) +
                      ((int)*(char *)((int)ppppcVar7 + 1) +
                      ((int)*(char *)ppppcVar7 + iVar5 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) *
                      0x21) * 0x21) * 0x21;
              ppppcVar7 = ppppcVar7 + 2;
              uVar12 = uVar12 - 8;
            } while (uVar12 != 0);
          }
          if ((local_58 & 7) != 0) {
            uVar12 = 0;
            do {
              iVar5 = (int)*(char *)((int)ppppcVar7 + uVar12) + iVar5 * 0x21;
              uVar12 = uVar12 + 1;
            } while ((local_58 & 7) != uVar12);
          }
        }
        local_14 = 0x1b;
        FUN_412bc730(&local_48,iVar5);
        local_14 = 0x1c;
        FUN_41ae4350(&local_b0,&local_48);
        local_78 = local_b0;
        iStack_6c = local_a4;
        uStack_74 = local_ac;
        FUN_412ce5f0();
        FUN_412ce5f0();
        local_14 = 0xffffffff;
        local_48 = (char *)FUN_41ac3270();
        local_40 = 0;
        local_44 = 0;
        local_3c = 0x80000000;
        cVar11 = (char)local_2c;
        if (*local_48 == '\x02') {
          local_40 = *(undefined4 *)(*(int *)(local_48 + 8) + 4);
        }
        else if (*local_48 == '\x01') {
          local_44 = **(undefined4 **)(local_48 + 8);
        }
        else {
          local_3c = 1;
        }
        cVar1 = FUN_41af4190(&local_48);
        if (cVar1 != '\0') goto LAB_41aba816;
      }
    }
    else if (iStack_6c == iVar9) goto LAB_41aba370;
    if (cVar11 == '\0') {
      cVar1 = *local_78;
      pcVar8 = local_78;
      if (cVar1 != '\x02') goto LAB_41ab98d0;
LAB_41aba520:
      pcVar8 = uStack_74._4_4_;
      goto LAB_41aba52a;
    }
  }
  local_14 = 0x2a;
  if (param_4 == '\0') {
    uVar2 = FUN_412bd370();
    (**(code **)(*param_3 + 0x20))(uVar2);
  }
  else {
    cVar1 = (**(code **)(*param_3 + 0x44))();
    if ((cVar1 != '\0') && (param_3[0x1d] != 0)) {
      if (*local_78 == '\x02') {
        local_2c = uStack_74._4_4_;
      }
      else if (*local_78 == '\x01') {
        local_2c = (char *)((int)uStack_74 + 0x28);
      }
      else {
        local_2c = local_78;
        if (iStack_6c != 0) {
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x2d;
          FUN_412c18b0(&local_48,0xd6,local_68,local_2c);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
      }
      FUN_412bc730(&local_48,0xf3d3244);
      local_90 = local_2c;
      local_88 = (char *)0x0;
      local_84 = -0x80000000;
      if (*local_2c == '\x01') {
        local_8c = (char *)**(undefined4 **)(local_2c + 8);
        local_14 = 0x2e;
        local_24 = (char *)FUN_41301510(&local_48);
        pcVar8 = (char *)0x0;
        local_28 = (char *)0x80000000;
      }
      else if (*local_2c == '\x02') {
        pcVar8 = *(char **)(*(int *)(local_2c + 8) + 4);
        local_24 = (char *)0x0;
        local_28 = (char *)0x80000000;
        local_88 = pcVar8;
      }
      else {
        local_84 = 1;
        local_24 = (char *)0x0;
        local_28 = (char *)0x1;
        pcVar8 = (char *)0x0;
      }
      local_8c = local_24;
      if (0xf < local_34) {
        uVar12 = local_34 + 1;
        pcVar3 = local_48;
        if (0xfff < uVar12) {
          pcVar3 = *(char **)(local_48 + -4);
          if ((char *)0x1f < local_48 + (-4 - (int)pcVar3)) {
LAB_41abad86:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar12 = local_34 + 0x24;
        }
        FUN_41da7be5(pcVar3,uVar12);
      }
      if (*local_78 == '\x02') {
        pcVar3 = uStack_74._4_4_;
      }
      else if (*local_78 == '\x01') {
        pcVar3 = (char *)((int)uStack_74 + 0x28);
      }
      else {
        pcVar3 = local_78;
        if (iStack_6c != 0) {
          local_2c = local_78;
          local_14 = 0x2a;
          FUN_4131bff0(s_cannot_get_value_421790ab);
          local_14 = 0x2c;
          FUN_412c18b0(&local_48,0xd6,local_68,local_2c);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_48,&DAT_421bb064);
        }
      }
      pcVar14 = (char *)0x0;
      if (*pcVar3 == '\x02') {
        pcVar4 = *(char **)(*(int *)(pcVar3 + 8) + 4);
        pcVar13 = (char *)0x80000000;
      }
      else {
        pcVar13 = (char *)0x1;
        if (*pcVar3 == '\x01') {
          pcVar14 = (char *)**(undefined4 **)(pcVar3 + 8);
          pcVar13 = (char *)0x80000000;
        }
        pcVar4 = (char *)0x0;
      }
      if (local_2c != pcVar3) {
        local_14 = 0x2a;
        FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
        local_14 = 0x2b;
        FUN_412c18b0(&local_48,0xd4,local_68,local_2c);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421bb064);
      }
      if (*local_2c == '\x01') {
        if (local_24 == pcVar14) goto LAB_41aba816;
      }
      else if (*local_2c == '\x02') {
        if (pcVar8 == pcVar4) goto LAB_41aba816;
      }
      else if (local_28 == pcVar13) goto LAB_41aba816;
      local_14 = 0x2a;
      uVar2 = FUN_412bd370();
      FUN_41bba7f0(uVar2);
    }
  }
LAB_41aba816:
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## invokeAlternateTail · 0x41abf6b0

Ghidra L16319–16357

```cpp
undefined4
FUN_41abf6b0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_34;
  local_18 = &LAB_41a7b630;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 != '\0') {
    local_24 = param_1;
    local_14 = 0;
    local_20 = (undefined1 *)&local_34;
    uVar1 = FUN_41b57450(&param_3);
    FUN_41a9ddb0(local_24,uVar1,param_7,param_8,&stack0x00000024);
    if (((param_5 != '\0') && (param_4 != 0)) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    *unaff_FS_OFFSET = local_1c;
    return param_1;
  }
  local_2c = 0;
  local_30 = 0;
  local_34 = &PTR_LAB_4206d2f8;
  local_14 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_34,&DAT_421c9fc8);
}
```

## copyOrResolveReference · 0x41ac9110

Ghidra L8816–8958

```cpp
undefined8 * __thiscall
FUN_41ac9110(int *param_1,undefined8 *param_2,undefined4 param_3,int param_4,int param_5,
            char param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,uint param_10,
            int param_11)

{
  undefined4 *puVar1;
  undefined ******ppppppuVar2;
  int iVar3;
  uint uVar4;
  int *unaff_FS_OFFSET;
  undefined *****local_50;
  undefined4 local_4c;
  undefined4 local_48;
  uint local_40;
  uint local_3c;
  undefined8 *local_38;
  int local_34;
  int *local_30;
  int local_2c;
  undefined4 local_28;
  undefined *****local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_50;
  local_14 = 0xffffffff;
  local_18 = &LAB_41a9ca40;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*param_1 == 0) {
    *param_2 = *(undefined8 *)param_1;
    local_20 = (undefined1 *)&local_50;
  }
  else {
    local_38 = param_2;
    local_30 = param_1;
    if (param_6 == '\0') {
      local_48 = 0;
      local_4c = 0;
      local_50 = (undefined *****)&PTR_LAB_4206d2f8;
      local_14 = 0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_50,&DAT_421c9fc8);
    }
    local_14 = 0;
    local_20 = (undefined1 *)&local_50;
    local_2c = FUN_41b57450(&param_4);
    FUN_41bc0e20(&local_50,param_8,param_9);
    ppppppuVar2 = &local_50;
    if (0xf < local_3c) {
      ppppppuVar2 = (undefined ******)local_50;
    }
    local_24 = local_50;
    if (local_40 == 0) {
      iVar3 = 0x1505;
    }
    else {
      if (local_40 < 8) {
        iVar3 = 0x1505;
      }
      else {
        uVar4 = local_40 & 0xfffffff8;
        iVar3 = 0x1505;
        do {
          iVar3 = (int)*(char *)((int)ppppppuVar2 + 7) +
                  ((int)*(char *)((int)ppppppuVar2 + 6) +
                  ((int)*(char *)((int)ppppppuVar2 + 5) +
                  ((int)*(char *)(ppppppuVar2 + 1) +
                  ((int)*(char *)((int)ppppppuVar2 + 3) +
                  ((int)*(char *)((int)ppppppuVar2 + 2) +
                  ((int)*(char *)((int)ppppppuVar2 + 1) +
                  ((int)*(char *)ppppppuVar2 + iVar3 * 0x21) * 0x21) * 0x21) * 0x21) * 0x21) * 0x21)
                  * 0x21) * 0x21;
          ppppppuVar2 = ppppppuVar2 + 2;
          uVar4 = uVar4 - 8;
        } while (uVar4 != 0);
      }
      if ((local_40 & 7) != 0) {
        uVar4 = 0;
        do {
          iVar3 = (int)*(char *)((int)ppppppuVar2 + uVar4) + iVar3 * 0x21;
          uVar4 = uVar4 + 1;
        } while ((local_40 & 7) != uVar4);
      }
    }
    if (0xf < local_3c) {
      uVar4 = local_3c + 1;
      if (0xfff < uVar4) {
        if ((char *)0x1f < (char *)((int)local_50 + (-4 - (int)local_50[-1]))) {
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar4 = local_3c + 0x24;
        local_50 = (undefined *****)local_50[-1];
      }
      FUN_41da7be5(local_50,uVar4);
    }
    local_14 = 0;
    local_34 = iVar3;
    FUN_41b9bf30(0,iVar3,param_8,param_9,*(undefined4 *)(local_2c + 8));
    if (param_10 < 0xfffffffe) {
      local_28 = 0xffffffff;
      iVar3 = FUN_4135f5f0(param_11);
      if (iVar3 - 1U < 9999) {
        FUN_41db9040(param_11);
      }
                    /* WARNING: Subroutine does not return */
      FUN_41db9350(param_11,0xffffffff);
    }
    local_28 = 0xffffffff;
    local_24 = (undefined *****)__2_YAPAXI_Z(200);
    local_14 = 1;
    FUN_41301c30(local_34,*local_30,local_28);
    local_24[0x11] = (undefined ****)*(undefined ******)(local_2c + 8);
    local_14 = 0;
    FUN_41ab9330(local_2c,local_24,0);
    local_50 = local_24;
    puVar1 = *(undefined4 **)(local_2c + 0xf4);
    if (puVar1 == *(undefined4 **)(local_2c + 0xf8)) {
      FUN_412f0f50(puVar1,&local_50);
    }
    else {
      *puVar1 = local_24;
      *(int *)(local_2c + 0xf4) = *(int *)(local_2c + 0xf4) + 4;
    }
    *(undefined ******)local_38 = local_24;
    *(undefined1 *)((int)local_38 + 4) = 0;
  }
  if (param_6 != '\0') {
    if ((param_5 != 0) && (param_4 != -2)) {
      FUN_41dbd620(param_5,0xffffd8f0,param_4);
    }
    param_6 = '\0';
  }
  if ((param_11 != 0) && (param_10 != 0xfffffffe)) {
    FUN_41dbd620(param_11,0xffffd8f0,param_10);
  }
  *unaff_FS_OFFSET = local_1c;
  return param_2;
}
```

## prepareStackReference · 0x41ae8b60

Ghidra L8626–8726

```cpp
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
FUN_41ae8b60(undefined4 param_1,undefined4 param_2,int param_3,int param_4,char param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8,int param_9,int param_10)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined **local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_50;
  local_18 = &LAB_41a96050;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_5 == '\0') {
    uStack_2c = 0;
    uStack_30 = 0;
    local_34 = &PTR_LAB_4206d2f8;
    local_14 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_34,&DAT_421c9fc8);
  }
  local_3c = param_1;
  local_14 = 0;
  local_20 = (undefined1 *)&local_50;
  local_24 = FUN_41b57450(&param_3);
  local_50 = _DAT_4205a7d0;
  uStack_4c = uRam4205a7d4;
  uStack_48 = uRam4205a7d8;
  uStack_44 = uRam4205a7dc;
  local_34 = (undefined **)0x0;
  uStack_30 = 0;
  uStack_2c = 0;
  uStack_28 = 0;
  local_14 = 1;
  FUN_41302ba0(&local_50);
  iVar1 = param_10;
  local_38 = (undefined1 *)&local_50;
  if (param_9 != -2) {
    local_38 = (undefined1 *)&local_50;
    iVar3 = FUN_41db91f0(param_10,0x15);
    if (iVar3 == 0) {
      FUN_41dac0c0(iVar1,s_stack_overflow___s__4217b65c,s_not_enough_Lua_stack_space_to_pu_421790f6)
      ;
    }
    FUN_41db9b80(iVar1,0xffffd8f0,param_9);
                    /* WARNING: Subroutine does not return */
    FUN_41db9350(iVar1,0xffffffff);
  }
  local_14 = 2;
  FUN_41a99100(local_24,&local_34,0xfffffffe,param_10);
  puVar2 = local_38;
  *(undefined ****)(local_38 + -4) = &local_34;
  *(undefined4 *)(puVar2 + -8) = param_8;
  *(undefined4 *)(puVar2 + -0xc) = param_7;
  *(undefined4 *)(puVar2 + -0x10) = local_24;
  *(undefined4 *)(puVar2 + -0x14) = local_3c;
  *(undefined4 *)(puVar2 + -0x18) = 0x41ae8c84;
  FUN_41a982b0();
  *(undefined4 *)(puVar2 + -4) = 0x41ae8c8c;
  FUN_41317b30();
  iVar1 = param_4;
  if (param_5 != '\0') {
    if ((param_4 != 0) && (param_3 != -2)) {
      *(int *)(puVar2 + -4) = param_3;
      *(undefined4 *)(puVar2 + -8) = 0xffffd8f0;
      *(int *)(puVar2 + -0xc) = iVar1;
      *(undefined4 *)(puVar2 + -0x10) = 0x41ae8cb0;
      FUN_41dbd620();
    }
    param_5 = '\0';
  }
  iVar1 = param_10;
  if ((param_10 != 0) && (param_9 != -2)) {
    *(int *)(puVar2 + -4) = param_9;
    *(undefined4 *)(puVar2 + -8) = 0xffffd8f0;
    *(int *)(puVar2 + -0xc) = iVar1;
    *(undefined4 *)(puVar2 + -0x10) = 0x41ae8cd2;
    FUN_41dbd620();
  }
  *unaff_FS_OFFSET = local_1c;
  return param_1;
}
```

## checkCallbackAndPush · 0x41af0d50

Ghidra L13981–14281

```cpp
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int * FUN_41af0d50(int *param_1,undefined4 param_2,int param_3,int param_4,char param_5,
                  undefined4 param_6,int param_7,undefined **param_8,uint param_9,int param_10)

{
  undefined4 *puVar1;
  char cVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  int *piVar7;
  undefined ***pppuVar8;
  uint uVar9;
  undefined **ppuVar10;
  undefined1 *puVar11;
  int *unaff_FS_OFFSET;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined **ppuStack_f4;
  undefined ***local_f0;
  int *local_ec;
  int *local_e8;
  undefined **local_dc;
  int *local_d8;
  undefined1 *local_d4;
  undefined **local_d0;
  int iStack_cc;
  uint uStack_c8;
  int iStack_c4;
  undefined4 local_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 local_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 local_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  uint local_58;
  undefined ***local_54;
  undefined **local_50;
  int iStack_4c;
  uint uStack_48;
  int iStack_44;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_f0;
  local_18 = 0xffffffff;
  local_1c = &LAB_41ad19b0;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_94 = param_1;
  ppuStack_f4 = param_8;
  iVar3 = FUN_414655b0();
  if (iVar3 != 6) {
    iStack_cc = -0x10947e0f;
    local_d0 = (undefined **)0x805bb2dd;
    iStack_c4 = -0x560f1dcc;
    uStack_c8 = 0x11cfd3ee;
    uStack_bc = 0x57956e4f;
    local_c0 = 0x81dce8c7;
    uStack_b4 = 0xe24ccf02;
    uStack_b8 = 0xb3e599a0;
    uStack_ac = 0x18364c45;
    local_b0 = 0x33ac2571;
    uStack_a4 = 0x76ef2158;
    uStack_a8 = 0xc8a65cb2;
    local_f0 = &local_d0;
    local_ec = (int *)0x0;
    local_90 = 0x20646162;
    uStack_8c = 0x75677261;
    uStack_88 = 0x746e656d;
    uStack_84 = 0x20312320;
    local_80 = 0x6e756628;
    uStack_7c = 0x6f697463;
    uStack_78 = 0x7865206e;
    uStack_74 = 0x74636570;
    local_70 = 0x296465;
    uStack_6c = 0;
    uStack_68 = 0;
    uStack_64 = 0;
    local_18 = 0;
    FUN_41b62510(&local_90);
  }
  FUN_4135f5f0(param_8);
  local_18 = 0;
  local_dc = param_8;
  FUN_41807b80(param_8,0xffffffff);
  FUN_41db9050(local_dc,0xfffffffe);
  local_50 = local_d0;
  iStack_4c = iStack_cc;
  uStack_48 = uStack_c8;
  iStack_44 = iStack_c4;
  if (param_5 == '\0') {
    uStack_c8 = 0;
    iStack_cc = 0;
    local_d0 = &PTR_LAB_4206d2f8;
    local_18 = 1;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_d0,&DAT_421c9fc8);
  }
  local_18 = 1;
  iVar3 = FUN_41b57450(&param_3);
  piVar7 = (int *)*local_98;
  if (piVar7 == (int *)0x0) {
    *local_94 = 0;
  }
  else {
    if ((char)local_98[2] == '\0') {
      FUN_41bbbf50(*(undefined4 *)(iVar3 + 8),&local_50);
      if (param_9 < 0xfffffffe) {
        iVar3 = FUN_4135f5f0(param_10);
        if (iVar3 - 1U < 9999) {
          FUN_41db9040(param_10);
        }
                    /* WARNING: Subroutine does not return */
        FUN_41db9350(param_10,0xffffffff);
      }
    }
    else {
      local_f0 = (undefined ***)0x0;
      local_ec = (int *)0x0;
      local_e8 = (int *)0x0;
      do {
        local_18 = 4;
        local_d8 = piVar7;
        cVar2 = (**(code **)(*piVar7 + 0x10))();
        if ((cVar2 != '\0') && (cVar2 = (**(code **)(*local_d8 + 0x50))(), cVar2 != '\0'))
        goto LAB_41af111b;
        local_d0 = (undefined **)local_d8[3];
        if (local_ec == local_e8) {
          FUN_412f0f50(local_ec,&local_d0);
        }
        else {
          *local_ec = (int)local_d0;
          local_ec = local_ec + 1;
        }
        piVar7 = (int *)local_d8[0x17];
      } while (piVar7 != (int *)0x0);
      local_d8 = (int *)0x0;
LAB_41af111b:
      uVar9 = 0;
      while (uVar9 < 0x10) {
        local_58 = uVar9;
        local_dc = (undefined **)(**(code **)(*local_d8 + 0x9c))(uVar9);
        ppuVar10 = local_dc;
        if (7 < (int)local_ec - (int)local_f0) {
          puVar4 = (undefined1 *)(((uint)((int)local_ec - (int)local_f0) >> 2) - 2);
          do {
            local_54 = local_f0;
            local_d4 = puVar4;
            cVar2 = (**(code **)(*local_dc + 0x10))();
            if (cVar2 == '\0') {
              cVar2 = (**(code **)(*local_dc + 0x44))();
              puVar11 = local_d4;
              if (cVar2 != '\0') {
                local_dc = (undefined **)local_dc[0x1e];
                if (local_dc == (undefined **)0x0) {
LAB_41af1210:
                  ppuVar10 = (undefined **)0x0;
                  break;
                }
                puVar11 = local_d4 + 1;
              }
            }
            else {
              puVar5 = (undefined4 *)local_dc[0x22];
              puVar1 = (undefined4 *)local_dc[0x23];
              ppuVar10 = (undefined **)0x0;
              if (puVar5 == puVar1) break;
              while (local_dc = (undefined **)*puVar5,
                    (undefined **)local_dc[3] != local_54[(int)local_d4]) {
                puVar5 = puVar5 + 1;
                if (puVar5 == puVar1) goto LAB_41af1210;
              }
              ppuVar10 = (undefined **)0x0;
              puVar11 = local_d4;
              if (puVar5 == puVar1) break;
            }
            puVar4 = puVar11 + -1;
            local_18 = 4;
            ppuVar10 = local_dc;
          } while (0 < (int)puVar11);
        }
        local_18 = 4;
        local_dc = ppuVar10;
        cVar2 = (**(code **)(*ppuVar10 + 0x44))();
        iVar6 = param_10;
        ppuVar10 = param_8;
        iVar3 = param_4;
        if (cVar2 != '\0') {
          local_d0 = local_dc;
          iStack_cc = 0;
          uStack_c8 = uStack_c8 & 0xffffff00;
          iStack_c4 = *(int *)(DAT_4223ca04 + 4);
          if (param_9 != 0xfffffffe) {
            local_d4 = (undefined1 *)&ppuStack_f4;
            iVar3 = FUN_41db91f0(param_10,0x15);
            if (iVar3 == 0) {
              FUN_41dac0c0(iVar6,s_stack_overflow___s__4217b65c,
                           s_not_enough_Lua_stack_space_to_pu_421790f6);
            }
            FUN_41db9b80(iVar6,0xffffd8f0,param_9);
                    /* WARNING: Subroutine does not return */
            FUN_41db9350(iVar6,0xffffffff);
          }
          if (param_7 != -2) {
            local_d4 = (undefined1 *)&ppuStack_f4;
            iVar3 = FUN_41db91f0(param_8,0x15);
            if (iVar3 == 0) {
              FUN_41dac0c0(ppuVar10,s_stack_overflow___s__4217b65c,
                           s_not_enough_Lua_stack_space_to_pu_421790f6);
            }
            FUN_41db9b80(ppuVar10,0xffffd8f0,param_7);
                    /* WARNING: Subroutine does not return */
            FUN_41db9350(ppuVar10,0xffffffff);
          }
          uVar12 = 0;
          uVar13 = 0;
          iVar6 = 0;
          if (param_5 != '\0') {
            if (param_3 != -2) {
              local_d4 = (undefined1 *)&ppuStack_f4;
              iVar6 = FUN_41db91f0(param_4,0x15);
              if (iVar6 == 0) {
                FUN_41dac0c0(iVar3,s_stack_overflow___s__4217b65c,
                             s_not_enough_Lua_stack_space_to_pu_421790f6);
              }
              FUN_41db9b80(iVar3,0xffffd8f0,param_3);
                    /* WARNING: Subroutine does not return */
              FUN_41db9350(iVar3,0xffffffff);
            }
            uVar12 = 0xfffffffe;
            uVar13 = 1;
            iVar6 = param_4;
          }
          local_d4 = (undefined1 *)&ppuStack_f4;
          FUN_41af0d50(&local_90,param_2,uVar12,iVar6,uVar13);
        }
        uVar9 = local_58 + 1;
      }
      if (local_f0 != (undefined ***)0x0) {
        uVar9 = (int)local_e8 - (int)local_f0;
        pppuVar8 = local_f0;
        if (0xfff < uVar9) {
          pppuVar8 = (undefined ***)local_f0[-1];
          if (0x1f < (uint)((int)local_f0 + (-4 - (int)pppuVar8))) {
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar9 = uVar9 + 0x23;
        }
        FUN_41da7be5(pppuVar8,uVar9);
      }
    }
    *local_94 = *local_98;
  }
  local_94[1] = local_98[1];
  *(char *)(local_94 + 2) = (char)local_98[2];
  local_94[3] = local_98[3];
  if ((iStack_44 != 0) && (uStack_48 != 0xfffffffe)) {
    FUN_41dbd620(iStack_44,0xffffd8f0,uStack_48);
  }
  if ((iStack_4c != 0) && (local_50 != (undefined **)0xfffffffe)) {
    FUN_41dbd620(iStack_4c,0xffffd8f0,local_50);
  }
  if (param_5 != '\0') {
    if ((param_4 != 0) && (param_3 != -2)) {
      FUN_41dbd620(param_4,0xffffd8f0,param_3);
    }
    param_5 = '\0';
  }
  if ((param_8 != (undefined **)0x0) && (param_7 != -2)) {
    FUN_41dbd620(param_8,0xffffd8f0,param_7);
  }
  if ((param_10 != 0) && (param_9 != 0xfffffffe)) {
    FUN_41dbd620(param_10,0xffffd8f0,param_9);
  }
  *unaff_FS_OFFSET = local_20;
  return param_1;
}
```

## resolveRegistryReference · 0x41b57450

Ghidra L24068–24241

```cpp
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 __thiscall FUN_41b57450(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  int **local_e4;
  int *local_e0;
  undefined4 local_dc;
  uint local_d8;
  int *local_d4;
  undefined4 local_d0;
  uint local_cc;
  undefined4 local_c8;
  undefined4 *local_c4;
  undefined1 auStack_c0 [8];
  undefined4 *local_b8;
  undefined4 local_b4;
  undefined1 *local_b0;
  uint local_ac;
  undefined4 *local_a8;
  int local_a4;
  undefined4 local_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int local_6c;
  int local_68;
  uint local_64;
  undefined1 *local_60;
  int *local_5c;
  undefined4 local_58;
  uint local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined1 local_20 [16];
  
  local_60 = auStack_c0;
  local_b0 = (undefined1 *)&local_e4;
  puVar6 = (undefined4 *)param_2[1];
  local_6c = param_1;
  if (*param_2 != -2) {
    iVar2 = FUN_41db91f0(puVar6,0x15);
    if (iVar2 == 0) {
      FUN_41dac0c0(puVar6,s_stack_overflow___s__4217b65c,s_not_enough_Lua_stack_space_to_pu_421790f6
                  );
    }
    FUN_41db9b80(puVar6,0xffffd8f0,*param_2);
                    /* WARNING: Subroutine does not return */
    FUN_41db9350(puVar6,0xffffffff);
  }
  local_a4 = -2;
  local_c8 = 0xfffffffe;
  local_ac = *(uint *)(param_1 + 0x60);
  iVar2 = *(int *)(param_1 + 100);
  local_cc = iVar2 + local_ac;
  local_d0 = 0;
  piVar5 = *(int **)(param_1 + 0x54);
  local_dc = 0;
  local_e4 = &local_5c;
  if (piVar5 == (int *)0x0) {
    local_68 = 0;
  }
  else {
    local_68 = *piVar5;
  }
  iVar4 = -2;
  local_e0 = piVar5;
  local_d8 = local_ac;
  local_d4 = piVar5;
  local_c4 = puVar6;
  local_b0 = (undefined1 *)&local_e4;
  local_a8 = puVar6;
  local_64 = local_cc;
  local_60 = auStack_c0;
  if (iVar2 != 0) {
    local_a8 = &local_c8;
    local_b0 = (undefined1 *)&local_e4;
    local_60 = auStack_c0;
    do {
      iVar4 = *(int *)(*(int *)(local_68 + 4) + (*(int *)(local_68 + 8) - 1U & local_ac) * 4);
      if (*(uint *)(iVar4 + 0x98) < 0xfffffffe) {
        iVar3 = FUN_4135f5f0(*(undefined4 *)(iVar4 + 0x9c));
        if (iVar3 - 1U < 9999) {
          FUN_41db9040(*(undefined4 *)(iVar4 + 0x9c));
        }
        iVar3 = FUN_4135f5f0(*(undefined4 *)(local_b0 + 0x20));
        if (iVar3 - 1U < 9999) {
          FUN_41db9040(*(undefined4 *)(local_b0 + 0x20));
        }
        local_a4 = FUN_41db93c0(*(undefined4 *)(iVar4 + 0x9c),0xffffffff,0xfffffffe);
        FUN_41db9050(*(undefined4 *)(local_b0 + 0x20),0xfffffffe);
        FUN_41db9050(*(undefined4 *)(iVar4 + 0x9c),0xfffffffe);
        if (local_a4 == 1) goto LAB_41b575f7;
      }
      local_ac = local_ac + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    local_ac = local_64;
LAB_41b575f7:
    piVar5 = *(int **)(local_b0 + 4);
    iVar4 = *(int *)(local_b0 + 0x1c);
    puVar6 = *(undefined4 **)(local_b0 + 0x20);
  }
  *(uint *)(local_b0 + 0xc) = local_ac;
  local_58 = 0;
  local_54 = local_ac;
  local_5c = piVar5;
  if ((puVar6 != (undefined4 *)0x0) && (iVar4 != -2)) {
    FUN_41dbd620(puVar6,0xffffd8f0,iVar4);
  }
  puVar1 = local_60;
  if (local_54 == *(int *)(local_6c + 100) + *(int *)(local_6c + 0x60)) {
    uStack_9c = 0x315f1de4;
    local_a0 = 0xa8f7a9fb;
    uStack_94 = 0x67fd4641;
    uStack_98 = 0x8097c188;
    uStack_8c = 0xc99cdd8a;
    local_90 = 0xb474355d;
    uStack_84 = 0xd06d0657;
    uStack_88 = 0x224569ba;
    uStack_7c = 0x2a1614f0;
    local_80 = 0x78c413ff;
    uStack_74 = 0x4e7b21d;
    uStack_78 = 0x17416c3c;
    local_b8 = &local_a0;
    local_b4 = 0;
    local_50 = 0x65746e69;
    uStack_4c = 0x6c616e72;
    uStack_48 = 0x72726520;
    uStack_44 = 0x202e726f;
    local_40 = 0x6c696166;
    uStack_3c = 0x74206465;
    uStack_38 = 0x6966206f;
    uStack_34 = 0x7320646e;
    local_30 = 0x70697263;
    uStack_2c = 0x2e74;
    uStack_28 = 0;
    uStack_24 = 0;
    *(undefined4 **)(local_60 + -4) = &local_50;
    *(undefined4 *)(puVar1 + -8) = 0x41b57807;
    FUN_41b5f930();
    *(undefined **)(puVar1 + -4) = &DAT_42220a30;
    *(undefined1 **)(puVar1 + -8) = local_20;
                    /* WARNING: Subroutine does not return */
    *(undefined4 *)(puVar1 + -0xc) = 0x41b57812;
    __CxxThrowException_8();
  }
  return *(undefined4 *)(*(int *)(*local_5c + 4) + (*(int *)(*local_5c + 8) - 1U & local_54) * 4);
}
```

## formatStackDiagnostic · 0x41b62510

Ghidra L9623–9702

```cpp
/* WARNING: Type propagation algorithm not settling */

void FUN_41b62510(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int *unaff_FS_OFFSET;
  char local_450 [1024];
  undefined1 *local_50;
  undefined4 *******local_4c [5];
  uint local_38;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 *******local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_450;
  local_14 = 0xffffffff;
  local_18 = &LAB_41b5fba0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_50 = &stack0x00000008;
  puVar5 = (undefined4 *)FUN_412e95b0();
  FUN_420102c4(*puVar5,puVar5[1],local_450,0x400,0xffffffff,param_1,0,&stack0x00000008);
  iVar4 = DAT_42500694;
  iVar1 = *(int *)(DAT_42500694 + 0x10);
  iVar6 = iVar1 + -8;
  uVar2 = *(uint *)(iVar1 + -4);
  iVar3 = iVar6;
  if ((uVar2 & 3) == 0) {
    iVar7 = (~*(uint *)(uVar2 - 4) >> 5 & 0xfffffff8 | 0xfffff800) + iVar6;
  }
  else {
    iVar7 = 0;
    if (((uVar2 & 7) == 2) && (iVar7 = iVar6, iVar3 = 0, *(int *)(iVar1 + -0x10) != 1)) {
      iVar7 = iVar6 - (uVar2 & 0xfffffff8);
      iVar3 = iVar6;
    }
  }
  if (local_450[0] != '[') {
    FUN_41daf1f0(DAT_42500694,local_450,iVar7,iVar3);
  }
  local_24 = iVar4;
  iVar6 = FUN_41db91f0(iVar4,0x15);
  if (iVar6 == 0) {
    FUN_41dac0c0(iVar4,s_stack_overflow___s__4217b65c,s_not_enough_Lua_stack_space_to_pu_421790f6);
  }
  FUN_41db90d0(iVar4,0xffffffff);
  local_28 = (undefined4 *******)FUN_41dbd570(iVar4,0xffffd8f0);
  FUN_4135f5f0(iVar4);
  local_14 = 0;
  FUN_41460c90(local_4c,local_24);
  if ((local_24 != 0) && (local_28 != (undefined4 *******)0xfffffffe)) {
    FUN_41dbd620(local_24,0xffffd8f0,local_28);
  }
  local_28 = local_4c;
  if (0xf < local_38) {
    local_28 = local_4c[0];
  }
  local_34 = &PTR_LAB_4205a0e4;
  local_2c = 0;
  local_30 = 0;
  local_24 = CONCAT31(local_24._1_3_,1);
  ___std_exception_copy(&local_28,&local_30);
  local_34 = &PTR_LAB_42068970;
  local_14 = 1;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_34,&DAT_42220a30);
}
```
