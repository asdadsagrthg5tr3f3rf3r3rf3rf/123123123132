# binary_numbers

Листинги Ghidra и инструкции x86 из nl.bin. Адреса инструкций рассчитаны от базы 0x412A0000.

## readDword · 0x41543190

nl.bin · x86 0x41543190–0x415432dd

```cpp
41543190:	55                                              	push   ebp
41543191:	53                                              	push   ebx
41543192:	57                                              	push   edi
41543193:	56                                              	push   esi
41543194:	50                                              	push   eax
41543195:	89 ce                                           	mov    esi,ecx
41543197:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
4154319a:	8b 7c 24 18                                     	mov    edi,DWORD PTR [esp+0x18]
4154319e:	8b 09                                           	mov    ecx,DWORD PTR [ecx]
415431a0:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415431a3:	0f 84 10 01 00 00                               	je     0x415432b9
415431a9:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415431ac:	41                                              	inc    ecx
415431ad:	89 0e                                           	mov    DWORD PTR [esi],ecx
415431af:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415431b2:	89 f1                                           	mov    ecx,esi
415431b4:	68 01 86 17 42                                  	push   0x42178601
415431b9:	57                                              	push   edi
415431ba:	e8 51 e1 00 00                                  	call   0x41551310
415431bf:	31 db                                           	xor    ebx,ebx
415431c1:	84 c0                                           	test   al,al
415431c3:	0f 84 e0 00 00 00                               	je     0x415432a9
415431c9:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
415431cd:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
415431d0:	89 c5                                           	mov    ebp,eax
415431d2:	0f 44 eb                                        	cmove  ebp,ebx
415431d5:	0f 44 d8                                        	cmove  ebx,eax
415431d8:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
415431da:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
415431dd:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415431e0:	0f 84 dd 00 00 00                               	je     0x415432c3
415431e6:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415431e9:	41                                              	inc    ecx
415431ea:	89 0e                                           	mov    DWORD PTR [esi],ecx
415431ec:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415431ef:	89 f1                                           	mov    ecx,esi
415431f1:	68 01 86 17 42                                  	push   0x42178601
415431f6:	57                                              	push   edi
415431f7:	e8 14 e1 00 00                                  	call   0x41551310
415431fc:	31 ff                                           	xor    edi,edi
415431fe:	84 c0                                           	test   al,al
41543200:	0f 84 af 00 00 00                               	je     0x415432b5
41543206:	89 1c 24                                        	mov    DWORD PTR [esp],ebx
41543209:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
4154320d:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
41543210:	89 c3                                           	mov    ebx,eax
41543212:	0f 44 df                                        	cmove  ebx,edi
41543215:	0f 44 f8                                        	cmove  edi,eax
41543218:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
4154321a:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
4154321d:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41543220:	0f 84 a7 00 00 00                               	je     0x415432cd
41543226:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
41543229:	41                                              	inc    ecx
4154322a:	89 0e                                           	mov    DWORD PTR [esi],ecx
4154322c:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
4154322f:	89 f1                                           	mov    ecx,esi
41543231:	68 01 86 17 42                                  	push   0x42178601
41543236:	ff 74 24 1c                                     	push   DWORD PTR [esp+0x1c]
4154323a:	e8 d1 e0 00 00                                  	call   0x41551310
4154323f:	84 c0                                           	test   al,al
41543241:	74 72                                           	je     0x415432b5
41543243:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
41543247:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
4154324a:	0f 44 d8                                        	cmove  ebx,eax
4154324d:	0f 45 f8                                        	cmovne edi,eax
41543250:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
41543252:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
41543255:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41543258:	74 7d                                           	je     0x415432d7
4154325a:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
4154325d:	41                                              	inc    ecx
4154325e:	89 0e                                           	mov    DWORD PTR [esi],ecx
41543260:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
41543263:	89 f1                                           	mov    ecx,esi
41543265:	68 01 86 17 42                                  	push   0x42178601
4154326a:	ff 74 24 1c                                     	push   DWORD PTR [esp+0x1c]
4154326e:	e8 9d e0 00 00                                  	call   0x41551310
41543273:	84 c0                                           	test   al,al
41543275:	74 3e                                           	je     0x415432b5
41543277:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
4154327b:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
4154327e:	0f 44 e8                                        	cmove  ebp,eax
41543281:	89 d9                                           	mov    ecx,ebx
41543283:	8b 1c 24                                        	mov    ebx,DWORD PTR [esp]
41543286:	0f 45 d8                                        	cmovne ebx,eax
41543289:	8b 44 24 1c                                     	mov    eax,DWORD PTR [esp+0x1c]
4154328d:	c1 e5 18                                        	shl    ebp,0x18
41543290:	0f b6 c9                                        	movzx  ecx,cl
41543293:	c1 e1 10                                        	shl    ecx,0x10
41543296:	09 e9                                           	or     ecx,ebp
41543298:	c1 e7 08                                        	shl    edi,0x8
4154329b:	0f b7 d7                                        	movzx  edx,di
4154329e:	09 ca                                           	or     edx,ecx
415432a0:	0f b6 cb                                        	movzx  ecx,bl
415432a3:	09 d1                                           	or     ecx,edx
415432a5:	89 08                                           	mov    DWORD PTR [eax],ecx
415432a7:	b3 01                                           	mov    bl,0x1
415432a9:	89 d8                                           	mov    eax,ebx
415432ab:	83 c4 04                                        	add    esp,0x4
415432ae:	5e                                              	pop    esi
415432af:	5f                                              	pop    edi
415432b0:	5b                                              	pop    ebx
415432b1:	5d                                              	pop    ebp
415432b2:	c2 08 00                                        	ret    0x8
415432b5:	31 db                                           	xor    ebx,ebx
415432b7:	eb f0                                           	jmp    0x415432a9
415432b9:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415432be:	e9 ec fe ff ff                                  	jmp    0x415431af
415432c3:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415432c8:	e9 1f ff ff ff                                  	jmp    0x415431ec
415432cd:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415432d2:	e9 55 ff ff ff                                  	jmp    0x4154322c
415432d7:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415432dc:	eb 82                                           	jmp    0x41543260
```

## readByte · 0x415435e0

nl.bin · x86 0x415435e0–0x4154361f

```cpp
415435e0:	56                                              	push   esi
415435e1:	89 ce                                           	mov    esi,ecx
415435e3:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
415435e6:	8b 44 24 08                                     	mov    eax,DWORD PTR [esp+0x8]
415435ea:	8b 11                                           	mov    edx,DWORD PTR [ecx]
415435ec:	3b 51 04                                        	cmp    edx,DWORD PTR [ecx+0x4]
415435ef:	74 28                                           	je     0x41543619
415435f1:	0f b6 0a                                        	movzx  ecx,BYTE PTR [edx]
415435f4:	42                                              	inc    edx
415435f5:	89 16                                           	mov    DWORD PTR [esi],edx
415435f7:	89 4e 08                                        	mov    DWORD PTR [esi+0x8],ecx
415435fa:	89 f1                                           	mov    ecx,esi
415435fc:	68 01 86 17 42                                  	push   0x42178601
41543601:	50                                              	push   eax
41543602:	e8 09 dd 00 00                                  	call   0x41551310
41543607:	84 c0                                           	test   al,al
41543609:	74 0a                                           	je     0x41543615
4154360b:	8b 4c 24 0c                                     	mov    ecx,DWORD PTR [esp+0xc]
4154360f:	0f b6 56 08                                     	movzx  edx,BYTE PTR [esi+0x8]
41543613:	88 11                                           	mov    BYTE PTR [ecx],dl
41543615:	5e                                              	pop    esi
41543616:	c2 08 00                                        	ret    0x8
41543619:	b9 ff ff ff ff                                  	mov    ecx,0xffffffff
4154361e:	eb d7                                           	jmp    0x415435f7
```

## readBsonDword · 0x41544190

nl.bin · x86 0x41544190–0x415442e5

```cpp
41544190:	55                                              	push   ebp
41544191:	53                                              	push   ebx
41544192:	57                                              	push   edi
41544193:	56                                              	push   esi
41544194:	50                                              	push   eax
41544195:	89 ce                                           	mov    esi,ecx
41544197:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
4154419a:	8b 7c 24 18                                     	mov    edi,DWORD PTR [esp+0x18]
4154419e:	8b 09                                           	mov    ecx,DWORD PTR [ecx]
415441a0:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415441a3:	0f 84 18 01 00 00                               	je     0x415442c1
415441a9:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415441ac:	41                                              	inc    ecx
415441ad:	89 0e                                           	mov    DWORD PTR [esi],ecx
415441af:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415441b2:	89 f1                                           	mov    ecx,esi
415441b4:	68 01 86 17 42                                  	push   0x42178601
415441b9:	57                                              	push   edi
415441ba:	e8 51 d1 00 00                                  	call   0x41551310
415441bf:	89 c1                                           	mov    ecx,eax
415441c1:	31 c0                                           	xor    eax,eax
415441c3:	84 c9                                           	test   cl,cl
415441c5:	0f 84 e8 00 00 00                               	je     0x415442b3
415441cb:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
415441cf:	8b 5e 08                                        	mov    ebx,DWORD PTR [esi+0x8]
415441d2:	bd 00 00 00 00                                  	mov    ebp,0x0
415441d7:	0f 44 eb                                        	cmove  ebp,ebx
415441da:	0f 44 d8                                        	cmove  ebx,eax
415441dd:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
415441df:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
415441e2:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415441e5:	0f 84 e0 00 00 00                               	je     0x415442cb
415441eb:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415441ee:	41                                              	inc    ecx
415441ef:	89 0e                                           	mov    DWORD PTR [esi],ecx
415441f1:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415441f4:	89 f1                                           	mov    ecx,esi
415441f6:	68 01 86 17 42                                  	push   0x42178601
415441fb:	57                                              	push   edi
415441fc:	e8 0f d1 00 00                                  	call   0x41551310
41544201:	89 c1                                           	mov    ecx,eax
41544203:	31 c0                                           	xor    eax,eax
41544205:	84 c9                                           	test   cl,cl
41544207:	0f 84 a6 00 00 00                               	je     0x415442b3
4154420d:	89 1c 24                                        	mov    DWORD PTR [esp],ebx
41544210:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
41544214:	8b 7e 08                                        	mov    edi,DWORD PTR [esi+0x8]
41544217:	bb 00 00 00 00                                  	mov    ebx,0x0
4154421c:	0f 44 df                                        	cmove  ebx,edi
4154421f:	0f 44 f8                                        	cmove  edi,eax
41544222:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
41544224:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
41544227:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
4154422a:	0f 84 a5 00 00 00                               	je     0x415442d5
41544230:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
41544233:	41                                              	inc    ecx
41544234:	89 0e                                           	mov    DWORD PTR [esi],ecx
41544236:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
41544239:	89 f1                                           	mov    ecx,esi
4154423b:	68 01 86 17 42                                  	push   0x42178601
41544240:	ff 74 24 1c                                     	push   DWORD PTR [esp+0x1c]
41544244:	e8 c7 d0 00 00                                  	call   0x41551310
41544249:	84 c0                                           	test   al,al
4154424b:	74 70                                           	je     0x415442bd
4154424d:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
41544251:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
41544254:	0f 45 d8                                        	cmovne ebx,eax
41544257:	0f 44 f8                                        	cmove  edi,eax
4154425a:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
4154425c:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
4154425f:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41544262:	74 7b                                           	je     0x415442df
41544264:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
41544267:	41                                              	inc    ecx
41544268:	89 0e                                           	mov    DWORD PTR [esi],ecx
4154426a:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
4154426d:	89 f1                                           	mov    ecx,esi
4154426f:	68 01 86 17 42                                  	push   0x42178601
41544274:	ff 74 24 1c                                     	push   DWORD PTR [esp+0x1c]
41544278:	e8 93 d0 00 00                                  	call   0x41551310
4154427d:	84 c0                                           	test   al,al
4154427f:	74 3c                                           	je     0x415442bd
41544281:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
41544285:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
41544288:	0f 45 e8                                        	cmovne ebp,eax
4154428b:	89 d9                                           	mov    ecx,ebx
4154428d:	8b 1c 24                                        	mov    ebx,DWORD PTR [esp]
41544290:	0f 44 d8                                        	cmove  ebx,eax
41544293:	8b 44 24 1c                                     	mov    eax,DWORD PTR [esp+0x1c]
41544297:	c1 e5 18                                        	shl    ebp,0x18
4154429a:	0f b6 c9                                        	movzx  ecx,cl
4154429d:	c1 e1 10                                        	shl    ecx,0x10
415442a0:	09 e9                                           	or     ecx,ebp
415442a2:	c1 e7 08                                        	shl    edi,0x8
415442a5:	0f b7 d7                                        	movzx  edx,di
415442a8:	09 ca                                           	or     edx,ecx
415442aa:	0f b6 cb                                        	movzx  ecx,bl
415442ad:	09 d1                                           	or     ecx,edx
415442af:	89 08                                           	mov    DWORD PTR [eax],ecx
415442b1:	b0 01                                           	mov    al,0x1
415442b3:	83 c4 04                                        	add    esp,0x4
415442b6:	5e                                              	pop    esi
415442b7:	5f                                              	pop    edi
415442b8:	5b                                              	pop    ebx
415442b9:	5d                                              	pop    ebp
415442ba:	c2 08 00                                        	ret    0x8
415442bd:	31 c0                                           	xor    eax,eax
415442bf:	eb f2                                           	jmp    0x415442b3
415442c1:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415442c6:	e9 e4 fe ff ff                                  	jmp    0x415441af
415442cb:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415442d0:	e9 1c ff ff ff                                  	jmp    0x415441f1
415442d5:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415442da:	e9 57 ff ff ff                                  	jmp    0x41544236
415442df:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415442e4:	eb 84                                           	jmp    0x4154426a
```

## readQword · 0x415442f0

nl.bin · x86 0x415442f0–0x4154439b

```cpp
415442f0:	55                                              	push   ebp
415442f1:	53                                              	push   ebx
415442f2:	57                                              	push   edi
415442f3:	56                                              	push   esi
415442f4:	83 ec 0c                                        	sub    esp,0xc
415442f7:	89 ce                                           	mov    esi,ecx
415442f9:	a1 00 27 26 42                                  	mov    eax,ds:0x42262700
415442fe:	31 e0                                           	xor    eax,esp
41544300:	89 44 24 08                                     	mov    DWORD PTR [esp+0x8],eax
41544304:	c7 44 24 04 00 00 00 00                         	mov    DWORD PTR [esp+0x4],0x0
4154430c:	c7 04 24 00 00 00 00                            	mov    DWORD PTR [esp],0x0
41544313:	31 ed                                           	xor    ebp,ebp
41544315:	bf 07 00 00 00                                  	mov    edi,0x7
4154431a:	31 db                                           	xor    ebx,ebx
4154431c:	0f 1f 40 00                                     	nop    DWORD PTR [eax+0x0]
41544320:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
41544323:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
41544325:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41544328:	74 42                                           	je     0x4154436c
4154432a:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
4154432d:	41                                              	inc    ecx
4154432e:	89 0e                                           	mov    DWORD PTR [esi],ecx
41544330:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
41544333:	89 f1                                           	mov    ecx,esi
41544335:	68 01 86 17 42                                  	push   0x42178601
4154433a:	ff 74 24 24                                     	push   DWORD PTR [esp+0x24]
4154433e:	e8 cd cf 00 00                                  	call   0x41551310
41544343:	84 c0                                           	test   al,al
41544345:	74 39                                           	je     0x41544380
41544347:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
4154434b:	89 f8                                           	mov    eax,edi
4154434d:	0f 44 c3                                        	cmove  eax,ebx
41544350:	0f b6 4e 08                                     	movzx  ecx,BYTE PTR [esi+0x8]
41544354:	88 0c 04                                        	mov    BYTE PTR [esp+eax*1],cl
41544357:	83 fb 07                                        	cmp    ebx,0x7
4154435a:	8d 43 01                                        	lea    eax,[ebx+0x1]
4154435d:	0f 93 c1                                        	setae  cl
41544360:	89 cd                                           	mov    ebp,ecx
41544362:	4f                                              	dec    edi
41544363:	89 c3                                           	mov    ebx,eax
41544365:	83 f8 08                                        	cmp    eax,0x8
41544368:	75 b6                                           	jne    0x41544320
4154436a:	eb 07                                           	jmp    0x41544373
4154436c:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
41544371:	eb bd                                           	jmp    0x41544330
41544373:	f2 0f 10 04 24                                  	movsd  xmm0,QWORD PTR [esp]
41544378:	8b 44 24 24                                     	mov    eax,DWORD PTR [esp+0x24]
4154437c:	f2 0f 11 00                                     	movsd  QWORD PTR [eax],xmm0
41544380:	89 eb                                           	mov    ebx,ebp
41544382:	80 e3 01                                        	and    bl,0x1
41544385:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
41544389:	31 e1                                           	xor    ecx,esp
4154438b:	e8 cc 38 86 00                                  	call   0x41da7c5c
41544390:	89 d8                                           	mov    eax,ebx
41544392:	83 c4 0c                                        	add    esp,0xc
41544395:	5e                                              	pop    esi
41544396:	5f                                              	pop    edi
41544397:	5b                                              	pop    ebx
41544398:	5d                                              	pop    ebp
41544399:	c2 08 00                                        	ret    0x8
```

## readWord · 0x41545260

nl.bin · x86 0x41545260–0x415452fb

```cpp
41545260:	55                                              	push   ebp
41545261:	53                                              	push   ebx
41545262:	57                                              	push   edi
41545263:	56                                              	push   esi
41545264:	89 ce                                           	mov    esi,ecx
41545266:	ff 41 0c                                        	inc    DWORD PTR [ecx+0xc]
41545269:	8b 7c 24 14                                     	mov    edi,DWORD PTR [esp+0x14]
4154526d:	8b 09                                           	mov    ecx,DWORD PTR [ecx]
4154526f:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
41545272:	74 76                                           	je     0x415452ea
41545274:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
41545277:	41                                              	inc    ecx
41545278:	89 0e                                           	mov    DWORD PTR [esi],ecx
4154527a:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
4154527d:	89 f1                                           	mov    ecx,esi
4154527f:	68 01 86 17 42                                  	push   0x42178601
41545284:	57                                              	push   edi
41545285:	e8 86 c0 00 00                                  	call   0x41551310
4154528a:	31 db                                           	xor    ebx,ebx
4154528c:	84 c0                                           	test   al,al
4154528e:	74 51                                           	je     0x415452e1
41545290:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
41545294:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
41545297:	89 c5                                           	mov    ebp,eax
41545299:	0f 44 eb                                        	cmove  ebp,ebx
4154529c:	0f 44 d8                                        	cmove  ebx,eax
4154529f:	8b 0e                                           	mov    ecx,DWORD PTR [esi]
415452a1:	ff 46 0c                                        	inc    DWORD PTR [esi+0xc]
415452a4:	3b 4e 04                                        	cmp    ecx,DWORD PTR [esi+0x4]
415452a7:	74 48                                           	je     0x415452f1
415452a9:	0f b6 01                                        	movzx  eax,BYTE PTR [ecx]
415452ac:	41                                              	inc    ecx
415452ad:	89 0e                                           	mov    DWORD PTR [esi],ecx
415452af:	89 46 08                                        	mov    DWORD PTR [esi+0x8],eax
415452b2:	89 f1                                           	mov    ecx,esi
415452b4:	68 01 86 17 42                                  	push   0x42178601
415452b9:	57                                              	push   edi
415452ba:	e8 51 c0 00 00                                  	call   0x41551310
415452bf:	84 c0                                           	test   al,al
415452c1:	74 35                                           	je     0x415452f8
415452c3:	80 7e 10 00                                     	cmp    BYTE PTR [esi+0x10],0x0
415452c7:	8b 46 08                                        	mov    eax,DWORD PTR [esi+0x8]
415452ca:	0f 44 e8                                        	cmove  ebp,eax
415452cd:	8b 4c 24 18                                     	mov    ecx,DWORD PTR [esp+0x18]
415452d1:	0f 45 d8                                        	cmovne ebx,eax
415452d4:	c1 e5 08                                        	shl    ebp,0x8
415452d7:	0f b6 c3                                        	movzx  eax,bl
415452da:	09 e8                                           	or     eax,ebp
415452dc:	66 89 01                                        	mov    WORD PTR [ecx],ax
415452df:	b3 01                                           	mov    bl,0x1
415452e1:	89 d8                                           	mov    eax,ebx
415452e3:	5e                                              	pop    esi
415452e4:	5f                                              	pop    edi
415452e5:	5b                                              	pop    ebx
415452e6:	5d                                              	pop    ebp
415452e7:	c2 08 00                                        	ret    0x8
415452ea:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415452ef:	eb 89                                           	jmp    0x4154527a
415452f1:	b8 ff ff ff ff                                  	mov    eax,0xffffffff
415452f6:	eb b7                                           	jmp    0x415452af
415452f8:	31 db                                           	xor    ebx,ebx
415452fa:	eb e5                                           	jmp    0x415452e1
```

## halfMagnitude · 0x41545300

nl.bin · x86 0x41545300–0x4154535f

```cpp
41545300:	83 ec 0c                                        	sub    esp,0xc
41545303:	8b 01                                           	mov    eax,DWORD PTR [ecx]
41545305:	8b 00                                           	mov    eax,DWORD PTR [eax]
41545307:	89 c1                                           	mov    ecx,eax
41545309:	c1 e9 0a                                        	shr    ecx,0xa
4154530c:	83 e1 1f                                        	and    ecx,0x1f
4154530f:	25 ff 03 00 00                                  	and    eax,0x3ff
41545314:	83 f9 1f                                        	cmp    ecx,0x1f
41545317:	74 17                                           	je     0x41545330
41545319:	85 c9                                           	test   ecx,ecx
4154531b:	75 25                                           	jne    0x41545342
4154531d:	f2 0f 2a c0                                     	cvtsi2sd xmm0,eax
41545321:	f2 0f 11 04 24                                  	movsd  QWORD PTR [esp],xmm0
41545326:	c7 44 24 08 e8 ff ff ff                         	mov    DWORD PTR [esp+0x8],0xffffffe8
4154532e:	eb 27                                           	jmp    0x41545357
41545330:	31 c9                                           	xor    ecx,ecx
41545332:	85 c0                                           	test   eax,eax
41545334:	0f 94 c1                                        	sete   cl
41545337:	dd 04 cd 60 e5 09 42                            	fld    QWORD PTR [ecx*8+0x4209e560]
4154533e:	83 c4 0c                                        	add    esp,0xc
41545341:	c3                                              	ret
41545342:	83 c1 e7                                        	add    ecx,0xffffffe7
41545345:	0d 00 04 00 00                                  	or     eax,0x400
4154534a:	f2 0f 2a c0                                     	cvtsi2sd xmm0,eax
4154534e:	89 4c 24 08                                     	mov    DWORD PTR [esp+0x8],ecx
41545352:	f2 0f 11 04 24                                  	movsd  QWORD PTR [esp],xmm0
41545357:	e8 1f ce ae 00                                  	call   0x4203217b
4154535c:	83 c4 0c                                        	add    esp,0xc
4154535f:	c3                                              	ret
```

## checkInput · 0x41551310

nl.bin · x86 0x41551310–0x415514d3

```cpp
41551310:	55                                              	push   ebp
41551311:	89 e5                                           	mov    ebp,esp
41551313:	53                                              	push   ebx
41551314:	57                                              	push   edi
41551315:	56                                              	push   esi
41551316:	81 ec 98 00 00 00                               	sub    esp,0x98
4155131c:	89 ca                                           	mov    edx,ecx
4155131e:	89 65 e4                                        	mov    DWORD PTR [ebp-0x1c],esp
41551321:	c7 45 f0 ff ff ff ff                            	mov    DWORD PTR [ebp-0x10],0xffffffff
41551328:	8d 45 e8                                        	lea    eax,[ebp-0x18]
4155132b:	c7 45 ec 90 53 55 41                            	mov    DWORD PTR [ebp-0x14],0x41555390
41551332:	64 8b 0d 00 00 00 00                            	mov    ecx,DWORD PTR fs:0x0
41551339:	89 4d e8                                        	mov    DWORD PTR [ebp-0x18],ecx
4155133c:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
41551342:	b3 01                                           	mov    bl,0x1
41551344:	83 7a 08 ff                                     	cmp    DWORD PTR [edx+0x8],0xffffffff
41551348:	74 18                                           	je     0x41551362
4155134a:	8b 45 e8                                        	mov    eax,DWORD PTR [ebp-0x18]
4155134d:	64 a3 00 00 00 00                               	mov    fs:0x0,eax
41551353:	89 d8                                           	mov    eax,ebx
41551355:	81 c4 98 00 00 00                               	add    esp,0x98
4155135b:	5e                                              	pop    esi
4155135c:	5f                                              	pop    edi
4155135d:	5b                                              	pop    ebx
4155135e:	5d                                              	pop    ebp
4155135f:	c2 08 00                                        	ret    0x8
41551362:	8b 42 14                                        	mov    eax,DWORD PTR [edx+0x14]
41551365:	89 45 dc                                        	mov    DWORD PTR [ebp-0x24],eax
41551368:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
4155136b:	ff 75 0c                                        	push   DWORD PTR [ebp+0xc]
4155136e:	89 55 e0                                        	mov    DWORD PTR [ebp-0x20],edx
41551371:	e8 7a ac dc ff                                  	call   0x4131bff0
41551376:	c7 45 f0 00 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x0
4155137d:	8d 4d ac                                        	lea    ecx,[ebp-0x54]
41551380:	68 80 75 17 42                                  	push   0x42177580
41551385:	e8 66 ac dc ff                                  	call   0x4131bff0
4155138a:	8b 45 08                                        	mov    eax,DWORD PTR [ebp+0x8]
4155138d:	c7 45 f0 01 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x1
41551394:	8d b5 7c ff ff ff                               	lea    esi,[ebp-0x84]
4155139a:	8b 4d e0                                        	mov    ecx,DWORD PTR [ebp-0x20]
4155139d:	8d 55 94                                        	lea    edx,[ebp-0x6c]
415513a0:	52                                              	push   edx
415513a1:	8d 55 ac                                        	lea    edx,[ebp-0x54]
415513a4:	52                                              	push   edx
415513a5:	50                                              	push   eax
415513a6:	56                                              	push   esi
415513a7:	e8 f4 73 ff ff                                  	call   0x415487a0
415513ac:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
415513af:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
415513b2:	c7 45 f0 02 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x2
415513b9:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
415513bf:	6a 00                                           	push   0x0
415513c1:	8d 95 7c ff ff ff                               	lea    edx,[ebp-0x84]
415513c7:	52                                              	push   edx
415513c8:	50                                              	push   eax
415513c9:	6a 6e                                           	push   0x6e
415513cb:	51                                              	push   ecx
415513cc:	e8 cf 2b 00 00                                  	call   0x41553fa0
415513d1:	83 c4 14                                        	add    esp,0x14
415513d4:	c7 45 f0 03 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x3
415513db:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
415513de:	68 e9 aa 17 42                                  	push   0x4217aae9
415513e3:	e8 08 ac dc ff                                  	call   0x4131bff0
415513e8:	8b 45 e0                                        	mov    eax,DWORD PTR [ebp-0x20]
415513eb:	8b 40 0c                                        	mov    eax,DWORD PTR [eax+0xc]
415513ee:	c7 45 f0 04 00 00 00                            	mov    DWORD PTR [ebp-0x10],0x4
415513f5:	8b 4d dc                                        	mov    ecx,DWORD PTR [ebp-0x24]
415513f8:	8d 95 5c ff ff ff                               	lea    edx,[ebp-0xa4]
415513fe:	52                                              	push   edx
415513ff:	8d 55 c4                                        	lea    edx,[ebp-0x3c]
41551402:	52                                              	push   edx
41551403:	50                                              	push   eax
41551404:	e8 87 7e ff ff                                  	call   0x41549290
41551409:	89 c3                                           	mov    ebx,eax
4155140b:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
4155140e:	e8 dd d1 d7 ff                                  	call   0x412ce5f0
41551413:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
41551419:	e8 f2 7b db ff                                  	call   0x41309010
4155141e:	8d 8d 7c ff ff ff                               	lea    ecx,[ebp-0x84]
41551424:	e8 c7 d1 d7 ff                                  	call   0x412ce5f0
41551429:	8d 4d ac                                        	lea    ecx,[ebp-0x54]
4155142c:	e8 bf d1 d7 ff                                  	call   0x412ce5f0
41551431:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
41551434:	e8 b7 d1 d7 ff                                  	call   0x412ce5f0
41551439:	e9 0c ff ff ff                                  	jmp    0x4155134a
4155143e:	66 90                                           	xchg   ax,ax
41551440:	55                                              	push   ebp
41551441:	83 ec 14                                        	sub    esp,0x14
41551444:	83 c5 0c                                        	add    ebp,0xc
41551447:	8d 4d c4                                        	lea    ecx,[ebp-0x3c]
4155144a:	e8 a1 d1 d7 ff                                  	call   0x412ce5f0
4155144f:	83 c4 14                                        	add    esp,0x14
41551452:	5d                                              	pop    ebp
41551453:	c3                                              	ret
41551454:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41551460:	55                                              	push   ebp
41551461:	83 ec 14                                        	sub    esp,0x14
41551464:	83 c5 0c                                        	add    ebp,0xc
41551467:	8d 8d 5c ff ff ff                               	lea    ecx,[ebp-0xa4]
4155146d:	e8 9e 7b db ff                                  	call   0x41309010
41551472:	83 c4 14                                        	add    esp,0x14
41551475:	5d                                              	pop    ebp
41551476:	c3                                              	ret
41551477:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
41551480:	55                                              	push   ebp
41551481:	83 ec 14                                        	sub    esp,0x14
41551484:	83 c5 0c                                        	add    ebp,0xc
41551487:	8d 8d 7c ff ff ff                               	lea    ecx,[ebp-0x84]
4155148d:	e8 5e d1 d7 ff                                  	call   0x412ce5f0
41551492:	83 c4 14                                        	add    esp,0x14
41551495:	5d                                              	pop    ebp
41551496:	c3                                              	ret
41551497:	66 0f 1f 84 00 00 00 00 00                      	nop    WORD PTR [eax+eax*1+0x0]
415514a0:	55                                              	push   ebp
415514a1:	83 ec 14                                        	sub    esp,0x14
415514a4:	83 c5 0c                                        	add    ebp,0xc
415514a7:	8d 4d ac                                        	lea    ecx,[ebp-0x54]
415514aa:	e8 41 d1 d7 ff                                  	call   0x412ce5f0
415514af:	83 c4 14                                        	add    esp,0x14
415514b2:	5d                                              	pop    ebp
415514b3:	c3                                              	ret
415514b4:	66 66 66 2e 0f 1f 84 00 00 00 00 00             	data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
415514c0:	55                                              	push   ebp
415514c1:	83 ec 14                                        	sub    esp,0x14
415514c4:	83 c5 0c                                        	add    ebp,0xc
415514c7:	8d 4d 94                                        	lea    ecx,[ebp-0x6c]
415514ca:	e8 21 d1 d7 ff                                  	call   0x412ce5f0
415514cf:	83 c4 14                                        	add    esp,0x14
415514d2:	5d                                              	pop    ebp
415514d3:	c3                                              	ret
```
