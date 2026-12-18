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
