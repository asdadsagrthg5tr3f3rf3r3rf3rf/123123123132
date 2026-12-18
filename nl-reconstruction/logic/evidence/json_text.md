# json_text

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## escapeUtf8 · 0x41434170

Ghidra L19636–19943

```cpp
void __thiscall FUN_41434170(undefined4 *param_1,undefined4 *param_2,byte param_3)

{
  int iVar1;
  undefined4 *puVar2;
  byte bVar3;
  uint uVar4;
  code *pcVar5;
  byte bVar7;
  uint uVar6;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int *unaff_FS_OFFSET;
  char *pcVar11;
  undefined1 local_c8 [28];
  undefined1 local_ac [28];
  undefined1 local_90 [24];
  undefined1 local_78 [24];
  undefined4 *local_60;
  uint local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 *local_40;
  int local_3c;
  uint local_38;
  int local_34;
  undefined4 *local_30;
  uint local_2c;
  int local_28;
  char *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_c8;
  local_14 = 0xffffffff;
  local_18 = &LAB_4143ebe0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_2[4] == 0) goto LAB_41434665;
  local_24 = (char *)((int)param_1 + 0x4e);
  local_28 = 0;
  uVar6 = 0;
  local_3c = 0;
  local_34 = 0;
  bVar3 = 0;
  local_38 = 0;
  local_40 = param_2;
  local_30 = param_1;
  do {
    iVar8 = local_28;
    local_60 = param_2;
    if (0xf < (uint)param_2[5]) {
      local_60 = (undefined4 *)*param_2;
    }
    bVar7 = *(byte *)((int)local_60 + uVar6);
    uVar10 = (uint)bVar7;
    if (bVar3 == 0) {
      local_38 = 0xffU >> ((&DAT_42075bbc)[uVar10] & 0x1f) & uVar10;
    }
    else {
      local_38 = local_38 << 6 | uVar10 & 0x3f;
    }
    bVar3 = (&DAT_42075cbc)[(uint)(byte)(&DAT_42075bbc)[uVar10] + (uint)bVar3 * 0x10];
    local_2c = uVar6;
    if (bVar3 == 0) {
LAB_414342d6:
      switch(local_38) {
      case 8:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = 'b';
        iVar8 = local_28 + 2;
        break;
      case 9:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = 't';
        iVar8 = local_28 + 2;
        break;
      case 10:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = 'n';
        iVar8 = local_28 + 2;
        break;
      case 0xb:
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
      case 0x18:
      case 0x19:
      case 0x1a:
      case 0x1b:
      case 0x1c:
      case 0x1d:
      case 0x1e:
      case 0x1f:
      case 0x20:
      case 0x21:
switchD_414342e5_caseD_b:
        if ((local_38 < 0x20) || ((0x7e < local_38 & param_3) != 0)) {
          if (local_38 < 0x10000) {
            FUN_412aa3b0(local_24 + local_28,7,s__u_04x_4217725d,local_38);
            iVar8 = iVar8 + 6;
          }
          else {
            FUN_412aa3b0(local_24 + local_28,0xd,&DAT_42177257,(local_38 >> 10) + 0xd7c0 & 0xffff,
                         local_38 & 0x3ff | 0xdc00);
            iVar8 = iVar8 + 0xc;
          }
        }
        else {
          local_24[local_28] = bVar7;
          iVar8 = local_28 + 1;
        }
        break;
      case 0xc:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = 'f';
        iVar8 = local_28 + 2;
        break;
      case 0xd:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = 'r';
        iVar8 = local_28 + 2;
        break;
      case 0x22:
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = '\"';
        iVar8 = local_28 + 2;
        break;
      default:
        if (local_38 != 0x5c) goto switchD_414342e5_caseD_b;
        (local_24 + local_28)[0] = '\\';
        (local_24 + local_28)[1] = '\\';
        iVar8 = local_28 + 2;
      }
      if (iVar8 - 500U < 0xd) {
        local_14 = 0xffffffff;
        (**(code **)(*(int *)*local_30 + 4))(local_24,iVar8);
        local_28 = 0;
        iVar8 = local_28;
      }
      local_28 = iVar8;
      local_3c = 0;
      bVar3 = 0;
      uVar6 = local_2c;
      local_34 = local_28;
    }
    else if (bVar3 == 1) {
      iVar1 = local_30[0x9a];
      uVar4 = iVar1 - 1;
      if (1 < uVar4) {
        local_5c = uVar4;
        if (iVar1 == 0) {
LAB_414346b3:
          local_14 = 0;
          uStack_54 = 0;
          uStack_50 = 0;
          uStack_4c = 0;
          local_48 = 2;
          local_44 = 0xf;
          local_58._0_2_ =
               CONCAT11(s_0123456789ABCDEF_4217a7e7[uVar10 & 0xf],
                        s_0123456789ABCDEF_4217a7e7[uVar10 >> 4]);
          local_58 = (uint)(ushort)local_58;
          FUN_412bc730(local_90,local_2c);
          local_14 = 1;
          FUN_4142fc20(local_78,s_invalid_UTF_8_byte_at_index_4217ba27,local_90,
                       s_invalid_byte__0x_421774c9 + 0xc,&local_58);
          local_14 = 2;
          FUN_412fff10(local_c8,0x13c,local_78,0);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_c8,&DAT_421bb0a4);
        }
        uVar9 = param_2[4];
        while( true ) {
          local_2c = uVar6 + 1;
          if (uVar9 <= local_2c) goto LAB_4143458c;
          bVar7 = *(byte *)((int)local_60 + local_2c);
          uVar10 = (uint)bVar7;
          local_38 = local_38 << 6 | uVar10 & 0x3f;
          bVar3 = (&DAT_42075ccc)[(byte)(&DAT_42075bbc)[uVar10]];
          if (bVar3 != 1) {
            if (bVar3 == 0) goto LAB_414342d6;
            goto LAB_414344e0;
          }
          if (uVar4 < 2) break;
          uVar6 = local_2c;
          if (iVar1 == 0) goto LAB_414346b3;
        }
      }
      uVar6 = (local_2c - 1) + (uint)(local_3c == 0);
      bVar3 = 0;
      if (iVar1 == 1) {
        if (param_3 == 0) {
          (local_24 + local_34)[0] = -0x11;
          (local_24 + local_34)[1] = -0x41;
          local_24[local_34 + 2] = -0x43;
          iVar8 = local_34 + 3;
        }
        else {
          builtin_strncpy(local_24 + local_34,"\\ufffd",6);
          iVar8 = local_34 + 6;
        }
        bVar3 = 0;
        if (iVar8 - 500U < 0xd) {
          local_14 = 0xffffffff;
          (**(code **)(*(int *)*local_30 + 4))(local_24,iVar8);
          bVar3 = 0;
          local_34 = 0;
          local_3c = 0;
          local_28 = 0;
        }
        else {
          local_3c = 0;
          local_34 = iVar8;
          local_28 = iVar8;
        }
      }
      else {
        local_3c = 0;
        local_28 = local_34;
      }
    }
    else {
LAB_414344e0:
      if (param_3 == 0) {
        local_24[local_28] = bVar7;
        local_28 = local_28 + 1;
      }
      local_3c = local_3c + 1;
      uVar6 = local_2c;
    }
    uVar6 = uVar6 + 1;
    uVar9 = param_2[4];
  } while (uVar6 < uVar9);
  uVar6 = local_2c;
  if (bVar3 == 0) {
    if (local_28 == 0) goto LAB_41434665;
    pcVar5 = *(code **)(*(int *)*local_30 + 4);
    iVar8 = local_28;
LAB_41434660:
    local_14 = 0xffffffff;
    pcVar11 = local_24;
  }
  else {
LAB_4143458c:
    local_2c = uVar6;
    puVar2 = local_30;
    iVar8 = local_30[0x9a];
    if (iVar8 != 1) {
      if (iVar8 != 2) {
        if (iVar8 == 0) {
          if (0xf < (uint)param_2[5]) {
            local_40 = (undefined4 *)*param_2;
          }
          bVar3 = *(byte *)((uVar9 - 1) + (int)local_40);
          uStack_54 = 0;
          uStack_50 = 0;
          uStack_4c = 0;
          local_48 = 2;
          local_44 = 0xf;
          local_58._0_2_ =
               CONCAT11(s_0123456789ABCDEF_4217a7e7[bVar3 & 0xf],
                        s_0123456789ABCDEF_4217a7e7[bVar3 >> 4]);
          local_58 = (uint)(ushort)local_58;
          local_14 = 3;
          FUN_41433570(local_78,s_incomplete_UTF_8_string__last_by_421772dc,&local_58);
          local_14 = 4;
          FUN_412fff10(local_ac,0x13c,local_78,0);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_ac,&DAT_421bb0a4);
        }
        goto LAB_41434665;
      }
      pcVar5 = *(code **)(*(int *)*local_30 + 4);
      iVar8 = local_34;
      goto LAB_41434660;
    }
    local_14 = 0xffffffff;
    (**(code **)(*(int *)*local_30 + 4))(local_24,local_34);
    pcVar5 = *(code **)(*(int *)*puVar2 + 4);
    if (param_3 == 0) {
      iVar8 = 3;
      pcVar11 = &DAT_42173aa8;
    }
    else {
      iVar8 = 6;
      pcVar11 = s__ufffd_42179c9b;
    }
  }
  (*pcVar5)(pcVar11,iVar8);
LAB_41434665:
  *unaff_FS_OFFSET = local_1c;
  return;
}
```
