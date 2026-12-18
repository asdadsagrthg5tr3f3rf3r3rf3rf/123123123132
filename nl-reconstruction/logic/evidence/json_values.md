# json_values

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## mergeObjectRange · 0x412a5610

Ghidra L21751–22003

```cpp
void __thiscall
FUN_412a5610(char *param_1,char *param_2,undefined8 param_3,int *param_4,char *param_5,int *param_6,
            int *param_7,int *param_8,char param_9)

{
  undefined8 uVar1;
  undefined1 uVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 *puVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  int *piVar9;
  char *pcVar10;
  int *unaff_FS_OFFSET;
  bool bVar11;
  int *local_d4;
  int *piStack_d0;
  int *local_cc;
  int *piStack_c8;
  undefined4 local_c4 [7];
  undefined4 local_a8 [7];
  undefined4 local_8c [7];
  undefined4 local_70 [6];
  int local_58 [7];
  char *local_3c;
  char *local_38;
  char *local_34;
  undefined8 local_30;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_c4;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132bf90;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  cVar6 = *param_1;
  local_3c = param_1;
  puVar5 = local_c4;
  if (cVar6 == '\0') {
    *param_1 = '\x01';
    piStack_c8 = (int *)0x8;
    local_cc = (int *)0x412a5656;
    local_24 = (int *)__2_YAPAXI_Z();
    *local_24 = 0;
    local_24[1] = 0;
    local_14 = 0;
    piStack_c8 = (int *)0x38;
    local_cc = (int *)0x412a5677;
    iVar7 = __2_YAPAXI_Z();
    *(int *)iVar7 = iVar7;
    *(int *)(iVar7 + 4) = iVar7;
    *(int *)(iVar7 + 8) = iVar7;
    *(undefined2 *)(iVar7 + 0xc) = 0x101;
    *local_24 = iVar7;
    *(int **)(local_3c + 8) = local_24;
    cVar6 = *local_3c;
    puVar5 = (undefined4 *)local_20;
  }
  local_20 = (undefined1 *)puVar5;
  pcVar10 = local_3c;
  if (cVar6 != '\x01') {
    piStack_c8 = (int *)0x412a5947;
    local_70[0] = FUN_41313f00();
    local_14 = 0xffffffff;
    piStack_c8 = local_70;
    local_cc = (int *)s_cannot_use_update___with_4217bc68;
    local_d4 = (int *)0x412a5963;
    piStack_d0 = local_58;
    FUN_412abcd0();
    local_14 = 1;
    local_d4 = local_c4;
    piStack_d0 = (int *)0x138;
    local_cc = local_58;
    piStack_c8 = (int *)pcVar10;
    FUN_412fff10();
    piStack_c8 = (int *)&DAT_421bb0a4;
    local_cc = local_c4;
                    /* WARNING: Subroutine does not return */
    piStack_d0 = (int *)0x412a5994;
    __CxxThrowException_8();
  }
  if (param_2 != param_5) {
    local_14 = 0xffffffff;
    piStack_c8 = (int *)s_iterators_do_not_fit_42177aa3;
    local_cc = (int *)0x412a59b2;
    FUN_4131bff0();
    local_14 = 2;
    local_d4 = local_a8;
    piStack_d0 = (int *)0xd2;
    local_cc = local_58;
    piStack_c8 = (int *)pcVar10;
    FUN_412c18b0();
    piStack_c8 = (int *)&DAT_421bb064;
    local_cc = local_a8;
                    /* WARNING: Subroutine does not return */
    piStack_d0 = (int *)0x412a59e0;
    __CxxThrowException_8();
  }
  if (*param_2 != '\x01') {
    piStack_c8 = (int *)0x412a59ec;
    local_70[0] = FUN_41313f00();
    local_14 = 0xffffffff;
    piStack_c8 = local_70;
    local_cc = (int *)s_cannot_use_update___with_4217bc68;
    local_d4 = (int *)0x412a5a08;
    piStack_d0 = local_58;
    FUN_412abcd0();
    local_14 = 3;
    local_d4 = local_8c;
    piStack_c8 = (int *)param_2;
    piStack_d0 = (int *)0x138;
    local_cc = local_58;
    FUN_412fff10();
    piStack_c8 = (int *)&DAT_421bb0a4;
    local_cc = local_8c;
                    /* WARNING: Subroutine does not return */
    piStack_d0 = (int *)0x412a5a39;
    __CxxThrowException_8();
  }
  local_34 = param_2;
  local_30 = param_3;
  local_28 = param_4;
  do {
    pcVar3 = local_34;
    if (local_34 != param_2) {
      local_14 = 0xffffffff;
      piStack_c8 = (int *)s_cannot_compare_iterators_of_diff_42177e1d;
      local_cc = (int *)0x412a5894;
      FUN_4131bff0();
      local_14 = 4;
      piStack_d0 = (int *)0xd4;
      local_d4 = local_58;
      local_cc = local_70;
      piStack_c8 = (int *)pcVar3;
      FUN_412c18b0();
      piStack_c8 = (int *)&DAT_421bb064;
      local_cc = local_58;
                    /* WARNING: Subroutine does not return */
      piStack_d0 = (int *)0x412a58bc;
      __CxxThrowException_8();
    }
    if (*param_2 == '\x01') {
      piStack_c8 = (int *)local_30;
      if ((int *)local_30 == param_6) goto LAB_412a586b;
    }
    else if (*param_2 == '\x02') {
      piStack_c8 = local_30._4_4_;
      if (local_30._4_4_ == param_7) {
LAB_412a586b:
        *unaff_FS_OFFSET = local_1c;
        return;
      }
    }
    else {
      piStack_c8 = local_28;
      if (local_28 == param_8) goto LAB_412a586b;
    }
    local_14 = 0xffffffff;
    if (param_9 == '\0') {
LAB_412a5780:
      local_38 = (char *)local_c4;
      uVar8 = FUN_412bd370();
      local_24 = (int *)&local_d4;
      FUN_413174e0(uVar8);
      if (*local_34 != '\x01') {
        local_38 = local_34;
        local_14 = 7;
        FUN_4131bff0(s_cannot_use_key___for_non_object_i_42177da8);
        local_14 = 8;
        FUN_412c18b0(local_58,0xcf,local_70,local_38);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_58,&DAT_421bb064);
      }
      local_14 = 7;
      FUN_41312160(local_58,(int)(int *)local_30 + 0x10);
      piVar4 = local_24;
      iVar7 = local_58[0];
      uVar2 = *(undefined1 *)(local_58[0] + 0x28);
      *(char *)(local_58[0] + 0x28) = (char)*local_24;
      *(undefined1 *)local_24 = uVar2;
      uVar1 = *(undefined8 *)(iVar7 + 0x30);
      *(undefined8 *)(iVar7 + 0x30) = *(undefined8 *)(piVar4 + 2);
      *(undefined8 *)(piVar4 + 2) = uVar1;
      local_14 = 6;
      FUN_4130ed20(uVar2);
      pcVar10 = local_3c;
    }
    else {
      piStack_c8 = (int *)0x412a5731;
      piStack_c8 = (int *)FUN_412bd370();
      pcVar3 = local_34;
      if ((char)*piStack_c8 != '\x01') goto LAB_412a5780;
      if (*local_34 != '\x01') {
        piStack_c8 = (int *)s_cannot_use_key___for_non_object_i_42177da8;
        local_cc = (int *)0x412a5915;
        FUN_4131bff0();
        local_14 = 5;
        piStack_c8 = (int *)pcVar3;
        piStack_d0 = (int *)0xcf;
        local_d4 = local_58;
        local_cc = local_70;
        FUN_412c18b0();
        piStack_c8 = (int *)&DAT_421bb064;
        local_cc = local_58;
                    /* WARNING: Subroutine does not return */
        piStack_d0 = (int *)0x412a593d;
        __CxxThrowException_8();
      }
      piStack_c8 = (int *)((int)(int *)local_30 + 0x10);
      local_cc = (int *)0x412a5751;
      iVar7 = FUN_41301510();
      piStack_c8 = *(int **)(pcVar10 + 8);
      if (iVar7 == *piStack_c8) goto LAB_412a5780;
      piStack_c8 = (int *)0x412a5768;
      local_cc = (int *)FUN_412bd370();
      piStack_c8 = (int *)0x1;
      piStack_d0 = (int *)0x412a5772;
      FUN_412e94d0();
    }
    param_2 = param_5;
    if (*local_34 == '\x02') {
      local_30 = CONCAT44((int)local_30._4_4_ + 0x10,(int *)local_30);
    }
    else if (*local_34 == '\x01') {
      piVar4 = (int *)((int *)local_30)[2];
      if (*(char *)(((int *)local_30)[2] + 0xd) == '\0') {
        do {
          piVar9 = piVar4;
          piVar4 = (int *)*piVar9;
        } while (*(char *)(*piVar9 + 0xd) == '\0');
      }
      else {
        do {
          piVar9 = (int *)((int *)local_30)[1];
          if (*(char *)((int)piVar9 + 0xd) != '\0') break;
          bVar11 = (int *)local_30 == (int *)piVar9[2];
          local_30._0_4_ = piVar9;
        } while (bVar11);
      }
      local_30 = CONCAT44(local_30._4_4_,piVar9);
    }
    else {
      local_28 = (int *)((int)local_28 + 1);
    }
  } while( true );
}
```

## indexObject · 0x412a6790

Ghidra L8452–8507

```cpp
int __thiscall FUN_412a6790(char *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_60 [28];
  int local_44 [6];
  undefined4 local_2c;
  char *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_60;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132bd00;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  cVar2 = *param_1;
  puVar1 = local_60;
  if (cVar2 == '\0') {
    *param_1 = '\x01';
    local_24 = (int *)__2_YAPAXI_Z(8);
    *local_24 = 0;
    local_24[1] = 0;
    local_14 = 0;
    local_28 = param_1;
    iVar3 = __2_YAPAXI_Z(0x38);
    *(int *)iVar3 = iVar3;
    *(int *)(iVar3 + 4) = iVar3;
    *(int *)(iVar3 + 8) = iVar3;
    *(undefined2 *)(iVar3 + 0xc) = 0x101;
    *local_24 = iVar3;
    *(int **)(local_28 + 8) = local_24;
    cVar2 = *local_28;
    param_1 = local_28;
    puVar1 = local_20;
  }
  local_20 = puVar1;
  local_14 = 0xffffffff;
  if (cVar2 == '\x01') {
    FUN_41312160(local_44,param_2);
    *unaff_FS_OFFSET = local_1c;
    return local_44[0] + 0x28;
  }
  local_2c = FUN_41313f00();
  FUN_412abcd0(local_44,s_cannot_use_operator___with_a_str_4217bbb8,&local_2c);
  local_14 = 1;
  FUN_412fff10(local_60,0x131,local_44,param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_60,&DAT_421bb0a4);
}
```

## appendMovedValue · 0x412a9b40

Ghidra L9003–9059

```cpp
void __thiscall FUN_412a9b40(char *param_1,undefined1 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_58 [28];
  undefined1 local_3c [24];
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_58;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132be10;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*param_1 == '\0') {
    *param_1 = '\x02';
    local_20 = local_58;
    puVar2 = (undefined4 *)__2_YAPAXI_Z(0xc);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    *(undefined4 **)(param_1 + 8) = puVar2;
    puVar3 = (undefined1 *)0x0;
  }
  else {
    if (*param_1 != '\x02') {
      local_24 = FUN_41313f00();
      FUN_412abcd0(local_3c,s_cannot_use_push_back___with_4217bc4b,&local_24);
      local_14 = 0;
      FUN_412fff10(local_58,0x134,local_3c,param_1);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_58,&DAT_421bb0a4);
    }
    iVar1 = *(int *)(param_1 + 8);
    puVar3 = *(undefined1 **)(iVar1 + 4);
    local_20 = local_58;
    if (puVar3 != *(undefined1 **)(iVar1 + 8)) {
      *puVar3 = *param_2;
      *(undefined8 *)(puVar3 + 8) = *(undefined8 *)(param_2 + 8);
      *param_2 = 0;
      *(undefined4 *)(param_2 + 0xc) = 0;
      *(undefined4 *)(param_2 + 8) = 0;
      *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 0x10;
      goto LAB_412a9be0;
    }
  }
  FUN_4132a4a0(puVar3,param_2);
LAB_412a9be0:
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## readUnsigned · 0x412bb6d0

Ghidra L14708–14748

```cpp
void FUN_412bb6d0(undefined1 *param_1,uint *param_2)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_58 [28];
  undefined1 local_3c [24];
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_58;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132b5f0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  switch(*param_1) {
  case 4:
    uVar1 = (uint)(byte)param_1[8];
    break;
  case 5:
  case 6:
    uVar1 = *(uint *)(param_1 + 8);
    break;
  case 7:
    uVar1 = (uint)*(double *)(param_1 + 8);
    break;
  default:
    local_24 = FUN_41313f00();
    FUN_412abcd0(local_3c,s_type_must_be_number__but_is_4217baa5,&local_24);
    local_14 = 0;
    FUN_412fff10(local_58,0x12e,local_3c,param_1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_58,&DAT_421bb0a4);
  }
  *param_2 = uVar1;
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## createFromInitializer · 0x412d31c0

Ghidra L11714–11830

```cpp
undefined1 * __thiscall
FUN_412d31c0(undefined1 *param_1,int *param_2,int *param_3,char param_4,char param_5)

{
  char *pcVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int *unaff_FS_OFFSET;
  int *local_70;
  undefined1 *local_6c;
  int *local_68 [2];
  int *local_60;
  int local_5c;
  int *local_4c [2];
  undefined1 local_44 [28];
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_70;
  local_1c = &LAB_4132c3c0;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  *param_1 = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  bVar2 = true;
  piVar5 = param_2;
  do {
    if (piVar5 == param_3) {
LAB_412d3253:
      if (param_4 == '\0') {
        if (param_5 == '\x02') {
          bVar2 = false;
        }
        if ((param_5 == '\x01') && (!bVar2)) {
          local_18 = 0xffffffff;
          FUN_4131bff0(s_cannot_create_object_from_initia_421776f1);
          local_18 = 0;
          FUN_412fff10(local_44,0x12d,local_68,0);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_44,&DAT_421bb0a4);
        }
      }
      local_18 = 0xffffffff;
      local_6c = param_1;
      if (bVar2) {
        *param_1 = 1;
        local_28 = &stack0xfffffffc;
        local_24 = (undefined1 *)&local_70;
        local_70 = (int *)__2_YAPAXI_Z(8);
        *local_70 = 0;
        local_70[1] = 0;
        local_18 = 1;
        iVar4 = __2_YAPAXI_Z(0x38);
        *(int *)iVar4 = iVar4;
        *(int *)(iVar4 + 4) = iVar4;
        *(int *)(iVar4 + 8) = iVar4;
        *(undefined2 *)(iVar4 + 0xc) = 0x101;
        *local_70 = iVar4;
        *(int **)(local_6c + 8) = local_70;
        for (local_70 = param_2; local_70 != param_3; local_70 = local_70 + 6) {
          if (local_70[4] == 0) {
            uVar3 = (uint)local_68[0] >> 8;
            local_68[0] = (int *)CONCAT31((int3)uVar3,(char)*local_70);
            local_60 = (int *)local_70[2];
            local_5c = local_70[3];
            *(char *)local_70 = '\0';
            local_70[2] = 0;
            local_70[3] = 0;
          }
          else {
            local_18 = 0xffffffff;
            FUN_413174e0(local_70[4]);
          }
          local_18 = 3;
          FUN_41310010(local_4c,*(undefined4 *)(*local_60 + 8),*local_60 + 0x10);
          local_18 = 2;
          FUN_4130ed20((uint)local_68[0] & 0xff);
        }
      }
      else {
        *param_1 = 2;
        local_28 = &stack0xfffffffc;
        local_24 = (undefined1 *)&local_70;
        local_70 = (int *)__2_YAPAXI_Z(0xc);
        *local_70 = 0;
        local_70[1] = 0;
        local_70[2] = 0;
        local_68[0] = param_2;
        local_4c[0] = param_3;
        local_18 = 4;
        FUN_41313350(((int)param_3 - (int)param_2 >> 3) * -0x55555555,local_68,local_4c);
        *(int **)(local_6c + 8) = local_70;
      }
      *unaff_FS_OFFSET = local_20;
      return local_6c;
    }
    piVar6 = (int *)piVar5[4];
    if ((int *)piVar5[4] == (int *)0x0) {
      piVar6 = piVar5;
    }
    if ((((char)*piVar6 != '\x02') ||
        (pcVar1 = *(char **)piVar6[2], ((undefined4 *)piVar6[2])[1] - (int)pcVar1 != 0x20)) ||
       (*pcVar1 != '\x03')) {
      bVar2 = false;
      goto LAB_412d3253;
    }
    piVar5 = piVar5 + 6;
  } while( true );
}
```

## readBooleanByte · 0x412d9f70

Ghidra L8551–8584

```cpp
void FUN_412d9f70(byte *param_1,byte *param_2)

{
  byte bVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_58 [28];
  undefined1 local_3c [24];
  char *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_58;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132c5a0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  bVar1 = *param_1;
  if ((char)bVar1 == 4) {
    *param_2 = param_1[8];
    *unaff_FS_OFFSET = local_1c;
    return;
  }
  local_24 = s_not_enough_space_left_on_Lua_sta_421785ce + 0x33;
  if (bVar1 < 10) {
    local_24 = (&PTR_DAT_4205a324)[(char)bVar1];
  }
  FUN_412abcd0(local_3c,s_type_must_be_boolean__but_is_4217bac2,&local_24);
  local_14 = 0;
  FUN_412fff10(local_58,0x12e,local_3c,param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_58,&DAT_421bb0a4);
}
```

## visitOwnedIterators · 0x41319870

Ghidra L18215–18488

```cpp
void __thiscall FUN_41319870(int *param_1,char *param_2)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  int *piVar8;
  int *unaff_FS_OFFSET;
  bool bVar9;
  int local_94 [6];
  int local_7c [5];
  uint local_68;
  int *local_60;
  char *local_5c;
  int local_58;
  int local_54;
  int local_50;
  int *local_4c;
  int *local_48;
  int local_44;
  int local_40;
  char *local_3c;
  int *local_38;
  int local_34;
  int local_30;
  char *local_2c;
  char *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_94;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132bd20;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  *(undefined1 *)(param_1 + 0x31) = 0;
  (**(code **)(*param_1 + 0xb8))(param_2);
  FUN_41bba080(param_2);
  local_48 = param_1 + 0x23;
  iVar3 = FUN_41daa472(local_48);
  if (iVar3 != 0) {
                    /* WARNING: Subroutine does not return */
    FUN_41da8afc(5);
  }
  if (param_1[0x2e] == 0x7fffffff) {
    param_1[0x2e] = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
    FUN_41da8afc(6);
  }
  if (param_1[0x20] != param_1[0x21]) {
    param_1[0x21] = param_1[0x20];
  }
  local_14 = 0;
  local_24 = param_1;
  FUN_412bc730(local_7c,0xf27d695);
  local_5c = param_2;
  local_54 = 0;
  local_58 = 0;
  local_50 = -0x80000000;
  if (*param_2 == '\x01') {
    local_14 = 4;
    local_58 = FUN_41301510(local_7c);
  }
  else if (*param_2 == '\x02') {
    local_54 = *(int *)(*(int *)(param_2 + 8) + 4);
  }
  else {
    local_50 = 1;
  }
  piVar8 = local_24;
  if (0xf < local_68) {
    uVar4 = local_68 + 1;
    iVar3 = local_7c[0];
    if (0xfff < uVar4) {
      iVar3 = *(int *)(local_7c[0] + -4);
      if (0x1f < (uint)((local_7c[0] + -4) - iVar3)) {
LAB_41319e25:
                    /* WARNING: Subroutine does not return */
        FUN_42028cef();
      }
      uVar4 = local_68 + 0x24;
    }
    FUN_41da7be5(iVar3,uVar4);
  }
  cVar1 = *param_2;
  if (cVar1 == '\x02') {
    local_28 = *(char **)(*(int *)(param_2 + 8) + 4);
    iVar3 = -0x80000000;
LAB_413199de:
    iVar5 = 0;
  }
  else {
    local_28 = (char *)0x0;
    iVar3 = 1;
    if (cVar1 != '\x01') goto LAB_413199de;
    iVar5 = **(int **)(param_2 + 8);
    iVar3 = -0x80000000;
  }
  if (local_5c != param_2) {
    local_28 = local_5c;
    local_14 = 0;
    FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
    local_14 = 2;
    FUN_412c18b0(local_7c,0xd4,local_94,local_28);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_7c,&DAT_421bb064);
  }
  if (cVar1 == '\x01') {
    if (local_58 != iVar5) goto LAB_41319b03;
  }
  else if (cVar1 == '\x02') {
    if ((char *)local_54 != local_28) {
LAB_41319b03:
      local_14 = 0;
      local_3c = (char *)FUN_412bd370();
      local_34 = 0;
      local_38 = (int *)0x0;
      local_30 = -0x80000000;
      cVar1 = *local_3c;
      if (cVar1 == '\0') {
        local_30 = 1;
      }
      else if (cVar1 == '\x02') {
        local_34 = **(int **)(local_3c + 8);
      }
      else if (cVar1 == '\x01') {
        local_38 = *(int **)**(undefined4 **)(local_3c + 8);
      }
      else {
        local_30 = 0;
      }
      local_4c = (int *)0x0;
      if (*local_3c == '\x02') {
        local_40 = *(int *)(*(int *)(local_3c + 8) + 4);
        local_44 = -0x80000000;
      }
      else {
        local_44 = 1;
        if (*local_3c == '\x01') {
          local_4c = (int *)**(undefined4 **)(local_3c + 8);
          local_44 = -0x80000000;
        }
        local_40 = 0;
      }
      local_60 = local_24 + 0x20;
      local_2c = local_3c;
      do {
        while( true ) {
          piVar8 = local_24;
          if (*local_2c == '\x01') {
            if (local_38 == local_4c) goto LAB_41319a17;
          }
          else if (*local_2c == '\x02') {
            if (local_34 == local_40) goto LAB_41319a17;
          }
          else if (local_30 == local_44) goto LAB_41319a17;
          local_14 = 0;
          local_28 = (char *)FUN_412bd370();
          FUN_412bc730(local_7c,0xb88878e);
          local_14 = 3;
          uVar6 = FUN_412b4d80(local_7c);
          local_94[0] = 0;
          FUN_412bb6d0(uVar6,local_94);
          iVar3 = local_94[0];
          if (0xf < local_68) {
            uVar4 = local_68 + 1;
            iVar5 = local_7c[0];
            if (0xfff < uVar4) {
              iVar5 = *(int *)(local_7c[0] + -4);
              if (0x1f < (uint)((local_7c[0] + -4) - iVar5)) goto LAB_41319e25;
              uVar4 = local_68 + 0x24;
            }
            FUN_41da7be5(iVar5,uVar4);
          }
          if (0 < iVar3) {
            puVar2 = (undefined4 *)local_24[0x21];
            if (puVar2 == (undefined4 *)local_24[0x22]) {
              local_14 = 0;
              FUN_412b2f20(puVar2);
            }
            else {
              *puVar2 = 0;
              *(undefined1 *)(puVar2 + 1) = 0;
              puVar2[2] = 0;
              *(undefined1 *)(puVar2 + 3) = 0;
              puVar2[4] = 0;
              *(undefined2 *)(puVar2 + 5) = 0;
              puVar2[6] = 0;
              local_24[0x21] = local_24[0x21] + 0x24;
            }
            local_14 = 0;
            FUN_412de6f0(local_28);
          }
          if (*local_3c != '\x02') break;
          local_34 = local_34 + 0x10;
LAB_41319c14:
          if (local_3c != local_2c) goto LAB_41319bbc;
        }
        if (*local_3c != '\x01') {
          local_30 = local_30 + 1;
          goto LAB_41319c14;
        }
        piVar8 = (int *)local_38[2];
        if (*(char *)(local_38[2] + 0xd) == '\0') {
          do {
            piVar7 = piVar8;
            piVar8 = (int *)*piVar7;
          } while (*(char *)(*piVar7 + 0xd) == '\0');
        }
        else {
          do {
            piVar7 = (int *)local_38[1];
            if (*(char *)((int)piVar7 + 0xd) != '\0') break;
            bVar9 = local_38 == (int *)piVar7[2];
            local_38 = piVar7;
          } while (bVar9);
        }
        local_38 = piVar7;
      } while (local_3c == local_2c);
LAB_41319bbc:
      local_14 = 0;
      local_28 = local_3c;
      FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
      local_14 = 1;
      FUN_412c18b0(local_7c,0xd4,local_94,local_28);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_7c,&DAT_421bb064);
    }
  }
  else if (local_50 != iVar3) goto LAB_41319b03;
LAB_41319a17:
  iVar3 = piVar8[0x20];
  iVar5 = piVar8[0x21];
  if (0 < iVar5 - iVar3) {
    uVar4 = (uint)(iVar5 - iVar3) / 0x24;
    do {
      for (iVar3 = piVar8[0x20]; iVar3 != piVar8[0x21]; iVar3 = iVar3 + 0x24) {
        if (((*(char *)(iVar3 + 4) != '\0') && (*(uint *)(iVar3 + 0x10) == uVar4 - 1)) &&
           (*(int *)(iVar3 + 8) != 0)) {
          piVar8[0x2f] = *(int *)(iVar3 + 0x20);
          *(undefined1 *)(iVar3 + 4) = 0;
          *(undefined4 *)(iVar3 + 0x10) = 0;
          *(undefined1 *)(iVar3 + 0x14) = 0;
          break;
        }
      }
      bVar9 = 1 < (int)uVar4;
      uVar4 = uVar4 - 1;
    } while (bVar9);
    iVar3 = piVar8[0x20];
    iVar5 = piVar8[0x21];
  }
  for (; iVar3 != iVar5; iVar3 = iVar3 + 0x24) {
    if ((*(int *)(iVar3 + 8) == 0) && (*(char *)(iVar3 + 4) != '\0')) {
      piVar8[0x2f] = *(int *)(iVar3 + 0x20);
      *(undefined1 *)(iVar3 + 4) = 0;
      *(undefined4 *)(iVar3 + 0x10) = 0;
      *(undefined1 *)(iVar3 + 0x14) = 0;
    }
  }
  FUN_41daa4a4(local_48);
  local_14 = 0xffffffff;
  FUN_412ba020();
  (**(code **)(*piVar8 + 0x40))();
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## indexObjectCString · 0x413caa20

Ghidra L11589–11708

```cpp
int __thiscall FUN_413caa20(char *param_1,char *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  size_t sVar5;
  undefined4 **ppuVar6;
  uint uVar7;
  undefined4 ***pppuVar8;
  int *unaff_FS_OFFSET;
  undefined1 local_64 [28];
  int local_48 [2];
  char *local_40;
  undefined4 **local_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  size_t local_2c;
  uint local_28;
  int *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_64;
  local_14 = 0xffffffff;
  local_18 = &LAB_413cfff0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  cVar3 = *param_1;
  puVar2 = local_64;
  if (cVar3 == '\0') {
    *param_1 = '\x01';
    local_24 = (int *)__2_YAPAXI_Z(8);
    *local_24 = 0;
    local_24[1] = 0;
    local_14 = 0;
    local_40 = param_1;
    iVar4 = __2_YAPAXI_Z(0x38);
    *(int *)iVar4 = iVar4;
    *(int *)(iVar4 + 4) = iVar4;
    *(int *)(iVar4 + 8) = iVar4;
    *(undefined2 *)(iVar4 + 0xc) = 0x101;
    *local_24 = iVar4;
    *(int **)(local_40 + 8) = local_24;
    cVar3 = *local_40;
    param_1 = local_40;
    puVar2 = local_20;
  }
  local_20 = puVar2;
  if (cVar3 == '\x01') {
    piVar1 = *(int **)(param_1 + 8);
    local_3c = (undefined4 ***)0x0;
    uStack_38 = 0;
    uStack_34 = 0;
    uStack_30 = 0;
    local_28 = 0;
    local_2c = 0;
    sVar5 = _strlen(param_2);
    if ((int)sVar5 < 0) {
      local_14 = 0xffffffff;
                    /* WARNING: Subroutine does not return */
      FUN_412cbf50();
    }
    if (sVar5 < 0x10) {
      local_28 = 0xf;
      local_2c = sVar5;
      FUN_4200c9a0(&local_3c,param_2,sVar5);
      pppuVar8 = &local_3c;
    }
    else {
      uVar7 = 0x16;
      if (0x16 < (sVar5 | 0xf)) {
        uVar7 = sVar5 | 0xf;
      }
      local_14 = 0xffffffff;
      local_24 = piVar1;
      if (uVar7 < 0xfff) {
        pppuVar8 = (undefined4 ***)__2_YAPAXI_Z(uVar7 + 1);
      }
      else {
        ppuVar6 = (undefined4 **)__2_YAPAXI_Z(uVar7 + 0x24);
        pppuVar8 = (undefined4 ***)((int)ppuVar6 + 0x23U & 0xffffffe0);
        pppuVar8[-1] = ppuVar6;
      }
      local_3c = pppuVar8;
      local_2c = sVar5;
      local_28 = uVar7;
      FUN_4200c9a0(pppuVar8,param_2,sVar5);
    }
    *(undefined1 *)((int)pppuVar8 + sVar5) = 0;
    local_14 = 1;
    FUN_413c5050(local_48,&local_3c);
    if (0xf < local_28) {
      uVar7 = local_28 + 1;
      pppuVar8 = (undefined4 ***)local_3c;
      if (0xfff < uVar7) {
        pppuVar8 = (undefined4 ***)local_3c[-1];
        if (0x1f < (uint)((int)local_3c + (-4 - (int)pppuVar8))) {
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar7 = local_28 + 0x24;
      }
      FUN_41da7be5(pppuVar8,uVar7);
    }
    *unaff_FS_OFFSET = local_1c;
    return local_48[0] + 0x28;
  }
  local_48[0] = FUN_41313f00();
  local_14 = 0xffffffff;
  FUN_412abcd0(&local_3c,s_cannot_use_operator___with_a_str_4217bbb8,local_48);
  local_14 = 2;
  FUN_412fff10(local_64,0x131,&local_3c,param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_64,&DAT_421bb0a4);
}
```

## appendCopiedValue · 0x41531c30

Ghidra L11940–11993

```cpp
void __thiscall FUN_41531c30(char *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_58 [28];
  undefined1 local_3c [24];
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_58;
  local_14 = 0xffffffff;
  local_18 = &LAB_41542ee0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*param_1 == '\0') {
    *param_1 = '\x02';
    local_20 = local_58;
    puVar2 = (undefined4 *)__2_YAPAXI_Z(0xc);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    *(undefined4 **)(param_1 + 8) = puVar2;
    iVar3 = 0;
  }
  else {
    if (*param_1 != '\x02') {
      local_24 = FUN_41313f00();
      FUN_412abcd0(local_3c,s_cannot_use_push_back___with_4217bc4b,&local_24);
      local_14 = 0;
      FUN_412fff10(local_58,0x134,local_3c,param_1);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_58,&DAT_421bb0a4);
    }
    iVar1 = *(int *)(param_1 + 8);
    iVar3 = *(int *)(iVar1 + 4);
    local_20 = local_58;
    if (iVar3 != *(int *)(iVar1 + 8)) {
      local_20 = local_58;
      FUN_413174e0(param_2);
      *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 0x10;
      goto LAB_41531cba;
    }
  }
  FUN_41538e30(iVar3,param_2);
LAB_41531cba:
  *unaff_FS_OFFSET = local_1c;
  return;
}
```
