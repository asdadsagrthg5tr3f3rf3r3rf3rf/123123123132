# binary_json

Листинги Ghidra и инструкции x86 из nl.bin. Адреса инструкций рассчитаны от базы 0x412A0000.

## readBsonBinary · 0x415432e0

nl.bin · x86 0x415432e0–0x415435d6

```cpp
415432e0:	55                                              	push   ebp
415432e1:	89 e5                                           	mov    ebp,esp
415432e3:	53                                              	push   ebx
415432e4:	57                                              	push   edi
415432e5:	56                                              	push   esi
415432e6:	81 ec b0 00 00 00                               	sub    esp,0xb0
415432ec:	8b 5d 08                                        	mov    ebx,DWORD PTR [ebp+0x8]
415432ef:	89 65 e4                                        	mov    DWORD PTR [ebp-0x1c],esp
415432f2:	c7 45 f0 ff ff ff ff                            	mov    DWORD PTR [ebp-0x10],0xffffffff
415432f9:	8d 45 e8                                        	lea    eax,[ebp-0x18]
415432fc:	c7 45 ec 70 53 55 41                            	mov    DWORD PTR [ebp-0x14],0x41555370
41543303:	64 8b 15 00 00 00 00                            	mov    edx,DWORD PTR fs:0x0
4154330a:	89 55 e8                                        	mov    DWORD PTR [ebp-0x18],edx
4154330d:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
41543313:	85 db                                           	test   ebx,ebx
41543315:	89 4d e0                                        	mov    DWORD PTR [ebp-0x20],ecx
41543318:	0f 88 e5 00 00 00                               	js     0x41543403
4154331e:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
41543321:	8b 11                                           	mov    edx,DWORD PTR [ecx]
41543323:	3b 51 04                                        	cmp    edx,DWORD PTR [ecx+0x4]
41543326:	0f 84 dd 01 00 00                               	je     0x41543509
4154332c:	0f b6 02                                        	movzx  eax,BYTE PTR [edx]
4154332f:	42                                              	inc    edx
41543330:	89 11                                           	mov    DWORD PTR [ecx],edx
41543332:	8b 75 0c                                        	mov    esi,DWORD PTR [ebp+0xc]
41543335:	89 41 08                                        	mov    DWORD PTR [ecx+0x8],eax
41543338:	68 01 86 17 42                                  	push   0x42178601
4154333d:	6a 04                                           	push   0x4
4154333f:	89 cf                                           	mov    edi,ecx
41543341:	e8 ca df 00 00                                  	call   0x41551310
41543346:	84 c0                                           	test   al,al
41543348:	0f 84 c5 01 00 00                               	je     0x41543513
4154334e:	0f b6 47 08                                     	movzx  eax,BYTE PTR [edi+0x8]
41543352:	31 d2                                           	xor    edx,edx
41543354:	89 f9                                           	mov    ecx,edi
41543356:	89 46 10                                        	mov    DWORD PTR [esi+0x10],eax
41543359:	89 56 14                                        	mov    DWORD PTR [esi+0x14],edx
4154335c:	c6 46 18 01                                     	mov    BYTE PTR [esi+0x18],0x1
41543360:	85 db                                           	test   ebx,ebx
41543362:	0f 84 7e 00 00 00                               	je     0x415433e6
41543368:	f7 db                                           	neg    ebx
4154336a:	89 5d dc                                        	mov    DWORD PTR [ebp-0x24],ebx
4154336d:	bf 01 00 00 00                                  	mov    edi,0x1
41543372:	31 db                                           	xor    ebx,ebx
41543374:	eb 2d                                           	jmp    0x415433a3
41543376:	66 2e 0f 1f 84 00 00 00 00 00                   	nop    WORD PTR cs:[eax+eax*1+0x0]
41543380:	89 f1                                           	mov    ecx,esi
41543382:	8d 55 bc                                        	lea    edx,[ebp-0x44]
41543385:	52                                              	push   edx
41543386:	50                                              	push   eax
41543387:	e8 f4 dd d5 ff                                  	call   0x412a1180
4154338c:	8b 4d e0                                        	mov    ecx,DWORD PTR [ebp-0x20]
4154338f:	8b 45 08                                        	mov    eax,DWORD PTR [ebp+0x8]
41543392:	39 c7                                           	cmp    edi,eax
41543394:	0f 9d c3                                        	setge  bl
41543397:	8b 45 dc                                        	mov    eax,DWORD PTR [ebp-0x24]
4154339a:	01 f8                                           	add    eax,edi
4154339c:	40                                              	inc    eax
4154339d:	47                                              	inc    edi
4154339e:	83 f8 01                                        	cmp    eax,0x1
415433a1:	74 45                                           	je     0x415433e8
415433a3:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
415433a6:	8b 11                                           	mov    edx,DWORD PTR [ecx]
415433a8:	3b 51 04                                        	cmp    edx,DWORD PTR [ecx+0x4]
415433ab:	74 32                                           	je     0x415433df
415433ad:	0f b6 02                                        	movzx  eax,BYTE PTR [edx]
415433b0:	42                                              	inc    edx
415433b1:	89 11                                           	mov    DWORD PTR [ecx],edx
415433b3:	89 41 08                                        	mov    DWORD PTR [ecx+0x8],eax
415433b6:	68 16 71 17 42                                  	push   0x42177116
415433bb:	6a 04                                           	push   0x4
415433bd:	e8 4e df 00 00                                  	call   0x41551310
415433c2:	8b 4d e0                                        	mov    ecx,DWORD PTR [ebp-0x20]
415433c5:	84 c0                                           	test   al,al
415433c7:	74 1f                                           	je     0x415433e8
415433c9:	0f b6 51 08                                     	movzx  edx,BYTE PTR [ecx+0x8]
415433cd:	88 55 bc                                        	mov    BYTE PTR [ebp-0x44],dl
415433d0:	8b 46 04                                        	mov    eax,DWORD PTR [esi+0x4]
415433d3:	3b 46 08                                        	cmp    eax,DWORD PTR [esi+0x8]
415433d6:	74 a8                                           	je     0x41543380
415433d8:	88 10                                           	mov    BYTE PTR [eax],dl
415433da:	ff 46 04                                        	inc    DWORD PTR [esi+0x4]
415433dd:	eb b0                                           	jmp    0x4154338f
415433df:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415433e4:	eb cd                                           	jmp    0x415433b3
415433e6:	b3 01                                           	mov    bl,0x1
415433e8:	8b 45 e8                                        	mov    eax,DWORD PTR [ebp-0x18]
415433eb:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
415433f1:	80 e3 01                                        	and    bl,0x1
415433f4:	89 d8                                           	mov    eax,ebx
415433f6:	81 c4 b0 00 00 00                               	add    esp,0xb0
415433fc:	5e                                              	pop    esi
415433fd:	5f                                              	pop    edi
415433fe:	5b                                              	pop    ebx
415433ff:	5d                                              	pop    ebp
41543400:	c2 08 00                                        	ret    0x8
41543403:	8d 85 44 ff ff ff                               	lea    eax,[ebp-0xbc]
41543409:	50                                              	push   eax
4154340a:	89 ce                                           	mov    esi,ecx
4154340c:	e8 9f e2 00 00                                  	call   0x415516b0
41543411:	8b 46 14                                        	mov    eax,DWORD PTR [esi+0x14]
41543414:	89 45 dc                                        	mov    DWORD PTR [ebp-0x24],eax
41543417:	c7 45 f0 00 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x0
4154341e:	8d 8d 74 ff ff ff                               	lea    ecx,[ebp-0x8c]
41543424:	68 16 71 17 42                                  	push   0x42177116
41543429:	e8 c2 8b dd ff                                  	call   0x4131bff0
4154342e:	c7 45 f0 01 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x1
41543435:	8d 45 a4                                        	lea    eax,[ebp-0x5c]
41543438:	ff 75 08                                        	push   DWORD PTR [ebp+0x8]
4154343b:	50                                              	push   eax
4154343c:	e8 2f 4b d6 ff                                  	call   0x412a7f70
41543441:	83 c4 08                                        	add    esp,0x8
41543444:	c7 45 f0 02 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x2
4154344b:	8d 45 8c                                        	lea    eax,[ebp-0x74]
4154344e:	8d 4d a4                                        	lea    ecx,[ebp-0x5c]
41543451:	51                                              	push   ecx
41543452:	68 fd ba 17 42                                  	push   0x4217bafd
41543457:	50                                              	push   eax
41543458:	e8 13 01 ef ff                                  	call   0x41433570
4154345d:	83 c4 0c                                        	add    esp,0xc
41543460:	c7 45 f0 03 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x3
41543467:	8d 95 5c ff ff ff                               	lea    edx,[ebp-0xa4]
4154346d:	8b 4d e0                                        	mov    ecx,DWORD PTR [ebp-0x20]
41543470:	8d 85 74 ff ff ff                               	lea    eax,[ebp-0x8c]
41543476:	50                                              	push   eax
41543477:	8d 45 8c                                        	lea    eax,[ebp-0x74]
4154347a:	50                                              	push   eax
4154347b:	6a 04                                           	push   0x4
4154347d:	52                                              	push   edx
4154347e:	e8 1d 53 00 00                                  	call   0x415487a0
41543483:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
41543486:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
41543489:	c7 45 f0 04 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x4
41543490:	8d 55 bc                                        	lea    edx,[ebp-0x44]
41543493:	6a 00                                           	push   0x0
41543495:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
4154349b:	51                                              	push   ecx
4154349c:	50                                              	push   eax
4154349d:	6a 70                                           	push   0x70
4154349f:	52                                              	push   edx
415434a0:	e8 fb 0a 01 00                                  	call   0x41553fa0
415434a5:	83 c4 14                                        	add    esp,0x14
415434a8:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
415434ab:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
415434ae:	c7 45 f0 05 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x5
415434b5:	8b 4d dc                                        	mov    ecx,DWORD PTR [ebp-0x24]
415434b8:	8d 55 bc                                        	lea    edx,[ebp-0x44]
415434bb:	52                                              	push   edx
415434bc:	8d 95 44 ff ff ff                               	lea    edx,[ebp-0xbc]
415434c2:	52                                              	push   edx
415434c3:	50                                              	push   eax
415434c4:	e8 c7 5d 00 00                                  	call   0x41549290
415434c9:	89 c3                                           	mov    ebx,eax
415434cb:	8d 4d bc                                        	lea    ecx,[ebp-0x44]
415434ce:	e8 3d 5b dc ff                                  	call   0x41309010
415434d3:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
415434d9:	e8 12 b1 d8 ff                                  	call   0x412ce5f0
415434de:	8d 4d 8c                                        	lea    ecx,[ebp-0x74]
415434e1:	e8 0a b1 d8 ff                                  	call   0x412ce5f0
415434e6:	8d 4d a4                                        	lea    ecx,[ebp-0x5c]
415434e9:	e8 02 b1 d8 ff                                  	call   0x412ce5f0
415434ee:	8d 8d 74 ff ff ff                               	lea    ecx,[ebp-0x8c]
415434f4:	e8 f7 b0 d8 ff                                  	call   0x412ce5f0
415434f9:	8d 8d 44 ff ff ff                               	lea    ecx,[ebp-0xbc]
415434ff:	e8 ec b0 d8 ff                                  	call   0x412ce5f0
41543504:	e9 df fe ff ff                                  	jmp    0x415433e8
41543509:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
4154350e:	e9 1f fe ff ff                                  	jmp    0x41543332
41543513:	31 c0                                           	xor    eax,eax
41543515:	e9 38 fe ff ff                                  	jmp    0x41543352
4154351a:	66 0f 1f 44 00 00                               	nop    WORD PTR [eax+eax*1+0x0]
41543520:	55                                              	push   ebp
41543521:	83 ec 14                                        	sub    esp,0x14
41543524:	83 c5 0c                                        	add    ebp,0xc
41543527:	8d 4d bc                                        	lea    ecx,[ebp-0x44]
4154352a:	e8 e1 5a dc ff                                  	call   0x41309010
4154352f:	83 c4 14                                        	add    esp,0x14
41543532:	5d                                              	pop    ebp
41543533:	c3                                              	ret
41543534:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41543540:	55                                              	push   ebp
41543541:	83 ec 14                                        	sub    esp,0x14
41543544:	83 c5 0c                                        	add    ebp,0xc
41543547:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
4154354d:	e8 9e b0 d8 ff                                  	call   0x412ce5f0
41543552:	83 c4 14                                        	add    esp,0x14
41543555:	5d                                              	pop    ebp
41543556:	c3                                              	ret
41543557:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
41543560:	55                                              	push   ebp
41543561:	83 ec 14                                        	sub    esp,0x14
41543564:	83 c5 0c                                        	add    ebp,0xc
41543567:	8d 4d 8c                                        	lea    ecx,[ebp-0x74]
4154356a:	e8 81 b0 d8 ff                                  	call   0x412ce5f0
4154356f:	83 c4 14                                        	add    esp,0x14
41543572:	5d                                              	pop    ebp
41543573:	c3                                              	ret
41543574:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41543580:	55                                              	push   ebp
41543581:	83 ec 14                                        	sub    esp,0x14
41543584:	83 c5 0c                                        	add    ebp,0xc
41543587:	8d 4d a4                                        	lea    ecx,[ebp-0x5c]
4154358a:	e8 61 b0 d8 ff                                  	call   0x412ce5f0
4154358f:	83 c4 14                                        	add    esp,0x14
41543592:	5d                                              	pop    ebp
41543593:	c3                                              	ret
41543594:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415435a0:	55                                              	push   ebp
415435a1:	83 ec 14                                        	sub    esp,0x14
415435a4:	83 c5 0c                                        	add    ebp,0xc
415435a7:	8d 8d 74 ff ff ff                               	lea    ecx,[ebp-0x8c]
415435ad:	e8 3e b0 d8 ff                                  	call   0x412ce5f0
415435b2:	83 c4 14                                        	add    esp,0x14
415435b5:	5d                                              	pop    ebp
415435b6:	c3                                              	ret
415435b7:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
415435c0:	55                                              	push   ebp
415435c1:	83 ec 14                                        	sub    esp,0x14
415435c4:	83 c5 0c                                        	add    ebp,0xc
415435c7:	8d 8d 44 ff ff ff                               	lea    ecx,[ebp-0xbc]
415435cd:	e8 1e b0 d8 ff                                  	call   0x412ce5f0
415435d2:	83 c4 14                                        	add    esp,0x14
415435d5:	5d                                              	pop    ebp
415435d6:	c3                                              	ret
```

## readPackedString · 0x41546e50

Ghidra L7979–8220

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_41546e50(undefined4 *param_1,undefined4 *param_2)

{
  byte *pbVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_EBX;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  int *unaff_FS_OFFSET;
  uint local_cc [8];
  int local_ac [5];
  uint local_98;
  int local_94 [5];
  uint local_80;
  undefined **local_7c;
  undefined1 local_78 [12];
  undefined **local_6c;
  undefined1 local_68 [12];
  uint local_5c [4];
  undefined4 local_4c;
  uint local_48;
  int local_44;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  uint local_30;
  int local_2c;
  uint local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  int local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)local_cc;
  local_14 = 0xffffffff;
  local_18 = &LAB_415552e0;
  local_1c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_1c;
  cVar2 = FUN_41551310(2,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
  if (cVar2 != '\0') {
    local_28 = param_1[2];
    local_24 = param_1;
    if (local_28 - 0xa0 < 0x20) {
      local_28 = local_28 & 0x1f;
      if (local_28 == 0) {
        uVar5 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
      }
      else {
        local_2c = -local_28;
        uVar6 = 1;
        uVar5 = 0;
        do {
          local_24[3] = local_24[3] + 1;
          pbVar1 = (byte *)*local_24;
          if (pbVar1 == (byte *)local_24[1]) {
            uVar4 = 0xffffffff;
          }
          else {
            uVar4 = (uint)*pbVar1;
            *local_24 = pbVar1 + 1;
          }
          local_24[2] = uVar4;
          cVar2 = FUN_41551310(2,s_not_enough_space_left_on_Lua_sta_42178f37 + 0x29);
          if (cVar2 == '\0') break;
          cVar2 = *(char *)(local_24 + 2);
          uVar4 = param_2[4];
          if (uVar4 < (uint)param_2[5]) {
            uVar5 = uVar4 + 1;
            param_2[4] = uVar5;
            puVar7 = param_2;
            if (0xf < (uint)param_2[5]) {
              puVar7 = (undefined4 *)*param_2;
            }
            *(char *)((int)puVar7 + uVar4) = cVar2;
            *(undefined1 *)((int)puVar7 + uVar4 + 1) = 0;
          }
          else {
            FUN_41312570(1,local_cc[0] & 0xff,(int)cVar2);
          }
          uVar5 = CONCAT31((int3)(uVar5 >> 8),local_28 <= uVar6);
          iVar3 = local_2c + uVar6;
          uVar6 = uVar6 + 1;
        } while (iVar3 != 0);
      }
      goto LAB_41546f71;
    }
    if (local_28 == 0xd9) {
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar5 = 0xffffffff;
      }
      else {
        uVar5 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar5;
      cVar2 = FUN_41551310(2,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar2 != '\0') {
        uVar5 = FUN_4154dc90(2,*(undefined1 *)(param_1 + 2),param_2);
LAB_415470bd:
        *unaff_FS_OFFSET = local_1c;
        return uVar5;
      }
    }
    else if (local_28 == 0xda) {
      param_1[3] = param_1[3] + 1;
      pbVar1 = (byte *)*param_1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar5 = 0xffffffff;
      }
      else {
        uVar5 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar5;
      cVar2 = FUN_41551310(2,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      uVar5 = 0;
      if (cVar2 == '\0') goto LAB_41546f71;
      uVar6 = param_1[2];
      if (*(char *)(param_1 + 4) == '\0') {
        uVar6 = 0;
        uVar5 = param_1[2];
      }
      pbVar1 = (byte *)*param_1;
      param_1[3] = param_1[3] + 1;
      if (pbVar1 == (byte *)param_1[1]) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = (uint)*pbVar1;
        *param_1 = pbVar1 + 1;
      }
      param_1[2] = uVar4;
      cVar2 = FUN_41551310(2,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar2 != '\0') {
        uVar4 = param_1[2];
        if (*(char *)(param_1 + 4) != '\0') {
          uVar5 = uVar4;
          uVar4 = uVar6;
        }
        uVar5 = FUN_4154f200(2,uVar5 & 0xff | (uVar4 & 0xff) << 8,param_2);
        goto LAB_415470bd;
      }
    }
    else if (local_28 == 0xdb) {
      local_cc[0] = 0;
      cVar2 = FUN_41543190(2,local_cc);
      if (cVar2 != '\0') {
        uVar5 = FUN_41551130(2,local_cc[0],param_2);
        goto LAB_41546f71;
      }
    }
    else {
      FUN_415516b0(local_ac);
      local_28 = param_1[5];
      local_34 = 6;
      local_30 = 0xf;
      local_44 = _DAT_4209e5a0;
      uStack_3c = uRam4209e5a8;
      uStack_38 = uRam4209e5ac;
      _uStack_40 = CONCAT22((short)((uint)uRam4209e5a4 >> 0x10),0x676e);
      local_14 = 0;
      FUN_41433570(local_94,s_expected_length_specification__0_42177439,local_ac);
      local_14 = 1;
      FUN_415487a0(local_5c,2,local_94,&local_44);
      local_14 = 2;
      FUN_41553fa0(&local_7c,0x71,local_24[3],local_5c,0);
      *(undefined1 *)(local_28 + 0x14) = 1;
      if (*(char *)(local_28 + 0x15) != '\0') {
        FUN_41548560(&local_7c);
        local_14 = 3;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(local_cc,&DAT_421d086c);
      }
      local_7c = &PTR_LAB_42063a60;
      local_6c = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_68);
      local_7c = &PTR_LAB_4205a0e4;
      ___std_exception_destroy(local_78);
      if (0xf < local_48) {
        uVar5 = local_48 + 1;
        uVar6 = local_5c[0];
        if (0xfff < uVar5) {
          uVar6 = *(uint *)(local_5c[0] - 4);
          if (0x1f < (local_5c[0] - 4) - uVar6) goto LAB_415472e0;
          uVar5 = local_48 + 0x24;
        }
        FUN_41da7be5(uVar6,uVar5);
      }
      local_4c = 0;
      local_48 = 0xf;
      local_5c[0] = local_5c[0] & 0xffffff00;
      if (0xf < local_80) {
        uVar5 = local_80 + 1;
        iVar3 = local_94[0];
        if (0xfff < uVar5) {
          iVar3 = *(int *)(local_94[0] + -4);
          if (0x1f < (uint)((local_94[0] + -4) - iVar3)) goto LAB_415472e0;
          uVar5 = local_80 + 0x24;
        }
        FUN_41da7be5(iVar3,uVar5);
      }
      if (0xf < local_30) {
        uVar5 = local_30 + 1;
        iVar3 = local_44;
        if (0xfff < uVar5) {
          iVar3 = *(int *)(local_44 + -4);
          if (0x1f < (uint)((local_44 + -4) - iVar3)) goto LAB_415472e0;
          uVar5 = local_30 + 0x24;
        }
        FUN_41da7be5(iVar3,uVar5);
      }
      if (0xf < local_98) {
        uVar5 = local_98 + 1;
        iVar3 = local_ac[0];
        if (0xfff < uVar5) {
          iVar3 = *(int *)(local_ac[0] + -4);
          if (0x1f < (uint)((local_ac[0] + -4) - iVar3)) {
LAB_415472e0:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar5 = local_98 + 0x24;
        }
        FUN_41da7be5(iVar3,uVar5);
      }
    }
  }
  uVar5 = 0;
LAB_41546f71:
  *unaff_FS_OFFSET = local_1c;
  return uVar5 & 0xffffff01;
}
```

## dispatchBsonRecord · 0x415476f0

Ghidra L16377–16737

```cpp
int __thiscall FUN_415476f0(undefined4 *param_1,uint param_2,undefined4 param_3)

{
  int *piVar1;
  byte *pbVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 *puVar8;
  size_t sVar9;
  undefined4 ******ppppppuVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  undefined4 *******pppppppuVar14;
  int *unaff_FS_OFFSET;
  bool bVar15;
  undefined1 auStack_c0 [8];
  undefined4 *local_b8;
  uint local_b4;
  int local_b0;
  int iStack_ac;
  int iStack_a8;
  undefined4 uStack_a4;
  undefined4 local_a0;
  uint local_9c;
  undefined1 local_98;
  char local_84 [4];
  undefined4 ******local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  size_t local_70;
  uint local_6c;
  undefined8 local_60;
  undefined **local_50;
  undefined1 local_4c [12];
  int local_40 [5];
  uint local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = auStack_c0;
  local_18 = 0xffffffff;
  local_1c = &LAB_415552f0;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_b8 = param_1;
  switch(param_2) {
  case 1:
    iStack_ac = 0;
    local_b0 = 0;
    uVar6 = 0;
    uVar13 = 7;
    uVar11 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    do {
      param_1[3] = param_1[3] + 1;
      pbVar2 = (byte *)*param_1;
      if (pbVar2 == (byte *)param_1[1]) {
        uVar7 = 0xffffffff;
      }
      else {
        uVar7 = (uint)*pbVar2;
        *param_1 = pbVar2 + 1;
      }
      param_1[2] = uVar7;
      local_b8 = (undefined4 *)uVar13;
      local_b4 = uVar6;
      cVar3 = FUN_41551310(4,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar3 == '\0') {
        iVar5 = 0;
        iVar12 = 0;
        if ((local_b4 & 1) == 0) goto LAB_41547ced;
        break;
      }
      puVar8 = (undefined4 *)uVar11;
      if (*(char *)(param_1 + 4) == '\0') {
        puVar8 = local_b8;
      }
      *(undefined1 *)((int)&local_b0 + (int)puVar8) = *(undefined1 *)(param_1 + 2);
      bVar15 = 6 < uVar11;
      uVar11 = uVar11 + 1;
      uVar6 = CONCAT31((int3)((uint)puVar8 >> 8),bVar15);
      uVar13 = (int)local_b8 - 1;
      iVar5 = local_b0;
      iVar12 = iStack_ac;
    } while (uVar11 != 8);
    local_b0 = 0;
    iStack_ac = 0;
    iStack_a8 = 0;
    uStack_a4 = 0;
    local_a0 = 0;
    local_9c = 0xf;
    local_60 = CONCAT44(iVar12,iVar5);
    local_18 = 0;
    FUN_41554ee0(&local_60);
    break;
  case 2:
    local_60 = (ulonglong)local_60._4_4_ << 0x20;
    local_b0 = 0;
    iStack_ac = 0;
    iStack_a8 = 0;
    uStack_a4 = 0;
    local_a0 = 0;
    local_9c = 0xf;
    local_18 = 1;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    cVar3 = FUN_41544190(4,&local_60);
    if (cVar3 == '\0') {
LAB_41547ae8:
      iVar5 = 0;
    }
    else {
      cVar3 = FUN_41548100((undefined **)local_60,&local_b0);
      if (cVar3 == '\0') goto LAB_41547ae8;
      FUN_4154b9b0(&local_b0);
      iVar5 = 1;
    }
    if (local_9c < 0x10) goto LAB_41547cef;
    uVar11 = local_9c + 1;
    iVar12 = local_b0;
    if (0xfff < uVar11) {
      iVar12 = *(int *)(local_b0 + -4);
      if (0x1f < (uint)((local_b0 + -4) - iVar12)) {
LAB_41547d33:
                    /* WARNING: Subroutine does not return */
        FUN_42028cef();
      }
      uVar11 = local_9c + 0x24;
    }
    goto LAB_41547b4f;
  case 3:
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    uVar4 = FUN_41550010();
    *unaff_FS_OFFSET = local_20;
    return uVar4;
  case 4:
    local_60 = (ulonglong)local_60._4_4_ << 0x20;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    FUN_41544190(4,&local_60);
    iVar5 = param_1[5];
    local_80 = (undefined4 ******)CONCAT31(local_80._1_3_,2);
    local_b0 = FUN_415467e0(&local_80);
    piVar1 = *(int **)(iVar5 + 8);
    if (piVar1 == *(int **)(iVar5 + 0xc)) {
      FUN_412f0f50(piVar1,&local_b0);
    }
    else {
      *piVar1 = local_b0;
      *(int *)(iVar5 + 8) = *(int *)(iVar5 + 8) + 4;
    }
    puVar8 = local_b8;
    iVar5 = FUN_41554800(1);
    if ((char)iVar5 != '\0') {
      *(int *)(puVar8[5] + 8) = *(int *)(puVar8[5] + 8) + -4;
    }
    goto LAB_41547cef;
  case 5:
    local_60 = (ulonglong)local_60._4_4_ << 0x20;
    local_b0 = 0;
    iStack_ac = 0;
    iStack_a8 = 0;
    local_9c = 0;
    local_a0 = 0;
    local_98 = 0;
    local_18 = 2;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    cVar3 = FUN_41544190(4,&local_60);
    if (cVar3 == '\0') {
LAB_41547b1f:
      iVar5 = 0;
    }
    else {
      cVar3 = FUN_415432e0((undefined **)local_60,&local_b0);
      if (cVar3 == '\0') goto LAB_41547b1f;
      FUN_41550080(&local_b0);
      iVar5 = 1;
    }
    if (local_b0 == 0) goto LAB_41547cef;
    uVar11 = iStack_a8 - local_b0;
    iVar12 = local_b0;
    if (0xfff < uVar11) {
      if (0x1f < (uint)((local_b0 + -4) - *(int *)(local_b0 + -4))) goto LAB_41547d33;
      uVar11 = uVar11 + 0x23;
      iVar12 = *(int *)(local_b0 + -4);
    }
LAB_41547b4f:
    FUN_41da7be5(iVar12,uVar11);
    goto LAB_41547cef;
  default:
    local_84[2] = 0;
    local_84[0] = '\0';
    local_84[1] = '\0';
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    FUN_412aa3b0(local_84,3,s___2hhX_4217a6d2,param_2 & 0xff);
    local_80 = (undefined4 *******)0x0;
    uStack_7c = 0;
    uStack_78 = 0;
    uStack_74 = 0;
    local_6c = 0;
    local_70 = 0;
    sVar9 = _strlen(local_84);
    if ((int)sVar9 < 0) {
                    /* WARNING: Subroutine does not return */
      FUN_412cbf50();
    }
    if (sVar9 < 0x10) {
      local_6c = 0xf;
      local_70 = sVar9;
      FUN_4200c9a0(&local_80,local_84,sVar9);
      pppppppuVar14 = &local_80;
    }
    else {
      local_b4 = 0x16;
      if (0x16 < (sVar9 | 0xf)) {
        local_b4 = sVar9 | 0xf;
      }
      if (local_b4 < 0xfff) {
        pppppppuVar14 = (undefined4 *******)__2_YAPAXI_Z(local_b4 + 1);
      }
      else {
        ppppppuVar10 = (undefined4 ******)__2_YAPAXI_Z(local_b4 + 0x24);
        pppppppuVar14 = (undefined4 *******)((int)ppppppuVar10 + 0x23U & 0xffffffe0);
        pppppppuVar14[-1] = ppppppuVar10;
      }
      local_6c = local_b4;
      local_80 = pppppppuVar14;
      local_70 = sVar9;
      FUN_4200c9a0(pppppppuVar14,local_84,sVar9);
    }
    *(undefined1 *)((int)pppppppuVar14 + sVar9) = 0;
    local_b8 = (undefined4 *)local_b8[5];
    local_18 = 3;
    FUN_41433570(local_40,s_Unsupported_BSON_record_type_0x_42177264,&local_80);
    local_18 = 4;
    FUN_41553fa0(&local_60,0x72,param_3,local_40,0);
    *(undefined1 *)(local_b8 + 5) = 1;
    if (*(char *)((int)local_b8 + 0x15) != '\0') {
      FUN_41548560(&local_60);
      local_18 = 5;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_b0,&DAT_421d086c);
    }
    local_60._0_4_ = &PTR_LAB_42063a60;
    local_50 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_4c);
    local_60 = CONCAT44(local_60._4_4_,&PTR_LAB_4205a0e4);
    ___std_exception_destroy((int)&local_60 + 4);
    if (0xf < local_2c) {
      uVar11 = local_2c + 1;
      iVar5 = local_40[0];
      if (0xfff < uVar11) {
        iVar5 = *(int *)(local_40[0] + -4);
        if (0x1f < (uint)((local_40[0] + -4) - iVar5)) goto LAB_41547d33;
        uVar11 = local_2c + 0x24;
      }
      FUN_41da7be5(iVar5,uVar11);
    }
    if (0xf < local_6c) {
      uVar11 = local_6c + 1;
      pppppppuVar14 = (undefined4 *******)local_80;
      if (0xfff < uVar11) {
        pppppppuVar14 = (undefined4 *******)local_80[-1];
        if (0x1f < (uint)((int)local_80 + (-4 - (int)pppppppuVar14))) goto LAB_41547d33;
        uVar11 = local_6c + 0x24;
      }
      FUN_41da7be5(pppppppuVar14,uVar11);
    }
LAB_41547ced:
    iVar5 = 0;
    goto LAB_41547cef;
  case 8:
    pbVar2 = (byte *)*param_1;
    param_1[3] = param_1[3] + 1;
    if (pbVar2 == (byte *)param_1[1]) {
      uVar11 = 0xffffffff;
    }
    else {
      uVar11 = (uint)*pbVar2;
      *param_1 = pbVar2 + 1;
    }
    param_1[2] = uVar11;
    local_b0 = CONCAT31(local_b0._1_3_,uVar11 != 0);
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    FUN_41546ce0(&local_b0);
    break;
  case 10:
    local_b0 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    FUN_4154a4a0(&local_b0);
    break;
  case 0x10:
    local_60 = (ulonglong)local_60._4_4_ << 0x20;
    iVar5 = FUN_41544190(4,&local_60);
    if ((char)iVar5 != '\0') {
      local_b0 = (int)(undefined **)local_60;
      iStack_ac = (int)(undefined **)local_60 >> 0x1f;
      FUN_41553b30(&local_b0);
    }
    goto LAB_41547cef;
  case 0x12:
    iStack_ac = 0;
    local_b0 = 0;
    uVar6 = 0;
    uVar13 = 7;
    uVar11 = 0;
    local_28 = &stack0xfffffffc;
    local_24 = auStack_c0;
    do {
      param_1[3] = param_1[3] + 1;
      pbVar2 = (byte *)*param_1;
      if (pbVar2 == (byte *)param_1[1]) {
        uVar7 = 0xffffffff;
      }
      else {
        uVar7 = (uint)*pbVar2;
        *param_1 = pbVar2 + 1;
      }
      param_1[2] = uVar7;
      local_b8 = (undefined4 *)uVar13;
      local_b4 = uVar6;
      cVar3 = FUN_41551310(4,s_not_enough_space_left_on_Lua_sta_421785ce + 0x33);
      if (cVar3 == '\0') {
        local_b0 = 0;
        iStack_ac = 0;
        iVar5 = local_b0;
        if ((local_b4 & 1) == 0) goto LAB_41547cef;
        break;
      }
      puVar8 = (undefined4 *)uVar11;
      if (*(char *)(param_1 + 4) == '\0') {
        puVar8 = local_b8;
      }
      *(undefined1 *)((int)&local_b0 + (int)puVar8) = *(undefined1 *)(param_1 + 2);
      bVar15 = 6 < uVar11;
      uVar11 = uVar11 + 1;
      uVar6 = CONCAT31((int3)((uint)puVar8 >> 8),bVar15);
      uVar13 = (int)local_b8 - 1;
    } while (uVar11 != 8);
    FUN_41553b30(&local_b0);
  }
  iVar5 = 1;
LAB_41547cef:
  *unaff_FS_OFFSET = local_20;
  return iVar5;
}
```

## readBsonString · 0x41548100

nl.bin · x86 0x41548100–0x415483f6

```cpp
41548100:	55                                              	push   ebp
41548101:	89 e5                                           	mov    ebp,esp
41548103:	53                                              	push   ebx
41548104:	57                                              	push   edi
41548105:	56                                              	push   esi
41548106:	81 ec b0 00 00 00                               	sub    esp,0xb0
4154810c:	89 ce                                           	mov    esi,ecx
4154810e:	8b 55 08                                        	mov    edx,DWORD PTR [ebp+0x8]
41548111:	89 65 e4                                        	mov    DWORD PTR [ebp-0x1c],esp
41548114:	c7 45 f0 ff ff ff ff                            	mov    DWORD PTR [ebp-0x10],0xffffffff
4154811b:	8d 45 e8                                        	lea    eax,[ebp-0x18]
4154811e:	c7 45 ec 90 52 55 41                            	mov    DWORD PTR [ebp-0x14],0x41555290
41548125:	64 8b 0d 00 00 00 00                            	mov    ecx,DWORD PTR fs:0x0
4154812c:	89 4d e8                                        	mov    DWORD PTR [ebp-0x18],ecx
4154812f:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
41548135:	85 d2                                           	test   edx,edx
41548137:	89 75 e0                                        	mov    DWORD PTR [ebp-0x20],esi
4154813a:	0f 8e e7 00 00 00                               	jle    0x41548227
41548140:	4a                                              	dec    edx
41548141:	89 55 dc                                        	mov    DWORD PTR [ebp-0x24],edx
41548144:	0f 84 a4 00 00 00                               	je     0x415481ee
4154814a:	bb 01 00 00 00                                  	mov    ebx,0x1
4154814f:	31 ff                                           	xor    edi,edi
41548151:	eb 3c                                           	jmp    0x4154818f
41548153:	66 66 66 66 2e 0f 1f 84 00 00 00 00 00          	data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41548160:	83 ec 0c                                        	sub    esp,0xc
41548163:	0f b6 95 44 ff ff ff                            	movzx  edx,BYTE PTR [ebp-0xbc]
4154816a:	88 54 24 04                                     	mov    BYTE PTR [esp+0x4],dl
4154816e:	0f be c0                                        	movsx  eax,al
41548171:	89 44 24 08                                     	mov    DWORD PTR [esp+0x8],eax
41548175:	c7 04 24 01 00 00 00                            	mov    DWORD PTR [esp],0x1
4154817c:	e8 ef a3 dc ff                                  	call   0x41312570
41548181:	3b 5d dc                                        	cmp    ebx,DWORD PTR [ebp-0x24]
41548184:	0f 9d c0                                        	setge  al
41548187:	89 c7                                           	mov    edi,eax
41548189:	43                                              	inc    ebx
4154818a:	39 5d 08                                        	cmp    DWORD PTR [ebp+0x8],ebx
4154818d:	74 59                                           	je     0x415481e8
4154818f:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
41548192:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
41548194:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41548197:	74 48                                           	je     0x415481e1
41548199:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
4154819c:	41                                              	inc    ecx
4154819d:	89 0e                                           	mov    DWORD PTR [esi],ecx
4154819f:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415481a2:	89 f1                                           	mov    ecx,esi
415481a4:	68 60 8f 17 42                                  	push   0x42178f60
415481a9:	6a 04                                           	push   0x4
415481ab:	e8 60 91 00 00                                  	call   0x41551310
415481b0:	84 c0                                           	test   al,al
415481b2:	74 34                                           	je     0x415481e8
415481b4:	0f b6 46 08                                     	movzx  eax,BYTE PTR [esi+0x8]
415481b8:	8b 4d 0c                                        	mov    ecx,DWORD PTR [ebp+0xc]
415481bb:	8b 79 10                                        	mov    edi,DWORD PTR [ecx+0x10]
415481be:	8b 51 14                                        	mov    edx,DWORD PTR [ecx+0x14]
415481c1:	39 d7                                           	cmp    edi,edx
415481c3:	73 9b                                           	jae    0x41548160
415481c5:	8d 77 01                                        	lea    esi,[edi+0x1]
415481c8:	89 71 10                                        	mov    DWORD PTR [ecx+0x10],esi
415481cb:	89 ce                                           	mov    esi,ecx
415481cd:	83 fa 10                                        	cmp    edx,0x10
415481d0:	72 02                                           	jb     0x415481d4
415481d2:	8b 31                                           	mov    esi,DWORD PTR [ecx]
415481d4:	88 04 3e                                        	mov    BYTE PTR [esi+edi*1],al
415481d7:	c6 44 3e 01 00                                  	mov    BYTE PTR [esi+edi*1+0x1],0x0
415481dc:	8b 75 e0                                        	mov    esi,DWORD PTR [ebp-0x20]
415481df:	eb a0                                           	jmp    0x41548181
415481e1:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415481e6:	eb b7                                           	jmp    0x4154819f
415481e8:	89 f8                                           	mov    eax,edi
415481ea:	a8 01                                           	test   al,0x1
415481ec:	74 1f                                           	je     0x4154820d
415481ee:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
415481f1:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
415481f3:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415481f6:	0f 84 31 01 00 00                               	je     0x4154832d
415481fc:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415481ff:	41                                              	inc    ecx
41548200:	89 0e                                           	mov    DWORD PTR [esi],ecx
41548202:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
41548205:	83 f8 ff                                        	cmp    eax,0xffffffff
41548208:	0f 95 c3                                        	setne  bl
4154820b:	eb 02                                           	jmp    0x4154820f
4154820d:	31 db                                           	xor    ebx,ebx
4154820f:	8b 45 e8                                        	mov    eax,DWORD PTR [ebp-0x18]
41548212:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
41548218:	89 d8                                           	mov    eax,ebx
4154821a:	81 c4 b0 00 00 00                               	add    esp,0xb0
41548220:	5e                                              	pop    esi
41548221:	5f                                              	pop    edi
41548222:	5b                                              	pop    ebx
41548223:	5d                                              	pop    ebp
41548224:	c2 08 00                                        	ret    0x8
41548227:	8d 85 64 ff ff ff                               	lea    eax,[ebp-0x9c]
4154822d:	89 f1                                           	mov    ecx,esi
4154822f:	50                                              	push   eax
41548230:	e8 7b 94 00 00                                  	call   0x415516b0
41548235:	8b 46 14                                        	mov    eax,DWORD PTR [esi+0x14]
41548238:	89 45 dc                                        	mov    DWORD PTR [ebp-0x24],eax
4154823b:	c7 45 f0 00 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x0
41548242:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
41548245:	68 60 8f 17 42                                  	push   0x42178f60
4154824a:	e8 a1 3d dd ff                                  	call   0x4131bff0
4154824f:	c7 45 f0 01 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x1
41548256:	8d 45 c4                                        	lea    eax,[ebp-0x3c]
41548259:	ff 75 08                                        	push   DWORD PTR [ebp+0x8]
4154825c:	50                                              	push   eax
4154825d:	e8 0e fd d5 ff                                  	call   0x412a7f70
41548262:	83 c4 08                                        	add    esp,0x8
41548265:	c7 45 f0 02 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x2
4154826c:	8d 45 ac                                        	lea    eax,[ebp-0x54]
4154826f:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
41548272:	51                                              	push   ecx
41548273:	68 27 bb 17 42                                  	push   0x4217bb27
41548278:	50                                              	push   eax
41548279:	e8 f2 b2 ee ff                                  	call   0x41433570
4154827e:	83 c4 0c                                        	add    esp,0xc
41548281:	c7 45 f0 03 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x3
41548288:	8d 95 7c ff ff ff                               	lea    edx,[ebp-0x84]
4154828e:	8b 4d e0                                        	mov    ecx,DWORD PTR [ebp-0x20]
41548291:	8d 45 94                                        	lea    eax,[ebp-0x6c]
41548294:	50                                              	push   eax
41548295:	8d 45 ac                                        	lea    eax,[ebp-0x54]
41548298:	50                                              	push   eax
41548299:	6a 04                                           	push   0x4
4154829b:	52                                              	push   edx
4154829c:	e8 ff 04 00 00                                  	call   0x415487a0
415482a1:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
415482a4:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
415482a7:	c7 45 f0 04 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x4
415482ae:	8d 95 44 ff ff ff                               	lea    edx,[ebp-0xbc]
415482b4:	6a 00                                           	push   0x0
415482b6:	8d 8d 7c ff ff ff                               	lea    ecx,[ebp-0x84]
415482bc:	51                                              	push   ecx
415482bd:	50                                              	push   eax
415482be:	6a 70                                           	push   0x70
415482c0:	52                                              	push   edx
415482c1:	e8 da bc 00 00                                  	call   0x41553fa0
415482c6:	83 c4 14                                        	add    esp,0x14
415482c9:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
415482cc:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
415482cf:	c7 45 f0 05 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x5
415482d6:	8b 4d dc                                        	mov    ecx,DWORD PTR [ebp-0x24]
415482d9:	8d 95 44 ff ff ff                               	lea    edx,[ebp-0xbc]
415482df:	52                                              	push   edx
415482e0:	8d 95 64 ff ff ff                               	lea    edx,[ebp-0x9c]
415482e6:	52                                              	push   edx
415482e7:	50                                              	push   eax
415482e8:	e8 a3 0f 00 00                                  	call   0x41549290
415482ed:	89 c3                                           	mov    ebx,eax
415482ef:	8d 8d 44 ff ff ff                               	lea    ecx,[ebp-0xbc]
415482f5:	e8 16 0d dc ff                                  	call   0x41309010
415482fa:	8d 8d 7c ff ff ff                               	lea    ecx,[ebp-0x84]
41548300:	e8 eb 62 d8 ff                                  	call   0x412ce5f0
41548305:	8d 4d ac                                        	lea    ecx,[ebp-0x54]
41548308:	e8 e3 62 d8 ff                                  	call   0x412ce5f0
4154830d:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
41548310:	e8 db 62 d8 ff                                  	call   0x412ce5f0
41548315:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
41548318:	e8 d3 62 d8 ff                                  	call   0x412ce5f0
4154831d:	8d 8d 64 ff ff ff                               	lea    ecx,[ebp-0x9c]
41548323:	e8 c8 62 d8 ff                                  	call   0x412ce5f0
41548328:	e9 e2 fe ff ff                                  	jmp    0x4154820f
4154832d:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
41548332:	e9 cb fe ff ff                                  	jmp    0x41548202
41548337:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
41548340:	55                                              	push   ebp
41548341:	83 ec 14                                        	sub    esp,0x14
41548344:	83 c5 0c                                        	add    ebp,0xc
41548347:	8d 8d 44 ff ff ff                               	lea    ecx,[ebp-0xbc]
4154834d:	e8 be 0c dc ff                                  	call   0x41309010
41548352:	83 c4 14                                        	add    esp,0x14
41548355:	5d                                              	pop    ebp
41548356:	c3                                              	ret
41548357:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
41548360:	55                                              	push   ebp
41548361:	83 ec 14                                        	sub    esp,0x14
41548364:	83 c5 0c                                        	add    ebp,0xc
41548367:	8d 8d 7c ff ff ff                               	lea    ecx,[ebp-0x84]
4154836d:	e8 7e 62 d8 ff                                  	call   0x412ce5f0
41548372:	83 c4 14                                        	add    esp,0x14
41548375:	5d                                              	pop    ebp
41548376:	c3                                              	ret
41548377:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
41548380:	55                                              	push   ebp
41548381:	83 ec 14                                        	sub    esp,0x14
41548384:	83 c5 0c                                        	add    ebp,0xc
41548387:	8d 4d ac                                        	lea    ecx,[ebp-0x54]
4154838a:	e8 61 62 d8 ff                                  	call   0x412ce5f0
4154838f:	83 c4 14                                        	add    esp,0x14
41548392:	5d                                              	pop    ebp
41548393:	c3                                              	ret
41548394:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415483a0:	55                                              	push   ebp
415483a1:	83 ec 14                                        	sub    esp,0x14
415483a4:	83 c5 0c                                        	add    ebp,0xc
415483a7:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
415483aa:	e8 41 62 d8 ff                                  	call   0x412ce5f0
415483af:	83 c4 14                                        	add    esp,0x14
415483b2:	5d                                              	pop    ebp
415483b3:	c3                                              	ret
415483b4:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415483c0:	55                                              	push   ebp
415483c1:	83 ec 14                                        	sub    esp,0x14
415483c4:	83 c5 0c                                        	add    ebp,0xc
415483c7:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
415483ca:	e8 21 62 d8 ff                                  	call   0x412ce5f0
415483cf:	83 c4 14                                        	add    esp,0x14
415483d2:	5d                                              	pop    ebp
415483d3:	c3                                              	ret
415483d4:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415483e0:	55                                              	push   ebp
415483e1:	83 ec 14                                        	sub    esp,0x14
415483e4:	83 c5 0c                                        	add    ebp,0xc
415483e7:	8d 8d 64 ff ff ff                               	lea    ecx,[ebp-0x9c]
415483ed:	e8 fe 61 d8 ff                                  	call   0x412ce5f0
415483f2:	83 c4 14                                        	add    esp,0x14
415483f5:	5d                                              	pop    ebp
415483f6:	c3                                              	ret
```
