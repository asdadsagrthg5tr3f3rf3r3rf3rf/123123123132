# cbor_reader

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## readByteString · 0x415438f0

Ghidra L10061–10391

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_415438f0(undefined4 *param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint unaff_EBX;
  uint uVar10;
  int *unaff_FS_OFFSET;
  bool bVar11;
  undefined1 auStack_d8 [4];
  undefined4 *local_d4;
  uint local_d0;
  uint local_cc;
  uint local_c8;
  int local_c4;
  int local_c0;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 local_b0;
  int local_a8;
  undefined2 uStack_a4;
  undefined2 uStack_a2;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 local_98;
  uint local_94;
  uint local_90 [4];
  undefined4 local_80;
  uint local_7c;
  undefined **local_78;
  undefined1 local_74 [12];
  undefined **local_68;
  undefined1 local_64 [12];
  int local_58 [5];
  uint local_44;
  int local_40 [5];
  uint local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = auStack_d8;
  local_18 = 0xffffffff;
  local_1c = &LAB_41555240;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  cVar4 = FUN_41551310(1,s_binary_42177116);
  if (cVar4 != '\0') {
    uVar10 = param_1[2];
    local_d4 = param_1;
    if (uVar10 - 0x40 < 0x18) {
      local_d0 = uVar10 & 0x1f;
      if (local_d0 == 0) {
LAB_41543b2a:
        unaff_EBX = CONCAT31((int3)(unaff_EBX >> 8),1);
      }
      else {
        local_cc = -local_d0;
        uVar10 = 1;
        unaff_EBX = 0;
        do {
          local_d4[3] = local_d4[3] + 1;
          pbVar2 = (byte *)*local_d4;
          if (pbVar2 == (byte *)local_d4[1]) {
            uVar7 = 0xffffffff;
          }
          else {
            uVar7 = (uint)*pbVar2;
            *local_d4 = pbVar2 + 1;
          }
          local_d4[2] = uVar7;
          cVar4 = FUN_41551310(1,s_binary_42177116);
          if (cVar4 == '\0') break;
          local_c8 = CONCAT31(local_c8._1_3_,*(undefined1 *)(local_d4 + 2));
          puVar3 = *(undefined1 **)(param_2 + 4);
          if (puVar3 == *(undefined1 **)(param_2 + 8)) {
            FUN_412a1180(puVar3,&local_c8);
          }
          else {
            *puVar3 = *(undefined1 *)(local_d4 + 2);
            *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 1;
          }
          unaff_EBX = (uint)(local_d0 <= uVar10);
          iVar6 = local_cc + uVar10;
          uVar10 = uVar10 + 1;
        } while (iVar6 != 0);
      }
      goto LAB_41543b2c;
    }
    switch(uVar10) {
    case 0x58:
      param_1[3] = param_1[3] + 1;
      pbVar2 = (byte *)*param_1;
      if (pbVar2 == (byte *)param_1[1]) {
        uVar10 = 0xffffffff;
      }
      else {
        uVar10 = (uint)*pbVar2;
        *param_1 = pbVar2 + 1;
      }
      param_1[2] = uVar10;
      cVar4 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar4 != '\0') {
        uVar10 = FUN_41552b40(1,*(undefined1 *)(param_1 + 2),param_2);
        goto LAB_41543cb3;
      }
      break;
    case 0x59:
      param_1[3] = param_1[3] + 1;
      pbVar2 = (byte *)*param_1;
      if (pbVar2 == (byte *)param_1[1]) {
        uVar10 = 0xffffffff;
      }
      else {
        uVar10 = (uint)*pbVar2;
        *param_1 = pbVar2 + 1;
      }
      param_1[2] = uVar10;
      cVar4 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      unaff_EBX = 0;
      if (cVar4 == '\0') goto LAB_41543b2c;
      local_d0 = param_1[2];
      if (*(char *)(param_1 + 4) == '\0') {
        local_d0 = 0;
        unaff_EBX = param_1[2];
      }
      pbVar2 = (byte *)*param_1;
      param_1[3] = param_1[3] + 1;
      if (pbVar2 == (byte *)param_1[1]) {
        uVar10 = 0xffffffff;
      }
      else {
        uVar10 = (uint)*pbVar2;
        *param_1 = pbVar2 + 1;
      }
      param_1[2] = uVar10;
      cVar4 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar4 != '\0') {
        uVar10 = param_1[2];
        if (*(char *)(param_1 + 4) != '\0') {
          unaff_EBX = uVar10;
          uVar10 = local_d0;
        }
        uVar10 = FUN_4154a5f0(1,unaff_EBX & 0xff | (uVar10 & 0xff) << 8,param_2);
        goto LAB_41543cb3;
      }
      break;
    case 0x5a:
      local_c8 = 0;
      cVar4 = FUN_41543190(1,&local_c8);
      if (cVar4 != '\0') {
        unaff_EBX = FUN_41554740(1,local_c8,param_2);
        goto LAB_41543b2c;
      }
      break;
    case 0x5b:
      local_c4 = 0;
      local_c8 = 0;
      uVar7 = 0;
      uVar9 = 7;
      uVar10 = 0;
      do {
        param_1[3] = param_1[3] + 1;
        pbVar2 = (byte *)*param_1;
        if (pbVar2 == (byte *)param_1[1]) {
          uVar8 = 0xffffffff;
        }
        else {
          uVar8 = (uint)*pbVar2;
          *param_1 = pbVar2 + 1;
        }
        param_1[2] = uVar8;
        local_d0 = uVar9;
        local_cc = uVar7;
        cVar4 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
        if (cVar4 == '\0') {
          unaff_EBX = 0;
          iVar6 = 0;
          if ((local_cc & 1) == 0) goto LAB_41543b2c;
          break;
        }
        uVar7 = local_d0;
        if (*(char *)(param_1 + 4) == '\0') {
          uVar7 = uVar10;
        }
        *(undefined1 *)((int)&local_c8 + uVar7) = *(undefined1 *)(param_1 + 2);
        bVar11 = 6 < uVar10;
        uVar10 = uVar10 + 1;
        uVar7 = CONCAT31((int3)(uVar7 >> 8),bVar11);
        uVar9 = local_d0 - 1;
        iVar6 = local_c4;
        unaff_EBX = local_c8;
      } while (uVar10 != 8);
      uVar10 = FUN_4154b8f0(1,unaff_EBX,iVar6,param_2);
LAB_41543cb3:
      *unaff_FS_OFFSET = local_20;
      return uVar10;
    default:
      FUN_415516b0(local_40);
      local_d0 = param_1[5];
      local_98 = 6;
      local_94 = 0xf;
      local_a8 = _DAT_4209e550;
      uStack_a0 = uRam4209e558;
      uStack_9c = uRam4209e55c;
      _uStack_a4 = CONCAT22((short)((uint)uRam4209e554 >> 0x10),0x7972);
      local_18 = 1;
      FUN_41433570(local_58,s_expected_length_specification__0_421773d9,local_40);
      local_18 = 2;
      FUN_415487a0(local_90,1,local_58,&local_a8);
      local_18 = 3;
      FUN_41553fa0(&local_78,0x71,local_d4[3],local_90,0);
      *(undefined1 *)(local_d0 + 0x14) = 1;
      if (*(char *)(local_d0 + 0x15) != '\0') {
        FUN_41548560(&local_78);
        local_18 = 4;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_c8,&DAT_421d086c);
      }
      local_78 = &PTR_LAB_42063a60;
      local_68 = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_64);
      local_78 = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_74);
      if (0xf < local_7c) {
        uVar10 = local_7c + 1;
        uVar7 = local_90[0];
        if (0xfff < uVar10) {
          uVar7 = *(uint *)(local_90[0] - 4);
          if (0x1f < (local_90[0] - 4) - uVar7) goto LAB_41543ed5;
          uVar10 = local_7c + 0x24;
        }
        FUN_41da7be5(uVar7,uVar10);
      }
      local_80 = 0;
      local_7c = 0xf;
      local_90[0] = local_90[0] & 0xffffff00;
      if (0xf < local_44) {
        uVar10 = local_44 + 1;
        iVar6 = local_58[0];
        if (0xfff < uVar10) {
          iVar6 = *(int *)(local_58[0] + -4);
          if (0x1f < (uint)((local_58[0] + -4) - iVar6)) goto LAB_41543ed5;
          uVar10 = local_44 + 0x24;
        }
        FUN_41da7be5(iVar6,uVar10);
      }
      if (0xf < local_94) {
        uVar10 = local_94 + 1;
        iVar6 = local_a8;
        if (0xfff < uVar10) {
          iVar6 = *(int *)(local_a8 + -4);
          if (0x1f < (uint)((local_a8 + -4) - iVar6)) goto LAB_41543ed5;
          uVar10 = local_94 + 0x24;
        }
        FUN_41da7be5(iVar6,uVar10);
      }
      if (0xf < local_2c) {
        uVar10 = local_2c + 1;
        iVar6 = local_40[0];
        if (0xfff < uVar10) {
          iVar6 = *(int *)(local_40[0] + -4);
          if (0x1f < (uint)((local_40[0] + -4) - iVar6)) {
LAB_41543ed5:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar10 = local_2c + 0x24;
        }
        FUN_41da7be5(iVar6,uVar10);
      }
      break;
    case 0x5f:
      do {
        local_d4[3] = local_d4[3] + 1;
        pbVar2 = (byte *)*local_d4;
        if (pbVar2 == (byte *)local_d4[1]) {
          local_d4[2] = 0xffffffff;
        }
        else {
          bVar1 = *pbVar2;
          *local_d4 = pbVar2 + 1;
          local_d4[2] = (uint)bVar1;
          if (bVar1 == 0xff) goto LAB_41543b2a;
        }
        local_c8 = 0;
        local_c4 = 0;
        local_c0 = 0;
        local_b4 = 0;
        local_b8 = 0;
        local_b0 = 0;
        local_18 = 0;
        cVar5 = FUN_415438f0(&local_c8);
        cVar4 = '\0';
        if (cVar5 != '\0') {
          local_d0 = CONCAT31(local_d0._1_3_,cVar5);
          FUN_4154ec90(*(undefined4 *)(param_2 + 4),local_c8,local_c4 - local_c8);
          cVar4 = (char)local_d0;
        }
        if (local_c8 != 0) {
          uVar7 = local_c0 - local_c8;
          uVar10 = local_c8;
          if (0xfff < uVar7) {
            uVar10 = *(uint *)(local_c8 - 4);
            if (0x1f < (local_c8 - 4) - uVar10) goto LAB_41543ed5;
            uVar7 = uVar7 + 0x23;
          }
          FUN_41da7be5(uVar10,uVar7);
        }
        unaff_EBX = 0;
      } while (cVar4 != '\0');
      goto LAB_41543b2c;
    }
  }
  unaff_EBX = 0;
LAB_41543b2c:
  *unaff_FS_OFFSET = local_20;
  return unaff_EBX & 0xffffff01;
}
```

## dispatchCborValue · 0x415492e0

Ghidra L20069–20859

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __thiscall FUN_415492e0(undefined4 *param_1,char param_2,int param_3)

{
  byte *pbVar1;
  uint6 uVar2;
  uint6 uVar3;
  uint uVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  float10 fVar10;
  undefined8 local_f0;
  int iStack_e8;
  undefined4 uStack_e4;
  uint local_e0;
  uint local_dc;
  undefined1 local_d8;
  undefined4 *local_c4;
  undefined8 local_c0;
  undefined **local_b0;
  undefined1 local_ac [12];
  undefined8 local_a0;
  undefined4 uStack_98;
  undefined4 uStack_94;
  ushort local_90;
  undefined2 uStack_8e;
  undefined4 uStack_8c;
  uint local_7c;
  int local_78;
  undefined1 uStack_74;
  undefined3 uStack_73;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 local_68;
  uint local_64;
  uint local_60 [4];
  undefined4 local_50;
  uint local_4c;
  double local_48;
  int local_40 [5];
  uint local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_f0;
  local_18 = 0xffffffff;
  local_1c = &LAB_41555200;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  if (param_2 == '\0') {
    uVar6 = param_1[2];
  }
  else {
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar6 = 0xffffffff;
      param_1[2] = 0xffffffff;
    }
    else {
      uVar6 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
      param_1[2] = uVar6;
    }
  }
  uVar9 = local_f0._4_4_;
  uVar2 = local_f0._2_6_;
  uVar4 = local_c0._4_4_;
  uVar3 = local_c0._2_6_;
  switch(uVar6) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
    local_f0 = (ulonglong)uVar6;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    FUN_41546970(&local_f0);
    goto LAB_415494a5;
  case 0x18:
    local_c0 = (double)((ulonglong)local_c0._1_7_ << 8);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415435e0(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(byte)local_c0;
    goto LAB_41549aaa;
  case 0x19:
    local_c0 = (double)((ulonglong)uVar3 << 0x10);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41545260(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(ushort)local_c0;
    goto LAB_41549aaa;
  case 0x1a:
    local_c0 = (double)((ulonglong)uVar4 << 0x20);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41543190(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(undefined **)local_c0;
LAB_41549aaa:
    local_f0 = (ulonglong)uVar6;
LAB_41549b97:
    FUN_41546970(&local_f0);
    goto LAB_41549d2d;
  case 0x1b:
    local_c0 = 0.0;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415442f0(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    local_f0 = (ulonglong)local_c0;
    goto LAB_41549b97;
  default:
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    FUN_415516b0(&local_c0);
    local_a0._0_4_ = param_1[5];
    local_18 = 10;
    local_c4 = param_1;
    FUN_4131bff0(s_not_enough_Lua_stack_space_to_pu_4217912e + 0x36);
    local_18 = 0xb;
    FUN_41433570(&local_78,s_invalid_byte__0x_421774c9,&local_c0);
    local_18 = 0xc;
    FUN_415487a0(&local_90,1,&local_78,local_60);
    local_18 = 0xd;
    FUN_41553fa0(&local_f0,0x70,local_c4[3],&local_90,0);
    local_18 = 0xe;
    iVar7 = FUN_41549290(local_c4[3],&local_c0,&local_f0);
    FUN_41309010();
    FUN_412ce5f0();
    FUN_412ce5f0();
    FUN_412ce5f0();
    FUN_412ce5f0();
    goto LAB_41549d2d;
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
    local_f0 = (ulonglong)(int)(char)('\x1f' - (char)uVar6);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    FUN_41553b30(&local_f0);
    goto LAB_415494a5;
  case 0x38:
    local_c0 = (double)((ulonglong)local_c0._1_7_ << 8);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415435e0(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(byte)local_c0;
    goto LAB_41549b56;
  case 0x39:
    local_c0 = (double)((ulonglong)uVar3 << 0x10);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41545260(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(ushort)local_c0;
    goto LAB_41549b56;
  case 0x3a:
    local_c0 = (double)((ulonglong)uVar4 << 0x20);
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41543190(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    uVar6 = (uint)(undefined **)local_c0;
LAB_41549b56:
    local_f0 = CONCAT44(0xffffffff,~uVar6);
LAB_41549c44:
    FUN_41553b30(&local_f0);
    goto LAB_41549d2d;
  case 0x3b:
    local_c0 = 0.0;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415442f0(1,&local_c0);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    local_f0 = CONCAT44(~local_c0._4_4_,~(uint)(undefined **)local_c0);
    goto LAB_41549c44;
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5f:
    local_f0 = 0;
    iStack_e8 = 0;
    local_dc = 0;
    local_e0 = 0;
    local_d8 = 0;
    local_18 = 0;
    local_c4 = param_1;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415438f0(&local_f0);
    if ((char)iVar7 != '\0') {
      local_a0._0_4_ = iVar7;
      FUN_41550080(&local_f0);
      iVar7 = (uint)local_a0;
    }
    goto LAB_415493c1;
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x6f:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7f:
    local_f0 = 0;
    iStack_e8 = 0;
    uStack_e4 = 0;
    local_e0 = 0;
    local_dc = 0xf;
    local_18 = 1;
    local_c4 = param_1;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_4154e190(&local_f0);
    if ((char)iVar7 != '\0') {
      local_a0._0_4_ = iVar7;
      FUN_4154b9b0(&local_f0);
      iVar7 = (uint)local_a0;
    }
    if (local_dc < 0x10) goto LAB_41549d2d;
    uVar6 = local_dc + 1;
    iVar8 = (uint)local_f0;
    if (0xfff < uVar6) {
      if (0x1f < ((uint)local_f0 + -4) - *(int *)((uint)local_f0 + -4)) goto LAB_41549e5a;
      uVar6 = local_dc + 0x24;
      iVar8 = *(int *)((uint)local_f0 + -4);
    }
    goto LAB_41549467;
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
  case 0x8e:
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
    uVar6 = uVar6 & 0x1f;
    goto LAB_415494b3;
  case 0x98:
    local_f0 = (ulonglong)local_f0._1_7_ << 8;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_415435e0(1,&local_f0);
    if (cVar5 == '\0') break;
    uVar6 = (uint)(byte)local_f0;
    goto LAB_41549c9b;
  case 0x99:
    local_f0 = (ulonglong)uVar2 << 0x10;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_41545260(1,&local_f0);
    if (cVar5 != '\0') {
      uVar6 = (uint)(ushort)local_f0;
      goto LAB_41549c9b;
    }
    break;
  case 0x9a:
    local_f0 = (ulonglong)uVar9 << 0x20;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_41543190(1,&local_f0);
    goto joined_r0x41549c6e;
  case 0x9b:
    local_f0 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_415442f0(1,&local_f0);
joined_r0x41549c6e:
    if (cVar5 != '\0') {
      uVar6 = (uint)local_f0;
LAB_41549c9b:
      iVar7 = FUN_415517a0(uVar6,param_3);
      goto LAB_41549d2d;
    }
    break;
  case 0x9f:
    uVar6 = 0xffffffff;
LAB_415494b3:
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_415517a0(uVar6,param_3);
LAB_415494c6:
    *unaff_FS_OFFSET = local_20;
    return iVar7;
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
  case 0xb3:
  case 0xb4:
  case 0xb5:
  case 0xb6:
  case 0xb7:
    uVar6 = uVar6 & 0x1f;
    goto LAB_415494c1;
  case 0xb8:
    local_f0 = (ulonglong)local_f0._1_7_ << 8;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_415435e0(1,&local_f0);
    if (cVar5 == '\0') break;
    uVar6 = (uint)(byte)local_f0;
    goto LAB_41549c05;
  case 0xb9:
    local_f0 = (ulonglong)uVar2 << 0x10;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_41545260(1,&local_f0);
    if (cVar5 != '\0') {
      uVar6 = (uint)(ushort)local_f0;
      goto LAB_41549c05;
    }
    break;
  case 0xba:
    local_f0 = (ulonglong)uVar9 << 0x20;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_41543190(1,&local_f0);
    goto joined_r0x41549bfa;
  case 0xbb:
    local_f0 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_415442f0(1,&local_f0);
joined_r0x41549bfa:
    if (cVar5 != '\0') {
      uVar6 = (uint)local_f0;
LAB_41549c05:
      iVar7 = FUN_4154f300(uVar6,param_3);
      goto LAB_41549d2d;
    }
    break;
  case 0xbf:
    uVar6 = 0xffffffff;
LAB_415494c1:
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_4154f300(uVar6,param_3);
    goto LAB_415494c6;
  case 0xc6:
  case 199:
  case 200:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
  case 0xd1:
  case 0xd2:
  case 0xd3:
  case 0xd4:
  case 0xd8:
  case 0xd9:
  case 0xda:
  case 0xdb:
    if (param_3 != 2) {
      if (param_3 == 1) {
        local_28 = &stack0xfffffffc;
        local_24 = (undefined1 *)&local_f0;
        switch(uVar6) {
        case 0xd8:
          local_f0 = (ulonglong)local_f0._1_7_ << 8;
          local_28 = &stack0xfffffffc;
          local_24 = (undefined1 *)&local_f0;
          FUN_415435e0(1,&local_f0);
          break;
        case 0xd9:
          local_f0 = (ulonglong)uVar2 << 0x10;
          local_28 = &stack0xfffffffc;
          local_24 = (undefined1 *)&local_f0;
          FUN_41545260(1,&local_f0);
          break;
        case 0xda:
          local_f0 = (ulonglong)uVar9 << 0x20;
          local_28 = &stack0xfffffffc;
          local_24 = (undefined1 *)&local_f0;
          FUN_41543190(1,&local_f0);
          break;
        case 0xdb:
          local_f0 = 0;
          local_28 = &stack0xfffffffc;
          local_24 = (undefined1 *)&local_f0;
          FUN_415442f0(1,&local_f0);
        }
        iVar7 = FUN_415492e0(1,1);
        goto LAB_41549d2d;
      }
      if (param_3 == 0) {
        local_28 = &stack0xfffffffc;
        local_24 = (undefined1 *)&local_f0;
        FUN_415516b0(&local_90);
        local_a0._0_4_ = param_1[5];
        local_68 = 5;
        local_64 = 0xf;
        local_78 = _DAT_4209e5b0;
        uStack_70 = uRam4209e5b8;
        uStack_6c = uRam4209e5bc;
        _uStack_74 = CONCAT31((int3)((uint)uRam4209e5b4 >> 8),0x65);
        local_18 = 2;
        local_c4 = param_1;
        FUN_41433570(local_40,s_invalid_byte__0x_421774c9,&local_90);
        local_18 = 3;
        FUN_415487a0(local_60,1,local_40,&local_78);
        local_18 = 4;
        FUN_41553fa0(&local_c0,0x70,local_c4[3],local_60,0);
        *(undefined1 *)((uint)local_a0 + 0x14) = 1;
        if (*(char *)((uint)local_a0 + 0x15) != '\0') {
          FUN_41548560(&local_c0);
          local_18 = 5;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_f0,&DAT_421d086c);
        }
        local_c0._0_4_ = &PTR_LAB_42063a60;
        local_b0 = &PTR_LAB_4205a0e4;
        ___std_exception_destroy(local_ac);
        local_c0 = (double)CONCAT44(local_c0._4_4_,&PTR_LAB_4205a0e4);
        ___std_exception_destroy((int)&local_c0 + 4);
        if (0xf < local_4c) {
          uVar6 = local_4c + 1;
          uVar9 = local_60[0];
          if (0xfff < uVar6) {
            uVar9 = *(uint *)(local_60[0] - 4);
            if (0x1f < (local_60[0] - 4) - uVar9) goto LAB_41549e5a;
            uVar6 = local_4c + 0x24;
          }
          FUN_41da7be5(uVar9,uVar6);
        }
        local_50 = 0;
        local_4c = 0xf;
        local_60[0] = local_60[0] & 0xffffff00;
        if (0xf < local_2c) {
          uVar6 = local_2c + 1;
          iVar7 = local_40[0];
          if (0xfff < uVar6) {
            iVar7 = *(int *)(local_40[0] + -4);
            if (0x1f < (uint)((local_40[0] + -4) - iVar7)) goto LAB_41549e5a;
            uVar6 = local_2c + 0x24;
          }
          FUN_41da7be5(iVar7,uVar6);
        }
        if (0xf < local_64) {
          uVar6 = local_64 + 1;
          iVar7 = local_78;
          if (0xfff < uVar6) {
            iVar7 = *(int *)(local_78 + -4);
            if (0x1f < (uint)((local_78 + -4) - iVar7)) goto LAB_41549e5a;
            uVar6 = local_64 + 0x24;
          }
          FUN_41da7be5(iVar7,uVar6);
        }
        if (0xf < local_7c) {
          iVar8 = CONCAT22(uStack_8e,local_90);
          uVar6 = local_7c + 1;
          iVar7 = iVar8;
          if (0xfff < uVar6) {
            iVar7 = *(int *)(iVar8 + -4);
            if (0x1f < (uint)((iVar8 + -4) - iVar7)) goto LAB_41549e5a;
            uVar6 = local_7c + 0x24;
          }
          FUN_41da7be5(iVar7,uVar6);
        }
      }
      break;
    }
    local_f0 = 0;
    iStack_e8 = 0;
    local_dc = 0;
    local_e0 = 0;
    local_d8 = 0;
    switch(uVar6) {
    case 0xd8:
      local_c0 = (double)((ulonglong)local_c0._1_7_ << 8);
      local_18 = 6;
      local_c4 = param_1;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_f0;
      FUN_415435e0(1,&local_c0);
      local_e0 = (uint)(byte)local_c0;
      break;
    case 0xd9:
      local_c0 = (double)((ulonglong)uVar3 << 0x10);
      local_18 = 6;
      local_c4 = param_1;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_f0;
      FUN_41545260(1,&local_c0);
      local_e0 = (uint)(ushort)local_c0;
      break;
    case 0xda:
      local_c0 = (double)((ulonglong)uVar4 << 0x20);
      local_18 = 6;
      local_c4 = param_1;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_f0;
      FUN_41543190(1,&local_c0);
      local_e0 = (uint)(undefined **)local_c0;
      break;
    case 0xdb:
      local_c0 = 0.0;
      local_18 = 6;
      local_c4 = param_1;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_f0;
      FUN_415442f0(1,&local_c0);
      local_dc = local_c0._4_4_;
      local_e0 = (uint)(undefined **)local_c0;
      goto LAB_41549da3;
    default:
      local_18 = 6;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_f0;
      iVar7 = FUN_415492e0(1,2);
      goto LAB_415493c1;
    }
    local_dc = 0;
LAB_41549da3:
    local_d8 = 1;
    local_c4[3] = local_c4[3] + 1;
    pbVar1 = (byte *)*local_c4;
    if (pbVar1 == (byte *)local_c4[1]) {
      uVar6 = 0xffffffff;
    }
    else {
      uVar6 = (uint)*pbVar1;
      *local_c4 = pbVar1 + 1;
    }
    local_c4[2] = uVar6;
    cVar5 = FUN_415438f0(&local_f0);
    if (cVar5 == '\0') {
      iVar7 = 0;
    }
    else {
      FUN_41550080(&local_f0);
      iVar7 = 1;
    }
LAB_415493c1:
    if ((uint)local_f0 != 0) {
      uVar6 = iStack_e8 - (uint)local_f0;
      iVar8 = (uint)local_f0;
      if (0xfff < uVar6) {
        iVar8 = *(int *)((uint)local_f0 + -4);
        if (0x1f < ((uint)local_f0 + -4) - iVar8) {
LAB_41549e5a:
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar6 = uVar6 + 0x23;
      }
LAB_41549467:
      FUN_41da7be5(iVar8,uVar6);
    }
    goto LAB_41549d2d;
  case 0xf4:
    local_f0 = (ulonglong)local_f0._1_7_ << 8;
    goto LAB_41549cad;
  case 0xf5:
    local_f0 = CONCAT71(local_f0._1_7_,1);
LAB_41549cad:
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    FUN_41546ce0(&local_f0);
    goto LAB_415494a5;
  case 0xf6:
    local_f0 = (ulonglong)uVar9 << 0x20;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    FUN_4154a4a0(&local_f0);
LAB_415494a5:
    iVar7 = 1;
    goto LAB_41549d2d;
  case 0xf9:
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar6 = 0xffffffff;
    }
    else {
      uVar6 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar6;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar5 != '\0') {
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        local_a0._0_4_ = 0xffffffff;
      }
      else {
        local_a0._0_4_ = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = (uint)local_a0;
      cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar5 != '\0') {
        local_90 = (ushort)(uint)local_a0 & 0xff | (ushort)((uVar6 & 0xff) << 8);
        uStack_8e = 0;
        local_f0 = CONCAT44(local_f0._4_4_,&local_90);
        fVar10 = (float10)FUN_41545300();
        local_48 = (double)fVar10;
        uStack_98 = 0;
        uStack_94 = 0;
        local_a0 = local_48;
        FUN_4131bff0(&DAT_4217f180);
        local_c0 = local_a0;
        if ((short)local_90 < 0) {
          local_c0 = (double)CONCAT44(local_a0._4_4_ ^ uRam42075b74,(uint)local_a0 ^ _DAT_42075b70);
        }
        local_18 = 7;
        FUN_41554ee0(&local_c0);
        FUN_412ce5f0();
        goto LAB_415494a5;
      }
    }
    break;
  case 0xfa:
    local_90 = 0;
    uStack_8e = 0;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41543190(1,&local_90);
    if ((char)iVar7 == '\0') goto LAB_41549d2d;
    local_a0._0_4_ = iVar7;
    FUN_4131bff0(&DAT_4217f180);
    local_c0 = (double)(float)CONCAT22(uStack_8e,local_90);
    local_18 = 8;
    FUN_41554ee0(&local_c0);
    goto LAB_41549b25;
  case 0xfb:
    uStack_8c = 0;
    local_90 = 0;
    uStack_8e = 0;
    local_a0._0_4_ = FUN_415442f0(1,&local_90);
    iVar7 = (uint)local_a0;
    if ((char)(uint)local_a0 == '\0') goto LAB_41549d2d;
    FUN_4131bff0(&DAT_4217f180);
    local_c0 = (double)CONCAT44(uStack_8c,CONCAT22(uStack_8e,local_90));
    local_18 = 9;
    FUN_41554ee0(&local_c0);
LAB_41549b25:
    FUN_412ce5f0();
    iVar7 = (uint)local_a0;
    goto LAB_41549d2d;
  case 0xffffffff:
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_f0;
    iVar7 = FUN_41551310(1,s_not_enough_Lua_stack_space_to_pu_4217912e + 0x36);
    goto LAB_415494c6;
  }
  iVar7 = 0;
LAB_41549d2d:
  *unaff_FS_OFFSET = local_20;
  return iVar7;
}
```

## readTextString · 0x4154e190

Ghidra L21301–21657

```cpp
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_4154e190(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  byte bVar2;
  byte *pbVar3;
  undefined4 ******ppppppuVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  undefined4 *******pppppppuVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 *******unaff_EBX;
  undefined4 *puVar12;
  uint uVar13;
  undefined4 ******ppppppuVar14;
  uint uVar15;
  int *unaff_FS_OFFSET;
  bool bVar16;
  int local_cc [5];
  uint local_b8;
  int local_b4 [5];
  uint local_a0;
  undefined **local_9c;
  undefined1 local_98 [12];
  undefined **local_8c;
  undefined1 local_88 [12];
  uint local_7c [4];
  undefined4 local_6c;
  uint local_68;
  int local_64;
  undefined2 uStack_60;
  undefined2 uStack_5e;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  uint local_50;
  int local_4c;
  undefined4 *******local_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  uint local_38;
  uint local_34;
  uint local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_cc;
  local_14 = 0xffffffff;
  local_18 = &LAB_41555260;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
  if (cVar5 != '\0') {
    uVar15 = param_1[2];
    local_24 = param_1;
    if (uVar15 - 0x60 < 0x18) {
      local_28 = uVar15 & 0x1f;
      if (local_28 == 0) {
LAB_4154e420:
        unaff_EBX = (undefined4 *******)CONCAT31((int3)((uint)unaff_EBX >> 8),1);
      }
      else {
        local_4c = -local_28;
        uVar15 = 1;
        unaff_EBX = (undefined4 *******)0x0;
        do {
          local_24[3] = local_24[3] + 1;
          pbVar3 = (byte *)*local_24;
          if (pbVar3 == (byte *)local_24[1]) {
            uVar8 = 0xffffffff;
          }
          else {
            uVar8 = (uint)*pbVar3;
            *local_24 = pbVar3 + 1;
          }
          local_24[2] = uVar8;
          cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
          if (cVar5 == '\0') break;
          cVar5 = *(char *)(local_24 + 2);
          uVar8 = param_2[4];
          if (uVar8 < (uint)param_2[5]) {
            unaff_EBX = (undefined4 *******)(uVar8 + 1);
            param_2[4] = unaff_EBX;
            puVar12 = param_2;
            if (0xf < (uint)param_2[5]) {
              puVar12 = (undefined4 *)*param_2;
            }
            *(char *)((int)puVar12 + uVar8) = cVar5;
            *(undefined1 *)((int)puVar12 + uVar8 + 1) = 0;
          }
          else {
            FUN_41312570(1,(uint)local_48 & 0xff,(int)cVar5);
          }
          unaff_EBX = (undefined4 *******)CONCAT31((int3)((uint)unaff_EBX >> 8),local_28 <= uVar15);
          iVar7 = local_4c + uVar15;
          uVar15 = uVar15 + 1;
        } while (iVar7 != 0);
      }
      goto LAB_4154e422;
    }
    switch(uVar15) {
    case 0x78:
      param_1[3] = param_1[3] + 1;
      pbVar3 = (byte *)*param_1;
      if (pbVar3 == (byte *)param_1[1]) {
        uVar15 = 0xffffffff;
      }
      else {
        uVar15 = (uint)*pbVar3;
        *param_1 = pbVar3 + 1;
      }
      param_1[2] = uVar15;
      cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar5 != '\0') {
        uVar15 = FUN_4154dc90(1,*(undefined1 *)(param_1 + 2),param_2);
        goto LAB_4154e599;
      }
      break;
    case 0x79:
      param_1[3] = param_1[3] + 1;
      pbVar3 = (byte *)*param_1;
      if (pbVar3 == (byte *)param_1[1]) {
        uVar15 = 0xffffffff;
      }
      else {
        uVar15 = (uint)*pbVar3;
        *param_1 = pbVar3 + 1;
      }
      param_1[2] = uVar15;
      cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      unaff_EBX = (undefined4 *******)0x0;
      if (cVar5 == '\0') goto LAB_4154e422;
      ppppppuVar14 = (undefined4 ******)param_1[2];
      if (*(char *)(param_1 + 4) == '\0') {
        ppppppuVar14 = (undefined4 ******)0x0;
        unaff_EBX = (undefined4 *******)param_1[2];
      }
      pbVar3 = (byte *)*param_1;
      param_1[3] = param_1[3] + 1;
      if (pbVar3 == (byte *)param_1[1]) {
        uVar15 = 0xffffffff;
      }
      else {
        uVar15 = (uint)*pbVar3;
        *param_1 = pbVar3 + 1;
      }
      param_1[2] = uVar15;
      cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar5 != '\0') {
        ppppppuVar4 = (undefined4 ******)param_1[2];
        if (*(char *)(param_1 + 4) != '\0') {
          unaff_EBX = (undefined4 *******)ppppppuVar4;
          ppppppuVar4 = ppppppuVar14;
        }
        uVar15 = FUN_4154f200(1,(uint)unaff_EBX & 0xff | ((uint)ppppppuVar4 & 0xff) << 8,param_2);
        goto LAB_4154e599;
      }
      break;
    case 0x7a:
      local_48 = (undefined4 *******)0x0;
      cVar5 = FUN_41543190(1,&local_48);
      if (cVar5 != '\0') {
        unaff_EBX = (undefined4 *******)FUN_41551130(1,local_48,param_2);
        goto LAB_4154e422;
      }
      break;
    case 0x7b:
      uStack_44 = 0;
      local_48 = (undefined4 *******)0x0;
      uVar8 = 0;
      uVar13 = 7;
      uVar15 = 0;
      do {
        param_1[3] = param_1[3] + 1;
        pbVar3 = (byte *)*param_1;
        if (pbVar3 == (byte *)param_1[1]) {
          uVar10 = 0xffffffff;
        }
        else {
          uVar10 = (uint)*pbVar3;
          *param_1 = pbVar3 + 1;
        }
        param_1[2] = uVar10;
        local_28 = uVar8;
        cVar5 = FUN_41551310(1,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
        if (cVar5 == '\0') {
          unaff_EBX = (undefined4 *******)0x0;
          uVar11 = 0;
          if ((local_28 & 1) == 0) goto LAB_4154e422;
          break;
        }
        uVar8 = uVar13;
        if (*(char *)(param_1 + 4) == '\0') {
          uVar8 = uVar15;
        }
        *(undefined1 *)((int)&local_48 + uVar8) = *(undefined1 *)(param_1 + 2);
        bVar16 = 6 < uVar15;
        uVar15 = uVar15 + 1;
        uVar8 = (uint)bVar16;
        uVar13 = uVar13 - 1;
        uVar11 = uStack_44;
        unaff_EBX = local_48;
      } while (uVar15 != 8);
      uVar15 = FUN_415443a0(1,unaff_EBX,uVar11,param_2);
LAB_4154e599:
      *unaff_FS_OFFSET = local_1c;
      return uVar15;
    default:
      FUN_415516b0(local_cc);
      local_28 = param_1[5];
      local_54 = 6;
      local_50 = 0xf;
      local_64 = _DAT_4209e5a0;
      uStack_5c = uRam4209e5a8;
      uStack_58 = uRam4209e5ac;
      _uStack_60 = CONCAT22((short)((uint)uRam4209e5a4 >> 0x10),0x676e);
      local_14 = 1;
      FUN_41433570(local_b4,s_expected_length_specification__0_4217737f,local_cc);
      local_14 = 2;
      FUN_415487a0(local_7c,1,local_b4,&local_64);
      local_14 = 3;
      FUN_41553fa0(&local_9c,0x71,local_24[3],local_7c,0);
      *(undefined1 *)(local_28 + 0x14) = 1;
      if (*(char *)(local_28 + 0x15) != '\0') {
        FUN_41548560(&local_9c);
        local_14 = 4;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_48,&DAT_421d086c);
      }
      local_9c = &PTR_LAB_42063a60;
      local_8c = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_88);
      local_9c = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_98);
      if (0xf < local_68) {
        uVar15 = local_68 + 1;
        uVar8 = local_7c[0];
        if (0xfff < uVar15) {
          uVar8 = *(uint *)(local_7c[0] - 4);
          if (0x1f < (local_7c[0] - 4) - uVar8) goto LAB_4154e7c1;
          uVar15 = local_68 + 0x24;
        }
        FUN_41da7be5(uVar8,uVar15);
      }
      local_6c = 0;
      local_68 = 0xf;
      local_7c[0] = local_7c[0] & 0xffffff00;
      if (0xf < local_a0) {
        uVar15 = local_a0 + 1;
        iVar7 = local_b4[0];
        if (0xfff < uVar15) {
          iVar7 = *(int *)(local_b4[0] + -4);
          if (0x1f < (uint)((local_b4[0] + -4) - iVar7)) goto LAB_4154e7c1;
          uVar15 = local_a0 + 0x24;
        }
        FUN_41da7be5(iVar7,uVar15);
      }
      if (0xf < local_50) {
        uVar15 = local_50 + 1;
        iVar7 = local_64;
        if (0xfff < uVar15) {
          iVar7 = *(int *)(local_64 + -4);
          if (0x1f < (uint)((local_64 + -4) - iVar7)) goto LAB_4154e7c1;
          uVar15 = local_50 + 0x24;
        }
        FUN_41da7be5(iVar7,uVar15);
      }
      if (0xf < local_b8) {
        uVar15 = local_b8 + 1;
        iVar7 = local_cc[0];
        if (0xfff < uVar15) {
          iVar7 = *(int *)(local_cc[0] + -4);
          if (0x1f < (uint)((local_cc[0] + -4) - iVar7)) {
LAB_4154e7c1:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar15 = local_b8 + 0x24;
        }
        FUN_41da7be5(iVar7,uVar15);
      }
      break;
    case 0x7f:
      do {
        local_24[3] = local_24[3] + 1;
        pbVar3 = (byte *)*local_24;
        if (pbVar3 == (byte *)local_24[1]) {
          local_24[2] = 0xffffffff;
        }
        else {
          bVar2 = *pbVar3;
          *local_24 = pbVar3 + 1;
          local_24[2] = (uint)bVar2;
          if (bVar2 == 0xff) goto LAB_4154e420;
        }
        local_48 = (undefined4 *******)0x0;
        uStack_44 = 0;
        uStack_40 = 0;
        uStack_3c = 0;
        local_38 = 0;
        local_34 = 0xf;
        local_14 = 0;
        cVar6 = FUN_4154e190(&local_48);
        cVar5 = '\0';
        if (cVar6 != '\0') {
          local_28 = CONCAT31(local_28._1_3_,cVar6);
          pppppppuVar9 = &local_48;
          if (0xf < local_34) {
            pppppppuVar9 = local_48;
          }
          iVar7 = param_2[4];
          if ((uint)(param_2[5] - iVar7) < local_38) {
            FUN_412b5500(local_38,(uint)local_9c & 0xff,pppppppuVar9,local_38);
            cVar5 = (char)local_28;
          }
          else {
            iVar1 = iVar7 + local_38;
            param_2[4] = iVar1;
            puVar12 = param_2;
            if (0xf < (uint)param_2[5]) {
              puVar12 = (undefined4 *)*param_2;
            }
            FUN_4200c9a0(iVar7 + (int)puVar12,pppppppuVar9,local_38);
            *(undefined1 *)((int)puVar12 + iVar1) = 0;
            cVar5 = (char)local_28;
          }
        }
        if (0xf < local_34) {
          uVar15 = local_34 + 1;
          pppppppuVar9 = local_48;
          if (0xfff < uVar15) {
            pppppppuVar9 = (undefined4 *******)local_48[-1];
            if (0x1f < (uint)((int)local_48 + (-4 - (int)pppppppuVar9))) goto LAB_4154e7c1;
            uVar15 = local_34 + 0x24;
          }
          FUN_41da7be5(pppppppuVar9,uVar15);
        }
        unaff_EBX = (undefined4 *******)0x0;
      } while (cVar5 != '\0');
      goto LAB_4154e422;
    }
  }
  unaff_EBX = (undefined4 *******)0x0;
LAB_4154e422:
  *unaff_FS_OFFSET = local_1c;
  return (uint)unaff_EBX & 0xffffff01;
}
```
