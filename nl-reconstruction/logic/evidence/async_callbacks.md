# async_callbacks

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## dispatchMessageCopy · 0x41bf1e70

Ghidra L11836–11934

```cpp
/* WARNING: Unable to track spacebase fully for stack */

void __thiscall FUN_41bf1e70(int param_1,undefined8 *param_2)

{
  code *pcVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int *unaff_FS_OFFSET;
  undefined8 uVar4;
  undefined1 local_164 [132];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined4 local_d0;
  undefined8 local_54;
  int local_4c;
  undefined ***pppuStack_48;
  undefined ***local_44;
  code *local_40;
  undefined1 *local_3c;
  undefined **local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined **local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_40;
  local_3c = (undefined1 *)&local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c40a30;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*(int *)(param_1 + 0x10) != 0) {
    pcVar1 = *(code **)(*(int *)(param_1 + 0x14) + 0xc);
    if (pcVar1 == (code *)0x0) {
      local_44 = *(undefined ****)(*(int *)(param_1 + 0x14) + 8);
      uVar4 = *param_2;
      local_40 = (code *)local_44;
      local_20 = (undefined1 *)&local_40;
      FUN_4200c9a0(local_164,param_2 + 1,0x84,uVar4);
      local_e0 = *(undefined8 *)((int)param_2 + 0x8c);
      local_d8 = *(undefined8 *)((int)param_2 + 0x94);
      local_d0 = *(undefined4 *)((int)param_2 + 0x9c);
      FUN_41be1430(param_2 + 0x14);
      local_54 = param_2[0x23];
      local_4c = *(int *)(param_2 + 0x24);
      local_44 = &local_38;
      FUN_41c21ce0(uVar4);
      puVar2 = local_3c;
      local_14 = 1;
      *(undefined ****)(local_3c + -4) = &local_2c;
      *(int *)(puVar2 + -8) = param_1;
      pcVar1 = local_40;
      puVar3 = (undefined4 *)(puVar2 + -0xc);
      *(undefined4 *)(puVar2 + -0xc) = 0x41bf1f72;
      (*pcVar1)();
      if (local_2c != (undefined **)0x0) {
        pcVar1 = (code *)*local_2c;
        local_14 = 0;
        puVar3[1] = 0;
        *puVar3 = local_2c;
        puVar3[-1] = 0x41bf1f8a;
        (*pcVar1)();
      }
    }
    else {
      local_44 = (undefined ***)param_2;
      pppuStack_48 = (undefined ***)&LAB_41c01590;
      local_54 = CONCAT44(0x41bf1ebf,(undefined4)local_54);
      local_4c = param_1;
      local_20 = (undefined1 *)&local_40;
      (*pcVar1)();
    }
    *unaff_FS_OFFSET = local_1c;
    return;
  }
  pppuStack_48 = (undefined ***)&local_34;
  local_30 = 0;
  local_34 = 0;
  local_38 = &PTR_LAB_420f8a94;
  local_2c = &PTR_LAB_4205a0e4;
  local_44 = (undefined ***)&local_28;
  local_24 = 0;
  local_28 = 0;
  local_4c = 0x41bf1fd7;
  ___std_exception_copy();
  local_2c = &PTR_LAB_420f8a94;
  local_14 = 2;
  pppuStack_48 = &local_2c;
  local_44 = (undefined ***)&DAT_4222685c;
                    /* WARNING: Subroutine does not return */
  local_4c = 0x41bf1ff6;
  __CxxThrowException_8();
}
```

## notifyWhenIdle · 0x41bf7d50

Ghidra L21683–21745

```cpp
void __fastcall FUN_41bf7d50(int param_1)

{
  int *piVar1;
  int iVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_48 [4];
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_48;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3fb90;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  LOCK();
  piVar1 = (int *)(param_1 + 0x18);
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (*piVar1 == 0) {
    LOCK();
    iVar2 = *(int *)(param_1 + 0x1c);
    *(int *)(param_1 + 0x1c) = 1;
    UNLOCK();
    if (iVar2 == 0) {
      LOCK();
      iVar2 = *(int *)(param_1 + 0x20);
      *(int *)(param_1 + 0x20) = 1;
      UNLOCK();
      if (iVar2 == 0) {
        iVar2 = (*DAT_421b8f00)(*(undefined4 *)(param_1 + 0x14),0,0,0);
        if (iVar2 == 0) {
          iVar2 = (*DAT_421b8de8)();
          if (iVar2 != 0) {
            FUN_4131c0b0(iVar2,&PTR_PTR_42264d4c,&DAT_4217808d);
            local_34 = &PTR_LAB_4205a0e4;
            local_2c = 0;
            local_30 = 0;
            ___std_exception_copy(local_44,&local_30);
            local_24 = local_38;
            local_28 = local_3c;
            local_34 = &PTR_LAB_4205fe10;
            local_14 = 0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_34,&DAT_42203d7c);
          }
        }
      }
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return;
}
```

## initializeContext · 0x41bfa0b0

Ghidra L8226–8418

```cpp
int __thiscall FUN_41bfa0b0(int param_1,undefined4 param_2)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 local_4c [4];
  undefined1 local_48 [8];
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  undefined **local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_4c;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c40840;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  *(undefined4 *)(param_1 + 4) = 0;
  FUN_41be3ad0();
  FUN_41e42e10();
  local_38 = param_1 + 8;
  switch(param_2) {
  case 0:
  case 1:
  case 2:
    local_14 = 0;
    FUN_4131c0b0(0x2726,&PTR_PTR_42264d4c,s_context_42177528);
    local_34 = &PTR_LAB_4205a0e4;
    local_2c = 0;
    local_30 = 0;
    ___std_exception_copy(local_48,&local_30);
    local_24 = local_3c;
    local_28 = local_40;
    local_34 = &PTR_LAB_4205fe10;
    local_14 = 2;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_34,&DAT_42203d7c);
  case 3:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa165;
  case 4:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa165;
  case 5:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa165:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      FUN_41e492b0(iVar1,0x7b,0x300,0);
      uVar2 = 0x300;
LAB_41bfa2b2:
      uVar3 = 0x7c;
      iVar1 = *(int *)(param_1 + 4);
LAB_41bfa2b7:
      FUN_41e492b0(iVar1,uVar3,uVar2,0);
      iVar1 = *(int *)(param_1 + 4);
      if (iVar1 != 0) goto LAB_41bfa2e5;
    }
    goto LAB_41bfa2d9;
  case 6:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa1a3;
  case 7:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa1a3;
  case 8:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa1a3:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      FUN_41e492b0(iVar1,0x7b,0x301,0);
      uVar2 = 0x301;
      goto LAB_41bfa2b2;
    }
    goto LAB_41bfa2d9;
  case 9:
    uVar3 = FUN_41e4d6b0();
    break;
  case 10:
    uVar3 = FUN_41e4d6d0();
    break;
  case 0xb:
    uVar3 = FUN_41e4d6c0();
    break;
  case 0xc:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa259;
  case 0xd:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa259;
  case 0xe:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa259:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      FUN_41e492b0(iVar1,0x7b,0x302,0);
      uVar2 = 0x302;
      goto LAB_41bfa2b2;
    }
    goto LAB_41bfa2d9;
  case 0xf:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa1fd;
  case 0x10:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa1fd;
  case 0x11:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa1fd:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      FUN_41e492b0(iVar1,0x7b,0x303,0);
      uVar2 = 0x303;
      goto LAB_41bfa2b2;
    }
    goto LAB_41bfa2d9;
  case 0x12:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa289;
  case 0x13:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa289;
  case 0x14:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa289:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      FUN_41e492b0(iVar1,0x7b,0x304,0);
      uVar2 = 0x304;
      goto LAB_41bfa2b2;
    }
    goto LAB_41bfa2d9;
  case 0x15:
    uVar3 = FUN_41e4d6b0();
    goto LAB_41bfa234;
  case 0x16:
    uVar3 = FUN_41e4d6d0();
    goto LAB_41bfa234;
  case 0x17:
    uVar3 = FUN_41e4d6c0();
LAB_41bfa234:
    iVar1 = FUN_41e47a50(uVar3);
    *(int *)(param_1 + 4) = iVar1;
    if (iVar1 != 0) {
      uVar2 = 0x301;
      uVar3 = 0x7b;
      goto LAB_41bfa2b7;
    }
    goto LAB_41bfa2d9;
  default:
    uVar3 = 0;
  }
  iVar1 = FUN_41e47a50(uVar3);
  *(int *)(param_1 + 4) = iVar1;
  if (iVar1 == 0) {
LAB_41bfa2d9:
    iVar1 = FUN_41e42d90();
    if (iVar1 != 0) {
      local_14 = 0;
      FUN_4131c0b0(iVar1,&PTR_PTR_422645b8,s_context_42177528);
      local_34 = &PTR_LAB_4205a0e4;
      local_2c = 0;
      local_30 = 0;
      ___std_exception_copy(local_48,&local_30);
      local_24 = local_3c;
      local_28 = local_40;
      local_34 = &PTR_LAB_4205fe10;
      local_14 = 1;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_34,&DAT_42203d7c);
    }
    iVar1 = *(int *)(param_1 + 4);
  }
LAB_41bfa2e5:
  FUN_41e47820(iVar1,0x20000);
  *unaff_FS_OFFSET = local_1c;
  return param_1;
}
```

## onIdle · 0x41bfaad0

Ghidra L16130–16231

```cpp
int __thiscall FUN_41bfaad0(int param_1,undefined4 *param_2)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined **local_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  undefined ***local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_70;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3f480;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*(int *)(param_1 + 0x18) == 0) {
    LOCK();
    iVar1 = *(int *)(param_1 + 0x1c);
    *(int *)(param_1 + 0x1c) = 1;
    UNLOCK();
    if (iVar1 == 0) {
      LOCK();
      iVar1 = *(int *)(param_1 + 0x20);
      *(int *)(param_1 + 0x20) = 1;
      UNLOCK();
      if (((iVar1 == 0) &&
          (iVar1 = (*DAT_421b8f00)(*(undefined4 *)(param_1 + 0x14),0,0,0), iVar1 == 0)) &&
         (iVar1 = (*DAT_421b8de8)(), iVar1 != 0)) {
        FUN_4131c0b0(iVar1,&PTR_PTR_42264d4c,&DAT_4217808d);
        local_70 = &PTR_LAB_4205a0e4;
        uStack_68 = 0;
        uStack_6c = 0;
        ___std_exception_copy(&local_34,&uStack_6c);
        local_60 = local_28;
        uStack_64 = local_2c;
        local_70 = &PTR_LAB_4205fe10;
        local_14 = 0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_70,&DAT_42203d7c);
      }
    }
    *param_2 = 0;
    param_2[1] = &PTR_PTR_420e26d4;
    local_24 = 0;
  }
  else {
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_20 = (undefined1 *)&local_70;
    FUN_41da90e4(&local_44);
    local_60 = 0;
    uStack_5c = 0;
    uStack_58 = 0;
    uStack_54 = 0;
    local_70 = (undefined **)0x0;
    uStack_6c = 0;
    uStack_68 = 0;
    uStack_64 = 0;
    local_4c = 0;
    local_50 = 0;
    local_38 = param_1 + 0x14;
    local_34 = &local_70;
    local_3c = param_1;
    local_30 = (*DAT_421b8f84)(DAT_42518c98);
    (*DAT_421b8f88)(DAT_42518c98,&local_38);
    local_24 = 0;
    while( true ) {
      local_14 = 1;
      iVar1 = FUN_41bd2890(0xffffffff,&local_70,param_2);
      if (iVar1 == 0) break;
      local_24 = local_24 + 1;
      if (local_24 == 0) {
        local_24 = -1;
      }
    }
    (*DAT_421b8f88)(DAT_42518c98,local_30);
    FUN_41becb30();
  }
  *unaff_FS_OFFSET = local_1c;
  return local_24;
}
```

## dispatchAlternateMessage · 0x41bfad20

Ghidra L9369–9462

```cpp
/* WARNING: Unable to track spacebase fully for stack */

void __thiscall FUN_41bfad20(int param_1,undefined8 *param_2)

{
  code *pcVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int *unaff_FS_OFFSET;
  undefined8 uVar4;
  undefined1 local_15c [132];
  undefined8 local_d8;
  undefined8 local_d0;
  undefined4 local_c8;
  undefined4 uStack_50;
  undefined8 local_4c;
  undefined ***local_44;
  code *local_40;
  undefined1 *local_3c;
  undefined **local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined **local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_40;
  local_3c = (undefined1 *)&local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3fe60;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*(int *)(param_1 + 0x10) != 0) {
    pcVar1 = *(code **)(*(int *)(param_1 + 0x14) + 0xc);
    if (pcVar1 == (code *)0x0) {
      local_44 = *(undefined ****)(*(int *)(param_1 + 0x14) + 8);
      uVar4 = *param_2;
      local_40 = (code *)local_44;
      local_20 = (undefined1 *)&local_40;
      FUN_4200c9a0(local_15c,param_2 + 1,0x84,uVar4);
      local_d8 = *(undefined8 *)((int)param_2 + 0x8c);
      local_d0 = *(undefined8 *)((int)param_2 + 0x94);
      local_c8 = *(undefined4 *)((int)param_2 + 0x9c);
      FUN_41be1430(param_2 + 0x14);
      local_4c = param_2[0x23];
      local_44 = &local_38;
      FUN_41c3b370(uVar4);
      puVar2 = local_3c;
      local_14 = 1;
      *(undefined ****)(local_3c + -4) = &local_2c;
      *(int *)(puVar2 + -8) = param_1;
      pcVar1 = local_40;
      puVar3 = (undefined4 *)(puVar2 + -0xc);
      *(undefined4 *)(puVar2 + -0xc) = 0x41bfae16;
      (*pcVar1)();
      if (local_2c != (undefined **)0x0) {
        pcVar1 = (code *)*local_2c;
        local_14 = 0;
        puVar3[1] = 0;
        *puVar3 = local_2c;
        puVar3[-1] = 0x41bfae2e;
        (*pcVar1)();
      }
    }
    else {
      local_44 = (undefined ***)param_2;
      local_4c = CONCAT44(&LAB_41bd4a20,param_1);
      uStack_50 = 0x41bfad6f;
      local_20 = (undefined1 *)&local_40;
      (*pcVar1)();
    }
    *unaff_FS_OFFSET = local_1c;
    return;
  }
  local_30 = 0;
  local_34 = 0;
  local_38 = &PTR_LAB_420f8a94;
  local_2c = &PTR_LAB_4205a0e4;
  local_44 = (undefined ***)&local_28;
  local_24 = 0;
  local_28 = 0;
  local_4c = CONCAT44(&local_34,0x41bfae7b);
  ___std_exception_copy();
  local_2c = &PTR_LAB_420f8a94;
  local_14 = 2;
  local_44 = (undefined ***)&DAT_4222685c;
  local_4c = CONCAT44(&local_2c,0x41bfae9a);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8();
}
```

## dispatchEmbeddedMessage · 0x41c30d70

Ghidra L22412–22508

```cpp
/* WARNING: Unable to track spacebase fully for stack */

void __thiscall FUN_41c30d70(int param_1,int param_2)

{
  code *pcVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_164 [132];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined4 local_d0;
  undefined8 local_54;
  int local_4c;
  undefined ***pppuStack_48;
  undefined ***local_44;
  code *local_40;
  undefined1 *local_3c;
  undefined **local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined **local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_40;
  local_3c = (undefined1 *)&local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c40390;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (*(int *)(param_1 + 0x10) != 0) {
    pcVar1 = *(code **)(*(int *)(param_1 + 0x14) + 0xc);
    if (pcVar1 == (code *)0x0) {
      local_44 = *(undefined ****)(*(int *)(param_1 + 0x14) + 8);
      local_40 = (code *)local_44;
      local_20 = (undefined1 *)&local_40;
      FUN_4200c9a0(local_164,param_2 + 0x20,0x84);
      local_e0 = *(undefined8 *)(param_2 + 0xa4);
      local_d8 = *(undefined8 *)(param_2 + 0xac);
      local_d0 = *(undefined4 *)(param_2 + 0xb4);
      FUN_41be1430(param_2 + 0xb8);
      local_54 = *(undefined8 *)(param_2 + 0x130);
      local_4c = *(undefined4 *)(param_2 + 0x138);
      local_44 = &local_38;
      FUN_41beb3c0();
      puVar2 = local_3c;
      local_14 = 1;
      *(undefined ****)(local_3c + -4) = &local_2c;
      *(int *)(puVar2 + -8) = param_1;
      pcVar1 = local_40;
      puVar3 = (undefined4 *)(puVar2 + -0xc);
      *(undefined4 *)(puVar2 + -0xc) = 0x41c30e90;
      (*pcVar1)();
      if (local_2c != (undefined **)0x0) {
        pcVar1 = (code *)*local_2c;
        local_14 = 0;
        puVar3[1] = 0;
        *puVar3 = local_2c;
        puVar3[-1] = 0x41c30ea8;
        (*pcVar1)();
      }
    }
    else {
      local_44 = (undefined ***)param_2;
      pppuStack_48 = (undefined ***)&LAB_41bf4390;
      local_54 = CONCAT44(0x41c30dbf,(undefined4)local_54);
      local_4c = param_1;
      local_20 = (undefined1 *)&local_40;
      (*pcVar1)();
    }
    *unaff_FS_OFFSET = local_1c;
    return;
  }
  pppuStack_48 = (undefined ***)&local_34;
  local_30 = 0;
  local_34 = 0;
  local_38 = &PTR_LAB_420f8a94;
  local_2c = &PTR_LAB_4205a0e4;
  local_44 = (undefined ***)&local_28;
  local_24 = 0;
  local_28 = 0;
  local_4c = 0x41c30ef5;
  ___std_exception_copy();
  local_2c = &PTR_LAB_420f8a94;
  local_14 = 2;
  pppuStack_48 = &local_2c;
  local_44 = (undefined ***)&DAT_4222685c;
                    /* WARNING: Subroutine does not return */
  local_4c = 0x41c30f14;
  __CxxThrowException_8();
}
```
