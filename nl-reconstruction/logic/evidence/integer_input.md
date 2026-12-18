# integer_input

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## readBigEndianInteger · 0x41e5c280

Ghidra L7896–7973

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_41e5c280(int param_1,int *param_2,uint param_3,int param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int *unaff_FS_OFFSET;
  bool bVar6;
  undefined8 uVar7;
  byte local_55;
  undefined1 local_54 [40];
  undefined1 local_2c [24];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_420547cd;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  uVar7 = (**(code **)(*param_2 + 0x40))(local_14);
  if (((int)((ulonglong)uVar7 >> 0x20) == 0) && ((uint)uVar7 < param_3)) {
    FUN_4131bff0(s_Integer__input_length_is_too_sma_4218e444);
    local_8 = 0;
    FUN_41e50c80(local_2c);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421d25f0);
  }
  (**(code **)(*param_2 + 0x54))(&local_55);
  if ((param_4 == 1) && ((char)local_55 < '\0')) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  *(undefined4 *)(param_1 + 0x14) = uVar2;
  for (; param_3 != 0; param_3 = param_3 - 1) {
    if (*(int *)(param_1 + 0x14) == 0) {
      bVar6 = local_55 == 0;
    }
    else {
      bVar6 = local_55 == 0xff;
    }
    if (!bVar6) break;
    (**(code **)(*param_2 + 0x58))(1,0);
    (**(code **)(*param_2 + 0x54))(&local_55);
  }
  uVar2 = FUN_41e676d0(param_3 + 3 >> 2);
  FUN_41e5c890(uVar2);
  uVar5 = param_3;
  for (uVar3 = param_3; uVar3 != 0; uVar3 = uVar3 - 1) {
    uVar5 = uVar5 - 1;
    (**(code **)(*param_2 + 0x4c))(&local_55);
    puVar1 = (uint *)(*(int *)(param_1 + 0x10) + (uVar5 & 0xfffffffc));
    *puVar1 = *puVar1 | (uint)local_55 << (sbyte)((uVar5 & 3) << 3);
  }
  if (*(int *)(param_1 + 0x14) == 1) {
    iVar4 = *(int *)(param_1 + 0xc);
    if (param_3 < (uint)(iVar4 * 4)) {
      do {
        puVar1 = (uint *)(*(int *)(param_1 + 0x10) + (param_3 & 0xfffffffc));
        uVar3 = param_3 & 3;
        param_3 = param_3 + 1;
        *puVar1 = *puVar1 | 0xff << (sbyte)(uVar3 << 3);
        iVar4 = *(int *)(param_1 + 0xc);
      } while (param_3 < (uint)(iVar4 * 4));
    }
    FUN_41e5d0d0(*(undefined4 *)(param_1 + 0x10),iVar4);
  }
  *unaff_FS_OFFSET = local_10;
  return;
}
```
