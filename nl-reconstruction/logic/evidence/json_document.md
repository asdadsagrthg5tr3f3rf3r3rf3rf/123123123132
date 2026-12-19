# Сборка JSON и сообщения об ошибках

Инструкции x86 из дампа nl.bin. Адреса приведены относительно базы 0x412a0000. Расположенные в конце процедур блоки очистки сохранены.

## exceptionPrefix · 0x412ff650

```asm
412ff650: 55                               push   ebp
412ff651: 89 e5                            mov    ebp,esp
412ff653: 53                               push   ebx
412ff654: 57                               push   edi
412ff655: 56                               push   esi
412ff656: 83 ec 2c                         sub    esp,0x2c
412ff659: 8b 75 0c                         mov    esi,DWORD PTR [ebp+0xc]
412ff65c: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
412ff65f: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
412ff662: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
412ff669: 8d 4d e8                         lea    ecx,[ebp-0x18]
412ff66c: c7 45 ec a0 b4 32 41             mov    DWORD PTR [ebp-0x14],0x4132b4a0
412ff673: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
412ff67a: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
412ff67d: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
412ff684: 8d 7d c8                         lea    edi,[ebp-0x38]
412ff687: 50                               push   eax
412ff688: 57                               push   edi
412ff689: e8 e2 88 fa ff                   call   0x412a7f70
412ff68e: 83 c4 08                         add    esp,0x8
412ff691: c6 45 e3 2e                      mov    BYTE PTR [ebp-0x1d],0x2e
412ff695: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
412ff69c: 8d 45 e3                         lea    eax,[ebp-0x1d]
412ff69f: 68 e3 bd 17 42                   push   0x4217bde3
412ff6a4: 57                               push   edi
412ff6a5: 50                               push   eax
412ff6a6: 56                               push   esi
412ff6a7: 68 41 b3 17 42                   push   0x4217b341
412ff6ac: ff 75 08                         push   DWORD PTR [ebp+0x8]
412ff6af: e8 9c c3 fa ff                   call   0x412aba50
412ff6b4: 83 c4 18                         add    esp,0x18
412ff6b7: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
412ff6ba: 83 f8 10                         cmp    eax,0x10
412ff6bd: 72 2c                            jb     0x412ff6eb
412ff6bf: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
412ff6c2: 8d 70 01                         lea    esi,[eax+0x1]
412ff6c5: 81 fe 00 10 00 00                cmp    esi,0x1000
412ff6cb: 72 14                            jb     0x412ff6e1
412ff6cd: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
412ff6d0: 83 c1 fc                         add    ecx,0xfffffffc
412ff6d3: 29 d1                            sub    ecx,edx
412ff6d5: 83 f9 20                         cmp    ecx,0x20
412ff6d8: 73 25                            jae    0x412ff6ff
412ff6da: 83 c0 24                         add    eax,0x24
412ff6dd: 89 c6                            mov    esi,eax
412ff6df: 89 d1                            mov    ecx,edx
412ff6e1: 56                               push   esi
412ff6e2: 51                               push   ecx
412ff6e3: e8 fd 84 aa 00                   call   0x41da7be5
412ff6e8: 83 c4 08                         add    esp,0x8
412ff6eb: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
412ff6ee: 64 a3 00 00 00 00                mov    fs:0x0,eax
412ff6f4: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
412ff6f7: 83 c4 2c                         add    esp,0x2c
412ff6fa: 5e                               pop    esi
412ff6fb: 5f                               pop    edi
412ff6fc: 5b                               pop    ebx
412ff6fd: 5d                               pop    ebp
412ff6fe: c3                               ret
412ff6ff: e8 eb 95 d2 00                   call   0x42028cef
412ff704: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
412ff710: 55                               push   ebp
412ff711: 83 ec 18                         sub    esp,0x18
412ff714: 83 c5 0c                         add    ebp,0xc
412ff717: 8d 4d c8                         lea    ecx,[ebp-0x38]
412ff71a: e8 d1 ee fc ff                   call   0x412ce5f0
412ff71f: 83 c4 18                         add    esp,0x18
412ff722: 5d                               pop    ebp
412ff723: c3                               ret
```

## findOrInsert · 0x41312160

```asm
41312160: 55                               push   ebp
41312161: 53                               push   ebx
41312162: 57                               push   edi
41312163: 56                               push   esi
41312164: 83 ec 1c                         sub    esp,0x1c
41312167: 89 cb                            mov    ebx,ecx
41312169: 8b 4c 24 34                      mov    ecx,DWORD PTR [esp+0x34]
4131216d: 8b 3b                            mov    edi,DWORD PTR [ebx]
4131216f: 8b 47 04                         mov    eax,DWORD PTR [edi+0x4]
41312172: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
41312176: 89 7c 24 0c                      mov    DWORD PTR [esp+0xc],edi
4131217a: 74 18                            je     0x41312194
4131217c: c7 04 24 00 00 00 00             mov    DWORD PTR [esp],0x0
41312183: 89 c5                            mov    ebp,eax
41312185: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
41312189: 0f 85 db 00 00 00                jne    0x4131226a
4131218f: e9 83 00 00 00                   jmp    0x41312217
41312194: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
41312198: 83 79 14 10                      cmp    DWORD PTR [ecx+0x14],0x10
4131219c: 89 0c 24                         mov    DWORD PTR [esp],ecx
4131219f: 72 05                            jb     0x413121a6
413121a1: 8b 11                            mov    edx,DWORD PTR [ecx]
413121a3: 89 14 24                         mov    DWORD PTR [esp],edx
413121a6: 8b 71 10                         mov    esi,DWORD PTR [ecx+0x10]
413121a9: eb 37                            jmp    0x413121e2
413121ab: 0f 1f 44 00 00                   nop    DWORD PTR [eax+eax*1+0x0]
413121b0: 51                               push   ecx
413121b1: ff 74 24 04                      push   DWORD PTR [esp+0x4]
413121b5: 50                               push   eax
413121b6: e8 62 91 cf 00                   call   0x4200b31d
413121bb: 83 c4 0c                         add    esp,0xc
413121be: 31 d2                            xor    edx,edx
413121c0: 39 f3                            cmp    ebx,esi
413121c2: 0f 92 c2                         setb   dl
413121c5: 31 c9                            xor    ecx,ecx
413121c7: 85 c0                            test   eax,eax
413121c9: 0f 98 c1                         sets   cl
413121cc: 0f 44 ca                         cmove  ecx,edx
413121cf: 8d 45 08                         lea    eax,[ebp+0x8]
413121d2: 84 c9                            test   cl,cl
413121d4: 0f 44 fd                         cmove  edi,ebp
413121d7: 0f 44 c5                         cmove  eax,ebp
413121da: 8b 00                            mov    eax,DWORD PTR [eax]
413121dc: 80 78 0d 00                      cmp    BYTE PTR [eax+0xd],0x0
413121e0: 75 1e                            jne    0x41312200
413121e2: 89 c5                            mov    ebp,eax
413121e4: 83 78 24 10                      cmp    DWORD PTR [eax+0x24],0x10
413121e8: 72 06                            jb     0x413121f0
413121ea: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
413121ed: eb 04                            jmp    0x413121f3
413121ef: 90                               nop
413121f0: 8d 45 10                         lea    eax,[ebp+0x10]
413121f3: 8b 5d 20                         mov    ebx,DWORD PTR [ebp+0x20]
413121f6: 89 f1                            mov    ecx,esi
413121f8: 39 de                            cmp    esi,ebx
413121fa: 72 b4                            jb     0x413121b0
413121fc: 89 d9                            mov    ecx,ebx
413121fe: eb b0                            jmp    0x413121b0
41312200: 80 f1 01                         xor    cl,0x1
41312203: 0f b6 c1                         movzx  eax,cl
41312206: 89 04 24                         mov    DWORD PTR [esp],eax
41312209: 8b 5c 24 04                      mov    ebx,DWORD PTR [esp+0x4]
4131220d: 8b 4c 24 34                      mov    ecx,DWORD PTR [esp+0x34]
41312211: 80 7f 0d 00                      cmp    BYTE PTR [edi+0xd],0x0
41312215: 75 53                            jne    0x4131226a
41312217: 83 7f 24 10                      cmp    DWORD PTR [edi+0x24],0x10
4131221b: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
4131221f: 72 05                            jb     0x41312226
41312221: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
41312224: eb 03                            jmp    0x41312229
41312226: 8d 47 10                         lea    eax,[edi+0x10]
41312229: 8b 77 20                         mov    esi,DWORD PTR [edi+0x20]
4131222c: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
4131222f: 83 79 14 10                      cmp    DWORD PTR [ecx+0x14],0x10
41312233: 72 02                            jb     0x41312237
41312235: 8b 09                            mov    ecx,DWORD PTR [ecx]
41312237: 39 de                            cmp    esi,ebx
41312239: 89 da                            mov    edx,ebx
4131223b: 0f 42 d6                         cmovb  edx,esi
4131223e: 52                               push   edx
4131223f: 50                               push   eax
41312240: 51                               push   ecx
41312241: e8 d7 90 cf 00                   call   0x4200b31d
41312246: 83 c4 0c                         add    esp,0xc
41312249: 31 c9                            xor    ecx,ecx
4131224b: 39 f3                            cmp    ebx,esi
4131224d: 0f 93 c1                         setae  cl
41312250: 31 d2                            xor    edx,edx
41312252: 85 c0                            test   eax,eax
41312254: 0f 99 c2                         setns  dl
41312257: 0f 44 d1                         cmove  edx,ecx
4131225a: 84 d2                            test   dl,dl
4131225c: 8b 5c 24 04                      mov    ebx,DWORD PTR [esp+0x4]
41312260: 8b 4c 24 34                      mov    ecx,DWORD PTR [esp+0x34]
41312264: 74 04                            je     0x4131226a
41312266: 31 c9                            xor    ecx,ecx
41312268: eb 50                            jmp    0x413122ba
4131226a: 81 7b 04 24 49 92 04             cmp    DWORD PTR [ebx+0x4],0x4924924
41312271: 74 5a                            je     0x413122cd
41312273: 89 4c 24 10                      mov    DWORD PTR [esp+0x10],ecx
41312277: 8d 44 24 0b                      lea    eax,[esp+0xb]
4131227b: 8d 54 24 10                      lea    edx,[esp+0x10]
4131227f: 8d 7c 24 14                      lea    edi,[esp+0x14]
41312283: 89 f9                            mov    ecx,edi
41312285: 50                               push   eax
41312286: 52                               push   edx
41312287: 68 d0 ee 05 42                   push   0x4205eed0
4131228c: ff 74 24 18                      push   DWORD PTR [esp+0x18]
41312290: 53                               push   ebx
41312291: e8 4a 74 ff ff                   call   0x413096e0
41312296: 8b 74 24 18                      mov    esi,DWORD PTR [esp+0x18]
4131229a: c7 44 24 18 00 00 00 00          mov    DWORD PTR [esp+0x18],0x0
413122a2: 89 f9                            mov    ecx,edi
413122a4: e8 77 c3 f9 ff                   call   0x412ae620
413122a9: 89 d9                            mov    ecx,ebx
413122ab: 56                               push   esi
413122ac: ff 74 24 04                      push   DWORD PTR [esp+0x4]
413122b0: 55                               push   ebp
413122b1: e8 da 30 fb ff                   call   0x412c5390
413122b6: 89 c7                            mov    edi,eax
413122b8: b1 01                            mov    cl,0x1
413122ba: 8b 44 24 30                      mov    eax,DWORD PTR [esp+0x30]
413122be: 89 38                            mov    DWORD PTR [eax],edi
413122c0: 88 48 04                         mov    BYTE PTR [eax+0x4],cl
413122c3: 83 c4 1c                         add    esp,0x1c
413122c6: 5e                               pop    esi
413122c7: 5f                               pop    edi
413122c8: 5b                               pop    ebx
413122c9: 5d                               pop    ebp
413122ca: c2 08 00                         ret    0x8
413122cd: e8 4e 3f fa ff                   call   0x412b6220
```

## tooManyBits · 0x41517ff0

```asm
41517ff0: 68 16 8e 17 42                   push   0x42178e16
41517ff5: e8 f3 0c 89 00                   call   0x41da8ced
```

## openGap · 0x415238d0

```asm
415238d0: 55                               push   ebp
415238d1: 53                               push   ebx
415238d2: 57                               push   edi
415238d3: 56                               push   esi
415238d4: 83 ec 14                         sub    esp,0x14
415238d7: 89 cf                            mov    edi,ecx
415238d9: 8b 5c 24 30                      mov    ebx,DWORD PTR [esp+0x30]
415238dd: 8b 4c 24 28                      mov    ecx,DWORD PTR [esp+0x28]
415238e1: 8b 07                            mov    eax,DWORD PTR [edi]
415238e3: 29 c1                            sub    ecx,eax
415238e5: c1 e1 03                         shl    ecx,0x3
415238e8: 03 4c 24 2c                      add    ecx,DWORD PTR [esp+0x2c]
415238ec: 89 0c 24                         mov    DWORD PTR [esp],ecx
415238ef: 85 db                            test   ebx,ebx
415238f1: 0f 84 54 01 00 00                je     0x41523a4b
415238f7: 8b 4f 0c                         mov    ecx,DWORD PTR [edi+0xc]
415238fa: 89 ca                            mov    edx,ecx
415238fc: 81 f2 ff ff ff 7f                xor    edx,0x7fffffff
41523902: 39 da                            cmp    edx,ebx
41523904: 0f 82 4e 01 00 00                jb     0x41523a58
4152390a: c7 44 24 10 00 00 00 00          mov    DWORD PTR [esp+0x10],0x0
41523912: 8d 14 0b                         lea    edx,[ebx+ecx*1]
41523915: 83 c2 1f                         add    edx,0x1f
41523918: c1 ea 05                         shr    edx,0x5
4152391b: 8b 6f 04                         mov    ebp,DWORD PTR [edi+0x4]
4152391e: 89 e9                            mov    ecx,ebp
41523920: 29 c1                            sub    ecx,eax
41523922: c1 f9 02                         sar    ecx,0x2
41523925: 89 d6                            mov    esi,edx
41523927: 29 ce                            sub    esi,ecx
41523929: 73 05                            jae    0x41523930
4152392b: 8d 04 90                         lea    eax,[eax+edx*4]
4152392e: eb 39                            jmp    0x41523969
41523930: 76 3a                            jbe    0x4152396c
41523932: 8b 4f 08                         mov    ecx,DWORD PTR [edi+0x8]
41523935: 29 c1                            sub    ecx,eax
41523937: c1 f9 02                         sar    ecx,0x2
4152393a: 39 d1                            cmp    ecx,edx
4152393c: 73 0f                            jae    0x4152394d
4152393e: 8d 44 24 10                      lea    eax,[esp+0x10]
41523942: 89 f9                            mov    ecx,edi
41523944: 50                               push   eax
41523945: 52                               push   edx
41523946: e8 c5 15 00 00                   call   0x41524f10
4152394b: eb 1f                            jmp    0x4152396c
4152394d: 8d 04 b5 00 00 00 00             lea    eax,[esi*4+0x0]
41523954: 50                               push   eax
41523955: 6a 00                            push   0x0
41523957: 55                               push   ebp
41523958: e8 c3 95 ae 00                   call   0x4200cf20
4152395d: 83 c4 0c                         add    esp,0xc
41523960: 8d 04 b5 00 00 00 00             lea    eax,[esi*4+0x0]
41523967: 01 e8                            add    eax,ebp
41523969: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
4152396c: 8b 4f 0c                         mov    ecx,DWORD PTR [edi+0xc]
4152396f: 85 c9                            test   ecx,ecx
41523971: 0f 84 d1 00 00 00                je     0x41523a48
41523977: 89 c8                            mov    eax,ecx
41523979: c1 e8 05                         shr    eax,0x5
4152397c: 8d 90 00 00 00 f8                lea    edx,[eax-0x8000000]
41523982: 85 c9                            test   ecx,ecx
41523984: 0f 49 d0                         cmovns edx,eax
41523987: 89 c8                            mov    eax,ecx
41523989: 83 e0 1f                         and    eax,0x1f
4152398c: 01 cb                            add    ebx,ecx
4152398e: 8b 2c 24                         mov    ebp,DWORD PTR [esp]
41523991: 89 e9                            mov    ecx,ebp
41523993: c1 e9 05                         shr    ecx,0x5
41523996: 8d b1 00 00 00 f8                lea    esi,[ecx-0x8000000]
4152399c: 85 ed                            test   ebp,ebp
4152399e: 0f 49 f1                         cmovns esi,ecx
415239a1: 8b 0f                            mov    ecx,DWORD PTR [edi]
415239a3: 89 5f 0c                         mov    DWORD PTR [edi+0xc],ebx
415239a6: 83 e5 1f                         and    ebp,0x1f
415239a9: 89 6c 24 04                      mov    DWORD PTR [esp+0x4],ebp
415239ad: 39 f2                            cmp    edx,esi
415239af: 75 0a                            jne    0x415239bb
415239b1: 3b 44 24 04                      cmp    eax,DWORD PTR [esp+0x4]
415239b5: 0f 84 90 00 00 00                je     0x41523a4b
415239bb: 89 4c 24 08                      mov    DWORD PTR [esp+0x8],ecx
415239bf: 89 d9                            mov    ecx,ebx
415239c1: 83 e1 1f                         and    ecx,0x1f
415239c4: 89 df                            mov    edi,ebx
415239c6: c1 ef 05                         shr    edi,0x5
415239c9: 8d af 00 00 00 38                lea    ebp,[edi+0x38000000]
415239cf: 85 db                            test   ebx,ebx
415239d1: 0f 49 ef                         cmovns ebp,edi
415239d4: 8b 7c 24 08                      mov    edi,DWORD PTR [esp+0x8]
415239d8: 8d 34 b7                         lea    esi,[edi+esi*4]
415239db: 89 74 24 0c                      mov    DWORD PTR [esp+0xc],esi
415239df: 8d 1c af                         lea    ebx,[edi+ebp*4]
415239e2: 8d 2c 97                         lea    ebp,[edi+edx*4]
415239e5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415239f0: 83 f9 01                         cmp    ecx,0x1
415239f3: bf 00 00 00 00                   mov    edi,0x0
415239f8: 19 ff                            sbb    edi,edi
415239fa: 83 e9 01                         sub    ecx,0x1
415239fd: ba 1f 00 00 00                   mov    edx,0x1f
41523a02: 0f 42 ca                         cmovb  ecx,edx
41523a05: 83 f8 01                         cmp    eax,0x1
41523a08: be 00 00 00 00                   mov    esi,0x0
41523a0d: 19 f6                            sbb    esi,esi
41523a0f: 83 e8 01                         sub    eax,0x1
41523a12: 0f 42 c2                         cmovb  eax,edx
41523a15: 8d 1c bb                         lea    ebx,[ebx+edi*4]
41523a18: 8b 54 b5 00                      mov    edx,DWORD PTR [ebp+esi*4+0x0]
41523a1c: bf 01 00 00 00                   mov    edi,0x1
41523a21: d3 e7                            shl    edi,cl
41523a23: 0f a3 c2                         bt     edx,eax
41523a26: 73 08                            jae    0x41523a30
41523a28: 0b 3b                            or     edi,DWORD PTR [ebx]
41523a2a: eb 08                            jmp    0x41523a34
41523a2c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41523a30: f7 d7                            not    edi
41523a32: 23 3b                            and    edi,DWORD PTR [ebx]
41523a34: 8d 6c b5 00                      lea    ebp,[ebp+esi*4+0x0]
41523a38: 89 3b                            mov    DWORD PTR [ebx],edi
41523a3a: 3b 6c 24 0c                      cmp    ebp,DWORD PTR [esp+0xc]
41523a3e: 75 b0                            jne    0x415239f0
41523a40: 3b 44 24 04                      cmp    eax,DWORD PTR [esp+0x4]
41523a44: 75 aa                            jne    0x415239f0
41523a46: eb 03                            jmp    0x41523a4b
41523a48: 89 5f 0c                         mov    DWORD PTR [edi+0xc],ebx
41523a4b: 8b 04 24                         mov    eax,DWORD PTR [esp]
41523a4e: 83 c4 14                         add    esp,0x14
41523a51: 5e                               pop    esi
41523a52: 5f                               pop    edi
41523a53: 5b                               pop    ebx
41523a54: 5d                               pop    ebp
41523a55: c2 0c 00                         ret    0xc
41523a58: e8 93 45 ff ff                   call   0x41517ff0
```

## putContainer · 0x415467e0

```asm
415467e0: 55                               push   ebp
415467e1: 89 e5                            mov    ebp,esp
415467e3: 53                               push   ebx
415467e4: 57                               push   edi
415467e5: 56                               push   esi
415467e6: 83 ec 18                         sub    esp,0x18
415467e9: 89 cb                            mov    ebx,ecx
415467eb: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
415467ee: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415467f1: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415467f8: 8d 45 e8                         lea    eax,[ebp-0x18]
415467fb: c7 45 ec 20 51 55 41             mov    DWORD PTR [ebp-0x14],0x41555120
41546802: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41546809: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4154680c: 64 a3 00 00 00 00                mov    fs:0x0,eax
41546812: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41546815: 39 43 04                         cmp    DWORD PTR [ebx+0x4],eax
41546818: 74 30                            je     0x4154684a
4154681a: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4154681d: 80 38 02                         cmp    BYTE PTR [eax],0x2
41546820: 75 7d                            jne    0x4154689f
41546822: 8b 70 08                         mov    esi,DWORD PTR [eax+0x8]
41546825: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
41546828: 3b 46 08                         cmp    eax,DWORD PTR [esi+0x8]
4154682b: 0f 84 c5 00 00 00                je     0x415468f6
41546831: 0f b6 12                         movzx  edx,BYTE PTR [edx]
41546834: 88 10                            mov    BYTE PTR [eax],dl
41546836: 83 c0 08                         add    eax,0x8
41546839: 89 c1                            mov    ecx,eax
4154683b: 52                               push   edx
4154683c: e8 bf 1b 00 00                   call   0x41548400
41546841: 83 46 04 10                      add    DWORD PTR [esi+0x4],0x10
41546845: e9 b5 00 00 00                   jmp    0x415468ff
4154684a: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
4154684d: 50                               push   eax
4154684e: 83 ec 0c                         sub    esp,0xc
41546851: 89 e7                            mov    edi,esp
41546853: 0f b6 02                         movzx  eax,BYTE PTR [edx]
41546856: 88 07                            mov    BYTE PTR [edi],al
41546858: 8d 77 08                         lea    esi,[edi+0x8]
4154685b: 89 f1                            mov    ecx,esi
4154685d: 50                               push   eax
4154685e: e8 9d 1b 00 00                   call   0x41548400
41546863: 8b 0b                            mov    ecx,DWORD PTR [ebx]
41546865: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41546868: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4154686b: 88 11                            mov    BYTE PTR [ecx],dl
4154686d: 88 07                            mov    BYTE PTR [edi],al
4154686f: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
41546874: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
41546879: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
4154687e: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
41546883: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154688a: 89 f1                            mov    ecx,esi
4154688c: 50                               push   eax
4154688d: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
41546890: e8 8b 84 dc ff                   call   0x4130ed20
41546895: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41546898: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154689b: 8b 00                            mov    eax,DWORD PTR [eax]
4154689d: eb 6f                            jmp    0x4154690e
4154689f: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
415468a2: 50                               push   eax
415468a3: 83 ec 0c                         sub    esp,0xc
415468a6: 89 e7                            mov    edi,esp
415468a8: 0f b6 02                         movzx  eax,BYTE PTR [edx]
415468ab: 88 07                            mov    BYTE PTR [edi],al
415468ad: 8d 77 08                         lea    esi,[edi+0x8]
415468b0: 89 f1                            mov    ecx,esi
415468b2: 50                               push   eax
415468b3: e8 48 1b 00 00                   call   0x41548400
415468b8: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
415468bb: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
415468be: 0f b6 17                         movzx  edx,BYTE PTR [edi]
415468c1: 88 11                            mov    BYTE PTR [ecx],dl
415468c3: 88 07                            mov    BYTE PTR [edi],al
415468c5: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
415468ca: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
415468cf: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
415468d4: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
415468d9: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
415468e0: 89 f1                            mov    ecx,esi
415468e2: 50                               push   eax
415468e3: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
415468e6: e8 35 84 dc ff                   call   0x4130ed20
415468eb: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
415468ee: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
415468f1: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
415468f4: eb 18                            jmp    0x4154690e
415468f6: 89 f1                            mov    ecx,esi
415468f8: 52                               push   edx
415468f9: 50                               push   eax
415468fa: e8 81 db 00 00                   call   0x41554480
415468ff: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
41546902: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41546905: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41546908: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4154690b: 83 c0 f0                         add    eax,0xfffffff0
4154690e: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41546911: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41546918: 8d 65 f4                         lea    esp,[ebp-0xc]
4154691b: 5e                               pop    esi
4154691c: 5f                               pop    edi
4154691d: 5b                               pop    ebx
4154691e: 5d                               pop    ebp
4154691f: c2 04 00                         ret    0x4
41546922: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41546930: 55                               push   ebp
41546931: 83 ec 08                         sub    esp,0x8
41546934: 83 c5 0c                         add    ebp,0xc
41546937: e8 e9 38 ac 00                   call   0x4200a225
4154693c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41546940: 55                               push   ebp
41546941: 83 ec 08                         sub    esp,0x8
41546944: 83 c5 0c                         add    ebp,0xc
41546947: e8 d9 38 ac 00                   call   0x4200a225
```

## putUnsigned · 0x41546970

```asm
41546970: 55                               push   ebp
41546971: 89 e5                            mov    ebp,esp
41546973: 53                               push   ebx
41546974: 57                               push   edi
41546975: 56                               push   esi
41546976: 83 ec 18                         sub    esp,0x18
41546979: 89 cf                            mov    edi,ecx
4154697b: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4154697e: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41546981: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41546988: 8d 4d e8                         lea    ecx,[ebp-0x18]
4154698b: c7 45 ec b0 52 55 41             mov    DWORD PTR [ebp-0x14],0x415552b0
41546992: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41546999: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154699c: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
415469a3: 8b 4f 08                         mov    ecx,DWORD PTR [edi+0x8]
415469a6: 39 4f 04                         cmp    DWORD PTR [edi+0x4],ecx
415469a9: 74 43                            je     0x415469ee
415469ab: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
415469ae: 80 39 02                         cmp    BYTE PTR [ecx],0x2
415469b1: 0f 85 84 00 00 00                jne    0x41546a3b
415469b7: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
415469ba: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
415469bd: 3b 51 08                         cmp    edx,DWORD PTR [ecx+0x8]
415469c0: 0f 84 c4 00 00 00                je     0x41546a8a
415469c6: c6 02 00                         mov    BYTE PTR [edx],0x0
415469c9: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
415469d0: c7 42 08 00 00 00 00             mov    DWORD PTR [edx+0x8],0x0
415469d7: 8b 70 04                         mov    esi,DWORD PTR [eax+0x4]
415469da: 8b 00                            mov    eax,DWORD PTR [eax]
415469dc: c6 02 06                         mov    BYTE PTR [edx],0x6
415469df: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
415469e2: 89 72 0c                         mov    DWORD PTR [edx+0xc],esi
415469e5: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
415469e9: e9 a3 00 00 00                   jmp    0x41546a91
415469ee: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
415469f1: 50                               push   eax
415469f2: 83 ec 0c                         sub    esp,0xc
415469f5: 89 e2                            mov    edx,esp
415469f7: 8d 4a 08                         lea    ecx,[edx+0x8]
415469fa: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
415469fe: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546a03: 8b 37                            mov    esi,DWORD PTR [edi]
41546a05: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41546a08: c6 06 06                         mov    BYTE PTR [esi],0x6
41546a0b: 88 02                            mov    BYTE PTR [edx],al
41546a0d: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41546a12: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41546a17: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41546a1c: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546a21: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41546a28: 50                               push   eax
41546a29: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41546a2c: e8 ef 82 dc ff                   call   0x4130ed20
41546a31: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41546a34: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41546a37: 8b 00                            mov    eax,DWORD PTR [eax]
41546a39: eb 65                            jmp    0x41546aa0
41546a3b: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41546a3e: 50                               push   eax
41546a3f: 83 ec 0c                         sub    esp,0xc
41546a42: 89 e2                            mov    edx,esp
41546a44: 8d 4a 08                         lea    ecx,[edx+0x8]
41546a47: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41546a4b: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546a50: 8b 77 10                         mov    esi,DWORD PTR [edi+0x10]
41546a53: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41546a56: c6 06 06                         mov    BYTE PTR [esi],0x6
41546a59: 88 02                            mov    BYTE PTR [edx],al
41546a5b: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41546a60: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41546a65: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41546a6a: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546a6f: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41546a76: 50                               push   eax
41546a77: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41546a7a: e8 a1 82 dc ff                   call   0x4130ed20
41546a7f: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41546a82: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41546a85: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
41546a88: eb 16                            jmp    0x41546aa0
41546a8a: 50                               push   eax
41546a8b: 52                               push   edx
41546a8c: e8 6f 45 00 00                   call   0x4154b000
41546a91: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
41546a94: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41546a97: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41546a9a: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
41546a9d: 83 c0 f0                         add    eax,0xfffffff0
41546aa0: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41546aa3: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41546aaa: 8d 65 f4                         lea    esp,[ebp-0xc]
41546aad: 5e                               pop    esi
41546aae: 5f                               pop    edi
41546aaf: 5b                               pop    ebx
41546ab0: 5d                               pop    ebp
41546ab1: c2 04 00                         ret    0x4
41546ab4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41546ac0: 55                               push   ebp
41546ac1: 83 ec 08                         sub    esp,0x8
41546ac4: 83 c5 0c                         add    ebp,0xc
41546ac7: e8 59 37 ac 00                   call   0x4200a225
41546acc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41546ad0: 55                               push   ebp
41546ad1: 83 ec 08                         sub    esp,0x8
41546ad4: 83 c5 0c                         add    ebp,0xc
41546ad7: e8 49 37 ac 00                   call   0x4200a225
```

## copyBinary · 0x41546b80

```asm
41546b80: 55                               push   ebp
41546b81: 89 e5                            mov    ebp,esp
41546b83: 53                               push   ebx
41546b84: 57                               push   edi
41546b85: 56                               push   esi
41546b86: 83 e4 f8                         and    esp,0xfffffff8
41546b89: 83 ec 48                         sub    esp,0x48
41546b8c: 89 e6                            mov    esi,esp
41546b8e: 89 6e 30                         mov    DWORD PTR [esi+0x30],ebp
41546b91: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
41546b94: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
41546b97: 89 66 34                         mov    DWORD PTR [esi+0x34],esp
41546b9a: c7 46 40 ff ff ff ff             mov    DWORD PTR [esi+0x40],0xffffffff
41546ba1: 8d 46 38                         lea    eax,[esi+0x38]
41546ba4: c7 46 3c e0 51 55 41             mov    DWORD PTR [esi+0x3c],0x415551e0
41546bab: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
41546bb2: 89 4e 38                         mov    DWORD PTR [esi+0x38],ecx
41546bb5: 64 a3 00 00 00 00                mov    fs:0x0,eax
41546bbb: 8d 4b 08                         lea    ecx,[ebx+0x8]
41546bbe: 0f b6 03                         movzx  eax,BYTE PTR [ebx]
41546bc1: 89 4e 0c                         mov    DWORD PTR [esi+0xc],ecx
41546bc4: 50                               push   eax
41546bc5: e8 56 81 dc ff                   call   0x4130ed20
41546bca: c6 03 08                         mov    BYTE PTR [ebx],0x8
41546bcd: c7 46 10 00 00 00 00             mov    DWORD PTR [esi+0x10],0x0
41546bd4: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
41546bdb: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41546be2: 8b 5f 04                         mov    ebx,DWORD PTR [edi+0x4]
41546be5: 2b 1f                            sub    ebx,DWORD PTR [edi]
41546be7: 74 25                            je     0x41546c0e
41546be9: 0f 88 ca 00 00 00                js     0x41546cb9
41546bef: 81 fb 00 10 00 00                cmp    ebx,0x1000
41546bf5: 72 2d                            jb     0x41546c24
41546bf7: 8d 43 23                         lea    eax,[ebx+0x23]
41546bfa: 50                               push   eax
41546bfb: e8 7c 0f 86 00                   call   0x41da7b7c
41546c00: 83 c4 04                         add    esp,0x4
41546c03: 8d 48 23                         lea    ecx,[eax+0x23]
41546c06: 83 e1 e0                         and    ecx,0xffffffe0
41546c09: 89 41 fc                         mov    DWORD PTR [ecx-0x4],eax
41546c0c: eb 21                            jmp    0x41546c2f
41546c0e: c7 46 04 00 00 00 00             mov    DWORD PTR [esi+0x4],0x0
41546c15: c7 06 00 00 00 00                mov    DWORD PTR [esi],0x0
41546c1b: c7 46 08 00 00 00 00             mov    DWORD PTR [esi+0x8],0x0
41546c22: eb 3a                            jmp    0x41546c5e
41546c24: 53                               push   ebx
41546c25: e8 52 0f 86 00                   call   0x41da7b7c
41546c2a: 83 c4 04                         add    esp,0x4
41546c2d: 89 c1                            mov    ecx,eax
41546c2f: 89 4e 10                         mov    DWORD PTR [esi+0x10],ecx
41546c32: 01 cb                            add    ebx,ecx
41546c34: 89 5e 08                         mov    DWORD PTR [esi+0x8],ebx
41546c37: 89 5e 18                         mov    DWORD PTR [esi+0x18],ebx
41546c3a: 8b 07                            mov    eax,DWORD PTR [edi]
41546c3c: 8b 55 0c                         mov    edx,DWORD PTR [ebp+0xc]
41546c3f: 8b 7a 04                         mov    edi,DWORD PTR [edx+0x4]
41546c42: 29 c7                            sub    edi,eax
41546c44: 57                               push   edi
41546c45: 50                               push   eax
41546c46: 51                               push   ecx
41546c47: 89 cb                            mov    ebx,ecx
41546c49: e8 52 5d ac 00                   call   0x4200c9a0
41546c4e: 83 c4 0c                         add    esp,0xc
41546c51: 89 5e 04                         mov    DWORD PTR [esi+0x4],ebx
41546c54: 01 df                            add    edi,ebx
41546c56: 89 3e                            mov    DWORD PTR [esi],edi
41546c58: 89 7e 14                         mov    DWORD PTR [esi+0x14],edi
41546c5b: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
41546c5e: 0f b6 47 18                      movzx  eax,BYTE PTR [edi+0x18]
41546c62: 88 46 28                         mov    BYTE PTR [esi+0x28],al
41546c65: f2 0f 10 47 10                   movsd  xmm0,QWORD PTR [edi+0x10]
41546c6a: f2 0f 11 46 20                   movsd  QWORD PTR [esi+0x20],xmm0
41546c6f: c7 46 40 00 00 00 00             mov    DWORD PTR [esi+0x40],0x0
41546c76: 6a 20                            push   0x20
41546c78: e8 ff 0e 86 00                   call   0x41da7b7c
41546c7d: 83 c4 04                         add    esp,0x4
41546c80: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
41546c83: 89 08                            mov    DWORD PTR [eax],ecx
41546c85: 8b 0e                            mov    ecx,DWORD PTR [esi]
41546c87: 89 48 04                         mov    DWORD PTR [eax+0x4],ecx
41546c8a: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
41546c8d: 89 48 08                         mov    DWORD PTR [eax+0x8],ecx
41546c90: 8d 4e 20                         lea    ecx,[esi+0x20]
41546c93: f2 0f 10 01                      movsd  xmm0,QWORD PTR [ecx]
41546c97: 0f b6 49 08                      movzx  ecx,BYTE PTR [ecx+0x8]
41546c9b: 88 48 18                         mov    BYTE PTR [eax+0x18],cl
41546c9e: f2 0f 11 40 10                   movsd  QWORD PTR [eax+0x10],xmm0
41546ca3: 8b 4e 0c                         mov    ecx,DWORD PTR [esi+0xc]
41546ca6: 89 01                            mov    DWORD PTR [ecx],eax
41546ca8: 8b 46 38                         mov    eax,DWORD PTR [esi+0x38]
41546cab: 64 a3 00 00 00 00                mov    fs:0x0,eax
41546cb1: 8d 65 f4                         lea    esp,[ebp-0xc]
41546cb4: 5e                               pop    esi
41546cb5: 5f                               pop    edi
41546cb6: 5b                               pop    ebx
41546cb7: 5d                               pop    ebp
41546cb8: c3                               ret
41546cb9: e8 42 c8 d5 ff                   call   0x412a3500
41546cbe: 66 90                            xchg   ax,ax
41546cc0: 55                               push   ebp
41546cc1: 83 ec 0c                         sub    esp,0xc
41546cc4: 8d 75 bc                         lea    esi,[ebp-0x44]
41546cc7: 8b 6e 30                         mov    ebp,DWORD PTR [esi+0x30]
41546cca: 8d 4e 10                         lea    ecx,[esi+0x10]
41546ccd: e8 ee b8 d5 ff                   call   0x412a25c0
41546cd2: 83 c4 0c                         add    esp,0xc
41546cd5: 5d                               pop    ebp
41546cd6: c3                               ret
```

## putBoolean · 0x41546ce0

```asm
41546ce0: 55                               push   ebp
41546ce1: 89 e5                            mov    ebp,esp
41546ce3: 53                               push   ebx
41546ce4: 57                               push   edi
41546ce5: 56                               push   esi
41546ce6: 83 ec 18                         sub    esp,0x18
41546ce9: 89 ce                            mov    esi,ecx
41546ceb: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41546cee: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41546cf1: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41546cf8: 8d 4d e8                         lea    ecx,[ebp-0x18]
41546cfb: c7 45 ec 10 53 55 41             mov    DWORD PTR [ebp-0x14],0x41555310
41546d02: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41546d09: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41546d0c: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41546d13: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
41546d16: 39 4e 04                         cmp    DWORD PTR [esi+0x4],ecx
41546d19: 74 45                            je     0x41546d60
41546d1b: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
41546d1e: 80 39 02                         cmp    BYTE PTR [ecx],0x2
41546d21: 0f 85 8a 00 00 00                jne    0x41546db1
41546d27: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
41546d2a: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
41546d2d: 3b 51 08                         cmp    edx,DWORD PTR [ecx+0x8]
41546d30: 0f 84 ce 00 00 00                je     0x41546e04
41546d36: c6 02 00                         mov    BYTE PTR [edx],0x0
41546d39: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41546d40: c7 42 08 00 00 00 00             mov    DWORD PTR [edx+0x8],0x0
41546d47: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41546d4a: c6 02 04                         mov    BYTE PTR [edx],0x4
41546d4d: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
41546d50: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41546d57: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
41546d5b: e9 ab 00 00 00                   jmp    0x41546e0b
41546d60: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41546d63: 50                               push   eax
41546d64: 83 ec 0c                         sub    esp,0xc
41546d67: 89 e2                            mov    edx,esp
41546d69: 8d 4a 08                         lea    ecx,[edx+0x8]
41546d6c: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41546d6f: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
41546d72: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41546d79: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
41546d7c: 8b 36                            mov    esi,DWORD PTR [esi]
41546d7e: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41546d81: c6 06 04                         mov    BYTE PTR [esi],0x4
41546d84: 88 02                            mov    BYTE PTR [edx],al
41546d86: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41546d8b: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41546d90: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41546d95: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546d9a: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41546da1: 50                               push   eax
41546da2: e8 79 7f dc ff                   call   0x4130ed20
41546da7: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41546daa: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41546dad: 8b 00                            mov    eax,DWORD PTR [eax]
41546daf: eb 69                            jmp    0x41546e1a
41546db1: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41546db4: 50                               push   eax
41546db5: 83 ec 0c                         sub    esp,0xc
41546db8: 89 e2                            mov    edx,esp
41546dba: 8d 4a 08                         lea    ecx,[edx+0x8]
41546dbd: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41546dc0: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
41546dc3: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41546dca: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
41546dcd: 8b 76 10                         mov    esi,DWORD PTR [esi+0x10]
41546dd0: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41546dd3: c6 06 04                         mov    BYTE PTR [esi],0x4
41546dd6: 88 02                            mov    BYTE PTR [edx],al
41546dd8: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41546ddd: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41546de2: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41546de7: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41546dec: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41546df3: 50                               push   eax
41546df4: e8 27 7f dc ff                   call   0x4130ed20
41546df9: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41546dfc: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41546dff: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
41546e02: eb 16                            jmp    0x41546e1a
41546e04: 50                               push   eax
41546e05: 52                               push   edx
41546e06: e8 25 c8 ff ff                   call   0x41543630
41546e0b: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41546e0e: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41546e11: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41546e14: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
41546e17: 83 c0 f0                         add    eax,0xfffffff0
41546e1a: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41546e1d: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41546e24: 8d 65 f4                         lea    esp,[ebp-0xc]
41546e27: 5e                               pop    esi
41546e28: 5f                               pop    edi
41546e29: 5b                               pop    ebx
41546e2a: 5d                               pop    ebp
41546e2b: c2 04 00                         ret    0x4
41546e2e: 66 90                            xchg   ax,ax
41546e30: 55                               push   ebp
41546e31: 83 ec 08                         sub    esp,0x8
41546e34: 83 c5 0c                         add    ebp,0xc
41546e37: e8 e9 33 ac 00                   call   0x4200a225
41546e3c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41546e40: 55                               push   ebp
41546e41: 83 ec 08                         sub    esp,0x8
41546e44: 83 c5 0c                         add    ebp,0xc
41546e47: e8 d9 33 ac 00                   call   0x4200a225
```

## initialValue · 0x41548400

```asm
41548400: 55                               push   ebp
41548401: 89 e5                            mov    ebp,esp
41548403: 53                               push   ebx
41548404: 57                               push   edi
41548405: 56                               push   esi
41548406: 83 ec 18                         sub    esp,0x18
41548409: 89 ce                            mov    esi,ecx
4154840b: 0f b6 45 08                      movzx  eax,BYTE PTR [ebp+0x8]
4154840f: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41548412: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41548419: 8d 4d e8                         lea    ecx,[ebp-0x18]
4154841c: c7 45 ec a0 53 55 41             mov    DWORD PTR [ebp-0x14],0x415553a0
41548423: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154842a: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154842d: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41548434: 83 f8 08                         cmp    eax,0x8
41548437: 77 0e                            ja     0x41548447
41548439: ff 24 85 38 85 54 41             jmp    DWORD PTR [eax*4+0x41548538]
41548440: c7 46 04 00 00 00 00             mov    DWORD PTR [esi+0x4],0x0
41548447: c7 06 00 00 00 00                mov    DWORD PTR [esi],0x0
4154844d: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41548450: 64 a3 00 00 00 00                mov    fs:0x0,eax
41548456: 89 f0                            mov    eax,esi
41548458: 83 c4 18                         add    esp,0x18
4154845b: 5e                               pop    esi
4154845c: 5f                               pop    edi
4154845d: 5b                               pop    ebx
4154845e: 5d                               pop    ebp
4154845f: c2 04 00                         ret    0x4
41548462: 6a 0c                            push   0xc
41548464: e8 13 f7 85 00                   call   0x41da7b7c
41548469: 83 c4 04                         add    esp,0x4
4154846c: c7 00 00 00 00 00                mov    DWORD PTR [eax],0x0
41548472: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
41548479: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
41548480: 89 06                            mov    DWORD PTR [esi],eax
41548482: eb c9                            jmp    0x4154844d
41548484: 68 80 f1 17 42                   push   0x4217f180
41548489: e8 b2 23 dc ff                   call   0x4130a840
4154848e: 83 c4 04                         add    esp,0x4
41548491: 89 06                            mov    DWORD PTR [esi],eax
41548493: eb b8                            jmp    0x4154844d
41548495: c6 06 00                         mov    BYTE PTR [esi],0x0
41548498: eb b3                            jmp    0x4154844d
4154849a: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
4154849d: 6a 08                            push   0x8
4154849f: e8 d8 f6 85 00                   call   0x41da7b7c
415484a4: 83 c4 04                         add    esp,0x4
415484a7: c7 00 00 00 00 00                mov    DWORD PTR [eax],0x0
415484ad: 89 45 e0                         mov    DWORD PTR [ebp-0x20],eax
415484b0: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
415484b7: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
415484be: 6a 38                            push   0x38
415484c0: e8 b7 f6 85 00                   call   0x41da7b7c
415484c5: 83 c4 04                         add    esp,0x4
415484c8: 89 00                            mov    DWORD PTR [eax],eax
415484ca: 89 40 04                         mov    DWORD PTR [eax+0x4],eax
415484cd: 89 40 08                         mov    DWORD PTR [eax+0x8],eax
415484d0: 66 c7 40 0c 01 01                mov    WORD PTR [eax+0xc],0x101
415484d6: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
415484d9: 89 01                            mov    DWORD PTR [ecx],eax
415484db: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
415484de: 89 0e                            mov    DWORD PTR [esi],ecx
415484e0: e9 68 ff ff ff                   jmp    0x4154844d
415484e5: 6a 20                            push   0x20
415484e7: e8 90 f6 85 00                   call   0x41da7b7c
415484ec: 83 c4 04                         add    esp,0x4
415484ef: c7 00 00 00 00 00                mov    DWORD PTR [eax],0x0
415484f5: c7 40 04 00 00 00 00             mov    DWORD PTR [eax+0x4],0x0
415484fc: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
41548503: c7 40 10 00 00 00 00             mov    DWORD PTR [eax+0x10],0x0
4154850a: c7 40 14 00 00 00 00             mov    DWORD PTR [eax+0x14],0x0
41548511: c6 40 18 00                      mov    BYTE PTR [eax+0x18],0x0
41548515: 89 06                            mov    DWORD PTR [esi],eax
41548517: e9 31 ff ff ff                   jmp    0x4154844d
4154851c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41548520: 55                               push   ebp
41548521: 83 ec 08                         sub    esp,0x8
41548524: 83 c5 0c                         add    ebp,0xc
41548527: 6a 08                            push   0x8
41548529: ff 75 e0                         push   DWORD PTR [ebp-0x20]
4154852c: e8 b4 f6 85 00                   call   0x41da7be5
41548531: 83 c4 10                         add    esp,0x10
41548534: 5d                               pop    ebp
41548535: c3                               ret

// 0x41548538
// tag 0 -> 0x41548447
// tag 1 -> 0x4154849a
// tag 2 -> 0x41548462
// tag 3 -> 0x41548484
// tag 4 -> 0x41548495
// tag 5 -> 0x41548440
// tag 6 -> 0x41548440
// tag 7 -> 0x41548440
// tag 8 -> 0x415484e5
```

## putNull · 0x4154a4a0

```asm
4154a4a0: 55                               push   ebp
4154a4a1: 89 e5                            mov    ebp,esp
4154a4a3: 53                               push   ebx
4154a4a4: 57                               push   edi
4154a4a5: 56                               push   esi
4154a4a6: 83 ec 18                         sub    esp,0x18
4154a4a9: 89 ce                            mov    esi,ecx
4154a4ab: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154a4ae: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154a4b5: 8d 45 e8                         lea    eax,[ebp-0x18]
4154a4b8: c7 45 ec 30 52 55 41             mov    DWORD PTR [ebp-0x14],0x41555230
4154a4bf: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4154a4c6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4154a4c9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154a4cf: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4154a4d2: 39 46 04                         cmp    DWORD PTR [esi+0x4],eax
4154a4d5: 74 2a                            je     0x4154a501
4154a4d7: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4154a4da: 80 38 02                         cmp    BYTE PTR [eax],0x2
4154a4dd: 75 6d                            jne    0x4154a54c
4154a4df: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4154a4e2: 8b 41 04                         mov    eax,DWORD PTR [ecx+0x4]
4154a4e5: 3b 41 08                         cmp    eax,DWORD PTR [ecx+0x8]
4154a4e8: 0f 84 ab 00 00 00                je     0x4154a599
4154a4ee: c6 00 00                         mov    BYTE PTR [eax],0x0
4154a4f1: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4154a4f8: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
4154a4fc: e9 a1 00 00 00                   jmp    0x4154a5a2
4154a501: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
4154a504: 50                               push   eax
4154a505: 83 ec 0c                         sub    esp,0xc
4154a508: 89 e0                            mov    eax,esp
4154a50a: 8d 48 08                         lea    ecx,[eax+0x8]
4154a50d: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4154a514: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
4154a517: 8b 36                            mov    esi,DWORD PTR [esi]
4154a519: 0f b6 16                         movzx  edx,BYTE PTR [esi]
4154a51c: c6 06 00                         mov    BYTE PTR [esi],0x0
4154a51f: 88 10                            mov    BYTE PTR [eax],dl
4154a521: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
4154a526: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4154a52b: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
4154a530: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4154a535: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154a53c: 52                               push   edx
4154a53d: e8 de 47 dc ff                   call   0x4130ed20
4154a542: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
4154a545: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154a548: 8b 00                            mov    eax,DWORD PTR [eax]
4154a54a: eb 65                            jmp    0x4154a5b1
4154a54c: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
4154a54f: 50                               push   eax
4154a550: 83 ec 0c                         sub    esp,0xc
4154a553: 89 e0                            mov    eax,esp
4154a555: 8d 48 08                         lea    ecx,[eax+0x8]
4154a558: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4154a55f: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
4154a562: 8b 76 10                         mov    esi,DWORD PTR [esi+0x10]
4154a565: 0f b6 16                         movzx  edx,BYTE PTR [esi]
4154a568: c6 06 00                         mov    BYTE PTR [esi],0x0
4154a56b: 88 10                            mov    BYTE PTR [eax],dl
4154a56d: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
4154a572: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4154a577: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
4154a57c: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4154a581: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4154a588: 52                               push   edx
4154a589: e8 92 47 dc ff                   call   0x4130ed20
4154a58e: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
4154a591: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154a594: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
4154a597: eb 18                            jmp    0x4154a5b1
4154a599: ff 75 08                         push   DWORD PTR [ebp+0x8]
4154a59c: 50                               push   eax
4154a59d: e8 de 0e 00 00                   call   0x4154b480
4154a5a2: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4154a5a5: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4154a5a8: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4154a5ab: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4154a5ae: 83 c0 f0                         add    eax,0xfffffff0
4154a5b1: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154a5b4: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154a5bb: 8d 65 f4                         lea    esp,[ebp-0xc]
4154a5be: 5e                               pop    esi
4154a5bf: 5f                               pop    edi
4154a5c0: 5b                               pop    ebx
4154a5c1: 5d                               pop    ebp
4154a5c2: c2 04 00                         ret    0x4
4154a5c5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154a5d0: 55                               push   ebp
4154a5d1: 83 ec 08                         sub    esp,0x8
4154a5d4: 83 c5 0c                         add    ebp,0xc
4154a5d7: e8 49 fc ab 00                   call   0x4200a225
4154a5dc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
4154a5e0: 55                               push   ebp
4154a5e1: 83 ec 08                         sub    esp,0x8
4154a5e4: 83 c5 0c                         add    ebp,0xc
4154a5e7: e8 39 fc ab 00                   call   0x4200a225
```

## putString · 0x4154b9b0

```asm
4154b9b0: 55                               push   ebp
4154b9b1: 89 e5                            mov    ebp,esp
4154b9b3: 53                               push   ebx
4154b9b4: 57                               push   edi
4154b9b5: 56                               push   esi
4154b9b6: 83 ec 18                         sub    esp,0x18
4154b9b9: 89 cb                            mov    ebx,ecx
4154b9bb: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4154b9be: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154b9c1: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154b9c8: 8d 4d e8                         lea    ecx,[ebp-0x18]
4154b9cb: c7 45 ec d0 53 55 41             mov    DWORD PTR [ebp-0x14],0x415553d0
4154b9d2: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154b9d9: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154b9dc: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154b9e3: 8b 4b 08                         mov    ecx,DWORD PTR [ebx+0x8]
4154b9e6: 39 4b 04                         cmp    DWORD PTR [ebx+0x4],ecx
4154b9e9: 74 41                            je     0x4154ba2c
4154b9eb: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
4154b9ee: 80 39 02                         cmp    BYTE PTR [ecx],0x2
4154b9f1: 0f 85 95 00 00 00                jne    0x4154ba8c
4154b9f7: 8b 71 08                         mov    esi,DWORD PTR [ecx+0x8]
4154b9fa: 8b 7e 04                         mov    edi,DWORD PTR [esi+0x4]
4154b9fd: 3b 7e 08                         cmp    edi,DWORD PTR [esi+0x8]
4154ba00: 0f 84 e8 00 00 00                je     0x4154baee
4154ba06: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
4154ba0d: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
4154ba14: c6 07 03                         mov    BYTE PTR [edi],0x3
4154ba17: 50                               push   eax
4154ba18: e8 33 b6 dd ff                   call   0x41327050
4154ba1d: 83 c4 04                         add    esp,0x4
4154ba20: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4154ba23: 83 46 04 10                      add    DWORD PTR [esi+0x4],0x10
4154ba27: e9 cb 00 00 00                   jmp    0x4154baf7
4154ba2c: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
4154ba2f: 50                               push   eax
4154ba30: 83 ec 0c                         sub    esp,0xc
4154ba33: 89 e7                            mov    edi,esp
4154ba35: 8d 77 08                         lea    esi,[edi+0x8]
4154ba38: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
4154ba3f: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
4154ba46: 50                               push   eax
4154ba47: e8 04 b6 dd ff                   call   0x41327050
4154ba4c: 83 c4 04                         add    esp,0x4
4154ba4f: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4154ba52: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154ba54: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154ba57: c6 01 03                         mov    BYTE PTR [ecx],0x3
4154ba5a: 88 07                            mov    BYTE PTR [edi],al
4154ba5c: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
4154ba61: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
4154ba66: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
4154ba6b: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
4154ba70: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154ba77: 89 f1                            mov    ecx,esi
4154ba79: 50                               push   eax
4154ba7a: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
4154ba7d: e8 9e 32 dc ff                   call   0x4130ed20
4154ba82: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
4154ba85: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154ba88: 8b 00                            mov    eax,DWORD PTR [eax]
4154ba8a: eb 7a                            jmp    0x4154bb06
4154ba8c: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
4154ba8f: 50                               push   eax
4154ba90: 83 ec 0c                         sub    esp,0xc
4154ba93: 89 e7                            mov    edi,esp
4154ba95: 8d 77 08                         lea    esi,[edi+0x8]
4154ba98: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
4154ba9f: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
4154baa6: 50                               push   eax
4154baa7: e8 a4 b5 dd ff                   call   0x41327050
4154baac: 83 c4 04                         add    esp,0x4
4154baaf: 89 47 08                         mov    DWORD PTR [edi+0x8],eax
4154bab2: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
4154bab5: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154bab8: c6 01 03                         mov    BYTE PTR [ecx],0x3
4154babb: 88 07                            mov    BYTE PTR [edi],al
4154babd: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
4154bac2: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
4154bac7: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
4154bacc: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
4154bad1: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4154bad8: 89 f1                            mov    ecx,esi
4154bada: 50                               push   eax
4154badb: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
4154bade: e8 3d 32 dc ff                   call   0x4130ed20
4154bae3: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
4154bae6: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154bae9: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
4154baec: eb 18                            jmp    0x4154bb06
4154baee: 89 f1                            mov    ecx,esi
4154baf0: 50                               push   eax
4154baf1: 57                               push   edi
4154baf2: e8 a9 a8 ff ff                   call   0x415463a0
4154baf7: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154bafa: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4154bafd: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4154bb00: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4154bb03: 83 c0 f0                         add    eax,0xfffffff0
4154bb06: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154bb09: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154bb10: 8d 65 f4                         lea    esp,[ebp-0xc]
4154bb13: 5e                               pop    esi
4154bb14: 5f                               pop    edi
4154bb15: 5b                               pop    ebx
4154bb16: 5d                               pop    ebp
4154bb17: c2 04 00                         ret    0x4
4154bb1a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4154bb20: 55                               push   ebp
4154bb21: 83 ec 08                         sub    esp,0x8
4154bb24: 83 c5 0c                         add    ebp,0xc
4154bb27: e8 f9 e6 ab 00                   call   0x4200a225
4154bb2c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
4154bb30: 55                               push   ebp
4154bb31: 83 ec 08                         sub    esp,0x8
4154bb34: 83 c5 0c                         add    ebp,0xc
4154bb37: e8 e9 e6 ab 00                   call   0x4200a225
```

## putBinary · 0x41550080

```asm
41550080: 55                               push   ebp
41550081: 89 e5                            mov    ebp,esp
41550083: 53                               push   ebx
41550084: 57                               push   edi
41550085: 56                               push   esi
41550086: 83 ec 18                         sub    esp,0x18
41550089: 89 cb                            mov    ebx,ecx
4155008b: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4155008e: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41550091: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41550098: 8d 4d e8                         lea    ecx,[ebp-0x18]
4155009b: c7 45 ec 90 50 55 41             mov    DWORD PTR [ebp-0x14],0x41555090
415500a2: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
415500a9: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
415500ac: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
415500b3: 8b 4b 08                         mov    ecx,DWORD PTR [ebx+0x8]
415500b6: 39 4b 04                         cmp    DWORD PTR [ebx+0x4],ecx
415500b9: 74 3f                            je     0x415500fa
415500bb: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
415500be: 80 39 02                         cmp    BYTE PTR [ecx],0x2
415500c1: 0f 85 96 00 00 00                jne    0x4155015d
415500c7: 8b 71 08                         mov    esi,DWORD PTR [ecx+0x8]
415500ca: 8b 56 04                         mov    edx,DWORD PTR [esi+0x4]
415500cd: 3b 56 08                         cmp    edx,DWORD PTR [esi+0x8]
415500d0: 0f 84 ec 00 00 00                je     0x415501c2
415500d6: c6 02 00                         mov    BYTE PTR [edx],0x0
415500d9: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
415500e0: c7 42 08 00 00 00 00             mov    DWORD PTR [edx+0x8],0x0
415500e7: 50                               push   eax
415500e8: 52                               push   edx
415500e9: e8 92 6a ff ff                   call   0x41546b80
415500ee: 83 c4 08                         add    esp,0x8
415500f1: 83 46 04 10                      add    DWORD PTR [esi+0x4],0x10
415500f5: e9 d1 00 00 00                   jmp    0x415501cb
415500fa: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
415500fd: 50                               push   eax
415500fe: 83 ec 0c                         sub    esp,0xc
41550101: 89 e7                            mov    edi,esp
41550103: c6 07 00                         mov    BYTE PTR [edi],0x0
41550106: 8d 77 08                         lea    esi,[edi+0x8]
41550109: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
41550110: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
41550117: 50                               push   eax
41550118: 57                               push   edi
41550119: e8 62 6a ff ff                   call   0x41546b80
4155011e: 83 c4 08                         add    esp,0x8
41550121: 8b 0b                            mov    ecx,DWORD PTR [ebx]
41550123: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41550126: 0f b6 17                         movzx  edx,BYTE PTR [edi]
41550129: 88 11                            mov    BYTE PTR [ecx],dl
4155012b: 88 07                            mov    BYTE PTR [edi],al
4155012d: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
41550132: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
41550137: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
4155013c: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
41550141: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41550148: 89 f1                            mov    ecx,esi
4155014a: 50                               push   eax
4155014b: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
4155014e: e8 cd eb db ff                   call   0x4130ed20
41550153: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41550156: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41550159: 8b 00                            mov    eax,DWORD PTR [eax]
4155015b: eb 7d                            jmp    0x415501da
4155015d: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41550160: 50                               push   eax
41550161: 83 ec 0c                         sub    esp,0xc
41550164: 89 e7                            mov    edi,esp
41550166: c6 07 00                         mov    BYTE PTR [edi],0x0
41550169: 8d 77 08                         lea    esi,[edi+0x8]
4155016c: c7 47 0c 00 00 00 00             mov    DWORD PTR [edi+0xc],0x0
41550173: c7 47 08 00 00 00 00             mov    DWORD PTR [edi+0x8],0x0
4155017a: 50                               push   eax
4155017b: 57                               push   edi
4155017c: e8 ff 69 ff ff                   call   0x41546b80
41550181: 83 c4 08                         add    esp,0x8
41550184: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
41550187: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4155018a: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4155018d: 88 11                            mov    BYTE PTR [ecx],dl
4155018f: 88 07                            mov    BYTE PTR [edi],al
41550191: f2 0f 10 41 08                   movsd  xmm0,QWORD PTR [ecx+0x8]
41550196: f2 0f 10 4f 08                   movsd  xmm1,QWORD PTR [edi+0x8]
4155019b: f2 0f 11 49 08                   movsd  QWORD PTR [ecx+0x8],xmm1
415501a0: f2 0f 11 47 08                   movsd  QWORD PTR [edi+0x8],xmm0
415501a5: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
415501ac: 89 f1                            mov    ecx,esi
415501ae: 50                               push   eax
415501af: 89 5d dc                         mov    DWORD PTR [ebp-0x24],ebx
415501b2: e8 69 eb db ff                   call   0x4130ed20
415501b7: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
415501ba: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
415501bd: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
415501c0: eb 18                            jmp    0x415501da
415501c2: 89 f1                            mov    ecx,esi
415501c4: 50                               push   eax
415501c5: 52                               push   edx
415501c6: e8 a5 17 00 00                   call   0x41551970
415501cb: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
415501ce: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
415501d1: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
415501d4: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
415501d7: 83 c0 f0                         add    eax,0xfffffff0
415501da: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
415501dd: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
415501e4: 8d 65 f4                         lea    esp,[ebp-0xc]
415501e7: 5e                               pop    esi
415501e8: 5f                               pop    edi
415501e9: 5b                               pop    ebx
415501ea: 5d                               pop    ebp
415501eb: c2 04 00                         ret    0x4
415501ee: 66 90                            xchg   ax,ax
415501f0: 55                               push   ebp
415501f1: 83 ec 08                         sub    esp,0x8
415501f4: 83 c5 0c                         add    ebp,0xc
415501f7: e8 29 a0 ab 00                   call   0x4200a225
415501fc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41550200: 55                               push   ebp
41550201: 83 ec 08                         sub    esp,0x8
41550204: 83 c5 0c                         add    ebp,0xc
41550207: e8 19 a0 ab 00                   call   0x4200a225
```

## putSigned · 0x41553b30

```asm
41553b30: 55                               push   ebp
41553b31: 89 e5                            mov    ebp,esp
41553b33: 53                               push   ebx
41553b34: 57                               push   edi
41553b35: 56                               push   esi
41553b36: 83 ec 18                         sub    esp,0x18
41553b39: 89 cf                            mov    edi,ecx
41553b3b: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41553b3e: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41553b41: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41553b48: 8d 4d e8                         lea    ecx,[ebp-0x18]
41553b4b: c7 45 ec c0 53 55 41             mov    DWORD PTR [ebp-0x14],0x415553c0
41553b52: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41553b59: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41553b5c: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41553b63: 8b 4f 08                         mov    ecx,DWORD PTR [edi+0x8]
41553b66: 39 4f 04                         cmp    DWORD PTR [edi+0x4],ecx
41553b69: 74 43                            je     0x41553bae
41553b6b: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
41553b6e: 80 39 02                         cmp    BYTE PTR [ecx],0x2
41553b71: 0f 85 84 00 00 00                jne    0x41553bfb
41553b77: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
41553b7a: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
41553b7d: 3b 51 08                         cmp    edx,DWORD PTR [ecx+0x8]
41553b80: 0f 84 c4 00 00 00                je     0x41553c4a
41553b86: c6 02 00                         mov    BYTE PTR [edx],0x0
41553b89: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41553b90: c7 42 08 00 00 00 00             mov    DWORD PTR [edx+0x8],0x0
41553b97: 8b 70 04                         mov    esi,DWORD PTR [eax+0x4]
41553b9a: 8b 00                            mov    eax,DWORD PTR [eax]
41553b9c: c6 02 05                         mov    BYTE PTR [edx],0x5
41553b9f: 89 42 08                         mov    DWORD PTR [edx+0x8],eax
41553ba2: 89 72 0c                         mov    DWORD PTR [edx+0xc],esi
41553ba5: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
41553ba9: e9 a3 00 00 00                   jmp    0x41553c51
41553bae: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41553bb1: 50                               push   eax
41553bb2: 83 ec 0c                         sub    esp,0xc
41553bb5: 89 e2                            mov    edx,esp
41553bb7: 8d 4a 08                         lea    ecx,[edx+0x8]
41553bba: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41553bbe: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41553bc3: 8b 37                            mov    esi,DWORD PTR [edi]
41553bc5: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41553bc8: c6 06 05                         mov    BYTE PTR [esi],0x5
41553bcb: 88 02                            mov    BYTE PTR [edx],al
41553bcd: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41553bd2: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41553bd7: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41553bdc: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41553be1: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41553be8: 50                               push   eax
41553be9: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41553bec: e8 2f b1 db ff                   call   0x4130ed20
41553bf1: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41553bf4: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41553bf7: 8b 00                            mov    eax,DWORD PTR [eax]
41553bf9: eb 65                            jmp    0x41553c60
41553bfb: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41553bfe: 50                               push   eax
41553bff: 83 ec 0c                         sub    esp,0xc
41553c02: 89 e2                            mov    edx,esp
41553c04: 8d 4a 08                         lea    ecx,[edx+0x8]
41553c07: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41553c0b: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41553c10: 8b 77 10                         mov    esi,DWORD PTR [edi+0x10]
41553c13: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41553c16: c6 06 05                         mov    BYTE PTR [esi],0x5
41553c19: 88 02                            mov    BYTE PTR [edx],al
41553c1b: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41553c20: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41553c25: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41553c2a: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41553c2f: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41553c36: 50                               push   eax
41553c37: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
41553c3a: e8 e1 b0 db ff                   call   0x4130ed20
41553c3f: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41553c42: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41553c45: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
41553c48: eb 16                            jmp    0x41553c60
41553c4a: 50                               push   eax
41553c4b: 52                               push   edx
41553c4c: e8 1f 89 ff ff                   call   0x4154c570
41553c51: 8b 47 08                         mov    eax,DWORD PTR [edi+0x8]
41553c54: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41553c57: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41553c5a: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
41553c5d: 83 c0 f0                         add    eax,0xfffffff0
41553c60: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41553c63: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41553c6a: 8d 65 f4                         lea    esp,[ebp-0xc]
41553c6d: 5e                               pop    esi
41553c6e: 5f                               pop    edi
41553c6f: 5b                               pop    ebx
41553c70: 5d                               pop    ebp
41553c71: c2 04 00                         ret    0x4
41553c74: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41553c80: 55                               push   ebp
41553c81: 83 ec 08                         sub    esp,0x8
41553c84: 83 c5 0c                         add    ebp,0xc
41553c87: e8 99 65 ab 00                   call   0x4200a225
41553c8c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41553c90: 55                               push   ebp
41553c91: 83 ec 08                         sub    esp,0x8
41553c94: 83 c5 0c                         add    ebp,0xc
41553c97: e8 89 65 ab 00                   call   0x4200a225
```

## putReal · 0x41554ee0

```asm
41554ee0: 55                               push   ebp
41554ee1: 89 e5                            mov    ebp,esp
41554ee3: 53                               push   ebx
41554ee4: 57                               push   edi
41554ee5: 56                               push   esi
41554ee6: 83 ec 18                         sub    esp,0x18
41554ee9: 89 ce                            mov    esi,ecx
41554eeb: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
41554eee: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41554ef1: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41554ef8: 8d 4d e8                         lea    ecx,[ebp-0x18]
41554efb: c7 45 ec 20 53 55 41             mov    DWORD PTR [ebp-0x14],0x41555320
41554f02: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41554f09: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41554f0c: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41554f13: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
41554f16: 39 4e 04                         cmp    DWORD PTR [esi+0x4],ecx
41554f19: 74 41                            je     0x41554f5c
41554f1b: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
41554f1e: 80 39 02                         cmp    BYTE PTR [ecx],0x2
41554f21: 0f 85 82 00 00 00                jne    0x41554fa9
41554f27: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
41554f2a: 8b 51 04                         mov    edx,DWORD PTR [ecx+0x4]
41554f2d: 3b 51 08                         cmp    edx,DWORD PTR [ecx+0x8]
41554f30: 0f 84 c2 00 00 00                je     0x41554ff8
41554f36: c6 02 00                         mov    BYTE PTR [edx],0x0
41554f39: c7 42 0c 00 00 00 00             mov    DWORD PTR [edx+0xc],0x0
41554f40: c7 42 08 00 00 00 00             mov    DWORD PTR [edx+0x8],0x0
41554f47: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41554f4b: c6 02 07                         mov    BYTE PTR [edx],0x7
41554f4e: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41554f53: 83 41 04 10                      add    DWORD PTR [ecx+0x4],0x10
41554f57: e9 a3 00 00 00                   jmp    0x41554fff
41554f5c: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41554f5f: 50                               push   eax
41554f60: 83 ec 0c                         sub    esp,0xc
41554f63: 89 e2                            mov    edx,esp
41554f65: 8d 4a 08                         lea    ecx,[edx+0x8]
41554f68: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41554f6c: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41554f71: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
41554f74: 8b 36                            mov    esi,DWORD PTR [esi]
41554f76: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41554f79: c6 06 07                         mov    BYTE PTR [esi],0x7
41554f7c: 88 02                            mov    BYTE PTR [edx],al
41554f7e: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41554f83: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41554f88: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41554f8d: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41554f92: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41554f99: 50                               push   eax
41554f9a: e8 81 9d db ff                   call   0x4130ed20
41554f9f: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41554fa2: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41554fa5: 8b 00                            mov    eax,DWORD PTR [eax]
41554fa7: eb 65                            jmp    0x4155500e
41554fa9: 89 65 e0                         mov    DWORD PTR [ebp-0x20],esp
41554fac: 50                               push   eax
41554fad: 83 ec 0c                         sub    esp,0xc
41554fb0: 89 e2                            mov    edx,esp
41554fb2: 8d 4a 08                         lea    ecx,[edx+0x8]
41554fb5: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
41554fb9: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41554fbe: 89 75 dc                         mov    DWORD PTR [ebp-0x24],esi
41554fc1: 8b 76 10                         mov    esi,DWORD PTR [esi+0x10]
41554fc4: 0f b6 06                         movzx  eax,BYTE PTR [esi]
41554fc7: c6 06 07                         mov    BYTE PTR [esi],0x7
41554fca: 88 02                            mov    BYTE PTR [edx],al
41554fcc: f2 0f 10 46 08                   movsd  xmm0,QWORD PTR [esi+0x8]
41554fd1: f2 0f 10 4a 08                   movsd  xmm1,QWORD PTR [edx+0x8]
41554fd6: f2 0f 11 4e 08                   movsd  QWORD PTR [esi+0x8],xmm1
41554fdb: f2 0f 11 42 08                   movsd  QWORD PTR [edx+0x8],xmm0
41554fe0: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41554fe7: 50                               push   eax
41554fe8: e8 33 9d db ff                   call   0x4130ed20
41554fed: 8b 65 e0                         mov    esp,DWORD PTR [ebp-0x20]
41554ff0: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41554ff3: 8b 40 10                         mov    eax,DWORD PTR [eax+0x10]
41554ff6: eb 16                            jmp    0x4155500e
41554ff8: 50                               push   eax
41554ff9: 52                               push   edx
41554ffa: e8 51 9f ff ff                   call   0x4154ef50
41554fff: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41555002: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
41555005: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
41555008: 8b 40 04                         mov    eax,DWORD PTR [eax+0x4]
4155500b: 83 c0 f0                         add    eax,0xfffffff0
4155500e: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41555011: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41555018: 8d 65 f4                         lea    esp,[ebp-0xc]
4155501b: 5e                               pop    esi
4155501c: 5f                               pop    edi
4155501d: 5b                               pop    ebx
4155501e: 5d                               pop    ebp
4155501f: c2 04 00                         ret    0x4
41555022: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41555030: 55                               push   ebp
41555031: 83 ec 08                         sub    esp,0x8
41555034: 83 c5 0c                         add    ebp,0xc
41555037: e8 e9 51 ab 00                   call   0x4200a225
4155503c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41555040: 55                               push   ebp
41555041: 83 ec 08                         sub    esp,0x8
41555044: 83 c5 0c                         add    ebp,0xc
41555047: e8 d9 51 ab 00                   call   0x4200a225
```

## pushBit · 0x4157a6e0

```asm
4157a6e0: 55                               push   ebp
4157a6e1: 53                               push   ebx
4157a6e2: 57                               push   edi
4157a6e3: 56                               push   esi
4157a6e4: 83 ec 08                         sub    esp,0x8
4157a6e7: 89 ce                            mov    esi,ecx
4157a6e9: 8b 5c 24 1c                      mov    ebx,DWORD PTR [esp+0x1c]
4157a6ed: 8b 41 0c                         mov    eax,DWORD PTR [ecx+0xc]
4157a6f0: 89 c1                            mov    ecx,eax
4157a6f2: c1 e9 05                         shr    ecx,0x5
4157a6f5: 8d 91 00 00 00 38                lea    edx,[ecx+0x38000000]
4157a6fb: 85 c0                            test   eax,eax
4157a6fd: 0f 49 d1                         cmovns edx,ecx
4157a700: c1 e2 02                         shl    edx,0x2
4157a703: 03 16                            add    edx,DWORD PTR [esi]
4157a705: 83 e0 1f                         and    eax,0x1f
4157a708: 89 f1                            mov    ecx,esi
4157a70a: 6a 01                            push   0x1
4157a70c: 50                               push   eax
4157a70d: 52                               push   edx
4157a70e: e8 bd 91 fa ff                   call   0x415238d0
4157a713: 89 c1                            mov    ecx,eax
4157a715: c1 e9 05                         shr    ecx,0x5
4157a718: 8d b9 00 00 00 38                lea    edi,[ecx+0x38000000]
4157a71e: 85 c0                            test   eax,eax
4157a720: 0f 49 f9                         cmovns edi,ecx
4157a723: c1 e7 02                         shl    edi,0x2
4157a726: 03 3e                            add    edi,DWORD PTR [esi]
4157a728: 83 e0 1f                         and    eax,0x1f
4157a72b: 8d 70 01                         lea    esi,[eax+0x1]
4157a72e: 89 f2                            mov    edx,esi
4157a730: 83 e2 1f                         and    edx,0x1f
4157a733: 8a 2b                            mov    ch,BYTE PTR [ebx]
4157a735: 83 f8 1f                         cmp    eax,0x1f
4157a738: 74 04                            je     0x4157a73e
4157a73a: 39 c2                            cmp    edx,eax
4157a73c: 74 40                            je     0x4157a77e
4157a73e: 89 74 24 04                      mov    DWORD PTR [esp+0x4],esi
4157a742: bb ff ff ff ff                   mov    ebx,0xffffffff
4157a747: 88 c1                            mov    cl,al
4157a749: d3 e3                            shl    ebx,cl
4157a74b: 88 e9                            mov    cl,ch
4157a74d: f6 d9                            neg    cl
4157a74f: be 00 00 00 00                   mov    esi,0x0
4157a754: 19 f6                            sbb    esi,esi
4157a756: 89 34 24                         mov    DWORD PTR [esp],esi
4157a759: bd ff ff ff ff                   mov    ebp,0xffffffff
4157a75e: 89 de                            mov    esi,ebx
4157a760: f7 d6                            not    esi
4157a762: 83 f8 1f                         cmp    eax,0x1f
4157a765: 74 1c                            je     0x4157a783
4157a767: f6 da                            neg    dl
4157a769: 89 d1                            mov    ecx,edx
4157a76b: d3 ed                            shr    ebp,cl
4157a76d: 89 e8                            mov    eax,ebp
4157a76f: f7 d0                            not    eax
4157a771: 09 f0                            or     eax,esi
4157a773: 23 07                            and    eax,DWORD PTR [edi]
4157a775: 21 dd                            and    ebp,ebx
4157a777: 23 2c 24                         and    ebp,DWORD PTR [esp]
4157a77a: 09 c5                            or     ebp,eax
4157a77c: 89 2f                            mov    DWORD PTR [edi],ebp
4157a77e: 83 c4 08                         add    esp,0x8
4157a781: eb 2e                            jmp    0x4157a7b1
4157a783: 23 37                            and    esi,DWORD PTR [edi]
4157a785: 23 1c 24                         and    ebx,DWORD PTR [esp]
4157a788: 09 f3                            or     ebx,esi
4157a78a: 89 1f                            mov    DWORD PTR [edi],ebx
4157a78c: 83 c7 04                         add    edi,0x4
4157a78f: 8b 44 24 04                      mov    eax,DWORD PTR [esp+0x4]
4157a793: c1 e8 05                         shr    eax,0x5
4157a796: 8d 04 85 fc ff ff ff             lea    eax,[eax*4-0x4]
4157a79d: f6 dd                            neg    ch
4157a79f: b9 00 00 00 00                   mov    ecx,0x0
4157a7a4: 19 c9                            sbb    ecx,ecx
4157a7a6: 50                               push   eax
4157a7a7: 51                               push   ecx
4157a7a8: 57                               push   edi
4157a7a9: e8 72 27 a9 00                   call   0x4200cf20
4157a7ae: 83 c4 14                         add    esp,0x14
4157a7b1: 5e                               pop    esi
4157a7b2: 5f                               pop    edi
4157a7b3: 5b                               pop    ebx
4157a7b4: 5d                               pop    ebp
4157a7b5: c2 04 00                         ret    0x4
```

## parseError · 0x4157c470

```asm
4157c470: 55                               push   ebp
4157c471: 89 e5                            mov    ebp,esp
4157c473: 53                               push   ebx
4157c474: 57                               push   edi
4157c475: 56                               push   esi
4157c476: 81 ec 8c 00 00 00                sub    esp,0x8c
4157c47c: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4157c47f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4157c486: 8d 45 e8                         lea    eax,[ebp-0x18]
4157c489: c7 45 ec 60 00 59 41             mov    DWORD PTR [ebp-0x14],0x41590060
4157c490: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4157c497: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4157c49a: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157c4a0: 0f 57 c0                         xorps  xmm0,xmm0
4157c4a3: 0f 11 45 98                      movups XMMWORD PTR [ebp-0x68],xmm0
4157c4a7: c7 45 a8 00 00 00 00             mov    DWORD PTR [ebp-0x58],0x0
4157c4ae: c7 45 ac 0f 00 00 00             mov    DWORD PTR [ebp-0x54],0xf
4157c4b5: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4157c4bc: 8d 85 68 ff ff ff                lea    eax,[ebp-0x98]
4157c4c2: ff 75 10                         push   DWORD PTR [ebp+0x10]
4157c4c5: 50                               push   eax
4157c4c6: e8 95 14 00 00                   call   0x4157d960
4157c4cb: 83 c4 08                         add    esp,0x8
4157c4ce: c7 45 bc 00 00 00 00             mov    DWORD PTR [ebp-0x44],0x0
4157c4d5: c7 45 c0 0b 00 00 00             mov    DWORD PTR [ebp-0x40],0xb
4157c4dc: c7 45 c4 0f 00 00 00             mov    DWORD PTR [ebp-0x3c],0xf
4157c4e3: c7 45 b0 70 61 72 73             mov    DWORD PTR [ebp-0x50],0x73726170
4157c4ea: c7 45 b4 65 5f 65 72             mov    DWORD PTR [ebp-0x4c],0x72655f65
4157c4f1: c7 45 b7 72 72 6f 72             mov    DWORD PTR [ebp-0x49],0x726f7272
4157c4f8: c6 45 bb 00                      mov    BYTE PTR [ebp-0x45],0x0
4157c4fc: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4157c503: 8d 45 b0                         lea    eax,[ebp-0x50]
4157c506: 8d 4d 80                         lea    ecx,[ebp-0x80]
4157c509: ff 75 0c                         push   DWORD PTR [ebp+0xc]
4157c50c: 50                               push   eax
4157c50d: 51                               push   ecx
4157c50e: e8 3d 31 d8 ff                   call   0x412ff650
4157c513: 83 c4 0c                         add    esp,0xc
4157c516: 8b 55 14                         mov    edx,DWORD PTR [ebp+0x14]
4157c519: 0f 57 c0                         xorps  xmm0,xmm0
4157c51c: 0f 11 45 c8                      movups XMMWORD PTR [ebp-0x38],xmm0
4157c520: c7 45 d8 00 00 00 00             mov    DWORD PTR [ebp-0x28],0x0
4157c527: c7 45 dc 0f 00 00 00             mov    DWORD PTR [ebp-0x24],0xf
4157c52e: 8b 45 90                         mov    eax,DWORD PTR [ebp-0x70]
4157c531: 8b 4a 10                         mov    ecx,DWORD PTR [edx+0x10]
4157c534: 03 85 78 ff ff ff                add    eax,DWORD PTR [ebp-0x88]
4157c53a: 03 45 a8                         add    eax,DWORD PTR [ebp-0x58]
4157c53d: 01 c8                            add    eax,ecx
4157c53f: 83 c0 0d                         add    eax,0xd
4157c542: 83 f8 10                         cmp    eax,0x10
4157c545: 72 27                            jb     0x4157c56e
4157c547: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
4157c54e: 83 ec 08                         sub    esp,0x8
4157c551: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4157c555: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4157c559: 89 04 24                         mov    DWORD PTR [esp],eax
4157c55c: 8d 4d c8                         lea    ecx,[ebp-0x38]
4157c55f: e8 fc da d9 ff                   call   0x4131a060
4157c564: c7 45 d8 00 00 00 00             mov    DWORD PTR [ebp-0x28],0x0
4157c56b: 8b 55 14                         mov    edx,DWORD PTR [ebp+0x14]
4157c56e: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
4157c575: 8d 45 98                         lea    eax,[ebp-0x68]
4157c578: 8d 4d c8                         lea    ecx,[ebp-0x38]
4157c57b: 52                               push   edx
4157c57c: 50                               push   eax
4157c57d: 68 0e c2 17 42                   push   0x4217c20e
4157c582: 8d 85 68 ff ff ff                lea    eax,[ebp-0x98]
4157c588: 50                               push   eax
4157c589: 68 0e 83 17 42                   push   0x4217830e
4157c58e: 8d 45 80                         lea    eax,[ebp-0x80]
4157c591: 50                               push   eax
4157c592: 51                               push   ecx
4157c593: e8 98 02 fd ff                   call   0x4154c830
4157c598: 83 c4 1c                         add    esp,0x1c
4157c59b: 8b 45 94                         mov    eax,DWORD PTR [ebp-0x6c]
4157c59e: 83 f8 10                         cmp    eax,0x10
4157c5a1: 72 30                            jb     0x4157c5d3
4157c5a3: 8b 4d 80                         mov    ecx,DWORD PTR [ebp-0x80]
4157c5a6: 8d 70 01                         lea    esi,[eax+0x1]
4157c5a9: 81 fe 00 10 00 00                cmp    esi,0x1000
4157c5af: 72 18                            jb     0x4157c5c9
4157c5b1: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157c5b4: 83 c1 fc                         add    ecx,0xfffffffc
4157c5b7: 29 d1                            sub    ecx,edx
4157c5b9: 83 f9 20                         cmp    ecx,0x20
4157c5bc: 0f 83 85 01 00 00                jae    0x4157c747
4157c5c2: 83 c0 24                         add    eax,0x24
4157c5c5: 89 c6                            mov    esi,eax
4157c5c7: 89 d1                            mov    ecx,edx
4157c5c9: 56                               push   esi
4157c5ca: 51                               push   ecx
4157c5cb: e8 15 b6 82 00                   call   0x41da7be5
4157c5d0: 83 c4 08                         add    esp,0x8
4157c5d3: c7 45 90 00 00 00 00             mov    DWORD PTR [ebp-0x70],0x0
4157c5da: c7 45 94 0f 00 00 00             mov    DWORD PTR [ebp-0x6c],0xf
4157c5e1: c6 45 80 00                      mov    BYTE PTR [ebp-0x80],0x0
4157c5e5: 8b 45 c4                         mov    eax,DWORD PTR [ebp-0x3c]
4157c5e8: 83 f8 10                         cmp    eax,0x10
4157c5eb: 72 30                            jb     0x4157c61d
4157c5ed: 8b 4d b0                         mov    ecx,DWORD PTR [ebp-0x50]
4157c5f0: 8d 70 01                         lea    esi,[eax+0x1]
4157c5f3: 81 fe 00 10 00 00                cmp    esi,0x1000
4157c5f9: 72 18                            jb     0x4157c613
4157c5fb: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157c5fe: 83 c1 fc                         add    ecx,0xfffffffc
4157c601: 29 d1                            sub    ecx,edx
4157c603: 83 f9 20                         cmp    ecx,0x20
4157c606: 0f 83 3b 01 00 00                jae    0x4157c747
4157c60c: 83 c0 24                         add    eax,0x24
4157c60f: 89 c6                            mov    esi,eax
4157c611: 89 d1                            mov    ecx,edx
4157c613: 56                               push   esi
4157c614: 51                               push   ecx
4157c615: e8 cb b5 82 00                   call   0x41da7be5
4157c61a: 83 c4 08                         add    esp,0x8
4157c61d: 8b 85 7c ff ff ff                mov    eax,DWORD PTR [ebp-0x84]
4157c623: 83 f8 10                         cmp    eax,0x10
4157c626: 72 33                            jb     0x4157c65b
4157c628: 8b 8d 68 ff ff ff                mov    ecx,DWORD PTR [ebp-0x98]
4157c62e: 8d 70 01                         lea    esi,[eax+0x1]
4157c631: 81 fe 00 10 00 00                cmp    esi,0x1000
4157c637: 72 18                            jb     0x4157c651
4157c639: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157c63c: 83 c1 fc                         add    ecx,0xfffffffc
4157c63f: 29 d1                            sub    ecx,edx
4157c641: 83 f9 20                         cmp    ecx,0x20
4157c644: 0f 83 fd 00 00 00                jae    0x4157c747
4157c64a: 83 c0 24                         add    eax,0x24
4157c64d: 89 c6                            mov    esi,eax
4157c64f: 89 d1                            mov    ecx,edx
4157c651: 56                               push   esi
4157c652: 51                               push   ecx
4157c653: e8 8d b5 82 00                   call   0x41da7be5
4157c658: 83 c4 08                         add    esp,0x8
4157c65b: 8b 45 ac                         mov    eax,DWORD PTR [ebp-0x54]
4157c65e: 83 f8 10                         cmp    eax,0x10
4157c661: 72 30                            jb     0x4157c693
4157c663: 8b 4d 98                         mov    ecx,DWORD PTR [ebp-0x68]
4157c666: 8d 70 01                         lea    esi,[eax+0x1]
4157c669: 81 fe 00 10 00 00                cmp    esi,0x1000
4157c66f: 72 18                            jb     0x4157c689
4157c671: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157c674: 83 c1 fc                         add    ecx,0xfffffffc
4157c677: 29 d1                            sub    ecx,edx
4157c679: 83 f9 20                         cmp    ecx,0x20
4157c67c: 0f 83 c5 00 00 00                jae    0x4157c747
4157c682: 83 c0 24                         add    eax,0x24
4157c685: 89 c6                            mov    esi,eax
4157c687: 89 d1                            mov    ecx,edx
4157c689: 56                               push   esi
4157c68a: 51                               push   ecx
4157c68b: e8 55 b5 82 00                   call   0x41da7be5
4157c690: 83 c4 08                         add    esp,0x8
4157c693: 8b 75 08                         mov    esi,DWORD PTR [ebp+0x8]
4157c696: 8b 45 10                         mov    eax,DWORD PTR [ebp+0x10]
4157c699: 8b 38                            mov    edi,DWORD PTR [eax]
4157c69b: 83 7d dc 10                      cmp    DWORD PTR [ebp-0x24],0x10
4157c69f: 8d 4d c8                         lea    ecx,[ebp-0x38]
4157c6a2: 72 03                            jb     0x4157c6a7
4157c6a4: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
4157c6a7: c7 46 08 00 00 00 00             mov    DWORD PTR [esi+0x8],0x0
4157c6ae: c7 46 04 00 00 00 00             mov    DWORD PTR [esi+0x4],0x0
4157c6b5: c7 06 60 3a 06 42                mov    DWORD PTR [esi],0x42063a60
4157c6bb: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157c6be: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
4157c6c1: c7 46 10 e4 a0 05 42             mov    DWORD PTR [esi+0x10],0x4205a0e4
4157c6c8: 8d 46 14                         lea    eax,[esi+0x14]
4157c6cb: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4157c6d2: c7 46 14 00 00 00 00             mov    DWORD PTR [esi+0x14],0x0
4157c6d9: 89 4d 98                         mov    DWORD PTR [ebp-0x68],ecx
4157c6dc: c6 45 9c 01                      mov    BYTE PTR [ebp-0x64],0x1
4157c6e0: 50                               push   eax
4157c6e1: 8d 45 98                         lea    eax,[ebp-0x68]
4157c6e4: 50                               push   eax
4157c6e5: e8 98 e5 a8 00                   call   0x4200ac82
4157c6ea: 83 c4 08                         add    esp,0x8
4157c6ed: c7 46 10 70 89 06 42             mov    DWORD PTR [esi+0x10],0x42068970
4157c6f4: c7 06 3c ea 09 42                mov    DWORD PTR [esi],0x4209ea3c
4157c6fa: 89 7e 1c                         mov    DWORD PTR [esi+0x1c],edi
4157c6fd: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4157c700: 83 f8 10                         cmp    eax,0x10
4157c703: 72 2c                            jb     0x4157c731
4157c705: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
4157c708: 8d 78 01                         lea    edi,[eax+0x1]
4157c70b: 81 ff 00 10 00 00                cmp    edi,0x1000
4157c711: 72 14                            jb     0x4157c727
4157c713: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157c716: 83 c1 fc                         add    ecx,0xfffffffc
4157c719: 29 d1                            sub    ecx,edx
4157c71b: 83 f9 20                         cmp    ecx,0x20
4157c71e: 73 27                            jae    0x4157c747
4157c720: 83 c0 24                         add    eax,0x24
4157c723: 89 c7                            mov    edi,eax
4157c725: 89 d1                            mov    ecx,edx
4157c727: 57                               push   edi
4157c728: 51                               push   ecx
4157c729: e8 b7 b4 82 00                   call   0x41da7be5
4157c72e: 83 c4 08                         add    esp,0x8
4157c731: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4157c734: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157c73a: 89 f0                            mov    eax,esi
4157c73c: 81 c4 8c 00 00 00                add    esp,0x8c
4157c742: 5e                               pop    esi
4157c743: 5f                               pop    edi
4157c744: 5b                               pop    ebx
4157c745: 5d                               pop    ebp
4157c746: c3                               ret
4157c747: e8 a3 c5 aa 00                   call   0x42028cef
4157c74c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
4157c750: 55                               push   ebp
4157c751: 83 ec 1c                         sub    esp,0x1c
4157c754: 83 c5 0c                         add    ebp,0xc
4157c757: 8d 4d b0                         lea    ecx,[ebp-0x50]
4157c75a: e8 91 1e d5 ff                   call   0x412ce5f0
4157c75f: 8d 8d 68 ff ff ff                lea    ecx,[ebp-0x98]
4157c765: e8 86 1e d5 ff                   call   0x412ce5f0
4157c76a: 83 c4 1c                         add    esp,0x1c
4157c76d: 5d                               pop    ebp
4157c76e: c3                               ret
4157c76f: 90                               nop
4157c770: 55                               push   ebp
4157c771: 83 ec 1c                         sub    esp,0x1c
4157c774: 83 c5 0c                         add    ebp,0xc
4157c777: 8d 4d 98                         lea    ecx,[ebp-0x68]
4157c77a: e8 71 1e d5 ff                   call   0x412ce5f0
4157c77f: 83 c4 1c                         add    esp,0x1c
4157c782: 5d                               pop    ebp
4157c783: c3                               ret
4157c784: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157c790: 55                               push   ebp
4157c791: 83 ec 1c                         sub    esp,0x1c
4157c794: 83 c5 0c                         add    ebp,0xc
4157c797: 8d 4d c8                         lea    ecx,[ebp-0x38]
4157c79a: e8 51 1e d5 ff                   call   0x412ce5f0
4157c79f: 8d 4d 80                         lea    ecx,[ebp-0x80]
4157c7a2: e8 49 1e d5 ff                   call   0x412ce5f0
4157c7a7: 83 c4 1c                         add    esp,0x1c
4157c7aa: 5d                               pop    ebp
4157c7ab: c3                               ret
```

## formatPosition · 0x4157d960

```asm
4157d960: 55                               push   ebp
4157d961: 89 e5                            mov    ebp,esp
4157d963: 53                               push   ebx
4157d964: 57                               push   edi
4157d965: 56                               push   esi
4157d966: 83 ec 40                         sub    esp,0x40
4157d969: 8b 75 0c                         mov    esi,DWORD PTR [ebp+0xc]
4157d96c: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4157d96f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4157d976: 8d 45 e8                         lea    eax,[ebp-0x18]
4157d979: c7 45 ec c0 00 59 41             mov    DWORD PTR [ebp-0x14],0x415900c0
4157d980: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4157d987: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4157d98a: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157d990: 8d 45 b4                         lea    eax,[ebp-0x4c]
4157d993: ff 76 04                         push   DWORD PTR [esi+0x4]
4157d996: 50                               push   eax
4157d997: e8 94 ed d3 ff                   call   0x412bc730
4157d99c: 83 c4 08                         add    esp,0x8
4157d99f: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
4157d9a2: 40                               inc    eax
4157d9a3: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4157d9aa: 8d 4d cc                         lea    ecx,[ebp-0x34]
4157d9ad: 50                               push   eax
4157d9ae: 51                               push   ecx
4157d9af: e8 7c ed d3 ff                   call   0x412bc730
4157d9b4: 83 c4 08                         add    esp,0x8
4157d9b7: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4157d9be: 8d 45 b4                         lea    eax,[ebp-0x4c]
4157d9c1: 50                               push   eax
4157d9c2: 68 a2 bb 17 42                   push   0x4217bba2
4157d9c7: 8d 45 cc                         lea    eax,[ebp-0x34]
4157d9ca: 50                               push   eax
4157d9cb: 68 23 bd 17 42                   push   0x4217bd23
4157d9d0: ff 75 08                         push   DWORD PTR [ebp+0x8]
4157d9d3: e8 48 22 eb ff                   call   0x4142fc20
4157d9d8: 83 c4 14                         add    esp,0x14
4157d9db: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4157d9de: 83 f8 10                         cmp    eax,0x10
4157d9e1: 72 2c                            jb     0x4157da0f
4157d9e3: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
4157d9e6: 8d 70 01                         lea    esi,[eax+0x1]
4157d9e9: 81 fe 00 10 00 00                cmp    esi,0x1000
4157d9ef: 72 14                            jb     0x4157da05
4157d9f1: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157d9f4: 83 c1 fc                         add    ecx,0xfffffffc
4157d9f7: 29 d1                            sub    ecx,edx
4157d9f9: 83 f9 20                         cmp    ecx,0x20
4157d9fc: 73 59                            jae    0x4157da57
4157d9fe: 83 c0 24                         add    eax,0x24
4157da01: 89 c6                            mov    esi,eax
4157da03: 89 d1                            mov    ecx,edx
4157da05: 56                               push   esi
4157da06: 51                               push   ecx
4157da07: e8 d9 a1 82 00                   call   0x41da7be5
4157da0c: 83 c4 08                         add    esp,0x8
4157da0f: 8b 45 c8                         mov    eax,DWORD PTR [ebp-0x38]
4157da12: 83 f8 10                         cmp    eax,0x10
4157da15: 72 2c                            jb     0x4157da43
4157da17: 8b 4d b4                         mov    ecx,DWORD PTR [ebp-0x4c]
4157da1a: 8d 70 01                         lea    esi,[eax+0x1]
4157da1d: 81 fe 00 10 00 00                cmp    esi,0x1000
4157da23: 72 14                            jb     0x4157da39
4157da25: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157da28: 83 c1 fc                         add    ecx,0xfffffffc
4157da2b: 29 d1                            sub    ecx,edx
4157da2d: 83 f9 20                         cmp    ecx,0x20
4157da30: 73 25                            jae    0x4157da57
4157da32: 83 c0 24                         add    eax,0x24
4157da35: 89 c6                            mov    esi,eax
4157da37: 89 d1                            mov    ecx,edx
4157da39: 56                               push   esi
4157da3a: 51                               push   ecx
4157da3b: e8 a5 a1 82 00                   call   0x41da7be5
4157da40: 83 c4 08                         add    esp,0x8
4157da43: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
4157da46: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157da4c: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4157da4f: 83 c4 40                         add    esp,0x40
4157da52: 5e                               pop    esi
4157da53: 5f                               pop    edi
4157da54: 5b                               pop    ebx
4157da55: 5d                               pop    ebp
4157da56: c3                               ret
4157da57: e8 93 b2 aa 00                   call   0x42028cef
4157da5c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
4157da60: 55                               push   ebp
4157da61: 83 ec 14                         sub    esp,0x14
4157da64: 83 c5 0c                         add    ebp,0xc
4157da67: 8d 4d cc                         lea    ecx,[ebp-0x34]
4157da6a: e8 81 0b d5 ff                   call   0x412ce5f0
4157da6f: 83 c4 14                         add    esp,0x14
4157da72: 5d                               pop    ebp
4157da73: c3                               ret
4157da74: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157da80: 55                               push   ebp
4157da81: 83 ec 14                         sub    esp,0x14
4157da84: 83 c5 0c                         add    ebp,0xc
4157da87: 8d 4d b4                         lea    ecx,[ebp-0x4c]
4157da8a: e8 61 0b d5 ff                   call   0x412ce5f0
4157da8f: 83 c4 14                         add    esp,0x14
4157da92: 5d                               pop    ebp
4157da93: c3                               ret
```

## syntaxMessage · 0x41582640

```asm
41582640: 55                               push   ebp
41582641: 89 e5                            mov    ebp,esp
41582643: 53                               push   ebx
41582644: 57                               push   edi
41582645: 56                               push   esi
41582646: 83 ec 54                         sub    esp,0x54
41582649: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4158264c: 8b 75 10                         mov    esi,DWORD PTR [ebp+0x10]
4158264f: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41582652: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41582659: 8d 45 e8                         lea    eax,[ebp-0x18]
4158265c: c7 45 ec 30 02 59 41             mov    DWORD PTR [ebp-0x14],0x41590230
41582663: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4158266a: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4158266d: 64 a3 00 00 00 00                mov    fs:0x0,eax
41582673: c7 47 10 0d 00 00 00             mov    DWORD PTR [edi+0x10],0xd
4158267a: c7 47 14 0f 00 00 00             mov    DWORD PTR [edi+0x14],0xf
41582681: 0f 28 05 c0 03 0a 42             movaps xmm0,XMMWORD PTR ds:0x420a03c0
41582688: 0f 11 07                         movups XMMWORD PTR [edi],xmm0
4158268b: c6 47 0c 20                      mov    BYTE PTR [edi+0xc],0x20
4158268f: 8b 46 10                         mov    eax,DWORD PTR [esi+0x10]
41582692: 85 c0                            test   eax,eax
41582694: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41582697: 0f 84 af 00 00 00                je     0x4158274c
4158269d: c6 45 c0 20                      mov    BYTE PTR [ebp-0x40],0x20
415826a1: 0f 57 c0                         xorps  xmm0,xmm0
415826a4: 0f 11 45 c4                      movups XMMWORD PTR [ebp-0x3c],xmm0
415826a8: c7 45 d4 00 00 00 00             mov    DWORD PTR [ebp-0x2c],0x0
415826af: c7 45 d8 0f 00 00 00             mov    DWORD PTR [ebp-0x28],0xf
415826b6: 83 c0 0f                         add    eax,0xf
415826b9: 83 f8 10                         cmp    eax,0x10
415826bc: 72 27                            jb     0x415826e5
415826be: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
415826c5: 83 ec 08                         sub    esp,0x8
415826c8: 0f b6 4d a0                      movzx  ecx,BYTE PTR [ebp-0x60]
415826cc: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
415826d0: 89 04 24                         mov    DWORD PTR [esp],eax
415826d3: 8d 4d c4                         lea    ecx,[ebp-0x3c]
415826d6: e8 85 79 d9 ff                   call   0x4131a060
415826db: c7 45 d4 00 00 00 00             mov    DWORD PTR [ebp-0x2c],0x0
415826e2: 8b 75 10                         mov    esi,DWORD PTR [ebp+0x10]
415826e5: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
415826ec: 8d 45 c0                         lea    eax,[ebp-0x40]
415826ef: 8d 4d c4                         lea    ecx,[ebp-0x3c]
415826f2: 50                               push   eax
415826f3: 56                               push   esi
415826f4: 68 a8 bc 17 42                   push   0x4217bca8
415826f9: 89 4d bc                         mov    DWORD PTR [ebp-0x44],ecx
415826fc: 51                               push   ecx
415826fd: e8 5e 40 00 00                   call   0x41586760
41582702: 83 c4 10                         add    esp,0x10
41582705: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
41582708: 83 7d d8 10                      cmp    DWORD PTR [ebp-0x28],0x10
4158270c: 72 06                            jb     0x41582714
4158270e: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582711: 89 4d bc                         mov    DWORD PTR [ebp-0x44],ecx
41582714: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41582717: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
4158271a: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
4158271d: 89 d6                            mov    esi,edx
4158271f: 29 de                            sub    esi,ebx
41582721: 39 c6                            cmp    esi,eax
41582723: 73 33                            jae    0x41582758
41582725: c7 45 f0 06 00 00 00             mov    DWORD PTR [ebp-0x10],0x6
4158272c: 83 ec 10                         sub    esp,0x10
4158272f: 0f b6 55 a0                      movzx  edx,BYTE PTR [ebp-0x60]
41582733: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
41582737: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4158273b: 8b 55 bc                         mov    edx,DWORD PTR [ebp-0x44]
4158273e: 89 54 24 08                      mov    DWORD PTR [esp+0x8],edx
41582742: 89 04 24                         mov    DWORD PTR [esp],eax
41582745: e8 b6 2d d3 ff                   call   0x412b5500
4158274a: eb 2e                            jmp    0x4158277a
4158274c: b8 0d 00 00 00                   mov    eax,0xd
41582751: b9 0f 00 00 00                   mov    ecx,0xf
41582756: eb 63                            jmp    0x415827bb
41582758: 8d 34 03                         lea    esi,[ebx+eax*1]
4158275b: 89 71 10                         mov    DWORD PTR [ecx+0x10],esi
4158275e: 89 cf                            mov    edi,ecx
41582760: 83 fa 10                         cmp    edx,0x10
41582763: 72 02                            jb     0x41582767
41582765: 8b 39                            mov    edi,DWORD PTR [ecx]
41582767: 01 fb                            add    ebx,edi
41582769: 50                               push   eax
4158276a: ff 75 bc                         push   DWORD PTR [ebp-0x44]
4158276d: 53                               push   ebx
4158276e: e8 2d a2 a8 00                   call   0x4200c9a0
41582773: 83 c4 0c                         add    esp,0xc
41582776: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
4158277a: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
4158277d: 83 f8 10                         cmp    eax,0x10
41582780: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41582783: 72 30                            jb     0x415827b5
41582785: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582788: 8d 70 01                         lea    esi,[eax+0x1]
4158278b: 81 fe 00 10 00 00                cmp    esi,0x1000
41582791: 72 18                            jb     0x415827ab
41582793: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41582796: 83 c1 fc                         add    ecx,0xfffffffc
41582799: 29 d1                            sub    ecx,edx
4158279b: 83 f9 20                         cmp    ecx,0x20
4158279e: 0f 83 68 03 00 00                jae    0x41582b0c
415827a4: 83 c0 24                         add    eax,0x24
415827a7: 89 c6                            mov    esi,eax
415827a9: 89 d1                            mov    ecx,edx
415827ab: 56                               push   esi
415827ac: 51                               push   ecx
415827ad: e8 33 54 82 00                   call   0x41da7be5
415827b2: 83 c4 08                         add    esp,0x8
415827b5: 8b 47 10                         mov    eax,DWORD PTR [edi+0x10]
415827b8: 8b 4f 14                         mov    ecx,DWORD PTR [edi+0x14]
415827bb: 89 ca                            mov    edx,ecx
415827bd: 29 c2                            sub    edx,eax
415827bf: 83 fa 02                         cmp    edx,0x2
415827c2: 73 32                            jae    0x415827f6
415827c4: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
415827cb: 83 ec 10                         sub    esp,0x10
415827ce: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
415827d2: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
415827d6: c7 44 24 0c 02 00 00 00          mov    DWORD PTR [esp+0xc],0x2
415827de: c7 44 24 08 34 c2 17 42          mov    DWORD PTR [esp+0x8],0x4217c234
415827e6: c7 04 24 02 00 00 00             mov    DWORD PTR [esp],0x2
415827ed: 89 f9                            mov    ecx,edi
415827ef: e8 0c 2d d3 ff                   call   0x412b5500
415827f4: eb 1a                            jmp    0x41582810
415827f6: 8d 50 02                         lea    edx,[eax+0x2]
415827f9: 89 57 10                         mov    DWORD PTR [edi+0x10],edx
415827fc: 89 fa                            mov    edx,edi
415827fe: 83 f9 10                         cmp    ecx,0x10
41582801: 72 02                            jb     0x41582805
41582803: 8b 17                            mov    edx,DWORD PTR [edi]
41582805: 66 c7 04 02 2d 20                mov    WORD PTR [edx+eax*1],0x202d
4158280b: c6 44 02 02 00                   mov    BYTE PTR [edx+eax*1+0x2],0x0
41582810: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41582813: 8b 41 28                         mov    eax,DWORD PTR [ecx+0x28]
41582816: 83 f8 0e                         cmp    eax,0xe
41582819: 0f 85 95 00 00 00                jne    0x415828b4
4158281f: c6 45 df 27                      mov    BYTE PTR [ebp-0x21],0x27
41582823: 83 c1 30                         add    ecx,0x30
41582826: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158282d: 8d 45 a0                         lea    eax,[ebp-0x60]
41582830: 50                               push   eax
41582831: e8 9a 17 fc ff                   call   0x41543fd0
41582836: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
41582839: 8b 40 74                         mov    eax,DWORD PTR [eax+0x74]
4158283c: 89 45 c0                         mov    DWORD PTR [ebp-0x40],eax
4158283f: c7 45 f0 04 00 00 00             mov    DWORD PTR [ebp-0x10],0x4
41582846: 8d 45 df                         lea    eax,[ebp-0x21]
41582849: 8d 4d c0                         lea    ecx,[ebp-0x40]
4158284c: 8d 55 c4                         lea    edx,[ebp-0x3c]
4158284f: 50                               push   eax
41582850: 8d 45 a0                         lea    eax,[ebp-0x60]
41582853: 50                               push   eax
41582854: 68 cd b9 17 42                   push   0x4217b9cd
41582859: 51                               push   ecx
4158285a: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
4158285d: 52                               push   edx
4158285e: e8 1d 78 00 00                   call   0x4158a080
41582863: 83 c4 14                         add    esp,0x14
41582866: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
41582869: 83 7d d8 10                      cmp    DWORD PTR [ebp-0x28],0x10
4158286d: 72 06                            jb     0x41582875
4158286f: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582872: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41582875: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41582878: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
4158287b: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
4158287e: 89 d6                            mov    esi,edx
41582880: 29 de                            sub    esi,ebx
41582882: 39 c6                            cmp    esi,eax
41582884: 0f 83 e1 00 00 00                jae    0x4158296b
4158288a: c7 45 f0 05 00 00 00             mov    DWORD PTR [ebp-0x10],0x5
41582891: 83 ec 10                         sub    esp,0x10
41582894: 0f b6 55 b8                      movzx  edx,BYTE PTR [ebp-0x48]
41582898: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
4158289c: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
415828a0: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
415828a3: 89 54 24 08                      mov    DWORD PTR [esp+0x8],edx
415828a7: 89 04 24                         mov    DWORD PTR [esp],eax
415828aa: e8 51 2c d3 ff                   call   0x412b5500
415828af: e9 d9 00 00 00                   jmp    0x4158298d
415828b4: b9 ec 8a 17 42                   mov    ecx,0x42178aec
415828b9: 83 f8 10                         cmp    eax,0x10
415828bc: 77 0e                            ja     0x415828cc
415828be: 8b 0c 85 5c 03 0a 42             mov    ecx,DWORD PTR [eax*4+0x420a035c]
415828c5: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
415828cc: 89 4d a0                         mov    DWORD PTR [ebp-0x60],ecx
415828cf: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
415828d6: 8d 45 a0                         lea    eax,[ebp-0x60]
415828d9: 8d 4d c4                         lea    ecx,[ebp-0x3c]
415828dc: 50                               push   eax
415828dd: 68 bd bd 17 42                   push   0x4217bdbd
415828e2: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
415828e5: 51                               push   ecx
415828e6: e8 e5 93 d2 ff                   call   0x412abcd0
415828eb: 83 c4 0c                         add    esp,0xc
415828ee: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
415828f1: 83 7d d8 10                      cmp    DWORD PTR [ebp-0x28],0x10
415828f5: 72 06                            jb     0x415828fd
415828f7: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
415828fa: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
415828fd: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41582900: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
41582903: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
41582906: 89 d6                            mov    esi,edx
41582908: 29 de                            sub    esi,ebx
4158290a: 39 c6                            cmp    esi,eax
4158290c: 73 27                            jae    0x41582935
4158290e: c7 45 f0 03 00 00 00             mov    DWORD PTR [ebp-0x10],0x3
41582915: 83 ec 10                         sub    esp,0x10
41582918: 0f b6 55 c0                      movzx  edx,BYTE PTR [ebp-0x40]
4158291c: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
41582920: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
41582924: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41582927: 89 54 24 08                      mov    DWORD PTR [esp+0x8],edx
4158292b: 89 04 24                         mov    DWORD PTR [esp],eax
4158292e: e8 cd 2b d3 ff                   call   0x412b5500
41582933: eb 22                            jmp    0x41582957
41582935: 8d 34 03                         lea    esi,[ebx+eax*1]
41582938: 89 71 10                         mov    DWORD PTR [ecx+0x10],esi
4158293b: 89 cf                            mov    edi,ecx
4158293d: 83 fa 10                         cmp    edx,0x10
41582940: 72 02                            jb     0x41582944
41582942: 8b 39                            mov    edi,DWORD PTR [ecx]
41582944: 01 fb                            add    ebx,edi
41582946: 50                               push   eax
41582947: ff 75 e0                         push   DWORD PTR [ebp-0x20]
4158294a: 53                               push   ebx
4158294b: e8 50 a0 a8 00                   call   0x4200c9a0
41582950: 83 c4 0c                         add    esp,0xc
41582953: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
41582957: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
4158295a: 83 f8 10                         cmp    eax,0x10
4158295d: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41582960: 0f 82 ac 00 00 00                jb     0x41582a12
41582966: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582969: eb 7a                            jmp    0x415829e5
4158296b: 8d 34 03                         lea    esi,[ebx+eax*1]
4158296e: 89 71 10                         mov    DWORD PTR [ecx+0x10],esi
41582971: 89 cf                            mov    edi,ecx
41582973: 83 fa 10                         cmp    edx,0x10
41582976: 72 02                            jb     0x4158297a
41582978: 8b 39                            mov    edi,DWORD PTR [ecx]
4158297a: 01 fb                            add    ebx,edi
4158297c: 50                               push   eax
4158297d: ff 75 e0                         push   DWORD PTR [ebp-0x20]
41582980: 53                               push   ebx
41582981: e8 1a a0 a8 00                   call   0x4200c9a0
41582986: 83 c4 0c                         add    esp,0xc
41582989: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
4158298d: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41582990: 83 f8 10                         cmp    eax,0x10
41582993: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41582996: 72 30                            jb     0x415829c8
41582998: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
4158299b: 8d 70 01                         lea    esi,[eax+0x1]
4158299e: 81 fe 00 10 00 00                cmp    esi,0x1000
415829a4: 72 18                            jb     0x415829be
415829a6: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
415829a9: 83 c1 fc                         add    ecx,0xfffffffc
415829ac: 29 d1                            sub    ecx,edx
415829ae: 83 f9 20                         cmp    ecx,0x20
415829b1: 0f 83 55 01 00 00                jae    0x41582b0c
415829b7: 83 c0 24                         add    eax,0x24
415829ba: 89 c6                            mov    esi,eax
415829bc: 89 d1                            mov    ecx,edx
415829be: 56                               push   esi
415829bf: 51                               push   ecx
415829c0: e8 20 52 82 00                   call   0x41da7be5
415829c5: 83 c4 08                         add    esp,0x8
415829c8: c7 45 d4 00 00 00 00             mov    DWORD PTR [ebp-0x2c],0x0
415829cf: c7 45 d8 0f 00 00 00             mov    DWORD PTR [ebp-0x28],0xf
415829d6: c6 45 c4 00                      mov    BYTE PTR [ebp-0x3c],0x0
415829da: 8b 45 b4                         mov    eax,DWORD PTR [ebp-0x4c]
415829dd: 83 f8 10                         cmp    eax,0x10
415829e0: 72 30                            jb     0x41582a12
415829e2: 8b 4d a0                         mov    ecx,DWORD PTR [ebp-0x60]
415829e5: 8d 70 01                         lea    esi,[eax+0x1]
415829e8: 81 fe 00 10 00 00                cmp    esi,0x1000
415829ee: 72 18                            jb     0x41582a08
415829f0: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
415829f3: 83 c1 fc                         add    ecx,0xfffffffc
415829f6: 29 d1                            sub    ecx,edx
415829f8: 83 f9 20                         cmp    ecx,0x20
415829fb: 0f 83 0b 01 00 00                jae    0x41582b0c
41582a01: 83 c0 24                         add    eax,0x24
41582a04: 89 c6                            mov    esi,eax
41582a06: 89 d1                            mov    ecx,edx
41582a08: 56                               push   esi
41582a09: 51                               push   ecx
41582a0a: e8 d6 51 82 00                   call   0x41da7be5
41582a0f: 83 c4 08                         add    esp,0x8
41582a12: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
41582a15: 85 c0                            test   eax,eax
41582a17: 0f 84 da 00 00 00                je     0x41582af7
41582a1d: b9 ec 8a 17 42                   mov    ecx,0x42178aec
41582a22: 83 f8 10                         cmp    eax,0x10
41582a25: 77 0e                            ja     0x41582a35
41582a27: 8b 0c 85 e8 02 0a 42             mov    ecx,DWORD PTR [eax*4+0x420a02e8]
41582a2e: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41582a35: 89 4d a0                         mov    DWORD PTR [ebp-0x60],ecx
41582a38: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41582a3f: 8d 45 a0                         lea    eax,[ebp-0x60]
41582a42: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582a45: 50                               push   eax
41582a46: 68 c9 bd 17 42                   push   0x4217bdc9
41582a4b: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41582a4e: 51                               push   ecx
41582a4f: e8 7c 92 d2 ff                   call   0x412abcd0
41582a54: 83 c4 0c                         add    esp,0xc
41582a57: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
41582a5a: 83 7d d8 10                      cmp    DWORD PTR [ebp-0x28],0x10
41582a5e: 72 06                            jb     0x41582a66
41582a60: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582a63: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41582a66: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41582a69: 8b 59 10                         mov    ebx,DWORD PTR [ecx+0x10]
41582a6c: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
41582a6f: 89 d6                            mov    esi,edx
41582a71: 29 de                            sub    esi,ebx
41582a73: 39 c6                            cmp    esi,eax
41582a75: 73 27                            jae    0x41582a9e
41582a77: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
41582a7e: 83 ec 10                         sub    esp,0x10
41582a81: 0f b6 55 c0                      movzx  edx,BYTE PTR [ebp-0x40]
41582a85: 88 54 24 04                      mov    BYTE PTR [esp+0x4],dl
41582a89: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
41582a8d: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41582a90: 89 54 24 08                      mov    DWORD PTR [esp+0x8],edx
41582a94: 89 04 24                         mov    DWORD PTR [esp],eax
41582a97: e8 64 2a d3 ff                   call   0x412b5500
41582a9c: eb 22                            jmp    0x41582ac0
41582a9e: 8d 34 03                         lea    esi,[ebx+eax*1]
41582aa1: 89 71 10                         mov    DWORD PTR [ecx+0x10],esi
41582aa4: 89 cf                            mov    edi,ecx
41582aa6: 83 fa 10                         cmp    edx,0x10
41582aa9: 72 02                            jb     0x41582aad
41582aab: 8b 39                            mov    edi,DWORD PTR [ecx]
41582aad: 01 fb                            add    ebx,edi
41582aaf: 50                               push   eax
41582ab0: ff 75 e0                         push   DWORD PTR [ebp-0x20]
41582ab3: 53                               push   ebx
41582ab4: e8 e7 9e a8 00                   call   0x4200c9a0
41582ab9: 83 c4 0c                         add    esp,0xc
41582abc: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
41582ac0: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41582ac3: 83 f8 10                         cmp    eax,0x10
41582ac6: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41582ac9: 72 2c                            jb     0x41582af7
41582acb: 8b 4d c4                         mov    ecx,DWORD PTR [ebp-0x3c]
41582ace: 8d 70 01                         lea    esi,[eax+0x1]
41582ad1: 81 fe 00 10 00 00                cmp    esi,0x1000
41582ad7: 72 14                            jb     0x41582aed
41582ad9: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41582adc: 83 c1 fc                         add    ecx,0xfffffffc
41582adf: 29 d1                            sub    ecx,edx
41582ae1: 83 f9 20                         cmp    ecx,0x20
41582ae4: 73 26                            jae    0x41582b0c
41582ae6: 83 c0 24                         add    eax,0x24
41582ae9: 89 c6                            mov    esi,eax
41582aeb: 89 d1                            mov    ecx,edx
41582aed: 56                               push   esi
41582aee: 51                               push   ecx
41582aef: e8 f1 50 82 00                   call   0x41da7be5
41582af4: 83 c4 08                         add    esp,0x8
41582af7: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41582afa: 64 a3 00 00 00 00                mov    fs:0x0,eax
41582b00: 89 f8                            mov    eax,edi
41582b02: 83 c4 54                         add    esp,0x54
41582b05: 5e                               pop    esi
41582b06: 5f                               pop    edi
41582b07: 5b                               pop    ebx
41582b08: 5d                               pop    ebp
41582b09: c2 0c 00                         ret    0xc
41582b0c: e8 de 61 aa 00                   call   0x42028cef
41582b11: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582b20: 55                               push   ebp
41582b21: 83 ec 14                         sub    esp,0x14
41582b24: 83 c5 0c                         add    ebp,0xc
41582b27: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582b2a: e8 c1 ba d4 ff                   call   0x412ce5f0
41582b2f: 83 c4 14                         add    esp,0x14
41582b32: 5d                               pop    ebp
41582b33: c3                               ret
41582b34: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582b40: 55                               push   ebp
41582b41: 83 ec 14                         sub    esp,0x14
41582b44: 83 c5 0c                         add    ebp,0xc
41582b47: 8d 4d a0                         lea    ecx,[ebp-0x60]
41582b4a: e8 a1 ba d4 ff                   call   0x412ce5f0
41582b4f: 83 c4 14                         add    esp,0x14
41582b52: 5d                               pop    ebp
41582b53: c3                               ret
41582b54: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582b60: 55                               push   ebp
41582b61: 83 ec 14                         sub    esp,0x14
41582b64: 83 c5 0c                         add    ebp,0xc
41582b67: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41582b6a: e8 81 ba d4 ff                   call   0x412ce5f0
41582b6f: 83 c4 14                         add    esp,0x14
41582b72: 5d                               pop    ebp
41582b73: c3                               ret
41582b74: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582b80: 55                               push   ebp
41582b81: 83 ec 14                         sub    esp,0x14
41582b84: 83 c5 0c                         add    ebp,0xc
41582b87: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582b8a: e8 61 ba d4 ff                   call   0x412ce5f0
41582b8f: 83 c4 14                         add    esp,0x14
41582b92: 5d                               pop    ebp
41582b93: c3                               ret
41582b94: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582ba0: 55                               push   ebp
41582ba1: 83 ec 14                         sub    esp,0x14
41582ba4: 83 c5 0c                         add    ebp,0xc
41582ba7: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582baa: e8 41 ba d4 ff                   call   0x412ce5f0
41582baf: 83 c4 14                         add    esp,0x14
41582bb2: 5d                               pop    ebp
41582bb3: c3                               ret
41582bb4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582bc0: 55                               push   ebp
41582bc1: 83 ec 14                         sub    esp,0x14
41582bc4: 83 c5 0c                         add    ebp,0xc
41582bc7: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582bca: e8 21 ba d4 ff                   call   0x412ce5f0
41582bcf: 83 c4 14                         add    esp,0x14
41582bd2: 5d                               pop    ebp
41582bd3: c3                               ret
41582bd4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41582be0: 55                               push   ebp
41582be1: 83 ec 14                         sub    esp,0x14
41582be4: 83 c5 0c                         add    ebp,0xc
41582be7: 8d 4d c4                         lea    ecx,[ebp-0x3c]
41582bea: e8 01 ba d4 ff                   call   0x412ce5f0
41582bef: 83 c4 14                         add    esp,0x14
41582bf2: 5d                               pop    ebp
41582bf3: c3                               ret

// 0x420a035c
// 0 -> 0x4217aaf7 <uninitialized>
// 1 -> 0x42178c3d true literal
// 2 -> 0x42178c4a false literal
// 3 -> 0x42178c21 null literal
// 4 -> 0x42178c2e string literal
// 5 -> 0x42178c12 number literal
// 6 -> 0x42178c12 number literal
// 7 -> 0x42178c12 number literal
// 8 -> 0x4217b8b7 '['
// 9 -> 0x4217b84f '{'
// 10 -> 0x4217b8b3 ']'
// 11 -> 0x4217b84b '}'
// 12 -> 0x4217b8bb ':'
// 13 -> 0x4217b967 ','
// 14 -> 0x42178aec unknown token
// 15 -> 0x4217758b end of input
// 16 -> 0x42178c68 '[', '{', or a literal

// 0x420a02e8
// 0 -> 0x420a0adc
// 1 -> 0x42178c3d true literal
// 2 -> 0x42178c4a false literal
// 3 -> 0x42178c21 null literal
// 4 -> 0x42178c2e string literal
// 5 -> 0x42178c12 number literal
// 6 -> 0x42178c12 number literal
// 7 -> 0x42178c12 number literal
// 8 -> 0x4217b8b7 '['
// 9 -> 0x4217b84f '{'
// 10 -> 0x4217b8b3 ']'
// 11 -> 0x4217b84b '}'
// 12 -> 0x4217b8bb ':'
// 13 -> 0x4217b967 ','
// 14 -> 0x4217aadb <parse error>
// 15 -> 0x4217758b end of input
// 16 -> 0x42178c68 '[', '{', or a literal
```

## eraseBit · 0x41587170

```asm
41587170: 55                               push   ebp
41587171: 89 e5                            mov    ebp,esp
41587173: 53                               push   ebx
41587174: 57                               push   edi
41587175: 56                               push   esi
41587176: 83 ec 28                         sub    esp,0x28
41587179: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4158717c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41587183: 8d 45 e8                         lea    eax,[ebp-0x18]
41587186: c7 45 ec 20 02 59 41             mov    DWORD PTR [ebp-0x14],0x41590220
4158718d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41587194: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41587197: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158719d: 8b 19                            mov    ebx,DWORD PTR [ecx]
4158719f: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
415871a2: 8b 41 0c                         mov    eax,DWORD PTR [ecx+0xc]
415871a5: 89 da                            mov    edx,ebx
415871a7: bf 00 00 00 00                   mov    edi,0x0
415871ac: 85 c0                            test   eax,eax
415871ae: 74 21                            je     0x415871d1
415871b0: 8b 55 10                         mov    edx,DWORD PTR [ebp+0x10]
415871b3: 8b 75 0c                         mov    esi,DWORD PTR [ebp+0xc]
415871b6: 29 de                            sub    esi,ebx
415871b8: 8d 3c f2                         lea    edi,[edx+esi*8]
415871bb: 89 fa                            mov    edx,edi
415871bd: c1 ea 05                         shr    edx,0x5
415871c0: 8d b2 00 00 00 38                lea    esi,[edx+0x38000000]
415871c6: 85 ff                            test   edi,edi
415871c8: 0f 49 f2                         cmovns esi,edx
415871cb: 8d 14 b3                         lea    edx,[ebx+esi*4]
415871ce: 83 e7 1f                         and    edi,0x1f
415871d1: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
415871d4: 89 c6                            mov    esi,eax
415871d6: c1 ee 05                         shr    esi,0x5
415871d9: 8d 96 00 00 00 38                lea    edx,[esi+0x38000000]
415871df: 85 c0                            test   eax,eax
415871e1: 0f 49 d6                         cmovns edx,esi
415871e4: 89 c6                            mov    esi,eax
415871e6: 83 e6 1f                         and    esi,0x1f
415871e9: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
415871ec: 8d 5f 01                         lea    ebx,[edi+0x1]
415871ef: 31 c9                            xor    ecx,ecx
415871f1: 89 7d dc                         mov    DWORD PTR [ebp-0x24],edi
415871f4: 83 ff 1f                         cmp    edi,0x1f
415871f7: bf 00 00 00 00                   mov    edi,0x0
415871fc: 0f 44 df                         cmove  ebx,edi
415871ff: 8b 7d d4                         mov    edi,DWORD PTR [ebp-0x2c]
41587202: 8d 14 97                         lea    edx,[edi+edx*4]
41587205: 0f 94 c1                         sete   cl
41587208: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
4158720b: 8d 3c 8f                         lea    edi,[edi+ecx*4]
4158720e: 89 55 cc                         mov    DWORD PTR [ebp-0x34],edx
41587211: 39 d7                            cmp    edi,edx
41587213: 75 04                            jne    0x41587219
41587215: 39 f3                            cmp    ebx,esi
41587217: 74 74                            je     0x4158728d
41587219: 89 75 d0                         mov    DWORD PTR [ebp-0x30],esi
4158721c: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4158721f: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
41587222: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41587230: 8b 07                            mov    eax,DWORD PTR [edi]
41587232: ba 01 00 00 00                   mov    edx,0x1
41587237: d3 e2                            shl    edx,cl
41587239: 0f a3 d8                         bt     eax,ebx
4158723c: 73 12                            jae    0x41587250
4158723e: 0b 16                            or     edx,DWORD PTR [esi]
41587240: eb 12                            jmp    0x41587254
41587242: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41587250: f7 d2                            not    edx
41587252: 23 16                            and    edx,DWORD PTR [esi]
41587254: 89 16                            mov    DWORD PTR [esi],edx
41587256: 31 c0                            xor    eax,eax
41587258: 83 f9 1f                         cmp    ecx,0x1f
4158725b: 8d 49 01                         lea    ecx,[ecx+0x1]
4158725e: 0f 93 c0                         setae  al
41587261: 8d 34 86                         lea    esi,[esi+eax*4]
41587264: ba 00 00 00 00                   mov    edx,0x0
41587269: 0f 43 ca                         cmovae ecx,edx
4158726c: 31 c0                            xor    eax,eax
4158726e: 83 fb 1f                         cmp    ebx,0x1f
41587271: 0f 93 c0                         setae  al
41587274: 8d 3c 87                         lea    edi,[edi+eax*4]
41587277: 8d 5b 01                         lea    ebx,[ebx+0x1]
4158727a: 0f 43 da                         cmovae ebx,edx
4158727d: 3b 7d cc                         cmp    edi,DWORD PTR [ebp-0x34]
41587280: 75 ae                            jne    0x41587230
41587282: 3b 5d d0                         cmp    ebx,DWORD PTR [ebp-0x30]
41587285: 75 a9                            jne    0x41587230
41587287: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
4158728a: 8b 40 0c                         mov    eax,DWORD PTR [eax+0xc]
4158728d: 89 c1                            mov    ecx,eax
4158728f: 49                               dec    ecx
41587290: 78 79                            js     0x4158730b
41587292: 83 c0 1e                         add    eax,0x1e
41587295: c1 e8 05                         shr    eax,0x5
41587298: 8b 5d d8                         mov    ebx,DWORD PTR [ebp-0x28]
4158729b: 8b 13                            mov    edx,DWORD PTR [ebx]
4158729d: 8b 73 04                         mov    esi,DWORD PTR [ebx+0x4]
415872a0: 89 f7                            mov    edi,esi
415872a2: 29 d7                            sub    edi,edx
415872a4: c1 ff 02                         sar    edi,0x2
415872a7: 39 f8                            cmp    eax,edi
415872a9: 73 0a                            jae    0x415872b5
415872ab: 8d 3c 82                         lea    edi,[edx+eax*4]
415872ae: 39 f7                            cmp    edi,esi
415872b0: 74 03                            je     0x415872b5
415872b2: 89 7b 04                         mov    DWORD PTR [ebx+0x4],edi
415872b5: 89 4b 0c                         mov    DWORD PTR [ebx+0xc],ecx
415872b8: 83 e1 1f                         and    ecx,0x1f
415872bb: 74 0f                            je     0x415872cc
415872bd: be ff ff ff ff                   mov    esi,0xffffffff
415872c2: d3 e6                            shl    esi,cl
415872c4: f7 d6                            not    esi
415872c6: 21 74 82 fc                      and    DWORD PTR [edx+eax*4-0x4],esi
415872ca: 8b 13                            mov    edx,DWORD PTR [ebx]
415872cc: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
415872cf: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415872d2: 2b 4d d4                         sub    ecx,DWORD PTR [ebp-0x2c]
415872d5: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
415872d8: 8d 04 c8                         lea    eax,[eax+ecx*8]
415872db: 89 c1                            mov    ecx,eax
415872dd: c1 e9 05                         shr    ecx,0x5
415872e0: 8d b1 00 00 00 38                lea    esi,[ecx+0x38000000]
415872e6: 85 c0                            test   eax,eax
415872e8: 0f 49 f1                         cmovns esi,ecx
415872eb: 8d 0c b2                         lea    ecx,[edx+esi*4]
415872ee: 89 0f                            mov    DWORD PTR [edi],ecx
415872f0: 83 e0 1f                         and    eax,0x1f
415872f3: 89 47 04                         mov    DWORD PTR [edi+0x4],eax
415872f6: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
415872f9: 64 a3 00 00 00 00                mov    fs:0x0,eax
415872ff: 89 f8                            mov    eax,edi
41587301: 83 c4 28                         add    esp,0x28
41587304: 5e                               pop    esi
41587305: 5f                               pop    edi
41587306: 5b                               pop    ebx
41587307: 5d                               pop    ebp
41587308: c2 0c 00                         ret    0xc
4158730b: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41587312: e8 d9 0c f9 ff                   call   0x41517ff0
41587317: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
41587320: 55                               push   ebp
41587321: 83 c5 0c                         add    ebp,0xc
41587324: e8 fc 2e a8 00                   call   0x4200a225
```
