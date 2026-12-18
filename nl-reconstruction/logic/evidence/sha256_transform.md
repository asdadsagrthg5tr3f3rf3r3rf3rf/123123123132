# sha256_transform

Инструкции x86 из дампа nl.bin. Виртуальные адреса рассчитаны от базы 0x412A0000.

## SHA256_transform · 0x41ebb510

nl.bin · x86 0x41ebb510–0x41ebb8a4

```cpp
41ebb510:	53                                              	push   ebx
41ebb511:	8b dc                                           	mov    ebx,esp
41ebb513:	83 ec 08                                        	sub    esp,0x8
41ebb516:	83 e4 f0                                        	and    esp,0xfffffff0
41ebb519:	83 c4 04                                        	add    esp,0x4
41ebb51c:	55                                              	push   ebp
41ebb51d:	8b 6b 04                                        	mov    ebp,DWORD PTR [ebx+0x4]
41ebb520:	89 6c 24 04                                     	mov    DWORD PTR [esp+0x4],ebp
41ebb524:	8b ec                                           	mov    ebp,esp
41ebb526:	8b 43 08                                        	mov    eax,DWORD PTR [ebx+0x8]
41ebb529:	83 ec 50                                        	sub    esp,0x50
41ebb52c:	83 7b 14 01                                     	cmp    DWORD PTR [ebx+0x14],0x1
41ebb530:	0f 10 00                                        	movups xmm0,XMMWORD PTR [eax]
41ebb533:	0f 10 48 10                                     	movups xmm1,XMMWORD PTR [eax+0x10]
41ebb537:	75 09                                           	jne    0x41ebb542
41ebb539:	0f 28 2d f0 30 0f 42                            	movaps xmm5,XMMWORD PTR ds:0x420f30f0
41ebb540:	eb 07                                           	jmp    0x41ebb549
41ebb542:	0f 28 2d 70 3c 11 42                            	movaps xmm5,XMMWORD PTR ds:0x42113c70
41ebb549:	8b 53 10                                        	mov    edx,DWORD PTR [ebx+0x10]
41ebb54c:	66 0f 70 c0 b1                                  	pshufd xmm0,xmm0,0xb1
41ebb551:	66 0f 70 d1 1b                                  	pshufd xmm2,xmm1,0x1b
41ebb556:	0f 28 e0                                        	movaps xmm4,xmm0
41ebb559:	66 0f 3a 0f e2 08                               	palignr xmm4,xmm2,0x8
41ebb55f:	66 0f 3a 0e d0 f0                               	pblendw xmm2,xmm0,0xf0
41ebb565:	0f 29 55 d0                                     	movaps XMMWORD PTR [ebp-0x30],xmm2
41ebb569:	0f 11 6d c0                                     	movups XMMWORD PTR [ebp-0x40],xmm5
41ebb56d:	83 fa 40                                        	cmp    edx,0x40
41ebb570:	0f 82 07 03 00 00                               	jb     0x41ebb87d
41ebb576:	8b 4b 0c                                        	mov    ecx,DWORD PTR [ebx+0xc]
41ebb579:	83 c1 20                                        	add    ecx,0x20
41ebb57c:	c1 ea 06                                        	shr    edx,0x6
41ebb57f:	90                                              	nop
41ebb580:	0f 10 49 e0                                     	movups xmm1,XMMWORD PTR [ecx-0x20]
41ebb584:	0f 28 05 70 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d70
41ebb58b:	0f 28 fa                                        	movaps xmm7,xmm2
41ebb58e:	0f 10 51 f0                                     	movups xmm2,XMMWORD PTR [ecx-0x10]
41ebb592:	0f 10 19                                        	movups xmm3,XMMWORD PTR [ecx]
41ebb595:	66 0f 38 00 cd                                  	pshufb xmm1,xmm5
41ebb59a:	66 0f 38 00 d5                                  	pshufb xmm2,xmm5
41ebb59f:	66 0f fe c1                                     	paddd  xmm0,xmm1
41ebb5a3:	0f 29 65 b0                                     	movaps XMMWORD PTR [ebp-0x50],xmm4
41ebb5a7:	0f 38 cb fc                                     	sha256rnds2 xmm7,xmm4,xmm0
41ebb5ab:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb5b0:	0f 38 cb e7                                     	sha256rnds2 xmm4,xmm7,xmm0
41ebb5b4:	0f 28 05 20 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d20
41ebb5bb:	66 0f fe c2                                     	paddd  xmm0,xmm2
41ebb5bf:	0f 38 cb fc                                     	sha256rnds2 xmm7,xmm4,xmm0
41ebb5c3:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb5c8:	0f 38 cb e7                                     	sha256rnds2 xmm4,xmm7,xmm0
41ebb5cc:	0f 28 05 d0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113cd0
41ebb5d3:	66 0f 38 00 dd                                  	pshufb xmm3,xmm5
41ebb5d8:	0f 38 cc ca                                     	sha256msg1 xmm1,xmm2
41ebb5dc:	66 0f fe c3                                     	paddd  xmm0,xmm3
41ebb5e0:	0f 38 cb fc                                     	sha256rnds2 xmm7,xmm4,xmm0
41ebb5e4:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb5e9:	0f 38 cb e7                                     	sha256rnds2 xmm4,xmm7,xmm0
41ebb5ed:	0f 28 05 40 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d40
41ebb5f4:	0f 29 65 f0                                     	movaps XMMWORD PTR [ebp-0x10],xmm4
41ebb5f8:	0f 10 61 10                                     	movups xmm4,XMMWORD PTR [ecx+0x10]
41ebb5fc:	0f 38 cc d3                                     	sha256msg1 xmm2,xmm3
41ebb600:	66 0f 38 00 e5                                  	pshufb xmm4,xmm5
41ebb605:	66 0f fe c4                                     	paddd  xmm0,xmm4
41ebb609:	0f 28 ec                                        	movaps xmm5,xmm4
41ebb60c:	0f 38 cb 7d f0                                  	sha256rnds2 xmm7,XMMWORD PTR [ebp-0x10],xmm0
41ebb611:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb616:	66 0f 3a 0f eb 04                               	palignr xmm5,xmm3,0x4
41ebb61c:	66 0f fe e9                                     	paddd  xmm5,xmm1
41ebb620:	0f 28 4d f0                                     	movaps xmm1,XMMWORD PTR [ebp-0x10]
41ebb624:	0f 38 cb cf                                     	sha256rnds2 xmm1,xmm7,xmm0
41ebb628:	0f 28 05 a0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113ca0
41ebb62f:	0f 38 cd ec                                     	sha256msg2 xmm5,xmm4
41ebb633:	66 0f fe c5                                     	paddd  xmm0,xmm5
41ebb637:	0f 28 f5                                        	movaps xmm6,xmm5
41ebb63a:	0f 38 cb f9                                     	sha256rnds2 xmm7,xmm1,xmm0
41ebb63e:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb643:	0f 38 cb cf                                     	sha256rnds2 xmm1,xmm7,xmm0
41ebb647:	0f 28 05 f0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113cf0
41ebb64e:	66 0f 3a 0f f4 04                               	palignr xmm6,xmm4,0x4
41ebb654:	66 0f fe f2                                     	paddd  xmm6,xmm2
41ebb658:	0f 38 cd f5                                     	sha256msg2 xmm6,xmm5
41ebb65c:	66 0f fe c6                                     	paddd  xmm0,xmm6
41ebb660:	0f 28 d6                                        	movaps xmm2,xmm6
41ebb663:	0f 38 cb f9                                     	sha256rnds2 xmm7,xmm1,xmm0
41ebb667:	0f 38 cc dc                                     	sha256msg1 xmm3,xmm4
41ebb66b:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb670:	0f 38 cb cf                                     	sha256rnds2 xmm1,xmm7,xmm0
41ebb674:	0f 28 05 30 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d30
41ebb67b:	66 0f 3a 0f d5 04                               	palignr xmm2,xmm5,0x4
41ebb681:	66 0f fe d3                                     	paddd  xmm2,xmm3
41ebb685:	0f 38 cd d6                                     	sha256msg2 xmm2,xmm6
41ebb689:	66 0f fe c2                                     	paddd  xmm0,xmm2
41ebb68d:	0f 28 da                                        	movaps xmm3,xmm2
41ebb690:	0f 38 cb f9                                     	sha256rnds2 xmm7,xmm1,xmm0
41ebb694:	0f 38 cc e5                                     	sha256msg1 xmm4,xmm5
41ebb698:	66 0f 3a 0f de 04                               	palignr xmm3,xmm6,0x4
41ebb69e:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb6a3:	66 0f fe dc                                     	paddd  xmm3,xmm4
41ebb6a7:	0f 38 cb cf                                     	sha256rnds2 xmm1,xmm7,xmm0
41ebb6ab:	0f 28 05 90 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113c90
41ebb6b2:	0f 38 cd da                                     	sha256msg2 xmm3,xmm2
41ebb6b6:	66 0f fe c3                                     	paddd  xmm0,xmm3
41ebb6ba:	0f 29 4d f0                                     	movaps XMMWORD PTR [ebp-0x10],xmm1
41ebb6be:	0f 28 65 f0                                     	movaps xmm4,XMMWORD PTR [ebp-0x10]
41ebb6c2:	0f 38 cb f9                                     	sha256rnds2 xmm7,xmm1,xmm0
41ebb6c6:	0f 29 7d e0                                     	movaps XMMWORD PTR [ebp-0x20],xmm7
41ebb6ca:	0f 28 fb                                        	movaps xmm7,xmm3
41ebb6cd:	0f 28 4d e0                                     	movaps xmm1,XMMWORD PTR [ebp-0x20]
41ebb6d1:	0f 38 cc ee                                     	sha256msg1 xmm5,xmm6
41ebb6d5:	66 0f 3a 0f fa 04                               	palignr xmm7,xmm2,0x4
41ebb6db:	66 0f fe fd                                     	paddd  xmm7,xmm5
41ebb6df:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb6e4:	0f 38 cc f2                                     	sha256msg1 xmm6,xmm2
41ebb6e8:	0f 38 cd fb                                     	sha256msg2 xmm7,xmm3
41ebb6ec:	0f 38 cb e1                                     	sha256rnds2 xmm4,xmm1,xmm0
41ebb6f0:	0f 28 05 c0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113cc0
41ebb6f7:	66 0f fe c7                                     	paddd  xmm0,xmm7
41ebb6fb:	0f 38 cb cc                                     	sha256rnds2 xmm1,xmm4,xmm0
41ebb6ff:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb704:	0f 29 4d e0                                     	movaps XMMWORD PTR [ebp-0x20],xmm1
41ebb708:	0f 28 cf                                        	movaps xmm1,xmm7
41ebb70b:	66 0f 3a 0f cb 04                               	palignr xmm1,xmm3,0x4
41ebb711:	66 0f fe ce                                     	paddd  xmm1,xmm6
41ebb715:	0f 28 75 e0                                     	movaps xmm6,XMMWORD PTR [ebp-0x20]
41ebb719:	0f 38 cb e6                                     	sha256rnds2 xmm4,xmm6,xmm0
41ebb71d:	0f 28 05 10 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d10
41ebb724:	0f 38 cd cf                                     	sha256msg2 xmm1,xmm7
41ebb728:	66 0f fe c1                                     	paddd  xmm0,xmm1
41ebb72c:	0f 29 65 f0                                     	movaps XMMWORD PTR [ebp-0x10],xmm4
41ebb730:	0f 38 cb f4                                     	sha256rnds2 xmm6,xmm4,xmm0
41ebb734:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb739:	0f 28 e1                                        	movaps xmm4,xmm1
41ebb73c:	0f 38 cc d3                                     	sha256msg1 xmm2,xmm3
41ebb740:	66 0f 3a 0f e7 04                               	palignr xmm4,xmm7,0x4
41ebb746:	66 0f fe e2                                     	paddd  xmm4,xmm2
41ebb74a:	0f 28 55 f0                                     	movaps xmm2,XMMWORD PTR [ebp-0x10]
41ebb74e:	0f 38 cb d6                                     	sha256rnds2 xmm2,xmm6,xmm0
41ebb752:	0f 28 05 60 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d60
41ebb759:	0f 38 cd e1                                     	sha256msg2 xmm4,xmm1
41ebb75d:	66 0f fe c4                                     	paddd  xmm0,xmm4
41ebb761:	0f 28 ec                                        	movaps xmm5,xmm4
41ebb764:	0f 38 cb f2                                     	sha256rnds2 xmm6,xmm2,xmm0
41ebb768:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb76d:	0f 38 cb d6                                     	sha256rnds2 xmm2,xmm6,xmm0
41ebb771:	0f 28 05 80 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113c80
41ebb778:	66 0f 3a 0f e9 04                               	palignr xmm5,xmm1,0x4
41ebb77e:	0f 38 cc df                                     	sha256msg1 xmm3,xmm7
41ebb782:	66 0f fe eb                                     	paddd  xmm5,xmm3
41ebb786:	0f 38 cd ec                                     	sha256msg2 xmm5,xmm4
41ebb78a:	66 0f fe c5                                     	paddd  xmm0,xmm5
41ebb78e:	0f 28 dd                                        	movaps xmm3,xmm5
41ebb791:	0f 38 cb f2                                     	sha256rnds2 xmm6,xmm2,xmm0
41ebb795:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb79a:	0f 38 cb d6                                     	sha256rnds2 xmm2,xmm6,xmm0
41ebb79e:	0f 28 05 b0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113cb0
41ebb7a5:	0f 38 cc f9                                     	sha256msg1 xmm7,xmm1
41ebb7a9:	66 0f 3a 0f dc 04                               	palignr xmm3,xmm4,0x4
41ebb7af:	0f 38 cc cc                                     	sha256msg1 xmm1,xmm4
41ebb7b3:	66 0f fe df                                     	paddd  xmm3,xmm7
41ebb7b7:	0f 29 55 f0                                     	movaps XMMWORD PTR [ebp-0x10],xmm2
41ebb7bb:	0f 38 cd dd                                     	sha256msg2 xmm3,xmm5
41ebb7bf:	66 0f fe c3                                     	paddd  xmm0,xmm3
41ebb7c3:	0f 38 cb f2                                     	sha256rnds2 xmm6,xmm2,xmm0
41ebb7c7:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb7cc:	0f 28 d3                                        	movaps xmm2,xmm3
41ebb7cf:	66 0f 3a 0f d5 04                               	palignr xmm2,xmm5,0x4
41ebb7d5:	66 0f fe d1                                     	paddd  xmm2,xmm1
41ebb7d9:	0f 28 4d f0                                     	movaps xmm1,XMMWORD PTR [ebp-0x10]
41ebb7dd:	0f 38 cb ce                                     	sha256rnds2 xmm1,xmm6,xmm0
41ebb7e1:	0f 28 05 e0 3c 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113ce0
41ebb7e8:	0f 38 cd d3                                     	sha256msg2 xmm2,xmm3
41ebb7ec:	66 0f fe c2                                     	paddd  xmm0,xmm2
41ebb7f0:	0f 29 4d f0                                     	movaps XMMWORD PTR [ebp-0x10],xmm1
41ebb7f4:	0f 38 cb f1                                     	sha256rnds2 xmm6,xmm1,xmm0
41ebb7f8:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb7fd:	0f 28 ca                                        	movaps xmm1,xmm2
41ebb800:	0f 38 cc e5                                     	sha256msg1 xmm4,xmm5
41ebb804:	66 0f 3a 0f cb 04                               	palignr xmm1,xmm3,0x4
41ebb80a:	66 0f fe cc                                     	paddd  xmm1,xmm4
41ebb80e:	0f 28 65 f0                                     	movaps xmm4,XMMWORD PTR [ebp-0x10]
41ebb812:	0f 38 cb e6                                     	sha256rnds2 xmm4,xmm6,xmm0
41ebb816:	0f 28 05 00 3d 11 42                            	movaps xmm0,XMMWORD PTR ds:0x42113d00
41ebb81d:	0f 38 cd ca                                     	sha256msg2 xmm1,xmm2
41ebb821:	66 0f fe c1                                     	paddd  xmm0,xmm1
41ebb825:	0f 38 cb f4                                     	sha256rnds2 xmm6,xmm4,xmm0
41ebb829:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb82e:	0f 38 cb e6                                     	sha256rnds2 xmm4,xmm6,xmm0
41ebb832:	0f 28 c1                                        	movaps xmm0,xmm1
41ebb835:	66 0f 3a 0f c2 04                               	palignr xmm0,xmm2,0x4
41ebb83b:	0f 38 cc eb                                     	sha256msg1 xmm5,xmm3
41ebb83f:	66 0f fe c5                                     	paddd  xmm0,xmm5
41ebb843:	0f 38 cd c1                                     	sha256msg2 xmm0,xmm1
41ebb847:	66 0f fe 05 50 3d 11 42                         	paddd  xmm0,XMMWORD PTR ds:0x42113d50
41ebb84f:	0f 38 cb f4                                     	sha256rnds2 xmm6,xmm4,xmm0
41ebb853:	66 0f 70 c0 0e                                  	pshufd xmm0,xmm0,0xe
41ebb858:	0f 28 55 d0                                     	movaps xmm2,XMMWORD PTR [ebp-0x30]
41ebb85c:	8d 49 40                                        	lea    ecx,[ecx+0x40]
41ebb85f:	66 0f fe d6                                     	paddd  xmm2,xmm6
41ebb863:	0f 29 55 d0                                     	movaps XMMWORD PTR [ebp-0x30],xmm2
41ebb867:	0f 10 6d c0                                     	movups xmm5,XMMWORD PTR [ebp-0x40]
41ebb86b:	0f 38 cb e6                                     	sha256rnds2 xmm4,xmm6,xmm0
41ebb86f:	66 0f fe 65 b0                                  	paddd  xmm4,XMMWORD PTR [ebp-0x50]
41ebb874:	83 ea 01                                        	sub    edx,0x1
41ebb877:	0f 85 03 fd ff ff                               	jne    0x41ebb580
41ebb87d:	66 0f 70 4d d0 b1                               	pshufd xmm1,XMMWORD PTR [ebp-0x30],0xb1
41ebb883:	66 0f 70 d4 1b                                  	pshufd xmm2,xmm4,0x1b
41ebb888:	0f 28 c2                                        	movaps xmm0,xmm2
41ebb88b:	66 0f 3a 0e c1 f0                               	pblendw xmm0,xmm1,0xf0
41ebb891:	66 0f 3a 0f ca 08                               	palignr xmm1,xmm2,0x8
41ebb897:	0f 11 00                                        	movups XMMWORD PTR [eax],xmm0
41ebb89a:	0f 11 48 10                                     	movups XMMWORD PTR [eax+0x10],xmm1
41ebb89e:	8b e5                                           	mov    esp,ebp
41ebb8a0:	5d                                              	pop    ebp
41ebb8a1:	8b e3                                           	mov    esp,ebx
41ebb8a3:	5b                                              	pop    ebx
41ebb8a4:	c3                                              	ret
```
