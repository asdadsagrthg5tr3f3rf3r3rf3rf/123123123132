# json_token_parser

Листинги Ghidra и инструкции x86 из nl.bin. Адреса инструкций рассчитаны от базы 0x412A0000.

## scanNumberToken · 0x41548ea0

nl.bin · x86 0x41548ea0–0x41548fc9

```cpp
41548ea0:	56                                              	push   esi
41548ea1:	83 ec 0c                                        	sub    esp,0xc
41548ea4:	89 ce                                           	mov    esi,ecx
41548ea6:	a1 00 27 26 42                                  	mov    eax,ds:0x42262700
41548eab:	31 e0                                           	xor    eax,esp
41548ead:	89 44 24 08                                     	mov    DWORD PTR [esp+0x8],eax
41548eb1:	83 79 14 00                                     	cmp    DWORD PTR [ecx+0x14],0x0
41548eb5:	75 19                                           	jne    0x41548ed0
41548eb7:	89 f1                                           	mov    ecx,esi
41548eb9:	e8 c2 e4 ff ff                                  	call   0x41547380
41548ebe:	84 c0                                           	test   al,al
41548ec0:	74 53                                           	je     0x41548f15
41548ec2:	66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00       	data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
41548ed0:	89 f1                                           	mov    ecx,esi
41548ed2:	e8 69 7a 00 00                                  	call   0x41550940
41548ed7:	80 7e 08 00                                     	cmp    BYTE PTR [esi+0x8],0x0
41548edb:	8b 46 0c                                        	mov    eax,DWORD PTR [esi+0xc]
41548ede:	74 12                                           	je     0x41548ef2
41548ee0:	83 f8 2f                                        	cmp    eax,0x2f
41548ee3:	75 0d                                           	jne    0x41548ef2
41548ee5:	89 f1                                           	mov    ecx,esi
41548ee7:	e8 24 9d 00 00                                  	call   0x41552c10
41548eec:	84 c0                                           	test   al,al
41548eee:	75 e0                                           	jne    0x41548ed0
41548ef0:	eb 2a                                           	jmp    0x41548f1c
41548ef2:	40                                              	inc    eax
41548ef3:	83 f8 7e                                        	cmp    eax,0x7e
41548ef6:	77 42                                           	ja     0x41548f3a
41548ef8:	ff 24 85 cc 8f 54 41                            	jmp    DWORD PTR [eax*4+0x41548fcc]
41548eff:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
41548f03:	31 e1                                           	xor    ecx,esp
41548f05:	e8 52 ed 85 00                                  	call   0x41da7c5c
41548f0a:	89 f1                                           	mov    ecx,esi
41548f0c:	83 c4 0c                                        	add    esp,0xc
41548f0f:	5e                                              	pop    esi
41548f10:	e9 7b 66 00 00                                  	jmp    0x4154f590
41548f15:	c7 46 44 b9 8a 17 42                            	mov    DWORD PTR [esi+0x44],0x42178ab9
41548f1c:	be 0e 00 00 00                                  	mov    esi,0xe
41548f21:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
41548f25:	31 e1                                           	xor    ecx,esp
41548f27:	e8 30 ed 85 00                                  	call   0x41da7c5c
41548f2c:	89 f0                                           	mov    eax,esi
41548f2e:	83 c4 0c                                        	add    esp,0xc
41548f31:	5e                                              	pop    esi
41548f32:	c3                                              	ret
41548f33:	be 0f 00 00 00                                  	mov    esi,0xf
41548f38:	eb e7                                           	jmp    0x41548f21
41548f3a:	c7 46 44 58 8c 17 42                            	mov    DWORD PTR [esi+0x44],0x42178c58
41548f41:	eb d9                                           	jmp    0x41548f1c
41548f43:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
41548f47:	31 e1                                           	xor    ecx,esp
41548f49:	e8 0e ed 85 00                                  	call   0x41da7c5c
41548f4e:	89 f1                                           	mov    ecx,esi
41548f50:	83 c4 0c                                        	add    esp,0xc
41548f53:	5e                                              	pop    esi
41548f54:	e9 77 c5 ff ff                                  	jmp    0x415454d0
41548f59:	be 0d 00 00 00                                  	mov    esi,0xd
41548f5e:	eb c1                                           	jmp    0x41548f21
41548f60:	be 0c 00 00 00                                  	mov    esi,0xc
41548f65:	eb ba                                           	jmp    0x41548f21
41548f67:	be 08 00 00 00                                  	mov    esi,0x8
41548f6c:	eb b3                                           	jmp    0x41548f21
41548f6e:	be 0a 00 00 00                                  	mov    esi,0xa
41548f73:	eb ac                                           	jmp    0x41548f21
41548f75:	c6 44 24 04 65                                  	mov    BYTE PTR [esp+0x4],0x65
41548f7a:	c7 04 24 66 61 6c 73                            	mov    DWORD PTR [esp],0x736c6166
41548f81:	89 e0                                           	mov    eax,esp
41548f83:	89 f1                                           	mov    ecx,esi
41548f85:	6a 02                                           	push   0x2
41548f87:	6a 05                                           	push   0x5
41548f89:	eb 1e                                           	jmp    0x41548fa9
41548f8b:	c7 04 24 6e 75 6c 6c                            	mov    DWORD PTR [esp],0x6c6c756e
41548f92:	89 e0                                           	mov    eax,esp
41548f94:	89 f1                                           	mov    ecx,esi
41548f96:	6a 03                                           	push   0x3
41548f98:	eb 0d                                           	jmp    0x41548fa7
41548f9a:	c7 04 24 74 72 75 65                            	mov    DWORD PTR [esp],0x65757274
41548fa1:	89 e0                                           	mov    eax,esp
41548fa3:	89 f1                                           	mov    ecx,esi
41548fa5:	6a 01                                           	push   0x1
41548fa7:	6a 04                                           	push   0x4
41548fa9:	50                                              	push   eax
41548faa:	e8 11 99 00 00                                  	call   0x415528c0
41548faf:	89 c6                                           	mov    esi,eax
41548fb1:	e9 6b ff ff ff                                  	jmp    0x41548f21
41548fb6:	be 09 00 00 00                                  	mov    esi,0x9
41548fbb:	e9 61 ff ff ff                                  	jmp    0x41548f21
41548fc0:	be 0b 00 00 00                                  	mov    esi,0xb
41548fc5:	e9 57 ff ff ff                                  	jmp    0x41548f21

// table: input -> VA
//   -1 -> 0x41548f33
//    0 -> 0x41548f33
//    1 -> 0x41548f3a
//    2 -> 0x41548f3a
//    3 -> 0x41548f3a
//    4 -> 0x41548f3a
//    5 -> 0x41548f3a
//    6 -> 0x41548f3a
//    7 -> 0x41548f3a
//    8 -> 0x41548f3a
//    9 -> 0x41548f3a
//   10 -> 0x41548f3a
//   11 -> 0x41548f3a
//   12 -> 0x41548f3a
//   13 -> 0x41548f3a
//   14 -> 0x41548f3a
//   15 -> 0x41548f3a
//   16 -> 0x41548f3a
//   17 -> 0x41548f3a
//   18 -> 0x41548f3a
//   19 -> 0x41548f3a
//   20 -> 0x41548f3a
//   21 -> 0x41548f3a
//   22 -> 0x41548f3a
//   23 -> 0x41548f3a
//   24 -> 0x41548f3a
//   25 -> 0x41548f3a
//   26 -> 0x41548f3a
//   27 -> 0x41548f3a
//   28 -> 0x41548f3a
//   29 -> 0x41548f3a
//   30 -> 0x41548f3a
//   31 -> 0x41548f3a
//   32 -> 0x41548f3a
//   33 -> 0x41548f3a
//   34 -> 0x41548f43
//   35 -> 0x41548f3a
//   36 -> 0x41548f3a
//   37 -> 0x41548f3a
//   38 -> 0x41548f3a
//   39 -> 0x41548f3a
//   40 -> 0x41548f3a
//   41 -> 0x41548f3a
//   42 -> 0x41548f3a
//   43 -> 0x41548f3a
//   44 -> 0x41548f59
//   45 -> 0x41548eff
//   46 -> 0x41548f3a
//   47 -> 0x41548f3a
//   48 -> 0x41548eff
//   49 -> 0x41548eff
//   50 -> 0x41548eff
//   51 -> 0x41548eff
//   52 -> 0x41548eff
//   53 -> 0x41548eff
//   54 -> 0x41548eff
//   55 -> 0x41548eff
//   56 -> 0x41548eff
//   57 -> 0x41548eff
//   58 -> 0x41548f60
//   59 -> 0x41548f3a
//   60 -> 0x41548f3a
//   61 -> 0x41548f3a
//   62 -> 0x41548f3a
//   63 -> 0x41548f3a
//   64 -> 0x41548f3a
//   65 -> 0x41548f3a
//   66 -> 0x41548f3a
//   67 -> 0x41548f3a
//   68 -> 0x41548f3a
//   69 -> 0x41548f3a
//   70 -> 0x41548f3a
//   71 -> 0x41548f3a
//   72 -> 0x41548f3a
//   73 -> 0x41548f3a
//   74 -> 0x41548f3a
//   75 -> 0x41548f3a
//   76 -> 0x41548f3a
//   77 -> 0x41548f3a
//   78 -> 0x41548f3a
//   79 -> 0x41548f3a
//   80 -> 0x41548f3a
//   81 -> 0x41548f3a
//   82 -> 0x41548f3a
//   83 -> 0x41548f3a
//   84 -> 0x41548f3a
//   85 -> 0x41548f3a
//   86 -> 0x41548f3a
//   87 -> 0x41548f3a
//   88 -> 0x41548f3a
//   89 -> 0x41548f3a
//   90 -> 0x41548f3a
//   91 -> 0x41548f67
//   92 -> 0x41548f3a
//   93 -> 0x41548f6e
//   94 -> 0x41548f3a
//   95 -> 0x41548f3a
//   96 -> 0x41548f3a
//   97 -> 0x41548f3a
//   98 -> 0x41548f3a
//   99 -> 0x41548f3a
//  100 -> 0x41548f3a
//  101 -> 0x41548f3a
//  102 -> 0x41548f75
//  103 -> 0x41548f3a
//  104 -> 0x41548f3a
//  105 -> 0x41548f3a
//  106 -> 0x41548f3a
//  107 -> 0x41548f3a
//  108 -> 0x41548f3a
//  109 -> 0x41548f3a
//  110 -> 0x41548f8b
//  111 -> 0x41548f3a
//  112 -> 0x41548f3a
//  113 -> 0x41548f3a
//  114 -> 0x41548f3a
//  115 -> 0x41548f3a
//  116 -> 0x41548f9a
//  117 -> 0x41548f3a
//  118 -> 0x41548f3a
//  119 -> 0x41548f3a
//  120 -> 0x41548f3a
//  121 -> 0x41548f3a
//  122 -> 0x41548f3a
//  123 -> 0x41548fb6
//  124 -> 0x41548f3a
//  125 -> 0x41548fc0
```

## dispatchParserTokens · 0x41577af0

Ghidra L22773–23181

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __thiscall FUN_41577af0(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int *unaff_FS_OFFSET;
  int local_f0;
  int local_ec;
  int local_e8;
  undefined1 uStack_e4;
  undefined3 uStack_e3;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  uint local_d4;
  uint local_d0 [4];
  undefined4 local_c0;
  uint local_bc;
  undefined **local_b8;
  undefined1 local_b4 [12];
  undefined **local_a8;
  undefined1 local_a4 [12];
  ulonglong local_98 [4];
  uint local_74;
  undefined8 local_70;
  undefined4 local_68;
  uint local_5c;
  int local_54;
  int local_50;
  undefined4 uStack_4c;
  int iStack_48;
  uint uStack_44;
  undefined8 local_40;
  undefined4 local_38;
  ulonglong local_30;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_f0;
  local_18 = 0xffffffff;
  local_1c = &LAB_4158ff90;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_50 = 0;
  uStack_4c = 0;
  iStack_48 = 0;
  uStack_44 = 0;
  local_ec = param_1 + 0x30;
  local_54 = param_1 + 0x5c;
  local_74 = 0;
  local_f0 = param_1;
LAB_41577b71:
  uVar7 = _uStack_e4;
  if ((local_74 & 1) != 0) {
    local_74 = 0;
    goto LAB_41577c22;
  }
  uStack_e3 = (undefined3)((uint)uRam4209e5b4 >> 8);
  _uStack_e4 = uVar7;
  switch(*(undefined4 *)(local_f0 + 0x28)) {
  case 1:
    local_b8 = (undefined **)CONCAT31(local_b8._1_3_,1);
    local_18 = 0;
    FUN_4157acb0(local_98,&local_b8,0);
    break;
  case 2:
    local_b8 = (undefined **)((uint)local_b8._1_3_ << 8);
    local_18 = 0;
    FUN_4157acb0(local_98,&local_b8,0);
    break;
  case 3:
    local_b8 = (undefined **)0x0;
    local_18 = 0;
    FUN_4158b3f0(local_98,&local_b8,0);
    break;
  case 4:
    local_18 = 0;
    FUN_4157d5f0(local_98,local_54,0);
    break;
  case 5:
    local_98[0] = *(ulonglong *)(local_f0 + 0x80);
    local_18 = 0;
    FUN_41587620(&local_b8,local_98,0);
    break;
  case 6:
    local_98[0] = *(ulonglong *)(local_f0 + 0x78);
    local_18 = 0;
    FUN_4157a7f0(&local_b8,local_98,0);
    break;
  case 7:
    local_98[0] = *(ulonglong *)(local_f0 + 0x88);
    local_30 = local_98[0];
    sVar2 = __dtest(local_98);
    local_18 = 0;
    if (0 < sVar2) {
      local_70 = CONCAT71(local_70._1_7_,0x27);
      FUN_41543fd0(local_d0);
      local_18 = 1;
      FUN_415883a0(&local_b8,s_number_overflow_parsing___4217b98f,local_d0,&local_70);
      local_18 = 2;
      FUN_412c58d0(local_98,0x196,&local_b8,0);
      local_18 = 3;
      FUN_41543fd0(&local_e8);
      local_18 = 4;
      uVar7 = FUN_4158b020(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
      goto LAB_4157857c;
    }
    local_98[0] = local_30;
    FUN_4157b880(&local_b8,local_98,0);
    break;
  case 8:
    local_18 = 0;
    cVar1 = FUN_41585bb0(0xffffffff);
    if (cVar1 != '\0') {
      iVar3 = FUN_4157bc60();
      *(int *)(local_f0 + 0x28) = iVar3;
      if (iVar3 != 10) goto code_r0x41577bc4;
      cVar1 = FUN_41587e30();
LAB_41577c1a:
      if (cVar1 != '\0') break;
    }
    goto LAB_4157815e;
  case 9:
    local_18 = 0;
    cVar1 = FUN_41578b50(0xffffffff);
    if (cVar1 != '\0') {
      iVar3 = FUN_4157bc60();
      *(int *)(local_f0 + 0x28) = iVar3;
      if (iVar3 == 0xb) {
        cVar1 = FUN_415856d0();
        goto LAB_41577c1a;
      }
      if (iVar3 != 4) {
        FUN_4131bff0(s_object_key_4217712f);
        local_18 = 0x21;
        FUN_41582640(&local_b8,4,local_d0);
        local_68 = *(undefined4 *)(local_f0 + 0x4c);
        local_70 = *(undefined8 *)(local_f0 + 0x44);
        local_18 = 0x22;
        FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
        local_18 = 0x23;
        FUN_41543fd0(&local_e8);
        local_18 = 0x24;
        uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
        goto LAB_4157857c;
      }
      cVar1 = FUN_415868b0(local_54);
      if (cVar1 != '\0') {
        iVar3 = FUN_4157bc60();
        *(int *)(local_f0 + 0x28) = iVar3;
        if (iVar3 != 0xc) {
          FUN_4131bff0(s_object_separator_42178171);
          local_18 = 0x1d;
          FUN_41582640(&local_b8,0xc,local_d0);
          local_68 = *(undefined4 *)(local_f0 + 0x4c);
          local_70 = *(undefined8 *)(local_f0 + 0x44);
          local_18 = 0x1e;
          FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
          local_18 = 0x1f;
          FUN_41543fd0(&local_e8);
          local_18 = 0x20;
          uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
          goto LAB_4157857c;
        }
        local_98[0] = local_98[0] & 0xffffffffffffff00;
        FUN_4157a6e0(local_98);
        uVar7 = FUN_4157bc60();
        goto LAB_41577b69;
      }
    }
    goto LAB_4157815e;
  default:
    local_d8 = 5;
    local_d4 = 0xf;
    local_e8 = _DAT_4209e5b0;
    uStack_e0 = uRam4209e5b8;
    uStack_dc = uRam4209e5bc;
    _uStack_e4 = CONCAT31(uStack_e3,0x65);
    local_18 = 0x15;
    FUN_41582640(local_d0,0x10,&local_e8);
    local_38 = *(undefined4 *)(local_f0 + 0x4c);
    local_40 = *(undefined8 *)(local_f0 + 0x44);
    local_18 = 0x16;
    FUN_4157c470(&local_b8,0x65,&local_40,local_d0,0);
    local_18 = 0x17;
    FUN_41543fd0(&local_70);
    *(undefined1 *)(param_2 + 0x34) = 1;
    if (*(char *)(param_2 + 0x60) != '\0') {
      FUN_41548560(&local_b8);
      local_18 = 0x18;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_98,&DAT_421d086c);
    }
    goto LAB_41578071;
  case 0xe:
    local_d8 = 5;
    local_d4 = 0xf;
    local_e8 = _DAT_4209e5b0;
    uStack_e0 = uRam4209e5b8;
    uStack_dc = uRam4209e5bc;
    _uStack_e4 = CONCAT31(uStack_e3,0x65);
    local_18 = 0x19;
    FUN_41582640(local_d0,0,&local_e8);
    local_38 = *(undefined4 *)(local_f0 + 0x4c);
    local_40 = *(undefined8 *)(local_f0 + 0x44);
    local_18 = 0x1a;
    FUN_4157c470(&local_b8,0x65,&local_40,local_d0,0);
    local_18 = 0x1b;
    FUN_41543fd0(&local_70);
    *(undefined1 *)(param_2 + 0x34) = 1;
    if (*(char *)(param_2 + 0x60) != '\0') {
      FUN_41548560(&local_b8);
      local_18 = 0x1c;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_98,&DAT_421d086c);
    }
LAB_41578071:
    if (0xf < local_5c) {
      uVar4 = local_5c + 1;
      iVar3 = (int)local_70;
      if (0xfff < uVar4) {
        iVar3 = *(int *)((int)local_70 + -4);
        if (0x1f < (uint)(((int)local_70 + -4) - iVar3)) goto LAB_41578638;
        uVar4 = local_5c + 0x24;
      }
      FUN_41da7be5(iVar3,uVar4);
    }
    local_b8 = &PTR_LAB_42063a60;
    local_a8 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_a4);
    local_b8 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_b4);
    if (0xf < local_bc) {
      uVar4 = local_bc + 1;
      uVar5 = local_d0[0];
      if (0xfff < uVar4) {
        uVar5 = *(uint *)(local_d0[0] - 4);
        if (0x1f < (local_d0[0] - 4) - uVar5) goto LAB_41578638;
        uVar4 = local_bc + 0x24;
      }
      FUN_41da7be5(uVar5,uVar4);
    }
    local_c0 = 0;
    local_bc = 0xf;
    local_d0[0] = local_d0[0] & 0xffffff00;
    if (0xf < local_d4) {
      uVar4 = local_d4 + 1;
      iVar3 = local_e8;
      if (0xfff < uVar4) {
        iVar3 = *(int *)(local_e8 + -4);
        if (0x1f < (uint)((local_e8 + -4) - iVar3)) goto LAB_41578638;
        uVar4 = local_d4 + 0x24;
      }
      FUN_41da7be5(iVar3,uVar4);
    }
LAB_4157815e:
    uVar7 = 0;
LAB_41578164:
    if (local_50 != 0) {
      uVar4 = iStack_48 - local_50;
      iVar3 = local_50;
      if (0xfff < uVar4) {
        iVar3 = *(int *)(local_50 + -4);
        if (0x1f < (uint)((local_50 + -4) - iVar3)) {
LAB_41578638:
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar4 = uVar4 + 0x23;
      }
      FUN_41da7be5(iVar3,uVar4);
    }
    *unaff_FS_OFFSET = local_20;
    return uVar7;
  }
LAB_41577c22:
  if (uStack_44 == 0) {
    uVar7 = CONCAT31((int3)((uint)&local_b8 >> 8),1);
    goto LAB_41578164;
  }
  uVar4 = uStack_44 & 0x1f;
  uVar5 = uVar4 - 1 >> 5;
  if (uVar4 == 0) {
    uVar5 = 0xffffffff;
  }
  uVar6 = (uStack_44 >> 5) + 0x38000000;
  if (-1 < (int)uStack_44) {
    uVar6 = uStack_44 >> 5;
  }
  local_18 = 0;
  if ((*(uint *)(uVar6 * 4 + local_50 + uVar5 * 4) >> (uVar4 - 1 & 0x1f) & 1) == 0) {
    iVar3 = FUN_4157bc60();
    *(int *)(local_f0 + 0x28) = iVar3;
    if (iVar3 == 0xd) {
      iVar3 = FUN_4157bc60();
      *(int *)(local_f0 + 0x28) = iVar3;
      if (iVar3 == 4) {
        cVar1 = FUN_415868b0(local_54);
        if (cVar1 == '\0') goto LAB_4157815e;
        iVar3 = FUN_4157bc60();
        *(int *)(local_f0 + 0x28) = iVar3;
        if (iVar3 == 0xc) {
          uVar7 = FUN_4157bc60();
          goto LAB_41577b69;
        }
        FUN_4131bff0(s_object_separator_42178171);
        local_18 = 9;
        FUN_41582640(&local_b8,0xc,local_d0);
        local_68 = *(undefined4 *)(local_f0 + 0x4c);
        local_70 = *(undefined8 *)(local_f0 + 0x44);
        local_18 = 10;
        FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
        local_18 = 0xb;
        FUN_41543fd0(&local_e8);
        local_18 = 0xc;
        uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
      }
      else {
        FUN_4131bff0(s_object_key_4217712f);
        local_18 = 0xd;
        FUN_41582640(&local_b8,4,local_d0);
        local_68 = *(undefined4 *)(local_f0 + 0x4c);
        local_70 = *(undefined8 *)(local_f0 + 0x44);
        local_18 = 0xe;
        FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
        local_18 = 0xf;
        FUN_41543fd0(&local_e8);
        local_18 = 0x10;
        uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
      }
    }
    else {
      if (iVar3 == 0xb) {
        cVar1 = FUN_415856d0();
        goto LAB_41577d77;
      }
      FUN_4131bff0(s_object_42177bc8);
      local_18 = 5;
      FUN_41582640(&local_b8,0xb,local_d0);
      local_68 = *(undefined4 *)(local_f0 + 0x4c);
      local_70 = *(undefined8 *)(local_f0 + 0x44);
      local_18 = 6;
      FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
      local_18 = 7;
      FUN_41543fd0(&local_e8);
      local_18 = 8;
      uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
    }
  }
  else {
    iVar3 = FUN_4157bc60();
    *(int *)(local_f0 + 0x28) = iVar3;
    if (iVar3 == 0xd) {
      uVar7 = FUN_4157bc60();
LAB_41577b69:
      *(undefined4 *)(local_f0 + 0x28) = uVar7;
      goto LAB_41577b71;
    }
    if (iVar3 == 10) {
      cVar1 = FUN_41587e30();
LAB_41577d77:
      if (cVar1 == '\0') goto LAB_4157815e;
      uVar4 = uStack_44 & 0x1f;
      uVar5 = uVar4 - 1 >> 5;
      if (uVar4 == 0) {
        uVar5 = 0xffffffff;
      }
      uVar6 = (uStack_44 >> 5) + 0x38000000;
      if (-1 < (int)uStack_44) {
        uVar6 = uStack_44 >> 5;
      }
      uVar7 = FUN_41587170(local_98,uVar6 * 4 + local_50 + uVar5 * 4,uVar4 - 1 & 0x1f);
      local_74 = CONCAT31((int3)((uint)uVar7 >> 8),1);
      goto LAB_41577b71;
    }
    FUN_4131bff0(s_in_function_mp_decode_to_lua_arr_421771cb + 0x1d);
    local_18 = 0x11;
    FUN_41582640(&local_b8,10,local_d0);
    local_68 = *(undefined4 *)(local_f0 + 0x4c);
    local_70 = *(undefined8 *)(local_f0 + 0x44);
    local_18 = 0x12;
    FUN_4157c470(local_98,0x65,&local_70,&local_b8,0);
    local_18 = 0x13;
    FUN_41543fd0(&local_e8);
    local_18 = 0x14;
    uVar7 = FUN_4158fc50(*(undefined4 *)(local_f0 + 0x44),&local_e8,local_98);
  }
LAB_4157857c:
  FUN_412ce5f0();
  FUN_41309010();
  FUN_412ce5f0();
  FUN_412ce5f0();
  goto LAB_41578164;
code_r0x41577bc4:
  local_98[0] = CONCAT71(local_98[0]._1_7_,1);
  FUN_4157a6e0(local_98);
  goto LAB_41577b71;
}
```

## parseWithTrailingCheck · 0x4157b040

Ghidra L15647–16013

```cpp
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_4157b040(undefined1 *param_1,char param_2,undefined **param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  byte bVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  uint uVar6;
  undefined1 *puVar7;
  uint uVar8;
  int iVar9;
  undefined4 *puVar10;
  uint *unaff_FS_OFFSET;
  undefined4 local_178;
  undefined1 auStack_174 [20];
  undefined4 uStack_160;
  undefined ***pppuStack_15c;
  undefined4 local_158;
  uint *puStack_154;
  undefined8 local_150;
  undefined1 *local_148;
  undefined1 local_141;
  undefined1 *local_140;
  undefined4 *local_13c;
  int local_138;
  undefined1 uStack_134;
  undefined3 uStack_133;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 local_128;
  undefined1 *local_124;
  uint local_120 [4];
  undefined4 local_110;
  uint local_10c;
  undefined **local_108;
  int local_104 [3];
  undefined **ppuStack_f8;
  char local_f4;
  char local_f3;
  undefined8 local_e8;
  undefined4 local_e0;
  undefined1 *local_dc;
  int local_d8 [5];
  uint local_c4;
  undefined **local_c0;
  undefined1 local_bc [12];
  undefined **local_b0;
  undefined1 local_ac [12];
  undefined1 local_a0 [52];
  char local_6c;
  char local_40;
  undefined1 *local_28;
  undefined1 *local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_148;
  local_1c = &LAB_41590030;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (uint)&local_20;
  local_148 = param_1;
  if (*(int *)(param_1 + 0x24) == 0) {
    local_f3 = param_1[0x98];
    local_108 = param_3;
    local_104[0] = 0;
    local_104[1] = 0;
    local_104[2] = 0;
    ppuStack_f8 = (undefined **)0x0;
    local_f4 = '\0';
    local_18 = 9;
    local_150 = CONCAT44(&local_108,0x4157b338);
    FUN_4158d780();
    puVar7 = local_148;
    if (param_2 != '\0') {
      local_140 = local_148 + 0x30;
      local_150 = CONCAT44(0x4157b34f,(undefined4)local_150);
      puVar7 = (undefined1 *)FUN_4157bc60();
      *(undefined1 **)(local_148 + 0x28) = puVar7;
      if (puVar7 != (undefined1 *)0xf) {
        local_128 = 5;
        local_124 = (undefined1 *)0xf;
        local_138 = _DAT_4209e5b0;
        uStack_130 = uRam4209e5b8;
        uStack_12c = uRam4209e5bc;
        uStack_133 = (undefined3)((uint)uRam4209e5b4 >> 8);
        _uStack_134 = CONCAT31(uStack_133,0x65);
        local_18 = 10;
        puStack_154 = local_120;
        local_150 = CONCAT44(&local_138,0xf);
        local_158 = 0x4157b393;
        FUN_41582640();
        local_e0 = *(undefined4 *)(local_148 + 0x4c);
        local_e8 = *(undefined8 *)(local_148 + 0x44);
        local_18 = 0xb;
        puStack_154 = (uint *)&local_e8;
        pppuStack_15c = &local_c0;
        local_150 = ZEXT48(local_120);
        local_158 = 0x65;
        uStack_160 = 0x4157b3c7;
        FUN_4157c470();
        local_18 = 0xc;
        local_150 = CONCAT44(local_d8,0x4157b3e0);
        FUN_41543fd0();
        local_f4 = '\x01';
        if (local_f3 != '\0') {
          local_150 = CONCAT44(&local_c0,0x4157b60e);
          FUN_41548560();
          local_18 = 0xd;
          local_150 = CONCAT44(&DAT_421d086c,local_a0);
                    /* WARNING: Subroutine does not return */
          puStack_154 = (uint *)0x4157b623;
          __CxxThrowException_8();
        }
        if (0xf < local_c4) {
          uVar6 = local_c4 + 1;
          iVar9 = local_d8[0];
          if (0xfff < uVar6) {
            iVar9 = *(int *)(local_d8[0] + -4);
            if (0x1f < (uint)((local_d8[0] + -4) - iVar9)) goto LAB_4157b5cc;
            uVar6 = local_c4 + 0x24;
          }
          local_150 = CONCAT44(uVar6,iVar9);
          puStack_154 = (uint *)0x4157b426;
          FUN_41da7be5();
        }
        local_c0 = &PTR_LAB_42063a60;
        local_b0 = &PTR_LAB_4205a0e4;
        local_150 = CONCAT44(local_ac,0x4157b449);
        ___std_exception_destroy();
        local_c0 = &PTR_LAB_4205a0e4;
        local_150 = CONCAT44(local_bc,0x4157b462);
        ___std_exception_destroy();
        if (0xf < local_10c) {
          uVar6 = local_10c + 1;
          uVar8 = local_120[0];
          if (0xfff < uVar6) {
            uVar8 = *(uint *)(local_120[0] - 4);
            if (0x1f < (local_120[0] - 4) - uVar8) goto LAB_4157b5cc;
            uVar6 = local_10c + 0x24;
          }
          local_150 = CONCAT44(uVar6,uVar8);
          puStack_154 = (uint *)0x4157b49a;
          FUN_41da7be5();
        }
        local_110 = 0;
        local_10c = 0xf;
        local_120[0] = local_120[0] & 0xffffff00;
        puVar7 = local_124;
        if ((undefined1 *)0xf < local_124) {
          puVar7 = local_124 + 1;
          iVar9 = local_138;
          if ((undefined1 *)0xfff < puVar7) {
            iVar9 = *(int *)(local_138 + -4);
            if (0x1f < (uint)((local_138 + -4) - iVar9)) goto LAB_4157b5cc;
            puVar7 = local_124 + 0x24;
          }
          local_150 = CONCAT44(puVar7,iVar9);
          puStack_154 = (uint *)0x4157b4e4;
          puVar7 = (undefined1 *)FUN_41da7be5();
        }
      }
    }
    if (local_f4 != '\0') {
      local_150 = ZEXT48(puVar7) << 0x20;
      bVar3 = *(byte *)param_3;
      pppuStack_15c = (undefined ***)(uint)bVar3;
      *(byte *)param_3 = 9;
      local_158 = CONCAT31(local_158._1_3_,bVar3);
      lVar2 = *(longlong *)(param_3 + 2);
      *(ulonglong *)(param_3 + 2) = local_150;
      local_18 = 8;
      uStack_160 = 0x4157b52e;
      local_150 = lVar2;
      local_148 = (undefined1 *)&local_148;
      FUN_4130ed20();
    }
    if (local_104[0] != 0) {
      uVar6 = local_104[2] - local_104[0];
      iVar9 = local_104[0];
      if (0xfff < uVar6) {
        iVar9 = *(int *)(local_104[0] + -4);
        if (0x1f < (uint)((local_104[0] + -4) - iVar9)) {
LAB_4157b5cc:
          local_150 = CONCAT44(0x4157b5d1,(undefined4)local_150);
                    /* WARNING: Subroutine does not return */
          FUN_42028cef();
        }
        uVar6 = uVar6 + 0x23;
      }
      local_150 = CONCAT44(uVar6,iVar9);
      puStack_154 = (uint *)0x4157b55c;
      FUN_41da7be5();
    }
  }
  else {
    puVar10 = &local_178;
    local_141 = param_1[0x98];
    local_150 = ZEXT48(&local_20) << 0x20;
    local_140 = (undefined1 *)&local_148;
    local_28 = &stack0xfffffffc;
    local_24 = (undefined1 *)&local_148;
    if (*(undefined4 **)(param_1 + 0x24) != (undefined4 *)0x0) {
      local_dc = auStack_174;
      local_18 = 0;
      local_140 = (undefined1 *)&local_148;
      local_13c = &local_178;
      local_28 = &stack0xfffffffc;
      local_24 = (undefined1 *)&local_148;
      uVar4 = (**(code **)**(undefined4 **)(param_1 + 0x24))(local_dc);
      puVar10 = local_13c;
      local_13c[10] = uVar4;
    }
    *puVar10 = param_3;
    *(undefined1 *)(puVar10 + 0xb) = local_141;
    local_18 = 0xffffffff;
    FUN_41587bc0();
    puVar7 = local_140;
    local_18 = 3;
    *(undefined1 **)(local_140 + -4) = local_a0;
    *(undefined4 *)(puVar7 + -8) = 0x4157b115;
    FUN_41577af0();
    puVar5 = local_148;
    if (param_2 != '\0') {
      local_140 = local_148 + 0x30;
      *(undefined4 *)(puVar7 + -4) = 0x4157b12c;
      puVar5 = (undefined1 *)FUN_4157bc60();
      *(undefined1 **)(local_148 + 0x28) = puVar5;
      if (puVar5 != (undefined1 *)0xf) {
        local_128 = 5;
        local_124 = (undefined1 *)0xf;
        local_138 = _DAT_4209e5b0;
        uStack_130 = uRam4209e5b8;
        uStack_12c = uRam4209e5bc;
        uStack_133 = (undefined3)((uint)uRam4209e5b4 >> 8);
        _uStack_134 = CONCAT31(uStack_133,0x65);
        local_18 = 4;
        *(int **)(puVar7 + -4) = &local_138;
        *(undefined4 *)(puVar7 + -8) = 0xf;
        *(uint **)(puVar7 + -0xc) = local_120;
        *(undefined4 *)(puVar7 + -0x10) = 0x4157b170;
        FUN_41582640();
        local_e0 = *(undefined4 *)(local_148 + 0x4c);
        local_e8 = *(undefined8 *)(local_148 + 0x44);
        local_18 = 5;
        *(undefined4 *)(puVar7 + -4) = 0;
        *(uint **)(puVar7 + -8) = local_120;
        *(undefined8 **)(puVar7 + -0xc) = &local_e8;
        *(undefined4 *)(puVar7 + -0x10) = 0x65;
        *(undefined ****)(puVar7 + -0x14) = &local_108;
        *(undefined4 *)(puVar7 + -0x18) = 0x4157b1a1;
        FUN_4157c470();
        local_18 = 6;
        *(int **)(puVar7 + -4) = local_d8;
        *(undefined4 *)(puVar7 + -8) = 0x4157b1ba;
        FUN_41543fd0();
        local_6c = '\x01';
        if (local_40 != '\0') {
          *(undefined ****)(puVar7 + -4) = &local_108;
          *(undefined4 *)(puVar7 + -8) = 0x4157b5e2;
          FUN_41548560();
          local_18 = 7;
          *(undefined **)(puVar7 + -4) = &DAT_421d086c;
          *(undefined ****)(puVar7 + -8) = &local_c0;
                    /* WARNING: Subroutine does not return */
          *(undefined4 *)(puVar7 + -0xc) = 0x4157b5f7;
          __CxxThrowException_8();
        }
        if (0xf < local_c4) {
          uVar6 = local_c4 + 1;
          iVar9 = local_d8[0];
          if (0xfff < uVar6) {
            iVar9 = *(int *)(local_d8[0] + -4);
            if (0x1f < (uint)((local_d8[0] + -4) - iVar9)) goto LAB_4157b5cc;
            uVar6 = local_c4 + 0x24;
          }
          *(uint *)(puVar7 + -4) = uVar6;
          *(int *)(puVar7 + -8) = iVar9;
          *(undefined4 *)(puVar7 + -0xc) = 0x4157b206;
          FUN_41da7be5();
        }
        local_108 = &PTR_LAB_42063a60;
        ppuStack_f8 = &PTR_LAB_4205a0e4;
        *(char **)(puVar7 + -4) = &local_f4;
        *(undefined4 *)(puVar7 + -8) = 0x4157b220;
        ___std_exception_destroy();
        local_108 = &PTR_LAB_4205a0e4;
        *(int **)(puVar7 + -4) = local_104;
        *(undefined4 *)(puVar7 + -8) = 0x4157b233;
        ___std_exception_destroy();
        if (0xf < local_10c) {
          uVar6 = local_10c + 1;
          uVar8 = local_120[0];
          if (0xfff < uVar6) {
            uVar8 = *(uint *)(local_120[0] - 4);
            if (0x1f < (local_120[0] - 4) - uVar8) goto LAB_4157b5cc;
            uVar6 = local_10c + 0x24;
          }
          *(uint *)(puVar7 + -4) = uVar6;
          *(uint *)(puVar7 + -8) = uVar8;
          *(undefined4 *)(puVar7 + -0xc) = 0x4157b26b;
          FUN_41da7be5();
        }
        local_110 = 0;
        local_10c = 0xf;
        local_120[0] = local_120[0] & 0xffffff00;
        puVar5 = local_124;
        if ((undefined1 *)0xf < local_124) {
          puVar5 = local_124 + 1;
          iVar9 = local_138;
          if ((undefined1 *)0xfff < puVar5) {
            iVar9 = *(int *)(local_138 + -4);
            if (0x1f < (uint)((local_138 + -4) - iVar9)) goto LAB_4157b5cc;
            puVar5 = local_124 + 0x24;
          }
          *(undefined1 **)(puVar7 + -4) = puVar5;
          *(int *)(puVar7 + -8) = iVar9;
          *(undefined4 *)(puVar7 + -0xc) = 0x4157b2b5;
          puVar5 = (undefined1 *)FUN_41da7be5();
        }
      }
    }
    if (local_6c == '\0') {
      if (*(byte *)param_3 == 9) {
        local_148 = puVar7;
        *(undefined1 **)(puVar7 + -4) = puVar5;
        *(undefined4 *)(puVar7 + -8) = 0;
        bVar3 = *(byte *)param_3;
        *(byte *)param_3 = 0;
        puVar7[-0x10] = bVar3;
        uVar1 = *(undefined8 *)(param_3 + 2);
        *(undefined8 *)(param_3 + 2) = *(undefined8 *)(puVar7 + -8);
        *(undefined8 *)(puVar7 + -8) = uVar1;
        local_18 = 2;
        *(uint *)(puVar7 + -0x14) = (uint)bVar3;
        *(undefined4 *)(puVar7 + -0x18) = 0x4157b5a9;
        FUN_4130ed20();
        puVar7 = local_148;
      }
    }
    else {
      local_148 = puVar7;
      *(undefined1 **)(puVar7 + -4) = puVar5;
      *(undefined4 *)(puVar7 + -8) = 0;
      bVar3 = *(byte *)param_3;
      *(byte *)param_3 = 9;
      puVar7[-0x10] = bVar3;
      uVar1 = *(undefined8 *)(param_3 + 2);
      *(undefined8 *)(param_3 + 2) = *(undefined8 *)(puVar7 + -8);
      *(undefined8 *)(puVar7 + -8) = uVar1;
      local_18 = 1;
      *(uint *)(puVar7 + -0x14) = (uint)bVar3;
      *(undefined4 *)(puVar7 + -0x18) = 0x4157b306;
      FUN_4130ed20();
      puVar7 = local_148;
    }
    *(undefined4 *)(puVar7 + -4) = 0x4157b5b6;
    FUN_4158fcb0();
  }
  *unaff_FS_OFFSET = local_20;
  return;
}
```

## scanParserToken · 0x4157bc60

nl.bin · x86 0x4157bc60–0x4157bd89

```cpp
4157bc60:	56                                              	push   esi
4157bc61:	83 ec 0c                                        	sub    esp,0xc
4157bc64:	89 ce                                           	mov    esi,ecx
4157bc66:	a1 00 27 26 42                                  	mov    eax,ds:0x42262700
4157bc6b:	31 e0                                           	xor    eax,esp
4157bc6d:	89 44 24 08                                     	mov    DWORD PTR [esp+0x8],eax
4157bc71:	83 79 14 00                                     	cmp    DWORD PTR [ecx+0x14],0x0
4157bc75:	75 19                                           	jne    0x4157bc90
4157bc77:	89 f1                                           	mov    ecx,esi
4157bc79:	e8 02 b7 fc ff                                  	call   0x41547380
4157bc7e:	84 c0                                           	test   al,al
4157bc80:	74 53                                           	je     0x4157bcd5
4157bc82:	66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00       	data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157bc90:	89 f1                                           	mov    ecx,esi
4157bc92:	e8 a9 4c fd ff                                  	call   0x41550940
4157bc97:	80 7e 08 00                                     	cmp    BYTE PTR [esi+0x8],0x0
4157bc9b:	8b 46 0c                                        	mov    eax,DWORD PTR [esi+0xc]
4157bc9e:	74 12                                           	je     0x4157bcb2
4157bca0:	83 f8 2f                                        	cmp    eax,0x2f
4157bca3:	75 0d                                           	jne    0x4157bcb2
4157bca5:	89 f1                                           	mov    ecx,esi
4157bca7:	e8 64 6f fd ff                                  	call   0x41552c10
4157bcac:	84 c0                                           	test   al,al
4157bcae:	75 e0                                           	jne    0x4157bc90
4157bcb0:	eb 2a                                           	jmp    0x4157bcdc
4157bcb2:	40                                              	inc    eax
4157bcb3:	83 f8 7e                                        	cmp    eax,0x7e
4157bcb6:	77 42                                           	ja     0x4157bcfa
4157bcb8:	ff 24 85 8c bd 57 41                            	jmp    DWORD PTR [eax*4+0x4157bd8c]
4157bcbf:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
4157bcc3:	31 e1                                           	xor    ecx,esp
4157bcc5:	e8 92 bf 82 00                                  	call   0x41da7c5c
4157bcca:	89 f1                                           	mov    ecx,esi
4157bccc:	83 c4 0c                                        	add    esp,0xc
4157bccf:	5e                                              	pop    esi
4157bcd0:	e9 bb 38 fd ff                                  	jmp    0x4154f590
4157bcd5:	c7 46 44 b9 8a 17 42                            	mov    DWORD PTR [esi+0x44],0x42178ab9
4157bcdc:	be 0e 00 00 00                                  	mov    esi,0xe
4157bce1:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
4157bce5:	31 e1                                           	xor    ecx,esp
4157bce7:	e8 70 bf 82 00                                  	call   0x41da7c5c
4157bcec:	89 f0                                           	mov    eax,esi
4157bcee:	83 c4 0c                                        	add    esp,0xc
4157bcf1:	5e                                              	pop    esi
4157bcf2:	c3                                              	ret
4157bcf3:	be 0f 00 00 00                                  	mov    esi,0xf
4157bcf8:	eb e7                                           	jmp    0x4157bce1
4157bcfa:	c7 46 44 58 8c 17 42                            	mov    DWORD PTR [esi+0x44],0x42178c58
4157bd01:	eb d9                                           	jmp    0x4157bcdc
4157bd03:	8b 4c 24 08                                     	mov    ecx,DWORD PTR [esp+0x8]
4157bd07:	31 e1                                           	xor    ecx,esp
4157bd09:	e8 4e bf 82 00                                  	call   0x41da7c5c
4157bd0e:	89 f1                                           	mov    ecx,esi
4157bd10:	83 c4 0c                                        	add    esp,0xc
4157bd13:	5e                                              	pop    esi
4157bd14:	e9 97 0b 01 00                                  	jmp    0x4158c8b0
4157bd19:	be 0d 00 00 00                                  	mov    esi,0xd
4157bd1e:	eb c1                                           	jmp    0x4157bce1
4157bd20:	be 0c 00 00 00                                  	mov    esi,0xc
4157bd25:	eb ba                                           	jmp    0x4157bce1
4157bd27:	be 08 00 00 00                                  	mov    esi,0x8
4157bd2c:	eb b3                                           	jmp    0x4157bce1
4157bd2e:	be 0a 00 00 00                                  	mov    esi,0xa
4157bd33:	eb ac                                           	jmp    0x4157bce1
4157bd35:	c6 44 24 04 65                                  	mov    BYTE PTR [esp+0x4],0x65
4157bd3a:	c7 04 24 66 61 6c 73                            	mov    DWORD PTR [esp],0x736c6166
4157bd41:	89 e0                                           	mov    eax,esp
4157bd43:	89 f1                                           	mov    ecx,esi
4157bd45:	6a 02                                           	push   0x2
4157bd47:	6a 05                                           	push   0x5
4157bd49:	eb 1e                                           	jmp    0x4157bd69
4157bd4b:	c7 04 24 6e 75 6c 6c                            	mov    DWORD PTR [esp],0x6c6c756e
4157bd52:	89 e0                                           	mov    eax,esp
4157bd54:	89 f1                                           	mov    ecx,esi
4157bd56:	6a 03                                           	push   0x3
4157bd58:	eb 0d                                           	jmp    0x4157bd67
4157bd5a:	c7 04 24 74 72 75 65                            	mov    DWORD PTR [esp],0x65757274
4157bd61:	89 e0                                           	mov    eax,esp
4157bd63:	89 f1                                           	mov    ecx,esi
4157bd65:	6a 01                                           	push   0x1
4157bd67:	6a 04                                           	push   0x4
4157bd69:	50                                              	push   eax
4157bd6a:	e8 51 6b fd ff                                  	call   0x415528c0
4157bd6f:	89 c6                                           	mov    esi,eax
4157bd71:	e9 6b ff ff ff                                  	jmp    0x4157bce1
4157bd76:	be 09 00 00 00                                  	mov    esi,0x9
4157bd7b:	e9 61 ff ff ff                                  	jmp    0x4157bce1
4157bd80:	be 0b 00 00 00                                  	mov    esi,0xb
4157bd85:	e9 57 ff ff ff                                  	jmp    0x4157bce1

// table: input -> VA
//   -1 -> 0x4157bcf3
//    0 -> 0x4157bcf3
//    1 -> 0x4157bcfa
//    2 -> 0x4157bcfa
//    3 -> 0x4157bcfa
//    4 -> 0x4157bcfa
//    5 -> 0x4157bcfa
//    6 -> 0x4157bcfa
//    7 -> 0x4157bcfa
//    8 -> 0x4157bcfa
//    9 -> 0x4157bcfa
//   10 -> 0x4157bcfa
//   11 -> 0x4157bcfa
//   12 -> 0x4157bcfa
//   13 -> 0x4157bcfa
//   14 -> 0x4157bcfa
//   15 -> 0x4157bcfa
//   16 -> 0x4157bcfa
//   17 -> 0x4157bcfa
//   18 -> 0x4157bcfa
//   19 -> 0x4157bcfa
//   20 -> 0x4157bcfa
//   21 -> 0x4157bcfa
//   22 -> 0x4157bcfa
//   23 -> 0x4157bcfa
//   24 -> 0x4157bcfa
//   25 -> 0x4157bcfa
//   26 -> 0x4157bcfa
//   27 -> 0x4157bcfa
//   28 -> 0x4157bcfa
//   29 -> 0x4157bcfa
//   30 -> 0x4157bcfa
//   31 -> 0x4157bcfa
//   32 -> 0x4157bcfa
//   33 -> 0x4157bcfa
//   34 -> 0x4157bd03
//   35 -> 0x4157bcfa
//   36 -> 0x4157bcfa
//   37 -> 0x4157bcfa
//   38 -> 0x4157bcfa
//   39 -> 0x4157bcfa
//   40 -> 0x4157bcfa
//   41 -> 0x4157bcfa
//   42 -> 0x4157bcfa
//   43 -> 0x4157bcfa
//   44 -> 0x4157bd19
//   45 -> 0x4157bcbf
//   46 -> 0x4157bcfa
//   47 -> 0x4157bcfa
//   48 -> 0x4157bcbf
//   49 -> 0x4157bcbf
//   50 -> 0x4157bcbf
//   51 -> 0x4157bcbf
//   52 -> 0x4157bcbf
//   53 -> 0x4157bcbf
//   54 -> 0x4157bcbf
//   55 -> 0x4157bcbf
//   56 -> 0x4157bcbf
//   57 -> 0x4157bcbf
//   58 -> 0x4157bd20
//   59 -> 0x4157bcfa
//   60 -> 0x4157bcfa
//   61 -> 0x4157bcfa
//   62 -> 0x4157bcfa
//   63 -> 0x4157bcfa
//   64 -> 0x4157bcfa
//   65 -> 0x4157bcfa
//   66 -> 0x4157bcfa
//   67 -> 0x4157bcfa
//   68 -> 0x4157bcfa
//   69 -> 0x4157bcfa
//   70 -> 0x4157bcfa
//   71 -> 0x4157bcfa
//   72 -> 0x4157bcfa
//   73 -> 0x4157bcfa
//   74 -> 0x4157bcfa
//   75 -> 0x4157bcfa
//   76 -> 0x4157bcfa
//   77 -> 0x4157bcfa
//   78 -> 0x4157bcfa
//   79 -> 0x4157bcfa
//   80 -> 0x4157bcfa
//   81 -> 0x4157bcfa
//   82 -> 0x4157bcfa
//   83 -> 0x4157bcfa
//   84 -> 0x4157bcfa
//   85 -> 0x4157bcfa
//   86 -> 0x4157bcfa
//   87 -> 0x4157bcfa
//   88 -> 0x4157bcfa
//   89 -> 0x4157bcfa
//   90 -> 0x4157bcfa
//   91 -> 0x4157bd27
//   92 -> 0x4157bcfa
//   93 -> 0x4157bd2e
//   94 -> 0x4157bcfa
//   95 -> 0x4157bcfa
//   96 -> 0x4157bcfa
//   97 -> 0x4157bcfa
//   98 -> 0x4157bcfa
//   99 -> 0x4157bcfa
//  100 -> 0x4157bcfa
//  101 -> 0x4157bcfa
//  102 -> 0x4157bd35
//  103 -> 0x4157bcfa
//  104 -> 0x4157bcfa
//  105 -> 0x4157bcfa
//  106 -> 0x4157bcfa
//  107 -> 0x4157bcfa
//  108 -> 0x4157bcfa
//  109 -> 0x4157bcfa
//  110 -> 0x4157bd4b
//  111 -> 0x4157bcfa
//  112 -> 0x4157bcfa
//  113 -> 0x4157bcfa
//  114 -> 0x4157bcfa
//  115 -> 0x4157bcfa
//  116 -> 0x4157bd5a
//  117 -> 0x4157bcfa
//  118 -> 0x4157bcfa
//  119 -> 0x4157bcfa
//  120 -> 0x4157bcfa
//  121 -> 0x4157bcfa
//  122 -> 0x4157bcfa
//  123 -> 0x4157bd76
//  124 -> 0x4157bcfa
//  125 -> 0x4157bd80
```

## dispatchReaderTokens · 0x4158d780

Ghidra L10397–10816

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __thiscall FUN_4158d780(int param_1,int param_2)

{
  undefined4 *puVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int *unaff_FS_OFFSET;
  int local_100;
  int local_fc;
  int local_f8;
  undefined1 uStack_f4;
  undefined3 uStack_f3;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  uint local_e4;
  uint local_e0 [4];
  undefined4 local_d0;
  uint local_cc;
  ulonglong local_c8 [4];
  undefined **local_a4;
  undefined1 local_a0 [12];
  undefined **local_94;
  undefined1 local_90 [12];
  uint local_84;
  undefined8 local_80;
  undefined4 local_78;
  uint local_6c;
  int local_64;
  int local_60;
  undefined4 uStack_5c;
  int iStack_58;
  uint uStack_54;
  int local_44;
  undefined8 local_40;
  undefined4 local_38;
  ulonglong local_30;
  undefined1 *local_28;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_28 = &stack0xfffffffc;
  local_24 = (undefined1 *)&local_100;
  local_18 = 0xffffffff;
  local_1c = &LAB_41590080;
  local_20 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&local_20;
  local_60 = 0;
  uStack_5c = 0;
  iStack_58 = 0;
  uStack_54 = 0;
  local_44 = param_2 + 4;
  local_fc = param_1 + 0x30;
  local_64 = param_1 + 0x5c;
  local_84 = 0;
  local_100 = param_1;
LAB_4158d815:
  uVar7 = _uStack_f4;
  if ((local_84 & 1) != 0) {
    local_84 = 0;
    goto LAB_4158d8ca;
  }
  uStack_f3 = (undefined3)((uint)uRam4209e5b4 >> 8);
  _uStack_f4 = uVar7;
  switch(*(undefined4 *)(param_1 + 0x28)) {
  case 1:
    local_c8[0] = CONCAT71(local_c8[0]._1_7_,1);
    local_18 = 0;
    FUN_41546ce0(local_c8);
    break;
  case 2:
    local_c8[0] = (ulonglong)local_c8[0]._1_7_ << 8;
    local_18 = 0;
    FUN_41546ce0(local_c8);
    break;
  case 3:
    local_c8[0] = local_c8[0] & 0xffffffff00000000;
    local_18 = 0;
    FUN_4154a4a0(local_c8);
    break;
  case 4:
    local_18 = 0;
    FUN_4154b9b0(local_64);
    break;
  case 5:
    local_c8[0] = *(ulonglong *)(param_1 + 0x80);
    local_18 = 0;
    FUN_41546970(local_c8);
    break;
  case 6:
    local_c8[0] = *(ulonglong *)(param_1 + 0x78);
    local_18 = 0;
    FUN_41553b30(local_c8);
    break;
  case 7:
    local_c8[0] = *(ulonglong *)(param_1 + 0x88);
    local_30 = local_c8[0];
    sVar2 = __dtest(local_c8);
    local_18 = 0;
    if (0 < sVar2) {
      local_80 = CONCAT71(local_80._1_7_,0x27);
      FUN_41543fd0(local_e0);
      local_18 = 1;
      FUN_415883a0(&local_a4,s_number_overflow_parsing___4217b98f,local_e0,&local_80);
      local_18 = 2;
      FUN_412c58d0(local_c8,0x196,&local_a4,0);
      local_18 = 3;
      FUN_41543fd0(&local_f8);
      local_18 = 4;
      uVar7 = FUN_4158fe10(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
LAB_4158e259:
      FUN_412ce5f0();
      FUN_41309010();
      FUN_412ce5f0();
      FUN_412ce5f0();
LAB_4158de41:
      if (local_60 != 0) {
        uVar4 = iStack_58 - local_60;
        iVar3 = local_60;
        if (0xfff < uVar4) {
          iVar3 = *(int *)(local_60 + -4);
          if (0x1f < (uint)((local_60 + -4) - iVar3)) {
LAB_4158e315:
                    /* WARNING: Subroutine does not return */
            FUN_42028cef();
          }
          uVar4 = uVar4 + 0x23;
        }
        FUN_41da7be5(iVar3,uVar4);
      }
      *unaff_FS_OFFSET = local_20;
      return uVar7;
    }
    local_c8[0] = local_30;
    FUN_41554ee0(local_c8);
    break;
  case 8:
    local_a4 = (undefined **)CONCAT31(local_a4._1_3_,2);
    local_18 = 0;
    uVar7 = FUN_415467e0(&local_a4);
    local_c8[0] = CONCAT44(local_c8[0]._4_4_,uVar7);
    puVar1 = *(undefined4 **)(param_2 + 8);
    if (puVar1 == *(undefined4 **)(param_2 + 0xc)) {
      FUN_412f0f50(puVar1,local_c8);
    }
    else {
      *puVar1 = uVar7;
      *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + 4;
    }
    iVar3 = FUN_4157bc60();
    *(int *)(local_100 + 0x28) = iVar3;
    if (iVar3 == 10) {
LAB_4158d8c3:
      *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + -4;
      break;
    }
    local_c8[0] = CONCAT71(local_c8[0]._1_7_,1);
    FUN_4157a6e0(local_c8);
    param_1 = local_100;
    goto LAB_4158d815;
  case 9:
    local_a4 = (undefined **)CONCAT31(local_a4._1_3_,1);
    local_18 = 0;
    uVar7 = FUN_415467e0(&local_a4);
    local_c8[0] = CONCAT44(local_c8[0]._4_4_,uVar7);
    puVar1 = *(undefined4 **)(param_2 + 8);
    if (puVar1 == *(undefined4 **)(param_2 + 0xc)) {
      FUN_412f0f50(puVar1,local_c8);
    }
    else {
      *puVar1 = uVar7;
      *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + 4;
    }
    iVar3 = FUN_4157bc60();
    *(int *)(local_100 + 0x28) = iVar3;
    if (iVar3 == 0xb) goto LAB_4158d8c3;
    if (iVar3 == 4) {
      FUN_41312160(local_c8,local_64);
      *(int *)(param_2 + 0x10) = (int)local_c8[0] + 0x28;
      iVar3 = FUN_4157bc60();
      *(int *)(local_100 + 0x28) = iVar3;
      if (iVar3 == 0xc) {
        local_c8[0] = local_c8[0] & 0xffffffffffffff00;
        FUN_4157a6e0(local_c8);
        uVar7 = FUN_4157bc60();
        goto LAB_4158d80a;
      }
      FUN_4131bff0(s_object_separator_42178171);
      local_18 = 0x1d;
      FUN_41582640(&local_a4,0xc,local_e0);
      local_78 = *(undefined4 *)(local_100 + 0x4c);
      local_80 = *(undefined8 *)(local_100 + 0x44);
      local_18 = 0x1e;
      FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
      local_18 = 0x1f;
      FUN_41543fd0(&local_f8);
      local_18 = 0x20;
      uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
    }
    else {
      FUN_4131bff0(s_object_key_4217712f);
      local_18 = 0x21;
      FUN_41582640(&local_a4,4,local_e0);
      local_78 = *(undefined4 *)(local_100 + 0x4c);
      local_80 = *(undefined8 *)(local_100 + 0x44);
      local_18 = 0x22;
      FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
      local_18 = 0x23;
      FUN_41543fd0(&local_f8);
      local_18 = 0x24;
      uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
    }
    goto LAB_4158e259;
  default:
    local_e8 = 5;
    local_e4 = 0xf;
    local_f8 = _DAT_4209e5b0;
    uStack_f0 = uRam4209e5b8;
    uStack_ec = uRam4209e5bc;
    _uStack_f4 = CONCAT31(uStack_f3,0x65);
    local_18 = 0x15;
    FUN_41582640(local_e0,0x10,&local_f8);
    local_38 = *(undefined4 *)(local_100 + 0x4c);
    local_40 = *(undefined8 *)(local_100 + 0x44);
    local_18 = 0x16;
    FUN_4157c470(&local_a4,0x65,&local_40,local_e0,0);
    local_18 = 0x17;
    FUN_41543fd0(&local_80);
    *(undefined1 *)(param_2 + 0x14) = 1;
    if (*(char *)(param_2 + 0x15) != '\0') {
      FUN_41548560(&local_a4);
      local_18 = 0x18;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_c8,&DAT_421d086c);
    }
    goto LAB_4158dd4e;
  case 0xe:
    local_e8 = 5;
    local_e4 = 0xf;
    local_f8 = _DAT_4209e5b0;
    uStack_f0 = uRam4209e5b8;
    uStack_ec = uRam4209e5bc;
    _uStack_f4 = CONCAT31(uStack_f3,0x65);
    local_18 = 0x19;
    FUN_41582640(local_e0,0,&local_f8);
    local_38 = *(undefined4 *)(local_100 + 0x4c);
    local_40 = *(undefined8 *)(local_100 + 0x44);
    local_18 = 0x1a;
    FUN_4157c470(&local_a4,0x65,&local_40,local_e0,0);
    local_18 = 0x1b;
    FUN_41543fd0(&local_80);
    *(undefined1 *)(param_2 + 0x14) = 1;
    if (*(char *)(param_2 + 0x15) != '\0') {
      FUN_41548560(&local_a4);
      local_18 = 0x1c;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_c8,&DAT_421d086c);
    }
LAB_4158dd4e:
    if (0xf < local_6c) {
      uVar4 = local_6c + 1;
      iVar3 = (int)local_80;
      if (0xfff < uVar4) {
        iVar3 = *(int *)((int)local_80 + -4);
        if (0x1f < (uint)(((int)local_80 + -4) - iVar3)) goto LAB_4158e315;
        uVar4 = local_6c + 0x24;
      }
      FUN_41da7be5(iVar3,uVar4);
    }
    local_a4 = &PTR_LAB_42063a60;
    local_94 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_90);
    local_a4 = &PTR_LAB_4205a0e4;
    ___std_exception_destroy(local_a0);
    if (0xf < local_cc) {
      uVar4 = local_cc + 1;
      uVar5 = local_e0[0];
      if (0xfff < uVar4) {
        uVar5 = *(uint *)(local_e0[0] - 4);
        if (0x1f < (local_e0[0] - 4) - uVar5) goto LAB_4158e315;
        uVar4 = local_cc + 0x24;
      }
      FUN_41da7be5(uVar5,uVar4);
    }
    local_d0 = 0;
    local_cc = 0xf;
    local_e0[0] = local_e0[0] & 0xffffff00;
    if (0xf < local_e4) {
      uVar4 = local_e4 + 1;
      iVar3 = local_f8;
      if (0xfff < uVar4) {
        iVar3 = *(int *)(local_f8 + -4);
        if (0x1f < (uint)((local_f8 + -4) - iVar3)) goto LAB_4158e315;
        uVar4 = local_e4 + 0x24;
      }
      FUN_41da7be5(iVar3,uVar4);
    }
    uVar7 = 0;
    goto LAB_4158de41;
  }
LAB_4158d8ca:
  if (uStack_54 == 0) {
    uVar7 = 1;
    goto LAB_4158de41;
  }
  uVar4 = uStack_54 & 0x1f;
  uVar5 = uVar4 - 1 >> 5;
  if (uVar4 == 0) {
    uVar5 = 0xffffffff;
  }
  uVar6 = (uStack_54 >> 5) + 0x38000000;
  if (-1 < (int)uStack_54) {
    uVar6 = uStack_54 >> 5;
  }
  local_18 = 0;
  if ((*(uint *)(uVar6 * 4 + local_60 + uVar5 * 4) >> (uVar4 - 1 & 0x1f) & 1) == 0) {
    iVar3 = FUN_4157bc60();
    *(int *)(local_100 + 0x28) = iVar3;
    if (iVar3 == 0xd) {
      iVar3 = FUN_4157bc60();
      *(int *)(local_100 + 0x28) = iVar3;
      if (iVar3 == 4) {
        FUN_41312160(local_c8,local_64);
        *(int *)(param_2 + 0x10) = (int)local_c8[0] + 0x28;
        iVar3 = FUN_4157bc60();
        *(int *)(local_100 + 0x28) = iVar3;
        if (iVar3 == 0xc) {
          uVar7 = FUN_4157bc60();
          goto LAB_4158d80a;
        }
        FUN_4131bff0(s_object_separator_42178171);
        local_18 = 9;
        FUN_41582640(&local_a4,0xc,local_e0);
        local_78 = *(undefined4 *)(local_100 + 0x4c);
        local_80 = *(undefined8 *)(local_100 + 0x44);
        local_18 = 10;
        FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
        local_18 = 0xb;
        FUN_41543fd0(&local_f8);
        local_18 = 0xc;
        uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
      }
      else {
        FUN_4131bff0(s_object_key_4217712f);
        local_18 = 0xd;
        FUN_41582640(&local_a4,4,local_e0);
        local_78 = *(undefined4 *)(local_100 + 0x4c);
        local_80 = *(undefined8 *)(local_100 + 0x44);
        local_18 = 0xe;
        FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
        local_18 = 0xf;
        FUN_41543fd0(&local_f8);
        local_18 = 0x10;
        uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
      }
      goto LAB_4158e259;
    }
    if (iVar3 != 0xb) {
      FUN_4131bff0(s_object_42177bc8);
      local_18 = 5;
      FUN_41582640(&local_a4,0xb,local_e0);
      local_78 = *(undefined4 *)(local_100 + 0x4c);
      local_80 = *(undefined8 *)(local_100 + 0x44);
      local_18 = 6;
      FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
      local_18 = 7;
      FUN_41543fd0(&local_f8);
      local_18 = 8;
      uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
      goto LAB_4158e259;
    }
  }
  else {
    iVar3 = FUN_4157bc60();
    *(int *)(local_100 + 0x28) = iVar3;
    if (iVar3 == 0xd) {
      uVar7 = FUN_4157bc60();
LAB_4158d80a:
      *(undefined4 *)(local_100 + 0x28) = uVar7;
      param_1 = local_100;
      goto LAB_4158d815;
    }
    if (iVar3 != 10) {
      FUN_4131bff0(s_in_function_mp_decode_to_lua_arr_421771cb + 0x1d);
      local_18 = 0x11;
      FUN_41582640(&local_a4,10,local_e0);
      local_78 = *(undefined4 *)(local_100 + 0x4c);
      local_80 = *(undefined8 *)(local_100 + 0x44);
      local_18 = 0x12;
      FUN_4157c470(local_c8,0x65,&local_80,&local_a4,0);
      local_18 = 0x13;
      FUN_41543fd0(&local_f8);
      local_18 = 0x14;
      uVar7 = FUN_41549290(*(undefined4 *)(local_100 + 0x44),&local_f8,local_c8);
      goto LAB_4158e259;
    }
  }
  param_1 = local_100;
  *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + -4;
  uVar4 = uStack_54 & 0x1f;
  uVar5 = uVar4 - 1 >> 5;
  if (uVar4 == 0) {
    uVar5 = 0xffffffff;
  }
  uVar6 = (uStack_54 >> 5) + 0x38000000;
  if (-1 < (int)uStack_54) {
    uVar6 = uStack_54 >> 5;
  }
  uVar7 = FUN_41587170(local_c8,uVar6 * 4 + local_60 + uVar5 * 4,uVar4 - 1 & 0x1f);
  local_84 = CONCAT31((int3)((uint)uVar7 >> 8),1);
  goto LAB_4158d815;
}
```

## Дополнительная сверка по x86

Сопоставление с уже известными телами Ghidra. Указаны все прямые вызовы, включая возможные участки очистки после обычного возврата.

### 0x4157b040

```asm
4157b040: 55                               push   ebp
4157b041: 89 e5                            mov    ebp,esp
4157b043: 53                               push   ebx
4157b044: 57                               push   edi
4157b045: 56                               push   esi
4157b046: 83 e4 f8                         and    esp,0xfffffff8
4157b049: 81 ec 38 01 00 00                sub    esp,0x138
4157b04f: 89 e6                            mov    esi,esp
4157b051: 89 ae 20 01 00 00                mov    DWORD PTR [esi+0x120],ebp
4157b057: 89 cb                            mov    ebx,ecx
4157b059: 89 a6 24 01 00 00                mov    DWORD PTR [esi+0x124],esp
4157b05f: c7 86 30 01 00 00 ff ff ff ff    mov    DWORD PTR [esi+0x130],0xffffffff
4157b069: c7 86 2c 01 00 00 30 00 59 41    mov    DWORD PTR [esi+0x12c],0x41590030
4157b073: 64 a1 00 00 00 00                mov    eax,fs:0x0
4157b079: 89 86 28 01 00 00                mov    DWORD PTR [esi+0x128],eax
4157b07f: 8d 86 28 01 00 00                lea    eax,[esi+0x128]
4157b085: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157b08b: 8b 4d 0c                         mov    ecx,DWORD PTR [ebp+0xc]
4157b08e: 83 7b 24 00                      cmp    DWORD PTR [ebx+0x24],0x0
4157b092: 89 1e                            mov    DWORD PTR [esi],ebx
4157b094: 0f 84 71 02 00 00                je     0x4157b30b
4157b09a: 89 66 08                         mov    DWORD PTR [esi+0x8],esp
4157b09d: 50                               push   eax
4157b09e: 83 ec 2c                         sub    esp,0x2c
4157b0a1: 89 e2                            mov    edx,esp
4157b0a3: 0f b6 83 98 00 00 00             movzx  eax,BYTE PTR [ebx+0x98]
4157b0aa: 88 46 07                         mov    BYTE PTR [esi+0x7],al
4157b0ad: c7 42 28 00 00 00 00             mov    DWORD PTR [edx+0x28],0x0
4157b0b4: 8b 4b 24                         mov    ecx,DWORD PTR [ebx+0x24]
4157b0b7: 85 c9                            test   ecx,ecx
4157b0b9: 74 22                            je     0x4157b0dd
4157b0bb: 89 56 0c                         mov    DWORD PTR [esi+0xc],edx
4157b0be: 83 c2 04                         add    edx,0x4
4157b0c1: 8b 01                            mov    eax,DWORD PTR [ecx]
4157b0c3: 8b 00                            mov    eax,DWORD PTR [eax]
4157b0c5: c7 86 30 01 00 00 00 00 00 00    mov    DWORD PTR [esi+0x130],0x0
4157b0cf: 89 56 6c                         mov    DWORD PTR [esi+0x6c],edx
4157b0d2: 52                               push   edx
4157b0d3: ff d0                            call   eax
4157b0d5: 8b 56 0c                         mov    edx,DWORD PTR [esi+0xc]
4157b0d8: 89 42 28                         mov    DWORD PTR [edx+0x28],eax
4157b0db: 8b 1e                            mov    ebx,DWORD PTR [esi]
4157b0dd: 8b 45 0c                         mov    eax,DWORD PTR [ebp+0xc]
4157b0e0: 89 02                            mov    DWORD PTR [edx],eax
4157b0e2: 0f b6 46 07                      movzx  eax,BYTE PTR [esi+0x7]
4157b0e6: 88 42 2c                         mov    BYTE PTR [edx+0x2c],al
4157b0e9: c7 86 30 01 00 00 ff ff ff ff    mov    DWORD PTR [esi+0x130],0xffffffff
4157b0f3: 8d be a8 00 00 00                lea    edi,[esi+0xa8]
4157b0f9: 89 f9                            mov    ecx,edi
4157b0fb: e8 c0 ca 00 00                   call   0x41587bc0
4157b100: 8b 66 08                         mov    esp,DWORD PTR [esi+0x8]
4157b103: c7 86 30 01 00 00 03 00 00 00    mov    DWORD PTR [esi+0x130],0x3
4157b10d: 89 d9                            mov    ecx,ebx
4157b10f: 57                               push   edi
4157b110: e8 db c9 ff ff                   call   0x41577af0
4157b115: 80 7d 08 00                      cmp    BYTE PTR [ebp+0x8],0x0
4157b119: 8b 06                            mov    eax,DWORD PTR [esi]
4157b11b: 0f 84 97 01 00 00                je     0x4157b2b8
4157b121: 8d 48 30                         lea    ecx,[eax+0x30]
4157b124: 89 4e 08                         mov    DWORD PTR [esi+0x8],ecx
4157b127: e8 34 0b 00 00                   call   0x4157bc60
4157b12c: 8b 0e                            mov    ecx,DWORD PTR [esi]
4157b12e: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4157b131: 83 f8 0f                         cmp    eax,0xf
4157b134: 0f 84 7e 01 00 00                je     0x4157b2b8
4157b13a: c7 46 20 05 00 00 00             mov    DWORD PTR [esi+0x20],0x5
4157b141: c7 46 24 0f 00 00 00             mov    DWORD PTR [esi+0x24],0xf
4157b148: 0f 28 05 b0 e5 09 42             movaps xmm0,XMMWORD PTR ds:0x4209e5b0
4157b14f: 0f 11 46 10                      movups XMMWORD PTR [esi+0x10],xmm0
4157b153: c6 46 14 65                      mov    BYTE PTR [esi+0x14],0x65
4157b157: c7 86 30 01 00 00 04 00 00 00    mov    DWORD PTR [esi+0x130],0x4
4157b161: 8d 46 10                         lea    eax,[esi+0x10]
4157b164: 8d 56 28                         lea    edx,[esi+0x28]
4157b167: 50                               push   eax
4157b168: 6a 0f                            push   0xf
4157b16a: 52                               push   edx
4157b16b: e8 d0 74 00 00                   call   0x41582640
4157b170: 8b 0e                            mov    ecx,DWORD PTR [esi]
4157b172: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4157b175: 89 46 68                         mov    DWORD PTR [esi+0x68],eax
4157b178: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4157b17d: f2 0f 11 46 60                   movsd  QWORD PTR [esi+0x60],xmm0
4157b182: c7 86 30 01 00 00 05 00 00 00    mov    DWORD PTR [esi+0x130],0x5
4157b18c: 8d 46 60                         lea    eax,[esi+0x60]
4157b18f: 8d 4e 40                         lea    ecx,[esi+0x40]
4157b192: 6a 00                            push   0x0
4157b194: 8d 56 28                         lea    edx,[esi+0x28]
4157b197: 52                               push   edx
4157b198: 50                               push   eax
4157b199: 6a 65                            push   0x65
4157b19b: 51                               push   ecx
4157b19c: e8 cf 12 00 00                   call   0x4157c470
4157b1a1: 83 c4 14                         add    esp,0x14
4157b1a4: c7 86 30 01 00 00 06 00 00 00    mov    DWORD PTR [esi+0x130],0x6
4157b1ae: 8d 46 70                         lea    eax,[esi+0x70]
4157b1b1: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
4157b1b4: 50                               push   eax
4157b1b5: e8 16 8e fc ff                   call   0x41543fd0
4157b1ba: c6 86 dc 00 00 00 01             mov    BYTE PTR [esi+0xdc],0x1
4157b1c1: 80 be 08 01 00 00 00             cmp    BYTE PTR [esi+0x108],0x0
4157b1c8: 0f 85 03 04 00 00                jne    0x4157b5d1
4157b1ce: 8b 86 84 00 00 00                mov    eax,DWORD PTR [esi+0x84]
4157b1d4: 83 f8 10                         cmp    eax,0x10
4157b1d7: 72 30                            jb     0x4157b209
4157b1d9: 8b 4e 70                         mov    ecx,DWORD PTR [esi+0x70]
4157b1dc: 8d 78 01                         lea    edi,[eax+0x1]
4157b1df: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b1e5: 72 18                            jb     0x4157b1ff
4157b1e7: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b1ea: 83 c1 fc                         add    ecx,0xfffffffc
4157b1ed: 29 d1                            sub    ecx,edx
4157b1ef: 83 f9 20                         cmp    ecx,0x20
4157b1f2: 0f 83 d4 03 00 00                jae    0x4157b5cc
4157b1f8: 83 c0 24                         add    eax,0x24
4157b1fb: 89 c7                            mov    edi,eax
4157b1fd: 89 d1                            mov    ecx,edx
4157b1ff: 57                               push   edi
4157b200: 51                               push   ecx
4157b201: e8 df c9 82 00                   call   0x41da7be5
4157b206: 83 c4 08                         add    esp,0x8
4157b209: c7 46 40 60 3a 06 42             mov    DWORD PTR [esi+0x40],0x42063a60
4157b210: c7 46 50 e4 a0 05 42             mov    DWORD PTR [esi+0x50],0x4205a0e4
4157b217: 8d 46 54                         lea    eax,[esi+0x54]
4157b21a: 50                               push   eax
4157b21b: e8 c5 fa a8 00                   call   0x4200ace5
4157b220: 83 c4 04                         add    esp,0x4
4157b223: c7 46 40 e4 a0 05 42             mov    DWORD PTR [esi+0x40],0x4205a0e4
4157b22a: 8d 46 44                         lea    eax,[esi+0x44]
4157b22d: 50                               push   eax
4157b22e: e8 b2 fa a8 00                   call   0x4200ace5
4157b233: 83 c4 04                         add    esp,0x4
4157b236: 8b 46 3c                         mov    eax,DWORD PTR [esi+0x3c]
4157b239: 83 f8 10                         cmp    eax,0x10
4157b23c: 72 30                            jb     0x4157b26e
4157b23e: 8b 4e 28                         mov    ecx,DWORD PTR [esi+0x28]
4157b241: 8d 78 01                         lea    edi,[eax+0x1]
4157b244: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b24a: 72 18                            jb     0x4157b264
4157b24c: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b24f: 83 c1 fc                         add    ecx,0xfffffffc
4157b252: 29 d1                            sub    ecx,edx
4157b254: 83 f9 20                         cmp    ecx,0x20
4157b257: 0f 83 6f 03 00 00                jae    0x4157b5cc
4157b25d: 83 c0 24                         add    eax,0x24
4157b260: 89 c7                            mov    edi,eax
4157b262: 89 d1                            mov    ecx,edx
4157b264: 57                               push   edi
4157b265: 51                               push   ecx
4157b266: e8 7a c9 82 00                   call   0x41da7be5
4157b26b: 83 c4 08                         add    esp,0x8
4157b26e: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157b275: c7 46 3c 0f 00 00 00             mov    DWORD PTR [esi+0x3c],0xf
4157b27c: c6 46 28 00                      mov    BYTE PTR [esi+0x28],0x0
4157b280: 8b 46 24                         mov    eax,DWORD PTR [esi+0x24]
4157b283: 83 f8 10                         cmp    eax,0x10
4157b286: 72 30                            jb     0x4157b2b8
4157b288: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
4157b28b: 8d 78 01                         lea    edi,[eax+0x1]
4157b28e: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b294: 72 18                            jb     0x4157b2ae
4157b296: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b299: 83 c1 fc                         add    ecx,0xfffffffc
4157b29c: 29 d1                            sub    ecx,edx
4157b29e: 83 f9 20                         cmp    ecx,0x20
4157b2a1: 0f 83 25 03 00 00                jae    0x4157b5cc
4157b2a7: 83 c0 24                         add    eax,0x24
4157b2aa: 89 c7                            mov    edi,eax
4157b2ac: 89 d1                            mov    ecx,edx
4157b2ae: 57                               push   edi
4157b2af: 51                               push   ecx
4157b2b0: e8 30 c9 82 00                   call   0x41da7be5
4157b2b5: 83 c4 08                         add    esp,0x8
4157b2b8: 80 be dc 00 00 00 00             cmp    BYTE PTR [esi+0xdc],0x0
4157b2bf: 0f 84 9c 02 00 00                je     0x4157b561
4157b2c5: 89 26                            mov    DWORD PTR [esi],esp
4157b2c7: 50                               push   eax
4157b2c8: 83 ec 0c                         sub    esp,0xc
4157b2cb: 89 e0                            mov    eax,esp
4157b2cd: 8d 48 08                         lea    ecx,[eax+0x8]
4157b2d0: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4157b2d7: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
4157b2da: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157b2dd: c6 07 09                         mov    BYTE PTR [edi],0x9
4157b2e0: 88 10                            mov    BYTE PTR [eax],dl
4157b2e2: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157b2e7: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157b2ec: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157b2f1: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b2f6: c7 86 30 01 00 00 01 00 00 00    mov    DWORD PTR [esi+0x130],0x1
4157b300: 52                               push   edx
4157b301: e8 1a 3a d9 ff                   call   0x4130ed20
4157b306: e9 9e 02 00 00                   jmp    0x4157b5a9
4157b30b: 0f b6 83 98 00 00 00             movzx  eax,BYTE PTR [ebx+0x98]
4157b312: 89 4e 40                         mov    DWORD PTR [esi+0x40],ecx
4157b315: 0f 57 c0                         xorps  xmm0,xmm0
4157b318: 0f 11 46 44                      movups XMMWORD PTR [esi+0x44],xmm0
4157b31c: c6 46 54 00                      mov    BYTE PTR [esi+0x54],0x0
4157b320: 88 46 55                         mov    BYTE PTR [esi+0x55],al
4157b323: c7 86 30 01 00 00 09 00 00 00    mov    DWORD PTR [esi+0x130],0x9
4157b32d: 8d 46 40                         lea    eax,[esi+0x40]
4157b330: 89 d9                            mov    ecx,ebx
4157b332: 50                               push   eax
4157b333: e8 48 24 01 00                   call   0x4158d780
4157b338: 80 7d 08 00                      cmp    BYTE PTR [ebp+0x8],0x0
4157b33c: 8b 06                            mov    eax,DWORD PTR [esi]
4157b33e: 0f 84 a3 01 00 00                je     0x4157b4e7
4157b344: 8d 48 30                         lea    ecx,[eax+0x30]
4157b347: 89 4e 08                         mov    DWORD PTR [esi+0x8],ecx
4157b34a: e8 11 09 00 00                   call   0x4157bc60
4157b34f: 8b 0e                            mov    ecx,DWORD PTR [esi]
4157b351: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4157b354: 83 f8 0f                         cmp    eax,0xf
4157b357: 0f 84 8a 01 00 00                je     0x4157b4e7
4157b35d: c7 46 20 05 00 00 00             mov    DWORD PTR [esi+0x20],0x5
4157b364: c7 46 24 0f 00 00 00             mov    DWORD PTR [esi+0x24],0xf
4157b36b: 0f 28 05 b0 e5 09 42             movaps xmm0,XMMWORD PTR ds:0x4209e5b0
4157b372: 0f 11 46 10                      movups XMMWORD PTR [esi+0x10],xmm0
4157b376: c6 46 14 65                      mov    BYTE PTR [esi+0x14],0x65
4157b37a: c7 86 30 01 00 00 0a 00 00 00    mov    DWORD PTR [esi+0x130],0xa
4157b384: 8d 46 10                         lea    eax,[esi+0x10]
4157b387: 8d 56 28                         lea    edx,[esi+0x28]
4157b38a: 50                               push   eax
4157b38b: 6a 0f                            push   0xf
4157b38d: 52                               push   edx
4157b38e: e8 ad 72 00 00                   call   0x41582640
4157b393: 8b 0e                            mov    ecx,DWORD PTR [esi]
4157b395: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4157b398: 89 46 68                         mov    DWORD PTR [esi+0x68],eax
4157b39b: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4157b3a0: f2 0f 11 46 60                   movsd  QWORD PTR [esi+0x60],xmm0
4157b3a5: c7 86 30 01 00 00 0b 00 00 00    mov    DWORD PTR [esi+0x130],0xb
4157b3af: 8d 46 60                         lea    eax,[esi+0x60]
4157b3b2: 8d 8e 88 00 00 00                lea    ecx,[esi+0x88]
4157b3b8: 6a 00                            push   0x0
4157b3ba: 8d 56 28                         lea    edx,[esi+0x28]
4157b3bd: 52                               push   edx
4157b3be: 50                               push   eax
4157b3bf: 6a 65                            push   0x65
4157b3c1: 51                               push   ecx
4157b3c2: e8 a9 10 00 00                   call   0x4157c470
4157b3c7: 83 c4 14                         add    esp,0x14
4157b3ca: c7 86 30 01 00 00 0c 00 00 00    mov    DWORD PTR [esi+0x130],0xc
4157b3d4: 8d 46 70                         lea    eax,[esi+0x70]
4157b3d7: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
4157b3da: 50                               push   eax
4157b3db: e8 f0 8b fc ff                   call   0x41543fd0
4157b3e0: c6 46 54 01                      mov    BYTE PTR [esi+0x54],0x1
4157b3e4: 80 7e 55 00                      cmp    BYTE PTR [esi+0x55],0x0
4157b3e8: 0f 85 0c 02 00 00                jne    0x4157b5fa
4157b3ee: 8b 86 84 00 00 00                mov    eax,DWORD PTR [esi+0x84]
4157b3f4: 83 f8 10                         cmp    eax,0x10
4157b3f7: 72 30                            jb     0x4157b429
4157b3f9: 8b 4e 70                         mov    ecx,DWORD PTR [esi+0x70]
4157b3fc: 8d 78 01                         lea    edi,[eax+0x1]
4157b3ff: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b405: 72 18                            jb     0x4157b41f
4157b407: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b40a: 83 c1 fc                         add    ecx,0xfffffffc
4157b40d: 29 d1                            sub    ecx,edx
4157b40f: 83 f9 20                         cmp    ecx,0x20
4157b412: 0f 83 b4 01 00 00                jae    0x4157b5cc
4157b418: 83 c0 24                         add    eax,0x24
4157b41b: 89 c7                            mov    edi,eax
4157b41d: 89 d1                            mov    ecx,edx
4157b41f: 57                               push   edi
4157b420: 51                               push   ecx
4157b421: e8 bf c7 82 00                   call   0x41da7be5
4157b426: 83 c4 08                         add    esp,0x8
4157b429: c7 86 88 00 00 00 60 3a 06 42    mov    DWORD PTR [esi+0x88],0x42063a60
4157b433: c7 86 98 00 00 00 e4 a0 05 42    mov    DWORD PTR [esi+0x98],0x4205a0e4
4157b43d: 8d 86 9c 00 00 00                lea    eax,[esi+0x9c]
4157b443: 50                               push   eax
4157b444: e8 9c f8 a8 00                   call   0x4200ace5
4157b449: 83 c4 04                         add    esp,0x4
4157b44c: c7 86 88 00 00 00 e4 a0 05 42    mov    DWORD PTR [esi+0x88],0x4205a0e4
4157b456: 8d 86 8c 00 00 00                lea    eax,[esi+0x8c]
4157b45c: 50                               push   eax
4157b45d: e8 83 f8 a8 00                   call   0x4200ace5
4157b462: 83 c4 04                         add    esp,0x4
4157b465: 8b 46 3c                         mov    eax,DWORD PTR [esi+0x3c]
4157b468: 83 f8 10                         cmp    eax,0x10
4157b46b: 72 30                            jb     0x4157b49d
4157b46d: 8b 4e 28                         mov    ecx,DWORD PTR [esi+0x28]
4157b470: 8d 78 01                         lea    edi,[eax+0x1]
4157b473: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b479: 72 18                            jb     0x4157b493
4157b47b: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b47e: 83 c1 fc                         add    ecx,0xfffffffc
4157b481: 29 d1                            sub    ecx,edx
4157b483: 83 f9 20                         cmp    ecx,0x20
4157b486: 0f 83 40 01 00 00                jae    0x4157b5cc
4157b48c: 83 c0 24                         add    eax,0x24
4157b48f: 89 c7                            mov    edi,eax
4157b491: 89 d1                            mov    ecx,edx
4157b493: 57                               push   edi
4157b494: 51                               push   ecx
4157b495: e8 4b c7 82 00                   call   0x41da7be5
4157b49a: 83 c4 08                         add    esp,0x8
4157b49d: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4157b4a4: c7 46 3c 0f 00 00 00             mov    DWORD PTR [esi+0x3c],0xf
4157b4ab: c6 46 28 00                      mov    BYTE PTR [esi+0x28],0x0
4157b4af: 8b 46 24                         mov    eax,DWORD PTR [esi+0x24]
4157b4b2: 83 f8 10                         cmp    eax,0x10
4157b4b5: 72 30                            jb     0x4157b4e7
4157b4b7: 8b 4e 10                         mov    ecx,DWORD PTR [esi+0x10]
4157b4ba: 8d 78 01                         lea    edi,[eax+0x1]
4157b4bd: 81 ff 00 10 00 00                cmp    edi,0x1000
4157b4c3: 72 18                            jb     0x4157b4dd
4157b4c5: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b4c8: 83 c1 fc                         add    ecx,0xfffffffc
4157b4cb: 29 d1                            sub    ecx,edx
4157b4cd: 83 f9 20                         cmp    ecx,0x20
4157b4d0: 0f 83 f6 00 00 00                jae    0x4157b5cc
4157b4d6: 83 c0 24                         add    eax,0x24
4157b4d9: 89 c7                            mov    edi,eax
4157b4db: 89 d1                            mov    ecx,edx
4157b4dd: 57                               push   edi
4157b4de: 51                               push   ecx
4157b4df: e8 01 c7 82 00                   call   0x41da7be5
4157b4e4: 83 c4 08                         add    esp,0x8
4157b4e7: 80 7e 54 00                      cmp    BYTE PTR [esi+0x54],0x0
4157b4eb: 74 43                            je     0x4157b530
4157b4ed: 89 26                            mov    DWORD PTR [esi],esp
4157b4ef: 50                               push   eax
4157b4f0: 83 ec 0c                         sub    esp,0xc
4157b4f3: 89 e0                            mov    eax,esp
4157b4f5: 8d 48 08                         lea    ecx,[eax+0x8]
4157b4f8: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4157b4ff: 8b 7d 0c                         mov    edi,DWORD PTR [ebp+0xc]
4157b502: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157b505: c6 07 09                         mov    BYTE PTR [edi],0x9
4157b508: 88 10                            mov    BYTE PTR [eax],dl
4157b50a: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157b50f: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157b514: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157b519: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b51e: c7 86 30 01 00 00 08 00 00 00    mov    DWORD PTR [esi+0x130],0x8
4157b528: 52                               push   edx
4157b529: e8 f2 37 d9 ff                   call   0x4130ed20
4157b52e: 8b 26                            mov    esp,DWORD PTR [esi]
4157b530: 8b 4e 44                         mov    ecx,DWORD PTR [esi+0x44]
4157b533: 85 c9                            test   ecx,ecx
4157b535: 74 7f                            je     0x4157b5b6
4157b537: 8b 46 4c                         mov    eax,DWORD PTR [esi+0x4c]
4157b53a: 29 c8                            sub    eax,ecx
4157b53c: 3d 00 10 00 00                   cmp    eax,0x1000
4157b541: 72 12                            jb     0x4157b555
4157b543: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4157b546: 83 c1 fc                         add    ecx,0xfffffffc
4157b549: 29 d1                            sub    ecx,edx
4157b54b: 83 f9 20                         cmp    ecx,0x20
4157b54e: 73 7c                            jae    0x4157b5cc
4157b550: 83 c0 23                         add    eax,0x23
4157b553: 89 d1                            mov    ecx,edx
4157b555: 50                               push   eax
4157b556: 51                               push   ecx
4157b557: e8 89 c6 82 00                   call   0x41da7be5
4157b55c: 83 c4 08                         add    esp,0x8
4157b55f: eb 55                            jmp    0x4157b5b6
4157b561: 8b 4d 0c                         mov    ecx,DWORD PTR [ebp+0xc]
4157b564: 80 39 09                         cmp    BYTE PTR [ecx],0x9
4157b567: 75 42                            jne    0x4157b5ab
4157b569: 89 26                            mov    DWORD PTR [esi],esp
4157b56b: 50                               push   eax
4157b56c: 83 ec 0c                         sub    esp,0xc
4157b56f: 89 e0                            mov    eax,esp
4157b571: 89 cf                            mov    edi,ecx
4157b573: 8d 48 08                         lea    ecx,[eax+0x8]
4157b576: c7 40 08 00 00 00 00             mov    DWORD PTR [eax+0x8],0x0
4157b57d: 0f b6 17                         movzx  edx,BYTE PTR [edi]
4157b580: c6 07 00                         mov    BYTE PTR [edi],0x0
4157b583: 88 10                            mov    BYTE PTR [eax],dl
4157b585: f2 0f 10 47 08                   movsd  xmm0,QWORD PTR [edi+0x8]
4157b58a: f2 0f 10 48 08                   movsd  xmm1,QWORD PTR [eax+0x8]
4157b58f: f2 0f 11 4f 08                   movsd  QWORD PTR [edi+0x8],xmm1
4157b594: f2 0f 11 40 08                   movsd  QWORD PTR [eax+0x8],xmm0
4157b599: c7 86 30 01 00 00 02 00 00 00    mov    DWORD PTR [esi+0x130],0x2
4157b5a3: 52                               push   edx
4157b5a4: e8 77 37 d9 ff                   call   0x4130ed20
4157b5a9: 8b 26                            mov    esp,DWORD PTR [esi]
4157b5ab: 8d 8e a8 00 00 00                lea    ecx,[esi+0xa8]
4157b5b1: e8 fa 46 01 00                   call   0x4158fcb0
4157b5b6: 8b 86 28 01 00 00                mov    eax,DWORD PTR [esi+0x128]
4157b5bc: 64 a3 00 00 00 00                mov    fs:0x0,eax
4157b5c2: 8d 65 f4                         lea    esp,[ebp-0xc]
4157b5c5: 5e                               pop    esi
4157b5c6: 5f                               pop    edi
4157b5c7: 5b                               pop    ebx
4157b5c8: 5d                               pop    ebp
4157b5c9: c2 08 00                         ret    0x8
4157b5cc: e8 1e d7 aa 00                   call   0x42028cef
4157b5d1: 8d be 88 00 00 00                lea    edi,[esi+0x88]
4157b5d7: 89 f9                            mov    ecx,edi
4157b5d9: 8d 46 40                         lea    eax,[esi+0x40]
4157b5dc: 50                               push   eax
4157b5dd: e8 7e cf fc ff                   call   0x41548560
4157b5e2: c7 86 30 01 00 00 07 00 00 00    mov    DWORD PTR [esi+0x130],0x7
4157b5ec: 68 6c 08 1d 42                   push   0x421d086c
4157b5f1: 57                               push   edi
4157b5f2: e8 21 eb a8 00                   call   0x4200a118
4157b5f7: 83 c4 08                         add    esp,0x8
4157b5fa: 8d be a8 00 00 00                lea    edi,[esi+0xa8]
4157b600: 89 f9                            mov    ecx,edi
4157b602: 8d 86 88 00 00 00                lea    eax,[esi+0x88]
4157b608: 50                               push   eax
4157b609: e8 52 cf fc ff                   call   0x41548560
4157b60e: c7 86 30 01 00 00 0d 00 00 00    mov    DWORD PTR [esi+0x130],0xd
4157b618: 68 6c 08 1d 42                   push   0x421d086c
4157b61d: 57                               push   edi
4157b61e: e8 f5 ea a8 00                   call   0x4200a118
4157b623: 83 c4 08                         add    esp,0x8
4157b626: 66 2e 0f 1f 84 00 00 00 00 00    nop    WORD PTR cs:[eax+eax*1+0x0]
4157b630: 55                               push   ebp
4157b631: 83 ec 30                         sub    esp,0x30
4157b634: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b63a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b640: 8b 56 6c                         mov    edx,DWORD PTR [esi+0x6c]
4157b643: 8b 46 0c                         mov    eax,DWORD PTR [esi+0xc]
4157b646: 8b 48 28                         mov    ecx,DWORD PTR [eax+0x28]
4157b649: 85 c9                            test   ecx,ecx
4157b64b: 74 0d                            je     0x4157b65a
4157b64d: 31 c0                            xor    eax,eax
4157b64f: 39 d1                            cmp    ecx,edx
4157b651: 0f 95 c0                         setne  al
4157b654: 8b 11                            mov    edx,DWORD PTR [ecx]
4157b656: 50                               push   eax
4157b657: ff 52 10                         call   DWORD PTR [edx+0x10]
4157b65a: 83 c4 30                         add    esp,0x30
4157b65d: 5d                               pop    ebp
4157b65e: c3                               ret
4157b65f: 90                               nop
4157b660: 55                               push   ebp
4157b661: 83 ec 30                         sub    esp,0x30
4157b664: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b66a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b670: 8d 4e 70                         lea    ecx,[esi+0x70]
4157b673: e8 78 2f d5 ff                   call   0x412ce5f0
4157b678: 83 c4 30                         add    esp,0x30
4157b67b: 5d                               pop    ebp
4157b67c: c3                               ret
4157b67d: 0f 1f 00                         nop    DWORD PTR [eax]
4157b680: 55                               push   ebp
4157b681: 83 ec 30                         sub    esp,0x30
4157b684: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b68a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b690: 8d 4e 40                         lea    ecx,[esi+0x40]
4157b693: e8 78 d9 d8 ff                   call   0x41309010
4157b698: 83 c4 30                         add    esp,0x30
4157b69b: 5d                               pop    ebp
4157b69c: c3                               ret
4157b69d: 0f 1f 00                         nop    DWORD PTR [eax]
4157b6a0: 55                               push   ebp
4157b6a1: 83 ec 30                         sub    esp,0x30
4157b6a4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b6aa: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b6b0: 8d 4e 28                         lea    ecx,[esi+0x28]
4157b6b3: e8 38 2f d5 ff                   call   0x412ce5f0
4157b6b8: 83 c4 30                         add    esp,0x30
4157b6bb: 5d                               pop    ebp
4157b6bc: c3                               ret
4157b6bd: 0f 1f 00                         nop    DWORD PTR [eax]
4157b6c0: 55                               push   ebp
4157b6c1: 83 ec 30                         sub    esp,0x30
4157b6c4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b6ca: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b6d0: 8d 4e 10                         lea    ecx,[esi+0x10]
4157b6d3: e8 18 2f d5 ff                   call   0x412ce5f0
4157b6d8: 83 c4 30                         add    esp,0x30
4157b6db: 5d                               pop    ebp
4157b6dc: c3                               ret
4157b6dd: 0f 1f 00                         nop    DWORD PTR [eax]
4157b6e0: 55                               push   ebp
4157b6e1: 83 ec 30                         sub    esp,0x30
4157b6e4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b6ea: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b6f0: e8 30 eb a8 00                   call   0x4200a225
4157b6f5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157b700: 55                               push   ebp
4157b701: 83 ec 30                         sub    esp,0x30
4157b704: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b70a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b710: 8d 8e a8 00 00 00                lea    ecx,[esi+0xa8]
4157b716: e8 95 45 01 00                   call   0x4158fcb0
4157b71b: 83 c4 30                         add    esp,0x30
4157b71e: 5d                               pop    ebp
4157b71f: c3                               ret
4157b720: 55                               push   ebp
4157b721: 83 ec 30                         sub    esp,0x30
4157b724: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b72a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b730: 8d 4e 70                         lea    ecx,[esi+0x70]
4157b733: e8 b8 2e d5 ff                   call   0x412ce5f0
4157b738: 83 c4 30                         add    esp,0x30
4157b73b: 5d                               pop    ebp
4157b73c: c3                               ret
4157b73d: 0f 1f 00                         nop    DWORD PTR [eax]
4157b740: 55                               push   ebp
4157b741: 83 ec 30                         sub    esp,0x30
4157b744: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b74a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b750: 8d 8e 88 00 00 00                lea    ecx,[esi+0x88]
4157b756: e8 b5 d8 d8 ff                   call   0x41309010
4157b75b: 83 c4 30                         add    esp,0x30
4157b75e: 5d                               pop    ebp
4157b75f: c3                               ret
4157b760: 55                               push   ebp
4157b761: 83 ec 30                         sub    esp,0x30
4157b764: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b76a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b770: 8d 4e 28                         lea    ecx,[esi+0x28]
4157b773: e8 78 2e d5 ff                   call   0x412ce5f0
4157b778: 83 c4 30                         add    esp,0x30
4157b77b: 5d                               pop    ebp
4157b77c: c3                               ret
4157b77d: 0f 1f 00                         nop    DWORD PTR [eax]
4157b780: 55                               push   ebp
4157b781: 83 ec 30                         sub    esp,0x30
4157b784: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b78a: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b790: 8d 4e 10                         lea    ecx,[esi+0x10]
4157b793: e8 58 2e d5 ff                   call   0x412ce5f0
4157b798: 83 c4 30                         add    esp,0x30
4157b79b: 5d                               pop    ebp
4157b79c: c3                               ret
4157b79d: 0f 1f 00                         nop    DWORD PTR [eax]
4157b7a0: 55                               push   ebp
4157b7a1: 83 ec 30                         sub    esp,0x30
4157b7a4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b7aa: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b7b0: e8 70 ea a8 00                   call   0x4200a225
4157b7b5: 66 66 2e 0f 1f 84 00 00 00 00 00 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4157b7c0: 55                               push   ebp
4157b7c1: 83 ec 30                         sub    esp,0x30
4157b7c4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b7ca: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b7d0: 8d 4e 40                         lea    ecx,[esi+0x40]
4157b7d3: e8 b8 78 d9 ff                   call   0x41313090
4157b7d8: 83 c4 30                         add    esp,0x30
4157b7db: 5d                               pop    ebp
4157b7dc: c3                               ret
4157b7dd: 0f 1f 00                         nop    DWORD PTR [eax]
4157b7e0: 55                               push   ebp
4157b7e1: 83 ec 30                         sub    esp,0x30
4157b7e4: 8d b5 cc fe ff ff                lea    esi,[ebp-0x134]
4157b7ea: 8b ae 20 01 00 00                mov    ebp,DWORD PTR [esi+0x120]
4157b7f0: e8 30 ea a8 00                   call   0x4200a225
```

### 0x4158d780

```asm
4158d780: 55                               push   ebp
4158d781: 89 e5                            mov    ebp,esp
4158d783: 53                               push   ebx
4158d784: 57                               push   edi
4158d785: 56                               push   esi
4158d786: 83 e4 f0                         and    esp,0xfffffff0
4158d789: 81 ec f0 00 00 00                sub    esp,0xf0
4158d78f: 89 e6                            mov    esi,esp
4158d791: 89 ae d8 00 00 00                mov    DWORD PTR [esi+0xd8],ebp
4158d797: 89 cb                            mov    ebx,ecx
4158d799: 8b 55 08                         mov    edx,DWORD PTR [ebp+0x8]
4158d79c: 89 a6 dc 00 00 00                mov    DWORD PTR [esi+0xdc],esp
4158d7a2: c7 86 e8 00 00 00 ff ff ff ff    mov    DWORD PTR [esi+0xe8],0xffffffff
4158d7ac: 8d 86 e0 00 00 00                lea    eax,[esi+0xe0]
4158d7b2: c7 86 e4 00 00 00 80 00 59 41    mov    DWORD PTR [esi+0xe4],0x41590080
4158d7bc: 64 8b 0d 00 00 00 00             mov    ecx,DWORD PTR fs:0x0
4158d7c3: 89 8e e0 00 00 00                mov    DWORD PTR [esi+0xe0],ecx
4158d7c9: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158d7cf: 0f 57 c0                         xorps  xmm0,xmm0
4158d7d2: 0f 29 86 a0 00 00 00             movaps XMMWORD PTR [esi+0xa0],xmm0
4158d7d9: 8d 42 04                         lea    eax,[edx+0x4]
4158d7dc: 89 86 bc 00 00 00                mov    DWORD PTR [esi+0xbc],eax
4158d7e2: 8d 43 30                         lea    eax,[ebx+0x30]
4158d7e5: 89 46 04                         mov    DWORD PTR [esi+0x4],eax
4158d7e8: 8d 43 5c                         lea    eax,[ebx+0x5c]
4158d7eb: 89 86 9c 00 00 00                mov    DWORD PTR [esi+0x9c],eax
4158d7f1: c7 46 7c 00 00 00 00             mov    DWORD PTR [esi+0x7c],0x0
4158d7f8: 8d 7e 38                         lea    edi,[esi+0x38]
4158d7fb: 8d 56 5c                         lea    edx,[esi+0x5c]
4158d7fe: 89 1e                            mov    DWORD PTR [esi],ebx
4158d800: eb 13                            jmp    0x4158d815
4158d802: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d805: e8 56 e4 fe ff                   call   0x4157bc60
4158d80a: 8b 1e                            mov    ebx,DWORD PTR [esi]
4158d80c: 89 43 28                         mov    DWORD PTR [ebx+0x28],eax
4158d80f: 8d 7e 38                         lea    edi,[esi+0x38]
4158d812: 8d 56 5c                         lea    edx,[esi+0x5c]
4158d815: f6 46 7c 01                      test   BYTE PTR [esi+0x7c],0x1
4158d819: 0f 85 b8 02 00 00                jne    0x4158dad7
4158d81f: 8b 43 28                         mov    eax,DWORD PTR [ebx+0x28]
4158d822: 48                               dec    eax
4158d823: 83 f8 0d                         cmp    eax,0xd
4158d826: 0f 87 83 04 00 00                ja     0x4158dcaf
4158d82c: ff 24 85 e4 e7 58 41             jmp    DWORD PTR [eax*4+0x4158e7e4]
4158d833: c6 46 5c 02                      mov    BYTE PTR [esi+0x5c],0x2
4158d837: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158d841: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158d844: 52                               push   edx
4158d845: e8 96 8f fb ff                   call   0x415467e0
4158d84a: 89 46 38                         mov    DWORD PTR [esi+0x38],eax
4158d84d: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158d850: 8b 51 08                         mov    edx,DWORD PTR [ecx+0x8]
4158d853: 3b 51 0c                         cmp    edx,DWORD PTR [ecx+0xc]
4158d856: 0f 84 5a 01 00 00                je     0x4158d9b6
4158d85c: 89 02                            mov    DWORD PTR [edx],eax
4158d85e: 83 41 08 04                      add    DWORD PTR [ecx+0x8],0x4
4158d862: e9 5f 01 00 00                   jmp    0x4158d9c6
4158d867: 66 0f 1f 84 00 00 00 00 00       nop    WORD PTR [eax+eax*1+0x0]
4158d870: c6 46 5c 01                      mov    BYTE PTR [esi+0x5c],0x1
4158d874: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158d87e: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158d881: 52                               push   edx
4158d882: e8 59 8f fb ff                   call   0x415467e0
4158d887: 89 46 38                         mov    DWORD PTR [esi+0x38],eax
4158d88a: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158d88d: 8b 51 08                         mov    edx,DWORD PTR [ecx+0x8]
4158d890: 3b 51 0c                         cmp    edx,DWORD PTR [ecx+0xc]
4158d893: 74 08                            je     0x4158d89d
4158d895: 89 02                            mov    DWORD PTR [edx],eax
4158d897: 83 41 08 04                      add    DWORD PTR [ecx+0x8],0x4
4158d89b: eb 10                            jmp    0x4158d8ad
4158d89d: 8b 8e bc 00 00 00                mov    ecx,DWORD PTR [esi+0xbc]
4158d8a3: 8d 46 38                         lea    eax,[esi+0x38]
4158d8a6: 50                               push   eax
4158d8a7: 52                               push   edx
4158d8a8: e8 a3 36 d6 ff                   call   0x412f0f50
4158d8ad: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d8b0: e8 ab e3 fe ff                   call   0x4157bc60
4158d8b5: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158d8b7: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4158d8ba: 83 f8 0b                         cmp    eax,0xb
4158d8bd: 0f 85 8d 00 00 00                jne    0x4158d950
4158d8c3: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158d8c6: 83 40 08 fc                      add    DWORD PTR [eax+0x8],0xfffffffc
4158d8ca: 8b 96 ac 00 00 00                mov    edx,DWORD PTR [esi+0xac]
4158d8d0: 85 d2                            test   edx,edx
4158d8d2: 0f 84 67 05 00 00                je     0x4158de3f
4158d8d8: 89 d0                            mov    eax,edx
4158d8da: 83 e0 1f                         and    eax,0x1f
4158d8dd: 8d 48 ff                         lea    ecx,[eax-0x1]
4158d8e0: c1 e9 05                         shr    ecx,0x5
4158d8e3: 83 e8 01                         sub    eax,0x1
4158d8e6: bf ff ff ff ff                   mov    edi,0xffffffff
4158d8eb: 0f 42 cf                         cmovb  ecx,edi
4158d8ee: 89 d7                            mov    edi,edx
4158d8f0: c1 ef 05                         shr    edi,0x5
4158d8f3: 85 d2                            test   edx,edx
4158d8f5: 8d 97 00 00 00 38                lea    edx,[edi+0x38000000]
4158d8fb: 0f 49 d7                         cmovns edx,edi
4158d8fe: c1 e2 02                         shl    edx,0x2
4158d901: 03 96 a0 00 00 00                add    edx,DWORD PTR [esi+0xa0]
4158d907: 8b 0c 8a                         mov    ecx,DWORD PTR [edx+ecx*4]
4158d90a: 0f a3 c1                         bt     ecx,eax
4158d90d: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158d917: 0f 83 df 00 00 00                jae    0x4158d9fc
4158d91d: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d920: e8 3b e3 fe ff                   call   0x4157bc60
4158d925: 8b 1e                            mov    ebx,DWORD PTR [esi]
4158d927: 89 43 28                         mov    DWORD PTR [ebx+0x28],eax
4158d92a: 83 f8 0d                         cmp    eax,0xd
4158d92d: 0f 84 cf fe ff ff                je     0x4158d802
4158d933: 83 f8 0a                         cmp    eax,0xa
4158d936: 0f 84 3b 01 00 00                je     0x4158da77
4158d93c: e9 95 06 00 00                   jmp    0x4158dfd6
4158d941: 66 66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 data16 data16 data16 data16 data16 nop WORD PTR cs:[eax+eax*1+0x0]
4158d950: 83 f8 04                         cmp    eax,0x4
4158d953: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158d956: 0f 85 36 05 00 00                jne    0x4158de92
4158d95c: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4158d95f: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4158d962: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4158d965: ff b6 9c 00 00 00                push   DWORD PTR [esi+0x9c]
4158d96b: 8d 46 38                         lea    eax,[esi+0x38]
4158d96e: 50                               push   eax
4158d96f: e8 ec 47 d8 ff                   call   0x41312160
4158d974: 8b 46 38                         mov    eax,DWORD PTR [esi+0x38]
4158d977: 83 c0 28                         add    eax,0x28
4158d97a: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158d97d: 89 41 10                         mov    DWORD PTR [ecx+0x10],eax
4158d980: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d983: e8 d8 e2 fe ff                   call   0x4157bc60
4158d988: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158d98a: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4158d98d: 83 f8 0c                         cmp    eax,0xc
4158d990: 0f 85 9e 05 00 00                jne    0x4158df34
4158d996: c6 46 38 00                      mov    BYTE PTR [esi+0x38],0x0
4158d99a: 8d 8e a0 00 00 00                lea    ecx,[esi+0xa0]
4158d9a0: 8d 46 38                         lea    eax,[esi+0x38]
4158d9a3: 50                               push   eax
4158d9a4: e8 37 cd fe ff                   call   0x4157a6e0
4158d9a9: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d9ac: e8 af e2 fe ff                   call   0x4157bc60
4158d9b1: e9 54 fe ff ff                   jmp    0x4158d80a
4158d9b6: 8b 8e bc 00 00 00                mov    ecx,DWORD PTR [esi+0xbc]
4158d9bc: 8d 46 38                         lea    eax,[esi+0x38]
4158d9bf: 50                               push   eax
4158d9c0: 52                               push   edx
4158d9c1: e8 8a 35 d6 ff                   call   0x412f0f50
4158d9c6: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d9c9: e8 92 e2 fe ff                   call   0x4157bc60
4158d9ce: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158d9d0: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4158d9d3: 83 f8 0a                         cmp    eax,0xa
4158d9d6: 0f 84 e7 fe ff ff                je     0x4158d8c3
4158d9dc: c6 46 38 01                      mov    BYTE PTR [esi+0x38],0x1
4158d9e0: 8d 8e a0 00 00 00                lea    ecx,[esi+0xa0]
4158d9e6: 8d 46 38                         lea    eax,[esi+0x38]
4158d9e9: 50                               push   eax
4158d9ea: e8 f1 cc fe ff                   call   0x4157a6e0
4158d9ef: 8d 7e 38                         lea    edi,[esi+0x38]
4158d9f2: 8b 1e                            mov    ebx,DWORD PTR [esi]
4158d9f4: 8d 56 5c                         lea    edx,[esi+0x5c]
4158d9f7: e9 19 fe ff ff                   jmp    0x4158d815
4158d9fc: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158d9ff: e8 5c e2 fe ff                   call   0x4157bc60
4158da04: 8b 1e                            mov    ebx,DWORD PTR [esi]
4158da06: 89 43 28                         mov    DWORD PTR [ebx+0x28],eax
4158da09: 83 f8 0d                         cmp    eax,0xd
4158da0c: 75 60                            jne    0x4158da6e
4158da0e: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158da11: e8 4a e2 fe ff                   call   0x4157bc60
4158da16: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158da18: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4158da1b: 83 f8 04                         cmp    eax,0x4
4158da1e: 0f 85 f6 06 00 00                jne    0x4158e11a
4158da24: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158da27: 8b 40 08                         mov    eax,DWORD PTR [eax+0x8]
4158da2a: 8b 40 fc                         mov    eax,DWORD PTR [eax-0x4]
4158da2d: 8b 48 08                         mov    ecx,DWORD PTR [eax+0x8]
4158da30: ff b6 9c 00 00 00                push   DWORD PTR [esi+0x9c]
4158da36: 8d 46 38                         lea    eax,[esi+0x38]
4158da39: 50                               push   eax
4158da3a: e8 21 47 d8 ff                   call   0x41312160
4158da3f: 8b 46 38                         mov    eax,DWORD PTR [esi+0x38]
4158da42: 83 c0 28                         add    eax,0x28
4158da45: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158da48: 89 41 10                         mov    DWORD PTR [ecx+0x10],eax
4158da4b: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158da4e: e8 0d e2 fe ff                   call   0x4157bc60
4158da53: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158da55: 89 41 28                         mov    DWORD PTR [ecx+0x28],eax
4158da58: 83 f8 0c                         cmp    eax,0xc
4158da5b: 0f 85 5b 07 00 00                jne    0x4158e1bc
4158da61: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158da64: e8 f7 e1 fe ff                   call   0x4157bc60
4158da69: e9 9c fd ff ff                   jmp    0x4158d80a
4158da6e: 83 f8 0b                         cmp    eax,0xb
4158da71: 0f 85 01 06 00 00                jne    0x4158e078
4158da77: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158da7a: 83 40 08 fc                      add    DWORD PTR [eax+0x8],0xfffffffc
4158da7e: 8b 96 ac 00 00 00                mov    edx,DWORD PTR [esi+0xac]
4158da84: 89 d0                            mov    eax,edx
4158da86: 83 e0 1f                         and    eax,0x1f
4158da89: 8d 48 ff                         lea    ecx,[eax-0x1]
4158da8c: c1 e9 05                         shr    ecx,0x5
4158da8f: 83 e8 01                         sub    eax,0x1
4158da92: bf ff ff ff ff                   mov    edi,0xffffffff
4158da97: 0f 42 cf                         cmovb  ecx,edi
4158da9a: 89 d7                            mov    edi,edx
4158da9c: c1 ef 05                         shr    edi,0x5
4158da9f: 85 d2                            test   edx,edx
4158daa1: 8d 97 00 00 00 38                lea    edx,[edi+0x38000000]
4158daa7: 0f 49 d7                         cmovns edx,edi
4158daaa: c1 e2 02                         shl    edx,0x2
4158daad: 03 96 a0 00 00 00                add    edx,DWORD PTR [esi+0xa0]
4158dab3: 8d 14 8a                         lea    edx,[edx+ecx*4]
4158dab6: 83 e0 1f                         and    eax,0x1f
4158dab9: 8d 8e a0 00 00 00                lea    ecx,[esi+0xa0]
4158dabf: 50                               push   eax
4158dac0: 52                               push   edx
4158dac1: 8d 7e 38                         lea    edi,[esi+0x38]
4158dac4: 57                               push   edi
4158dac5: e8 a6 96 ff ff                   call   0x41587170
4158daca: b0 01                            mov    al,0x1
4158dacc: 89 46 7c                         mov    DWORD PTR [esi+0x7c],eax
4158dacf: 8d 56 5c                         lea    edx,[esi+0x5c]
4158dad2: e9 3e fd ff ff                   jmp    0x4158d815
4158dad7: c7 46 7c 00 00 00 00             mov    DWORD PTR [esi+0x7c],0x0
4158dade: e9 e7 fd ff ff                   jmp    0x4158d8ca
4158dae3: f2 0f 10 43 78                   movsd  xmm0,QWORD PTR [ebx+0x78]
4158dae8: f2 0f 11 46 38                   movsd  QWORD PTR [esi+0x38],xmm0
4158daed: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158daf7: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158dafa: 57                               push   edi
4158dafb: e8 30 60 fc ff                   call   0x41553b30
4158db00: e9 c5 fd ff ff                   jmp    0x4158d8ca
4158db05: f2 0f 10 83 88 00 00 00          movsd  xmm0,QWORD PTR [ebx+0x88]
4158db0d: f2 0f 11 86 d0 00 00 00          movsd  QWORD PTR [esi+0xd0],xmm0
4158db15: f2 0f 11 46 38                   movsd  QWORD PTR [esi+0x38],xmm0
4158db1a: 57                               push   edi
4158db1b: e8 8c 91 a9 00                   call   0x42026cac
4158db20: 83 c4 04                         add    esp,0x4
4158db23: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158db2d: 66 85 c0                         test   ax,ax
4158db30: 0f 8f 4a 07 00 00                jg     0x4158e280
4158db36: f2 0f 10 86 d0 00 00 00          movsd  xmm0,QWORD PTR [esi+0xd0]
4158db3e: f2 0f 11 46 38                   movsd  QWORD PTR [esi+0x38],xmm0
4158db43: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158db46: 57                               push   edi
4158db47: e8 94 73 fc ff                   call   0x41554ee0
4158db4c: e9 79 fd ff ff                   jmp    0x4158d8ca
4158db51: f2 0f 10 83 80 00 00 00          movsd  xmm0,QWORD PTR [ebx+0x80]
4158db59: f2 0f 11 46 38                   movsd  QWORD PTR [esi+0x38],xmm0
4158db5e: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158db68: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158db6b: 57                               push   edi
4158db6c: e8 ff 8d fb ff                   call   0x41546970
4158db71: e9 54 fd ff ff                   jmp    0x4158d8ca
4158db76: c6 46 38 00                      mov    BYTE PTR [esi+0x38],0x0
4158db7a: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158db84: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158db87: 57                               push   edi
4158db88: e8 53 91 fb ff                   call   0x41546ce0
4158db8d: e9 38 fd ff ff                   jmp    0x4158d8ca
4158db92: c6 46 38 01                      mov    BYTE PTR [esi+0x38],0x1
4158db96: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158dba0: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158dba3: 57                               push   edi
4158dba4: e8 37 91 fb ff                   call   0x41546ce0
4158dba9: e9 1c fd ff ff                   jmp    0x4158d8ca
4158dbae: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158dbb8: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158dbbb: ff b6 9c 00 00 00                push   DWORD PTR [esi+0x9c]
4158dbc1: e8 ea dd fb ff                   call   0x4154b9b0
4158dbc6: e9 ff fc ff ff                   jmp    0x4158d8ca
4158dbcb: c7 46 38 00 00 00 00             mov    DWORD PTR [esi+0x38],0x0
4158dbd2: c7 86 e8 00 00 00 00 00 00 00    mov    DWORD PTR [esi+0xe8],0x0
4158dbdc: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158dbdf: 57                               push   edi
4158dbe0: e8 bb c8 fb ff                   call   0x4154a4a0
4158dbe5: e9 e0 fc ff ff                   jmp    0x4158d8ca
4158dbea: c7 46 18 05 00 00 00             mov    DWORD PTR [esi+0x18],0x5
4158dbf1: c7 46 1c 0f 00 00 00             mov    DWORD PTR [esi+0x1c],0xf
4158dbf8: 0f 28 05 b0 e5 09 42             movaps xmm0,XMMWORD PTR ds:0x4209e5b0
4158dbff: 0f 11 46 08                      movups XMMWORD PTR [esi+0x8],xmm0
4158dc03: c6 46 0c 65                      mov    BYTE PTR [esi+0xc],0x65
4158dc07: c7 86 e8 00 00 00 19 00 00 00    mov    DWORD PTR [esi+0xe8],0x19
4158dc11: 8d 46 08                         lea    eax,[esi+0x8]
4158dc14: 8d 56 20                         lea    edx,[esi+0x20]
4158dc17: 89 d9                            mov    ecx,ebx
4158dc19: 50                               push   eax
4158dc1a: 6a 00                            push   0x0
4158dc1c: 52                               push   edx
4158dc1d: e8 1e 4a ff ff                   call   0x41582640
4158dc22: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158dc24: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158dc27: 89 86 c8 00 00 00                mov    DWORD PTR [esi+0xc8],eax
4158dc2d: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158dc32: f2 0f 11 86 c0 00 00 00          movsd  QWORD PTR [esi+0xc0],xmm0
4158dc3a: c7 86 e8 00 00 00 1a 00 00 00    mov    DWORD PTR [esi+0xe8],0x1a
4158dc44: 8d 86 c0 00 00 00                lea    eax,[esi+0xc0]
4158dc4a: 6a 00                            push   0x0
4158dc4c: 8d 4e 20                         lea    ecx,[esi+0x20]
4158dc4f: 51                               push   ecx
4158dc50: 50                               push   eax
4158dc51: 6a 65                            push   0x65
4158dc53: 8d 46 5c                         lea    eax,[esi+0x5c]
4158dc56: 50                               push   eax
4158dc57: e8 14 e8 fe ff                   call   0x4157c470
4158dc5c: 83 c4 14                         add    esp,0x14
4158dc5f: c7 86 e8 00 00 00 1b 00 00 00    mov    DWORD PTR [esi+0xe8],0x1b
4158dc69: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158dc6f: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158dc72: 50                               push   eax
4158dc73: e8 58 63 fb ff                   call   0x41543fd0
4158dc78: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158dc7b: c6 40 14 01                      mov    BYTE PTR [eax+0x14],0x1
4158dc7f: 80 78 15 00                      cmp    BYTE PTR [eax+0x15],0x0
4158dc83: 0f 84 c5 00 00 00                je     0x4158dd4e
4158dc89: 8d 7e 38                         lea    edi,[esi+0x38]
4158dc8c: 89 f9                            mov    ecx,edi
4158dc8e: 8d 46 5c                         lea    eax,[esi+0x5c]
4158dc91: 50                               push   eax
4158dc92: e8 c9 a8 fb ff                   call   0x41548560
4158dc97: c7 86 e8 00 00 00 1c 00 00 00    mov    DWORD PTR [esi+0xe8],0x1c
4158dca1: 68 6c 08 1d 42                   push   0x421d086c
4158dca6: 57                               push   edi
4158dca7: e8 6c c4 a7 00                   call   0x4200a118
4158dcac: 83 c4 08                         add    esp,0x8
4158dcaf: c7 46 18 05 00 00 00             mov    DWORD PTR [esi+0x18],0x5
4158dcb6: c7 46 1c 0f 00 00 00             mov    DWORD PTR [esi+0x1c],0xf
4158dcbd: 0f 28 05 b0 e5 09 42             movaps xmm0,XMMWORD PTR ds:0x4209e5b0
4158dcc4: 0f 11 46 08                      movups XMMWORD PTR [esi+0x8],xmm0
4158dcc8: c6 46 0c 65                      mov    BYTE PTR [esi+0xc],0x65
4158dccc: c7 86 e8 00 00 00 15 00 00 00    mov    DWORD PTR [esi+0xe8],0x15
4158dcd6: 8d 46 08                         lea    eax,[esi+0x8]
4158dcd9: 8d 56 20                         lea    edx,[esi+0x20]
4158dcdc: 89 d9                            mov    ecx,ebx
4158dcde: 50                               push   eax
4158dcdf: 6a 10                            push   0x10
4158dce1: 52                               push   edx
4158dce2: e8 59 49 ff ff                   call   0x41582640
4158dce7: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158dce9: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158dcec: 89 86 c8 00 00 00                mov    DWORD PTR [esi+0xc8],eax
4158dcf2: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158dcf7: f2 0f 11 86 c0 00 00 00          movsd  QWORD PTR [esi+0xc0],xmm0
4158dcff: c7 86 e8 00 00 00 16 00 00 00    mov    DWORD PTR [esi+0xe8],0x16
4158dd09: 8d 86 c0 00 00 00                lea    eax,[esi+0xc0]
4158dd0f: 6a 00                            push   0x0
4158dd11: 8d 4e 20                         lea    ecx,[esi+0x20]
4158dd14: 51                               push   ecx
4158dd15: 50                               push   eax
4158dd16: 6a 65                            push   0x65
4158dd18: 8d 46 5c                         lea    eax,[esi+0x5c]
4158dd1b: 50                               push   eax
4158dd1c: e8 4f e7 fe ff                   call   0x4157c470
4158dd21: 83 c4 14                         add    esp,0x14
4158dd24: c7 86 e8 00 00 00 17 00 00 00    mov    DWORD PTR [esi+0xe8],0x17
4158dd2e: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158dd34: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158dd37: 50                               push   eax
4158dd38: e8 93 62 fb ff                   call   0x41543fd0
4158dd3d: 8b 45 08                         mov    eax,DWORD PTR [ebp+0x8]
4158dd40: c6 40 14 01                      mov    BYTE PTR [eax+0x14],0x1
4158dd44: 80 78 15 00                      cmp    BYTE PTR [eax+0x15],0x0
4158dd48: 0f 85 cc 05 00 00                jne    0x4158e31a
4158dd4e: 8b 86 94 00 00 00                mov    eax,DWORD PTR [esi+0x94]
4158dd54: 83 f8 10                         cmp    eax,0x10
4158dd57: 72 33                            jb     0x4158dd8c
4158dd59: 8b 8e 80 00 00 00                mov    ecx,DWORD PTR [esi+0x80]
4158dd5f: 8d 78 01                         lea    edi,[eax+0x1]
4158dd62: 81 ff 00 10 00 00                cmp    edi,0x1000
4158dd68: 72 18                            jb     0x4158dd82
4158dd6a: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158dd6d: 83 c1 fc                         add    ecx,0xfffffffc
4158dd70: 29 d1                            sub    ecx,edx
4158dd72: 83 f9 20                         cmp    ecx,0x20
4158dd75: 0f 83 9a 05 00 00                jae    0x4158e315
4158dd7b: 83 c0 24                         add    eax,0x24
4158dd7e: 89 c7                            mov    edi,eax
4158dd80: 89 d1                            mov    ecx,edx
4158dd82: 57                               push   edi
4158dd83: 51                               push   ecx
4158dd84: e8 5c 9e 81 00                   call   0x41da7be5
4158dd89: 83 c4 08                         add    esp,0x8
4158dd8c: c7 46 5c 60 3a 06 42             mov    DWORD PTR [esi+0x5c],0x42063a60
4158dd93: c7 46 6c e4 a0 05 42             mov    DWORD PTR [esi+0x6c],0x4205a0e4
4158dd9a: 8d 46 70                         lea    eax,[esi+0x70]
4158dd9d: 50                               push   eax
4158dd9e: e8 42 cf a7 00                   call   0x4200ace5
4158dda3: 83 c4 04                         add    esp,0x4
4158dda6: c7 46 5c e4 a0 05 42             mov    DWORD PTR [esi+0x5c],0x4205a0e4
4158ddad: 8d 46 60                         lea    eax,[esi+0x60]
4158ddb0: 50                               push   eax
4158ddb1: e8 2f cf a7 00                   call   0x4200ace5
4158ddb6: 83 c4 04                         add    esp,0x4
4158ddb9: 8b 46 34                         mov    eax,DWORD PTR [esi+0x34]
4158ddbc: 83 f8 10                         cmp    eax,0x10
4158ddbf: 72 30                            jb     0x4158ddf1
4158ddc1: 8b 4e 20                         mov    ecx,DWORD PTR [esi+0x20]
4158ddc4: 8d 78 01                         lea    edi,[eax+0x1]
4158ddc7: 81 ff 00 10 00 00                cmp    edi,0x1000
4158ddcd: 72 18                            jb     0x4158dde7
4158ddcf: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158ddd2: 83 c1 fc                         add    ecx,0xfffffffc
4158ddd5: 29 d1                            sub    ecx,edx
4158ddd7: 83 f9 20                         cmp    ecx,0x20
4158ddda: 0f 83 35 05 00 00                jae    0x4158e315
4158dde0: 83 c0 24                         add    eax,0x24
4158dde3: 89 c7                            mov    edi,eax
4158dde5: 89 d1                            mov    ecx,edx
4158dde7: 57                               push   edi
4158dde8: 51                               push   ecx
4158dde9: e8 f7 9d 81 00                   call   0x41da7be5
4158ddee: 83 c4 08                         add    esp,0x8
4158ddf1: c7 46 30 00 00 00 00             mov    DWORD PTR [esi+0x30],0x0
4158ddf8: c7 46 34 0f 00 00 00             mov    DWORD PTR [esi+0x34],0xf
4158ddff: c6 46 20 00                      mov    BYTE PTR [esi+0x20],0x0
4158de03: 8b 46 1c                         mov    eax,DWORD PTR [esi+0x1c]
4158de06: 83 f8 10                         cmp    eax,0x10
4158de09: 72 30                            jb     0x4158de3b
4158de0b: 8b 4e 08                         mov    ecx,DWORD PTR [esi+0x8]
4158de0e: 8d 78 01                         lea    edi,[eax+0x1]
4158de11: 81 ff 00 10 00 00                cmp    edi,0x1000
4158de17: 72 18                            jb     0x4158de31
4158de19: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158de1c: 83 c1 fc                         add    ecx,0xfffffffc
4158de1f: 29 d1                            sub    ecx,edx
4158de21: 83 f9 20                         cmp    ecx,0x20
4158de24: 0f 83 eb 04 00 00                jae    0x4158e315
4158de2a: 83 c0 24                         add    eax,0x24
4158de2d: 89 c7                            mov    edi,eax
4158de2f: 89 d1                            mov    ecx,edx
4158de31: 57                               push   edi
4158de32: 51                               push   ecx
4158de33: e8 ad 9d 81 00                   call   0x41da7be5
4158de38: 83 c4 08                         add    esp,0x8
4158de3b: 31 db                            xor    ebx,ebx
4158de3d: eb 02                            jmp    0x4158de41
4158de3f: b3 01                            mov    bl,0x1
4158de41: 8b 8e a0 00 00 00                mov    ecx,DWORD PTR [esi+0xa0]
4158de47: 85 c9                            test   ecx,ecx
4158de49: 74 2f                            je     0x4158de7a
4158de4b: 8b 86 a8 00 00 00                mov    eax,DWORD PTR [esi+0xa8]
4158de51: 29 c8                            sub    eax,ecx
4158de53: 3d 00 10 00 00                   cmp    eax,0x1000
4158de58: 72 16                            jb     0x4158de70
4158de5a: 8b 51 fc                         mov    edx,DWORD PTR [ecx-0x4]
4158de5d: 83 c1 fc                         add    ecx,0xfffffffc
4158de60: 29 d1                            sub    ecx,edx
4158de62: 83 f9 20                         cmp    ecx,0x20
4158de65: 0f 83 aa 04 00 00                jae    0x4158e315
4158de6b: 83 c0 23                         add    eax,0x23
4158de6e: 89 d1                            mov    ecx,edx
4158de70: 50                               push   eax
4158de71: 51                               push   ecx
4158de72: e8 6e 9d 81 00                   call   0x41da7be5
4158de77: 83 c4 08                         add    esp,0x8
4158de7a: 8b 86 e0 00 00 00                mov    eax,DWORD PTR [esi+0xe0]
4158de80: 64 a3 00 00 00 00                mov    fs:0x0,eax
4158de86: 89 d8                            mov    eax,ebx
4158de88: 8d 65 f4                         lea    esp,[ebp-0xc]
4158de8b: 5e                               pop    esi
4158de8c: 5f                               pop    edi
4158de8d: 5b                               pop    ebx
4158de8e: 5d                               pop    ebp
4158de8f: c2 04 00                         ret    0x4
4158de92: 8d 4e 20                         lea    ecx,[esi+0x20]
4158de95: 68 2f 71 17 42                   push   0x4217712f
4158de9a: e8 51 e1 d8 ff                   call   0x4131bff0
4158de9f: c7 86 e8 00 00 00 21 00 00 00    mov    DWORD PTR [esi+0xe8],0x21
4158dea9: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158deab: 8d 46 20                         lea    eax,[esi+0x20]
4158deae: 50                               push   eax
4158deaf: 6a 04                            push   0x4
4158deb1: 8d 46 5c                         lea    eax,[esi+0x5c]
4158deb4: 50                               push   eax
4158deb5: e8 86 47 ff ff                   call   0x41582640
4158deba: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158debc: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158debf: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158dec5: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158deca: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158ded2: c7 86 e8 00 00 00 22 00 00 00    mov    DWORD PTR [esi+0xe8],0x22
4158dedc: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158dee2: 6a 00                            push   0x0
4158dee4: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158dee7: 51                               push   ecx
4158dee8: 50                               push   eax
4158dee9: 6a 65                            push   0x65
4158deeb: 8d 46 38                         lea    eax,[esi+0x38]
4158deee: 50                               push   eax
4158deef: e8 7c e5 fe ff                   call   0x4157c470
4158def4: 83 c4 14                         add    esp,0x14
4158def7: c7 86 e8 00 00 00 23 00 00 00    mov    DWORD PTR [esi+0xe8],0x23
4158df01: 8d 46 08                         lea    eax,[esi+0x8]
4158df04: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158df07: 50                               push   eax
4158df08: e8 c3 60 fb ff                   call   0x41543fd0
4158df0d: 8b 06                            mov    eax,DWORD PTR [esi]
4158df0f: 83 c0 44                         add    eax,0x44
4158df12: 8b 00                            mov    eax,DWORD PTR [eax]
4158df14: c7 86 e8 00 00 00 24 00 00 00    mov    DWORD PTR [esi+0xe8],0x24
4158df1e: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158df21: 8d 56 38                         lea    edx,[esi+0x38]
4158df24: 52                               push   edx
4158df25: 8d 56 08                         lea    edx,[esi+0x8]
4158df28: 52                               push   edx
4158df29: 50                               push   eax
4158df2a: e8 61 b3 fb ff                   call   0x41549290
4158df2f: e9 25 03 00 00                   jmp    0x4158e259
4158df34: 8d 4e 20                         lea    ecx,[esi+0x20]
4158df37: 68 71 81 17 42                   push   0x42178171
4158df3c: e8 af e0 d8 ff                   call   0x4131bff0
4158df41: c7 86 e8 00 00 00 1d 00 00 00    mov    DWORD PTR [esi+0xe8],0x1d
4158df4b: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158df4d: 8d 46 20                         lea    eax,[esi+0x20]
4158df50: 50                               push   eax
4158df51: 6a 0c                            push   0xc
4158df53: 8d 46 5c                         lea    eax,[esi+0x5c]
4158df56: 50                               push   eax
4158df57: e8 e4 46 ff ff                   call   0x41582640
4158df5c: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158df5e: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158df61: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158df67: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158df6c: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158df74: c7 86 e8 00 00 00 1e 00 00 00    mov    DWORD PTR [esi+0xe8],0x1e
4158df7e: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158df84: 6a 00                            push   0x0
4158df86: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158df89: 51                               push   ecx
4158df8a: 50                               push   eax
4158df8b: 6a 65                            push   0x65
4158df8d: 8d 46 38                         lea    eax,[esi+0x38]
4158df90: 50                               push   eax
4158df91: e8 da e4 fe ff                   call   0x4157c470
4158df96: 83 c4 14                         add    esp,0x14
4158df99: c7 86 e8 00 00 00 1f 00 00 00    mov    DWORD PTR [esi+0xe8],0x1f
4158dfa3: 8d 46 08                         lea    eax,[esi+0x8]
4158dfa6: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158dfa9: 50                               push   eax
4158dfaa: e8 21 60 fb ff                   call   0x41543fd0
4158dfaf: 8b 06                            mov    eax,DWORD PTR [esi]
4158dfb1: 83 c0 44                         add    eax,0x44
4158dfb4: 8b 00                            mov    eax,DWORD PTR [eax]
4158dfb6: c7 86 e8 00 00 00 20 00 00 00    mov    DWORD PTR [esi+0xe8],0x20
4158dfc0: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158dfc3: 8d 56 38                         lea    edx,[esi+0x38]
4158dfc6: 52                               push   edx
4158dfc7: 8d 56 08                         lea    edx,[esi+0x8]
4158dfca: 52                               push   edx
4158dfcb: 50                               push   eax
4158dfcc: e8 bf b2 fb ff                   call   0x41549290
4158dfd1: e9 83 02 00 00                   jmp    0x4158e259
4158dfd6: 8d 4e 20                         lea    ecx,[esi+0x20]
4158dfd9: 68 e8 71 17 42                   push   0x421771e8
4158dfde: e8 0d e0 d8 ff                   call   0x4131bff0
4158dfe3: c7 86 e8 00 00 00 11 00 00 00    mov    DWORD PTR [esi+0xe8],0x11
4158dfed: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158dfef: 8d 46 20                         lea    eax,[esi+0x20]
4158dff2: 50                               push   eax
4158dff3: 6a 0a                            push   0xa
4158dff5: 8d 46 5c                         lea    eax,[esi+0x5c]
4158dff8: 50                               push   eax
4158dff9: e8 42 46 ff ff                   call   0x41582640
4158dffe: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e000: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158e003: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158e009: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158e00e: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158e016: c7 86 e8 00 00 00 12 00 00 00    mov    DWORD PTR [esi+0xe8],0x12
4158e020: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158e026: 6a 00                            push   0x0
4158e028: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e02b: 51                               push   ecx
4158e02c: 50                               push   eax
4158e02d: 6a 65                            push   0x65
4158e02f: 8d 46 38                         lea    eax,[esi+0x38]
4158e032: 50                               push   eax
4158e033: e8 38 e4 fe ff                   call   0x4157c470
4158e038: 83 c4 14                         add    esp,0x14
4158e03b: c7 86 e8 00 00 00 13 00 00 00    mov    DWORD PTR [esi+0xe8],0x13
4158e045: 8d 46 08                         lea    eax,[esi+0x8]
4158e048: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e04b: 50                               push   eax
4158e04c: e8 7f 5f fb ff                   call   0x41543fd0
4158e051: 8b 06                            mov    eax,DWORD PTR [esi]
4158e053: 83 c0 44                         add    eax,0x44
4158e056: 8b 00                            mov    eax,DWORD PTR [eax]
4158e058: c7 86 e8 00 00 00 14 00 00 00    mov    DWORD PTR [esi+0xe8],0x14
4158e062: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158e065: 8d 56 38                         lea    edx,[esi+0x38]
4158e068: 52                               push   edx
4158e069: 8d 56 08                         lea    edx,[esi+0x8]
4158e06c: 52                               push   edx
4158e06d: 50                               push   eax
4158e06e: e8 1d b2 fb ff                   call   0x41549290
4158e073: e9 e1 01 00 00                   jmp    0x4158e259
4158e078: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e07b: 68 c8 7b 17 42                   push   0x42177bc8
4158e080: e8 6b df d8 ff                   call   0x4131bff0
4158e085: c7 86 e8 00 00 00 05 00 00 00    mov    DWORD PTR [esi+0xe8],0x5
4158e08f: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e091: 8d 46 20                         lea    eax,[esi+0x20]
4158e094: 50                               push   eax
4158e095: 6a 0b                            push   0xb
4158e097: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e09a: 50                               push   eax
4158e09b: e8 a0 45 ff ff                   call   0x41582640
4158e0a0: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e0a2: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158e0a5: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158e0ab: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158e0b0: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158e0b8: c7 86 e8 00 00 00 06 00 00 00    mov    DWORD PTR [esi+0xe8],0x6
4158e0c2: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158e0c8: 6a 00                            push   0x0
4158e0ca: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e0cd: 51                               push   ecx
4158e0ce: 50                               push   eax
4158e0cf: 6a 65                            push   0x65
4158e0d1: 8d 46 38                         lea    eax,[esi+0x38]
4158e0d4: 50                               push   eax
4158e0d5: e8 96 e3 fe ff                   call   0x4157c470
4158e0da: 83 c4 14                         add    esp,0x14
4158e0dd: c7 86 e8 00 00 00 07 00 00 00    mov    DWORD PTR [esi+0xe8],0x7
4158e0e7: 8d 46 08                         lea    eax,[esi+0x8]
4158e0ea: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e0ed: 50                               push   eax
4158e0ee: e8 dd 5e fb ff                   call   0x41543fd0
4158e0f3: 8b 06                            mov    eax,DWORD PTR [esi]
4158e0f5: 83 c0 44                         add    eax,0x44
4158e0f8: 8b 00                            mov    eax,DWORD PTR [eax]
4158e0fa: c7 86 e8 00 00 00 08 00 00 00    mov    DWORD PTR [esi+0xe8],0x8
4158e104: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158e107: 8d 56 38                         lea    edx,[esi+0x38]
4158e10a: 52                               push   edx
4158e10b: 8d 56 08                         lea    edx,[esi+0x8]
4158e10e: 52                               push   edx
4158e10f: 50                               push   eax
4158e110: e8 7b b1 fb ff                   call   0x41549290
4158e115: e9 3f 01 00 00                   jmp    0x4158e259
4158e11a: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e11d: 68 2f 71 17 42                   push   0x4217712f
4158e122: e8 c9 de d8 ff                   call   0x4131bff0
4158e127: c7 86 e8 00 00 00 0d 00 00 00    mov    DWORD PTR [esi+0xe8],0xd
4158e131: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e133: 8d 46 20                         lea    eax,[esi+0x20]
4158e136: 50                               push   eax
4158e137: 6a 04                            push   0x4
4158e139: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e13c: 50                               push   eax
4158e13d: e8 fe 44 ff ff                   call   0x41582640
4158e142: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e144: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158e147: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158e14d: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158e152: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158e15a: c7 86 e8 00 00 00 0e 00 00 00    mov    DWORD PTR [esi+0xe8],0xe
4158e164: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158e16a: 6a 00                            push   0x0
4158e16c: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e16f: 51                               push   ecx
4158e170: 50                               push   eax
4158e171: 6a 65                            push   0x65
4158e173: 8d 46 38                         lea    eax,[esi+0x38]
4158e176: 50                               push   eax
4158e177: e8 f4 e2 fe ff                   call   0x4157c470
4158e17c: 83 c4 14                         add    esp,0x14
4158e17f: c7 86 e8 00 00 00 0f 00 00 00    mov    DWORD PTR [esi+0xe8],0xf
4158e189: 8d 46 08                         lea    eax,[esi+0x8]
4158e18c: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e18f: 50                               push   eax
4158e190: e8 3b 5e fb ff                   call   0x41543fd0
4158e195: 8b 06                            mov    eax,DWORD PTR [esi]
4158e197: 83 c0 44                         add    eax,0x44
4158e19a: 8b 00                            mov    eax,DWORD PTR [eax]
4158e19c: c7 86 e8 00 00 00 10 00 00 00    mov    DWORD PTR [esi+0xe8],0x10
4158e1a6: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158e1a9: 8d 56 38                         lea    edx,[esi+0x38]
4158e1ac: 52                               push   edx
4158e1ad: 8d 56 08                         lea    edx,[esi+0x8]
4158e1b0: 52                               push   edx
4158e1b1: 50                               push   eax
4158e1b2: e8 d9 b0 fb ff                   call   0x41549290
4158e1b7: e9 9d 00 00 00                   jmp    0x4158e259
4158e1bc: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e1bf: 68 71 81 17 42                   push   0x42178171
4158e1c4: e8 27 de d8 ff                   call   0x4131bff0
4158e1c9: c7 86 e8 00 00 00 09 00 00 00    mov    DWORD PTR [esi+0xe8],0x9
4158e1d3: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e1d5: 8d 46 20                         lea    eax,[esi+0x20]
4158e1d8: 50                               push   eax
4158e1d9: 6a 0c                            push   0xc
4158e1db: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e1de: 50                               push   eax
4158e1df: e8 5c 44 ff ff                   call   0x41582640
4158e1e4: 8b 0e                            mov    ecx,DWORD PTR [esi]
4158e1e6: 8b 41 4c                         mov    eax,DWORD PTR [ecx+0x4c]
4158e1e9: 89 86 88 00 00 00                mov    DWORD PTR [esi+0x88],eax
4158e1ef: f2 0f 10 41 44                   movsd  xmm0,QWORD PTR [ecx+0x44]
4158e1f4: f2 0f 11 86 80 00 00 00          movsd  QWORD PTR [esi+0x80],xmm0
4158e1fc: c7 86 e8 00 00 00 0a 00 00 00    mov    DWORD PTR [esi+0xe8],0xa
4158e206: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158e20c: 6a 00                            push   0x0
4158e20e: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e211: 51                               push   ecx
4158e212: 50                               push   eax
4158e213: 6a 65                            push   0x65
4158e215: 8d 46 38                         lea    eax,[esi+0x38]
4158e218: 50                               push   eax
4158e219: e8 52 e2 fe ff                   call   0x4157c470
4158e21e: 83 c4 14                         add    esp,0x14
4158e221: c7 86 e8 00 00 00 0b 00 00 00    mov    DWORD PTR [esi+0xe8],0xb
4158e22b: 8d 46 08                         lea    eax,[esi+0x8]
4158e22e: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e231: 50                               push   eax
4158e232: e8 99 5d fb ff                   call   0x41543fd0
4158e237: 8b 06                            mov    eax,DWORD PTR [esi]
4158e239: 83 c0 44                         add    eax,0x44
4158e23c: 8b 00                            mov    eax,DWORD PTR [eax]
4158e23e: c7 86 e8 00 00 00 0c 00 00 00    mov    DWORD PTR [esi+0xe8],0xc
4158e248: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158e24b: 8d 56 38                         lea    edx,[esi+0x38]
4158e24e: 52                               push   edx
4158e24f: 8d 56 08                         lea    edx,[esi+0x8]
4158e252: 52                               push   edx
4158e253: 50                               push   eax
4158e254: e8 37 b0 fb ff                   call   0x41549290
4158e259: 89 c3                            mov    ebx,eax
4158e25b: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e25e: e8 8d 03 d4 ff                   call   0x412ce5f0
4158e263: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e266: e8 a5 ad d7 ff                   call   0x41309010
4158e26b: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e26e: e8 7d 03 d4 ff                   call   0x412ce5f0
4158e273: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e276: e8 75 03 d4 ff                   call   0x412ce5f0
4158e27b: e9 c1 fb ff ff                   jmp    0x4158de41
4158e280: c6 86 80 00 00 00 27             mov    BYTE PTR [esi+0x80],0x27
4158e287: 8d 46 20                         lea    eax,[esi+0x20]
4158e28a: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e28d: 50                               push   eax
4158e28e: e8 3d 5d fb ff                   call   0x41543fd0
4158e293: c7 86 e8 00 00 00 01 00 00 00    mov    DWORD PTR [esi+0xe8],0x1
4158e29d: 8d 86 80 00 00 00                lea    eax,[esi+0x80]
4158e2a3: 50                               push   eax
4158e2a4: 8d 46 20                         lea    eax,[esi+0x20]
4158e2a7: 50                               push   eax
4158e2a8: 68 8f b9 17 42                   push   0x4217b98f
4158e2ad: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e2b0: 50                               push   eax
4158e2b1: e8 ea a0 ff ff                   call   0x415883a0
4158e2b6: 83 c4 10                         add    esp,0x10
4158e2b9: c7 86 e8 00 00 00 02 00 00 00    mov    DWORD PTR [esi+0xe8],0x2
4158e2c3: 6a 00                            push   0x0
4158e2c5: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e2c8: 50                               push   eax
4158e2c9: 68 96 01 00 00                   push   0x196
4158e2ce: 8d 46 38                         lea    eax,[esi+0x38]
4158e2d1: 50                               push   eax
4158e2d2: e8 f9 75 d3 ff                   call   0x412c58d0
4158e2d7: 83 c4 10                         add    esp,0x10
4158e2da: c7 86 e8 00 00 00 03 00 00 00    mov    DWORD PTR [esi+0xe8],0x3
4158e2e4: 8d 46 08                         lea    eax,[esi+0x8]
4158e2e7: 8b 4e 04                         mov    ecx,DWORD PTR [esi+0x4]
4158e2ea: 50                               push   eax
4158e2eb: e8 e0 5c fb ff                   call   0x41543fd0
4158e2f0: 8b 06                            mov    eax,DWORD PTR [esi]
4158e2f2: 8b 40 44                         mov    eax,DWORD PTR [eax+0x44]
4158e2f5: c7 86 e8 00 00 00 04 00 00 00    mov    DWORD PTR [esi+0xe8],0x4
4158e2ff: 8b 4d 08                         mov    ecx,DWORD PTR [ebp+0x8]
4158e302: 8d 56 38                         lea    edx,[esi+0x38]
4158e305: 52                               push   edx
4158e306: 8d 56 08                         lea    edx,[esi+0x8]
4158e309: 52                               push   edx
4158e30a: 50                               push   eax
4158e30b: e8 00 1b 00 00                   call   0x4158fe10
4158e310: e9 44 ff ff ff                   jmp    0x4158e259
4158e315: e8 d5 a9 a9 00                   call   0x42028cef
4158e31a: 8d 7e 38                         lea    edi,[esi+0x38]
4158e31d: 89 f9                            mov    ecx,edi
4158e31f: 8d 46 5c                         lea    eax,[esi+0x5c]
4158e322: 50                               push   eax
4158e323: e8 38 a2 fb ff                   call   0x41548560
4158e328: c7 86 e8 00 00 00 18 00 00 00    mov    DWORD PTR [esi+0xe8],0x18
4158e332: 68 6c 08 1d 42                   push   0x421d086c
4158e337: 57                               push   edi
4158e338: e8 db bd a7 00                   call   0x4200a118
4158e33d: 83 c4 08                         add    esp,0x8
4158e340: 55                               push   ebp
4158e341: 83 ec 14                         sub    esp,0x14
4158e344: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e34a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e350: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e353: e8 98 02 d4 ff                   call   0x412ce5f0
4158e358: 83 c4 14                         add    esp,0x14
4158e35b: 5d                               pop    ebp
4158e35c: c3                               ret
4158e35d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e360: 55                               push   ebp
4158e361: 83 ec 14                         sub    esp,0x14
4158e364: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e36a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e370: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e373: e8 98 ac d7 ff                   call   0x41309010
4158e378: 83 c4 14                         add    esp,0x14
4158e37b: 5d                               pop    ebp
4158e37c: c3                               ret
4158e37d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e380: 55                               push   ebp
4158e381: 83 ec 14                         sub    esp,0x14
4158e384: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e38a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e390: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e393: e8 58 02 d4 ff                   call   0x412ce5f0
4158e398: 83 c4 14                         add    esp,0x14
4158e39b: 5d                               pop    ebp
4158e39c: c3                               ret
4158e39d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e3a0: 55                               push   ebp
4158e3a1: 83 ec 14                         sub    esp,0x14
4158e3a4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e3aa: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e3b0: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e3b3: e8 38 02 d4 ff                   call   0x412ce5f0
4158e3b8: 83 c4 14                         add    esp,0x14
4158e3bb: 5d                               pop    ebp
4158e3bc: c3                               ret
4158e3bd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e3c0: 55                               push   ebp
4158e3c1: 83 ec 14                         sub    esp,0x14
4158e3c4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e3ca: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e3d0: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e3d3: e8 18 02 d4 ff                   call   0x412ce5f0
4158e3d8: 83 c4 14                         add    esp,0x14
4158e3db: 5d                               pop    ebp
4158e3dc: c3                               ret
4158e3dd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e3e0: 55                               push   ebp
4158e3e1: 83 ec 14                         sub    esp,0x14
4158e3e4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e3ea: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e3f0: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e3f3: e8 18 ac d7 ff                   call   0x41309010
4158e3f8: 83 c4 14                         add    esp,0x14
4158e3fb: 5d                               pop    ebp
4158e3fc: c3                               ret
4158e3fd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e400: 55                               push   ebp
4158e401: 83 ec 14                         sub    esp,0x14
4158e404: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e40a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e410: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e413: e8 d8 01 d4 ff                   call   0x412ce5f0
4158e418: 83 c4 14                         add    esp,0x14
4158e41b: 5d                               pop    ebp
4158e41c: c3                               ret
4158e41d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e420: 55                               push   ebp
4158e421: 83 ec 14                         sub    esp,0x14
4158e424: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e42a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e430: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e433: e8 b8 01 d4 ff                   call   0x412ce5f0
4158e438: 83 c4 14                         add    esp,0x14
4158e43b: 5d                               pop    ebp
4158e43c: c3                               ret
4158e43d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e440: 55                               push   ebp
4158e441: 83 ec 14                         sub    esp,0x14
4158e444: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e44a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e450: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e453: e8 98 01 d4 ff                   call   0x412ce5f0
4158e458: 83 c4 14                         add    esp,0x14
4158e45b: 5d                               pop    ebp
4158e45c: c3                               ret
4158e45d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e460: 55                               push   ebp
4158e461: 83 ec 14                         sub    esp,0x14
4158e464: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e46a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e470: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e473: e8 98 ab d7 ff                   call   0x41309010
4158e478: 83 c4 14                         add    esp,0x14
4158e47b: 5d                               pop    ebp
4158e47c: c3                               ret
4158e47d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e480: 55                               push   ebp
4158e481: 83 ec 14                         sub    esp,0x14
4158e484: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e48a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e490: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e493: e8 58 01 d4 ff                   call   0x412ce5f0
4158e498: 83 c4 14                         add    esp,0x14
4158e49b: 5d                               pop    ebp
4158e49c: c3                               ret
4158e49d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e4a0: 55                               push   ebp
4158e4a1: 83 ec 14                         sub    esp,0x14
4158e4a4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e4aa: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e4b0: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e4b3: e8 38 01 d4 ff                   call   0x412ce5f0
4158e4b8: 83 c4 14                         add    esp,0x14
4158e4bb: 5d                               pop    ebp
4158e4bc: c3                               ret
4158e4bd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e4c0: 55                               push   ebp
4158e4c1: 83 ec 14                         sub    esp,0x14
4158e4c4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e4ca: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e4d0: 8d 8e 80 00 00 00                lea    ecx,[esi+0x80]
4158e4d6: e8 15 01 d4 ff                   call   0x412ce5f0
4158e4db: 83 c4 14                         add    esp,0x14
4158e4de: 5d                               pop    ebp
4158e4df: c3                               ret
4158e4e0: 55                               push   ebp
4158e4e1: 83 ec 14                         sub    esp,0x14
4158e4e4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e4ea: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e4f0: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e4f3: e8 18 ab d7 ff                   call   0x41309010
4158e4f8: 83 c4 14                         add    esp,0x14
4158e4fb: 5d                               pop    ebp
4158e4fc: c3                               ret
4158e4fd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e500: 55                               push   ebp
4158e501: 83 ec 14                         sub    esp,0x14
4158e504: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e50a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e510: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e513: e8 d8 00 d4 ff                   call   0x412ce5f0
4158e518: 83 c4 14                         add    esp,0x14
4158e51b: 5d                               pop    ebp
4158e51c: c3                               ret
4158e51d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e520: 55                               push   ebp
4158e521: 83 ec 14                         sub    esp,0x14
4158e524: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e52a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e530: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e533: e8 b8 00 d4 ff                   call   0x412ce5f0
4158e538: 83 c4 14                         add    esp,0x14
4158e53b: 5d                               pop    ebp
4158e53c: c3                               ret
4158e53d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e540: 55                               push   ebp
4158e541: 83 ec 14                         sub    esp,0x14
4158e544: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e54a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e550: 8d 8e 80 00 00 00                lea    ecx,[esi+0x80]
4158e556: e8 95 00 d4 ff                   call   0x412ce5f0
4158e55b: 83 c4 14                         add    esp,0x14
4158e55e: 5d                               pop    ebp
4158e55f: c3                               ret
4158e560: 55                               push   ebp
4158e561: 83 ec 14                         sub    esp,0x14
4158e564: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e56a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e570: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e573: e8 98 aa d7 ff                   call   0x41309010
4158e578: 83 c4 14                         add    esp,0x14
4158e57b: 5d                               pop    ebp
4158e57c: c3                               ret
4158e57d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e580: 55                               push   ebp
4158e581: 83 ec 14                         sub    esp,0x14
4158e584: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e58a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e590: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e593: e8 58 00 d4 ff                   call   0x412ce5f0
4158e598: 83 c4 14                         add    esp,0x14
4158e59b: 5d                               pop    ebp
4158e59c: c3                               ret
4158e59d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e5a0: 55                               push   ebp
4158e5a1: 83 ec 14                         sub    esp,0x14
4158e5a4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e5aa: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e5b0: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e5b3: e8 38 00 d4 ff                   call   0x412ce5f0
4158e5b8: 83 c4 14                         add    esp,0x14
4158e5bb: 5d                               pop    ebp
4158e5bc: c3                               ret
4158e5bd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e5c0: 55                               push   ebp
4158e5c1: 83 ec 14                         sub    esp,0x14
4158e5c4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e5ca: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e5d0: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e5d3: e8 18 00 d4 ff                   call   0x412ce5f0
4158e5d8: 83 c4 14                         add    esp,0x14
4158e5db: 5d                               pop    ebp
4158e5dc: c3                               ret
4158e5dd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e5e0: 55                               push   ebp
4158e5e1: 83 ec 14                         sub    esp,0x14
4158e5e4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e5ea: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e5f0: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e5f3: e8 18 aa d7 ff                   call   0x41309010
4158e5f8: 83 c4 14                         add    esp,0x14
4158e5fb: 5d                               pop    ebp
4158e5fc: c3                               ret
4158e5fd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e600: 55                               push   ebp
4158e601: 83 ec 14                         sub    esp,0x14
4158e604: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e60a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e610: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e613: e8 d8 ff d3 ff                   call   0x412ce5f0
4158e618: 83 c4 14                         add    esp,0x14
4158e61b: 5d                               pop    ebp
4158e61c: c3                               ret
4158e61d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e620: 55                               push   ebp
4158e621: 83 ec 14                         sub    esp,0x14
4158e624: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e62a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e630: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e633: e8 b8 ff d3 ff                   call   0x412ce5f0
4158e638: 83 c4 14                         add    esp,0x14
4158e63b: 5d                               pop    ebp
4158e63c: c3                               ret
4158e63d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e640: 55                               push   ebp
4158e641: 83 ec 14                         sub    esp,0x14
4158e644: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e64a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e650: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e653: e8 98 ff d3 ff                   call   0x412ce5f0
4158e658: 83 c4 14                         add    esp,0x14
4158e65b: 5d                               pop    ebp
4158e65c: c3                               ret
4158e65d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e660: 55                               push   ebp
4158e661: 83 ec 14                         sub    esp,0x14
4158e664: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e66a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e670: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e673: e8 98 a9 d7 ff                   call   0x41309010
4158e678: 83 c4 14                         add    esp,0x14
4158e67b: 5d                               pop    ebp
4158e67c: c3                               ret
4158e67d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e680: 55                               push   ebp
4158e681: 83 ec 14                         sub    esp,0x14
4158e684: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e68a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e690: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e693: e8 58 ff d3 ff                   call   0x412ce5f0
4158e698: 83 c4 14                         add    esp,0x14
4158e69b: 5d                               pop    ebp
4158e69c: c3                               ret
4158e69d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e6a0: 55                               push   ebp
4158e6a1: 83 ec 14                         sub    esp,0x14
4158e6a4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e6aa: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e6b0: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e6b3: e8 38 ff d3 ff                   call   0x412ce5f0
4158e6b8: 83 c4 14                         add    esp,0x14
4158e6bb: 5d                               pop    ebp
4158e6bc: c3                               ret
4158e6bd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e6c0: 55                               push   ebp
4158e6c1: 83 ec 14                         sub    esp,0x14
4158e6c4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e6ca: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e6d0: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e6d3: e8 18 ff d3 ff                   call   0x412ce5f0
4158e6d8: 83 c4 14                         add    esp,0x14
4158e6db: 5d                               pop    ebp
4158e6dc: c3                               ret
4158e6dd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e6e0: 55                               push   ebp
4158e6e1: 83 ec 14                         sub    esp,0x14
4158e6e4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e6ea: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e6f0: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e6f3: e8 18 a9 d7 ff                   call   0x41309010
4158e6f8: 83 c4 14                         add    esp,0x14
4158e6fb: 5d                               pop    ebp
4158e6fc: c3                               ret
4158e6fd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e700: 55                               push   ebp
4158e701: 83 ec 14                         sub    esp,0x14
4158e704: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e70a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e710: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e713: e8 d8 fe d3 ff                   call   0x412ce5f0
4158e718: 83 c4 14                         add    esp,0x14
4158e71b: 5d                               pop    ebp
4158e71c: c3                               ret
4158e71d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e720: 55                               push   ebp
4158e721: 83 ec 14                         sub    esp,0x14
4158e724: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e72a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e730: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e733: e8 b8 fe d3 ff                   call   0x412ce5f0
4158e738: 83 c4 14                         add    esp,0x14
4158e73b: 5d                               pop    ebp
4158e73c: c3                               ret
4158e73d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e740: 55                               push   ebp
4158e741: 83 ec 14                         sub    esp,0x14
4158e744: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e74a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e750: 8d 4e 08                         lea    ecx,[esi+0x8]
4158e753: e8 98 fe d3 ff                   call   0x412ce5f0
4158e758: 83 c4 14                         add    esp,0x14
4158e75b: 5d                               pop    ebp
4158e75c: c3                               ret
4158e75d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e760: 55                               push   ebp
4158e761: 83 ec 14                         sub    esp,0x14
4158e764: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e76a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e770: 8d 4e 38                         lea    ecx,[esi+0x38]
4158e773: e8 98 a8 d7 ff                   call   0x41309010
4158e778: 83 c4 14                         add    esp,0x14
4158e77b: 5d                               pop    ebp
4158e77c: c3                               ret
4158e77d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e780: 55                               push   ebp
4158e781: 83 ec 14                         sub    esp,0x14
4158e784: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e78a: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e790: 8d 4e 5c                         lea    ecx,[esi+0x5c]
4158e793: e8 58 fe d3 ff                   call   0x412ce5f0
4158e798: 83 c4 14                         add    esp,0x14
4158e79b: 5d                               pop    ebp
4158e79c: c3                               ret
4158e79d: 0f 1f 00                         nop    DWORD PTR [eax]
4158e7a0: 55                               push   ebp
4158e7a1: 83 ec 14                         sub    esp,0x14
4158e7a4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e7aa: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e7b0: 8d 4e 20                         lea    ecx,[esi+0x20]
4158e7b3: e8 38 fe d3 ff                   call   0x412ce5f0
4158e7b8: 83 c4 14                         add    esp,0x14
4158e7bb: 5d                               pop    ebp
4158e7bc: c3                               ret
4158e7bd: 0f 1f 00                         nop    DWORD PTR [eax]
4158e7c0: 55                               push   ebp
4158e7c1: 83 ec 14                         sub    esp,0x14
4158e7c4: 8d b5 14 ff ff ff                lea    esi,[ebp-0xec]
4158e7ca: 8b ae d8 00 00 00                mov    ebp,DWORD PTR [esi+0xd8]
4158e7d0: 8d 8e a0 00 00 00                lea    ecx,[esi+0xa0]
4158e7d6: e8 e5 3d d1 ff                   call   0x412a25c0
4158e7db: 83 c4 14                         add    esp,0x14
4158e7de: 5d                               pop    ebp
4158e7df: c3                               ret
```

| Токен | Адрес в таблице 0x4158e7e4 |
|---|---|
| 1 | 0x4158db92 |
| 2 | 0x4158db76 |
| 3 | 0x4158dbcb |
| 4 | 0x4158dbae |
| 5 | 0x4158db51 |
| 6 | 0x4158dae3 |
| 7 | 0x4158db05 |
| 8 | 0x4158d833 |
| 9 | 0x4158d870 |
| 10 | 0x4158dcaf |
| 11 | 0x4158dcaf |
| 12 | 0x4158dcaf |
| 13 | 0x4158dcaf |
| 14 | 0x4158dbea |
