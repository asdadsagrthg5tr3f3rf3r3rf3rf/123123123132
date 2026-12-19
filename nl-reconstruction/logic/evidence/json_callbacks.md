# События JSON и условное сохранение значений

## putFilteredSigned · 0x4157a7f0 · x86

```asm
4157a7f0: 55                               push   ebp
4157a7f1: 89 e5                            mov    ebp,esp
4157a7f3: 53                               push   ebx
4157a7f4: 57                               push   edi
4157a7f5: 56                               push   esi
4157a7f6: 83 e4 f8                         and    esp,0xfffffff8
4157a7f9: 83 ec 40                         sub    esp,0x40
4157a7fc: 89 e6                            mov    esi,esp
4157a7fe: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
4157a801: 89 cb                            mov    ebx,ecx
4157a803: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
4157a806: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4157a80d: 8d 46 30                         lea    eax,[esi+0x30]
4157a810: c7 46 34 a0 02 59 41             mov    DWORD PTR [esi+0x34],0x415902a0
4157a817: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4157a81e: 89 4e 30                         mov    DWORD PTR [esi+0x30],ecx
4157a821: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157a827: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4157a82a: 89 c8                            mov    eax,ecx
4157a82c: 83 e0 1f                         and    eax,0x1f
4157a82f: 8d 78 ff                         lea    edi,[eax-0x1]
4157a832: c1 ef 05                         shr    edi,0x5
4157a835: 83 e8 01                         sub    eax,0x1
4157a838: ba ff ff ff ff                   mov    edx,0xffffffff
4157a83d: 0f 43 d7                         cmovae edx,edi
4157a840: 89 cf                            mov    edi,ecx
4157a842: c1 ef 05                         shr    edi,0x5
4157a845: 85 c9                            test   ecx,ecx
4157a847: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
4157a84d: 0f 49 cf                         cmovns ecx,edi
4157a850: c1 e1 02                         shl    ecx,0x2
4157a853: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
4157a856: 8b 0c 91                         mov    ecx,DWORD PTR [ecx+edx*4]
4157a859: 0f a3 c1                         bt     ecx,eax
4157a85c: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157a85f: 0f 83 b6 00 00 00                jae    0x4157a91b
4157a865: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157a868: 0f b6 4d 10                      movzx  ecx,BYTE PTR [ebp+0x10]
4157a86c: 8b 10                            mov    edx,DWORD PTR [eax]
4157a86e: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4157a871: c6 46 10 05                      mov    BYTE PTR [esi+0x10],0x5
4157a875: 89 56 18                         mov    DWORD PTR [esi+0x18],edx
4157a878: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
4157a87b: 84 c9                            test   cl,cl
4157a87d: 89 5e 0c                         mov    DWORD PTR [esi+0xc],ebx
4157a880: 75 43                            jne    0x4157a8c5
4157a882: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157a885: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
4157a888: c1 f8 02                         sar    eax,0x2
4157a88b: c6 46 07 05                      mov    BYTE PTR [esi+0x7],0x5
4157a88f: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
4157a892: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4157a895: 85 c9                            test   ecx,ecx
4157a897: 0f 84 45 02 00 00                je     0x4157aae2
4157a89d: 8b 01                            mov    eax,DWORD PTR [ecx]
4157a89f: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157a8a2: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157a8a9: 8d 56 10                         lea    edx,[esi+0x10]
4157a8ac: 8d 7e 07                         lea    edi,[esi+0x7]
4157a8af: 8d 5e 20                         lea    ebx,[esi+0x20]
4157a8b2: 52                               push   edx
4157a8b3: 57                               push   edi
4157a8b4: 53                               push   ebx
4157a8b5: ff d0                            call   eax
4157a8b7: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157a8ba: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157a8bd: 84 c0                            test   al,al
4157a8bf: 0f 84 ce 00 00 00                je     0x4157a993
4157a8c5: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157a8c8: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
4157a8cb: 74 5d                            je     0x4157a92a
4157a8cd: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157a8d0: 85 c0                            test   eax,eax
4157a8d2: 0f 84 ca 00 00 00                je     0x4157a9a2
4157a8d8: 80 38 02                         cmp    BYTE PTR [eax],0x2
4157a8db: 0f 85 d0 00 00 00                jne    0x4157a9b1
4157a8e1: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4157a8e4: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4157a8e7: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4157a8ea: 0f 84 84 01 00 00                je     0x4157aa74
4157a8f0: 0f b6 56 10                      movzx  edx,BYTE PTR [esi+0x10]
4157a8f4: 88 10                            mov    BYTE PTR [eax],dl
4157a8f6: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157a8fb: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157a900: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157a904: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157a90b: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157a912: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4157a916: e9 70 01 00 00                   jmp    0x4157aa8b
4157a91b: c6 07 00                         mov    BYTE PTR [edi],0x0
4157a91e: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157a925: e9 a3 01 00 00                   jmp    0x4157aacd
4157a92a: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157a92d: 50                               push   eax
4157a92e: 83 ec 0c                         sub    esp,0xc
4157a931: 89 e0                            mov    eax,esp
4157a933: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157a937: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157a93c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157a941: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157a945: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157a94c: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157a953: 8b 3b                            mov    edi,DWORD PTR [ebx]
4157a955: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157a958: 88 0f                            mov    BYTE PTR [edi],cl
4157a95a: 88 10                            mov    BYTE PTR [eax],dl
4157a95c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157a961: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157a966: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157a96b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157a970: 8d 48 08                         lea    ecx,[eax+0x8]
4157a973: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157a97a: 52                               push   edx
4157a97b: e8 a0 43 d9 ff                   call   0x4130ed20
4157a980: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157a983: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157a986: 8b 00                            mov    eax,DWORD PTR [eax]
4157a988: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157a98b: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157a98e: e9 dc 00 00 00                   jmp    0x4157aa6f
4157a993: c6 07 00                         mov    BYTE PTR [edi],0x0
4157a996: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157a99d: e9 14 01 00 00                   jmp    0x4157aab6
4157a9a2: c6 07 00                         mov    BYTE PTR [edi],0x0
4157a9a5: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157a9ac: e9 fe 00 00 00                   jmp    0x4157aaaf
4157a9b1: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
4157a9b4: 89 cf                            mov    edi,ecx
4157a9b6: 83 e7 1f                         and    edi,0x1f
4157a9b9: 8d 57 ff                         lea    edx,[edi-0x1]
4157a9bc: c1 ea 05                         shr    edx,0x5
4157a9bf: 83 ef 01                         sub    edi,0x1
4157a9c2: b8 ff ff ff ff                   mov    eax,0xffffffff
4157a9c7: 0f 43 c2                         cmovae eax,edx
4157a9ca: 89 ca                            mov    edx,ecx
4157a9cc: c1 ea 05                         shr    edx,0x5
4157a9cf: 85 c9                            test   ecx,ecx
4157a9d1: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
4157a9d7: 0f 49 ca                         cmovns ecx,edx
4157a9da: c1 e1 02                         shl    ecx,0x2
4157a9dd: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
4157a9e0: 8d 14 81                         lea    edx,[ecx+eax*4]
4157a9e3: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
4157a9e6: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
4157a9e9: 8d 4b 20                         lea    ecx,[ebx+0x20]
4157a9ec: 83 e7 1f                         and    edi,0x1f
4157a9ef: 8d 46 20                         lea    eax,[esi+0x20]
4157a9f2: 57                               push   edi
4157a9f3: 52                               push   edx
4157a9f4: 50                               push   eax
4157a9f5: e8 76 c7 00 00                   call   0x41587170
4157a9fa: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4157a9fd: 0f a3 f8                         bt     eax,edi
4157aa00: 0f 83 9c 00 00 00                jae    0x4157aaa2
4157aa06: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157aa09: 50                               push   eax
4157aa0a: 83 ec 0c                         sub    esp,0xc
4157aa0d: 89 e0                            mov    eax,esp
4157aa0f: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157aa13: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157aa18: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157aa1d: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157aa21: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157aa28: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157aa2f: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
4157aa32: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
4157aa35: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157aa38: 88 0f                            mov    BYTE PTR [edi],cl
4157aa3a: 88 10                            mov    BYTE PTR [eax],dl
4157aa3c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157aa41: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157aa46: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157aa4b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157aa50: 8d 48 08                         lea    ecx,[eax+0x8]
4157aa53: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4157aa5a: 52                               push   edx
4157aa5b: e8 c0 42 d9 ff                   call   0x4130ed20
4157aa60: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157aa63: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157aa66: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157aa69: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157aa6c: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4157aa6f: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
4157aa72: eb 42                            jmp    0x4157aab6
4157aa74: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157aa7b: 8d 56 10                         lea    edx,[esi+0x10]
4157aa7e: 52                               push   edx
4157aa7f: 50                               push   eax
4157aa80: e8 1b fa da ff                   call   0x4132a4a0
4157aa85: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157aa88: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157aa8b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157aa8e: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157aa91: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157aa94: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4157aa97: 83 c0 f0                         add    eax,0xfffffff0
4157aa9a: c6 07 01                         mov    BYTE PTR [edi],0x1
4157aa9d: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4157aaa0: eb 0d                            jmp    0x4157aaaf
4157aaa2: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157aaa5: c6 00 00                         mov    BYTE PTR [eax],0x0
4157aaa8: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
4157aaaf: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157aab6: 8d 4e 18                         lea    ecx,[esi+0x18]
4157aab9: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
4157aabd: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157aac4: 50                               push   eax
4157aac5: e8 56 42 d9 ff                   call   0x4130ed20
4157aaca: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157aacd: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
4157aad0: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157aad6: 89 f8                            mov    eax,edi
4157aad8: 8d 65 f4                         lea    esp,[ebp-0xc]
4157aadb: 5e                               pop    esi
4157aadc: 5f                               pop    edi
4157aadd: 5b                               pop    ebx
4157aade: 5d                               pop    ebp
4157aadf: c2 0c 00                         ret    0xc
4157aae2: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157aae9: e8 be e2 82 00                   call   0x41da8dac
4157aaee: 66 90                            xchg   ax,ax
4157aaf0: 55                               push   ebp
4157aaf1: 83 ec 0c                         sub    esp,0xc
4157aaf4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157aaf7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157aafa: e8 26 f7 a8 00                   call   0x4200a225
4157aaff: 90                               nop
4157ab00: 55                               push   ebp
4157ab01: 83 ec 0c                         sub    esp,0xc
4157ab04: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157ab07: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157ab0a: e8 16 f7 a8 00                   call   0x4200a225
4157ab0f: 90                               nop
4157ab10: 55                               push   ebp
4157ab11: 83 ec 0c                         sub    esp,0xc
4157ab14: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157ab17: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157ab1a: e8 06 f7 a8 00                   call   0x4200a225
4157ab1f: 90                               nop
4157ab20: 55                               push   ebp
4157ab21: 83 ec 0c                         sub    esp,0xc
4157ab24: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157ab27: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157ab2a: 8d 4e 10                         lea    ecx,[esi+0x10]
4157ab2d: e8 7e d5 d2 ff                   call   0x412a80b0
4157ab32: 83 c4 0c                         add    esp,0xc
4157ab35: 5d                               pop    ebp
4157ab36: c3                               ret
```

## putFilteredBoolean · 0x4157acb0 · x86

```asm
4157acb0: 55                               push   ebp
4157acb1: 89 e5                            mov    ebp,esp
4157acb3: 53                               push   ebx
4157acb4: 57                               push   edi
4157acb5: 56                               push   esi
4157acb6: 83 e4 f8                         and    esp,0xfffffff8
4157acb9: 83 ec 40                         sub    esp,0x40
4157acbc: 89 e6                            mov    esi,esp
4157acbe: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
4157acc1: 89 cb                            mov    ebx,ecx
4157acc3: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
4157acc6: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4157accd: 8d 46 30                         lea    eax,[esi+0x30]
4157acd0: c7 46 34 40 00 59 41             mov    DWORD PTR [esi+0x34],0x41590040
4157acd7: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4157acde: 89 4e 30                         mov    DWORD PTR [esi+0x30],ecx
4157ace1: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157ace7: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4157acea: 89 c8                            mov    eax,ecx
4157acec: 83 e0 1f                         and    eax,0x1f
4157acef: 8d 78 ff                         lea    edi,[eax-0x1]
4157acf2: c1 ef 05                         shr    edi,0x5
4157acf5: 83 e8 01                         sub    eax,0x1
4157acf8: ba ff ff ff ff                   mov    edx,0xffffffff
4157acfd: 0f 43 d7                         cmovae edx,edi
4157ad00: 89 cf                            mov    edi,ecx
4157ad02: c1 ef 05                         shr    edi,0x5
4157ad05: 85 c9                            test   ecx,ecx
4157ad07: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
4157ad0d: 0f 49 cf                         cmovns ecx,edi
4157ad10: c1 e1 02                         shl    ecx,0x2
4157ad13: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
4157ad16: 8b 0c 91                         mov    ecx,DWORD PTR [ecx+edx*4]
4157ad19: 0f a3 c1                         bt     ecx,eax
4157ad1c: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157ad1f: 0f 83 b8 00 00 00                jae    0x4157addd
4157ad25: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157ad28: 0f b6 4d 10                      movzx  ecx,BYTE PTR [ebp+0x10]
4157ad2c: 0f b6 00                         movzx  eax,BYTE PTR [eax]
4157ad2f: c6 46 10 04                      mov    BYTE PTR [esi+0x10],0x4
4157ad33: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
4157ad36: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157ad3d: 84 c9                            test   cl,cl
4157ad3f: 89 5e 0c                         mov    DWORD PTR [esi+0xc],ebx
4157ad42: 75 43                            jne    0x4157ad87
4157ad44: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157ad47: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
4157ad4a: c1 f8 02                         sar    eax,0x2
4157ad4d: c6 46 07 05                      mov    BYTE PTR [esi+0x7],0x5
4157ad51: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
4157ad54: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4157ad57: 85 c9                            test   ecx,ecx
4157ad59: 0f 84 45 02 00 00                je     0x4157afa4
4157ad5f: 8b 01                            mov    eax,DWORD PTR [ecx]
4157ad61: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157ad64: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157ad6b: 8d 56 10                         lea    edx,[esi+0x10]
4157ad6e: 8d 7e 07                         lea    edi,[esi+0x7]
4157ad71: 8d 5e 20                         lea    ebx,[esi+0x20]
4157ad74: 52                               push   edx
4157ad75: 57                               push   edi
4157ad76: 53                               push   ebx
4157ad77: ff d0                            call   eax
4157ad79: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157ad7c: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157ad7f: 84 c0                            test   al,al
4157ad81: 0f 84 ce 00 00 00                je     0x4157ae55
4157ad87: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157ad8a: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
4157ad8d: 74 5d                            je     0x4157adec
4157ad8f: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157ad92: 85 c0                            test   eax,eax
4157ad94: 0f 84 ca 00 00 00                je     0x4157ae64
4157ad9a: 80 38 02                         cmp    BYTE PTR [eax],0x2
4157ad9d: 0f 85 d0 00 00 00                jne    0x4157ae73
4157ada3: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4157ada6: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4157ada9: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4157adac: 0f 84 84 01 00 00                je     0x4157af36
4157adb2: 0f b6 56 10                      movzx  edx,BYTE PTR [esi+0x10]
4157adb6: 88 10                            mov    BYTE PTR [eax],dl
4157adb8: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157adbd: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157adc2: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157adc6: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157adcd: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157add4: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4157add8: e9 70 01 00 00                   jmp    0x4157af4d
4157addd: c6 07 00                         mov    BYTE PTR [edi],0x0
4157ade0: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157ade7: e9 a3 01 00 00                   jmp    0x4157af8f
4157adec: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157adef: 50                               push   eax
4157adf0: 83 ec 0c                         sub    esp,0xc
4157adf3: 89 e0                            mov    eax,esp
4157adf5: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157adf9: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157adfe: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157ae03: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157ae07: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157ae0e: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157ae15: 8b 3b                            mov    edi,DWORD PTR [ebx]
4157ae17: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157ae1a: 88 0f                            mov    BYTE PTR [edi],cl
4157ae1c: 88 10                            mov    BYTE PTR [eax],dl
4157ae1e: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157ae23: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157ae28: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157ae2d: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157ae32: 8d 48 08                         lea    ecx,[eax+0x8]
4157ae35: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157ae3c: 52                               push   edx
4157ae3d: e8 de 3e d9 ff                   call   0x4130ed20
4157ae42: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157ae45: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157ae48: 8b 00                            mov    eax,DWORD PTR [eax]
4157ae4a: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157ae4d: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157ae50: e9 dc 00 00 00                   jmp    0x4157af31
4157ae55: c6 07 00                         mov    BYTE PTR [edi],0x0
4157ae58: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157ae5f: e9 14 01 00 00                   jmp    0x4157af78
4157ae64: c6 07 00                         mov    BYTE PTR [edi],0x0
4157ae67: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157ae6e: e9 fe 00 00 00                   jmp    0x4157af71
4157ae73: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
4157ae76: 89 cf                            mov    edi,ecx
4157ae78: 83 e7 1f                         and    edi,0x1f
4157ae7b: 8d 57 ff                         lea    edx,[edi-0x1]
4157ae7e: c1 ea 05                         shr    edx,0x5
4157ae81: 83 ef 01                         sub    edi,0x1
4157ae84: b8 ff ff ff ff                   mov    eax,0xffffffff
4157ae89: 0f 43 c2                         cmovae eax,edx
4157ae8c: 89 ca                            mov    edx,ecx
4157ae8e: c1 ea 05                         shr    edx,0x5
4157ae91: 85 c9                            test   ecx,ecx
4157ae93: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
4157ae99: 0f 49 ca                         cmovns ecx,edx
4157ae9c: c1 e1 02                         shl    ecx,0x2
4157ae9f: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
4157aea2: 8d 14 81                         lea    edx,[ecx+eax*4]
4157aea5: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
4157aea8: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
4157aeab: 8d 4b 20                         lea    ecx,[ebx+0x20]
4157aeae: 83 e7 1f                         and    edi,0x1f
4157aeb1: 8d 46 20                         lea    eax,[esi+0x20]
4157aeb4: 57                               push   edi
4157aeb5: 52                               push   edx
4157aeb6: 50                               push   eax
4157aeb7: e8 b4 c2 00 00                   call   0x41587170
4157aebc: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4157aebf: 0f a3 f8                         bt     eax,edi
4157aec2: 0f 83 9c 00 00 00                jae    0x4157af64
4157aec8: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157aecb: 50                               push   eax
4157aecc: 83 ec 0c                         sub    esp,0xc
4157aecf: 89 e0                            mov    eax,esp
4157aed1: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157aed5: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157aeda: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157aedf: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157aee3: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157aeea: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157aef1: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
4157aef4: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
4157aef7: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157aefa: 88 0f                            mov    BYTE PTR [edi],cl
4157aefc: 88 10                            mov    BYTE PTR [eax],dl
4157aefe: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157af03: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157af08: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157af0d: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157af12: 8d 48 08                         lea    ecx,[eax+0x8]
4157af15: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4157af1c: 52                               push   edx
4157af1d: e8 fe 3d d9 ff                   call   0x4130ed20
4157af22: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157af25: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157af28: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157af2b: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157af2e: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4157af31: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
4157af34: eb 42                            jmp    0x4157af78
4157af36: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157af3d: 8d 56 10                         lea    edx,[esi+0x10]
4157af40: 52                               push   edx
4157af41: 50                               push   eax
4157af42: e8 59 f5 da ff                   call   0x4132a4a0
4157af47: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157af4a: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157af4d: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157af50: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157af53: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157af56: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4157af59: 83 c0 f0                         add    eax,0xfffffff0
4157af5c: c6 07 01                         mov    BYTE PTR [edi],0x1
4157af5f: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4157af62: eb 0d                            jmp    0x4157af71
4157af64: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157af67: c6 00 00                         mov    BYTE PTR [eax],0x0
4157af6a: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
4157af71: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157af78: 8d 4e 18                         lea    ecx,[esi+0x18]
4157af7b: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
4157af7f: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157af86: 50                               push   eax
4157af87: e8 94 3d d9 ff                   call   0x4130ed20
4157af8c: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157af8f: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
4157af92: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157af98: 89 f8                            mov    eax,edi
4157af9a: 8d 65 f4                         lea    esp,[ebp-0xc]
4157af9d: 5e                               pop    esi
4157af9e: 5f                               pop    edi
4157af9f: 5b                               pop    ebx
4157afa0: 5d                               pop    ebp
4157afa1: c2 0c 00                         ret    0xc
4157afa4: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157afab: e8 fc dd 82 00                   call   0x41da8dac
4157afb0: 55                               push   ebp
4157afb1: 83 ec 0c                         sub    esp,0xc
4157afb4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157afb7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157afba: e8 66 f2 a8 00                   call   0x4200a225
4157afbf: 90                               nop
4157afc0: 55                               push   ebp
4157afc1: 83 ec 0c                         sub    esp,0xc
4157afc4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157afc7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157afca: e8 56 f2 a8 00                   call   0x4200a225
4157afcf: 90                               nop
4157afd0: 55                               push   ebp
4157afd1: 83 ec 0c                         sub    esp,0xc
4157afd4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157afd7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157afda: e8 46 f2 a8 00                   call   0x4200a225
4157afdf: 90                               nop
4157afe0: 55                               push   ebp
4157afe1: 83 ec 0c                         sub    esp,0xc
4157afe4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157afe7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157afea: 8d 4e 10                         lea    ecx,[esi+0x10]
4157afed: e8 be d0 d2 ff                   call   0x412a80b0
4157aff2: 83 c4 0c                         add    esp,0xc
4157aff5: 5d                               pop    ebp
4157aff6: c3                               ret
```

## putFilteredReal · 0x4157b880 · x86

```asm
4157b880: 55                               push   ebp
4157b881: 89 e5                            mov    ebp,esp
4157b883: 53                               push   ebx
4157b884: 57                               push   edi
4157b885: 56                               push   esi
4157b886: 83 e4 f8                         and    esp,0xfffffff8
4157b889: 83 ec 40                         sub    esp,0x40
4157b88c: 89 e6                            mov    esi,esp
4157b88e: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
4157b891: 89 cb                            mov    ebx,ecx
4157b893: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
4157b896: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4157b89d: 8d 46 30                         lea    eax,[esi+0x30]
4157b8a0: c7 46 34 70 01 59 41             mov    DWORD PTR [esi+0x34],0x41590170
4157b8a7: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4157b8ae: 89 4e 30                         mov    DWORD PTR [esi+0x30],ecx
4157b8b1: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157b8b7: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4157b8ba: 89 c8                            mov    eax,ecx
4157b8bc: 83 e0 1f                         and    eax,0x1f
4157b8bf: 8d 78 ff                         lea    edi,[eax-0x1]
4157b8c2: c1 ef 05                         shr    edi,0x5
4157b8c5: 83 e8 01                         sub    eax,0x1
4157b8c8: ba ff ff ff ff                   mov    edx,0xffffffff
4157b8cd: 0f 43 d7                         cmovae edx,edi
4157b8d0: 89 cf                            mov    edi,ecx
4157b8d2: c1 ef 05                         shr    edi,0x5
4157b8d5: 85 c9                            test   ecx,ecx
4157b8d7: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
4157b8dd: 0f 49 cf                         cmovns ecx,edi
4157b8e0: c1 e1 02                         shl    ecx,0x2
4157b8e3: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
4157b8e6: 8b 0c 91                         mov    ecx,DWORD PTR [ecx+edx*4]
4157b8e9: 0f a3 c1                         bt     ecx,eax
4157b8ec: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157b8ef: 0f 83 b4 00 00 00                jae    0x4157b9a9
4157b8f5: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157b8f8: 0f b6 4d 10                      movzx  ecx,BYTE PTR [ebp+0x10]
4157b8fc: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
4157b900: c6 46 10 07                      mov    BYTE PTR [esi+0x10],0x7
4157b904: f2 0f 11 46 18                   movsd  QWORD PTR [esi+0x18],xmm0
4157b909: 84 c9                            test   cl,cl
4157b90b: 89 5e 0c                         mov    DWORD PTR [esi+0xc],ebx
4157b90e: 75 43                            jne    0x4157b953
4157b910: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157b913: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
4157b916: c1 f8 02                         sar    eax,0x2
4157b919: c6 46 07 05                      mov    BYTE PTR [esi+0x7],0x5
4157b91d: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
4157b920: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4157b923: 85 c9                            test   ecx,ecx
4157b925: 0f 84 45 02 00 00                je     0x4157bb70
4157b92b: 8b 01                            mov    eax,DWORD PTR [ecx]
4157b92d: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157b930: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157b937: 8d 56 10                         lea    edx,[esi+0x10]
4157b93a: 8d 7e 07                         lea    edi,[esi+0x7]
4157b93d: 8d 5e 20                         lea    ebx,[esi+0x20]
4157b940: 52                               push   edx
4157b941: 57                               push   edi
4157b942: 53                               push   ebx
4157b943: ff d0                            call   eax
4157b945: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157b948: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157b94b: 84 c0                            test   al,al
4157b94d: 0f 84 ce 00 00 00                je     0x4157ba21
4157b953: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157b956: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
4157b959: 74 5d                            je     0x4157b9b8
4157b95b: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157b95e: 85 c0                            test   eax,eax
4157b960: 0f 84 ca 00 00 00                je     0x4157ba30
4157b966: 80 38 02                         cmp    BYTE PTR [eax],0x2
4157b969: 0f 85 d0 00 00 00                jne    0x4157ba3f
4157b96f: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4157b972: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4157b975: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4157b978: 0f 84 84 01 00 00                je     0x4157bb02
4157b97e: 0f b6 56 10                      movzx  edx,BYTE PTR [esi+0x10]
4157b982: 88 10                            mov    BYTE PTR [eax],dl
4157b984: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157b989: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b98e: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157b992: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157b999: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157b9a0: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4157b9a4: e9 70 01 00 00                   jmp    0x4157bb19
4157b9a9: c6 07 00                         mov    BYTE PTR [edi],0x0
4157b9ac: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157b9b3: e9 a3 01 00 00                   jmp    0x4157bb5b
4157b9b8: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157b9bb: 50                               push   eax
4157b9bc: 83 ec 0c                         sub    esp,0xc
4157b9bf: 89 e0                            mov    eax,esp
4157b9c1: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157b9c5: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157b9ca: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b9cf: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157b9d3: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157b9da: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157b9e1: 8b 3b                            mov    edi,DWORD PTR [ebx]
4157b9e3: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157b9e6: 88 0f                            mov    BYTE PTR [edi],cl
4157b9e8: 88 10                            mov    BYTE PTR [eax],dl
4157b9ea: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157b9ef: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157b9f4: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157b9f9: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b9fe: 8d 48 08                         lea    ecx,[eax+0x8]
4157ba01: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157ba08: 52                               push   edx
4157ba09: e8 12 33 d9 ff                   call   0x4130ed20
4157ba0e: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157ba11: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157ba14: 8b 00                            mov    eax,DWORD PTR [eax]
4157ba16: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157ba19: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157ba1c: e9 dc 00 00 00                   jmp    0x4157bafd
4157ba21: c6 07 00                         mov    BYTE PTR [edi],0x0
4157ba24: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157ba2b: e9 14 01 00 00                   jmp    0x4157bb44
4157ba30: c6 07 00                         mov    BYTE PTR [edi],0x0
4157ba33: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157ba3a: e9 fe 00 00 00                   jmp    0x4157bb3d
4157ba3f: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
4157ba42: 89 cf                            mov    edi,ecx
4157ba44: 83 e7 1f                         and    edi,0x1f
4157ba47: 8d 57 ff                         lea    edx,[edi-0x1]
4157ba4a: c1 ea 05                         shr    edx,0x5
4157ba4d: 83 ef 01                         sub    edi,0x1
4157ba50: b8 ff ff ff ff                   mov    eax,0xffffffff
4157ba55: 0f 43 c2                         cmovae eax,edx
4157ba58: 89 ca                            mov    edx,ecx
4157ba5a: c1 ea 05                         shr    edx,0x5
4157ba5d: 85 c9                            test   ecx,ecx
4157ba5f: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
4157ba65: 0f 49 ca                         cmovns ecx,edx
4157ba68: c1 e1 02                         shl    ecx,0x2
4157ba6b: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
4157ba6e: 8d 14 81                         lea    edx,[ecx+eax*4]
4157ba71: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
4157ba74: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
4157ba77: 8d 4b 20                         lea    ecx,[ebx+0x20]
4157ba7a: 83 e7 1f                         and    edi,0x1f
4157ba7d: 8d 46 20                         lea    eax,[esi+0x20]
4157ba80: 57                               push   edi
4157ba81: 52                               push   edx
4157ba82: 50                               push   eax
4157ba83: e8 e8 b6 00 00                   call   0x41587170
4157ba88: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4157ba8b: 0f a3 f8                         bt     eax,edi
4157ba8e: 0f 83 9c 00 00 00                jae    0x4157bb30
4157ba94: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157ba97: 50                               push   eax
4157ba98: 83 ec 0c                         sub    esp,0xc
4157ba9b: 89 e0                            mov    eax,esp
4157ba9d: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4157baa1: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4157baa6: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157baab: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4157baaf: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157bab6: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4157babd: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
4157bac0: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
4157bac3: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157bac6: 88 0f                            mov    BYTE PTR [edi],cl
4157bac8: 88 10                            mov    BYTE PTR [eax],dl
4157baca: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157bacf: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157bad4: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157bad9: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157bade: 8d 48 08                         lea    ecx,[eax+0x8]
4157bae1: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4157bae8: 52                               push   edx
4157bae9: e8 32 32 d9 ff                   call   0x4130ed20
4157baee: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157baf1: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157baf4: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157baf7: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157bafa: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4157bafd: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
4157bb00: eb 42                            jmp    0x4157bb44
4157bb02: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157bb09: 8d 56 10                         lea    edx,[esi+0x10]
4157bb0c: 52                               push   edx
4157bb0d: 50                               push   eax
4157bb0e: e8 8d e9 da ff                   call   0x4132a4a0
4157bb13: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4157bb16: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157bb19: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157bb1c: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157bb1f: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157bb22: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4157bb25: 83 c0 f0                         add    eax,0xfffffff0
4157bb28: c6 07 01                         mov    BYTE PTR [edi],0x1
4157bb2b: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4157bb2e: eb 0d                            jmp    0x4157bb3d
4157bb30: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157bb33: c6 00 00                         mov    BYTE PTR [eax],0x0
4157bb36: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
4157bb3d: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157bb44: 8d 4e 18                         lea    ecx,[esi+0x18]
4157bb47: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
4157bb4b: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157bb52: 50                               push   eax
4157bb53: e8 c8 31 d9 ff                   call   0x4130ed20
4157bb58: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157bb5b: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
4157bb5e: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157bb64: 89 f8                            mov    eax,edi
4157bb66: 8d 65 f4                         lea    esp,[ebp-0xc]
4157bb69: 5e                               pop    esi
4157bb6a: 5f                               pop    edi
4157bb6b: 5b                               pop    ebx
4157bb6c: 5d                               pop    ebp
4157bb6d: c2 0c 00                         ret    0xc
4157bb70: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157bb77: e8 30 d2 82 00                   call   0x41da8dac
4157bb7c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
4157bb80: 55                               push   ebp
4157bb81: 83 ec 0c                         sub    esp,0xc
4157bb84: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157bb87: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157bb8a: e8 96 e6 a8 00                   call   0x4200a225
4157bb8f: 90                               nop
4157bb90: 55                               push   ebp
4157bb91: 83 ec 0c                         sub    esp,0xc
4157bb94: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157bb97: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157bb9a: e8 86 e6 a8 00                   call   0x4200a225
4157bb9f: 90                               nop
4157bba0: 55                               push   ebp
4157bba1: 83 ec 0c                         sub    esp,0xc
4157bba4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157bba7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157bbaa: e8 76 e6 a8 00                   call   0x4200a225
4157bbaf: 90                               nop
4157bbb0: 55                               push   ebp
4157bbb1: 83 ec 0c                         sub    esp,0xc
4157bbb4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157bbb7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157bbba: 8d 4e 10                         lea    ecx,[esi+0x10]
4157bbbd: e8 ee c4 d2 ff                   call   0x412a80b0
4157bbc2: 83 c4 0c                         add    esp,0xc
4157bbc5: 5d                               pop    ebp
4157bbc6: c3                               ret
```

## putFilteredString · 0x4157d5f0 · x86

```asm
4157d5f0: 55                               push   ebp
4157d5f1: 89 e5                            mov    ebp,esp
4157d5f3: 53                               push   ebx
4157d5f4: 57                               push   edi
4157d5f5: 56                               push   esi
4157d5f6: 83 e4 f8                         and    esp,0xfffffff8
4157d5f9: 83 ec 40                         sub    esp,0x40
4157d5fc: 89 e6                            mov    esi,esp
4157d5fe: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
4157d601: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
4157d604: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4157d60b: 8d 46 30                         lea    eax,[esi+0x30]
4157d60e: c7 46 34 50 ff 58 41             mov    DWORD PTR [esi+0x34],0x4158ff50
4157d615: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4157d61c: 89 56 30                         mov    DWORD PTR [esi+0x30],edx
4157d61f: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157d625: 8b 59 1c                         mov    ebx,DWORD PTR [ecx+0x1c]
4157d628: 89 d8                            mov    eax,ebx
4157d62a: 83 e0 1f                         and    eax,0x1f
4157d62d: 8d 78 ff                         lea    edi,[eax-0x1]
4157d630: c1 ef 05                         shr    edi,0x5
4157d633: 83 e8 01                         sub    eax,0x1
4157d636: ba ff ff ff ff                   mov    edx,0xffffffff
4157d63b: 0f 43 d7                         cmovae edx,edi
4157d63e: 89 df                            mov    edi,ebx
4157d640: c1 ef 05                         shr    edi,0x5
4157d643: 85 db                            test   ebx,ebx
4157d645: 8d 9f 00 00 00 38                lea    ebx,[edi+0x38000000]
4157d64b: 0f 49 df                         cmovns ebx,edi
4157d64e: c1 e3 02                         shl    ebx,0x2
4157d651: 03 59 10                         add    ebx,DWORD PTR [ecx+0x10]
4157d654: 8b 14 93                         mov    edx,DWORD PTR [ebx+edx*4]
4157d657: 0f a3 c2                         bt     edx,eax
4157d65a: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157d65d: 0f 83 c8 00 00 00                jae    0x4157d72b
4157d663: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157d666: 89 4e 04                         mov    DWORD PTR [esi+0x4],ecx
4157d669: 0f b6 5d 10                      movzx  ebx,BYTE PTR [ebp+0x10]
4157d66d: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4157d674: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
4157d67b: c6 46 08 03                      mov    BYTE PTR [esi+0x8],0x3
4157d67f: 50                               push   eax
4157d680: e8 cb 99 da ff                   call   0x41327050
4157d685: 83 c4 04                         add    esp,0x4
4157d688: 89 46 10                         mov    DWORD PTR [esi+0x10],eax
4157d68b: 84 db                            test   bl,bl
4157d68d: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
4157d690: 75 43                            jne    0x4157d6d5
4157d692: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157d695: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
4157d698: c1 f8 02                         sar    eax,0x2
4157d69b: c6 46 03 05                      mov    BYTE PTR [esi+0x3],0x5
4157d69f: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
4157d6a2: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4157d6a5: 85 c9                            test   ecx,ecx
4157d6a7: 0f 84 45 02 00 00                je     0x4157d8f2
4157d6ad: 8b 01                            mov    eax,DWORD PTR [ecx]
4157d6af: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157d6b2: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157d6b9: 8d 56 08                         lea    edx,[esi+0x8]
4157d6bc: 8d 7e 03                         lea    edi,[esi+0x3]
4157d6bf: 8d 5e 20                         lea    ebx,[esi+0x20]
4157d6c2: 52                               push   edx
4157d6c3: 57                               push   edi
4157d6c4: 53                               push   ebx
4157d6c5: ff d0                            call   eax
4157d6c7: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157d6ca: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
4157d6cd: 84 c0                            test   al,al
4157d6cf: 0f 84 ce 00 00 00                je     0x4157d7a3
4157d6d5: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157d6d8: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
4157d6db: 74 5d                            je     0x4157d73a
4157d6dd: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157d6e0: 85 c0                            test   eax,eax
4157d6e2: 0f 84 ca 00 00 00                je     0x4157d7b2
4157d6e8: 80 38 02                         cmp    BYTE PTR [eax],0x2
4157d6eb: 0f 85 d0 00 00 00                jne    0x4157d7c1
4157d6f1: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4157d6f4: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4157d6f7: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4157d6fa: 0f 84 84 01 00 00                je     0x4157d884
4157d700: 0f b6 56 08                      movzx  edx,BYTE PTR [esi+0x8]
4157d704: 88 10                            mov    BYTE PTR [eax],dl
4157d706: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
4157d70b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157d710: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
4157d714: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4157d71b: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
4157d722: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4157d726: e9 70 01 00 00                   jmp    0x4157d89b
4157d72b: c6 07 00                         mov    BYTE PTR [edi],0x0
4157d72e: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157d735: e9 a3 01 00 00                   jmp    0x4157d8dd
4157d73a: 89 66 1c                         mov    DWORD PTR [esi+0x1c],esp
4157d73d: 50                               push   eax
4157d73e: 83 ec 0c                         sub    esp,0xc
4157d741: 89 e0                            mov    eax,esp
4157d743: 0f b6 4e 08                      movzx  ecx,BYTE PTR [esi+0x8]
4157d747: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
4157d74c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157d751: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
4157d755: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
4157d75c: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4157d763: 8b 3b                            mov    edi,DWORD PTR [ebx]
4157d765: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157d768: 88 0f                            mov    BYTE PTR [edi],cl
4157d76a: 88 10                            mov    BYTE PTR [eax],dl
4157d76c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157d771: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157d776: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157d77b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157d780: 8d 48 08                         lea    ecx,[eax+0x8]
4157d783: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157d78a: 52                               push   edx
4157d78b: e8 90 15 d9 ff                   call   0x4130ed20
4157d790: 8b 66 1c                         mov    esp,DWORD PTR [esi+0x1c]
4157d793: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
4157d796: 8b 00                            mov    eax,DWORD PTR [eax]
4157d798: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157d79b: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157d79e: e9 dc 00 00 00                   jmp    0x4157d87f
4157d7a3: c6 07 00                         mov    BYTE PTR [edi],0x0
4157d7a6: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157d7ad: e9 14 01 00 00                   jmp    0x4157d8c6
4157d7b2: c6 07 00                         mov    BYTE PTR [edi],0x0
4157d7b5: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4157d7bc: e9 fe 00 00 00                   jmp    0x4157d8bf
4157d7c1: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
4157d7c4: 89 cf                            mov    edi,ecx
4157d7c6: 83 e7 1f                         and    edi,0x1f
4157d7c9: 8d 57 ff                         lea    edx,[edi-0x1]
4157d7cc: c1 ea 05                         shr    edx,0x5
4157d7cf: 83 ef 01                         sub    edi,0x1
4157d7d2: b8 ff ff ff ff                   mov    eax,0xffffffff
4157d7d7: 0f 43 c2                         cmovae eax,edx
4157d7da: 89 ca                            mov    edx,ecx
4157d7dc: c1 ea 05                         shr    edx,0x5
4157d7df: 85 c9                            test   ecx,ecx
4157d7e1: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
4157d7e7: 0f 49 ca                         cmovns ecx,edx
4157d7ea: c1 e1 02                         shl    ecx,0x2
4157d7ed: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
4157d7f0: 8d 14 81                         lea    edx,[ecx+eax*4]
4157d7f3: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
4157d7f6: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
4157d7f9: 8d 4b 20                         lea    ecx,[ebx+0x20]
4157d7fc: 83 e7 1f                         and    edi,0x1f
4157d7ff: 8d 46 20                         lea    eax,[esi+0x20]
4157d802: 57                               push   edi
4157d803: 52                               push   edx
4157d804: 50                               push   eax
4157d805: e8 66 99 00 00                   call   0x41587170
4157d80a: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
4157d80d: 0f a3 f8                         bt     eax,edi
4157d810: 0f 83 9c 00 00 00                jae    0x4157d8b2
4157d816: 89 66 1c                         mov    DWORD PTR [esi+0x1c],esp
4157d819: 50                               push   eax
4157d81a: 83 ec 0c                         sub    esp,0xc
4157d81d: 89 e0                            mov    eax,esp
4157d81f: 0f b6 4e 08                      movzx  ecx,BYTE PTR [esi+0x8]
4157d823: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
4157d828: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157d82d: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
4157d831: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
4157d838: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4157d83f: 8b 56 04                         mov    edx,DWORD PTR [esi+0x4]
4157d842: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
4157d845: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157d848: 88 0f                            mov    BYTE PTR [edi],cl
4157d84a: 88 10                            mov    BYTE PTR [eax],dl
4157d84c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157d851: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157d856: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157d85b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157d860: 8d 48 08                         lea    ecx,[eax+0x8]
4157d863: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4157d86a: 52                               push   edx
4157d86b: e8 b0 14 d9 ff                   call   0x4130ed20
4157d870: 8b 66 1c                         mov    esp,DWORD PTR [esi+0x1c]
4157d873: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4157d876: c6 01 01                         mov    BYTE PTR [ecx],0x1
4157d879: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
4157d87c: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4157d87f: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
4157d882: eb 42                            jmp    0x4157d8c6
4157d884: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157d88b: 8d 56 08                         lea    edx,[esi+0x8]
4157d88e: 52                               push   edx
4157d88f: 50                               push   eax
4157d890: e8 0b cc da ff                   call   0x4132a4a0
4157d895: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
4157d898: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157d89b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4157d89e: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4157d8a1: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4157d8a4: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4157d8a7: 83 c0 f0                         add    eax,0xfffffff0
4157d8aa: c6 07 01                         mov    BYTE PTR [edi],0x1
4157d8ad: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4157d8b0: eb 0d                            jmp    0x4157d8bf
4157d8b2: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157d8b5: c6 00 00                         mov    BYTE PTR [eax],0x0
4157d8b8: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
4157d8bf: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157d8c6: 8d 4e 10                         lea    ecx,[esi+0x10]
4157d8c9: 0f b6 46 08                      movzx  eax,BYTE PTR [esi+0x8]
4157d8cd: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4157d8d4: 50                               push   eax
4157d8d5: e8 46 14 d9 ff                   call   0x4130ed20
4157d8da: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4157d8dd: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
4157d8e0: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157d8e6: 89 f8                            mov    eax,edi
4157d8e8: 8d 65 f4                         lea    esp,[ebp-0xc]
4157d8eb: 5e                               pop    esi
4157d8ec: 5f                               pop    edi
4157d8ed: 5b                               pop    ebx
4157d8ee: 5d                               pop    ebp
4157d8ef: c2 0c 00                         ret    0xc
4157d8f2: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4157d8f9: e8 ae b4 82 00                   call   0x41da8dac
4157d8fe: 66 90                            xchg   ax,ax
4157d900: 55                               push   ebp
4157d901: 83 ec 0c                         sub    esp,0xc
4157d904: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157d907: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157d90a: e8 16 c9 a8 00                   call   0x4200a225
4157d90f: 90                               nop
4157d910: 55                               push   ebp
4157d911: 83 ec 0c                         sub    esp,0xc
4157d914: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157d917: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157d91a: e8 06 c9 a8 00                   call   0x4200a225
4157d91f: 90                               nop
4157d920: 55                               push   ebp
4157d921: 83 ec 0c                         sub    esp,0xc
4157d924: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157d927: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157d92a: e8 f6 c8 a8 00                   call   0x4200a225
4157d92f: 90                               nop
4157d930: 55                               push   ebp
4157d931: 83 ec 0c                         sub    esp,0xc
4157d934: 8d 75 c4                         lea    esi,[ebp-0x3c]
4157d937: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4157d93a: 8d 4e 08                         lea    ecx,[esi+0x8]
4157d93d: e8 6e a7 d2 ff                   call   0x412a80b0
4157d942: 83 c4 0c                         add    esp,0xc
4157d945: 5d                               pop    ebp
4157d946: c3                               ret
```

## filterKey · 0x415868b0 · x86

```asm
415868b0: 55                               push   ebp
415868b1: 89 e5                            mov    ebp,esp
415868b3: 53                               push   ebx
415868b4: 57                               push   edi
415868b5: 56                               push   esi
415868b6: 83 e4 f8                         and    esp,0xfffffff8
415868b9: 83 ec 48                         sub    esp,0x48
415868bc: 89 e6                            mov    esi,esp
415868be: 89 6e 30                         mov    DWORD PTR [esi+0x30],ebp
415868c1: 89 cf                            mov    edi,ecx
415868c3: 89 66 34                         mov    DWORD PTR [esi+0x34],esp
415868c6: c7 46 40 ff ff ff ff             mov    DWORD PTR [esi+0x40],0xffffffff
415868cd: 8d 46 38                         lea    eax,[esi+0x38]
415868d0: c7 46 3c 10 00 59 41             mov    DWORD PTR [esi+0x3c],0x41590010
415868d7: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
415868de: 89 4e 38                         mov    DWORD PTR [esi+0x38],ecx
415868e1: 64 a3 00 00 00 00                mov    fs:0x0,eax
415868e7: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
415868ee: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
415868f5: c6 46 10 03                      mov    BYTE PTR [esi+0x10],0x3
415868f9: ff 75 08                         push   DWORD PTR [ebp+0x8]
415868fc: e8 4f 07 da ff                   call   0x41327050
41586901: 83 c4 04                         add    esp,0x4
41586904: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
41586907: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
4158690a: 2b 47 04                         sub    eax,DWORD PTR [edi+0x4]
4158690d: c1 f8 02                         sar    eax,0x2
41586910: c6 46 07 04                      mov    BYTE PTR [esi+0x7],0x4
41586914: 89 46 28                         mov    DWORD PTR [esi+0x28],eax
41586917: 89 7e 08                         mov    DWORD PTR [esi+0x8],edi
4158691a: 8b 4f 5c                         mov    ecx,DWORD PTR [edi+0x5c]
4158691d: 85 c9                            test   ecx,ecx
4158691f: 0f 84 f0 00 00 00                je     0x41586a15
41586925: 8b 01                            mov    eax,DWORD PTR [ecx]
41586927: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4158692a: c7 46 40 02 00 00 00             mov    DWORD PTR [esi+0x40],0x2
41586931: 8d 56 10                         lea    edx,[esi+0x10]
41586934: 8d 7e 07                         lea    edi,[esi+0x7]
41586937: 8d 5e 28                         lea    ebx,[esi+0x28]
4158693a: 52                               push   edx
4158693b: 57                               push   edi
4158693c: 53                               push   ebx
4158693d: ff d0                            call   eax
4158693f: 88 46 06                         mov    BYTE PTR [esi+0x6],al
41586942: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41586945: 8d 48 20                         lea    ecx,[eax+0x20]
41586948: 8d 46 06                         lea    eax,[esi+0x6]
4158694b: 50                               push   eax
4158694c: e8 8f 3d ff ff                   call   0x4157a6e0
41586951: 80 7e 06 00                      cmp    BYTE PTR [esi+0x6],0x0
41586955: 0f 84 91 00 00 00                je     0x415869ec
4158695b: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4158695e: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41586961: 83 78 fc 00                      cmp    DWORD PTR [eax-0x4],0x0
41586965: 0f 84 81 00 00 00                je     0x415869ec
4158696b: 89 66 24                         mov    DWORD PTR [esi+0x24],esp
4158696e: 50                               push   eax
4158696f: 83 ec 0c                         sub    esp,0xc
41586972: 89 e1                            mov    ecx,esp
41586974: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41586977: 83 c0 68                         add    eax,0x68
4158697a: 89 4e 0c                         mov    DWORD PTR [esi+0xc],ecx
4158697d: 50                               push   eax
4158697e: e8 5d 0b d9 ff                   call   0x413174e0
41586983: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41586986: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41586989: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4158698c: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4158698f: c7 46 40 03 00 00 00             mov    DWORD PTR [esi+0x40],0x3
41586996: ff 75 08                         push   DWORD PTR [ebp+0x8]
41586999: 8d 46 28                         lea    eax,[esi+0x28]
4158699c: 50                               push   eax
4158699d: e8 be b7 d8 ff                   call   0x41312160
415869a2: 8b 7e 28                         mov    edi,DWORD PTR [esi+0x28]
415869a5: 0f b6 47 28                      movzx  eax,BYTE PTR [edi+0x28]
415869a9: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
415869ac: 0f b6 0a                         movzx  ecx,BYTE PTR [edx]
415869af: 88 4f 28                         mov    BYTE PTR [edi+0x28],cl
415869b2: 88 02                            mov    BYTE PTR [edx],al
415869b4: 89 d1                            mov    ecx,edx
415869b6: 83 c1 08                         add    ecx,0x8
415869b9: f2 0f 10 47 30                   movsd  xmm0,QWORD PTR [edi+0x30]
415869be: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
415869c3: 89 7e 20                         mov    DWORD PTR [esi+0x20],edi
415869c6: f2 0f 11 4f 30                   movsd  QWORD PTR [edi+0x30],xmm1
415869cb: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
415869d0: c7 46 40 00 00 00 00             mov    DWORD PTR [esi+0x40],0x0
415869d7: 50                               push   eax
415869d8: e8 43 83 d8 ff                   call   0x4130ed20
415869dd: 8b 66 24                         mov    esp,DWORD PTR [esi+0x24]
415869e0: 8b 4e 20                         mov    ecx,DWORD PTR [esi+0x20]
415869e3: 83 c1 28                         add    ecx,0x28
415869e6: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
415869e9: 89 48 30                         mov    DWORD PTR [eax+0x30],ecx
415869ec: 8d 4e 18                         lea    ecx,[esi+0x18]
415869ef: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
415869f3: c7 46 40 01 00 00 00             mov    DWORD PTR [esi+0x40],0x1
415869fa: 50                               push   eax
415869fb: e8 20 83 d8 ff                   call   0x4130ed20
41586a00: 8b 46 38                         mov    eax,DWORD PTR [esi+0x38]
41586a03: 64 a3 00 00 00 00                mov    fs:0x0,eax
41586a09: b0 01                            mov    al,0x1
41586a0b: 8d 65 f4                         lea    esp,[ebp-0xc]
41586a0e: 5e                               pop    esi
41586a0f: 5f                               pop    edi
41586a10: 5b                               pop    ebx
41586a11: 5d                               pop    ebp
41586a12: c2 04 00                         ret    0x4
41586a15: c7 46 40 02 00 00 00             mov    DWORD PTR [esi+0x40],0x2
41586a1c: e8 8b 23 82 00                   call   0x41da8dac
41586a21: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41586a30: 55                               push   ebp
41586a31: 83 ec 0c                         sub    esp,0xc
41586a34: 8d 75 bc                         lea    esi,[ebp-0x44]
41586a37: 8b 6e 30                         mov    ebp,DWORD PTR [esi+0x30]
41586a3a: 8d 4e 10                         lea    ecx,[esi+0x10]
41586a3d: e8 6e 16 d2 ff                   call   0x412a80b0
41586a42: 83 c4 0c                         add    esp,0xc
41586a45: 5d                               pop    ebp
41586a46: c3                               ret
41586a47: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
41586a50: 55                               push   ebp
41586a51: 83 ec 0c                         sub    esp,0xc
41586a54: 8d 75 bc                         lea    esi,[ebp-0x44]
41586a57: 8b 6e 30                         mov    ebp,DWORD PTR [esi+0x30]
41586a5a: e8 c6 37 a8 00                   call   0x4200a225
41586a5f: 90                               nop
41586a60: 55                               push   ebp
41586a61: 83 ec 0c                         sub    esp,0xc
41586a64: 8d 75 bc                         lea    esi,[ebp-0x44]
41586a67: 8b 6e 30                         mov    ebp,DWORD PTR [esi+0x30]
41586a6a: 8b 4e 0c                         mov    ecx,DWORD PTR [esi+0xc]
41586a6d: e8 3e 16 d2 ff                   call   0x412a80b0
41586a72: 83 c4 0c                         add    esp,0xc
41586a75: 5d                               pop    ebp
41586a76: c3                               ret
41586a77: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
41586a80: 55                               push   ebp
41586a81: 83 ec 0c                         sub    esp,0xc
41586a84: 8d 75 bc                         lea    esi,[ebp-0x44]
41586a87: 8b 6e 30                         mov    ebp,DWORD PTR [esi+0x30]
41586a8a: e8 96 37 a8 00                   call   0x4200a225
```

## putFilteredContainer · 0x41586e20 · x86

```asm
41586e20: 55                               push   ebp
41586e21: 89 e5                            mov    ebp,esp
41586e23: 53                               push   ebx
41586e24: 57                               push   edi
41586e25: 56                               push   esi
41586e26: 83 e4 f8                         and    esp,0xfffffff8
41586e29: 83 ec 40                         sub    esp,0x40
41586e2c: 89 e6                            mov    esi,esp
41586e2e: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
41586e31: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
41586e34: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
41586e3b: 8d 46 30                         lea    eax,[esi+0x30]
41586e3e: c7 46 34 f0 ff 58 41             mov    DWORD PTR [esi+0x34],0x4158fff0
41586e45: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41586e4c: 89 56 30                         mov    DWORD PTR [esi+0x30],edx
41586e4f: 64 a3 00 00 00 00                mov    fs:0x0,eax
41586e55: 8b 59 1c                         mov    ebx,DWORD PTR [ecx+0x1c]
41586e58: 89 d8                            mov    eax,ebx
41586e5a: 83 e0 1f                         and    eax,0x1f
41586e5d: 8d 78 ff                         lea    edi,[eax-0x1]
41586e60: c1 ef 05                         shr    edi,0x5
41586e63: 83 e8 01                         sub    eax,0x1
41586e66: ba ff ff ff ff                   mov    edx,0xffffffff
41586e6b: 0f 43 d7                         cmovae edx,edi
41586e6e: 89 df                            mov    edi,ebx
41586e70: c1 ef 05                         shr    edi,0x5
41586e73: 85 db                            test   ebx,ebx
41586e75: 8d 9f 00 00 00 38                lea    ebx,[edi+0x38000000]
41586e7b: 0f 49 df                         cmovns ebx,edi
41586e7e: c1 e3 02                         shl    ebx,0x2
41586e81: 03 59 10                         add    ebx,DWORD PTR [ecx+0x10]
41586e84: 8b 14 93                         mov    edx,DWORD PTR [ebx+edx*4]
41586e87: 0f a3 c2                         bt     edx,eax
41586e8a: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41586e8d: 0f 83 b9 00 00 00                jae    0x41586f4c
41586e93: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
41586e96: 89 4e 04                         mov    DWORD PTR [esi+0x4],ecx
41586e99: 0f b6 5d 10                      movzx  ebx,BYTE PTR [ebp+0x10]
41586e9d: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41586ea0: 88 46 08                         mov    BYTE PTR [esi+0x8],al
41586ea3: 8d 4e 10                         lea    ecx,[esi+0x10]
41586ea6: 50                               push   eax
41586ea7: e8 54 15 fc ff                   call   0x41548400
41586eac: 84 db                            test   bl,bl
41586eae: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
41586eb1: 75 43                            jne    0x41586ef6
41586eb3: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41586eb6: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
41586eb9: c1 f8 02                         sar    eax,0x2
41586ebc: c6 46 03 05                      mov    BYTE PTR [esi+0x3],0x5
41586ec0: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
41586ec3: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
41586ec6: 85 c9                            test   ecx,ecx
41586ec8: 0f 84 45 02 00 00                je     0x41587113
41586ece: 8b 01                            mov    eax,DWORD PTR [ecx]
41586ed0: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41586ed3: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
41586eda: 8d 56 08                         lea    edx,[esi+0x8]
41586edd: 8d 7e 03                         lea    edi,[esi+0x3]
41586ee0: 8d 5e 20                         lea    ebx,[esi+0x20]
41586ee3: 52                               push   edx
41586ee4: 57                               push   edi
41586ee5: 53                               push   ebx
41586ee6: ff d0                            call   eax
41586ee8: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41586eeb: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
41586eee: 84 c0                            test   al,al
41586ef0: 0f 84 ce 00 00 00                je     0x41586fc4
41586ef6: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41586ef9: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
41586efc: 74 5d                            je     0x41586f5b
41586efe: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41586f01: 85 c0                            test   eax,eax
41586f03: 0f 84 ca 00 00 00                je     0x41586fd3
41586f09: 80 38 02                         cmp    BYTE PTR [eax],0x2
41586f0c: 0f 85 d0 00 00 00                jne    0x41586fe2
41586f12: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
41586f15: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
41586f18: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
41586f1b: 0f 84 84 01 00 00                je     0x415870a5
41586f21: 0f b6 56 08                      movzx  edx,BYTE PTR [esi+0x8]
41586f25: 88 10                            mov    BYTE PTR [eax],dl
41586f27: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
41586f2c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41586f31: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
41586f35: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
41586f3c: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
41586f43: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
41586f47: e9 70 01 00 00                   jmp    0x415870bc
41586f4c: c6 07 00                         mov    BYTE PTR [edi],0x0
41586f4f: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
41586f56: e9 a3 01 00 00                   jmp    0x415870fe
41586f5b: 89 66 1c                         mov    DWORD PTR [esi+0x1c],esp
41586f5e: 50                               push   eax
41586f5f: 83 ec 0c                         sub    esp,0xc
41586f62: 89 e0                            mov    eax,esp
41586f64: 0f b6 4e 08                      movzx  ecx,BYTE PTR [esi+0x8]
41586f68: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
41586f6d: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41586f72: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
41586f76: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
41586f7d: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
41586f84: 8b 3b                            mov    edi,DWORD PTR [ebx]
41586f86: 0f b6 17                         movzx  edx,BYTE PTR [edi]
41586f89: 88 0f                            mov    BYTE PTR [edi],cl
41586f8b: 88 10                            mov    BYTE PTR [eax],dl
41586f8d: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
41586f92: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
41586f97: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
41586f9c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41586fa1: 8d 48 08                         lea    ecx,[eax+0x8]
41586fa4: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
41586fab: 52                               push   edx
41586fac: e8 6f 7d d8 ff                   call   0x4130ed20
41586fb1: 8b 66 1c                         mov    esp,DWORD PTR [esi+0x1c]
41586fb4: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
41586fb7: 8b 00                            mov    eax,DWORD PTR [eax]
41586fb9: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41586fbc: c6 01 01                         mov    BYTE PTR [ecx],0x1
41586fbf: e9 dc 00 00 00                   jmp    0x415870a0
41586fc4: c6 07 00                         mov    BYTE PTR [edi],0x0
41586fc7: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
41586fce: e9 14 01 00 00                   jmp    0x415870e7
41586fd3: c6 07 00                         mov    BYTE PTR [edi],0x0
41586fd6: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
41586fdd: e9 fe 00 00 00                   jmp    0x415870e0
41586fe2: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
41586fe5: 89 cf                            mov    edi,ecx
41586fe7: 83 e7 1f                         and    edi,0x1f
41586fea: 8d 57 ff                         lea    edx,[edi-0x1]
41586fed: c1 ea 05                         shr    edx,0x5
41586ff0: 83 ef 01                         sub    edi,0x1
41586ff3: b8 ff ff ff ff                   mov    eax,0xffffffff
41586ff8: 0f 43 c2                         cmovae eax,edx
41586ffb: 89 ca                            mov    edx,ecx
41586ffd: c1 ea 05                         shr    edx,0x5
41587000: 85 c9                            test   ecx,ecx
41587002: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
41587008: 0f 49 ca                         cmovns ecx,edx
4158700b: c1 e1 02                         shl    ecx,0x2
4158700e: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
41587011: 8d 14 81                         lea    edx,[ecx+eax*4]
41587014: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
41587017: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
4158701a: 8d 4b 20                         lea    ecx,[ebx+0x20]
4158701d: 83 e7 1f                         and    edi,0x1f
41587020: 8d 46 20                         lea    eax,[esi+0x20]
41587023: 57                               push   edi
41587024: 52                               push   edx
41587025: 50                               push   eax
41587026: e8 45 01 00 00                   call   0x41587170
4158702b: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
4158702e: 0f a3 f8                         bt     eax,edi
41587031: 0f 83 9c 00 00 00                jae    0x415870d3
41587037: 89 66 1c                         mov    DWORD PTR [esi+0x1c],esp
4158703a: 50                               push   eax
4158703b: 83 ec 0c                         sub    esp,0xc
4158703e: 89 e0                            mov    eax,esp
41587040: 0f b6 4e 08                      movzx  ecx,BYTE PTR [esi+0x8]
41587044: f2 0f 10 46 10                   movsd  xmm0,QWORD PTR [esi+0x10]
41587049: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158704e: c6 46 08 00                      mov    BYTE PTR [esi+0x8],0x0
41587052: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
41587059: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
41587060: 8b 56 04                         mov    edx,DWORD PTR [esi+0x4]
41587063: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
41587066: 0f b6 17                         movzx  edx,BYTE PTR [edi]
41587069: 88 0f                            mov    BYTE PTR [edi],cl
4158706b: 88 10                            mov    BYTE PTR [eax],dl
4158706d: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
41587072: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
41587077: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4158707c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41587081: 8d 48 08                         lea    ecx,[eax+0x8]
41587084: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4158708b: 52                               push   edx
4158708c: e8 8f 7c d8 ff                   call   0x4130ed20
41587091: 8b 66 1c                         mov    esp,DWORD PTR [esi+0x1c]
41587094: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41587097: c6 01 01                         mov    BYTE PTR [ecx],0x1
4158709a: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
4158709d: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
415870a0: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
415870a3: eb 42                            jmp    0x415870e7
415870a5: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
415870ac: 8d 56 08                         lea    edx,[esi+0x8]
415870af: 52                               push   edx
415870b0: 50                               push   eax
415870b1: e8 ea 33 da ff                   call   0x4132a4a0
415870b6: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
415870b9: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415870bc: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415870bf: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
415870c2: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
415870c5: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
415870c8: 83 c0 f0                         add    eax,0xfffffff0
415870cb: c6 07 01                         mov    BYTE PTR [edi],0x1
415870ce: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
415870d1: eb 0d                            jmp    0x415870e0
415870d3: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
415870d6: c6 00 00                         mov    BYTE PTR [eax],0x0
415870d9: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
415870e0: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
415870e7: 8d 4e 10                         lea    ecx,[esi+0x10]
415870ea: 0f b6 46 08                      movzx  eax,BYTE PTR [esi+0x8]
415870ee: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
415870f5: 50                               push   eax
415870f6: e8 25 7c d8 ff                   call   0x4130ed20
415870fb: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415870fe: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
41587101: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587107: 89 f8                            mov    eax,edi
41587109: 8d 65 f4                         lea    esp,[ebp-0xc]
4158710c: 5e                               pop    esi
4158710d: 5f                               pop    edi
4158710e: 5b                               pop    ebx
4158710f: 5d                               pop    ebp
41587110: c2 0c 00                         ret    0xc
41587113: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4158711a: e8 8d 1c 82 00                   call   0x41da8dac
4158711f: 90                               nop
41587120: 55                               push   ebp
41587121: 83 ec 0c                         sub    esp,0xc
41587124: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587127: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158712a: e8 f6 30 a8 00                   call   0x4200a225
4158712f: 90                               nop
41587130: 55                               push   ebp
41587131: 83 ec 0c                         sub    esp,0xc
41587134: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587137: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158713a: e8 e6 30 a8 00                   call   0x4200a225
4158713f: 90                               nop
41587140: 55                               push   ebp
41587141: 83 ec 0c                         sub    esp,0xc
41587144: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587147: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158714a: e8 d6 30 a8 00                   call   0x4200a225
4158714f: 90                               nop
41587150: 55                               push   ebp
41587151: 83 ec 0c                         sub    esp,0xc
41587154: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587157: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158715a: 8d 4e 08                         lea    ecx,[esi+0x8]
4158715d: e8 4e 0f d2 ff                   call   0x412a80b0
41587162: 83 c4 0c                         add    esp,0xc
41587165: 5d                               pop    ebp
41587166: c3                               ret
```

## putFilteredUnsigned · 0x41587620 · x86

```asm
41587620: 55                               push   ebp
41587621: 89 e5                            mov    ebp,esp
41587623: 53                               push   ebx
41587624: 57                               push   edi
41587625: 56                               push   esi
41587626: 83 e4 f8                         and    esp,0xfffffff8
41587629: 83 ec 40                         sub    esp,0x40
4158762c: 89 e6                            mov    esi,esp
4158762e: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
41587631: 89 cb                            mov    ebx,ecx
41587633: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
41587636: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4158763d: 8d 46 30                         lea    eax,[esi+0x30]
41587640: c7 46 34 40 01 59 41             mov    DWORD PTR [esi+0x34],0x41590140
41587647: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158764e: 89 4e 30                         mov    DWORD PTR [esi+0x30],ecx
41587651: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587657: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4158765a: 89 c8                            mov    eax,ecx
4158765c: 83 e0 1f                         and    eax,0x1f
4158765f: 8d 78 ff                         lea    edi,[eax-0x1]
41587662: c1 ef 05                         shr    edi,0x5
41587665: 83 e8 01                         sub    eax,0x1
41587668: ba ff ff ff ff                   mov    edx,0xffffffff
4158766d: 0f 43 d7                         cmovae edx,edi
41587670: 89 cf                            mov    edi,ecx
41587672: c1 ef 05                         shr    edi,0x5
41587675: 85 c9                            test   ecx,ecx
41587677: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
4158767d: 0f 49 cf                         cmovns ecx,edi
41587680: c1 e1 02                         shl    ecx,0x2
41587683: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
41587686: 8b 0c 91                         mov    ecx,DWORD PTR [ecx+edx*4]
41587689: 0f a3 c1                         bt     ecx,eax
4158768c: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158768f: 0f 83 b6 00 00 00                jae    0x4158774b
41587695: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
41587698: 0f b6 4d 10                      movzx  ecx,BYTE PTR [ebp+0x10]
4158769c: 8b 10                            mov    edx,DWORD PTR [eax]
4158769e: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
415876a1: c6 46 10 06                      mov    BYTE PTR [esi+0x10],0x6
415876a5: 89 56 18                         mov    DWORD PTR [esi+0x18],edx
415876a8: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
415876ab: 84 c9                            test   cl,cl
415876ad: 89 5e 0c                         mov    DWORD PTR [esi+0xc],ebx
415876b0: 75 43                            jne    0x415876f5
415876b2: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415876b5: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
415876b8: c1 f8 02                         sar    eax,0x2
415876bb: c6 46 07 05                      mov    BYTE PTR [esi+0x7],0x5
415876bf: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
415876c2: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
415876c5: 85 c9                            test   ecx,ecx
415876c7: 0f 84 45 02 00 00                je     0x41587912
415876cd: 8b 01                            mov    eax,DWORD PTR [ecx]
415876cf: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
415876d2: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
415876d9: 8d 56 10                         lea    edx,[esi+0x10]
415876dc: 8d 7e 07                         lea    edi,[esi+0x7]
415876df: 8d 5e 20                         lea    ebx,[esi+0x20]
415876e2: 52                               push   edx
415876e3: 57                               push   edi
415876e4: 53                               push   ebx
415876e5: ff d0                            call   eax
415876e7: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415876ea: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
415876ed: 84 c0                            test   al,al
415876ef: 0f 84 ce 00 00 00                je     0x415877c3
415876f5: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415876f8: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
415876fb: 74 5d                            je     0x4158775a
415876fd: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41587700: 85 c0                            test   eax,eax
41587702: 0f 84 ca 00 00 00                je     0x415877d2
41587708: 80 38 02                         cmp    BYTE PTR [eax],0x2
4158770b: 0f 85 d0 00 00 00                jne    0x415877e1
41587711: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
41587714: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
41587717: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4158771a: 0f 84 84 01 00 00                je     0x415878a4
41587720: 0f b6 56 10                      movzx  edx,BYTE PTR [esi+0x10]
41587724: 88 10                            mov    BYTE PTR [eax],dl
41587726: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4158772b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41587730: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41587734: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4158773b: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41587742: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
41587746: e9 70 01 00 00                   jmp    0x415878bb
4158774b: c6 07 00                         mov    BYTE PTR [edi],0x0
4158774e: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
41587755: e9 a3 01 00 00                   jmp    0x415878fd
4158775a: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4158775d: 50                               push   eax
4158775e: 83 ec 0c                         sub    esp,0xc
41587761: 89 e0                            mov    eax,esp
41587763: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
41587767: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4158776c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41587771: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41587775: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158777c: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
41587783: 8b 3b                            mov    edi,DWORD PTR [ebx]
41587785: 0f b6 17                         movzx  edx,BYTE PTR [edi]
41587788: 88 0f                            mov    BYTE PTR [edi],cl
4158778a: 88 10                            mov    BYTE PTR [eax],dl
4158778c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
41587791: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
41587796: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4158779b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
415877a0: 8d 48 08                         lea    ecx,[eax+0x8]
415877a3: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
415877aa: 52                               push   edx
415877ab: e8 70 75 d8 ff                   call   0x4130ed20
415877b0: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
415877b3: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
415877b6: 8b 00                            mov    eax,DWORD PTR [eax]
415877b8: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
415877bb: c6 01 01                         mov    BYTE PTR [ecx],0x1
415877be: e9 dc 00 00 00                   jmp    0x4158789f
415877c3: c6 07 00                         mov    BYTE PTR [edi],0x0
415877c6: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
415877cd: e9 14 01 00 00                   jmp    0x415878e6
415877d2: c6 07 00                         mov    BYTE PTR [edi],0x0
415877d5: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
415877dc: e9 fe 00 00 00                   jmp    0x415878df
415877e1: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
415877e4: 89 cf                            mov    edi,ecx
415877e6: 83 e7 1f                         and    edi,0x1f
415877e9: 8d 57 ff                         lea    edx,[edi-0x1]
415877ec: c1 ea 05                         shr    edx,0x5
415877ef: 83 ef 01                         sub    edi,0x1
415877f2: b8 ff ff ff ff                   mov    eax,0xffffffff
415877f7: 0f 43 c2                         cmovae eax,edx
415877fa: 89 ca                            mov    edx,ecx
415877fc: c1 ea 05                         shr    edx,0x5
415877ff: 85 c9                            test   ecx,ecx
41587801: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
41587807: 0f 49 ca                         cmovns ecx,edx
4158780a: c1 e1 02                         shl    ecx,0x2
4158780d: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
41587810: 8d 14 81                         lea    edx,[ecx+eax*4]
41587813: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
41587816: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
41587819: 8d 4b 20                         lea    ecx,[ebx+0x20]
4158781c: 83 e7 1f                         and    edi,0x1f
4158781f: 8d 46 20                         lea    eax,[esi+0x20]
41587822: 57                               push   edi
41587823: 52                               push   edx
41587824: 50                               push   eax
41587825: e8 46 f9 ff ff                   call   0x41587170
4158782a: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4158782d: 0f a3 f8                         bt     eax,edi
41587830: 0f 83 9c 00 00 00                jae    0x415878d2
41587836: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
41587839: 50                               push   eax
4158783a: 83 ec 0c                         sub    esp,0xc
4158783d: 89 e0                            mov    eax,esp
4158783f: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
41587843: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
41587848: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158784d: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41587851: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41587858: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4158785f: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
41587862: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
41587865: 0f b6 17                         movzx  edx,BYTE PTR [edi]
41587868: 88 0f                            mov    BYTE PTR [edi],cl
4158786a: 88 10                            mov    BYTE PTR [eax],dl
4158786c: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
41587871: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
41587876: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4158787b: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
41587880: 8d 48 08                         lea    ecx,[eax+0x8]
41587883: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4158788a: 52                               push   edx
4158788b: e8 90 74 d8 ff                   call   0x4130ed20
41587890: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
41587893: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41587896: c6 01 01                         mov    BYTE PTR [ecx],0x1
41587899: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4158789c: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4158789f: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
415878a2: eb 42                            jmp    0x415878e6
415878a4: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
415878ab: 8d 56 10                         lea    edx,[esi+0x10]
415878ae: 52                               push   edx
415878af: 50                               push   eax
415878b0: e8 eb 2b da ff                   call   0x4132a4a0
415878b5: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
415878b8: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415878bb: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415878be: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
415878c1: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
415878c4: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
415878c7: 83 c0 f0                         add    eax,0xfffffff0
415878ca: c6 07 01                         mov    BYTE PTR [edi],0x1
415878cd: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
415878d0: eb 0d                            jmp    0x415878df
415878d2: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
415878d5: c6 00 00                         mov    BYTE PTR [eax],0x0
415878d8: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
415878df: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
415878e6: 8d 4e 18                         lea    ecx,[esi+0x18]
415878e9: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
415878ed: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
415878f4: 50                               push   eax
415878f5: e8 26 74 d8 ff                   call   0x4130ed20
415878fa: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415878fd: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
41587900: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587906: 89 f8                            mov    eax,edi
41587908: 8d 65 f4                         lea    esp,[ebp-0xc]
4158790b: 5e                               pop    esi
4158790c: 5f                               pop    edi
4158790d: 5b                               pop    ebx
4158790e: 5d                               pop    ebp
4158790f: c2 0c 00                         ret    0xc
41587912: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
41587919: e8 8e 14 82 00                   call   0x41da8dac
4158791e: 66 90                            xchg   ax,ax
41587920: 55                               push   ebp
41587921: 83 ec 0c                         sub    esp,0xc
41587924: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587927: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158792a: e8 f6 28 a8 00                   call   0x4200a225
4158792f: 90                               nop
41587930: 55                               push   ebp
41587931: 83 ec 0c                         sub    esp,0xc
41587934: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587937: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158793a: e8 e6 28 a8 00                   call   0x4200a225
4158793f: 90                               nop
41587940: 55                               push   ebp
41587941: 83 ec 0c                         sub    esp,0xc
41587944: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587947: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158794a: e8 d6 28 a8 00                   call   0x4200a225
4158794f: 90                               nop
41587950: 55                               push   ebp
41587951: 83 ec 0c                         sub    esp,0xc
41587954: 8d 75 c4                         lea    esi,[ebp-0x3c]
41587957: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158795a: 8d 4e 10                         lea    ecx,[esi+0x10]
4158795d: e8 4e 07 d2 ff                   call   0x412a80b0
41587962: 83 c4 0c                         add    esp,0xc
41587965: 5d                               pop    ebp
41587966: c3                               ret
```

## initializeFilteredReader · 0x41587bc0 · x86

```asm
41587bc0: 55                               push   ebp
41587bc1: 89 e5                            mov    ebp,esp
41587bc3: 53                               push   ebx
41587bc4: 57                               push   edi
41587bc5: 56                               push   esi
41587bc6: 83 ec 2c                         sub    esp,0x2c
41587bc9: 89 ca                            mov    edx,ecx
41587bcb: 8d 75 08                         lea    esi,[ebp+0x8]
41587bce: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41587bd1: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41587bd8: 8d 45 e8                         lea    eax,[ebp-0x18]
41587bdb: c7 45 ec 90 00 59 41             mov    DWORD PTR [ebp-0x14],0x41590090
41587be2: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41587be9: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
41587bec: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587bf2: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41587bf5: 89 02                            mov    DWORD PTR [edx],eax
41587bf7: 8d 42 04                         lea    eax,[edx+0x4]
41587bfa: 89 45 c8                         mov    DWORD PTR [ebp-0x38],eax
41587bfd: 8d 7a 10                         lea    edi,[edx+0x10]
41587c00: c7 42 5c 00 00 00 00             mov    DWORD PTR [edx+0x5c],0x0
41587c07: 0f 57 c0                         xorps  xmm0,xmm0
41587c0a: 0f 11 42 24                      movups XMMWORD PTR [edx+0x24],xmm0
41587c0e: 0f 11 42 14                      movups XMMWORD PTR [edx+0x14],xmm0
41587c12: 0f 11 42 04                      movups XMMWORD PTR [edx+0x4],xmm0
41587c16: c6 42 34 00                      mov    BYTE PTR [edx+0x34],0x0
41587c1a: 8d 42 20                         lea    eax,[edx+0x20]
41587c1d: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
41587c20: 8d 42 38                         lea    eax,[edx+0x38]
41587c23: 89 45 d8                         mov    DWORD PTR [ebp-0x28],eax
41587c26: 8b 4d 30                         mov    ecx,DWORD PTR [ebp+0x30]
41587c29: 85 c9                            test   ecx,ecx
41587c2b: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
41587c2e: 89 7d d4                         mov    DWORD PTR [ebp-0x2c],edi
41587c31: 74 1c                            je     0x41587c4f
41587c33: 8b 01                            mov    eax,DWORD PTR [ecx]
41587c35: 8b 00                            mov    eax,DWORD PTR [eax]
41587c37: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41587c3e: ff 75 d8                         push   DWORD PTR [ebp-0x28]
41587c41: ff d0                            call   eax
41587c43: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
41587c46: 89 42 5c                         mov    DWORD PTR [edx+0x5c],eax
41587c49: 8d 75 08                         lea    esi,[ebp+0x8]
41587c4c: 8b 7d d4                         mov    edi,DWORD PTR [ebp-0x2c]
41587c4f: 0f b6 46 2c                      movzx  eax,BYTE PTR [esi+0x2c]
41587c53: 88 42 60                         mov    BYTE PTR [edx+0x60],al
41587c56: 8d 42 68                         lea    eax,[edx+0x68]
41587c59: 89 45 d0                         mov    DWORD PTR [ebp-0x30],eax
41587c5c: c6 42 68 09                      mov    BYTE PTR [edx+0x68],0x9
41587c60: c7 42 70 00 00 00 00             mov    DWORD PTR [edx+0x70],0x0
41587c67: c6 45 e3 01                      mov    BYTE PTR [ebp-0x1d],0x1
41587c6b: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
41587c72: 8d 45 e3                         lea    eax,[ebp-0x1d]
41587c75: 89 f9                            mov    ecx,edi
41587c77: 50                               push   eax
41587c78: e8 63 2a ff ff                   call   0x4157a6e0
41587c7d: 8d 45 08                         lea    eax,[ebp+0x8]
41587c80: 8b 48 28                         mov    ecx,DWORD PTR [eax+0x28]
41587c83: 85 c9                            test   ecx,ecx
41587c85: 74 10                            je     0x41587c97
41587c87: 31 c0                            xor    eax,eax
41587c89: 8d 55 0c                         lea    edx,[ebp+0xc]
41587c8c: 39 d1                            cmp    ecx,edx
41587c8e: 0f 95 c0                         setne  al
41587c91: 8b 11                            mov    edx,DWORD PTR [ecx]
41587c93: 50                               push   eax
41587c94: ff 52 10                         call   DWORD PTR [edx+0x10]
41587c97: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41587c9a: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587ca0: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587ca3: 83 c4 2c                         add    esp,0x2c
41587ca6: 5e                               pop    esi
41587ca7: 5f                               pop    edi
41587ca8: 5b                               pop    ebx
41587ca9: 5d                               pop    ebp
41587caa: c2 30 00                         ret    0x30
41587cad: 0f 1f 00                         nop    DWORD PTR [eax]
41587cb0: 55                               push   ebp
41587cb1: 50                               push   eax
41587cb2: 83 c5 0c                         add    ebp,0xc
41587cb5: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587cb8: 8b 48 5c                         mov    ecx,DWORD PTR [eax+0x5c]
41587cbb: 85 c9                            test   ecx,ecx
41587cbd: 74 18                            je     0x41587cd7
41587cbf: 31 c0                            xor    eax,eax
41587cc1: 3b 4d d8                         cmp    ecx,DWORD PTR [ebp-0x28]
41587cc4: 0f 95 c0                         setne  al
41587cc7: 8b 11                            mov    edx,DWORD PTR [ecx]
41587cc9: 50                               push   eax
41587cca: ff 52 10                         call   DWORD PTR [edx+0x10]
41587ccd: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587cd0: c7 40 5c 00 00 00 00             mov    DWORD PTR [eax+0x5c],0x0
41587cd7: 83 c4 04                         add    esp,0x4
41587cda: 5d                               pop    ebp
41587cdb: c3                               ret
41587cdc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41587ce0: 55                               push   ebp
41587ce1: 50                               push   eax
41587ce2: 83 c5 0c                         add    ebp,0xc
41587ce5: 8b 4d d0                         mov    ecx,DWORD PTR [ebp-0x30]
41587ce8: e8 c3 03 d2 ff                   call   0x412a80b0
41587ced: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587cf0: 8b 48 5c                         mov    ecx,DWORD PTR [eax+0x5c]
41587cf3: 85 c9                            test   ecx,ecx
41587cf5: 74 18                            je     0x41587d0f
41587cf7: 31 c0                            xor    eax,eax
41587cf9: 3b 4d d8                         cmp    ecx,DWORD PTR [ebp-0x28]
41587cfc: 0f 95 c0                         setne  al
41587cff: 8b 11                            mov    edx,DWORD PTR [ecx]
41587d01: 50                               push   eax
41587d02: ff 52 10                         call   DWORD PTR [edx+0x10]
41587d05: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587d08: c7 40 5c 00 00 00 00             mov    DWORD PTR [eax+0x5c],0x0
41587d0f: 83 c4 04                         add    esp,0x4
41587d12: 5d                               pop    ebp
41587d13: c3                               ret
41587d14: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41587d20: 55                               push   ebp
41587d21: 50                               push   eax
41587d22: 83 c5 0c                         add    ebp,0xc
41587d25: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
41587d28: e8 93 a8 d1 ff                   call   0x412a25c0
41587d2d: 8b 4d d4                         mov    ecx,DWORD PTR [ebp-0x2c]
41587d30: e8 8b a8 d1 ff                   call   0x412a25c0
41587d35: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
41587d38: e8 83 a8 d1 ff                   call   0x412a25c0
41587d3d: 8d 45 08                         lea    eax,[ebp+0x8]
41587d40: 8b 48 28                         mov    ecx,DWORD PTR [eax+0x28]
41587d43: 85 c9                            test   ecx,ecx
41587d45: 74 10                            je     0x41587d57
41587d47: 31 c0                            xor    eax,eax
41587d49: 8d 55 0c                         lea    edx,[ebp+0xc]
41587d4c: 39 d1                            cmp    ecx,edx
41587d4e: 0f 95 c0                         setne  al
41587d51: 8b 11                            mov    edx,DWORD PTR [ecx]
41587d53: 50                               push   eax
41587d54: ff 52 10                         call   DWORD PTR [edx+0x10]
41587d57: 83 c4 04                         add    esp,0x4
41587d5a: 5d                               pop    ebp
41587d5b: c3                               ret
```

## finishFilteredArray · 0x41587e30 · x86

```asm
41587e30: 55                               push   ebp
41587e31: 89 e5                            mov    ebp,esp
41587e33: 53                               push   ebx
41587e34: 57                               push   edi
41587e35: 56                               push   esi
41587e36: 83 ec 28                         sub    esp,0x28
41587e39: 89 cb                            mov    ebx,ecx
41587e3b: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41587e3e: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41587e45: 8d 45 e8                         lea    eax,[ebp-0x18]
41587e48: c7 45 ec 50 00 59 41             mov    DWORD PTR [ebp-0x14],0x41590050
41587e4f: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41587e56: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
41587e59: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587e5f: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41587e62: 8b 50 fc                         mov    edx,DWORD PTR [eax-0x4]
41587e65: 85 d2                            test   edx,edx
41587e67: 0f 84 02 01 00 00                je     0x41587f6f
41587e6d: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
41587e70: c1 f8 02                         sar    eax,0x2
41587e73: 48                               dec    eax
41587e74: c6 45 e3 03                      mov    BYTE PTR [ebp-0x1d],0x3
41587e78: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
41587e7b: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
41587e7e: 85 c9                            test   ecx,ecx
41587e80: 0f 84 45 01 00 00                je     0x41587fcb
41587e86: 8b 01                            mov    eax,DWORD PTR [ecx]
41587e88: 8d 75 e3                         lea    esi,[ebp-0x1d]
41587e8b: 8d 7d cc                         lea    edi,[ebp-0x34]
41587e8e: 52                               push   edx
41587e8f: 56                               push   esi
41587e90: 57                               push   edi
41587e91: ff 50 08                         call   DWORD PTR [eax+0x8]
41587e94: 88 45 dc                         mov    BYTE PTR [ebp-0x24],al
41587e97: 84 c0                            test   al,al
41587e99: 75 54                            jne    0x41587eef
41587e9b: 89 65 d8                         mov    DWORD PTR [ebp-0x28],esp
41587e9e: 50                               push   eax
41587e9f: 83 ec 0c                         sub    esp,0xc
41587ea2: 89 e6                            mov    esi,esp
41587ea4: 8d 43 68                         lea    eax,[ebx+0x68]
41587ea7: 89 f1                            mov    ecx,esi
41587ea9: 50                               push   eax
41587eaa: e8 31 f6 d8 ff                   call   0x413174e0
41587eaf: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
41587eb2: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41587eb5: 8b 50 fc                         mov    edx,DWORD PTR [eax-0x4]
41587eb8: 0f b6 02                         movzx  eax,BYTE PTR [edx]
41587ebb: 0f b6 0e                         movzx  ecx,BYTE PTR [esi]
41587ebe: 88 0a                            mov    BYTE PTR [edx],cl
41587ec0: 88 06                            mov    BYTE PTR [esi],al
41587ec2: 8d 4e 08                         lea    ecx,[esi+0x8]
41587ec5: f2 0f 10 42 08                   movsd  xmm0,QWORD PTR [edx+0x8]
41587eca: f2 0f 10 4e 08                   movsd  xmm1,QWORD PTR [esi+0x8]
41587ecf: f2 0f 11 4a 08                   movsd  QWORD PTR [edx+0x8],xmm1
41587ed4: f2 0f 11 46 08                   movsd  QWORD PTR [esi+0x8],xmm0
41587ed9: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41587ee0: 50                               push   eax
41587ee1: e8 3a 6e d8 ff                   call   0x4130ed20
41587ee6: 8b 65 d8                         mov    esp,DWORD PTR [ebp-0x28]
41587ee9: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
41587eec: 8d 7d cc                         lea    edi,[ebp-0x34]
41587eef: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
41587ef2: 89 c8                            mov    eax,ecx
41587ef4: 83 e0 1f                         and    eax,0x1f
41587ef7: 8d 70 ff                         lea    esi,[eax-0x1]
41587efa: c1 ee 05                         shr    esi,0x5
41587efd: 83 e8 01                         sub    eax,0x1
41587f00: ba ff ff ff ff                   mov    edx,0xffffffff
41587f05: 0f 43 d6                         cmovae edx,esi
41587f08: 83 43 08 fc                      add    DWORD PTR [ebx+0x8],0xfffffffc
41587f0c: 89 ce                            mov    esi,ecx
41587f0e: c1 ee 05                         shr    esi,0x5
41587f11: 85 c9                            test   ecx,ecx
41587f13: 8d 8e 00 00 00 38                lea    ecx,[esi+0x38000000]
41587f19: 0f 49 ce                         cmovns ecx,esi
41587f1c: c1 e1 02                         shl    ecx,0x2
41587f1f: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
41587f22: 8d 14 91                         lea    edx,[ecx+edx*4]
41587f25: 8d 4b 10                         lea    ecx,[ebx+0x10]
41587f28: 83 e0 1f                         and    eax,0x1f
41587f2b: 50                               push   eax
41587f2c: 52                               push   edx
41587f2d: 57                               push   edi
41587f2e: e8 3d f2 ff ff                   call   0x41587170
41587f33: 80 7d dc 00                      cmp    BYTE PTR [ebp-0x24],0x0
41587f37: 75 7f                            jne    0x41587fb8
41587f39: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41587f3c: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
41587f3f: 74 77                            je     0x41587fb8
41587f41: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41587f44: 80 38 02                         cmp    BYTE PTR [eax],0x2
41587f47: 75 6f                            jne    0x41587fb8
41587f49: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41587f4c: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
41587f4f: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
41587f52: 0f b6 41 f0                      movzx  eax,BYTE PTR [ecx-0x10]
41587f56: 83 c1 f8                         add    ecx,0xfffffff8
41587f59: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41587f60: 50                               push   eax
41587f61: e8 ba 6d d8 ff                   call   0x4130ed20
41587f66: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41587f69: 83 40 04 f0                      add    DWORD PTR [eax+0x4],0xfffffff0
41587f6d: eb 49                            jmp    0x41587fb8
41587f6f: 83 c0 fc                         add    eax,0xfffffffc
41587f72: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
41587f75: 89 ca                            mov    edx,ecx
41587f77: 83 e2 1f                         and    edx,0x1f
41587f7a: 8d 7a ff                         lea    edi,[edx-0x1]
41587f7d: c1 ef 05                         shr    edi,0x5
41587f80: 83 ea 01                         sub    edx,0x1
41587f83: be ff ff ff ff                   mov    esi,0xffffffff
41587f88: 0f 43 f7                         cmovae esi,edi
41587f8b: 89 cf                            mov    edi,ecx
41587f8d: c1 ef 05                         shr    edi,0x5
41587f90: 85 c9                            test   ecx,ecx
41587f92: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
41587f98: 0f 49 cf                         cmovns ecx,edi
41587f9b: 89 43 08                         mov    DWORD PTR [ebx+0x8],eax
41587f9e: c1 e1 02                         shl    ecx,0x2
41587fa1: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
41587fa4: 8d 04 b1                         lea    eax,[ecx+esi*4]
41587fa7: 8d 4b 10                         lea    ecx,[ebx+0x10]
41587faa: 83 e2 1f                         and    edx,0x1f
41587fad: 8d 75 cc                         lea    esi,[ebp-0x34]
41587fb0: 52                               push   edx
41587fb1: 50                               push   eax
41587fb2: 56                               push   esi
41587fb3: e8 b8 f1 ff ff                   call   0x41587170
41587fb8: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41587fbb: 64 a3 00 00 00 00                mov    fs:0x0,eax
41587fc1: b0 01                            mov    al,0x1
41587fc3: 8d 65 f4                         lea    esp,[ebp-0xc]
41587fc6: 5e                               pop    esi
41587fc7: 5f                               pop    edi
41587fc8: 5b                               pop    ebx
41587fc9: 5d                               pop    ebp
41587fca: c3                               ret
41587fcb: e8 dc 0d 82 00                   call   0x41da8dac
41587fd0: 55                               push   ebp
41587fd1: 83 ec 0c                         sub    esp,0xc
41587fd4: 83 c5 0c                         add    ebp,0xc
41587fd7: e8 49 22 a8 00                   call   0x4200a225
41587fdc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41587fe0: 55                               push   ebp
41587fe1: 83 ec 0c                         sub    esp,0xc
41587fe4: 83 c5 0c                         add    ebp,0xc
41587fe7: e8 39 22 a8 00                   call   0x4200a225
```

## putFilteredNull · 0x4158b3f0 · x86

```asm
4158b3f0: 55                               push   ebp
4158b3f1: 89 e5                            mov    ebp,esp
4158b3f3: 53                               push   ebx
4158b3f4: 57                               push   edi
4158b3f5: 56                               push   esi
4158b3f6: 83 e4 f8                         and    esp,0xfffffff8
4158b3f9: 83 ec 40                         sub    esp,0x40
4158b3fc: 89 e6                            mov    esi,esp
4158b3fe: 89 6e 28                         mov    DWORD PTR [esi+0x28],ebp
4158b401: 89 cb                            mov    ebx,ecx
4158b403: 89 66 2c                         mov    DWORD PTR [esi+0x2c],esp
4158b406: c7 46 38 ff ff ff ff             mov    DWORD PTR [esi+0x38],0xffffffff
4158b40d: 8d 46 30                         lea    eax,[esi+0x30]
4158b410: c7 46 34 00 01 59 41             mov    DWORD PTR [esi+0x34],0x41590100
4158b417: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158b41e: 89 4e 30                         mov    DWORD PTR [esi+0x30],ecx
4158b421: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158b427: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4158b42a: 89 c8                            mov    eax,ecx
4158b42c: 83 e0 1f                         and    eax,0x1f
4158b42f: 8d 78 ff                         lea    edi,[eax-0x1]
4158b432: c1 ef 05                         shr    edi,0x5
4158b435: 83 e8 01                         sub    eax,0x1
4158b438: ba ff ff ff ff                   mov    edx,0xffffffff
4158b43d: 0f 43 d7                         cmovae edx,edi
4158b440: 89 cf                            mov    edi,ecx
4158b442: c1 ef 05                         shr    edi,0x5
4158b445: 85 c9                            test   ecx,ecx
4158b447: 8d 8f 00 00 00 38                lea    ecx,[edi+0x38000000]
4158b44d: 0f 49 cf                         cmovns ecx,edi
4158b450: c1 e1 02                         shl    ecx,0x2
4158b453: 03 4b 10                         add    ecx,DWORD PTR [ebx+0x10]
4158b456: 8b 0c 91                         mov    ecx,DWORD PTR [ecx+edx*4]
4158b459: 0f a3 c1                         bt     ecx,eax
4158b45c: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158b45f: 0f 83 af 00 00 00                jae    0x4158b514
4158b465: 0f b6 45 10                      movzx  eax,BYTE PTR [ebp+0x10]
4158b469: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4158b46d: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158b474: 84 c0                            test   al,al
4158b476: 89 5e 0c                         mov    DWORD PTR [esi+0xc],ebx
4158b479: 75 43                            jne    0x4158b4be
4158b47b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4158b47e: 2b 43 04                         sub    eax,DWORD PTR [ebx+0x4]
4158b481: c1 f8 02                         sar    eax,0x2
4158b484: c6 46 07 05                      mov    BYTE PTR [esi+0x7],0x5
4158b488: 89 46 20                         mov    DWORD PTR [esi+0x20],eax
4158b48b: 8b 4b 5c                         mov    ecx,DWORD PTR [ebx+0x5c]
4158b48e: 85 c9                            test   ecx,ecx
4158b490: 0f 84 45 02 00 00                je     0x4158b6db
4158b496: 8b 01                            mov    eax,DWORD PTR [ecx]
4158b498: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4158b49b: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4158b4a2: 8d 56 10                         lea    edx,[esi+0x10]
4158b4a5: 8d 7e 07                         lea    edi,[esi+0x7]
4158b4a8: 8d 5e 20                         lea    ebx,[esi+0x20]
4158b4ab: 52                               push   edx
4158b4ac: 57                               push   edi
4158b4ad: 53                               push   ebx
4158b4ae: ff d0                            call   eax
4158b4b0: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158b4b3: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4158b4b6: 84 c0                            test   al,al
4158b4b8: 0f 84 ce 00 00 00                je     0x4158b58c
4158b4be: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4158b4c1: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
4158b4c4: 74 5d                            je     0x4158b523
4158b4c6: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4158b4c9: 85 c0                            test   eax,eax
4158b4cb: 0f 84 ca 00 00 00                je     0x4158b59b
4158b4d1: 80 38 02                         cmp    BYTE PTR [eax],0x2
4158b4d4: 0f 85 d0 00 00 00                jne    0x4158b5aa
4158b4da: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4158b4dd: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4158b4e0: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4158b4e3: 0f 84 84 01 00 00                je     0x4158b66d
4158b4e9: 0f b6 56 10                      movzx  edx,BYTE PTR [esi+0x10]
4158b4ed: 88 10                            mov    BYTE PTR [eax],dl
4158b4ef: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4158b4f4: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158b4f9: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4158b4fd: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4158b504: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158b50b: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4158b50f: e9 70 01 00 00                   jmp    0x4158b684
4158b514: c6 07 00                         mov    BYTE PTR [edi],0x0
4158b517: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4158b51e: e9 a3 01 00 00                   jmp    0x4158b6c6
4158b523: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4158b526: 50                               push   eax
4158b527: 83 ec 0c                         sub    esp,0xc
4158b52a: 89 e0                            mov    eax,esp
4158b52c: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4158b530: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4158b535: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158b53a: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4158b53e: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158b545: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4158b54c: 8b 3b                            mov    edi,DWORD PTR [ebx]
4158b54e: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4158b551: 88 0f                            mov    BYTE PTR [edi],cl
4158b553: 88 10                            mov    BYTE PTR [eax],dl
4158b555: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4158b55a: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4158b55f: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4158b564: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158b569: 8d 48 08                         lea    ecx,[eax+0x8]
4158b56c: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4158b573: 52                               push   edx
4158b574: e8 a7 37 d8 ff                   call   0x4130ed20
4158b579: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4158b57c: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4158b57f: 8b 00                            mov    eax,DWORD PTR [eax]
4158b581: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158b584: c6 01 01                         mov    BYTE PTR [ecx],0x1
4158b587: e9 dc 00 00 00                   jmp    0x4158b668
4158b58c: c6 07 00                         mov    BYTE PTR [edi],0x0
4158b58f: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4158b596: e9 14 01 00 00                   jmp    0x4158b6af
4158b59b: c6 07 00                         mov    BYTE PTR [edi],0x0
4158b59e: c7 47 04 00 00 00 00             mov    DWORD PTR [edi+0x4],0x0
4158b5a5: e9 fe 00 00 00                   jmp    0x4158b6a8
4158b5aa: 8b 4b 2c                         mov    ecx,DWORD PTR [ebx+0x2c]
4158b5ad: 89 cf                            mov    edi,ecx
4158b5af: 83 e7 1f                         and    edi,0x1f
4158b5b2: 8d 57 ff                         lea    edx,[edi-0x1]
4158b5b5: c1 ea 05                         shr    edx,0x5
4158b5b8: 83 ef 01                         sub    edi,0x1
4158b5bb: b8 ff ff ff ff                   mov    eax,0xffffffff
4158b5c0: 0f 43 c2                         cmovae eax,edx
4158b5c3: 89 ca                            mov    edx,ecx
4158b5c5: c1 ea 05                         shr    edx,0x5
4158b5c8: 85 c9                            test   ecx,ecx
4158b5ca: 8d 8a 00 00 00 38                lea    ecx,[edx+0x38000000]
4158b5d0: 0f 49 ca                         cmovns ecx,edx
4158b5d3: c1 e1 02                         shl    ecx,0x2
4158b5d6: 03 4b 20                         add    ecx,DWORD PTR [ebx+0x20]
4158b5d9: 8d 14 81                         lea    edx,[ecx+eax*4]
4158b5dc: 8b 04 81                         mov    eax,DWORD PTR [ecx+eax*4]
4158b5df: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
4158b5e2: 8d 4b 20                         lea    ecx,[ebx+0x20]
4158b5e5: 83 e7 1f                         and    edi,0x1f
4158b5e8: 8d 46 20                         lea    eax,[esi+0x20]
4158b5eb: 57                               push   edi
4158b5ec: 52                               push   edx
4158b5ed: 50                               push   eax
4158b5ee: e8 7d bb ff ff                   call   0x41587170
4158b5f3: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4158b5f6: 0f a3 f8                         bt     eax,edi
4158b5f9: 0f 83 9c 00 00 00                jae    0x4158b69b
4158b5ff: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4158b602: 50                               push   eax
4158b603: 83 ec 0c                         sub    esp,0xc
4158b606: 89 e0                            mov    eax,esp
4158b608: 0f b6 4e 10                      movzx  ecx,BYTE PTR [esi+0x10]
4158b60c: f2 0f 10 46 18                   movsd  xmm0,QWORD PTR [esi+0x18]
4158b611: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158b616: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4158b61a: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158b621: c7 46 1c 00 00 00 00             mov    DWORD PTR [esi+0x1c],0x0
4158b628: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
4158b62b: 8b 7a 30                         mov    edi,DWORD PTR [edx+0x30]
4158b62e: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4158b631: 88 0f                            mov    BYTE PTR [edi],cl
4158b633: 88 10                            mov    BYTE PTR [eax],dl
4158b635: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4158b63a: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4158b63f: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4158b644: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4158b649: 8d 48 08                         lea    ecx,[eax+0x8]
4158b64c: c7 46 38 01 00 00 00             mov    DWORD PTR [esi+0x38],0x1
4158b653: 52                               push   edx
4158b654: e8 c7 36 d8 ff                   call   0x4130ed20
4158b659: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4158b65c: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158b65f: c6 01 01                         mov    BYTE PTR [ecx],0x1
4158b662: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4158b665: 8b 40 30                         mov    eax,DWORD PTR [eax+0x30]
4158b668: 89 41 04                         mov    DWORD PTR [ecx+0x4],eax
4158b66b: eb 42                            jmp    0x4158b6af
4158b66d: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4158b674: 8d 56 10                         lea    edx,[esi+0x10]
4158b677: 52                               push   edx
4158b678: 50                               push   eax
4158b679: e8 22 ee d9 ff                   call   0x4132a4a0
4158b67e: 8b 5e 0c                         mov    ebx,DWORD PTR [esi+0xc]
4158b681: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158b684: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4158b687: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4158b68a: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4158b68d: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4158b690: 83 c0 f0                         add    eax,0xfffffff0
4158b693: c6 07 01                         mov    BYTE PTR [edi],0x1
4158b696: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4158b699: eb 0d                            jmp    0x4158b6a8
4158b69b: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158b69e: c6 00 00                         mov    BYTE PTR [eax],0x0
4158b6a1: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
4158b6a8: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4158b6af: 8d 4e 18                         lea    ecx,[esi+0x18]
4158b6b2: 0f b6 46 10                      movzx  eax,BYTE PTR [esi+0x10]
4158b6b6: c7 46 38 02 00 00 00             mov    DWORD PTR [esi+0x38],0x2
4158b6bd: 50                               push   eax
4158b6be: e8 5d 36 d8 ff                   call   0x4130ed20
4158b6c3: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158b6c6: 8b 46 30                         mov    eax,DWORD PTR [esi+0x30]
4158b6c9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158b6cf: 89 f8                            mov    eax,edi
4158b6d1: 8d 65 f4                         lea    esp,[ebp-0xc]
4158b6d4: 5e                               pop    esi
4158b6d5: 5f                               pop    edi
4158b6d6: 5b                               pop    ebx
4158b6d7: 5d                               pop    ebp
4158b6d8: c2 0c 00                         ret    0xc
4158b6db: c7 46 38 03 00 00 00             mov    DWORD PTR [esi+0x38],0x3
4158b6e2: e8 c5 d6 81 00                   call   0x41da8dac
4158b6e7: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4158b6f0: 55                               push   ebp
4158b6f1: 83 ec 0c                         sub    esp,0xc
4158b6f4: 8d 75 c4                         lea    esi,[ebp-0x3c]
4158b6f7: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158b6fa: e8 26 eb a7 00                   call   0x4200a225
4158b6ff: 90                               nop
4158b700: 55                               push   ebp
4158b701: 83 ec 0c                         sub    esp,0xc
4158b704: 8d 75 c4                         lea    esi,[ebp-0x3c]
4158b707: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158b70a: e8 16 eb a7 00                   call   0x4200a225
4158b70f: 90                               nop
4158b710: 55                               push   ebp
4158b711: 83 ec 0c                         sub    esp,0xc
4158b714: 8d 75 c4                         lea    esi,[ebp-0x3c]
4158b717: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158b71a: e8 06 eb a7 00                   call   0x4200a225
4158b71f: 90                               nop
4158b720: 55                               push   ebp
4158b721: 83 ec 0c                         sub    esp,0xc
4158b724: 8d 75 c4                         lea    esi,[ebp-0x3c]
4158b727: 8b 6e 28                         mov    ebp,DWORD PTR [esi+0x28]
4158b72a: 8d 4e 10                         lea    ecx,[esi+0x10]
4158b72d: e8 7e c9 d1 ff                   call   0x412a80b0
4158b732: 83 c4 0c                         add    esp,0xc
4158b735: 5d                               pop    ebp
4158b736: c3                               ret
```

## releaseFilteredReader · 0x4158fcb0 · x86

```asm
4158fcb0: 55                               push   ebp
4158fcb1: 89 e5                            mov    ebp,esp
4158fcb3: 53                               push   ebx
4158fcb4: 57                               push   edi
4158fcb5: 56                               push   esi
4158fcb6: 83 ec 14                         sub    esp,0x14
4158fcb9: 89 ca                            mov    edx,ecx
4158fcbb: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4158fcbe: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158fcc5: 8d 45 e8                         lea    eax,[ebp-0x18]
4158fcc8: c7 45 ec d0 00 59 41             mov    DWORD PTR [ebp-0x14],0x415900d0
4158fccf: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158fcd6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4158fcd9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158fcdf: 8d 4a 70                         lea    ecx,[edx+0x70]
4158fce2: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
4158fce5: 0f b6 42 68                      movzx  eax,BYTE PTR [edx+0x68]
4158fce9: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158fcf0: 50                               push   eax
4158fcf1: e8 2a f0 d7 ff                   call   0x4130ed20
4158fcf6: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
4158fcf9: 8b 4e 5c                         mov    ecx,DWORD PTR [esi+0x5c]
4158fcfc: 85 c9                            test   ecx,ecx
4158fcfe: 74 17                            je     0x4158fd17
4158fd00: 8d 46 38                         lea    eax,[esi+0x38]
4158fd03: 31 d2                            xor    edx,edx
4158fd05: 39 c1                            cmp    ecx,eax
4158fd07: 0f 95 c2                         setne  dl
4158fd0a: 8b 01                            mov    eax,DWORD PTR [ecx]
4158fd0c: 52                               push   edx
4158fd0d: ff 50 10                         call   DWORD PTR [eax+0x10]
4158fd10: c7 46 5c 00 00 00 00             mov    DWORD PTR [esi+0x5c],0x0
4158fd17: 8b 4e 20                         mov    ecx,DWORD PTR [esi+0x20]
4158fd1a: 85 c9                            test   ecx,ecx
4158fd1c: 74 41                            je     0x4158fd5f
4158fd1e: 8b 46 28                         mov    eax,DWORD PTR [esi+0x28]
4158fd21: 29 c8                            sub    eax,ecx
4158fd23: 3d 00 10 00 00                   cmp    eax,0x1000
4158fd28: 72 16                            jb     0x4158fd40
4158fd2a: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158fd2d: 83 c1 fc                         add    ecx,0xfffffffc
4158fd30: 29 d1                            sub    ecx,edx
4158fd32: 83 f9 20                         cmp    ecx,0x20
4158fd35: 0f 83 bd 00 00 00                jae    0x4158fdf8
4158fd3b: 83 c0 23                         add    eax,0x23
4158fd3e: 89 d1                            mov    ecx,edx
4158fd40: 50                               push   eax
4158fd41: 51                               push   ecx
4158fd42: e8 9e 7e 81 00                   call   0x41da7be5
4158fd47: 83 c4 08                         add    esp,0x8
4158fd4a: c7 46 20 00 00 00 00             mov    DWORD PTR [esi+0x20],0x0
4158fd51: c7 46 24 00 00 00 00             mov    DWORD PTR [esi+0x24],0x0
4158fd58: c7 46 28 00 00 00 00             mov    DWORD PTR [esi+0x28],0x0
4158fd5f: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
4158fd62: 85 c9                            test   ecx,ecx
4158fd64: 74 3d                            je     0x4158fda3
4158fd66: 8b 46 18                         mov    eax,DWORD PTR [esi+0x18]
4158fd69: 29 c8                            sub    eax,ecx
4158fd6b: 3d 00 10 00 00                   cmp    eax,0x1000
4158fd70: 72 12                            jb     0x4158fd84
4158fd72: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158fd75: 83 c1 fc                         add    ecx,0xfffffffc
4158fd78: 29 d1                            sub    ecx,edx
4158fd7a: 83 f9 20                         cmp    ecx,0x20
4158fd7d: 73 79                            jae    0x4158fdf8
4158fd7f: 83 c0 23                         add    eax,0x23
4158fd82: 89 d1                            mov    ecx,edx
4158fd84: 50                               push   eax
4158fd85: 51                               push   ecx
4158fd86: e8 5a 7e 81 00                   call   0x41da7be5
4158fd8b: 83 c4 08                         add    esp,0x8
4158fd8e: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
4158fd95: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4158fd9c: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4158fda3: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158fda6: 85 c9                            test   ecx,ecx
4158fda8: 74 3d                            je     0x4158fde7
4158fdaa: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4158fdad: 29 c8                            sub    eax,ecx
4158fdaf: 3d 00 10 00 00                   cmp    eax,0x1000
4158fdb4: 72 12                            jb     0x4158fdc8
4158fdb6: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158fdb9: 83 c1 fc                         add    ecx,0xfffffffc
4158fdbc: 29 d1                            sub    ecx,edx
4158fdbe: 83 f9 20                         cmp    ecx,0x20
4158fdc1: 73 35                            jae    0x4158fdf8
4158fdc3: 83 c0 23                         add    eax,0x23
4158fdc6: 89 d1                            mov    ecx,edx
4158fdc8: 50                               push   eax
4158fdc9: 51                               push   ecx
4158fdca: e8 16 7e 81 00                   call   0x41da7be5
4158fdcf: 83 c4 08                         add    esp,0x8
4158fdd2: c7 46 04 00 00 00 00             mov    DWORD PTR [esi+0x4],0x0
4158fdd9: c7 46 08 00 00 00 00             mov    DWORD PTR [esi+0x8],0x0
4158fde0: c7 46 0c 00 00 00 00             mov    DWORD PTR [esi+0xc],0x0
4158fde7: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4158fdea: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158fdf0: 83 c4 14                         add    esp,0x14
4158fdf3: 5e                               pop    esi
4158fdf4: 5f                               pop    edi
4158fdf5: 5b                               pop    ebx
4158fdf6: 5d                               pop    ebp
4158fdf7: c3                               ret
4158fdf8: e8 f2 8e a9 00                   call   0x42028cef
4158fdfd: 0f 1f 00                         nop    DWORD PTR [eax]
4158fe00: 55                               push   ebp
4158fe01: 83 ec 08                         sub    esp,0x8
4158fe04: 83 c5 0c                         add    ebp,0xc
4158fe07: e8 19 a4 a7 00                   call   0x4200a225
```
