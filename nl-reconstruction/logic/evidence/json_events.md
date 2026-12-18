# json_events

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## startArray · 0x415466a0

Ghidra L12566–12614

```cpp
undefined4 __thiscall FUN_415466a0(int param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_70 [28];
  undefined1 local_54 [24];
  undefined4 local_3c [6];
  char *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_70;
  local_14 = 0xffffffff;
  local_18 = &LAB_41555220;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_54[0] = 2;
  local_3c[0] = FUN_415467e0(local_54);
  puVar1 = *(undefined4 **)(param_1 + 8);
  if (puVar1 == *(undefined4 **)(param_1 + 0xc)) {
    FUN_412f0f50(puVar1,local_3c);
  }
  else {
    *puVar1 = local_3c[0];
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 4;
  }
  if (param_2 != 0xffffffff) {
    local_24 = *(char **)(*(int *)(param_1 + 8) + -4);
    uVar2 = 1;
    if ((uint)(int)*local_24 < 3) {
      uVar2 = *(uint *)(&DAT_4209e488 + *local_24 * 4);
    }
    if (uVar2 < param_2) {
      FUN_412bc730(local_54,param_2);
      local_14 = 0;
      FUN_41433570(local_3c,s_excessive_array_size__4217c092,local_54);
      local_14 = 1;
      FUN_412c58d0(local_70,0x198,local_3c,local_24);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_70,&DAT_421bb17c);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return 1;
}
```

## failRead · 0x41549290

Ghidra L15591–15608

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall
FUN_41549290(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_28 [32];
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)auStack_28;
  *(undefined1 *)(param_1 + 0x14) = 1;
  if (*(char *)(param_1 + 0x15) == '\0') {
    return 0;
  }
  FUN_41548560(param_4);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(auStack_28,&DAT_421d086c);
}
```

## startObject · 0x41551c30

Ghidra L10822–10870

```cpp
undefined4 __thiscall FUN_41551c30(int param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_70 [28];
  undefined1 local_54 [24];
  undefined4 local_3c [6];
  char *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_70;
  local_14 = 0xffffffff;
  local_18 = &LAB_41555110;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_54[0] = 1;
  local_3c[0] = FUN_415467e0(local_54);
  puVar1 = *(undefined4 **)(param_1 + 8);
  if (puVar1 == *(undefined4 **)(param_1 + 0xc)) {
    FUN_412f0f50(puVar1,local_3c);
  }
  else {
    *puVar1 = local_3c[0];
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 4;
  }
  if (param_2 != 0xffffffff) {
    local_24 = *(char **)(*(int *)(param_1 + 8) + -4);
    uVar2 = 1;
    if ((uint)(int)*local_24 < 3) {
      uVar2 = *(uint *)(&DAT_4209e488 + *local_24 * 4);
    }
    if (uVar2 < param_2) {
      FUN_412bc730(local_54,param_2);
      local_14 = 0;
      FUN_41433570(local_3c,s_excessive_object_size__4217c0a9,local_54);
      local_14 = 1;
      FUN_412c58d0(local_70,0x198,local_3c,local_24);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_70,&DAT_421bb17c);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return 1;
}
```

## startFilteredObject · 0x41578b50

Ghidra L16887–16949

```cpp
undefined4 __thiscall FUN_41578b50(int param_1,uint param_2)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_7c [28];
  undefined1 local_60 [24];
  int local_48 [6];
  undefined1 local_30 [4];
  undefined4 local_2c;
  char *local_28;
  undefined1 local_21;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_7c;
  local_14 = 0xffffffff;
  local_18 = &LAB_4158ff70;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_48[0] = *(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2;
  local_60[0] = 0;
  if (*(int **)(param_1 + 0x5c) == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_41da8dac();
  }
  local_20 = local_7c;
  local_21 = (**(code **)(**(int **)(param_1 + 0x5c) + 8))(local_48,local_60,param_1 + 0x68);
  FUN_4157a6e0(&local_21);
  local_48[0] = CONCAT31(local_48[0]._1_3_,1);
  FUN_41586e20(local_30,local_48,1);
  puVar1 = *(undefined4 **)(param_1 + 8);
  if (puVar1 == *(undefined4 **)(param_1 + 0xc)) {
    FUN_412f0f50(puVar1,&local_2c);
    iVar2 = *(int *)(param_1 + 8);
  }
  else {
    *puVar1 = local_2c;
    iVar2 = *(int *)(param_1 + 8) + 4;
    *(int *)(param_1 + 8) = iVar2;
  }
  if ((param_2 != 0xffffffff) && (local_28 = *(char **)(iVar2 + -4), local_28 != (char *)0x0)) {
    uVar3 = 1;
    if ((uint)(int)*local_28 < 3) {
      uVar3 = *(uint *)(&DAT_420a0350 + *local_28 * 4);
    }
    if (uVar3 < param_2) {
      FUN_412bc730(local_60,param_2);
      local_14 = 0;
      FUN_41433570(local_48,s_excessive_object_size__4217c0a9,local_60);
      local_14 = 1;
      FUN_412c58d0(local_7c,0x198,local_48,local_28);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_7c,&DAT_421bb17c);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return 1;
}
```

## finishFilteredObject · 0x415856d0

Ghidra L14754–14936

```cpp
undefined4 __fastcall FUN_415856d0(uint param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int *piVar11;
  int *piVar12;
  int *piVar13;
  byte *pbVar14;
  int *unaff_FS_OFFSET;
  bool bVar15;
  undefined1 uVar16;
  undefined1 *puVar17;
  undefined8 uVar18;
  undefined1 local_68 [24];
  int local_50 [7];
  byte *local_34;
  uint local_30;
  undefined1 *local_2c;
  byte *local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_68;
  local_14 = 0xffffffff;
  local_18 = &LAB_415901a0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  puVar2 = local_68;
  if (*(int *)(*(int *)(param_1 + 8) + -4) != 0) {
    local_50[0] = (*(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2) + -1;
    local_68[0] = 1;
    if (*(int **)(param_1 + 0x5c) == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_41da8dac();
    }
    puVar17 = local_68;
    uVar16 = 0x30;
    local_20 = local_68;
    uVar4 = (**(code **)(**(int **)(param_1 + 0x5c) + 8))(local_50);
    puVar2 = local_20;
    if ((char)uVar4 == '\0') {
      uVar18 = CONCAT44(uVar4,puVar17);
      local_2c = local_68;
      FUN_413174e0(param_1 + 0x68);
      puVar2 = *(undefined1 **)(*(int *)(param_1 + 8) + -4);
      uVar1 = *puVar2;
      *puVar2 = uVar16;
      *(undefined8 *)(puVar2 + 8) = uVar18;
      local_14 = 0;
      local_30 = param_1;
      FUN_4130ed20(uVar1);
      param_1 = local_30;
      puVar2 = local_20;
    }
  }
  local_20 = puVar2;
  uVar9 = *(uint *)(param_1 + 0x1c);
  uVar5 = uVar9 & 0x1f;
  uVar10 = 0xffffffff;
  if (uVar5 != 0) {
    uVar10 = uVar5 - 1 >> 5;
  }
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -4;
  uVar8 = (uVar9 >> 5) + 0x38000000;
  if (-1 < (int)uVar9) {
    uVar8 = uVar9 >> 5;
  }
  FUN_41587170(local_50,uVar8 * 4 + *(int *)(param_1 + 0x10) + uVar10 * 4,uVar5 - 1 & 0x1f);
  local_2c = *(undefined1 **)(param_1 + 8);
  if ((((undefined1 *)*(int *)(param_1 + 4) == local_2c) ||
      (pbVar3 = *(byte **)((int)local_2c + -4), pbVar3 == (byte *)0x0)) ||
     (uVar9 = (uint)*pbVar3, 1 < (byte)(*pbVar3 - 1))) goto LAB_415859a8;
  local_28 = (byte *)0x0;
  pbVar7 = pbVar3;
  local_30 = uVar9;
  if (uVar9 == 2) {
    local_28 = (byte *)**(undefined4 **)(pbVar3 + 8);
    local_24 = -0x80000000;
LAB_41585834:
    piVar12 = (int *)0x0;
  }
  else {
    if (uVar9 != 1) {
      local_24 = 0;
      goto LAB_41585834;
    }
    piVar12 = *(int **)**(undefined4 **)(pbVar3 + 8);
    local_24 = -0x80000000;
  }
  while( true ) {
    piVar11 = (int *)0x0;
    if ((char)uVar9 == '\x02') {
      pbVar14 = *(byte **)(*(int *)(pbVar7 + 8) + 4);
      iVar6 = -0x80000000;
    }
    else {
      iVar6 = 1;
      if (uVar9 == 1) {
        piVar11 = (int *)**(undefined4 **)(pbVar7 + 8);
        iVar6 = -0x80000000;
      }
      pbVar14 = (byte *)0x0;
    }
    local_34 = pbVar3;
    if (pbVar3 != pbVar7) {
      local_14 = 0xffffffff;
      FUN_4131bff0();
      local_14 = 1;
      FUN_412c18b0(local_50,0xd4,local_68,pbVar3);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_50,&DAT_421bb064);
    }
    if ((char)local_30 == '\x01') {
      if (piVar11 == piVar12) goto LAB_415859a8;
    }
    else if (local_30 == 2) {
      if (pbVar14 == local_28) goto LAB_415859a8;
    }
    else if (local_24 == iVar6) goto LAB_415859a8;
    pbVar7 = local_28;
    if (*pbVar3 != 2) {
      if (*pbVar3 == 1) {
        pbVar7 = (byte *)(piVar12 + 10);
      }
      else {
        pbVar7 = pbVar3;
        if (local_24 != 0) {
          local_14 = 0xffffffff;
          FUN_4131bff0();
          local_14 = 2;
          FUN_412c18b0(local_50,0xd6,local_68,pbVar3);
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(local_50,&DAT_421bb064);
        }
      }
    }
    if (*pbVar7 == 9) break;
    local_30 = (uint)*pbVar3;
    if (local_30 == 2) {
      local_28 = local_28 + 0x10;
    }
    else if (local_30 == 1) {
      piVar11 = (int *)piVar12[2];
      piVar13 = piVar12;
      if (*(char *)(piVar12[2] + 0xd) == '\0') {
        do {
          piVar12 = piVar11;
          piVar11 = (int *)*piVar12;
        } while (*(char *)(*piVar12 + 0xd) == '\0');
      }
      else {
        do {
          piVar12 = (int *)piVar13[1];
          if (*(char *)((int)piVar12 + 0xd) != '\0') break;
          bVar15 = piVar13 == (int *)piVar12[2];
          piVar13 = piVar12;
        } while (bVar15);
      }
    }
    else {
      local_24 = local_24 + 1;
    }
    uVar9 = (uint)**(byte **)((int)local_2c + -4);
    pbVar7 = *(byte **)((int)local_2c + -4);
  }
  local_14 = 0xffffffff;
  FUN_41585d40(local_50,pbVar3,piVar12,local_28,local_24);
LAB_415859a8:
  *unaff_FS_OFFSET = local_1c;
  return 1;
}
```

## startFilteredArray · 0x41585bb0

Ghidra L23427–23489

```cpp
undefined4 __thiscall FUN_41585bb0(int param_1,uint param_2)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int *unaff_FS_OFFSET;
  undefined1 local_7c [28];
  undefined1 local_60 [24];
  int local_48 [6];
  undefined1 local_30 [4];
  undefined4 local_2c;
  char *local_28;
  undefined1 local_21;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_7c;
  local_14 = 0xffffffff;
  local_18 = &LAB_4158ff80;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  local_48[0] = *(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2;
  local_60[0] = 2;
  if (*(int **)(param_1 + 0x5c) == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_41da8dac();
  }
  local_20 = local_7c;
  local_21 = (**(code **)(**(int **)(param_1 + 0x5c) + 8))(local_48,local_60,param_1 + 0x68);
  FUN_4157a6e0(&local_21);
  local_48[0] = CONCAT31(local_48[0]._1_3_,2);
  FUN_41586e20(local_30,local_48,1);
  puVar1 = *(undefined4 **)(param_1 + 8);
  if (puVar1 == *(undefined4 **)(param_1 + 0xc)) {
    FUN_412f0f50(puVar1,&local_2c);
    iVar2 = *(int *)(param_1 + 8);
  }
  else {
    *puVar1 = local_2c;
    iVar2 = *(int *)(param_1 + 8) + 4;
    *(int *)(param_1 + 8) = iVar2;
  }
  if ((param_2 != 0xffffffff) && (local_28 = *(char **)(iVar2 + -4), local_28 != (char *)0x0)) {
    uVar3 = 1;
    if ((uint)(int)*local_28 < 3) {
      uVar3 = *(uint *)(&DAT_420a0350 + *local_28 * 4);
    }
    if (uVar3 < param_2) {
      FUN_412bc730(local_60,param_2);
      local_14 = 0;
      FUN_41433570(local_48,s_excessive_array_size__4217c092,local_60);
      local_14 = 1;
      FUN_412c58d0(local_7c,0x198,local_48,local_28);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_7c,&DAT_421bb17c);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return 1;
}
```

## failFilteredParse · 0x4158b020

Ghidra L18792–18809

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall
FUN_4158b020(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_24 [28];
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)auStack_24;
  *(undefined1 *)(param_1 + 0x34) = 1;
  if (*(char *)(param_1 + 0x60) == '\0') {
    return 0;
  }
  FUN_412d0830(param_4);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(auStack_24,&DAT_421bb17c);
}
```

## failFilteredRead · 0x4158fc50

Ghidra L15190–15207

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall
FUN_4158fc50(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_28 [32];
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)auStack_28;
  *(undefined1 *)(param_1 + 0x34) = 1;
  if (*(char *)(param_1 + 0x60) == '\0') {
    return 0;
  }
  FUN_41548560(param_4);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(auStack_28,&DAT_421d086c);
}
```

## failParse · 0x4158fe10

Ghidra L14685–14702

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __thiscall
FUN_4158fe10(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_24 [28];
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)auStack_24;
  *(undefined1 *)(param_1 + 0x14) = 1;
  if (*(char *)(param_1 + 0x15) == '\0') {
    return 0;
  }
  FUN_412d0830(param_4);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(auStack_24,&DAT_421bb17c);
}
```
