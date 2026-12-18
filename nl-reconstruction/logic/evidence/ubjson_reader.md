# ubjson_reader

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## readHighPrecisionNumber · 0x4154bcd0

Ghidra L17882–18209

```cpp
uint __fastcall FUN_4154bcd0(undefined4 *param_1)

{
  byte *pbVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char cVar5;
  uint uVar6;
  lconv *plVar7;
  int iVar8;
  char *pcVar9;
  uint uVar10;
  uint uVar11;
  int *unaff_FS_OFFSET;
  undefined1 auStack_170 [8];
  undefined4 *local_168;
  uint local_164;
  int local_160;
  undefined1 *puStack_15c;
  undefined1 *local_158;
  uint local_154;
  char *local_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined4 local_140;
  uint local_13c;
  uint local_130 [4];
  undefined4 local_120;
  uint local_11c;
  uint local_118 [4];
  undefined4 local_108;
  uint local_104;
  undefined **local_100;
  undefined1 local_fc [12];
  undefined **local_f0;
  undefined1 local_ec [12];
  undefined8 local_e0 [4];
  undefined8 local_c0;
  undefined1 local_b8;
  undefined4 local_b4;
  undefined1 local_b0;
  undefined4 local_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  int iStack_a0;
  undefined4 local_9c;
  int iStack_98;
  uint uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 local_84;
  uint local_80;
  undefined1 *local_7c;
  undefined4 local_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 local_68;
  undefined4 uStack_64;
  int local_60;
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
  local_24 = auStack_170;
  local_18 = 0xffffffff;
  local_1c = &LAB_41555380;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_154 = 0;
  cVar5 = FUN_41550370(&local_154);
  uVar11 = 0;
  if (cVar5 == '\0') goto LAB_4154c25c;
  local_160 = 0;
  puStack_15c = (undefined1 *)0x0;
  local_158 = (undefined1 *)0x0;
  local_168 = param_1;
  while (uVar11 < local_154) {
    local_168[3] = local_168[3] + 1;
    pbVar1 = (byte *)*local_168;
    if (pbVar1 == (byte *)local_168[1]) {
      uVar6 = 0xffffffff;
    }
    else {
      uVar6 = (uint)*pbVar1;
      *local_168 = pbVar1 + 1;
    }
    local_168[2] = uVar6;
    local_18 = 0;
    local_164 = uVar11;
    cVar5 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar5 == '\0') {
      uVar11 = 0;
      goto LAB_4154c229;
    }
    local_c0 = CONCAT71(local_c0._1_7_,*(undefined1 *)(local_168 + 2));
    if (puStack_15c == local_158) {
      FUN_412a1180(puStack_15c,&local_c0);
    }
    else {
      *puStack_15c = *(undefined1 *)(local_168 + 2);
      puStack_15c = puStack_15c + 1;
    }
    uVar11 = local_164 + 1;
  }
  local_c0 = CONCAT44(puStack_15c,local_160);
  local_b8 = 0;
  local_b4 = 0xffffffff;
  local_b0 = 0;
  local_ac = 0;
  uStack_a8 = 0;
  uStack_a4 = 0;
  iStack_a0 = 0;
  local_9c = 0;
  iStack_98 = 0;
  uStack_94 = 0;
  uStack_90 = 0;
  uStack_8c = 0;
  uStack_88 = 0;
  local_84 = 0;
  local_80 = 0xf;
  local_7c = &DAT_4217f180;
  local_78 = 0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_6c = 0;
  uStack_64 = 0;
  local_68 = 0;
  plVar7 = _localeconv();
  if (plVar7->decimal_point == (char *)0x0) {
    local_60 = 0x2e;
  }
  else {
    local_60 = (int)*plVar7->decimal_point;
  }
  local_18 = 1;
  local_164 = FUN_41548ea0();
  FUN_41543fd0(local_40);
  local_18 = 2;
  iVar8 = FUN_41548ea0();
  if (iVar8 == 0xf) {
    if (local_164 == 5) {
      local_e0[0] = CONCAT44(uStack_6c,uStack_70);
      FUN_41546970(local_e0);
    }
    else if (local_164 == 7) {
      local_e0[0] = CONCAT44(uStack_64,local_68);
      FUN_41554ee0(local_e0);
    }
    else {
      if (local_164 != 6) {
        local_164 = local_168[5];
        local_150 = (char *)0x0;
        uStack_14c = 0;
        uStack_148 = 0;
        uStack_144 = 0;
        local_140 = 0;
        local_13c = 0xf;
        local_150 = (char *)__2_YAPAXI_Z(0x20);
        local_140 = 0x15;
        local_13c = 0x1f;
        *(ulonglong *)(local_150 + 0xd) =
             CONCAT53(s_high_precision_number_421785b8._16_5_,
                      s_high_precision_number_421785b8._13_3_);
        uVar4 = s_high_precision_number_421785b8._12_4_;
        uVar3 = s_high_precision_number_421785b8._8_4_;
        uVar2 = s_high_precision_number_421785b8._4_4_;
        *(undefined4 *)local_150 = s_high_precision_number_421785b8._0_4_;
        *(undefined4 *)(local_150 + 4) = uVar2;
        *(undefined4 *)(local_150 + 8) = uVar3;
        *(undefined4 *)(local_150 + 0xc) = uVar4;
        local_150[0x15] = '\0';
        local_18 = 3;
        FUN_41543fd0(local_58);
        local_18 = 4;
        FUN_41433570(local_130,s_invalid_number_text__4217be01,local_58);
        local_18 = 5;
        FUN_415487a0(local_118,3,local_130,&local_150);
        local_18 = 6;
        FUN_41553fa0(&local_100,0x73,local_168[3],local_118,0);
        *(undefined1 *)(local_164 + 0x14) = 1;
        if (*(char *)(local_164 + 0x15) != '\0') {
          FUN_41548560(&local_100);
          local_18 = 7;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_e0,&DAT_421d086c);
        }
        local_100 = &PTR_LAB_42063a60;
        local_f0 = &PTR_LAB_4205a0e4;
        ___std_exception_destroy(local_ec);
        local_100 = &PTR_LAB_4205a0e4;
        ___std_exception_destroy(local_fc);
        if (0xf < local_104) {
          uVar11 = local_104 + 1;
          uVar6 = local_118[0];
          if (0xfff < uVar11) {
            uVar6 = *(uint *)(local_118[0] - 4);
            if (0x1f < (local_118[0] - 4) - uVar6) goto LAB_4154c365;
            uVar11 = local_104 + 0x24;
          }
          FUN_41da7be5(uVar6,uVar11);
        }
        local_108 = 0;
        local_104 = 0xf;
        local_118[0] = local_118[0] & 0xffffff00;
        if (0xf < local_11c) {
          uVar11 = local_11c + 1;
          uVar6 = local_130[0];
          if (0xfff < uVar11) {
            uVar6 = *(uint *)(local_130[0] - 4);
            if (0x1f < (local_130[0] - 4) - uVar6) goto LAB_4154c365;
            uVar11 = local_11c + 0x24;
          }
          FUN_41da7be5(uVar6,uVar11);
        }
        local_120 = 0;
        local_11c = 0xf;
        local_130[0] = local_130[0] & 0xffffff00;
        if (0xf < local_44) {
          uVar11 = local_44 + 1;
          iVar8 = local_58[0];
          if (0xfff < uVar11) {
            iVar8 = *(int *)(local_58[0] + -4);
            if (0x1f < (uint)((local_58[0] + -4) - iVar8)) goto LAB_4154c365;
            uVar11 = local_44 + 0x24;
          }
          FUN_41da7be5(iVar8,uVar11);
        }
        if (0xf < local_13c) {
          uVar11 = local_13c + 1;
          pcVar9 = local_150;
          if (0xfff < uVar11) {
            pcVar9 = *(char **)(local_150 + -4);
            if ((char *)0x1f < local_150 + (-4 - (int)pcVar9)) goto LAB_4154c365;
            uVar11 = local_13c + 0x24;
          }
          FUN_41da7be5(pcVar9,uVar11);
        }
        uVar11 = 0;
        goto LAB_4154c159;
      }
      local_e0[0] = CONCAT44(uStack_74,local_78);
      FUN_41553b30(local_e0);
    }
    uVar11 = CONCAT31((int3)(uVar11 >> 8),1);
  }
  else {
    local_164 = local_168[5];
    FUN_4131bff0(s_high_precision_number_421785b8);
    local_18 = 8;
    FUN_41543fd0(local_130);
    local_18 = 9;
    FUN_41433570(&local_150,s_invalid_number_text__4217be01,local_130);
    local_18 = 10;
    FUN_415487a0(&local_100,3,&local_150,local_118);
    local_18 = 0xb;
    FUN_41553fa0(local_e0,0x73,local_168[3],&local_100,0);
    local_18 = 0xc;
    uVar11 = FUN_41549290(local_168[3],local_40,local_e0);
    FUN_41309010();
    FUN_412ce5f0();
    FUN_412ce5f0();
    FUN_412ce5f0();
    FUN_412ce5f0();
  }
LAB_4154c159:
  if (0xf < local_2c) {
    uVar6 = local_2c + 1;
    iVar8 = local_40[0];
    if (0xfff < uVar6) {
      iVar8 = *(int *)(local_40[0] + -4);
      if (0x1f < (uint)((local_40[0] + -4) - iVar8)) goto LAB_4154c365;
      uVar6 = local_2c + 0x24;
    }
    FUN_41da7be5(iVar8,uVar6);
  }
  if (0xf < local_80) {
    uVar6 = local_80 + 1;
    uVar10 = uStack_94;
    if (0xfff < uVar6) {
      uVar10 = *(uint *)(uStack_94 - 4);
      if (0x1f < (uStack_94 - 4) - uVar10) goto LAB_4154c365;
      uVar6 = local_80 + 0x24;
    }
    FUN_41da7be5(uVar10,uVar6);
  }
  local_84 = 0;
  local_80 = 0xf;
  uStack_94 = uStack_94 & 0xffffff00;
  if (iStack_a0 != 0) {
    uVar6 = iStack_98 - iStack_a0;
    iVar8 = iStack_a0;
    if (0xfff < uVar6) {
      iVar8 = *(int *)(iStack_a0 + -4);
      if (0x1f < (uint)((iStack_a0 + -4) - iVar8)) goto LAB_4154c365;
      uVar6 = uVar6 + 0x23;
    }
    FUN_41da7be5(iVar8,uVar6);
  }
LAB_4154c229:
  if (local_160 != 0) {
    uVar6 = (int)local_158 - local_160;
    iVar8 = local_160;
    if (0xfff < uVar6) {
      iVar8 = *(int *)(local_160 + -4);
      if (0x1f < (uint)((local_160 + -4) - iVar8)) {
LAB_4154c365:
                    /* WARNING: Subroutine does not return */
        FUN_42028cef();
      }
      uVar6 = uVar6 + 0x23;
    }
    FUN_41da7be5(iVar8,uVar6);
  }
LAB_4154c25c:
  *unaff_FS_OFFSET = local_20;
  return uVar11;
}
```

## dispatchUbjsonValue · 0x4154cb70

Ghidra L10920–11389

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_4154cb70(undefined4 *param_1,undefined4 param_2)

{
  byte *pbVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  float fVar7;
  ushort uVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  bool bVar10;
  undefined1 auStack_e0 [8];
  undefined4 *local_d8;
  uint local_d4;
  uint local_d0;
  int iStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 local_c0;
  uint local_bc;
  uint local_ac;
  undefined8 local_a8;
  undefined **local_98;
  undefined1 local_94 [12];
  int local_88;
  undefined1 uStack_84;
  undefined3 uStack_83;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 local_78;
  uint local_74;
  uint local_70 [4];
  undefined4 local_60;
  uint local_5c;
  float local_58 [5];
  uint local_44;
  int local_40 [5];
  uint local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = auStack_e0;
  local_18 = 0xffffffff;
  local_1c = &LAB_41555270;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_d8 = param_1;
  switch(param_2) {
  default:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    FUN_415516b0(local_58);
    local_d4 = param_1[5];
    local_78 = 5;
    local_74 = 0xf;
    local_88 = _DAT_4209e5b0;
    uStack_80 = uRam4209e5b8;
    uStack_7c = uRam4209e5bc;
    _uStack_84 = CONCAT31((int3)((uint)uRam4209e5b4 >> 8),0x65);
    local_18 = 9;
    FUN_41433570(local_40,s_invalid_byte__0x_421774c9,local_58);
    local_18 = 10;
    FUN_415487a0(local_70,3,local_40,&local_88);
    local_18 = 0xb;
    FUN_41553fa0(&local_a8,0x70,local_d8[3],local_70,0);
    *(undefined1 *)(local_d4 + 0x14) = 1;
    if (*(char *)(local_d4 + 0x15) != '\0') {
      FUN_41548560(&local_a8);
      local_18 = 0xc;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_d0,&DAT_421d086c);
    }
    local_a8._0_4_ = &PTR_LAB_42063a60;
    local_98 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_94);
    local_a8 = (double)CONCAT44(local_a8._4_4_,&PTR_LAB_4205a0e4);
    ___std_exception_destroy((int)&local_a8 + 4);
    if (0xf < local_5c) {
      uVar5 = local_5c + 1;
      uVar4 = local_70[0];
      if (0xfff < uVar5) {
        uVar4 = *(uint *)(local_70[0] - 4);
        if (0x1f < (local_70[0] - 4) - uVar4) goto LAB_4154d3f4;
        uVar5 = local_5c + 0x24;
      }
      FUN_41da7be5(uVar4,uVar5);
    }
    local_60 = 0;
    local_5c = 0xf;
    local_70[0] = local_70[0] & 0xffffff00;
    if (0xf < local_2c) {
      uVar5 = local_2c + 1;
      iVar6 = local_40[0];
      if (0xfff < uVar5) {
        iVar6 = *(int *)(local_40[0] + -4);
        if (0x1f < (uint)((local_40[0] + -4) - iVar6)) goto LAB_4154d3f4;
        uVar5 = local_2c + 0x24;
      }
      FUN_41da7be5(iVar6,uVar5);
    }
    if (0xf < local_74) {
      uVar5 = local_74 + 1;
      iVar6 = local_88;
      if (0xfff < uVar5) {
        iVar6 = *(int *)(local_88 + -4);
        if (0x1f < (uint)((local_88 + -4) - iVar6)) goto LAB_4154d3f4;
        uVar5 = local_74 + 0x24;
      }
      FUN_41da7be5(iVar6,uVar5);
    }
    if (0xf < local_44) {
      uVar5 = local_44 + 1;
      fVar7 = local_58[0];
      if (0xfff < uVar5) {
        fVar7 = *(float *)((int)local_58[0] + -4);
        if (0x1f < (uint)(((int)local_58[0] + -4) - (int)fVar7)) {
LAB_4154d3f4:
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar5 = local_44 + 0x24;
      }
      FUN_41da7be5(fVar7,uVar5);
    }
    break;
  case 0x43:
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar5 = 0xffffffff;
    }
    else {
      uVar5 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar5;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    cVar2 = FUN_41551310(3,&DAT_42178608);
    if (cVar2 != '\0') {
      if (0x7f < (int)param_1[2]) {
        FUN_415516b0(&local_a8);
        local_d4 = param_1[5];
        local_18 = 2;
        FUN_4131bff0(&DAT_42178608);
        local_18 = 3;
        FUN_41433570(&local_88,s_byte_after__C__must_be_in_range_0_42177303,&local_a8);
        local_18 = 4;
        FUN_415487a0(local_58,3,&local_88,local_70);
        local_18 = 5;
        FUN_41553fa0(&local_d0,0x71,local_d8[3],local_58,0);
        local_18 = 6;
        uVar5 = FUN_41549290(local_d8[3],&local_a8,&local_d0);
        FUN_41309010();
        FUN_412ce5f0();
        FUN_412ce5f0();
        FUN_412ce5f0();
        FUN_412ce5f0();
        goto LAB_4154d2a9;
      }
      iStack_cc = 0;
      uStack_c8 = 0;
      uStack_c4 = 0;
      local_c0 = 1;
      local_bc = 0xf;
      local_d0 = param_1[2] & 0xff;
      local_18 = 7;
      FUN_4154b9b0(&local_d0);
      if (0xf < local_bc) {
        uVar5 = local_bc + 1;
        uVar4 = local_d0;
        if (0xfff < uVar5) {
          uVar4 = *(uint *)(local_d0 - 4);
          if (0x1f < (local_d0 - 4) - uVar4) goto LAB_4154d3f4;
          uVar5 = local_bc + 0x24;
        }
        FUN_41da7be5(uVar4,uVar5);
      }
      goto LAB_4154d2a7;
    }
    break;
  case 0x44:
    iStack_cc = 0;
    local_d0 = 0;
    uVar4 = 0;
    uVar9 = 7;
    uVar5 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    do {
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar3 = 0xffffffff;
      }
      else {
        uVar3 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar3;
      local_d4 = uVar9;
      local_ac = uVar4;
      cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar2 == '\0') {
        uVar3 = 0;
        iVar6 = 0;
        if ((local_ac & 1) == 0) goto LAB_4154d254;
        break;
      }
      uVar4 = local_d4;
      if (*(char *)(param_1 + 4) == '\0') {
        uVar4 = uVar5;
      }
      *(undefined1 *)((int)&local_d0 + uVar4) = *(undefined1 *)(param_1 + 2);
      bVar10 = 6 < uVar5;
      uVar5 = uVar5 + 1;
      uVar4 = CONCAT31((int3)(uVar4 >> 8),bVar10);
      uVar9 = local_d4 - 1;
      uVar3 = local_d0;
      iVar6 = iStack_cc;
    } while (uVar5 != 8);
    local_d0 = 0;
    iStack_cc = 0;
    uStack_c8 = 0;
    uStack_c4 = 0;
    local_c0 = 0;
    local_bc = 0xf;
    local_a8 = (double)CONCAT44(iVar6,uVar3);
    local_18 = 1;
    FUN_41554ee0(&local_a8);
    goto LAB_4154d2a7;
  case 0x46:
    local_d0 = (uint)local_d0._1_3_ << 8;
    goto LAB_4154d066;
  case 0x48:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    uVar5 = FUN_4154bcd0();
    goto LAB_4154cffb;
  case 0x49:
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar5 = 0xffffffff;
    }
    else {
      uVar5 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar5;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    uVar5 = 0;
    if (cVar2 == '\0') goto LAB_4154d2a9;
    local_d4 = uVar5;
    uVar5 = param_1[2];
    if (*(char *)(param_1 + 4) == '\0') {
      uVar5 = 0;
      local_d4 = param_1[2];
    }
    pbVar1 = (byte *)*param_1;
    param_1[3] = param_1[3] + 1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar4 = 0xffffffff;
    }
    else {
      uVar4 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar4;
    cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar2 != '\0') {
      uVar4 = param_1[2];
      uVar8 = (ushort)local_d4;
      if (*(char *)(param_1 + 4) != '\0') {
        uVar8 = (ushort)uVar4;
        uVar4 = uVar5;
      }
      local_d0 = (uint)(short)(uVar8 & 0xff | (ushort)(uVar4 << 8));
      goto LAB_4154cdbd;
    }
    break;
  case 0x4c:
    iStack_cc = 0;
    local_d0 = 0;
    uVar4 = 0;
    uVar9 = 7;
    uVar5 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    do {
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar3 = 0xffffffff;
      }
      else {
        uVar3 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar3;
      local_d4 = uVar9;
      local_ac = uVar4;
      cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar2 == '\0') {
        uVar5 = 0;
        iStack_cc = 0;
        local_d0 = uVar5;
        if ((local_ac & 1) == 0) goto LAB_4154d2a9;
        break;
      }
      uVar4 = local_d4;
      if (*(char *)(param_1 + 4) == '\0') {
        uVar4 = uVar5;
      }
      *(undefined1 *)((int)&local_d0 + uVar4) = *(undefined1 *)(param_1 + 2);
      bVar10 = 6 < uVar5;
      uVar5 = uVar5 + 1;
      uVar4 = CONCAT31((int3)(uVar4 >> 8),bVar10);
      uVar9 = local_d4 - 1;
    } while (uVar5 != 8);
LAB_4154d29e:
    FUN_41553b30(&local_d0);
    goto LAB_4154d2a7;
  case 0x53:
    local_d0 = 0;
    iStack_cc = 0;
    uStack_c8 = 0;
    uStack_c4 = 0;
    local_c0 = 0;
    local_bc = 0xf;
    local_18 = 8;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    uVar5 = FUN_41551f60(&local_d0,1);
    if ((char)uVar5 != '\0') {
      local_d4 = uVar5;
      FUN_4154b9b0(&local_d0);
      uVar5 = local_d4;
    }
    if (0xf < local_bc) {
      uVar4 = local_bc + 1;
      uVar9 = local_d0;
      if (0xfff < uVar4) {
        uVar9 = *(uint *)(local_d0 - 4);
        if (0x1f < (local_d0 - 4) - uVar9) goto LAB_4154d3f4;
        uVar4 = local_bc + 0x24;
      }
      FUN_41da7be5(uVar9,uVar4);
    }
    goto LAB_4154d2a9;
  case 0x54:
    local_d0 = CONCAT31(local_d0._1_3_,1);
LAB_4154d066:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    FUN_41546ce0(&local_d0);
    goto LAB_4154d2a7;
  case 0x55:
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar5 = 0xffffffff;
    }
    else {
      uVar5 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar5;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar2 != '\0') {
      local_d0 = (uint)*(byte *)(param_1 + 2);
      iStack_cc = 0;
      FUN_41546970(&local_d0);
      goto LAB_4154d2a7;
    }
    break;
  case 0x5a:
    local_d0 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    FUN_4154a4a0(&local_d0);
LAB_4154d2a7:
    uVar5 = 1;
    goto LAB_4154d2a9;
  case 0x5b:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    uVar5 = FUN_41548960();
    goto LAB_4154cffb;
  case 100:
    local_58[0] = 0.0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    local_d4 = FUN_41543190(3,local_58);
    uVar5 = local_d4;
    if ((char)local_d4 != '\0') {
      local_d0 = 0;
      iStack_cc = 0;
      uStack_c8 = 0;
      uStack_c4 = 0;
      local_c0 = 0;
      local_bc = 0xf;
      local_a8 = (double)local_58[0];
      local_18 = 0;
      FUN_41554ee0(&local_a8);
      uVar5 = local_d4;
    }
    goto LAB_4154d2a9;
  case 0x69:
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar5 = 0xffffffff;
    }
    else {
      uVar5 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar5;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    cVar2 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar2 != '\0') {
      local_d0 = (uint)*(char *)(param_1 + 2);
LAB_4154cdbd:
      iStack_cc = (int)local_d0 >> 0x1f;
      goto LAB_4154d29e;
    }
    break;
  case 0x6c:
    local_a8 = (double)((ulonglong)local_a8 & 0xffffffff00000000);
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    uVar5 = FUN_41543190(3,&local_a8);
    if ((char)uVar5 != '\0') {
      local_d0 = (uint)(undefined **)local_a8;
      iStack_cc = (int)(undefined **)local_a8 >> 0x1f;
      FUN_41553b30(&local_d0);
    }
    goto LAB_4154d2a9;
  case 0x7b:
    uVar5 = FUN_41548ae0();
LAB_4154cffb:
    *unaff_FS_OFFSET = local_20;
    return uVar5;
  case 0xffffffff:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_e0;
    uVar5 = FUN_41551310(3,s_not_enough_Lua_stack_space_to_pu_4217912e + 0x36);
    goto LAB_4154cffb;
  }
LAB_4154d254:
  uVar5 = 0;
LAB_4154d2a9:
  *unaff_FS_OFFSET = local_20;
  return uVar5;
}
```

## readUbjsonLength · 0x41550370

Ghidra L14287–14560

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte * __thiscall FUN_41550370(undefined4 *param_1,uint *param_2)

{
  char cVar1;
  byte *pbVar2;
  byte *pbVar3;
  uint uVar4;
  byte *pbVar5;
  int iVar6;
  undefined4 extraout_EDX;
  uint uVar7;
  uint uVar8;
  int *unaff_FS_OFFSET;
  bool bVar9;
  int local_c8 [5];
  uint local_b4;
  int local_b0 [5];
  uint local_9c;
  byte *local_98;
  undefined4 local_94;
  undefined **local_78;
  undefined1 local_74 [12];
  undefined **local_68;
  undefined1 local_64 [12];
  int local_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  uint local_44;
  uint local_40 [4];
  undefined4 local_30;
  uint local_2c;
  int local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_c8;
  local_18 = &LAB_41555250;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pbVar5 = (byte *)param_1[1];
  iVar6 = param_1[3] + 1;
  pbVar3 = (byte *)*param_1;
  do {
    pbVar2 = pbVar3;
    param_1[3] = iVar6;
    if (pbVar2 == pbVar5) {
      param_1[2] = 0xffffffff;
      goto switchD_415503d8_caseD_4a;
    }
    uVar7 = (uint)*pbVar2;
    pbVar3 = pbVar2 + 1;
    iVar6 = iVar6 + 1;
    *param_1 = pbVar3;
    param_1[2] = uVar7;
  } while (uVar7 == 0x4e);
  switch(uVar7) {
  case 0x49:
    param_1[3] = iVar6;
    if (pbVar3 == pbVar5) {
      uVar7 = 0xffffffff;
    }
    else {
      uVar7 = (uint)*pbVar3;
      *param_1 = pbVar2 + 2;
    }
    param_1[2] = uVar7;
    local_14 = 0xffffffff;
    local_20 = (undefined1 *)local_c8;
    cVar1 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    pbVar5 = (byte *)0x0;
    if (cVar1 == '\0') goto LAB_415505b9;
    pbVar3 = (byte *)param_1[2];
    if (*(char *)(param_1 + 4) == '\0') {
      pbVar3 = (byte *)0x0;
      pbVar5 = (byte *)param_1[2];
    }
    pbVar2 = (byte *)*param_1;
    param_1[3] = param_1[3] + 1;
    if (pbVar2 == (byte *)param_1[1]) {
      uVar7 = 0xffffffff;
    }
    else {
      uVar7 = (uint)*pbVar2;
      *param_1 = pbVar2 + 1;
    }
    param_1[2] = uVar7;
    cVar1 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar1 != '\0') {
      pbVar2 = (byte *)param_1[2];
      if (*(char *)(param_1 + 4) != '\0') {
        pbVar5 = pbVar2;
        pbVar2 = pbVar3;
      }
      uVar7 = (uint)(short)((ushort)pbVar5 & 0xff | (ushort)((int)pbVar2 << 8));
      goto LAB_415504e7;
    }
    break;
  default:
switchD_415503d8_caseD_4a:
    local_14 = 0xffffffff;
    local_20 = (undefined1 *)local_c8;
    FUN_415516b0(local_c8);
    local_28 = param_1[5];
    local_48 = 4;
    local_44 = 0xf;
    local_58 = _DAT_4209e5c0;
    uStack_54 = uRam4209e5c4;
    uStack_50 = uRam4209e5c8;
    uStack_4c = uRam4209e5cc;
    local_14 = 0;
    local_24 = param_1;
    FUN_41433570(local_b0,s_expected_length_type_specificati_4217747d,local_c8);
    local_14 = 1;
    FUN_415487a0(local_40,3,local_b0,&local_58);
    local_14 = 2;
    FUN_41553fa0(&local_78,0x71,local_24[3],local_40,0);
    *(undefined1 *)(local_28 + 0x14) = 1;
    if (*(char *)(local_28 + 0x15) != '\0') {
      FUN_41548560(&local_78);
      local_14 = 3;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_98,&DAT_421d086c);
    }
    local_78 = &PTR_LAB_42063a60;
    local_68 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_64);
    local_78 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_74);
    if (0xf < local_2c) {
      uVar7 = local_2c + 1;
      uVar8 = local_40[0];
      if (0xfff < uVar7) {
        uVar8 = *(uint *)(local_40[0] - 4);
        if (0x1f < (local_40[0] - 4) - uVar8) goto LAB_41550817;
        uVar7 = local_2c + 0x24;
      }
      FUN_41da7be5(uVar8,uVar7);
    }
    local_30 = 0;
    local_2c = 0xf;
    local_40[0] = local_40[0] & 0xffffff00;
    if (0xf < local_9c) {
      uVar7 = local_9c + 1;
      iVar6 = local_b0[0];
      if (0xfff < uVar7) {
        iVar6 = *(int *)(local_b0[0] + -4);
        if (0x1f < (uint)((local_b0[0] + -4) - iVar6)) goto LAB_41550817;
        uVar7 = local_9c + 0x24;
      }
      FUN_41da7be5(iVar6,uVar7);
    }
    if (0xf < local_44) {
      uVar7 = local_44 + 1;
      iVar6 = local_58;
      if (0xfff < uVar7) {
        iVar6 = *(int *)(local_58 + -4);
        if (0x1f < (uint)((local_58 + -4) - iVar6)) goto LAB_41550817;
        uVar7 = local_44 + 0x24;
      }
      FUN_41da7be5(iVar6,uVar7);
    }
    if (0xf < local_b4) {
      uVar7 = local_b4 + 1;
      iVar6 = local_c8[0];
      if (0xfff < uVar7) {
        iVar6 = *(int *)(local_c8[0] + -4);
        if (0x1f < (uint)((local_c8[0] + -4) - iVar6)) {
LAB_41550817:
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar7 = local_b4 + 0x24;
      }
      FUN_41da7be5(iVar6,uVar7);
    }
    break;
  case 0x4c:
    local_94 = 0;
    local_98 = (byte *)0x0;
    local_24 = (undefined4 *)0x0;
    uVar8 = 7;
    uVar7 = 0;
    local_20 = (undefined1 *)local_c8;
    do {
      param_1[3] = param_1[3] + 1;
      pbVar5 = (byte *)*param_1;
      if (pbVar5 == (byte *)param_1[1]) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)*pbVar5;
        *param_1 = pbVar5 + 1;
      }
      param_1[2] = uVar4;
      local_14 = 0xffffffff;
      cVar1 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar1 == '\0') {
        local_98 = (byte *)0x0;
        pbVar5 = local_98;
        if (((uint)local_24 & 1) == 0) goto LAB_415505b9;
        break;
      }
      uVar4 = uVar8;
      if (*(char *)(param_1 + 4) == '\0') {
        uVar4 = uVar7;
      }
      *(undefined1 *)((int)&local_98 + uVar4) = *(undefined1 *)(param_1 + 2);
      bVar9 = 6 < uVar7;
      uVar7 = uVar7 + 1;
      local_24 = (undefined4 *)CONCAT31((int3)((uint)extraout_EDX >> 8),bVar9);
      uVar8 = uVar8 - 1;
    } while (uVar7 != 8);
    *param_2 = (uint)local_98;
    goto LAB_415505b7;
  case 0x55:
    param_1[3] = iVar6;
    if (pbVar3 == pbVar5) {
      uVar7 = 0xffffffff;
    }
    else {
      uVar7 = (uint)*pbVar3;
      *param_1 = pbVar2 + 2;
    }
    param_1[2] = uVar7;
    local_14 = 0xffffffff;
    local_20 = (undefined1 *)local_c8;
    cVar1 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar1 == '\0') break;
    uVar7 = (uint)*(byte *)(param_1 + 2);
LAB_415504e7:
    *param_2 = uVar7;
    local_98 = pbVar5;
LAB_415505b7:
    pbVar5 = (byte *)CONCAT31((int3)((uint)local_98 >> 8),1);
    goto LAB_415505b9;
  case 0x69:
    param_1[3] = iVar6;
    if (pbVar3 == pbVar5) {
      uVar7 = 0xffffffff;
    }
    else {
      uVar7 = (uint)*pbVar3;
      *param_1 = pbVar2 + 2;
    }
    param_1[2] = uVar7;
    local_14 = 0xffffffff;
    local_20 = (undefined1 *)local_c8;
    cVar1 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
    if (cVar1 != '\0') {
      uVar7 = (uint)*(char *)(param_1 + 2);
      goto LAB_415504e7;
    }
    break;
  case 0x6c:
    local_98 = (byte *)0x0;
    local_14 = 0xffffffff;
    pbVar5 = (byte *)FUN_41543190(3,&local_98);
    if ((char)pbVar5 != '\0') {
      *param_2 = (uint)local_98;
    }
    goto LAB_415505b9;
  }
  pbVar5 = (byte *)0x0;
LAB_415505b9:
  *unaff_FS_OFFSET = local_1c;
  return pbVar5;
}
```

## readUbjsonString · 0x41551f60

Ghidra L18912–19375

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_41551f60(undefined4 *param_1,undefined4 *param_2,char param_3)

{
  byte *pbVar1;
  short sVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  byte bVar8;
  char cVar9;
  undefined4 *puVar10;
  int iVar11;
  short sVar12;
  uint uVar13;
  int *unaff_FS_OFFSET;
  bool bVar14;
  int local_d4 [5];
  uint local_c0;
  int local_bc [5];
  uint local_a8;
  undefined **local_a4;
  undefined1 local_a0 [12];
  undefined **local_94;
  undefined1 local_90 [12];
  uint local_84 [4];
  undefined4 local_74;
  uint local_70;
  int local_6c;
  undefined2 uStack_68;
  undefined2 uStack_66;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 local_5c;
  uint local_58;
  uint local_54;
  int local_50;
  char local_31;
  undefined4 *local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_d4;
  local_14 = 0xffffffff;
  local_18 = &LAB_415550e0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_3 != '\0') {
    param_1[3] = param_1[3] + 1;
    pbVar1 = (byte *)*param_1;
    if (pbVar1 == (byte *)param_1[1]) {
      uVar4 = 0xffffffff;
    }
    else {
      uVar4 = (uint)*pbVar1;
      *param_1 = pbVar1 + 1;
    }
    param_1[2] = uVar4;
  }
  cVar3 = FUN_41551310(3,s_not_enough_Lua_stack_space_to_pu_4217912e + 0x36);
  if (cVar3 != '\0') {
    local_30 = param_1;
    switch(param_1[2]) {
    case 0x49:
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar4;
      cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar3 != '\0') {
        uVar4 = 0;
        uVar13 = param_1[2];
        if (*(char *)(param_1 + 4) == '\0') {
          uVar13 = 0;
          uVar4 = param_1[2];
        }
        pbVar1 = (byte *)*param_1;
        param_1[3] = param_1[3] + 1;
        if (pbVar1 == (byte *)param_1[1]) {
          uVar5 = 0xffffffff;
        }
        else {
          uVar5 = (uint)*pbVar1;
          *param_1 = pbVar1 + 1;
        }
        param_1[2] = uVar5;
        cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
        if (cVar3 != '\0') {
          uVar5 = param_1[2];
          if (*(char *)(param_1 + 4) != '\0') {
            uVar4 = uVar5;
            uVar5 = uVar13;
          }
          uVar4 = uVar4 & 0xff;
          local_28 = uVar5 * 0x100 + uVar4;
          if (0 < (short)local_28) {
            local_2c = -(uVar5 * 0x100 + uVar4);
            sVar12 = 1;
            local_24 = 0;
            do {
              param_1[3] = param_1[3] + 1;
              pbVar1 = (byte *)*param_1;
              if (pbVar1 == (byte *)param_1[1]) {
                uVar4 = 0xffffffff;
              }
              else {
                uVar4 = (uint)*pbVar1;
                *param_1 = pbVar1 + 1;
              }
              param_1[2] = uVar4;
              cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
              if (cVar3 == '\0') break;
              cVar3 = *(char *)(param_1 + 2);
              uVar6 = 0;
              uVar4 = param_2[4];
              if (uVar4 < (uint)param_2[5]) {
                param_2[4] = uVar4 + 1;
                puVar10 = param_2;
                if (0xf < (uint)param_2[5]) {
                  puVar10 = (undefined4 *)*param_2;
                }
                *(char *)((int)puVar10 + uVar4) = cVar3;
                *(undefined1 *)((int)puVar10 + uVar4 + 1) = 0;
                param_1 = local_30;
              }
              else {
                uVar6 = FUN_41312570(1,local_54 & 0xff,(int)cVar3);
              }
              local_24 = CONCAT31((int3)((uint)uVar6 >> 8),(short)local_28 <= sVar12);
              sVar2 = (short)local_2c + sVar12;
              sVar12 = sVar12 + 1;
            } while (sVar2 != 0);
            goto LAB_4155271f;
          }
          goto LAB_4155271a;
        }
      }
      break;
    default:
      FUN_415516b0(local_d4);
      local_24 = param_1[5];
      local_5c = 6;
      local_58 = 0xf;
      local_6c = _DAT_4209e5a0;
      uStack_64 = uRam4209e5a8;
      uStack_60 = uRam4209e5ac;
      _uStack_68 = CONCAT22((short)((uint)uRam4209e5a4 >> 0x10),0x676e);
      local_14 = 0;
      FUN_41433570(local_bc,s_expected_length_type_specificati_4217733d,local_d4);
      local_14 = 1;
      FUN_415487a0(local_84,3,local_bc,&local_6c);
      local_14 = 2;
      FUN_41553fa0(&local_a4,0x71,local_30[3],local_84,0);
      *(undefined1 *)(local_24 + 0x14) = 1;
      if (*(char *)(local_24 + 0x15) != '\0') {
        FUN_41548560(&local_a4);
        local_14 = 3;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_54,&DAT_421d086c);
      }
      local_a4 = &PTR_LAB_42063a60;
      local_94 = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_90);
      local_a4 = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_a0);
      if (0xf < local_70) {
        uVar4 = local_70 + 1;
        uVar13 = local_84[0];
        if (0xfff < uVar4) {
          uVar13 = *(uint *)(local_84[0] - 4);
          if (0x1f < (local_84[0] - 4) - uVar13) goto LAB_41552792;
          uVar4 = local_70 + 0x24;
        }
        FUN_41da7be5(uVar13,uVar4);
      }
      local_74 = 0;
      local_70 = 0xf;
      local_84[0] = local_84[0] & 0xffffff00;
      if (0xf < local_a8) {
        uVar4 = local_a8 + 1;
        iVar11 = local_bc[0];
        if (0xfff < uVar4) {
          iVar11 = *(int *)(local_bc[0] + -4);
          if (0x1f < (uint)((local_bc[0] + -4) - iVar11)) goto LAB_41552792;
          uVar4 = local_a8 + 0x24;
        }
        FUN_41da7be5(iVar11,uVar4);
      }
      if (0xf < local_58) {
        uVar4 = local_58 + 1;
        iVar11 = local_6c;
        if (0xfff < uVar4) {
          iVar11 = *(int *)(local_6c + -4);
          if (0x1f < (uint)((local_6c + -4) - iVar11)) goto LAB_41552792;
          uVar4 = local_58 + 0x24;
        }
        FUN_41da7be5(iVar11,uVar4);
      }
      if (0xf < local_c0) {
        uVar4 = local_c0 + 1;
        iVar11 = local_d4[0];
        if (0xfff < uVar4) {
          iVar11 = *(int *)(local_d4[0] + -4);
          if (0x1f < (uint)((local_d4[0] + -4) - iVar11)) {
LAB_41552792:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar4 = local_c0 + 0x24;
        }
        FUN_41da7be5(iVar11,uVar4);
      }
      break;
    case 0x4c:
      local_50 = 0;
      local_54 = 0;
      local_24 = 0;
      uVar13 = 7;
      uVar4 = 0;
      do {
        param_1[3] = param_1[3] + 1;
        pbVar1 = (byte *)*param_1;
        if (pbVar1 == (byte *)param_1[1]) {
          uVar5 = 0xffffffff;
        }
        else {
          uVar5 = (uint)*pbVar1;
          *param_1 = pbVar1 + 1;
        }
        param_1[2] = uVar5;
        cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
        if (cVar3 == '\0') goto LAB_4155271f;
        uVar5 = uVar13;
        if (*(char *)(param_1 + 4) == '\0') {
          uVar5 = uVar4;
        }
        *(undefined1 *)((int)&local_54 + uVar5) = *(undefined1 *)(param_1 + 2);
        bVar14 = 6 < uVar4;
        uVar4 = uVar4 + 1;
        local_24 = (uint)bVar14;
        uVar13 = uVar13 - 1;
      } while (uVar4 != 8);
      local_28 = local_54;
      local_2c = local_50;
      uVar4 = local_50 - (uint)(local_54 == 0);
      if ((int)(uint)(local_54 == 0) <= local_50) {
        uVar4 = 0;
        iVar11 = 0;
        do {
          param_1[3] = param_1[3] + 1;
          pbVar1 = (byte *)*param_1;
          if (pbVar1 == (byte *)param_1[1]) {
            uVar13 = 0xffffffff;
          }
          else {
            uVar13 = (uint)*pbVar1;
            *param_1 = pbVar1 + 1;
          }
          param_1[2] = uVar13;
          local_24 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
          if ((char)local_24 == '\0') break;
          cVar3 = *(char *)(param_1 + 2);
          uVar13 = param_2[4];
          if (uVar13 < (uint)param_2[5]) {
            param_2[4] = uVar13 + 1;
            puVar10 = param_2;
            if (0xf < (uint)param_2[5]) {
              puVar10 = (undefined4 *)*param_2;
            }
            *(char *)((int)puVar10 + uVar13) = cVar3;
            *(undefined1 *)((int)puVar10 + uVar13 + 1) = 0;
            param_1 = local_30;
            local_31 = cVar3;
          }
          else {
            FUN_41312570(1,local_54 & 0xff,(int)cVar3);
          }
          bVar14 = 0xfffffffe < uVar4;
          uVar4 = uVar4 + 1;
          iVar11 = iVar11 + (uint)bVar14;
        } while ((SBORROW4(iVar11,local_2c) != SBORROW4(iVar11 - local_2c,(uint)(uVar4 < local_28)))
                 != (int)((iVar11 - local_2c) - (uint)(uVar4 < local_28)) < 0);
        goto LAB_4155271f;
      }
LAB_4155271a:
      local_24 = CONCAT31((int3)(uVar4 >> 8),1);
      goto LAB_4155271f;
    case 0x55:
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar4;
      uVar4 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if ((char)uVar4 != '\0') {
        cVar3 = *(char *)(param_1 + 2);
        if (cVar3 != '\0') {
          local_2c = CONCAT31(local_2c._1_3_,-cVar3);
          bVar8 = 1;
          local_24 = 0;
          local_28 = CONCAT31(local_28._1_3_,cVar3);
          do {
            param_1[3] = param_1[3] + 1;
            pbVar1 = (byte *)*param_1;
            if (pbVar1 == (byte *)param_1[1]) {
              uVar4 = 0xffffffff;
            }
            else {
              uVar4 = (uint)*pbVar1;
              *param_1 = pbVar1 + 1;
            }
            param_1[2] = uVar4;
            cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
            if (cVar3 == '\0') break;
            cVar3 = *(char *)(param_1 + 2);
            uVar4 = param_2[4];
            if (uVar4 < (uint)param_2[5]) {
              param_2[4] = uVar4 + 1;
              puVar10 = param_2;
              if (0xf < (uint)param_2[5]) {
                puVar10 = (undefined4 *)*param_2;
              }
              *(char *)((int)puVar10 + uVar4) = cVar3;
              *(undefined1 *)((int)puVar10 + uVar4 + 1) = 0;
              param_1 = local_30;
            }
            else {
              uVar4 = FUN_41312570(1,local_54 & 0xff,(int)cVar3);
            }
            local_24 = CONCAT31((int3)(uVar4 >> 8),(byte)local_28 <= bVar8);
            bVar8 = bVar8 + 1;
          } while ((byte)((char)local_2c + bVar8) != '\x01');
          goto LAB_4155271f;
        }
        goto LAB_4155271a;
      }
      break;
    case 0x69:
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar4;
      uVar4 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if ((char)uVar4 != '\0') {
        cVar3 = *(char *)(param_1 + 2);
        if ('\0' < cVar3) {
          local_2c = CONCAT31(local_2c._1_3_,-cVar3);
          cVar9 = '\x01';
          local_24 = 0;
          local_28 = CONCAT31(local_28._1_3_,cVar3);
          do {
            param_1[3] = param_1[3] + 1;
            pbVar1 = (byte *)*param_1;
            if (pbVar1 == (byte *)param_1[1]) {
              uVar4 = 0xffffffff;
            }
            else {
              uVar4 = (uint)*pbVar1;
              *param_1 = pbVar1 + 1;
            }
            param_1[2] = uVar4;
            cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
            if (cVar3 == '\0') break;
            cVar3 = *(char *)(param_1 + 2);
            uVar4 = param_2[4];
            if (uVar4 < (uint)param_2[5]) {
              param_2[4] = uVar4 + 1;
              puVar10 = param_2;
              if (0xf < (uint)param_2[5]) {
                puVar10 = (undefined4 *)*param_2;
              }
              *(char *)((int)puVar10 + uVar4) = cVar3;
              *(undefined1 *)((int)puVar10 + uVar4 + 1) = 0;
              param_1 = local_30;
            }
            else {
              uVar4 = FUN_41312570(1,local_54 & 0xff,(int)cVar3);
            }
            local_24 = CONCAT31((int3)(uVar4 >> 8),(char)(byte)local_28 <= cVar9);
            cVar9 = cVar9 + '\x01';
          } while ((char)((char)local_2c + cVar9) != '\x01');
          goto LAB_4155271f;
        }
        goto LAB_4155271a;
      }
      break;
    case 0x6c:
      local_54 = 0;
      uVar4 = FUN_41543190(3,&local_54);
      if ((char)uVar4 != '\0') {
        if (0 < (int)local_54) {
          local_2c = -local_54;
          iVar11 = 1;
          local_24 = 0;
          local_28 = local_54;
          do {
            param_1[3] = param_1[3] + 1;
            pbVar1 = (byte *)*param_1;
            if (pbVar1 == (byte *)param_1[1]) {
              uVar4 = 0xffffffff;
            }
            else {
              uVar4 = (uint)*pbVar1;
              *param_1 = pbVar1 + 1;
            }
            param_1[2] = uVar4;
            cVar3 = FUN_41551310(3,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
            if (cVar3 == '\0') break;
            cVar3 = *(char *)(param_1 + 2);
            uVar6 = 0;
            uVar4 = param_2[4];
            if (uVar4 < (uint)param_2[5]) {
              param_2[4] = uVar4 + 1;
              puVar10 = param_2;
              if (0xf < (uint)param_2[5]) {
                puVar10 = (undefined4 *)*param_2;
              }
              *(char *)((int)puVar10 + uVar4) = cVar3;
              *(undefined1 *)((int)puVar10 + uVar4 + 1) = 0;
              param_1 = local_30;
            }
            else {
              uVar6 = FUN_41312570(1,(uint)local_a4 & 0xff,(int)cVar3);
            }
            local_24 = CONCAT31((int3)((uint)uVar6 >> 8),(int)local_28 <= iVar11);
            iVar7 = local_2c + iVar11;
            iVar11 = iVar11 + 1;
          } while (iVar7 != 0);
          goto LAB_4155271f;
        }
        goto LAB_4155271a;
      }
    }
  }
  local_24 = 0;
LAB_4155271f:
  *unaff_FS_OFFSET = local_1c;
  return local_24 & 0xffffff01;
}
```
