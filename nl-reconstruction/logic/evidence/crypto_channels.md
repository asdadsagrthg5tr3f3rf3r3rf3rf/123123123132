# crypto_channels

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## forwardSingle · 0x41e53da0

Ghidra L22624–22653

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e53da0(int *param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057ebd;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (*(int *)(param_2 + 0x10) == 0) {
    (**(code **)(*param_1 + 0x10))(param_3);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar1 = (**(code **)(*param_1 + 8))(local_54,local_14);
  local_8 = 0;
  FUN_41e53c10(uVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_42236970);
}
```

## forwardFour · 0x41e53e20

Ghidra L14942–14973

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall
FUN_41e53e20(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057ebd;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (*(int *)(param_2 + 0x10) == 0) {
    (**(code **)(*param_1 + 0x18))(param_3,param_4,param_5,param_6);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar1 = (**(code **)(*param_1 + 8))(local_54,local_14);
  local_8 = 0;
  FUN_41e53c10(uVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_42236970);
}
```

## forwardThree · 0x41e53ee0

Ghidra L22249–22279

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall
FUN_41e53ee0(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057efd;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (*(int *)(param_2 + 0x10) == 0) {
    (**(code **)(*param_1 + 0x30))(param_3,param_4,param_5);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar1 = (**(code **)(*param_1 + 8))(local_54,local_14);
  local_8 = 0;
  FUN_41e53c10(uVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_42236970);
}
```

## forwardPair · 0x41e53f70

Ghidra L9760–9789

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e53f70(int *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [24];
  undefined1 local_3c [40];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42057efd;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (*(int *)(param_2 + 0x10) == 0) {
    (**(code **)(*param_1 + 0x34))(param_3,param_4);
    *unaff_FS_OFFSET = local_10;
    return;
  }
  uVar1 = (**(code **)(*param_1 + 8))(local_54,local_14);
  local_8 = 0;
  FUN_41e53c10(uVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_42236970);
}
```
