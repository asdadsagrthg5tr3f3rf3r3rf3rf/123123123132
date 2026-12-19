# Вставка с ростом массива

Виртуальные адреса и байты сверены с nl.bin. Строки после обычного возврата могут относиться к обработчикам исключений.

## growBoolean · 0x41543630

```asm
41543630: 55                               push   ebp
41543631: 89 e5                            mov    ebp,esp
41543633: 53                               push   ebx
41543634: 57                               push   edi
41543635: 56                               push   esi
41543636: 83 ec 2c                         sub    esp,0x2c
41543639: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154363c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41543643: 8d 45 e8                         lea    eax,[ebp-0x18]
41543646: c7 45 ec 00 53 55 41             mov    DWORD PTR [ebp-0x14],0x41555300
4154364d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41543654: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41543657: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154365d: 8b 31                            mov    esi,DWORD PTR [ecx]
4154365f: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
41543662: 29 f3                            sub    ebx,esi
41543664: c1 fb 04                         sar    ebx,0x4
41543667: 43                               inc    ebx
41543668: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4154366b: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4154366e: 29 f1                            sub    ecx,esi
41543670: c1 f9 04                         sar    ecx,0x4
41543673: 89 c8                            mov    eax,ecx
41543675: d1 e8                            shr    eax,1
41543677: ba ff ff ff 0f                   mov    edx,0xfffffff
4154367c: 29 c2                            sub    edx,eax
4154367e: 01 c8                            add    eax,ecx
41543680: 39 d8                            cmp    eax,ebx
41543682: 89 5d d0                         mov    DWORD PTR [ebp-0x30],ebx
41543685: 0f 46 c3                         cmovbe eax,ebx
41543688: 39 d1                            cmp    ecx,edx
4154368a: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4154368f: 0f 47 c1                         cmova  eax,ecx
41543692: 3d 00 00 00 10                   cmp    eax,0x10000000
41543697: 0f 83 33 02 00 00                jae    0x415438d0
4154369d: 89 c1                            mov    ecx,eax
4154369f: c1 e1 04                         shl    ecx,0x4
415436a2: 3d 00 01 00 00                   cmp    eax,0x100
415436a7: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
415436aa: 72 25                            jb     0x415436d1
415436ac: 3d fe ff ff 0f                   cmp    eax,0xffffffe
415436b1: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
415436b4: 0f 83 16 02 00 00                jae    0x415438d0
415436ba: 8d 41 23                         lea    eax,[ecx+0x23]
415436bd: 50                               push   eax
415436be: e8 b9 44 86 00                   call   0x41da7b7c
415436c3: 83 c4 04                         add    esp,0x4
415436c6: 8d 50 23                         lea    edx,[eax+0x23]
415436c9: 83 e2 e0                         and    edx,0xffffffe0
415436cc: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
415436cf: eb 0e                            jmp    0x415436df
415436d1: 51                               push   ecx
415436d2: e8 a5 44 86 00                   call   0x41da7b7c
415436d7: 83 c4 04                         add    esp,0x4
415436da: 89 c2                            mov    edx,eax
415436dc: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
415436df: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
415436e2: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
415436e5: 89 f9                            mov    ecx,edi
415436e7: 29 f1                            sub    ecx,esi
415436e9: c1 f9 04                         sar    ecx,0x4
415436ec: c1 e1 04                         shl    ecx,0x4
415436ef: c6 04 0a 00                      mov    BYTE PTR [edx+ecx*1],0x0
415436f3: c7 44 0a 0c 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0xc],0x0
415436fb: c7 44 0a 08 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0x8],0x0
41543703: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41543706: c6 04 0a 04                      mov    BYTE PTR [edx+ecx*1],0x4
4154370a: 89 44 0a 08                      mov    DWORD PTR [edx+ecx*1+0x8],eax
4154370e: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
41543711: c7 44 0a 0c 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0xc],0x0
41543719: 8b 03                            mov    eax,DWORD PTR [ebx]
4154371b: 8b 4b 04                         mov    ecx,DWORD PTR [ebx+0x4]
4154371e: 39 f9                            cmp    ecx,edi
41543720: 89 d6                            mov    esi,edx
41543722: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
41543725: 89 fa                            mov    edx,edi
41543727: 0f 84 ab 00 00 00                je     0x415437d8
4154372d: 39 d0                            cmp    eax,edx
4154372f: 74 49                            je     0x4154377a
41543731: 31 c9                            xor    ecx,ecx
41543733: 89 fb                            mov    ebx,edi
41543735: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41543740: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
41543744: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
41543747: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154374d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
41543753: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
41543757: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154375f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
41543767: 8d 14 08                         lea    edx,[eax+ecx*1]
4154376a: 83 c2 10                         add    edx,0x10
4154376d: 83 c1 10                         add    ecx,0x10
41543770: 39 da                            cmp    edx,ebx
41543772: 75 cc                            jne    0x41543740
41543774: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
41543777: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154377a: 89 f8                            mov    eax,edi
4154377c: 39 f9                            cmp    ecx,edi
4154377e: 0f 84 a0 00 00 00                je     0x41543824
41543784: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41543787: 8b 55 d4                         mov    edx,DWORD PTR [ebp-0x2c]
4154378a: 01 d0                            add    eax,edx
4154378c: 83 c0 18                         add    eax,0x18
4154378f: 31 d2                            xor    edx,edx
41543791: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415437a0: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
415437a4: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
415437a8: 89 fe                            mov    esi,edi
415437aa: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
415437b0: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
415437b5: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
415437b9: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
415437c1: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
415437c9: 8d 34 17                         lea    esi,[edi+edx*1]
415437cc: 83 c6 10                         add    esi,0x10
415437cf: 83 c2 10                         add    edx,0x10
415437d2: 39 ce                            cmp    esi,ecx
415437d4: 75 ca                            jne    0x415437a0
415437d6: eb 4c                            jmp    0x41543824
415437d8: 39 d0                            cmp    eax,edx
415437da: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
415437dd: 74 50                            je     0x4154382f
415437df: 31 c9                            xor    ecx,ecx
415437e1: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
415437e4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415437f0: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
415437f4: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
415437f7: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
415437fd: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
41543803: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
41543807: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154380f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
41543817: 8d 14 08                         lea    edx,[eax+ecx*1]
4154381a: 83 c2 10                         add    edx,0x10
4154381d: 83 c1 10                         add    ecx,0x10
41543820: 39 fa                            cmp    edx,edi
41543822: 75 cc                            jne    0x415437f0
41543824: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
41543827: 8b 3b                            mov    edi,DWORD PTR [ebx]
41543829: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154382c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154382f: 85 ff                            test   edi,edi
41543831: 74 72                            je     0x415438a5
41543833: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
41543836: 89 f9                            mov    ecx,edi
41543838: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
4154383b: 39 c7                            cmp    edi,eax
4154383d: 74 38                            je     0x41543877
4154383f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41543846: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
41543850: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41543853: 83 c1 08                         add    ecx,0x8
41543856: 89 4d c8                         mov    DWORD PTR [ebp-0x38],ecx
41543859: 50                               push   eax
4154385a: e8 c1 b4 dc ff                   call   0x4130ed20
4154385f: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
41543862: 83 c1 08                         add    ecx,0x8
41543865: 3b 4d cc                         cmp    ecx,DWORD PTR [ebp-0x34]
41543868: 75 e6                            jne    0x41543850
4154386a: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154386d: 8b 13                            mov    edx,DWORD PTR [ebx]
4154386f: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
41543872: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41543875: eb 04                            jmp    0x4154387b
41543877: 89 d7                            mov    edi,edx
41543879: 89 ca                            mov    edx,ecx
4154387b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154387e: 29 d0                            sub    eax,edx
41543880: 3d 00 10 00 00                   cmp    eax,0x1000
41543885: 72 12                            jb     0x41543899
41543887: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4154388a: 83 c2 fc                         add    edx,0xfffffffc
4154388d: 29 ca                            sub    edx,ecx
4154388f: 83 fa 20                         cmp    edx,0x20
41543892: 73 41                            jae    0x415438d5
41543894: 83 c0 23                         add    eax,0x23
41543897: 89 ca                            mov    edx,ecx
41543899: 50                               push   eax
4154389a: 52                               push   edx
4154389b: e8 45 43 86 00                   call   0x41da7be5
415438a0: 83 c4 08                         add    esp,0x8
415438a3: 89 fa                            mov    edx,edi
415438a5: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
415438a8: 01 f0                            add    eax,esi
415438aa: 89 33                            mov    DWORD PTR [ebx],esi
415438ac: 8b 4d d0                         mov    ecx,DWORD PTR [ebp-0x30]
415438af: c1 e1 04                         shl    ecx,0x4
415438b2: 01 f1                            add    ecx,esi
415438b4: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
415438b7: 01 f2                            add    edx,esi
415438b9: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
415438bc: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
415438bf: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
415438c6: 83 c4 2c                         add    esp,0x2c
415438c9: 5e                               pop    esi
415438ca: 5f                               pop    edi
415438cb: 5b                               pop    ebx
415438cc: 5d                               pop    ebp
415438cd: c2 08 00                         ret    0x8
415438d0: e8 eb eb d5 ff                   call   0x412a24c0
415438d5: e8 15 54 ae 00                   call   0x42028cef
415438da: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
415438e0: 55                               push   ebp
415438e1: 83 ec 08                         sub    esp,0x8
415438e4: 83 c5 0c                         add    ebp,0xc
415438e7: e8 39 69 ac 00                   call   0x4200a225
```

## growString · 0x415463a0

```asm
415463a0: 55                               push   ebp
415463a1: 89 e5                            mov    ebp,esp
415463a3: 53                               push   ebx
415463a4: 57                               push   edi
415463a5: 56                               push   esi
415463a6: 83 ec 2c                         sub    esp,0x2c
415463a9: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415463ac: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
415463b3: 8d 45 e8                         lea    eax,[ebp-0x18]
415463b6: c7 45 ec 50 51 55 41             mov    DWORD PTR [ebp-0x14],0x41555150
415463bd: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
415463c4: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
415463c7: 64 a3 00 00 00 00                mov    fs:0x0,eax
415463cd: 8b 31                            mov    esi,DWORD PTR [ecx]
415463cf: 8b 79 04                         mov    edi,DWORD PTR [ecx+0x4]
415463d2: 29 f7                            sub    edi,esi
415463d4: c1 ff 04                         sar    edi,0x4
415463d7: 47                               inc    edi
415463d8: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
415463db: 29 f0                            sub    eax,esi
415463dd: c1 f8 04                         sar    eax,0x4
415463e0: 89 c3                            mov    ebx,eax
415463e2: d1 eb                            shr    ebx,1
415463e4: ba ff ff ff 0f                   mov    edx,0xfffffff
415463e9: 29 da                            sub    edx,ebx
415463eb: 01 c3                            add    ebx,eax
415463ed: 39 fb                            cmp    ebx,edi
415463ef: 89 7d c8                         mov    DWORD PTR [ebp-0x38],edi
415463f2: 0f 46 df                         cmovbe ebx,edi
415463f5: 39 d0                            cmp    eax,edx
415463f7: b8 ff ff ff 0f                   mov    eax,0xfffffff
415463fc: 0f 47 d8                         cmova  ebx,eax
415463ff: 81 fb 00 00 00 10                cmp    ebx,0x10000000
41546405: 0f 83 2e 02 00 00                jae    0x41546639
4154640b: 89 d8                            mov    eax,ebx
4154640d: c1 e0 04                         shl    eax,0x4
41546410: 81 fb 00 01 00 00                cmp    ebx,0x100
41546416: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41546419: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
4154641c: 89 5d d0                         mov    DWORD PTR [ebp-0x30],ebx
4154641f: 72 23                            jb     0x41546444
41546421: 81 fb fe ff ff 0f                cmp    ebx,0xffffffe
41546427: 0f 83 0c 02 00 00                jae    0x41546639
4154642d: 83 c0 23                         add    eax,0x23
41546430: 50                               push   eax
41546431: e8 46 17 86 00                   call   0x41da7b7c
41546436: 83 c4 04                         add    esp,0x4
41546439: 8d 48 23                         lea    ecx,[eax+0x23]
4154643c: 83 e1 e0                         and    ecx,0xffffffe0
4154643f: 89 41 fc                         mov    DWORD PTR [ecx-0x4],eax
41546442: eb 13                            jmp    0x41546457
41546444: 85 db                            test   ebx,ebx
41546446: 74 0d                            je     0x41546455
41546448: 50                               push   eax
41546449: e8 2e 17 86 00                   call   0x41da7b7c
4154644e: 83 c4 04                         add    esp,0x4
41546451: 89 c1                            mov    ecx,eax
41546453: eb 02                            jmp    0x41546457
41546455: 31 c9                            xor    ecx,ecx
41546457: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4154645a: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4154645d: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
41546460: 29 f7                            sub    edi,esi
41546462: c1 ff 04                         sar    edi,0x4
41546465: c1 e7 04                         shl    edi,0x4
41546468: 8d 14 39                         lea    edx,[ecx+edi*1]
4154646b: 83 c2 10                         add    edx,0x10
4154646e: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
41546471: c7 44 39 0c 00 00 00 00          mov    DWORD PTR [ecx+edi*1+0xc],0x0
41546479: c7 44 39 08 00 00 00 00          mov    DWORD PTR [ecx+edi*1+0x8],0x0
41546481: 89 7d d4                         mov    DWORD PTR [ebp-0x2c],edi
41546484: c6 04 39 03                      mov    BYTE PTR [ecx+edi*1],0x3
41546488: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154648f: 50                               push   eax
41546490: e8 bb 0b de ff                   call   0x41327050
41546495: 83 c4 04                         add    esp,0x4
41546498: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
4154649b: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154649e: 8d 0c 1f                         lea    ecx,[edi+ebx*1]
415464a1: 83 c1 08                         add    ecx,0x8
415464a4: 89 01                            mov    DWORD PTR [ecx],eax
415464a6: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
415464a9: 8b 06                            mov    eax,DWORD PTR [esi]
415464ab: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
415464ae: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
415464b1: 39 d1                            cmp    ecx,edx
415464b3: 0f 84 9d 00 00 00                je     0x41546556
415464b9: 39 d0                            cmp    eax,edx
415464bb: 74 4a                            je     0x41546507
415464bd: 31 c9                            xor    ecx,ecx
415464bf: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
415464c2: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415464d0: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
415464d4: 88 14 0f                         mov    BYTE PTR [edi+ecx*1],dl
415464d7: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
415464dd: f2 0f 11 44 0f 08                movsd  QWORD PTR [edi+ecx*1+0x8],xmm0
415464e3: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
415464e7: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
415464ef: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
415464f7: 8d 14 08                         lea    edx,[eax+ecx*1]
415464fa: 83 c2 10                         add    edx,0x10
415464fd: 83 c1 10                         add    ecx,0x10
41546500: 39 da                            cmp    edx,ebx
41546502: 75 cc                            jne    0x415464d0
41546504: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
41546507: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
4154650a: 39 d9                            cmp    ecx,ebx
4154650c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154650f: 0f 84 7f 00 00 00                je     0x41546594
41546515: 31 c0                            xor    eax,eax
41546517: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
41546520: 0f b6 14 03                      movzx  edx,BYTE PTR [ebx+eax*1]
41546524: 88 14 06                         mov    BYTE PTR [esi+eax*1],dl
41546527: f2 0f 10 44 03 08                movsd  xmm0,QWORD PTR [ebx+eax*1+0x8]
4154652d: f2 0f 11 44 06 08                movsd  QWORD PTR [esi+eax*1+0x8],xmm0
41546533: c6 04 03 00                      mov    BYTE PTR [ebx+eax*1],0x0
41546537: c7 44 03 0c 00 00 00 00          mov    DWORD PTR [ebx+eax*1+0xc],0x0
4154653f: c7 44 03 08 00 00 00 00          mov    DWORD PTR [ebx+eax*1+0x8],0x0
41546547: 8d 14 03                         lea    edx,[ebx+eax*1]
4154654a: 83 c2 10                         add    edx,0x10
4154654d: 83 c0 10                         add    eax,0x10
41546550: 39 ca                            cmp    edx,ecx
41546552: 75 cc                            jne    0x41546520
41546554: eb 3e                            jmp    0x41546594
41546556: 39 d0                            cmp    eax,edx
41546558: 89 d1                            mov    ecx,edx
4154655a: 74 40                            je     0x4154659c
4154655c: 89 cb                            mov    ebx,ecx
4154655e: 31 c9                            xor    ecx,ecx
41546560: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
41546564: 88 14 0f                         mov    BYTE PTR [edi+ecx*1],dl
41546567: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154656d: f2 0f 11 44 0f 08                movsd  QWORD PTR [edi+ecx*1+0x8],xmm0
41546573: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
41546577: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154657f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
41546587: 8d 14 08                         lea    edx,[eax+ecx*1]
4154658a: 83 c2 10                         add    edx,0x10
4154658d: 83 c1 10                         add    ecx,0x10
41546590: 39 da                            cmp    edx,ebx
41546592: 75 cc                            jne    0x41546560
41546594: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
41546597: 8b 0e                            mov    ecx,DWORD PTR [esi]
41546599: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
4154659c: 85 c9                            test   ecx,ecx
4154659e: 74 6d                            je     0x4154660d
415465a0: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
415465a3: 89 45 d0                         mov    DWORD PTR [ebp-0x30],eax
415465a6: 39 c1                            cmp    ecx,eax
415465a8: 74 3b                            je     0x415465e5
415465aa: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
415465b1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415465c0: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
415465c3: 83 c1 08                         add    ecx,0x8
415465c6: 89 4d dc                         mov    DWORD PTR [ebp-0x24],ecx
415465c9: 50                               push   eax
415465ca: e8 51 87 dc ff                   call   0x4130ed20
415465cf: 8b 4d dc                         mov    ecx,DWORD PTR [ebp-0x24]
415465d2: 83 c1 08                         add    ecx,0x8
415465d5: 3b 4d d0                         cmp    ecx,DWORD PTR [ebp-0x30]
415465d8: 75 e6                            jne    0x415465c0
415465da: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
415465dd: 8b 0e                            mov    ecx,DWORD PTR [esi]
415465df: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
415465e2: 8b 5d d4                         mov    ebx,DWORD PTR [ebp-0x2c]
415465e5: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
415465e8: 29 c8                            sub    eax,ecx
415465ea: 3d 00 10 00 00                   cmp    eax,0x1000
415465ef: 72 12                            jb     0x41546603
415465f1: 89 ca                            mov    edx,ecx
415465f3: 8b 49 fc                         mov    ecx,DWORD PTR [ecx-0x4]
415465f6: 83 c2 fc                         add    edx,0xfffffffc
415465f9: 29 ca                            sub    edx,ecx
415465fb: 83 fa 20                         cmp    edx,0x20
415465fe: 73 3e                            jae    0x4154663e
41546600: 83 c0 23                         add    eax,0x23
41546603: 50                               push   eax
41546604: 51                               push   ecx
41546605: e8 db 15 86 00                   call   0x41da7be5
4154660a: 83 c4 08                         add    esp,0x8
4154660d: 01 fb                            add    ebx,edi
4154660f: 89 3e                            mov    DWORD PTR [esi],edi
41546611: 8b 45 c8                         mov    eax,DWORD PTR [ebp-0x38]
41546614: c1 e0 04                         shl    eax,0x4
41546617: 01 f8                            add    eax,edi
41546619: 89 46 04                         mov    DWORD PTR [esi+0x4],eax
4154661c: 8b 45 cc                         mov    eax,DWORD PTR [ebp-0x34]
4154661f: 01 f8                            add    eax,edi
41546621: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
41546624: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41546627: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154662d: 89 d8                            mov    eax,ebx
4154662f: 83 c4 2c                         add    esp,0x2c
41546632: 5e                               pop    esi
41546633: 5f                               pop    edi
41546634: 5b                               pop    ebx
41546635: 5d                               pop    ebp
41546636: c2 08 00                         ret    0x8
41546639: e8 82 be d5 ff                   call   0x412a24c0
4154663e: e8 ac 26 ae 00                   call   0x42028cef
41546643: 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41546650: 55                               push   ebp
41546651: 83 ec 0c                         sub    esp,0xc
41546654: 83 c5 0c                         add    ebp,0xc
41546657: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154665a: 8b 75 e0                         mov    esi,DWORD PTR [ebp-0x20]
4154665d: 56                               push   esi
4154665e: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
41546661: 50                               push   eax
41546662: 50                               push   eax
41546663: e8 38 ad ff ff                   call   0x415413a0
41546668: 83 c4 0c                         add    esp,0xc
4154666b: 89 f1                            mov    ecx,esi
4154666d: ff 75 d0                         push   DWORD PTR [ebp-0x30]
41546670: ff 75 d8                         push   DWORD PTR [ebp-0x28]
41546673: e8 48 c0 fe ff                   call   0x415326c0
41546678: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4154667f: 6a 00                            push   0x0
41546681: 6a 00                            push   0x0
41546683: e8 90 3a ac 00                   call   0x4200a118
41546688: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41546690: 55                               push   ebp
41546691: 83 ec 0c                         sub    esp,0xc
41546694: 83 c5 0c                         add    ebp,0xc
41546697: e8 89 3b ac 00                   call   0x4200a225
```

## growUnsigned · 0x4154b000

```asm
4154b000: 55                               push   ebp
4154b001: 89 e5                            mov    ebp,esp
4154b003: 53                               push   ebx
4154b004: 57                               push   edi
4154b005: 56                               push   esi
4154b006: 83 ec 2c                         sub    esp,0x2c
4154b009: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154b00c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154b013: 8d 45 e8                         lea    eax,[ebp-0x18]
4154b016: c7 45 ec 50 53 55 41             mov    DWORD PTR [ebp-0x14],0x41555350
4154b01d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154b024: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154b027: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154b02d: 8b 31                            mov    esi,DWORD PTR [ecx]
4154b02f: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
4154b032: 29 f3                            sub    ebx,esi
4154b034: c1 fb 04                         sar    ebx,0x4
4154b037: 43                               inc    ebx
4154b038: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4154b03b: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4154b03e: 29 f1                            sub    ecx,esi
4154b040: c1 f9 04                         sar    ecx,0x4
4154b043: 89 c8                            mov    eax,ecx
4154b045: d1 e8                            shr    eax,1
4154b047: ba ff ff ff 0f                   mov    edx,0xfffffff
4154b04c: 29 c2                            sub    edx,eax
4154b04e: 01 c8                            add    eax,ecx
4154b050: 39 d8                            cmp    eax,ebx
4154b052: 89 5d cc                         mov    DWORD PTR [ebp-0x34],ebx
4154b055: 0f 46 c3                         cmovbe eax,ebx
4154b058: 39 d1                            cmp    ecx,edx
4154b05a: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4154b05f: 0f 47 c1                         cmova  eax,ecx
4154b062: 3d 00 00 00 10                   cmp    eax,0x10000000
4154b067: 0f 83 33 02 00 00                jae    0x4154b2a0
4154b06d: 89 c1                            mov    ecx,eax
4154b06f: c1 e1 04                         shl    ecx,0x4
4154b072: 3d 00 01 00 00                   cmp    eax,0x100
4154b077: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4154b07a: 89 75 d4                         mov    DWORD PTR [ebp-0x2c],esi
4154b07d: 72 25                            jb     0x4154b0a4
4154b07f: 3d fe ff ff 0f                   cmp    eax,0xffffffe
4154b084: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b087: 0f 83 13 02 00 00                jae    0x4154b2a0
4154b08d: 8d 41 23                         lea    eax,[ecx+0x23]
4154b090: 50                               push   eax
4154b091: e8 e6 ca 85 00                   call   0x41da7b7c
4154b096: 83 c4 04                         add    esp,0x4
4154b099: 8d 50 23                         lea    edx,[eax+0x23]
4154b09c: 83 e2 e0                         and    edx,0xffffffe0
4154b09f: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
4154b0a2: eb 0e                            jmp    0x4154b0b2
4154b0a4: 51                               push   ecx
4154b0a5: e8 d2 ca 85 00                   call   0x41da7b7c
4154b0aa: 83 c4 04                         add    esp,0x4
4154b0ad: 89 c2                            mov    edx,eax
4154b0af: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b0b2: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4154b0b5: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4154b0b8: 89 fe                            mov    esi,edi
4154b0ba: 2b 75 d4                         sub    esi,DWORD PTR [ebp-0x2c]
4154b0bd: c1 fe 04                         sar    esi,0x4
4154b0c0: c1 e6 04                         shl    esi,0x4
4154b0c3: c6 04 32 00                      mov    BYTE PTR [edx+esi*1],0x0
4154b0c7: c7 44 32 0c 00 00 00 00          mov    DWORD PTR [edx+esi*1+0xc],0x0
4154b0cf: c7 44 32 08 00 00 00 00          mov    DWORD PTR [edx+esi*1+0x8],0x0
4154b0d7: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154b0da: 8b 00                            mov    eax,DWORD PTR [eax]
4154b0dc: c6 04 32 06                      mov    BYTE PTR [edx+esi*1],0x6
4154b0e0: 89 44 32 08                      mov    DWORD PTR [edx+esi*1+0x8],eax
4154b0e4: 89 75 d0                         mov    DWORD PTR [ebp-0x30],esi
4154b0e7: 89 4c 32 0c                      mov    DWORD PTR [edx+esi*1+0xc],ecx
4154b0eb: 8b 03                            mov    eax,DWORD PTR [ebx]
4154b0ed: 8b 4b 04                         mov    ecx,DWORD PTR [ebx+0x4]
4154b0f0: 39 f9                            cmp    ecx,edi
4154b0f2: 89 d6                            mov    esi,edx
4154b0f4: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
4154b0f7: 89 fa                            mov    edx,edi
4154b0f9: 0f 84 a9 00 00 00                je     0x4154b1a8
4154b0ff: 39 d0                            cmp    eax,edx
4154b101: 74 47                            je     0x4154b14a
4154b103: 31 c9                            xor    ecx,ecx
4154b105: 89 fb                            mov    ebx,edi
4154b107: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4154b110: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154b114: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154b117: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154b11d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154b123: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154b127: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154b12f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154b137: 8d 14 08                         lea    edx,[eax+ecx*1]
4154b13a: 83 c2 10                         add    edx,0x10
4154b13d: 83 c1 10                         add    ecx,0x10
4154b140: 39 da                            cmp    edx,ebx
4154b142: 75 cc                            jne    0x4154b110
4154b144: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4154b147: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154b14a: 89 f8                            mov    eax,edi
4154b14c: 39 f9                            cmp    ecx,edi
4154b14e: 0f 84 a0 00 00 00                je     0x4154b1f4
4154b154: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154b157: 8b 55 d0                         mov    edx,DWORD PTR [ebp-0x30]
4154b15a: 01 d0                            add    eax,edx
4154b15c: 83 c0 18                         add    eax,0x18
4154b15f: 31 d2                            xor    edx,edx
4154b161: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154b170: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
4154b174: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
4154b178: 89 fe                            mov    esi,edi
4154b17a: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
4154b180: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
4154b185: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
4154b189: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
4154b191: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
4154b199: 8d 34 17                         lea    esi,[edi+edx*1]
4154b19c: 83 c6 10                         add    esi,0x10
4154b19f: 83 c2 10                         add    edx,0x10
4154b1a2: 39 ce                            cmp    esi,ecx
4154b1a4: 75 ca                            jne    0x4154b170
4154b1a6: eb 4c                            jmp    0x4154b1f4
4154b1a8: 39 d0                            cmp    eax,edx
4154b1aa: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154b1ad: 74 50                            je     0x4154b1ff
4154b1af: 31 c9                            xor    ecx,ecx
4154b1b1: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b1b4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154b1c0: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154b1c4: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154b1c7: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154b1cd: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154b1d3: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154b1d7: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154b1df: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154b1e7: 8d 14 08                         lea    edx,[eax+ecx*1]
4154b1ea: 83 c2 10                         add    edx,0x10
4154b1ed: 83 c1 10                         add    ecx,0x10
4154b1f0: 39 fa                            cmp    edx,edi
4154b1f2: 75 cc                            jne    0x4154b1c0
4154b1f4: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b1f7: 8b 3b                            mov    edi,DWORD PTR [ebx]
4154b1f9: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154b1fc: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b1ff: 85 ff                            test   edi,edi
4154b201: 74 72                            je     0x4154b275
4154b203: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
4154b206: 89 f9                            mov    ecx,edi
4154b208: 89 45 c8                         mov    DWORD PTR [ebp-0x38],eax
4154b20b: 39 c7                            cmp    edi,eax
4154b20d: 74 38                            je     0x4154b247
4154b20f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154b216: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4154b220: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154b223: 83 c1 08                         add    ecx,0x8
4154b226: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
4154b229: 50                               push   eax
4154b22a: e8 f1 3a dc ff                   call   0x4130ed20
4154b22f: 8b 4d d4                         mov    ecx,DWORD PTR [ebp-0x2c]
4154b232: 83 c1 08                         add    ecx,0x8
4154b235: 3b 4d c8                         cmp    ecx,DWORD PTR [ebp-0x38]
4154b238: 75 e6                            jne    0x4154b220
4154b23a: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b23d: 8b 13                            mov    edx,DWORD PTR [ebx]
4154b23f: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154b242: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b245: eb 04                            jmp    0x4154b24b
4154b247: 89 d7                            mov    edi,edx
4154b249: 89 ca                            mov    edx,ecx
4154b24b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154b24e: 29 d0                            sub    eax,edx
4154b250: 3d 00 10 00 00                   cmp    eax,0x1000
4154b255: 72 12                            jb     0x4154b269
4154b257: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4154b25a: 83 c2 fc                         add    edx,0xfffffffc
4154b25d: 29 ca                            sub    edx,ecx
4154b25f: 83 fa 20                         cmp    edx,0x20
4154b262: 73 41                            jae    0x4154b2a5
4154b264: 83 c0 23                         add    eax,0x23
4154b267: 89 ca                            mov    edx,ecx
4154b269: 50                               push   eax
4154b26a: 52                               push   edx
4154b26b: e8 75 c9 85 00                   call   0x41da7be5
4154b270: 83 c4 08                         add    esp,0x8
4154b273: 89 fa                            mov    edx,edi
4154b275: 8b 45 d0                         mov    eax,DWORD PTR [ebp-0x30]
4154b278: 01 f0                            add    eax,esi
4154b27a: 89 33                            mov    DWORD PTR [ebx],esi
4154b27c: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
4154b27f: c1 e1 04                         shl    ecx,0x4
4154b282: 01 f1                            add    ecx,esi
4154b284: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
4154b287: 01 f2                            add    edx,esi
4154b289: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
4154b28c: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154b28f: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154b296: 83 c4 2c                         add    esp,0x2c
4154b299: 5e                               pop    esi
4154b29a: 5f                               pop    edi
4154b29b: 5b                               pop    ebx
4154b29c: 5d                               pop    ebp
4154b29d: c2 08 00                         ret    0x8
4154b2a0: e8 1b 72 d5 ff                   call   0x412a24c0
4154b2a5: e8 45 da ad 00                   call   0x42028cef
4154b2aa: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4154b2b0: 55                               push   ebp
4154b2b1: 83 ec 08                         sub    esp,0x8
4154b2b4: 83 c5 0c                         add    ebp,0xc
4154b2b7: e8 69 ef ab 00                   call   0x4200a225
```

## growNull · 0x4154b480

```asm
4154b480: 55                               push   ebp
4154b481: 89 e5                            mov    ebp,esp
4154b483: 53                               push   ebx
4154b484: 57                               push   edi
4154b485: 56                               push   esi
4154b486: 83 ec 2c                         sub    esp,0x2c
4154b489: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154b48c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154b493: 8d 45 e8                         lea    eax,[ebp-0x18]
4154b496: c7 45 ec c0 52 55 41             mov    DWORD PTR [ebp-0x14],0x415552c0
4154b49d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154b4a4: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154b4a7: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154b4ad: 8b 31                            mov    esi,DWORD PTR [ecx]
4154b4af: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
4154b4b2: 29 f3                            sub    ebx,esi
4154b4b4: c1 fb 04                         sar    ebx,0x4
4154b4b7: 43                               inc    ebx
4154b4b8: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4154b4bb: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4154b4be: 29 f1                            sub    ecx,esi
4154b4c0: c1 f9 04                         sar    ecx,0x4
4154b4c3: 89 c8                            mov    eax,ecx
4154b4c5: d1 e8                            shr    eax,1
4154b4c7: ba ff ff ff 0f                   mov    edx,0xfffffff
4154b4cc: 29 c2                            sub    edx,eax
4154b4ce: 01 c8                            add    eax,ecx
4154b4d0: 39 d8                            cmp    eax,ebx
4154b4d2: 89 5d d0                         mov    DWORD PTR [ebp-0x30],ebx
4154b4d5: 0f 46 c3                         cmovbe eax,ebx
4154b4d8: 39 d1                            cmp    ecx,edx
4154b4da: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4154b4df: 0f 47 c1                         cmova  eax,ecx
4154b4e2: 3d 00 00 00 10                   cmp    eax,0x10000000
4154b4e7: 0f 83 20 02 00 00                jae    0x4154b70d
4154b4ed: 89 c1                            mov    ecx,eax
4154b4ef: c1 e1 04                         shl    ecx,0x4
4154b4f2: 3d 00 01 00 00                   cmp    eax,0x100
4154b4f7: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4154b4fa: 72 22                            jb     0x4154b51e
4154b4fc: 3d fe ff ff 0f                   cmp    eax,0xffffffe
4154b501: 0f 83 06 02 00 00                jae    0x4154b70d
4154b507: 8d 41 23                         lea    eax,[ecx+0x23]
4154b50a: 50                               push   eax
4154b50b: e8 6c c6 85 00                   call   0x41da7b7c
4154b510: 83 c4 04                         add    esp,0x4
4154b513: 8d 50 23                         lea    edx,[eax+0x23]
4154b516: 83 e2 e0                         and    edx,0xffffffe0
4154b519: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
4154b51c: eb 0b                            jmp    0x4154b529
4154b51e: 51                               push   ecx
4154b51f: e8 58 c6 85 00                   call   0x41da7b7c
4154b524: 83 c4 04                         add    esp,0x4
4154b527: 89 c2                            mov    edx,eax
4154b529: 8b 5d 08                         mov    ebx,DWORD PTR [ebp+0x8]
4154b52c: 89 d8                            mov    eax,ebx
4154b52e: 29 f0                            sub    eax,esi
4154b530: c1 f8 04                         sar    eax,0x4
4154b533: c1 e0 04                         shl    eax,0x4
4154b536: c6 04 02 00                      mov    BYTE PTR [edx+eax*1],0x0
4154b53a: 89 45 d4                         mov    DWORD PTR [ebp-0x2c],eax
4154b53d: c7 44 02 08 00 00 00 00          mov    DWORD PTR [edx+eax*1+0x8],0x0
4154b545: 8b 4d e0                         mov    ecx,DWORD PTR [ebp-0x20]
4154b548: 8b 01                            mov    eax,DWORD PTR [ecx]
4154b54a: 8b 49 04                         mov    ecx,DWORD PTR [ecx+0x4]
4154b54d: 39 d9                            cmp    ecx,ebx
4154b54f: 89 d6                            mov    esi,edx
4154b551: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
4154b554: 89 df                            mov    edi,ebx
4154b556: 0f 84 ac 00 00 00                je     0x4154b608
4154b55c: 39 d8                            cmp    eax,ebx
4154b55e: 74 4a                            je     0x4154b5aa
4154b560: 31 c9                            xor    ecx,ecx
4154b562: 89 fb                            mov    ebx,edi
4154b564: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154b570: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154b574: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154b577: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154b57d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154b583: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154b587: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154b58f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154b597: 8d 14 08                         lea    edx,[eax+ecx*1]
4154b59a: 83 c2 10                         add    edx,0x10
4154b59d: 83 c1 10                         add    ecx,0x10
4154b5a0: 39 da                            cmp    edx,ebx
4154b5a2: 75 cc                            jne    0x4154b570
4154b5a4: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4154b5a7: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154b5aa: 89 f8                            mov    eax,edi
4154b5ac: 39 f9                            cmp    ecx,edi
4154b5ae: 0f 84 a0 00 00 00                je     0x4154b654
4154b5b4: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154b5b7: 8b 55 d4                         mov    edx,DWORD PTR [ebp-0x2c]
4154b5ba: 01 d0                            add    eax,edx
4154b5bc: 83 c0 18                         add    eax,0x18
4154b5bf: 31 d2                            xor    edx,edx
4154b5c1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154b5d0: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
4154b5d4: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
4154b5d8: 89 fe                            mov    esi,edi
4154b5da: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
4154b5e0: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
4154b5e5: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
4154b5e9: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
4154b5f1: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
4154b5f9: 8d 34 17                         lea    esi,[edi+edx*1]
4154b5fc: 83 c6 10                         add    esi,0x10
4154b5ff: 83 c2 10                         add    edx,0x10
4154b602: 39 ce                            cmp    esi,ecx
4154b604: 75 ca                            jne    0x4154b5d0
4154b606: eb 4c                            jmp    0x4154b654
4154b608: 39 d8                            cmp    eax,ebx
4154b60a: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154b60d: 0f 84 ed 00 00 00                je     0x4154b700
4154b613: 31 c9                            xor    ecx,ecx
4154b615: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b618: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
4154b620: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154b624: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154b627: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154b62d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154b633: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154b637: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154b63f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154b647: 8d 14 08                         lea    edx,[eax+ecx*1]
4154b64a: 83 c2 10                         add    edx,0x10
4154b64d: 83 c1 10                         add    ecx,0x10
4154b650: 39 fa                            cmp    edx,edi
4154b652: 75 cc                            jne    0x4154b620
4154b654: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b657: 8b 3b                            mov    edi,DWORD PTR [ebx]
4154b659: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154b65c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b65f: 85 ff                            test   edi,edi
4154b661: 74 72                            je     0x4154b6d5
4154b663: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
4154b666: 89 f9                            mov    ecx,edi
4154b668: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
4154b66b: 39 c7                            cmp    edi,eax
4154b66d: 74 38                            je     0x4154b6a7
4154b66f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154b676: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4154b680: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154b683: 83 c1 08                         add    ecx,0x8
4154b686: 89 4d c8                         mov    DWORD PTR [ebp-0x38],ecx
4154b689: 50                               push   eax
4154b68a: e8 91 36 dc ff                   call   0x4130ed20
4154b68f: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
4154b692: 83 c1 08                         add    ecx,0x8
4154b695: 3b 4d cc                         cmp    ecx,DWORD PTR [ebp-0x34]
4154b698: 75 e6                            jne    0x4154b680
4154b69a: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b69d: 8b 13                            mov    edx,DWORD PTR [ebx]
4154b69f: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154b6a2: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154b6a5: eb 04                            jmp    0x4154b6ab
4154b6a7: 89 d7                            mov    edi,edx
4154b6a9: 89 ca                            mov    edx,ecx
4154b6ab: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154b6ae: 29 d0                            sub    eax,edx
4154b6b0: 3d 00 10 00 00                   cmp    eax,0x1000
4154b6b5: 72 12                            jb     0x4154b6c9
4154b6b7: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4154b6ba: 83 c2 fc                         add    edx,0xfffffffc
4154b6bd: 29 ca                            sub    edx,ecx
4154b6bf: 83 fa 20                         cmp    edx,0x20
4154b6c2: 73 4e                            jae    0x4154b712
4154b6c4: 83 c0 23                         add    eax,0x23
4154b6c7: 89 ca                            mov    edx,ecx
4154b6c9: 50                               push   eax
4154b6ca: 52                               push   edx
4154b6cb: e8 15 c5 85 00                   call   0x41da7be5
4154b6d0: 83 c4 08                         add    esp,0x8
4154b6d3: 89 fa                            mov    edx,edi
4154b6d5: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
4154b6d8: 01 f0                            add    eax,esi
4154b6da: 89 33                            mov    DWORD PTR [ebx],esi
4154b6dc: 8b 4d d0                         mov    ecx,DWORD PTR [ebp-0x30]
4154b6df: c1 e1 04                         shl    ecx,0x4
4154b6e2: 01 f1                            add    ecx,esi
4154b6e4: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
4154b6e7: 01 f2                            add    edx,esi
4154b6e9: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
4154b6ec: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154b6ef: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154b6f6: 83 c4 2c                         add    esp,0x2c
4154b6f9: 5e                               pop    esi
4154b6fa: 5f                               pop    edi
4154b6fb: 5b                               pop    ebx
4154b6fc: 5d                               pop    ebp
4154b6fd: c2 08 00                         ret    0x8
4154b700: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154b703: 85 ff                            test   edi,edi
4154b705: 0f 85 58 ff ff ff                jne    0x4154b663
4154b70b: eb c8                            jmp    0x4154b6d5
4154b70d: e8 ae 6d d5 ff                   call   0x412a24c0
4154b712: e8 d8 d5 ad 00                   call   0x42028cef
4154b717: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4154b720: 55                               push   ebp
4154b721: 83 ec 08                         sub    esp,0x8
4154b724: 83 c5 0c                         add    ebp,0xc
4154b727: e8 f9 ea ab 00                   call   0x4200a225
```

## growSigned · 0x4154c570

```asm
4154c570: 55                               push   ebp
4154c571: 89 e5                            mov    ebp,esp
4154c573: 53                               push   ebx
4154c574: 57                               push   edi
4154c575: 56                               push   esi
4154c576: 83 ec 2c                         sub    esp,0x2c
4154c579: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154c57c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154c583: 8d 45 e8                         lea    eax,[ebp-0x18]
4154c586: c7 45 ec 40 53 55 41             mov    DWORD PTR [ebp-0x14],0x41555340
4154c58d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154c594: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154c597: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154c59d: 8b 31                            mov    esi,DWORD PTR [ecx]
4154c59f: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
4154c5a2: 29 f3                            sub    ebx,esi
4154c5a4: c1 fb 04                         sar    ebx,0x4
4154c5a7: 43                               inc    ebx
4154c5a8: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4154c5ab: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4154c5ae: 29 f1                            sub    ecx,esi
4154c5b0: c1 f9 04                         sar    ecx,0x4
4154c5b3: 89 c8                            mov    eax,ecx
4154c5b5: d1 e8                            shr    eax,1
4154c5b7: ba ff ff ff 0f                   mov    edx,0xfffffff
4154c5bc: 29 c2                            sub    edx,eax
4154c5be: 01 c8                            add    eax,ecx
4154c5c0: 39 d8                            cmp    eax,ebx
4154c5c2: 89 5d cc                         mov    DWORD PTR [ebp-0x34],ebx
4154c5c5: 0f 46 c3                         cmovbe eax,ebx
4154c5c8: 39 d1                            cmp    ecx,edx
4154c5ca: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4154c5cf: 0f 47 c1                         cmova  eax,ecx
4154c5d2: 3d 00 00 00 10                   cmp    eax,0x10000000
4154c5d7: 0f 83 33 02 00 00                jae    0x4154c810
4154c5dd: 89 c1                            mov    ecx,eax
4154c5df: c1 e1 04                         shl    ecx,0x4
4154c5e2: 3d 00 01 00 00                   cmp    eax,0x100
4154c5e7: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4154c5ea: 89 75 d4                         mov    DWORD PTR [ebp-0x2c],esi
4154c5ed: 72 25                            jb     0x4154c614
4154c5ef: 3d fe ff ff 0f                   cmp    eax,0xffffffe
4154c5f4: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154c5f7: 0f 83 13 02 00 00                jae    0x4154c810
4154c5fd: 8d 41 23                         lea    eax,[ecx+0x23]
4154c600: 50                               push   eax
4154c601: e8 76 b5 85 00                   call   0x41da7b7c
4154c606: 83 c4 04                         add    esp,0x4
4154c609: 8d 50 23                         lea    edx,[eax+0x23]
4154c60c: 83 e2 e0                         and    edx,0xffffffe0
4154c60f: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
4154c612: eb 0e                            jmp    0x4154c622
4154c614: 51                               push   ecx
4154c615: e8 62 b5 85 00                   call   0x41da7b7c
4154c61a: 83 c4 04                         add    esp,0x4
4154c61d: 89 c2                            mov    edx,eax
4154c61f: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154c622: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4154c625: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4154c628: 89 fe                            mov    esi,edi
4154c62a: 2b 75 d4                         sub    esi,DWORD PTR [ebp-0x2c]
4154c62d: c1 fe 04                         sar    esi,0x4
4154c630: c1 e6 04                         shl    esi,0x4
4154c633: c6 04 32 00                      mov    BYTE PTR [edx+esi*1],0x0
4154c637: c7 44 32 0c 00 00 00 00          mov    DWORD PTR [edx+esi*1+0xc],0x0
4154c63f: c7 44 32 08 00 00 00 00          mov    DWORD PTR [edx+esi*1+0x8],0x0
4154c647: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154c64a: 8b 00                            mov    eax,DWORD PTR [eax]
4154c64c: c6 04 32 05                      mov    BYTE PTR [edx+esi*1],0x5
4154c650: 89 44 32 08                      mov    DWORD PTR [edx+esi*1+0x8],eax
4154c654: 89 75 d0                         mov    DWORD PTR [ebp-0x30],esi
4154c657: 89 4c 32 0c                      mov    DWORD PTR [edx+esi*1+0xc],ecx
4154c65b: 8b 03                            mov    eax,DWORD PTR [ebx]
4154c65d: 8b 4b 04                         mov    ecx,DWORD PTR [ebx+0x4]
4154c660: 39 f9                            cmp    ecx,edi
4154c662: 89 d6                            mov    esi,edx
4154c664: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
4154c667: 89 fa                            mov    edx,edi
4154c669: 0f 84 a9 00 00 00                je     0x4154c718
4154c66f: 39 d0                            cmp    eax,edx
4154c671: 74 47                            je     0x4154c6ba
4154c673: 31 c9                            xor    ecx,ecx
4154c675: 89 fb                            mov    ebx,edi
4154c677: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4154c680: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154c684: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154c687: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154c68d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154c693: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154c697: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154c69f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154c6a7: 8d 14 08                         lea    edx,[eax+ecx*1]
4154c6aa: 83 c2 10                         add    edx,0x10
4154c6ad: 83 c1 10                         add    ecx,0x10
4154c6b0: 39 da                            cmp    edx,ebx
4154c6b2: 75 cc                            jne    0x4154c680
4154c6b4: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4154c6b7: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154c6ba: 89 f8                            mov    eax,edi
4154c6bc: 39 f9                            cmp    ecx,edi
4154c6be: 0f 84 a0 00 00 00                je     0x4154c764
4154c6c4: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154c6c7: 8b 55 d0                         mov    edx,DWORD PTR [ebp-0x30]
4154c6ca: 01 d0                            add    eax,edx
4154c6cc: 83 c0 18                         add    eax,0x18
4154c6cf: 31 d2                            xor    edx,edx
4154c6d1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154c6e0: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
4154c6e4: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
4154c6e8: 89 fe                            mov    esi,edi
4154c6ea: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
4154c6f0: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
4154c6f5: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
4154c6f9: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
4154c701: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
4154c709: 8d 34 17                         lea    esi,[edi+edx*1]
4154c70c: 83 c6 10                         add    esi,0x10
4154c70f: 83 c2 10                         add    edx,0x10
4154c712: 39 ce                            cmp    esi,ecx
4154c714: 75 ca                            jne    0x4154c6e0
4154c716: eb 4c                            jmp    0x4154c764
4154c718: 39 d0                            cmp    eax,edx
4154c71a: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154c71d: 74 50                            je     0x4154c76f
4154c71f: 31 c9                            xor    ecx,ecx
4154c721: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154c724: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154c730: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154c734: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154c737: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154c73d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154c743: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154c747: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154c74f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154c757: 8d 14 08                         lea    edx,[eax+ecx*1]
4154c75a: 83 c2 10                         add    edx,0x10
4154c75d: 83 c1 10                         add    ecx,0x10
4154c760: 39 fa                            cmp    edx,edi
4154c762: 75 cc                            jne    0x4154c730
4154c764: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154c767: 8b 3b                            mov    edi,DWORD PTR [ebx]
4154c769: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154c76c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154c76f: 85 ff                            test   edi,edi
4154c771: 74 72                            je     0x4154c7e5
4154c773: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
4154c776: 89 f9                            mov    ecx,edi
4154c778: 89 45 c8                         mov    DWORD PTR [ebp-0x38],eax
4154c77b: 39 c7                            cmp    edi,eax
4154c77d: 74 38                            je     0x4154c7b7
4154c77f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154c786: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4154c790: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154c793: 83 c1 08                         add    ecx,0x8
4154c796: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
4154c799: 50                               push   eax
4154c79a: e8 81 25 dc ff                   call   0x4130ed20
4154c79f: 8b 4d d4                         mov    ecx,DWORD PTR [ebp-0x2c]
4154c7a2: 83 c1 08                         add    ecx,0x8
4154c7a5: 3b 4d c8                         cmp    ecx,DWORD PTR [ebp-0x38]
4154c7a8: 75 e6                            jne    0x4154c790
4154c7aa: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154c7ad: 8b 13                            mov    edx,DWORD PTR [ebx]
4154c7af: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154c7b2: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154c7b5: eb 04                            jmp    0x4154c7bb
4154c7b7: 89 d7                            mov    edi,edx
4154c7b9: 89 ca                            mov    edx,ecx
4154c7bb: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154c7be: 29 d0                            sub    eax,edx
4154c7c0: 3d 00 10 00 00                   cmp    eax,0x1000
4154c7c5: 72 12                            jb     0x4154c7d9
4154c7c7: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4154c7ca: 83 c2 fc                         add    edx,0xfffffffc
4154c7cd: 29 ca                            sub    edx,ecx
4154c7cf: 83 fa 20                         cmp    edx,0x20
4154c7d2: 73 41                            jae    0x4154c815
4154c7d4: 83 c0 23                         add    eax,0x23
4154c7d7: 89 ca                            mov    edx,ecx
4154c7d9: 50                               push   eax
4154c7da: 52                               push   edx
4154c7db: e8 05 b4 85 00                   call   0x41da7be5
4154c7e0: 83 c4 08                         add    esp,0x8
4154c7e3: 89 fa                            mov    edx,edi
4154c7e5: 8b 45 d0                         mov    eax,DWORD PTR [ebp-0x30]
4154c7e8: 01 f0                            add    eax,esi
4154c7ea: 89 33                            mov    DWORD PTR [ebx],esi
4154c7ec: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
4154c7ef: c1 e1 04                         shl    ecx,0x4
4154c7f2: 01 f1                            add    ecx,esi
4154c7f4: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
4154c7f7: 01 f2                            add    edx,esi
4154c7f9: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
4154c7fc: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154c7ff: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154c806: 83 c4 2c                         add    esp,0x2c
4154c809: 5e                               pop    esi
4154c80a: 5f                               pop    edi
4154c80b: 5b                               pop    ebx
4154c80c: 5d                               pop    ebp
4154c80d: c2 08 00                         ret    0x8
4154c810: e8 ab 5c d5 ff                   call   0x412a24c0
4154c815: e8 d5 c4 ad 00                   call   0x42028cef
4154c81a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4154c820: 55                               push   ebp
4154c821: 83 ec 08                         sub    esp,0x8
4154c824: 83 c5 0c                         add    ebp,0xc
4154c827: e8 f9 d9 ab 00                   call   0x4200a225
```

## growReal · 0x4154ef50

```asm
4154ef50: 55                               push   ebp
4154ef51: 89 e5                            mov    ebp,esp
4154ef53: 53                               push   ebx
4154ef54: 57                               push   edi
4154ef55: 56                               push   esi
4154ef56: 83 ec 2c                         sub    esp,0x2c
4154ef59: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4154ef5c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4154ef63: 8d 45 e8                         lea    eax,[ebp-0x18]
4154ef66: c7 45 ec b0 53 55 41             mov    DWORD PTR [ebp-0x14],0x415553b0
4154ef6d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4154ef74: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4154ef77: 64 a3 00 00 00 00                mov    fs:0x0,eax
4154ef7d: 8b 31                            mov    esi,DWORD PTR [ecx]
4154ef7f: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
4154ef82: 29 f3                            sub    ebx,esi
4154ef84: c1 fb 04                         sar    ebx,0x4
4154ef87: 43                               inc    ebx
4154ef88: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4154ef8b: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4154ef8e: 29 f1                            sub    ecx,esi
4154ef90: c1 f9 04                         sar    ecx,0x4
4154ef93: 89 c8                            mov    eax,ecx
4154ef95: d1 e8                            shr    eax,1
4154ef97: ba ff ff ff 0f                   mov    edx,0xfffffff
4154ef9c: 29 c2                            sub    edx,eax
4154ef9e: 01 c8                            add    eax,ecx
4154efa0: 39 d8                            cmp    eax,ebx
4154efa2: 89 5d d0                         mov    DWORD PTR [ebp-0x30],ebx
4154efa5: 0f 46 c3                         cmovbe eax,ebx
4154efa8: 39 d1                            cmp    ecx,edx
4154efaa: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4154efaf: 0f 47 c1                         cmova  eax,ecx
4154efb2: 3d 00 00 00 10                   cmp    eax,0x10000000
4154efb7: 0f 83 23 02 00 00                jae    0x4154f1e0
4154efbd: 89 c1                            mov    ecx,eax
4154efbf: c1 e1 04                         shl    ecx,0x4
4154efc2: 3d 00 01 00 00                   cmp    eax,0x100
4154efc7: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4154efca: 72 25                            jb     0x4154eff1
4154efcc: 3d fe ff ff 0f                   cmp    eax,0xffffffe
4154efd1: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154efd4: 0f 83 06 02 00 00                jae    0x4154f1e0
4154efda: 8d 41 23                         lea    eax,[ecx+0x23]
4154efdd: 50                               push   eax
4154efde: e8 99 8b 85 00                   call   0x41da7b7c
4154efe3: 83 c4 04                         add    esp,0x4
4154efe6: 8d 50 23                         lea    edx,[eax+0x23]
4154efe9: 83 e2 e0                         and    edx,0xffffffe0
4154efec: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
4154efef: eb 0e                            jmp    0x4154efff
4154eff1: 51                               push   ecx
4154eff2: e8 85 8b 85 00                   call   0x41da7b7c
4154eff7: 83 c4 04                         add    esp,0x4
4154effa: 89 c2                            mov    edx,eax
4154effc: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154efff: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4154f002: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4154f005: 89 f9                            mov    ecx,edi
4154f007: 29 f1                            sub    ecx,esi
4154f009: c1 f9 04                         sar    ecx,0x4
4154f00c: c1 e1 04                         shl    ecx,0x4
4154f00f: c6 04 0a 00                      mov    BYTE PTR [edx+ecx*1],0x0
4154f013: c7 44 0a 0c 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0xc],0x0
4154f01b: c7 44 0a 08 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0x8],0x0
4154f023: f2 0f 10 00                      movsd  xmm0,QWORD PTR [eax]
4154f027: c6 04 0a 07                      mov    BYTE PTR [edx+ecx*1],0x7
4154f02b: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
4154f02e: f2 0f 11 44 0a 08                movsd  QWORD PTR [edx+ecx*1+0x8],xmm0
4154f034: 8b 03                            mov    eax,DWORD PTR [ebx]
4154f036: 8b 4b 04                         mov    ecx,DWORD PTR [ebx+0x4]
4154f039: 39 f9                            cmp    ecx,edi
4154f03b: 89 d6                            mov    esi,edx
4154f03d: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
4154f040: 89 fa                            mov    edx,edi
4154f042: 0f 84 a0 00 00 00                je     0x4154f0e8
4154f048: 39 d0                            cmp    eax,edx
4154f04a: 74 3e                            je     0x4154f08a
4154f04c: 31 c9                            xor    ecx,ecx
4154f04e: 89 fb                            mov    ebx,edi
4154f050: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154f054: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154f057: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154f05d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154f063: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154f067: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154f06f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154f077: 8d 14 08                         lea    edx,[eax+ecx*1]
4154f07a: 83 c2 10                         add    edx,0x10
4154f07d: 83 c1 10                         add    ecx,0x10
4154f080: 39 da                            cmp    edx,ebx
4154f082: 75 cc                            jne    0x4154f050
4154f084: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4154f087: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4154f08a: 89 f8                            mov    eax,edi
4154f08c: 39 f9                            cmp    ecx,edi
4154f08e: 0f 84 a0 00 00 00                je     0x4154f134
4154f094: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4154f097: 8b 55 d4                         mov    edx,DWORD PTR [ebp-0x2c]
4154f09a: 01 d0                            add    eax,edx
4154f09c: 83 c0 18                         add    eax,0x18
4154f09f: 31 d2                            xor    edx,edx
4154f0a1: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154f0b0: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
4154f0b4: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
4154f0b8: 89 fe                            mov    esi,edi
4154f0ba: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
4154f0c0: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
4154f0c5: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
4154f0c9: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
4154f0d1: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
4154f0d9: 8d 34 17                         lea    esi,[edi+edx*1]
4154f0dc: 83 c6 10                         add    esi,0x10
4154f0df: 83 c2 10                         add    edx,0x10
4154f0e2: 39 ce                            cmp    esi,ecx
4154f0e4: 75 ca                            jne    0x4154f0b0
4154f0e6: eb 4c                            jmp    0x4154f134
4154f0e8: 39 d0                            cmp    eax,edx
4154f0ea: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154f0ed: 74 50                            je     0x4154f13f
4154f0ef: 31 c9                            xor    ecx,ecx
4154f0f1: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f0f4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4154f100: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4154f104: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4154f107: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4154f10d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4154f113: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4154f117: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4154f11f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4154f127: 8d 14 08                         lea    edx,[eax+ecx*1]
4154f12a: 83 c2 10                         add    edx,0x10
4154f12d: 83 c1 10                         add    ecx,0x10
4154f130: 39 fa                            cmp    edx,edi
4154f132: 75 cc                            jne    0x4154f100
4154f134: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154f137: 8b 3b                            mov    edi,DWORD PTR [ebx]
4154f139: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4154f13c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f13f: 85 ff                            test   edi,edi
4154f141: 74 72                            je     0x4154f1b5
4154f143: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
4154f146: 89 f9                            mov    ecx,edi
4154f148: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
4154f14b: 39 c7                            cmp    edi,eax
4154f14d: 74 38                            je     0x4154f187
4154f14f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4154f156: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4154f160: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4154f163: 83 c1 08                         add    ecx,0x8
4154f166: 89 4d c8                         mov    DWORD PTR [ebp-0x38],ecx
4154f169: 50                               push   eax
4154f16a: e8 b1 fb db ff                   call   0x4130ed20
4154f16f: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
4154f172: 83 c1 08                         add    ecx,0x8
4154f175: 3b 4d cc                         cmp    ecx,DWORD PTR [ebp-0x34]
4154f178: 75 e6                            jne    0x4154f160
4154f17a: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4154f17d: 8b 13                            mov    edx,DWORD PTR [ebx]
4154f17f: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4154f182: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4154f185: eb 04                            jmp    0x4154f18b
4154f187: 89 d7                            mov    edi,edx
4154f189: 89 ca                            mov    edx,ecx
4154f18b: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4154f18e: 29 d0                            sub    eax,edx
4154f190: 3d 00 10 00 00                   cmp    eax,0x1000
4154f195: 72 12                            jb     0x4154f1a9
4154f197: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4154f19a: 83 c2 fc                         add    edx,0xfffffffc
4154f19d: 29 ca                            sub    edx,ecx
4154f19f: 83 fa 20                         cmp    edx,0x20
4154f1a2: 73 41                            jae    0x4154f1e5
4154f1a4: 83 c0 23                         add    eax,0x23
4154f1a7: 89 ca                            mov    edx,ecx
4154f1a9: 50                               push   eax
4154f1aa: 52                               push   edx
4154f1ab: e8 35 8a 85 00                   call   0x41da7be5
4154f1b0: 83 c4 08                         add    esp,0x8
4154f1b3: 89 fa                            mov    edx,edi
4154f1b5: 8b 45 d4                         mov    eax,DWORD PTR [ebp-0x2c]
4154f1b8: 01 f0                            add    eax,esi
4154f1ba: 89 33                            mov    DWORD PTR [ebx],esi
4154f1bc: 8b 4d d0                         mov    ecx,DWORD PTR [ebp-0x30]
4154f1bf: c1 e1 04                         shl    ecx,0x4
4154f1c2: 01 f1                            add    ecx,esi
4154f1c4: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
4154f1c7: 01 f2                            add    edx,esi
4154f1c9: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
4154f1cc: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4154f1cf: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4154f1d6: 83 c4 2c                         add    esp,0x2c
4154f1d9: 5e                               pop    esi
4154f1da: 5f                               pop    edi
4154f1db: 5b                               pop    ebx
4154f1dc: 5d                               pop    ebp
4154f1dd: c2 08 00                         ret    0x8
4154f1e0: e8 db 32 d5 ff                   call   0x412a24c0
4154f1e5: e8 05 9b ad 00                   call   0x42028cef
4154f1ea: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4154f1f0: 55                               push   ebp
4154f1f1: 83 ec 08                         sub    esp,0x8
4154f1f4: 83 c5 0c                         add    ebp,0xc
4154f1f7: e8 29 b0 ab 00                   call   0x4200a225
```

## growBinary · 0x41551970

```asm
41551970: 55                               push   ebp
41551971: 89 e5                            mov    ebp,esp
41551973: 53                               push   ebx
41551974: 57                               push   edi
41551975: 56                               push   esi
41551976: 83 ec 2c                         sub    esp,0x2c
41551979: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4155197c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41551983: 8d 45 e8                         lea    eax,[ebp-0x18]
41551986: c7 45 ec d0 51 55 41             mov    DWORD PTR [ebp-0x14],0x415551d0
4155198d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
41551994: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
41551997: 64 a3 00 00 00 00                mov    fs:0x0,eax
4155199d: 8b 31                            mov    esi,DWORD PTR [ecx]
4155199f: 8b 79 04                         mov    edi,DWORD PTR [ecx+0x4]
415519a2: 29 f7                            sub    edi,esi
415519a4: c1 ff 04                         sar    edi,0x4
415519a7: 47                               inc    edi
415519a8: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
415519ab: 29 f0                            sub    eax,esi
415519ad: c1 f8 04                         sar    eax,0x4
415519b0: 89 c3                            mov    ebx,eax
415519b2: d1 eb                            shr    ebx,1
415519b4: ba ff ff ff 0f                   mov    edx,0xfffffff
415519b9: 29 da                            sub    edx,ebx
415519bb: 01 c3                            add    ebx,eax
415519bd: 39 fb                            cmp    ebx,edi
415519bf: 89 7d c8                         mov    DWORD PTR [ebp-0x38],edi
415519c2: 0f 46 df                         cmovbe ebx,edi
415519c5: 39 d0                            cmp    eax,edx
415519c7: b8 ff ff ff 0f                   mov    eax,0xfffffff
415519cc: 0f 47 d8                         cmova  ebx,eax
415519cf: 81 fb 00 00 00 10                cmp    ebx,0x10000000
415519d5: 0f 83 ea 01 00 00                jae    0x41551bc5
415519db: 89 d8                            mov    eax,ebx
415519dd: c1 e0 04                         shl    eax,0x4
415519e0: 81 fb 00 01 00 00                cmp    ebx,0x100
415519e6: 89 4d dc                         mov    DWORD PTR [ebp-0x24],ecx
415519e9: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
415519ec: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
415519ef: 72 23                            jb     0x41551a14
415519f1: 81 fb fe ff ff 0f                cmp    ebx,0xffffffe
415519f7: 0f 83 c8 01 00 00                jae    0x41551bc5
415519fd: 83 c0 23                         add    eax,0x23
41551a00: 50                               push   eax
41551a01: e8 76 61 85 00                   call   0x41da7b7c
41551a06: 83 c4 04                         add    esp,0x4
41551a09: 8d 50 23                         lea    edx,[eax+0x23]
41551a0c: 83 e2 e0                         and    edx,0xffffffe0
41551a0f: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
41551a12: eb 0b                            jmp    0x41551a1f
41551a14: 50                               push   eax
41551a15: e8 62 61 85 00                   call   0x41da7b7c
41551a1a: 83 c4 04                         add    esp,0x4
41551a1d: 89 c2                            mov    edx,eax
41551a1f: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
41551a22: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41551a25: 29 f1                            sub    ecx,esi
41551a27: c1 f9 04                         sar    ecx,0x4
41551a2a: c1 e1 04                         shl    ecx,0x4
41551a2d: 8d 34 0a                         lea    esi,[edx+ecx*1]
41551a30: c6 04 0a 00                      mov    BYTE PTR [edx+ecx*1],0x0
41551a34: c7 44 0a 0c 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0xc],0x0
41551a3c: c7 44 0a 08 00 00 00 00          mov    DWORD PTR [edx+ecx*1+0x8],0x0
41551a44: 89 55 e0                         mov    DWORD PTR [ebp-0x20],edx
41551a47: 8d 4c 0a 10                      lea    ecx,[edx+ecx*1+0x10]
41551a4b: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
41551a4e: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41551a55: 50                               push   eax
41551a56: 89 75 d0                         mov    DWORD PTR [ebp-0x30],esi
41551a59: 56                               push   esi
41551a5a: e8 21 51 ff ff                   call   0x41546b80
41551a5f: 83 c4 08                         add    esp,0x8
41551a62: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41551a65: 8b 06                            mov    eax,DWORD PTR [esi]
41551a67: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
41551a6a: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41551a6d: 39 cb                            cmp    ebx,ecx
41551a6f: 0f 84 81 00 00 00                je     0x41551af6
41551a75: 39 c8                            cmp    eax,ecx
41551a77: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41551a7a: 74 3b                            je     0x41551ab7
41551a7c: 31 db                            xor    ebx,ebx
41551a7e: 66 90                            xchg   ax,ax
41551a80: 0f b6 14 18                      movzx  edx,BYTE PTR [eax+ebx*1]
41551a84: 88 14 1f                         mov    BYTE PTR [edi+ebx*1],dl
41551a87: f2 0f 10 44 18 08                movsd  xmm0,QWORD PTR [eax+ebx*1+0x8]
41551a8d: f2 0f 11 44 1f 08                movsd  QWORD PTR [edi+ebx*1+0x8],xmm0
41551a93: c6 04 18 00                      mov    BYTE PTR [eax+ebx*1],0x0
41551a97: c7 44 18 0c 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0xc],0x0
41551a9f: c7 44 18 08 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0x8],0x0
41551aa7: 8d 14 18                         lea    edx,[eax+ebx*1]
41551aaa: 83 c2 10                         add    edx,0x10
41551aad: 83 c3 10                         add    ebx,0x10
41551ab0: 39 ca                            cmp    edx,ecx
41551ab2: 75 cc                            jne    0x41551a80
41551ab4: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
41551ab7: 39 cb                            cmp    ebx,ecx
41551ab9: 8b 75 d8                         mov    esi,DWORD PTR [ebp-0x28]
41551abc: 74 76                            je     0x41551b34
41551abe: 31 c0                            xor    eax,eax
41551ac0: 0f b6 14 01                      movzx  edx,BYTE PTR [ecx+eax*1]
41551ac4: 88 14 06                         mov    BYTE PTR [esi+eax*1],dl
41551ac7: f2 0f 10 44 01 08                movsd  xmm0,QWORD PTR [ecx+eax*1+0x8]
41551acd: f2 0f 11 44 06 08                movsd  QWORD PTR [esi+eax*1+0x8],xmm0
41551ad3: c6 04 01 00                      mov    BYTE PTR [ecx+eax*1],0x0
41551ad7: c7 44 01 0c 00 00 00 00          mov    DWORD PTR [ecx+eax*1+0xc],0x0
41551adf: c7 44 01 08 00 00 00 00          mov    DWORD PTR [ecx+eax*1+0x8],0x0
41551ae7: 8d 14 01                         lea    edx,[ecx+eax*1]
41551aea: 83 c2 10                         add    edx,0x10
41551aed: 83 c0 10                         add    eax,0x10
41551af0: 39 da                            cmp    edx,ebx
41551af2: 75 cc                            jne    0x41551ac0
41551af4: eb 3e                            jmp    0x41551b34
41551af6: 39 c8                            cmp    eax,ecx
41551af8: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41551afb: 74 3c                            je     0x41551b39
41551afd: 31 db                            xor    ebx,ebx
41551aff: 90                               nop
41551b00: 0f b6 14 18                      movzx  edx,BYTE PTR [eax+ebx*1]
41551b04: 88 14 1f                         mov    BYTE PTR [edi+ebx*1],dl
41551b07: f2 0f 10 44 18 08                movsd  xmm0,QWORD PTR [eax+ebx*1+0x8]
41551b0d: f2 0f 11 44 1f 08                movsd  QWORD PTR [edi+ebx*1+0x8],xmm0
41551b13: c6 04 18 00                      mov    BYTE PTR [eax+ebx*1],0x0
41551b17: c7 44 18 0c 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0xc],0x0
41551b1f: c7 44 18 08 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0x8],0x0
41551b27: 8d 14 18                         lea    edx,[eax+ebx*1]
41551b2a: 83 c2 10                         add    edx,0x10
41551b2d: 83 c3 10                         add    ebx,0x10
41551b30: 39 ca                            cmp    edx,ecx
41551b32: 75 cc                            jne    0x41551b00
41551b34: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41551b37: 8b 0e                            mov    ecx,DWORD PTR [esi]
41551b39: 85 c9                            test   ecx,ecx
41551b3b: 74 5d                            je     0x41551b9a
41551b3d: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
41551b40: 89 45 d4                         mov    DWORD PTR [ebp-0x2c],eax
41551b43: 39 c1                            cmp    ecx,eax
41551b45: 74 2b                            je     0x41551b72
41551b47: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
41551b4e: 66 90                            xchg   ax,ax
41551b50: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41551b53: 83 c1 08                         add    ecx,0x8
41551b56: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
41551b59: 50                               push   eax
41551b5a: e8 c1 d1 db ff                   call   0x4130ed20
41551b5f: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
41551b62: 83 c1 08                         add    ecx,0x8
41551b65: 3b 4d d4                         cmp    ecx,DWORD PTR [ebp-0x2c]
41551b68: 75 e6                            jne    0x41551b50
41551b6a: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41551b6d: 8b 0e                            mov    ecx,DWORD PTR [esi]
41551b6f: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41551b72: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41551b75: 29 c8                            sub    eax,ecx
41551b77: 3d 00 10 00 00                   cmp    eax,0x1000
41551b7c: 72 12                            jb     0x41551b90
41551b7e: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41551b81: 83 c1 fc                         add    ecx,0xfffffffc
41551b84: 29 d1                            sub    ecx,edx
41551b86: 83 f9 20                         cmp    ecx,0x20
41551b89: 73 3f                            jae    0x41551bca
41551b8b: 83 c0 23                         add    eax,0x23
41551b8e: 89 d1                            mov    ecx,edx
41551b90: 50                               push   eax
41551b91: 51                               push   ecx
41551b92: e8 4e 60 85 00                   call   0x41da7be5
41551b97: 83 c4 08                         add    esp,0x8
41551b9a: 89 3e                            mov    DWORD PTR [esi],edi
41551b9c: 8b 45 c8                         mov    eax,DWORD PTR [ebp-0x38]
41551b9f: c1 e0 04                         shl    eax,0x4
41551ba2: 01 f8                            add    eax,edi
41551ba4: 89 46 04                         mov    DWORD PTR [esi+0x4],eax
41551ba7: 8b 45 cc                         mov    eax,DWORD PTR [ebp-0x34]
41551baa: 01 f8                            add    eax,edi
41551bac: 89 46 08                         mov    DWORD PTR [esi+0x8],eax
41551baf: 8b 45 e8                         mov    eax,DWORD PTR [ebp-0x18]
41551bb2: 64 a3 00 00 00 00                mov    fs:0x0,eax
41551bb8: 8b 45 d0                         mov    eax,DWORD PTR [ebp-0x30]
41551bbb: 83 c4 2c                         add    esp,0x2c
41551bbe: 5e                               pop    esi
41551bbf: 5f                               pop    edi
41551bc0: 5b                               pop    ebx
41551bc1: 5d                               pop    ebp
41551bc2: c2 08 00                         ret    0x8
41551bc5: e8 f6 08 d5 ff                   call   0x412a24c0
41551bca: e8 20 71 ad 00                   call   0x42028cef
41551bcf: 90                               nop
41551bd0: 55                               push   ebp
41551bd1: 83 ec 0c                         sub    esp,0xc
41551bd4: 83 c5 0c                         add    ebp,0xc
41551bd7: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
41551bda: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41551bdd: 56                               push   esi
41551bde: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41551be1: 50                               push   eax
41551be2: 50                               push   eax
41551be3: e8 b8 f7 fe ff                   call   0x415413a0
41551be8: 83 c4 0c                         add    esp,0xc
41551beb: 89 f1                            mov    ecx,esi
41551bed: ff 75 d4                         push   DWORD PTR [ebp-0x2c]
41551bf0: ff 75 e0                         push   DWORD PTR [ebp-0x20]
41551bf3: e8 c8 0a fe ff                   call   0x415326c0
41551bf8: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
41551bff: 6a 00                            push   0x0
41551c01: 6a 00                            push   0x0
41551c03: e8 10 85 ab 00                   call   0x4200a118
41551c08: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41551c10: 55                               push   ebp
41551c11: 83 ec 0c                         sub    esp,0xc
41551c14: 83 c5 0c                         add    ebp,0xc
41551c17: e8 09 86 ab 00                   call   0x4200a225
```

## growContainer · 0x41554480

```asm
41554480: 55                               push   ebp
41554481: 89 e5                            mov    ebp,esp
41554483: 53                               push   ebx
41554484: 57                               push   edi
41554485: 56                               push   esi
41554486: 83 ec 2c                         sub    esp,0x2c
41554489: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4155448c: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
41554493: 8d 45 e8                         lea    eax,[ebp-0x18]
41554496: c7 45 ec 80 51 55 41             mov    DWORD PTR [ebp-0x14],0x41555180
4155449d: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
415544a4: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
415544a7: 64 a3 00 00 00 00                mov    fs:0x0,eax
415544ad: 8b 31                            mov    esi,DWORD PTR [ecx]
415544af: 8b 79 04                         mov    edi,DWORD PTR [ecx+0x4]
415544b2: 29 f7                            sub    edi,esi
415544b4: c1 ff 04                         sar    edi,0x4
415544b7: 47                               inc    edi
415544b8: 8b 41 08                         mov    eax,DWORD PTR [ecx+0x8]
415544bb: 29 f0                            sub    eax,esi
415544bd: c1 f8 04                         sar    eax,0x4
415544c0: 89 c3                            mov    ebx,eax
415544c2: d1 eb                            shr    ebx,1
415544c4: ba ff ff ff 0f                   mov    edx,0xfffffff
415544c9: 29 da                            sub    edx,ebx
415544cb: 01 c3                            add    ebx,eax
415544cd: 39 fb                            cmp    ebx,edi
415544cf: 89 7d c8                         mov    DWORD PTR [ebp-0x38],edi
415544d2: 0f 46 df                         cmovbe ebx,edi
415544d5: 39 d0                            cmp    eax,edx
415544d7: b8 ff ff ff 0f                   mov    eax,0xfffffff
415544dc: 0f 47 d8                         cmova  ebx,eax
415544df: 81 fb 00 00 00 10                cmp    ebx,0x10000000
415544e5: 0f 83 ed 01 00 00                jae    0x415546d8
415544eb: 89 d8                            mov    eax,ebx
415544ed: c1 e0 04                         shl    eax,0x4
415544f0: 81 fb 00 01 00 00                cmp    ebx,0x100
415544f6: 89 4d dc                         mov    DWORD PTR [ebp-0x24],ecx
415544f9: 89 45 cc                         mov    DWORD PTR [ebp-0x34],eax
415544fc: 89 5d d4                         mov    DWORD PTR [ebp-0x2c],ebx
415544ff: 72 23                            jb     0x41554524
41554501: 81 fb fe ff ff 0f                cmp    ebx,0xffffffe
41554507: 0f 83 cb 01 00 00                jae    0x415546d8
4155450d: 83 c0 23                         add    eax,0x23
41554510: 50                               push   eax
41554511: e8 66 36 85 00                   call   0x41da7b7c
41554516: 83 c4 04                         add    esp,0x4
41554519: 8d 48 23                         lea    ecx,[eax+0x23]
4155451c: 83 e1 e0                         and    ecx,0xffffffe0
4155451f: 89 41 fc                         mov    DWORD PTR [ecx-0x4],eax
41554522: eb 13                            jmp    0x41554537
41554524: 85 db                            test   ebx,ebx
41554526: 74 0d                            je     0x41554535
41554528: 50                               push   eax
41554529: e8 4e 36 85 00                   call   0x41da7b7c
4155452e: 83 c4 04                         add    esp,0x4
41554531: 89 c1                            mov    ecx,eax
41554533: eb 02                            jmp    0x41554537
41554535: 31 c9                            xor    ecx,ecx
41554537: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4155453a: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
4155453d: 29 f2                            sub    edx,esi
4155453f: c1 fa 04                         sar    edx,0x4
41554542: c1 e2 04                         shl    edx,0x4
41554545: 8d 34 11                         lea    esi,[ecx+edx*1]
41554548: 83 c6 10                         add    esi,0x10
4155454b: 89 75 d8                         mov    DWORD PTR [ebp-0x28],esi
4155454e: 0f b6 00                         movzx  eax,BYTE PTR [eax]
41554551: 88 04 11                         mov    BYTE PTR [ecx+edx*1],al
41554554: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
41554557: 89 55 d0                         mov    DWORD PTR [ebp-0x30],edx
4155455a: 01 d1                            add    ecx,edx
4155455c: 83 c1 08                         add    ecx,0x8
4155455f: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
41554566: 50                               push   eax
41554567: e8 94 3e ff ff                   call   0x41548400
4155456c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4155456f: 8b 06                            mov    eax,DWORD PTR [esi]
41554571: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
41554574: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
41554577: 39 cb                            cmp    ebx,ecx
41554579: 0f 84 87 00 00 00                je     0x41554606
4155457f: 39 c8                            cmp    eax,ecx
41554581: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41554584: 74 41                            je     0x415545c7
41554586: 31 db                            xor    ebx,ebx
41554588: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41554590: 0f b6 14 18                      movzx  edx,BYTE PTR [eax+ebx*1]
41554594: 88 14 1f                         mov    BYTE PTR [edi+ebx*1],dl
41554597: f2 0f 10 44 18 08                movsd  xmm0,QWORD PTR [eax+ebx*1+0x8]
4155459d: f2 0f 11 44 1f 08                movsd  QWORD PTR [edi+ebx*1+0x8],xmm0
415545a3: c6 04 18 00                      mov    BYTE PTR [eax+ebx*1],0x0
415545a7: c7 44 18 0c 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0xc],0x0
415545af: c7 44 18 08 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0x8],0x0
415545b7: 8d 14 18                         lea    edx,[eax+ebx*1]
415545ba: 83 c2 10                         add    edx,0x10
415545bd: 83 c3 10                         add    ebx,0x10
415545c0: 39 ca                            cmp    edx,ecx
415545c2: 75 cc                            jne    0x41554590
415545c4: 8b 5e 04                         mov    ebx,DWORD PTR [esi+0x4]
415545c7: 39 cb                            cmp    ebx,ecx
415545c9: 8b 75 d8                         mov    esi,DWORD PTR [ebp-0x28]
415545cc: 74 76                            je     0x41554644
415545ce: 31 c0                            xor    eax,eax
415545d0: 0f b6 14 01                      movzx  edx,BYTE PTR [ecx+eax*1]
415545d4: 88 14 06                         mov    BYTE PTR [esi+eax*1],dl
415545d7: f2 0f 10 44 01 08                movsd  xmm0,QWORD PTR [ecx+eax*1+0x8]
415545dd: f2 0f 11 44 06 08                movsd  QWORD PTR [esi+eax*1+0x8],xmm0
415545e3: c6 04 01 00                      mov    BYTE PTR [ecx+eax*1],0x0
415545e7: c7 44 01 0c 00 00 00 00          mov    DWORD PTR [ecx+eax*1+0xc],0x0
415545ef: c7 44 01 08 00 00 00 00          mov    DWORD PTR [ecx+eax*1+0x8],0x0
415545f7: 8d 14 01                         lea    edx,[ecx+eax*1]
415545fa: 83 c2 10                         add    edx,0x10
415545fd: 83 c0 10                         add    eax,0x10
41554600: 39 da                            cmp    edx,ebx
41554602: 75 cc                            jne    0x415545d0
41554604: eb 3e                            jmp    0x41554644
41554606: 39 c8                            cmp    eax,ecx
41554608: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
4155460b: 74 3c                            je     0x41554649
4155460d: 31 db                            xor    ebx,ebx
4155460f: 90                               nop
41554610: 0f b6 14 18                      movzx  edx,BYTE PTR [eax+ebx*1]
41554614: 88 14 1f                         mov    BYTE PTR [edi+ebx*1],dl
41554617: f2 0f 10 44 18 08                movsd  xmm0,QWORD PTR [eax+ebx*1+0x8]
4155461d: f2 0f 11 44 1f 08                movsd  QWORD PTR [edi+ebx*1+0x8],xmm0
41554623: c6 04 18 00                      mov    BYTE PTR [eax+ebx*1],0x0
41554627: c7 44 18 0c 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0xc],0x0
4155462f: c7 44 18 08 00 00 00 00          mov    DWORD PTR [eax+ebx*1+0x8],0x0
41554637: 8d 14 18                         lea    edx,[eax+ebx*1]
4155463a: 83 c2 10                         add    edx,0x10
4155463d: 83 c3 10                         add    ebx,0x10
41554640: 39 ca                            cmp    edx,ecx
41554642: 75 cc                            jne    0x41554610
41554644: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
41554647: 8b 0e                            mov    ecx,DWORD PTR [esi]
41554649: 85 c9                            test   ecx,ecx
4155464b: 74 5d                            je     0x415546aa
4155464d: 8b 46 04                         mov    eax,DWORD PTR [esi+0x4]
41554650: 89 45 d4                         mov    DWORD PTR [ebp-0x2c],eax
41554653: 39 c1                            cmp    ecx,eax
41554655: 74 2b                            je     0x41554682
41554657: c7 45 f0 02 00 00 00             mov    DWORD PTR [ebp-0x10],0x2
4155465e: 66 90                            xchg   ax,ax
41554660: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
41554663: 83 c1 08                         add    ecx,0x8
41554666: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
41554669: 50                               push   eax
4155466a: e8 b1 a6 db ff                   call   0x4130ed20
4155466f: 8b 4d d8                         mov    ecx,DWORD PTR [ebp-0x28]
41554672: 83 c1 08                         add    ecx,0x8
41554675: 3b 4d d4                         cmp    ecx,DWORD PTR [ebp-0x2c]
41554678: 75 e6                            jne    0x41554660
4155467a: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4155467d: 8b 0e                            mov    ecx,DWORD PTR [esi]
4155467f: 8b 7d e0                         mov    edi,DWORD PTR [ebp-0x20]
41554682: 8b 46 08                         mov    eax,DWORD PTR [esi+0x8]
41554685: 29 c8                            sub    eax,ecx
41554687: 3d 00 10 00 00                   cmp    eax,0x1000
4155468c: 72 12                            jb     0x415546a0
4155468e: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
41554691: 83 c1 fc                         add    ecx,0xfffffffc
41554694: 29 d1                            sub    ecx,edx
41554696: 83 f9 20                         cmp    ecx,0x20
41554699: 73 42                            jae    0x415546dd
4155469b: 83 c0 23                         add    eax,0x23
4155469e: 89 d1                            mov    ecx,edx
415546a0: 50                               push   eax
415546a1: 51                               push   ecx
415546a2: e8 3e 35 85 00                   call   0x41da7be5
415546a7: 83 c4 08                         add    esp,0x8
415546aa: 8b 45 d0                         mov    eax,DWORD PTR [ebp-0x30]
415546ad: 01 f8                            add    eax,edi
415546af: 89 3e                            mov    DWORD PTR [esi],edi
415546b1: 8b 4d c8                         mov    ecx,DWORD PTR [ebp-0x38]
415546b4: c1 e1 04                         shl    ecx,0x4
415546b7: 01 f9                            add    ecx,edi
415546b9: 89 4e 04                         mov    DWORD PTR [esi+0x4],ecx
415546bc: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
415546bf: 01 f9                            add    ecx,edi
415546c1: 89 4e 08                         mov    DWORD PTR [esi+0x8],ecx
415546c4: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
415546c7: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
415546ce: 83 c4 2c                         add    esp,0x2c
415546d1: 5e                               pop    esi
415546d2: 5f                               pop    edi
415546d3: 5b                               pop    ebx
415546d4: 5d                               pop    ebp
415546d5: c2 08 00                         ret    0x8
415546d8: e8 e3 dd d4 ff                   call   0x412a24c0
415546dd: e8 0d 46 ad 00                   call   0x42028cef
415546e2: 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415546f0: 55                               push   ebp
415546f1: 83 ec 0c                         sub    esp,0xc
415546f4: 83 c5 0c                         add    ebp,0xc
415546f7: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
415546fa: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
415546fd: 56                               push   esi
415546fe: 8b 45 d8                         mov    eax,DWORD PTR [ebp-0x28]
41554701: 50                               push   eax
41554702: 50                               push   eax
41554703: e8 98 cc fe ff                   call   0x415413a0
41554708: 83 c4 0c                         add    esp,0xc
4155470b: 89 f1                            mov    ecx,esi
4155470d: ff 75 d4                         push   DWORD PTR [ebp-0x2c]
41554710: ff 75 e0                         push   DWORD PTR [ebp-0x20]
41554713: e8 a8 df fd ff                   call   0x415326c0
41554718: c7 45 f0 01 00 00 00             mov    DWORD PTR [ebp-0x10],0x1
4155471f: 6a 00                            push   0x0
41554721: 6a 00                            push   0x0
41554723: e8 f0 59 ab 00                   call   0x4200a118
41554728: 0f 1f 84 00 00 00 00 00          nop    DWORD PTR [eax+eax*1+0x0]
41554730: 55                               push   ebp
41554731: 83 ec 0c                         sub    esp,0xc
41554734: 83 c5 0c                         add    ebp,0xc
41554737: e8 e9 5a ab 00                   call   0x4200a225
```

## growMovedValue · 0x4132a4a0 · x86

```asm
4132a4a0: 55                               push   ebp
4132a4a1: 89 e5                            mov    ebp,esp
4132a4a3: 53                               push   ebx
4132a4a4: 57                               push   edi
4132a4a5: 56                               push   esi
4132a4a6: 83 ec 2c                         sub    esp,0x2c
4132a4a9: 89 65 e4                         mov    DWORD PTR [ebp-0x1c],esp
4132a4ac: c7 45 f0 ff ff ff ff             mov    DWORD PTR [ebp-0x10],0xffffffff
4132a4b3: 8d 45 e8                         lea    eax,[ebp-0x18]
4132a4b6: c7 45 ec c0 b7 32 41             mov    DWORD PTR [ebp-0x14],0x4132b7c0
4132a4bd: 64 8b 15 00 00 00 00             mov    edx,DWORD PTR fs:0x0
4132a4c4: 89 55 e8                         mov    DWORD PTR [ebp-0x18],edx
4132a4c7: 64 a3 00 00 00 00                mov    fs:0x0,eax
4132a4cd: 8b 31                            mov    esi,DWORD PTR [ecx]
4132a4cf: 8b 59 04                         mov    ebx,DWORD PTR [ecx+0x4]
4132a4d2: 29 f3                            sub    ebx,esi
4132a4d4: c1 fb 04                         sar    ebx,0x4
4132a4d7: 43                               inc    ebx
4132a4d8: 89 4d e0                         mov    DWORD PTR [ebp-0x20],ecx
4132a4db: 8b 49 08                         mov    ecx,DWORD PTR [ecx+0x8]
4132a4de: 29 f1                            sub    ecx,esi
4132a4e0: c1 f9 04                         sar    ecx,0x4
4132a4e3: 89 c8                            mov    eax,ecx
4132a4e5: d1 e8                            shr    eax,1
4132a4e7: ba ff ff ff 0f                   mov    edx,0xfffffff
4132a4ec: 29 c2                            sub    edx,eax
4132a4ee: 01 c8                            add    eax,ecx
4132a4f0: 39 d8                            cmp    eax,ebx
4132a4f2: 89 5d cc                         mov    DWORD PTR [ebp-0x34],ebx
4132a4f5: 0f 46 c3                         cmovbe eax,ebx
4132a4f8: 39 d1                            cmp    ecx,edx
4132a4fa: b9 ff ff ff 0f                   mov    ecx,0xfffffff
4132a4ff: 0f 47 c1                         cmova  eax,ecx
4132a502: 3d 00 00 00 10                   cmp    eax,0x10000000
4132a507: 0f 83 33 02 00 00                jae    0x4132a740
4132a50d: 89 c1                            mov    ecx,eax
4132a50f: c1 e1 04                         shl    ecx,0x4
4132a512: 3d 00 01 00 00                   cmp    eax,0x100
4132a517: 89 4d d8                         mov    DWORD PTR [ebp-0x28],ecx
4132a51a: 89 75 d4                         mov    DWORD PTR [ebp-0x2c],esi
4132a51d: 72 25                            jb     0x4132a544
4132a51f: 3d fe ff ff 0f                   cmp    eax,0xffffffe
4132a524: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4132a527: 0f 83 13 02 00 00                jae    0x4132a740
4132a52d: 8d 41 23                         lea    eax,[ecx+0x23]
4132a530: 50                               push   eax
4132a531: e8 46 d6 a7 00                   call   0x41da7b7c
4132a536: 83 c4 04                         add    esp,0x4
4132a539: 8d 50 23                         lea    edx,[eax+0x23]
4132a53c: 83 e2 e0                         and    edx,0xffffffe0
4132a53f: 89 42 fc                         mov    DWORD PTR [edx-0x4],eax
4132a542: eb 0e                            jmp    0x4132a552
4132a544: 51                               push   ecx
4132a545: e8 32 d6 a7 00                   call   0x41da7b7c
4132a54a: 83 c4 04                         add    esp,0x4
4132a54d: 89 c2                            mov    edx,eax
4132a54f: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4132a552: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4132a555: 8b 7d 08                         mov    edi,DWORD PTR [ebp+0x8]
4132a558: 89 fe                            mov    esi,edi
4132a55a: 2b 75 d4                         sub    esi,DWORD PTR [ebp-0x2c]
4132a55d: c1 fe 04                         sar    esi,0x4
4132a560: c1 e6 04                         shl    esi,0x4
4132a563: 0f b6 08                         movzx  ecx,BYTE PTR [eax]
4132a566: 88 0c 32                         mov    BYTE PTR [edx+esi*1],cl
4132a569: f2 0f 10 40 08                   movsd  xmm0,QWORD PTR [eax+0x8]
4132a56e: 89 75 d0                         mov    DWORD PTR [ebp-0x30],esi
4132a571: f2 0f 11 44 32 08                movsd  QWORD PTR [edx+esi*1+0x8],xmm0
4132a577: c6 00 00                         mov    BYTE PTR [eax],0x0
4132a57a: c7 40 0c 00 00 00 00             mov    DWORD PTR [eax+0xc],0x0
4132a581: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4132a588: 8b 03                            mov    eax,DWORD PTR [ebx]
4132a58a: 8b 4b 04                         mov    ecx,DWORD PTR [ebx+0x4]
4132a58d: 39 f9                            cmp    ecx,edi
4132a58f: 89 d6                            mov    esi,edx
4132a591: 89 55 dc                         mov    DWORD PTR [ebp-0x24],edx
4132a594: 89 fa                            mov    edx,edi
4132a596: 0f 84 ac 00 00 00                je     0x4132a648
4132a59c: 39 d0                            cmp    eax,edx
4132a59e: 74 4a                            je     0x4132a5ea
4132a5a0: 31 c9                            xor    ecx,ecx
4132a5a2: 89 fb                            mov    ebx,edi
4132a5a4: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4132a5b0: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4132a5b4: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4132a5b7: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4132a5bd: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4132a5c3: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4132a5c7: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4132a5cf: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4132a5d7: 8d 14 08                         lea    edx,[eax+ecx*1]
4132a5da: 83 c2 10                         add    edx,0x10
4132a5dd: 83 c1 10                         add    ecx,0x10
4132a5e0: 39 da                            cmp    edx,ebx
4132a5e2: 75 cc                            jne    0x4132a5b0
4132a5e4: 8b 45 e0                         mov    eax,DWORD PTR [ebp-0x20]
4132a5e7: 8b 48 04                         mov    ecx,DWORD PTR [eax+0x4]
4132a5ea: 89 f8                            mov    eax,edi
4132a5ec: 39 f9                            cmp    ecx,edi
4132a5ee: 0f 84 a0 00 00 00                je     0x4132a694
4132a5f4: 8b 45 dc                         mov    eax,DWORD PTR [ebp-0x24]
4132a5f7: 8b 55 d0                         mov    edx,DWORD PTR [ebp-0x30]
4132a5fa: 01 d0                            add    eax,edx
4132a5fc: 83 c0 18                         add    eax,0x18
4132a5ff: 31 d2                            xor    edx,edx
4132a601: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4132a610: 0f b6 1c 17                      movzx  ebx,BYTE PTR [edi+edx*1]
4132a614: 88 5c 10 f8                      mov    BYTE PTR [eax+edx*1-0x8],bl
4132a618: 89 fe                            mov    esi,edi
4132a61a: f2 0f 10 44 17 08                movsd  xmm0,QWORD PTR [edi+edx*1+0x8]
4132a620: f2 0f 11 04 10                   movsd  QWORD PTR [eax+edx*1],xmm0
4132a625: c6 04 17 00                      mov    BYTE PTR [edi+edx*1],0x0
4132a629: c7 44 17 0c 00 00 00 00          mov    DWORD PTR [edi+edx*1+0xc],0x0
4132a631: c7 44 17 08 00 00 00 00          mov    DWORD PTR [edi+edx*1+0x8],0x0
4132a639: 8d 34 17                         lea    esi,[edi+edx*1]
4132a63c: 83 c6 10                         add    esi,0x10
4132a63f: 83 c2 10                         add    edx,0x10
4132a642: 39 ce                            cmp    esi,ecx
4132a644: 75 ca                            jne    0x4132a610
4132a646: eb 4c                            jmp    0x4132a694
4132a648: 39 d0                            cmp    eax,edx
4132a64a: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4132a64d: 74 50                            je     0x4132a69f
4132a64f: 31 c9                            xor    ecx,ecx
4132a651: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4132a654: 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4132a660: 0f b6 14 08                      movzx  edx,BYTE PTR [eax+ecx*1]
4132a664: 88 14 0e                         mov    BYTE PTR [esi+ecx*1],dl
4132a667: f2 0f 10 44 08 08                movsd  xmm0,QWORD PTR [eax+ecx*1+0x8]
4132a66d: f2 0f 11 44 0e 08                movsd  QWORD PTR [esi+ecx*1+0x8],xmm0
4132a673: c6 04 08 00                      mov    BYTE PTR [eax+ecx*1],0x0
4132a677: c7 44 08 0c 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0xc],0x0
4132a67f: c7 44 08 08 00 00 00 00          mov    DWORD PTR [eax+ecx*1+0x8],0x0
4132a687: 8d 14 08                         lea    edx,[eax+ecx*1]
4132a68a: 83 c2 10                         add    edx,0x10
4132a68d: 83 c1 10                         add    ecx,0x10
4132a690: 39 fa                            cmp    edx,edi
4132a692: 75 cc                            jne    0x4132a660
4132a694: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4132a697: 8b 3b                            mov    edi,DWORD PTR [ebx]
4132a699: 8b 55 d8                         mov    edx,DWORD PTR [ebp-0x28]
4132a69c: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4132a69f: 85 ff                            test   edi,edi
4132a6a1: 74 72                            je     0x4132a715
4132a6a3: 8b 43 04                         mov    eax,DWORD PTR [ebx+0x4]
4132a6a6: 89 f9                            mov    ecx,edi
4132a6a8: 89 45 c8                         mov    DWORD PTR [ebp-0x38],eax
4132a6ab: 39 c7                            cmp    edi,eax
4132a6ad: 74 38                            je     0x4132a6e7
4132a6af: c7 45 f0 00 00 00 00             mov    DWORD PTR [ebp-0x10],0x0
4132a6b6: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4132a6c0: 0f b6 01                         movzx  eax,BYTE PTR [ecx]
4132a6c3: 83 c1 08                         add    ecx,0x8
4132a6c6: 89 4d d4                         mov    DWORD PTR [ebp-0x2c],ecx
4132a6c9: 50                               push   eax
4132a6ca: e8 51 46 fe ff                   call   0x4130ed20
4132a6cf: 8b 4d d4                         mov    ecx,DWORD PTR [ebp-0x2c]
4132a6d2: 83 c1 08                         add    ecx,0x8
4132a6d5: 3b 4d c8                         cmp    ecx,DWORD PTR [ebp-0x38]
4132a6d8: 75 e6                            jne    0x4132a6c0
4132a6da: 8b 5d e0                         mov    ebx,DWORD PTR [ebp-0x20]
4132a6dd: 8b 13                            mov    edx,DWORD PTR [ebx]
4132a6df: 8b 7d d8                         mov    edi,DWORD PTR [ebp-0x28]
4132a6e2: 8b 75 dc                         mov    esi,DWORD PTR [ebp-0x24]
4132a6e5: eb 04                            jmp    0x4132a6eb
4132a6e7: 89 d7                            mov    edi,edx
4132a6e9: 89 ca                            mov    edx,ecx
4132a6eb: 8b 43 08                         mov    eax,DWORD PTR [ebx+0x8]
4132a6ee: 29 d0                            sub    eax,edx
4132a6f0: 3d 00 10 00 00                   cmp    eax,0x1000
4132a6f5: 72 12                            jb     0x4132a709
4132a6f7: 8b 4a fc                         mov    ecx,DWORD PTR [edx-0x4]
4132a6fa: 83 c2 fc                         add    edx,0xfffffffc
4132a6fd: 29 ca                            sub    edx,ecx
4132a6ff: 83 fa 20                         cmp    edx,0x20
4132a702: 73 41                            jae    0x4132a745
4132a704: 83 c0 23                         add    eax,0x23
4132a707: 89 ca                            mov    edx,ecx
4132a709: 50                               push   eax
4132a70a: 52                               push   edx
4132a70b: e8 d5 d4 a7 00                   call   0x41da7be5
4132a710: 83 c4 08                         add    esp,0x8
4132a713: 89 fa                            mov    edx,edi
4132a715: 8b 45 d0                         mov    eax,DWORD PTR [ebp-0x30]
4132a718: 01 f0                            add    eax,esi
4132a71a: 89 33                            mov    DWORD PTR [ebx],esi
4132a71c: 8b 4d cc                         mov    ecx,DWORD PTR [ebp-0x34]
4132a71f: c1 e1 04                         shl    ecx,0x4
4132a722: 01 f1                            add    ecx,esi
4132a724: 89 4b 04                         mov    DWORD PTR [ebx+0x4],ecx
4132a727: 01 f2                            add    edx,esi
4132a729: 89 53 08                         mov    DWORD PTR [ebx+0x8],edx
4132a72c: 8b 4d e8                         mov    ecx,DWORD PTR [ebp-0x18]
4132a72f: 64 89 0d 00 00 00 00             mov    DWORD PTR fs:0x0,ecx
4132a736: 83 c4 2c                         add    esp,0x2c
4132a739: 5e                               pop    esi
4132a73a: 5f                               pop    edi
4132a73b: 5b                               pop    ebx
4132a73c: 5d                               pop    ebp
4132a73d: c2 08 00                         ret    0x8
4132a740: e8 7b 7d f7 ff                   call   0x412a24c0
4132a745: e8 a5 e5 cf 00                   call   0x42028cef
4132a74a: 66 0f 1f 44 00 00                nop    WORD PTR [eax+eax*1+0x0]
4132a750: 55                               push   ebp
4132a751: 83 ec 08                         sub    esp,0x8
4132a754: 83 c5 0c                         add    ebp,0xc
4132a757: e8 c9 fa cd 00                   call   0x4200a225
```
