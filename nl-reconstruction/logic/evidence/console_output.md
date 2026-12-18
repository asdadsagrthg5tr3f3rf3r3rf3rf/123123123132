# console_output

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## writeFormattedBuffer · 0x41bc0660

Ghidra L24839–24918

```cpp
undefined4 FUN_41bc0660(undefined4 param_1)

{
  undefined4 *puVar1;
  size_t sVar2;
  int iVar3;
  uint uVar4;
  undefined4 ****ppppuVar5;
  undefined4 uVar6;
  int *unaff_FS_OFFSET;
  undefined4 local_4f8;
  undefined4 ***local_4f4 [4];
  int local_4e4;
  uint local_4e0;
  undefined1 *local_4dc;
  int local_4d8 [26];
  undefined **local_470 [18];
  char local_428 [1024];
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_4f8;
  local_18 = 0xffffffff;
  local_1c = &LAB_41bc1710;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  FUN_41bc1cf0(local_4f4);
  if (local_4e4 == 0) {
    uVar6 = 0;
  }
  else {
    ppppuVar5 = local_4f4;
    if (7 < local_4e0) {
      ppppuVar5 = (undefined4 ****)local_4f4[0];
    }
    local_18 = 1;
    FUN_419951e0(ppppuVar5,8,0x40,1);
    local_4dc = &stack0x00000008;
    puVar1 = (undefined4 *)FUN_412e95b0();
    FUN_420102c4(*puVar1,puVar1[1],local_428,0x400,0xffffffff,param_1,0,&stack0x00000008);
    local_18 = 2;
    FUN_412ff910(local_4d8,local_428);
    FUN_413c7110();
    iVar3 = g_hConsole;
    if (g_hConsole == 0) {
      local_4f8 = 0;
    }
    else {
      sVar2 = _strlen(local_428);
      iVar3 = (*DAT_421b8fc4)(iVar3,local_428,sVar2,0,0);
      local_4f8 = CONCAT31((int3)((uint)iVar3 >> 8),iVar3 != 0);
    }
    *(undefined ***)((int)local_4d8 + *(int *)(local_4d8[0] + 4)) = &PTR_LAB_42070b60;
    *(int *)((int)local_4d8 + *(int *)(local_4d8[0] + 4) + -4) = *(int *)(local_4d8[0] + 4) + -0x68;
    FUN_413c54c0();
    local_470[0] = &PTR_LAB_42070028;
    local_18 = 0;
    __Ios_base_dtor_ios_base_std__CAXPAV12__Z(local_470);
    uVar6 = local_4f8;
  }
  if (7 < local_4e0) {
    uVar4 = local_4e0 * 2 + 2;
    ppppuVar5 = (undefined4 ****)local_4f4[0];
    if (0xfff < uVar4) {
      ppppuVar5 = (undefined4 ****)local_4f4[0][-1];
      if (0x1f < (uint)((int)local_4f4[0] + (-4 - (int)ppppuVar5))) {
                    /* WARNING: Subroutine does not return */
        FUN_42028cef();
      }
      uVar4 = local_4e0 * 2 + 0x25;
    }
    FUN_41da7be5(ppppuVar5,uVar4);
  }
  *unaff_FS_OFFSET = local_20;
  return uVar6;
}
```
