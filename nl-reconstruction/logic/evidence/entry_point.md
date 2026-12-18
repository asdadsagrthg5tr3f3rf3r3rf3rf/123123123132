# entry_point

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## entry_point · 0x412a0a00

r2 / SDK / traces

```cpp
┌ 42: entry_point ();
│           0x412a0a00      53             push ebx
│           0x412a0a01      89e3           mov ebx, esp
│           0x412a0a03      83e4f0         and esp, 0xfffffff0
│           0x412a0a06      b8000a7944     mov eax, 0x44790a00
│           0x412a0a0b      ffd0           call eax
│           0x412a0a0d      b900002a41     mov ecx, 0x412a0000
│           0x412a0a12      ba01000000     mov edx, 1
│           0x412a0a17      b800000000     mov eax, 0
│           0x412a0a1c      50             push eax
│           0x412a0a1d      52             push edx
│           0x412a0a1e      51             push ecx
│           0x412a0a1f      b8cb4d3543     mov eax, 0x43354dcb
│           0x412a0a24      ffd0           call eax
│           0x412a0a26      89dc           mov esp, ebx
│           0x412a0a28      5b             pop ebx
└           0x412a0a29      c3             ret
```
