# Сообщения об ошибках и десятичные числа

Листинги x86 для вспомогательных процедур, вызванных при создании сообщения JSON. Названия выбраны по роли в исследованных ветвях.

## signedDecimal · 0x412a7f70

```asm
412a7f70: 55                               push   ebp
412a7f71: 53                               push   ebx
412a7f72: 57                               push   edi
412a7f73: 56                               push   esi
412a7f74: 83 ec 1c                         sub    esp,0x1c
412a7f77: 8b 74 24 30                      mov    esi,DWORD PTR [esp+0x30]
412a7f7b: 8b 6c 24 34                      mov    ebp,DWORD PTR [esp+0x34]
412a7f7f: 85 ed                            test   ebp,ebp
412a7f81: 78 2f                            js     0x412a7fb2
412a7f83: bf 15 00 00 00                   mov    edi,0x15
412a7f88: bb cd cc cc cc                   mov    ebx,0xcccccccd
412a7f8d: 0f 1f 00                         nop    DWORD PTR [eax]
412a7f90: 89 e8                            mov    eax,ebp
412a7f92: f7 e3                            mul    ebx
412a7f94: c1 ea 03                         shr    edx,0x3
412a7f97: 8d 04 12                         lea    eax,[edx+edx*1]
412a7f9a: 8d 04 80                         lea    eax,[eax+eax*4]
412a7f9d: 89 e9                            mov    ecx,ebp
412a7f9f: 29 c1                            sub    ecx,eax
412a7fa1: 80 c9 30                         or     cl,0x30
412a7fa4: 88 4c 3c 06                      mov    BYTE PTR [esp+edi*1+0x6],cl
412a7fa8: 4f                               dec    edi
412a7fa9: 83 fd 09                         cmp    ebp,0x9
412a7fac: 89 d5                            mov    ebp,edx
412a7fae: 77 e0                            ja     0x412a7f90
412a7fb0: eb 33                            jmp    0x412a7fe5
412a7fb2: f7 dd                            neg    ebp
412a7fb4: bf 14 00 00 00                   mov    edi,0x14
412a7fb9: bb cd cc cc cc                   mov    ebx,0xcccccccd
412a7fbe: 66 90                            xchg   ax,ax
412a7fc0: 89 e8                            mov    eax,ebp
412a7fc2: f7 e3                            mul    ebx
412a7fc4: c1 ea 03                         shr    edx,0x3
412a7fc7: 8d 04 12                         lea    eax,[edx+edx*1]
412a7fca: 8d 04 80                         lea    eax,[eax+eax*4]
412a7fcd: 89 e9                            mov    ecx,ebp
412a7fcf: 29 c1                            sub    ecx,eax
412a7fd1: 80 c9 30                         or     cl,0x30
412a7fd4: 88 4c 3c 07                      mov    BYTE PTR [esp+edi*1+0x7],cl
412a7fd8: 4f                               dec    edi
412a7fd9: 83 fd 09                         cmp    ebp,0x9
412a7fdc: 89 d5                            mov    ebp,edx
412a7fde: 77 e0                            ja     0x412a7fc0
412a7fe0: c6 44 3c 07 2d                   mov    BYTE PTR [esp+edi*1+0x7],0x2d
412a7fe5: 0f 57 c0                         xorps  xmm0,xmm0
412a7fe8: 0f 11 06                         movups XMMWORD PTR [esi],xmm0
412a7feb: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
412a7ff2: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
412a7ff9: 83 ff 15                         cmp    edi,0x15
412a7ffc: 75 0c                            jne    0x412a800a
412a7ffe: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
412a8005: e9 95 00 00 00                   jmp    0x412a809f
412a800a: 0f 8f 99 00 00 00                jg     0x412a80a9
412a8010: 8d 04 3c                         lea    eax,[esp+edi*1]
412a8013: 83 c0 07                         add    eax,0x7
412a8016: bb 15 00 00 00                   mov    ebx,0x15
412a801b: 29 fb                            sub    ebx,edi
412a801d: 83 fb 0f                         cmp    ebx,0xf
412a8020: 77 1b                            ja     0x412a803d
412a8022: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
412a8025: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
412a802c: 53                               push   ebx
412a802d: 50                               push   eax
412a802e: 56                               push   esi
412a802f: e8 6c 49 d6 00                   call   0x4200c9a0
412a8034: 83 c4 0c                         add    esp,0xc
412a8037: 01 f3                            add    ebx,esi
412a8039: 89 df                            mov    edi,ebx
412a803b: eb 5f                            jmp    0x412a809c
412a803d: 89 04 24                         mov    DWORD PTR [esp],eax
412a8040: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
412a8047: 89 d8                            mov    eax,ebx
412a8049: 83 c8 0f                         or     eax,0xf
412a804c: 83 f8 17                         cmp    eax,0x17
412a804f: bd 16 00 00 00                   mov    ebp,0x16
412a8054: 0f 43 e8                         cmovae ebp,eax
412a8057: 81 fd ff 0f 00 00                cmp    ebp,0xfff
412a805d: 72 17                            jb     0x412a8076
412a805f: 8d 45 24                         lea    eax,[ebp+0x24]
412a8062: 50                               push   eax
412a8063: e8 14 fb af 00                   call   0x41da7b7c
412a8068: 83 c4 04                         add    esp,0x4
412a806b: 8d 78 23                         lea    edi,[eax+0x23]
412a806e: 83 e7 e0                         and    edi,0xffffffe0
412a8071: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
412a8074: eb 0e                            jmp    0x412a8084
412a8076: 8d 45 01                         lea    eax,[ebp+0x1]
412a8079: 50                               push   eax
412a807a: e8 fd fa af 00                   call   0x41da7b7c
412a807f: 83 c4 04                         add    esp,0x4
412a8082: 89 c7                            mov    edi,eax
412a8084: 89 3e                            mov    DWORD PTR [esi],edi
412a8086: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
412a8089: 89 6e 14                         mov    DWORD PTR [esi+0x14],ebp
412a808c: 53                               push   ebx
412a808d: ff 74 24 04                      push   DWORD PTR [esp+0x4]
412a8091: 57                               push   edi
412a8092: e8 09 49 d6 00                   call   0x4200c9a0
412a8097: 83 c4 0c                         add    esp,0xc
412a809a: 01 df                            add    edi,ebx
412a809c: c6 07 00                         mov    BYTE PTR [edi],0x0
412a809f: 89 f0                            mov    eax,esi
412a80a1: 83 c4 1c                         add    esp,0x1c
412a80a4: 5e                               pop    esi
412a80a5: 5f                               pop    edi
412a80a6: 5b                               pop    ebx
412a80a7: 5d                               pop    ebp
412a80a8: c3                               ret
412a80a9: e8 a2 3e 02 00                   call   0x412cbf50
```

## joinException · 0x412aba50

```asm
412aba50: 55                               push   ebp
412aba51: 89 e5                            mov    ebp,esp
412aba53: 53                               push   ebx
412aba54: 57                               push   edi
412aba55: 56                               push   esi
412aba56: 83 ec 18                         sub    esp,0x18
412aba59: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
412aba5c: 8b 7d 10                         mov    edi,DWORD PTR [ebp+0x10]
412aba5f: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
412aba62: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
412aba69: c7 45 ec b0 ae 32 41             mov    DWORD PTR [ebp-0x14],0x4132aeb0
412aba70: 64 a1 00 00 00 00                mov    eax,fs:0x0
412aba76: 89 45 e8                         mov    DWORD PTR [ebp-0x18],eax
412aba79: 8d 45 e8                         lea    eax,[ebp-0x18]
412aba7c: 64 a3 00 00 00 00                mov    fs:0x0,eax
412aba82: 0f 57 c0                         xorps  xmm0,xmm0
412aba85: 0f 11 03                         movups XMMWORD PTR [ebx],xmm0
412aba88: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
412aba8f: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
412aba96: ff 75 0c                         push   DWORD PTR [ebp+0xc]
412aba99: e8 12 81 d8 00                   call   0x42033bb0
412aba9e: 83 c4 04                         add    esp,0x4
412abaa1: 89 c6                            mov    esi,eax
412abaa3: 03 77 10                         add    esi,DWORD PTR [edi+0x10]
412abaa6: 8b 45 18                         mov    eax,DWORD PTR [ebp+0x18]
412abaa9: 03 70 10                         add    esi,DWORD PTR [eax+0x10]
412abaac: ff 75 1c                         push   DWORD PTR [ebp+0x1c]
412abaaf: e8 fc 80 d8 00                   call   0x42033bb0
412abab4: 83 c4 04                         add    esp,0x4
412abab7: 01 f0                            add    eax,esi
412abab9: 40                               inc    eax
412ababa: bf 0f 00 00 00                   mov    edi,0xf
412ababf: 83 f8 10                         cmp    eax,0x10
412abac2: 72 29                            jb     0x412abaed
412abac4: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abacb: 83 ec 08                         sub    esp,0x8
412abace: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
412abad2: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412abad6: 89 04 24                         mov    DWORD PTR [esp],eax
412abad9: 89 d9                            mov    ecx,ebx
412abadb: e8 80 e5 06 00                   call   0x4131a060
412abae0: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
412abae3: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
412abaea: 8b 7b 14                         mov    edi,DWORD PTR [ebx+0x14]
412abaed: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412abaf0: 50                               push   eax
412abaf1: e8 ba 80 d8 00                   call   0x42033bb0
412abaf6: 83 c4 04                         add    esp,0x4
412abaf9: 89 c6                            mov    esi,eax
412abafb: 39 c7                            cmp    edi,eax
412abafd: 73 29                            jae    0x412abb28
412abaff: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abb06: 83 ec 10                         sub    esp,0x10
412abb09: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
412abb0d: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
412abb11: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
412abb15: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412abb18: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412abb1c: 89 34 24                         mov    DWORD PTR [esp],esi
412abb1f: 89 d9                            mov    ecx,ebx
412abb21: e8 da 99 00 00                   call   0x412b5500
412abb26: eb 1e                            jmp    0x412abb46
412abb28: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
412abb2b: 83 ff 10                         cmp    edi,0x10
412abb2e: 72 05                            jb     0x412abb35
412abb30: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412abb33: 8b 18                            mov    ebx,DWORD PTR [eax]
412abb35: 56                               push   esi
412abb36: ff 75 0c                         push   DWORD PTR [ebp+0xc]
412abb39: 53                               push   ebx
412abb3a: e8 61 0e d6 00                   call   0x4200c9a0
412abb3f: 83 c4 0c                         add    esp,0xc
412abb42: c6 04 33 00                      mov    BYTE PTR [ebx+esi*1],0x0
412abb46: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
412abb49: 8b 7d 10                         mov    edi,DWORD PTR [ebp+0x10]
412abb4c: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
412abb4f: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
412abb53: 72 02                            jb     0x412abb57
412abb55: 8b 3f                            mov    edi,DWORD PTR [edi]
412abb57: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
412abb5a: 8b 53 14                         mov    edx,DWORD PTR [ebx+0x14]
412abb5d: 89 d6                            mov    esi,edx
412abb5f: 29 ce                            sub    esi,ecx
412abb61: 39 c6                            cmp    esi,eax
412abb63: 73 26                            jae    0x412abb8b
412abb65: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abb6c: 83 ec 10                         sub    esp,0x10
412abb6f: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
412abb73: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412abb77: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412abb7b: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
412abb7f: 89 04 24                         mov    DWORD PTR [esp],eax
412abb82: 89 d9                            mov    ecx,ebx
412abb84: e8 77 99 00 00                   call   0x412b5500
412abb89: eb 2c                            jmp    0x412abbb7
412abb8b: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
412abb8e: 8d 34 01                         lea    esi,[ecx+eax*1]
412abb91: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
412abb94: 89 df                            mov    edi,ebx
412abb96: 83 fa 10                         cmp    edx,0x10
412abb99: 72 02                            jb     0x412abb9d
412abb9b: 8b 3b                            mov    edi,DWORD PTR [ebx]
412abb9d: 01 f9                            add    ecx,edi
412abb9f: 50                               push   eax
412abba0: ff 75 dc                         push   DWORD PTR [ebp-0x24]
412abba3: 51                               push   ecx
412abba4: e8 f7 0d d6 00                   call   0x4200c9a0
412abba9: 83 c4 0c                         add    esp,0xc
412abbac: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
412abbb0: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abbb7: ff 75 1c                         push   DWORD PTR [ebp+0x1c]
412abbba: ff 75 18                         push   DWORD PTR [ebp+0x18]
412abbbd: ff 75 14                         push   DWORD PTR [ebp+0x14]
412abbc0: ff 75 08                         push   DWORD PTR [ebp+0x8]
412abbc3: e8 48 30 01 00                   call   0x412bec10
412abbc8: 83 c4 10                         add    esp,0x10
412abbcb: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
412abbce: 64 a3 00 00 00 00                mov    fs:0x0,eax
412abbd4: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412abbd7: 83 c4 18                         add    esp,0x18
412abbda: 5e                               pop    esi
412abbdb: 5f                               pop    edi
412abbdc: 5b                               pop    ebx
412abbdd: 5d                               pop    ebp
412abbde: c3                               ret
412abbdf: 90                               nop
412abbe0: 55                               push   ebp
412abbe1: 83 ec 10                         sub    esp,0x10
412abbe4: 83 c5 0c                         add    ebp,0xc
412abbe7: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
412abbea: e8 01 2a 02 00                   call   0x412ce5f0
412abbef: 83 c4 10                         add    esp,0x10
412abbf2: 5d                               pop    ebp
412abbf3: c3                               ret
```

## joinToken · 0x412abcd0

```asm
412abcd0: 55                               push   ebp
412abcd1: 89 e5                            mov    ebp,esp
412abcd3: 53                               push   ebx
412abcd4: 57                               push   edi
412abcd5: 56                               push   esi
412abcd6: 83 ec 28                         sub    esp,0x28
412abcd9: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
412abcdc: 8b 7d 10                         mov    edi,DWORD PTR [ebp+0x10]
412abcdf: 8b 55 0c                         mov    edx,DWORD PTR [ebp+0xc]
412abce2: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
412abce5: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
412abcec: 8d 45 e8                         lea    eax,[ebp-0x18]
412abcef: c7 45 ec d0 b5 32 41             mov    DWORD PTR [ebp-0x14],0x4132b5d0
412abcf6: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
412abcfd: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
412abd00: 64 a3 00 00 00 00                mov    fs:0x0,eax
412abd06: 0f 57 c0                         xorps  xmm0,xmm0
412abd09: 0f 11 03                         movups XMMWORD PTR [ebx],xmm0
412abd0c: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
412abd13: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
412abd1a: 89 14 24                         mov    DWORD PTR [esp],edx
412abd1d: e8 8e 7e d8 00                   call   0x42033bb0
412abd22: 89 c6                            mov    esi,eax
412abd24: 8b 07                            mov    eax,DWORD PTR [edi]
412abd26: 89 04 24                         mov    DWORD PTR [esp],eax
412abd29: e8 82 7e d8 00                   call   0x42033bb0
412abd2e: 01 f0                            add    eax,esi
412abd30: bf 0f 00 00 00                   mov    edi,0xf
412abd35: 83 f8 10                         cmp    eax,0x10
412abd38: 72 29                            jb     0x412abd63
412abd3a: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abd41: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
412abd45: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412abd49: 89 04 24                         mov    DWORD PTR [esp],eax
412abd4c: 89 d9                            mov    ecx,ebx
412abd4e: e8 0d e3 06 00                   call   0x4131a060
412abd53: 83 ec 08                         sub    esp,0x8
412abd56: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
412abd59: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
412abd60: 8b 7b 14                         mov    edi,DWORD PTR [ebx+0x14]
412abd63: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412abd66: 89 04 24                         mov    DWORD PTR [esp],eax
412abd69: e8 42 7e d8 00                   call   0x42033bb0
412abd6e: 89 c6                            mov    esi,eax
412abd70: 39 c7                            cmp    edi,eax
412abd72: 73 29                            jae    0x412abd9d
412abd74: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abd7b: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
412abd7f: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
412abd83: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
412abd87: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412abd8a: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412abd8e: 89 34 24                         mov    DWORD PTR [esp],esi
412abd91: 89 d9                            mov    ecx,ebx
412abd93: e8 68 97 00 00                   call   0x412b5500
412abd98: 83 ec 10                         sub    esp,0x10
412abd9b: eb 24                            jmp    0x412abdc1
412abd9d: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
412abda0: 83 ff 10                         cmp    edi,0x10
412abda3: 72 05                            jb     0x412abdaa
412abda5: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412abda8: 8b 18                            mov    ebx,DWORD PTR [eax]
412abdaa: 89 74 24 08                      mov    DWORD PTR [esp+0x8],esi
412abdae: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412abdb1: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
412abdb5: 89 1c 24                         mov    DWORD PTR [esp],ebx
412abdb8: e8 e3 0b d6 00                   call   0x4200c9a0
412abdbd: c6 04 33 00                      mov    BYTE PTR [ebx+esi*1],0x0
412abdc1: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
412abdc4: 8b 18                            mov    ebx,DWORD PTR [eax]
412abdc6: 89 1c 24                         mov    DWORD PTR [esp],ebx
412abdc9: e8 e2 7d d8 00                   call   0x42033bb0
412abdce: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
412abdd1: 8b 71 10                         mov    esi,DWORD PTR [ecx+0x10]
412abdd4: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
412abdd7: 89 d7                            mov    edi,edx
412abdd9: 29 f7                            sub    edi,esi
412abddb: 39 c7                            cmp    edi,eax
412abddd: 73 24                            jae    0x412abe03
412abddf: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412abde6: 0f b6 55 e0                      movzx  edx,BYTE PTR [ebp-0x20]
412abdea: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
412abdee: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412abdf2: 89 5c 24 08                      mov    DWORD PTR [esp+0x8],ebx
412abdf6: 89 04 24                         mov    DWORD PTR [esp],eax
412abdf9: e8 02 97 00 00                   call   0x412b5500
412abdfe: 83 ec 10                         sub    esp,0x10
412abe01: eb 2c                            jmp    0x412abe2f
412abe03: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
412abe06: 89 c7                            mov    edi,eax
412abe08: 01 f7                            add    edi,esi
412abe0a: 89 79 10                         mov    DWORD PTR [ecx+0x10],edi
412abe0d: 89 cb                            mov    ebx,ecx
412abe0f: 83 fa 10                         cmp    edx,0x10
412abe12: 72 02                            jb     0x412abe16
412abe14: 8b 19                            mov    ebx,DWORD PTR [ecx]
412abe16: 01 de                            add    esi,ebx
412abe18: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412abe1c: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
412abe1f: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
412abe23: 89 34 24                         mov    DWORD PTR [esp],esi
412abe26: e8 75 0b d6 00                   call   0x4200c9a0
412abe2b: c6 04 3b 00                      mov    BYTE PTR [ebx+edi*1],0x0
412abe2f: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
412abe32: 64 a3 00 00 00 00                mov    fs:0x0,eax
412abe38: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412abe3b: 83 c4 28                         add    esp,0x28
412abe3e: 5e                               pop    esi
412abe3f: 5f                               pop    edi
412abe40: 5b                               pop    ebx
412abe41: 5d                               pop    ebp
412abe42: c3                               ret
412abe43: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
412abe50: 55                               push   ebp
412abe51: 83 ec 10                         sub    esp,0x10
412abe54: 83 c5 0c                         add    ebp,0xc
412abe57: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
412abe5a: e8 91 27 02 00                   call   0x412ce5f0
412abe5f: 83 c4 10                         add    esp,0x10
412abe62: 5d                               pop    ebp
412abe63: c3                               ret
```

## growText · 0x412b5500

```asm
412b5500: 55                               push   ebp
412b5501: 53                               push   ebx
412b5502: 57                               push   edi
412b5503: 56                               push   esi
412b5504: 83 ec 08                         sub    esp,0x8
412b5507: 8b 6c 24 1c                      mov    ebp,DWORD PTR [esp+0x1c]
412b550b: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
412b550e: 89 d8                            mov    eax,ebx
412b5510: 35 ff ff ff 7f                   xor    eax,0x7fffffff
412b5515: 39 e8                            cmp    eax,ebp
412b5517: 0f 82 24 01 00 00                jb     0x412b5641
412b551d: 01 dd                            add    ebp,ebx
412b551f: 8b 79 14                         mov    edi,DWORD PTR [ecx+0x14]
412b5522: be ff ff ff 7f                   mov    esi,0x7fffffff
412b5527: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
412b552b: 78 35                            js     0x412b5562
412b552d: 89 f8                            mov    eax,edi
412b552f: d1 e8                            shr    eax,1
412b5531: 89 c2                            mov    edx,eax
412b5533: 81 f2 ff ff ff 7f                xor    edx,0x7fffffff
412b5539: 39 fa                            cmp    edx,edi
412b553b: 72 25                            jb     0x412b5562
412b553d: 89 ea                            mov    edx,ebp
412b553f: 83 ca 0f                         or     edx,0xf
412b5542: 01 f8                            add    eax,edi
412b5544: 39 c2                            cmp    edx,eax
412b5546: 89 c6                            mov    esi,eax
412b5548: 0f 47 f2                         cmova  esi,edx
412b554b: 8d 46 01                         lea    eax,[esi+0x1]
412b554e: 3d 00 10 00 00                   cmp    eax,0x1000
412b5553: 0f 82 c4 00 00 00                jb     0x412b561d
412b5559: 83 f8 dd                         cmp    eax,0xffffffdd
412b555c: 0f 83 e9 00 00 00                jae    0x412b564b
412b5562: 8d 46 24                         lea    eax,[esi+0x24]
412b5565: 50                               push   eax
412b5566: 89 cf                            mov    edi,ecx
412b5568: e8 0f 26 af 00                   call   0x41da7b7c
412b556d: 89 f9                            mov    ecx,edi
412b556f: 83 c4 04                         add    esp,0x4
412b5572: 8d 78 23                         lea    edi,[eax+0x23]
412b5575: 83 e7 e0                         and    edi,0xffffffe0
412b5578: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
412b557b: 89 69 10                         mov    DWORD PTR [ecx+0x10],ebp
412b557e: 89 71 14                         mov    DWORD PTR [ecx+0x14],esi
412b5581: 8b 6c 24 04                      mov    ebp,DWORD PTR [esp+0x4]
412b5585: 83 fd 10                         cmp    ebp,0x10
412b5588: 72 5d                            jb     0x412b55e7
412b558a: 89 0c 24                         mov    DWORD PTR [esp],ecx
412b558d: 8b 31                            mov    esi,DWORD PTR [ecx]
412b558f: 53                               push   ebx
412b5590: 56                               push   esi
412b5591: 57                               push   edi
412b5592: e8 09 74 d5 00                   call   0x4200c9a0
412b5597: 83 c4 0c                         add    esp,0xc
412b559a: 8d 04 1f                         lea    eax,[edi+ebx*1]
412b559d: 8b 4c 24 28                      mov    ecx,DWORD PTR [esp+0x28]
412b55a1: 51                               push   ecx
412b55a2: ff 74 24 28                      push   DWORD PTR [esp+0x28]
412b55a6: 50                               push   eax
412b55a7: e8 f4 73 d5 00                   call   0x4200c9a0
412b55ac: 83 c4 0c                         add    esp,0xc
412b55af: 03 5c 24 28                      add    ebx,DWORD PTR [esp+0x28]
412b55b3: c6 04 1f 00                      mov    BYTE PTR [edi+ebx*1],0x0
412b55b7: 8d 4d 01                         lea    ecx,[ebp+0x1]
412b55ba: 81 f9 00 10 00 00                cmp    ecx,0x1000
412b55c0: 72 16                            jb     0x412b55d8
412b55c2: 8b 46 fc                         mov    eax,DWORD PTR [esi-0x4]
412b55c5: 83 c6 fc                         add    esi,0xfffffffc
412b55c8: 29 c6                            sub    esi,eax
412b55ca: 83 fe 20                         cmp    esi,0x20
412b55cd: 73 77                            jae    0x412b5646
412b55cf: 89 ea                            mov    edx,ebp
412b55d1: 89 e9                            mov    ecx,ebp
412b55d3: 83 c1 24                         add    ecx,0x24
412b55d6: 89 c6                            mov    esi,eax
412b55d8: 51                               push   ecx
412b55d9: 56                               push   esi
412b55da: e8 06 26 af 00                   call   0x41da7be5
412b55df: 83 c4 08                         add    esp,0x8
412b55e2: 8b 34 24                         mov    esi,DWORD PTR [esp]
412b55e5: eb 28                            jmp    0x412b560f
412b55e7: 53                               push   ebx
412b55e8: 51                               push   ecx
412b55e9: 57                               push   edi
412b55ea: 89 ce                            mov    esi,ecx
412b55ec: e8 af 73 d5 00                   call   0x4200c9a0
412b55f1: 83 c4 0c                         add    esp,0xc
412b55f4: 8d 04 1f                         lea    eax,[edi+ebx*1]
412b55f7: 8b 6c 24 28                      mov    ebp,DWORD PTR [esp+0x28]
412b55fb: 55                               push   ebp
412b55fc: ff 74 24 28                      push   DWORD PTR [esp+0x28]
412b5600: 50                               push   eax
412b5601: e8 9a 73 d5 00                   call   0x4200c9a0
412b5606: 83 c4 0c                         add    esp,0xc
412b5609: 01 eb                            add    ebx,ebp
412b560b: c6 04 1f 00                      mov    BYTE PTR [edi+ebx*1],0x0
412b560f: 89 3e                            mov    DWORD PTR [esi],edi
412b5611: 89 f0                            mov    eax,esi
412b5613: 83 c4 08                         add    esp,0x8
412b5616: 5e                               pop    esi
412b5617: 5f                               pop    edi
412b5618: 5b                               pop    ebx
412b5619: 5d                               pop    ebp
412b561a: c2 10 00                         ret    0x10
412b561d: 85 c0                            test   eax,eax
412b561f: 74 14                            je     0x412b5635
412b5621: 50                               push   eax
412b5622: 89 cf                            mov    edi,ecx
412b5624: e8 53 25 af 00                   call   0x41da7b7c
412b5629: 89 f9                            mov    ecx,edi
412b562b: 83 c4 04                         add    esp,0x4
412b562e: 89 c7                            mov    edi,eax
412b5630: e9 46 ff ff ff                   jmp    0x412b557b
412b5635: 31 ff                            xor    edi,edi
412b5637: be ff ff ff ff                   mov    esi,0xffffffff
412b563c: e9 3a ff ff ff                   jmp    0x412b557b
412b5641: e8 0a 69 01 00                   call   0x412cbf50
412b5646: e8 a4 36 d7 00                   call   0x42028cef
412b564b: e8 70 ce fe ff                   call   0x412a24c0
```

## unsignedDecimal · 0x412bc730

```asm
412bc730: 55                               push   ebp
412bc731: 53                               push   ebx
412bc732: 57                               push   edi
412bc733: 56                               push   esi
412bc734: 83 ec 1c                         sub    esp,0x1c
412bc737: 8b 6c 24 30                      mov    ebp,DWORD PTR [esp+0x30]
412bc73b: 8b 7c 24 34                      mov    edi,DWORD PTR [esp+0x34]
412bc73f: 31 db                            xor    ebx,ebx
412bc741: be cd cc cc cc                   mov    esi,0xcccccccd
412bc746: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
412bc750: 89 f8                            mov    eax,edi
412bc752: f7 e6                            mul    esi
412bc754: c1 ea 03                         shr    edx,0x3
412bc757: 8d 04 12                         lea    eax,[edx+edx*1]
412bc75a: 8d 04 80                         lea    eax,[eax+eax*4]
412bc75d: 89 f9                            mov    ecx,edi
412bc75f: 29 c1                            sub    ecx,eax
412bc761: 80 c9 30                         or     cl,0x30
412bc764: 88 4c 1c 1b                      mov    BYTE PTR [esp+ebx*1+0x1b],cl
412bc768: 4b                               dec    ebx
412bc769: 83 ff 09                         cmp    edi,0x9
412bc76c: 89 d7                            mov    edi,edx
412bc76e: 77 e0                            ja     0x412bc750
412bc770: 0f 57 c0                         xorps  xmm0,xmm0
412bc773: 0f 11 45 00                      movups XMMWORD PTR [ebp+0x0],xmm0
412bc777: c7 45 14 00 00 00 00             mov    DWORD PTR [ebp+0x14],0x0
412bc77e: c7 45 10 00 00 00 00             mov    DWORD PTR [ebp+0x10],0x0
412bc785: 85 db                            test   ebx,ebx
412bc787: 74 3a                            je     0x412bc7c3
412bc789: 8d 43 16                         lea    eax,[ebx+0x16]
412bc78c: 83 f8 17                         cmp    eax,0x17
412bc78f: 0f 8d ad 00 00 00                jge    0x412bc842
412bc795: 8d 0c 1c                         lea    ecx,[esp+ebx*1]
412bc798: 83 c1 1c                         add    ecx,0x1c
412bc79b: 89 dd                            mov    ebp,ebx
412bc79d: f7 dd                            neg    ebp
412bc79f: 83 fd 0f                         cmp    ebp,0xf
412bc7a2: 77 28                            ja     0x412bc7cc
412bc7a4: 8b 44 24 30                      mov    eax,DWORD PTR [esp+0x30]
412bc7a8: 89 68 10                         mov    DWORD PTR [eax+0x10],ebp
412bc7ab: c7 40 14 0f 00 00 00             mov    DWORD PTR [eax+0x14],0xf
412bc7b2: 55                               push   ebp
412bc7b3: 89 c5                            mov    ebp,eax
412bc7b5: 51                               push   ecx
412bc7b6: 50                               push   eax
412bc7b7: e8 e4 01 d5 00                   call   0x4200c9a0
412bc7bc: 83 c4 0c                         add    esp,0xc
412bc7bf: 89 ef                            mov    edi,ebp
412bc7c1: eb 70                            jmp    0x412bc833
412bc7c3: c7 45 14 0f 00 00 00             mov    DWORD PTR [ebp+0x14],0xf
412bc7ca: eb 6c                            jmp    0x412bc838
412bc7cc: 89 0c 24                         mov    DWORD PTR [esp],ecx
412bc7cf: 8b 44 24 30                      mov    eax,DWORD PTR [esp+0x30]
412bc7d3: c7 40 14 0f 00 00 00             mov    DWORD PTR [eax+0x14],0xf
412bc7da: 89 e8                            mov    eax,ebp
412bc7dc: 83 c8 0f                         or     eax,0xf
412bc7df: 83 f8 17                         cmp    eax,0x17
412bc7e2: be 16 00 00 00                   mov    esi,0x16
412bc7e7: 0f 43 f0                         cmovae esi,eax
412bc7ea: 81 fe ff 0f 00 00                cmp    esi,0xfff
412bc7f0: 72 17                            jb     0x412bc809
412bc7f2: 8d 46 24                         lea    eax,[esi+0x24]
412bc7f5: 50                               push   eax
412bc7f6: e8 81 b3 ae 00                   call   0x41da7b7c
412bc7fb: 83 c4 04                         add    esp,0x4
412bc7fe: 8d 78 23                         lea    edi,[eax+0x23]
412bc801: 83 e7 e0                         and    edi,0xffffffe0
412bc804: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
412bc807: eb 0e                            jmp    0x412bc817
412bc809: 8d 46 01                         lea    eax,[esi+0x1]
412bc80c: 50                               push   eax
412bc80d: e8 6a b3 ae 00                   call   0x41da7b7c
412bc812: 83 c4 04                         add    esp,0x4
412bc815: 89 c7                            mov    edi,eax
412bc817: 8b 44 24 30                      mov    eax,DWORD PTR [esp+0x30]
412bc81b: 89 38                            mov    DWORD PTR [eax],edi
412bc81d: 89 68 10                         mov    DWORD PTR [eax+0x10],ebp
412bc820: 89 70 14                         mov    DWORD PTR [eax+0x14],esi
412bc823: 55                               push   ebp
412bc824: 89 c5                            mov    ebp,eax
412bc826: ff 74 24 04                      push   DWORD PTR [esp+0x4]
412bc82a: 57                               push   edi
412bc82b: e8 70 01 d5 00                   call   0x4200c9a0
412bc830: 83 c4 0c                         add    esp,0xc
412bc833: 29 df                            sub    edi,ebx
412bc835: c6 07 00                         mov    BYTE PTR [edi],0x0
412bc838: 89 e8                            mov    eax,ebp
412bc83a: 83 c4 1c                         add    esp,0x1c
412bc83d: 5e                               pop    esi
412bc83e: 5f                               pop    edi
412bc83f: 5b                               pop    ebx
412bc840: 5d                               pop    ebp
412bc841: c3                               ret
412bc842: e8 09 f7 00 00                   call   0x412cbf50
```

## appendCode · 0x412bec10

```asm
412bec10: 55                               push   ebp
412bec11: 53                               push   ebx
412bec12: 57                               push   edi
412bec13: 56                               push   esi
412bec14: 83 ec 20                         sub    esp,0x20
412bec17: 8b 5c 24 3c                      mov    ebx,DWORD PTR [esp+0x3c]
412bec1b: 8b 74 24 34                      mov    esi,DWORD PTR [esp+0x34]
412bec1f: 8b 44 24 38                      mov    eax,DWORD PTR [esp+0x38]
412bec23: 8b 0d 00 27 26 42                mov    ecx,DWORD PTR ds:0x42262700
412bec29: 31 e1                            xor    ecx,esp
412bec2b: 89 4c 24 1c                      mov    DWORD PTR [esp+0x1c],ecx
412bec2f: 0f b6 00                         movzx  eax,BYTE PTR [eax]
412bec32: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
412bec35: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
412bec38: 39 d1                            cmp    ecx,edx
412bec3a: 73 19                            jae    0x412bec55
412bec3c: 8d 79 01                         lea    edi,[ecx+0x1]
412bec3f: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
412bec42: 89 f7                            mov    edi,esi
412bec44: 83 fa 10                         cmp    edx,0x10
412bec47: 72 02                            jb     0x412bec4b
412bec49: 8b 3e                            mov    edi,DWORD PTR [esi]
412bec4b: 88 04 0f                         mov    BYTE PTR [edi+ecx*1],al
412bec4e: c6 44 0f 01 00                   mov    BYTE PTR [edi+ecx*1+0x1],0x0
412bec53: eb 21                            jmp    0x412bec76
412bec55: 0f b6 4c 24 10                   movzx  ecx,BYTE PTR [esp+0x10]
412bec5a: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412bec5e: 0f be c0                         movsx  eax,al
412bec61: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412bec65: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
412bec6c: 89 f1                            mov    ecx,esi
412bec6e: e8 fd 38 05 00                   call   0x41312570
412bec73: 83 ec 0c                         sub    esp,0xc
412bec76: 8b 43 10                         mov    eax,DWORD PTR [ebx+0x10]
412bec79: 83 7b 14 10                      cmp    DWORD PTR [ebx+0x14],0x10
412bec7d: 72 02                            jb     0x412bec81
412bec7f: 8b 1b                            mov    ebx,DWORD PTR [ebx]
412bec81: 8b 6c 24 40                      mov    ebp,DWORD PTR [esp+0x40]
412bec85: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
412bec88: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
412bec8b: 89 d7                            mov    edi,edx
412bec8d: 29 cf                            sub    edi,ecx
412bec8f: 39 c7                            cmp    edi,eax
412bec91: 73 20                            jae    0x412becb3
412bec93: 0f b6 4c 24 14                   movzx  ecx,BYTE PTR [esp+0x14]
412bec98: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412bec9c: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412beca0: 89 5c 24 08                      mov    DWORD PTR [esp+0x8],ebx
412beca4: 89 04 24                         mov    DWORD PTR [esp],eax
412beca7: 89 f1                            mov    ecx,esi
412beca9: e8 52 68 ff ff                   call   0x412b5500
412becae: 83 ec 10                         sub    esp,0x10
412becb1: eb 29                            jmp    0x412becdc
412becb3: 8d 2c 01                         lea    ebp,[ecx+eax*1]
412becb6: 89 6e 10                         mov    DWORD PTR [esi+0x10],ebp
412becb9: 89 f7                            mov    edi,esi
412becbb: 83 fa 10                         cmp    edx,0x10
412becbe: 72 02                            jb     0x412becc2
412becc0: 8b 3e                            mov    edi,DWORD PTR [esi]
412becc2: 01 f9                            add    ecx,edi
412becc4: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412becc8: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
412beccc: 89 0c 24                         mov    DWORD PTR [esp],ecx
412beccf: e8 cc dc d4 00                   call   0x4200c9a0
412becd4: c6 04 2f 00                      mov    BYTE PTR [edi+ebp*1],0x0
412becd8: 8b 6c 24 40                      mov    ebp,DWORD PTR [esp+0x40]
412becdc: 89 2c 24                         mov    DWORD PTR [esp],ebp
412becdf: e8 cc 4e d7 00                   call   0x42033bb0
412bece4: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
412bece7: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
412becea: 89 d7                            mov    edi,edx
412becec: 29 cf                            sub    edi,ecx
412becee: 39 c7                            cmp    edi,eax
412becf0: 73 20                            jae    0x412bed12
412becf2: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
412becf7: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412becfb: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412becff: 89 6c 24 08                      mov    DWORD PTR [esp+0x8],ebp
412bed03: 89 04 24                         mov    DWORD PTR [esp],eax
412bed06: 89 f1                            mov    ecx,esi
412bed08: e8 f3 67 ff ff                   call   0x412b5500
412bed0d: 83 ec 10                         sub    esp,0x10
412bed10: eb 24                            jmp    0x412bed36
412bed12: 89 c3                            mov    ebx,eax
412bed14: 01 cb                            add    ebx,ecx
412bed16: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
412bed19: 83 fa 10                         cmp    edx,0x10
412bed1c: 72 02                            jb     0x412bed20
412bed1e: 8b 36                            mov    esi,DWORD PTR [esi]
412bed20: 01 f1                            add    ecx,esi
412bed22: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412bed26: 89 6c 24 04                      mov    DWORD PTR [esp+0x4],ebp
412bed2a: 89 0c 24                         mov    DWORD PTR [esp],ecx
412bed2d: e8 6e dc d4 00                   call   0x4200c9a0
412bed32: c6 04 1e 00                      mov    BYTE PTR [esi+ebx*1],0x0
412bed36: 8b 4c 24 1c                      mov    ecx,DWORD PTR [esp+0x1c]
412bed3a: 31 e1                            xor    ecx,esp
412bed3c: e8 1b 8f ae 00                   call   0x41da7c5c
412bed41: 83 c4 20                         add    esp,0x20
412bed44: 5e                               pop    esi
412bed45: 5f                               pop    edi
412bed46: 5b                               pop    ebx
412bed47: 5d                               pop    ebp
412bed48: c3                               ret
```

## rangeError · 0x412c58d0

```asm
412c58d0: 55                               push   ebp
412c58d1: 89 e5                            mov    ebp,esp
412c58d3: 53                               push   ebx
412c58d4: 57                               push   edi
412c58d5: 56                               push   esi
412c58d6: 83 ec 74                         sub    esp,0x74
412c58d9: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
412c58dc: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
412c58e3: 8d 45 e8                         lea    eax,[ebp-0x18]
412c58e6: c7 45 ec 10 c5 32 41             mov    DWORD PTR [ebp-0x14],0x4132c510
412c58ed: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
412c58f4: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
412c58f7: 64 a3 00 00 00 00                mov    fs:0x0,eax
412c58fd: 0f 57 c0                         xorps  xmm0,xmm0
412c5900: 0f 11 45 b0                      movups XMMWORD PTR [ebp-0x50],xmm0
412c5904: c7 45 c0 00 00 00 00             mov    DWORD PTR [ebp-0x40],0x0
412c590b: c7 45 c4 0f 00 00 00             mov    DWORD PTR [ebp-0x3c],0xf
412c5912: c7 45 90 0c 00 00 00             mov    DWORD PTR [ebp-0x70],0xc
412c5919: c7 45 94 0f 00 00 00             mov    DWORD PTR [ebp-0x6c],0xf
412c5920: 0f 28 05 50 a9 05 42             movaps xmm0,XMMWORD PTR ds:0x4205a950
412c5927: 0f 11 45 80                      movups XMMWORD PTR [ebp-0x80],xmm0
412c592b: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412c5932: 8d 45 80                         lea    eax,[ebp-0x80]
412c5935: 8d 4d 98                         lea    ecx,[ebp-0x68]
412c5938: ff 75 0c                         push   DWORD PTR [ebp+0xc]
412c593b: 50                               push   eax
412c593c: 51                               push   ecx
412c593d: e8 0e 9d 03 00                   call   0x412ff650
412c5942: 83 c4 0c                         add    esp,0xc
412c5945: 8b 55 10                         mov    edx,DWORD PTR [ebp+0x10]
412c5948: 0f 57 c0                         xorps  xmm0,xmm0
412c594b: 0f 11 45 c8                      movups XMMWORD PTR [ebp-0x38],xmm0
412c594f: c7 45 d8 00 00 00 00             mov    DWORD PTR [ebp-0x28],0x0
412c5956: c7 45 dc 0f 00 00 00             mov    DWORD PTR [ebp-0x24],0xf
412c595d: 8b 45 a8                         mov    eax,DWORD PTR [ebp-0x58]
412c5960: 03 42 10                         add    eax,DWORD PTR [edx+0x10]
412c5963: 83 f8 10                         cmp    eax,0x10
412c5966: 72 27                            jb     0x412c598f
412c5968: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
412c596f: 83 ec 08                         sub    esp,0x8
412c5972: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
412c5976: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412c597a: 89 04 24                         mov    DWORD PTR [esp],eax
412c597d: 8d 4d c8                         lea    ecx,[ebp-0x38]
412c5980: e8 db 46 05 00                   call   0x4131a060
412c5985: c7 45 d8 00 00 00 00             mov    DWORD PTR [ebp-0x28],0x0
412c598c: 8b 55 10                         mov    edx,DWORD PTR [ebp+0x10]
412c598f: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
412c5996: 8d 45 b0                         lea    eax,[ebp-0x50]
412c5999: 8d 4d c8                         lea    ecx,[ebp-0x38]
412c599c: 52                               push   edx
412c599d: 50                               push   eax
412c599e: 8d 45 98                         lea    eax,[ebp-0x68]
412c59a1: 50                               push   eax
412c59a2: 51                               push   ecx
412c59a3: e8 e8 a7 00 00                   call   0x412d0190
412c59a8: 83 c4 10                         add    esp,0x10
412c59ab: 8b 45 ac                         mov    eax,DWORD PTR [ebp-0x54]
412c59ae: 83 f8 10                         cmp    eax,0x10
412c59b1: 72 30                            jb     0x412c59e3
412c59b3: 8b 4d 98                         mov    ecx,DWORD PTR [ebp-0x68]
412c59b6: 8d 70 01                         lea    esi,[eax+0x1]
412c59b9: 81 fe 00 10 00 00                cmp    esi,0x1000
412c59bf: 72 18                            jb     0x412c59d9
412c59c1: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412c59c4: 83 c1 fc                         add    ecx,0xfffffffc
412c59c7: 29 d1                            sub    ecx,edx
412c59c9: 83 f9 20                         cmp    ecx,0x20
412c59cc: 0f 83 3c 01 00 00                jae    0x412c5b0e
412c59d2: 83 c0 24                         add    eax,0x24
412c59d5: 89 c6                            mov    esi,eax
412c59d7: 89 d1                            mov    ecx,edx
412c59d9: 56                               push   esi
412c59da: 51                               push   ecx
412c59db: e8 05 22 ae 00                   call   0x41da7be5
412c59e0: 83 c4 08                         add    esp,0x8
412c59e3: c7 45 a8 00 00 00 00             mov    DWORD PTR [ebp-0x58],0x0
412c59ea: c7 45 ac 0f 00 00 00             mov    DWORD PTR [ebp-0x54],0xf
412c59f1: c6 45 98 00                      mov    BYTE PTR [ebp-0x68],0x0
412c59f5: 8b 45 94                         mov    eax,DWORD PTR [ebp-0x6c]
412c59f8: 83 f8 10                         cmp    eax,0x10
412c59fb: 72 30                            jb     0x412c5a2d
412c59fd: 8b 4d 80                         mov    ecx,DWORD PTR [ebp-0x80]
412c5a00: 8d 70 01                         lea    esi,[eax+0x1]
412c5a03: 81 fe 00 10 00 00                cmp    esi,0x1000
412c5a09: 72 18                            jb     0x412c5a23
412c5a0b: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412c5a0e: 83 c1 fc                         add    ecx,0xfffffffc
412c5a11: 29 d1                            sub    ecx,edx
412c5a13: 83 f9 20                         cmp    ecx,0x20
412c5a16: 0f 83 f2 00 00 00                jae    0x412c5b0e
412c5a1c: 83 c0 24                         add    eax,0x24
412c5a1f: 89 c6                            mov    esi,eax
412c5a21: 89 d1                            mov    ecx,edx
412c5a23: 56                               push   esi
412c5a24: 51                               push   ecx
412c5a25: e8 bb 21 ae 00                   call   0x41da7be5
412c5a2a: 83 c4 08                         add    esp,0x8
412c5a2d: 8b 45 c4                         mov    eax,DWORD PTR [ebp-0x3c]
412c5a30: 83 f8 10                         cmp    eax,0x10
412c5a33: 72 30                            jb     0x412c5a65
412c5a35: 8b 4d b0                         mov    ecx,DWORD PTR [ebp-0x50]
412c5a38: 8d 70 01                         lea    esi,[eax+0x1]
412c5a3b: 81 fe 00 10 00 00                cmp    esi,0x1000
412c5a41: 72 18                            jb     0x412c5a5b
412c5a43: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412c5a46: 83 c1 fc                         add    ecx,0xfffffffc
412c5a49: 29 d1                            sub    ecx,edx
412c5a4b: 83 f9 20                         cmp    ecx,0x20
412c5a4e: 0f 83 ba 00 00 00                jae    0x412c5b0e
412c5a54: 83 c0 24                         add    eax,0x24
412c5a57: 89 c6                            mov    esi,eax
412c5a59: 89 d1                            mov    ecx,edx
412c5a5b: 56                               push   esi
412c5a5c: 51                               push   ecx
412c5a5d: e8 83 21 ae 00                   call   0x41da7be5
412c5a62: 83 c4 08                         add    esp,0x8
412c5a65: 8b 75 08                         mov    esi,DWORD PTR [ebp+0x8]
412c5a68: 83 7d dc 10                      cmp    DWORD PTR [ebp-0x24],0x10
412c5a6c: 8d 4d c8                         lea    ecx,[ebp-0x38]
412c5a6f: 72 03                            jb     0x412c5a74
412c5a71: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
412c5a74: c7 46 08 00 00 00 00             mov    DWORD PTR [esi+0x8],0x0
412c5a7b: c7 46 04 00 00 00 00             mov    DWORD PTR [esi+0x4],0x0
412c5a82: c7 06 60 3a 06 42                mov    DWORD PTR [esi],0x42063a60
412c5a88: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
412c5a8b: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
412c5a8e: c7 46 10 e4 a0 05 42             mov    DWORD PTR [esi+0x10],0x4205a0e4
412c5a95: 8d 46 14                         lea    eax,[esi+0x14]
412c5a98: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
412c5a9f: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
412c5aa6: 89 4d b0                         mov    DWORD PTR [ebp-0x50],ecx
412c5aa9: c6 45 b4 01                      mov    BYTE PTR [ebp-0x4c],0x1
412c5aad: 50                               push   eax
412c5aae: 8d 45 b0                         lea    eax,[ebp-0x50]
412c5ab1: 50                               push   eax
412c5ab2: e8 cb 51 d4 00                   call   0x4200ac82
412c5ab7: 83 c4 08                         add    esp,0x8
412c5aba: c7 46 10 70 89 06 42             mov    DWORD PTR [esi+0x10],0x42068970
412c5ac1: c7 06 70 c1 06 42                mov    DWORD PTR [esi],0x4206c170
412c5ac7: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
412c5aca: 83 f8 10                         cmp    eax,0x10
412c5acd: 72 2c                            jb     0x412c5afb
412c5acf: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
412c5ad2: 8d 78 01                         lea    edi,[eax+0x1]
412c5ad5: 81 ff 00 10 00 00                cmp    edi,0x1000
412c5adb: 72 14                            jb     0x412c5af1
412c5add: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412c5ae0: 83 c1 fc                         add    ecx,0xfffffffc
412c5ae3: 29 d1                            sub    ecx,edx
412c5ae5: 83 f9 20                         cmp    ecx,0x20
412c5ae8: 73 24                            jae    0x412c5b0e
412c5aea: 83 c0 24                         add    eax,0x24
412c5aed: 89 c7                            mov    edi,eax
412c5aef: 89 d1                            mov    ecx,edx
412c5af1: 57                               push   edi
412c5af2: 51                               push   ecx
412c5af3: e8 ed 20 ae 00                   call   0x41da7be5
412c5af8: 83 c4 08                         add    esp,0x8
412c5afb: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
412c5afe: 64 a3 00 00 00 00                mov    fs:0x0,eax
412c5b04: 89 f0                            mov    eax,esi
412c5b06: 83 c4 74                         add    esp,0x74
412c5b09: 5e                               pop    esi
412c5b0a: 5f                               pop    edi
412c5b0b: 5b                               pop    ebx
412c5b0c: 5d                               pop    ebp
412c5b0d: c3                               ret
412c5b0e: e8 dc 31 d6 00                   call   0x42028cef
412c5b13: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
412c5b20: 55                               push   ebp
412c5b21: 83 ec 10                         sub    esp,0x10
412c5b24: 83 c5 0c                         add    ebp,0xc
412c5b27: 8d 4d 80                         lea    ecx,[ebp-0x80]
412c5b2a: e8 c1 8a 00 00                   call   0x412ce5f0
412c5b2f: 8d 4d b0                         lea    ecx,[ebp-0x50]
412c5b32: e8 b9 8a 00 00                   call   0x412ce5f0
412c5b37: 83 c4 10                         add    esp,0x10
412c5b3a: 5d                               pop    ebp
412c5b3b: c3                               ret
412c5b3c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
412c5b40: 55                               push   ebp
412c5b41: 83 ec 10                         sub    esp,0x10
412c5b44: 83 c5 0c                         add    ebp,0xc
412c5b47: 8d 4d c8                         lea    ecx,[ebp-0x38]
412c5b4a: e8 a1 8a 00 00                   call   0x412ce5f0
412c5b4f: 8d 4d 98                         lea    ecx,[ebp-0x68]
412c5b52: e8 99 8a 00 00                   call   0x412ce5f0
412c5b57: 83 c4 10                         add    esp,0x10
412c5b5a: 5d                               pop    ebp
412c5b5b: c3                               ret
```

## appendThree · 0x412d0190

```asm
412d0190: 55                               push   ebp
412d0191: 53                               push   ebx
412d0192: 57                               push   edi
412d0193: 56                               push   esi
412d0194: 83 ec 14                         sub    esp,0x14
412d0197: 8b 74 24 28                      mov    esi,DWORD PTR [esp+0x28]
412d019b: 8b 44 24 2c                      mov    eax,DWORD PTR [esp+0x2c]
412d019f: 8b 0d 00 27 26 42                mov    ecx,DWORD PTR ds:0x42262700
412d01a5: 31 e1                            xor    ecx,esp
412d01a7: 89 4c 24 10                      mov    DWORD PTR [esp+0x10],ecx
412d01ab: 8b 48 10                         mov    ecx,DWORD PTR [eax+0x10]
412d01ae: 83 78 14 10                      cmp    DWORD PTR [eax+0x14],0x10
412d01b2: 72 02                            jb     0x412d01b6
412d01b4: 8b 00                            mov    eax,DWORD PTR [eax]
412d01b6: 8b 5c 24 30                      mov    ebx,DWORD PTR [esp+0x30]
412d01ba: 8b 56 10                         mov    edx,DWORD PTR [esi+0x10]
412d01bd: 8b 7e 14                         mov    edi,DWORD PTR [esi+0x14]
412d01c0: 89 fd                            mov    ebp,edi
412d01c2: 29 d5                            sub    ebp,edx
412d01c4: 39 cd                            cmp    ebp,ecx
412d01c6: 73 20                            jae    0x412d01e8
412d01c8: 83 ec 10                         sub    esp,0x10
412d01cb: 0f b6 54 24 14                   movzx  edx,BYTE PTR [esp+0x14]
412d01d0: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
412d01d4: 89 4c 24 0c                      mov    DWORD PTR [esp+0xc],ecx
412d01d8: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
412d01dc: 89 0c 24                         mov    DWORD PTR [esp],ecx
412d01df: 89 f1                            mov    ecx,esi
412d01e1: e8 1a 53 fe ff                   call   0x412b5500
412d01e6: eb 2d                            jmp    0x412d0215
412d01e8: 8d 1c 0a                         lea    ebx,[edx+ecx*1]
412d01eb: 89 dd                            mov    ebp,ebx
412d01ed: 89 1c 24                         mov    DWORD PTR [esp],ebx
412d01f0: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
412d01f3: 89 f5                            mov    ebp,esi
412d01f5: 83 ff 10                         cmp    edi,0x10
412d01f8: 72 02                            jb     0x412d01fc
412d01fa: 8b 2e                            mov    ebp,DWORD PTR [esi]
412d01fc: 01 ea                            add    edx,ebp
412d01fe: 51                               push   ecx
412d01ff: 50                               push   eax
412d0200: 52                               push   edx
412d0201: e8 9a c7 d3 00                   call   0x4200c9a0
412d0206: 83 c4 0c                         add    esp,0xc
412d0209: 8b 04 24                         mov    eax,DWORD PTR [esp]
412d020c: c6 44 05 00 00                   mov    BYTE PTR [ebp+eax*1+0x0],0x0
412d0211: 8b 5c 24 30                      mov    ebx,DWORD PTR [esp+0x30]
412d0215: 8b 43 10                         mov    eax,DWORD PTR [ebx+0x10]
412d0218: 83 7b 14 10                      cmp    DWORD PTR [ebx+0x14],0x10
412d021c: 72 02                            jb     0x412d0220
412d021e: 8b 1b                            mov    ebx,DWORD PTR [ebx]
412d0220: 8b 7c 24 34                      mov    edi,DWORD PTR [esp+0x34]
412d0224: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
412d0227: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
412d022a: 89 d5                            mov    ebp,edx
412d022c: 29 cd                            sub    ebp,ecx
412d022e: 39 c5                            cmp    ebp,eax
412d0230: 73 20                            jae    0x412d0252
412d0232: 83 ec 10                         sub    esp,0x10
412d0235: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
412d023a: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412d023e: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412d0242: 89 5c 24 08                      mov    DWORD PTR [esp+0x8],ebx
412d0246: 89 04 24                         mov    DWORD PTR [esp],eax
412d0249: 89 f1                            mov    ecx,esi
412d024b: e8 b0 52 fe ff                   call   0x412b5500
412d0250: eb 2d                            jmp    0x412d027f
412d0252: 8d 3c 01                         lea    edi,[ecx+eax*1]
412d0255: 89 fd                            mov    ebp,edi
412d0257: 89 3c 24                         mov    DWORD PTR [esp],edi
412d025a: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
412d025d: 89 f5                            mov    ebp,esi
412d025f: 83 fa 10                         cmp    edx,0x10
412d0262: 72 02                            jb     0x412d0266
412d0264: 8b 2e                            mov    ebp,DWORD PTR [esi]
412d0266: 01 e9                            add    ecx,ebp
412d0268: 50                               push   eax
412d0269: 53                               push   ebx
412d026a: 51                               push   ecx
412d026b: e8 30 c7 d3 00                   call   0x4200c9a0
412d0270: 83 c4 0c                         add    esp,0xc
412d0273: 8b 04 24                         mov    eax,DWORD PTR [esp]
412d0276: c6 44 05 00 00                   mov    BYTE PTR [ebp+eax*1+0x0],0x0
412d027b: 8b 7c 24 34                      mov    edi,DWORD PTR [esp+0x34]
412d027f: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
412d0282: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
412d0286: 72 02                            jb     0x412d028a
412d0288: 8b 3f                            mov    edi,DWORD PTR [edi]
412d028a: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
412d028d: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
412d0290: 89 d3                            mov    ebx,edx
412d0292: 29 cb                            sub    ebx,ecx
412d0294: 39 c3                            cmp    ebx,eax
412d0296: 73 20                            jae    0x412d02b8
412d0298: 83 ec 10                         sub    esp,0x10
412d029b: 0f b6 4c 24 1c                   movzx  ecx,BYTE PTR [esp+0x1c]
412d02a0: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
412d02a4: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
412d02a8: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
412d02ac: 89 04 24                         mov    DWORD PTR [esp],eax
412d02af: 89 f1                            mov    ecx,esi
412d02b1: e8 4a 52 fe ff                   call   0x412b5500
412d02b6: eb 1e                            jmp    0x412d02d6
412d02b8: 8d 1c 01                         lea    ebx,[ecx+eax*1]
412d02bb: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
412d02be: 83 fa 10                         cmp    edx,0x10
412d02c1: 72 02                            jb     0x412d02c5
412d02c3: 8b 36                            mov    esi,DWORD PTR [esi]
412d02c5: 01 f1                            add    ecx,esi
412d02c7: 50                               push   eax
412d02c8: 57                               push   edi
412d02c9: 51                               push   ecx
412d02ca: e8 d1 c6 d3 00                   call   0x4200c9a0
412d02cf: 83 c4 0c                         add    esp,0xc
412d02d2: c6 04 1e 00                      mov    BYTE PTR [esi+ebx*1],0x0
412d02d6: 8b 4c 24 10                      mov    ecx,DWORD PTR [esp+0x10]
412d02da: 31 e1                            xor    ecx,esp
412d02dc: e8 7b 79 ad 00                   call   0x41da7c5c
412d02e1: 83 c4 14                         add    esp,0x14
412d02e4: 5e                               pop    esi
412d02e5: 5f                               pop    edi
412d02e6: 5b                               pop    ebx
412d02e7: 5d                               pop    ebp
412d02e8: c3                               ret
```

## growCharacter · 0x41312570

```asm
41312570: 55                               push   ebp
41312571: 53                               push   ebx
41312572: 57                               push   edi
41312573: 56                               push   esi
41312574: 83 ec 0c                         sub    esp,0xc
41312577: 8b 6c 24 20                      mov    ebp,DWORD PTR [esp+0x20]
4131257b: 8b 51 10                         mov    edx,DWORD PTR [ecx+0x10]
4131257e: 89 d0                            mov    eax,edx
41312580: 35 ff ff ff 7f                   xor    eax,0x7fffffff
41312585: 39 e8                            cmp    eax,ebp
41312587: 0f 82 0f 01 00 00                jb     0x4131269c
4131258d: 89 ce                            mov    esi,ecx
4131258f: 01 d5                            add    ebp,edx
41312591: 8b 79 14                         mov    edi,DWORD PTR [ecx+0x14]
41312594: bb ff ff ff 7f                   mov    ebx,0x7fffffff
41312599: 89 54 24 04                      mov    DWORD PTR [esp+0x4],edx
4131259d: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
413125a1: 78 35                            js     0x413125d8
413125a3: 89 f8                            mov    eax,edi
413125a5: d1 e8                            shr    eax,1
413125a7: 89 c1                            mov    ecx,eax
413125a9: 81 f1 ff ff ff 7f                xor    ecx,0x7fffffff
413125af: 39 f9                            cmp    ecx,edi
413125b1: 72 25                            jb     0x413125d8
413125b3: 89 e9                            mov    ecx,ebp
413125b5: 83 c9 0f                         or     ecx,0xf
413125b8: 01 f8                            add    eax,edi
413125ba: 39 c1                            cmp    ecx,eax
413125bc: 89 c3                            mov    ebx,eax
413125be: 0f 47 d9                         cmova  ebx,ecx
413125c1: 8d 43 01                         lea    eax,[ebx+0x1]
413125c4: 3d 00 10 00 00                   cmp    eax,0x1000
413125c9: 0f 82 ad 00 00 00                jb     0x4131267c
413125cf: 83 f8 dd                         cmp    eax,0xffffffdd
413125d2: 0f 83 ce 00 00 00                jae    0x413126a6
413125d8: 8d 43 24                         lea    eax,[ebx+0x24]
413125db: 50                               push   eax
413125dc: e8 9b 55 a9 00                   call   0x41da7b7c
413125e1: 83 c4 04                         add    esp,0x4
413125e4: 8d 78 23                         lea    edi,[eax+0x23]
413125e7: 83 e7 e0                         and    edi,0xffffffe0
413125ea: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
413125ed: 89 6e 10                         mov    DWORD PTR [esi+0x10],ebp
413125f0: 89 5e 14                         mov    DWORD PTR [esi+0x14],ebx
413125f3: 89 f5                            mov    ebp,esi
413125f5: 8b 74 24 08                      mov    esi,DWORD PTR [esp+0x8]
413125f9: 83 fe 10                         cmp    esi,0x10
413125fc: 72 52                            jb     0x41312650
413125fe: 89 2c 24                         mov    DWORD PTR [esp],ebp
41312601: 8b 5d 00                         mov    ebx,DWORD PTR [ebp+0x0]
41312604: 8b 6c 24 04                      mov    ebp,DWORD PTR [esp+0x4]
41312608: 55                               push   ebp
41312609: 53                               push   ebx
4131260a: 57                               push   edi
4131260b: e8 90 a3 cf 00                   call   0x4200c9a0
41312610: 83 c4 0c                         add    esp,0xc
41312613: 0f b6 44 24 28                   movzx  eax,BYTE PTR [esp+0x28]
41312618: 88 04 2f                         mov    BYTE PTR [edi+ebp*1],al
4131261b: c6 44 2f 01 00                   mov    BYTE PTR [edi+ebp*1+0x1],0x0
41312620: 8d 4e 01                         lea    ecx,[esi+0x1]
41312623: 81 f9 00 10 00 00                cmp    ecx,0x1000
41312629: 72 16                            jb     0x41312641
4131262b: 8b 43 fc                         mov    eax,DWORD PTR [ebx-0x4]
4131262e: 83 c3 fc                         add    ebx,0xfffffffc
41312631: 29 c3                            sub    ebx,eax
41312633: 83 fb 20                         cmp    ebx,0x20
41312636: 73 69                            jae    0x413126a1
41312638: 89 f2                            mov    edx,esi
4131263a: 89 f1                            mov    ecx,esi
4131263c: 83 c1 24                         add    ecx,0x24
4131263f: 89 c3                            mov    ebx,eax
41312641: 8b 34 24                         mov    esi,DWORD PTR [esp]
41312644: 51                               push   ecx
41312645: 53                               push   ebx
41312646: e8 9a 55 a9 00                   call   0x41da7be5
4131264b: 83 c4 08                         add    esp,0x8
4131264e: eb 1e                            jmp    0x4131266e
41312650: 8b 5c 24 04                      mov    ebx,DWORD PTR [esp+0x4]
41312654: 53                               push   ebx
41312655: 55                               push   ebp
41312656: 57                               push   edi
41312657: e8 44 a3 cf 00                   call   0x4200c9a0
4131265c: 83 c4 0c                         add    esp,0xc
4131265f: 0f b6 44 24 28                   movzx  eax,BYTE PTR [esp+0x28]
41312664: 88 04 1f                         mov    BYTE PTR [edi+ebx*1],al
41312667: c6 44 1f 01 00                   mov    BYTE PTR [edi+ebx*1+0x1],0x0
4131266c: 89 ee                            mov    esi,ebp
4131266e: 89 3e                            mov    DWORD PTR [esi],edi
41312670: 89 f0                            mov    eax,esi
41312672: 83 c4 0c                         add    esp,0xc
41312675: 5e                               pop    esi
41312676: 5f                               pop    edi
41312677: 5b                               pop    ebx
41312678: 5d                               pop    ebp
41312679: c2 0c 00                         ret    0xc
4131267c: 85 c0                            test   eax,eax
4131267e: 74 10                            je     0x41312690
41312680: 50                               push   eax
41312681: e8 f6 54 a9 00                   call   0x41da7b7c
41312686: 83 c4 04                         add    esp,0x4
41312689: 89 c7                            mov    edi,eax
4131268b: e9 5d ff ff ff                   jmp    0x413125ed
41312690: 31 ff                            xor    edi,edi
41312692: bb ff ff ff ff                   mov    ebx,0xffffffff
41312697: e9 51 ff ff ff                   jmp    0x413125ed
4131269c: e8 af 98 fb ff                   call   0x412cbf50
413126a1: e8 49 66 d1 00                   call   0x42028cef
413126a6: e8 15 fe f8 ff                   call   0x412a24c0
```

## reserveText · 0x4131a060

```asm
4131a060: 55                               push   ebp
4131a061: 53                               push   ebx
4131a062: 57                               push   edi
4131a063: 56                               push   esi
4131a064: 83 ec 08                         sub    esp,0x8
4131a067: 8b 5c 24 1c                      mov    ebx,DWORD PTR [esp+0x1c]
4131a06b: 8b 69 10                         mov    ebp,DWORD PTR [ecx+0x10]
4131a06e: 89 e8                            mov    eax,ebp
4131a070: 35 ff ff ff 7f                   xor    eax,0x7fffffff
4131a075: 39 d8                            cmp    eax,ebx
4131a077: 0f 82 ee 00 00 00                jb     0x4131a16b
4131a07d: 01 eb                            add    ebx,ebp
4131a07f: 8b 79 14                         mov    edi,DWORD PTR [ecx+0x14]
4131a082: be ff ff ff 7f                   mov    esi,0x7fffffff
4131a087: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4131a08b: 78 35                            js     0x4131a0c2
4131a08d: 89 f8                            mov    eax,edi
4131a08f: d1 e8                            shr    eax,1
4131a091: 89 c2                            mov    edx,eax
4131a093: 81 f2 ff ff ff 7f                xor    edx,0x7fffffff
4131a099: 39 fa                            cmp    edx,edi
4131a09b: 72 25                            jb     0x4131a0c2
4131a09d: 89 da                            mov    edx,ebx
4131a09f: 83 ca 0f                         or     edx,0xf
4131a0a2: 01 f8                            add    eax,edi
4131a0a4: 39 c2                            cmp    edx,eax
4131a0a6: 89 c6                            mov    esi,eax
4131a0a8: 0f 47 f2                         cmova  esi,edx
4131a0ab: 8d 46 01                         lea    eax,[esi+0x1]
4131a0ae: 3d 00 10 00 00                   cmp    eax,0x1000
4131a0b3: 0f 82 8e 00 00 00                jb     0x4131a147
4131a0b9: 83 f8 dd                         cmp    eax,0xffffffdd
4131a0bc: 0f 83 b3 00 00 00                jae    0x4131a175
4131a0c2: 8d 46 24                         lea    eax,[esi+0x24]
4131a0c5: 50                               push   eax
4131a0c6: 89 cf                            mov    edi,ecx
4131a0c8: e8 af da a8 00                   call   0x41da7b7c
4131a0cd: 89 f9                            mov    ecx,edi
4131a0cf: 83 c4 04                         add    esp,0x4
4131a0d2: 8d 78 23                         lea    edi,[eax+0x23]
4131a0d5: 83 e7 e0                         and    edi,0xffffffe0
4131a0d8: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
4131a0db: 89 59 10                         mov    DWORD PTR [ecx+0x10],ebx
4131a0de: 89 71 14                         mov    DWORD PTR [ecx+0x14],esi
4131a0e1: 8b 5c 24 04                      mov    ebx,DWORD PTR [esp+0x4]
4131a0e5: 83 fb 10                         cmp    ebx,0x10
4131a0e8: 72 41                            jb     0x4131a12b
4131a0ea: 89 0c 24                         mov    DWORD PTR [esp],ecx
4131a0ed: 8b 31                            mov    esi,DWORD PTR [ecx]
4131a0ef: 45                               inc    ebp
4131a0f0: 55                               push   ebp
4131a0f1: 56                               push   esi
4131a0f2: 57                               push   edi
4131a0f3: e8 a8 28 cf 00                   call   0x4200c9a0
4131a0f8: 83 c4 0c                         add    esp,0xc
4131a0fb: 8d 4b 01                         lea    ecx,[ebx+0x1]
4131a0fe: 81 f9 00 10 00 00                cmp    ecx,0x1000
4131a104: 72 16                            jb     0x4131a11c
4131a106: 8b 46 fc                         mov    eax,DWORD PTR [esi-0x4]
4131a109: 83 c6 fc                         add    esi,0xfffffffc
4131a10c: 29 c6                            sub    esi,eax
4131a10e: 83 fe 20                         cmp    esi,0x20
4131a111: 73 5d                            jae    0x4131a170
4131a113: 89 da                            mov    edx,ebx
4131a115: 89 d9                            mov    ecx,ebx
4131a117: 83 c1 24                         add    ecx,0x24
4131a11a: 89 c6                            mov    esi,eax
4131a11c: 51                               push   ecx
4131a11d: 56                               push   esi
4131a11e: e8 c2 da a8 00                   call   0x41da7be5
4131a123: 83 c4 08                         add    esp,0x8
4131a126: 8b 34 24                         mov    esi,DWORD PTR [esp]
4131a129: eb 0e                            jmp    0x4131a139
4131a12b: 45                               inc    ebp
4131a12c: 55                               push   ebp
4131a12d: 51                               push   ecx
4131a12e: 57                               push   edi
4131a12f: 89 ce                            mov    esi,ecx
4131a131: e8 6a 28 cf 00                   call   0x4200c9a0
4131a136: 83 c4 0c                         add    esp,0xc
4131a139: 89 3e                            mov    DWORD PTR [esi],edi
4131a13b: 89 f0                            mov    eax,esi
4131a13d: 83 c4 08                         add    esp,0x8
4131a140: 5e                               pop    esi
4131a141: 5f                               pop    edi
4131a142: 5b                               pop    ebx
4131a143: 5d                               pop    ebp
4131a144: c2 08 00                         ret    0x8
4131a147: 85 c0                            test   eax,eax
4131a149: 74 14                            je     0x4131a15f
4131a14b: 50                               push   eax
4131a14c: 89 cf                            mov    edi,ecx
4131a14e: e8 29 da a8 00                   call   0x41da7b7c
4131a153: 89 f9                            mov    ecx,edi
4131a155: 83 c4 04                         add    esp,0x4
4131a158: 89 c7                            mov    edi,eax
4131a15a: e9 7c ff ff ff                   jmp    0x4131a0db
4131a15f: 31 ff                            xor    edi,edi
4131a161: be ff ff ff ff                   mov    esi,0xffffffff
4131a166: e9 70 ff ff ff                   jmp    0x4131a0db
4131a16b: e8 e0 1d fb ff                   call   0x412cbf50
4131a170: e8 7a eb d0 00                   call   0x42028cef
4131a175: e8 46 83 f8 ff                   call   0x412a24c0
```

## joinPosition · 0x4142fc20

```asm
4142fc20: 55                               push   ebp
4142fc21: 89 e5                            mov    ebp,esp
4142fc23: 53                               push   ebx
4142fc24: 57                               push   edi
4142fc25: 56                               push   esi
4142fc26: 83 ec 14                         sub    esp,0x14
4142fc29: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
4142fc2c: 8b 7d 10                         mov    edi,DWORD PTR [ebp+0x10]
4142fc2f: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4142fc32: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4142fc39: c7 45 ec f0 eb 43 41             mov    DWORD PTR [ebp-0x14],0x4143ebf0
4142fc40: 64 a1 00 00 00 00                mov    eax,fs:0x0
4142fc46: 89 45 e8                         mov    DWORD PTR [ebp-0x18],eax
4142fc49: 8d 45 e8                         lea    eax,[ebp-0x18]
4142fc4c: 64 a3 00 00 00 00                mov    fs:0x0,eax
4142fc52: 0f 57 c0                         xorps  xmm0,xmm0
4142fc55: 0f 11 03                         movups XMMWORD PTR [ebx],xmm0
4142fc58: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
4142fc5f: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
4142fc66: ff 75 0c                         push   DWORD PTR [ebp+0xc]
4142fc69: e8 42 3f c0 00                   call   0x42033bb0
4142fc6e: 83 c4 04                         add    esp,0x4
4142fc71: 89 c6                            mov    esi,eax
4142fc73: 03 77 10                         add    esi,DWORD PTR [edi+0x10]
4142fc76: ff 75 14                         push   DWORD PTR [ebp+0x14]
4142fc79: e8 32 3f c0 00                   call   0x42033bb0
4142fc7e: 83 c4 04                         add    esp,0x4
4142fc81: 01 f0                            add    eax,esi
4142fc83: 8b 4d 18                         mov    ecx,DWORD PTR [ebp+0x18]
4142fc86: 03 41 10                         add    eax,DWORD PTR [ecx+0x10]
4142fc89: bf 0f 00 00 00                   mov    edi,0xf
4142fc8e: 83 f8 10                         cmp    eax,0x10
4142fc91: 72 29                            jb     0x4142fcbc
4142fc93: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4142fc9a: 83 ec 08                         sub    esp,0x8
4142fc9d: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4142fca1: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4142fca5: 89 04 24                         mov    DWORD PTR [esp],eax
4142fca8: 89 d9                            mov    ecx,ebx
4142fcaa: e8 b1 a3 ee ff                   call   0x4131a060
4142fcaf: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
4142fcb2: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
4142fcb9: 8b 7b 14                         mov    edi,DWORD PTR [ebx+0x14]
4142fcbc: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4142fcbf: 50                               push   eax
4142fcc0: e8 eb 3e c0 00                   call   0x42033bb0
4142fcc5: 83 c4 04                         add    esp,0x4
4142fcc8: 89 c6                            mov    esi,eax
4142fcca: 39 c7                            cmp    edi,eax
4142fccc: 73 29                            jae    0x4142fcf7
4142fcce: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4142fcd5: 83 ec 10                         sub    esp,0x10
4142fcd8: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
4142fcdc: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4142fce0: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
4142fce4: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4142fce7: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4142fceb: 89 34 24                         mov    DWORD PTR [esp],esi
4142fcee: 89 d9                            mov    ecx,ebx
4142fcf0: e8 0b 58 e8 ff                   call   0x412b5500
4142fcf5: eb 25                            jmp    0x4142fd1c
4142fcf7: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
4142fcfa: 83 ff 10                         cmp    edi,0x10
4142fcfd: 72 05                            jb     0x4142fd04
4142fcff: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4142fd02: 8b 18                            mov    ebx,DWORD PTR [eax]
4142fd04: 56                               push   esi
4142fd05: ff 75 0c                         push   DWORD PTR [ebp+0xc]
4142fd08: 53                               push   ebx
4142fd09: e8 92 cc bd 00                   call   0x4200c9a0
4142fd0e: 83 c4 0c                         add    esp,0xc
4142fd11: c6 04 33 00                      mov    BYTE PTR [ebx+esi*1],0x0
4142fd15: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4142fd1c: ff 75 18                         push   DWORD PTR [ebp+0x18]
4142fd1f: ff 75 14                         push   DWORD PTR [ebp+0x14]
4142fd22: ff 75 10                         push   DWORD PTR [ebp+0x10]
4142fd25: ff 75 08                         push   DWORD PTR [ebp+0x8]
4142fd28: e8 23 c1 00 00                   call   0x4143be50
4142fd2d: 83 c4 10                         add    esp,0x10
4142fd30: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4142fd33: 64 a3 00 00 00 00                mov    fs:0x0,eax
4142fd39: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4142fd3c: 83 c4 14                         add    esp,0x14
4142fd3f: 5e                               pop    esi
4142fd40: 5f                               pop    edi
4142fd41: 5b                               pop    ebx
4142fd42: 5d                               pop    ebp
4142fd43: c3                               ret
4142fd44: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4142fd50: 55                               push   ebp
4142fd51: 83 ec 10                         sub    esp,0x10
4142fd54: 83 c5 0c                         add    ebp,0xc
4142fd57: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4142fd5a: e8 91 e8 e9 ff                   call   0x412ce5f0
4142fd5f: 83 c4 10                         add    esp,0x10
4142fd62: 5d                               pop    ebp
4142fd63: c3                               ret
```

## appendPosition · 0x4143be50

```asm
4143be50: 55                               push   ebp
4143be51: 53                               push   ebx
4143be52: 57                               push   edi
4143be53: 56                               push   esi
4143be54: 83 ec 10                         sub    esp,0x10
4143be57: 8b 74 24 24                      mov    esi,DWORD PTR [esp+0x24]
4143be5b: 8b 44 24 28                      mov    eax,DWORD PTR [esp+0x28]
4143be5f: 8b 0d 00 27 26 42                mov    ecx,DWORD PTR ds:0x42262700
4143be65: 31 e1                            xor    ecx,esp
4143be67: 89 4c 24 0c                      mov    DWORD PTR [esp+0xc],ecx
4143be6b: 8b 48 10                         mov    ecx,DWORD PTR [eax+0x10]
4143be6e: 83 78 14 10                      cmp    DWORD PTR [eax+0x14],0x10
4143be72: 72 02                            jb     0x4143be76
4143be74: 8b 00                            mov    eax,DWORD PTR [eax]
4143be76: 8b 6c 24 2c                      mov    ebp,DWORD PTR [esp+0x2c]
4143be7a: 8b 56 10                         mov    edx,DWORD PTR [esi+0x10]
4143be7d: 8b 5e 14                         mov    ebx,DWORD PTR [esi+0x14]
4143be80: 89 df                            mov    edi,ebx
4143be82: 29 d7                            sub    edi,edx
4143be84: 39 cf                            cmp    edi,ecx
4143be86: 73 20                            jae    0x4143bea8
4143be88: 83 ec 10                         sub    esp,0x10
4143be8b: 0f b6 54 24 10                   movzx  edx,BYTE PTR [esp+0x10]
4143be90: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
4143be94: 89 4c 24 0c                      mov    DWORD PTR [esp+0xc],ecx
4143be98: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4143be9c: 89 0c 24                         mov    DWORD PTR [esp],ecx
4143be9f: 89 f1                            mov    ecx,esi
4143bea1: e8 5a 96 e7 ff                   call   0x412b5500
4143bea6: eb 25                            jmp    0x4143becd
4143bea8: 8d 3c 0a                         lea    edi,[edx+ecx*1]
4143beab: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
4143beae: 89 f5                            mov    ebp,esi
4143beb0: 83 fb 10                         cmp    ebx,0x10
4143beb3: 72 02                            jb     0x4143beb7
4143beb5: 8b 2e                            mov    ebp,DWORD PTR [esi]
4143beb7: 01 ea                            add    edx,ebp
4143beb9: 51                               push   ecx
4143beba: 50                               push   eax
4143bebb: 52                               push   edx
4143bebc: e8 df 0a bd 00                   call   0x4200c9a0
4143bec1: 83 c4 0c                         add    esp,0xc
4143bec4: c6 44 3d 00 00                   mov    BYTE PTR [ebp+edi*1+0x0],0x0
4143bec9: 8b 6c 24 2c                      mov    ebp,DWORD PTR [esp+0x2c]
4143becd: 8b 7c 24 30                      mov    edi,DWORD PTR [esp+0x30]
4143bed1: 55                               push   ebp
4143bed2: e8 d9 7c bf 00                   call   0x42033bb0
4143bed7: 83 c4 04                         add    esp,0x4
4143beda: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
4143bedd: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4143bee0: 89 d3                            mov    ebx,edx
4143bee2: 29 cb                            sub    ebx,ecx
4143bee4: 39 c3                            cmp    ebx,eax
4143bee6: 73 20                            jae    0x4143bf08
4143bee8: 83 ec 10                         sub    esp,0x10
4143beeb: 0f b6 4c 24 14                   movzx  ecx,BYTE PTR [esp+0x14]
4143bef0: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4143bef4: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4143bef8: 89 6c 24 08                      mov    DWORD PTR [esp+0x8],ebp
4143befc: 89 04 24                         mov    DWORD PTR [esp],eax
4143beff: 89 f1                            mov    ecx,esi
4143bf01: e8 fa 95 e7 ff                   call   0x412b5500
4143bf06: eb 24                            jmp    0x4143bf2c
4143bf08: 89 c5                            mov    ebp,eax
4143bf0a: 01 cd                            add    ebp,ecx
4143bf0c: 89 6e 10                         mov    DWORD PTR [esi+0x10],ebp
4143bf0f: 89 f3                            mov    ebx,esi
4143bf11: 83 fa 10                         cmp    edx,0x10
4143bf14: 72 02                            jb     0x4143bf18
4143bf16: 8b 1e                            mov    ebx,DWORD PTR [esi]
4143bf18: 01 d9                            add    ecx,ebx
4143bf1a: 50                               push   eax
4143bf1b: ff 74 24 30                      push   DWORD PTR [esp+0x30]
4143bf1f: 51                               push   ecx
4143bf20: e8 7b 0a bd 00                   call   0x4200c9a0
4143bf25: 83 c4 0c                         add    esp,0xc
4143bf28: c6 04 2b 00                      mov    BYTE PTR [ebx+ebp*1],0x0
4143bf2c: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
4143bf2f: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
4143bf33: 72 02                            jb     0x4143bf37
4143bf35: 8b 3f                            mov    edi,DWORD PTR [edi]
4143bf37: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
4143bf3a: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4143bf3d: 89 d3                            mov    ebx,edx
4143bf3f: 29 cb                            sub    ebx,ecx
4143bf41: 39 c3                            cmp    ebx,eax
4143bf43: 73 20                            jae    0x4143bf65
4143bf45: 83 ec 10                         sub    esp,0x10
4143bf48: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
4143bf4d: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4143bf51: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4143bf55: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
4143bf59: 89 04 24                         mov    DWORD PTR [esp],eax
4143bf5c: 89 f1                            mov    ecx,esi
4143bf5e: e8 9d 95 e7 ff                   call   0x412b5500
4143bf63: eb 1e                            jmp    0x4143bf83
4143bf65: 8d 1c 01                         lea    ebx,[ecx+eax*1]
4143bf68: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
4143bf6b: 83 fa 10                         cmp    edx,0x10
4143bf6e: 72 02                            jb     0x4143bf72
4143bf70: 8b 36                            mov    esi,DWORD PTR [esi]
4143bf72: 01 f1                            add    ecx,esi
4143bf74: 50                               push   eax
4143bf75: 57                               push   edi
4143bf76: 51                               push   ecx
4143bf77: e8 24 0a bd 00                   call   0x4200c9a0
4143bf7c: 83 c4 0c                         add    esp,0xc
4143bf7f: c6 04 1e 00                      mov    BYTE PTR [esi+ebx*1],0x0
4143bf83: 8b 4c 24 0c                      mov    ecx,DWORD PTR [esp+0xc]
4143bf87: 31 e1                            xor    ecx,esp
4143bf89: e8 ce bc 96 00                   call   0x41da7c5c
4143bf8e: 83 c4 10                         add    esp,0x10
4143bf91: 5e                               pop    esi
4143bf92: 5f                               pop    edi
4143bf93: 5b                               pop    ebx
4143bf94: 5d                               pop    ebp
4143bf95: c3                               ret
```

## appendDetail · 0x41545370

```asm
41545370: 55                               push   ebp
41545371: 53                               push   ebx
41545372: 57                               push   edi
41545373: 56                               push   esi
41545374: 83 ec 18                         sub    esp,0x18
41545377: 8b 5c 24 34                      mov    ebx,DWORD PTR [esp+0x34]
4154537b: 8b 74 24 2c                      mov    esi,DWORD PTR [esp+0x2c]
4154537f: a1 00 27 26 42                   mov    eax,ds:0x42262700
41545384: 31 e0                            xor    eax,esp
41545386: 89 44 24 14                      mov    DWORD PTR [esp+0x14],eax
4154538a: ff 74 24 30                      push   DWORD PTR [esp+0x30]
4154538e: e8 1d e8 ae 00                   call   0x42033bb0
41545393: 83 c4 04                         add    esp,0x4
41545396: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
41545399: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4154539c: 89 d5                            mov    ebp,edx
4154539e: 29 cd                            sub    ebp,ecx
415453a0: 39 c5                            cmp    ebp,eax
415453a2: 73 24                            jae    0x415453c8
415453a4: 83 ec 10                         sub    esp,0x10
415453a7: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
415453ac: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
415453b0: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
415453b4: 8b 4c 24 40                      mov    ecx,DWORD PTR [esp+0x40]
415453b8: 89 4c 24 08                      mov    DWORD PTR [esp+0x8],ecx
415453bc: 89 04 24                         mov    DWORD PTR [esp],eax
415453bf: 89 f1                            mov    ecx,esi
415453c1: e8 3a 01 d7 ff                   call   0x412b5500
415453c6: eb 25                            jmp    0x415453ed
415453c8: 89 c7                            mov    edi,eax
415453ca: 01 cf                            add    edi,ecx
415453cc: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
415453cf: 89 f5                            mov    ebp,esi
415453d1: 83 fa 10                         cmp    edx,0x10
415453d4: 72 02                            jb     0x415453d8
415453d6: 8b 2e                            mov    ebp,DWORD PTR [esi]
415453d8: 01 e9                            add    ecx,ebp
415453da: 50                               push   eax
415453db: ff 74 24 34                      push   DWORD PTR [esp+0x34]
415453df: 51                               push   ecx
415453e0: e8 bb 75 ac 00                   call   0x4200c9a0
415453e5: 83 c4 0c                         add    esp,0xc
415453e8: c6 44 3d 00 00                   mov    BYTE PTR [ebp+edi*1+0x0],0x0
415453ed: 8b 43 10                         mov    eax,DWORD PTR [ebx+0x10]
415453f0: 83 7b 14 10                      cmp    DWORD PTR [ebx+0x14],0x10
415453f4: 72 02                            jb     0x415453f8
415453f6: 8b 1b                            mov    ebx,DWORD PTR [ebx]
415453f8: 8b 7c 24 38                      mov    edi,DWORD PTR [esp+0x38]
415453fc: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
415453ff: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
41545402: 89 d5                            mov    ebp,edx
41545404: 29 cd                            sub    ebp,ecx
41545406: 39 c5                            cmp    ebp,eax
41545408: 73 20                            jae    0x4154542a
4154540a: 83 ec 10                         sub    esp,0x10
4154540d: 0f b6 4c 24 1c                   movzx  ecx,BYTE PTR [esp+0x1c]
41545412: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41545416: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4154541a: 89 5c 24 08                      mov    DWORD PTR [esp+0x8],ebx
4154541e: 89 04 24                         mov    DWORD PTR [esp],eax
41545421: 89 f1                            mov    ecx,esi
41545423: e8 d8 00 d7 ff                   call   0x412b5500
41545428: eb 31                            jmp    0x4154545b
4154542a: 89 1c 24                         mov    DWORD PTR [esp],ebx
4154542d: 8d 1c 01                         lea    ebx,[ecx+eax*1]
41545430: 89 dd                            mov    ebp,ebx
41545432: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
41545436: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
41545439: 89 f5                            mov    ebp,esi
4154543b: 83 fa 10                         cmp    edx,0x10
4154543e: 72 02                            jb     0x41545442
41545440: 8b 2e                            mov    ebp,DWORD PTR [esi]
41545442: 01 e9                            add    ecx,ebp
41545444: 50                               push   eax
41545445: ff 74 24 04                      push   DWORD PTR [esp+0x4]
41545449: 51                               push   ecx
4154544a: e8 51 75 ac 00                   call   0x4200c9a0
4154544f: 83 c4 0c                         add    esp,0xc
41545452: 8b 44 24 04                      mov    eax,DWORD PTR [esp+0x4]
41545456: c6 44 05 00 00                   mov    BYTE PTR [ebp+eax*1+0x0],0x0
4154545b: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
4154545e: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
41545462: 72 02                            jb     0x41545466
41545464: 8b 3f                            mov    edi,DWORD PTR [edi]
41545466: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
41545469: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4154546c: 89 d3                            mov    ebx,edx
4154546e: 29 cb                            sub    ebx,ecx
41545470: 39 c3                            cmp    ebx,eax
41545472: 73 20                            jae    0x41545494
41545474: 83 ec 10                         sub    esp,0x10
41545477: 0f b6 4c 24 20                   movzx  ecx,BYTE PTR [esp+0x20]
4154547c: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41545480: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
41545484: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
41545488: 89 04 24                         mov    DWORD PTR [esp],eax
4154548b: 89 f1                            mov    ecx,esi
4154548d: e8 6e 00 d7 ff                   call   0x412b5500
41545492: eb 1e                            jmp    0x415454b2
41545494: 8d 1c 01                         lea    ebx,[ecx+eax*1]
41545497: 89 5e 10                         mov    DWORD PTR [esi+0x10],ebx
4154549a: 83 fa 10                         cmp    edx,0x10
4154549d: 72 02                            jb     0x415454a1
4154549f: 8b 36                            mov    esi,DWORD PTR [esi]
415454a1: 01 f1                            add    ecx,esi
415454a3: 50                               push   eax
415454a4: 57                               push   edi
415454a5: 51                               push   ecx
415454a6: e8 f5 74 ac 00                   call   0x4200c9a0
415454ab: 83 c4 0c                         add    esp,0xc
415454ae: c6 04 1e 00                      mov    BYTE PTR [esi+ebx*1],0x0
415454b2: 8b 4c 24 14                      mov    ecx,DWORD PTR [esp+0x14]
415454b6: 31 e1                            xor    ecx,esp
415454b8: e8 9f 27 86 00                   call   0x41da7c5c
415454bd: 83 c4 18                         add    esp,0x18
415454c0: 5e                               pop    esi
415454c1: 5f                               pop    edi
415454c2: 5b                               pop    ebx
415454c3: 5d                               pop    ebp
415454c4: c3                               ret
```

## appendParseMessage · 0x4154c830

```asm
4154c830: 55                               push   ebp
4154c831: 53                               push   ebx
4154c832: 57                               push   edi
4154c833: 56                               push   esi
4154c834: 83 ec 10                         sub    esp,0x10
4154c837: 8b 5c 24 24                      mov    ebx,DWORD PTR [esp+0x24]
4154c83b: 8b 44 24 28                      mov    eax,DWORD PTR [esp+0x28]
4154c83f: 8b 0d 00 27 26 42                mov    ecx,DWORD PTR ds:0x42262700
4154c845: 31 e1                            xor    ecx,esp
4154c847: 89 4c 24 0c                      mov    DWORD PTR [esp+0xc],ecx
4154c84b: 8b 48 10                         mov    ecx,DWORD PTR [eax+0x10]
4154c84e: 83 78 14 10                      cmp    DWORD PTR [eax+0x14],0x10
4154c852: 72 02                            jb     0x4154c856
4154c854: 8b 00                            mov    eax,DWORD PTR [eax]
4154c856: 8b 6c 24 2c                      mov    ebp,DWORD PTR [esp+0x2c]
4154c85a: 8b 53 10                         mov    edx,DWORD PTR [ebx+0x10]
4154c85d: 8b 73 14                         mov    esi,DWORD PTR [ebx+0x14]
4154c860: 89 f7                            mov    edi,esi
4154c862: 29 d7                            sub    edi,edx
4154c864: 39 cf                            cmp    edi,ecx
4154c866: 73 20                            jae    0x4154c888
4154c868: 83 ec 10                         sub    esp,0x10
4154c86b: 0f b6 54 24 10                   movzx  edx,BYTE PTR [esp+0x10]
4154c870: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
4154c874: 89 4c 24 0c                      mov    DWORD PTR [esp+0xc],ecx
4154c878: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154c87c: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154c87f: 89 d9                            mov    ecx,ebx
4154c881: e8 7a 8c d6 ff                   call   0x412b5500
4154c886: eb 25                            jmp    0x4154c8ad
4154c888: 8d 3c 0a                         lea    edi,[edx+ecx*1]
4154c88b: 89 7b 10                         mov    DWORD PTR [ebx+0x10],edi
4154c88e: 89 dd                            mov    ebp,ebx
4154c890: 83 fe 10                         cmp    esi,0x10
4154c893: 72 02                            jb     0x4154c897
4154c895: 8b 2b                            mov    ebp,DWORD PTR [ebx]
4154c897: 01 ea                            add    edx,ebp
4154c899: 51                               push   ecx
4154c89a: 50                               push   eax
4154c89b: 52                               push   edx
4154c89c: e8 ff 00 ac 00                   call   0x4200c9a0
4154c8a1: 83 c4 0c                         add    esp,0xc
4154c8a4: c6 44 3d 00 00                   mov    BYTE PTR [ebp+edi*1+0x0],0x0
4154c8a9: 8b 6c 24 2c                      mov    ebp,DWORD PTR [esp+0x2c]
4154c8ad: 8b 7c 24 30                      mov    edi,DWORD PTR [esp+0x30]
4154c8b1: 55                               push   ebp
4154c8b2: e8 f9 72 ae 00                   call   0x42033bb0
4154c8b7: 83 c4 04                         add    esp,0x4
4154c8ba: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
4154c8bd: 8b 53 14                         mov    edx,DWORD PTR [ebx+0x14]
4154c8c0: 89 d6                            mov    esi,edx
4154c8c2: 29 ce                            sub    esi,ecx
4154c8c4: 39 c6                            cmp    esi,eax
4154c8c6: 73 20                            jae    0x4154c8e8
4154c8c8: 83 ec 10                         sub    esp,0x10
4154c8cb: 0f b6 4c 24 14                   movzx  ecx,BYTE PTR [esp+0x14]
4154c8d0: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154c8d4: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4154c8d8: 89 6c 24 08                      mov    DWORD PTR [esp+0x8],ebp
4154c8dc: 89 04 24                         mov    DWORD PTR [esp],eax
4154c8df: 89 d9                            mov    ecx,ebx
4154c8e1: e8 1a 8c d6 ff                   call   0x412b5500
4154c8e6: eb 24                            jmp    0x4154c90c
4154c8e8: 89 c5                            mov    ebp,eax
4154c8ea: 01 cd                            add    ebp,ecx
4154c8ec: 89 6b 10                         mov    DWORD PTR [ebx+0x10],ebp
4154c8ef: 89 de                            mov    esi,ebx
4154c8f1: 83 fa 10                         cmp    edx,0x10
4154c8f4: 72 02                            jb     0x4154c8f8
4154c8f6: 8b 33                            mov    esi,DWORD PTR [ebx]
4154c8f8: 01 f1                            add    ecx,esi
4154c8fa: 50                               push   eax
4154c8fb: ff 74 24 30                      push   DWORD PTR [esp+0x30]
4154c8ff: 51                               push   ecx
4154c900: e8 9b 00 ac 00                   call   0x4200c9a0
4154c905: 83 c4 0c                         add    esp,0xc
4154c908: c6 04 2e 00                      mov    BYTE PTR [esi+ebp*1],0x0
4154c90c: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
4154c90f: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
4154c913: 72 02                            jb     0x4154c917
4154c915: 8b 3f                            mov    edi,DWORD PTR [edi]
4154c917: 8b 6c 24 34                      mov    ebp,DWORD PTR [esp+0x34]
4154c91b: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
4154c91e: 8b 53 14                         mov    edx,DWORD PTR [ebx+0x14]
4154c921: 89 de                            mov    esi,ebx
4154c923: 89 d3                            mov    ebx,edx
4154c925: 29 cb                            sub    ebx,ecx
4154c927: 39 c3                            cmp    ebx,eax
4154c929: 73 20                            jae    0x4154c94b
4154c92b: 83 ec 10                         sub    esp,0x10
4154c92e: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
4154c933: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154c937: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4154c93b: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
4154c93f: 89 04 24                         mov    DWORD PTR [esp],eax
4154c942: 89 f1                            mov    ecx,esi
4154c944: e8 b7 8b d6 ff                   call   0x412b5500
4154c949: eb 2a                            jmp    0x4154c975
4154c94b: 8d 2c 01                         lea    ebp,[ecx+eax*1]
4154c94e: 89 6e 10                         mov    DWORD PTR [esi+0x10],ebp
4154c951: 83 fa 10                         cmp    edx,0x10
4154c954: 72 06                            jb     0x4154c95c
4154c956: 8b 54 24 24                      mov    edx,DWORD PTR [esp+0x24]
4154c95a: 8b 32                            mov    esi,DWORD PTR [edx]
4154c95c: 01 f1                            add    ecx,esi
4154c95e: 50                               push   eax
4154c95f: 57                               push   edi
4154c960: 51                               push   ecx
4154c961: e8 3a 00 ac 00                   call   0x4200c9a0
4154c966: 83 c4 0c                         add    esp,0xc
4154c969: c6 04 2e 00                      mov    BYTE PTR [esi+ebp*1],0x0
4154c96d: 8b 74 24 24                      mov    esi,DWORD PTR [esp+0x24]
4154c971: 8b 6c 24 34                      mov    ebp,DWORD PTR [esp+0x34]
4154c975: ff 74 24 3c                      push   DWORD PTR [esp+0x3c]
4154c979: ff 74 24 3c                      push   DWORD PTR [esp+0x3c]
4154c97d: 55                               push   ebp
4154c97e: 56                               push   esi
4154c97f: e8 ec 89 ff ff                   call   0x41545370
4154c984: 83 c4 10                         add    esp,0x10
4154c987: 8b 4c 24 0c                      mov    ecx,DWORD PTR [esp+0xc]
4154c98b: 31 e1                            xor    ecx,esp
4154c98d: e8 ca b2 85 00                   call   0x41da7c5c
4154c992: 83 c4 10                         add    esp,0x10
4154c995: 5e                               pop    esi
4154c996: 5f                               pop    edi
4154c997: 5b                               pop    ebx
4154c998: 5d                               pop    ebp
4154c999: c3                               ret
```

## appendQuoted · 0x41586760

```asm
41586760: 55                               push   ebp
41586761: 53                               push   ebx
41586762: 57                               push   edi
41586763: 56                               push   esi
41586764: 83 ec 20                         sub    esp,0x20
41586767: 8b 5c 24 3c                      mov    ebx,DWORD PTR [esp+0x3c]
4158676b: 8b 4c 24 38                      mov    ecx,DWORD PTR [esp+0x38]
4158676f: 8b 74 24 34                      mov    esi,DWORD PTR [esp+0x34]
41586773: a1 00 27 26 42                   mov    eax,ds:0x42262700
41586778: 31 e0                            xor    eax,esp
4158677a: 89 44 24 1c                      mov    DWORD PTR [esp+0x1c],eax
4158677e: 89 0c 24                         mov    DWORD PTR [esp],ecx
41586781: e8 2a d4 aa 00                   call   0x42033bb0
41586786: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
41586789: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4158678c: 89 d5                            mov    ebp,edx
4158678e: 29 cd                            sub    ebp,ecx
41586790: 39 c5                            cmp    ebp,eax
41586792: 73 24                            jae    0x415867b8
41586794: 0f b6 4c 24 10                   movzx  ecx,BYTE PTR [esp+0x10]
41586799: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4158679d: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
415867a1: 8b 4c 24 38                      mov    ecx,DWORD PTR [esp+0x38]
415867a5: 89 4c 24 08                      mov    DWORD PTR [esp+0x8],ecx
415867a9: 89 04 24                         mov    DWORD PTR [esp],eax
415867ac: 89 f1                            mov    ecx,esi
415867ae: e8 4d ed d2 ff                   call   0x412b5500
415867b3: 83 ec 10                         sub    esp,0x10
415867b6: eb 2b                            jmp    0x415867e3
415867b8: 89 c7                            mov    edi,eax
415867ba: 01 cf                            add    edi,ecx
415867bc: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
415867bf: 89 f5                            mov    ebp,esi
415867c1: 83 fa 10                         cmp    edx,0x10
415867c4: 72 02                            jb     0x415867c8
415867c6: 8b 2e                            mov    ebp,DWORD PTR [esi]
415867c8: 01 e9                            add    ecx,ebp
415867ca: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
415867ce: 8b 44 24 38                      mov    eax,DWORD PTR [esp+0x38]
415867d2: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
415867d6: 89 0c 24                         mov    DWORD PTR [esp],ecx
415867d9: e8 c2 61 a8 00                   call   0x4200c9a0
415867de: c6 44 3d 00 00                   mov    BYTE PTR [ebp+edi*1+0x0],0x0
415867e3: 8b 43 10                         mov    eax,DWORD PTR [ebx+0x10]
415867e6: 83 7b 14 10                      cmp    DWORD PTR [ebx+0x14],0x10
415867ea: 72 02                            jb     0x415867ee
415867ec: 8b 1b                            mov    ebx,DWORD PTR [ebx]
415867ee: 8b 6c 24 40                      mov    ebp,DWORD PTR [esp+0x40]
415867f2: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
415867f5: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
415867f8: 89 d7                            mov    edi,edx
415867fa: 29 cf                            sub    edi,ecx
415867fc: 39 c7                            cmp    edi,eax
415867fe: 73 20                            jae    0x41586820
41586800: 0f b6 4c 24 14                   movzx  ecx,BYTE PTR [esp+0x14]
41586805: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41586809: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4158680d: 89 5c 24 08                      mov    DWORD PTR [esp+0x8],ebx
41586811: 89 04 24                         mov    DWORD PTR [esp],eax
41586814: 89 f1                            mov    ecx,esi
41586816: e8 e5 ec d2 ff                   call   0x412b5500
4158681b: 83 ec 10                         sub    esp,0x10
4158681e: eb 29                            jmp    0x41586849
41586820: 8d 2c 01                         lea    ebp,[ecx+eax*1]
41586823: 89 6e 10                         mov    DWORD PTR [esi+0x10],ebp
41586826: 89 f7                            mov    edi,esi
41586828: 83 fa 10                         cmp    edx,0x10
4158682b: 72 02                            jb     0x4158682f
4158682d: 8b 3e                            mov    edi,DWORD PTR [esi]
4158682f: 01 f9                            add    ecx,edi
41586831: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
41586835: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
41586839: 89 0c 24                         mov    DWORD PTR [esp],ecx
4158683c: e8 5f 61 a8 00                   call   0x4200c9a0
41586841: c6 04 2f 00                      mov    BYTE PTR [edi+ebp*1],0x0
41586845: 8b 6c 24 40                      mov    ebp,DWORD PTR [esp+0x40]
41586849: 0f b6 45 00                      movzx  eax,BYTE PTR [ebp+0x0]
4158684d: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
41586850: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
41586853: 39 d1                            cmp    ecx,edx
41586855: 73 17                            jae    0x4158686e
41586857: 8d 79 01                         lea    edi,[ecx+0x1]
4158685a: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
4158685d: 83 fa 10                         cmp    edx,0x10
41586860: 72 02                            jb     0x41586864
41586862: 8b 36                            mov    esi,DWORD PTR [esi]
41586864: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
41586867: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4158686c: eb 21                            jmp    0x4158688f
4158686e: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
41586873: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41586877: 0f be c0                         movsx  eax,al
4158687a: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4158687e: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
41586885: 89 f1                            mov    ecx,esi
41586887: e8 e4 bc d8 ff                   call   0x41312570
4158688c: 83 ec 0c                         sub    esp,0xc
4158688f: 8b 4c 24 1c                      mov    ecx,DWORD PTR [esp+0x1c]
41586893: 31 e1                            xor    ecx,esp
41586895: e8 c2 13 82 00                   call   0x41da7c5c
4158689a: 83 c4 20                         add    esp,0x20
4158689d: 5e                               pop    esi
4158689e: 5f                               pop    edi
4158689f: 5b                               pop    ebx
415868a0: 5d                               pop    ebp
415868a1: c3                               ret
```

## joinQuoted · 0x415883a0

```asm
415883a0: 55                               push   ebp
415883a1: 89 e5                            mov    ebp,esp
415883a3: 53                               push   ebx
415883a4: 57                               push   edi
415883a5: 56                               push   esi
415883a6: 83 ec 14                         sub    esp,0x14
415883a9: 8b 75 08                         mov    esi,DWORD PTR [ebp+0x8]
415883ac: 8b 5d 10                         mov    ebx,DWORD PTR [ebp+0x10]
415883af: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
415883b2: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415883b5: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415883bc: 8d 45 e8                         lea    eax,[ebp-0x18]
415883bf: c7 45 ec c0 01 59 41             mov    DWORD PTR [ebp-0x14],0x415901c0
415883c6: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
415883cd: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
415883d0: 64 a3 00 00 00 00                mov    fs:0x0,eax
415883d6: 0f 57 c0                         xorps  xmm0,xmm0
415883d9: 0f 11 06                         movups XMMWORD PTR [esi],xmm0
415883dc: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
415883e3: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
415883ea: 57                               push   edi
415883eb: e8 c0 b7 aa 00                   call   0x42033bb0
415883f0: 83 c4 04                         add    esp,0x4
415883f3: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
415883f6: 01 c8                            add    eax,ecx
415883f8: 40                               inc    eax
415883f9: 83 f8 10                         cmp    eax,0x10
415883fc: 72 2c                            jb     0x4158842a
415883fe: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41588405: 83 ec 08                         sub    esp,0x8
41588408: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4158840c: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41588410: 89 04 24                         mov    DWORD PTR [esp],eax
41588413: 89 f1                            mov    ecx,esi
41588415: e8 46 1c d9 ff                   call   0x4131a060
4158841a: 8b 75 08                         mov    esi,DWORD PTR [ebp+0x8]
4158841d: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
41588424: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
41588427: 8b 5d 10                         mov    ebx,DWORD PTR [ebp+0x10]
4158842a: 8b 45 14                         mov    eax,DWORD PTR [ebp+0x14]
4158842d: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41588434: 50                               push   eax
41588435: 53                               push   ebx
41588436: 57                               push   edi
41588437: 56                               push   esi
41588438: e8 23 e3 ff ff                   call   0x41586760
4158843d: 83 c4 10                         add    esp,0x10
41588440: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41588443: 64 a3 00 00 00 00                mov    fs:0x0,eax
41588449: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158844c: 83 c4 14                         add    esp,0x14
4158844f: 5e                               pop    esi
41588450: 5f                               pop    edi
41588451: 5b                               pop    ebx
41588452: 5d                               pop    ebp
41588453: c3                               ret
41588454: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41588460: 55                               push   ebp
41588461: 83 ec 10                         sub    esp,0x10
41588464: 83 c5 0c                         add    ebp,0xc
41588467: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158846a: e8 81 61 d4 ff                   call   0x412ce5f0
4158846f: 83 c4 10                         add    esp,0x10
41588472: 5d                               pop    ebp
41588473: c3                               ret
```

## joinLastRead · 0x4158a080

```asm
4158a080: 55                               push   ebp
4158a081: 89 e5                            mov    ebp,esp
4158a083: 53                               push   ebx
4158a084: 57                               push   edi
4158a085: 56                               push   esi
4158a086: 83 ec 14                         sub    esp,0x14
4158a089: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158a08c: 8b 5d 14                         mov    ebx,DWORD PTR [ebp+0x14]
4158a08f: 8b 55 0c                         mov    edx,DWORD PTR [ebp+0xc]
4158a092: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4158a095: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158a09c: c7 45 ec a0 ff 58 41             mov    DWORD PTR [ebp-0x14],0x4158ffa0
4158a0a3: 64 a1 00 00 00 00                mov    eax,fs:0x0
4158a0a9: 89 45 e8                         mov    DWORD PTR [ebp-0x18],eax
4158a0ac: 8d 45 e8                         lea    eax,[ebp-0x18]
4158a0af: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158a0b5: 0f 57 c0                         xorps  xmm0,xmm0
4158a0b8: 0f 11 01                         movups XMMWORD PTR [ecx],xmm0
4158a0bb: c7 41 10 00 00 00 00             mov    DWORD PTR [ecx+0x10],0x0
4158a0c2: c7 41 14 0f 00 00 00             mov    DWORD PTR [ecx+0x14],0xf
4158a0c9: 8b 3a                            mov    edi,DWORD PTR [edx]
4158a0cb: 57                               push   edi
4158a0cc: e8 df 9a aa 00                   call   0x42033bb0
4158a0d1: 83 c4 04                         add    esp,0x4
4158a0d4: 89 c6                            mov    esi,eax
4158a0d6: ff 75 10                         push   DWORD PTR [ebp+0x10]
4158a0d9: e8 d2 9a aa 00                   call   0x42033bb0
4158a0de: 83 c4 04                         add    esp,0x4
4158a0e1: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
4158a0e4: 01 f0                            add    eax,esi
4158a0e6: 01 c8                            add    eax,ecx
4158a0e8: 40                               inc    eax
4158a0e9: bb 0f 00 00 00                   mov    ebx,0xf
4158a0ee: 83 f8 10                         cmp    eax,0x10
4158a0f1: 72 2f                            jb     0x4158a122
4158a0f3: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158a0fa: 83 ec 08                         sub    esp,0x8
4158a0fd: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4158a101: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4158a105: 89 04 24                         mov    DWORD PTR [esp],eax
4158a108: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158a10b: e8 50 ff d8 ff                   call   0x4131a060
4158a110: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158a113: c7 41 10 00 00 00 00             mov    DWORD PTR [ecx+0x10],0x0
4158a11a: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4158a11d: 8b 38                            mov    edi,DWORD PTR [eax]
4158a11f: 8b 59 14                         mov    ebx,DWORD PTR [ecx+0x14]
4158a122: 57                               push   edi
4158a123: e8 88 9a aa 00                   call   0x42033bb0
4158a128: 83 c4 04                         add    esp,0x4
4158a12b: 89 c6                            mov    esi,eax
4158a12d: 39 c3                            cmp    ebx,eax
4158a12f: 73 27                            jae    0x4158a158
4158a131: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158a138: 83 ec 10                         sub    esp,0x10
4158a13b: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
4158a13f: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158a143: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
4158a147: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
4158a14b: 89 34 24                         mov    DWORD PTR [esp],esi
4158a14e: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158a151: e8 aa b3 d2 ff                   call   0x412b5500
4158a156: eb 27                            jmp    0x4158a17f
4158a158: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158a15b: 89 70 10                         mov    DWORD PTR [eax+0x10],esi
4158a15e: 89 c1                            mov    ecx,eax
4158a160: 83 fb 10                         cmp    ebx,0x10
4158a163: 72 02                            jb     0x4158a167
4158a165: 8b 08                            mov    ecx,DWORD PTR [eax]
4158a167: 56                               push   esi
4158a168: 57                               push   edi
4158a169: 51                               push   ecx
4158a16a: 89 cf                            mov    edi,ecx
4158a16c: e8 2f 28 a8 00                   call   0x4200c9a0
4158a171: 83 c4 0c                         add    esp,0xc
4158a174: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
4158a178: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158a17f: ff 75 18                         push   DWORD PTR [ebp+0x18]
4158a182: ff 75 14                         push   DWORD PTR [ebp+0x14]
4158a185: ff 75 10                         push   DWORD PTR [ebp+0x10]
4158a188: ff 75 08                         push   DWORD PTR [ebp+0x8]
4158a18b: e8 d0 c5 ff ff                   call   0x41586760
4158a190: 83 c4 10                         add    esp,0x10
4158a193: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4158a196: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158a19c: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158a19f: 83 c4 14                         add    esp,0x14
4158a1a2: 5e                               pop    esi
4158a1a3: 5f                               pop    edi
4158a1a4: 5b                               pop    ebx
4158a1a5: 5d                               pop    ebp
4158a1a6: c3                               ret
4158a1a7: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4158a1b0: 55                               push   ebp
4158a1b1: 83 ec 10                         sub    esp,0x10
4158a1b4: 83 c5 0c                         add    ebp,0xc
4158a1b7: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158a1ba: e8 31 44 d4 ff                   call   0x412ce5f0
4158a1bf: 83 c4 10                         add    esp,0x10
4158a1c2: 5d                               pop    ebp
4158a1c3: c3                               ret
```
