# json_iterators

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## checkedValueAddress · 0x412bd370

Ghidra L9708–9754

```cpp
char * __fastcall FUN_412bd370(undefined4 *param_1)

{
  char cVar1;
  char *pcVar2;
  int *unaff_FS_OFFSET;
  undefined1 local_70 [28];
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_70;
  local_14 = 0xffffffff;
  local_18 = &LAB_4132bc00;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar2 = (char *)*param_1;
  cVar1 = *pcVar2;
  if (cVar1 == '\x01') {
    pcVar2 = (char *)(param_1[1] + 0x28);
  }
  else if (cVar1 == '\x02') {
    pcVar2 = (char *)param_1[2];
  }
  else {
    if (cVar1 == '\0') {
      FUN_4131bff0(s_cannot_get_value_421790ab);
      local_14 = 0;
      FUN_412c18b0(local_70,0xd6,local_38,pcVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_70,&DAT_421bb064);
    }
    if (param_1[3] != 0) {
      local_20 = local_70;
      FUN_4131bff0(s_cannot_get_value_421790ab);
      local_14 = 1;
      FUN_412c18b0(local_54,0xd6,local_38,pcVar2);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_54,&DAT_421bb064);
    }
  }
  *unaff_FS_OFFSET = local_1c;
  return pcVar2;
}
```

## eraseIterator · 0x41585d40

Ghidra L19483–19630

```cpp
undefined4 * __thiscall
FUN_41585d40(byte *param_1,undefined4 *param_2,byte *param_3,undefined4 param_4,int param_5,
            int param_6)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int *unaff_FS_OFFSET;
  undefined4 uVar6;
  undefined1 local_9c [28];
  undefined1 local_80 [28];
  undefined1 local_64 [28];
  undefined1 local_48 [24];
  undefined4 local_30;
  undefined4 *local_2c;
  int local_28;
  int local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_9c;
  local_14 = 0xffffffff;
  local_18 = &LAB_415901f0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (param_3 != param_1) {
    FUN_4131bff0(s_iterator_does_not_fit_current_va_42179087);
    local_14 = 0;
    FUN_412c18b0(local_9c,0xca,local_48,param_1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_9c,&DAT_421bb064);
  }
  *param_2 = param_1;
  param_2[2] = 0;
  param_2[1] = 0;
  param_2[3] = 0x80000000;
  if (*param_1 == 2) {
    param_2[2] = *(undefined4 *)(*(int *)(param_1 + 8) + 4);
  }
  else if (*param_1 == 1) {
    param_2[1] = **(undefined4 **)(param_1 + 8);
  }
  else {
    param_2[3] = 1;
  }
  uVar2 = (uint)*param_1;
  if (5 < uVar2 - 3) {
    if (uVar2 == 1) {
      local_20 = local_9c;
      uVar6 = FUN_41585aa0(param_4);
      param_2[1] = uVar6;
    }
    else {
      local_2c = param_2;
      if (uVar2 != 2) {
        local_20 = local_9c;
        local_30 = FUN_41313f00();
        FUN_412abcd0(local_48,s_cannot_use_erase___with_4217bc82,&local_30);
        local_14 = 3;
        FUN_412fff10(local_64,0x133,local_48,param_1);
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_64,&DAT_421bb0a4);
      }
      iVar1 = *(int *)(param_1 + 8);
      local_24 = param_5;
      local_20 = local_9c;
      FUN_415864f0(param_5 + 0x10,*(undefined4 *)(iVar1 + 4),param_5);
      local_14 = 2;
      local_28 = iVar1;
      FUN_4130ed20(*(undefined1 *)(*(int *)(iVar1 + 4) + -0x10));
      *(int *)(local_28 + 4) = *(int *)(local_28 + 4) + -0x10;
      local_2c[2] = local_24;
    }
    goto LAB_41585f01;
  }
  if (param_6 != 0) {
    local_20 = local_9c;
    FUN_4131bff0(s_iterator_out_of_range_42179a4d);
    local_14 = 1;
    FUN_412c18b0(local_80,0xcd,local_48,param_1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_80,&DAT_421bb064);
  }
  if (uVar2 == 8) {
    piVar5 = *(int **)(param_1 + 8);
    iVar1 = *piVar5;
    local_20 = local_9c;
    if (iVar1 != 0) {
      uVar2 = piVar5[2] - iVar1;
      iVar4 = iVar1;
      if (0xfff < uVar2) {
        iVar4 = *(int *)(iVar1 + -4);
        if (0x1f < (uint)((iVar1 + -4) - iVar4)) {
LAB_41585fab:
          local_20 = local_9c;
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar2 = uVar2 + 0x23;
      }
      local_20 = local_9c;
      FUN_41da7be5(iVar4,uVar2);
      *piVar5 = 0;
      piVar5[1] = 0;
      piVar5[2] = 0;
      piVar5 = *(int **)(param_1 + 8);
    }
    uVar6 = 0x20;
LAB_41585eed:
    FUN_41da7be5(piVar5,uVar6);
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  else if (uVar2 == 3) {
    piVar5 = *(int **)(param_1 + 8);
    uVar2 = piVar5[5];
    local_20 = local_9c;
    if (0xf < uVar2) {
      iVar1 = *piVar5;
      uVar3 = uVar2 + 1;
      iVar4 = iVar1;
      if (0xfff < uVar3) {
        iVar4 = *(int *)(iVar1 + -4);
        if (0x1f < (uint)((iVar1 + -4) - iVar4)) goto LAB_41585fab;
        uVar3 = uVar2 + 0x24;
      }
      local_20 = local_9c;
      FUN_41da7be5(iVar4,uVar3);
    }
    piVar5[4] = 0;
    piVar5[5] = 0xf;
    *(undefined1 *)piVar5 = 0;
    uVar6 = 0x18;
    piVar5 = *(int **)(param_1 + 8);
    goto LAB_41585eed;
  }
  *param_1 = 0;
LAB_41585f01:
  *unaff_FS_OFFSET = local_1c;
  return param_2;
}
```

## positionValueAddress · 0x41ac3270

Ghidra L23388–23421

```cpp
char * __fastcall FUN_41ac3270(undefined4 *param_1)

{
  char *pcVar1;
  int *unaff_FS_OFFSET;
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_54;
  local_14 = 0xffffffff;
  local_18 = &LAB_41af6a30;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar1 = (char *)*param_1;
  if (*pcVar1 == '\x02') {
    pcVar1 = (char *)param_1[2];
  }
  else if (*pcVar1 == '\x01') {
    pcVar1 = (char *)(param_1[1] + 0x28);
  }
  else if (param_1[3] != 0) {
    FUN_4131bff0(s_cannot_get_value_421790ab);
    local_14 = 0;
    FUN_412c18b0(local_54,0xd6,local_38,pcVar1);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_54,&DAT_421bb064);
  }
  *unaff_FS_OFFSET = local_1c;
  return pcVar1;
}
```

## equalPositions · 0x41af4190

Ghidra L22528–22565

```cpp
bool __thiscall FUN_41af4190(undefined4 *param_1,int *param_2)

{
  char *pcVar1;
  int *unaff_FS_OFFSET;
  bool bVar2;
  undefined1 local_54 [28];
  undefined1 local_38 [24];
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = local_54;
  local_14 = 0xffffffff;
  local_18 = &LAB_41af7e10;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  pcVar1 = (char *)*param_1;
  if (pcVar1 == (char *)*param_2) {
    if (*pcVar1 == '\x02') {
      bVar2 = param_1[2] == param_2[2];
    }
    else if (*pcVar1 == '\x01') {
      bVar2 = param_1[1] == param_2[1];
    }
    else {
      bVar2 = param_1[3] == param_2[3];
    }
    *unaff_FS_OFFSET = local_1c;
    return bVar2;
  }
  FUN_4131bff0(s_cannot_compare_iterators_of_diff_42177e1d);
  local_14 = 0;
  FUN_412c18b0(local_54,0xd4,local_38,pcVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_54,&DAT_421bb064);
}
```

## unlinkMember · 0x4157d100 · x86

```asm
4157d100: 55                               push   ebp
4157d101: 53                               push   ebx
4157d102: 57                               push   edi
4157d103: 56                               push   esi
4157d104: 8b 6c 24 14                      mov    ebp,DWORD PTR [esp+0x14]
4157d108: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157d10b: 0f b6 58 0d                      movzx  ebx,BYTE PTR [eax+0xd]
4157d10f: 84 db                            test   bl,bl
4157d111: 74 15                            je     0x4157d128
4157d113: 8b 75 04                         mov    esi,DWORD PTR [ebp+0x4]
4157d116: 80 7e 0d 00                      cmp    BYTE PTR [esi+0xd],0x0
4157d11a: 74 20                            je     0x4157d13c
4157d11c: 8b 55 00                         mov    edx,DWORD PTR [ebp+0x0]
4157d11f: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d123: 0f 44 c2                         cmove  eax,edx
4157d126: eb 3e                            jmp    0x4157d166
4157d128: 89 c7                            mov    edi,eax
4157d12a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4157d130: 89 fe                            mov    esi,edi
4157d132: 8b 3f                            mov    edi,DWORD PTR [edi]
4157d134: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
4157d138: 74 f6                            je     0x4157d130
4157d13a: eb 1a                            jmp    0x4157d156
4157d13c: 89 ef                            mov    edi,ebp
4157d13e: 66 90                            xchg   ax,ax
4157d140: 89 fa                            mov    edx,edi
4157d142: 89 f7                            mov    edi,esi
4157d144: 3b 56 08                         cmp    edx,DWORD PTR [esi+0x8]
4157d147: 75 0b                            jne    0x4157d154
4157d149: 8b 77 04                         mov    esi,DWORD PTR [edi+0x4]
4157d14c: 80 7e 0d 00                      cmp    BYTE PTR [esi+0xd],0x0
4157d150: 74 ee                            je     0x4157d140
4157d152: eb 02                            jmp    0x4157d156
4157d154: 89 fe                            mov    esi,edi
4157d156: 8b 7d 00                         mov    edi,DWORD PTR [ebp+0x0]
4157d159: 0f b6 57 0d                      movzx  edx,BYTE PTR [edi+0xd]
4157d15d: 84 d2                            test   dl,dl
4157d15f: 0f 44 c7                         cmove  eax,edi
4157d162: 08 d3                            or     bl,dl
4157d164: 74 21                            je     0x4157d187
4157d166: 8b 7d 04                         mov    edi,DWORD PTR [ebp+0x4]
4157d169: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
4157d16d: 75 03                            jne    0x4157d172
4157d16f: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
4157d172: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d174: 39 6a 04                         cmp    DWORD PTR [edx+0x4],ebp
4157d177: 74 09                            je     0x4157d182
4157d179: 39 2f                            cmp    DWORD PTR [edi],ebp
4157d17b: 74 58                            je     0x4157d1d5
4157d17d: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4157d180: eb 55                            jmp    0x4157d1d7
4157d182: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
4157d185: eb 50                            jmp    0x4157d1d7
4157d187: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4157d18a: 39 ee                            cmp    esi,ebp
4157d18c: 74 d8                            je     0x4157d166
4157d18e: 89 77 04                         mov    DWORD PTR [edi+0x4],esi
4157d191: 8b 55 00                         mov    edx,DWORD PTR [ebp+0x0]
4157d194: 89 16                            mov    DWORD PTR [esi],edx
4157d196: 89 f7                            mov    edi,esi
4157d198: 3b 75 08                         cmp    esi,DWORD PTR [ebp+0x8]
4157d19b: 74 1a                            je     0x4157d1b7
4157d19d: 8b 7e 04                         mov    edi,DWORD PTR [esi+0x4]
4157d1a0: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
4157d1a4: 75 03                            jne    0x4157d1a9
4157d1a6: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
4157d1a9: 89 07                            mov    DWORD PTR [edi],eax
4157d1ab: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
4157d1ae: 89 56 08                         mov    DWORD PTR [esi+0x8],edx
4157d1b1: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
4157d1b4: 89 72 04                         mov    DWORD PTR [edx+0x4],esi
4157d1b7: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d1b9: 39 6a 04                         cmp    DWORD PTR [edx+0x4],ebp
4157d1bc: 0f 84 99 00 00 00                je     0x4157d25b
4157d1c2: 8b 5d 04                         mov    ebx,DWORD PTR [ebp+0x4]
4157d1c5: 39 2b                            cmp    DWORD PTR [ebx],ebp
4157d1c7: 0f 84 93 00 00 00                je     0x4157d260
4157d1cd: 89 73 08                         mov    DWORD PTR [ebx+0x8],esi
4157d1d0: e9 8d 00 00 00                   jmp    0x4157d262
4157d1d5: 89 07                            mov    DWORD PTR [edi],eax
4157d1d7: 8b 31                            mov    esi,DWORD PTR [ecx]
4157d1d9: 39 2e                            cmp    DWORD PTR [esi],ebp
4157d1db: 74 18                            je     0x4157d1f5
4157d1dd: 89 cb                            mov    ebx,ecx
4157d1df: 39 6e 08                         cmp    DWORD PTR [esi+0x8],ebp
4157d1e2: 74 44                            je     0x4157d228
4157d1e4: 89 d9                            mov    ecx,ebx
4157d1e6: 80 7d 0c 01                      cmp    BYTE PTR [ebp+0xc],0x1
4157d1ea: 0f 84 97 00 00 00                je     0x4157d287
4157d1f0: e9 06 03 00 00                   jmp    0x4157d4fb
4157d1f5: 89 ca                            mov    edx,ecx
4157d1f7: 89 e9                            mov    ecx,ebp
4157d1f9: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
4157d1fd: 89 fb                            mov    ebx,edi
4157d1ff: 75 1a                            jne    0x4157d21b
4157d201: 89 c5                            mov    ebp,eax
4157d203: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157d210: 89 eb                            mov    ebx,ebp
4157d212: 8b 6d 00                         mov    ebp,DWORD PTR [ebp+0x0]
4157d215: 80 7d 0d 00                      cmp    BYTE PTR [ebp+0xd],0x0
4157d219: 74 f5                            je     0x4157d210
4157d21b: 89 1e                            mov    DWORD PTR [esi],ebx
4157d21d: 89 d3                            mov    ebx,edx
4157d21f: 8b 32                            mov    esi,DWORD PTR [edx]
4157d221: 89 cd                            mov    ebp,ecx
4157d223: 39 6e 08                         cmp    DWORD PTR [esi+0x8],ebp
4157d226: 75 bc                            jne    0x4157d1e4
4157d228: 89 d9                            mov    ecx,ebx
4157d22a: 89 ea                            mov    edx,ebp
4157d22c: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
4157d230: 89 fb                            mov    ebx,edi
4157d232: 75 17                            jne    0x4157d24b
4157d234: 89 c5                            mov    ebp,eax
4157d236: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4157d240: 89 eb                            mov    ebx,ebp
4157d242: 8b 6d 08                         mov    ebp,DWORD PTR [ebp+0x8]
4157d245: 80 7d 0d 00                      cmp    BYTE PTR [ebp+0xd],0x0
4157d249: 74 f5                            je     0x4157d240
4157d24b: 89 5e 08                         mov    DWORD PTR [esi+0x8],ebx
4157d24e: 89 d5                            mov    ebp,edx
4157d250: 80 7d 0c 01                      cmp    BYTE PTR [ebp+0xc],0x1
4157d254: 74 31                            je     0x4157d287
4157d256: e9 a0 02 00 00                   jmp    0x4157d4fb
4157d25b: 89 72 04                         mov    DWORD PTR [edx+0x4],esi
4157d25e: eb 02                            jmp    0x4157d262
4157d260: 89 33                            mov    DWORD PTR [ebx],esi
4157d262: 8b 55 04                         mov    edx,DWORD PTR [ebp+0x4]
4157d265: 89 56 04                         mov    DWORD PTR [esi+0x4],edx
4157d268: 0f b6 56 0c                      movzx  edx,BYTE PTR [esi+0xc]
4157d26c: 8a 75 0c                         mov    dh,BYTE PTR [ebp+0xc]
4157d26f: 88 76 0c                         mov    BYTE PTR [esi+0xc],dh
4157d272: 88 55 0c                         mov    BYTE PTR [ebp+0xc],dl
4157d275: 80 7d 0c 01                      cmp    BYTE PTR [ebp+0xc],0x1
4157d279: 74 0c                            je     0x4157d287
4157d27b: e9 7b 02 00 00                   jmp    0x4157d4fb
4157d280: c6 47 0c 00                      mov    BYTE PTR [edi+0xc],0x0
4157d284: 8b 78 04                         mov    edi,DWORD PTR [eax+0x4]
4157d287: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d289: 3b 42 04                         cmp    eax,DWORD PTR [edx+0x4]
4157d28c: 0f 84 65 02 00 00                je     0x4157d4f7
4157d292: 89 c6                            mov    esi,eax
4157d294: 80 78 0c 01                      cmp    BYTE PTR [eax+0xc],0x1
4157d298: 0f 85 57 02 00 00                jne    0x4157d4f5
4157d29e: 89 f8                            mov    eax,edi
4157d2a0: 8b 3f                            mov    edi,DWORD PTR [edi]
4157d2a2: 39 fe                            cmp    esi,edi
4157d2a4: 74 1a                            je     0x4157d2c0
4157d2a6: 80 7f 0c 00                      cmp    BYTE PTR [edi+0xc],0x0
4157d2aa: 74 34                            je     0x4157d2e0
4157d2ac: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
4157d2b0: 75 d2                            jne    0x4157d284
4157d2b2: e9 ab 00 00 00                   jmp    0x4157d362
4157d2b7: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4157d2c0: 8b 78 08                         mov    edi,DWORD PTR [eax+0x8]
4157d2c3: 80 7f 0c 00                      cmp    BYTE PTR [edi+0xc],0x0
4157d2c7: 74 4b                            je     0x4157d314
4157d2c9: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
4157d2cd: 75 b5                            jne    0x4157d284
4157d2cf: e9 c4 00 00 00                   jmp    0x4157d398
4157d2d4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157d2e0: c6 47 0c 01                      mov    BYTE PTR [edi+0xc],0x1
4157d2e4: c6 40 0c 00                      mov    BYTE PTR [eax+0xc],0x0
4157d2e8: 8b 38                            mov    edi,DWORD PTR [eax]
4157d2ea: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d2ed: 89 10                            mov    DWORD PTR [eax],edx
4157d2ef: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d2f2: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d2f6: 75 03                            jne    0x4157d2fb
4157d2f8: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
4157d2fb: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4157d2fe: 89 57 04                         mov    DWORD PTR [edi+0x4],edx
4157d301: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d303: 39 42 04                         cmp    DWORD PTR [edx+0x4],eax
4157d306: 74 40                            je     0x4157d348
4157d308: 8b 58 04                         mov    ebx,DWORD PTR [eax+0x4]
4157d30b: 39 43 08                         cmp    DWORD PTR [ebx+0x8],eax
4157d30e: 74 3d                            je     0x4157d34d
4157d310: 89 3b                            mov    DWORD PTR [ebx],edi
4157d312: eb 3c                            jmp    0x4157d350
4157d314: c6 47 0c 01                      mov    BYTE PTR [edi+0xc],0x1
4157d318: c6 40 0c 00                      mov    BYTE PTR [eax+0xc],0x0
4157d31c: 8b 78 08                         mov    edi,DWORD PTR [eax+0x8]
4157d31f: 8b 17                            mov    edx,DWORD PTR [edi]
4157d321: 89 50 08                         mov    DWORD PTR [eax+0x8],edx
4157d324: 8b 17                            mov    edx,DWORD PTR [edi]
4157d326: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d32a: 75 03                            jne    0x4157d32f
4157d32c: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
4157d32f: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4157d332: 89 57 04                         mov    DWORD PTR [edi+0x4],edx
4157d335: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d337: 39 42 04                         cmp    DWORD PTR [edx+0x4],eax
4157d33a: 74 43                            je     0x4157d37f
4157d33c: 8b 58 04                         mov    ebx,DWORD PTR [eax+0x4]
4157d33f: 39 03                            cmp    DWORD PTR [ebx],eax
4157d341: 74 41                            je     0x4157d384
4157d343: 89 7b 08                         mov    DWORD PTR [ebx+0x8],edi
4157d346: eb 3e                            jmp    0x4157d386
4157d348: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d34b: eb 03                            jmp    0x4157d350
4157d34d: 89 7b 08                         mov    DWORD PTR [ebx+0x8],edi
4157d350: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4157d353: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
4157d356: 8b 38                            mov    edi,DWORD PTR [eax]
4157d358: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
4157d35c: 0f 85 22 ff ff ff                jne    0x4157d284
4157d362: 8b 17                            mov    edx,DWORD PTR [edi]
4157d364: 8b 5f 08                         mov    ebx,DWORD PTR [edi+0x8]
4157d367: 80 7b 0c 01                      cmp    BYTE PTR [ebx+0xc],0x1
4157d36b: 0f b6 52 0c                      movzx  edx,BYTE PTR [edx+0xc]
4157d36f: 75 48                            jne    0x4157d3b9
4157d371: 80 fa 01                         cmp    dl,0x1
4157d374: 0f 84 06 ff ff ff                je     0x4157d280
4157d37a: e9 cb 00 00 00                   jmp    0x4157d44a
4157d37f: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d382: eb 02                            jmp    0x4157d386
4157d384: 89 3b                            mov    DWORD PTR [ebx],edi
4157d386: 89 07                            mov    DWORD PTR [edi],eax
4157d388: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
4157d38b: 8b 78 08                         mov    edi,DWORD PTR [eax+0x8]
4157d38e: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
4157d392: 0f 85 ec fe ff ff                jne    0x4157d284
4157d398: 8b 2f                            mov    ebp,DWORD PTR [edi]
4157d39a: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d39d: 80 7d 0c 01                      cmp    BYTE PTR [ebp+0xc],0x1
4157d3a1: 0f b6 5a 0c                      movzx  ebx,BYTE PTR [edx+0xc]
4157d3a5: 75 52                            jne    0x4157d3f9
4157d3a7: 80 fb 01                         cmp    bl,0x1
4157d3aa: 8b 6c 24 14                      mov    ebp,DWORD PTR [esp+0x14]
4157d3ae: 0f 84 cc fe ff ff                je     0x4157d280
4157d3b4: e9 f2 00 00 00                   jmp    0x4157d4ab
4157d3b9: 80 fa 01                         cmp    dl,0x1
4157d3bc: 0f 85 88 00 00 00                jne    0x4157d44a
4157d3c2: c6 43 0c 01                      mov    BYTE PTR [ebx+0xc],0x1
4157d3c6: c6 47 0c 00                      mov    BYTE PTR [edi+0xc],0x0
4157d3ca: 8b 5f 08                         mov    ebx,DWORD PTR [edi+0x8]
4157d3cd: 8b 13                            mov    edx,DWORD PTR [ebx]
4157d3cf: 89 57 08                         mov    DWORD PTR [edi+0x8],edx
4157d3d2: 8b 13                            mov    edx,DWORD PTR [ebx]
4157d3d4: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d3d8: 75 03                            jne    0x4157d3dd
4157d3da: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d3dd: 8b 57 04                         mov    edx,DWORD PTR [edi+0x4]
4157d3e0: 89 53 04                         mov    DWORD PTR [ebx+0x4],edx
4157d3e3: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d3e5: 39 7a 04                         cmp    DWORD PTR [edx+0x4],edi
4157d3e8: 74 4f                            je     0x4157d439
4157d3ea: 89 ea                            mov    edx,ebp
4157d3ec: 8b 6f 04                         mov    ebp,DWORD PTR [edi+0x4]
4157d3ef: 39 7d 00                         cmp    DWORD PTR [ebp+0x0],edi
4157d3f2: 74 4a                            je     0x4157d43e
4157d3f4: 89 5d 08                         mov    DWORD PTR [ebp+0x8],ebx
4157d3f7: eb 48                            jmp    0x4157d441
4157d3f9: 80 fb 01                         cmp    bl,0x1
4157d3fc: 75 35                            jne    0x4157d433
4157d3fe: c6 45 0c 01                      mov    BYTE PTR [ebp+0xc],0x1
4157d402: c6 47 0c 00                      mov    BYTE PTR [edi+0xc],0x0
4157d406: 8b 1f                            mov    ebx,DWORD PTR [edi]
4157d408: 8b 53 08                         mov    edx,DWORD PTR [ebx+0x8]
4157d40b: 89 17                            mov    DWORD PTR [edi],edx
4157d40d: 8b 53 08                         mov    edx,DWORD PTR [ebx+0x8]
4157d410: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d414: 75 03                            jne    0x4157d419
4157d416: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d419: 8b 57 04                         mov    edx,DWORD PTR [edi+0x4]
4157d41c: 89 53 04                         mov    DWORD PTR [ebx+0x4],edx
4157d41f: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d421: 39 7a 04                         cmp    DWORD PTR [edx+0x4],edi
4157d424: 74 6e                            je     0x4157d494
4157d426: 8b 6f 04                         mov    ebp,DWORD PTR [edi+0x4]
4157d429: 39 7d 08                         cmp    DWORD PTR [ebp+0x8],edi
4157d42c: 74 6d                            je     0x4157d49b
4157d42e: 89 5d 00                         mov    DWORD PTR [ebp+0x0],ebx
4157d431: eb 6b                            jmp    0x4157d49e
4157d433: 8b 6c 24 14                      mov    ebp,DWORD PTR [esp+0x14]
4157d437: eb 72                            jmp    0x4157d4ab
4157d439: 89 5a 04                         mov    DWORD PTR [edx+0x4],ebx
4157d43c: eb 05                            jmp    0x4157d443
4157d43e: 89 5d 00                         mov    DWORD PTR [ebp+0x0],ebx
4157d441: 89 d5                            mov    ebp,edx
4157d443: 89 3b                            mov    DWORD PTR [ebx],edi
4157d445: 89 5f 04                         mov    DWORD PTR [edi+0x4],ebx
4157d448: 8b 38                            mov    edi,DWORD PTR [eax]
4157d44a: 0f b6 50 0c                      movzx  edx,BYTE PTR [eax+0xc]
4157d44e: 88 57 0c                         mov    BYTE PTR [edi+0xc],dl
4157d451: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
4157d455: 8b 17                            mov    edx,DWORD PTR [edi]
4157d457: c6 42 0c 01                      mov    BYTE PTR [edx+0xc],0x1
4157d45b: 8b 38                            mov    edi,DWORD PTR [eax]
4157d45d: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d460: 89 10                            mov    DWORD PTR [eax],edx
4157d462: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d465: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d469: 75 03                            jne    0x4157d46e
4157d46b: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
4157d46e: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4157d471: 89 57 04                         mov    DWORD PTR [edi+0x4],edx
4157d474: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d476: 39 42 04                         cmp    DWORD PTR [edx+0x4],eax
4157d479: 74 0c                            je     0x4157d487
4157d47b: 8b 58 04                         mov    ebx,DWORD PTR [eax+0x4]
4157d47e: 39 43 08                         cmp    DWORD PTR [ebx+0x8],eax
4157d481: 74 09                            je     0x4157d48c
4157d483: 89 3b                            mov    DWORD PTR [ebx],edi
4157d485: eb 08                            jmp    0x4157d48f
4157d487: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d48a: eb 03                            jmp    0x4157d48f
4157d48c: 89 7b 08                         mov    DWORD PTR [ebx+0x8],edi
4157d48f: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4157d492: eb 5e                            jmp    0x4157d4f2
4157d494: 89 cd                            mov    ebp,ecx
4157d496: 89 5a 04                         mov    DWORD PTR [edx+0x4],ebx
4157d499: eb 03                            jmp    0x4157d49e
4157d49b: 89 5d 08                         mov    DWORD PTR [ebp+0x8],ebx
4157d49e: 8b 6c 24 14                      mov    ebp,DWORD PTR [esp+0x14]
4157d4a2: 89 7b 08                         mov    DWORD PTR [ebx+0x8],edi
4157d4a5: 89 5f 04                         mov    DWORD PTR [edi+0x4],ebx
4157d4a8: 8b 78 08                         mov    edi,DWORD PTR [eax+0x8]
4157d4ab: 0f b6 50 0c                      movzx  edx,BYTE PTR [eax+0xc]
4157d4af: 88 57 0c                         mov    BYTE PTR [edi+0xc],dl
4157d4b2: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
4157d4b6: 8b 57 08                         mov    edx,DWORD PTR [edi+0x8]
4157d4b9: c6 42 0c 01                      mov    BYTE PTR [edx+0xc],0x1
4157d4bd: 8b 78 08                         mov    edi,DWORD PTR [eax+0x8]
4157d4c0: 8b 17                            mov    edx,DWORD PTR [edi]
4157d4c2: 89 50 08                         mov    DWORD PTR [eax+0x8],edx
4157d4c5: 8b 17                            mov    edx,DWORD PTR [edi]
4157d4c7: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
4157d4cb: 75 03                            jne    0x4157d4d0
4157d4cd: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
4157d4d0: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4157d4d3: 89 57 04                         mov    DWORD PTR [edi+0x4],edx
4157d4d6: 8b 11                            mov    edx,DWORD PTR [ecx]
4157d4d8: 39 42 04                         cmp    DWORD PTR [edx+0x4],eax
4157d4db: 74 0c                            je     0x4157d4e9
4157d4dd: 8b 58 04                         mov    ebx,DWORD PTR [eax+0x4]
4157d4e0: 39 03                            cmp    DWORD PTR [ebx],eax
4157d4e2: 74 0a                            je     0x4157d4ee
4157d4e4: 89 7b 08                         mov    DWORD PTR [ebx+0x8],edi
4157d4e7: eb 07                            jmp    0x4157d4f0
4157d4e9: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
4157d4ec: eb 02                            jmp    0x4157d4f0
4157d4ee: 89 3b                            mov    DWORD PTR [ebx],edi
4157d4f0: 89 07                            mov    DWORD PTR [edi],eax
4157d4f2: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
4157d4f5: 89 f0                            mov    eax,esi
4157d4f7: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
4157d4fb: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
4157d4fe: 85 d2                            test   edx,edx
4157d500: 74 04                            je     0x4157d506
4157d502: 4a                               dec    edx
4157d503: 89 51 04                         mov    DWORD PTR [ecx+0x4],edx
4157d506: 89 e8                            mov    eax,ebp
4157d508: 5e                               pop    esi
4157d509: 5f                               pop    edi
4157d50a: 5b                               pop    ebx
4157d50b: 5d                               pop    ebp
4157d50c: c2 04 00                         ret    0x4
```

## eraseMember · 0x41585aa0 · x86

```asm
41585aa0: 55                               push   ebp
41585aa1: 89 e5                            mov    ebp,esp
41585aa3: 53                               push   ebx
41585aa4: 57                               push   edi
41585aa5: 56                               push   esi
41585aa6: 83 ec 18                         sub    esp,0x18
41585aa9: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41585aac: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41585aaf: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41585ab6: 8d 55 e8                         lea    edx,[ebp-0x18]
41585ab9: c7 45 ec 90 01 59 41             mov    DWORD PTR [ebp-0x14],0x41590190
41585ac0: 64 8b 35 00 00 00 00             mov    esi,DWORD PTR fs:0x0
41585ac7: 89 75 e8                         mov    DWORD PTR [ebp-0x18],esi
41585aca: 64 89 15 00 00 00 00             mov    DWORD PTR fs:0x0,edx
41585ad1: 8b 50 08                         mov    edx,DWORD PTR [eax+0x8]
41585ad4: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
41585ad8: 74 36                            je     0x41585b10
41585ada: 8b 78 04                         mov    edi,DWORD PTR [eax+0x4]
41585add: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
41585ae1: 75 3b                            jne    0x41585b1e
41585ae3: 89 c2                            mov    edx,eax
41585ae5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585af0: 89 d6                            mov    esi,edx
41585af2: 89 fa                            mov    edx,edi
41585af4: 3b 77 08                         cmp    esi,DWORD PTR [edi+0x8]
41585af7: 75 23                            jne    0x41585b1c
41585af9: 8b 7a 04                         mov    edi,DWORD PTR [edx+0x4]
41585afc: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
41585b00: 74 ee                            je     0x41585af0
41585b02: eb 1a                            jmp    0x41585b1e
41585b04: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41585b10: 89 d7                            mov    edi,edx
41585b12: 8b 12                            mov    edx,DWORD PTR [edx]
41585b14: 80 7a 0d 00                      cmp    BYTE PTR [edx+0xd],0x0
41585b18: 74 f6                            je     0x41585b10
41585b1a: eb 02                            jmp    0x41585b1e
41585b1c: 89 d7                            mov    edi,edx
41585b1e: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41585b21: 50                               push   eax
41585b22: e8 d9 75 ff ff                   call   0x4157d100
41585b27: 8d 48 30                         lea    ecx,[eax+0x30]
41585b2a: 89 45 e0                         mov    DWORD PTR [ebp-0x20],eax
41585b2d: 0f b6 40 28                      movzx  eax,BYTE PTR [eax+0x28]
41585b31: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41585b38: 50                               push   eax
41585b39: e8 e2 91 d8 ff                   call   0x4130ed20
41585b3e: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
41585b41: 8b 43 24                         mov    eax,DWORD PTR [ebx+0x24]
41585b44: 83 f8 10                         cmp    eax,0x10
41585b47: 8b 7d dc                         mov    edi,DWORD PTR [ebp-0x24]
41585b4a: 72 2c                            jb     0x41585b78
41585b4c: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
41585b4f: 8d 70 01                         lea    esi,[eax+0x1]
41585b52: 81 fe 00 10 00 00                cmp    esi,0x1000
41585b58: 72 14                            jb     0x41585b6e
41585b5a: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41585b5d: 83 c1 fc                         add    ecx,0xfffffffc
41585b60: 29 d1                            sub    ecx,edx
41585b62: 83 f9 20                         cmp    ecx,0x20
41585b65: 73 31                            jae    0x41585b98
41585b67: 83 c0 24                         add    eax,0x24
41585b6a: 89 c6                            mov    esi,eax
41585b6c: 89 d1                            mov    ecx,edx
41585b6e: 56                               push   esi
41585b6f: 51                               push   ecx
41585b70: e8 70 20 82 00                   call   0x41da7be5
41585b75: 83 c4 08                         add    esp,0x8
41585b78: 6a 38                            push   0x38
41585b7a: 53                               push   ebx
41585b7b: e8 65 20 82 00                   call   0x41da7be5
41585b80: 83 c4 08                         add    esp,0x8
41585b83: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41585b86: 64 a3 00 00 00 00                mov    fs:0x0,eax
41585b8c: 89 f8                            mov    eax,edi
41585b8e: 83 c4 18                         add    esp,0x18
41585b91: 5e                               pop    esi
41585b92: 5f                               pop    edi
41585b93: 5b                               pop    ebx
41585b94: 5d                               pop    ebp
41585b95: c2 04 00                         ret    0x4
41585b98: e8 52 31 aa 00                   call   0x42028cef
41585b9d: 0f 1f 00                         nop    DWORD PTR [eax]
41585ba0: 55                               push   ebp
41585ba1: 83 ec 08                         sub    esp,0x8
41585ba4: 83 c5 0c                         add    ebp,0xc
41585ba7: e8 79 46 a8 00                   call   0x4200a225
```

## eraseIterator · 0x41585d40 · x86

```asm
41585d40: 55                               push   ebp
41585d41: 89 e5                            mov    ebp,esp
41585d43: 53                               push   ebx
41585d44: 57                               push   edi
41585d45: 56                               push   esi
41585d46: 81 ec 8c 00 00 00                sub    esp,0x8c
41585d4c: 89 ce                            mov    esi,ecx
41585d4e: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41585d51: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41585d58: 8d 45 e8                         lea    eax,[ebp-0x18]
41585d5b: c7 45 ec f0 01 59 41             mov    DWORD PTR [ebp-0x14],0x415901f0
41585d62: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41585d69: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
41585d6c: 64 a3 00 00 00 00                mov    fs:0x0,eax
41585d72: 39 75 0c                         cmp    DWORD PTR [ebp+0xc],esi
41585d75: 0f 85 af 01 00 00                jne    0x41585f2a
41585d7b: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
41585d7e: 89 33                            mov    DWORD PTR [ebx],esi
41585d80: c7 43 08 00 00 00 00             mov    DWORD PTR [ebx+0x8],0x0
41585d87: c7 43 04 00 00 00 00             mov    DWORD PTR [ebx+0x4],0x0
41585d8e: c7 43 0c 00 00 00 80             mov    DWORD PTR [ebx+0xc],0x80000000
41585d95: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41585d98: 83 f8 02                         cmp    eax,0x2
41585d9b: 74 0f                            je     0x41585dac
41585d9d: 83 f8 01                         cmp    eax,0x1
41585da0: 75 15                            jne    0x41585db7
41585da2: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585da5: 8b 00                            mov    eax,DWORD PTR [eax]
41585da7: 89 43 04                         mov    DWORD PTR [ebx+0x4],eax
41585daa: eb 12                            jmp    0x41585dbe
41585dac: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41585daf: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
41585db2: 89 43 08                         mov    DWORD PTR [ebx+0x8],eax
41585db5: eb 07                            jmp    0x41585dbe
41585db7: c7 43 0c 01 00 00 00             mov    DWORD PTR [ebx+0xc],0x1
41585dbe: 8d 7d 08                         lea    edi,[ebp+0x8]
41585dc1: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41585dc4: 8d 48 fd                         lea    ecx,[eax-0x3]
41585dc7: 83 f9 06                         cmp    ecx,0x6
41585dca: 73 73                            jae    0x41585e3f
41585dcc: 83 7f 10 00                      cmp    DWORD PTR [edi+0x10],0x0
41585dd0: 0f 85 99 01 00 00                jne    0x41585f6f
41585dd6: 83 f8 08                         cmp    eax,0x8
41585dd9: 0f 84 bd 00 00 00                je     0x41585e9c
41585ddf: 83 f8 03                         cmp    eax,0x3
41585de2: 0f 85 16 01 00 00                jne    0x41585efe
41585de8: 8b 5e 08                         mov    ebx,DWORD PTR [esi+0x8]
41585deb: 8b 43 14                         mov    eax,DWORD PTR [ebx+0x14]
41585dee: 83 f8 10                         cmp    eax,0x10
41585df1: 72 2f                            jb     0x41585e22
41585df3: 8b 0b                            mov    ecx,DWORD PTR [ebx]
41585df5: 8d 78 01                         lea    edi,[eax+0x1]
41585df8: 81 ff 00 10 00 00                cmp    edi,0x1000
41585dfe: 72 18                            jb     0x41585e18
41585e00: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41585e03: 83 c1 fc                         add    ecx,0xfffffffc
41585e06: 29 d1                            sub    ecx,edx
41585e08: 83 f9 20                         cmp    ecx,0x20
41585e0b: 0f 83 9a 01 00 00                jae    0x41585fab
41585e11: 83 c0 24                         add    eax,0x24
41585e14: 89 c7                            mov    edi,eax
41585e16: 89 d1                            mov    ecx,edx
41585e18: 57                               push   edi
41585e19: 51                               push   ecx
41585e1a: e8 c6 1d 82 00                   call   0x41da7be5
41585e1f: 83 c4 08                         add    esp,0x8
41585e22: 8d 7e 08                         lea    edi,[esi+0x8]
41585e25: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
41585e2c: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
41585e33: c6 03 00                         mov    BYTE PTR [ebx],0x0
41585e36: 6a 18                            push   0x18
41585e38: ff 37                            push   DWORD PTR [edi]
41585e3a: e9 ae 00 00 00                   jmp    0x41585eed
41585e3f: 83 f8 01                         cmp    eax,0x1
41585e42: 0f 84 d2 00 00 00                je     0x41585f1a
41585e48: 89 5d d8                         mov    DWORD PTR [ebp-0x28],ebx
41585e4b: 83 f8 02                         cmp    eax,0x2
41585e4e: 0f 85 5c 01 00 00                jne    0x41585fb0
41585e54: 8b 76 08                         mov    esi,DWORD PTR [esi+0x8]
41585e57: 8b 4f 0c                         mov    ecx,DWORD PTR [edi+0xc]
41585e5a: 8d 41 10                         lea    eax,[ecx+0x10]
41585e5d: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41585e60: 51                               push   ecx
41585e61: ff 76 04                         push   DWORD PTR [esi+0x4]
41585e64: 50                               push   eax
41585e65: e8 86 06 00 00                   call   0x415864f0
41585e6a: 83 c4 0c                         add    esp,0xc
41585e6d: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
41585e70: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
41585e73: 0f b6 41 f0                      movzx  eax,BYTE PTR [ecx-0x10]
41585e77: 83 c1 f8                         add    ecx,0xfffffff8
41585e7a: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
41585e81: 50                               push   eax
41585e82: e8 99 8e d8 ff                   call   0x4130ed20
41585e87: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41585e8a: 83 40 04 f0                      add    DWORD PTR [eax+0x4],0xfffffff0
41585e8e: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41585e91: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41585e94: 89 48 08                         mov    DWORD PTR [eax+0x8],ecx
41585e97: 8d 7d 08                         lea    edi,[ebp+0x8]
41585e9a: eb 65                            jmp    0x41585f01
41585e9c: 8d 7e 08                         lea    edi,[esi+0x8]
41585e9f: 8b 5e 08                         mov    ebx,DWORD PTR [esi+0x8]
41585ea2: 8b 0b                            mov    ecx,DWORD PTR [ebx]
41585ea4: 85 c9                            test   ecx,ecx
41585ea6: 74 42                            je     0x41585eea
41585ea8: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41585eab: 29 c8                            sub    eax,ecx
41585ead: 3d 00 10 00 00                   cmp    eax,0x1000
41585eb2: 72 16                            jb     0x41585eca
41585eb4: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41585eb7: 83 c1 fc                         add    ecx,0xfffffffc
41585eba: 29 d1                            sub    ecx,edx
41585ebc: 83 f9 20                         cmp    ecx,0x20
41585ebf: 0f 83 e6 00 00 00                jae    0x41585fab
41585ec5: 83 c0 23                         add    eax,0x23
41585ec8: 89 d1                            mov    ecx,edx
41585eca: 50                               push   eax
41585ecb: 51                               push   ecx
41585ecc: e8 14 1d 82 00                   call   0x41da7be5
41585ed1: 83 c4 08                         add    esp,0x8
41585ed4: c7 03 00 00 00 00                mov    DWORD PTR [ebx],0x0
41585eda: c7 43 04 00 00 00 00             mov    DWORD PTR [ebx+0x4],0x0
41585ee1: c7 43 08 00 00 00 00             mov    DWORD PTR [ebx+0x8],0x0
41585ee8: 8b 1f                            mov    ebx,DWORD PTR [edi]
41585eea: 6a 20                            push   0x20
41585eec: 53                               push   ebx
41585eed: e8 f3 1c 82 00                   call   0x41da7be5
41585ef2: 83 c4 08                         add    esp,0x8
41585ef5: c7 07 00 00 00 00                mov    DWORD PTR [edi],0x0
41585efb: 8d 7d 08                         lea    edi,[ebp+0x8]
41585efe: c6 06 00                         mov    BYTE PTR [esi],0x0
41585f01: 8b 07                            mov    eax,DWORD PTR [edi]
41585f03: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41585f06: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41585f0d: 81 c4 8c 00 00 00                add    esp,0x8c
41585f13: 5e                               pop    esi
41585f14: 5f                               pop    edi
41585f15: 5b                               pop    ebx
41585f16: 5d                               pop    ebp
41585f17: c2 14 00                         ret    0x14
41585f1a: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
41585f1d: ff 77 08                         push   DWORD PTR [edi+0x8]
41585f20: e8 7b fb ff ff                   call   0x41585aa0
41585f25: 89 43 04                         mov    DWORD PTR [ebx+0x4],eax
41585f28: eb d7                            jmp    0x41585f01
41585f2a: 8d 7d bc                         lea    edi,[ebp-0x44]
41585f2d: 89 f9                            mov    ecx,edi
41585f2f: 68 87 90 17 42                   push   0x42179087
41585f34: e8 b7 60 d9 ff                   call   0x4131bff0
41585f39: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41585f40: 8d 85 68 ff ff ff                lea    eax,[ebp-0x98]
41585f46: 56                               push   esi
41585f47: 57                               push   edi
41585f48: 68 ca 00 00 00                   push   0xca
41585f4d: 50                               push   eax
41585f4e: e8 5d b9 d3 ff                   call   0x412c18b0
41585f53: 83 c4 10                         add    esp,0x10
41585f56: 68 64 b0 1b 42                   push   0x421bb064
41585f5b: 8d 85 68 ff ff ff                lea    eax,[ebp-0x98]
41585f61: 50                               push   eax
41585f62: e8 b1 41 a8 00                   call   0x4200a118
41585f67: 83 c4 08                         add    esp,0x8
41585f6a: e9 8b 00 00 00                   jmp    0x41585ffa
41585f6f: 8d 7d bc                         lea    edi,[ebp-0x44]
41585f72: 89 f9                            mov    ecx,edi
41585f74: 68 4d 9a 17 42                   push   0x42179a4d
41585f79: e8 72 60 d9 ff                   call   0x4131bff0
41585f7e: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41585f85: 8d 45 84                         lea    eax,[ebp-0x7c]
41585f88: 56                               push   esi
41585f89: 57                               push   edi
41585f8a: 68 cd 00 00 00                   push   0xcd
41585f8f: 50                               push   eax
41585f90: e8 1b b9 d3 ff                   call   0x412c18b0
41585f95: 83 c4 10                         add    esp,0x10
41585f98: 68 64 b0 1b 42                   push   0x421bb064
41585f9d: 8d 45 84                         lea    eax,[ebp-0x7c]
41585fa0: 50                               push   eax
41585fa1: e8 72 41 a8 00                   call   0x4200a118
41585fa6: 83 c4 08                         add    esp,0x8
41585fa9: eb 4f                            jmp    0x41585ffa
41585fab: e8 3f 2d aa 00                   call   0x42028cef
41585fb0: 89 f1                            mov    ecx,esi
41585fb2: e8 49 df d8 ff                   call   0x41313f00
41585fb7: 89 45 d4                         mov    DWORD PTR [ebp-0x2c],eax
41585fba: 8d 45 d4                         lea    eax,[ebp-0x2c]
41585fbd: 8d 7d bc                         lea    edi,[ebp-0x44]
41585fc0: 50                               push   eax
41585fc1: 68 82 bc 17 42                   push   0x4217bc82
41585fc6: 57                               push   edi
41585fc7: e8 04 5d d2 ff                   call   0x412abcd0
41585fcc: 83 c4 0c                         add    esp,0xc
41585fcf: c7 45 f0 03 00 00 00             mov    DWORD PTR [ebp-0x10],0x3
41585fd6: 8d 45 a0                         lea    eax,[ebp-0x60]
41585fd9: 56                               push   esi
41585fda: 57                               push   edi
41585fdb: 68 33 01 00 00                   push   0x133
41585fe0: 50                               push   eax
41585fe1: e8 2a 9f d7 ff                   call   0x412fff10
41585fe6: 83 c4 10                         add    esp,0x10
41585fe9: 68 a4 b0 1b 42                   push   0x421bb0a4
41585fee: 8d 45 a0                         lea    eax,[ebp-0x60]
41585ff1: 50                               push   eax
41585ff2: e8 21 41 a8 00                   call   0x4200a118
41585ff7: 83 c4 08                         add    esp,0x8
41585ffa: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
41586000: 55                               push   ebp
41586001: 83 ec 10                         sub    esp,0x10
41586004: 83 c5 0c                         add    ebp,0xc
41586007: 8d 4d bc                         lea    ecx,[ebp-0x44]
4158600a: e8 e1 85 d4 ff                   call   0x412ce5f0
4158600f: 83 c4 10                         add    esp,0x10
41586012: 5d                               pop    ebp
41586013: c3                               ret
41586014: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41586020: 55                               push   ebp
41586021: 83 ec 10                         sub    esp,0x10
41586024: 83 c5 0c                         add    ebp,0xc
41586027: 8d 4d bc                         lea    ecx,[ebp-0x44]
4158602a: e8 c1 85 d4 ff                   call   0x412ce5f0
4158602f: 83 c4 10                         add    esp,0x10
41586032: 5d                               pop    ebp
41586033: c3                               ret
41586034: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41586040: 55                               push   ebp
41586041: 83 ec 10                         sub    esp,0x10
41586044: 83 c5 0c                         add    ebp,0xc
41586047: e8 d9 41 a8 00                   call   0x4200a225
4158604c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41586050: 55                               push   ebp
41586051: 83 ec 10                         sub    esp,0x10
41586054: 83 c5 0c                         add    ebp,0xc
41586057: 8d 4d bc                         lea    ecx,[ebp-0x44]
4158605a: e8 91 85 d4 ff                   call   0x412ce5f0
4158605f: 83 c4 10                         add    esp,0x10
41586062: 5d                               pop    ebp
41586063: c3                               ret
```

## shiftValuesLeft · 0x415864f0 · x86

```asm
415864f0: 55                               push   ebp
415864f1: 89 e5                            mov    ebp,esp
415864f3: 53                               push   ebx
415864f4: 57                               push   edi
415864f5: 56                               push   esi
415864f6: 83 ec 1c                         sub    esp,0x1c
415864f9: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
415864fc: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415864ff: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41586502: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41586509: 8d 55 e8                         lea    edx,[ebp-0x18]
4158650c: c7 45 ec f0 00 59 41             mov    DWORD PTR [ebp-0x14],0x415900f0
41586513: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158651a: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4158651d: 64 89 15 00 00 00 00             mov    DWORD PTR fs:0x0,edx
41586524: 3b 7d 0c                         cmp    edi,DWORD PTR [ebp+0xc]
41586527: 74 6b                            je     0x41586594
41586529: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
41586530: 89 7d e0                         mov    DWORD PTR [ebp-0x20],edi
41586533: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
41586536: 89 65 d8                         mov    DWORD PTR [ebp-0x28],esp
41586539: 50                               push   eax
4158653a: 83 ec 0c                         sub    esp,0xc
4158653d: 89 e6                            mov    esi,esp
4158653f: 0f b6 0f                         movzx  ecx,BYTE PTR [edi]
41586542: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
41586547: c6 07 00                         mov    BYTE PTR [edi],0x0
4158654a: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
41586551: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
41586558: 0f b6 10                         movzx  edx,BYTE PTR [eax]
4158655b: 88 08                            mov    BYTE PTR [eax],cl
4158655d: 88 16                            mov    BYTE PTR [esi],dl
4158655f: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
41586564: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41586569: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
4158656e: 8d 4e 08                         lea    ecx,[esi+0x8]
41586571: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41586578: 52                               push   edx
41586579: e8 a2 87 d8 ff                   call   0x4130ed20
4158657e: 8b 65 d8                         mov    esp,DWORD PTR [ebp-0x28]
41586581: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41586584: 83 c0 10                         add    eax,0x10
41586587: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158658a: 83 c1 10                         add    ecx,0x10
4158658d: 3b 4d 0c                         cmp    ecx,DWORD PTR [ebp+0xc]
41586590: 89 cf                            mov    edi,ecx
41586592: 75 9c                            jne    0x41586530
41586594: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41586597: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4158659e: 8d 65 f4                         lea    esp,[ebp-0xc]
415865a1: 5e                               pop    esi
415865a2: 5f                               pop    edi
415865a3: 5b                               pop    ebx
415865a4: 5d                               pop    ebp
415865a5: c3                               ret
415865a6: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
415865b0: 55                               push   ebp
415865b1: 50                               push   eax
415865b2: 83 c5 0c                         add    ebp,0xc
415865b5: e8 6b 3c a8 00                   call   0x4200a225
```
