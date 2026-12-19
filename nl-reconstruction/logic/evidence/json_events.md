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

## startFilteredObject · 0x41578b50 · x86

```asm
41578b50: 55                               push   ebp
41578b51: 89 e5                            mov    ebp,esp
41578b53: 53                               push   ebx
41578b54: 57                               push   edi
41578b55: 56                               push   esi
41578b56: 83 ec 6c                         sub    esp,0x6c
41578b59: 89 ce                            mov    esi,ecx
41578b5b: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41578b5e: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41578b65: 8d 45 e8                         lea    eax,[ebp-0x18]
41578b68: c7 45 ec 70 ff 58 41             mov    DWORD PTR [ebp-0x14],0x4158ff70
41578b6f: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41578b76: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
41578b79: 64 a3 00 00 00 00                mov    fs:0x0,eax
41578b7f: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41578b82: 2b 46 04                         sub    eax,DWORD PTR [esi+0x4]
41578b85: c1 f8 02                         sar    eax,0x2
41578b88: c6 45 a4 00                      mov    BYTE PTR [ebp-0x5c],0x0
41578b8c: 89 45 bc                         mov    DWORD PTR [ebp-0x44],eax
41578b8f: 8b 4e 5c                         mov    ecx,DWORD PTR [esi+0x5c]
41578b92: 85 c9                            test   ecx,ecx
41578b94: 0f 84 ee 00 00 00                je     0x41578c88
41578b9a: 8d 46 68                         lea    eax,[esi+0x68]
41578b9d: 8b 11                            mov    edx,DWORD PTR [ecx]
41578b9f: 8d 5d a4                         lea    ebx,[ebp-0x5c]
41578ba2: 8d 7d bc                         lea    edi,[ebp-0x44]
41578ba5: 50                               push   eax
41578ba6: 53                               push   ebx
41578ba7: 57                               push   edi
41578ba8: ff 52 08                         call   DWORD PTR [edx+0x8]
41578bab: 88 45 e3                         mov    BYTE PTR [ebp-0x1d],al
41578bae: 8d 4e 10                         lea    ecx,[esi+0x10]
41578bb1: 8d 45 e3                         lea    eax,[ebp-0x1d]
41578bb4: 50                               push   eax
41578bb5: e8 26 1b 00 00                   call   0x4157a6e0
41578bba: c6 45 bc 01                      mov    BYTE PTR [ebp-0x44],0x1
41578bbe: 8d 45 d4                         lea    eax,[ebp-0x2c]
41578bc1: 89 f1                            mov    ecx,esi
41578bc3: 6a 01                            push   0x1
41578bc5: 89 fb                            mov    ebx,edi
41578bc7: 57                               push   edi
41578bc8: 50                               push   eax
41578bc9: e8 52 e2 00 00                   call   0x41586e20
41578bce: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41578bd1: 3b 46 0c                         cmp    eax,DWORD PTR [esi+0xc]
41578bd4: 74 10                            je     0x41578be6
41578bd6: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
41578bd9: 89 08                            mov    DWORD PTR [eax],ecx
41578bdb: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41578bde: 83 c0 04                         add    eax,0x4
41578be1: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
41578be4: eb 10                            jmp    0x41578bf6
41578be6: 8d 4e 04                         lea    ecx,[esi+0x4]
41578be9: 8d 55 d8                         lea    edx,[ebp-0x28]
41578bec: 52                               push   edx
41578bed: 50                               push   eax
41578bee: e8 5d 83 d7 ff                   call   0x412f0f50
41578bf3: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41578bf6: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
41578bf9: 83 fa ff                         cmp    edx,0xffffffff
41578bfc: 74 1f                            je     0x41578c1d
41578bfe: 8b 78 fc                         mov    edi,DWORD PTR [eax-0x4]
41578c01: 85 ff                            test   edi,edi
41578c03: 74 18                            je     0x41578c1d
41578c05: 0f be 0f                         movsx  ecx,BYTE PTR [edi]
41578c08: b8 01 00 00 00                   mov    eax,0x1
41578c0d: 83 f9 02                         cmp    ecx,0x2
41578c10: 77 07                            ja     0x41578c19
41578c12: 8b 04 8d 50 03 0a 42             mov    eax,DWORD PTR [ecx*4+0x420a0350]
41578c19: 39 d0                            cmp    eax,edx
41578c1b: 72 15                            jb     0x41578c32
41578c1d: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41578c20: 64 a3 00 00 00 00                mov    fs:0x0,eax
41578c26: b0 01                            mov    al,0x1
41578c28: 83 c4 6c                         add    esp,0x6c
41578c2b: 5e                               pop    esi
41578c2c: 5f                               pop    edi
41578c2d: 5b                               pop    ebx
41578c2e: 5d                               pop    ebp
41578c2f: c2 04 00                         ret    0x4
41578c32: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41578c35: 52                               push   edx
41578c36: 8d 7d a4                         lea    edi,[ebp-0x5c]
41578c39: 57                               push   edi
41578c3a: e8 f1 3a d4 ff                   call   0x412bc730
41578c3f: 83 c4 08                         add    esp,0x8
41578c42: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41578c49: 57                               push   edi
41578c4a: 68 a9 c0 17 42                   push   0x4217c0a9
41578c4f: 53                               push   ebx
41578c50: e8 1b a9 eb ff                   call   0x41433570
41578c55: 83 c4 0c                         add    esp,0xc
41578c58: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41578c5f: 8d 45 88                         lea    eax,[ebp-0x78]
41578c62: ff 75 dc                         push   DWORD PTR [ebp-0x24]
41578c65: 8d 4d bc                         lea    ecx,[ebp-0x44]
41578c68: 51                               push   ecx
41578c69: 68 98 01 00 00                   push   0x198
41578c6e: 50                               push   eax
41578c6f: e8 5c cc d4 ff                   call   0x412c58d0
41578c74: 83 c4 10                         add    esp,0x10
41578c77: 68 7c b1 1b 42                   push   0x421bb17c
41578c7c: 8d 45 88                         lea    eax,[ebp-0x78]
41578c7f: 50                               push   eax
41578c80: e8 93 14 a9 00                   call   0x4200a118
41578c85: 83 c4 08                         add    esp,0x8
41578c88: e8 1f 01 83 00                   call   0x41da8dac
41578c8d: 0f 1f 00                         nop    DWORD PTR [eax]
41578c90: 55                               push   ebp
41578c91: 83 ec 10                         sub    esp,0x10
41578c94: 83 c5 0c                         add    ebp,0xc
41578c97: 8d 4d bc                         lea    ecx,[ebp-0x44]
41578c9a: e8 51 59 d5 ff                   call   0x412ce5f0
41578c9f: 83 c4 10                         add    esp,0x10
41578ca2: 5d                               pop    ebp
41578ca3: c3                               ret
41578ca4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41578cb0: 55                               push   ebp
41578cb1: 83 ec 10                         sub    esp,0x10
41578cb4: 83 c5 0c                         add    ebp,0xc
41578cb7: 8d 4d a4                         lea    ecx,[ebp-0x5c]
41578cba: e8 31 59 d5 ff                   call   0x412ce5f0
41578cbf: 83 c4 10                         add    esp,0x10
41578cc2: 5d                               pop    ebp
41578cc3: c3                               ret
```

## finishFilteredObject · 0x415856d0 · x86

```asm
415856d0: 55                               push   ebp
415856d1: 89 e5                            mov    ebp,esp
415856d3: 53                               push   ebx
415856d4: 57                               push   edi
415856d5: 56                               push   esi
415856d6: 83 ec 58                         sub    esp,0x58
415856d9: 89 cb                            mov    ebx,ecx
415856db: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415856de: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415856e5: 8d 45 e8                         lea    eax,[ebp-0x18]
415856e8: c7 45 ec a0 01 59 41             mov    DWORD PTR [ebp-0x14],0x415901a0
415856ef: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
415856f6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
415856f9: 64 a3 00 00 00 00                mov    fs:0x0,eax
415856ff: 8b 4b 08                         mov    ecx,DWORD PTR [ebx+0x8]
41585702: 8b 41 fc                         mov    eax,DWORD PTR [ecx-0x4]
41585705: 85 c0                            test   eax,eax
41585707: 74 7c                            je     0x41585785
41585709: 2b 4b 04                         sub    ecx,DWORD PTR [ebx+0x4]
4158570c: c1 f9 02                         sar    ecx,0x2
4158570f: 49                               dec    ecx
41585710: c6 45 9c 01                      mov    BYTE PTR [ebp-0x64],0x1
41585714: 89 4d b4                         mov    DWORD PTR [ebp-0x4c],ecx
41585717: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4158571a: 85 c9                            test   ecx,ecx
4158571c: 0f 84 1e 03 00 00                je     0x41585a40
41585722: 8b 11                            mov    edx,DWORD PTR [ecx]
41585724: 8d 75 9c                         lea    esi,[ebp-0x64]
41585727: 8d 7d b4                         lea    edi,[ebp-0x4c]
4158572a: 50                               push   eax
4158572b: 56                               push   esi
4158572c: 57                               push   edi
4158572d: ff 52 08                         call   DWORD PTR [edx+0x8]
41585730: 84 c0                            test   al,al
41585732: 75 51                            jne    0x41585785
41585734: 89 65 d8                         mov    DWORD PTR [ebp-0x28],esp
41585737: 50                               push   eax
41585738: 83 ec 0c                         sub    esp,0xc
4158573b: 89 e6                            mov    esi,esp
4158573d: 8d 43 68                         lea    eax,[ebx+0x68]
41585740: 89 f1                            mov    ecx,esi
41585742: 50                               push   eax
41585743: e8 98 1d d9 ff                   call   0x413174e0
41585748: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
4158574b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4158574e: 8b 50 fc                         mov    edx,DWORD PTR [eax-0x4]
41585751: 0f b6 02                         movzx  eax,BYTE PTR [edx]
41585754: 0f b6 0e                         movzx  ecx,BYTE PTR [esi]
41585757: 88 0a                            mov    BYTE PTR [edx],cl
41585759: 88 06                            mov    BYTE PTR [esi],al
4158575b: 8d 4e 08                         lea    ecx,[esi+0x8]
4158575e: f2 0f 10 42 08                   movsd  xmm0,QWORD PTR [edx+0x8]
41585763: f2 0f 10 4e 08                   movsd  xmm1,QWORD PTR [esi+0x8]
41585768: f2 0f 11 4a 08                   movsd  QWORD PTR [edx+0x8],xmm1
4158576d: f2 0f 11 46 08                   movsd  QWORD PTR [esi+0x8],xmm0
41585772: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41585779: 50                               push   eax
4158577a: e8 a1 95 d8 ff                   call   0x4130ed20
4158577f: 8b 65 d8                         mov    esp,DWORD PTR [ebp-0x28]
41585782: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
41585785: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
41585788: 89 c8                            mov    eax,ecx
4158578a: 83 e0 1f                         and    eax,0x1f
4158578d: 8d 70 ff                         lea    esi,[eax-0x1]
41585790: c1 ee 05                         shr    esi,0x5
41585793: 83 e8 01                         sub    eax,0x1
41585796: ba ff ff ff ff                   mov    edx,0xffffffff
4158579b: 0f 43 d6                         cmovae edx,esi
4158579e: 83 43 08 fc                      add    DWORD PTR [ebx+0x8],0xfffffffc
415857a2: 89 ce                            mov    esi,ecx
415857a4: c1 ee 05                         shr    esi,0x5
415857a7: 85 c9                            test   ecx,ecx
415857a9: 8d 8e 00 00 00 38                lea    ecx,[esi+0x38000000]
415857af: 0f 49 ce                         cmovns ecx,esi
415857b2: c1 e1 02                         shl    ecx,0x2
415857b5: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
415857b8: 8d 14 91                         lea    edx,[ecx+edx*4]
415857bb: 8d 4b 10                         lea    ecx,[ebx+0x10]
415857be: 83 e0 1f                         and    eax,0x1f
415857c1: 8d 75 b4                         lea    esi,[ebp-0x4c]
415857c4: 50                               push   eax
415857c5: 52                               push   edx
415857c6: 56                               push   esi
415857c7: e8 a4 19 00 00                   call   0x41587170
415857cc: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415857cf: 89 45 d8                         mov    DWORD PTR [ebp-0x28],eax
415857d2: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
415857d5: 0f 84 cd 01 00 00                je     0x415859a8
415857db: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
415857de: 8b 78 fc                         mov    edi,DWORD PTR [eax-0x4]
415857e1: 85 ff                            test   edi,edi
415857e3: 0f 84 bf 01 00 00                je     0x415859a8
415857e9: 0f b6 0f                         movzx  ecx,BYTE PTR [edi]
415857ec: 89 c8                            mov    eax,ecx
415857ee: fe c8                            dec    al
415857f0: 3c 01                            cmp    al,0x1
415857f2: 0f 87 b0 01 00 00                ja     0x415859a8
415857f8: 0f b6 c1                         movzx  eax,cl
415857fb: c7 45 dc 00 00 00 00             mov    DWORD PTR [ebp-0x24],0x0
41585802: 83 f8 02                         cmp    eax,0x2
41585805: 74 15                            je     0x4158581c
41585807: 83 f8 01                         cmp    eax,0x1
4158580a: 75 21                            jne    0x4158582d
4158580c: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
4158580f: 8b 00                            mov    eax,DWORD PTR [eax]
41585811: 8b 18                            mov    ebx,DWORD PTR [eax]
41585813: c7 45 e0 00 00 00 80             mov    DWORD PTR [ebp-0x20],0x80000000
4158581a: eb 1a                            jmp    0x41585836
4158581c: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
4158581f: 8b 00                            mov    eax,DWORD PTR [eax]
41585821: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
41585824: c7 45 e0 00 00 00 80             mov    DWORD PTR [ebp-0x20],0x80000000
4158582b: eb 07                            jmp    0x41585834
4158582d: c7 45 e0 00 00 00 00             mov    DWORD PTR [ebp-0x20],0x0
41585834: 31 db                            xor    ebx,ebx
41585836: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
41585839: 89 c8                            mov    eax,ecx
4158583b: 89 7d d0                         mov    DWORD PTR [ebp-0x30],edi
4158583e: 89 f9                            mov    ecx,edi
41585840: 8b 7d d0                         mov    edi,DWORD PTR [ebp-0x30]
41585843: eb 18                            jmp    0x4158585d
41585845: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585850: 83 45 dc 10                      add    DWORD PTR [ebp-0x24],0x10
41585854: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41585857: 8b 48 fc                         mov    ecx,DWORD PTR [eax-0x4]
4158585a: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4158585d: 31 d2                            xor    edx,edx
4158585f: 3c 02                            cmp    al,0x2
41585861: 74 2d                            je     0x41585890
41585863: 0f b6 f0                         movzx  esi,al
41585866: b8 01 00 00 00                   mov    eax,0x1
4158586b: 83 fe 01                         cmp    esi,0x1
4158586e: 75 0a                            jne    0x4158587a
41585870: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
41585873: 8b 10                            mov    edx,DWORD PTR [eax]
41585875: b8 00 00 00 80                   mov    eax,0x80000000
4158587a: 31 f6                            xor    esi,esi
4158587c: 39 cf                            cmp    edi,ecx
4158587e: 74 23                            je     0x415858a3
41585880: e9 36 01 00 00                   jmp    0x415859bb
41585885: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585890: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
41585893: 8b 70 04                         mov    esi,DWORD PTR [eax+0x4]
41585896: b8 00 00 00 80                   mov    eax,0x80000000
4158589b: 39 cf                            cmp    edi,ecx
4158589d: 0f 85 18 01 00 00                jne    0x415859bb
415858a3: 8b 4d d4                         mov    ecx,DWORD PTR [ebp-0x2c]
415858a6: 80 f9 01                         cmp    cl,0x1
415858a9: 74 15                            je     0x415858c0
415858ab: 0f b6 c9                         movzx  ecx,cl
415858ae: 83 f9 02                         cmp    ecx,0x2
415858b1: 8d 55 b4                         lea    edx,[ebp-0x4c]
415858b4: 75 1a                            jne    0x415858d0
415858b6: 3b 75 dc                         cmp    esi,DWORD PTR [ebp-0x24]
415858b9: 75 1e                            jne    0x415858d9
415858bb: e9 e8 00 00 00                   jmp    0x415859a8
415858c0: 39 da                            cmp    edx,ebx
415858c2: 8d 55 b4                         lea    edx,[ebp-0x4c]
415858c5: 75 12                            jne    0x415858d9
415858c7: e9 dc 00 00 00                   jmp    0x415859a8
415858cc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
415858d0: 39 45 e0                         cmp    DWORD PTR [ebp-0x20],eax
415858d3: 0f 84 cf 00 00 00                je     0x415859a8
415858d9: 0f b6 07                         movzx  eax,BYTE PTR [edi]
415858dc: 83 f8 02                         cmp    eax,0x2
415858df: 74 0f                            je     0x415858f0
415858e1: 83 f8 01                         cmp    eax,0x1
415858e4: 75 1a                            jne    0x41585900
415858e6: 8d 43 28                         lea    eax,[ebx+0x28]
415858e9: eb 21                            jmp    0x4158590c
415858eb: 0f 1f 44 00 00                   nop    DWORD PTR [eax+eax*1+0x0]
415858f0: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
415858f3: eb 17                            jmp    0x4158590c
415858f5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585900: 89 f8                            mov    eax,edi
41585902: 83 7d e0 00                      cmp    DWORD PTR [ebp-0x20],0x0
41585906: 0f 85 f2 00 00 00                jne    0x415859fe
4158590c: 80 38 09                         cmp    BYTE PTR [eax],0x9
4158590f: 74 67                            je     0x41585978
41585911: 0f b6 0f                         movzx  ecx,BYTE PTR [edi]
41585914: 83 f9 02                         cmp    ecx,0x2
41585917: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
4158591a: 0f 84 30 ff ff ff                je     0x41585850
41585920: 83 f9 01                         cmp    ecx,0x1
41585923: 75 4b                            jne    0x41585970
41585925: 8b 53 08                         mov    edx,DWORD PTR [ebx+0x8]
41585928: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4158592c: 74 22                            je     0x41585950
4158592e: 66 90                            xchg   ax,ax
41585930: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
41585933: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
41585937: 75 21                            jne    0x4158595a
41585939: 89 da                            mov    edx,ebx
4158593b: 89 c3                            mov    ebx,eax
4158593d: 3b 50 08                         cmp    edx,DWORD PTR [eax+0x8]
41585940: 74 ee                            je     0x41585930
41585942: 89 d8                            mov    eax,ebx
41585944: e9 0b ff ff ff                   jmp    0x41585854
41585949: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
41585950: 89 d0                            mov    eax,edx
41585952: 8b 12                            mov    edx,DWORD PTR [edx]
41585954: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
41585958: 74 f6                            je     0x41585950
4158595a: 89 c3                            mov    ebx,eax
4158595c: e9 f3 fe ff ff                   jmp    0x41585854
41585961: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585970: ff 45 e0                         inc    DWORD PTR [ebp-0x20]
41585973: e9 dc fe ff ff                   jmp    0x41585854
41585978: 89 e6                            mov    esi,esp
4158597a: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
4158597d: 8b 48 fc                         mov    ecx,DWORD PTR [eax-0x4]
41585980: 50                               push   eax
41585981: 83 ec 10                         sub    esp,0x10
41585984: 89 e0                            mov    eax,esp
41585986: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
41585989: 89 58 08                         mov    DWORD PTR [eax+0x8],ebx
4158598c: 8b 7d dc                         mov    edi,DWORD PTR [ebp-0x24]
4158598f: 89 78 0c                         mov    DWORD PTR [eax+0xc],edi
41585992: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41585995: 89 78 10                         mov    DWORD PTR [eax+0x10],edi
41585998: 89 10                            mov    DWORD PTR [eax],edx
4158599a: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415859a1: e8 9a 03 00 00                   call   0x41585d40
415859a6: 89 f4                            mov    esp,esi
415859a8: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
415859ab: 64 a3 00 00 00 00                mov    fs:0x0,eax
415859b1: b0 01                            mov    al,0x1
415859b3: 8d 65 f4                         lea    esp,[ebp-0xc]
415859b6: 5e                               pop    esi
415859b7: 5f                               pop    edi
415859b8: 5b                               pop    ebx
415859b9: 5d                               pop    ebp
415859ba: c3                               ret
415859bb: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415859c2: 89 fe                            mov    esi,edi
415859c4: 8d 7d 9c                         lea    edi,[ebp-0x64]
415859c7: 89 f9                            mov    ecx,edi
415859c9: 68 1d 7e 17 42                   push   0x42177e1d
415859ce: e8 1d 66 d9 ff                   call   0x4131bff0
415859d3: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
415859da: 56                               push   esi
415859db: 57                               push   edi
415859dc: 68 d4 00 00 00                   push   0xd4
415859e1: 8d 45 b4                         lea    eax,[ebp-0x4c]
415859e4: 50                               push   eax
415859e5: e8 c6 be d3 ff                   call   0x412c18b0
415859ea: 83 c4 10                         add    esp,0x10
415859ed: 68 64 b0 1b 42                   push   0x421bb064
415859f2: 8d 45 b4                         lea    eax,[ebp-0x4c]
415859f5: 50                               push   eax
415859f6: e8 1d 47 a8 00                   call   0x4200a118
415859fb: 83 c4 08                         add    esp,0x8
415859fe: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41585a05: 89 d3                            mov    ebx,edx
41585a07: 89 fe                            mov    esi,edi
41585a09: 8d 7d 9c                         lea    edi,[ebp-0x64]
41585a0c: 89 f9                            mov    ecx,edi
41585a0e: 68 ab 90 17 42                   push   0x421790ab
41585a13: e8 d8 65 d9 ff                   call   0x4131bff0
41585a18: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
41585a1f: 56                               push   esi
41585a20: 57                               push   edi
41585a21: 68 d6 00 00 00                   push   0xd6
41585a26: 53                               push   ebx
41585a27: e8 84 be d3 ff                   call   0x412c18b0
41585a2c: 83 c4 10                         add    esp,0x10
41585a2f: 68 64 b0 1b 42                   push   0x421bb064
41585a34: 8d 45 b4                         lea    eax,[ebp-0x4c]
41585a37: 50                               push   eax
41585a38: e8 db 46 a8 00                   call   0x4200a118
41585a3d: 83 c4 08                         add    esp,0x8
41585a40: e8 67 33 82 00                   call   0x41da8dac
41585a45: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585a50: 55                               push   ebp
41585a51: 83 ec 14                         sub    esp,0x14
41585a54: 83 c5 0c                         add    ebp,0xc
41585a57: e8 c9 47 a8 00                   call   0x4200a225
41585a5c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41585a60: 55                               push   ebp
41585a61: 83 ec 14                         sub    esp,0x14
41585a64: 83 c5 0c                         add    ebp,0xc
41585a67: 8d 4d 9c                         lea    ecx,[ebp-0x64]
41585a6a: e8 81 8b d4 ff                   call   0x412ce5f0
41585a6f: 83 c4 14                         add    esp,0x14
41585a72: 5d                               pop    ebp
41585a73: c3                               ret
41585a74: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585a80: 55                               push   ebp
41585a81: 83 ec 14                         sub    esp,0x14
41585a84: 83 c5 0c                         add    ebp,0xc
41585a87: 8d 4d 9c                         lea    ecx,[ebp-0x64]
41585a8a: e8 61 8b d4 ff                   call   0x412ce5f0
41585a8f: 83 c4 14                         add    esp,0x14
41585a92: 5d                               pop    ebp
41585a93: c3                               ret
```

## startFilteredArray · 0x41585bb0 · x86

```asm
41585bb0: 55                               push   ebp
41585bb1: 89 e5                            mov    ebp,esp
41585bb3: 53                               push   ebx
41585bb4: 57                               push   edi
41585bb5: 56                               push   esi
41585bb6: 83 ec 6c                         sub    esp,0x6c
41585bb9: 89 ce                            mov    esi,ecx
41585bbb: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41585bbe: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41585bc5: 8d 45 e8                         lea    eax,[ebp-0x18]
41585bc8: c7 45 ec 80 ff 58 41             mov    DWORD PTR [ebp-0x14],0x4158ff80
41585bcf: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41585bd6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
41585bd9: 64 a3 00 00 00 00                mov    fs:0x0,eax
41585bdf: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585be2: 2b 46 04                         sub    eax,DWORD PTR [esi+0x4]
41585be5: c1 f8 02                         sar    eax,0x2
41585be8: c6 45 a4 02                      mov    BYTE PTR [ebp-0x5c],0x2
41585bec: 89 45 bc                         mov    DWORD PTR [ebp-0x44],eax
41585bef: 8b 4e 5c                         mov    ecx,DWORD PTR [esi+0x5c]
41585bf2: 85 c9                            test   ecx,ecx
41585bf4: 0f 84 ee 00 00 00                je     0x41585ce8
41585bfa: 8d 46 68                         lea    eax,[esi+0x68]
41585bfd: 8b 11                            mov    edx,DWORD PTR [ecx]
41585bff: 8d 5d a4                         lea    ebx,[ebp-0x5c]
41585c02: 8d 7d bc                         lea    edi,[ebp-0x44]
41585c05: 50                               push   eax
41585c06: 53                               push   ebx
41585c07: 57                               push   edi
41585c08: ff 52 08                         call   DWORD PTR [edx+0x8]
41585c0b: 88 45 e3                         mov    BYTE PTR [ebp-0x1d],al
41585c0e: 8d 4e 10                         lea    ecx,[esi+0x10]
41585c11: 8d 45 e3                         lea    eax,[ebp-0x1d]
41585c14: 50                               push   eax
41585c15: e8 c6 4a ff ff                   call   0x4157a6e0
41585c1a: c6 45 bc 02                      mov    BYTE PTR [ebp-0x44],0x2
41585c1e: 8d 45 d4                         lea    eax,[ebp-0x2c]
41585c21: 89 f1                            mov    ecx,esi
41585c23: 6a 01                            push   0x1
41585c25: 89 fb                            mov    ebx,edi
41585c27: 57                               push   edi
41585c28: 50                               push   eax
41585c29: e8 f2 11 00 00                   call   0x41586e20
41585c2e: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585c31: 3b 46 0c                         cmp    eax,DWORD PTR [esi+0xc]
41585c34: 74 10                            je     0x41585c46
41585c36: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
41585c39: 89 08                            mov    DWORD PTR [eax],ecx
41585c3b: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585c3e: 83 c0 04                         add    eax,0x4
41585c41: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
41585c44: eb 10                            jmp    0x41585c56
41585c46: 8d 4e 04                         lea    ecx,[esi+0x4]
41585c49: 8d 55 d8                         lea    edx,[ebp-0x28]
41585c4c: 52                               push   edx
41585c4d: 50                               push   eax
41585c4e: e8 fd b2 d6 ff                   call   0x412f0f50
41585c53: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585c56: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
41585c59: 83 fa ff                         cmp    edx,0xffffffff
41585c5c: 74 1f                            je     0x41585c7d
41585c5e: 8b 78 fc                         mov    edi,DWORD PTR [eax-0x4]
41585c61: 85 ff                            test   edi,edi
41585c63: 74 18                            je     0x41585c7d
41585c65: 0f be 0f                         movsx  ecx,BYTE PTR [edi]
41585c68: b8 01 00 00 00                   mov    eax,0x1
41585c6d: 83 f9 02                         cmp    ecx,0x2
41585c70: 77 07                            ja     0x41585c79
41585c72: 8b 04 8d 50 03 0a 42             mov    eax,DWORD PTR [ecx*4+0x420a0350]
41585c79: 39 d0                            cmp    eax,edx
41585c7b: 72 15                            jb     0x41585c92
41585c7d: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41585c80: 64 a3 00 00 00 00                mov    fs:0x0,eax
41585c86: b0 01                            mov    al,0x1
41585c88: 83 c4 6c                         add    esp,0x6c
41585c8b: 5e                               pop    esi
41585c8c: 5f                               pop    edi
41585c8d: 5b                               pop    ebx
41585c8e: 5d                               pop    ebp
41585c8f: c2 04 00                         ret    0x4
41585c92: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41585c95: 52                               push   edx
41585c96: 8d 7d a4                         lea    edi,[ebp-0x5c]
41585c99: 57                               push   edi
41585c9a: e8 91 6a d3 ff                   call   0x412bc730
41585c9f: 83 c4 08                         add    esp,0x8
41585ca2: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41585ca9: 57                               push   edi
41585caa: 68 92 c0 17 42                   push   0x4217c092
41585caf: 53                               push   ebx
41585cb0: e8 bb d8 ea ff                   call   0x41433570
41585cb5: 83 c4 0c                         add    esp,0xc
41585cb8: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41585cbf: 8d 45 88                         lea    eax,[ebp-0x78]
41585cc2: ff 75 dc                         push   DWORD PTR [ebp-0x24]
41585cc5: 8d 4d bc                         lea    ecx,[ebp-0x44]
41585cc8: 51                               push   ecx
41585cc9: 68 98 01 00 00                   push   0x198
41585cce: 50                               push   eax
41585ccf: e8 fc fb d3 ff                   call   0x412c58d0
41585cd4: 83 c4 10                         add    esp,0x10
41585cd7: 68 7c b1 1b 42                   push   0x421bb17c
41585cdc: 8d 45 88                         lea    eax,[ebp-0x78]
41585cdf: 50                               push   eax
41585ce0: e8 33 44 a8 00                   call   0x4200a118
41585ce5: 83 c4 08                         add    esp,0x8
41585ce8: e8 bf 30 82 00                   call   0x41da8dac
41585ced: 0f 1f 00                         nop    DWORD PTR [eax]
41585cf0: 55                               push   ebp
41585cf1: 83 ec 10                         sub    esp,0x10
41585cf4: 83 c5 0c                         add    ebp,0xc
41585cf7: 8d 4d bc                         lea    ecx,[ebp-0x44]
41585cfa: e8 f1 88 d4 ff                   call   0x412ce5f0
41585cff: 83 c4 10                         add    esp,0x10
41585d02: 5d                               pop    ebp
41585d03: c3                               ret
41585d04: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585d10: 55                               push   ebp
41585d11: 83 ec 10                         sub    esp,0x10
41585d14: 83 c5 0c                         add    ebp,0xc
41585d17: 8d 4d a4                         lea    ecx,[ebp-0x5c]
41585d1a: e8 d1 88 d4 ff                   call   0x412ce5f0
41585d1f: 83 c4 10                         add    esp,0x10
41585d22: 5d                               pop    ebp
41585d23: c3                               ret
```

## failFilteredParse · 0x4158b020 · x86

```asm
4158b020: 56                               push   esi
4158b021: 83 ec 20                         sub    esp,0x20
4158b024: a1 00 27 26 42                   mov    eax,ds:0x42262700
4158b029: 31 e0                            xor    eax,esp
4158b02b: 89 44 24 1c                      mov    DWORD PTR [esp+0x1c],eax
4158b02f: c6 41 34 01                      mov    BYTE PTR [ecx+0x34],0x1
4158b033: 80 79 60 00                      cmp    BYTE PTR [ecx+0x60],0x0
4158b037: 75 14                            jne    0x4158b04d
4158b039: 8b 4c 24 1c                      mov    ecx,DWORD PTR [esp+0x1c]
4158b03d: 31 e1                            xor    ecx,esp
4158b03f: e8 18 cc 81 00                   call   0x41da7c5c
4158b044: 31 c0                            xor    eax,eax
4158b046: 83 c4 20                         add    esp,0x20
4158b049: 5e                               pop    esi
4158b04a: c2 0c 00                         ret    0xc
4158b04d: 89 e6                            mov    esi,esp
4158b04f: 89 f1                            mov    ecx,esi
4158b051: ff 74 24 30                      push   DWORD PTR [esp+0x30]
4158b055: e8 d6 57 d4 ff                   call   0x412d0830
4158b05a: 68 7c b1 1b 42                   push   0x421bb17c
4158b05f: 56                               push   esi
4158b060: e8 b3 f0 a7 00                   call   0x4200a118
```

## failFilteredRead · 0x4158fc50 · x86

```asm
4158fc50: 56                               push   esi
4158fc51: 83 ec 24                         sub    esp,0x24
4158fc54: a1 00 27 26 42                   mov    eax,ds:0x42262700
4158fc59: 31 e0                            xor    eax,esp
4158fc5b: 89 44 24 20                      mov    DWORD PTR [esp+0x20],eax
4158fc5f: c6 41 34 01                      mov    BYTE PTR [ecx+0x34],0x1
4158fc63: 80 79 60 00                      cmp    BYTE PTR [ecx+0x60],0x0
4158fc67: 75 14                            jne    0x4158fc7d
4158fc69: 8b 4c 24 20                      mov    ecx,DWORD PTR [esp+0x20]
4158fc6d: 31 e1                            xor    ecx,esp
4158fc6f: e8 e8 7f 81 00                   call   0x41da7c5c
4158fc74: 31 c0                            xor    eax,eax
4158fc76: 83 c4 24                         add    esp,0x24
4158fc79: 5e                               pop    esi
4158fc7a: c2 0c 00                         ret    0xc
4158fc7d: 89 e6                            mov    esi,esp
4158fc7f: 89 f1                            mov    ecx,esi
4158fc81: ff 74 24 34                      push   DWORD PTR [esp+0x34]
4158fc85: e8 d6 88 fb ff                   call   0x41548560
4158fc8a: 68 6c 08 1d 42                   push   0x421d086c
4158fc8f: 56                               push   esi
4158fc90: e8 83 a4 a7 00                   call   0x4200a118
```
