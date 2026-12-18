# requestor

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## Requestor_Instance · 0x41bc9450

Ghidra L24804–24826

```cpp
undefined4 Requestor_Instance(void)

{
  undefined4 uVar1;
  int *unaff_FS_OFFSET;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_20;
  local_14 = 0xffffffff;
  local_18 = &LAB_41bc9660;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  if (DAT_42518c54 <= *(int *)(*(int *)(unaff_FS_OFFSET[0xb] + DAT_42518540 * 4) + 8)) {
    uVar1 = g_pRequestor;
    *unaff_FS_OFFSET = local_1c;
    return uVar1;
  }
                    /* WARNING: Subroutine does not return */
  FUN_41da7c6a(&DAT_42518c54);
}


// Radare2
┌ 167: Requestor_Instance ();
│ afv: vars(4:sp[0x20..0x38])
│           0x41bc9450      55             push ebp
│           0x41bc9451      89e5           mov ebp, esp
│           0x41bc9453      53             push ebx
│           0x41bc9454      57             push edi
│           0x41bc9455      56             push esi
│           0x41bc9456      83ec10         sub esp, 0x10
│           0x41bc9459      8965e4         mov dword [var_1ch], esp
│           0x41bc945c      c745f0ffff..   mov dword [var_10h], 0xffffffff ; -1
│           0x41bc9463      8d45e8         lea eax, [var_18h]
│           0x41bc9466      c745ec6096..   mov dword [var_14h], 0x41bc9660
│           0x41bc946d      648b0d0000..   mov ecx, dword fs:[0]
│           0x41bc9474      894de8         mov dword [var_18h], ecx
│           0x41bc9477      64a300000000   mov dword fs:[0], eax
│           0x41bc947d      a1548c5142     mov eax, dword [0x42518c54] ; [0x42518c54:4]=0
│           0x41bc9482      8b0d40855142   mov ecx, dword [0x42518540] ; [0x42518540:4]=0
│           0x41bc9488      648b152c00..   mov edx, dword fs:[0x2c]
│           0x41bc948f      8b0c8a         mov ecx, dword [edx + ecx*4]
│           0x41bc9492      3b8108000000   cmp eax, dword [ecx + 8]
│       ┌─< 0x41bc9498      7f17           jg 0x41bc94b1
│       │   ; CODE XREF from Requestor_Instance @ 0x41bc94f5(x)
│     ┌┌──> 0x41bc949a      a1588c5142     mov eax, dword [g_pRequestor] ; [0x42518c58:4]=0
│     ╎╎│   0x41bc949f      8b4de8         mov ecx, dword [var_18h]
│     ╎╎│   0x41bc94a2      64890d0000..   mov dword fs:[0], ecx
│     ╎╎│   0x41bc94a9      83c410         add esp, 0x10
│     ╎╎│   0x41bc94ac      5e             pop esi
│     ╎╎│   0x41bc94ad      5f             pop edi
│     ╎╎│   0x41bc94ae      5b             pop ebx
│     ╎╎│   0x41bc94af      5d             pop ebp
│     ╎╎│   0x41bc94b0      c3             ret
│     ╎╎└─> 0x41bc94b1      68548c5142     push 0x42518c54
│     ╎╎    0x41bc94b6      e8afe71d00     call 0x41da7c6a
│     ╎╎    0x41bc94bb      83c404         add esp, 4
│     ╎╎    0x41bc94be      833d548c51..   cmp dword [0x42518c54], 0xffffffff ; [0x42518c54:4]=0
│     └───< 0x41bc94c5      75d3           jne 0x41bc949a
│      ╎    0x41bc94c7      c745f00000..   mov dword [var_10h], 0
│      ╎    0x41bc94ce      68588c5142     push g_pRequestor           ; 0x42518c58
│      ╎    0x41bc94d3      e838010000     call 0x41bc9610
│      ╎    0x41bc94d8      83c404         add esp, 4
│      ╎    0x41bc94db      68b078bc41     push 0x41bc78b0
│      ╎    0x41bc94e0      e8b6e91d00     call 0x41da7e9b
│      ╎    0x41bc94e5      83c404         add esp, 4
│      ╎    0x41bc94e8      68548c5142     push 0x42518c54
│      ╎    0x41bc94ed      e8f2e71d00     call 0x41da7ce4
│      ╎    0x41bc94f2      83c404         add esp, 4
└      └──< 0x41bc94f5      eba3           jmp 0x41bc949a
```
