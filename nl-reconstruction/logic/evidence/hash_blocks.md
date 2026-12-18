# hash_blocks

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## processSingleBlock · 0x41e59da0

Ghidra L24256–24268

```cpp
void FUN_41e59da0(undefined4 param_1,undefined4 param_2)

{
  if (DAT_42527ec4 == '\0') {
    FUN_41eb9bf0();
  }
  if (DAT_42527ece != '\0') {
    SHA256_transform(param_1,param_2,0x40,0);
    return;
  }
  FUN_41e59ee0();
  return;
}
```

## processFullBlocks · 0x41e59e00

Ghidra L24274–24308

```cpp
uint __thiscall FUN_41e59e00(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (DAT_42527ec4 == '\0') {
    FUN_41eb9bf0();
  }
  if (DAT_42527ece != '\0') {
    SHA256_transform(param_1[0x30],param_2,param_3,1);
    return param_3 & 0x3f;
  }
  if (DAT_42527ec4 == '\0') {
    FUN_41eb9bf0();
  }
  if (DAT_42527ec5 == '\0') {
    iVar1 = (**(code **)(*param_1 + 0x50))();
    iVar2 = (**(code **)(*param_1 + 0x5c))();
    do {
      iVar3 = param_2;
      if (iVar1 != 0) {
        FUN_41e59c50(iVar2,param_2,0x40);
        iVar3 = iVar2;
      }
      FUN_41e59ee0(param_1[0x30],iVar3);
      param_3 = param_3 - 0x40;
      param_2 = param_2 + 0x40;
    } while (0x3f < param_3);
    return param_3;
  }
  FUN_41e5ab80(param_3 - (param_3 & 0x3f));
  return param_3 & 0x3f;
}
```
