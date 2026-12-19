# Лексический разбор JSON

Байты машинного кода сверены с nl.bin. Границы приведены по виртуальным адресам. После инструкций следуют таблицы переходов. В конце файла приведены диагностические строки.

## diagnosticToken · 0x41543fd0

```asm
41543fd0: 55                               push   ebp
41543fd1: 89 e5                            mov    ebp,esp
41543fd3: 53                               push   ebx
41543fd4: 57                               push   edi
41543fd5: 56                               push   esi
41543fd6: 83 ec 28                         sub    esp,0x28
41543fd9: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
41543fdc: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41543fdf: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41543fe6: 8d 45 e8                         lea    eax,[ebp-0x18]
41543fe9: c7 45 ec 80 52 55 41             mov    DWORD PTR [ebp-0x14],0x41555280
41543ff0: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41543ff7: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41543ffa: 64 a3 00 00 00 00                mov    fs:0x0,eax
41544000: 0f 57 c0                         xorps  xmm0,xmm0
41544003: 0f 11 03                         movups XMMWORD PTR [ebx],xmm0
41544006: c7 43 10 00 00 00 00             mov    DWORD PTR [ebx+0x10],0x0
4154400d: c7 43 14 0f 00 00 00             mov    DWORD PTR [ebx+0x14],0xf
41544014: 8b 79 20                         mov    edi,DWORD PTR [ecx+0x20]
41544017: 8b 41 24                         mov    eax,DWORD PTR [ecx+0x24]
4154401a: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
4154401d: 39 c7                            cmp    edi,eax
4154401f: 75 3f                            jne    0x41544060
41544021: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41544024: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154402a: 89 d8                            mov    eax,ebx
4154402c: 83 c4 28                         add    esp,0x28
4154402f: 5e                               pop    esi
41544030: 5f                               pop    edi
41544031: 5b                               pop    ebx
41544032: 5d                               pop    ebp
41544033: c2 04 00                         ret    0x4
41544036: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
41544040: 01 f9                            add    ecx,edi
41544042: 50                               push   eax
41544043: 8d 45 d0                         lea    eax,[ebp-0x30]
41544046: 50                               push   eax
41544047: 51                               push   ecx
41544048: e8 53 89 ac 00                   call   0x4200c9a0
4154404d: 83 c4 0c                         add    esp,0xc
41544050: c6 04 37 00                      mov    BYTE PTR [edi+esi*1],0x0
41544054: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41544057: 47                               inc    edi
41544058: 3b 7d cc                         cmp    edi,DWORD PTR [ebp-0x34]
4154405b: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
4154405e: 74 c1                            je     0x41544021
41544060: 0f b6 07                         movzx  eax,BYTE PTR [edi]
41544063: 83 f8 1f                         cmp    eax,0x1f
41544066: 77 78                            ja     0x415440e0
41544068: 89 7d e0                         mov    DWORD PTR [ebp-0x20],edi
4154406b: c7 45 d4 00 00 00 00             mov    DWORD PTR [ebp-0x2c],0x0
41544072: c7 45 d0 00 00 00 00             mov    DWORD PTR [ebp-0x30],0x0
41544079: c6 45 d8 00                      mov    BYTE PTR [ebp-0x28],0x0
4154407d: 50                               push   eax
4154407e: 68 24 ab 17 42                   push   0x4217ab24
41544083: 6a 09                            push   0x9
41544085: 8d 7d d0                         lea    edi,[ebp-0x30]
41544088: 57                               push   edi
41544089: e8 22 63 d6 ff                   call   0x412aa3b0
4154408e: 83 c4 10                         add    esp,0x10
41544091: 57                               push   edi
41544092: e8 19 fb ae 00                   call   0x42033bb0
41544097: 83 c4 04                         add    esp,0x4
4154409a: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
4154409d: 8b 53 14                         mov    edx,DWORD PTR [ebx+0x14]
415440a0: 89 d6                            mov    esi,edx
415440a2: 29 ce                            sub    esi,ecx
415440a4: 39 c6                            cmp    esi,eax
415440a6: 73 68                            jae    0x41544110
415440a8: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
415440af: 83 ec 10                         sub    esp,0x10
415440b2: 0f b6 4d dc                      movzx  ecx,BYTE PTR [ebp-0x24]
415440b6: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
415440ba: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
415440be: 89 7c 24 08                      mov    DWORD PTR [esp+0x8],edi
415440c2: 89 04 24                         mov    DWORD PTR [esp],eax
415440c5: 89 d9                            mov    ecx,ebx
415440c7: e8 34 14 d7 ff                   call   0x412b5500
415440cc: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
415440cf: eb 86                            jmp    0x41544057
415440d1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415440e0: 8b 4b 10                         mov    ecx,DWORD PTR [ebx+0x10]
415440e3: 8b 53 14                         mov    edx,DWORD PTR [ebx+0x14]
415440e6: 39 d1                            cmp    ecx,edx
415440e8: 73 46                            jae    0x41544130
415440ea: 8d 71 01                         lea    esi,[ecx+0x1]
415440ed: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
415440f0: 89 de                            mov    esi,ebx
415440f2: 83 fa 10                         cmp    edx,0x10
415440f5: 72 02                            jb     0x415440f9
415440f7: 8b 33                            mov    esi,DWORD PTR [ebx]
415440f9: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
415440fc: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
41544101: e9 51 ff ff ff                   jmp    0x41544057
41544106: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
41544110: 89 c6                            mov    esi,eax
41544112: 01 ce                            add    esi,ecx
41544114: 89 73 10                         mov    DWORD PTR [ebx+0x10],esi
41544117: 89 df                            mov    edi,ebx
41544119: 83 fa 10                         cmp    edx,0x10
4154411c: 0f 82 1e ff ff ff                jb     0x41544040
41544122: 8b 3b                            mov    edi,DWORD PTR [ebx]
41544124: e9 17 ff ff ff                   jmp    0x41544040
41544129: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
41544130: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41544137: 83 ec 0c                         sub    esp,0xc
4154413a: 0f b6 4d d0                      movzx  ecx,BYTE PTR [ebp-0x30]
4154413e: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
41544142: 0f be c0                         movsx  eax,al
41544145: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
41544149: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
41544150: 89 d9                            mov    ecx,ebx
41544152: 89 7d e0                         mov    DWORD PTR [ebp-0x20],edi
41544155: e8 16 e4 dc ff                   call   0x41312570
4154415a: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
4154415d: e9 f5 fe ff ff                   jmp    0x41544057
41544162: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41544170: 55                               push   ebp
41544171: 83 ec 10                         sub    esp,0x10
41544174: 83 c5 0c                         add    ebp,0xc
41544177: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4154417a: e8 71 a4 d8 ff                   call   0x412ce5f0
4154417f: 83 c4 10                         add    esp,0x10
41544182: 5d                               pop    ebp
41544183: c3                               ret
```

## readEmbeddedString · 0x415454d0

```asm
415454d0: 55                               push   ebp
415454d1: 89 e5                            mov    ebp,esp
415454d3: 53                               push   ebx
415454d4: 57                               push   edi
415454d5: 56                               push   esi
415454d6: 83 ec 44                         sub    esp,0x44
415454d9: 89 ca                            mov    edx,ecx
415454db: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415454de: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415454e5: 8d 45 e8                         lea    eax,[ebp-0x18]
415454e8: c7 45 ec e0 53 55 41             mov    DWORD PTR [ebp-0x14],0x415553e0
415454ef: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
415454f6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
415454f9: 64 a3 00 00 00 00                mov    fs:0x0,eax
415454ff: 8d 42 2c                         lea    eax,[edx+0x2c]
41545502: 83 7a 40 10                      cmp    DWORD PTR [edx+0x40],0x10
41545506: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
41545509: 72 03                            jb     0x4154550e
4154550b: 8b 42 2c                         mov    eax,DWORD PTR [edx+0x2c]
4154550e: c7 42 3c 00 00 00 00             mov    DWORD PTR [edx+0x3c],0x0
41545515: c6 00 00                         mov    BYTE PTR [eax],0x0
41545518: 8b 42 20                         mov    eax,DWORD PTR [edx+0x20]
4154551b: 3b 42 24                         cmp    eax,DWORD PTR [edx+0x24]
4154551e: 74 03                            je     0x41545523
41545520: 89 42 24                         mov    DWORD PTR [edx+0x24],eax
41545523: 8d 4a 20                         lea    ecx,[edx+0x20]
41545526: 0f b6 5a 0c                      movzx  ebx,BYTE PTR [edx+0xc]
4154552a: 88 5d c4                         mov    BYTE PTR [ebp-0x3c],bl
4154552d: 8d 7d c4                         lea    edi,[ebp-0x3c]
41545530: 3b 42 28                         cmp    eax,DWORD PTR [edx+0x28]
41545533: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
41545536: 89 4d bc                         mov    DWORD PTR [ebp-0x44],ecx
41545539: 74 07                            je     0x41545542
4154553b: 88 18                            mov    BYTE PTR [eax],bl
4154553d: ff 42 24                         inc    DWORD PTR [edx+0x24]
41545540: eb 1c                            jmp    0x4154555e
41545542: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41545549: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4154554d: 89 04 24                         mov    DWORD PTR [esp],eax
41545550: e8 2b bc d5 ff                   call   0x412a1180
41545555: 83 ec 08                         sub    esp,0x8
41545558: 8d 7d c4                         lea    edi,[ebp-0x3c]
4154555b: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4154555e: 8d 5d cc                         lea    ebx,[ebp-0x34]
41545561: eb 3a                            jmp    0x4154559d
41545563: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41545570: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545577: 0f b6 4d c4                      movzx  ecx,BYTE PTR [ebp-0x3c]
4154557b: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154557f: 0f be c0                         movsx  eax,al
41545582: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
41545586: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154558d: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
41545590: e8 db cf dc ff                   call   0x41312570
41545595: 83 ec 0c                         sub    esp,0xc
41545598: 89 fa                            mov    edx,edi
4154559a: 8d 7d c4                         lea    edi,[ebp-0x3c]
4154559d: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
415455a2: 66 0f fa 05 80 d0 06 42          psubd  xmm0,XMMWORD PTR ds:0x4206d080
415455aa: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
415455af: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
415455b3: 74 0b                            je     0x415455c0
415455b5: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
415455b9: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
415455bc: eb 16                            jmp    0x415455d4
415455be: 66 90                            xchg   ax,ax
415455c0: 8b 0a                            mov    ecx,DWORD PTR [edx]
415455c2: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
415455c5: 0f 84 02 05 00 00                je     0x41545acd
415455cb: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
415455ce: 41                               inc    ecx
415455cf: 89 0a                            mov    DWORD PTR [edx],ecx
415455d1: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
415455d4: be a3 91 17 42                   mov    esi,0x421791a3
415455d9: 83 f8 ff                         cmp    eax,0xffffffff
415455dc: 0f 84 c6 06 00 00                je     0x41545ca8
415455e2: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
415455e5: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
415455e8: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
415455eb: 74 13                            je     0x41545600
415455ed: 88 01                            mov    BYTE PTR [ecx],al
415455ef: ff 42 24                         inc    DWORD PTR [edx+0x24]
415455f2: eb 28                            jmp    0x4154561c
415455f4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41545600: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545607: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4154560b: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154560e: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
41545611: e8 6a bb d5 ff                   call   0x412a1180
41545616: 83 ec 08                         sub    esp,0x8
41545619: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4154561c: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4154561f: 83 f8 0a                         cmp    eax,0xa
41545622: 0f 84 71 06 00 00                je     0x41545c99
41545628: 8d 48 01                         lea    ecx,[eax+0x1]
4154562b: 81 f9 f5 00 00 00                cmp    ecx,0xf5
41545631: 0f 87 c7 07 00 00                ja     0x41545dfe
41545637: ff 24 8d 70 5e 54 41             jmp    DWORD PTR [ecx*4+0x41545e70]
4154563e: 8b 4a 3c                         mov    ecx,DWORD PTR [edx+0x3c]
41545641: 89 d7                            mov    edi,edx
41545643: 8b 52 40                         mov    edx,DWORD PTR [edx+0x40]
41545646: 39 d1                            cmp    ecx,edx
41545648: 0f 83 22 ff ff ff                jae    0x41545570
4154564e: 8d 71 01                         lea    esi,[ecx+0x1]
41545651: 89 77 3c                         mov    DWORD PTR [edi+0x3c],esi
41545654: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41545657: 83 fa 10                         cmp    edx,0x10
4154565a: 89 fa                            mov    edx,edi
4154565c: 72 03                            jb     0x41545661
4154565e: 8b 72 2c                         mov    esi,DWORD PTR [edx+0x2c]
41545661: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
41545664: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
41545669: 8d 7d c4                         lea    edi,[ebp-0x3c]
4154566c: e9 2c ff ff ff                   jmp    0x4154559d
41545671: c7 45 c4 80 00 00 00             mov    DWORD PTR [ebp-0x3c],0x80
41545678: c7 45 c8 bf 00 00 00             mov    DWORD PTR [ebp-0x38],0xbf
4154567f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545686: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
4154568a: eb 6f                            jmp    0x415456fb
4154568c: 66 0f 6f 05 80 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e580
41545694: f3 0f 7f 45 c4                   movdqu XMMWORD PTR [ebp-0x3c],xmm0
41545699: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415456a0: 8d 45 d4                         lea    eax,[ebp-0x2c]
415456a3: eb 52                            jmp    0x415456f7
415456a5: f2 0f 10 05 a4 e4 09 42          movsd  xmm0,QWORD PTR ds:0x4209e4a4
415456ad: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
415456b2: f3 0f 6f 05 94 e4 09 42          movdqu xmm0,XMMWORD PTR ds:0x4209e494
415456ba: eb 2c                            jmp    0x415456e8
415456bc: f2 0f 10 05 d8 e1 09 42          movsd  xmm0,QWORD PTR ds:0x4209e1d8
415456c4: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
415456c9: f3 0f 6f 05 c8 e1 09 42          movdqu xmm0,XMMWORD PTR ds:0x4209e1c8
415456d1: eb 15                            jmp    0x415456e8
415456d3: f2 0f 10 05 48 e3 09 42          movsd  xmm0,QWORD PTR ds:0x4209e348
415456db: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
415456e0: f3 0f 6f 05 38 e3 09 42          movdqu xmm0,XMMWORD PTR ds:0x4209e338
415456e8: f3 0f 7f 45 c4                   movdqu XMMWORD PTR [ebp-0x3c],xmm0
415456ed: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415456f4: 8d 45 dc                         lea    eax,[ebp-0x24]
415456f7: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
415456fb: 89 3c 24                         mov    DWORD PTR [esp],edi
415456fe: 89 d1                            mov    ecx,edx
41545700: e8 bb 5b 00 00                   call   0x4154b2c0
41545705: 83 ec 08                         sub    esp,0x8
41545708: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4154570b: 84 c0                            test   al,al
4154570d: 0f 85 8a fe ff ff                jne    0x4154559d
41545713: e9 93 05 00 00                   jmp    0x41545cab
41545718: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
4154571d: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41545721: 66 0f fa c1                      psubd  xmm0,xmm1
41545725: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
4154572a: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
4154572e: 74 22                            je     0x41545752
41545730: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
41545734: b0 5c                            mov    al,0x5c
41545736: eb 2e                            jmp    0x41545766
41545738: 66 0f 6f 05 70 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e570
41545740: e9 4f ff ff ff                   jmp    0x41545694
41545745: 66 0f 6f 05 90 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e590
4154574d: e9 42 ff ff ff                   jmp    0x41545694
41545752: 8b 0a                            mov    ecx,DWORD PTR [edx]
41545754: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
41545757: 0f 84 c3 06 00 00                je     0x41545e20
4154575d: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41545760: 41                               inc    ecx
41545761: 89 0a                            mov    DWORD PTR [edx],ecx
41545763: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
41545766: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
41545769: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
4154576c: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
4154576f: 74 07                            je     0x41545778
41545771: 88 01                            mov    BYTE PTR [ecx],al
41545773: ff 42 24                         inc    DWORD PTR [edx+0x24]
41545776: eb 1c                            jmp    0x41545794
41545778: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154577f: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
41545783: 89 0c 24                         mov    DWORD PTR [esp],ecx
41545786: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
41545789: e8 f2 b9 d5 ff                   call   0x412a1180
4154578e: 83 ec 08                         sub    esp,0x8
41545791: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545794: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
41545797: be 47 8d 17 42                   mov    esi,0x42178d47
4154579c: 8d 48 de                         lea    ecx,[eax-0x22]
4154579f: 83 f9 53                         cmp    ecx,0x53
415457a2: 0f 87 60 06 00 00                ja     0x41545e08
415457a8: ff 24 8d 48 62 54 41             jmp    DWORD PTR [ecx*4+0x41546248]
415457af: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
415457b2: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
415457b5: 39 c8                            cmp    eax,ecx
415457b7: 89 d6                            mov    esi,edx
415457b9: 0f 83 14 02 00 00                jae    0x415459d3
415457bf: 8d 50 01                         lea    edx,[eax+0x1]
415457c2: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
415457c5: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
415457c8: 83 f9 10                         cmp    ecx,0x10
415457cb: 72 06                            jb     0x415457d3
415457cd: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
415457d0: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
415457d3: 66 c7 04 02 22 00                mov    WORD PTR [edx+eax*1],0x22
415457d9: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
415457dc: e9 bc fd ff ff                   jmp    0x4154559d
415457e1: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
415457e4: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
415457e7: 39 c8                            cmp    eax,ecx
415457e9: 89 d6                            mov    esi,edx
415457eb: 0f 83 aa 01 00 00                jae    0x4154599b
415457f1: 8d 50 01                         lea    edx,[eax+0x1]
415457f4: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
415457f7: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
415457fa: 83 f9 10                         cmp    ecx,0x10
415457fd: 72 06                            jb     0x41545805
415457ff: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545802: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
41545805: 66 c7 04 02 2f 00                mov    WORD PTR [edx+eax*1],0x2f
4154580b: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4154580e: e9 8a fd ff ff                   jmp    0x4154559d
41545813: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
41545816: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
41545819: 39 c8                            cmp    eax,ecx
4154581b: 89 d6                            mov    esi,edx
4154581d: 0f 83 94 01 00 00                jae    0x415459b7
41545823: 8d 50 01                         lea    edx,[eax+0x1]
41545826: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
41545829: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4154582c: 83 f9 10                         cmp    ecx,0x10
4154582f: 72 06                            jb     0x41545837
41545831: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545834: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
41545837: 66 c7 04 02 09 00                mov    WORD PTR [edx+eax*1],0x9
4154583d: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545840: e9 58 fd ff ff                   jmp    0x4154559d
41545845: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
41545848: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4154584b: 39 c8                            cmp    eax,ecx
4154584d: 89 d6                            mov    esi,edx
4154584f: 0f 83 97 01 00 00                jae    0x415459ec
41545855: 8d 50 01                         lea    edx,[eax+0x1]
41545858: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4154585b: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4154585e: 83 f9 10                         cmp    ecx,0x10
41545861: 72 06                            jb     0x41545869
41545863: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545866: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
41545869: 66 c7 04 02 5c 00                mov    WORD PTR [edx+eax*1],0x5c
4154586f: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545872: e9 26 fd ff ff                   jmp    0x4154559d
41545877: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4154587a: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4154587d: 39 c8                            cmp    eax,ecx
4154587f: 89 d6                            mov    esi,edx
41545881: 0f 83 7e 01 00 00                jae    0x41545a05
41545887: 8d 50 01                         lea    edx,[eax+0x1]
4154588a: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4154588d: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
41545890: 83 f9 10                         cmp    ecx,0x10
41545893: 72 06                            jb     0x4154589b
41545895: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545898: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4154589b: 66 c7 04 02 0c 00                mov    WORD PTR [edx+eax*1],0xc
415458a1: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
415458a4: e9 f4 fc ff ff                   jmp    0x4154559d
415458a9: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
415458ac: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
415458af: 39 c8                            cmp    eax,ecx
415458b1: 89 d6                            mov    esi,edx
415458b3: 0f 83 65 01 00 00                jae    0x41545a1e
415458b9: 8d 50 01                         lea    edx,[eax+0x1]
415458bc: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
415458bf: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
415458c2: 83 f9 10                         cmp    ecx,0x10
415458c5: 72 06                            jb     0x415458cd
415458c7: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
415458ca: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
415458cd: 66 c7 04 02 08 00                mov    WORD PTR [edx+eax*1],0x8
415458d3: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
415458d6: e9 c2 fc ff ff                   jmp    0x4154559d
415458db: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
415458de: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
415458e1: 39 c8                            cmp    eax,ecx
415458e3: 89 d6                            mov    esi,edx
415458e5: 0f 83 4c 01 00 00                jae    0x41545a37
415458eb: 8d 50 01                         lea    edx,[eax+0x1]
415458ee: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
415458f1: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
415458f4: 83 f9 10                         cmp    ecx,0x10
415458f7: 72 06                            jb     0x415458ff
415458f9: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
415458fc: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
415458ff: 66 c7 04 02 0a 00                mov    WORD PTR [edx+eax*1],0xa
41545905: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545908: e9 90 fc ff ff                   jmp    0x4154559d
4154590d: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
41545910: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
41545913: 39 c8                            cmp    eax,ecx
41545915: 89 d6                            mov    esi,edx
41545917: 0f 83 33 01 00 00                jae    0x41545a50
4154591d: 8d 50 01                         lea    edx,[eax+0x1]
41545920: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
41545923: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
41545926: 83 f9 10                         cmp    ecx,0x10
41545929: 72 06                            jb     0x41545931
4154592b: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4154592e: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
41545931: 66 c7 04 02 0d 00                mov    WORD PTR [edx+eax*1],0xd
41545937: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4154593a: e9 5e fc ff ff                   jmp    0x4154559d
4154593f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545946: 89 d1                            mov    ecx,edx
41545948: e8 f3 be 00 00                   call   0x41551840
4154594d: be f9 7c 17 42                   mov    esi,0x42177cf9
41545952: 83 f8 ff                         cmp    eax,0xffffffff
41545955: 0f 84 d6 04 00 00                je     0x41545e31
4154595b: 89 c1                            mov    ecx,eax
4154595d: 25 00 fc ff ff                   and    eax,0xfffffc00
41545962: 3d 00 d8 00 00                   cmp    eax,0xd800
41545967: 0f 85 13 01 00 00                jne    0x41545a80
4154596d: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545970: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
41545975: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41545979: 66 0f fa c1                      psubd  xmm0,xmm1
4154597d: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
41545982: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
41545986: 89 4d c0                         mov    DWORD PTR [ebp-0x40],ecx
41545989: 0f 84 6a 01 00 00                je     0x41545af9
4154598f: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
41545993: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
41545996: e9 72 01 00 00                   jmp    0x41545b0d
4154599b: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415459a2: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
415459a6: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
415459aa: c7 44 24 08 2f 00 00 00          mov    DWORD PTR [esp+0x8],0x2f
415459b2: e9 b0 00 00 00                   jmp    0x41545a67
415459b7: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415459be: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
415459c2: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
415459c6: c7 44 24 08 09 00 00 00          mov    DWORD PTR [esp+0x8],0x9
415459ce: e9 94 00 00 00                   jmp    0x41545a67
415459d3: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415459da: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
415459de: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
415459e2: c7 44 24 08 22 00 00 00          mov    DWORD PTR [esp+0x8],0x22
415459ea: eb 7b                            jmp    0x41545a67
415459ec: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415459f3: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
415459f7: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
415459fb: c7 44 24 08 5c 00 00 00          mov    DWORD PTR [esp+0x8],0x5c
41545a03: eb 62                            jmp    0x41545a67
41545a05: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545a0c: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
41545a10: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41545a14: c7 44 24 08 0c 00 00 00          mov    DWORD PTR [esp+0x8],0xc
41545a1c: eb 49                            jmp    0x41545a67
41545a1e: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545a25: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
41545a29: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41545a2d: c7 44 24 08 08 00 00 00          mov    DWORD PTR [esp+0x8],0x8
41545a35: eb 30                            jmp    0x41545a67
41545a37: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545a3e: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
41545a42: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41545a46: c7 44 24 08 0a 00 00 00          mov    DWORD PTR [esp+0x8],0xa
41545a4e: eb 17                            jmp    0x41545a67
41545a50: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41545a57: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
41545a5b: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41545a5f: c7 44 24 08 0d 00 00 00          mov    DWORD PTR [esp+0x8],0xd
41545a67: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
41545a6e: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
41545a71: e8 fa ca dc ff                   call   0x41312570
41545a76: 83 ec 0c                         sub    esp,0xc
41545a79: 89 f2                            mov    edx,esi
41545a7b: e9 1d fb ff ff                   jmp    0x4154559d
41545a80: 3d 00 dc 00 00                   cmp    eax,0xdc00
41545a85: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545a88: 0f 84 ab 03 00 00                je     0x41545e39
41545a8e: 83 f9 7f                         cmp    ecx,0x7f
41545a91: 7f 44                            jg     0x41545ad7
41545a93: 89 4d c0                         mov    DWORD PTR [ebp-0x40],ecx
41545a96: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
41545a99: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
41545a9c: 39 c8                            cmp    eax,ecx
41545a9e: 89 d6                            mov    esi,edx
41545aa0: 0f 83 c3 00 00 00                jae    0x41545b69
41545aa6: 8d 50 01                         lea    edx,[eax+0x1]
41545aa9: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
41545aac: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
41545aaf: 83 f9 10                         cmp    ecx,0x10
41545ab2: 72 06                            jb     0x41545aba
41545ab4: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545ab7: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
41545aba: 8b 4d c0                         mov    ecx,DWORD PTR [ebp-0x40]
41545abd: 88 0c 02                         mov    BYTE PTR [edx+eax*1],cl
41545ac0: c6 44 02 01 00                   mov    BYTE PTR [edx+eax*1+0x1],0x0
41545ac5: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545ac8: e9 d0 fa ff ff                   jmp    0x4154559d
41545acd: b8 ff ff ff ff                   mov    eax,0xffffffff
41545ad2: e9 fa fa ff ff                   jmp    0x415455d1
41545ad7: 81 f9 ff 07 00 00                cmp    ecx,0x7ff
41545add: 0f 87 9b 00 00 00                ja     0x41545b7e
41545ae3: 89 c8                            mov    eax,ecx
41545ae5: c1 e8 06                         shr    eax,0x6
41545ae8: 0d c0 00 00 00                   or     eax,0xc0
41545aed: 89 04 24                         mov    DWORD PTR [esp],eax
41545af0: 89 ce                            mov    esi,ecx
41545af2: 89 d1                            mov    ecx,edx
41545af4: e9 6f 01 00 00                   jmp    0x41545c68
41545af9: 8b 0a                            mov    ecx,DWORD PTR [edx]
41545afb: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
41545afe: 0f 84 8b 01 00 00                je     0x41545c8f
41545b04: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41545b07: 41                               inc    ecx
41545b08: 89 0a                            mov    DWORD PTR [edx],ecx
41545b0a: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
41545b0d: 83 f8 ff                         cmp    eax,0xffffffff
41545b10: 0f 84 34 03 00 00                je     0x41545e4a
41545b16: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
41545b19: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
41545b1c: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
41545b1f: 74 07                            je     0x41545b28
41545b21: 88 01                            mov    BYTE PTR [ecx],al
41545b23: ff 42 24                         inc    DWORD PTR [edx+0x24]
41545b26: eb 15                            jmp    0x41545b3d
41545b28: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
41545b2c: 89 0c 24                         mov    DWORD PTR [esp],ecx
41545b2f: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
41545b32: e8 49 b6 d5 ff                   call   0x412a1180
41545b37: 83 ec 08                         sub    esp,0x8
41545b3a: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545b3d: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
41545b40: 83 f8 5c                         cmp    eax,0x5c
41545b43: 0f 85 79 01 00 00                jne    0x41545cc2
41545b49: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
41545b4e: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41545b52: 66 0f fa c1                      psubd  xmm0,xmm1
41545b56: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
41545b5b: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
41545b5f: 74 3f                            je     0x41545ba0
41545b61: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
41545b65: b0 5c                            mov    al,0x5c
41545b67: eb 4b                            jmp    0x41545bb4
41545b69: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
41545b6d: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41545b71: 0f be 45 c0                      movsx  eax,BYTE PTR [ebp-0x40]
41545b75: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
41545b79: e9 e9 fe ff ff                   jmp    0x41545a67
41545b7e: 81 f9 ff ff 00 00                cmp    ecx,0xffff
41545b84: 0f 87 97 00 00 00                ja     0x41545c21
41545b8a: 89 c8                            mov    eax,ecx
41545b8c: c1 e8 0c                         shr    eax,0xc
41545b8f: 0d e0 00 00 00                   or     eax,0xe0
41545b94: 89 04 24                         mov    DWORD PTR [esp],eax
41545b97: 89 ce                            mov    esi,ecx
41545b99: 89 d1                            mov    ecx,edx
41545b9b: e9 ad 00 00 00                   jmp    0x41545c4d
41545ba0: 8b 0a                            mov    ecx,DWORD PTR [edx]
41545ba2: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
41545ba5: 0f 84 98 02 00 00                je     0x41545e43
41545bab: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41545bae: 41                               inc    ecx
41545baf: 89 0a                            mov    DWORD PTR [edx],ecx
41545bb1: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
41545bb4: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
41545bb7: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
41545bba: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
41545bbd: 74 07                            je     0x41545bc6
41545bbf: 88 01                            mov    BYTE PTR [ecx],al
41545bc1: ff 42 24                         inc    DWORD PTR [edx+0x24]
41545bc4: eb 15                            jmp    0x41545bdb
41545bc6: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
41545bca: 89 0c 24                         mov    DWORD PTR [esp],ecx
41545bcd: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
41545bd0: e8 ab b5 d5 ff                   call   0x412a1180
41545bd5: 83 ec 08                         sub    esp,0x8
41545bd8: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545bdb: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
41545bde: 83 f8 75                         cmp    eax,0x75
41545be1: 0f 85 db 00 00 00                jne    0x41545cc2
41545be7: 89 d1                            mov    ecx,edx
41545be9: e8 52 bc 00 00                   call   0x41551840
41545bee: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545bf1: 83 f8 ff                         cmp    eax,0xffffffff
41545bf4: 0f 84 ae 00 00 00                je     0x41545ca8
41545bfa: 89 c1                            mov    ecx,eax
41545bfc: 81 e1 00 fc ff ff                and    ecx,0xfffffc00
41545c02: be 57 a7 17 42                   mov    esi,0x4217a757
41545c07: 81 f9 00 dc 00 00                cmp    ecx,0xdc00
41545c0d: 0f 85 95 00 00 00                jne    0x41545ca8
41545c13: 8b 4d c0                         mov    ecx,DWORD PTR [ebp-0x40]
41545c16: c1 e1 0a                         shl    ecx,0xa
41545c19: 01 c1                            add    ecx,eax
41545c1b: 81 c1 00 24 a0 fc                add    ecx,0xfca02400
41545c21: 89 c8                            mov    eax,ecx
41545c23: c1 e8 12                         shr    eax,0x12
41545c26: 0d f0 00 00 00                   or     eax,0xf0
41545c2b: 89 04 24                         mov    DWORD PTR [esp],eax
41545c2e: 89 ce                            mov    esi,ecx
41545c30: 89 d1                            mov    ecx,edx
41545c32: e8 49 22 00 00                   call   0x41547e80
41545c37: 83 ec 04                         sub    esp,0x4
41545c3a: 89 f0                            mov    eax,esi
41545c3c: c1 e8 0c                         shr    eax,0xc
41545c3f: 83 e0 3f                         and    eax,0x3f
41545c42: 0d 80 00 00 00                   or     eax,0x80
41545c47: 89 04 24                         mov    DWORD PTR [esp],eax
41545c4a: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545c4d: e8 2e 22 00 00                   call   0x41547e80
41545c52: 83 ec 04                         sub    esp,0x4
41545c55: 89 f0                            mov    eax,esi
41545c57: c1 e8 06                         shr    eax,0x6
41545c5a: 83 e0 3f                         and    eax,0x3f
41545c5d: 0d 80 00 00 00                   or     eax,0x80
41545c62: 89 04 24                         mov    DWORD PTR [esp],eax
41545c65: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545c68: e8 13 22 00 00                   call   0x41547e80
41545c6d: 83 ec 04                         sub    esp,0x4
41545c70: 83 e6 3f                         and    esi,0x3f
41545c73: 81 ce 80 00 00 00                or     esi,0x80
41545c79: 89 34 24                         mov    DWORD PTR [esp],esi
41545c7c: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
41545c7f: e8 fc 21 00 00                   call   0x41547e80
41545c84: 83 ec 04                         sub    esp,0x4
41545c87: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545c8a: e9 0e f9 ff ff                   jmp    0x4154559d
41545c8f: b8 ff ff ff ff                   mov    eax,0xffffffff
41545c94: e9 71 fe ff ff                   jmp    0x41545b0a
41545c99: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
41545c9c: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
41545ca3: be 02 8b 17 42                   mov    esi,0x42178b02
41545ca8: 89 72 44                         mov    DWORD PTR [edx+0x44],esi
41545cab: b8 0e 00 00 00                   mov    eax,0xe
41545cb0: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
41545cb3: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
41545cba: 83 c4 44                         add    esp,0x44
41545cbd: 5e                               pop    esi
41545cbe: 5f                               pop    edi
41545cbf: 5b                               pop    ebx
41545cc0: 5d                               pop    ebp
41545cc1: c3                               ret
41545cc2: 83 f8 0a                         cmp    eax,0xa
41545cc5: 0f 85 7f 01 00 00                jne    0x41545e4a
41545ccb: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
41545cce: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
41545cd5: be 57 a7 17 42                   mov    esi,0x4217a757
41545cda: eb cc                            jmp    0x41545ca8
41545cdc: b8 04 00 00 00                   mov    eax,0x4
41545ce1: eb cd                            jmp    0x41545cb0
41545ce3: be 02 90 17 42                   mov    esi,0x42179002
41545ce8: eb be                            jmp    0x41545ca8
41545cea: be 3c ac 17 42                   mov    esi,0x4217ac3c
41545cef: eb b7                            jmp    0x41545ca8
41545cf1: be f9 af 17 42                   mov    esi,0x4217aff9
41545cf6: eb b0                            jmp    0x41545ca8
41545cf8: be a9 ad 17 42                   mov    esi,0x4217ada9
41545cfd: eb a9                            jmp    0x41545ca8
41545cff: be 85 ac 17 42                   mov    esi,0x4217ac85
41545d04: eb a2                            jmp    0x41545ca8
41545d06: be 84 ae 17 42                   mov    esi,0x4217ae84
41545d0b: eb 9b                            jmp    0x41545ca8
41545d0d: be 19 a9 17 42                   mov    esi,0x4217a919
41545d12: eb 94                            jmp    0x41545ca8
41545d14: be d8 7b 17 42                   mov    esi,0x42177bd8
41545d19: eb 8d                            jmp    0x41545ca8
41545d1b: be b5 a9 17 42                   mov    esi,0x4217a9b5
41545d20: eb 86                            jmp    0x41545ca8
41545d22: be 36 a5 17 42                   mov    esi,0x4217a536
41545d27: e9 7c ff ff ff                   jmp    0x41545ca8
41545d2c: be f2 ad 17 42                   mov    esi,0x4217adf2
41545d31: e9 72 ff ff ff                   jmp    0x41545ca8
41545d36: be 60 ad 17 42                   mov    esi,0x4217ad60
41545d3b: e9 68 ff ff ff                   jmp    0x41545ca8
41545d40: be e9 b0 17 42                   mov    esi,0x4217b0e9
41545d45: e9 5e ff ff ff                   jmp    0x41545ca8
41545d4a: be 8e aa 17 42                   mov    esi,0x4217aa8e
41545d4f: e9 54 ff ff ff                   jmp    0x41545ca8
41545d54: be 17 ad 17 42                   mov    esi,0x4217ad17
41545d59: e9 4a ff ff ff                   jmp    0x41545ca8
41545d5e: be 2f af 17 42                   mov    esi,0x4217af2f
41545d63: e9 40 ff ff ff                   jmp    0x41545ca8
41545d68: be 0d 86 17 42                   mov    esi,0x4217860d
41545d6d: e9 36 ff ff ff                   jmp    0x41545ca8
41545d72: be e6 ae 17 42                   mov    esi,0x4217aee6
41545d77: e9 2c ff ff ff                   jmp    0x41545ca8
41545d7c: be a0 b0 17 42                   mov    esi,0x4217b0a0
41545d81: e9 22 ff ff ff                   jmp    0x41545ca8
41545d86: be 69 a9 17 42                   mov    esi,0x4217a969
41545d8b: e9 18 ff ff ff                   jmp    0x41545ca8
41545d90: be 32 b1 17 42                   mov    esi,0x4217b132
41545d95: e9 0e ff ff ff                   jmp    0x41545ca8
41545d9a: be 40 a8 17 42                   mov    esi,0x4217a840
41545d9f: e9 04 ff ff ff                   jmp    0x41545ca8
41545da4: be b0 af 17 42                   mov    esi,0x4217afb0
41545da9: e9 fa fe ff ff                   jmp    0x41545ca8
41545dae: be fd a9 17 42                   mov    esi,0x4217a9fd
41545db3: e9 f0 fe ff ff                   jmp    0x41545ca8
41545db8: be d1 a8 17 42                   mov    esi,0x4217a8d1
41545dbd: e9 e6 fe ff ff                   jmp    0x41545ca8
41545dc2: be 7b b1 17 42                   mov    esi,0x4217b17b
41545dc7: e9 dc fe ff ff                   jmp    0x41545ca8
41545dcc: be ce ac 17 42                   mov    esi,0x4217acce
41545dd1: e9 d2 fe ff ff                   jmp    0x41545ca8
41545dd6: be 46 aa 17 42                   mov    esi,0x4217aa46
41545ddb: e9 c8 fe ff ff                   jmp    0x41545ca8
41545de0: be f4 ab 17 42                   mov    esi,0x4217abf4
41545de5: e9 be fe ff ff                   jmp    0x41545ca8
41545dea: be f8 a7 17 42                   mov    esi,0x4217a7f8
41545def: e9 b4 fe ff ff                   jmp    0x41545ca8
41545df4: be 3b ae 17 42                   mov    esi,0x4217ae3b
41545df9: e9 aa fe ff ff                   jmp    0x41545ca8
41545dfe: be 7d 91 17 42                   mov    esi,0x4217917d
41545e03: e9 a0 fe ff ff                   jmp    0x41545ca8
41545e08: 83 f8 0a                         cmp    eax,0xa
41545e0b: 0f 85 97 fe ff ff                jne    0x41545ca8
41545e11: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
41545e14: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
41545e1b: e9 88 fe ff ff                   jmp    0x41545ca8
41545e20: c7 42 0c ff ff ff ff             mov    DWORD PTR [edx+0xc],0xffffffff
41545e27: be 47 8d 17 42                   mov    esi,0x42178d47
41545e2c: e9 77 fe ff ff                   jmp    0x41545ca8
41545e31: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
41545e34: e9 6f fe ff ff                   jmp    0x41545ca8
41545e39: be a3 a7 17 42                   mov    esi,0x4217a7a3
41545e3e: e9 65 fe ff ff                   jmp    0x41545ca8
41545e43: c7 42 0c ff ff ff ff             mov    DWORD PTR [edx+0xc],0xffffffff
41545e4a: be 57 a7 17 42                   mov    esi,0x4217a757
41545e4f: e9 54 fe ff ff                   jmp    0x41545ca8
41545e54: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41545e60: 55                               push   ebp
41545e61: 83 ec 0c                         sub    esp,0xc
41545e64: 83 c5 0c                         add    ebp,0xc
41545e67: e8 b9 43 ac 00                   call   0x4200a225

// VA 0x41545e70 · input -> target
//   -1 -> 0x41545ca8
//    0 -> 0x41545dc2
//    1 -> 0x41545d40
//    2 -> 0x41545cf1
//    3 -> 0x41545d5e
//    4 -> 0x41545d06
//    5 -> 0x41545d2c
//    6 -> 0x41545d36
//    7 -> 0x41545dcc
//    8 -> 0x41545d22
//    9 -> 0x41545d14
//   10 -> 0x41545dfe
//   11 -> 0x41545dd6
//   12 -> 0x41545ce3
//   13 -> 0x41545d68
//   14 -> 0x41545d0d
//   15 -> 0x41545d9a
//   16 -> 0x41545d90
//   17 -> 0x41545d7c
//   18 -> 0x41545da4
//   19 -> 0x41545d72
//   20 -> 0x41545df4
//   21 -> 0x41545cf8
//   22 -> 0x41545d54
//   23 -> 0x41545cff
//   24 -> 0x41545cea
//   25 -> 0x41545de0
//   26 -> 0x41545d4a
//   27 -> 0x41545dae
//   28 -> 0x41545d1b
//   29 -> 0x41545d86
//   30 -> 0x41545db8
//   31 -> 0x41545dea
//   32 -> 0x4154563e
//   33 -> 0x4154563e
//   34 -> 0x41545cdc
//   35 -> 0x4154563e
//   36 -> 0x4154563e
//   37 -> 0x4154563e
//   38 -> 0x4154563e
//   39 -> 0x4154563e
//   40 -> 0x4154563e
//   41 -> 0x4154563e
//   42 -> 0x4154563e
//   43 -> 0x4154563e
//   44 -> 0x4154563e
//   45 -> 0x4154563e
//   46 -> 0x4154563e
//   47 -> 0x4154563e
//   48 -> 0x4154563e
//   49 -> 0x4154563e
//   50 -> 0x4154563e
//   51 -> 0x4154563e
//   52 -> 0x4154563e
//   53 -> 0x4154563e
//   54 -> 0x4154563e
//   55 -> 0x4154563e
//   56 -> 0x4154563e
//   57 -> 0x4154563e
//   58 -> 0x4154563e
//   59 -> 0x4154563e
//   60 -> 0x4154563e
//   61 -> 0x4154563e
//   62 -> 0x4154563e
//   63 -> 0x4154563e
//   64 -> 0x4154563e
//   65 -> 0x4154563e
//   66 -> 0x4154563e
//   67 -> 0x4154563e
//   68 -> 0x4154563e
//   69 -> 0x4154563e
//   70 -> 0x4154563e
//   71 -> 0x4154563e
//   72 -> 0x4154563e
//   73 -> 0x4154563e
//   74 -> 0x4154563e
//   75 -> 0x4154563e
//   76 -> 0x4154563e
//   77 -> 0x4154563e
//   78 -> 0x4154563e
//   79 -> 0x4154563e
//   80 -> 0x4154563e
//   81 -> 0x4154563e
//   82 -> 0x4154563e
//   83 -> 0x4154563e
//   84 -> 0x4154563e
//   85 -> 0x4154563e
//   86 -> 0x4154563e
//   87 -> 0x4154563e
//   88 -> 0x4154563e
//   89 -> 0x4154563e
//   90 -> 0x4154563e
//   91 -> 0x4154563e
//   92 -> 0x41545718
//   93 -> 0x4154563e
//   94 -> 0x4154563e
//   95 -> 0x4154563e
//   96 -> 0x4154563e
//   97 -> 0x4154563e
//   98 -> 0x4154563e
//   99 -> 0x4154563e
//  100 -> 0x4154563e
//  101 -> 0x4154563e
//  102 -> 0x4154563e
//  103 -> 0x4154563e
//  104 -> 0x4154563e
//  105 -> 0x4154563e
//  106 -> 0x4154563e
//  107 -> 0x4154563e
//  108 -> 0x4154563e
//  109 -> 0x4154563e
//  110 -> 0x4154563e
//  111 -> 0x4154563e
//  112 -> 0x4154563e
//  113 -> 0x4154563e
//  114 -> 0x4154563e
//  115 -> 0x4154563e
//  116 -> 0x4154563e
//  117 -> 0x4154563e
//  118 -> 0x4154563e
//  119 -> 0x4154563e
//  120 -> 0x4154563e
//  121 -> 0x4154563e
//  122 -> 0x4154563e
//  123 -> 0x4154563e
//  124 -> 0x4154563e
//  125 -> 0x4154563e
//  126 -> 0x4154563e
//  127 -> 0x4154563e
//  128 -> 0x41545dfe
//  129 -> 0x41545dfe
//  130 -> 0x41545dfe
//  131 -> 0x41545dfe
//  132 -> 0x41545dfe
//  133 -> 0x41545dfe
//  134 -> 0x41545dfe
//  135 -> 0x41545dfe
//  136 -> 0x41545dfe
//  137 -> 0x41545dfe
//  138 -> 0x41545dfe
//  139 -> 0x41545dfe
//  140 -> 0x41545dfe
//  141 -> 0x41545dfe
//  142 -> 0x41545dfe
//  143 -> 0x41545dfe
//  144 -> 0x41545dfe
//  145 -> 0x41545dfe
//  146 -> 0x41545dfe
//  147 -> 0x41545dfe
//  148 -> 0x41545dfe
//  149 -> 0x41545dfe
//  150 -> 0x41545dfe
//  151 -> 0x41545dfe
//  152 -> 0x41545dfe
//  153 -> 0x41545dfe
//  154 -> 0x41545dfe
//  155 -> 0x41545dfe
//  156 -> 0x41545dfe
//  157 -> 0x41545dfe
//  158 -> 0x41545dfe
//  159 -> 0x41545dfe
//  160 -> 0x41545dfe
//  161 -> 0x41545dfe
//  162 -> 0x41545dfe
//  163 -> 0x41545dfe
//  164 -> 0x41545dfe
//  165 -> 0x41545dfe
//  166 -> 0x41545dfe
//  167 -> 0x41545dfe
//  168 -> 0x41545dfe
//  169 -> 0x41545dfe
//  170 -> 0x41545dfe
//  171 -> 0x41545dfe
//  172 -> 0x41545dfe
//  173 -> 0x41545dfe
//  174 -> 0x41545dfe
//  175 -> 0x41545dfe
//  176 -> 0x41545dfe
//  177 -> 0x41545dfe
//  178 -> 0x41545dfe
//  179 -> 0x41545dfe
//  180 -> 0x41545dfe
//  181 -> 0x41545dfe
//  182 -> 0x41545dfe
//  183 -> 0x41545dfe
//  184 -> 0x41545dfe
//  185 -> 0x41545dfe
//  186 -> 0x41545dfe
//  187 -> 0x41545dfe
//  188 -> 0x41545dfe
//  189 -> 0x41545dfe
//  190 -> 0x41545dfe
//  191 -> 0x41545dfe
//  192 -> 0x41545dfe
//  193 -> 0x41545dfe
//  194 -> 0x41545671
//  195 -> 0x41545671
//  196 -> 0x41545671
//  197 -> 0x41545671
//  198 -> 0x41545671
//  199 -> 0x41545671
//  200 -> 0x41545671
//  201 -> 0x41545671
//  202 -> 0x41545671
//  203 -> 0x41545671
//  204 -> 0x41545671
//  205 -> 0x41545671
//  206 -> 0x41545671
//  207 -> 0x41545671
//  208 -> 0x41545671
//  209 -> 0x41545671
//  210 -> 0x41545671
//  211 -> 0x41545671
//  212 -> 0x41545671
//  213 -> 0x41545671
//  214 -> 0x41545671
//  215 -> 0x41545671
//  216 -> 0x41545671
//  217 -> 0x41545671
//  218 -> 0x41545671
//  219 -> 0x41545671
//  220 -> 0x41545671
//  221 -> 0x41545671
//  222 -> 0x41545671
//  223 -> 0x41545671
//  224 -> 0x41545745
//  225 -> 0x4154568c
//  226 -> 0x4154568c
//  227 -> 0x4154568c
//  228 -> 0x4154568c
//  229 -> 0x4154568c
//  230 -> 0x4154568c
//  231 -> 0x4154568c
//  232 -> 0x4154568c
//  233 -> 0x4154568c
//  234 -> 0x4154568c
//  235 -> 0x4154568c
//  236 -> 0x4154568c
//  237 -> 0x41545738
//  238 -> 0x4154568c
//  239 -> 0x4154568c
//  240 -> 0x415456bc
//  241 -> 0x415456a5
//  242 -> 0x415456a5
//  243 -> 0x415456a5
//  244 -> 0x415456d3

// VA 0x41546248 · input -> target
//   34 -> 0x415457af
//   35 -> 0x41545ca8
//   36 -> 0x41545ca8
//   37 -> 0x41545ca8
//   38 -> 0x41545ca8
//   39 -> 0x41545ca8
//   40 -> 0x41545ca8
//   41 -> 0x41545ca8
//   42 -> 0x41545ca8
//   43 -> 0x41545ca8
//   44 -> 0x41545ca8
//   45 -> 0x41545ca8
//   46 -> 0x41545ca8
//   47 -> 0x415457e1
//   48 -> 0x41545ca8
//   49 -> 0x41545ca8
//   50 -> 0x41545ca8
//   51 -> 0x41545ca8
//   52 -> 0x41545ca8
//   53 -> 0x41545ca8
//   54 -> 0x41545ca8
//   55 -> 0x41545ca8
//   56 -> 0x41545ca8
//   57 -> 0x41545ca8
//   58 -> 0x41545ca8
//   59 -> 0x41545ca8
//   60 -> 0x41545ca8
//   61 -> 0x41545ca8
//   62 -> 0x41545ca8
//   63 -> 0x41545ca8
//   64 -> 0x41545ca8
//   65 -> 0x41545ca8
//   66 -> 0x41545ca8
//   67 -> 0x41545ca8
//   68 -> 0x41545ca8
//   69 -> 0x41545ca8
//   70 -> 0x41545ca8
//   71 -> 0x41545ca8
//   72 -> 0x41545ca8
//   73 -> 0x41545ca8
//   74 -> 0x41545ca8
//   75 -> 0x41545ca8
//   76 -> 0x41545ca8
//   77 -> 0x41545ca8
//   78 -> 0x41545ca8
//   79 -> 0x41545ca8
//   80 -> 0x41545ca8
//   81 -> 0x41545ca8
//   82 -> 0x41545ca8
//   83 -> 0x41545ca8
//   84 -> 0x41545ca8
//   85 -> 0x41545ca8
//   86 -> 0x41545ca8
//   87 -> 0x41545ca8
//   88 -> 0x41545ca8
//   89 -> 0x41545ca8
//   90 -> 0x41545ca8
//   91 -> 0x41545ca8
//   92 -> 0x41545845
//   93 -> 0x41545ca8
//   94 -> 0x41545ca8
//   95 -> 0x41545ca8
//   96 -> 0x41545ca8
//   97 -> 0x41545ca8
//   98 -> 0x415458a9
//   99 -> 0x41545ca8
//  100 -> 0x41545ca8
//  101 -> 0x41545ca8
//  102 -> 0x41545877
//  103 -> 0x41545ca8
//  104 -> 0x41545ca8
//  105 -> 0x41545ca8
//  106 -> 0x41545ca8
//  107 -> 0x41545ca8
//  108 -> 0x41545ca8
//  109 -> 0x41545ca8
//  110 -> 0x415458db
//  111 -> 0x41545ca8
//  112 -> 0x41545ca8
//  113 -> 0x41545ca8
//  114 -> 0x4154590d
//  115 -> 0x41545ca8
//  116 -> 0x41545813
//  117 -> 0x4154593f
```

## skipBom · 0x41547380

```asm
41547380: 57                               push   edi
41547381: 56                               push   esi
41547382: 50                               push   eax
41547383: 89 ce                            mov    esi,ecx
41547385: 8b 51 14                         mov    edx,DWORD PTR [ecx+0x14]
41547388: 8b 41 18                         mov    eax,DWORD PTR [ecx+0x18]
4154738b: 8d 4a 01                         lea    ecx,[edx+0x1]
4154738e: 89 4e 14                         mov    DWORD PTR [esi+0x14],ecx
41547391: 40                               inc    eax
41547392: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
41547395: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
41547399: 74 1f                            je     0x415473ba
4154739b: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4154739f: 8b 4e 0c                         mov    ecx,DWORD PTR [esi+0xc]
415473a2: 83 f9 ff                         cmp    ecx,0xffffffff
415473a5: 74 2c                            je     0x415473d3
415473a7: 88 4c 24 01                      mov    BYTE PTR [esp+0x1],cl
415473ab: 8b 46 24                         mov    eax,DWORD PTR [esi+0x24]
415473ae: 3b 46 28                         cmp    eax,DWORD PTR [esi+0x28]
415473b1: 74 27                            je     0x415473da
415473b3: 88 08                            mov    BYTE PTR [eax],cl
415473b5: ff 46 24                         inc    DWORD PTR [esi+0x24]
415473b8: eb 2e                            jmp    0x415473e8
415473ba: 8b 3e                            mov    edi,DWORD PTR [esi]
415473bc: 3b 7e 04                         cmp    edi,DWORD PTR [esi+0x4]
415473bf: 0f 84 71 01 00 00                je     0x41547536
415473c5: 0f b6 0f                         movzx  ecx,BYTE PTR [edi]
415473c8: 47                               inc    edi
415473c9: 89 3e                            mov    DWORD PTR [esi],edi
415473cb: 89 4e 0c                         mov    DWORD PTR [esi+0xc],ecx
415473ce: 83 f9 ff                         cmp    ecx,0xffffffff
415473d1: 75 d4                            jne    0x415473a7
415473d3: b9 ff ff ff ff                   mov    ecx,0xffffffff
415473d8: eb 65                            jmp    0x4154743f
415473da: 8d 4e 20                         lea    ecx,[esi+0x20]
415473dd: 8d 54 24 01                      lea    edx,[esp+0x1]
415473e1: 52                               push   edx
415473e2: 50                               push   eax
415473e3: e8 98 9d d5 ff                   call   0x412a1180
415473e8: 8b 4e 0c                         mov    ecx,DWORD PTR [esi+0xc]
415473eb: 83 f9 0a                         cmp    ecx,0xa
415473ee: 74 28                            je     0x41547418
415473f0: 81 f9 ef 00 00 00                cmp    ecx,0xef
415473f6: 75 40                            jne    0x41547438
415473f8: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
415473fd: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41547401: 66 0f fa c1                      psubd  xmm0,xmm1
41547405: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
4154740a: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
4154740e: 74 5b                            je     0x4154746b
41547410: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41547414: b0 ef                            mov    al,0xef
41547416: eb 67                            jmp    0x4154747f
41547418: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
4154741b: 40                               inc    eax
4154741c: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
4154741f: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41547426: c6 46 10 01                      mov    BYTE PTR [esi+0x10],0x1
4154742a: ff 4e 14                         dec    DWORD PTR [esi+0x14]
4154742d: b9 0a 00 00 00                   mov    ecx,0xa
41547432: 85 c0                            test   eax,eax
41547434: 75 21                            jne    0x41547457
41547436: eb 23                            jmp    0x4154745b
41547438: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
4154743b: 8b 46 18                         mov    eax,DWORD PTR [esi+0x18]
4154743e: 4a                               dec    edx
4154743f: c6 46 10 01                      mov    BYTE PTR [esi+0x10],0x1
41547443: 89 56 14                         mov    DWORD PTR [esi+0x14],edx
41547446: 85 c0                            test   eax,eax
41547448: 74 06                            je     0x41547450
4154744a: 48                               dec    eax
4154744b: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
4154744e: eb 0b                            jmp    0x4154745b
41547450: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
41547453: 85 c0                            test   eax,eax
41547455: 74 04                            je     0x4154745b
41547457: 48                               dec    eax
41547458: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
4154745b: b0 01                            mov    al,0x1
4154745d: 83 f9 ff                         cmp    ecx,0xffffffff
41547460: 74 03                            je     0x41547465
41547462: ff 4e 24                         dec    DWORD PTR [esi+0x24]
41547465: 83 c4 04                         add    esp,0x4
41547468: 5e                               pop    esi
41547469: 5f                               pop    edi
4154746a: c3                               ret
4154746b: 8b 0e                            mov    ecx,DWORD PTR [esi]
4154746d: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41547470: 0f 84 ca 00 00 00                je     0x41547540
41547476: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41547479: 41                               inc    ecx
4154747a: 89 0e                            mov    DWORD PTR [esi],ecx
4154747c: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
4154747f: 88 44 24 02                      mov    BYTE PTR [esp+0x2],al
41547483: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
41547486: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
41547489: 74 07                            je     0x41547492
4154748b: 88 02                            mov    BYTE PTR [edx],al
4154748d: ff 46 24                         inc    DWORD PTR [esi+0x24]
41547490: eb 0e                            jmp    0x415474a0
41547492: 8d 4e 20                         lea    ecx,[esi+0x20]
41547495: 8d 44 24 02                      lea    eax,[esp+0x2]
41547499: 50                               push   eax
4154749a: 52                               push   edx
4154749b: e8 e0 9c d5 ff                   call   0x412a1180
415474a0: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
415474a3: 3d bb 00 00 00                   cmp    eax,0xbb
415474a8: 74 13                            je     0x415474bd
415474aa: 83 f8 0a                         cmp    eax,0xa
415474ad: 75 2e                            jne    0x415474dd
415474af: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
415474b2: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
415474b9: 31 c0                            xor    eax,eax
415474bb: eb a8                            jmp    0x41547465
415474bd: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
415474c2: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
415474c6: 66 0f fa c1                      psubd  xmm0,xmm1
415474ca: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
415474cf: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
415474d3: 74 0c                            je     0x415474e1
415474d5: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
415474d9: b0 bb                            mov    al,0xbb
415474db: eb 14                            jmp    0x415474f1
415474dd: 31 c0                            xor    eax,eax
415474df: eb 84                            jmp    0x41547465
415474e1: 8b 0e                            mov    ecx,DWORD PTR [esi]
415474e3: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
415474e6: 74 66                            je     0x4154754e
415474e8: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
415474eb: 41                               inc    ecx
415474ec: 89 0e                            mov    DWORD PTR [esi],ecx
415474ee: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
415474f1: 88 44 24 03                      mov    BYTE PTR [esp+0x3],al
415474f5: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
415474f8: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
415474fb: 74 07                            je     0x41547504
415474fd: 88 02                            mov    BYTE PTR [edx],al
415474ff: ff 46 24                         inc    DWORD PTR [esi+0x24]
41547502: eb 0e                            jmp    0x41547512
41547504: 8d 4e 20                         lea    ecx,[esi+0x20]
41547507: 8d 44 24 03                      lea    eax,[esp+0x3]
4154750b: 50                               push   eax
4154750c: 52                               push   edx
4154750d: e8 6e 9c d5 ff                   call   0x412a1180
41547512: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41547515: 83 f8 0a                         cmp    eax,0xa
41547518: 75 0f                            jne    0x41547529
4154751a: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
4154751d: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41547524: b8 0a 00 00 00                   mov    eax,0xa
41547529: 3d bf 00 00 00                   cmp    eax,0xbf
4154752e: 0f 94 c0                         sete   al
41547531: e9 2f ff ff ff                   jmp    0x41547465
41547536: b9 ff ff ff ff                   mov    ecx,0xffffffff
4154753b: e9 8b fe ff ff                   jmp    0x415473cb
41547540: c7 46 0c ff ff ff ff             mov    DWORD PTR [esi+0xc],0xffffffff
41547547: 31 c0                            xor    eax,eax
41547549: e9 17 ff ff ff                   jmp    0x41547465
4154754e: c7 46 0c ff ff ff ff             mov    DWORD PTR [esi+0xc],0xffffffff
41547555: b8 ff ff ff ff                   mov    eax,0xffffffff
4154755a: eb cd                            jmp    0x41547529
```

## appendByte · 0x41547e80

```asm
41547e80: 53                               push   ebx
41547e81: 57                               push   edi
41547e82: 56                               push   esi
41547e83: 83 ec 14                         sub    esp,0x14
41547e86: 89 c8                            mov    eax,ecx
41547e88: 0f b6 54 24 24                   movzx  edx,BYTE PTR [esp+0x24]
41547e8d: 8b 0d 00 27 26 42                mov    ecx,DWORD PTR ds:0x42262700
41547e93: 31 e1                            xor    ecx,esp
41547e95: 89 4c 24 10                      mov    DWORD PTR [esp+0x10],ecx
41547e99: 8d 48 2c                         lea    ecx,[eax+0x2c]
41547e9c: 8b 70 3c                         mov    esi,DWORD PTR [eax+0x3c]
41547e9f: 8b 78 40                         mov    edi,DWORD PTR [eax+0x40]
41547ea2: 39 fe                            cmp    esi,edi
41547ea4: 73 18                            jae    0x41547ebe
41547ea6: 8d 5e 01                         lea    ebx,[esi+0x1]
41547ea9: 89 58 3c                         mov    DWORD PTR [eax+0x3c],ebx
41547eac: 83 ff 10                         cmp    edi,0x10
41547eaf: 72 03                            jb     0x41547eb4
41547eb1: 8b 48 2c                         mov    ecx,DWORD PTR [eax+0x2c]
41547eb4: 88 14 31                         mov    BYTE PTR [ecx+esi*1],dl
41547eb7: c6 44 31 01 00                   mov    BYTE PTR [ecx+esi*1+0x1],0x0
41547ebc: eb 1f                            jmp    0x41547edd
41547ebe: 0f b6 44 24 0c                   movzx  eax,BYTE PTR [esp+0xc]
41547ec3: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
41547ec7: 0f be c2                         movsx  eax,dl
41547eca: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
41547ece: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
41547ed5: e8 96 a6 dc ff                   call   0x41312570
41547eda: 83 ec 0c                         sub    esp,0xc
41547edd: 8b 4c 24 10                      mov    ecx,DWORD PTR [esp+0x10]
41547ee1: 31 e1                            xor    ecx,esp
41547ee3: e8 74 fd 85 00                   call   0x41da7c5c
41547ee8: 83 c4 14                         add    esp,0x14
41547eeb: 5e                               pop    esi
41547eec: 5f                               pop    edi
41547eed: 5b                               pop    ebx
41547eee: c2 04 00                         ret    0x4
```

## acceptUtf8 · 0x4154b2c0

```asm
4154b2c0: 55                               push   ebp
4154b2c1: 53                               push   ebx
4154b2c2: 57                               push   edi
4154b2c3: 56                               push   esi
4154b2c4: 83 ec 20                         sub    esp,0x20
4154b2c7: 89 ce                            mov    esi,ecx
4154b2c9: 8b 7c 24 38                      mov    edi,DWORD PTR [esp+0x38]
4154b2cd: 8b 6c 24 34                      mov    ebp,DWORD PTR [esp+0x34]
4154b2d1: a1 00 27 26 42                   mov    eax,ds:0x42262700
4154b2d6: 31 e0                            xor    eax,esp
4154b2d8: 89 44 24 1c                      mov    DWORD PTR [esp+0x1c],eax
4154b2dc: 8a 61 0c                         mov    ah,BYTE PTR [ecx+0xc]
4154b2df: 8d 59 2c                         lea    ebx,[ecx+0x2c]
4154b2e2: 8b 49 3c                         mov    ecx,DWORD PTR [ecx+0x3c]
4154b2e5: 8b 56 40                         mov    edx,DWORD PTR [esi+0x40]
4154b2e8: 39 d1                            cmp    ecx,edx
4154b2ea: 73 2a                            jae    0x4154b316
4154b2ec: 88 64 24 0c                      mov    BYTE PTR [esp+0xc],ah
4154b2f0: 8d 41 01                         lea    eax,[ecx+0x1]
4154b2f3: 89 46 3c                         mov    DWORD PTR [esi+0x3c],eax
4154b2f6: 89 d8                            mov    eax,ebx
4154b2f8: 83 fa 10                         cmp    edx,0x10
4154b2fb: 72 03                            jb     0x4154b300
4154b2fd: 8b 46 2c                         mov    eax,DWORD PTR [esi+0x2c]
4154b300: 0f b6 54 24 0c                   movzx  edx,BYTE PTR [esp+0xc]
4154b305: 88 14 08                         mov    BYTE PTR [eax+ecx*1],dl
4154b308: c6 44 08 01 00                   mov    BYTE PTR [eax+ecx*1+0x1],0x0
4154b30d: 39 fd                            cmp    ebp,edi
4154b30f: 75 2d                            jne    0x4154b33e
4154b311: e9 3d 01 00 00                   jmp    0x4154b453
4154b316: 8a 44 24 14                      mov    al,BYTE PTR [esp+0x14]
4154b31a: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4154b31e: 0f be c4                         movsx  eax,ah
4154b321: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154b325: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154b32c: 89 d9                            mov    ecx,ebx
4154b32e: e8 3d 72 dc ff                   call   0x41312570
4154b333: 83 ec 0c                         sub    esp,0xc
4154b336: 39 fd                            cmp    ebp,edi
4154b338: 0f 84 15 01 00 00                je     0x4154b453
4154b33e: 8d 46 20                         lea    eax,[esi+0x20]
4154b341: 89 44 24 0c                      mov    DWORD PTR [esp+0xc],eax
4154b345: 89 5c 24 10                      mov    DWORD PTR [esp+0x10],ebx
4154b349: eb 31                            jmp    0x4154b37c
4154b34b: 0f 1f 44 00 00                   nop    DWORD PTR [eax+eax*1+0x0]
4154b350: 0f b6 4c 24 18                   movzx  ecx,BYTE PTR [esp+0x18]
4154b355: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154b359: 0f be c0                         movsx  eax,al
4154b35c: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154b360: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154b367: 89 d9                            mov    ecx,ebx
4154b369: e8 02 72 dc ff                   call   0x41312570
4154b36e: 83 ec 0c                         sub    esp,0xc
4154b371: 83 c5 08                         add    ebp,0x8
4154b374: 39 fd                            cmp    ebp,edi
4154b376: 0f 84 d7 00 00 00                je     0x4154b453
4154b37c: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
4154b381: 66 0f fa 05 80 d0 06 42          psubd  xmm0,XMMWORD PTR ds:0x4206d080
4154b389: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
4154b38e: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
4154b392: 74 2c                            je     0x4154b3c0
4154b394: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
4154b398: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4154b39b: 83 f8 ff                         cmp    eax,0xffffffff
4154b39e: 74 39                            je     0x4154b3d9
4154b3a0: 88 44 24 17                      mov    BYTE PTR [esp+0x17],al
4154b3a4: 8b 4e 24                         mov    ecx,DWORD PTR [esi+0x24]
4154b3a7: 3b 4e 28                         cmp    ecx,DWORD PTR [esi+0x28]
4154b3aa: 74 34                            je     0x4154b3e0
4154b3ac: 88 01                            mov    BYTE PTR [ecx],al
4154b3ae: ff 46 24                         inc    DWORD PTR [esi+0x24]
4154b3b1: eb 44                            jmp    0x4154b3f7
4154b3b3: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154b3c0: 8b 0e                            mov    ecx,DWORD PTR [esi]
4154b3c2: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
4154b3c5: 0f 84 7e 00 00 00                je     0x4154b449
4154b3cb: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154b3ce: 41                               inc    ecx
4154b3cf: 89 0e                            mov    DWORD PTR [esi],ecx
4154b3d1: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
4154b3d4: 83 f8 ff                         cmp    eax,0xffffffff
4154b3d7: 75 c7                            jne    0x4154b3a0
4154b3d9: b8 ff ff ff ff                   mov    eax,0xffffffff
4154b3de: eb 2e                            jmp    0x4154b40e
4154b3e0: 8d 44 24 17                      lea    eax,[esp+0x17]
4154b3e4: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154b3e8: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154b3eb: 8b 4c 24 0c                      mov    ecx,DWORD PTR [esp+0xc]
4154b3ef: e8 8c 5d d5 ff                   call   0x412a1180
4154b3f4: 83 ec 08                         sub    esp,0x8
4154b3f7: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4154b3fa: 83 f8 0a                         cmp    eax,0xa
4154b3fd: 75 0f                            jne    0x4154b40e
4154b3ff: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
4154b402: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4154b409: b8 0a 00 00 00                   mov    eax,0xa
4154b40e: 39 45 00                         cmp    DWORD PTR [ebp+0x0],eax
4154b411: 7f 59                            jg     0x4154b46c
4154b413: 3b 45 04                         cmp    eax,DWORD PTR [ebp+0x4]
4154b416: 7f 54                            jg     0x4154b46c
4154b418: 8b 4e 3c                         mov    ecx,DWORD PTR [esi+0x3c]
4154b41b: 8b 56 40                         mov    edx,DWORD PTR [esi+0x40]
4154b41e: 39 d1                            cmp    ecx,edx
4154b420: 0f 83 2a ff ff ff                jae    0x4154b350
4154b426: 8d 79 01                         lea    edi,[ecx+0x1]
4154b429: 89 7e 3c                         mov    DWORD PTR [esi+0x3c],edi
4154b42c: 83 fa 10                         cmp    edx,0x10
4154b42f: 72 03                            jb     0x4154b434
4154b431: 8b 5e 2c                         mov    ebx,DWORD PTR [esi+0x2c]
4154b434: 88 04 0b                         mov    BYTE PTR [ebx+ecx*1],al
4154b437: c6 44 0b 01 00                   mov    BYTE PTR [ebx+ecx*1+0x1],0x0
4154b43c: 8b 7c 24 38                      mov    edi,DWORD PTR [esp+0x38]
4154b440: 8b 5c 24 10                      mov    ebx,DWORD PTR [esp+0x10]
4154b444: e9 28 ff ff ff                   jmp    0x4154b371
4154b449: b8 ff ff ff ff                   mov    eax,0xffffffff
4154b44e: e9 7e ff ff ff                   jmp    0x4154b3d1
4154b453: b3 01                            mov    bl,0x1
4154b455: 8b 4c 24 1c                      mov    ecx,DWORD PTR [esp+0x1c]
4154b459: 31 e1                            xor    ecx,esp
4154b45b: e8 fc c7 85 00                   call   0x41da7c5c
4154b460: 89 d8                            mov    eax,ebx
4154b462: 83 c4 20                         add    esp,0x20
4154b465: 5e                               pop    esi
4154b466: 5f                               pop    edi
4154b467: 5b                               pop    ebx
4154b468: 5d                               pop    ebp
4154b469: c2 08 00                         ret    0x8
4154b46c: c7 46 44 7d 91 17 42             mov    DWORD PTR [esi+0x44],0x4217917d
4154b473: 31 db                            xor    ebx,ebx
4154b475: eb de                            jmp    0x4154b455
```

## number · 0x4154f590

```asm
4154f590: 55                               push   ebp
4154f591: 89 e5                            mov    ebp,esp
4154f593: 53                               push   ebx
4154f594: 57                               push   edi
4154f595: 56                               push   esi
4154f596: 83 ec 2c                         sub    esp,0x2c
4154f599: 89 cb                            mov    ebx,ecx
4154f59b: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154f59e: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f5a5: 8d 45 e8                         lea    eax,[ebp-0x18]
4154f5a8: c7 45 ec 10 52 55 41             mov    DWORD PTR [ebp-0x14],0x41555210
4154f5af: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4154f5b6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4154f5b9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154f5bf: 8d 43 2c                         lea    eax,[ebx+0x2c]
4154f5c2: 83 7b 40 10                      cmp    DWORD PTR [ebx+0x40],0x10
4154f5c6: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
4154f5c9: 72 03                            jb     0x4154f5ce
4154f5cb: 8b 43 2c                         mov    eax,DWORD PTR [ebx+0x2c]
4154f5ce: c7 43 3c 00 00 00 00             mov    DWORD PTR [ebx+0x3c],0x0
4154f5d5: c6 00 00                         mov    BYTE PTR [eax],0x0
4154f5d8: 8b 43 20                         mov    eax,DWORD PTR [ebx+0x20]
4154f5db: 3b 43 24                         cmp    eax,DWORD PTR [ebx+0x24]
4154f5de: 74 03                            je     0x4154f5e3
4154f5e0: 89 43 24                         mov    DWORD PTR [ebx+0x24],eax
4154f5e3: 8d 7b 20                         lea    edi,[ebx+0x20]
4154f5e6: 0f b6 4b 0c                      movzx  ecx,BYTE PTR [ebx+0xc]
4154f5ea: 88 4d e0                         mov    BYTE PTR [ebp-0x20],cl
4154f5ed: 3b 43 28                         cmp    eax,DWORD PTR [ebx+0x28]
4154f5f0: 89 7d d8                         mov    DWORD PTR [ebp-0x28],edi
4154f5f3: 74 07                            je     0x4154f5fc
4154f5f5: 88 08                            mov    BYTE PTR [eax],cl
4154f5f7: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154f5fa: eb 24                            jmp    0x4154f620
4154f5fc: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154f603: 8d 4d e0                         lea    ecx,[ebp-0x20]
4154f606: 89 4c 24 04                      mov    DWORD PTR [esp+0x4],ecx
4154f60a: 89 04 24                         mov    DWORD PTR [esp],eax
4154f60d: 89 f9                            mov    ecx,edi
4154f60f: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
4154f612: e8 69 1b d5 ff                   call   0x412a1180
4154f617: 83 ec 08                         sub    esp,0x8
4154f61a: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154f61d: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
4154f620: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f623: 8d 48 cf                         lea    ecx,[eax-0x31]
4154f626: 83 f9 09                         cmp    ecx,0x9
4154f629: 73 57                            jae    0x4154f682
4154f62b: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154f62e: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154f631: 39 d1                            cmp    ecx,edx
4154f633: 73 1b                            jae    0x4154f650
4154f635: 8d 71 01                         lea    esi,[ecx+0x1]
4154f638: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154f63b: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f63e: 83 fa 10                         cmp    edx,0x10
4154f641: 72 03                            jb     0x4154f646
4154f643: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154f646: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154f649: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154f64e: eb 28                            jmp    0x4154f678
4154f650: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f657: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154f65b: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154f65f: 0f be c0                         movsx  eax,al
4154f662: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154f666: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154f66d: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154f670: e8 fb 2e dc ff                   call   0x41312570
4154f675: 83 ec 0c                         sub    esp,0xc
4154f678: be 05 00 00 00                   mov    esi,0x5
4154f67d: e9 86 01 00 00                   jmp    0x4154f808
4154f682: 83 f8 30                         cmp    eax,0x30
4154f685: 74 28                            je     0x4154f6af
4154f687: 83 f8 2d                         cmp    eax,0x2d
4154f68a: 75 76                            jne    0x4154f702
4154f68c: 8b 43 3c                         mov    eax,DWORD PTR [ebx+0x3c]
4154f68f: 8b 4b 40                         mov    ecx,DWORD PTR [ebx+0x40]
4154f692: 39 c8                            cmp    eax,ecx
4154f694: 73 43                            jae    0x4154f6d9
4154f696: 8d 50 01                         lea    edx,[eax+0x1]
4154f699: 89 53 3c                         mov    DWORD PTR [ebx+0x3c],edx
4154f69c: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4154f69f: 83 f9 10                         cmp    ecx,0x10
4154f6a2: 72 03                            jb     0x4154f6a7
4154f6a4: 8b 53 2c                         mov    edx,DWORD PTR [ebx+0x2c]
4154f6a7: 66 c7 04 02 2d 00                mov    WORD PTR [edx+eax*1],0x2d
4154f6ad: eb 53                            jmp    0x4154f702
4154f6af: 8b 43 3c                         mov    eax,DWORD PTR [ebx+0x3c]
4154f6b2: 8b 4b 40                         mov    ecx,DWORD PTR [ebx+0x40]
4154f6b5: 39 c8                            cmp    eax,ecx
4154f6b7: 0f 83 16 02 00 00                jae    0x4154f8d3
4154f6bd: 8d 50 01                         lea    edx,[eax+0x1]
4154f6c0: 89 53 3c                         mov    DWORD PTR [ebx+0x3c],edx
4154f6c3: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4154f6c6: 83 f9 10                         cmp    ecx,0x10
4154f6c9: 72 03                            jb     0x4154f6ce
4154f6cb: 8b 53 2c                         mov    edx,DWORD PTR [ebx+0x2c]
4154f6ce: 66 c7 04 02 30 00                mov    WORD PTR [edx+eax*1],0x30
4154f6d4: e9 23 02 00 00                   jmp    0x4154f8fc
4154f6d9: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f6e0: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
4154f6e4: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4154f6e8: c7 44 24 08 2d 00 00 00          mov    DWORD PTR [esp+0x8],0x2d
4154f6f0: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154f6f7: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154f6fa: e8 71 2e dc ff                   call   0x41312570
4154f6ff: 83 ec 0c                         sub    esp,0xc
4154f702: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154f707: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154f70b: 66 0f fa c1                      psubd  xmm0,xmm1
4154f70f: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154f714: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154f718: 74 11                            je     0x4154f72b
4154f71a: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154f71e: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f721: 83 f8 ff                         cmp    eax,0xffffffff
4154f724: 75 22                            jne    0x4154f748
4154f726: e9 17 02 00 00                   jmp    0x4154f942
4154f72b: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154f72d: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154f730: 0f 84 a5 08 00 00                je     0x4154ffdb
4154f736: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154f739: 41                               inc    ecx
4154f73a: 89 0b                            mov    DWORD PTR [ebx],ecx
4154f73c: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154f73f: 83 f8 ff                         cmp    eax,0xffffffff
4154f742: 0f 84 fa 01 00 00                je     0x4154f942
4154f748: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154f74b: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154f74e: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154f751: 74 07                            je     0x4154f75a
4154f753: 88 01                            mov    BYTE PTR [ecx],al
4154f755: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154f758: eb 1b                            jmp    0x4154f775
4154f75a: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f761: 8d 45 e0                         lea    eax,[ebp-0x20]
4154f764: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154f768: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154f76b: 89 f9                            mov    ecx,edi
4154f76d: e8 0e 1a d5 ff                   call   0x412a1180
4154f772: 83 ec 08                         sub    esp,0x8
4154f775: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f778: 8d 48 cf                         lea    ecx,[eax-0x31]
4154f77b: 83 f9 09                         cmp    ecx,0x9
4154f77e: 0f 83 a6 01 00 00                jae    0x4154f92a
4154f784: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154f787: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154f78a: 39 d1                            cmp    ecx,edx
4154f78c: 73 20                            jae    0x4154f7ae
4154f78e: 8d 71 01                         lea    esi,[ecx+0x1]
4154f791: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154f794: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f797: 83 fa 10                         cmp    edx,0x10
4154f79a: 72 03                            jb     0x4154f79f
4154f79c: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154f79f: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154f7a2: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154f7a7: be 06 00 00 00                   mov    esi,0x6
4154f7ac: eb 5a                            jmp    0x4154f808
4154f7ae: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f7b5: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154f7b9: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154f7bd: 0f be c0                         movsx  eax,al
4154f7c0: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154f7c4: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154f7cb: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154f7ce: e8 9d 2d dc ff                   call   0x41312570
4154f7d3: 83 ec 0c                         sub    esp,0xc
4154f7d6: be 06 00 00 00                   mov    esi,0x6
4154f7db: eb 2b                            jmp    0x4154f808
4154f7dd: 0f 1f 00                         nop    DWORD PTR [eax]
4154f7e0: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f7e7: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154f7eb: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154f7ef: 0f be c0                         movsx  eax,al
4154f7f2: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154f7f6: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154f7fd: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154f800: e8 6b 2d dc ff                   call   0x41312570
4154f805: 83 ec 0c                         sub    esp,0xc
4154f808: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154f80d: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154f811: 66 0f fa c1                      psubd  xmm0,xmm1
4154f815: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154f81a: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154f81e: 74 20                            je     0x4154f840
4154f820: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154f824: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f827: 83 f8 ff                         cmp    eax,0xffffffff
4154f82a: 75 31                            jne    0x4154f85d
4154f82c: e9 8c 07 00 00                   jmp    0x4154ffbd
4154f831: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154f840: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154f842: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154f845: 0f 84 7e 00 00 00                je     0x4154f8c9
4154f84b: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154f84e: 41                               inc    ecx
4154f84f: 89 0b                            mov    DWORD PTR [ebx],ecx
4154f851: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154f854: 83 f8 ff                         cmp    eax,0xffffffff
4154f857: 0f 84 60 07 00 00                je     0x4154ffbd
4154f85d: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154f860: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154f863: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154f866: 74 08                            je     0x4154f870
4154f868: 88 01                            mov    BYTE PTR [ecx],al
4154f86a: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154f86d: eb 1c                            jmp    0x4154f88b
4154f86f: 90                               nop
4154f870: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f877: 8d 45 e0                         lea    eax,[ebp-0x20]
4154f87a: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154f87e: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154f881: 89 f9                            mov    ecx,edi
4154f883: e8 f8 18 d5 ff                   call   0x412a1180
4154f888: 83 ec 08                         sub    esp,0x8
4154f88b: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f88e: 8d 48 d0                         lea    ecx,[eax-0x30]
4154f891: 83 f9 0a                         cmp    ecx,0xa
4154f894: 0f 83 06 01 00 00                jae    0x4154f9a0
4154f89a: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154f89d: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154f8a0: 39 d1                            cmp    ecx,edx
4154f8a2: 0f 83 38 ff ff ff                jae    0x4154f7e0
4154f8a8: 8d 79 01                         lea    edi,[ecx+0x1]
4154f8ab: 89 7b 3c                         mov    DWORD PTR [ebx+0x3c],edi
4154f8ae: 8b 7d dc                         mov    edi,DWORD PTR [ebp-0x24]
4154f8b1: 83 fa 10                         cmp    edx,0x10
4154f8b4: 72 03                            jb     0x4154f8b9
4154f8b6: 8b 7b 2c                         mov    edi,DWORD PTR [ebx+0x2c]
4154f8b9: 88 04 0f                         mov    BYTE PTR [edi+ecx*1],al
4154f8bc: c6 44 0f 01 00                   mov    BYTE PTR [edi+ecx*1+0x1],0x0
4154f8c1: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154f8c4: e9 3f ff ff ff                   jmp    0x4154f808
4154f8c9: b8 ff ff ff ff                   mov    eax,0xffffffff
4154f8ce: e9 7e ff ff ff                   jmp    0x4154f851
4154f8d3: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f8da: 0f b6 45 e0                      movzx  eax,BYTE PTR [ebp-0x20]
4154f8de: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4154f8e2: c7 44 24 08 30 00 00 00          mov    DWORD PTR [esp+0x8],0x30
4154f8ea: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154f8f1: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154f8f4: e8 77 2c dc ff                   call   0x41312570
4154f8f9: 83 ec 0c                         sub    esp,0xc
4154f8fc: be 05 00 00 00                   mov    esi,0x5
4154f901: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154f906: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154f90a: 66 0f fa c1                      psubd  xmm0,xmm1
4154f90e: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154f913: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154f917: 74 3a                            je     0x4154f953
4154f919: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154f91d: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f920: 83 f8 ff                         cmp    eax,0xffffffff
4154f923: 75 4b                            jne    0x4154f970
4154f925: e9 93 06 00 00                   jmp    0x4154ffbd
4154f92a: 83 f8 30                         cmp    eax,0x30
4154f92d: 0f 84 63 06 00 00                je     0x4154ff96
4154f933: 83 f8 0a                         cmp    eax,0xa
4154f936: 75 0a                            jne    0x4154f942
4154f938: ff 43 1c                         inc    DWORD PTR [ebx+0x1c]
4154f93b: c7 43 18 00 00 00 00             mov    DWORD PTR [ebx+0x18],0x0
4154f942: c7 43 44 3e b9 17 42             mov    DWORD PTR [ebx+0x44],0x4217b93e
4154f949: b8 0e 00 00 00                   mov    eax,0xe
4154f94e: e9 18 05 00 00                   jmp    0x4154fe6b
4154f953: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154f955: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154f958: 0f 84 87 06 00 00                je     0x4154ffe5
4154f95e: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154f961: 41                               inc    ecx
4154f962: 89 0b                            mov    DWORD PTR [ebx],ecx
4154f964: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154f967: 83 f8 ff                         cmp    eax,0xffffffff
4154f96a: 0f 84 4d 06 00 00                je     0x4154ffbd
4154f970: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154f973: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154f976: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154f979: 74 07                            je     0x4154f982
4154f97b: 88 01                            mov    BYTE PTR [ecx],al
4154f97d: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154f980: eb 1b                            jmp    0x4154f99d
4154f982: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f989: 8d 45 e0                         lea    eax,[ebp-0x20]
4154f98c: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154f990: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154f993: 89 f9                            mov    ecx,edi
4154f995: e8 e6 17 d5 ff                   call   0x412a1180
4154f99a: 83 ec 08                         sub    esp,0x8
4154f99d: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154f9a0: 83 f8 44                         cmp    eax,0x44
4154f9a3: 0f 8f ee 01 00 00                jg     0x4154fb97
4154f9a9: 83 f8 0a                         cmp    eax,0xa
4154f9ac: 0f 84 cb 03 00 00                je     0x4154fd7d
4154f9b2: 83 f8 2e                         cmp    eax,0x2e
4154f9b5: 0f 85 d8 03 00 00                jne    0x4154fd93
4154f9bb: 0f b6 43 60                      movzx  eax,BYTE PTR [ebx+0x60]
4154f9bf: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154f9c2: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154f9c5: 39 d1                            cmp    ecx,edx
4154f9c7: 73 1b                            jae    0x4154f9e4
4154f9c9: 8d 71 01                         lea    esi,[ecx+0x1]
4154f9cc: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154f9cf: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f9d2: 83 fa 10                         cmp    edx,0x10
4154f9d5: 72 03                            jb     0x4154f9da
4154f9d7: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154f9da: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154f9dd: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154f9e2: eb 28                            jmp    0x4154fa0c
4154f9e4: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154f9eb: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154f9ef: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154f9f3: 0f be c0                         movsx  eax,al
4154f9f6: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154f9fa: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154fa01: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154fa04: e8 67 2b dc ff                   call   0x41312570
4154fa09: 83 ec 0c                         sub    esp,0xc
4154fa0c: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154fa11: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154fa15: 66 0f fa c1                      psubd  xmm0,xmm1
4154fa19: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154fa1e: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154fa22: 74 0e                            je     0x4154fa32
4154fa24: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154fa28: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fa2b: 83 f8 ff                         cmp    eax,0xffffffff
4154fa2e: 75 1b                            jne    0x4154fa4b
4154fa30: eb 62                            jmp    0x4154fa94
4154fa32: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154fa34: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154fa37: 0f 84 94 05 00 00                je     0x4154ffd1
4154fa3d: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154fa40: 41                               inc    ecx
4154fa41: 89 0b                            mov    DWORD PTR [ebx],ecx
4154fa43: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154fa46: 83 f8 ff                         cmp    eax,0xffffffff
4154fa49: 74 49                            je     0x4154fa94
4154fa4b: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154fa4e: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154fa51: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154fa54: 74 07                            je     0x4154fa5d
4154fa56: 88 01                            mov    BYTE PTR [ecx],al
4154fa58: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154fa5b: eb 1b                            jmp    0x4154fa78
4154fa5d: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fa64: 8d 45 e0                         lea    eax,[ebp-0x20]
4154fa67: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154fa6b: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154fa6e: 89 f9                            mov    ecx,edi
4154fa70: e8 0b 17 d5 ff                   call   0x412a1180
4154fa75: 83 ec 08                         sub    esp,0x8
4154fa78: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fa7b: 83 f8 0a                         cmp    eax,0xa
4154fa7e: 75 0c                            jne    0x4154fa8c
4154fa80: ff 43 1c                         inc    DWORD PTR [ebx+0x1c]
4154fa83: c7 43 18 00 00 00 00             mov    DWORD PTR [ebx+0x18],0x0
4154fa8a: eb 08                            jmp    0x4154fa94
4154fa8c: 8d 48 d0                         lea    ecx,[eax-0x30]
4154fa8f: 83 f9 09                         cmp    ecx,0x9
4154fa92: 76 46                            jbe    0x4154fada
4154fa94: c7 43 44 15 b9 17 42             mov    DWORD PTR [ebx+0x44],0x4217b915
4154fa9b: b8 0e 00 00 00                   mov    eax,0xe
4154faa0: e9 c6 03 00 00                   jmp    0x4154fe6b
4154faa5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154fab0: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fab7: 8d 45 e0                         lea    eax,[ebp-0x20]
4154faba: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154fabe: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154fac1: 89 f9                            mov    ecx,edi
4154fac3: e8 b8 16 d5 ff                   call   0x412a1180
4154fac8: 83 ec 08                         sub    esp,0x8
4154facb: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154face: 8d 48 d0                         lea    ecx,[eax-0x30]
4154fad1: 83 f9 0a                         cmp    ecx,0xa
4154fad4: 0f 83 b4 00 00 00                jae    0x4154fb8e
4154fada: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154fadd: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154fae0: 39 d1                            cmp    ecx,edx
4154fae2: 73 1c                            jae    0x4154fb00
4154fae4: 8d 71 01                         lea    esi,[ecx+0x1]
4154fae7: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154faea: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154faed: 83 fa 10                         cmp    edx,0x10
4154faf0: 72 03                            jb     0x4154faf5
4154faf2: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154faf5: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154faf8: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154fafd: eb 29                            jmp    0x4154fb28
4154faff: 90                               nop
4154fb00: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fb07: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154fb0b: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154fb0f: 0f be c0                         movsx  eax,al
4154fb12: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154fb16: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154fb1d: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154fb20: e8 4b 2a dc ff                   call   0x41312570
4154fb25: 83 ec 0c                         sub    esp,0xc
4154fb28: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154fb2d: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154fb31: 66 0f fa c1                      psubd  xmm0,xmm1
4154fb35: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154fb3a: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154fb3e: 74 10                            je     0x4154fb50
4154fb40: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154fb44: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fb47: eb 17                            jmp    0x4154fb60
4154fb49: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
4154fb50: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154fb52: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154fb55: 74 30                            je     0x4154fb87
4154fb57: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154fb5a: 41                               inc    ecx
4154fb5b: 89 0b                            mov    DWORD PTR [ebx],ecx
4154fb5d: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154fb60: be 07 00 00 00                   mov    esi,0x7
4154fb65: 83 f8 ff                         cmp    eax,0xffffffff
4154fb68: 0f 84 4f 04 00 00                je     0x4154ffbd
4154fb6e: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154fb71: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154fb74: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154fb77: 0f 84 33 ff ff ff                je     0x4154fab0
4154fb7d: 88 01                            mov    BYTE PTR [ecx],al
4154fb7f: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154fb82: e9 44 ff ff ff                   jmp    0x4154facb
4154fb87: b8 ff ff ff ff                   mov    eax,0xffffffff
4154fb8c: eb cf                            jmp    0x4154fb5d
4154fb8e: 83 f8 0a                         cmp    eax,0xa
4154fb91: 0f 84 e6 01 00 00                je     0x4154fd7d
4154fb97: 83 f8 45                         cmp    eax,0x45
4154fb9a: 74 09                            je     0x4154fba5
4154fb9c: 83 f8 65                         cmp    eax,0x65
4154fb9f: 0f 85 ee 01 00 00                jne    0x4154fd93
4154fba5: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154fba8: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154fbab: 39 d1                            cmp    ecx,edx
4154fbad: 73 1b                            jae    0x4154fbca
4154fbaf: 8d 71 01                         lea    esi,[ecx+0x1]
4154fbb2: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154fbb5: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154fbb8: 83 fa 10                         cmp    edx,0x10
4154fbbb: 72 03                            jb     0x4154fbc0
4154fbbd: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154fbc0: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154fbc3: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154fbc8: eb 28                            jmp    0x4154fbf2
4154fbca: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fbd1: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154fbd5: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154fbd9: 0f be c0                         movsx  eax,al
4154fbdc: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154fbe0: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154fbe7: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154fbea: e8 81 29 dc ff                   call   0x41312570
4154fbef: 83 ec 0c                         sub    esp,0xc
4154fbf2: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154fbf7: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154fbfb: 66 0f fa c1                      psubd  xmm0,xmm1
4154fbff: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154fc04: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154fc08: 74 11                            je     0x4154fc1b
4154fc0a: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154fc0e: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fc11: 83 f8 ff                         cmp    eax,0xffffffff
4154fc14: 75 22                            jne    0x4154fc38
4154fc16: e9 7b 02 00 00                   jmp    0x4154fe96
4154fc1b: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154fc1d: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154fc20: 0f 84 a1 03 00 00                je     0x4154ffc7
4154fc26: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154fc29: 41                               inc    ecx
4154fc2a: 89 0b                            mov    DWORD PTR [ebx],ecx
4154fc2c: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154fc2f: 83 f8 ff                         cmp    eax,0xffffffff
4154fc32: 0f 84 5e 02 00 00                je     0x4154fe96
4154fc38: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154fc3b: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154fc3e: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154fc41: 74 07                            je     0x4154fc4a
4154fc43: 88 01                            mov    BYTE PTR [ecx],al
4154fc45: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154fc48: eb 1b                            jmp    0x4154fc65
4154fc4a: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fc51: 8d 45 e0                         lea    eax,[ebp-0x20]
4154fc54: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154fc58: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154fc5b: 89 f9                            mov    ecx,edi
4154fc5d: e8 1e 15 d5 ff                   call   0x412a1180
4154fc62: 83 ec 08                         sub    esp,0x8
4154fc65: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fc68: 8d 48 d0                         lea    ecx,[eax-0x30]
4154fc6b: 83 f9 0a                         cmp    ecx,0xa
4154fc6e: 0f 83 09 02 00 00                jae    0x4154fe7d
4154fc74: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154fc80: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154fc83: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154fc86: 39 d1                            cmp    ecx,edx
4154fc88: 73 26                            jae    0x4154fcb0
4154fc8a: 8d 71 01                         lea    esi,[ecx+0x1]
4154fc8d: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154fc90: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154fc93: 83 fa 10                         cmp    edx,0x10
4154fc96: 72 03                            jb     0x4154fc9b
4154fc98: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154fc9b: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154fc9e: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154fca3: eb 33                            jmp    0x4154fcd8
4154fca5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154fcb0: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fcb7: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154fcbb: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154fcbf: 0f be c0                         movsx  eax,al
4154fcc2: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154fcc6: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154fccd: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154fcd0: e8 9b 28 dc ff                   call   0x41312570
4154fcd5: 83 ec 0c                         sub    esp,0xc
4154fcd8: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154fcdd: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154fce1: 66 0f fa c1                      psubd  xmm0,xmm1
4154fce5: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154fcea: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154fcee: 74 20                            je     0x4154fd10
4154fcf0: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154fcf4: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fcf7: 83 f8 ff                         cmp    eax,0xffffffff
4154fcfa: 75 2d                            jne    0x4154fd29
4154fcfc: e9 b7 02 00 00                   jmp    0x4154ffb8
4154fd01: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154fd10: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154fd12: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154fd15: 74 5a                            je     0x4154fd71
4154fd17: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154fd1a: 41                               inc    ecx
4154fd1b: 89 0b                            mov    DWORD PTR [ebx],ecx
4154fd1d: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154fd20: 83 f8 ff                         cmp    eax,0xffffffff
4154fd23: 0f 84 8f 02 00 00                je     0x4154ffb8
4154fd29: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154fd2c: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154fd2f: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154fd32: 74 0c                            je     0x4154fd40
4154fd34: 88 01                            mov    BYTE PTR [ecx],al
4154fd36: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154fd39: eb 20                            jmp    0x4154fd5b
4154fd3b: 0f 1f 44 00 00                   nop    DWORD PTR [eax+eax*1+0x0]
4154fd40: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fd47: 8d 45 e0                         lea    eax,[ebp-0x20]
4154fd4a: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154fd4e: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154fd51: 89 f9                            mov    ecx,edi
4154fd53: e8 28 14 d5 ff                   call   0x412a1180
4154fd58: 83 ec 08                         sub    esp,0x8
4154fd5b: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154fd5e: 83 f8 0a                         cmp    eax,0xa
4154fd61: 74 15                            je     0x4154fd78
4154fd63: 8d 48 d0                         lea    ecx,[eax-0x30]
4154fd66: 83 f9 09                         cmp    ecx,0x9
4154fd69: 0f 86 11 ff ff ff                jbe    0x4154fc80
4154fd6f: eb 1d                            jmp    0x4154fd8e
4154fd71: b8 ff ff ff ff                   mov    eax,0xffffffff
4154fd76: eb a5                            jmp    0x4154fd1d
4154fd78: be 07 00 00 00                   mov    esi,0x7
4154fd7d: ff 43 1c                         inc    DWORD PTR [ebx+0x1c]
4154fd80: c7 43 18 00 00 00 00             mov    DWORD PTR [ebx+0x18],0x0
4154fd87: b8 0a 00 00 00                   mov    eax,0xa
4154fd8c: eb 05                            jmp    0x4154fd93
4154fd8e: be 07 00 00 00                   mov    esi,0x7
4154fd93: c6 43 10 01                      mov    BYTE PTR [ebx+0x10],0x1
4154fd97: ff 4b 14                         dec    DWORD PTR [ebx+0x14]
4154fd9a: 8b 4b 18                         mov    ecx,DWORD PTR [ebx+0x18]
4154fd9d: 85 c9                            test   ecx,ecx
4154fd9f: 74 06                            je     0x4154fda7
4154fda1: 49                               dec    ecx
4154fda2: 89 4b 18                         mov    DWORD PTR [ebx+0x18],ecx
4154fda5: eb 0b                            jmp    0x4154fdb2
4154fda7: 8b 4b 1c                         mov    ecx,DWORD PTR [ebx+0x1c]
4154fdaa: 85 c9                            test   ecx,ecx
4154fdac: 74 04                            je     0x4154fdb2
4154fdae: 49                               dec    ecx
4154fdaf: 89 4b 1c                         mov    DWORD PTR [ebx+0x1c],ecx
4154fdb2: 83 f8 ff                         cmp    eax,0xffffffff
4154fdb5: 74 03                            je     0x4154fdba
4154fdb7: ff 4b 24                         dec    DWORD PTR [ebx+0x24]
4154fdba: c7 45 e0 00 00 00 00             mov    DWORD PTR [ebp-0x20],0x0
4154fdc1: e8 ee 71 ad 00                   call   0x42026fb4
4154fdc6: c7 00 00 00 00 00                mov    DWORD PTR [eax],0x0
4154fdcc: 83 fe 06                         cmp    esi,0x6
4154fdcf: 74 43                            je     0x4154fe14
4154fdd1: 83 fe 05                         cmp    esi,0x5
4154fdd4: 75 6f                            jne    0x4154fe45
4154fdd6: 83 7b 40 10                      cmp    DWORD PTR [ebx+0x40],0x10
4154fdda: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154fddd: 72 03                            jb     0x4154fde2
4154fddf: 8b 43 2c                         mov    eax,DWORD PTR [ebx+0x2c]
4154fde2: 8d 4d e0                         lea    ecx,[ebp-0x20]
4154fde5: 89 4c 24 04                      mov    DWORD PTR [esp+0x4],ecx
4154fde9: 89 04 24                         mov    DWORD PTR [esp],eax
4154fdec: c7 44 24 08 0a 00 00 00          mov    DWORD PTR [esp+0x8],0xa
4154fdf4: e8 11 cc ad 00                   call   0x4202ca0a
4154fdf9: 89 c6                            mov    esi,eax
4154fdfb: 89 d7                            mov    edi,edx
4154fdfd: e8 b2 71 ad 00                   call   0x42026fb4
4154fe02: 83 38 00                         cmp    DWORD PTR [eax],0x0
4154fe05: 75 3e                            jne    0x4154fe45
4154fe07: 89 73 50                         mov    DWORD PTR [ebx+0x50],esi
4154fe0a: 89 7b 54                         mov    DWORD PTR [ebx+0x54],edi
4154fe0d: b8 05 00 00 00                   mov    eax,0x5
4154fe12: eb 57                            jmp    0x4154fe6b
4154fe14: 83 7b 40 10                      cmp    DWORD PTR [ebx+0x40],0x10
4154fe18: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154fe1b: 72 03                            jb     0x4154fe20
4154fe1d: 8b 43 2c                         mov    eax,DWORD PTR [ebx+0x2c]
4154fe20: 8d 4d e0                         lea    ecx,[ebp-0x20]
4154fe23: 89 4c 24 04                      mov    DWORD PTR [esp+0x4],ecx
4154fe27: 89 04 24                         mov    DWORD PTR [esp],eax
4154fe2a: c7 44 24 08 0a 00 00 00          mov    DWORD PTR [esp+0x8],0xa
4154fe32: e8 41 cb ad 00                   call   0x4202c978
4154fe37: 89 c6                            mov    esi,eax
4154fe39: 89 d7                            mov    edi,edx
4154fe3b: e8 74 71 ad 00                   call   0x42026fb4
4154fe40: 83 38 00                         cmp    DWORD PTR [eax],0x0
4154fe43: 74 5f                            je     0x4154fea4
4154fe45: 83 7b 40 10                      cmp    DWORD PTR [ebx+0x40],0x10
4154fe49: 72 06                            jb     0x4154fe51
4154fe4b: 8b 43 2c                         mov    eax,DWORD PTR [ebx+0x2c]
4154fe4e: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
4154fe51: 8d 45 e0                         lea    eax,[ebp-0x20]
4154fe54: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154fe58: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154fe5b: 89 04 24                         mov    DWORD PTR [esp],eax
4154fe5e: e8 ea 40 ae 00                   call   0x42033f4d
4154fe63: dd 5b 58                         fstp   QWORD PTR [ebx+0x58]
4154fe66: b8 07 00 00 00                   mov    eax,0x7
4154fe6b: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154fe6e: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154fe75: 83 c4 2c                         add    esp,0x2c
4154fe78: 5e                               pop    esi
4154fe79: 5f                               pop    edi
4154fe7a: 5b                               pop    ebx
4154fe7b: 5d                               pop    ebp
4154fe7c: c3                               ret
4154fe7d: 83 f8 2d                         cmp    eax,0x2d
4154fe80: 74 2f                            je     0x4154feb1
4154fe82: 83 f8 2b                         cmp    eax,0x2b
4154fe85: 74 2a                            je     0x4154feb1
4154fe87: 83 f8 0a                         cmp    eax,0xa
4154fe8a: 75 0a                            jne    0x4154fe96
4154fe8c: ff 43 1c                         inc    DWORD PTR [ebx+0x1c]
4154fe8f: c7 43 18 00 00 00 00             mov    DWORD PTR [ebx+0x18],0x0
4154fe96: c7 43 44 cc 78 17 42             mov    DWORD PTR [ebx+0x44],0x421778cc
4154fe9d: b8 0e 00 00 00                   mov    eax,0xe
4154fea2: eb c7                            jmp    0x4154fe6b
4154fea4: 89 73 48                         mov    DWORD PTR [ebx+0x48],esi
4154fea7: 89 7b 4c                         mov    DWORD PTR [ebx+0x4c],edi
4154feaa: b8 06 00 00 00                   mov    eax,0x6
4154feaf: eb ba                            jmp    0x4154fe6b
4154feb1: 8b 4b 3c                         mov    ecx,DWORD PTR [ebx+0x3c]
4154feb4: 8b 53 40                         mov    edx,DWORD PTR [ebx+0x40]
4154feb7: 39 d1                            cmp    ecx,edx
4154feb9: 73 1b                            jae    0x4154fed6
4154febb: 8d 71 01                         lea    esi,[ecx+0x1]
4154febe: 89 73 3c                         mov    DWORD PTR [ebx+0x3c],esi
4154fec1: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154fec4: 83 fa 10                         cmp    edx,0x10
4154fec7: 72 03                            jb     0x4154fecc
4154fec9: 8b 73 2c                         mov    esi,DWORD PTR [ebx+0x2c]
4154fecc: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4154fecf: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4154fed4: eb 28                            jmp    0x4154fefe
4154fed6: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154fedd: 0f b6 4d e0                      movzx  ecx,BYTE PTR [ebp-0x20]
4154fee1: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4154fee5: 0f be c0                         movsx  eax,al
4154fee8: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4154feec: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4154fef3: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4154fef6: e8 75 26 dc ff                   call   0x41312570
4154fefb: 83 ec 0c                         sub    esp,0xc
4154fefe: f3 0f 7e 43 14                   movq   xmm0,QWORD PTR [ebx+0x14]
4154ff03: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4154ff07: 66 0f fa c1                      psubd  xmm0,xmm1
4154ff0b: 66 0f d6 43 14                   movq   QWORD PTR [ebx+0x14],xmm0
4154ff10: 80 7b 10 00                      cmp    BYTE PTR [ebx+0x10],0x0
4154ff14: 74 09                            je     0x4154ff1f
4154ff16: c6 43 10 00                      mov    BYTE PTR [ebx+0x10],0x0
4154ff1a: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154ff1d: eb 14                            jmp    0x4154ff33
4154ff1f: 8b 0b                            mov    ecx,DWORD PTR [ebx]
4154ff21: 3b 4b 04                         cmp    ecx,DWORD PTR [ebx+0x4]
4154ff24: 0f 84 c5 00 00 00                je     0x4154ffef
4154ff2a: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154ff2d: 41                               inc    ecx
4154ff2e: 89 0b                            mov    DWORD PTR [ebx],ecx
4154ff30: 89 43 0c                         mov    DWORD PTR [ebx+0xc],eax
4154ff33: 83 f8 ff                         cmp    eax,0xffffffff
4154ff36: 74 4d                            je     0x4154ff85
4154ff38: 88 45 e0                         mov    BYTE PTR [ebp-0x20],al
4154ff3b: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4154ff3e: 3b 4b 28                         cmp    ecx,DWORD PTR [ebx+0x28]
4154ff41: 74 07                            je     0x4154ff4a
4154ff43: 88 01                            mov    BYTE PTR [ecx],al
4154ff45: ff 43 24                         inc    DWORD PTR [ebx+0x24]
4154ff48: eb 1b                            jmp    0x4154ff65
4154ff4a: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154ff51: 8d 45 e0                         lea    eax,[ebp-0x20]
4154ff54: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4154ff58: 89 0c 24                         mov    DWORD PTR [esp],ecx
4154ff5b: 89 f9                            mov    ecx,edi
4154ff5d: e8 1e 12 d5 ff                   call   0x412a1180
4154ff62: 83 ec 08                         sub    esp,0x8
4154ff65: 8b 43 0c                         mov    eax,DWORD PTR [ebx+0xc]
4154ff68: 83 f8 0a                         cmp    eax,0xa
4154ff6b: 75 0c                            jne    0x4154ff79
4154ff6d: ff 43 1c                         inc    DWORD PTR [ebx+0x1c]
4154ff70: c7 43 18 00 00 00 00             mov    DWORD PTR [ebx+0x18],0x0
4154ff77: eb 0c                            jmp    0x4154ff85
4154ff79: 8d 48 d0                         lea    ecx,[eax-0x30]
4154ff7c: 83 f9 0a                         cmp    ecx,0xa
4154ff7f: 0f 82 fb fc ff ff                jb     0x4154fc80
4154ff85: c7 43 44 86 8a 17 42             mov    DWORD PTR [ebx+0x44],0x42178a86
4154ff8c: b8 0e 00 00 00                   mov    eax,0xe
4154ff91: e9 d5 fe ff ff                   jmp    0x4154fe6b
4154ff96: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154ff9d: c7 04 24 30 00 00 00             mov    DWORD PTR [esp],0x30
4154ffa4: 89 d9                            mov    ecx,ebx
4154ffa6: e8 d5 7e ff ff                   call   0x41547e80
4154ffab: 83 ec 04                         sub    esp,0x4
4154ffae: be 06 00 00 00                   mov    esi,0x6
4154ffb3: e9 49 f9 ff ff                   jmp    0x4154f901
4154ffb8: be 07 00 00 00                   mov    esi,0x7
4154ffbd: b8 ff ff ff ff                   mov    eax,0xffffffff
4154ffc2: e9 cc fd ff ff                   jmp    0x4154fd93
4154ffc7: b8 ff ff ff ff                   mov    eax,0xffffffff
4154ffcc: e9 5b fc ff ff                   jmp    0x4154fc2c
4154ffd1: b8 ff ff ff ff                   mov    eax,0xffffffff
4154ffd6: e9 68 fa ff ff                   jmp    0x4154fa43
4154ffdb: b8 ff ff ff ff                   mov    eax,0xffffffff
4154ffe0: e9 57 f7 ff ff                   jmp    0x4154f73c
4154ffe5: b8 ff ff ff ff                   mov    eax,0xffffffff
4154ffea: e9 75 f9 ff ff                   jmp    0x4154f964
4154ffef: b8 ff ff ff ff                   mov    eax,0xffffffff
4154fff4: e9 37 ff ff ff                   jmp    0x4154ff30
4154fff9: 0f 1f 80 00 00 00 00             nop    DWORD PTR [eax+0x0]
41550000: 55                               push   ebp
41550001: 83 ec 0c                         sub    esp,0xc
41550004: 83 c5 0c                         add    ebp,0xc
41550007: e8 19 a2 ab 00                   call   0x4200a225
```

## skipWhitespace · 0x41550940

```asm
41550940: 53                               push   ebx
41550941: 57                               push   edi
41550942: 56                               push   esi
41550943: 83 ec 08                         sub    esp,0x8
41550946: 89 ce                            mov    esi,ecx
41550948: a1 00 27 26 42                   mov    eax,ds:0x42262700
4155094d: 31 e0                            xor    eax,esp
4155094f: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
41550953: 8d 79 20                         lea    edi,[ecx+0x20]
41550956: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4155095a: 8d 5c 24 03                      lea    ebx,[esp+0x3]
4155095e: eb 0a                            jmp    0x4155096a
41550960: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
41550963: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
4155096a: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
4155096f: 66 0f fa c1                      psubd  xmm0,xmm1
41550973: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
41550978: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
4155097c: 74 12                            je     0x41550990
4155097e: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41550982: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41550985: 83 f8 ff                         cmp    eax,0xffffffff
41550988: 75 1b                            jne    0x415509a5
4155098a: eb 5a                            jmp    0x415509e6
4155098c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41550990: 8b 0e                            mov    ecx,DWORD PTR [esi]
41550992: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41550995: 74 48                            je     0x415509df
41550997: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4155099a: 41                               inc    ecx
4155099b: 89 0e                            mov    DWORD PTR [esi],ecx
4155099d: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
415509a0: 83 f8 ff                         cmp    eax,0xffffffff
415509a3: 74 41                            je     0x415509e6
415509a5: 88 44 24 03                      mov    BYTE PTR [esp+0x3],al
415509a9: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
415509ac: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
415509af: 74 0f                            je     0x415509c0
415509b1: 88 02                            mov    BYTE PTR [edx],al
415509b3: ff 46 24                         inc    DWORD PTR [esi+0x24]
415509b6: eb 15                            jmp    0x415509cd
415509b8: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
415509c0: 89 f9                            mov    ecx,edi
415509c2: 53                               push   ebx
415509c3: 52                               push   edx
415509c4: e8 b7 07 d5 ff                   call   0x412a1180
415509c9: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
415509cd: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
415509d0: 83 c0 f7                         add    eax,0xfffffff7
415509d3: 83 f8 17                         cmp    eax,0x17
415509d6: 77 0e                            ja     0x415509e6
415509d8: ff 24 85 fc 09 55 41             jmp    DWORD PTR [eax*4+0x415509fc]
415509df: b8 ff ff ff ff                   mov    eax,0xffffffff
415509e4: eb b7                            jmp    0x4155099d
415509e6: 8b 4c 24 04                      mov    ecx,DWORD PTR [esp+0x4]
415509ea: 31 e1                            xor    ecx,esp
415509ec: e8 6b 72 85 00                   call   0x41da7c5c
415509f1: 83 c4 08                         add    esp,0x8
415509f4: 5e                               pop    esi
415509f5: 5f                               pop    edi
415509f6: 5b                               pop    ebx
415509f7: c3                               ret

// VA 0x415509fc · input -> target
//    9 -> 0x4155096a
//   10 -> 0x41550960
//   11 -> 0x415509e6
//   12 -> 0x415509e6
//   13 -> 0x4155096a
//   14 -> 0x415509e6
//   15 -> 0x415509e6
//   16 -> 0x415509e6
//   17 -> 0x415509e6
//   18 -> 0x415509e6
//   19 -> 0x415509e6
//   20 -> 0x415509e6
//   21 -> 0x415509e6
//   22 -> 0x415509e6
//   23 -> 0x415509e6
//   24 -> 0x415509e6
//   25 -> 0x415509e6
//   26 -> 0x415509e6
//   27 -> 0x415509e6
//   28 -> 0x415509e6
//   29 -> 0x415509e6
//   30 -> 0x415509e6
//   31 -> 0x415509e6
//   32 -> 0x4155096a
```

## readHexQuad · 0x41551840

```asm
41551840: 55                               push   ebp
41551841: 53                               push   ebx
41551842: 57                               push   edi
41551843: 56                               push   esi
41551844: 83 ec 20                         sub    esp,0x20
41551847: 89 ce                            mov    esi,ecx
41551849: a1 00 27 26 42                   mov    eax,ds:0x42262700
4155184e: 31 e0                            xor    eax,esp
41551850: 89 44 24 1c                      mov    DWORD PTR [esp+0x1c],eax
41551854: 66 0f 6f 05 d0 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e5d0
4155185c: f3 0f 7f 44 24 0c                movdqu XMMWORD PTR [esp+0xc],xmm0
41551862: 8d 41 20                         lea    eax,[ecx+0x20]
41551865: 89 04 24                         mov    DWORD PTR [esp],eax
41551868: 31 ff                            xor    edi,edi
4155186a: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4155186e: 31 db                            xor    ebx,ebx
41551870: eb 29                            jmp    0x4155189b
41551872: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41551880: 83 c0 c9                         add    eax,0xffffffc9
41551883: 89 c2                            mov    edx,eax
41551885: 8b 4c 24 04                      mov    ecx,DWORD PTR [esp+0x4]
41551889: d3 e2                            shl    edx,cl
4155188b: 01 d3                            add    ebx,edx
4155188d: 83 c7 04                         add    edi,0x4
41551890: 89 dd                            mov    ebp,ebx
41551892: 83 ff 10                         cmp    edi,0x10
41551895: 0f 84 b8 00 00 00                je     0x41551953
4155189b: 8b 54 3c 0c                      mov    edx,DWORD PTR [esp+edi*1+0xc]
4155189f: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
415518a4: 66 0f fa c1                      psubd  xmm0,xmm1
415518a8: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
415518ad: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
415518b1: 74 0d                            je     0x415518c0
415518b3: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
415518b7: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
415518ba: eb 14                            jmp    0x415518d0
415518bc: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
415518c0: 8b 0e                            mov    ecx,DWORD PTR [esi]
415518c2: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
415518c5: 74 7b                            je     0x41551942
415518c7: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
415518ca: 41                               inc    ecx
415518cb: 89 0e                            mov    DWORD PTR [esi],ecx
415518cd: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
415518d0: bd ff ff ff ff                   mov    ebp,0xffffffff
415518d5: 83 f8 ff                         cmp    eax,0xffffffff
415518d8: 74 79                            je     0x41551953
415518da: 89 54 24 04                      mov    DWORD PTR [esp+0x4],edx
415518de: 88 44 24 0b                      mov    BYTE PTR [esp+0xb],al
415518e2: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
415518e5: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
415518e8: 74 16                            je     0x41551900
415518ea: 88 02                            mov    BYTE PTR [edx],al
415518ec: ff 46 24                         inc    DWORD PTR [esi+0x24]
415518ef: eb 21                            jmp    0x41551912
415518f1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41551900: 8b 0c 24                         mov    ecx,DWORD PTR [esp]
41551903: 8d 44 24 0b                      lea    eax,[esp+0xb]
41551907: 50                               push   eax
41551908: 52                               push   edx
41551909: e8 72 f8 d4 ff                   call   0x412a1180
4155190e: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41551912: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41551915: 83 f8 0a                         cmp    eax,0xa
41551918: 74 2f                            je     0x41551949
4155191a: 8d 50 d0                         lea    edx,[eax-0x30]
4155191d: 83 fa 0a                         cmp    edx,0xa
41551920: 0f 82 5f ff ff ff                jb     0x41551885
41551926: 8d 48 bf                         lea    ecx,[eax-0x41]
41551929: 83 f9 05                         cmp    ecx,0x5
4155192c: 0f 86 4e ff ff ff                jbe    0x41551880
41551932: 8d 48 9f                         lea    ecx,[eax-0x61]
41551935: 83 f9 05                         cmp    ecx,0x5
41551938: 77 19                            ja     0x41551953
4155193a: 83 c0 a9                         add    eax,0xffffffa9
4155193d: e9 41 ff ff ff                   jmp    0x41551883
41551942: b8 ff ff ff ff                   mov    eax,0xffffffff
41551947: eb 84                            jmp    0x415518cd
41551949: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
4155194c: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41551953: 8b 4c 24 1c                      mov    ecx,DWORD PTR [esp+0x1c]
41551957: 31 e1                            xor    ecx,esp
41551959: e8 fe 62 85 00                   call   0x41da7c5c
4155195e: 89 e8                            mov    eax,ebp
41551960: 83 c4 20                         add    esp,0x20
41551963: 5e                               pop    esi
41551964: 5f                               pop    edi
41551965: 5b                               pop    ebx
41551966: 5d                               pop    ebp
41551967: c3                               ret
```

## literal · 0x415528c0

```asm
415528c0: 55                               push   ebp
415528c1: 53                               push   ebx
415528c2: 57                               push   edi
415528c3: 56                               push   esi
415528c4: 83 ec 0c                         sub    esp,0xc
415528c7: 8b 74 24 28                      mov    esi,DWORD PTR [esp+0x28]
415528cb: 8b 6c 24 24                      mov    ebp,DWORD PTR [esp+0x24]
415528cf: a1 00 27 26 42                   mov    eax,ds:0x42262700
415528d4: 31 e0                            xor    eax,esp
415528d6: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
415528da: 83 fd 02                         cmp    ebp,0x2
415528dd: 0f 82 c1 00 00 00                jb     0x415529a4
415528e3: 89 cf                            mov    edi,ecx
415528e5: 8b 74 24 20                      mov    esi,DWORD PTR [esp+0x20]
415528e9: 8d 41 20                         lea    eax,[ecx+0x20]
415528ec: 89 04 24                         mov    DWORD PTR [esp],eax
415528ef: bb 01 00 00 00                   mov    ebx,0x1
415528f4: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
415528f8: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41552900: f3 0f 7e 47 14                   movq   xmm0,QWORD PTR [edi+0x14]
41552905: 66 0f fa c1                      psubd  xmm0,xmm1
41552909: 66 0f d6 47 14                   movq   QWORD PTR [edi+0x14],xmm0
4155290e: 80 7f 10 00                      cmp    BYTE PTR [edi+0x10],0x0
41552912: 74 2c                            je     0x41552940
41552914: c6 47 10 00                      mov    BYTE PTR [edi+0x10],0x0
41552918: 8b 47 0c                         mov    eax,DWORD PTR [edi+0xc]
4155291b: 83 f8 ff                         cmp    eax,0xffffffff
4155291e: 74 35                            je     0x41552955
41552920: 88 44 24 07                      mov    BYTE PTR [esp+0x7],al
41552924: 8b 57 24                         mov    edx,DWORD PTR [edi+0x24]
41552927: 3b 57 28                         cmp    edx,DWORD PTR [edi+0x28]
4155292a: 74 34                            je     0x41552960
4155292c: 88 02                            mov    BYTE PTR [edx],al
4155292e: ff 47 24                         inc    DWORD PTR [edi+0x24]
41552931: eb 3f                            jmp    0x41552972
41552933: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41552940: 8b 0f                            mov    ecx,DWORD PTR [edi]
41552942: 3b 4f 04                         cmp    ecx,DWORD PTR [edi+0x4]
41552945: 74 52                            je     0x41552999
41552947: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4155294a: 41                               inc    ecx
4155294b: 89 0f                            mov    DWORD PTR [edi],ecx
4155294d: 89 47 0c                         mov    DWORD PTR [edi+0xc],eax
41552950: 83 f8 ff                         cmp    eax,0xffffffff
41552953: 75 cb                            jne    0x41552920
41552955: b8 ff ff ff ff                   mov    eax,0xffffffff
4155295a: eb 2d                            jmp    0x41552989
4155295c: 0f 1f 40 00                      nop    DWORD PTR [eax+0x0]
41552960: 8b 0c 24                         mov    ecx,DWORD PTR [esp]
41552963: 8d 44 24 07                      lea    eax,[esp+0x7]
41552967: 50                               push   eax
41552968: 52                               push   edx
41552969: e8 12 e8 d4 ff                   call   0x412a1180
4155296e: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552972: 8b 47 0c                         mov    eax,DWORD PTR [edi+0xc]
41552975: 83 f8 0a                         cmp    eax,0xa
41552978: 75 0f                            jne    0x41552989
4155297a: ff 47 1c                         inc    DWORD PTR [edi+0x1c]
4155297d: c7 47 18 00 00 00 00             mov    DWORD PTR [edi+0x18],0x0
41552984: b8 0a 00 00 00                   mov    eax,0xa
41552989: 38 04 1e                         cmp    BYTE PTR [esi+ebx*1],al
4155298c: 75 2d                            jne    0x415529bb
4155298e: 43                               inc    ebx
4155298f: 39 dd                            cmp    ebp,ebx
41552991: 0f 85 69 ff ff ff                jne    0x41552900
41552997: eb 07                            jmp    0x415529a0
41552999: b8 ff ff ff ff                   mov    eax,0xffffffff
4155299e: eb ad                            jmp    0x4155294d
415529a0: 8b 74 24 28                      mov    esi,DWORD PTR [esp+0x28]
415529a4: 8b 4c 24 08                      mov    ecx,DWORD PTR [esp+0x8]
415529a8: 31 e1                            xor    ecx,esp
415529aa: e8 ad 52 85 00                   call   0x41da7c5c
415529af: 89 f0                            mov    eax,esi
415529b1: 83 c4 0c                         add    esp,0xc
415529b4: 5e                               pop    esi
415529b5: 5f                               pop    edi
415529b6: 5b                               pop    ebx
415529b7: 5d                               pop    ebp
415529b8: c2 0c 00                         ret    0xc
415529bb: c7 47 44 58 8c 17 42             mov    DWORD PTR [edi+0x44],0x42178c58
415529c2: be 0e 00 00 00                   mov    esi,0xe
415529c7: eb db                            jmp    0x415529a4
```

## skipComment · 0x41552c10

```asm
41552c10: 55                               push   ebp
41552c11: 53                               push   ebx
41552c12: 57                               push   edi
41552c13: 56                               push   esi
41552c14: 50                               push   eax
41552c15: 89 ce                            mov    esi,ecx
41552c17: f3 0f 7e 41 14                   movq   xmm0,QWORD PTR [ecx+0x14]
41552c1c: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552c20: 66 0f fa c1                      psubd  xmm0,xmm1
41552c24: 66 0f d6 41 14                   movq   QWORD PTR [ecx+0x14],xmm0
41552c29: 80 79 10 00                      cmp    BYTE PTR [ecx+0x10],0x0
41552c2d: 74 11                            je     0x41552c40
41552c2f: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41552c33: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41552c36: 83 f8 ff                         cmp    eax,0xffffffff
41552c39: 75 22                            jne    0x41552c5d
41552c3b: e9 ee 01 00 00                   jmp    0x41552e2e
41552c40: 8b 0e                            mov    ecx,DWORD PTR [esi]
41552c42: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41552c45: 0f 84 a1 02 00 00                je     0x41552eec
41552c4b: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41552c4e: 41                               inc    ecx
41552c4f: 89 0e                            mov    DWORD PTR [esi],ecx
41552c51: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
41552c54: 83 f8 ff                         cmp    eax,0xffffffff
41552c57: 0f 84 d1 01 00 00                je     0x41552e2e
41552c5d: 88 04 24                         mov    BYTE PTR [esp],al
41552c60: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
41552c63: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
41552c66: 74 07                            je     0x41552c6f
41552c68: 88 02                            mov    BYTE PTR [edx],al
41552c6a: ff 46 24                         inc    DWORD PTR [esi+0x24]
41552c6d: eb 0c                            jmp    0x41552c7b
41552c6f: 8d 4e 20                         lea    ecx,[esi+0x20]
41552c72: 89 e0                            mov    eax,esp
41552c74: 50                               push   eax
41552c75: 52                               push   edx
41552c76: e8 05 e5 d4 ff                   call   0x412a1180
41552c7b: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41552c7e: 83 f8 0a                         cmp    eax,0xa
41552c81: 0f 84 9d 01 00 00                je     0x41552e24
41552c87: 83 f8 2f                         cmp    eax,0x2f
41552c8a: 0f 84 aa 01 00 00                je     0x41552e3a
41552c90: 83 f8 2a                         cmp    eax,0x2a
41552c93: 0f 85 95 01 00 00                jne    0x41552e2e
41552c99: 8d 7e 20                         lea    edi,[esi+0x20]
41552c9c: b8 2a 00 00 00                   mov    eax,0x2a
41552ca1: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552ca5: 8d 5c 24 02                      lea    ebx,[esp+0x2]
41552ca9: 8d 6c 24 03                      lea    ebp,[esp+0x3]
41552cad: eb 10                            jmp    0x41552cbf
41552caf: 90                               nop
41552cb0: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
41552cb3: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41552cba: b8 0a 00 00 00                   mov    eax,0xa
41552cbf: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
41552cc4: 66 0f fa c1                      psubd  xmm0,xmm1
41552cc8: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
41552ccd: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
41552cd1: 74 1d                            je     0x41552cf0
41552cd3: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41552cd7: 83 f8 ff                         cmp    eax,0xffffffff
41552cda: 75 31                            jne    0x41552d0d
41552cdc: e9 ef 01 00 00                   jmp    0x41552ed0
41552ce1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41552cf0: 8b 0e                            mov    ecx,DWORD PTR [esi]
41552cf2: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41552cf5: 0f 84 11 01 00 00                je     0x41552e0c
41552cfb: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41552cfe: 41                               inc    ecx
41552cff: 89 0e                            mov    DWORD PTR [esi],ecx
41552d01: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
41552d04: 83 f8 ff                         cmp    eax,0xffffffff
41552d07: 0f 84 c3 01 00 00                je     0x41552ed0
41552d0d: 88 44 24 02                      mov    BYTE PTR [esp+0x2],al
41552d11: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
41552d14: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
41552d17: 74 07                            je     0x41552d20
41552d19: 88 02                            mov    BYTE PTR [edx],al
41552d1b: ff 46 24                         inc    DWORD PTR [esi+0x24]
41552d1e: eb 0d                            jmp    0x41552d2d
41552d20: 89 f9                            mov    ecx,edi
41552d22: 53                               push   ebx
41552d23: 52                               push   edx
41552d24: e8 57 e4 d4 ff                   call   0x412a1180
41552d29: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552d2d: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41552d30: 83 f8 0a                         cmp    eax,0xa
41552d33: 0f 84 77 ff ff ff                je     0x41552cb0
41552d39: 83 f8 2a                         cmp    eax,0x2a
41552d3c: 74 12                            je     0x41552d50
41552d3e: 8d 48 01                         lea    ecx,[eax+0x1]
41552d41: 83 f9 02                         cmp    ecx,0x2
41552d44: 0f 83 75 ff ff ff                jae    0x41552cbf
41552d4a: e9 81 01 00 00                   jmp    0x41552ed0
41552d4f: 90                               nop
41552d50: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
41552d53: 8b 46 18                         mov    eax,DWORD PTR [esi+0x18]
41552d56: 42                               inc    edx
41552d57: 89 56 14                         mov    DWORD PTR [esi+0x14],edx
41552d5a: 40                               inc    eax
41552d5b: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
41552d5e: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
41552d62: 74 08                            je     0x41552d6c
41552d64: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41552d68: b0 2a                            mov    al,0x2a
41552d6a: eb 14                            jmp    0x41552d80
41552d6c: 8b 0e                            mov    ecx,DWORD PTR [esi]
41552d6e: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41552d71: 0f 84 9f 00 00 00                je     0x41552e16
41552d77: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41552d7a: 41                               inc    ecx
41552d7b: 89 0e                            mov    DWORD PTR [esi],ecx
41552d7d: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
41552d80: 88 44 24 03                      mov    BYTE PTR [esp+0x3],al
41552d84: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
41552d87: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
41552d8a: 74 07                            je     0x41552d93
41552d8c: 88 02                            mov    BYTE PTR [edx],al
41552d8e: ff 46 24                         inc    DWORD PTR [esi+0x24]
41552d91: eb 0d                            jmp    0x41552da0
41552d93: 89 f9                            mov    ecx,edi
41552d95: 55                               push   ebp
41552d96: 52                               push   edx
41552d97: e8 e4 e3 d4 ff                   call   0x412a1180
41552d9c: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552da0: 8b 4e 0c                         mov    ecx,DWORD PTR [esi+0xc]
41552da3: 83 f9 0a                         cmp    ecx,0xa
41552da6: 74 21                            je     0x41552dc9
41552da8: 83 f9 2f                         cmp    ecx,0x2f
41552dab: 0f 84 1b 01 00 00                je     0x41552ecc
41552db1: 8b 56 14                         mov    edx,DWORD PTR [esi+0x14]
41552db4: 8b 46 18                         mov    eax,DWORD PTR [esi+0x18]
41552db7: c6 46 10 01                      mov    BYTE PTR [esi+0x10],0x1
41552dbb: 4a                               dec    edx
41552dbc: 89 56 14                         mov    DWORD PTR [esi+0x14],edx
41552dbf: 85 c0                            test   eax,eax
41552dc1: 74 40                            je     0x41552e03
41552dc3: 48                               dec    eax
41552dc4: 89 46 18                         mov    DWORD PTR [esi+0x18],eax
41552dc7: eb 22                            jmp    0x41552deb
41552dc9: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
41552dcc: 40                               inc    eax
41552dcd: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
41552dd0: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41552dd7: c6 46 10 01                      mov    BYTE PTR [esi+0x10],0x1
41552ddb: ff 4e 14                         dec    DWORD PTR [esi+0x14]
41552dde: b9 0a 00 00 00                   mov    ecx,0xa
41552de3: 85 c0                            test   eax,eax
41552de5: 74 04                            je     0x41552deb
41552de7: 48                               dec    eax
41552de8: 89 46 1c                         mov    DWORD PTR [esi+0x1c],eax
41552deb: b8 ff ff ff ff                   mov    eax,0xffffffff
41552df0: 83 f9 ff                         cmp    ecx,0xffffffff
41552df3: 0f 84 c6 fe ff ff                je     0x41552cbf
41552df9: ff 4e 24                         dec    DWORD PTR [esi+0x24]
41552dfc: 89 c8                            mov    eax,ecx
41552dfe: e9 bc fe ff ff                   jmp    0x41552cbf
41552e03: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
41552e06: 85 c0                            test   eax,eax
41552e08: 75 dd                            jne    0x41552de7
41552e0a: eb df                            jmp    0x41552deb
41552e0c: b8 ff ff ff ff                   mov    eax,0xffffffff
41552e11: e9 eb fe ff ff                   jmp    0x41552d01
41552e16: c7 46 0c ff ff ff ff             mov    DWORD PTR [esi+0xc],0xffffffff
41552e1d: b9 ff ff ff ff                   mov    ecx,0xffffffff
41552e22: eb 93                            jmp    0x41552db7
41552e24: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
41552e27: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41552e2e: c7 46 44 e5 b8 17 42             mov    DWORD PTR [esi+0x44],0x4217b8e5
41552e35: e9 9d 00 00 00                   jmp    0x41552ed7
41552e3a: 8d 7e 20                         lea    edi,[esi+0x20]
41552e3d: b8 2f 00 00 00                   mov    eax,0x2f
41552e42: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552e46: 8d 5c 24 01                      lea    ebx,[esp+0x1]
41552e4a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
41552e50: f3 0f 7e 46 14                   movq   xmm0,QWORD PTR [esi+0x14]
41552e55: 66 0f fa c1                      psubd  xmm0,xmm1
41552e59: 66 0f d6 46 14                   movq   QWORD PTR [esi+0x14],xmm0
41552e5e: 80 7e 10 00                      cmp    BYTE PTR [esi+0x10],0x0
41552e62: 74 0c                            je     0x41552e70
41552e64: c6 46 10 00                      mov    BYTE PTR [esi+0x10],0x0
41552e68: eb 16                            jmp    0x41552e80
41552e6a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
41552e70: 8b 0e                            mov    ecx,DWORD PTR [esi]
41552e72: 3b 4e 04                         cmp    ecx,DWORD PTR [esi+0x4]
41552e75: 74 6a                            je     0x41552ee1
41552e77: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41552e7a: 41                               inc    ecx
41552e7b: 89 0e                            mov    DWORD PTR [esi],ecx
41552e7d: 89 46 0c                         mov    DWORD PTR [esi+0xc],eax
41552e80: 88 44 24 01                      mov    BYTE PTR [esp+0x1],al
41552e84: 8b 56 24                         mov    edx,DWORD PTR [esi+0x24]
41552e87: 3b 56 28                         cmp    edx,DWORD PTR [esi+0x28]
41552e8a: 74 14                            je     0x41552ea0
41552e8c: 88 02                            mov    BYTE PTR [edx],al
41552e8e: ff 46 24                         inc    DWORD PTR [esi+0x24]
41552e91: eb 1a                            jmp    0x41552ead
41552e93: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41552ea0: 89 f9                            mov    ecx,edi
41552ea2: 53                               push   ebx
41552ea3: 52                               push   edx
41552ea4: e8 d7 e2 d4 ff                   call   0x412a1180
41552ea9: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
41552ead: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
41552eb0: 8d 48 01                         lea    ecx,[eax+0x1]
41552eb3: 83 f9 02                         cmp    ecx,0x2
41552eb6: 72 14                            jb     0x41552ecc
41552eb8: 83 f8 0d                         cmp    eax,0xd
41552ebb: 74 0f                            je     0x41552ecc
41552ebd: 83 f8 0a                         cmp    eax,0xa
41552ec0: 75 8e                            jne    0x41552e50
41552ec2: ff 46 1c                         inc    DWORD PTR [esi+0x1c]
41552ec5: c7 46 18 00 00 00 00             mov    DWORD PTR [esi+0x18],0x0
41552ecc: b0 01                            mov    al,0x1
41552ece: eb 09                            jmp    0x41552ed9
41552ed0: c7 46 44 bf b8 17 42             mov    DWORD PTR [esi+0x44],0x4217b8bf
41552ed7: 31 c0                            xor    eax,eax
41552ed9: 83 c4 04                         add    esp,0x4
41552edc: 5e                               pop    esi
41552edd: 5f                               pop    edi
41552ede: 5b                               pop    ebx
41552edf: 5d                               pop    ebp
41552ee0: c3                               ret
41552ee1: c7 46 0c ff ff ff ff             mov    DWORD PTR [esi+0xc],0xffffffff
41552ee8: b0 01                            mov    al,0x1
41552eea: eb ed                            jmp    0x41552ed9
41552eec: b8 ff ff ff ff                   mov    eax,0xffffffff
41552ef1: e9 5b fd ff ff                   jmp    0x41552c51
```

## readDocumentString · 0x4158c8b0

```asm
4158c8b0: 55                               push   ebp
4158c8b1: 89 e5                            mov    ebp,esp
4158c8b3: 53                               push   ebx
4158c8b4: 57                               push   edi
4158c8b5: 56                               push   esi
4158c8b6: 83 ec 44                         sub    esp,0x44
4158c8b9: 89 ca                            mov    edx,ecx
4158c8bb: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4158c8be: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158c8c5: 8d 45 e8                         lea    eax,[ebp-0x18]
4158c8c8: c7 45 ec 50 01 59 41             mov    DWORD PTR [ebp-0x14],0x41590150
4158c8cf: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158c8d6: 89 4d e8                         mov    DWORD PTR [ebp-0x18],ecx
4158c8d9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158c8df: 8d 42 2c                         lea    eax,[edx+0x2c]
4158c8e2: 83 7a 40 10                      cmp    DWORD PTR [edx+0x40],0x10
4158c8e6: 89 45 dc                         mov    DWORD PTR [ebp-0x24],eax
4158c8e9: 72 03                            jb     0x4158c8ee
4158c8eb: 8b 42 2c                         mov    eax,DWORD PTR [edx+0x2c]
4158c8ee: c7 42 3c 00 00 00 00             mov    DWORD PTR [edx+0x3c],0x0
4158c8f5: c6 00 00                         mov    BYTE PTR [eax],0x0
4158c8f8: 8b 42 20                         mov    eax,DWORD PTR [edx+0x20]
4158c8fb: 3b 42 24                         cmp    eax,DWORD PTR [edx+0x24]
4158c8fe: 74 03                            je     0x4158c903
4158c900: 89 42 24                         mov    DWORD PTR [edx+0x24],eax
4158c903: 8d 4a 20                         lea    ecx,[edx+0x20]
4158c906: 0f b6 5a 0c                      movzx  ebx,BYTE PTR [edx+0xc]
4158c90a: 88 5d c4                         mov    BYTE PTR [ebp-0x3c],bl
4158c90d: 8d 7d c4                         lea    edi,[ebp-0x3c]
4158c910: 3b 42 28                         cmp    eax,DWORD PTR [edx+0x28]
4158c913: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
4158c916: 89 4d bc                         mov    DWORD PTR [ebp-0x44],ecx
4158c919: 74 07                            je     0x4158c922
4158c91b: 88 18                            mov    BYTE PTR [eax],bl
4158c91d: ff 42 24                         inc    DWORD PTR [edx+0x24]
4158c920: eb 1c                            jmp    0x4158c93e
4158c922: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4158c929: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4158c92d: 89 04 24                         mov    DWORD PTR [esp],eax
4158c930: e8 4b 48 d1 ff                   call   0x412a1180
4158c935: 83 ec 08                         sub    esp,0x8
4158c938: 8d 7d c4                         lea    edi,[ebp-0x3c]
4158c93b: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158c93e: 8d 5d cc                         lea    ebx,[ebp-0x34]
4158c941: eb 3a                            jmp    0x4158c97d
4158c943: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4158c950: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158c957: 0f b6 4d c4                      movzx  ecx,BYTE PTR [ebp-0x3c]
4158c95b: 88 4c 24 04                      mov    BYTE PTR [esp+0x4],cl
4158c95f: 0f be c0                         movsx  eax,al
4158c962: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4158c966: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4158c96d: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4158c970: e8 fb 5b d8 ff                   call   0x41312570
4158c975: 83 ec 0c                         sub    esp,0xc
4158c978: 89 fa                            mov    edx,edi
4158c97a: 8d 7d c4                         lea    edi,[ebp-0x3c]
4158c97d: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
4158c982: 66 0f fa 05 80 d0 06 42          psubd  xmm0,XMMWORD PTR ds:0x4206d080
4158c98a: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
4158c98f: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
4158c993: 74 0b                            je     0x4158c9a0
4158c995: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
4158c999: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158c99c: eb 16                            jmp    0x4158c9b4
4158c99e: 66 90                            xchg   ax,ax
4158c9a0: 8b 0a                            mov    ecx,DWORD PTR [edx]
4158c9a2: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
4158c9a5: 0f 84 02 05 00 00                je     0x4158cead
4158c9ab: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4158c9ae: 41                               inc    ecx
4158c9af: 89 0a                            mov    DWORD PTR [edx],ecx
4158c9b1: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
4158c9b4: be a3 91 17 42                   mov    esi,0x421791a3
4158c9b9: 83 f8 ff                         cmp    eax,0xffffffff
4158c9bc: 0f 84 c6 06 00 00                je     0x4158d088
4158c9c2: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
4158c9c5: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
4158c9c8: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
4158c9cb: 74 13                            je     0x4158c9e0
4158c9cd: 88 01                            mov    BYTE PTR [ecx],al
4158c9cf: ff 42 24                         inc    DWORD PTR [edx+0x24]
4158c9d2: eb 28                            jmp    0x4158c9fc
4158c9d4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4158c9e0: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158c9e7: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4158c9eb: 89 0c 24                         mov    DWORD PTR [esp],ecx
4158c9ee: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
4158c9f1: e8 8a 47 d1 ff                   call   0x412a1180
4158c9f6: 83 ec 08                         sub    esp,0x8
4158c9f9: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158c9fc: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158c9ff: 83 f8 0a                         cmp    eax,0xa
4158ca02: 0f 84 71 06 00 00                je     0x4158d079
4158ca08: 8d 48 01                         lea    ecx,[eax+0x1]
4158ca0b: 81 f9 f5 00 00 00                cmp    ecx,0xf5
4158ca11: 0f 87 c7 07 00 00                ja     0x4158d1de
4158ca17: ff 24 8d 50 d2 58 41             jmp    DWORD PTR [ecx*4+0x4158d250]
4158ca1e: 8b 4a 3c                         mov    ecx,DWORD PTR [edx+0x3c]
4158ca21: 89 d7                            mov    edi,edx
4158ca23: 8b 52 40                         mov    edx,DWORD PTR [edx+0x40]
4158ca26: 39 d1                            cmp    ecx,edx
4158ca28: 0f 83 22 ff ff ff                jae    0x4158c950
4158ca2e: 8d 71 01                         lea    esi,[ecx+0x1]
4158ca31: 89 77 3c                         mov    DWORD PTR [edi+0x3c],esi
4158ca34: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4158ca37: 83 fa 10                         cmp    edx,0x10
4158ca3a: 89 fa                            mov    edx,edi
4158ca3c: 72 03                            jb     0x4158ca41
4158ca3e: 8b 72 2c                         mov    esi,DWORD PTR [edx+0x2c]
4158ca41: 88 04 0e                         mov    BYTE PTR [esi+ecx*1],al
4158ca44: c6 44 0e 01 00                   mov    BYTE PTR [esi+ecx*1+0x1],0x0
4158ca49: 8d 7d c4                         lea    edi,[ebp-0x3c]
4158ca4c: e9 2c ff ff ff                   jmp    0x4158c97d
4158ca51: c7 45 c4 80 00 00 00             mov    DWORD PTR [ebp-0x3c],0x80
4158ca58: c7 45 c8 bf 00 00 00             mov    DWORD PTR [ebp-0x38],0xbf
4158ca5f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158ca66: 89 5c 24 04                      mov    DWORD PTR [esp+0x4],ebx
4158ca6a: eb 6f                            jmp    0x4158cadb
4158ca6c: 66 0f 6f 05 80 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e580
4158ca74: f3 0f 7f 45 c4                   movdqu XMMWORD PTR [ebp-0x3c],xmm0
4158ca79: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158ca80: 8d 45 d4                         lea    eax,[ebp-0x2c]
4158ca83: eb 52                            jmp    0x4158cad7
4158ca85: f2 0f 10 05 cc 01 0a 42          movsd  xmm0,QWORD PTR ds:0x420a01cc
4158ca8d: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
4158ca92: f3 0f 6f 05 bc 01 0a 42          movdqu xmm0,XMMWORD PTR ds:0x420a01bc
4158ca9a: eb 2c                            jmp    0x4158cac8
4158ca9c: f2 0f 10 05 b4 01 0a 42          movsd  xmm0,QWORD PTR ds:0x420a01b4
4158caa4: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
4158caa9: f3 0f 6f 05 a4 01 0a 42          movdqu xmm0,XMMWORD PTR ds:0x420a01a4
4158cab1: eb 15                            jmp    0x4158cac8
4158cab3: f2 0f 10 05 bc 02 0a 42          movsd  xmm0,QWORD PTR ds:0x420a02bc
4158cabb: f2 0f 11 45 d4                   movsd  QWORD PTR [ebp-0x2c],xmm0
4158cac0: f3 0f 6f 05 ac 02 0a 42          movdqu xmm0,XMMWORD PTR ds:0x420a02ac
4158cac8: f3 0f 7f 45 c4                   movdqu XMMWORD PTR [ebp-0x3c],xmm0
4158cacd: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cad4: 8d 45 dc                         lea    eax,[ebp-0x24]
4158cad7: 89 44 24 04                      mov    DWORD PTR [esp+0x4],eax
4158cadb: 89 3c 24                         mov    DWORD PTR [esp],edi
4158cade: 89 d1                            mov    ecx,edx
4158cae0: e8 db e7 fb ff                   call   0x4154b2c0
4158cae5: 83 ec 08                         sub    esp,0x8
4158cae8: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158caeb: 84 c0                            test   al,al
4158caed: 0f 85 8a fe ff ff                jne    0x4158c97d
4158caf3: e9 93 05 00 00                   jmp    0x4158d08b
4158caf8: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
4158cafd: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4158cb01: 66 0f fa c1                      psubd  xmm0,xmm1
4158cb05: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
4158cb0a: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
4158cb0e: 74 22                            je     0x4158cb32
4158cb10: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
4158cb14: b0 5c                            mov    al,0x5c
4158cb16: eb 2e                            jmp    0x4158cb46
4158cb18: 66 0f 6f 05 70 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e570
4158cb20: e9 4f ff ff ff                   jmp    0x4158ca74
4158cb25: 66 0f 6f 05 90 e5 09 42          movdqa xmm0,XMMWORD PTR ds:0x4209e590
4158cb2d: e9 42 ff ff ff                   jmp    0x4158ca74
4158cb32: 8b 0a                            mov    ecx,DWORD PTR [edx]
4158cb34: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
4158cb37: 0f 84 c3 06 00 00                je     0x4158d200
4158cb3d: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4158cb40: 41                               inc    ecx
4158cb41: 89 0a                            mov    DWORD PTR [edx],ecx
4158cb43: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
4158cb46: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
4158cb49: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
4158cb4c: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
4158cb4f: 74 07                            je     0x4158cb58
4158cb51: 88 01                            mov    BYTE PTR [ecx],al
4158cb53: ff 42 24                         inc    DWORD PTR [edx+0x24]
4158cb56: eb 1c                            jmp    0x4158cb74
4158cb58: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cb5f: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4158cb63: 89 0c 24                         mov    DWORD PTR [esp],ecx
4158cb66: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
4158cb69: e8 12 46 d1 ff                   call   0x412a1180
4158cb6e: 83 ec 08                         sub    esp,0x8
4158cb71: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cb74: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158cb77: be 47 8d 17 42                   mov    esi,0x42178d47
4158cb7c: 8d 48 de                         lea    ecx,[eax-0x22]
4158cb7f: 83 f9 53                         cmp    ecx,0x53
4158cb82: 0f 87 60 06 00 00                ja     0x4158d1e8
4158cb88: ff 24 8d 28 d6 58 41             jmp    DWORD PTR [ecx*4+0x4158d628]
4158cb8f: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cb92: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cb95: 39 c8                            cmp    eax,ecx
4158cb97: 89 d6                            mov    esi,edx
4158cb99: 0f 83 14 02 00 00                jae    0x4158cdb3
4158cb9f: 8d 50 01                         lea    edx,[eax+0x1]
4158cba2: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cba5: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cba8: 83 f9 10                         cmp    ecx,0x10
4158cbab: 72 06                            jb     0x4158cbb3
4158cbad: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cbb0: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cbb3: 66 c7 04 02 22 00                mov    WORD PTR [edx+eax*1],0x22
4158cbb9: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cbbc: e9 bc fd ff ff                   jmp    0x4158c97d
4158cbc1: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cbc4: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cbc7: 39 c8                            cmp    eax,ecx
4158cbc9: 89 d6                            mov    esi,edx
4158cbcb: 0f 83 aa 01 00 00                jae    0x4158cd7b
4158cbd1: 8d 50 01                         lea    edx,[eax+0x1]
4158cbd4: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cbd7: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cbda: 83 f9 10                         cmp    ecx,0x10
4158cbdd: 72 06                            jb     0x4158cbe5
4158cbdf: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cbe2: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cbe5: 66 c7 04 02 2f 00                mov    WORD PTR [edx+eax*1],0x2f
4158cbeb: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cbee: e9 8a fd ff ff                   jmp    0x4158c97d
4158cbf3: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cbf6: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cbf9: 39 c8                            cmp    eax,ecx
4158cbfb: 89 d6                            mov    esi,edx
4158cbfd: 0f 83 94 01 00 00                jae    0x4158cd97
4158cc03: 8d 50 01                         lea    edx,[eax+0x1]
4158cc06: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cc09: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cc0c: 83 f9 10                         cmp    ecx,0x10
4158cc0f: 72 06                            jb     0x4158cc17
4158cc11: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cc14: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cc17: 66 c7 04 02 09 00                mov    WORD PTR [edx+eax*1],0x9
4158cc1d: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cc20: e9 58 fd ff ff                   jmp    0x4158c97d
4158cc25: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cc28: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cc2b: 39 c8                            cmp    eax,ecx
4158cc2d: 89 d6                            mov    esi,edx
4158cc2f: 0f 83 97 01 00 00                jae    0x4158cdcc
4158cc35: 8d 50 01                         lea    edx,[eax+0x1]
4158cc38: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cc3b: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cc3e: 83 f9 10                         cmp    ecx,0x10
4158cc41: 72 06                            jb     0x4158cc49
4158cc43: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cc46: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cc49: 66 c7 04 02 5c 00                mov    WORD PTR [edx+eax*1],0x5c
4158cc4f: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cc52: e9 26 fd ff ff                   jmp    0x4158c97d
4158cc57: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cc5a: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cc5d: 39 c8                            cmp    eax,ecx
4158cc5f: 89 d6                            mov    esi,edx
4158cc61: 0f 83 7e 01 00 00                jae    0x4158cde5
4158cc67: 8d 50 01                         lea    edx,[eax+0x1]
4158cc6a: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cc6d: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cc70: 83 f9 10                         cmp    ecx,0x10
4158cc73: 72 06                            jb     0x4158cc7b
4158cc75: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cc78: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cc7b: 66 c7 04 02 0c 00                mov    WORD PTR [edx+eax*1],0xc
4158cc81: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cc84: e9 f4 fc ff ff                   jmp    0x4158c97d
4158cc89: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158cc8c: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158cc8f: 39 c8                            cmp    eax,ecx
4158cc91: 89 d6                            mov    esi,edx
4158cc93: 0f 83 65 01 00 00                jae    0x4158cdfe
4158cc99: 8d 50 01                         lea    edx,[eax+0x1]
4158cc9c: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cc9f: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cca2: 83 f9 10                         cmp    ecx,0x10
4158cca5: 72 06                            jb     0x4158ccad
4158cca7: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158ccaa: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158ccad: 66 c7 04 02 08 00                mov    WORD PTR [edx+eax*1],0x8
4158ccb3: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158ccb6: e9 c2 fc ff ff                   jmp    0x4158c97d
4158ccbb: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158ccbe: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158ccc1: 39 c8                            cmp    eax,ecx
4158ccc3: 89 d6                            mov    esi,edx
4158ccc5: 0f 83 4c 01 00 00                jae    0x4158ce17
4158cccb: 8d 50 01                         lea    edx,[eax+0x1]
4158ccce: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158ccd1: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158ccd4: 83 f9 10                         cmp    ecx,0x10
4158ccd7: 72 06                            jb     0x4158ccdf
4158ccd9: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158ccdc: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158ccdf: 66 c7 04 02 0a 00                mov    WORD PTR [edx+eax*1],0xa
4158cce5: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cce8: e9 90 fc ff ff                   jmp    0x4158c97d
4158cced: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158ccf0: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158ccf3: 39 c8                            cmp    eax,ecx
4158ccf5: 89 d6                            mov    esi,edx
4158ccf7: 0f 83 33 01 00 00                jae    0x4158ce30
4158ccfd: 8d 50 01                         lea    edx,[eax+0x1]
4158cd00: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158cd03: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158cd06: 83 f9 10                         cmp    ecx,0x10
4158cd09: 72 06                            jb     0x4158cd11
4158cd0b: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158cd0e: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158cd11: 66 c7 04 02 0d 00                mov    WORD PTR [edx+eax*1],0xd
4158cd17: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cd1a: e9 5e fc ff ff                   jmp    0x4158c97d
4158cd1f: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cd26: 89 d1                            mov    ecx,edx
4158cd28: e8 13 4b fc ff                   call   0x41551840
4158cd2d: be f9 7c 17 42                   mov    esi,0x42177cf9
4158cd32: 83 f8 ff                         cmp    eax,0xffffffff
4158cd35: 0f 84 d6 04 00 00                je     0x4158d211
4158cd3b: 89 c1                            mov    ecx,eax
4158cd3d: 25 00 fc ff ff                   and    eax,0xfffffc00
4158cd42: 3d 00 d8 00 00                   cmp    eax,0xd800
4158cd47: 0f 85 13 01 00 00                jne    0x4158ce60
4158cd4d: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cd50: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
4158cd55: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4158cd59: 66 0f fa c1                      psubd  xmm0,xmm1
4158cd5d: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
4158cd62: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
4158cd66: 89 4d c0                         mov    DWORD PTR [ebp-0x40],ecx
4158cd69: 0f 84 6a 01 00 00                je     0x4158ced9
4158cd6f: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
4158cd73: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158cd76: e9 72 01 00 00                   jmp    0x4158ceed
4158cd7b: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cd82: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cd86: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cd8a: c7 44 24 08 2f 00 00 00          mov    DWORD PTR [esp+0x8],0x2f
4158cd92: e9 b0 00 00 00                   jmp    0x4158ce47
4158cd97: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cd9e: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cda2: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cda6: c7 44 24 08 09 00 00 00          mov    DWORD PTR [esp+0x8],0x9
4158cdae: e9 94 00 00 00                   jmp    0x4158ce47
4158cdb3: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cdba: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cdbe: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cdc2: c7 44 24 08 22 00 00 00          mov    DWORD PTR [esp+0x8],0x22
4158cdca: eb 7b                            jmp    0x4158ce47
4158cdcc: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cdd3: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cdd7: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cddb: c7 44 24 08 5c 00 00 00          mov    DWORD PTR [esp+0x8],0x5c
4158cde3: eb 62                            jmp    0x4158ce47
4158cde5: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158cdec: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cdf0: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cdf4: c7 44 24 08 0c 00 00 00          mov    DWORD PTR [esp+0x8],0xc
4158cdfc: eb 49                            jmp    0x4158ce47
4158cdfe: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158ce05: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158ce09: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158ce0d: c7 44 24 08 08 00 00 00          mov    DWORD PTR [esp+0x8],0x8
4158ce15: eb 30                            jmp    0x4158ce47
4158ce17: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158ce1e: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158ce22: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158ce26: c7 44 24 08 0a 00 00 00          mov    DWORD PTR [esp+0x8],0xa
4158ce2e: eb 17                            jmp    0x4158ce47
4158ce30: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4158ce37: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158ce3b: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158ce3f: c7 44 24 08 0d 00 00 00          mov    DWORD PTR [esp+0x8],0xd
4158ce47: c7 04 24 01 00 00 00             mov    DWORD PTR [esp],0x1
4158ce4e: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
4158ce51: e8 1a 57 d8 ff                   call   0x41312570
4158ce56: 83 ec 0c                         sub    esp,0xc
4158ce59: 89 f2                            mov    edx,esi
4158ce5b: e9 1d fb ff ff                   jmp    0x4158c97d
4158ce60: 3d 00 dc 00 00                   cmp    eax,0xdc00
4158ce65: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158ce68: 0f 84 ab 03 00 00                je     0x4158d219
4158ce6e: 83 f9 7f                         cmp    ecx,0x7f
4158ce71: 7f 44                            jg     0x4158ceb7
4158ce73: 89 4d c0                         mov    DWORD PTR [ebp-0x40],ecx
4158ce76: 8b 42 3c                         mov    eax,DWORD PTR [edx+0x3c]
4158ce79: 8b 4a 40                         mov    ecx,DWORD PTR [edx+0x40]
4158ce7c: 39 c8                            cmp    eax,ecx
4158ce7e: 89 d6                            mov    esi,edx
4158ce80: 0f 83 c3 00 00 00                jae    0x4158cf49
4158ce86: 8d 50 01                         lea    edx,[eax+0x1]
4158ce89: 89 56 3c                         mov    DWORD PTR [esi+0x3c],edx
4158ce8c: 8b 55 dc                         mov    edx,DWORD PTR [ebp-0x24]
4158ce8f: 83 f9 10                         cmp    ecx,0x10
4158ce92: 72 06                            jb     0x4158ce9a
4158ce94: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158ce97: 8b 51 2c                         mov    edx,DWORD PTR [ecx+0x2c]
4158ce9a: 8b 4d c0                         mov    ecx,DWORD PTR [ebp-0x40]
4158ce9d: 88 0c 02                         mov    BYTE PTR [edx+eax*1],cl
4158cea0: c6 44 02 01 00                   mov    BYTE PTR [edx+eax*1+0x1],0x0
4158cea5: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cea8: e9 d0 fa ff ff                   jmp    0x4158c97d
4158cead: b8 ff ff ff ff                   mov    eax,0xffffffff
4158ceb2: e9 fa fa ff ff                   jmp    0x4158c9b1
4158ceb7: 81 f9 ff 07 00 00                cmp    ecx,0x7ff
4158cebd: 0f 87 9b 00 00 00                ja     0x4158cf5e
4158cec3: 89 c8                            mov    eax,ecx
4158cec5: c1 e8 06                         shr    eax,0x6
4158cec8: 0d c0 00 00 00                   or     eax,0xc0
4158cecd: 89 04 24                         mov    DWORD PTR [esp],eax
4158ced0: 89 ce                            mov    esi,ecx
4158ced2: 89 d1                            mov    ecx,edx
4158ced4: e9 6f 01 00 00                   jmp    0x4158d048
4158ced9: 8b 0a                            mov    ecx,DWORD PTR [edx]
4158cedb: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
4158cede: 0f 84 8b 01 00 00                je     0x4158d06f
4158cee4: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4158cee7: 41                               inc    ecx
4158cee8: 89 0a                            mov    DWORD PTR [edx],ecx
4158ceea: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
4158ceed: 83 f8 ff                         cmp    eax,0xffffffff
4158cef0: 0f 84 34 03 00 00                je     0x4158d22a
4158cef6: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
4158cef9: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
4158cefc: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
4158ceff: 74 07                            je     0x4158cf08
4158cf01: 88 01                            mov    BYTE PTR [ecx],al
4158cf03: ff 42 24                         inc    DWORD PTR [edx+0x24]
4158cf06: eb 15                            jmp    0x4158cf1d
4158cf08: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4158cf0c: 89 0c 24                         mov    DWORD PTR [esp],ecx
4158cf0f: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
4158cf12: e8 69 42 d1 ff                   call   0x412a1180
4158cf17: 83 ec 08                         sub    esp,0x8
4158cf1a: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cf1d: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158cf20: 83 f8 5c                         cmp    eax,0x5c
4158cf23: 0f 85 79 01 00 00                jne    0x4158d0a2
4158cf29: f3 0f 7e 42 14                   movq   xmm0,QWORD PTR [edx+0x14]
4158cf2e: 66 0f 76 c9                      pcmpeqd xmm1,xmm1
4158cf32: 66 0f fa c1                      psubd  xmm0,xmm1
4158cf36: 66 0f d6 42 14                   movq   QWORD PTR [edx+0x14],xmm0
4158cf3b: 80 7a 10 00                      cmp    BYTE PTR [edx+0x10],0x0
4158cf3f: 74 3f                            je     0x4158cf80
4158cf41: c6 42 10 00                      mov    BYTE PTR [edx+0x10],0x0
4158cf45: b0 5c                            mov    al,0x5c
4158cf47: eb 4b                            jmp    0x4158cf94
4158cf49: 0f b6 45 c4                      movzx  eax,BYTE PTR [ebp-0x3c]
4158cf4d: 88 44 24 04                      mov    BYTE PTR [esp+0x4],al
4158cf51: 0f be 45 c0                      movsx  eax,BYTE PTR [ebp-0x40]
4158cf55: 89 44 24 08                      mov    DWORD PTR [esp+0x8],eax
4158cf59: e9 e9 fe ff ff                   jmp    0x4158ce47
4158cf5e: 81 f9 ff ff 00 00                cmp    ecx,0xffff
4158cf64: 0f 87 97 00 00 00                ja     0x4158d001
4158cf6a: 89 c8                            mov    eax,ecx
4158cf6c: c1 e8 0c                         shr    eax,0xc
4158cf6f: 0d e0 00 00 00                   or     eax,0xe0
4158cf74: 89 04 24                         mov    DWORD PTR [esp],eax
4158cf77: 89 ce                            mov    esi,ecx
4158cf79: 89 d1                            mov    ecx,edx
4158cf7b: e9 ad 00 00 00                   jmp    0x4158d02d
4158cf80: 8b 0a                            mov    ecx,DWORD PTR [edx]
4158cf82: 3b 4a 04                         cmp    ecx,DWORD PTR [edx+0x4]
4158cf85: 0f 84 98 02 00 00                je     0x4158d223
4158cf8b: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4158cf8e: 41                               inc    ecx
4158cf8f: 89 0a                            mov    DWORD PTR [edx],ecx
4158cf91: 89 42 0c                         mov    DWORD PTR [edx+0xc],eax
4158cf94: 88 45 c4                         mov    BYTE PTR [ebp-0x3c],al
4158cf97: 8b 4a 24                         mov    ecx,DWORD PTR [edx+0x24]
4158cf9a: 3b 4a 28                         cmp    ecx,DWORD PTR [edx+0x28]
4158cf9d: 74 07                            je     0x4158cfa6
4158cf9f: 88 01                            mov    BYTE PTR [ecx],al
4158cfa1: ff 42 24                         inc    DWORD PTR [edx+0x24]
4158cfa4: eb 15                            jmp    0x4158cfbb
4158cfa6: 89 7c 24 04                      mov    DWORD PTR [esp+0x4],edi
4158cfaa: 89 0c 24                         mov    DWORD PTR [esp],ecx
4158cfad: 8b 4d bc                         mov    ecx,DWORD PTR [ebp-0x44]
4158cfb0: e8 cb 41 d1 ff                   call   0x412a1180
4158cfb5: 83 ec 08                         sub    esp,0x8
4158cfb8: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cfbb: 8b 42 0c                         mov    eax,DWORD PTR [edx+0xc]
4158cfbe: 83 f8 75                         cmp    eax,0x75
4158cfc1: 0f 85 db 00 00 00                jne    0x4158d0a2
4158cfc7: 89 d1                            mov    ecx,edx
4158cfc9: e8 72 48 fc ff                   call   0x41551840
4158cfce: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158cfd1: 83 f8 ff                         cmp    eax,0xffffffff
4158cfd4: 0f 84 ae 00 00 00                je     0x4158d088
4158cfda: 89 c1                            mov    ecx,eax
4158cfdc: 81 e1 00 fc ff ff                and    ecx,0xfffffc00
4158cfe2: be 57 a7 17 42                   mov    esi,0x4217a757
4158cfe7: 81 f9 00 dc 00 00                cmp    ecx,0xdc00
4158cfed: 0f 85 95 00 00 00                jne    0x4158d088
4158cff3: 8b 4d c0                         mov    ecx,DWORD PTR [ebp-0x40]
4158cff6: c1 e1 0a                         shl    ecx,0xa
4158cff9: 01 c1                            add    ecx,eax
4158cffb: 81 c1 00 24 a0 fc                add    ecx,0xfca02400
4158d001: 89 c8                            mov    eax,ecx
4158d003: c1 e8 12                         shr    eax,0x12
4158d006: 0d f0 00 00 00                   or     eax,0xf0
4158d00b: 89 04 24                         mov    DWORD PTR [esp],eax
4158d00e: 89 ce                            mov    esi,ecx
4158d010: 89 d1                            mov    ecx,edx
4158d012: e8 69 ae fb ff                   call   0x41547e80
4158d017: 83 ec 04                         sub    esp,0x4
4158d01a: 89 f0                            mov    eax,esi
4158d01c: c1 e8 0c                         shr    eax,0xc
4158d01f: 83 e0 3f                         and    eax,0x3f
4158d022: 0d 80 00 00 00                   or     eax,0x80
4158d027: 89 04 24                         mov    DWORD PTR [esp],eax
4158d02a: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158d02d: e8 4e ae fb ff                   call   0x41547e80
4158d032: 83 ec 04                         sub    esp,0x4
4158d035: 89 f0                            mov    eax,esi
4158d037: c1 e8 06                         shr    eax,0x6
4158d03a: 83 e0 3f                         and    eax,0x3f
4158d03d: 0d 80 00 00 00                   or     eax,0x80
4158d042: 89 04 24                         mov    DWORD PTR [esp],eax
4158d045: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158d048: e8 33 ae fb ff                   call   0x41547e80
4158d04d: 83 ec 04                         sub    esp,0x4
4158d050: 83 e6 3f                         and    esi,0x3f
4158d053: 81 ce 80 00 00 00                or     esi,0x80
4158d059: 89 34 24                         mov    DWORD PTR [esp],esi
4158d05c: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4158d05f: e8 1c ae fb ff                   call   0x41547e80
4158d064: 83 ec 04                         sub    esp,0x4
4158d067: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158d06a: e9 0e f9 ff ff                   jmp    0x4158c97d
4158d06f: b8 ff ff ff ff                   mov    eax,0xffffffff
4158d074: e9 71 fe ff ff                   jmp    0x4158ceea
4158d079: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
4158d07c: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
4158d083: be 02 8b 17 42                   mov    esi,0x42178b02
4158d088: 89 72 44                         mov    DWORD PTR [edx+0x44],esi
4158d08b: b8 0e 00 00 00                   mov    eax,0xe
4158d090: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4158d093: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4158d09a: 83 c4 44                         add    esp,0x44
4158d09d: 5e                               pop    esi
4158d09e: 5f                               pop    edi
4158d09f: 5b                               pop    ebx
4158d0a0: 5d                               pop    ebp
4158d0a1: c3                               ret
4158d0a2: 83 f8 0a                         cmp    eax,0xa
4158d0a5: 0f 85 7f 01 00 00                jne    0x4158d22a
4158d0ab: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
4158d0ae: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
4158d0b5: be 57 a7 17 42                   mov    esi,0x4217a757
4158d0ba: eb cc                            jmp    0x4158d088
4158d0bc: b8 04 00 00 00                   mov    eax,0x4
4158d0c1: eb cd                            jmp    0x4158d090
4158d0c3: be 02 90 17 42                   mov    esi,0x42179002
4158d0c8: eb be                            jmp    0x4158d088
4158d0ca: be 3c ac 17 42                   mov    esi,0x4217ac3c
4158d0cf: eb b7                            jmp    0x4158d088
4158d0d1: be f9 af 17 42                   mov    esi,0x4217aff9
4158d0d6: eb b0                            jmp    0x4158d088
4158d0d8: be a9 ad 17 42                   mov    esi,0x4217ada9
4158d0dd: eb a9                            jmp    0x4158d088
4158d0df: be 85 ac 17 42                   mov    esi,0x4217ac85
4158d0e4: eb a2                            jmp    0x4158d088
4158d0e6: be 84 ae 17 42                   mov    esi,0x4217ae84
4158d0eb: eb 9b                            jmp    0x4158d088
4158d0ed: be 19 a9 17 42                   mov    esi,0x4217a919
4158d0f2: eb 94                            jmp    0x4158d088
4158d0f4: be d8 7b 17 42                   mov    esi,0x42177bd8
4158d0f9: eb 8d                            jmp    0x4158d088
4158d0fb: be b5 a9 17 42                   mov    esi,0x4217a9b5
4158d100: eb 86                            jmp    0x4158d088
4158d102: be 36 a5 17 42                   mov    esi,0x4217a536
4158d107: e9 7c ff ff ff                   jmp    0x4158d088
4158d10c: be f2 ad 17 42                   mov    esi,0x4217adf2
4158d111: e9 72 ff ff ff                   jmp    0x4158d088
4158d116: be 60 ad 17 42                   mov    esi,0x4217ad60
4158d11b: e9 68 ff ff ff                   jmp    0x4158d088
4158d120: be e9 b0 17 42                   mov    esi,0x4217b0e9
4158d125: e9 5e ff ff ff                   jmp    0x4158d088
4158d12a: be 8e aa 17 42                   mov    esi,0x4217aa8e
4158d12f: e9 54 ff ff ff                   jmp    0x4158d088
4158d134: be 17 ad 17 42                   mov    esi,0x4217ad17
4158d139: e9 4a ff ff ff                   jmp    0x4158d088
4158d13e: be 2f af 17 42                   mov    esi,0x4217af2f
4158d143: e9 40 ff ff ff                   jmp    0x4158d088
4158d148: be 0d 86 17 42                   mov    esi,0x4217860d
4158d14d: e9 36 ff ff ff                   jmp    0x4158d088
4158d152: be e6 ae 17 42                   mov    esi,0x4217aee6
4158d157: e9 2c ff ff ff                   jmp    0x4158d088
4158d15c: be a0 b0 17 42                   mov    esi,0x4217b0a0
4158d161: e9 22 ff ff ff                   jmp    0x4158d088
4158d166: be 69 a9 17 42                   mov    esi,0x4217a969
4158d16b: e9 18 ff ff ff                   jmp    0x4158d088
4158d170: be 32 b1 17 42                   mov    esi,0x4217b132
4158d175: e9 0e ff ff ff                   jmp    0x4158d088
4158d17a: be 40 a8 17 42                   mov    esi,0x4217a840
4158d17f: e9 04 ff ff ff                   jmp    0x4158d088
4158d184: be b0 af 17 42                   mov    esi,0x4217afb0
4158d189: e9 fa fe ff ff                   jmp    0x4158d088
4158d18e: be fd a9 17 42                   mov    esi,0x4217a9fd
4158d193: e9 f0 fe ff ff                   jmp    0x4158d088
4158d198: be d1 a8 17 42                   mov    esi,0x4217a8d1
4158d19d: e9 e6 fe ff ff                   jmp    0x4158d088
4158d1a2: be 7b b1 17 42                   mov    esi,0x4217b17b
4158d1a7: e9 dc fe ff ff                   jmp    0x4158d088
4158d1ac: be ce ac 17 42                   mov    esi,0x4217acce
4158d1b1: e9 d2 fe ff ff                   jmp    0x4158d088
4158d1b6: be 46 aa 17 42                   mov    esi,0x4217aa46
4158d1bb: e9 c8 fe ff ff                   jmp    0x4158d088
4158d1c0: be f4 ab 17 42                   mov    esi,0x4217abf4
4158d1c5: e9 be fe ff ff                   jmp    0x4158d088
4158d1ca: be f8 a7 17 42                   mov    esi,0x4217a7f8
4158d1cf: e9 b4 fe ff ff                   jmp    0x4158d088
4158d1d4: be 3b ae 17 42                   mov    esi,0x4217ae3b
4158d1d9: e9 aa fe ff ff                   jmp    0x4158d088
4158d1de: be 7d 91 17 42                   mov    esi,0x4217917d
4158d1e3: e9 a0 fe ff ff                   jmp    0x4158d088
4158d1e8: 83 f8 0a                         cmp    eax,0xa
4158d1eb: 0f 85 97 fe ff ff                jne    0x4158d088
4158d1f1: ff 42 1c                         inc    DWORD PTR [edx+0x1c]
4158d1f4: c7 42 18 00 00 00 00             mov    DWORD PTR [edx+0x18],0x0
4158d1fb: e9 88 fe ff ff                   jmp    0x4158d088
4158d200: c7 42 0c ff ff ff ff             mov    DWORD PTR [edx+0xc],0xffffffff
4158d207: be 47 8d 17 42                   mov    esi,0x42178d47
4158d20c: e9 77 fe ff ff                   jmp    0x4158d088
4158d211: 8b 55 e0                         mov    edx,DWORD PTR [ebp-0x20]
4158d214: e9 6f fe ff ff                   jmp    0x4158d088
4158d219: be a3 a7 17 42                   mov    esi,0x4217a7a3
4158d21e: e9 65 fe ff ff                   jmp    0x4158d088
4158d223: c7 42 0c ff ff ff ff             mov    DWORD PTR [edx+0xc],0xffffffff
4158d22a: be 57 a7 17 42                   mov    esi,0x4217a757
4158d22f: e9 54 fe ff ff                   jmp    0x4158d088
4158d234: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4158d240: 55                               push   ebp
4158d241: 83 ec 0c                         sub    esp,0xc
4158d244: 83 c5 0c                         add    ebp,0xc
4158d247: e8 d9 cf a7 00                   call   0x4200a225

// VA 0x4158d250 · input -> target
//   -1 -> 0x4158d088
//    0 -> 0x4158d1a2
//    1 -> 0x4158d120
//    2 -> 0x4158d0d1
//    3 -> 0x4158d13e
//    4 -> 0x4158d0e6
//    5 -> 0x4158d10c
//    6 -> 0x4158d116
//    7 -> 0x4158d1ac
//    8 -> 0x4158d102
//    9 -> 0x4158d0f4
//   10 -> 0x4158d1de
//   11 -> 0x4158d1b6
//   12 -> 0x4158d0c3
//   13 -> 0x4158d148
//   14 -> 0x4158d0ed
//   15 -> 0x4158d17a
//   16 -> 0x4158d170
//   17 -> 0x4158d15c
//   18 -> 0x4158d184
//   19 -> 0x4158d152
//   20 -> 0x4158d1d4
//   21 -> 0x4158d0d8
//   22 -> 0x4158d134
//   23 -> 0x4158d0df
//   24 -> 0x4158d0ca
//   25 -> 0x4158d1c0
//   26 -> 0x4158d12a
//   27 -> 0x4158d18e
//   28 -> 0x4158d0fb
//   29 -> 0x4158d166
//   30 -> 0x4158d198
//   31 -> 0x4158d1ca
//   32 -> 0x4158ca1e
//   33 -> 0x4158ca1e
//   34 -> 0x4158d0bc
//   35 -> 0x4158ca1e
//   36 -> 0x4158ca1e
//   37 -> 0x4158ca1e
//   38 -> 0x4158ca1e
//   39 -> 0x4158ca1e
//   40 -> 0x4158ca1e
//   41 -> 0x4158ca1e
//   42 -> 0x4158ca1e
//   43 -> 0x4158ca1e
//   44 -> 0x4158ca1e
//   45 -> 0x4158ca1e
//   46 -> 0x4158ca1e
//   47 -> 0x4158ca1e
//   48 -> 0x4158ca1e
//   49 -> 0x4158ca1e
//   50 -> 0x4158ca1e
//   51 -> 0x4158ca1e
//   52 -> 0x4158ca1e
//   53 -> 0x4158ca1e
//   54 -> 0x4158ca1e
//   55 -> 0x4158ca1e
//   56 -> 0x4158ca1e
//   57 -> 0x4158ca1e
//   58 -> 0x4158ca1e
//   59 -> 0x4158ca1e
//   60 -> 0x4158ca1e
//   61 -> 0x4158ca1e
//   62 -> 0x4158ca1e
//   63 -> 0x4158ca1e
//   64 -> 0x4158ca1e
//   65 -> 0x4158ca1e
//   66 -> 0x4158ca1e
//   67 -> 0x4158ca1e
//   68 -> 0x4158ca1e
//   69 -> 0x4158ca1e
//   70 -> 0x4158ca1e
//   71 -> 0x4158ca1e
//   72 -> 0x4158ca1e
//   73 -> 0x4158ca1e
//   74 -> 0x4158ca1e
//   75 -> 0x4158ca1e
//   76 -> 0x4158ca1e
//   77 -> 0x4158ca1e
//   78 -> 0x4158ca1e
//   79 -> 0x4158ca1e
//   80 -> 0x4158ca1e
//   81 -> 0x4158ca1e
//   82 -> 0x4158ca1e
//   83 -> 0x4158ca1e
//   84 -> 0x4158ca1e
//   85 -> 0x4158ca1e
//   86 -> 0x4158ca1e
//   87 -> 0x4158ca1e
//   88 -> 0x4158ca1e
//   89 -> 0x4158ca1e
//   90 -> 0x4158ca1e
//   91 -> 0x4158ca1e
//   92 -> 0x4158caf8
//   93 -> 0x4158ca1e
//   94 -> 0x4158ca1e
//   95 -> 0x4158ca1e
//   96 -> 0x4158ca1e
//   97 -> 0x4158ca1e
//   98 -> 0x4158ca1e
//   99 -> 0x4158ca1e
//  100 -> 0x4158ca1e
//  101 -> 0x4158ca1e
//  102 -> 0x4158ca1e
//  103 -> 0x4158ca1e
//  104 -> 0x4158ca1e
//  105 -> 0x4158ca1e
//  106 -> 0x4158ca1e
//  107 -> 0x4158ca1e
//  108 -> 0x4158ca1e
//  109 -> 0x4158ca1e
//  110 -> 0x4158ca1e
//  111 -> 0x4158ca1e
//  112 -> 0x4158ca1e
//  113 -> 0x4158ca1e
//  114 -> 0x4158ca1e
//  115 -> 0x4158ca1e
//  116 -> 0x4158ca1e
//  117 -> 0x4158ca1e
//  118 -> 0x4158ca1e
//  119 -> 0x4158ca1e
//  120 -> 0x4158ca1e
//  121 -> 0x4158ca1e
//  122 -> 0x4158ca1e
//  123 -> 0x4158ca1e
//  124 -> 0x4158ca1e
//  125 -> 0x4158ca1e
//  126 -> 0x4158ca1e
//  127 -> 0x4158ca1e
//  128 -> 0x4158d1de
//  129 -> 0x4158d1de
//  130 -> 0x4158d1de
//  131 -> 0x4158d1de
//  132 -> 0x4158d1de
//  133 -> 0x4158d1de
//  134 -> 0x4158d1de
//  135 -> 0x4158d1de
//  136 -> 0x4158d1de
//  137 -> 0x4158d1de
//  138 -> 0x4158d1de
//  139 -> 0x4158d1de
//  140 -> 0x4158d1de
//  141 -> 0x4158d1de
//  142 -> 0x4158d1de
//  143 -> 0x4158d1de
//  144 -> 0x4158d1de
//  145 -> 0x4158d1de
//  146 -> 0x4158d1de
//  147 -> 0x4158d1de
//  148 -> 0x4158d1de
//  149 -> 0x4158d1de
//  150 -> 0x4158d1de
//  151 -> 0x4158d1de
//  152 -> 0x4158d1de
//  153 -> 0x4158d1de
//  154 -> 0x4158d1de
//  155 -> 0x4158d1de
//  156 -> 0x4158d1de
//  157 -> 0x4158d1de
//  158 -> 0x4158d1de
//  159 -> 0x4158d1de
//  160 -> 0x4158d1de
//  161 -> 0x4158d1de
//  162 -> 0x4158d1de
//  163 -> 0x4158d1de
//  164 -> 0x4158d1de
//  165 -> 0x4158d1de
//  166 -> 0x4158d1de
//  167 -> 0x4158d1de
//  168 -> 0x4158d1de
//  169 -> 0x4158d1de
//  170 -> 0x4158d1de
//  171 -> 0x4158d1de
//  172 -> 0x4158d1de
//  173 -> 0x4158d1de
//  174 -> 0x4158d1de
//  175 -> 0x4158d1de
//  176 -> 0x4158d1de
//  177 -> 0x4158d1de
//  178 -> 0x4158d1de
//  179 -> 0x4158d1de
//  180 -> 0x4158d1de
//  181 -> 0x4158d1de
//  182 -> 0x4158d1de
//  183 -> 0x4158d1de
//  184 -> 0x4158d1de
//  185 -> 0x4158d1de
//  186 -> 0x4158d1de
//  187 -> 0x4158d1de
//  188 -> 0x4158d1de
//  189 -> 0x4158d1de
//  190 -> 0x4158d1de
//  191 -> 0x4158d1de
//  192 -> 0x4158d1de
//  193 -> 0x4158d1de
//  194 -> 0x4158ca51
//  195 -> 0x4158ca51
//  196 -> 0x4158ca51
//  197 -> 0x4158ca51
//  198 -> 0x4158ca51
//  199 -> 0x4158ca51
//  200 -> 0x4158ca51
//  201 -> 0x4158ca51
//  202 -> 0x4158ca51
//  203 -> 0x4158ca51
//  204 -> 0x4158ca51
//  205 -> 0x4158ca51
//  206 -> 0x4158ca51
//  207 -> 0x4158ca51
//  208 -> 0x4158ca51
//  209 -> 0x4158ca51
//  210 -> 0x4158ca51
//  211 -> 0x4158ca51
//  212 -> 0x4158ca51
//  213 -> 0x4158ca51
//  214 -> 0x4158ca51
//  215 -> 0x4158ca51
//  216 -> 0x4158ca51
//  217 -> 0x4158ca51
//  218 -> 0x4158ca51
//  219 -> 0x4158ca51
//  220 -> 0x4158ca51
//  221 -> 0x4158ca51
//  222 -> 0x4158ca51
//  223 -> 0x4158ca51
//  224 -> 0x4158cb25
//  225 -> 0x4158ca6c
//  226 -> 0x4158ca6c
//  227 -> 0x4158ca6c
//  228 -> 0x4158ca6c
//  229 -> 0x4158ca6c
//  230 -> 0x4158ca6c
//  231 -> 0x4158ca6c
//  232 -> 0x4158ca6c
//  233 -> 0x4158ca6c
//  234 -> 0x4158ca6c
//  235 -> 0x4158ca6c
//  236 -> 0x4158ca6c
//  237 -> 0x4158cb18
//  238 -> 0x4158ca6c
//  239 -> 0x4158ca6c
//  240 -> 0x4158ca9c
//  241 -> 0x4158ca85
//  242 -> 0x4158ca85
//  243 -> 0x4158ca85
//  244 -> 0x4158cab3

// VA 0x4158d628 · input -> target
//   34 -> 0x4158cb8f
//   35 -> 0x4158d088
//   36 -> 0x4158d088
//   37 -> 0x4158d088
//   38 -> 0x4158d088
//   39 -> 0x4158d088
//   40 -> 0x4158d088
//   41 -> 0x4158d088
//   42 -> 0x4158d088
//   43 -> 0x4158d088
//   44 -> 0x4158d088
//   45 -> 0x4158d088
//   46 -> 0x4158d088
//   47 -> 0x4158cbc1
//   48 -> 0x4158d088
//   49 -> 0x4158d088
//   50 -> 0x4158d088
//   51 -> 0x4158d088
//   52 -> 0x4158d088
//   53 -> 0x4158d088
//   54 -> 0x4158d088
//   55 -> 0x4158d088
//   56 -> 0x4158d088
//   57 -> 0x4158d088
//   58 -> 0x4158d088
//   59 -> 0x4158d088
//   60 -> 0x4158d088
//   61 -> 0x4158d088
//   62 -> 0x4158d088
//   63 -> 0x4158d088
//   64 -> 0x4158d088
//   65 -> 0x4158d088
//   66 -> 0x4158d088
//   67 -> 0x4158d088
//   68 -> 0x4158d088
//   69 -> 0x4158d088
//   70 -> 0x4158d088
//   71 -> 0x4158d088
//   72 -> 0x4158d088
//   73 -> 0x4158d088
//   74 -> 0x4158d088
//   75 -> 0x4158d088
//   76 -> 0x4158d088
//   77 -> 0x4158d088
//   78 -> 0x4158d088
//   79 -> 0x4158d088
//   80 -> 0x4158d088
//   81 -> 0x4158d088
//   82 -> 0x4158d088
//   83 -> 0x4158d088
//   84 -> 0x4158d088
//   85 -> 0x4158d088
//   86 -> 0x4158d088
//   87 -> 0x4158d088
//   88 -> 0x4158d088
//   89 -> 0x4158d088
//   90 -> 0x4158d088
//   91 -> 0x4158d088
//   92 -> 0x4158cc25
//   93 -> 0x4158d088
//   94 -> 0x4158d088
//   95 -> 0x4158d088
//   96 -> 0x4158d088
//   97 -> 0x4158d088
//   98 -> 0x4158cc89
//   99 -> 0x4158d088
//  100 -> 0x4158d088
//  101 -> 0x4158d088
//  102 -> 0x4158cc57
//  103 -> 0x4158d088
//  104 -> 0x4158d088
//  105 -> 0x4158d088
//  106 -> 0x4158d088
//  107 -> 0x4158d088
//  108 -> 0x4158d088
//  109 -> 0x4158d088
//  110 -> 0x4158ccbb
//  111 -> 0x4158d088
//  112 -> 0x4158d088
//  113 -> 0x4158d088
//  114 -> 0x4158cced
//  115 -> 0x4158d088
//  116 -> 0x4158cbf3
//  117 -> 0x4158cd1f
```

## Диагностика из образа

| Адрес | Строка |
|---|---|
| 0x421778cc | `invalid number; expected '+', '-', or digit after exponent` |
| 0x42177bd8 | `invalid string: control character U+0009 (HT) must be escaped to \u0009 or \t` |
| 0x42177cf9 | `invalid string: '\u' must be followed by 4 hex digits` |
| 0x4217860d | `invalid string: control character U+000D (CR) must be escaped to \u000D or \r` |
| 0x42178a86 | `invalid number; expected digit after exponent sign` |
| 0x42178ab9 | `invalid BOM; must be 0xEF 0xBB 0xBF if given` |
| 0x42178b02 | `invalid string: control character U+000A (LF) must be escaped to \u000A or \n` |
| 0x42178c58 | `invalid literal` |
| 0x42178d47 | `invalid string: forbidden character after backslash` |
| 0x42179002 | `invalid string: control character U+000C (FF) must be escaped to \u000C or \f` |
| 0x4217917d | `invalid string: ill-formed UTF-8 byte` |
| 0x421791a3 | `invalid string: missing closing quote` |
| 0x4217a536 | `invalid string: control character U+0008 (BS) must be escaped to \u0008 or \b` |
| 0x4217a757 | `invalid string: surrogate U+D800..U+DBFF must be followed by U+DC00..U+DFFF` |
| 0x4217a7a3 | `invalid string: surrogate U+DC00..U+DFFF must follow U+D800..U+DBFF` |
| 0x4217a7f8 | `invalid string: control character U+001F (US) must be escaped to \u001F` |
| 0x4217a840 | `invalid string: control character U+000F (SI) must be escaped to \u000F` |
| 0x4217a8d1 | `invalid string: control character U+001E (RS) must be escaped to \u001E` |
| 0x4217a919 | `invalid string: control character U+000E (SO) must be escaped to \u000E` |
| 0x4217a969 | `invalid string: control character U+001D (GS) must be escaped to \u001D` |
| 0x4217a9b5 | `invalid string: control character U+001C (FS) must be escaped to \u001C` |
| 0x4217a9fd | `invalid string: control character U+001B (ESC) must be escaped to \u001B` |
| 0x4217aa46 | `invalid string: control character U+000B (VT) must be escaped to \u000B` |
| 0x4217aa8e | `invalid string: control character U+001A (SUB) must be escaped to \u001A` |
| 0x4217ab24 | `<U+%.4X>` |
| 0x4217abf4 | `invalid string: control character U+0019 (EM) must be escaped to \u0019` |
| 0x4217ac3c | `invalid string: control character U+0018 (CAN) must be escaped to \u0018` |
| 0x4217ac85 | `invalid string: control character U+0017 (ETB) must be escaped to \u0017` |
| 0x4217acce | `invalid string: control character U+0007 (BEL) must be escaped to \u0007` |
| 0x4217ad17 | `invalid string: control character U+0016 (SYN) must be escaped to \u0016` |
| 0x4217ad60 | `invalid string: control character U+0006 (ACK) must be escaped to \u0006` |
| 0x4217ada9 | `invalid string: control character U+0015 (NAK) must be escaped to \u0015` |
| 0x4217adf2 | `invalid string: control character U+0005 (ENQ) must be escaped to \u0005` |
| 0x4217ae3b | `invalid string: control character U+0014 (DC4) must be escaped to \u0014` |
| 0x4217ae84 | `invalid string: control character U+0004 (EOT) must be escaped to \u0004` |
| 0x4217aee6 | `invalid string: control character U+0013 (DC3) must be escaped to \u0013` |
| 0x4217af2f | `invalid string: control character U+0003 (ETX) must be escaped to \u0003` |
| 0x4217afb0 | `invalid string: control character U+0012 (DC2) must be escaped to \u0012` |
| 0x4217aff9 | `invalid string: control character U+0002 (STX) must be escaped to \u0002` |
| 0x4217b0a0 | `invalid string: control character U+0011 (DC1) must be escaped to \u0011` |
| 0x4217b0e9 | `invalid string: control character U+0001 (SOH) must be escaped to \u0001` |
| 0x4217b132 | `invalid string: control character U+0010 (DLE) must be escaped to \u0010` |
| 0x4217b17b | `invalid string: control character U+0000 (NUL) must be escaped to \u0000` |
| 0x4217b8bf | `invalid comment; missing closing '*/'` |
| 0x4217b8e5 | `invalid comment; expecting '/' or '*' after '/'` |
| 0x4217b915 | `invalid number; expected digit after '.'` |
| 0x4217b93e | `invalid number; expected digit after '-'` |
