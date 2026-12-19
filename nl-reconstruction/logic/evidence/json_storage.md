# Хранение строк, узлов и битов

Виртуальные адреса и байты сверены с nl.bin. Строки после обычного возврата могут относиться к обработчикам исключений.

## releasePending · 0x412ae620

```asm
412ae620: 55                               push   ebp
412ae621: 89 e5                            mov    ebp,esp
412ae623: 53                               push   ebx
412ae624: 57                               push   edi
412ae625: 56                               push   esi
412ae626: 83 ec 18                         sub    esp,0x18
412ae629: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
412ae62c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
412ae633: 8d 45 e8                         lea    eax,[ebp-0x18]
412ae636: c7 45 ec b0 c0 32 41             mov    DWORD PTR [ebp-0x14],0x4132c0b0
412ae63d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
412ae644: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
412ae647: 64 a3 00 00 00 00                mov    fs:0x0,eax
412ae64d: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
412ae650: 85 d2                            test   edx,edx
412ae652: 74 78                            je     0x412ae6cc
412ae654: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
412ae657: 8d 4a 30                         lea    ecx,[edx+0x30]
412ae65a: 0f b6 42 28                      movzx  eax,BYTE PTR [edx+0x28]
412ae65e: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412ae665: 50                               push   eax
412ae666: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
412ae669: e8 b2 06 06 00                   call   0x4130ed20
412ae66e: 8b 7d dc                         mov    edi,DWORD PTR [ebp-0x24]
412ae671: 8b 47 24                         mov    eax,DWORD PTR [edi+0x24]
412ae674: 83 f8 10                         cmp    eax,0x10
412ae677: 72 2c                            jb     0x412ae6a5
412ae679: 8b 4f 10                         mov    ecx,DWORD PTR [edi+0x10]
412ae67c: 8d 70 01                         lea    esi,[eax+0x1]
412ae67f: 81 fe 00 10 00 00                cmp    esi,0x1000
412ae685: 72 14                            jb     0x412ae69b
412ae687: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412ae68a: 83 c1 fc                         add    ecx,0xfffffffc
412ae68d: 29 d1                            sub    ecx,edx
412ae68f: 83 f9 20                         cmp    ecx,0x20
412ae692: 73 49                            jae    0x412ae6dd
412ae694: 83 c0 24                         add    eax,0x24
412ae697: 89 c6                            mov    esi,eax
412ae699: 89 d1                            mov    ecx,edx
412ae69b: 56                               push   esi
412ae69c: 51                               push   ecx
412ae69d: e8 43 95 af 00                   call   0x41da7be5
412ae6a2: 83 c4 08                         add    esp,0x8
412ae6a5: c7 47 20 00 00 00 00             mov    DWORD PTR [edi+0x20],0x0
412ae6ac: c7 47 24 0f 00 00 00             mov    DWORD PTR [edi+0x24],0xf
412ae6b3: c6 47 10 00                      mov    BYTE PTR [edi+0x10],0x0
412ae6b7: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
412ae6ba: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
412ae6bd: 85 c0                            test   eax,eax
412ae6bf: 74 0b                            je     0x412ae6cc
412ae6c1: 6a 38                            push   0x38
412ae6c3: 50                               push   eax
412ae6c4: e8 1c 95 af 00                   call   0x41da7be5
412ae6c9: 83 c4 08                         add    esp,0x8
412ae6cc: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
412ae6cf: 64 a3 00 00 00 00                mov    fs:0x0,eax
412ae6d5: 83 c4 18                         add    esp,0x18
412ae6d8: 5e                               pop    esi
412ae6d9: 5f                               pop    edi
412ae6da: 5b                               pop    ebx
412ae6db: 5d                               pop    ebp
412ae6dc: c3                               ret
412ae6dd: e8 0d a6 d7 00                   call   0x42028cef
412ae6e2: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
412ae6f0: 55                               push   ebp
412ae6f1: 83 ec 08                         sub    esp,0x8
412ae6f4: 83 c5 0c                         add    ebp,0xc
412ae6f7: e8 29 bb d5 00                   call   0x4200a225
```

## treeTooLong · 0x412b6220

```asm
412b6220: 68 cc 8d 17 42                   push   0x42178dcc
412b6225: e8 c3 2a af 00                   call   0x41da8ced
```

## linkAndBalance · 0x412c5390

```asm
412c5390: 55                               push   ebp
412c5391: 53                               push   ebx
412c5392: 57                               push   edi
412c5393: 56                               push   esi
412c5394: 50                               push   eax
412c5395: 8b 44 24 20                      mov    eax,DWORD PTR [esp+0x20]
412c5399: ff 41 04                         inc    DWORD PTR [ecx+0x4]
412c539c: 8b 54 24 18                      mov    edx,DWORD PTR [esp+0x18]
412c53a0: 8b 39                            mov    edi,DWORD PTR [ecx]
412c53a2: 89 50 04                         mov    DWORD PTR [eax+0x4],edx
412c53a5: 39 d7                            cmp    edi,edx
412c53a7: 74 14                            je     0x412c53bd
412c53a9: 8d 58 04                         lea    ebx,[eax+0x4]
412c53ac: 83 7c 24 1c 00                   cmp    DWORD PTR [esp+0x1c],0x0
412c53b1: 74 16                            je     0x412c53c9
412c53b3: 89 02                            mov    DWORD PTR [edx],eax
412c53b5: 89 fe                            mov    esi,edi
412c53b7: 39 17                            cmp    DWORD PTR [edi],edx
412c53b9: 75 1b                            jne    0x412c53d6
412c53bb: eb 17                            jmp    0x412c53d4
412c53bd: 89 02                            mov    DWORD PTR [edx],eax
412c53bf: 89 42 04                         mov    DWORD PTR [edx+0x4],eax
412c53c2: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
412c53c5: 89 c1                            mov    ecx,eax
412c53c7: eb 22                            jmp    0x412c53eb
412c53c9: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
412c53cc: 39 57 08                         cmp    DWORD PTR [edi+0x8],edx
412c53cf: 75 05                            jne    0x412c53d6
412c53d1: 8d 77 08                         lea    esi,[edi+0x8]
412c53d4: 89 06                            mov    DWORD PTR [esi],eax
412c53d6: 89 3c 24                         mov    DWORD PTR [esp],edi
412c53d9: 8b 33                            mov    esi,DWORD PTR [ebx]
412c53db: 80 7e 0c 00                      cmp    BYTE PTR [esi+0xc],0x0
412c53df: 74 18                            je     0x412c53f9
412c53e1: 8b 04 24                         mov    eax,DWORD PTR [esp]
412c53e4: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
412c53e7: 8b 44 24 20                      mov    eax,DWORD PTR [esp+0x20]
412c53eb: c6 41 0c 01                      mov    BYTE PTR [ecx+0xc],0x1
412c53ef: 83 c4 04                         add    esp,0x4
412c53f2: 5e                               pop    esi
412c53f3: 5f                               pop    edi
412c53f4: 5b                               pop    ebx
412c53f5: 5d                               pop    ebp
412c53f6: c2 0c 00                         ret    0xc
412c53f9: 8d 56 0c                         lea    edx,[esi+0xc]
412c53fc: 8b 7c 24 20                      mov    edi,DWORD PTR [esp+0x20]
412c5400: eb 34                            jmp    0x412c5436
412c5402: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
412c5410: c6 02 01                         mov    BYTE PTR [edx],0x1
412c5413: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
412c5417: 8b 03                            mov    eax,DWORD PTR [ebx]
412c5419: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
412c541c: c6 40 0c 00                      mov    BYTE PTR [eax+0xc],0x0
412c5420: 8b 03                            mov    eax,DWORD PTR [ebx]
412c5422: 8b 70 04                         mov    esi,DWORD PTR [eax+0x4]
412c5425: 89 f7                            mov    edi,esi
412c5427: 8d 5e 04                         lea    ebx,[esi+0x4]
412c542a: 8b 76 04                         mov    esi,DWORD PTR [esi+0x4]
412c542d: 8d 56 0c                         lea    edx,[esi+0xc]
412c5430: 80 7e 0c 00                      cmp    BYTE PTR [esi+0xc],0x0
412c5434: 75 ab                            jne    0x412c53e1
412c5436: 8b 6e 04                         mov    ebp,DWORD PTR [esi+0x4]
412c5439: 8b 45 00                         mov    eax,DWORD PTR [ebp+0x0]
412c543c: 39 c6                            cmp    esi,eax
412c543e: 74 10                            je     0x412c5450
412c5440: 80 78 0c 00                      cmp    BYTE PTR [eax+0xc],0x0
412c5444: 74 ca                            je     0x412c5410
412c5446: 3b 3e                            cmp    edi,DWORD PTR [esi]
412c5448: 74 1d                            je     0x412c5467
412c544a: 89 f0                            mov    eax,esi
412c544c: 89 fe                            mov    esi,edi
412c544e: eb 7a                            jmp    0x412c54ca
412c5450: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412c5453: 80 78 0c 00                      cmp    BYTE PTR [eax+0xc],0x0
412c5457: 74 b7                            je     0x412c5410
412c5459: 3b 7e 08                         cmp    edi,DWORD PTR [esi+0x8]
412c545c: 74 33                            je     0x412c5491
412c545e: 89 f0                            mov    eax,esi
412c5460: 89 fe                            mov    esi,edi
412c5462: e9 c2 00 00 00                   jmp    0x412c5529
412c5467: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
412c546a: 89 06                            mov    DWORD PTR [esi],eax
412c546c: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
412c546f: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
412c5473: 75 06                            jne    0x412c547b
412c5475: 89 70 04                         mov    DWORD PTR [eax+0x4],esi
412c5478: 8b 6e 04                         mov    ebp,DWORD PTR [esi+0x4]
412c547b: 89 6f 04                         mov    DWORD PTR [edi+0x4],ebp
412c547e: 8b 01                            mov    eax,DWORD PTR [ecx]
412c5480: 39 70 04                         cmp    DWORD PTR [eax+0x4],esi
412c5483: 74 35                            je     0x412c54ba
412c5485: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c5488: 39 70 08                         cmp    DWORD PTR [eax+0x8],esi
412c548b: 74 32                            je     0x412c54bf
412c548d: 89 38                            mov    DWORD PTR [eax],edi
412c548f: eb 31                            jmp    0x412c54c2
412c5491: 8b 07                            mov    eax,DWORD PTR [edi]
412c5493: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
412c5496: 8b 07                            mov    eax,DWORD PTR [edi]
412c5498: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
412c549c: 75 06                            jne    0x412c54a4
412c549e: 89 70 04                         mov    DWORD PTR [eax+0x4],esi
412c54a1: 8b 6e 04                         mov    ebp,DWORD PTR [esi+0x4]
412c54a4: 89 6f 04                         mov    DWORD PTR [edi+0x4],ebp
412c54a7: 8b 01                            mov    eax,DWORD PTR [ecx]
412c54a9: 39 70 04                         cmp    DWORD PTR [eax+0x4],esi
412c54ac: 74 6d                            je     0x412c551b
412c54ae: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c54b1: 39 30                            cmp    DWORD PTR [eax],esi
412c54b3: 74 6b                            je     0x412c5520
412c54b5: 89 78 08                         mov    DWORD PTR [eax+0x8],edi
412c54b8: eb 68                            jmp    0x412c5522
412c54ba: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
412c54bd: eb 03                            jmp    0x412c54c2
412c54bf: 89 78 08                         mov    DWORD PTR [eax+0x8],edi
412c54c2: 89 77 08                         mov    DWORD PTR [edi+0x8],esi
412c54c5: 89 7e 04                         mov    DWORD PTR [esi+0x4],edi
412c54c8: 89 f8                            mov    eax,edi
412c54ca: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
412c54ce: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c54d1: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
412c54d4: c6 40 0c 00                      mov    BYTE PTR [eax+0xc],0x0
412c54d8: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c54db: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
412c54de: 8b 7a 08                         mov    edi,DWORD PTR [edx+0x8]
412c54e1: 8b 07                            mov    eax,DWORD PTR [edi]
412c54e3: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
412c54e6: 8b 07                            mov    eax,DWORD PTR [edi]
412c54e8: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
412c54ec: 75 03                            jne    0x412c54f1
412c54ee: 89 50 04                         mov    DWORD PTR [eax+0x4],edx
412c54f1: 8b 42 04                         mov    eax,DWORD PTR [edx+0x4]
412c54f4: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
412c54f7: 8b 01                            mov    eax,DWORD PTR [ecx]
412c54f9: 39 50 04                         cmp    DWORD PTR [eax+0x4],edx
412c54fc: 74 0c                            je     0x412c550a
412c54fe: 8b 42 04                         mov    eax,DWORD PTR [edx+0x4]
412c5501: 39 10                            cmp    DWORD PTR [eax],edx
412c5503: 74 0a                            je     0x412c550f
412c5505: 89 78 08                         mov    DWORD PTR [eax+0x8],edi
412c5508: eb 07                            jmp    0x412c5511
412c550a: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
412c550d: eb 02                            jmp    0x412c5511
412c550f: 89 38                            mov    DWORD PTR [eax],edi
412c5511: 89 17                            mov    DWORD PTR [edi],edx
412c5513: 89 7a 04                         mov    DWORD PTR [edx+0x4],edi
412c5516: e9 0a ff ff ff                   jmp    0x412c5425
412c551b: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
412c551e: eb 02                            jmp    0x412c5522
412c5520: 89 38                            mov    DWORD PTR [eax],edi
412c5522: 89 37                            mov    DWORD PTR [edi],esi
412c5524: 89 7e 04                         mov    DWORD PTR [esi+0x4],edi
412c5527: 89 f8                            mov    eax,edi
412c5529: c6 40 0c 01                      mov    BYTE PTR [eax+0xc],0x1
412c552d: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c5530: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
412c5533: c6 40 0c 00                      mov    BYTE PTR [eax+0xc],0x0
412c5537: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412c553a: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
412c553d: 8b 3a                            mov    edi,DWORD PTR [edx]
412c553f: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
412c5542: 89 02                            mov    DWORD PTR [edx],eax
412c5544: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
412c5547: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
412c554b: 75 03                            jne    0x412c5550
412c554d: 89 50 04                         mov    DWORD PTR [eax+0x4],edx
412c5550: 8b 42 04                         mov    eax,DWORD PTR [edx+0x4]
412c5553: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
412c5556: 8b 01                            mov    eax,DWORD PTR [ecx]
412c5558: 39 50 04                         cmp    DWORD PTR [eax+0x4],edx
412c555b: 74 0f                            je     0x412c556c
412c555d: 8b 42 04                         mov    eax,DWORD PTR [edx+0x4]
412c5560: 39 50 08                         cmp    DWORD PTR [eax+0x8],edx
412c5563: 74 0f                            je     0x412c5574
412c5565: 89 38                            mov    DWORD PTR [eax],edi
412c5567: 89 57 08                         mov    DWORD PTR [edi+0x8],edx
412c556a: eb a7                            jmp    0x412c5513
412c556c: 89 78 04                         mov    DWORD PTR [eax+0x4],edi
412c556f: 89 57 08                         mov    DWORD PTR [edi+0x8],edx
412c5572: eb 9f                            jmp    0x412c5513
412c5574: 89 78 08                         mov    DWORD PTR [eax+0x8],edi
412c5577: 89 57 08                         mov    DWORD PTR [edi+0x8],edx
412c557a: eb 97                            jmp    0x412c5513
```

## stringTooLong · 0x412cbf50

```asm
412cbf50: 68 ed 8d 17 42                   push   0x42178ded
412cbf55: e8 93 cd ad 00                   call   0x41da8ced
```

## makePending · 0x413096e0

```asm
413096e0: 55                               push   ebp
413096e1: 89 e5                            mov    ebp,esp
413096e3: 53                               push   ebx
413096e4: 57                               push   edi
413096e5: 56                               push   esi
413096e6: 83 ec 24                         sub    esp,0x24
413096e9: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
413096ec: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
413096ef: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
413096f6: 8d 75 e8                         lea    esi,[ebp-0x18]
413096f9: c7 45 ec b0 b8 32 41             mov    DWORD PTR [ebp-0x14],0x4132b8b0
41309700: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41309707: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4130970a: 64 89 35 00 00 00 00             mov    DWORD PTR fs:0x0,esi
41309711: 89 01                            mov    DWORD PTR [ecx],eax
41309713: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41309716: c7 41 04 00 00 00 00             mov    DWORD PTR [ecx+0x4],0x0
4130971d: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41309724: 6a 38                            push   0x38
41309726: e8 51 e4 a9 00                   call   0x41da7b7c
4130972b: 83 c4 04                         add    esp,0x4
4130972e: 89 c6                            mov    esi,eax
41309730: 8b 45 14                         mov    eax,DWORD PTR [ebp+0x14]
41309733: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41309736: 89 71 04                         mov    DWORD PTR [ecx+0x4],esi
41309739: 8b 10                            mov    edx,DWORD PTR [eax]
4130973b: 0f 57 c0                         xorps  xmm0,xmm0
4130973e: 0f 11 46 10                      movups XMMWORD PTR [esi+0x10],xmm0
41309742: c7 46 24 00 00 00 00             mov    DWORD PTR [esi+0x24],0x0
41309749: c7 46 20 00 00 00 00             mov    DWORD PTR [esi+0x20],0x0
41309750: 8b 7a 10                         mov    edi,DWORD PTR [edx+0x10]
41309753: 83 7a 14 10                      cmp    DWORD PTR [edx+0x14],0x10
41309757: 89 c8                            mov    eax,ecx
41309759: 72 02                            jb     0x4130975d
4130975b: 8b 12                            mov    edx,DWORD PTR [edx]
4130975d: 85 ff                            test   edi,edi
4130975f: 0f 88 e4 00 00 00                js     0x41309849
41309765: 83 ff 0f                         cmp    edi,0xf
41309768: 77 1c                            ja     0x41309786
4130976a: 89 f1                            mov    ecx,esi
4130976c: 83 c1 10                         add    ecx,0x10
4130976f: 89 7e 20                         mov    DWORD PTR [esi+0x20],edi
41309772: c7 46 24 0f 00 00 00             mov    DWORD PTR [esi+0x24],0xf
41309779: 0f 10 02                         movups xmm0,XMMWORD PTR [edx]
4130977c: 0f 11 01                         movups XMMWORD PTR [ecx],xmm0
4130977f: 89 f2                            mov    edx,esi
41309781: e9 85 00 00 00                   jmp    0x4130980b
41309786: 89 55 d8                         mov    DWORD PTR [ebp-0x28],edx
41309789: 89 75 d4                         mov    DWORD PTR [ebp-0x2c],esi
4130978c: c7 46 24 0f 00 00 00             mov    DWORD PTR [esi+0x24],0xf
41309793: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41309796: 89 f8                            mov    eax,edi
41309798: 83 c8 0f                         or     eax,0xf
4130979b: 83 f8 17                         cmp    eax,0x17
4130979e: b9 16 00 00 00                   mov    ecx,0x16
413097a3: 0f 43 c8                         cmovae ecx,eax
413097a6: 81 f9 ff 0f 00 00                cmp    ecx,0xfff
413097ac: 89 4d d0                         mov    DWORD PTR [ebp-0x30],ecx
413097af: 72 20                            jb     0x413097d1
413097b1: 8d 41 24                         lea    eax,[ecx+0x24]
413097b4: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
413097bb: 50                               push   eax
413097bc: e8 bb e3 a9 00                   call   0x41da7b7c
413097c1: 83 c4 04                         add    esp,0x4
413097c4: 89 c1                            mov    ecx,eax
413097c6: 83 c0 23                         add    eax,0x23
413097c9: 83 e0 e0                         and    eax,0xffffffe0
413097cc: 89 48 fc                         mov    DWORD PTR [eax-0x4],ecx
413097cf: eb 13                            jmp    0x413097e4
413097d1: 8d 41 01                         lea    eax,[ecx+0x1]
413097d4: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
413097db: 50                               push   eax
413097dc: e8 9b e3 a9 00                   call   0x41da7b7c
413097e1: 83 c4 04                         add    esp,0x4
413097e4: 8b 75 d4                         mov    esi,DWORD PTR [ebp-0x2c]
413097e7: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
413097ea: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
413097ed: 89 46 10                         mov    DWORD PTR [esi+0x10],eax
413097f0: 89 56 20                         mov    DWORD PTR [esi+0x20],edx
413097f3: 8b 7d d0                         mov    edi,DWORD PTR [ebp-0x30]
413097f6: 89 7e 24                         mov    DWORD PTR [esi+0x24],edi
413097f9: 42                               inc    edx
413097fa: 52                               push   edx
413097fb: 51                               push   ecx
413097fc: 50                               push   eax
413097fd: e8 9e 31 d0 00                   call   0x4200c9a0
41309802: 83 c4 0c                         add    esp,0xc
41309805: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
41309808: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4130980b: 8b 4d 0c                         mov    ecx,DWORD PTR [ebp+0xc]
4130980e: c6 46 28 00                      mov    BYTE PTR [esi+0x28],0x0
41309812: c7 46 30 00 00 00 00             mov    DWORD PTR [esi+0x30],0x0
41309819: 89 0a                            mov    DWORD PTR [edx],ecx
4130981b: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
4130981e: 89 4a 04                         mov    DWORD PTR [edx+0x4],ecx
41309821: 8b 50 04                         mov    edx,DWORD PTR [eax+0x4]
41309824: 89 4a 08                         mov    DWORD PTR [edx+0x8],ecx
41309827: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4130982a: c6 41 0c 00                      mov    BYTE PTR [ecx+0xc],0x0
4130982e: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
41309831: c6 41 0d 00                      mov    BYTE PTR [ecx+0xd],0x0
41309835: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41309838: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4130983f: 83 c4 24                         add    esp,0x24
41309842: 5e                               pop    esi
41309843: 5f                               pop    edi
41309844: 5b                               pop    ebx
41309845: 5d                               pop    ebp
41309846: c2 14 00                         ret    0x14
41309849: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41309850: e8 fb 26 fc ff                   call   0x412cbf50
41309855: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41309860: 55                               push   ebp
41309861: 83 ec 0c                         sub    esp,0xc
41309864: 83 c5 0c                         add    ebp,0xc
41309867: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4130986a: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4130986d: 85 c0                            test   eax,eax
4130986f: 74 0b                            je     0x4130987c
41309871: 6a 38                            push   0x38
41309873: 50                               push   eax
41309874: e8 6c e3 a9 00                   call   0x41da7be5
41309879: 83 c4 08                         add    esp,0x8
4130987c: 83 c4 0c                         add    esp,0xc
4130987f: 5d                               pop    ebp
41309880: c3                               ret
41309881: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41309890: 55                               push   ebp
41309891: 83 ec 0c                         sub    esp,0xc
41309894: 83 c5 0c                         add    ebp,0xc
41309897: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4130989a: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4130989d: 85 c0                            test   eax,eax
4130989f: 74 0b                            je     0x413098ac
413098a1: 6a 38                            push   0x38
413098a3: 50                               push   eax
413098a4: e8 3c e3 a9 00                   call   0x41da7be5
413098a9: 83 c4 08                         add    esp,0x8
413098ac: 83 c4 0c                         add    esp,0xc
413098af: 5d                               pop    ebp
413098b0: c3                               ret
```

## allocateCString · 0x4130a840

```asm
4130a840: 55                               push   ebp
4130a841: 89 e5                            mov    ebp,esp
4130a843: 53                               push   ebx
4130a844: 57                               push   edi
4130a845: 56                               push   esi
4130a846: 83 ec 1c                         sub    esp,0x1c
4130a849: 8b 75 08                         mov    esi,DWORD PTR [ebp+0x8]
4130a84c: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4130a84f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4130a856: 8d 45 e8                         lea    eax,[ebp-0x18]
4130a859: c7 45 ec 50 c5 32 41             mov    DWORD PTR [ebp-0x14],0x4132c550
4130a860: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4130a867: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4130a86a: 64 a3 00 00 00 00                mov    fs:0x0,eax
4130a870: 6a 18                            push   0x18
4130a872: e8 05 d3 a9 00                   call   0x41da7b7c
4130a877: 83 c4 04                         add    esp,0x4
4130a87a: 89 c7                            mov    edi,eax
4130a87c: 0f 57 c0                         xorps  xmm0,xmm0
4130a87f: 0f 11 00                         movups XMMWORD PTR [eax],xmm0
4130a882: c7 40 14 00 00 00 00             mov    DWORD PTR [eax+0x14],0x0
4130a889: c7 40 10 00 00 00 00             mov    DWORD PTR [eax+0x10],0x0
4130a890: 56                               push   esi
4130a891: e8 1a 93 d2 00                   call   0x42033bb0
4130a896: 83 c4 04                         add    esp,0x4
4130a899: 85 c0                            test   eax,eax
4130a89b: 0f 88 b2 00 00 00                js     0x4130a953
4130a8a1: 89 c3                            mov    ebx,eax
4130a8a3: 83 f8 0f                         cmp    eax,0xf
4130a8a6: 77 19                            ja     0x4130a8c1
4130a8a8: 89 5f 10                         mov    DWORD PTR [edi+0x10],ebx
4130a8ab: c7 47 14 0f 00 00 00             mov    DWORD PTR [edi+0x14],0xf
4130a8b2: 53                               push   ebx
4130a8b3: 56                               push   esi
4130a8b4: 57                               push   edi
4130a8b5: e8 e6 20 d0 00                   call   0x4200c9a0
4130a8ba: 83 c4 0c                         add    esp,0xc
4130a8bd: 01 fb                            add    ebx,edi
4130a8bf: eb 7c                            jmp    0x4130a93d
4130a8c1: 89 7d e0                         mov    DWORD PTR [ebp-0x20],edi
4130a8c4: c7 47 14 0f 00 00 00             mov    DWORD PTR [edi+0x14],0xf
4130a8cb: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
4130a8ce: 83 cb 0f                         or     ebx,0xf
4130a8d1: 83 fb 17                         cmp    ebx,0x17
4130a8d4: b9 16 00 00 00                   mov    ecx,0x16
4130a8d9: 0f 43 cb                         cmovae ecx,ebx
4130a8dc: 81 f9 ff 0f 00 00                cmp    ecx,0xfff
4130a8e2: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4130a8e5: 72 20                            jb     0x4130a907
4130a8e7: 8d 41 24                         lea    eax,[ecx+0x24]
4130a8ea: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4130a8f1: 50                               push   eax
4130a8f2: e8 85 d2 a9 00                   call   0x41da7b7c
4130a8f7: 83 c4 04                         add    esp,0x4
4130a8fa: 89 c6                            mov    esi,eax
4130a8fc: 83 c6 23                         add    esi,0x23
4130a8ff: 83 e6 e0                         and    esi,0xffffffe0
4130a902: 89 46 fc                         mov    DWORD PTR [esi-0x4],eax
4130a905: eb 15                            jmp    0x4130a91c
4130a907: 8d 41 01                         lea    eax,[ecx+0x1]
4130a90a: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4130a911: 50                               push   eax
4130a912: e8 65 d2 a9 00                   call   0x41da7b7c
4130a917: 83 c4 04                         add    esp,0x4
4130a91a: 89 c6                            mov    esi,eax
4130a91c: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4130a91f: 8b 5d dc                         mov    ebx,DWORD PTR [ebp-0x24]
4130a922: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
4130a925: 89 37                            mov    DWORD PTR [edi],esi
4130a927: 89 5f 10                         mov    DWORD PTR [edi+0x10],ebx
4130a92a: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
4130a92d: 89 4f 14                         mov    DWORD PTR [edi+0x14],ecx
4130a930: 53                               push   ebx
4130a931: 50                               push   eax
4130a932: 56                               push   esi
4130a933: e8 68 20 d0 00                   call   0x4200c9a0
4130a938: 83 c4 0c                         add    esp,0xc
4130a93b: 01 f3                            add    ebx,esi
4130a93d: c6 03 00                         mov    BYTE PTR [ebx],0x0
4130a940: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4130a943: 64 a3 00 00 00 00                mov    fs:0x0,eax
4130a949: 89 f8                            mov    eax,edi
4130a94b: 83 c4 1c                         add    esp,0x1c
4130a94e: 5e                               pop    esi
4130a94f: 5f                               pop    edi
4130a950: 5b                               pop    ebx
4130a951: 5d                               pop    ebp
4130a952: c3                               ret
4130a953: 89 7d e0                         mov    DWORD PTR [ebp-0x20],edi
4130a956: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4130a95d: e8 ee 15 fc ff                   call   0x412cbf50
4130a962: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4130a970: 55                               push   ebp
4130a971: 83 ec 0c                         sub    esp,0xc
4130a974: 83 c5 0c                         add    ebp,0xc
4130a977: 6a 18                            push   0x18
4130a979: ff 75 e0                         push   DWORD PTR [ebp-0x20]
4130a97c: e8 64 d2 a9 00                   call   0x41da7be5
4130a981: 83 c4 14                         add    esp,0x14
4130a984: 5d                               pop    ebp
4130a985: c3                               ret
```

## makeCString · 0x4131bff0

```asm
4131bff0: 55                               push   ebp
4131bff1: 53                               push   ebx
4131bff2: 57                               push   edi
4131bff3: 56                               push   esi
4131bff4: 89 ce                            mov    esi,ecx
4131bff6: 8b 5c 24 14                      mov    ebx,DWORD PTR [esp+0x14]
4131bffa: 0f 57 c0                         xorps  xmm0,xmm0
4131bffd: 0f 11 01                         movups XMMWORD PTR [ecx],xmm0
4131c000: c7 41 14 00 00 00 00             mov    DWORD PTR [ecx+0x14],0x0
4131c007: c7 41 10 00 00 00 00             mov    DWORD PTR [ecx+0x10],0x0
4131c00e: 53                               push   ebx
4131c00f: e8 9c 7b d1 00                   call   0x42033bb0
4131c014: 83 c4 04                         add    esp,0x4
4131c017: 85 c0                            test   eax,eax
4131c019: 0f 88 88 00 00 00                js     0x4131c0a7
4131c01f: 89 c7                            mov    edi,eax
4131c021: 83 f8 0f                         cmp    eax,0xf
4131c024: 77 19                            ja     0x4131c03f
4131c026: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
4131c029: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
4131c030: 57                               push   edi
4131c031: 53                               push   ebx
4131c032: 56                               push   esi
4131c033: e8 68 09 cf 00                   call   0x4200c9a0
4131c038: 83 c4 0c                         add    esp,0xc
4131c03b: 01 f7                            add    edi,esi
4131c03d: eb 5c                            jmp    0x4131c09b
4131c03f: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
4131c046: 89 f8                            mov    eax,edi
4131c048: 83 c8 0f                         or     eax,0xf
4131c04b: 83 f8 17                         cmp    eax,0x17
4131c04e: bd 16 00 00 00                   mov    ebp,0x16
4131c053: 0f 43 e8                         cmovae ebp,eax
4131c056: 81 fd ff 0f 00 00                cmp    ebp,0xfff
4131c05c: 72 17                            jb     0x4131c075
4131c05e: 8d 45 24                         lea    eax,[ebp+0x24]
4131c061: 50                               push   eax
4131c062: e8 15 bb a8 00                   call   0x41da7b7c
4131c067: 83 c4 04                         add    esp,0x4
4131c06a: 8d 58 23                         lea    ebx,[eax+0x23]
4131c06d: 83 e3 e0                         and    ebx,0xffffffe0
4131c070: 89 43 fc                         mov    DWORD PTR [ebx-0x4],eax
4131c073: eb 0e                            jmp    0x4131c083
4131c075: 8d 45 01                         lea    eax,[ebp+0x1]
4131c078: 50                               push   eax
4131c079: e8 fe ba a8 00                   call   0x41da7b7c
4131c07e: 83 c4 04                         add    esp,0x4
4131c081: 89 c3                            mov    ebx,eax
4131c083: 89 1e                            mov    DWORD PTR [esi],ebx
4131c085: 89 7e 10                         mov    DWORD PTR [esi+0x10],edi
4131c088: 89 6e 14                         mov    DWORD PTR [esi+0x14],ebp
4131c08b: 57                               push   edi
4131c08c: ff 74 24 18                      push   DWORD PTR [esp+0x18]
4131c090: 53                               push   ebx
4131c091: e8 0a 09 cf 00                   call   0x4200c9a0
4131c096: 83 c4 0c                         add    esp,0xc
4131c099: 01 df                            add    edi,ebx
4131c09b: c6 07 00                         mov    BYTE PTR [edi],0x0
4131c09e: 89 f0                            mov    eax,esi
4131c0a0: 5e                               pop    esi
4131c0a1: 5f                               pop    edi
4131c0a2: 5b                               pop    ebx
4131c0a3: 5d                               pop    ebp
4131c0a4: c2 04 00                         ret    0x4
4131c0a7: e8 a4 fe fa ff                   call   0x412cbf50
```

## copyStoredString · 0x41327050

```asm
41327050: 55                               push   ebp
41327051: 89 e5                            mov    ebp,esp
41327053: 53                               push   ebx
41327054: 57                               push   edi
41327055: 56                               push   esi
41327056: 83 ec 20                         sub    esp,0x20
41327059: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4132705c: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4132705f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41327066: 8d 45 e8                         lea    eax,[ebp-0x18]
41327069: c7 45 ec d0 bb 32 41             mov    DWORD PTR [ebp-0x14],0x4132bbd0
41327070: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41327077: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4132707a: 64 a3 00 00 00 00                mov    fs:0x0,eax
41327080: 6a 18                            push   0x18
41327082: e8 f5 0a a8 00                   call   0x41da7b7c
41327087: 83 c4 04                         add    esp,0x4
4132708a: 89 c6                            mov    esi,eax
4132708c: 0f 57 c0                         xorps  xmm0,xmm0
4132708f: 0f 11 00                         movups XMMWORD PTR [eax],xmm0
41327092: c7 40 14 00 00 00 00             mov    DWORD PTR [eax+0x14],0x0
41327099: c7 40 10 00 00 00 00             mov    DWORD PTR [eax+0x10],0x0
413270a0: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
413270a3: 83 7f 14 10                      cmp    DWORD PTR [edi+0x14],0x10
413270a7: 72 02                            jb     0x413270ab
413270a9: 8b 3f                            mov    edi,DWORD PTR [edi]
413270ab: 85 c0                            test   eax,eax
413270ad: 0f 88 a6 00 00 00                js     0x41327159
413270b3: 83 f8 0f                         cmp    eax,0xf
413270b6: 77 12                            ja     0x413270ca
413270b8: 89 46 10                         mov    DWORD PTR [esi+0x10],eax
413270bb: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
413270c2: 0f 10 07                         movups xmm0,XMMWORD PTR [edi]
413270c5: 0f 11 06                         movups XMMWORD PTR [esi],xmm0
413270c8: eb 7c                            jmp    0x41327146
413270ca: 89 7d d8                         mov    DWORD PTR [ebp-0x28],edi
413270cd: 89 75 e0                         mov    DWORD PTR [ebp-0x20],esi
413270d0: c7 46 14 0f 00 00 00             mov    DWORD PTR [esi+0x14],0xf
413270d7: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
413270da: 83 c8 0f                         or     eax,0xf
413270dd: 83 f8 17                         cmp    eax,0x17
413270e0: b9 16 00 00 00                   mov    ecx,0x16
413270e5: 0f 43 c8                         cmovae ecx,eax
413270e8: 81 f9 ff 0f 00 00                cmp    ecx,0xfff
413270ee: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
413270f1: 72 20                            jb     0x41327113
413270f3: 8d 41 24                         lea    eax,[ecx+0x24]
413270f6: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
413270fd: 50                               push   eax
413270fe: e8 79 0a a8 00                   call   0x41da7b7c
41327103: 83 c4 04                         add    esp,0x4
41327106: 89 c1                            mov    ecx,eax
41327108: 83 c0 23                         add    eax,0x23
4132710b: 83 e0 e0                         and    eax,0xffffffe0
4132710e: 89 48 fc                         mov    DWORD PTR [eax-0x4],ecx
41327111: eb 13                            jmp    0x41327126
41327113: 8d 41 01                         lea    eax,[ecx+0x1]
41327116: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4132711d: 50                               push   eax
4132711e: e8 59 0a a8 00                   call   0x41da7b7c
41327123: 83 c4 04                         add    esp,0x4
41327126: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
41327129: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4132712c: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
4132712f: 89 06                            mov    DWORD PTR [esi],eax
41327131: 89 56 10                         mov    DWORD PTR [esi+0x10],edx
41327134: 8b 7d d4                         mov    edi,DWORD PTR [ebp-0x2c]
41327137: 89 7e 14                         mov    DWORD PTR [esi+0x14],edi
4132713a: 42                               inc    edx
4132713b: 52                               push   edx
4132713c: 51                               push   ecx
4132713d: 50                               push   eax
4132713e: e8 5d 58 ce 00                   call   0x4200c9a0
41327143: 83 c4 0c                         add    esp,0xc
41327146: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41327149: 64 a3 00 00 00 00                mov    fs:0x0,eax
4132714f: 89 f0                            mov    eax,esi
41327151: 83 c4 20                         add    esp,0x20
41327154: 5e                               pop    esi
41327155: 5f                               pop    edi
41327156: 5b                               pop    ebx
41327157: 5d                               pop    ebp
41327158: c3                               ret
41327159: 89 75 e0                         mov    DWORD PTR [ebp-0x20],esi
4132715c: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41327163: e8 e8 4d fa ff                   call   0x412cbf50
41327168: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41327170: 55                               push   ebp
41327171: 83 ec 0c                         sub    esp,0xc
41327174: 83 c5 0c                         add    ebp,0xc
41327177: 6a 18                            push   0x18
41327179: ff 75 e0                         push   DWORD PTR [ebp-0x20]
4132717c: e8 64 0a a8 00                   call   0x41da7be5
41327181: 83 c4 14                         add    esp,0x14
41327184: 5d                               pop    ebp
41327185: c3                               ret
```

## findOrMove · 0x413c5050

```asm
413c5050: 55                               push   ebp
413c5051: 53                               push   ebx
413c5052: 57                               push   edi
413c5053: 56                               push   esi
413c5054: 83 ec 14                         sub    esp,0x14
413c5057: 89 ce                            mov    esi,ecx
413c5059: 8b 5c 24 2c                      mov    ebx,DWORD PTR [esp+0x2c]
413c505d: 8b 39                            mov    edi,DWORD PTR [ecx]
413c505f: 8b 47 04                         mov    eax,DWORD PTR [edi+0x4]
413c5062: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
413c5066: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
413c506a: 74 18                            je     0x413c5084
413c506c: c7 04 24 00 00 00 00             mov    DWORD PTR [esp],0x0
413c5073: 89 c5                            mov    ebp,eax
413c5075: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
413c5079: 0f 85 e1 00 00 00                jne    0x413c5160
413c507f: e9 83 00 00 00                   jmp    0x413c5107
413c5084: 89 74 24 04                      mov    DWORD PTR [esp+0x4],esi
413c5088: 83 7b 14 10                      cmp    DWORD PTR [ebx+0x14],0x10
413c508c: 89 1c 24                         mov    DWORD PTR [esp],ebx
413c508f: 72 05                            jb     0x413c5096
413c5091: 8b 0b                            mov    ecx,DWORD PTR [ebx]
413c5093: 89 0c 24                         mov    DWORD PTR [esp],ecx
413c5096: 8b 5b 10                         mov    ebx,DWORD PTR [ebx+0x10]
413c5099: eb 37                            jmp    0x413c50d2
413c509b: 0f 1f 44 00 00                   nop    DWORD PTR [eax+eax*1+0x0]
413c50a0: 51                               push   ecx
413c50a1: ff 74 24 04                      push   DWORD PTR [esp+0x4]
413c50a5: 50                               push   eax
413c50a6: e8 72 62 c4 00                   call   0x4200b31d
413c50ab: 83 c4 0c                         add    esp,0xc
413c50ae: 31 d2                            xor    edx,edx
413c50b0: 39 de                            cmp    esi,ebx
413c50b2: 0f 92 c2                         setb   dl
413c50b5: 31 c9                            xor    ecx,ecx
413c50b7: 85 c0                            test   eax,eax
413c50b9: 0f 98 c1                         sets   cl
413c50bc: 0f 44 ca                         cmove  ecx,edx
413c50bf: 8d 45 08                         lea    eax,[ebp+0x8]
413c50c2: 84 c9                            test   cl,cl
413c50c4: 0f 44 fd                         cmove  edi,ebp
413c50c7: 0f 44 c5                         cmove  eax,ebp
413c50ca: 8b 00                            mov    eax,DWORD PTR [eax]
413c50cc: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
413c50d0: 75 1e                            jne    0x413c50f0
413c50d2: 89 c5                            mov    ebp,eax
413c50d4: 83 78 24 10                      cmp    DWORD PTR [eax+0x24],0x10
413c50d8: 72 06                            jb     0x413c50e0
413c50da: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
413c50dd: eb 04                            jmp    0x413c50e3
413c50df: 90                               nop
413c50e0: 8d 45 10                         lea    eax,[ebp+0x10]
413c50e3: 8b 75 20                         mov    esi,DWORD PTR [ebp+0x20]
413c50e6: 89 d9                            mov    ecx,ebx
413c50e8: 39 f3                            cmp    ebx,esi
413c50ea: 72 b4                            jb     0x413c50a0
413c50ec: 89 f1                            mov    ecx,esi
413c50ee: eb b0                            jmp    0x413c50a0
413c50f0: 80 f1 01                         xor    cl,0x1
413c50f3: 0f b6 c1                         movzx  eax,cl
413c50f6: 89 04 24                         mov    DWORD PTR [esp],eax
413c50f9: 8b 74 24 04                      mov    esi,DWORD PTR [esp+0x4]
413c50fd: 8b 5c 24 2c                      mov    ebx,DWORD PTR [esp+0x2c]
413c5101: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
413c5105: 75 59                            jne    0x413c5160
413c5107: 83 7f 24 10                      cmp    DWORD PTR [edi+0x24],0x10
413c510b: 89 74 24 04                      mov    DWORD PTR [esp+0x4],esi
413c510f: 72 05                            jb     0x413c5116
413c5111: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
413c5114: eb 03                            jmp    0x413c5119
413c5116: 8d 47 10                         lea    eax,[edi+0x10]
413c5119: 8b 77 20                         mov    esi,DWORD PTR [edi+0x20]
413c511c: 89 d9                            mov    ecx,ebx
413c511e: 8b 5b 10                         mov    ebx,DWORD PTR [ebx+0x10]
413c5121: 83 79 14 10                      cmp    DWORD PTR [ecx+0x14],0x10
413c5125: 72 06                            jb     0x413c512d
413c5127: 8b 4c 24 2c                      mov    ecx,DWORD PTR [esp+0x2c]
413c512b: 8b 09                            mov    ecx,DWORD PTR [ecx]
413c512d: 39 de                            cmp    esi,ebx
413c512f: 89 da                            mov    edx,ebx
413c5131: 0f 42 d6                         cmovb  edx,esi
413c5134: 52                               push   edx
413c5135: 50                               push   eax
413c5136: 51                               push   ecx
413c5137: e8 e1 61 c4 00                   call   0x4200b31d
413c513c: 83 c4 0c                         add    esp,0xc
413c513f: 31 c9                            xor    ecx,ecx
413c5141: 39 f3                            cmp    ebx,esi
413c5143: 0f 93 c1                         setae  cl
413c5146: 31 d2                            xor    edx,edx
413c5148: 85 c0                            test   eax,eax
413c514a: 0f 99 c2                         setns  dl
413c514d: 0f 44 d1                         cmove  edx,ecx
413c5150: 84 d2                            test   dl,dl
413c5152: 8b 74 24 04                      mov    esi,DWORD PTR [esp+0x4]
413c5156: 8b 5c 24 2c                      mov    ebx,DWORD PTR [esp+0x2c]
413c515a: 74 04                            je     0x413c5160
413c515c: 31 c9                            xor    ecx,ecx
413c515e: eb 7e                            jmp    0x413c51de
413c5160: 81 7e 04 24 49 92 04             cmp    DWORD PTR [esi+0x4],0x4924924
413c5167: 0f 84 84 00 00 00                je     0x413c51f1
413c516d: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
413c5171: 6a 38                            push   0x38
413c5173: e8 04 2a 9e 00                   call   0x41da7b7c
413c5178: 83 c4 04                         add    esp,0x4
413c517b: 89 c7                            mov    edi,eax
413c517d: f2 0f 10 43 10                   movsd  xmm0,QWORD PTR [ebx+0x10]
413c5182: f2 0f 11 40 20                   movsd  QWORD PTR [eax+0x20],xmm0
413c5187: 0f 10 03                         movups xmm0,XMMWORD PTR [ebx]
413c518a: 0f 11 40 10                      movups XMMWORD PTR [eax+0x10],xmm0
413c518e: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
413c5195: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
413c519c: c6 03 00                         mov    BYTE PTR [ebx],0x0
413c519f: c6 40 28 00                      mov    BYTE PTR [eax+0x28],0x0
413c51a3: c7 40 30 00 00 00 00             mov    DWORD PTR [eax+0x30],0x0
413c51aa: 8b 44 24 08                      mov    eax,DWORD PTR [esp+0x8]
413c51ae: 89 07                            mov    DWORD PTR [edi],eax
413c51b0: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
413c51b3: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
413c51b6: 66 c7 47 0c 00 00                mov    WORD PTR [edi+0xc],0x0
413c51bc: c7 44 24 10 00 00 00 00          mov    DWORD PTR [esp+0x10],0x0
413c51c4: 8d 4c 24 0c                      lea    ecx,[esp+0xc]
413c51c8: e8 53 94 ee ff                   call   0x412ae620
413c51cd: 89 f1                            mov    ecx,esi
413c51cf: 57                               push   edi
413c51d0: ff 74 24 04                      push   DWORD PTR [esp+0x4]
413c51d4: 55                               push   ebp
413c51d5: e8 b6 01 f0 ff                   call   0x412c5390
413c51da: 89 c7                            mov    edi,eax
413c51dc: b1 01                            mov    cl,0x1
413c51de: 8b 44 24 28                      mov    eax,DWORD PTR [esp+0x28]
413c51e2: 89 38                            mov    DWORD PTR [eax],edi
413c51e4: 88 48 04                         mov    BYTE PTR [eax+0x4],cl
413c51e7: 83 c4 14                         add    esp,0x14
413c51ea: 5e                               pop    esi
413c51eb: 5f                               pop    edi
413c51ec: 5b                               pop    ebx
413c51ed: 5d                               pop    ebp
413c51ee: c2 08 00                         ret    0x8
413c51f1: e8 2a 10 ef ff                   call   0x412b6220
```

## growWords · 0x41524f10

```asm
41524f10: 55                               push   ebp
41524f11: 53                               push   ebx
41524f12: 57                               push   edi
41524f13: 56                               push   esi
41524f14: 83 ec 0c                         sub    esp,0xc
41524f17: 8b 7c 24 20                      mov    edi,DWORD PTR [esp+0x20]
41524f1b: 81 ff 00 00 00 40                cmp    edi,0x40000000
41524f21: 0f 83 11 02 00 00                jae    0x41525138
41524f27: 89 cd                            mov    ebp,ecx
41524f29: 8b 09                            mov    ecx,DWORD PTR [ecx]
41524f2b: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41524f2e: 89 0c 24                         mov    DWORD PTR [esp],ecx
41524f31: 29 c8                            sub    eax,ecx
41524f33: c1 f8 02                         sar    eax,0x2
41524f36: 89 c6                            mov    esi,eax
41524f38: d1 ee                            shr    esi,1
41524f3a: b9 ff ff ff 3f                   mov    ecx,0x3fffffff
41524f3f: ba ff ff ff 3f                   mov    edx,0x3fffffff
41524f44: 29 f2                            sub    edx,esi
41524f46: 01 c6                            add    esi,eax
41524f48: 39 fe                            cmp    esi,edi
41524f4a: 0f 46 f7                         cmovbe esi,edi
41524f4d: 39 d0                            cmp    eax,edx
41524f4f: 0f 47 f1                         cmova  esi,ecx
41524f52: 81 fe 00 00 00 40                cmp    esi,0x40000000
41524f58: 0f 83 d5 01 00 00                jae    0x41525133
41524f5e: 8b 5d 04                         mov    ebx,DWORD PTR [ebp+0x4]
41524f61: 8d 04 b5 00 00 00 00             lea    eax,[esi*4+0x0]
41524f68: 81 fe 00 04 00 00                cmp    esi,0x400
41524f6e: 72 23                            jb     0x41524f93
41524f70: 81 fe f8 ff ff 3f                cmp    esi,0x3ffffff8
41524f76: 0f 83 b7 01 00 00                jae    0x41525133
41524f7c: 83 c0 23                         add    eax,0x23
41524f7f: 50                               push   eax
41524f80: e8 f7 2b 88 00                   call   0x41da7b7c
41524f85: 83 c4 04                         add    esp,0x4
41524f88: 8d 50 23                         lea    edx,[eax+0x23]
41524f8b: 83 e2 e0                         and    edx,0xffffffe0
41524f8e: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
41524f91: eb 13                            jmp    0x41524fa6
41524f93: 85 f6                            test   esi,esi
41524f95: 74 0d                            je     0x41524fa4
41524f97: 50                               push   eax
41524f98: e8 df 2b 88 00                   call   0x41da7b7c
41524f9d: 83 c4 04                         add    esp,0x4
41524fa0: 89 c2                            mov    edx,eax
41524fa2: eb 02                            jmp    0x41524fa6
41524fa4: 31 d2                            xor    edx,edx
41524fa6: 89 74 24 08                      mov    DWORD PTR [esp+0x8],esi
41524faa: 8b 4c 24 24                      mov    ecx,DWORD PTR [esp+0x24]
41524fae: 2b 1c 24                         sub    ebx,DWORD PTR [esp]
41524fb1: c1 fb 02                         sar    ebx,0x2
41524fb4: 89 14 24                         mov    DWORD PTR [esp],edx
41524fb7: 8d 04 9a                         lea    eax,[edx+ebx*4]
41524fba: 29 df                            sub    edi,ebx
41524fbc: 83 39 00                         cmp    DWORD PTR [ecx],0x0
41524fbf: 0f 84 a3 00 00 00                je     0x41525068
41524fc5: 85 ff                            test   edi,edi
41524fc7: 0f 84 aa 00 00 00                je     0x41525077
41524fcd: 83 ff 0c                         cmp    edi,0xc
41524fd0: 72 1d                            jb     0x41524fef
41524fd2: 8d 51 04                         lea    edx,[ecx+0x4]
41524fd5: 39 d0                            cmp    eax,edx
41524fd7: 0f 83 07 01 00 00                jae    0x415250e4
41524fdd: 8b 54 24 20                      mov    edx,DWORD PTR [esp+0x20]
41524fe1: 8b 34 24                         mov    esi,DWORD PTR [esp]
41524fe4: 8d 14 96                         lea    edx,[esi+edx*4]
41524fe7: 39 ca                            cmp    edx,ecx
41524fe9: 0f 86 f5 00 00 00                jbe    0x415250e4
41524fef: 89 fe                            mov    esi,edi
41524ff1: 8d 56 ff                         lea    edx,[esi-0x1]
41524ff4: 89 f7                            mov    edi,esi
41524ff6: 83 e7 07                         and    edi,0x7
41524ff9: 74 27                            je     0x41525022
41524ffb: 89 6c 24 04                      mov    DWORD PTR [esp+0x4],ebp
41524fff: 31 db                            xor    ebx,ebx
41525001: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41525010: 8b 29                            mov    ebp,DWORD PTR [ecx]
41525012: 89 28                            mov    DWORD PTR [eax],ebp
41525014: 83 c0 04                         add    eax,0x4
41525017: 43                               inc    ebx
41525018: 39 df                            cmp    edi,ebx
4152501a: 75 f4                            jne    0x41525010
4152501c: 29 de                            sub    esi,ebx
4152501e: 8b 6c 24 04                      mov    ebp,DWORD PTR [esp+0x4]
41525022: 83 fa 07                         cmp    edx,0x7
41525025: 72 50                            jb     0x41525077
41525027: 31 d2                            xor    edx,edx
41525029: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
41525030: 8b 39                            mov    edi,DWORD PTR [ecx]
41525032: 89 3c 90                         mov    DWORD PTR [eax+edx*4],edi
41525035: 8b 39                            mov    edi,DWORD PTR [ecx]
41525037: 89 7c 90 04                      mov    DWORD PTR [eax+edx*4+0x4],edi
4152503b: 8b 39                            mov    edi,DWORD PTR [ecx]
4152503d: 89 7c 90 08                      mov    DWORD PTR [eax+edx*4+0x8],edi
41525041: 8b 39                            mov    edi,DWORD PTR [ecx]
41525043: 89 7c 90 0c                      mov    DWORD PTR [eax+edx*4+0xc],edi
41525047: 8b 39                            mov    edi,DWORD PTR [ecx]
41525049: 89 7c 90 10                      mov    DWORD PTR [eax+edx*4+0x10],edi
4152504d: 8b 39                            mov    edi,DWORD PTR [ecx]
4152504f: 89 7c 90 14                      mov    DWORD PTR [eax+edx*4+0x14],edi
41525053: 8b 39                            mov    edi,DWORD PTR [ecx]
41525055: 89 7c 90 18                      mov    DWORD PTR [eax+edx*4+0x18],edi
41525059: 8b 39                            mov    edi,DWORD PTR [ecx]
4152505b: 89 7c 90 1c                      mov    DWORD PTR [eax+edx*4+0x1c],edi
4152505f: 83 c2 08                         add    edx,0x8
41525062: 39 d6                            cmp    esi,edx
41525064: 75 ca                            jne    0x41525030
41525066: eb 0f                            jmp    0x41525077
41525068: c1 e7 02                         shl    edi,0x2
4152506b: 57                               push   edi
4152506c: 6a 00                            push   0x0
4152506e: 50                               push   eax
4152506f: e8 ac 7e ae 00                   call   0x4200cf20
41525074: 83 c4 0c                         add    esp,0xc
41525077: 8b 45 00                         mov    eax,DWORD PTR [ebp+0x0]
4152507a: 8b 4d 04                         mov    ecx,DWORD PTR [ebp+0x4]
4152507d: 29 c1                            sub    ecx,eax
4152507f: 51                               push   ecx
41525080: 50                               push   eax
41525081: ff 74 24 08                      push   DWORD PTR [esp+0x8]
41525085: e8 16 79 ae 00                   call   0x4200c9a0
4152508a: 83 c4 0c                         add    esp,0xc
4152508d: 8b 4d 00                         mov    ecx,DWORD PTR [ebp+0x0]
41525090: 85 c9                            test   ecx,ecx
41525092: 8b 74 24 20                      mov    esi,DWORD PTR [esp+0x20]
41525096: 74 2c                            je     0x415250c4
41525098: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4152509b: 29 c8                            sub    eax,ecx
4152509d: 3d 00 10 00 00                   cmp    eax,0x1000
415250a2: 72 16                            jb     0x415250ba
415250a4: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
415250a7: 83 c1 fc                         add    ecx,0xfffffffc
415250aa: 29 d1                            sub    ecx,edx
415250ac: 83 f9 20                         cmp    ecx,0x20
415250af: 0f 83 88 00 00 00                jae    0x4152513d
415250b5: 83 c0 23                         add    eax,0x23
415250b8: 89 d1                            mov    ecx,edx
415250ba: 50                               push   eax
415250bb: 51                               push   ecx
415250bc: e8 24 2b 88 00                   call   0x41da7be5
415250c1: 83 c4 08                         add    esp,0x8
415250c4: 8b 0c 24                         mov    ecx,DWORD PTR [esp]
415250c7: 89 4d 00                         mov    DWORD PTR [ebp+0x0],ecx
415250ca: 8d 04 b1                         lea    eax,[ecx+esi*4]
415250cd: 89 45 04                         mov    DWORD PTR [ebp+0x4],eax
415250d0: 8b 44 24 08                      mov    eax,DWORD PTR [esp+0x8]
415250d4: 8d 04 81                         lea    eax,[ecx+eax*4]
415250d7: 89 45 08                         mov    DWORD PTR [ebp+0x8],eax
415250da: 83 c4 0c                         add    esp,0xc
415250dd: 5e                               pop    esi
415250de: 5f                               pop    edi
415250df: 5b                               pop    ebx
415250e0: 5d                               pop    ebp
415250e1: c2 08 00                         ret    0x8
415250e4: 89 6c 24 04                      mov    DWORD PTR [esp+0x4],ebp
415250e8: 89 fa                            mov    edx,edi
415250ea: 83 e2 f8                         and    edx,0xfffffff8
415250ed: 89 fe                            mov    esi,edi
415250ef: 83 e6 07                         and    esi,0x7
415250f2: 8d 04 90                         lea    eax,[eax+edx*4]
415250f5: 66 0f 6e 01                      movd   xmm0,DWORD PTR [ecx]
415250f9: 66 0f 70 c0 00                   pshufd xmm0,xmm0,0x0
415250fe: 8b 2c 24                         mov    ebp,DWORD PTR [esp]
41525101: 8d 1c 9d 10 00 00 00             lea    ebx,[ebx*4+0x10]
41525108: 01 eb                            add    ebx,ebp
4152510a: 31 ed                            xor    ebp,ebp
4152510c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41525110: f3 0f 7f 44 ab f0                movdqu XMMWORD PTR [ebx+ebp*4-0x10],xmm0
41525116: f3 0f 7f 04 ab                   movdqu XMMWORD PTR [ebx+ebp*4],xmm0
4152511b: 83 c5 08                         add    ebp,0x8
4152511e: 39 ea                            cmp    edx,ebp
41525120: 75 ee                            jne    0x41525110
41525122: 39 d7                            cmp    edi,edx
41525124: 8b 6c 24 04                      mov    ebp,DWORD PTR [esp+0x4]
41525128: 0f 84 49 ff ff ff                je     0x41525077
4152512e: e9 be fe ff ff                   jmp    0x41524ff1
41525133: e8 88 d3 d7 ff                   call   0x412a24c0
41525138: e8 c3 e3 d7 ff                   call   0x412a3500
4152513d: e8 ad 3b b0 00                   call   0x42028cef
```

## growFrames · 0x412f0f50

```asm
412f0f50: 55                               push   ebp
412f0f51: 53                               push   ebx
412f0f52: 57                               push   edi
412f0f53: 56                               push   esi
412f0f54: 83 ec 0c                         sub    esp,0xc
412f0f57: 89 ce                            mov    esi,ecx
412f0f59: 8b 29                            mov    ebp,DWORD PTR [ecx]
412f0f5b: 8b 79 04                         mov    edi,DWORD PTR [ecx+0x4]
412f0f5e: 29 ef                            sub    edi,ebp
412f0f60: c1 ff 02                         sar    edi,0x2
412f0f63: 47                               inc    edi
412f0f64: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
412f0f67: 29 e8                            sub    eax,ebp
412f0f69: c1 f8 02                         sar    eax,0x2
412f0f6c: 89 c3                            mov    ebx,eax
412f0f6e: d1 eb                            shr    ebx,1
412f0f70: b9 ff ff ff 3f                   mov    ecx,0x3fffffff
412f0f75: ba ff ff ff 3f                   mov    edx,0x3fffffff
412f0f7a: 29 da                            sub    edx,ebx
412f0f7c: 01 c3                            add    ebx,eax
412f0f7e: 39 fb                            cmp    ebx,edi
412f0f80: 0f 46 df                         cmovbe ebx,edi
412f0f83: 39 d0                            cmp    eax,edx
412f0f85: 0f 47 d9                         cmova  ebx,ecx
412f0f88: 81 fb 00 00 00 40                cmp    ebx,0x40000000
412f0f8e: 0f 83 ed 00 00 00                jae    0x412f1081
412f0f94: 8d 04 9d 00 00 00 00             lea    eax,[ebx*4+0x0]
412f0f9b: 81 fb 00 04 00 00                cmp    ebx,0x400
412f0fa1: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
412f0fa5: 89 2c 24                         mov    DWORD PTR [esp],ebp
412f0fa8: 72 23                            jb     0x412f0fcd
412f0faa: 81 fb f8 ff ff 3f                cmp    ebx,0x3ffffff8
412f0fb0: 0f 83 cb 00 00 00                jae    0x412f1081
412f0fb6: 83 c0 23                         add    eax,0x23
412f0fb9: 50                               push   eax
412f0fba: e8 bd 6b ab 00                   call   0x41da7b7c
412f0fbf: 83 c4 04                         add    esp,0x4
412f0fc2: 8d 78 23                         lea    edi,[eax+0x23]
412f0fc5: 83 e7 e0                         and    edi,0xffffffe0
412f0fc8: 89 47 fc                         mov    DWORD PTR [edi-0x4],eax
412f0fcb: eb 13                            jmp    0x412f0fe0
412f0fcd: 85 db                            test   ebx,ebx
412f0fcf: 74 0d                            je     0x412f0fde
412f0fd1: 50                               push   eax
412f0fd2: e8 a5 6b ab 00                   call   0x41da7b7c
412f0fd7: 83 c4 04                         add    esp,0x4
412f0fda: 89 c7                            mov    edi,eax
412f0fdc: eb 02                            jmp    0x412f0fe0
412f0fde: 31 ff                            xor    edi,edi
412f0fe0: 8b 44 24 24                      mov    eax,DWORD PTR [esp+0x24]
412f0fe4: 8b 6c 24 20                      mov    ebp,DWORD PTR [esp+0x20]
412f0fe8: 89 e9                            mov    ecx,ebp
412f0fea: 2b 0c 24                         sub    ecx,DWORD PTR [esp]
412f0fed: c1 f9 02                         sar    ecx,0x2
412f0ff0: 8d 14 8f                         lea    edx,[edi+ecx*4]
412f0ff3: 8b 00                            mov    eax,DWORD PTR [eax]
412f0ff5: 89 04 8f                         mov    DWORD PTR [edi+ecx*4],eax
412f0ff8: 39 6e 04                         cmp    DWORD PTR [esi+0x4],ebp
412f0ffb: 89 14 24                         mov    DWORD PTR [esp],edx
412f0ffe: 74 25                            je     0x412f1025
412f1000: 8d 42 04                         lea    eax,[edx+0x4]
412f1003: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
412f1007: 8b 06                            mov    eax,DWORD PTR [esi]
412f1009: 89 e9                            mov    ecx,ebp
412f100b: 29 c1                            sub    ecx,eax
412f100d: 51                               push   ecx
412f100e: 50                               push   eax
412f100f: 57                               push   edi
412f1010: e8 8b b9 d1 00                   call   0x4200c9a0
412f1015: 83 c4 0c                         add    esp,0xc
412f1018: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
412f101b: 29 e8                            sub    eax,ebp
412f101d: 50                               push   eax
412f101e: 55                               push   ebp
412f101f: ff 74 24 0c                      push   DWORD PTR [esp+0xc]
412f1023: eb 07                            jmp    0x412f102c
412f1025: 8b 06                            mov    eax,DWORD PTR [esi]
412f1027: 29 c5                            sub    ebp,eax
412f1029: 55                               push   ebp
412f102a: 50                               push   eax
412f102b: 57                               push   edi
412f102c: e8 6f b9 d1 00                   call   0x4200c9a0
412f1031: 83 c4 0c                         add    esp,0xc
412f1034: 8b 0e                            mov    ecx,DWORD PTR [esi]
412f1036: 85 c9                            test   ecx,ecx
412f1038: 8b 6c 24 08                      mov    ebp,DWORD PTR [esp+0x8]
412f103c: 74 28                            je     0x412f1066
412f103e: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
412f1041: 29 c8                            sub    eax,ecx
412f1043: 3d 00 10 00 00                   cmp    eax,0x1000
412f1048: 72 12                            jb     0x412f105c
412f104a: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412f104d: 83 c1 fc                         add    ecx,0xfffffffc
412f1050: 29 d1                            sub    ecx,edx
412f1052: 83 f9 20                         cmp    ecx,0x20
412f1055: 73 2f                            jae    0x412f1086
412f1057: 83 c0 23                         add    eax,0x23
412f105a: 89 d1                            mov    ecx,edx
412f105c: 50                               push   eax
412f105d: 51                               push   ecx
412f105e: e8 82 6b ab 00                   call   0x41da7be5
412f1063: 83 c4 08                         add    esp,0x8
412f1066: 89 3e                            mov    DWORD PTR [esi],edi
412f1068: 8d 04 af                         lea    eax,[edi+ebp*4]
412f106b: 89 46 04                         mov    DWORD PTR [esi+0x4],eax
412f106e: 8d 04 9f                         lea    eax,[edi+ebx*4]
412f1071: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
412f1074: 8b 04 24                         mov    eax,DWORD PTR [esp]
412f1077: 83 c4 0c                         add    esp,0xc
412f107a: 5e                               pop    esi
412f107b: 5f                               pop    edi
412f107c: 5b                               pop    ebx
412f107d: 5d                               pop    ebp
412f107e: c2 08 00                         ret    0x8
412f1081: e8 3a 14 fb ff                   call   0x412a24c0
412f1086: e8 64 7c d3 00                   call   0x42028cef
```
