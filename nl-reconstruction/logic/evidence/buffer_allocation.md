# buffer_allocation

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## leaseTailBuffer · 0x41bce350

Ghidra L18589–18689

```cpp
byte * FUN_41bce350(undefined4 param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  undefined ***pppuVar2;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  byte bVar6;
  uint uVar7;
  int *unaff_FS_OFFSET;
  undefined **local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  char *local_34;
  undefined4 local_30;
  uint local_2c;
  byte *local_28;
  byte *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_44;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3ee20;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  uVar1 = param_3 + 3;
  local_2c = uVar1 >> 2;
  pppuVar2 = &local_44;
  if (param_2 != 0) {
    pbVar4 = *(byte **)(param_2 + 0x18);
    if (pbVar4 == (byte *)0x0) {
      local_28 = *(byte **)(param_2 + 0x1c);
      local_24 = local_28;
      pppuVar2 = &local_44;
      if (local_28 == (byte *)0x0) goto LAB_41bce424;
LAB_41bce3e6:
      if ((local_2c <= *local_28) && ((uint)local_28 % param_4 == 0)) {
        iVar3 = 7;
        pbVar4 = local_28;
        goto LAB_41bce492;
      }
      iVar3 = (pbVar4 == (byte *)0x0) + 6;
    }
    else {
      if ((local_2c <= *pbVar4) && ((uint)pbVar4 % param_4 == 0)) {
        iVar3 = 6;
LAB_41bce492:
        *(undefined4 *)(param_2 + iVar3 * 4) = 0;
        bVar6 = *pbVar4;
        goto LAB_41bce46b;
      }
      local_28 = *(byte **)(param_2 + 0x1c);
      local_24 = pbVar4;
      if (local_28 != (byte *)0x0) goto LAB_41bce3e6;
      iVar3 = 6;
      pppuVar2 = &local_44;
      if (pbVar4 == (byte *)0x0) goto LAB_41bce424;
    }
    *(undefined4 *)(param_2 + iVar3 * 4) = 0;
    __aligned_free(local_24);
    pppuVar2 = (undefined ***)local_20;
  }
LAB_41bce424:
  local_20 = (undefined1 *)pppuVar2;
  uVar7 = 8;
  if (8 < param_4) {
    uVar7 = param_4;
  }
  uVar5 = ((uVar1 & 0xfffffffc) + 1) % uVar7;
  iVar3 = uVar7 - uVar5;
  if (uVar5 == 0) {
    iVar3 = 0;
  }
  pbVar4 = (byte *)__aligned_malloc(iVar3 + (uVar1 & 0xfffffffc) + 1,uVar7);
  if (pbVar4 == (byte *)0x0) {
    local_30 = 0;
    local_34 = s_bad_allocation_42178983;
    local_38 = &LAB_4205a138;
    local_44 = &PTR_LAB_4205a0e4;
    local_3c = 0;
    local_40 = 0;
    ___std_exception_copy(&local_34,&local_40);
    local_44 = (undefined **)&LAB_4205a138;
    local_14 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_44,&DAT_42231ea8);
  }
  bVar6 = 0;
  if (uVar1 < 0x400) {
    bVar6 = (byte)local_2c;
  }
LAB_41bce46b:
  pbVar4[param_3] = bVar6;
  *unaff_FS_OFFSET = local_1c;
  return pbVar4;
}
```

## leaseMiddleBuffer · 0x41beed60

Ghidra L12460–12560

```cpp
byte * FUN_41beed60(undefined4 param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  undefined ***pppuVar2;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  byte bVar6;
  uint uVar7;
  int *unaff_FS_OFFSET;
  undefined **local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  char *local_34;
  undefined4 local_30;
  uint local_2c;
  byte *local_28;
  byte *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_44;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3fee0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  uVar1 = param_3 + 3;
  local_2c = uVar1 >> 2;
  pppuVar2 = &local_44;
  if (param_2 != 0) {
    pbVar4 = *(byte **)(param_2 + 0x10);
    if (pbVar4 == (byte *)0x0) {
      local_28 = *(byte **)(param_2 + 0x14);
      local_24 = local_28;
      pppuVar2 = &local_44;
      if (local_28 == (byte *)0x0) goto LAB_41beee34;
LAB_41beedf6:
      if ((local_2c <= *local_28) && ((uint)local_28 % param_4 == 0)) {
        iVar3 = 5;
        pbVar4 = local_28;
        goto LAB_41beeea2;
      }
      iVar3 = (pbVar4 == (byte *)0x0) + 4;
    }
    else {
      if ((local_2c <= *pbVar4) && ((uint)pbVar4 % param_4 == 0)) {
        iVar3 = 4;
LAB_41beeea2:
        *(undefined4 *)(param_2 + iVar3 * 4) = 0;
        bVar6 = *pbVar4;
        goto LAB_41beee7b;
      }
      local_28 = *(byte **)(param_2 + 0x14);
      local_24 = pbVar4;
      if (local_28 != (byte *)0x0) goto LAB_41beedf6;
      iVar3 = 4;
      pppuVar2 = &local_44;
      if (pbVar4 == (byte *)0x0) goto LAB_41beee34;
    }
    *(undefined4 *)(param_2 + iVar3 * 4) = 0;
    __aligned_free(local_24);
    pppuVar2 = (undefined ***)local_20;
  }
LAB_41beee34:
  local_20 = (undefined1 *)pppuVar2;
  uVar7 = 8;
  if (8 < param_4) {
    uVar7 = param_4;
  }
  uVar5 = ((uVar1 & 0xfffffffc) + 1) % uVar7;
  iVar3 = uVar7 - uVar5;
  if (uVar5 == 0) {
    iVar3 = 0;
  }
  pbVar4 = (byte *)__aligned_malloc(iVar3 + (uVar1 & 0xfffffffc) + 1,uVar7);
  if (pbVar4 == (byte *)0x0) {
    local_30 = 0;
    local_34 = s_bad_allocation_42178983;
    local_38 = &LAB_4205a138;
    local_44 = &PTR_LAB_4205a0e4;
    local_3c = 0;
    local_40 = 0;
    ___std_exception_copy(&local_34,&local_40);
    local_44 = (undefined **)&LAB_4205a138;
    local_14 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_44,&DAT_42231ea8);
  }
  bVar6 = 0;
  if (uVar1 < 0x400) {
    bVar6 = (byte)local_2c;
  }
LAB_41beee7b:
  pbVar4[param_3] = bVar6;
  *unaff_FS_OFFSET = local_1c;
  return pbVar4;
}
```

## leaseFrontBuffer · 0x41bf6920

Ghidra L22009–22108

```cpp
byte * FUN_41bf6920(undefined4 param_1,undefined4 *param_2,int param_3,uint param_4)

{
  uint uVar1;
  undefined ***pppuVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  byte bVar7;
  int iVar8;
  int *unaff_FS_OFFSET;
  undefined **local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  char *local_30;
  undefined4 local_2c;
  uint local_28;
  byte *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_40;
  local_14 = 0xffffffff;
  local_18 = &LAB_41c3ec40;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  uVar1 = param_3 + 3;
  local_28 = uVar1 >> 2;
  pppuVar2 = &local_40;
  if (param_2 != (undefined4 *)0x0) {
    pbVar4 = (byte *)*param_2;
    if (pbVar4 == (byte *)0x0) {
      pbVar5 = (byte *)param_2[1];
      local_24 = pbVar5;
      pppuVar2 = &local_40;
      if (pbVar5 == (byte *)0x0) goto LAB_41bf69e0;
LAB_41bf69b2:
      if ((local_28 <= *pbVar5) && ((uint)pbVar5 % param_4 == 0)) {
        iVar8 = 1;
        pbVar4 = pbVar5;
        goto LAB_41bf6a43;
      }
      uVar3 = (uint)(pbVar4 == (byte *)0x0);
    }
    else {
      if ((local_28 <= *pbVar4) && (iVar8 = 0, (uint)pbVar4 % param_4 == 0)) {
LAB_41bf6a43:
        param_2[iVar8] = 0;
        bVar7 = *pbVar4;
        goto LAB_41bf6a21;
      }
      pbVar5 = (byte *)param_2[1];
      local_24 = pbVar4;
      if (pbVar5 != (byte *)0x0) goto LAB_41bf69b2;
      uVar3 = 0;
      pppuVar2 = &local_40;
      if (pbVar4 == (byte *)0x0) goto LAB_41bf69e0;
    }
    param_2[uVar3] = 0;
    __aligned_free(local_24);
    pppuVar2 = (undefined ***)local_20;
  }
LAB_41bf69e0:
  local_20 = (undefined1 *)pppuVar2;
  uVar3 = 8;
  if (8 < param_4) {
    uVar3 = param_4;
  }
  uVar6 = ((uVar1 & 0xfffffffc) + 1) % uVar3;
  iVar8 = uVar3 - uVar6;
  if (uVar6 == 0) {
    iVar8 = 0;
  }
  pbVar4 = (byte *)__aligned_malloc(iVar8 + (uVar1 & 0xfffffffc) + 1,uVar3);
  if (pbVar4 == (byte *)0x0) {
    local_2c = 0;
    local_30 = s_bad_allocation_42178983;
    local_34 = &LAB_4205a138;
    local_40 = &PTR_LAB_4205a0e4;
    local_38 = 0;
    local_3c = 0;
    ___std_exception_copy(&local_30,&local_3c);
    local_40 = (undefined **)&LAB_4205a138;
    local_14 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_40,&DAT_42231ea8);
  }
  bVar7 = 0;
  if (uVar1 < 0x400) {
    bVar7 = (byte)local_28;
  }
LAB_41bf6a21:
  pbVar4[param_3] = bVar7;
  *unaff_FS_OFFSET = local_1c;
  return pbVar4;
}
```

## retryAlignedAllocation · 0x41e5bae0

Ghidra L13954–13975

```cpp
void FUN_41e5bae0(undefined4 param_1)

{
  int iVar1;
  code *pcVar2;
  undefined1 local_10 [12];
  
  iVar1 = __aligned_malloc(param_1,0x10);
  while( true ) {
    if (iVar1 != 0) {
      return;
    }
    pcVar2 = (code *)_set_new_handler_std__YAP6AXXZP6AXXZ_Z(0);
    if (pcVar2 == (code *)0x0) break;
    _set_new_handler_std__YAP6AXXZP6AXXZ_Z(pcVar2);
    (*pcVar2)();
    iVar1 = __aligned_malloc(param_1,0x10);
  }
  FUN_41da8c98();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231ea8);
}
```

## retryAllocation · 0x41e5bb70

Ghidra L17038–17059

```cpp
void FUN_41e5bb70(undefined4 param_1)

{
  int iVar1;
  code *pcVar2;
  undefined1 local_10 [12];
  
  iVar1 = FUN_42032493(param_1);
  while( true ) {
    if (iVar1 != 0) {
      return;
    }
    pcVar2 = (code *)_set_new_handler_std__YAP6AXXZP6AXXZ_Z(0);
    if (pcVar2 == (code *)0x0) break;
    _set_new_handler_std__YAP6AXXZP6AXXZ_Z(pcVar2);
    (*pcVar2)();
    iVar1 = FUN_42032493(param_1);
  }
  FUN_41da8c98();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231ea8);
}
```
