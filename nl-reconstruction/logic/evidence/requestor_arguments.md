# requestor_arguments

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## prepareTemporaryArgument · 0x415e96c0

Ghidra L1983–4198

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_415e96c0(int *param_1)

{
  undefined ***********pppppppppppuVar1;
  undefined8 uVar2;
  void *pvVar3;
  char cVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined ***********pppppppppppuVar7;
  undefined ***********pppppppppppuVar8;
  undefined ************ppppppppppppuVar9;
  size_t sVar10;
  undefined4 *******pppppppuVar11;
  undefined *************pppppppppppppuVar12;
  undefined ************ppppppppppppuVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  int *unaff_FS_OFFSET;
  longlong lVar17;
  ulonglong uVar18;
  undefined ***********local_5d0;
  undefined4 ******ppppppuStack_5cc;
  undefined4 uStack_5c8;
  undefined4 uStack_5c4;
  int local_5c0;
  uint local_5bc;
  uint local_5b8;
  undefined ***********local_5b4 [4];
  int iStack_5a4;
  undefined8 local_5a0;
  undefined4 uStack_598;
  undefined4 uStack_594;
  undefined4 local_590;
  undefined4 uStack_58c;
  undefined4 uStack_588;
  undefined4 uStack_584;
  uint local_580;
  uint uStack_57c;
  void *apvStack_578 [6];
  undefined4 local_560;
  undefined4 uStack_55c;
  undefined4 uStack_558;
  undefined4 uStack_554;
  undefined4 local_550;
  undefined4 uStack_54c;
  undefined4 uStack_548;
  undefined4 uStack_544;
  undefined **local_540;
  undefined4 uStack_53c;
  undefined4 uStack_538;
  undefined4 uStack_534;
  undefined ************local_4f0;
  undefined4 uStack_4ec;
  undefined4 uStack_4e8;
  undefined4 uStack_4e4;
  int local_4e0;
  uint uStack_4dc;
  undefined ***********local_4d0;
  uint uStack_4cc;
  undefined4 uStack_4c8;
  undefined4 uStack_4c4;
  undefined8 local_4c0;
  undefined ***********local_4b4;
  undefined ***********local_4b0;
  undefined4 uStack_4ac;
  undefined4 uStack_4a8;
  undefined4 uStack_4a4;
  uint local_4a0;
  uint uStack_49c;
  undefined4 uStack_498;
  undefined4 uStack_494;
  undefined4 local_490;
  undefined4 uStack_48c;
  undefined4 uStack_488;
  undefined4 uStack_484;
  undefined4 local_480;
  undefined4 uStack_47c;
  undefined4 uStack_478;
  undefined4 uStack_474;
  undefined4 local_470;
  undefined4 uStack_46c;
  undefined4 uStack_468;
  undefined4 uStack_464;
  undefined4 local_460;
  undefined4 uStack_45c;
  undefined4 uStack_458;
  undefined4 uStack_454;
  undefined4 local_450;
  undefined4 uStack_44c;
  undefined4 uStack_448;
  undefined4 uStack_444;
  undefined4 local_440;
  undefined4 uStack_43c;
  undefined4 uStack_438;
  undefined4 uStack_434;
  undefined ************local_424;
  undefined ************local_420;
  undefined ***********pppppppppppuStack_41c;
  undefined ***********pppppppppppuStack_418;
  undefined ***********pppppppppppuStack_414;
  undefined8 local_410;
  undefined ************local_404;
  undefined ************local_400;
  undefined4 *****pppppuStack_3fc;
  undefined4 *****pppppuStack_3f8;
  undefined4 *****pppppuStack_3f4;
  undefined8 local_3f0;
  undefined4 local_3e0;
  undefined4 uStack_3dc;
  undefined4 uStack_3d8;
  undefined4 uStack_3d4;
  undefined ***********local_3d0;
  undefined **********ppppppppppuStack_3cc;
  undefined **********ppppppppppuStack_3c8;
  undefined **********ppppppppppuStack_3c4;
  undefined8 local_3c0;
  undefined **********local_3b0 [4];
  undefined ***********local_3a0;
  undefined **********ppppppppppuStack_39c;
  undefined **********ppppppppppuStack_398;
  undefined **********ppppppppppuStack_394;
  undefined8 local_390;
  undefined ***********local_380;
  undefined4 uStack_37c;
  undefined4 uStack_378;
  undefined4 uStack_374;
  undefined4 local_370;
  undefined4 uStack_36c;
  undefined4 uStack_368;
  undefined4 uStack_364;
  undefined4 *local_360;
  undefined4 local_35c;
  undefined ***********local_354;
  undefined ***********local_350;
  undefined **********ppppppppppuStack_34c;
  undefined **********ppppppppppuStack_348;
  undefined **********ppppppppppuStack_344;
  undefined8 local_340;
  undefined4 ******local_338 [4];
  int local_328;
  uint uStack_324;
  undefined4 local_320;
  undefined4 uStack_31c;
  undefined4 uStack_318;
  undefined4 uStack_314;
  undefined ***********local_310;
  undefined **********ppppppppppuStack_30c;
  undefined **********ppppppppppuStack_308;
  undefined **********ppppppppppuStack_304;
  undefined8 local_300;
  undefined ***********local_2f0;
  undefined **********ppppppppppuStack_2ec;
  undefined **********ppppppppppuStack_2e8;
  undefined **********ppppppppppuStack_2e4;
  undefined8 local_2e0;
  undefined ***********local_2d0;
  undefined **********ppppppppppuStack_2cc;
  undefined **********ppppppppppuStack_2c8;
  undefined **********ppppppppppuStack_2c4;
  undefined8 local_2c0;
  undefined ***********local_2b0;
  undefined **********ppppppppppuStack_2ac;
  undefined **********ppppppppppuStack_2a8;
  undefined **********ppppppppppuStack_2a4;
  undefined8 local_2a0;
  undefined ***********local_290;
  undefined4 uStack_28c;
  undefined4 uStack_288;
  undefined4 uStack_284;
  int local_280;
  uint uStack_27c;
  undefined **********local_270 [7];
  undefined ***********local_254;
  undefined **********local_250;
  undefined **********ppppppppppuStack_24c;
  undefined **********ppppppppppuStack_248;
  undefined **********ppppppppppuStack_244;
  undefined8 local_240;
  undefined4 ******local_234 [4];
  undefined4 local_224;
  uint local_220;
  undefined ********local_21c;
  undefined4 ******local_218 [4];
  undefined4 local_208;
  uint local_204;
  undefined4 local_200;
  undefined4 uStack_1fc;
  undefined4 uStack_1f8;
  undefined4 uStack_1f4;
  undefined4 local_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  int local_1d8;
  undefined1 uStack_1d4;
  undefined1 uStack_1d3;
  undefined2 uStack_1d2;
  undefined4 local_1d0;
  undefined4 uStack_1cc;
  undefined4 uStack_1c8;
  undefined4 uStack_1c4;
  undefined4 local_1c0;
  undefined2 uStack_1bc;
  undefined2 uStack_1ba;
  uint local_1b8 [4];
  undefined4 local_1a8;
  uint local_1a4;
  uint local_1a0 [4];
  undefined4 local_190;
  uint local_18c;
  int local_178 [5];
  uint auStack_164 [39];
  undefined1 local_c8 [160];
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_5d0;
  pppppppppppuVar8 = (undefined ***********)&local_5d0;
  local_18 = 0xffffffff;
  local_1c = &LAB_415f1190;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  pppppppppppuVar7 = (undefined ***********)*param_1;
  if (pppppppppppuVar7[3] == (undefined **********)DAT_425088ec) goto LAB_415efd0f;
  local_4b4 = (undefined ***********)*pppppppppppuVar7;
  DAT_425088ec = (undefined ******)pppppppppppuVar7[3];
  FUN_41412db0(1);
  local_18 = 2;
  local_5b4[0] = pppppppppppuVar7;
  FUN_41412db0(1);
  local_18 = 3;
  FUN_41bc0b80();
  if (local_21c == (undefined ********)0x0) {
    local_21c = DAT_42501908;
  }
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  uStack_58c = 0xb1d43513;
  local_590 = 0x858f7b3d;
  uStack_584 = 0x7d2991fa;
  uStack_588 = 0xbaaa20a;
  uStack_57c = 0xff32fab5;
  local_580 = 0xd5fee557;
  apvStack_578[1] = (void *)0xe6082c94;
  apvStack_578[0] = (void *)0x61302cdc;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x6576654e;
  uStack_4ac = 0x736f6c72;
  uStack_4a8 = 0x61682065;
  uStack_4a4 = 0x65622073;
  local_4a0 = 0x73206e65;
  uStack_49c = 0x70706f74;
  uStack_498 = 0x64206465;
  uStack_494 = 0x74206575;
  local_490 = 0x2061206f;
  uStack_48c = 0x61746166;
  uStack_488 = 0x7265206c;
  uStack_484 = 0x2e726f72;
  local_480 = 0;
  uStack_47c = 0;
  uStack_478 = 0;
  uStack_474 = 0;
  local_18 = 4;
  local_254 = local_5d0;
  uVar5 = FUN_412ff910();
  uVar5 = FUN_412cfbe0(uVar5);
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  uStack_58c = 0xb1d43513;
  local_590 = 0x858f7b3d;
  uStack_584 = 0x7d2991fa;
  uStack_588 = 0xbaaa20a;
  uStack_57c = 0xff32fab5;
  local_580 = 0xd5fee557;
  apvStack_578[1] = (void *)0xe6082c94;
  apvStack_578[0] = (void *)0x61302cdc;
  apvStack_578[3] = (void *)0x50a8f16f;
  apvStack_578[2] = (void *)0x3429d201;
  apvStack_578[5] = &DAT_816e4656;
  apvStack_578[4] = (void *)0x8d3f18de;
  uStack_55c = 0x2f59ca1;
  local_560 = 0x50e4b9cb;
  uStack_554 = 0x80083960;
  uStack_558 = 0xe597d090;
  uStack_54c = 0x323a01db;
  local_550 = 0x265bc065;
  uStack_544 = 0x283ddc42;
  uStack_548 = 0x40ca1012;
  uStack_53c = 0xcbdae97d;
  local_540 = (undefined **)0x8f6a4bff;
  uStack_534 = 0x487ac9c;
  uStack_538 = 0xac074004;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x74206649;
  uStack_4ac = 0x20736968;
  uStack_4a8 = 0x74207369;
  uStack_4a4 = 0x66206568;
  local_4a0 = 0x74737269;
  uStack_49c = 0x6d697420;
  uStack_498 = 0x6f792065;
  uStack_494 = 0x65762775;
  local_490 = 0x65657320;
  uStack_48c = 0x6874206e;
  uStack_488 = 0x65207369;
  uStack_484 = 0x726f7272;
  local_480 = 0x73656d20;
  uStack_47c = 0x65676173;
  uStack_478 = 0x6572202c;
  uStack_474 = 0x72617473;
  local_470 = 0x654e2074;
  uStack_46c = 0x6c726576;
  uStack_468 = 0x2e65736f;
  uStack_464 = 0x20664920;
  local_460 = 0x73696874;
  uStack_45c = 0x73656d20;
  uStack_458 = 0x65676173;
  uStack_454 = 0x70706120;
  local_450 = 0x73726165;
  uStack_44c = 0x61676120;
  uStack_448 = 0x202c6e69;
  uStack_444 = 0x6c6c6f66;
  local_440 = 0x7420776f;
  uStack_43c = 0x65736568;
  uStack_438 = 0x65747320;
  uStack_434 = 0x3a7370;
  uVar5 = FUN_412ff910();
  uVar5 = FUN_412cfbe0(uVar5);
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  uStack_58c = 0xb1d43513;
  local_590 = 0x858f7b3d;
  uStack_584 = 0x7d2991fa;
  uStack_588 = 0xbaaa20a;
  uStack_57c = 0xff32fab5;
  local_580 = 0xd5fee557;
  apvStack_578[1] = (void *)0xe6082c94;
  apvStack_578[0] = (void *)0x61302cdc;
  apvStack_578[3] = (void *)0x50a8f16f;
  apvStack_578[2] = (void *)0x3429d201;
  apvStack_578[5] = &DAT_816e4656;
  apvStack_578[4] = (void *)0x8d3f18de;
  uStack_55c = 0x2f59ca1;
  local_560 = 0x50e4b9cb;
  uStack_554 = 0x80083960;
  uStack_558 = 0xe597d090;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x61736944;
  uStack_4ac = 0x20656c62;
  uStack_4a8 = 0x20796e61;
  uStack_4a4 = 0x6c77656e;
  local_4a0 = 0x6f642079;
  uStack_49c = 0x6f6c6e77;
  uStack_498 = 0x64656461;
  uStack_494 = 0x61754c20;
  local_490 = 0x72637320;
  uStack_48c = 0x73747069;
  uStack_488 = 0x6649202e;
  uStack_484 = 0x6f727020;
  local_480 = 0x6d656c62;
  uStack_47c = 0x6f632073;
  uStack_478 = 0x6e69746e;
  uStack_474 = 0x202c6575;
  local_470 = 0x20797274;
  uStack_46c = 0x75206f74;
  uStack_468 = 0x61206573;
  uStack_464 = 0x68746f6e;
  local_460 = 0x63207265;
  uStack_45c = 0x69666e6f;
  uStack_458 = 0x2e67;
  uStack_454 = 0;
  uVar5 = FUN_412ff910();
  uVar5 = FUN_412cfbe0(uVar5);
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  uStack_58c = 0xb1d43513;
  local_590 = 0x858f7b3d;
  uStack_584 = 0x7d2991fa;
  uStack_588 = 0xbaaa20a;
  uStack_57c = 0xff32fab5;
  local_580 = 0xd5fee557;
  apvStack_578[1] = (void *)0xe6082c94;
  apvStack_578[0] = (void *)0x61302cdc;
  apvStack_578[3] = (void *)0x50a8f16f;
  apvStack_578[2] = (void *)0x3429d201;
  apvStack_578[5] = &DAT_816e4656;
  apvStack_578[4] = (void *)0x8d3f18de;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x6e206649;
  uStack_4ac = 0x6968746f;
  uStack_4a8 = 0x6820676e;
  uStack_4a4 = 0x73706c65;
  local_4a0 = 0x6c70202c;
  uStack_49c = 0x65736165;
  uStack_498 = 0x6e6f6320;
  uStack_494 = 0x74636174;
  local_490 = 0x76654e20;
  uStack_48c = 0x6f6c7265;
  uStack_488 = 0x53206573;
  uStack_484 = 0x6f707075;
  local_480 = 0x76207472;
  uStack_47c = 0x74206169;
  uStack_478 = 0x656b6369;
  uStack_474 = 0x73207374;
  local_470 = 0x69746365;
  uStack_46c = 0x2e6e6f;
  uStack_468 = 0;
  uStack_464 = 0;
  uVar5 = FUN_412ff910();
  uVar5 = FUN_412cfbe0(uVar5);
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x68636554;
  uStack_4ac = 0x6163696e;
  uStack_4a8 = 0x6e69206c;
  uStack_4a4 = 0x6d726f66;
  local_4a0 = 0x6f697461;
  uStack_49c = 0x3a6e;
  uStack_498 = 0;
  uStack_494 = 0;
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x6c697542;
  uStack_4ac = 0x79742064;
  uStack_4a8 = 0x203a6570;
  uStack_4a4 = 0;
  FUN_412ff910();
  local_5b4[1] = (undefined ***********)0x0;
  FUN_415e8b60(0);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4d0 = (undefined ***********)(local_5b4 + 1);
  uStack_4cc = 0;
  local_5d0 = (undefined ***********)0x75622820;
  ppppppuStack_5cc = (undefined4 ******)0x20746c69;
  uStack_5c8 = 0x206e6f;
  uStack_5c4 = 0;
  local_424 = &local_5d0;
  FUN_412ff910();
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4d0 = (undefined ***********)0x206c754a;
  uStack_4cc = 0x32203431;
  uStack_4c8 = 0x343230;
  uStack_4c4 = 0;
  local_404 = &local_4d0;
  FUN_412ff910();
  FUN_412ff910();
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_420 = local_5b4 + 1;
  pppppppppppuStack_41c = (undefined ***********)0x0;
  local_4f0 = (undefined ************)0x353a3030;
  uStack_4ec = 0x38303a37;
  uStack_4e8 = 0;
  uStack_4e4 = 0;
  FUN_412ff910();
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x6f727245;
  uStack_4ac = 0x6f632072;
  uStack_4a8 = 0x203a6564;
  uStack_4a4 = 0x7830;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*local_5b4[0]);
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x72646441;
  uStack_4ac = 0x3a737365;
  uStack_4a8 = 0x783020;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  FUN_415e90d0(local_5b4[0][3]);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4d0 = (undefined ***********)(local_5b4 + 1);
  uStack_4cc = 0;
  local_5d0 = (undefined ***********)0x2820;
  ppppppuStack_5cc = (undefined4 ******)0x0;
  uStack_5c8 = 0;
  uStack_5c4 = 0;
  uVar5 = FUN_412ff910();
  pppppppuVar11 = local_218;
  if (0xf < local_204) {
    pppppppuVar11 = (undefined4 *******)local_218[0];
  }
  FUN_4133b4a0(uVar5,pppppppuVar11,local_208);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4d0 = (undefined ***********)0x7830202b;
  uStack_4cc = 0;
  uStack_4c8 = 0;
  uStack_4c4 = 0;
  FUN_412ff910();
  FUN_415e8b60((int)local_5b4[0][3] - (int)local_21c);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_420 = local_5b4 + 1;
  pppppppppppuStack_41c = (undefined ***********)0x0;
  local_4f0 = (undefined ************)0x29;
  uStack_4ec = 0;
  uStack_4e8 = 0;
  uStack_4e4 = 0;
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x6c697542;
  uStack_4ac = 0x6e6f2074;
  uStack_4a8 = 0x20;
  uStack_4a4 = 0;
  FUN_412ff910();
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4d0 = (undefined ***********)(local_5b4 + 1);
  uStack_4cc = 0;
  local_5d0 = (undefined ***********)0x206c754a;
  ppppppuStack_5cc = (undefined4 ******)0x32203431;
  uStack_5c8 = 0x343230;
  uStack_5c4 = 0;
  FUN_412ff910();
  FUN_412ff910();
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4d0 = (undefined ***********)0x353a3030;
  uStack_4cc = 0x38303a37;
  uStack_4c8 = 0;
  uStack_4c4 = 0;
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x65646f43;
  uStack_4ac = 0x203d20;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  FUN_415e8b60(local_4b4);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4d0 = (undefined ***********)(local_5b4 + 1);
  uStack_4cc = 0;
  local_5d0 = (undefined ***********)0x64644120;
  ppppppuStack_5cc = (undefined4 ******)0x73736572;
  uStack_5c8 = 0x203d20;
  uStack_5c4 = 0;
  FUN_412ff910();
  FUN_415e90d0(local_5b4[0][3]);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4d0 = (undefined ***********)0x2820;
  uStack_4cc = 0;
  uStack_4c8 = 0;
  uStack_4c4 = 0;
  uVar5 = FUN_412ff910();
  pppppppuVar11 = local_218;
  if (0xf < local_204) {
    pppppppuVar11 = (undefined4 *******)local_218[0];
  }
  FUN_4133b4a0(uVar5,pppppppuVar11,local_208);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_420 = local_5b4 + 1;
  pppppppppppuStack_41c = (undefined ***********)0x0;
  local_4f0 = (undefined ************)0x2b;
  uStack_4ec = 0;
  uStack_4e8 = 0;
  uStack_4e4 = 0;
  FUN_412ff910();
  FUN_415e8b60((int)local_5b4[0][3] - (int)local_21c);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_400 = local_5b4 + 1;
  pppppuStack_3fc = (undefined4 ******)0x0;
  local_420 = (undefined ************)0x29;
  pppppppppppuStack_41c = (undefined ***********)0x0;
  pppppppppppuStack_418 = (undefined ***********)0x0;
  pppppppppppuStack_414 = (undefined ***********)0x0;
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  if (local_4b4 == (undefined ***********)0xc0000005) {
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_5d0 = (undefined ***********)0x65747441;
    ppppppuStack_5cc = (undefined4 ******)0x2074706d;
    uStack_5c8 = 0x206f74;
    uStack_5c4 = 0;
    FUN_412ff910();
    if (local_5b4[0][5] == (undefined **********)0x0) {
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xb3860a8b;
    }
    else {
      local_5b4[2] = (undefined ***********)0xba5a72e2;
      local_5b4[1] = (undefined ***********)0xa38e1d8e;
    }
    pppppppppppuVar1 = local_5b4[2];
    pppppppppppuVar7 = local_5b4[1];
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_4d0 = (undefined ***********)((uint)pppppppppppuVar7 ^ 0xd7e76ff9);
    uStack_4cc = (uint)pppppppppppuVar1 ^ 0xba5a7287;
    uStack_4c8 = 0;
    uStack_4c4 = 0;
    FUN_412ff910();
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_5a0 = 0x8ca67db9f00ef763;
    uStack_594 = 0xabfe8b18;
    uStack_598 = 0xfd497a08;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_4b0 = (undefined ***********)0x74616420;
    uStack_4ac = 0x74612061;
    uStack_4a8 = 0x64646120;
    uStack_4a4 = 0x73736572;
    local_4a0 = 0x20;
    uStack_49c = 0;
    uStack_498 = 0;
    uStack_494 = 0;
    FUN_412ff910();
    uVar5 = FUN_415e8b60(local_5b4[0][6]);
    FUN_412cfbe0(uVar5);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_5d0 = (undefined ***********)0x65747441;
    ppppppuStack_5cc = (undefined4 ******)0x2074706d;
    uStack_5c8 = 0x206f74;
    uStack_5c4 = 0;
    FUN_412ff910();
    if (local_5b4[0][5] == (undefined **********)0x0) {
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xb3860a8b;
    }
    else {
      local_5b4[2] = (undefined ***********)0xba5a72e2;
      local_5b4[1] = (undefined ***********)0xa38e1d8e;
    }
    pppppppppppuVar1 = local_5b4[2];
    pppppppppppuVar7 = local_5b4[1];
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_4d0 = (undefined ***********)((uint)pppppppppppuVar7 ^ 0xd7e76ff9);
    uStack_4cc = (uint)pppppppppppuVar1 ^ 0xba5a7287;
    uStack_4c8 = 0;
    uStack_4c4 = 0;
    FUN_412ff910();
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_5a0 = 0x8ca67db9f00ef763;
    uStack_594 = 0xabfe8b18;
    uStack_598 = 0xfd497a08;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_4b0 = (undefined ***********)0x74616420;
    uStack_4ac = 0x74612061;
    uStack_4a8 = 0x64646120;
    uStack_4a4 = 0x73736572;
    local_4a0 = 0x783020;
    uStack_49c = 0;
    uStack_498 = 0;
    uStack_494 = 0;
    FUN_412ff910();
    uVar5 = FUN_415e8b60(local_5b4[0][6]);
    FUN_412cfbe0(uVar5);
  }
  else {
    pppppppppppuVar7 = (undefined ***********)0x0;
    while (pppppppppppuVar7 < (undefined ***********)0xf) {
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xd7e76ff9;
      iStack_5a4 = 0x4066ccae;
      local_5b4[3] = (undefined ***********)0x2d725d76;
      local_5d0 = (undefined ***********)(local_5b4 + 1);
      ppppppuStack_5cc = (undefined4 ******)0x0;
      local_4b0 = (undefined ***********)0x61726150;
      uStack_4ac = 0x6574656d;
      uStack_4a8 = 0x2072;
      uStack_4a4 = 0;
      local_4b4 = pppppppppppuVar7;
      FUN_412ff910();
      FUN_41417e70(local_4b4);
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xd7e76ff9;
      iStack_5a4 = 0x4066ccae;
      local_5b4[3] = (undefined ***********)0x2d725d76;
      local_4d0 = (undefined ***********)(local_5b4 + 1);
      uStack_4cc = 0;
      local_5d0 = (undefined ***********)0x3a;
      ppppppuStack_5cc = (undefined4 ******)0x0;
      uStack_5c8 = 0;
      uStack_5c4 = 0;
      FUN_412ff910();
      uVar5 = FUN_415e8b60(local_5b4[0][(int)local_4b4 + 5]);
      FUN_412cfbe0(uVar5);
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xd7e76ff9;
      iStack_5a4 = 0x4066ccae;
      local_5b4[3] = (undefined ***********)0x2d725d76;
      local_5d0 = (undefined ***********)(local_5b4 + 1);
      ppppppuStack_5cc = (undefined4 ******)0x0;
      local_4b0 = (undefined ***********)0x61726150;
      uStack_4ac = 0x6574656d;
      uStack_4a8 = 0x2072;
      uStack_4a4 = 0;
      FUN_412ff910();
      FUN_41417e70(local_4b4);
      local_5b4[2] = (undefined ***********)0xba5a7287;
      local_5b4[1] = (undefined ***********)0xd7e76ff9;
      iStack_5a4 = 0x4066ccae;
      local_5b4[3] = (undefined ***********)0x2d725d76;
      local_4d0 = (undefined ***********)(local_5b4 + 1);
      uStack_4cc = 0;
      local_5d0 = (undefined ***********)0x3a;
      ppppppuStack_5cc = (undefined4 ******)0x0;
      uStack_5c8 = 0;
      uStack_5c4 = 0;
      FUN_412ff910();
      uVar5 = FUN_415e8b60(local_5b4[0][(int)local_4b4 + 5]);
      FUN_412cfbe0(uVar5);
      pppppppppppuVar7 = (undefined ***********)((int)local_4b4 + 1);
    }
  }
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d20484c;
  uStack_4ac = 0x20;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x200;
  FUN_415e8b60(DAT_425084e0);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4d0 = (undefined ***********)(local_5b4 + 1);
  uStack_4cc = 0;
  local_5d0 = (undefined ***********)0x207c20;
  ppppppuStack_5cc = (undefined4 ******)0x0;
  uStack_5c8 = 0;
  uStack_5c4 = 0;
  FUN_412ff910();
  FUN_415e8b60(DAT_42508504);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4d0 = (undefined ***********)0x207c20;
  uStack_4cc = 0;
  uStack_4c8 = 0;
  uStack_4c4 = 0;
  FUN_412ff910();
  uVar5 = FUN_415e8b60(DAT_425088d4);
  FUN_412cfbe0(uVar5);
  FUN_415f0b40();
  FUN_412cfbe0(local_178);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 *******)0x0;
  local_4b0 = (undefined ***********)0x20746572;
  uStack_4ac = 0x72646461;
  uStack_4a8 = 0x3a;
  uStack_4a4 = 0;
  uVar5 = FUN_412ff910();
  FUN_412cfbe0(uVar5);
  cVar4 = FUN_41bc2430(*(int *)(param_1[1] + 0xb4) + 4);
  if (cVar4 == '\0') {
    local_4b4 = *(undefined ************)(*(int *)(param_1[1] + 0xb4) + 4);
    FUN_41bc0b80();
    if (local_5d0 == (undefined ***********)0x0) {
      local_5d0 = (undefined ***********)DAT_42501908;
    }
    *(uint *)((int)auStack_164 + *(int *)(local_178[0] + 4)) =
         *(uint *)((int)auStack_164 + *(int *)(local_178[0] + 4)) & 0xfffff1ff | 0x800;
    local_18 = 5;
    FUN_415e90d0(local_4b4);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4d0 = (undefined ***********)(local_5b4 + 1);
    uStack_4cc = 0;
    local_4b0 = (undefined ***********)0x2820;
    uStack_4ac = 0;
    uStack_4a8 = 0;
    uStack_4a4 = 0;
    uVar5 = FUN_412ff910();
    pppppppuVar11 = &ppppppuStack_5cc;
    if (0xf < local_5b8) {
      pppppppuVar11 = (undefined4 *******)ppppppuStack_5cc;
    }
    FUN_4133b4a0(uVar5,pppppppuVar11,local_5bc);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_4d0 = (undefined ***********)0x2b;
    uStack_4cc = 0;
    uStack_4c8 = 0;
    uStack_4c4 = 0;
    FUN_412ff910();
    FUN_415e8b60((int)local_4b4 - (int)local_5d0);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_420 = local_5b4 + 1;
    pppppppppppuStack_41c = (undefined ***********)0x0;
    local_4f0 = (undefined ************)0x29;
    uStack_4ec = 0;
    uStack_4e8 = 0;
    uStack_4e4 = 0;
    uVar5 = FUN_412ff910();
    FUN_412cfbe0(uVar5);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_5a0 = 0x8ca67db9f00ef763;
    uStack_594 = 0xabfe8b18;
    uStack_598 = 0xfd497a08;
    local_4d0 = (undefined ***********)(local_5b4 + 1);
    uStack_4cc = 0;
    local_4b0 = (undefined ***********)0x75746552;
    uStack_4ac = 0x61206e72;
    uStack_4a8 = 0x65726464;
    uStack_4a4 = 0x203a7373;
    local_4a0 = 0x7830;
    uStack_49c = 0;
    uStack_498 = 0;
    uStack_494 = 0;
    piVar6 = (int *)FUN_412ff910();
    *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
         *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
    FUN_415e90d0(local_4b4);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_4d0 = (undefined ***********)0x2820;
    uStack_4cc = 0;
    uStack_4c8 = 0;
    uStack_4c4 = 0;
    uVar5 = FUN_412ff910();
    pppppppuVar11 = &ppppppuStack_5cc;
    if (0xf < local_5b8) {
      pppppppuVar11 = (undefined4 *******)ppppppuStack_5cc;
    }
    FUN_4133b4a0(uVar5,pppppppuVar11,local_5bc);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_420 = local_5b4 + 1;
    pppppppppppuStack_41c = (undefined ***********)0x0;
    local_4f0 = (undefined ************)0x7830202b;
    uStack_4ec = 0;
    uStack_4e8 = 0;
    uStack_4e4 = 0;
    piVar6 = (int *)FUN_412ff910();
    *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
         *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
    FUN_415e8b60((int)local_4b4 - (int)local_5d0);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_400 = local_5b4 + 1;
    pppppuStack_3fc = (undefined4 ******)0x0;
    local_420 = (undefined ************)0x29;
    pppppppppppuStack_41c = (undefined ***********)0x0;
    pppppppppppuStack_418 = (undefined ***********)0x0;
    pppppppppppuStack_414 = (undefined ***********)0x0;
    uVar5 = FUN_412ff910();
    FUN_412cfbe0(uVar5);
    FUN_415f0b40();
    FUN_412cfbe0(local_178);
    if (0xf < local_5b8) {
      if ((0xfff < local_5b8 + 1) &&
         (0x1f < (uint)((int)ppppppuStack_5cc + (-4 - (int)ppppppuStack_5cc[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
  }
  else {
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_5d0 = (undefined ***********)(local_5b4 + 1);
    ppppppuStack_5cc = (undefined4 ******)0x0;
    local_4b0 = (undefined ***********)0x6c696166;
    uStack_4ac = 0x2e2e6465;
    uStack_4a8 = 0x2e;
    uStack_4a4 = 0;
    uVar5 = FUN_412ff910();
    FUN_412cfbe0(uVar5);
  }
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d707365;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  local_18 = 4;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xc4));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d696465;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0x9c));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d697365;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa0));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d786265;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa4));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d786465;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa8));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d786365;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xac));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d786165;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xb0));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x3d706265;
  uStack_4ac = 0;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xb4));
  FUN_412cfbe0(uVar5);
  FUN_412cfbe0(local_c8);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20505345;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xc4));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20494445;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0x9c));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20495345;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa0));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20584245;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa4));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20584445;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xa8));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20584345;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xac));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 ******)0x0;
  local_4b0 = (undefined ***********)0x20584145;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xb0));
  FUN_412cfbe0(uVar5);
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5d0 = (undefined ***********)(local_5b4 + 1);
  ppppppuStack_5cc = (undefined4 *******)0x0;
  local_4b0 = (undefined ***********)0x20504245;
  uStack_4ac = 0x7830203d;
  uStack_4a8 = 0;
  uStack_4a4 = 0;
  piVar6 = (int *)FUN_412ff910();
  *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) =
       *(uint *)((int)piVar6 + *(int *)(*piVar6 + 4) + 0x14) & 0xfffff1ff | 0x800;
  uVar5 = FUN_415e8b60(*(undefined4 *)(param_1[1] + 0xb4));
  FUN_412cfbe0(uVar5);
  FUN_415f13e0();
  local_4d0 = (undefined ***********)0x0;
  uStack_4cc = 0;
  uStack_4c8 = 0;
  uStack_4c4 = 0;
  local_4c0 = 0xf00000000;
  if (local_5c0 == 0) {
LAB_415ed7f3:
    local_18 = 6;
    local_404 = (undefined ************)Requestor_Instance();
    local_5b4[2] = (undefined ***********)0xba5a7287;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_2f0 = (undefined ***********)0x303d6126;
    ppppppppppuStack_2ec = (undefined **********)0x0;
    ppppppppppuStack_2e8 = (undefined **********)0x0;
    ppppppppppuStack_2e4 = (undefined **********)0x0;
    local_5b4[1] = (undefined ***********)0x0;
    FUN_412bc730();
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b4 = (undefined ***********)(local_5b4 + 1);
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_310 = (undefined ***********)0x69756226;
    ppppppppppuStack_30c = (undefined **********)0x3d646c;
    ppppppppppuStack_308 = (undefined **********)0x0;
    ppppppppppuStack_304 = (undefined **********)0x0;
    local_18 = 9;
    local_5b4[0] = (undefined ***********)Requestor_Instance();
    FUN_4140f9b0(local_234);
    pppppppuVar11 = local_234;
    if (0xf < local_220) {
      pppppppuVar11 = (undefined4 *******)local_234[0];
    }
    local_18 = 10;
    (*(code *)(*local_5b4[0])[4])(local_338,pppppppuVar11,local_224);
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    local_290 = (undefined ***********)0x6e6f6326;
    uStack_28c = 0x3d74;
    uStack_288 = 0;
    uStack_284 = 0;
    local_3e0 = 0x6f677363;
    uStack_3dc = 0;
    uStack_3d8 = 0;
    uStack_3d4 = 0;
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    uStack_4ac = 0;
    local_370 = 0x65686326;
    uStack_36c = 0x3d7461;
    uStack_368 = 0;
    uStack_364 = 0;
    local_18 = 0xb;
    FUN_41bc55a0();
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4b0 = (undefined ***********)(local_5b4 + 1);
    uStack_4ac = 0;
    local_3b0[0] = (undefined **********)0x656b6f74;
    local_3b0[1] = (undefined **********)0x3d6e;
    local_3b0[2] = (undefined **********)0x0;
    local_3b0[3] = (undefined **********)0x0;
    ppppppppppppuVar9 = (undefined ************)_strlen((char *)local_3b0);
    iVar16 = (int)local_2c0;
    if ((undefined ************)(local_2c0._4_4_ - (int)local_2c0) < ppppppppppppuVar9) {
      local_18 = 0xc;
      ppppppppppppuVar9 =
           (undefined ************)
           FUN_412ccbf0(ppppppppppppuVar9,(uint)local_5b4[1] & 0xff,0,local_3b0,ppppppppppppuVar9);
    }
    else {
      local_2c0 = CONCAT44(local_2c0._4_4_,(int)local_2c0 + (int)ppppppppppppuVar9);
      local_5b4[0] = (undefined ***********)&local_2d0;
      if (0xf < local_2c0._4_4_) {
        local_5b4[0] = local_2d0;
      }
      local_354 = (undefined ***********)((int)local_3b0 + (int)ppppppppppppuVar9);
      local_424 = ppppppppppppuVar9;
      if ((local_5b4[0] < local_354) &&
         (local_3b0 <= (undefined ***********)((int)local_5b4[0] + iVar16))) {
        local_424 = (undefined ************)0x0;
        ppppppppppppuVar13 = (undefined ************)((int)local_5b4[0] - (int)local_3b0);
        if (local_3b0 <= local_5b4[0] && ppppppppppppuVar13 != (undefined ************)0x0) {
          local_424 = ppppppppppppuVar13;
        }
      }
      FUN_4200c9a0((int)local_5b4[0] + (int)ppppppppppppuVar9,local_5b4[0]);
      ppppppppppppuVar9 = local_424;
      FUN_4200c9a0(local_5b4[0],local_3b0);
      FUN_4200c9a0((int)local_5b4[0] + (int)ppppppppppppuVar9,
                   (int)local_354 + (int)ppppppppppppuVar9);
      ppppppppppppuVar9 = &local_2d0;
    }
    local_2a0 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_2b0 = *ppppppppppppuVar9;
    ppppppppppuStack_2ac = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_2a8 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_2a4 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_370);
    iVar16 = (int)local_2a0;
    if (local_2a0._4_4_ - (int)local_2a0 < sVar10) {
      local_18 = 0xd;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_370,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_2a0;
      local_2a0 = CONCAT44(local_2a0._4_4_,iVar14);
      ppppppppppppuVar9 = &local_2b0;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_2a0._4_4_) {
        local_5b4[0] = local_2b0;
      }
      FUN_4200c9a0(iVar16 + (int)local_5b4[0],&local_370);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
    }
    local_390 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_3a0 = *ppppppppppppuVar9;
    ppppppppppuStack_39c = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_398 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_394 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_3e0);
    iVar16 = (int)local_390;
    if (local_390._4_4_ - (int)local_390 < sVar10) {
      local_18 = 0xe;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_3e0,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_390;
      local_390 = CONCAT44(local_390._4_4_,iVar14);
      ppppppppppppuVar9 = &local_3a0;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_390._4_4_) {
        local_5b4[0] = local_3a0;
      }
      FUN_4200c9a0(iVar16 + (int)local_5b4[0],&local_3e0);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
    }
    local_340 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_350 = *ppppppppppppuVar9;
    ppppppppppuStack_34c = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_348 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_344 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_290);
    iVar16 = (int)local_340;
    if (local_340._4_4_ - (int)local_340 < sVar10) {
      local_18 = 0xf;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_290,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_340;
      local_340 = CONCAT44(local_340._4_4_,iVar14);
      ppppppppppppuVar9 = &local_350;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_340._4_4_) {
        local_5b4[0] = local_350;
      }
      FUN_4200c9a0((undefined1 *)(iVar16 + (int)local_5b4[0]),&local_290);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
      local_18 = 0x10;
    }
    local_240 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_250 = (undefined **********)*ppppppppppppuVar9;
    ppppppppppuStack_24c = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_248 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_244 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    local_18 = 0x10;
    FUN_412b7a60((uint)local_5b4[1] & 0xff,&local_250,local_338);
    sVar10 = _strlen((char *)&local_310);
    iVar16 = (int)local_3f0;
    if (local_3f0._4_4_ - (int)local_3f0 < sVar10) {
      local_18 = 0x11;
      pppppppppppppuVar12 =
           (undefined *************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_310,sVar10)
      ;
    }
    else {
      iVar14 = sVar10 + (int)local_3f0;
      local_3f0 = CONCAT44(local_3f0._4_4_,iVar14);
      pppppppppppppuVar12 = &local_400;
      if (0xf < local_3f0._4_4_) {
        pppppppppppppuVar12 = (undefined *************)local_400;
      }
      FUN_4200c9a0(iVar16 + (int)pppppppppppppuVar12,&local_310);
      *(undefined1 *)((int)pppppppppppppuVar12 + iVar14) = 0;
      pppppppppppppuVar12 = &local_400;
    }
    local_410 = *(undefined8 *)(pppppppppppppuVar12 + 4);
    local_420 = *pppppppppppppuVar12;
    pppppppppppuStack_41c = (undefined ***********)pppppppppppppuVar12[1];
    pppppppppppuStack_418 = (undefined ***********)pppppppppppppuVar12[2];
    pppppppppppuStack_414 = (undefined ***********)pppppppppppppuVar12[3];
    pppppppppppppuVar12[4] = (undefined ************)0x0;
    pppppppppppppuVar12[5] = (undefined ************)0xf;
    *(undefined1 *)pppppppppppppuVar12 = 0;
    local_18 = 0x12;
    FUN_412b7a60((uint)local_5b4[1] & 0xff,&local_420,&local_4f0);
    sVar10 = _strlen((char *)&local_2f0);
    if (uStack_49c - local_4a0 < sVar10) {
      local_18 = 0x13;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_2f0,sVar10);
    }
    else {
      uVar15 = sVar10 + local_4a0;
      ppppppppppppuVar9 = &local_4b0;
      if (0xf < uStack_49c) {
        ppppppppppppuVar9 = (undefined ************)local_4b0;
      }
      iVar16 = local_4a0 + (int)ppppppppppppuVar9;
      local_4a0 = uVar15;
      FUN_4200c9a0(iVar16,&local_2f0);
      *(undefined1 *)((int)ppppppppppppuVar9 + uVar15) = 0;
      ppppppppppppuVar9 = &local_4b0;
    }
    local_5a0 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    uVar2 = local_5a0;
    local_5b4[1] = *ppppppppppppuVar9;
    local_5b4[2] = ppppppppppppuVar9[1];
    local_5b4[3] = ppppppppppppuVar9[2];
    iStack_5a4 = (int)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    local_5b4[0] = (undefined ***********)local_5a0;
    local_5a0._4_4_ = (uint)((ulonglong)local_5a0 >> 0x20);
    if (0xf < local_5a0._4_4_) {
      local_4b4 = local_5b4[1];
    }
    ppppppppppuStack_3cc = (undefined **********)0xba5a7287;
    local_3d0 = (undefined ***********)0xd7e76ff9;
    ppppppppppuStack_3c4 = (undefined **********)0x4066ccae;
    ppppppppppuStack_3c8 = (undefined **********)0x2d725d76;
    local_380 = (undefined ***********)&local_3d0;
    uStack_37c = 0;
    local_320 = 0x2f697061;
    uStack_31c = 0x646e6573;
    uStack_318 = 0x676f6c;
    uStack_314 = 0;
    local_5a0 = uVar2;
    sVar10 = _strlen((char *)&local_320);
    local_18 = 0x14;
    (*(code *)(*local_404)[2])(local_1a0,&local_320,sVar10,local_4b4,local_5b4[0],0);
    if (0xf < local_18c) {
      if ((0xfff < local_18c + 1) && (0x1f < (local_1a0[0] - 4) - *(int *)(local_1a0[0] - 4)))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_190 = 0;
    local_18c = 0xf;
    local_1a0[0] = local_1a0[0] & 0xffffff00;
    if (0xf < local_5a0._4_4_) {
      if ((0xfff < local_5a0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_5b4[1] + (-4 - (int)local_5b4[1][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_5a0 = 0xf00000000;
    local_5b4[1] = (undefined ***********)((uint)local_5b4[1] & 0xffffff00);
    if (0xf < uStack_49c) {
      if ((0xfff < uStack_49c + 1) && (0x1f < (uint)((int)local_4b0 + (-4 - (int)local_4b0[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_4a0 = 0;
    uStack_49c = 0xf;
    local_4b0 = (undefined ***********)((uint)local_4b0 & 0xffffff00);
    if (0xf < local_410._4_4_) {
      if ((0xfff < local_410._4_4_ + 1) &&
         (0x1f < (uint)((int)local_420 + (-4 - (int)local_420[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_410 = 0xf00000000;
    local_420 = (undefined ************)((uint)local_420 & 0xffffff00);
    if (0xf < local_3f0._4_4_) {
      if ((0xfff < local_3f0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_400 + (-4 - (int)local_400[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_3f0 = 0xf00000000;
    local_400 = (undefined ************)((uint)local_400 & 0xffffff00);
    if (0xf < local_240._4_4_) {
      if ((0xfff < local_240._4_4_ + 1) &&
         (0x1f < (uint)((int)local_250 + (-4 - (int)local_250[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_240 = 0xf00000000;
    local_250 = (undefined **********)((uint)local_250 & 0xffffff00);
    if (0xf < local_340._4_4_) {
      if ((0xfff < local_340._4_4_ + 1) &&
         ((undefined1 *)0x1f < (undefined1 *)((int)local_350 + (-4 - (int)local_350[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_340 = 0xf00000000;
    local_350 = (undefined ***********)((uint)local_350 & 0xffffff00);
    if (0xf < local_390._4_4_) {
      if ((0xfff < local_390._4_4_ + 1) &&
         (0x1f < (uint)((int)local_3a0 + (-4 - (int)local_3a0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_390 = 0xf00000000;
    local_3a0 = (undefined ***********)((uint)local_3a0 & 0xffffff00);
    if (0xf < local_2a0._4_4_) {
      if ((0xfff < local_2a0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_2b0 + (-4 - (int)local_2b0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_2a0 = 0xf00000000;
    local_2b0 = (undefined ***********)((uint)local_2b0 & 0xffffff00);
    if (0xf < local_2c0._4_4_) {
      if ((0xfff < local_2c0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_2d0 + (-4 - (int)local_2d0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    if (0xf < uStack_324) {
      if ((0xfff < uStack_324 + 1) &&
         (0x1f < (uint)((int)local_338[0] + (-4 - (int)local_338[0][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_328 = 0;
    uStack_324 = 0xf;
    local_338[0] = (undefined4 ******)((uint)local_338[0] & 0xffffff00);
    ppppppppppppuVar9 = local_4f0;
    uVar15 = uStack_4dc;
    if (0xf < local_220) {
      if ((0xfff < local_220 + 1) &&
         (0x1f < (uint)((int)local_234[0] + (-4 - (int)local_234[0][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
      ppppppppppppuVar9 = local_4f0;
      uVar15 = uStack_4dc;
    }
  }
  else {
    if (7 < local_5bc) {
      local_424 = (undefined ************)local_5d0;
    }
    local_18 = 6;
    FUN_415e9400();
    if (*(int *)((int)&iStack_5a4 + (int)local_5b4[1][1]) == 0) {
      local_1c0 = 0;
      uStack_1bc = 1;
      local_1d8 = *(int *)((int)apvStack_578 + (int)local_5b4[1][1]);
      uStack_1d4 = local_1d8 == 0;
      uStack_1d3 = 0;
      local_18 = 0x25;
      FUN_415e5830(CONCAT26(uStack_1d2,(uint6)CONCAT14(uStack_1d4,local_1d8)),
                   CONCAT26(uStack_1ba,0x100000000),&local_4f0);
      if (0xf < local_4c0._4_4_) {
        if ((0xfff < (int)local_4c0._4_4_ + 1U) &&
           (0x1f < (uint)((int)local_4d0 + (-4 - (int)local_4d0[-1])))) goto LAB_415efd23;
        FUN_41da7be5();
      }
      local_4c0 = CONCAT44(uStack_49c,local_4a0);
      local_4d0 = local_4b0;
      uStack_4cc = uStack_4ac;
      uStack_4c8 = uStack_4a8;
      uStack_4c4 = uStack_4a4;
      FUN_415f2300();
    }
    if (7 < local_5bc) {
      pppppppppppuVar8 = local_5d0;
    }
    (*DAT_421b8d30)(pppppppppppuVar8);
    *(undefined ***)((int)(local_5b4 + 1) + (int)local_5b4[1][1]) = &PTR_LAB_420a2d08;
    *(undefined ***********)((int)local_5b4 + (int)local_5b4[1][1]) = local_5b4[1][1] + -0x1c;
    FUN_413c54c0();
    local_540 = &PTR_LAB_42070028;
    local_18 = 0;
    __Ios_base_dtor_ios_base_std__CAXPAV12__Z(&local_540);
    if ((uint)local_4c0 == 0) goto LAB_415ed7f3;
    local_4b4 = (undefined ***********)(uint)local_4c0;
    local_5b4[0] = local_4d0;
    local_424 = local_4c0._4_4_;
    local_4b0 = (undefined ***********)0x0;
    uStack_4ac = 0;
    uStack_4a8 = 0;
    uStack_4a4 = 0;
    local_4a0 = 0;
    uStack_49c = 0xf;
    local_18 = 7;
    FUN_413c5200(0,0,0x48);
    pppppppppppuVar7 = (undefined ***********)local_404;
    if ((undefined ************)0xf < local_424) {
      pppppppppppuVar7 = local_5b4[0];
    }
    local_18 = 8;
    uVar5 = 1;
    uVar18 = ZEXT48(local_4b4);
    (*(code *)local_5b4[1][6])();
    (*(code *)local_5b4[1][6])
              (_DAT_42070950,uRam42070954,uRam42070958,uRam4207095c,pppppppppppuVar7,uVar18,uVar5);
    local_4b4 = (undefined ***********)(local_5b4 + 1);
    lVar17 = FUN_41e53470();
    uVar15 = (uint)lVar17;
    if (lVar17 != 0) {
      if (uVar15 == 0) {
        local_4a0 = 0;
        local_4b0 = (undefined ***********)((uint)local_4b0 & 0xffffff00);
        ppppppppppppuVar9 = &local_4b0;
      }
      else {
        if (uVar15 < 0x10) {
          local_4a0 = uVar15;
          _memset(&local_4b0,0,uVar15);
          *(undefined1 *)((int)&local_4b0 + uVar15) = 0;
        }
        else {
          FUN_413bb300(uVar15,(uint)local_4f0 & 0xff,uVar15,0);
        }
        ppppppppppppuVar9 = &local_4b0;
        if (0xf < uStack_49c) {
          ppppppppppppuVar9 = (undefined ************)local_4b0;
        }
      }
      FUN_41e53550(ppppppppppppuVar9,local_4a0);
    }
    local_5b4[1] = (undefined ***********)&PTR_LAB_420717c4;
    local_5b4[2] = (undefined ***********)&PTR_LAB_42070d8c;
    if (apvStack_578[5] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)apvStack_578[5])(1);
    }
    pvVar3 = apvStack_578[0];
    local_5b4[1] = (undefined ***********)&PTR_LAB_42071244;
    local_5b4[2] = (undefined ***********)&PTR_LAB_420714d8;
    if (apvStack_578[0] != (void *)0x0) {
      uVar15 = uStack_57c;
      if (local_580 < uStack_57c) {
        uVar15 = local_580;
      }
      _memset(apvStack_578[0],0,uVar15);
      local_18 = 1;
      thunk_FUN_4203168a(pvVar3);
    }
    if ((undefined ***********)local_5a0 != (undefined ***********)0x0) {
      (*(code *)**(undefined ***********)local_5a0)(1);
    }
    local_18 = 0x15;
    local_404 = (undefined ************)Requestor_Instance();
    local_4f0 = local_5b4 + 1;
    local_5b4[2] = (undefined ***********)0xba5a7287;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    uStack_4ec = 0;
    local_370 = 0x303d6126;
    uStack_36c = 0;
    uStack_368 = 0;
    uStack_364 = 0;
    local_5b4[1] = (undefined ***********)0x0;
    FUN_412bc730(&local_420,0);
    local_4f0 = local_5b4 + 1;
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    uStack_4ec = 0;
    local_3b0[0] = (undefined **********)0x69756226;
    local_3b0[1] = (undefined **********)0x3d646c;
    local_3b0[2] = (undefined **********)0x0;
    local_3b0[3] = (undefined **********)0x0;
    local_18 = 0x16;
    local_5b4[0] = (undefined ***********)Requestor_Instance();
    FUN_4140f9b0(&local_250);
    pppppppppppuVar7 = &local_250;
    if (0xf < local_240._4_4_) {
      pppppppppppuVar7 = (undefined ***********)local_250;
    }
    local_18 = 0x17;
    (*(code *)(*local_5b4[0])[4])(local_234,pppppppppppuVar7,(undefined4)local_240);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_320 = 0x6e6f6326;
    uStack_31c = 0x3d74;
    uStack_318 = 0;
    uStack_314 = 0;
    local_18 = 0x18;
    piVar6 = (int *)Requestor_Instance();
    ppppppppppppuVar9 = (undefined ************)local_4b0;
    if (uStack_49c < 0x10) {
      ppppppppppppuVar9 = &local_4b0;
    }
    (**(code **)(*piVar6 + 0x10))(&local_2b0,ppppppppppppuVar9,local_4a0);
    local_4f0 = local_5b4 + 1;
    local_380 = (undefined ***********)0x6d756426;
    uStack_37c = 0x3d70;
    uStack_378 = 0;
    uStack_374 = 0;
    local_1f0 = 0x6f677363;
    uStack_1ec = 0;
    uStack_1e8 = 0;
    uStack_1e4 = 0;
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    uStack_4ec = 0;
    local_200 = 0x65686326;
    uStack_1fc = 0x3d7461;
    uStack_1f8 = 0;
    uStack_1f4 = 0;
    local_18 = 0x19;
    FUN_41bc55a0(&local_290);
    local_5b4[2] = (undefined ***********)0xba5a7287;
    local_5b4[1] = (undefined ***********)0xd7e76ff9;
    iStack_5a4 = 0x4066ccae;
    local_5b4[3] = (undefined ***********)0x2d725d76;
    local_4f0 = local_5b4 + 1;
    uStack_4ec = 0;
    local_270[0] = (undefined **********)0x656b6f74;
    local_270[1] = (undefined **********)0x3d6e;
    local_270[2] = (undefined **********)0x0;
    local_270[3] = (undefined **********)0x0;
    ppppppppppppuVar9 = (undefined ************)_strlen((char *)local_270);
    if ((undefined ************)(uStack_27c - local_280) < ppppppppppppuVar9) {
      local_18 = 0x1a;
      ppppppppppppuVar9 =
           (undefined ************)
           FUN_412ccbf0(ppppppppppppuVar9,(uint)local_5b4[1] & 0xff,0,local_270,ppppppppppppuVar9);
    }
    else {
      local_5b4[0] = (undefined ***********)&local_290;
      if (0xf < uStack_27c) {
        local_5b4[0] = local_290;
      }
      local_354 = (undefined ***********)((int)local_270 + (int)ppppppppppppuVar9);
      local_424 = ppppppppppppuVar9;
      if ((local_5b4[0] < local_354) &&
         (local_270 <= (undefined ***********)((int)local_5b4[0] + local_280))) {
        local_424 = (undefined ************)0x0;
        ppppppppppppuVar13 = (undefined ************)((int)local_5b4[0] - (int)local_270);
        if (local_270 <= local_5b4[0] && ppppppppppppuVar13 != (undefined ************)0x0) {
          local_424 = ppppppppppppuVar13;
        }
      }
      iVar16 = local_280 + 1;
      local_280 = local_280 + (int)ppppppppppppuVar9;
      FUN_4200c9a0((int)local_5b4[0] + (int)ppppppppppppuVar9,local_5b4[0],iVar16);
      ppppppppppppuVar13 = local_424;
      FUN_4200c9a0(local_5b4[0],local_270,local_424);
      FUN_4200c9a0((int)local_5b4[0] + (int)ppppppppppppuVar13,
                   (int)local_354 + (int)ppppppppppppuVar13,
                   (int)ppppppppppppuVar9 - (int)ppppppppppppuVar13);
      ppppppppppppuVar9 = &local_290;
    }
    local_300 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_310 = *ppppppppppppuVar9;
    ppppppppppuStack_30c = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_308 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_304 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_200);
    iVar16 = (int)local_300;
    if (local_300._4_4_ - (int)local_300 < sVar10) {
      local_18 = 0x1b;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_200,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_300;
      local_300 = CONCAT44(local_300._4_4_,iVar14);
      ppppppppppppuVar9 = &local_310;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_300._4_4_) {
        local_5b4[0] = local_310;
      }
      FUN_4200c9a0(iVar16 + (int)local_5b4[0],&local_200,sVar10);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
    }
    local_2e0 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_2f0 = *ppppppppppppuVar9;
    ppppppppppuStack_2ec = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_2e8 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_2e4 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_1f0);
    iVar16 = (int)local_2e0;
    if (local_2e0._4_4_ - (int)local_2e0 < sVar10) {
      local_18 = 0x1c;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_1f0,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_2e0;
      local_2e0 = CONCAT44(local_2e0._4_4_,iVar14);
      ppppppppppppuVar9 = &local_2f0;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_2e0._4_4_) {
        local_5b4[0] = local_2f0;
      }
      FUN_4200c9a0(iVar16 + (int)local_5b4[0],&local_1f0,sVar10);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
    }
    local_3c0 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_3d0 = *ppppppppppppuVar9;
    ppppppppppuStack_3cc = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_3c8 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_3c4 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    sVar10 = _strlen((char *)&local_380);
    iVar16 = (int)local_3c0;
    if (local_3c0._4_4_ - (int)local_3c0 < sVar10) {
      local_18 = 0x1d;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_380,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_3c0;
      local_3c0 = CONCAT44(local_3c0._4_4_,iVar14);
      ppppppppppppuVar9 = &local_3d0;
      local_5b4[0] = (undefined ***********)ppppppppppppuVar9;
      if (0xf < local_3c0._4_4_) {
        local_5b4[0] = local_3d0;
      }
      FUN_4200c9a0(iVar16 + (int)local_5b4[0],&local_380,sVar10);
      *(undefined1 *)((int)local_5b4[0] + iVar14) = 0;
      local_18 = 0x1e;
    }
    local_2c0 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_2d0 = *ppppppppppppuVar9;
    ppppppppppuStack_2cc = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_2c8 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_2c4 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    local_18 = 0x1e;
    FUN_412b7a60((uint)local_5b4[1] & 0xff,&local_2d0,&local_2b0);
    sVar10 = _strlen((char *)&local_320);
    iVar16 = (int)local_390;
    if (local_390._4_4_ - (int)local_390 < sVar10) {
      local_18 = 0x1f;
      ppppppppppppuVar9 =
           (undefined ************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_320,sVar10);
    }
    else {
      iVar14 = sVar10 + (int)local_390;
      local_390 = CONCAT44(local_390._4_4_,iVar14);
      ppppppppppppuVar9 = &local_3a0;
      if (0xf < local_390._4_4_) {
        ppppppppppppuVar9 = (undefined ************)local_3a0;
      }
      FUN_4200c9a0(iVar16 + (int)ppppppppppppuVar9,&local_320,sVar10);
      *(undefined1 *)((int)ppppppppppppuVar9 + iVar14) = 0;
      ppppppppppppuVar9 = &local_3a0;
    }
    local_340 = *(undefined8 *)(ppppppppppppuVar9 + 4);
    local_350 = *ppppppppppppuVar9;
    ppppppppppuStack_34c = (undefined **********)ppppppppppppuVar9[1];
    ppppppppppuStack_348 = (undefined **********)ppppppppppppuVar9[2];
    ppppppppppuStack_344 = (undefined **********)ppppppppppppuVar9[3];
    ppppppppppppuVar9[4] = (undefined ***********)0x0;
    ppppppppppppuVar9[5] = (undefined ***********)0xf;
    *(undefined1 *)ppppppppppppuVar9 = 0;
    local_18 = 0x20;
    FUN_412b7a60((uint)local_5b4[1] & 0xff,&local_350,local_234);
    sVar10 = _strlen((char *)local_3b0);
    if (uStack_324 - local_328 < sVar10) {
      local_18 = 0x21;
      pppppppuVar11 =
           (undefined4 *******)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,local_3b0,sVar10);
    }
    else {
      iVar16 = sVar10 + local_328;
      pppppppuVar11 = local_338;
      if (0xf < uStack_324) {
        pppppppuVar11 = (undefined4 *******)local_338[0];
      }
      iVar14 = local_328 + (int)pppppppuVar11;
      local_328 = iVar16;
      FUN_4200c9a0(iVar14,local_3b0,sVar10);
      *(undefined1 *)((int)pppppppuVar11 + iVar16) = 0;
      pppppppuVar11 = local_338;
    }
    local_3f0 = *(undefined8 *)(pppppppuVar11 + 4);
    local_400 = (undefined ************)*pppppppuVar11;
    pppppuStack_3fc = pppppppuVar11[1];
    pppppuStack_3f8 = pppppppuVar11[2];
    pppppuStack_3f4 = pppppppuVar11[3];
    pppppppuVar11[4] = (undefined4 ******)0x0;
    pppppppuVar11[5] = (undefined4 ******)0xf;
    *(undefined1 *)pppppppuVar11 = 0;
    local_18 = 0x22;
    FUN_412b7a60((uint)local_5b4[1] & 0xff,&local_400,&local_420);
    sVar10 = _strlen((char *)&local_370);
    if (uStack_4dc - local_4e0 < sVar10) {
      local_18 = 0x23;
      pppppppppppppuVar12 =
           (undefined *************)FUN_412b5500(sVar10,(uint)local_5b4[1] & 0xff,&local_370,sVar10)
      ;
    }
    else {
      iVar16 = sVar10 + local_4e0;
      ppppppppppppuVar9 = (undefined ************)&local_4f0;
      if (0xf < uStack_4dc) {
        ppppppppppppuVar9 = local_4f0;
      }
      iVar14 = local_4e0 + (int)ppppppppppppuVar9;
      local_4e0 = iVar16;
      FUN_4200c9a0(iVar14,&local_370,sVar10);
      *(undefined1 *)((int)ppppppppppppuVar9 + iVar16) = 0;
      pppppppppppppuVar12 = &local_4f0;
    }
    local_5a0 = *(undefined8 *)(pppppppppppppuVar12 + 4);
    uVar2 = local_5a0;
    local_5b4[1] = (undefined ***********)*pppppppppppppuVar12;
    local_5b4[2] = (undefined ***********)pppppppppppppuVar12[1];
    local_5b4[3] = (undefined ***********)pppppppppppppuVar12[2];
    iStack_5a4 = (int)pppppppppppppuVar12[3];
    pppppppppppppuVar12[4] = (undefined ************)0x0;
    pppppppppppppuVar12[5] = (undefined ************)0xf;
    *(undefined1 *)pppppppppppppuVar12 = 0;
    local_5b4[0] = (undefined ***********)local_5a0;
    local_5a0._4_4_ = (uint)((ulonglong)local_5a0 >> 0x20);
    if (0xf < local_5a0._4_4_) {
      local_4b4 = local_5b4[1];
    }
    uStack_3dc = 0xba5a7287;
    local_3e0 = 0xd7e76ff9;
    uStack_3d4 = 0x4066ccae;
    uStack_3d8 = 0x2d725d76;
    local_360 = &local_3e0;
    local_35c = 0;
    local_1d0 = 0x2f697061;
    uStack_1cc = 0x646e6573;
    uStack_1c8 = 0x676f6c;
    uStack_1c4 = 0;
    local_5a0 = uVar2;
    sVar10 = _strlen((char *)&local_1d0);
    local_18 = 0x24;
    (*(code *)(*local_404)[2])(local_1b8,&local_1d0,sVar10,local_4b4,local_5b4[0],0);
    if (0xf < local_1a4) {
      if ((0xfff < local_1a4 + 1) && (0x1f < (local_1b8[0] - 4) - *(int *)(local_1b8[0] - 4)))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_1a8 = 0;
    local_1a4 = 0xf;
    local_1b8[0] = local_1b8[0] & 0xffffff00;
    if (0xf < local_5a0._4_4_) {
      if ((0xfff < local_5a0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_5b4[1] + (-4 - (int)local_5b4[1][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_5a0 = 0xf00000000;
    local_5b4[1] = (undefined ***********)((uint)local_5b4[1] & 0xffffff00);
    if (0xf < uStack_4dc) {
      if ((0xfff < uStack_4dc + 1) && (0x1f < (uint)((int)local_4f0 + (-4 - (int)local_4f0[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_4e0 = 0;
    uStack_4dc = 0xf;
    local_4f0 = (undefined ************)((uint)local_4f0 & 0xffffff00);
    if (0xf < local_3f0._4_4_) {
      if ((0xfff < local_3f0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_400 + (-4 - (int)local_400[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_3f0 = 0xf00000000;
    local_400 = (undefined ************)((uint)local_400 & 0xffffff00);
    if (0xf < uStack_324) {
      if ((0xfff < uStack_324 + 1) &&
         (0x1f < (uint)((int)local_338[0] + (-4 - (int)local_338[0][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_328 = 0;
    uStack_324 = 0xf;
    local_338[0] = (undefined4 ******)((uint)local_338[0] & 0xffffff00);
    if (0xf < local_340._4_4_) {
      if ((0xfff < local_340._4_4_ + 1) &&
         ((undefined1 *)0x1f < (undefined1 *)((int)local_350 + (-4 - (int)local_350[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_340 = 0xf00000000;
    local_350 = (undefined ***********)((uint)local_350 & 0xffffff00);
    if (0xf < local_390._4_4_) {
      if ((0xfff < local_390._4_4_ + 1) &&
         (0x1f < (uint)((int)local_3a0 + (-4 - (int)local_3a0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_390 = 0xf00000000;
    local_3a0 = (undefined ***********)((uint)local_3a0 & 0xffffff00);
    if (0xf < local_2c0._4_4_) {
      if ((0xfff < local_2c0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_2d0 + (-4 - (int)local_2d0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_2c0 = 0xf00000000;
    local_2d0 = (undefined ***********)((uint)local_2d0 & 0xffffff00);
    if (0xf < local_3c0._4_4_) {
      if ((0xfff < local_3c0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_3d0 + (-4 - (int)local_3d0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_3c0 = 0xf00000000;
    local_3d0 = (undefined ***********)((uint)local_3d0 & 0xffffff00);
    if (0xf < local_2e0._4_4_) {
      if ((0xfff < local_2e0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_2f0 + (-4 - (int)local_2f0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_2e0 = 0xf00000000;
    local_2f0 = (undefined ***********)((uint)local_2f0 & 0xffffff00);
    if (0xf < local_300._4_4_) {
      if ((0xfff < local_300._4_4_ + 1) &&
         (0x1f < (uint)((int)local_310 + (-4 - (int)local_310[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_300 = 0xf00000000;
    local_310 = (undefined ***********)((uint)local_310 & 0xffffff00);
    if (0xf < uStack_27c) {
      if ((0xfff < uStack_27c + 1) && (0x1f < (uint)((int)local_290 + (-4 - (int)local_290[-1]))))
      goto LAB_415efd23;
      FUN_41da7be5();
    }
    if (0xf < local_2a0._4_4_) {
      if ((0xfff < local_2a0._4_4_ + 1) &&
         (0x1f < (uint)((int)local_2b0 + (-4 - (int)local_2b0[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    if (0xf < local_220) {
      if ((0xfff < local_220 + 1) &&
         (0x1f < (uint)((int)local_234[0] + (-4 - (int)local_234[0][-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    local_224 = 0;
    local_220 = 0xf;
    local_234[0] = (undefined4 ******)((uint)local_234[0] & 0xffffff00);
    if (0xf < local_240._4_4_) {
      if ((0xfff < local_240._4_4_ + 1) &&
         (0x1f < (uint)((int)local_250 + (-4 - (int)local_250[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
    }
    ppppppppppppuVar9 = (undefined ************)local_4b0;
    uVar15 = uStack_49c;
    if (0xf < local_410._4_4_) {
      if ((0xfff < local_410._4_4_ + 1) &&
         (0x1f < (uint)((int)local_420 + (-4 - (int)local_420[-1])))) goto LAB_415efd23;
      FUN_41da7be5();
      ppppppppppppuVar9 = (undefined ************)local_4b0;
      uVar15 = uStack_49c;
    }
  }
  if (0xf < uVar15) {
    if ((0xfff < uVar15 + 1) &&
       (0x1f < (uint)((int)ppppppppppppuVar9 + (-4 - (int)ppppppppppppuVar9[-1]))))
    goto LAB_415efd23;
    FUN_41da7be5();
  }
  local_5b4[2] = (undefined ***********)0xba5a7287;
  local_5b4[1] = (undefined ***********)0xd7e76ff9;
  iStack_5a4 = 0x4066ccae;
  local_5b4[3] = (undefined ***********)0x2d725d76;
  local_5a0 = 0x8ca67db9f00ef763;
  uStack_594 = 0xabfe8b18;
  uStack_598 = 0xfd497a08;
  local_4f0 = local_5b4 + 1;
  uStack_4ec = 0;
  local_4b0 = (undefined ***********)0x6576654e;
  uStack_4ac = 0x736f6c72;
  uStack_4a8 = 0x61682065;
  uStack_4a4 = 0x72632073;
  local_4a0 = 0x65687361;
  uStack_49c = 0x2164;
  uStack_498 = 0;
  uStack_494 = 0;
  local_18 = 6;
  FUN_4140f9b0(local_4f0);
  if (0xf < local_5a0._4_4_) {
    local_254 = local_5b4[1];
  }
  (*DAT_421b9040)();
  if (0xf < local_5a0._4_4_) {
    if ((0xfff < local_5a0._4_4_ + 1) &&
       (0x1f < (uint)((int)local_5b4[1] + (-4 - (int)local_5b4[1][-1])))) goto LAB_415efd23;
    FUN_41da7be5();
  }
  if (0xf < local_4c0._4_4_) {
    if ((0xfff < (int)local_4c0._4_4_ + 1U) &&
       (0x1f < (uint)((int)local_4d0 + (-4 - (int)local_4d0[-1])))) goto LAB_415efd23;
    FUN_41da7be5();
  }
  if (7 < local_5bc) {
    if ((0xfff < local_5bc * 2 + 2) && (0x1f < (uint)((int)local_5d0 + (-4 - (int)local_5d0[-1]))))
    goto LAB_415efd23;
    FUN_41da7be5();
  }
  if (0xf < local_204) {
    if ((0xfff < local_204 + 1) && (0x1f < (uint)((int)local_218[0] + (-4 - (int)local_218[0][-1])))
       ) {
LAB_415efd23:
                    /* WARNING: Subroutine does not return */
      FUN_42028cef();
    }
    FUN_41da7be5();
  }
  FUN_41413dc0();
  FUN_41413dc0();
LAB_415efd0f:
  *unaff_FS_OFFSET = local_20;
  return;
}
```

## dispatchTemporaryPair · 0x41616c00

Ghidra L4204–7339

```cpp
/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING (jumptable): Heritage AFTER dead removal. Revisit: 0xfffff690 */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined *********** FUN_41616c00(char *param_1,int param_2,byte param_3)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined4 *puVar3;
  undefined ******ppppppuVar4;
  undefined **********ppppppppppuVar5;
  undefined *********pppppppppuVar6;
  undefined ************ppppppppppppuVar7;
  byte bVar8;
  ulonglong uVar9;
  undefined1 uVar10;
  char cVar11;
  uint uVar12;
  undefined4 uVar13;
  undefined ***********pppppppppppuVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined ************ppppppppppppuVar18;
  size_t sVar19;
  int *piVar20;
  undefined ***********pppppppppppuVar21;
  undefined *******pppppppuVar22;
  undefined4 extraout_ECX;
  undefined ************ppppppppppppuVar23;
  byte extraout_DL;
  byte extraout_DL_00;
  int iVar24;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined ***********pppppppppppuVar25;
  undefined4 extraout_EDX_01;
  byte bVar26;
  undefined ***********pppppppppppuVar27;
  byte *pbVar28;
  undefined ************ppppppppppppuVar29;
  undefined ************ppppppppppppuVar30;
  undefined ************ppppppppppppuVar31;
  undefined ************ppppppppppppuVar32;
  undefined ************ppppppppppppuVar33;
  undefined ************ppppppppppppuVar34;
  undefined ************ppppppppppppuVar35;
  undefined1 *puVar36;
  undefined1 *puVar37;
  undefined1 *puVar38;
  undefined4 *puVar39;
  undefined1 *puVar40;
  undefined4 *puVar41;
  undefined ************ppppppppppppuVar42;
  undefined ************ppppppppppppuVar43;
  undefined ************ppppppppppppuVar44;
  undefined1 *puVar45;
  undefined4 *puVar46;
  undefined4 *puVar47;
  undefined ************ppppppppppppuVar48;
  undefined ************ppppppppppppuVar49;
  undefined4 *puVar50;
  undefined ************ppppppppppppuVar51;
  undefined ************ppppppppppppuVar52;
  undefined ************ppppppppppppuVar53;
  undefined1 *puVar54;
  undefined4 *puVar55;
  undefined4 *puVar56;
  undefined ************ppppppppppppuVar57;
  undefined4 *puVar58;
  undefined ************ppppppppppppuVar59;
  undefined ************ppppppppppppuVar60;
  undefined4 *puVar61;
  undefined ************ppppppppppppuVar62;
  undefined ************ppppppppppppuVar63;
  undefined ************ppppppppppppuVar64;
  undefined1 *puVar65;
  undefined4 *puVar66;
  undefined4 *puVar67;
  undefined ************ppppppppppppuVar68;
  int *unaff_FS_OFFSET;
  bool bVar69;
  longlong lVar70;
  undefined **********local_990 [3];
  uint uStack_984;
  undefined **********appppppppppuStack_980 [2];
  undefined ***********local_978;
  undefined ************local_974;
  undefined ***********local_970;
  undefined **********ppppppppppuStack_96c;
  undefined **********ppppppppppuStack_968;
  undefined **********ppppppppppuStack_964;
  undefined ************local_960;
  undefined ************ppppppppppppuStack_95c;
  undefined ************local_958;
  undefined ************local_954;
  undefined ************local_950;
  undefined4 uStack_94c;
  undefined4 uStack_948;
  undefined4 uStack_944;
  undefined ***********local_940;
  undefined ************ppppppppppppuStack_93c;
  undefined4 uStack_938;
  undefined4 uStack_934;
  undefined ***********local_930;
  undefined4 uStack_92c;
  undefined4 uStack_928;
  undefined4 uStack_924;
  undefined ***********local_918 [2];
  ulonglong local_910;
  undefined ************local_908;
  undefined ************local_904;
  undefined ***********local_900;
  undefined4 uStack_8fc;
  undefined4 uStack_8f8;
  undefined4 uStack_8f4;
  undefined ***********local_8f0;
  uint local_8ec;
  undefined ***********local_8e0;
  undefined ***********pppppppppppuStack_8dc;
  undefined ***********pppppppppppuStack_8d8;
  undefined ***********pppppppppppuStack_8d4;
  undefined8 local_8d0;
  uint local_8b0;
  uint local_8ac;
  int local_8a8;
  undefined4 *local_894;
  undefined ************local_888;
  undefined4 local_884;
  undefined ***********local_880;
  undefined ***********pppppppppppuStack_87c;
  undefined ***********pppppppppppuStack_878;
  undefined ***********pppppppppppuStack_874;
  undefined8 local_870;
  uint local_850;
  uint local_84c;
  undefined ************local_848;
  undefined4 *local_834;
  undefined ***********local_770;
  undefined **********ppppppppppuStack_76c;
  undefined **********ppppppppppuStack_768;
  undefined **********ppppppppppuStack_764;
  undefined ************local_760;
  undefined ************ppppppppppppuStack_75c;
  undefined ************local_6c0;
  undefined ***********pppppppppppuStack_6bc;
  undefined4 uStack_6b8;
  undefined4 uStack_6b4;
  int local_6a8;
  undefined ************local_6a4;
  undefined4 local_6a0;
  undefined ************local_69c;
  undefined1 *local_698;
  int local_694;
  char *local_690;
  int local_68c;
  undefined *************local_688;
  size_t local_684;
  undefined ***********local_680;
  undefined ***********pppppppppppuStack_67c;
  uint uStack_678;
  undefined4 uStack_674;
  uint local_66c;
  undefined ***********local_450;
  undefined ************ppppppppppppuStack_44c;
  uint uStack_448;
  uint uStack_444;
  undefined4 *local_440;
  uint uStack_43c;
  int iStack_438;
  undefined4 uStack_434;
  ushort auStack_430 [10];
  uint local_41c;
  uint local_418;
  void *local_414;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)appppppppppuStack_980;
  local_974 = (undefined ************)appppppppppuStack_980;
  local_1c = &LAB_416126e0;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_690 = param_1;
  local_68c = param_2;
  if (param_2 == 0) {
    local_978 = (undefined ***********)0x0;
    goto LAB_4161a3a5;
  }
  uStack_984 = (uint)param_3;
  local_918[0]._0_1_ = 0;
  local_910 = local_910 & 0xffffffff00000000;
  if ((param_3 == 0) || ((*param_1 == '{' && (param_1[1] == '\"')))) {
    local_974 = (undefined ************)local_990;
    local_978 = local_990;
    local_18 = 0x54;
    local_954 = (undefined ************)appppppppppuStack_980;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)appppppppppuStack_980;
    FUN_4157c7b0(local_990,&local_690);
    ppppppppppppuVar18 = local_974;
    pppppppppppuVar14 = local_978;
    uVar12 = (uint)(byte)local_918[0];
    bVar26 = *(byte *)local_978;
    *(byte *)local_978 = (byte)local_918[0];
    local_918[0]._0_1_ = bVar26;
    uVar9 = *(undefined8 *)(pppppppppppuVar14 + 2);
    *(ulonglong *)(pppppppppppuVar14 + 2) = local_910;
    local_910 = uVar9;
    local_18 = 0;
    ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
    ppppppppppppuVar18[-2] = (undefined ***********)0x41616d05;
    FUN_4130ed20();
    ppppppppppppuVar18 = local_954;
  }
  else {
    local_978 = local_990;
    local_680 = (undefined ***********)0x0;
    pppppppppppuStack_67c = (undefined ***********)0x0;
    uStack_678 = 0;
    local_18 = 0x55;
    uVar13 = FUN_41e68130();
    FUN_41547570(uVar13,6,0);
    local_450 = (undefined ***********)&PTR_LAB_4209e604;
    ppppppppppppuStack_44c = (undefined ************)&PTR_LAB_4209eae0;
    local_18 = 0x56;
    FUN_41e68920(param_1,param_2,0,1);
    (*(code *)local_450[6])(_DAT_42070950,uRam42070954,uRam42070958,uRam4207095c);
    lVar70 = FUN_41e53470();
    iVar15 = (int)((ulonglong)(lVar70 + -1) >> 0x20);
    if (iVar15 == 0 && (uint)(0xfffffffe < (uint)(lVar70 + -1)) <= (uint)-iVar15) {
      FUN_414febe0((int)lVar70,&local_880);
      FUN_41e53550(local_680,(int)pppppppppppuStack_67c - (int)local_680);
    }
    local_450 = (undefined ***********)&PTR_LAB_4209e744;
    ppppppppppppuStack_44c = (undefined ************)&PTR_LAB_4209e9f8;
    if (local_414 != (void *)0x0) {
      if (local_41c < local_418) {
        local_418 = local_41c;
      }
      _memset(local_414,0,local_418);
      local_18 = 1;
      thunk_FUN_4203168a(local_414);
    }
    if (local_440 != (undefined4 *)0x0) {
      (**(code **)*local_440)(1);
    }
    local_18 = 0x57;
    FUN_4154a6b0(local_978,&local_680,1,1);
    bVar26 = (byte)local_918[0];
    pppppppppppuVar14 = local_978;
    bVar8 = *(byte *)local_978;
    *(byte *)local_978 = (byte)local_918[0];
    local_918[0]._0_1_ = bVar8;
    uVar9 = *(undefined8 *)(pppppppppppuVar14 + 2);
    *(ulonglong *)(pppppppppppuVar14 + 2) = local_910;
    local_910 = uVar9;
    local_18 = 2;
    FUN_4130ed20(bVar26);
    ppppppppppppuVar18 = local_974;
    if (local_680 != (undefined ***********)0x0) {
      uVar12 = uStack_678 - (int)local_680;
      pppppppppppuVar14 = local_680;
      if (0xfff < uVar12) {
        pppppppppppuVar14 = (undefined ***********)local_680[-1];
        pppppppppppuVar27 = (undefined ***********)local_974;
        uVar1 = local_870;
        if ((byte *)0x1f < (byte *)((int)local_680 + (-4 - (int)pppppppppppuVar14)))
        goto LAB_4161b9b4;
        uVar12 = uVar12 + 0x23;
      }
      local_974[-1] = (undefined ***********)uVar12;
      ppppppppppppuVar18[-2] = pppppppppppuVar14;
      ppppppppppppuVar18[-3] = (undefined ***********)0x41616ef2;
      FUN_41da7be5();
    }
  }
  if ((byte)local_918[0] == 9) {
    local_978 = (undefined ***********)0x0;
  }
  else {
    local_18 = 0x1d;
    ppppppppppppuVar18[-1] = (undefined ***********)0xb88b652;
    ppppppppppppuVar18[-2] = (undefined ***********)&local_450;
    ppppppppppppuVar18[-3] = (undefined ***********)0x41616f2c;
    FUN_412bc730();
    pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar18;
    if ((byte)local_918[0] == 1) {
      local_18 = 0x48;
      ppppppppppppuVar18[-1] = (undefined ***********)&local_450;
      ppppppppppppuVar18[-2] = (undefined ***********)0x41616f62;
      iVar15 = FUN_41301510();
      bVar69 = false;
joined_r0x41616f6b:
      if ((byte)local_918[0] == 2) {
        iVar15 = 0;
        goto LAB_41616f73;
      }
      if ((byte)local_918[0] == 1) {
        if (*(int *)local_910 != iVar15) goto LAB_41616f7f;
        goto LAB_41617181;
      }
      if (bVar69) goto LAB_41617181;
LAB_41616f7f:
      pppppppppppuStack_67c = (undefined ***********)0xba5a7287;
      local_680 = (undefined ***********)0xd7e76ff9;
      uStack_674 = 0x4066ccae;
      uStack_678 = 0x2d725d76;
      pppppppppppuStack_87c = (undefined ***********)0x0;
      local_18 = 0x48;
      ppppppppppppuVar18[-1] = (undefined ***********)0xb88b652;
      ppppppppppppuVar18[-2] = (undefined ***********)&local_680;
      ppppppppppppuVar18[-3] = (undefined ***********)0x41617077;
      local_880 = (undefined ***********)&local_680;
      local_770 = (undefined ***********)(undefined ************)0x302e32;
      ppppppppppuStack_76c = (undefined **********)0x0;
      ppppppppppuStack_768 = (undefined **********)0x0;
      ppppppppppuStack_764 = (undefined **********)0x0;
      FUN_412bc730();
      local_18 = 0x49;
      ppppppppppppuVar18[-1] = (undefined ***********)&local_680;
      ppppppppppppuVar18[-2] = (undefined ***********)0x41617093;
      uVar13 = FUN_412a6790();
      pppppppppppuStack_874 = (undefined ***********)0x0;
      pppppppppppuStack_878 = (undefined ***********)0x0;
      local_880 = (undefined ***********)CONCAT31(local_880._1_3_,3);
      local_18 = 4;
      ppppppppppppuVar18[-1] = (undefined ***********)&local_8e0;
      ppppppppppppuVar18[-2] = (undefined ***********)0x416170d3;
      local_978 = (undefined ***********)uVar13;
      local_8e0 = (undefined ***********)&local_770;
      pppppppppppuVar14 = (undefined ***********)FUN_4153e240();
      ppppppppppppuVar18[-1] = (undefined ***********)&local_880;
      ppppppppppppuVar18[-2] = local_978;
      ppppppppppppuVar18[-3] = (undefined ***********)0x416170f1;
      pppppppppppuStack_878 = pppppppppppuVar14;
      uVar10 = FUN_415595f0();
      local_978 = (undefined ***********)CONCAT31(local_978._1_3_,uVar10);
      local_18 = 3;
      ppppppppppppuVar18[-1] = (undefined ***********)((uint)local_880 & 0xff);
      ppppppppppppuVar18[-2] = (undefined ***********)0x41617110;
      FUN_4130ed20();
      bVar26 = (byte)local_978;
      if (0xf < local_66c) {
        uVar12 = local_66c + 1;
        pppppppppppuVar14 = local_680;
        if (0xfff < uVar12) {
          pppppppppppuVar14 = (undefined ***********)local_680[-1];
          uVar1 = local_870;
          if ((byte *)0x1f < (byte *)((int)local_680 + (-4 - (int)pppppppppppuVar14)))
          goto LAB_4161b9b4;
          uVar12 = local_66c + 0x24;
        }
        ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
        ppppppppppppuVar18[-2] = pppppppppppuVar14;
        ppppppppppppuVar18[-3] = (undefined ***********)0x4161714f;
        FUN_41da7be5();
      }
      bVar26 = bVar26 ^ 1;
    }
    else {
      if ((byte)local_918[0] != 2) {
        iVar15 = 0;
        bVar69 = true;
        goto joined_r0x41616f6b;
      }
      iVar15 = *(int *)((int)(int *)local_910 + 4);
LAB_41616f73:
      if (*(int *)((int)(int *)local_910 + 4) != iVar15) goto LAB_41616f7f;
LAB_41617181:
      bVar26 = 1;
    }
    if (0xf < uStack_43c) {
      uVar12 = uStack_43c + 1;
      ppppppppppppuVar29 = (undefined ************)local_450;
      if (0xfff < uVar12) {
        ppppppppppppuVar29 = (undefined ************)local_450[-1];
        uVar1 = local_870;
        if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar29)))
        goto LAB_4161b9b4;
        uVar12 = uStack_43c + 0x24;
      }
      ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
      ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar29;
      ppppppppppppuVar18[-3] = (undefined ***********)0x416171be;
      FUN_41da7be5();
    }
    if (bVar26 == 0) {
      local_18 = 0x1d;
      ppppppppppppuVar18[-1] = (undefined ***********)0x0;
      ppppppppppppuVar18[-2] = (undefined ***********)0x416171e7;
      FUN_41b5a0f0();
      pcVar2 = *(code **)(*DAT_424f639c + 4);
      ppppppppppppuVar31 = ppppppppppppuVar18 + -1;
      ppppppppppppuVar18[-1] = (undefined ***********)0x416171f2;
      (*pcVar2)();
      iVar15 = *DAT_424f639c;
      *(undefined *************)((int)ppppppppppppuVar31 + -4) = local_918;
      pcVar2 = *(code **)(iVar15 + 0x20);
      ppppppppppppuVar32 = (undefined ************)((int)ppppppppppppuVar31 + -8);
      *(undefined4 *)((int)ppppppppppppuVar31 + -8) = 0x41617201;
      (*pcVar2)();
      ppppppppppppuVar32[-1] = (undefined ***********)0x41617206;
      iVar15 = FUN_42b504e5();
      if (iVar15 == 0) {
        ppppppppppppuVar32[-1] = (undefined ***********)0x0;
        ppppppppppppuVar32[-2] = (undefined ***********)0x989680;
        ppppppppppppuVar32[-3] = (undefined ***********)_DAT_7ffe0018;
        ppppppppppppuVar32[-4] = (undefined ***********)_DAT_7ffe0014;
        ppppppppppppuVar32[-5] = (undefined ***********)0x4161723a;
        lVar70 = __alldiv();
        uVar12 = (uint)((ulonglong)(lVar70 + -0x2b6109100) >> 0x20);
        if (uVar12 <= DAT_424afd84 &&
            (uint)(DAT_424afd80 < (uint)(lVar70 + -0x2b6109100)) <= DAT_424afd84 - uVar12) {
          ppppppppppppuVar32[-1] = (undefined ***********)&local_450;
          ppppppppppppuVar32[-2] = (undefined ***********)0x41617262;
          FUN_41d9f3f0();
          DAT_42507960 = local_440;
          DAT_42507964 = uStack_43c;
          DAT_42507968 = iStack_438;
          uRam4250796c = uStack_434;
          DAT_42507950 = (undefined ********)local_450;
          DAT_42507954 = (undefined ********)ppppppppppppuStack_44c;
          _DAT_42507958 = uStack_448;
          _DAT_4250795c = uStack_444;
          cVar11 = ((undefined ***********)DAT_424afd88 != local_450) + '\x01';
          if ((undefined ************)DAT_424afd8c == ppppppppppppuStack_44c) {
            cVar11 = (undefined ***********)DAT_424afd88 != local_450;
          }
          if (1 < (byte)((DAT_424afda0 != iStack_438) + (DAT_424afd9c != uStack_43c) +
                        (DAT_424afd98 != local_440) +
                        (DAT_424afd90 != uStack_448 || DAT_424afd94 != uStack_444) + cVar11)) {
            pppppppppppuStack_67c = (undefined ***********)0x72;
            uStack_678 = 0;
            pppppppppppuStack_87c = (undefined ***********)0x9a3e1beb;
            local_880 = (undefined ***********)0xb69101b0;
            ppppppppppppuStack_44c = (undefined ************)0x4066cc80;
            local_450 = (undefined ***********)0x693b0a3e;
            goto LAB_4161a754;
          }
          ppppppppppppuVar32[-1] = (undefined ***********)*(undefined4 *)(DAT_42501908 + 0x34ffb2c);
          ppppppppppppuVar32[-2] = (undefined ***********)(DAT_42501908 + 0x1000);
          ppppppppppppuVar32[-3] = (undefined ***********)0x4161731c;
          iVar15 = FUN_41b87880();
          if (iVar15 != *(int *)(DAT_42501908 + 0x34ffb46)) {
            ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
            local_450 = (undefined ***********)0xd7e76ff9;
            uStack_444 = 0x4066ccae;
            uStack_448 = 0x2d725d76;
            pppppppppppuStack_67c = (undefined ***********)0x0;
            ppppppppppppuVar32[-1] = (undefined ***********)&local_930;
            ppppppppppppuVar32[-2] = (undefined ***********)0x4161a8ea;
            local_930 = (undefined ***********)0x70;
            uStack_92c = 0;
            uStack_928 = 0;
            uStack_924 = 0;
            local_680 = (undefined ***********)&local_450;
            pppppppppppuVar14 = (undefined ***********)_strlen((char *)ppppppppppppuVar32[-1]);
            ppppppppppppuVar32[-1] = (undefined ***********)0x104;
            ppppppppppppuVar32[-2] = (undefined ***********)&local_450;
            ppppppppppppuVar60 = ppppppppppppuVar32 + -3;
            ppppppppppppuVar32[-3] = (undefined ***********)0x4161a908;
            local_974 = ppppppppppppuVar32;
            local_6c0 = &local_930;
            pppppppppppuStack_6bc = pppppppppppuVar14;
            (*DAT_421b8e2c)();
            pppppppppppuStack_67c = (undefined ***********)0xba5a7287;
            local_680 = (undefined ***********)0xd7e76ff9;
            uStack_674 = 0x4066ccae;
            uStack_678 = 0x2d725d76;
            local_770 = (undefined ***********)0x0;
            ppppppppppuStack_76c = (undefined **********)0x0;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            ppppppppppppuStack_75c = (undefined ************)0x0;
            local_760 = (undefined ************)0x0;
            *(undefined *************)((int)ppppppppppppuVar60 + -4) = &local_450;
            *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x4161aa0f;
            local_8e0 = (undefined ***********)(undefined ************)0x3233782f;
            pppppppppppuStack_8dc = (undefined ***********)0x2e676264;
            pppppppppppuStack_8d8 = (undefined ***********)0x696e69;
            pppppppppppuStack_8d4 = (undefined ***********)0x0;
            ppppppppppppuVar18 =
                 (undefined ************)_strlen(*(char **)((int)ppppppppppppuVar60 + -4));
            local_978 = (undefined ***********)ppppppppppppuVar18;
            if ((int)ppppppppppppuVar18 < 0) {
                    /* WARNING: Subroutine does not return */
              *(undefined4 *)((int)ppppppppppppuVar60 + -4) = 0x4161aa22;
              FUN_412cbf50();
            }
            if (ppppppppppppuVar18 < (undefined ************)0x10) {
              ppppppppppppuStack_75c = (undefined ************)0xf;
              *(undefined *************)((int)ppppppppppppuVar60 + -4) = ppppppppppppuVar18;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = &local_450;
              *(undefined *************)((int)ppppppppppppuVar60 + -0xc) = &local_770;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0x10) = 0x4161aae8;
              local_760 = ppppppppppppuVar18;
              FUN_4200c9a0();
              pbVar28 = (byte *)((int)&local_770 + (int)ppppppppppppuVar18);
            }
            else {
              ppppppppppppuStack_75c = (undefined ************)0xf;
              local_954 = (undefined ************)0x16;
              if ((undefined ************)0x16 <
                  (undefined ************)((uint)ppppppppppppuVar18 | 0xf)) {
                local_954 = (undefined ************)((uint)ppppppppppppuVar18 | 0xf);
              }
              if (local_954 < (undefined ************)0xfff) {
                *(byte **)((int)ppppppppppppuVar60 + -4) = (byte *)((int)local_954 + 1);
                *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x4161ab9b;
                ppppppppppppuVar18 = (undefined ************)__2_YAPAXI_Z();
              }
              else {
                *(undefined *************)((int)ppppppppppppuVar60 + -4) = local_954 + 9;
                *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x4161ab81;
                pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
                ppppppppppppuVar18 =
                     (undefined ************)((int)pppppppppppuVar14 + 0x23U & 0xffffffe0);
                ppppppppppppuVar18[-1] = pppppppppppuVar14;
              }
              pppppppppppuVar14 = local_978;
              local_760 = (undefined ************)local_978;
              ppppppppppppuStack_75c = local_954;
              *(undefined ************)((int)ppppppppppppuVar60 + -4) = local_978;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = &local_450;
              *(undefined *************)((int)ppppppppppppuVar60 + -0xc) = ppppppppppppuVar18;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0x10) = 0x4161abc6;
              local_770 = (undefined ***********)ppppppppppppuVar18;
              FUN_4200c9a0();
              pbVar28 = (byte *)((int)pppppppppppuVar14 + (int)ppppppppppppuVar18);
            }
            *pbVar28 = 0;
            *(undefined *************)((int)ppppppppppppuVar60 + -4) = &local_8e0;
            *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x4161abdc;
            sVar19 = _strlen(*(char **)((int)ppppppppppppuVar60 + -4));
            if ((uint)((int)ppppppppppppuStack_75c - (int)local_760) < sVar19) {
              local_18 = 0x46;
              *(undefined1 *)((int)ppppppppppppuVar60 + -0xc) = local_680._0_1_;
              *(size_t *)((int)ppppppppppppuVar60 + -4) = sVar19;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = &local_8e0;
              *(size_t *)((int)ppppppppppppuVar60 + -0x10) = sVar19;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0x14) = 0x4161ac27;
              ppppppppppppuVar18 = (undefined ************)FUN_412b5500();
            }
            else {
              ppppppppppppuVar29 = (undefined ************)(sVar19 + (int)local_760);
              ppppppppppppuVar18 = &local_770;
              local_978 = (undefined ***********)ppppppppppppuVar18;
              if ((undefined ************)0xf < ppppppppppppuStack_75c) {
                local_978 = local_770;
              }
              *(size_t *)((int)ppppppppppppuVar60 + -4) = sVar19;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = &local_8e0;
              *(byte **)((int)ppppppppppppuVar60 + -0xc) = (byte *)((int)local_760 + (int)local_978)
              ;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0x10) = 0x4161ac5d;
              local_760 = ppppppppppppuVar29;
              FUN_4200c9a0();
              *(byte *)((int)local_978 + (int)ppppppppppppuVar29) = 0;
            }
            local_870 = *(undefined8 *)(ppppppppppppuVar18 + 4);
            uVar1 = local_870;
            local_880 = *ppppppppppppuVar18;
            pppppppppppuStack_87c = ppppppppppppuVar18[1];
            pppppppppppuStack_878 = ppppppppppppuVar18[2];
            pppppppppppuStack_874 = ppppppppppppuVar18[3];
            ppppppppppppuVar18[4] = (undefined ***********)0x0;
            ppppppppppppuVar18[5] = (undefined ***********)0xf;
            *(byte *)ppppppppppppuVar18 = 0;
            local_870._4_4_ = (uint)((ulonglong)local_870 >> 0x20);
            ppppppppppppuVar18 = (undefined ************)local_880;
            if (local_870._4_4_ < 0x10) {
              ppppppppppppuVar18 = &local_880;
            }
            local_18 = 0x47;
            *(undefined4 *)((int)ppppppppppppuVar60 + -4) = 1;
            *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x40;
            *(undefined4 *)((int)ppppppppppppuVar60 + -0xc) = 2;
            *(undefined *************)((int)ppppppppppppuVar60 + -0x10) = ppppppppppppuVar18;
            *(undefined4 *)((int)ppppppppppppuVar60 + -0x14) = 0x4161acc2;
            local_870 = uVar1;
            FUN_413cf630();
            pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar60;
            if (0xf < local_870._4_4_) {
              uVar12 = local_870._4_4_ + 1;
              ppppppppppppuVar18 = (undefined ************)local_880;
              if (0xfff < uVar12) {
                ppppppppppppuVar18 = (undefined ************)local_880[-1];
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar18)))
                goto LAB_4161b9b4;
                uVar12 = local_870._4_4_ + 0x24;
              }
              *(uint *)((int)ppppppppppppuVar60 + -4) = uVar12;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = ppppppppppppuVar18;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0xc) = 0x4161acfd;
              FUN_41da7be5();
            }
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
            if ((undefined ************)0xf < ppppppppppppuStack_75c) {
              ppppppppppppuVar18 = (undefined ************)((int)ppppppppppppuStack_75c + 1);
              ppppppppppppuVar29 = (undefined ************)local_770;
              if ((undefined ************)0xfff < ppppppppppppuVar18) {
                ppppppppppppuVar29 = (undefined ************)local_770[-1];
                uVar1 = local_870;
                if ((byte *)0x1f < (byte *)((int)local_770 + (-4 - (int)ppppppppppppuVar29)))
                goto LAB_4161b9b4;
                ppppppppppppuVar18 = ppppppppppppuStack_75c + 9;
              }
              *(undefined *************)((int)ppppppppppppuVar60 + -4) = ppppppppppppuVar18;
              *(undefined *************)((int)ppppppppppppuVar60 + -8) = ppppppppppppuVar29;
              *(undefined4 *)((int)ppppppppppppuVar60 + -0xc) = 0x4161ad56;
              FUN_41da7be5();
            }
            local_18 = 0x3b;
            *(undefined4 *)((int)ppppppppppppuVar60 + -4) = 0;
            *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 1;
            *(undefined **)((int)ppppppppppppuVar60 + -0xc) = &DAT_4217ab99;
            *(undefined4 *)((int)ppppppppppppuVar60 + -0x10) = 0x4161ad77;
            FUN_412da840();
            *(undefined4 *)((int)ppppppppppppuVar60 + -4) = 0x4161ad82;
            FUN_413c7110();
            local_940 = (undefined ***********)0x0;
            ppppppppppppuStack_93c = (undefined ************)0x0;
            uStack_938 = 0;
            local_18 = 0x3c;
            *(undefined *************)((int)ppppppppppppuVar60 + -4) = &local_940;
            puVar61 = (undefined4 *)((int)ppppppppppppuVar60 + -8);
            *(undefined4 *)((int)ppppppppppppuVar60 + -8) = 0x4161adaa;
            uVar13 = FUN_41d9f9c0();
            local_8e0 = (undefined ***********)((uint)local_8e0 & 0xffffff00);
            pppppppppppuStack_8d8 = (undefined ***********)0x0;
            *puVar61 = uVar13;
            *(undefined1 *)(puVar61 + -3) = 5;
            *puVar61 = 0;
            puVar61[-1] = 0xd;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            ppppppppppuStack_96c = (undefined **********)0x0;
            local_18 = 0x43;
            puVar61[-4] = &local_770;
            puVar61[-5] = 0x4161aec5;
            local_978 = (undefined ***********)(puVar61 + -3);
            local_970 = (undefined ***********)&local_880;
            local_954 = (undefined ************)(puVar61 + 1);
            local_908 = &local_770;
            local_770 = (undefined ***********)0x65707974;
            ppppppppppuStack_76c = (undefined **********)0;
            ppppppppppuStack_768 = (undefined **********)0;
            ppppppppppuStack_764 = (undefined **********)0;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)pppppppppppuVar14 + 8);
            *(undefined8 *)((int)pppppppppppuVar14 + 8) = uVar1;
            local_18 = 5;
            puVar61[-4] = (uint)bVar26;
            puVar61[-5] = 0x4161aefb;
            uVar13 = FUN_4130ed20();
            ppppppppppppuVar18 = local_954;
            ppppppppppppuVar62 = local_954 + -1;
            local_954[-1] = (undefined ***********)uVar13;
            *ppppppppppppuVar62 = (undefined ***********)0x0;
            ppppppppppppuVar18[-2] = (undefined ***********)0x0;
            local_978 = (undefined ***********)(ppppppppppppuVar18 + -4);
            *(undefined1 *)(ppppppppppppuVar18 + -4) = 3;
            local_18 = 0x3d;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_6c0;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161af2e;
            uVar13 = FUN_413c3e60();
            local_958 = (undefined ************)((int)local_978 + 8);
            *local_958 = (undefined ***********)uVar13;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            local_970 = (undefined ***********)&local_880;
            ppppppppppuStack_96c = (undefined **********)0x0;
            local_770 = (undefined ***********)0x61726170;
            ppppppppppuStack_76c = (undefined **********)0x736d;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            local_18 = 0x42;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_770;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161b023;
            FUN_413caa20();
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            local_900 = (undefined ***********)&local_880;
            uStack_8fc = 0;
            local_970 = (undefined ***********)0x73616572;
            ppppppppppuStack_96c = (undefined **********)0x6e6f;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_970;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161b0ff;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)pppppppppppuVar14 + 8);
            *(undefined8 *)((int)pppppppppppuVar14 + 8) = uVar1;
            local_18 = 6;
            ppppppppppppuVar18[-5] = (undefined ***********)(uint)bVar26;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161b133;
            uVar13 = FUN_4130ed20();
            ppppppppppppuVar18 = local_954;
            local_954[-1] = (undefined ***********)uVar13;
            local_978 = (undefined ***********)(ppppppppppppuVar18 + -4);
            local_18 = 0x3d;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_880;
            ppppppppppppuVar63 = ppppppppppppuVar18 + -6;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161b153;
            func_0x41d9fa50();
            pppppppppppuVar14 = local_978;
            local_978[3] = (undefined **********)0x0;
            pppppppppppuVar14[2] = (undefined **********)0x0;
            *(byte *)pppppppppppuVar14 = 3;
            local_18 = 0x40;
            *ppppppppppppuVar63 = (undefined ***********)0x18;
            ppppppppppppuVar63[-1] = (undefined ***********)0x4161b17b;
            pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
            local_958 = (undefined ************)(local_978 + 2);
            *(undefined8 *)(pppppppppppuVar14 + 4) = local_870;
            *pppppppppppuVar14 = (undefined **********)local_880;
            pppppppppppuVar14[1] = (undefined **********)pppppppppppuStack_87c;
            pppppppppppuVar14[2] = (undefined **********)pppppppppppuStack_878;
            pppppppppppuVar14[3] = (undefined **********)pppppppppppuStack_874;
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
            *local_958 = pppppppppppuVar14;
            ppppppppppuStack_76c = (undefined **********)0xba5a7287;
            local_770 = (undefined ***********)0xd7e76ff9;
            ppppppppppuStack_764 = (undefined **********)0x4066ccae;
            ppppppppppuStack_768 = (undefined **********)0x2d725d76;
            uStack_8fc = 0;
            local_18 = 0x41;
            *ppppppppppppuVar63 = (undefined ***********)&local_970;
            ppppppppppppuVar63[-1] = (undefined ***********)0x4161b2a5;
            local_970 = (undefined ***********)(undefined ************)0x61726170;
            ppppppppppuStack_96c = (undefined **********)0x736d;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            local_900 = (undefined ***********)&local_770;
            FUN_413caa20();
            ppppppppppuStack_76c = (undefined **********)0xba5a7287;
            local_770 = (undefined ***********)0xd7e76ff9;
            ppppppppppuStack_764 = (undefined **********)0x4066ccae;
            ppppppppppuStack_768 = (undefined **********)0x2d725d76;
            uStack_94c = 0;
            *ppppppppppppuVar63 = (undefined ***********)&local_900;
            ppppppppppppuVar63[-1] = (undefined ***********)0x4161b37e;
            local_950 = &local_770;
            local_900 = (undefined ***********)(undefined ************)0x706d7564;
            uStack_8fc = 0;
            uStack_8f8 = 0;
            uStack_8f4 = 0;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(pppppppppppuVar14 + 2);
            *(undefined8 *)(pppppppppppuVar14 + 2) = uVar1;
            local_18 = 7;
            *ppppppppppppuVar63 = (undefined ***********)(uint)bVar26;
            ppppppppppppuVar63[-1] = (undefined ***********)0x4161b3b2;
            FUN_4130ed20();
            ppppppppppppuVar18 = local_954;
            uVar12 = local_870._4_4_;
            if (0xf < local_870._4_4_) {
              uVar12 = local_870._4_4_ + 1;
              ppppppppppppuVar29 = (undefined ************)local_880;
              if (0xfff < uVar12) {
                ppppppppppppuVar29 = (undefined ************)local_880[-1];
                pppppppppppuVar27 = (undefined ***********)local_954;
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar29)))
                goto LAB_4161b9b4;
                uVar12 = local_870._4_4_ + 0x24;
              }
              local_954[-1] = (undefined ***********)uVar12;
              ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar29;
              ppppppppppppuVar18[-3] = (undefined ***********)0x4161b3f0;
              uVar12 = FUN_41da7be5();
            }
            local_904 = ppppppppppppuVar18;
            ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
            local_958 = ppppppppppppuVar18 + -4;
            local_978 = local_940;
            local_954 = ppppppppppppuStack_93c;
            local_770 = (undefined ***********)0x0;
            ppppppppppuStack_76c = (undefined **********)0x0;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            local_760 = (undefined ************)0x0;
            ppppppppppppuStack_75c = (undefined ************)0xf;
            local_18 = 0x44;
            ppppppppppppuVar18[-5] = (undefined ***********)0x48;
            ppppppppppppuVar18[-6] = (undefined ***********)0x0;
            ppppppppppppuVar18[-7] = (undefined ***********)0x0;
            ppppppppppppuVar18[-8] = (undefined ***********)0x4161b442;
            FUN_413c5200();
            pppppppppppuVar27 = local_978;
            iVar15 = (int)local_954 - (int)local_978;
            pppppppppppuVar14 = (undefined ***********)local_880[6];
            local_18 = 0x45;
            ppppppppppppuVar18[-5] = (undefined ***********)0x1;
            ppppppppppppuVar18[-6] = (undefined ***********)0x0;
            ppppppppppppuVar18[-7] = (undefined ***********)iVar15;
            ppppppppppppuVar18[-8] = pppppppppppuVar27;
            ppppppppppppuVar64 = ppppppppppppuVar18 + -9;
            ppppppppppppuVar18[-9] = (undefined ***********)0x4161b46b;
            (*(code *)pppppppppppuVar14)();
            *(undefined4 *)((int)ppppppppppppuVar64 + -0x10) = _DAT_42070950;
            *(undefined4 *)((int)ppppppppppppuVar64 + -0xc) = uRam42070954;
            *(undefined4 *)((int)ppppppppppppuVar64 + -8) = uRam42070958;
            *(undefined4 *)((int)ppppppppppppuVar64 + -4) = uRam4207095c;
            pppppppppppuVar14 = (undefined ***********)local_880[6];
            puVar65 = (undefined1 *)((int)ppppppppppppuVar64 + -0x14);
            *(undefined4 *)((int)ppppppppppppuVar64 + -0x14) = 0x4161b488;
            (*(code *)pppppppppppuVar14)();
            *(undefined4 *)(puVar65 + -4) = 0x4161b493;
            lVar70 = FUN_41e53470();
            uVar12 = (uint)lVar70;
            if (lVar70 != 0) {
              if (uVar12 == 0) {
                local_760 = (undefined ************)0x0;
                local_770 = (undefined ***********)((uint)local_770 & 0xffffff00);
                local_908 = &local_770;
              }
              else {
                if (uVar12 < 0x10) {
                  *(uint *)(puVar65 + -4) = uVar12;
                  *(undefined4 *)(puVar65 + -8) = 0;
                  *(undefined *************)(puVar65 + -0xc) = &local_770;
                  *(undefined4 *)(puVar65 + -0x10) = 0x4161b500;
                  local_760 = (undefined ************)uVar12;
                  _memset(*(void **)(puVar65 + -0xc),*(int *)(puVar65 + -8),
                          *(size_t *)(puVar65 + -4));
                  *(undefined1 *)((int)&local_770 + uVar12) = 0;
                }
                else {
                  puVar65[-0xc] = local_970._0_1_;
                  *(uint *)(puVar65 + -8) = uVar12;
                  *(uint *)(puVar65 + -0x10) = uVar12;
                  *(undefined4 *)(puVar65 + -4) = 0;
                  *(undefined4 *)(puVar65 + -0x14) = 0x4161b4e9;
                  FUN_413bb300();
                }
                if (0xf < ppppppppppppuStack_75c) {
                  local_908 = (undefined ************)local_770;
                }
              }
              *(undefined *************)(puVar65 + -4) = local_760;
              *(undefined *************)(puVar65 + -8) = local_908;
              *(undefined4 *)(puVar65 + -0xc) = 0x4161b532;
              FUN_41e53550();
            }
            local_880 = (undefined ***********)&PTR_LAB_420717c4;
            pppppppppppuStack_87c = (undefined ***********)&PTR_LAB_42070d8c;
            if (local_834 != (undefined4 *)0x0) {
              puVar3 = (undefined4 *)*local_834;
              *(undefined4 *)(puVar65 + -4) = 1;
              pcVar2 = (code *)*puVar3;
              puVar66 = (undefined4 *)(puVar65 + -8);
              puVar65 = puVar65 + -8;
              *puVar66 = 0x4161b556;
              (*pcVar2)();
            }
            local_880 = (undefined ***********)&PTR_LAB_42071244;
            pppppppppppuStack_87c = (undefined ***********)&PTR_LAB_420714d8;
            if (local_848 != (undefined ************)0x0) {
              if (local_850 < local_84c) {
                local_84c = local_850;
              }
              *(uint *)(puVar65 + -4) = local_84c;
              *(undefined4 *)(puVar65 + -8) = 0;
              *(undefined *************)(puVar65 + -0xc) = local_848;
              *(undefined4 *)(puVar65 + -0x10) = 0x4161b58e;
              _memset(*(void **)(puVar65 + -0xc),*(int *)(puVar65 + -8),*(size_t *)(puVar65 + -4));
              local_18 = 8;
              *(undefined *************)(puVar65 + -4) = local_848;
              *(undefined4 *)(puVar65 + -8) = 0x4161b5a1;
              thunk_FUN_4203168a();
            }
            if ((undefined4 *)local_870 != (undefined4 *)0x0) {
              puVar3 = (undefined4 *)*(undefined4 *)local_870;
              *(undefined4 *)(puVar65 + -4) = 1;
              pcVar2 = (code *)*puVar3;
              puVar67 = (undefined4 *)(puVar65 + -8);
              puVar65 = puVar65 + -8;
              *puVar67 = 0x4161b5b4;
              (*pcVar2)();
            }
            ppppppppppppuVar18 = local_958;
            local_958[3] = (undefined ***********)0x0;
            ppppppppppppuVar18[2] = (undefined ***********)0x0;
            *(byte *)ppppppppppppuVar18 = 3;
            local_18 = 0x3e;
            *(undefined4 *)(puVar65 + -4) = 0x18;
            *(undefined4 *)(puVar65 + -8) = 0x4161b5e3;
            pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
            local_978 = (undefined ***********)(local_958 + 2);
            *(ulonglong *)(pppppppppppuVar14 + 4) = CONCAT44(ppppppppppppuStack_75c,local_760);
            *pppppppppppuVar14 = (undefined **********)local_770;
            pppppppppppuVar14[1] = ppppppppppuStack_76c;
            pppppppppppuVar14[2] = ppppppppppuStack_768;
            pppppppppppuVar14[3] = ppppppppppuStack_764;
            local_760 = (undefined ************)0x0;
            ppppppppppppuStack_75c = (undefined ************)0xf;
            local_770 = (undefined ***********)((uint)local_770 & 0xffffff00);
            *local_978 = (undefined **********)pppppppppppuVar14;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            uStack_8fc = 0;
            local_18 = 0x3f;
            *(undefined *************)(puVar65 + -4) = &local_970;
            *(undefined4 *)(puVar65 + -8) = 0x4161b70d;
            local_970 = (undefined ***********)(undefined ************)0x61726170;
            ppppppppppuStack_96c = (undefined **********)0x736d;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            local_900 = (undefined ***********)&local_880;
            FUN_413caa20();
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            uStack_94c = 0;
            *(undefined *************)(puVar65 + -4) = &local_900;
            *(undefined4 *)(puVar65 + -8) = 0x4161b7e6;
            local_950 = &local_880;
            local_900 = (undefined ***********)(undefined ************)0x726373;
            uStack_8fc = 0;
            uStack_8f8 = 0;
            uStack_8f4 = 0;
            pbVar28 = (byte *)FUN_413caa20();
            ppppppppppppuVar18 = local_958;
            bVar26 = *pbVar28;
            *pbVar28 = 3;
            *(byte *)local_958 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(ppppppppppppuVar18 + 2);
            *(undefined8 *)(ppppppppppppuVar18 + 2) = uVar1;
            local_18 = 9;
            *(uint *)(puVar65 + -4) = (uint)bVar26;
            *(undefined4 *)(puVar65 + -8) = 0x4161b818;
            FUN_4130ed20();
            ppppppppppppuVar18 = local_904;
            if ((undefined ************)0xf < ppppppppppppuStack_75c) {
              ppppppppppppuVar29 = (undefined ************)((int)ppppppppppppuStack_75c + 1);
              ppppppppppppuVar23 = (undefined ************)local_770;
              if ((undefined ************)0xfff < ppppppppppppuVar29) {
                ppppppppppppuVar23 = (undefined ************)local_770[-1];
                pppppppppppuVar27 = (undefined ***********)local_904;
                uVar1 = local_870;
                if ((byte *)0x1f < (byte *)((int)local_770 + (-4 - (int)ppppppppppppuVar23)))
                goto LAB_4161b9b4;
                ppppppppppppuVar29 = ppppppppppppuStack_75c + 9;
              }
              local_904[-1] = (undefined ***********)ppppppppppppuVar29;
              ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar23;
              ppppppppppppuVar18[-3] = (undefined ***********)0x4161b856;
              FUN_41da7be5();
            }
            local_18 = 0x3d;
            ppppppppppppuVar18[-1] = (undefined ***********)0x4161b868;
            piVar20 = (int *)Requestor_Instance();
            iVar15 = *piVar20;
            ppppppppppppuVar18[-1] = (undefined ***********)&local_8e0;
            ppppppppppppuVar18[-2] = (undefined ***********)&local_880;
            pcVar2 = *(code **)(iVar15 + 0xc);
            ppppppppppppuVar68 = ppppppppppppuVar18 + -3;
            ppppppppppppuVar18[-3] = (undefined ***********)0x4161b87d;
            (*pcVar2)();
            if (0xf < local_870._4_4_) {
              uVar12 = local_870._4_4_ + 1;
              ppppppppppppuVar18 = (undefined ************)local_880;
              if (0xfff < uVar12) {
                ppppppppppppuVar18 = (undefined ************)local_880[-1];
                pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar68;
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar18)))
                goto LAB_4161b9b4;
                uVar12 = local_870._4_4_ + 0x24;
              }
              *(uint *)((int)ppppppppppppuVar68 + -4) = uVar12;
              *(undefined *************)((int)ppppppppppppuVar68 + -8) = ppppppppppppuVar18;
              *(undefined4 *)((int)ppppppppppppuVar68 + -0xc) = 0x4161b8b8;
              FUN_41da7be5();
            }
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
                    /* WARNING: Could not recover jumptable at 0x4161b8fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
            uVar13 = (*(code *)((uint)appppppppppuStack_980 & 0xffff0000))();
            return (undefined ***********)uVar13;
          }
          local_900 = (undefined ***********)0x0;
          uStack_8fc = 0;
          uStack_8f8 = 0;
          uStack_8f4 = 0;
          local_8f0 = (undefined ***********)0x0;
          local_8ec = 0xf;
          local_954 = ppppppppppppuVar32;
          if (*(char *)(unaff_FS_OFFSET[0xc] + 2) == '\x01') {
            ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
            local_450 = (undefined ***********)0xd7e76ff9;
            uStack_444 = 0x4066ccae;
            uStack_448 = 0x2d725d76;
            pppppppppppuStack_87c = (undefined ***********)0x0;
            ppppppppppppuVar32[-1] = (undefined ***********)&local_680;
            ppppppppppppuVar32[-2] = (undefined ***********)0x41617451;
            local_880 = (undefined ***********)&local_450;
            local_680 = (undefined ***********)0xa3164;
            pppppppppppuStack_67c = (undefined ***********)0x0;
            uStack_678 = 0;
            uStack_674 = 0;
            pppppppppppuVar14 = (undefined ***********)_strlen((char *)ppppppppppppuVar32[-1]);
            if (pppppppppppuVar14 < (undefined ***********)0x10) {
              ppppppppppppuVar32[-1] = pppppppppppuVar14;
              ppppppppppppuVar32[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar32[-3] = (undefined ***********)&local_900;
              ppppppppppppuVar32[-4] = (undefined ***********)0x4161749f;
              local_8f0 = pppppppppppuVar14;
              FUN_4200c9a0();
              *(undefined1 *)((int)&local_900 + (int)pppppppppppuVar14) = 0;
            }
            else {
              local_18 = 0x20;
              *(byte *)(ppppppppppppuVar32 + -3) = (byte)local_450;
              ppppppppppppuVar32[-1] = pppppppppppuVar14;
              ppppppppppppuVar32[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar32[-4] = pppppppppppuVar14;
              ppppppppppppuVar32[-5] = (undefined ***********)0x41617489;
              FUN_412b5500();
            }
          }
          puVar3 = DAT_42507970;
          if (*(int *)(*(int *)(unaff_FS_OFFSET[0xb] + DAT_42518540 * 4) + 8) < DAT_4250794c) {
            ppppppppppppuVar32[-1] = (undefined ***********)&DAT_4250794c;
                    /* WARNING: Subroutine does not return */
            ppppppppppppuVar32[-2] = (undefined ***********)0x4161aa2c;
            FUN_41da7c6a();
          }
          iVar15 = 0;
          do {
            *(undefined1 *)((int)puVar3 + iVar15) = 0;
            *(undefined1 *)((int)puVar3 + iVar15 + 1) = 0;
            *(undefined1 *)((int)puVar3 + iVar15 + 2) = 0;
            *(undefined1 *)((int)puVar3 + iVar15 + 3) = 0;
            iVar15 = iVar15 + 4;
          } while (iVar15 != 0x2cc);
          *DAT_42507970 = 0x10010;
          puVar3 = DAT_42507970;
          ppppppppppppuVar33 = ppppppppppppuVar32 + -1;
          ppppppppppppuVar32[-1] = (undefined ***********)0x41617514;
          uVar13 = (*DAT_421b8dac)();
          *(undefined4 **)((int)ppppppppppppuVar33 + -4) = puVar3;
          *(undefined4 *)((int)ppppppppppppuVar33 + -8) = uVar13;
          ppppppppppppuVar34 = (undefined ************)((int)ppppppppppppuVar33 + -0xc);
          *(undefined4 *)((int)ppppppppppppuVar33 + -0xc) = 0x4161751c;
          iVar15 = (*DAT_421b8e44)();
          if (iVar15 == 0) {
            ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
            local_450 = (undefined ***********)0xd7e76ff9;
            uStack_444 = 0x4066ccae;
            uStack_448 = 0x2d725d76;
            pppppppppppuStack_87c = (undefined ***********)0x0;
            ppppppppppppuVar34[-1] = (undefined ***********)&local_680;
            ppppppppppppuVar34[-2] = (undefined ***********)0x41617613;
            local_880 = (undefined ***********)&local_450;
            local_680 = (undefined ***********)0xa3264;
            pppppppppppuStack_67c = (undefined ***********)0x0;
            uStack_678 = 0;
            uStack_674 = 0;
            pppppppppppuVar14 = (undefined ***********)_strlen((char *)ppppppppppppuVar34[-1]);
            if ((undefined ***********)(local_8ec - (int)local_8f0) < pppppppppppuVar14) {
              local_18 = 0x20;
              *(byte *)(ppppppppppppuVar34 + -3) = (byte)local_450;
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-4] = pppppppppppuVar14;
              ppppppppppppuVar34[-5] = (undefined ***********)0x41617658;
              FUN_412b5500();
            }
            else {
              pppppppppppuVar27 = (undefined ***********)((int)pppppppppppuVar14 + (int)local_8f0);
              ppppppppppppuVar18 = (undefined ************)local_900;
              if (local_8ec < 0x10) {
                ppppppppppppuVar18 = &local_900;
              }
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-3] =
                   (undefined ***********)((int)local_8f0 + (int)ppppppppppppuVar18);
              ppppppppppppuVar34[-4] = (undefined ***********)0x41617687;
              local_8f0 = pppppppppppuVar27;
              FUN_4200c9a0();
              *(undefined1 *)((int)ppppppppppppuVar18 + (int)pppppppppppuVar27) = 0;
            }
          }
          if ((((DAT_42507970[1] != 0) || (DAT_42507970[2] != 0)) || (DAT_42507970[3] != 0)) ||
             (DAT_42507970[4] != 0)) {
            ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
            local_450 = (undefined ***********)0xd7e76ff9;
            uStack_444 = 0x4066ccae;
            uStack_448 = 0x2d725d76;
            pppppppppppuStack_87c = (undefined ***********)0x0;
            ppppppppppppuVar34[-1] = (undefined ***********)&local_680;
            ppppppppppppuVar34[-2] = (undefined ***********)0x4161779e;
            local_880 = (undefined ***********)&local_450;
            local_680 = (undefined ***********)0xa3364;
            pppppppppppuStack_67c = (undefined ***********)0x0;
            uStack_678 = 0;
            uStack_674 = 0;
            pppppppppppuVar14 = (undefined ***********)_strlen((char *)ppppppppppppuVar34[-1]);
            if ((undefined ***********)(local_8ec - (int)local_8f0) < pppppppppppuVar14) {
              local_18 = 0x20;
              *(byte *)(ppppppppppppuVar34 + -3) = (byte)local_450;
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-4] = pppppppppppuVar14;
              ppppppppppppuVar34[-5] = (undefined ***********)0x416177e3;
              FUN_412b5500();
            }
            else {
              pppppppppppuVar27 = (undefined ***********)((int)pppppppppppuVar14 + (int)local_8f0);
              ppppppppppppuVar18 = (undefined ************)local_900;
              if (local_8ec < 0x10) {
                ppppppppppppuVar18 = &local_900;
              }
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-3] =
                   (undefined ***********)((int)local_8f0 + (int)ppppppppppppuVar18);
              ppppppppppppuVar34[-4] = (undefined ***********)0x41617812;
              local_8f0 = pppppppppppuVar27;
              FUN_4200c9a0();
              *(undefined1 *)((int)ppppppppppppuVar18 + (int)pppppppppppuVar27) = 0;
            }
          }
          if (DAT_7ffe02d4 != '\0') {
            ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
            local_450 = (undefined ***********)0xd7e76ff9;
            uStack_444 = 0x4066ccae;
            uStack_448 = 0x2d725d76;
            pppppppppppuStack_87c = (undefined ***********)0x0;
            ppppppppppppuVar34[-1] = (undefined ***********)&local_680;
            ppppppppppppuVar34[-2] = (undefined ***********)0x4161792e;
            local_880 = (undefined ***********)&local_450;
            local_680 = (undefined ***********)0xa3464;
            pppppppppppuStack_67c = (undefined ***********)0x0;
            uStack_678 = 0;
            uStack_674 = 0;
            pppppppppppuVar14 = (undefined ***********)_strlen((char *)ppppppppppppuVar34[-1]);
            if ((undefined ***********)(local_8ec - (int)local_8f0) < pppppppppppuVar14) {
              local_18 = 0x20;
              *(byte *)(ppppppppppppuVar34 + -3) = (byte)local_450;
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-4] = pppppppppppuVar14;
              ppppppppppppuVar34[-5] = (undefined ***********)0x41617973;
              FUN_412b5500();
            }
            else {
              pppppppppppuVar27 = (undefined ***********)((int)pppppppppppuVar14 + (int)local_8f0);
              ppppppppppppuVar18 = (undefined ************)local_900;
              if (local_8ec < 0x10) {
                ppppppppppppuVar18 = &local_900;
              }
              ppppppppppppuVar34[-1] = pppppppppppuVar14;
              ppppppppppppuVar34[-2] = (undefined ***********)&local_680;
              ppppppppppppuVar34[-3] =
                   (undefined ***********)((int)local_8f0 + (int)ppppppppppppuVar18);
              ppppppppppppuVar34[-4] = (undefined ***********)0x416179a2;
              local_8f0 = pppppppppppuVar27;
              FUN_4200c9a0();
              *(undefined1 *)((int)ppppppppppppuVar18 + (int)pppppppppppuVar27) = 0;
            }
          }
          local_908 = ppppppppppppuVar34;
          if (local_8f0 != (undefined ***********)0x0) {
            ppppppppppppuVar18 = (undefined ************)local_900;
            if (local_8ec < 0x10) {
              ppppppppppppuVar18 = &local_900;
            }
            pppppppppppuStack_6bc = local_8f0;
            ppppppppppppuVar34[-1] = (undefined ***********)0x104;
            ppppppppppppuVar34[-2] = (undefined ***********)&local_450;
            ppppppppppppuVar49 = ppppppppppppuVar34 + -3;
            ppppppppppppuVar34[-3] = (undefined ***********)0x41618a15;
            local_6c0 = ppppppppppppuVar18;
            (*DAT_421b8e2c)();
            pppppppppppuStack_67c = (undefined ***********)0xba5a7287;
            local_680 = (undefined ***********)0xd7e76ff9;
            uStack_674 = 0x4066ccae;
            uStack_678 = 0x2d725d76;
            local_770 = (undefined ***********)0x0;
            ppppppppppuStack_76c = (undefined **********)0x0;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            ppppppppppppuStack_75c = (undefined ************)0x0;
            local_760 = (undefined ************)0x0;
            *(undefined *************)((int)ppppppppppppuVar49 + -4) = &local_450;
            *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x41618b1c;
            local_8e0 = (undefined ***********)(undefined ************)0x3233782f;
            pppppppppppuStack_8dc = (undefined ***********)0x2e676264;
            pppppppppppuStack_8d8 = (undefined ***********)0x696e69;
            pppppppppppuStack_8d4 = (undefined ***********)0x0;
            ppppppppppppuVar18 =
                 (undefined ************)_strlen(*(char **)((int)ppppppppppppuVar49 + -4));
            if ((int)ppppppppppppuVar18 < 0) {
              local_18 = 0x20;
                    /* WARNING: Subroutine does not return */
              *(undefined4 *)((int)ppppppppppppuVar49 + -4) = 0x4161aab7;
              FUN_412cbf50();
            }
            if (ppppppppppppuVar18 < (undefined ************)0x10) {
              ppppppppppppuStack_75c = (undefined ************)0xf;
              *(undefined *************)((int)ppppppppppppuVar49 + -4) = ppppppppppppuVar18;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = &local_450;
              *(undefined *************)((int)ppppppppppppuVar49 + -0xc) = &local_770;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0x10) = 0x41618b52;
              local_760 = ppppppppppppuVar18;
              FUN_4200c9a0();
              pbVar28 = (byte *)((int)&local_770 + (int)ppppppppppppuVar18);
            }
            else {
              ppppppppppppuStack_75c = (undefined ************)0xf;
              local_974 = (undefined ************)0x16;
              if ((undefined ************)0x16 <
                  (undefined ************)((uint)ppppppppppppuVar18 | 0xf)) {
                local_974 = (undefined ************)((uint)ppppppppppppuVar18 | 0xf);
              }
              local_18 = 0x20;
              local_978 = (undefined ***********)ppppppppppppuVar18;
              if (local_974 < (undefined ************)0xfff) {
                *(byte **)((int)ppppppppppppuVar49 + -4) = (byte *)((int)local_974 + 1);
                *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x41618bc0;
                ppppppppppppuVar18 = (undefined ************)__2_YAPAXI_Z();
              }
              else {
                *(undefined *************)((int)ppppppppppppuVar49 + -4) = local_974 + 9;
                *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x41618b9b;
                pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
                ppppppppppppuVar18 =
                     (undefined ************)((int)pppppppppppuVar14 + 0x23U & 0xffffffe0);
                ppppppppppppuVar18[-1] = pppppppppppuVar14;
              }
              pppppppppppuVar14 = local_978;
              local_760 = (undefined ************)local_978;
              ppppppppppppuStack_75c = local_974;
              *(undefined ************)((int)ppppppppppppuVar49 + -4) = local_978;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = &local_450;
              *(undefined *************)((int)ppppppppppppuVar49 + -0xc) = ppppppppppppuVar18;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0x10) = 0x41618beb;
              local_770 = (undefined ***********)ppppppppppppuVar18;
              FUN_4200c9a0();
              pbVar28 = (byte *)((int)pppppppppppuVar14 + (int)ppppppppppppuVar18);
            }
            *pbVar28 = 0;
            *(undefined *************)((int)ppppppppppppuVar49 + -4) = &local_8e0;
            *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x41618bff;
            sVar19 = _strlen(*(char **)((int)ppppppppppppuVar49 + -4));
            if ((uint)((int)ppppppppppppuStack_75c - (int)local_760) < sVar19) {
              local_18 = 0x2c;
              *(undefined1 *)((int)ppppppppppppuVar49 + -0xc) = local_680._0_1_;
              *(size_t *)((int)ppppppppppppuVar49 + -4) = sVar19;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = &local_8e0;
              *(size_t *)((int)ppppppppppppuVar49 + -0x10) = sVar19;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0x14) = 0x41618c44;
              ppppppppppppuVar18 = (undefined ************)FUN_412b5500();
            }
            else {
              ppppppppppppuVar29 = (undefined ************)(sVar19 + (int)local_760);
              ppppppppppppuVar18 = &local_770;
              local_978 = (undefined ***********)ppppppppppppuVar18;
              if ((undefined ************)0xf < ppppppppppppuStack_75c) {
                local_978 = local_770;
              }
              *(size_t *)((int)ppppppppppppuVar49 + -4) = sVar19;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = &local_8e0;
              *(byte **)((int)ppppppppppppuVar49 + -0xc) = (byte *)((int)local_760 + (int)local_978)
              ;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0x10) = 0x41618c7a;
              local_760 = ppppppppppppuVar29;
              FUN_4200c9a0();
              *(byte *)((int)local_978 + (int)ppppppppppppuVar29) = 0;
              local_18 = 0x2d;
            }
            local_870 = *(undefined8 *)(ppppppppppppuVar18 + 4);
            uVar1 = local_870;
            local_880 = *ppppppppppppuVar18;
            pppppppppppuStack_87c = ppppppppppppuVar18[1];
            pppppppppppuStack_878 = ppppppppppppuVar18[2];
            pppppppppppuStack_874 = ppppppppppppuVar18[3];
            ppppppppppppuVar18[4] = (undefined ***********)0x0;
            ppppppppppppuVar18[5] = (undefined ***********)0xf;
            *(byte *)ppppppppppppuVar18 = 0;
            local_870._4_4_ = (uint)((ulonglong)local_870 >> 0x20);
            ppppppppppppuVar18 = (undefined ************)local_880;
            if (local_870._4_4_ < 0x10) {
              ppppppppppppuVar18 = &local_880;
            }
            local_18 = 0x2d;
            *(undefined4 *)((int)ppppppppppppuVar49 + -4) = 1;
            *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x40;
            *(undefined4 *)((int)ppppppppppppuVar49 + -0xc) = 2;
            *(undefined *************)((int)ppppppppppppuVar49 + -0x10) = ppppppppppppuVar18;
            *(undefined4 *)((int)ppppppppppppuVar49 + -0x14) = 0x41618ce9;
            local_870 = uVar1;
            FUN_413cf630();
            pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar49;
            if (0xf < local_870._4_4_) {
              uVar12 = local_870._4_4_ + 1;
              ppppppppppppuVar18 = (undefined ************)local_880;
              if (0xfff < uVar12) {
                ppppppppppppuVar18 = (undefined ************)local_880[-1];
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar18)))
                goto LAB_4161b9b4;
                uVar12 = local_870._4_4_ + 0x24;
              }
              *(uint *)((int)ppppppppppppuVar49 + -4) = uVar12;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = ppppppppppppuVar18;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0xc) = 0x41618d24;
              FUN_41da7be5();
            }
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
            if ((undefined ************)0xf < ppppppppppppuStack_75c) {
              ppppppppppppuVar18 = (undefined ************)((int)ppppppppppppuStack_75c + 1);
              ppppppppppppuVar29 = (undefined ************)local_770;
              if ((undefined ************)0xfff < ppppppppppppuVar18) {
                ppppppppppppuVar29 = (undefined ************)local_770[-1];
                uVar1 = local_870;
                if ((byte *)0x1f < (byte *)((int)local_770 + (-4 - (int)ppppppppppppuVar29)))
                goto LAB_4161b9b4;
                ppppppppppppuVar18 = ppppppppppppuStack_75c + 9;
              }
              *(undefined *************)((int)ppppppppppppuVar49 + -4) = ppppppppppppuVar18;
              *(undefined *************)((int)ppppppppppppuVar49 + -8) = ppppppppppppuVar29;
              *(undefined4 *)((int)ppppppppppppuVar49 + -0xc) = 0x41618d7d;
              FUN_41da7be5();
            }
            local_18 = 0x21;
            *(undefined4 *)((int)ppppppppppppuVar49 + -4) = 0;
            *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 1;
            *(undefined **)((int)ppppppppppppuVar49 + -0xc) = &DAT_4217ab99;
            *(undefined4 *)((int)ppppppppppppuVar49 + -0x10) = 0x41618d9e;
            FUN_412da840();
            *(undefined4 *)((int)ppppppppppppuVar49 + -4) = 0x41618da9;
            FUN_413c7110();
            local_940 = (undefined ***********)0x0;
            ppppppppppppuStack_93c = (undefined ************)0x0;
            uStack_938 = 0;
            local_18 = 0x22;
            *(undefined *************)((int)ppppppppppppuVar49 + -4) = &local_940;
            puVar50 = (undefined4 *)((int)ppppppppppppuVar49 + -8);
            *(undefined4 *)((int)ppppppppppppuVar49 + -8) = 0x41618dd1;
            uVar13 = FUN_41d9f9c0();
            local_8e0 = (undefined ***********)((uint)local_8e0 & 0xffffff00);
            pppppppppppuStack_8d8 = (undefined ***********)0x0;
            *puVar50 = uVar13;
            *(undefined1 *)(puVar50 + -3) = 5;
            *puVar50 = 0;
            puVar50[-1] = 0xd;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            ppppppppppuStack_96c = (undefined **********)0x0;
            local_18 = 0x29;
            puVar50[-4] = &local_770;
            puVar50[-5] = 0x41618ee9;
            local_978 = (undefined ***********)(puVar50 + -3);
            local_974 = (undefined ************)(puVar50 + 1);
            local_970 = (undefined ***********)&local_880;
            local_770 = (undefined ***********)0x65707974;
            ppppppppppuStack_76c = (undefined **********)0;
            ppppppppppuStack_768 = (undefined **********)0;
            ppppppppppuStack_764 = (undefined **********)0;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)pppppppppppuVar14 + 8);
            *(undefined8 *)((int)pppppppppppuVar14 + 8) = uVar1;
            local_18 = 0x13;
            puVar50[-4] = (uint)bVar26;
            puVar50[-5] = 0x41618f1f;
            uVar13 = FUN_4130ed20();
            ppppppppppppuVar18 = local_974;
            ppppppppppppuVar51 = local_974 + -1;
            local_974[-1] = (undefined ***********)uVar13;
            *ppppppppppppuVar51 = (undefined ***********)0x0;
            ppppppppppppuVar18[-2] = (undefined ***********)0x0;
            local_978 = (undefined ***********)(ppppppppppppuVar18 + -4);
            *(undefined1 *)(ppppppppppppuVar18 + -4) = 3;
            local_18 = 0x23;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_6c0;
            ppppppppppppuVar18[-6] = (undefined ***********)0x41618f52;
            uVar13 = FUN_413c3e60();
            local_958 = (undefined ************)((int)local_978 + 8);
            *local_958 = (undefined ***********)uVar13;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            local_970 = (undefined ***********)&local_880;
            ppppppppppuStack_96c = (undefined **********)0x0;
            local_770 = (undefined ***********)0x61726170;
            ppppppppppuStack_76c = (undefined **********)0x736d;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            local_18 = 0x28;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_770;
            ppppppppppppuVar18[-6] = (undefined ***********)0x41619047;
            FUN_413caa20();
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            local_930 = (undefined ***********)&local_880;
            uStack_92c = 0;
            local_970 = (undefined ***********)0x73616572;
            ppppppppppuStack_96c = (undefined **********)0x6e6f;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_970;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161910b;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)pppppppppppuVar14 + 8);
            *(undefined8 *)((int)pppppppppppuVar14 + 8) = uVar1;
            local_18 = 0x14;
            ppppppppppppuVar18[-5] = (undefined ***********)(uint)bVar26;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161913f;
            uVar13 = FUN_4130ed20();
            ppppppppppppuVar18 = local_974;
            local_974[-1] = (undefined ***********)uVar13;
            local_978 = (undefined ***********)(ppppppppppppuVar18 + -4);
            local_18 = 0x23;
            ppppppppppppuVar18[-5] = (undefined ***********)&local_880;
            ppppppppppppuVar52 = ppppppppppppuVar18 + -6;
            ppppppppppppuVar18[-6] = (undefined ***********)0x4161915f;
            func_0x41d9fa50();
            pppppppppppuVar14 = local_978;
            local_978[3] = (undefined **********)0x0;
            pppppppppppuVar14[2] = (undefined **********)0x0;
            *(byte *)pppppppppppuVar14 = 3;
            local_18 = 0x26;
            *ppppppppppppuVar52 = (undefined ***********)0x18;
            ppppppppppppuVar52[-1] = (undefined ***********)0x41619187;
            pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
            local_958 = (undefined ************)(local_978 + 2);
            *(undefined8 *)(pppppppppppuVar14 + 4) = local_870;
            *pppppppppppuVar14 = (undefined **********)local_880;
            pppppppppppuVar14[1] = (undefined **********)pppppppppppuStack_87c;
            pppppppppppuVar14[2] = (undefined **********)pppppppppppuStack_878;
            pppppppppppuVar14[3] = (undefined **********)pppppppppppuStack_874;
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
            *local_958 = pppppppppppuVar14;
            ppppppppppuStack_76c = (undefined **********)0xba5a7287;
            local_770 = (undefined ***********)0xd7e76ff9;
            ppppppppppuStack_764 = (undefined **********)0x4066ccae;
            ppppppppppuStack_768 = (undefined **********)0x2d725d76;
            uStack_92c = 0;
            local_18 = 0x27;
            *ppppppppppppuVar52 = (undefined ***********)&local_970;
            ppppppppppppuVar52[-1] = (undefined ***********)0x41619299;
            local_970 = (undefined ***********)(undefined ************)0x61726170;
            ppppppppppuStack_96c = (undefined **********)0x736d;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            local_930 = (undefined ***********)&local_770;
            FUN_413caa20();
            ppppppppppuStack_76c = (undefined **********)0xba5a7287;
            local_770 = (undefined ***********)0xd7e76ff9;
            ppppppppppuStack_764 = (undefined **********)0x4066ccae;
            ppppppppppuStack_768 = (undefined **********)0x2d725d76;
            uStack_94c = 0;
            *ppppppppppppuVar52 = (undefined ***********)&local_930;
            ppppppppppppuVar52[-1] = (undefined ***********)0x4161935d;
            local_950 = &local_770;
            local_930 = (undefined ***********)0x706d7564;
            uStack_92c = 0;
            uStack_928 = 0;
            uStack_924 = 0;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = *(byte *)local_978;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(pppppppppppuVar14 + 2);
            *(undefined8 *)(pppppppppppuVar14 + 2) = uVar1;
            local_18 = 0x15;
            *ppppppppppppuVar52 = (undefined ***********)(uint)bVar26;
            ppppppppppppuVar52[-1] = (undefined ***********)0x41619391;
            FUN_4130ed20();
            ppppppppppppuVar18 = local_974;
            uVar12 = local_870._4_4_;
            if (0xf < local_870._4_4_) {
              uVar12 = local_870._4_4_ + 1;
              ppppppppppppuVar29 = (undefined ************)local_880;
              if (0xfff < uVar12) {
                ppppppppppppuVar29 = (undefined ************)local_880[-1];
                pppppppppppuVar27 = (undefined ***********)local_974;
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar29)))
                goto LAB_4161b9b4;
                uVar12 = local_870._4_4_ + 0x24;
              }
              local_974[-1] = (undefined ***********)uVar12;
              ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar29;
              ppppppppppppuVar18[-3] = (undefined ***********)0x416193cf;
              uVar12 = FUN_41da7be5();
            }
            local_904 = ppppppppppppuVar18;
            ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
            local_978 = (undefined ***********)(ppppppppppppuVar18 + -4);
            local_974 = (undefined ************)local_940;
            local_958 = ppppppppppppuStack_93c;
            local_770 = (undefined ***********)0x0;
            ppppppppppuStack_76c = (undefined **********)0x0;
            ppppppppppuStack_768 = (undefined **********)0x0;
            ppppppppppuStack_764 = (undefined **********)0x0;
            local_760 = (undefined ************)0x0;
            ppppppppppppuStack_75c = (undefined ************)0xf;
            local_18 = 0x2a;
            ppppppppppppuVar18[-5] = (undefined ***********)0x48;
            ppppppppppppuVar18[-6] = (undefined ***********)0x0;
            ppppppppppppuVar18[-7] = (undefined ***********)0x0;
            ppppppppppppuVar18[-8] = (undefined ***********)0x41619421;
            FUN_413c5200();
            ppppppppppppuVar29 = local_974;
            iVar15 = (int)local_958 - (int)local_974;
            pppppppppppuVar14 = (undefined ***********)local_880[6];
            local_18 = 0x2b;
            ppppppppppppuVar18[-5] = (undefined ***********)0x1;
            ppppppppppppuVar18[-6] = (undefined ***********)0x0;
            ppppppppppppuVar18[-7] = (undefined ***********)iVar15;
            ppppppppppppuVar18[-8] = (undefined ***********)ppppppppppppuVar29;
            ppppppppppppuVar53 = ppppppppppppuVar18 + -9;
            ppppppppppppuVar18[-9] = (undefined ***********)0x4161944a;
            (*(code *)pppppppppppuVar14)();
            *(undefined4 *)((int)ppppppppppppuVar53 + -0x10) = _DAT_42070950;
            *(undefined4 *)((int)ppppppppppppuVar53 + -0xc) = uRam42070954;
            *(undefined4 *)((int)ppppppppppppuVar53 + -8) = uRam42070958;
            *(undefined4 *)((int)ppppppppppppuVar53 + -4) = uRam4207095c;
            pppppppppppuVar14 = (undefined ***********)local_880[6];
            puVar54 = (undefined1 *)((int)ppppppppppppuVar53 + -0x14);
            *(undefined4 *)((int)ppppppppppppuVar53 + -0x14) = 0x41619467;
            (*(code *)pppppppppppuVar14)();
            *(undefined4 *)(puVar54 + -4) = 0x41619472;
            lVar70 = FUN_41e53470();
            uVar12 = (uint)lVar70;
            if (lVar70 != 0) {
              if (uVar12 == 0) {
                local_760 = (undefined ************)0x0;
                local_770 = (undefined ***********)((uint)local_770 & 0xffffff00);
                ppppppppppppuVar18 = &local_770;
              }
              else {
                if (uVar12 < 0x10) {
                  *(uint *)(puVar54 + -4) = uVar12;
                  *(undefined4 *)(puVar54 + -8) = 0;
                  *(undefined *************)(puVar54 + -0xc) = &local_770;
                  *(undefined4 *)(puVar54 + -0x10) = 0x416194dc;
                  local_760 = (undefined ************)uVar12;
                  _memset(*(void **)(puVar54 + -0xc),*(int *)(puVar54 + -8),
                          *(size_t *)(puVar54 + -4));
                  *(undefined1 *)((int)&local_770 + uVar12) = 0;
                }
                else {
                  puVar54[-0xc] = local_970._0_1_;
                  *(uint *)(puVar54 + -8) = uVar12;
                  *(uint *)(puVar54 + -0x10) = uVar12;
                  *(undefined4 *)(puVar54 + -4) = 0;
                  *(undefined4 *)(puVar54 + -0x14) = 0x416194aa;
                  FUN_413bb300();
                }
                ppppppppppppuVar18 = &local_770;
                if (0xf < ppppppppppppuStack_75c) {
                  ppppppppppppuVar18 = (undefined ************)local_770;
                }
              }
              *(undefined *************)(puVar54 + -4) = local_760;
              *(undefined *************)(puVar54 + -8) = ppppppppppppuVar18;
              *(undefined4 *)(puVar54 + -0xc) = 0x4161950f;
              FUN_41e53550();
            }
            local_880 = (undefined ***********)&PTR_LAB_420717c4;
            pppppppppppuStack_87c = (undefined ***********)&PTR_LAB_42070d8c;
            if (local_834 != (undefined4 *)0x0) {
              puVar3 = (undefined4 *)*local_834;
              *(undefined4 *)(puVar54 + -4) = 1;
              pcVar2 = (code *)*puVar3;
              puVar55 = (undefined4 *)(puVar54 + -8);
              puVar54 = puVar54 + -8;
              *puVar55 = 0x41619533;
              (*pcVar2)();
            }
            local_880 = (undefined ***********)&PTR_LAB_42071244;
            pppppppppppuStack_87c = (undefined ***********)&PTR_LAB_420714d8;
            if (local_848 != (undefined ************)0x0) {
              if (local_850 < local_84c) {
                local_84c = local_850;
              }
              *(uint *)(puVar54 + -4) = local_84c;
              *(undefined4 *)(puVar54 + -8) = 0;
              *(undefined *************)(puVar54 + -0xc) = local_848;
              *(undefined4 *)(puVar54 + -0x10) = 0x4161956b;
              _memset(*(void **)(puVar54 + -0xc),*(int *)(puVar54 + -8),*(size_t *)(puVar54 + -4));
              local_18 = 0x16;
              *(undefined *************)(puVar54 + -4) = local_848;
              *(undefined4 *)(puVar54 + -8) = 0x4161957e;
              thunk_FUN_4203168a();
            }
            if ((undefined4 *)local_870 != (undefined4 *)0x0) {
              puVar3 = (undefined4 *)*(undefined4 *)local_870;
              *(undefined4 *)(puVar54 + -4) = 1;
              pcVar2 = (code *)*puVar3;
              puVar56 = (undefined4 *)(puVar54 + -8);
              puVar54 = puVar54 + -8;
              *puVar56 = 0x41619591;
              (*pcVar2)();
            }
            pppppppppppuVar14 = local_978;
            local_978[3] = (undefined **********)0x0;
            pppppppppppuVar14[2] = (undefined **********)0x0;
            *(byte *)pppppppppppuVar14 = 3;
            local_18 = 0x24;
            *(undefined4 *)(puVar54 + -4) = 0x18;
            *(undefined4 *)(puVar54 + -8) = 0x416195c0;
            pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
            local_974 = (undefined ************)(local_978 + 2);
            *(ulonglong *)(pppppppppppuVar14 + 4) = CONCAT44(ppppppppppppuStack_75c,local_760);
            *pppppppppppuVar14 = (undefined **********)local_770;
            pppppppppppuVar14[1] = ppppppppppuStack_76c;
            pppppppppppuVar14[2] = ppppppppppuStack_768;
            pppppppppppuVar14[3] = ppppppppppuStack_764;
            local_760 = (undefined ************)0x0;
            ppppppppppppuStack_75c = (undefined ************)0xf;
            local_770 = (undefined ***********)((uint)local_770 & 0xffffff00);
            *local_974 = pppppppppppuVar14;
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            uStack_92c = 0;
            local_18 = 0x25;
            *(undefined *************)(puVar54 + -4) = &local_970;
            *(undefined4 *)(puVar54 + -8) = 0x416196d2;
            local_970 = (undefined ***********)(undefined ************)0x61726170;
            ppppppppppuStack_96c = (undefined **********)0x736d;
            ppppppppppuStack_968 = (undefined **********)0x0;
            ppppppppppuStack_964 = (undefined **********)0x0;
            local_930 = (undefined ***********)&local_880;
            FUN_413caa20();
            pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
            local_880 = (undefined ***********)0xd7e76ff9;
            pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
            pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
            uStack_94c = 0;
            *(undefined *************)(puVar54 + -4) = &local_930;
            *(undefined4 *)(puVar54 + -8) = 0x41619796;
            local_950 = &local_880;
            local_930 = (undefined ***********)0x726373;
            uStack_92c = 0;
            uStack_928 = 0;
            uStack_924 = 0;
            pbVar28 = (byte *)FUN_413caa20();
            pppppppppppuVar14 = local_978;
            bVar26 = *pbVar28;
            *pbVar28 = 3;
            *(byte *)local_978 = bVar26;
            uVar1 = *(undefined8 *)(pbVar28 + 8);
            *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(pppppppppppuVar14 + 2);
            *(undefined8 *)(pppppppppppuVar14 + 2) = uVar1;
            local_18 = 0x17;
            *(uint *)(puVar54 + -4) = (uint)bVar26;
            *(undefined4 *)(puVar54 + -8) = 0x416197c8;
            FUN_4130ed20();
            ppppppppppppuVar29 = local_904;
            ppppppppppppuVar18 = local_848;
            if ((undefined ************)0xf < ppppppppppppuStack_75c) {
              ppppppppppppuVar18 = (undefined ************)((int)ppppppppppppuStack_75c + 1);
              ppppppppppppuVar23 = (undefined ************)local_770;
              if ((undefined ************)0xfff < ppppppppppppuVar18) {
                ppppppppppppuVar23 = (undefined ************)local_770[-1];
                pppppppppppuVar27 = (undefined ***********)local_904;
                uVar1 = local_870;
                if ((byte *)0x1f < (byte *)((int)local_770 + (-4 - (int)ppppppppppppuVar23)))
                goto LAB_4161b9b4;
                ppppppppppppuVar18 = ppppppppppppuStack_75c + 9;
              }
              local_904[-1] = (undefined ***********)ppppppppppppuVar18;
              ppppppppppppuVar29[-2] = (undefined ***********)ppppppppppppuVar23;
              ppppppppppppuVar29[-3] = (undefined ***********)0x41619806;
              FUN_41da7be5();
            }
            local_18 = 0x23;
            ppppppppppppuVar29[-1] = (undefined ***********)0x41619818;
            piVar20 = (int *)Requestor_Instance();
            iVar15 = *piVar20;
            ppppppppppppuVar29[-1] = (undefined ***********)&local_8e0;
            ppppppppppppuVar29[-2] = (undefined ***********)&local_880;
            pcVar2 = *(code **)(iVar15 + 0xc);
            ppppppppppppuVar57 = ppppppppppppuVar29 + -3;
            ppppppppppppuVar29[-3] = (undefined ***********)0x4161982d;
            (*pcVar2)();
            bVar26 = extraout_DL;
            if (0xf < local_870._4_4_) {
              ppppppppppppuVar18 = (undefined ************)(local_870._4_4_ + 1);
              ppppppppppppuVar29 = (undefined ************)local_880;
              if ((undefined ************)0xfff < ppppppppppppuVar18) {
                ppppppppppppuVar29 = (undefined ************)local_880[-1];
                pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar57;
                uVar1 = local_870;
                if (0x1f < (uint)((int)local_880 + (-4 - (int)ppppppppppppuVar29)))
                goto LAB_4161b9b4;
                ppppppppppppuVar18 = (undefined ************)(local_870._4_4_ + 0x24);
              }
              *(undefined *************)((int)ppppppppppppuVar57 + -4) = ppppppppppppuVar18;
              *(undefined *************)((int)ppppppppppppuVar57 + -8) = ppppppppppppuVar29;
              *(undefined4 *)((int)ppppppppppppuVar57 + -0xc) = 0x41619868;
              FUN_41da7be5();
              bVar26 = extraout_DL_00;
            }
            local_870 = 0xf00000000;
            local_880 = (undefined ***********)((uint)local_880 & 0xffffff00);
                    /* WARNING: Could not recover jumptable at 0x416198a7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
            uVar13 = (*(code *)CONCAT22((short)((uint)ppppppppppppuVar18 >> 0x10),(ushort)bVar26))()
            ;
            return (undefined ***********)uVar13;
          }
          ppppppppppppuVar34[-1] = (undefined ***********)0x0;
          ppppppppppppuVar34[-2] = (undefined ***********)0x2;
          ppppppppppppuVar35 = ppppppppppppuVar34 + -3;
          ppppppppppppuVar34[-3] = (undefined ***********)0x416179d7;
          ppppppppppppuVar18 = (undefined ************)FUN_4205930c();
          if (ppppppppppppuVar18 != (undefined ************)0xffffffff) {
            *(undefined4 *)((int)ppppppppppppuVar35 + -4) = 0x228;
            *(undefined4 *)((int)ppppppppppppuVar35 + -8) = 0;
            *(undefined *************)((int)ppppppppppppuVar35 + -0xc) = &pppppppppppuStack_67c;
            *(undefined4 *)((int)ppppppppppppuVar35 + -0x10) = 0x416179f5;
            _memset(*(void **)((int)ppppppppppppuVar35 + -0xc),
                    *(int *)((int)ppppppppppppuVar35 + -8),*(size_t *)((int)ppppppppppppuVar35 + -4)
                   );
            local_680 = (undefined ***********)0x22c;
            *(undefined *************)((int)ppppppppppppuVar35 + -4) = &local_680;
            *(undefined *************)((int)ppppppppppppuVar35 + -8) = ppppppppppppuVar18;
            puVar36 = (undefined1 *)((int)ppppppppppppuVar35 + -0xc);
            *(undefined4 *)((int)ppppppppppppuVar35 + -0xc) = 0x41617a0f;
            iVar15 = FUN_42059312();
            ppppppppppppuVar29 = ppppppppppppuVar18;
            while (iVar15 != 0) {
              *(uint *)(puVar36 + -4) = uStack_678;
              *(undefined4 *)(puVar36 + -8) = 0x18;
              puVar37 = puVar36 + -0xc;
              *(undefined4 *)(puVar36 + -0xc) = 0x41617a4c;
              local_978 = (undefined ***********)ppppppppppppuVar29;
              iVar15 = FUN_4205930c();
              if (iVar15 != -1) {
                local_450 = (undefined ***********)0x428;
                *(undefined *************)(puVar37 + -4) = &local_450;
                *(int *)(puVar37 + -8) = iVar15;
                puVar38 = puVar37 + -0xc;
                *(undefined4 *)(puVar37 + -0xc) = 0x41617a6a;
                iVar16 = FUN_4205931e();
                if (iVar16 != 0) {
                  iVar24 = 0x1505;
                  iVar16 = 0;
LAB_41617a80:
                  do {
                    if (auStack_430[iVar16] != 0) {
                      iVar24 = iVar24 * 0x21 + (uint)auStack_430[iVar16];
                      iVar16 = iVar16 + 1;
                      if (iVar16 != 0x100) goto LAB_41617a80;
                    }
                    if (iVar24 == 0x720413f9) {
                      pppppppppppuStack_87c = (undefined ***********)0xba5a7287;
                      local_880 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_874 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_878 = (undefined ***********)0x2d725d76;
                      ppppppppppuStack_76c = (undefined **********)0x0;
                      *(undefined **************)(puVar38 + -4) = &local_6c0;
                      *(undefined4 *)(puVar38 + -8) = 0x41617bbd;
                      local_770 = (undefined ***********)&local_880;
                      local_6c0 = (undefined ************)0x3564;
                      pppppppppppuStack_6bc = (undefined ***********)0x0;
                      uStack_6b8 = 0;
                      uStack_6b4 = 0;
                      local_694 = iVar15;
                      sVar19 = _strlen(*(char **)(puVar38 + -4));
                      *(undefined4 *)(puVar38 + -4) = 0x104;
                      *(undefined *************)(puVar38 + -8) = &local_880;
                      puVar40 = puVar38 + -0xc;
                      *(undefined4 *)(puVar38 + -0xc) = 0x41617bde;
                      local_698 = puVar38;
                      local_688 = &local_6c0;
                      local_684 = sVar19;
                      (*DAT_421b8e2c)();
                      ppppppppppppuStack_93c = (undefined ************)0x0;
                      local_970 = (undefined ***********)0x0;
                      ppppppppppuStack_96c = (undefined **********)0x0;
                      ppppppppppuStack_968 = (undefined **********)0x0;
                      ppppppppppuStack_964 = (undefined **********)0x0;
                      ppppppppppppuStack_95c = (undefined ************)0x0;
                      local_960 = (undefined ************)0x0;
                      *(undefined *************)(puVar40 + -4) = &local_880;
                      *(undefined4 *)(puVar40 + -8) = 0x41617c7f;
                      local_940 = (undefined ***********)&local_970;
                      local_930 = (undefined ***********)0x3233782f;
                      uStack_92c = 0x2e676264;
                      uStack_928 = 0x696e69;
                      uStack_924 = 0;
                      ppppppppppppuVar18 = (undefined ************)_strlen(*(char **)(puVar40 + -4))
                      ;
                      if ((int)ppppppppppppuVar18 < 0) {
                        local_18 = 0x20;
                    /* WARNING: Subroutine does not return */
                        *(undefined4 *)(puVar40 + -4) = 0x4161aaa8;
                        FUN_412cbf50();
                      }
                      local_974 = ppppppppppppuVar18;
                      if (ppppppppppppuVar18 < (undefined ************)0x10) {
                        ppppppppppppuStack_95c = (undefined ************)0xf;
                        *(undefined *************)(puVar40 + -4) = ppppppppppppuVar18;
                        *(undefined *************)(puVar40 + -8) = &local_880;
                        *(undefined *************)(puVar40 + -0xc) = &local_970;
                        *(undefined4 *)(puVar40 + -0x10) = 0x41617caf;
                        local_960 = ppppppppppppuVar18;
                        FUN_4200c9a0();
                        pbVar28 = (byte *)((int)&local_970 + (int)local_974);
                      }
                      else {
                        ppppppppppppuStack_95c = (undefined ************)0xf;
                        ppppppppppppuVar18 =
                             (undefined ************)((uint)ppppppppppppuVar18 | 0xf);
                        if (ppppppppppppuVar18 < (undefined ************)0x17) {
                          ppppppppppppuVar18 = (undefined ************)0x16;
                        }
                        local_18 = 0x20;
                        local_958 = ppppppppppppuVar18;
                        if (ppppppppppppuVar18 < (undefined ************)0xfff) {
                          *(byte **)(puVar40 + -4) = (byte *)((int)ppppppppppppuVar18 + 1);
                          *(undefined4 *)(puVar40 + -8) = 0x41617d08;
                          ppppppppppppuVar18 = (undefined ************)__2_YAPAXI_Z();
                        }
                        else {
                          *(undefined *************)(puVar40 + -4) = ppppppppppppuVar18 + 9;
                          *(undefined4 *)(puVar40 + -8) = 0x41617cef;
                          pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
                          ppppppppppppuVar18 =
                               (undefined ************)((int)pppppppppppuVar14 + 0x23U & 0xffffffe0)
                          ;
                          ppppppppppppuVar18[-1] = pppppppppppuVar14;
                        }
                        local_960 = local_974;
                        ppppppppppppuStack_95c = local_958;
                        *(undefined *************)(puVar40 + -4) = local_974;
                        *(undefined *************)(puVar40 + -8) = &local_880;
                        *(undefined *************)(puVar40 + -0xc) = ppppppppppppuVar18;
                        *(undefined4 *)(puVar40 + -0x10) = 0x41617d2d;
                        local_970 = (undefined ***********)ppppppppppppuVar18;
                        FUN_4200c9a0();
                        pbVar28 = (byte *)((int)local_974 + (int)ppppppppppppuVar18);
                      }
                      *pbVar28 = 0;
                      *(undefined *************)(puVar40 + -4) = &local_930;
                      *(undefined4 *)(puVar40 + -8) = 0x41617d41;
                      sVar19 = _strlen(*(char **)(puVar40 + -4));
                      if ((uint)((int)ppppppppppppuStack_95c - (int)local_960) < sVar19) {
                        local_18 = 0x39;
                        puVar40[-0xc] = local_940._0_1_;
                        *(size_t *)(puVar40 + -4) = sVar19;
                        *(undefined *************)(puVar40 + -8) = &local_930;
                        *(size_t *)(puVar40 + -0x10) = sVar19;
                        *(undefined4 *)(puVar40 + -0x14) = 0x41617d7c;
                        ppppppppppppuVar18 = (undefined ************)FUN_412b5500();
                      }
                      else {
                        ppppppppppppuVar29 = (undefined ************)(sVar19 + (int)local_960);
                        ppppppppppppuVar18 = &local_970;
                        if ((undefined ************)0xf < ppppppppppppuStack_95c) {
                          ppppppppppppuVar18 = (undefined ************)local_970;
                        }
                        *(size_t *)(puVar40 + -4) = sVar19;
                        *(undefined *************)(puVar40 + -8) = &local_930;
                        *(byte **)(puVar40 + -0xc) =
                             (byte *)((int)local_960 + (int)ppppppppppppuVar18);
                        *(undefined4 *)(puVar40 + -0x10) = 0x41617d9a;
                        local_960 = ppppppppppppuVar29;
                        FUN_4200c9a0();
                        *(byte *)((int)ppppppppppppuVar18 + (int)ppppppppppppuVar29) = 0;
                        local_18 = 0x3a;
                        ppppppppppppuVar18 = &local_970;
                      }
                      local_8d0 = *(undefined8 *)(ppppppppppppuVar18 + 4);
                      local_8e0 = *ppppppppppppuVar18;
                      pppppppppppuStack_8dc = ppppppppppppuVar18[1];
                      pppppppppppuStack_8d8 = ppppppppppppuVar18[2];
                      pppppppppppuStack_8d4 = ppppppppppppuVar18[3];
                      ppppppppppppuVar18[4] = (undefined ***********)0x0;
                      ppppppppppppuVar18[5] = (undefined ***********)0xf;
                      *(undefined1 *)ppppppppppppuVar18 = 0;
                      ppppppppppppuVar18 = &local_8e0;
                      if (0xf < local_8d0._4_4_) {
                        ppppppppppppuVar18 = (undefined ************)local_8e0;
                      }
                      local_18 = 0x3a;
                      *(undefined4 *)(puVar40 + -4) = 1;
                      *(undefined4 *)(puVar40 + -8) = 0x40;
                      *(undefined4 *)(puVar40 + -0xc) = 2;
                      *(undefined *************)(puVar40 + -0x10) = ppppppppppppuVar18;
                      *(undefined4 *)(puVar40 + -0x14) = 0x41617e09;
                      FUN_413cf630();
                      pppppppppppuVar27 = (undefined ***********)puVar40;
                      if (0xf < local_8d0._4_4_) {
                        uVar12 = local_8d0._4_4_ + 1;
                        ppppppppppppuVar18 = (undefined ************)local_8e0;
                        if (0xfff < uVar12) {
                          ppppppppppppuVar18 = (undefined ************)local_8e0[-1];
                          uVar1 = local_870;
                          if (0x1f < (uint)((int)local_8e0 + (-4 - (int)ppppppppppppuVar18)))
                          goto LAB_4161b9b4;
                          uVar12 = local_8d0._4_4_ + 0x24;
                        }
                        *(uint *)(puVar40 + -4) = uVar12;
                        *(undefined *************)(puVar40 + -8) = ppppppppppppuVar18;
                        *(undefined4 *)(puVar40 + -0xc) = 0x41617e4a;
                        FUN_41da7be5();
                      }
                      local_8d0 = 0xf00000000;
                      local_8e0 = (undefined ***********)((uint)local_8e0 & 0xffffff00);
                      if ((undefined ************)0xf < ppppppppppppuStack_95c) {
                        ppppppppppppuVar18 =
                             (undefined ************)((int)ppppppppppppuStack_95c + 1);
                        ppppppppppppuVar29 = (undefined ************)local_970;
                        if ((undefined ************)0xfff < ppppppppppppuVar18) {
                          ppppppppppppuVar29 = (undefined ************)local_970[-1];
                          uVar1 = local_870;
                          if (0x1f < (uint)((int)local_970 + (-4 - (int)ppppppppppppuVar29)))
                          goto LAB_4161b9b4;
                          ppppppppppppuVar18 = ppppppppppppuStack_95c + 9;
                        }
                        *(undefined *************)(puVar40 + -4) = ppppppppppppuVar18;
                        *(undefined *************)(puVar40 + -8) = ppppppppppppuVar29;
                        *(undefined4 *)(puVar40 + -0xc) = 0x41617e9d;
                        FUN_41da7be5();
                      }
                      local_18 = 0x2e;
                      *(undefined4 *)(puVar40 + -4) = 0;
                      *(undefined4 *)(puVar40 + -8) = 1;
                      *(undefined **)(puVar40 + -0xc) = &DAT_4217ab99;
                      *(undefined4 *)(puVar40 + -0x10) = 0x41617eba;
                      FUN_412da840();
                      *(undefined4 *)(puVar40 + -4) = 0x41617ec5;
                      FUN_413c7110();
                      local_6a8 = 0;
                      local_6a4 = (undefined ************)0x0;
                      local_6a0 = 0;
                      local_18 = 0x2f;
                      *(int **)(puVar40 + -4) = &local_6a8;
                      puVar41 = (undefined4 *)(puVar40 + -8);
                      *(undefined4 *)(puVar40 + -8) = 0x41617ef9;
                      uVar13 = FUN_41d9f9c0();
                      local_930 = (undefined ***********)((uint)local_930 & 0xffffff00);
                      uStack_928 = 0;
                      *puVar41 = uVar13;
                      *(undefined1 *)(puVar41 + -3) = 5;
                      *puVar41 = 0;
                      puVar41[-1] = 0xd;
                      pppppppppppuStack_8dc = (undefined ***********)0xba5a7287;
                      local_8e0 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_8d4 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_8d8 = (undefined ***********)0x2d725d76;
                      ppppppppppppuStack_93c = (undefined ************)0x0;
                      local_18 = 0x36;
                      puVar41[-4] = &local_970;
                      puVar41[-5] = 0x41617ff3;
                      local_974 = (undefined ************)(puVar41 + -3);
                      local_970 = (undefined ***********)0x65707974;
                      ppppppppppuStack_96c = (undefined **********)0;
                      ppppppppppuStack_968 = (undefined **********)0;
                      ppppppppppuStack_964 = (undefined **********)0;
                      local_958 = (undefined ************)(puVar41 + 1);
                      local_940 = (undefined ***********)&local_8e0;
                      pbVar28 = (byte *)FUN_413caa20();
                      ppppppppppppuVar18 = local_974;
                      bVar26 = *pbVar28;
                      *pbVar28 = *(byte *)local_974;
                      *(byte *)local_974 = bVar26;
                      uVar1 = *(undefined8 *)(pbVar28 + 8);
                      *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)ppppppppppppuVar18 + 8);
                      *(undefined8 *)((int)ppppppppppppuVar18 + 8) = uVar1;
                      local_18 = 0xc;
                      puVar41[-4] = (uint)bVar26;
                      puVar41[-5] = 0x41618029;
                      uVar13 = FUN_4130ed20();
                      ppppppppppppuVar29 = local_958;
                      ppppppppppppuVar42 = local_958 + -1;
                      local_958[-1] = (undefined ***********)uVar13;
                      *ppppppppppppuVar42 = (undefined ***********)0x0;
                      ppppppppppppuVar29[-2] = (undefined ***********)0x0;
                      local_974 = ppppppppppppuVar29 + -4;
                      *(undefined1 *)(ppppppppppppuVar29 + -4) = 3;
                      local_18 = 0x30;
                      ppppppppppppuVar29[-5] = (undefined ***********)&local_688;
                      ppppppppppppuVar29[-6] = (undefined ***********)0x4161805c;
                      uVar13 = FUN_413c3e60();
                      local_904 = (undefined ************)((int)local_974 + 8);
                      *local_904 = (undefined ***********)uVar13;
                      pppppppppppuStack_8dc = (undefined ***********)0xba5a7287;
                      local_8e0 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_8d4 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_8d8 = (undefined ***********)0x2d725d76;
                      local_940 = (undefined ***********)&local_8e0;
                      ppppppppppppuStack_93c = (undefined ************)0x0;
                      local_970 = (undefined ***********)0x61726170;
                      ppppppppppuStack_96c = (undefined **********)0x736d;
                      ppppppppppuStack_968 = (undefined **********)0x0;
                      ppppppppppuStack_964 = (undefined **********)0x0;
                      local_18 = 0x35;
                      ppppppppppppuVar29[-5] = (undefined ***********)&local_970;
                      ppppppppppppuVar29[-6] = (undefined ***********)0x41618139;
                      FUN_413caa20();
                      pppppppppppuStack_8dc = (undefined ***********)0xba5a7287;
                      local_8e0 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_8d4 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_8d8 = (undefined ***********)0x2d725d76;
                      local_950 = &local_8e0;
                      uStack_94c = 0;
                      local_940 = (undefined ***********)0x73616572;
                      ppppppppppppuStack_93c = (undefined ************)0x6e6f;
                      uStack_938 = 0;
                      uStack_934 = 0;
                      ppppppppppppuVar29[-5] = (undefined ***********)&local_940;
                      ppppppppppppuVar29[-6] = (undefined ***********)0x416181fd;
                      pbVar28 = (byte *)FUN_413caa20();
                      ppppppppppppuVar18 = local_974;
                      bVar26 = *pbVar28;
                      *pbVar28 = *(byte *)local_974;
                      *(byte *)local_974 = bVar26;
                      uVar1 = *(undefined8 *)(pbVar28 + 8);
                      *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)((int)ppppppppppppuVar18 + 8);
                      *(undefined8 *)((int)ppppppppppppuVar18 + 8) = uVar1;
                      local_18 = 0xd;
                      ppppppppppppuVar29[-5] = (undefined ***********)(uint)bVar26;
                      ppppppppppppuVar29[-6] = (undefined ***********)0x41618231;
                      uVar13 = FUN_4130ed20();
                      ppppppppppppuVar18 = local_958;
                      local_958[-1] = (undefined ***********)uVar13;
                      local_974 = ppppppppppppuVar18 + -4;
                      local_18 = 0x30;
                      ppppppppppppuVar18[-5] = (undefined ***********)&local_8e0;
                      ppppppppppppuVar43 = ppppppppppppuVar18 + -6;
                      ppppppppppppuVar18[-6] = (undefined ***********)0x41618251;
                      func_0x41d9fa50();
                      ppppppppppppuVar18 = local_974;
                      local_974[3] = (undefined ***********)0x0;
                      ppppppppppppuVar18[2] = (undefined ***********)0x0;
                      *(byte *)ppppppppppppuVar18 = 3;
                      local_18 = 0x33;
                      *ppppppppppppuVar43 = (undefined ***********)0x18;
                      ppppppppppppuVar43[-1] = (undefined ***********)0x41618279;
                      pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
                      local_904 = local_974 + 2;
                      *(undefined8 *)(pppppppppppuVar14 + 4) = local_8d0;
                      *pppppppppppuVar14 = (undefined **********)local_8e0;
                      pppppppppppuVar14[1] = (undefined **********)pppppppppppuStack_8dc;
                      pppppppppppuVar14[2] = (undefined **********)pppppppppppuStack_8d8;
                      pppppppppppuVar14[3] = (undefined **********)pppppppppppuStack_8d4;
                      local_8d0 = 0xf00000000;
                      local_8e0 = (undefined ***********)((uint)local_8e0 & 0xffffff00);
                      *local_904 = pppppppppppuVar14;
                      ppppppppppuStack_96c = (undefined **********)0xba5a7287;
                      local_970 = (undefined ***********)0xd7e76ff9;
                      ppppppppppuStack_964 = (undefined **********)0x4066ccae;
                      ppppppppppuStack_968 = (undefined **********)0x2d725d76;
                      uStack_94c = 0;
                      local_18 = 0x34;
                      *ppppppppppppuVar43 = (undefined ***********)&local_940;
                      ppppppppppppuVar43[-1] = (undefined ***********)0x41618355;
                      local_950 = &local_970;
                      local_940 = (undefined ***********)(undefined ************)0x61726170;
                      ppppppppppppuStack_93c = (undefined ************)0x736d;
                      uStack_938 = 0;
                      uStack_934 = 0;
                      FUN_413caa20();
                      ppppppppppuStack_96c = (undefined **********)0xba5a7287;
                      local_970 = (undefined ***********)0xd7e76ff9;
                      ppppppppppuStack_964 = (undefined **********)0x4066ccae;
                      ppppppppppuStack_968 = (undefined **********)0x2d725d76;
                      local_884 = 0;
                      *ppppppppppppuVar43 = (undefined ***********)&local_950;
                      ppppppppppppuVar43[-1] = (undefined ***********)0x416183fe;
                      local_950 = (undefined ************)0x706d7564;
                      uStack_94c = 0;
                      uStack_948 = 0;
                      uStack_944 = 0;
                      local_888 = &local_970;
                      pbVar28 = (byte *)FUN_413caa20();
                      ppppppppppppuVar18 = local_974;
                      bVar26 = *pbVar28;
                      *pbVar28 = *(byte *)local_974;
                      *(byte *)local_974 = bVar26;
                      uVar1 = *(undefined8 *)(pbVar28 + 8);
                      *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(ppppppppppppuVar18 + 2);
                      *(undefined8 *)(ppppppppppppuVar18 + 2) = uVar1;
                      local_18 = 0xe;
                      *ppppppppppppuVar43 = (undefined ***********)(uint)bVar26;
                      ppppppppppppuVar43[-1] = (undefined ***********)0x41618432;
                      FUN_4130ed20();
                      ppppppppppppuVar18 = local_958;
                      uVar12 = local_8d0._4_4_;
                      if (0xf < local_8d0._4_4_) {
                        uVar12 = local_8d0._4_4_ + 1;
                        ppppppppppppuVar29 = (undefined ************)local_8e0;
                        if (0xfff < uVar12) {
                          ppppppppppppuVar29 = (undefined ************)local_8e0[-1];
                          pppppppppppuVar27 = (undefined ***********)local_958;
                          uVar1 = local_870;
                          if (0x1f < (uint)((int)local_8e0 + (-4 - (int)ppppppppppppuVar29)))
                          goto LAB_4161b9b4;
                          uVar12 = local_8d0._4_4_ + 0x24;
                        }
                        local_958[-1] = (undefined ***********)uVar12;
                        ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar29;
                        ppppppppppppuVar18[-3] = (undefined ***********)0x41618470;
                        uVar12 = FUN_41da7be5();
                      }
                      local_69c = ppppppppppppuVar18;
                      ppppppppppppuVar18[-1] = (undefined ***********)uVar12;
                      local_974 = ppppppppppppuVar18 + -4;
                      local_958 = (undefined ************)local_6a8;
                      local_904 = local_6a4;
                      local_970 = (undefined ***********)0x0;
                      ppppppppppuStack_96c = (undefined **********)0x0;
                      ppppppppppuStack_968 = (undefined **********)0x0;
                      ppppppppppuStack_964 = (undefined **********)0x0;
                      local_960 = (undefined ************)0x0;
                      ppppppppppppuStack_95c = (undefined ************)0xf;
                      local_18 = 0x37;
                      ppppppppppppuVar18[-5] = (undefined ***********)0x48;
                      ppppppppppppuVar18[-6] = (undefined ***********)0x0;
                      ppppppppppppuVar18[-7] = (undefined ***********)0x0;
                      ppppppppppppuVar18[-8] = (undefined ***********)0x416184c2;
                      FUN_413c5200();
                      ppppppppppppuVar29 = local_958;
                      iVar15 = (int)local_904 - (int)local_958;
                      pppppppppppuVar14 = (undefined ***********)local_8e0[6];
                      local_18 = 0x38;
                      ppppppppppppuVar18[-5] = (undefined ***********)0x1;
                      ppppppppppppuVar18[-6] = (undefined ***********)0x0;
                      ppppppppppppuVar18[-7] = (undefined ***********)iVar15;
                      ppppppppppppuVar18[-8] = (undefined ***********)ppppppppppppuVar29;
                      ppppppppppppuVar44 = ppppppppppppuVar18 + -9;
                      ppppppppppppuVar18[-9] = (undefined ***********)0x416184eb;
                      (*(code *)pppppppppppuVar14)();
                      *(undefined4 *)((int)ppppppppppppuVar44 + -0x10) = _DAT_42070950;
                      *(undefined4 *)((int)ppppppppppppuVar44 + -0xc) = uRam42070954;
                      *(undefined4 *)((int)ppppppppppppuVar44 + -8) = uRam42070958;
                      *(undefined4 *)((int)ppppppppppppuVar44 + -4) = uRam4207095c;
                      pppppppppppuVar14 = (undefined ***********)local_8e0[6];
                      puVar45 = (undefined1 *)((int)ppppppppppppuVar44 + -0x14);
                      *(undefined4 *)((int)ppppppppppppuVar44 + -0x14) = 0x41618508;
                      (*(code *)pppppppppppuVar14)();
                      *(undefined4 *)(puVar45 + -4) = 0x41618513;
                      lVar70 = FUN_41e53470();
                      uVar12 = (uint)lVar70;
                      if (lVar70 != 0) {
                        if (uVar12 == 0) {
                          local_960 = (undefined ************)0x0;
                          local_970 = (undefined ***********)((uint)local_970 & 0xffffff00);
                          ppppppppppppuVar18 = &local_970;
                        }
                        else {
                          if (uVar12 < 0x10) {
                            *(uint *)(puVar45 + -4) = uVar12;
                            *(undefined4 *)(puVar45 + -8) = 0;
                            *(undefined *************)(puVar45 + -0xc) = &local_970;
                            *(undefined4 *)(puVar45 + -0x10) = 0x41618564;
                            local_960 = (undefined ************)uVar12;
                            _memset(*(void **)(puVar45 + -0xc),*(int *)(puVar45 + -8),
                                    *(size_t *)(puVar45 + -4));
                            *(undefined1 *)((int)&local_970 + uVar12) = 0;
                          }
                          else {
                            puVar45[-0xc] = local_940._0_1_;
                            *(uint *)(puVar45 + -8) = uVar12;
                            *(uint *)(puVar45 + -0x10) = uVar12;
                            *(undefined4 *)(puVar45 + -4) = 0;
                            *(undefined4 *)(puVar45 + -0x14) = 0x41618544;
                            FUN_413bb300();
                          }
                          ppppppppppppuVar18 = &local_970;
                          if (0xf < ppppppppppppuStack_95c) {
                            ppppppppppppuVar18 = (undefined ************)local_970;
                          }
                        }
                        *(undefined *************)(puVar45 + -4) = local_960;
                        *(undefined *************)(puVar45 + -8) = ppppppppppppuVar18;
                        *(undefined4 *)(puVar45 + -0xc) = 0x41618588;
                        FUN_41e53550();
                      }
                      local_8e0 = (undefined ***********)&PTR_LAB_420717c4;
                      pppppppppppuStack_8dc = (undefined ***********)&PTR_LAB_42070d8c;
                      if (local_894 != (undefined4 *)0x0) {
                        puVar3 = (undefined4 *)*local_894;
                        *(undefined4 *)(puVar45 + -4) = 1;
                        pcVar2 = (code *)*puVar3;
                        puVar46 = (undefined4 *)(puVar45 + -8);
                        puVar45 = puVar45 + -8;
                        *puVar46 = 0x416185ac;
                        (*pcVar2)();
                      }
                      local_8e0 = (undefined ***********)&PTR_LAB_42071244;
                      pppppppppppuStack_8dc = (undefined ***********)&PTR_LAB_420714d8;
                      if (local_8a8 != 0) {
                        if (local_8b0 < local_8ac) {
                          local_8ac = local_8b0;
                        }
                        *(uint *)(puVar45 + -4) = local_8ac;
                        *(undefined4 *)(puVar45 + -8) = 0;
                        *(int *)(puVar45 + -0xc) = local_8a8;
                        *(undefined4 *)(puVar45 + -0x10) = 0x416185e4;
                        _memset(*(void **)(puVar45 + -0xc),*(int *)(puVar45 + -8),
                                *(size_t *)(puVar45 + -4));
                        local_18 = 0xf;
                        *(int *)(puVar45 + -4) = local_8a8;
                        *(undefined4 *)(puVar45 + -8) = 0x416185f7;
                        thunk_FUN_4203168a();
                      }
                      if ((undefined4 *)local_8d0 != (undefined4 *)0x0) {
                        puVar3 = (undefined4 *)*(undefined4 *)local_8d0;
                        *(undefined4 *)(puVar45 + -4) = 1;
                        pcVar2 = (code *)*puVar3;
                        puVar47 = (undefined4 *)(puVar45 + -8);
                        puVar45 = puVar45 + -8;
                        *puVar47 = 0x4161860a;
                        (*pcVar2)();
                      }
                      ppppppppppppuVar18 = local_974;
                      local_974[3] = (undefined ***********)0x0;
                      ppppppppppppuVar18[2] = (undefined ***********)0x0;
                      *(byte *)ppppppppppppuVar18 = 3;
                      local_18 = 0x31;
                      *(undefined4 *)(puVar45 + -4) = 0x18;
                      *(undefined4 *)(puVar45 + -8) = 0x41618639;
                      pppppppppppuVar14 = (undefined ***********)__2_YAPAXI_Z();
                      local_958 = local_974 + 2;
                      *(ulonglong *)(pppppppppppuVar14 + 4) =
                           CONCAT44(ppppppppppppuStack_95c,local_960);
                      *pppppppppppuVar14 = (undefined **********)local_970;
                      pppppppppppuVar14[1] = ppppppppppuStack_96c;
                      pppppppppppuVar14[2] = ppppppppppuStack_968;
                      pppppppppppuVar14[3] = ppppppppppuStack_964;
                      local_960 = (undefined ************)0x0;
                      ppppppppppppuStack_95c = (undefined ************)0xf;
                      local_970 = (undefined ***********)((uint)local_970 & 0xffffff00);
                      *local_958 = pppppppppppuVar14;
                      pppppppppppuStack_8dc = (undefined ***********)0xba5a7287;
                      local_8e0 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_8d4 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_8d8 = (undefined ***********)0x2d725d76;
                      uStack_94c = 0;
                      local_18 = 0x32;
                      *(undefined *************)(puVar45 + -4) = &local_940;
                      *(undefined4 *)(puVar45 + -8) = 0x41618739;
                      local_950 = &local_8e0;
                      local_940 = (undefined ***********)(undefined ************)0x61726170;
                      ppppppppppppuStack_93c = (undefined ************)0x736d;
                      uStack_938 = 0;
                      uStack_934 = 0;
                      FUN_413caa20();
                      pppppppppppuStack_8dc = (undefined ***********)0xba5a7287;
                      local_8e0 = (undefined ***********)0xd7e76ff9;
                      pppppppppppuStack_8d4 = (undefined ***********)0x4066ccae;
                      pppppppppppuStack_8d8 = (undefined ***********)0x2d725d76;
                      local_884 = 0;
                      *(undefined **************)(puVar45 + -4) = &local_950;
                      *(undefined4 *)(puVar45 + -8) = 0x41618815;
                      local_950 = (undefined ************)0x726373;
                      uStack_94c = 0;
                      uStack_948 = 0;
                      uStack_944 = 0;
                      local_888 = &local_8e0;
                      pbVar28 = (byte *)FUN_413caa20();
                      ppppppppppppuVar18 = local_974;
                      bVar26 = *pbVar28;
                      *pbVar28 = 3;
                      *(byte *)local_974 = bVar26;
                      uVar1 = *(undefined8 *)(pbVar28 + 8);
                      *(undefined8 *)(pbVar28 + 8) = *(undefined8 *)(ppppppppppppuVar18 + 2);
                      *(undefined8 *)(ppppppppppppuVar18 + 2) = uVar1;
                      local_18 = 0x10;
                      *(uint *)(puVar45 + -4) = (uint)bVar26;
                      *(undefined4 *)(puVar45 + -8) = 0x41618847;
                      FUN_4130ed20();
                      ppppppppppppuVar18 = local_69c;
                      if ((undefined ************)0xf < ppppppppppppuStack_95c) {
                        ppppppppppppuVar29 =
                             (undefined ************)((int)ppppppppppppuStack_95c + 1);
                        ppppppppppppuVar23 = (undefined ************)local_970;
                        if ((undefined ************)0xfff < ppppppppppppuVar29) {
                          ppppppppppppuVar23 = (undefined ************)local_970[-1];
                          pppppppppppuVar27 = (undefined ***********)local_69c;
                          uVar1 = local_870;
                          if (0x1f < (uint)((int)local_970 + (-4 - (int)ppppppppppppuVar23)))
                          goto LAB_4161b9b4;
                          ppppppppppppuVar29 = ppppppppppppuStack_95c + 9;
                        }
                        local_69c[-1] = (undefined ***********)ppppppppppppuVar29;
                        ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar23;
                        ppppppppppppuVar18[-3] = (undefined ***********)0x41618882;
                        FUN_41da7be5();
                      }
                      local_18 = 0x30;
                      ppppppppppppuVar18[-1] = (undefined ***********)0x41618894;
                      piVar20 = (int *)Requestor_Instance();
                      iVar15 = *piVar20;
                      ppppppppppppuVar18[-1] = (undefined ***********)&local_930;
                      ppppppppppppuVar18[-2] = (undefined ***********)&local_8e0;
                      pcVar2 = *(code **)(iVar15 + 0xc);
                      ppppppppppppuVar48 = ppppppppppppuVar18 + -3;
                      ppppppppppppuVar18[-3] = (undefined ***********)0x416188a6;
                      (*pcVar2)();
                      uVar13 = extraout_EDX;
                      if (0xf < local_8d0._4_4_) {
                        uVar12 = local_8d0._4_4_ + 1;
                        ppppppppppppuVar18 = (undefined ************)local_8e0;
                        if (0xfff < uVar12) {
                          ppppppppppppuVar18 = (undefined ************)local_8e0[-1];
                          pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar48;
                          uVar1 = local_870;
                          if (0x1f < (uint)((int)local_8e0 + (-4 - (int)ppppppppppppuVar18)))
                          goto LAB_4161b9b4;
                          uVar12 = local_8d0._4_4_ + 0x24;
                        }
                        *(uint *)((int)ppppppppppppuVar48 + -4) = uVar12;
                        *(undefined *************)((int)ppppppppppppuVar48 + -8) =
                             ppppppppppppuVar18;
                        *(undefined4 *)((int)ppppppppppppuVar48 + -0xc) = 0x416188e1;
                        FUN_41da7be5();
                        uVar13 = extraout_EDX_00;
                      }
                      local_8d0 = 0xf00000000;
                      local_8e0 = (undefined ***********)((uint)local_8e0 & 0xffffff00);
                    /* WARNING: Could not recover jumptable at 0x41618927. Too many branches */
                    /* WARNING: Treating indirect jump as call */
                      uVar13 = (*(code *)CONCAT22((short)((uint)uVar13 >> 0x10),
                                                  (ushort)uVar13 >> 0xd | (ushort)uVar13 << 3))();
                      return (undefined ***********)uVar13;
                    }
                    *(undefined *************)(puVar38 + -4) = &local_450;
                    *(int *)(puVar38 + -8) = iVar15;
                    puVar39 = (undefined4 *)(puVar38 + -0xc);
                    puVar38 = puVar38 + -0xc;
                    *puVar39 = 0x41617ab5;
                    iVar17 = FUN_42059324();
                    iVar16 = 0;
                    iVar24 = 0x1505;
                  } while (iVar17 != 0);
                }
                *(int *)(puVar38 + -4) = iVar15;
                puVar37 = puVar38 + -8;
                *(undefined4 *)(puVar38 + -8) = 0x41617a27;
                (*DAT_421b8cd0)();
              }
              ppppppppppppuVar18 = (undefined ************)local_978;
              *(undefined *************)(puVar37 + -4) = &local_680;
              *(undefined ************)(puVar37 + -8) = local_978;
              puVar36 = puVar37 + -0xc;
              *(undefined4 *)(puVar37 + -0xc) = 0x41617a37;
              iVar15 = FUN_42059318();
              ppppppppppppuVar29 = (undefined ************)local_978;
            }
            *(undefined *************)(puVar36 + -4) = ppppppppppppuVar18;
            *(undefined4 *)(puVar36 + -8) = 0x41618bb2;
            (*DAT_421b8cd0)();
          }
          ppppppppppppuVar18 = local_908;
          if (0xf < local_8ec) {
            uVar12 = local_8ec + 1;
            ppppppppppppuVar29 = (undefined ************)local_900;
            if (0xfff < uVar12) {
              ppppppppppppuVar29 = (undefined ************)local_900[-1];
              pppppppppppuVar27 = (undefined ***********)local_908;
              uVar1 = local_870;
              if (0x1f < (uint)((int)local_900 + (-4 - (int)ppppppppppppuVar29))) goto LAB_4161b9b4;
              uVar12 = local_8ec + 0x24;
            }
            local_908[-1] = (undefined ***********)uVar12;
            ppppppppppppuVar18[-2] = (undefined ***********)ppppppppppppuVar29;
            ppppppppppppuVar18[-3] = (undefined ***********)0x4161998e;
            FUN_41da7be5();
          }
          pppppppppppuVar27 = (undefined ***********)local_954;
          local_18 = 0x1d;
          local_954[-1] = (undefined ***********)0xb5cb1185;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_450;
          ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x416199b9;
          FUN_412bc730();
          local_880 = (undefined ***********)local_918;
          pppppppppppuStack_878 = (undefined ***********)0x0;
          pppppppppppuStack_87c = (undefined ***********)0x0;
          pppppppppppuStack_874 = (undefined ***********)0x80000000;
          if ((byte)local_918[0] == 1) {
            pppppppppppuStack_87c = (undefined ***********)*(int *)local_910;
            local_18 = 0x53;
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&local_450;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x41619a20;
            pppppppppppuStack_87c = (undefined ***********)FUN_41301510();
          }
          else if ((byte)local_918[0] == 2) {
            pppppppppppuStack_878 = (undefined ***********)((int *)local_910)[1];
          }
          else {
            pppppppppppuStack_874 = (undefined ***********)0x1;
          }
          if (0xf < uStack_43c) {
            uVar12 = uStack_43c + 1;
            ppppppppppppuVar18 = (undefined ************)local_450;
            if (0xfff < uVar12) {
              ppppppppppppuVar18 = (undefined ************)local_450[-1];
              uVar1 = local_870;
              if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar18)))
              goto LAB_4161b9b4;
              uVar12 = uStack_43c + 0x24;
            }
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar12;
            ((undefined ************)pppppppppppuVar27)[-2] =
                 (undefined ***********)ppppppppppppuVar18;
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x41619a6d;
            FUN_41da7be5();
          }
          if ((byte)local_918[0] == 2) {
            local_978 = (undefined ***********)((int *)local_910)[1];
            pppppppppppuVar14 = (undefined ***********)0x80000000;
LAB_41619aad:
            pppppppppppuVar21 = (undefined ***********)0x0;
          }
          else {
            pppppppppppuVar14 = (undefined ***********)0x1;
            if ((byte)local_918[0] != 1) {
              local_978 = (undefined ***********)0x0;
              goto LAB_41619aad;
            }
            local_978 = (undefined ***********)0x0;
            pppppppppppuVar21 = (undefined ***********)*(int *)local_910;
            pppppppppppuVar14 = (undefined ***********)0x80000000;
          }
          if (local_880 != (undefined ***********)local_918) {
            local_978 = local_880;
            local_18 = 0x1d;
            ((undefined ************)pppppppppppuVar27)[-1] =
                 (undefined ***********)s_cannot_compare_iterators_of_diff_42177e1d;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161a3d9;
            FUN_4131bff0();
            local_18 = 0x1f;
            ((undefined ************)pppppppppppuVar27)[-1] = local_978;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_680;
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0xd4;
            ((undefined ************)pppppppppppuVar27)[-4] = (undefined ***********)&local_450;
            ((undefined ************)pppppppppppuVar27)[-5] = (undefined ***********)0x4161a3fe;
            FUN_412c18b0();
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&DAT_421bb064;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_450;
                    /* WARNING: Subroutine does not return */
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x4161a412;
            __CxxThrowException_8();
          }
          if ((byte)local_918[0] == 1) {
            if (pppppppppppuStack_87c != pppppppppppuVar21) goto LAB_41619bd6;
          }
          else if ((byte)local_918[0] == 2) {
            if (pppppppppppuStack_878 != local_978) {
LAB_41619bd6:
              local_958 = (undefined ************)DAT_424f639c[0x23];
              ppppppppppppuVar18 = (undefined ************)DAT_424f639c[0x22];
              while (ppppppppppppuVar18 != local_958) {
                local_954 = (undefined ************)(*ppppppppppppuVar18)[0x23];
                ppppppppppppuVar29 = (undefined ************)(*ppppppppppppuVar18)[0x22];
                local_908 = ppppppppppppuVar18;
                while (ppppppppppppuVar29 != local_954) {
                  pppppppppppuVar14 = *ppppppppppppuVar29;
                  local_18 = 0x1d;
                  local_974 = ppppppppppppuVar29;
                  ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x0;
                  ((undefined ************)pppppppppppuVar27)[-2] =
                       (undefined ***********)&PTR_PTR_4223bb30;
                  ((undefined ************)pppppppppppuVar27)[-3] =
                       (undefined ***********)&PTR_PTR_42239ab0;
                  ((undefined ************)pppppppppppuVar27)[-4] = (undefined ***********)0x0;
                  ((undefined ************)pppppppppppuVar27)[-5] = pppppppppppuVar14;
                  ((undefined ************)pppppppppppuVar27)[-6] =
                       (undefined ***********)0x41619c4e;
                  local_978 = (undefined ***********)FUN_4200a6db();
                  if (local_978 != (undefined ***********)0x0) {
                    ((undefined ************)pppppppppppuVar27)[-1] =
                         (undefined ***********)0x41619c65;
                    uVar13 = FUN_412bd370();
                    ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar13;
                    ((undefined ************)pppppppppppuVar27)[-2] =
                         (undefined ***********)0x41619c6e;
                    FUN_412cf7f0();
                  }
                  ppppppppppppuVar29 = local_974 + 1;
                }
                ppppppppppppuVar18 = local_908 + 1;
              }
            }
          }
          else if (pppppppppppuStack_874 != pppppppppppuVar14) goto LAB_41619bd6;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&DAT_424fdb30;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x41619aff;
          iVar15 = FUN_41daa472();
          bVar26 = DAT_42500680;
          if (iVar15 != 0) {
            local_18 = 0x1d;
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x5;
                    /* WARNING: Subroutine does not return */
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161aa78;
            FUN_41da8afc();
          }
          if (DAT_424fdb5c == 0x7fffffff) {
            DAT_424fdb5c = 0x7ffffffe;
            local_18 = 0x1d;
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x6;
                    /* WARNING: Subroutine does not return */
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161aa96;
            FUN_41da8afc();
          }
          local_978 = pppppppppppuVar27;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x0;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x0;
          uVar12 = (uint)DAT_42500680;
          DAT_42500680 = 0;
          *(byte *)((undefined ************)pppppppppppuVar27 + -4) = bVar26;
          uVar1 = *(undefined8 *)((undefined ************)pppppppppppuVar27 + -2);
          *(undefined8 *)((undefined ************)pppppppppppuVar27 + -2) = _DAT_42500688;
          local_18 = 0x1a;
          ((undefined ************)pppppppppppuVar27)[-5] = (undefined ***********)uVar12;
          ((undefined ************)pppppppppppuVar27)[-6] = (undefined ***********)0x41619b67;
          _DAT_42500688 = uVar1;
          FUN_4130ed20();
          pppppppppppuVar27 = local_978;
          local_18 = 0x4c;
          local_978[-1] = (undefined **********)0x8762076d;
          pppppppppppuVar27[-2] = (undefined **********)&local_450;
          pppppppppppuVar27[-3] = (undefined **********)0x41619b85;
          FUN_412bc730();
          local_880 = (undefined ***********)local_918;
          pppppppppppuStack_878 = (undefined ***********)0x0;
          pppppppppppuStack_87c = (undefined ***********)0x0;
          pppppppppppuStack_874 = (undefined ***********)0x80000000;
          if ((byte)local_918[0] == 1) {
            pppppppppppuStack_87c = (undefined ***********)*(int *)local_910;
            local_18 = 0x52;
            pppppppppppuVar27[-1] = (undefined **********)&local_450;
            pppppppppppuVar27[-2] = (undefined **********)0x41619c91;
            pppppppppppuStack_87c = (undefined ***********)FUN_41301510();
          }
          else if ((byte)local_918[0] == 2) {
            pppppppppppuStack_878 = (undefined ***********)((int *)local_910)[1];
          }
          else {
            pppppppppppuStack_874 = (undefined ***********)0x1;
          }
          if (0xf < uStack_43c) {
            uVar12 = uStack_43c + 1;
            ppppppppppppuVar18 = (undefined ************)local_450;
            if (0xfff < uVar12) {
              ppppppppppppuVar18 = (undefined ************)local_450[-1];
              uVar1 = local_870;
              if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar18)))
              goto LAB_4161b9b4;
              uVar12 = uStack_43c + 0x24;
            }
            pppppppppppuVar27[-1] = (undefined **********)uVar12;
            pppppppppppuVar27[-2] = (undefined **********)ppppppppppppuVar18;
            pppppppppppuVar27[-3] = (undefined **********)0x41619cde;
            FUN_41da7be5();
          }
          pppppppppppuVar21 = (undefined ***********)(uint)(byte)local_918[0];
          pppppppppppuVar14 = (undefined ***********)0x0;
          if (pppppppppppuVar21 == (undefined ***********)0x2) {
            local_978 = (undefined ***********)((int *)local_910)[1];
            pppppppppppuVar25 = (undefined ***********)0x80000000;
          }
          else {
            pppppppppppuVar25 = (undefined ***********)0x1;
            if (pppppppppppuVar21 == (undefined ***********)0x1) {
              pppppppppppuVar14 = (undefined ***********)*(int *)local_910;
              pppppppppppuVar25 = (undefined ***********)0x80000000;
            }
            local_978 = (undefined ***********)0x0;
          }
          if (local_880 != (undefined ***********)local_918) {
            local_978 = local_880;
            local_18 = 0x4c;
            pppppppppppuVar27[-1] =
                 (undefined **********)s_cannot_compare_iterators_of_diff_42177e1d;
            pppppppppppuVar27[-2] = (undefined **********)0x4161a432;
            FUN_4131bff0();
            local_18 = 0x4d;
            pppppppppppuVar27[-1] = (undefined **********)local_978;
            pppppppppppuVar27[-2] = (undefined **********)&local_680;
            pppppppppppuVar27[-3] = (undefined **********)0xd4;
            pppppppppppuVar27[-4] = (undefined **********)&local_450;
            pppppppppppuVar27[-5] = (undefined **********)0x4161a457;
            FUN_412c18b0();
            pppppppppppuVar27[-1] = (undefined **********)&DAT_421bb064;
            pppppppppppuVar27[-2] = (undefined **********)&local_450;
                    /* WARNING: Subroutine does not return */
            pppppppppppuVar27[-3] = (undefined **********)0x4161a46b;
            __CxxThrowException_8();
          }
          if (pppppppppppuVar21 == (undefined ***********)0x1) {
            if (pppppppppppuStack_87c != pppppppppppuVar14) goto LAB_41619d72;
          }
          else if (pppppppppppuVar21 == (undefined ***********)0x2) {
            pppppppppppuVar21 = local_978;
            if (pppppppppppuStack_878 != local_978) {
LAB_41619d72:
              local_18 = 0x4c;
              local_974 = (undefined ************)pppppppppppuVar27;
              pppppppppppuVar27[-1] = (undefined **********)pppppppppppuVar21;
              local_978 = pppppppppppuVar27 + -4;
              pppppppppppuVar27[-5] = (undefined **********)0x41619d87;
              uVar13 = FUN_412bd370();
              pppppppppppuVar27[-5] = (undefined **********)uVar13;
              pppppppppppuVar27[-6] = (undefined **********)0x41619d90;
              FUN_413174e0();
              pppppppppppuVar14 = local_978;
              bVar26 = *(byte *)local_978;
              *(byte *)local_978 = DAT_42500680;
              uVar1 = *(undefined8 *)(pppppppppppuVar14 + 2);
              *(undefined8 *)(pppppppppppuVar14 + 2) = _DAT_42500688;
              local_18 = 0x1b;
              pppppppppppuVar27[-5] = (undefined **********)(uint)DAT_42500680;
              pppppppppppuVar27[-6] = (undefined **********)0x41619dd4;
              DAT_42500680 = bVar26;
              _DAT_42500688 = uVar1;
              FUN_4130ed20();
              pppppppppppuVar27 = (undefined ***********)local_974;
            }
          }
          else if (pppppppppppuStack_874 != pppppppppppuVar25) goto LAB_41619d72;
          local_18 = 0x4c;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x25b9e7aa;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_450;
          ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x41619df2;
          FUN_412bc730();
          if ((byte)local_918[0] == 1) {
            local_18 = 0x50;
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&local_450;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x41619e26;
            pppppppppppuVar21 = (undefined ***********)FUN_41301510();
            pppppppppppuVar14 = (undefined ***********)0x0;
LAB_41619e28:
            ppppppppppppuVar18 = (undefined ************)0x0;
          }
          else {
            if ((byte)local_918[0] == 2) {
              pppppppppppuVar14 = *(undefined ************)((int)(int *)local_910 + 4);
              pppppppppppuVar21 = (undefined ***********)0x0;
              goto LAB_41619e28;
            }
            pppppppppppuVar14 = (undefined ***********)0x0;
            ppppppppppppuVar18 = (undefined ************)CONCAT31((int3)((uint)extraout_ECX >> 8),1)
            ;
            pppppppppppuVar21 = (undefined ***********)0x0;
          }
          if (0xf < uStack_43c) {
            uVar12 = uStack_43c + 1;
            ppppppppppppuVar29 = (undefined ************)local_450;
            local_978 = pppppppppppuVar21;
            local_974 = ppppppppppppuVar18;
            if (0xfff < uVar12) {
              ppppppppppppuVar29 = (undefined ************)local_450[-1];
              uVar1 = local_870;
              if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar29)))
              goto LAB_4161b9b4;
              uVar12 = uStack_43c + 0x24;
            }
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar12;
            ((undefined ************)pppppppppppuVar27)[-2] =
                 (undefined ***********)ppppppppppppuVar29;
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x41619e74;
            FUN_41da7be5();
            pppppppppppuVar21 = local_978;
            ppppppppppppuVar18 = local_974;
          }
          if ((byte)local_918[0] == 2) {
            if (pppppppppppuVar14 != (undefined ***********)((int *)local_910)[1])
            goto LAB_41619eae;
          }
          else if ((byte)local_918[0] == 1) {
            if (pppppppppppuVar21 != (undefined ***********)*(int *)local_910) {
LAB_41619eae:
              if (DAT_425006a8 != DAT_425006ac) {
                DAT_425006ac = DAT_425006a8;
              }
              if ((byte)local_918[0] != 2) {
                if ((byte)local_918[0] != 1) {
                  local_18 = 0x4c;
                  ((undefined ************)pppppppppppuVar27)[-1] =
                       (undefined ***********)s_cannot_get_value_421790ab;
                  ((undefined ************)pppppppppppuVar27)[-2] =
                       (undefined ***********)0x4161ab12;
                  FUN_4131bff0();
                  local_18 = 0x4f;
                  ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)local_918
                  ;
                  ((undefined ************)pppppppppppuVar27)[-2] =
                       (undefined ***********)&local_680;
                  ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0xd6;
                  ((undefined ************)pppppppppppuVar27)[-4] =
                       (undefined ***********)&local_450;
                  ((undefined ************)pppppppppppuVar27)[-5] =
                       (undefined ***********)0x4161ab38;
                  FUN_412c18b0();
                  ((undefined ************)pppppppppppuVar27)[-1] =
                       (undefined ***********)&DAT_421bb064;
                  ((undefined ************)pppppppppppuVar27)[-2] =
                       (undefined ***********)&local_450;
                    /* WARNING: Subroutine does not return */
                  ((undefined ************)pppppppppppuVar27)[-3] =
                       (undefined ***********)0x4161ab4c;
                  __CxxThrowException_8();
                }
                pppppppppppuVar14 = pppppppppppuVar21 + 10;
              }
              local_450 = (undefined ***********)0x0;
              ppppppppppppuStack_44c = (undefined ************)0x0;
              uStack_448 = 0;
              local_18 = 0x4e;
              ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&local_450;
              ((undefined ************)pppppppppppuVar27)[-2] = pppppppppppuVar14;
              ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x41619f14;
              FUN_41541590();
              local_958 = ppppppppppppuStack_44c;
              ppppppppppppuVar30 = (undefined ************)local_450;
              pppppppppppuVar14 = local_930;
              uVar9 = local_910;
              ppppppppppppuVar18 = (undefined ************)local_8e0;
              pppppppppppuVar21 = pppppppppppuStack_8dc;
              ppppppppppppuVar29 = (undefined ************)local_880;
              pppppppppppuVar25 = pppppppppppuStack_87c;
              uVar1 = local_870;
              ppppppppppppuVar23 = (undefined ************)local_450;
              ppppppppppppuVar7 = ppppppppppppuStack_44c;
              uVar12 = uStack_448;
              puVar36 = local_24;
              if (local_450 != (undefined ***********)ppppppppppppuStack_44c) {
                do {
                  local_978 = *ppppppppppppuVar30;
                  if (DAT_424fdb6c == (undefined ********)0x0) {
                    pppppppuVar22 = (undefined *******)0x0;
                  }
                  else {
                    pppppppuVar22 = *DAT_424fdb6c;
                  }
                  ppppppppppppuVar18 = (undefined ************)DAT_424fdb78;
                  if (DAT_424fdb7c != 0) {
                    local_908 = (undefined ************)DAT_424fdb6c;
                    local_904 = (undefined ************)(DAT_424fdb7c + (int)DAT_424fdb78);
                    local_974 = (undefined ************)pppppppuVar22[1];
                    ppppppppppppuVar29 = (undefined ************)DAT_424fdb78;
                    iVar15 = DAT_424fdb7c;
                    do {
                      if (((undefined ***********)
                           local_974[(uint)ppppppppppppuVar29 & (int)pppppppuVar22[2] - 1U][2] ==
                           local_978) &&
                         (ppppppppppppuVar18 = ppppppppppppuVar29, local_954 = ppppppppppppuVar30,
                         *(char *)(local_974[(uint)ppppppppppppuVar29 & (int)pppppppuVar22[2] - 1U]
                                  + 0x1c) == '\0')) break;
                      ppppppppppppuVar29 = (undefined ************)((int)ppppppppppppuVar29 + 1);
                      iVar15 = iVar15 + -1;
                      ppppppppppppuVar18 = local_904;
                      local_954 = ppppppppppppuVar30;
                    } while (iVar15 != 0);
                  }
                  local_680 = local_978;
                  if ((ppppppppppppuVar18 !=
                       (undefined ************)(DAT_424fdb7c + (int)DAT_424fdb78)) &&
                     ((*DAT_424fdb6c)[1][(int)(*DAT_424fdb6c)[2] - 1U & (uint)ppppppppppppuVar18] !=
                      (undefined *****)0x0)) {
                    if (DAT_425006ac == DAT_425006b0) {
                      local_18 = 0x51;
                      ((undefined ************)pppppppppppuVar27)[-1] =
                           (undefined ***********)&local_680;
                      ((undefined ************)pppppppppppuVar27)[-2] =
                           (undefined ***********)DAT_425006ac;
                      ((undefined ************)pppppppppppuVar27)[-3] =
                           (undefined ***********)0x4161a031;
                      local_954 = ppppppppppppuVar30;
                      FUN_412f0f50();
                      ppppppppppppuVar30 = local_954;
                    }
                    else {
                      *DAT_425006ac = local_978;
                      DAT_425006ac = DAT_425006ac + 1;
                    }
                  }
                  ppppppppppppuVar30 = ppppppppppppuVar30 + 1;
                  pppppppppppuVar14 = local_930;
                  uVar9 = local_910;
                  ppppppppppppuVar18 = (undefined ************)local_8e0;
                  pppppppppppuVar21 = pppppppppppuStack_8dc;
                  ppppppppppppuVar29 = (undefined ************)local_880;
                  pppppppppppuVar25 = pppppppppppuStack_87c;
                  uVar1 = local_870;
                  ppppppppppppuVar23 = (undefined ************)local_450;
                  ppppppppppppuVar7 = ppppppppppppuStack_44c;
                  uVar12 = uStack_448;
                  puVar36 = local_24;
                } while (ppppppppppppuVar30 != local_958);
              }
              local_930 = pppppppppppuVar14;
              local_910 = uVar9;
              local_8e0 = (undefined ***********)ppppppppppppuVar18;
              pppppppppppuStack_8dc = pppppppppppuVar21;
              local_880 = (undefined ***********)ppppppppppppuVar29;
              pppppppppppuStack_87c = pppppppppppuVar25;
              local_870 = uVar1;
              local_450 = (undefined ***********)ppppppppppppuVar23;
              ppppppppppppuStack_44c = ppppppppppppuVar7;
              uStack_448 = uVar12;
              local_24 = puVar36;
              if (ppppppppppppuVar23 != (undefined ************)0x0) {
                uVar12 = uVar12 - (int)ppppppppppppuVar23;
                pppppppppppuVar14 = (undefined ***********)ppppppppppppuVar23;
                if (0xfff < uVar12) {
                  pppppppppppuVar14 = ppppppppppppuVar23[-1];
                  if ((byte *)0x1f <
                      (byte *)((int)ppppppppppppuVar23 + (-4 - (int)pppppppppppuVar14)))
                  goto LAB_4161b9b4;
                  uVar12 = uVar12 + 0x23;
                }
                ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar12;
                ((undefined ************)pppppppppppuVar27)[-2] = pppppppppppuVar14;
                ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x4161a06f;
                FUN_41da7be5();
              }
              local_18 = 0x1d;
            }
          }
          else if ((char)ppppppppppppuVar18 == '\0') goto LAB_41619eae;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&DAT_424fdb30;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161a086;
          FUN_41daa4a4();
          local_18 = 0x1d;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161a09d;
          FUN_41b57090();
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161a0a7;
          FUN_41b59810();
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161a0b2;
          FUN_41529ea0();
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x733ee64a;
          ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_450;
          ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x4161a0c3;
          FUN_412bc730();
          local_880 = (undefined ***********)local_918;
          pppppppppppuStack_878 = (undefined ***********)0x0;
          pppppppppppuStack_87c = (undefined ***********)0x0;
          pppppppppppuStack_874 = (undefined ***********)0x80000000;
          if ((byte)local_918[0] == 1) {
            uVar13 = *(int *)local_910;
            local_18 = 0x4b;
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&local_450;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161a12a;
            pppppppppppuStack_87c = (undefined ***********)uVar13;
            pppppppppppuStack_87c = (undefined ***********)FUN_41301510();
          }
          else if ((byte)local_918[0] == 2) {
            pppppppppppuStack_878 = (undefined ***********)((int *)local_910)[1];
          }
          else {
            pppppppppppuStack_874 = (undefined ***********)0x1;
          }
          if (0xf < uStack_43c) {
            uVar12 = uStack_43c + 1;
            ppppppppppppuVar18 = (undefined ************)local_450;
            if (0xfff < uVar12) {
              ppppppppppppuVar18 = (undefined ************)local_450[-1];
              uVar1 = local_870;
              if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar18)))
              goto LAB_4161b9b4;
              uVar12 = uStack_43c + 0x24;
            }
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar12;
            ((undefined ************)pppppppppppuVar27)[-2] =
                 (undefined ***********)ppppppppppppuVar18;
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x4161a177;
            FUN_41da7be5();
          }
          pppppppppppuVar14 = (undefined ***********)0x0;
          if ((byte)local_918[0] == 2) {
            local_978 = (undefined ***********)((int *)local_910)[1];
            pppppppppppuVar21 = (undefined ***********)0x80000000;
          }
          else {
            pppppppppppuVar21 = (undefined ***********)0x1;
            if ((byte)local_918[0] == 1) {
              pppppppppppuVar14 = (undefined ***********)*(int *)local_910;
              pppppppppppuVar21 = (undefined ***********)0x80000000;
            }
            local_978 = (undefined ***********)0x0;
          }
          if (local_880 != (undefined ***********)local_918) {
            local_978 = local_880;
            local_18 = 0x1d;
            ((undefined ************)pppppppppppuVar27)[-1] =
                 (undefined ***********)s_cannot_compare_iterators_of_diff_42177e1d;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161a48b;
            FUN_4131bff0();
            local_18 = 0x1e;
            ((undefined ************)pppppppppppuVar27)[-1] = local_978;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_680;
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0xd4;
            ((undefined ************)pppppppppppuVar27)[-4] = (undefined ***********)&local_450;
            ((undefined ************)pppppppppppuVar27)[-5] = (undefined ***********)0x4161a4b0;
            FUN_412c18b0();
            ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)&DAT_421bb064;
            ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)&local_450;
                    /* WARNING: Subroutine does not return */
            ((undefined ************)pppppppppppuVar27)[-3] = (undefined ***********)0x4161a4c4;
            __CxxThrowException_8();
          }
          if ((byte)local_918[0] == 1) {
            local_18 = 0x1d;
            if (pppppppppppuStack_87c != pppppppppppuVar14) goto LAB_4161a208;
          }
          else if ((byte)local_918[0] == 2) {
            local_18 = 0x1d;
            if (pppppppppppuStack_878 != local_978) {
LAB_4161a208:
              local_18 = 0x1d;
              local_978 = (undefined ***********)DAT_42501aa8;
              ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161a21b;
              uVar13 = FUN_412bd370();
              ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)uVar13;
              ((undefined ************)pppppppppppuVar27)[-2] = (undefined ***********)0x4161a224;
              FUN_415224b0();
            }
          }
          else {
            local_18 = 0x1d;
            if (pppppppppppuStack_874 != pppppppppppuVar21) goto LAB_4161a208;
          }
          ppppppuVar4 = (*DAT_424b005c)[1];
          ppppppppppppuVar18 = (undefined ************)pppppppppppuVar27 + -1;
          ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161a22f;
          (*(code *)ppppppuVar4)();
          *(undefined4 *)((int)ppppppppppppuVar18 + -4) = 0xc28c7547;
          *(undefined *************)((int)ppppppppppppuVar18 + -8) = &local_450;
          *(undefined4 *)((int)ppppppppppppuVar18 + -0xc) = 0x4161a240;
          FUN_412bc730();
          local_680 = (undefined ***********)local_918;
          uStack_678 = 0;
          pppppppppppuStack_67c = (undefined ***********)0x0;
          uStack_674 = 0x80000000;
          if ((byte)local_918[0] == 1) {
            pppppppppppuVar14 = (undefined ***********)*(int *)local_910;
            local_18 = 0x4a;
            *(undefined *************)((int)ppppppppppppuVar18 + -4) = &local_450;
            *(undefined4 *)((int)ppppppppppppuVar18 + -8) = 0x4161a2ab;
            pppppppppppuStack_67c = pppppppppppuVar14;
            pppppppppppuStack_67c = (undefined ***********)FUN_41301510();
            ppppppppppppuVar29 = (undefined ************)0x0;
LAB_4161a2c3:
            iVar15 = 0;
          }
          else {
            if ((byte)local_918[0] != 2) {
              uStack_674 = 1;
              ppppppppppppuVar29 =
                   (undefined ************)CONCAT31((int3)((uint)extraout_EDX_01 >> 8),1);
              goto LAB_4161a2c3;
            }
            iVar15 = ((int *)local_910)[1];
            ppppppppppppuVar29 = (undefined ************)0x0;
            uStack_678 = iVar15;
          }
          pppppppppppuVar14 = pppppppppppuStack_67c;
          if (0xf < uStack_43c) {
            uVar12 = uStack_43c + 1;
            ppppppppppppuVar23 = (undefined ************)local_450;
            local_974 = ppppppppppppuVar29;
            if (0xfff < uVar12) {
              ppppppppppppuVar23 = (undefined ************)local_450[-1];
              pppppppppppuVar27 = (undefined ***********)ppppppppppppuVar18;
              local_978 = pppppppppppuStack_67c;
              uVar1 = local_870;
              if ((byte *)0x1f < (byte *)((int)local_450 + (-4 - (int)ppppppppppppuVar23))) {
LAB_4161b9b4:
                local_870 = uVar1;
                    /* WARNING: Subroutine does not return */
                ((undefined ************)pppppppppppuVar27)[-1] = (undefined ***********)0x4161b9b9;
                FUN_42028cef();
              }
              uVar12 = uStack_43c + 0x24;
            }
            *(uint *)((int)ppppppppppppuVar18 + -4) = uVar12;
            *(undefined *************)((int)ppppppppppppuVar18 + -8) = ppppppppppppuVar23;
            *(undefined4 *)((int)ppppppppppppuVar18 + -0xc) = 0x4161a305;
            local_978 = pppppppppppuStack_67c;
            FUN_41da7be5();
            pppppppppppuVar14 = local_978;
            ppppppppppppuVar29 = local_974;
          }
          if ((byte)local_918[0] == 2) {
            bVar69 = iVar15 == ((int *)local_910)[1];
LAB_4161a329:
            local_18 = 0x1d;
            if (!bVar69) {
LAB_4161a345:
              local_18 = 0x1d;
              local_978 = (undefined ***********)DAT_424b005c;
              *(undefined4 *)((int)ppppppppppppuVar18 + -4) = 0x4161a358;
              uVar13 = FUN_412bd370();
              ppppppppppuVar5 = *local_978;
              *(undefined4 *)((int)ppppppppppppuVar18 + -4) = uVar13;
              pppppppppuVar6 = ppppppppppuVar5[8];
              puVar58 = (undefined4 *)((int)ppppppppppppuVar18 + -8);
              ppppppppppppuVar18 = (undefined ************)((int)ppppppppppppuVar18 + -8);
              *puVar58 = 0x4161a361;
              (*(code *)pppppppppuVar6)();
            }
          }
          else {
            if ((byte)local_918[0] == 1) {
              bVar69 = pppppppppppuVar14 == (undefined ***********)*(int *)local_910;
              goto LAB_4161a329;
            }
            local_18 = 0x1d;
            if ((char)ppppppppppppuVar29 == '\0') goto LAB_4161a345;
          }
          *(undefined4 *)((int)ppppppppppppuVar18 + -4) = 0x4161a36c;
          FUN_413f3200();
          *(undefined4 *)((int)ppppppppppppuVar18 + -4) = 0x4161a371;
          FUN_4146eb60();
          *(undefined4 *)((int)ppppppppppppuVar18 + -4) = 0x4161a37c;
          uVar13 = FUN_4158ec40();
          _DAT_424fdb84 = 1;
          local_978 = (undefined ***********)CONCAT31((int3)((uint)uVar13 >> 8),1);
          goto LAB_4161a38b;
        }
        pppppppppppuStack_67c = (undefined ***********)0xba5a72f5;
        local_450 = (undefined ***********)0x2d725d76;
      }
      else {
        pppppppppppuStack_67c = (undefined ***********)0x880152f5;
        local_450 = (undefined ***********)0x2d725d2b;
      }
      pppppppppppuStack_67c = (undefined ***********)((uint)pppppppppppuStack_67c ^ 0xba5a7287);
      uStack_678 = (uint)local_450 ^ 0x2d725d76;
      pppppppppppuStack_87c = (undefined ***********)0x9a3f01e9;
      local_880 = (undefined ***********)0xb28406b5;
      ppppppppppppuStack_44c = (undefined ************)0x4066e2dc;
      local_450 = (undefined ***********)0x42002f13;
LAB_4161a754:
      ppppppppppppuVar18 = ppppppppppppuStack_44c;
      pppppppppppuVar14 = local_450;
      uStack_674 = 0;
      local_680 = (undefined ***********)0x6f727245;
      ppppppppppppuStack_44c = (undefined ************)0xba5a7287;
      local_450 = (undefined ***********)0xd7e76ff9;
      uStack_444 = 0x4066ccae;
      uStack_448 = 0x2d725d76;
      ppppppppppuStack_76c = (undefined **********)0x0;
      ppppppppppppuVar32[-1] = (undefined ***********)0x0;
      ppppppppppppuVar32[-2] = (undefined ***********)&local_680;
      ppppppppppppuVar32[-3] = (undefined ***********)&local_880;
      ppppppppppppuVar32[-4] = (undefined ***********)0x0;
      ppppppppppppuVar59 = ppppppppppppuVar32 + -5;
      ppppppppppppuVar32[-5] = (undefined ***********)0x4161a809;
      local_880 = (undefined ***********)((uint)local_880 ^ 0xd7e76ff9);
      pppppppppppuStack_87c = (undefined ***********)((uint)pppppppppppuStack_87c ^ 0xba5a7287);
      pppppppppppuStack_878 = (undefined ***********)((uint)pppppppppppuVar14 ^ 0x2d725d76);
      pppppppppppuStack_874 = (undefined ***********)((uint)ppppppppppppuVar18 ^ 0x4066ccae);
      local_770 = (undefined ***********)&local_450;
      (*DAT_421b9040)();
      *(undefined4 *)((int)ppppppppppppuVar59 + -4) = 0;
                    /* WARNING: Subroutine does not return */
      *(undefined4 *)((int)ppppppppppppuVar59 + -8) = 0x4161a810;
      FUN_42026080();
    }
    local_978 = (undefined ***********)0x0;
  }
LAB_4161a38b:
  local_18 = 0x1c;
  *(uint *)((int)ppppppppppppuVar18 + -4) = (uint)(byte)local_918[0];
  *(undefined4 *)((int)ppppppppppppuVar18 + -8) = 0x4161a3a2;
  FUN_4130ed20();
LAB_4161a3a5:
  *unaff_FS_OFFSET = local_20;
  return local_978;
}
```
