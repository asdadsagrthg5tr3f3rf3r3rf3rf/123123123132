# ws_client

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## ws_client_send_wrap · 0x41c16ea0

r2 / SDK / traces

```cpp
┌ 372: ws_client_send_wrap ();
│           0x41c16ea0      55             push ebp
│           0x41c16ea1      89e5           mov ebp, esp
│           0x41c16ea3      53             push ebx
│           0x41c16ea4      57             push edi
│           0x41c16ea5      56             push esi
│           0x41c16ea6      83ec38         sub esp, 0x38
│           0x41c16ea9      894dd4         mov dword [ebp - 0x2c], ecx
│           0x41c16eac      8b7510         mov esi, dword [ebp + 0x10]
│           0x41c16eaf      8965e4         mov dword [ebp - 0x1c], esp
│           0x41c16eb2      c745f0ffff..   mov dword [ebp - 0x10], 0xffffffff ; -1
│           0x41c16eb9      8d45e8         lea eax, [ebp - 0x18]
│           0x41c16ebc      c745ec00dd..   mov dword [ebp - 0x14], 0x41bddd00
│           0x41c16ec3      648b0d0000..   mov ecx, dword fs:[0]
│           0x41c16eca      894de8         mov dword [ebp - 0x18], ecx
│           0x41c16ecd      64a300000000   mov dword fs:[0], eax
│           0x41c16ed3      c745d80000..   mov dword [ebp - 0x28], 0
│           0x41c16eda      c745dc0000..   mov dword [ebp - 0x24], 0
│           0x41c16ee1      c745e00000..   mov dword [ebp - 0x20], 0
│           0x41c16ee8      85f6           test esi, esi
│       ┌─< 0x41c16eea      744a           je 0x41c16f36
│      ┌──< 0x41c16eec      0f88ff000000   js 0x41c16ff1
│      ││   0x41c16ef2      8b7d0c         mov edi, dword [ebp + 0xc]
│      ││   0x41c16ef5      81fe00100000   cmp esi, 0x1000
│     ┌───< 0x41c16efb      7219           jb 0x41c16f16
│     │││   0x41c16efd      8d4623         lea eax, [esi + 0x23]
│     │││   0x41c16f00      50             push eax
│     │││   0x41c16f01      e8760c1900     call 0x41da7b7c
│     │││   0x41c16f06      83c404         add esp, 4
│     │││   0x41c16f09      89c1           mov ecx, eax
│     │││   0x41c16f0b      83c023         add eax, 0x23               ; 35
│     │││   0x41c16f0e      83e0e0         and eax, 0xffffffe0         ; 4294967264
│     │││   0x41c16f11      8948fc         mov dword [eax - 4], ecx
│    ┌────< 0x41c16f14      eb09           jmp 0x41c16f1f
│    │└───> 0x41c16f16      56             push esi
│    │ ││   0x41c16f17      e8600c1900     call 0x41da7b7c
│    │ ││   0x41c16f1c      83c404         add esp, 4
│    │ ││   ; CODE XREF from ws_client_send_wrap @ 0x41c16f14(x)
│    └────> 0x41c16f1f      8945d8         mov dword [ebp - 0x28], eax
│      ││   0x41c16f22      8d1c30         lea ebx, [eax + esi]
│      ││   0x41c16f25      895de0         mov dword [ebp - 0x20], ebx
│      ││   0x41c16f28      56             push esi
│      ││   0x41c16f29      57             push edi
│      ││   0x41c16f2a      50             push eax
│      ││   0x41c16f2b      e8705a3f00     call 0x4200c9a0
│      ││   0x41c16f30      83c40c         add esp, 0xc
│      ││   0x41c16f33      895ddc         mov dword [ebp - 0x24], ebx
│      │└─> 0x41c16f36      8b4508         mov eax, dword [ebp + 8]
│      │    0x41c16f39      8b4dd4         mov ecx, dword [ebp - 0x2c]
│      │    0x41c16f3c      8b11           mov edx, dword [ecx]
│      │    0x41c16f3e      8b521c         mov edx, dword [edx + 0x1c]
│      │    0x41c16f41      c745f00000..   mov dword [ebp - 0x10], 0
│      │    0x41c16f48      8d75d8         lea esi, [ebp - 0x28]
│      │    0x41c16f4b      8d7dbc         lea edi, [ebp - 0x44]
│      │    0x41c16f4e      56             push esi
│      │    0x41c16f4f      50             push eax
│      │    0x41c16f50      57             push edi
│      │    0x41c16f51      ffd2           call edx
│      │    0x41c16f53      8b45cc         mov eax, dword [ebp - 0x34]
│      │    0x41c16f56      85c0           test eax, eax
│      │┌─< 0x41c16f58      7421           je 0x41c16f7b
│      ││   0x41c16f5a      837dd010       cmp dword [ebp - 0x30], 0x10
│      ││   0x41c16f5e      8d75bc         lea esi, [ebp - 0x44]
│     ┌───< 0x41c16f61      7203           jb 0x41c16f66
│     │││   0x41c16f63      8b75bc         mov esi, dword [ebp - 0x44]
│     └───> 0x41c16f66      8b4dd4         mov ecx, dword [ebp - 0x2c]
│      ││   0x41c16f69      8b11           mov edx, dword [ecx]
│      ││   0x41c16f6b      8b5220         mov edx, dword [edx + 0x20]
│      ││   0x41c16f6e      c745f00100..   mov dword [ebp - 0x10], 1
│      ││   0x41c16f75      6a01           push 1                      ; 1
│      ││   0x41c16f77      50             push eax
│      ││   0x41c16f78      56             push esi
│      ││   0x41c16f79      ffd2           call edx
│      │└─> 0x41c16f7b      8b45d0         mov eax, dword [ebp - 0x30]
│      │    0x41c16f7e      83f810         cmp eax, 0x10               ; 16
│      │┌─< 0x41c16f81      722c           jb 0x41c16faf
│      ││   0x41c16f83      8b4dbc         mov ecx, dword [ebp - 0x44]
│      ││   0x41c16f86      8d7001         lea esi, [eax + 1]
│      ││   0x41c16f89      81fe00100000   cmp esi, 0x1000
│     ┌───< 0x41c16f8f      7214           jb 0x41c16fa5
│     │││   0x41c16f91      8b51fc         mov edx, dword [ecx - 4]
│     │││   0x41c16f94      83c1fc         add ecx, 0xfffffffc
│     │││   0x41c16f97      29d1           sub ecx, edx
│     │││   0x41c16f99      83f920         cmp ecx, 0x20               ; 32
│    ┌────< 0x41c16f9c      7358           jae 0x41c16ff6
│    ││││   0x41c16f9e      83c024         add eax, 0x24               ; 36
│    ││││   0x41c16fa1      89c6           mov esi, eax
│    ││││   0x41c16fa3      89d1           mov ecx, edx
│    │└───> 0x41c16fa5      56             push esi
│    │ ││   0x41c16fa6      51             push ecx
│    │ ││   0x41c16fa7      e8390c1900     call 0x41da7be5
│    │ ││   0x41c16fac      83c408         add esp, 8
│    │ │└─> 0x41c16faf      8b4dd8         mov ecx, dword [ebp - 0x28]
│    │ │    0x41c16fb2      85c9           test ecx, ecx
│    │ │┌─< 0x41c16fb4      7428           je 0x41c16fde
│    │ ││   0x41c16fb6      8b45e0         mov eax, dword [ebp - 0x20]
│    │ ││   0x41c16fb9      29c8           sub eax, ecx
│    │ ││   0x41c16fbb      3d00100000     cmp eax, 0x1000
│    │┌───< 0x41c16fc0      7212           jb 0x41c16fd4
│    ││││   0x41c16fc2      8b51fc         mov edx, dword [ecx - 4]
│    ││││   0x41c16fc5      83c1fc         add ecx, 0xfffffffc
│    ││││   0x41c16fc8      29d1           sub ecx, edx
│    ││││   0x41c16fca      83f920         cmp ecx, 0x20               ; 32
│   ┌─────< 0x41c16fcd      7327           jae 0x41c16ff6
│   │││││   0x41c16fcf      83c023         add eax, 0x23               ; 35
│   │││││   0x41c16fd2      89d1           mov ecx, edx
│   ││└───> 0x41c16fd4      50             push eax
│   ││ ││   0x41c16fd5      51             push ecx
│   ││ ││   0x41c16fd6      e80a0c1900     call 0x41da7be5
│   ││ ││   0x41c16fdb      83c408         add esp, 8
│   ││ │└─> 0x41c16fde      8b45e8         mov eax, dword [ebp - 0x18]
│   ││ │    0x41c16fe1      64a300000000   mov dword fs:[0], eax
│   ││ │    0x41c16fe7      83c438         add esp, 0x38
│   ││ │    0x41c16fea      5e             pop esi
│   ││ │    0x41c16feb      5f             pop edi
│   ││ │    0x41c16fec      5b             pop ebx
│   ││ │    0x41c16fed      5d             pop ebp
│   ││ │    0x41c16fee      c20c00         ret 0xc
│   ││ └──> 0x41c16ff1      e80ac568ff     call 0x412a3500
│   └└────> 0x41c16ff6      e8f41c4100     call 0x42028cef
│           0x41c16ffb      0f1f440000     nop dword [eax + eax]
│           0x41c17000      55             push ebp
│           0x41c17001      83ec0c         sub esp, 0xc
│           0x41c17004      83c50c         add ebp, 0xc                ; 12
│           0x41c17007      8d4dbc         lea ecx, [ebp - 0x44]
│           0x41c1700a      e8e1756bff     call 0x412ce5f0
│           0x41c1700f      83c40c         add esp, 0xc
│           0x41c17012      5d             pop ebp
└           0x41c17013      c3             ret
```
