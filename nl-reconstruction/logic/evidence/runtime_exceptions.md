# runtime_exceptions

Листинг без изменений из Ghidra или Radare2. Номера строк относятся к исходному отчёту.

## throwArrayLength · 0x412a24c0

Ghidra L9880–9894

```cpp
void FUN_412a24c0(void)

{
  undefined **local_10;
  char *local_c;
  undefined4 local_8;
  uint local_4;
  
  local_4 = DAT_42262700 ^ (uint)&local_10;
  local_8 = 0;
  local_c = s_bad_array_new_length_42178d1f;
  local_10 = &PTR_LAB_4205a0c0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_421baf9c);
}
```

## throwBadCast · 0x413be780

Ghidra L8531–8545

```cpp
void FUN_413be780(void)

{
  undefined **local_10;
  char *local_c;
  undefined4 local_8;
  uint local_4;
  
  local_4 = DAT_42262700 ^ (uint)&local_10;
  local_8 = 0;
  local_c = s_bad_cast_421777b4;
  local_10 = &PTR_LAB_420668d0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_421c548c);
}
```

## throwEmptyObject · 0x414965b0

Ghidra L21663–21677

```cpp
void FUN_414965b0(void)

{
  undefined **local_10;
  undefined4 local_c;
  undefined4 local_8;
  uint local_4;
  
  local_4 = DAT_42262700 ^ (uint)&local_10;
  local_8 = 0;
  local_c = 0;
  local_10 = &PTR_LAB_4206c120;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_421cb4fc);
}
```

## copyGlobalOrRethrow · 0x41b65350

Ghidra L19381–19395

```cpp
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * __thiscall FUN_41b65350(undefined4 *param_1,char param_2)

{
  undefined4 uVar1;
  
  if (param_2 == '\0') {
    uVar1 = (*DAT_421b8d0c)(_DAT_420eee70,uRam420eee74,uRam420eee78,uRam420eee7c);
    *param_1 = uVar1;
    return param_1;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}
```

## throwEmptyCallback · 0x41bd6bc0

Ghidra L15170–15184

```cpp
void FUN_41bd6bc0(void)

{
  undefined **local_10;
  undefined4 local_c;
  undefined4 local_8;
  uint local_4;
  
  local_4 = DAT_42262700 ^ (uint)&local_10;
  local_8 = 0;
  local_c = 0;
  local_10 = &PTR_LAB_420f9018;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_42226978);
}
```

## throwIndexedSystemError · 0x41da8afc

Ghidra L8513–8525

```cpp
void FUN_41da8afc(int param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined1 local_18 [20];
  
  puVar2 = (&PTR_s_device_or_resource_busy_420f2ec8)[param_1];
  uVar1 = FUN_41da8b31(puVar2);
  FUN_41da8b37(*(undefined4 *)(&DAT_420f2ee4 + param_1 * 4),uVar1,puVar2);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_18,&DAT_42203d7c);
}
```

## throwAllocationFailure · 0x41da8cb0

Ghidra L22514–22522

```cpp
void FUN_41da8cb0(void)

{
  undefined1 local_10 [12];
  
  FUN_41da8c98();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231ea8);
}
```

## throwFirstMessageError · 0x41da8ccd

Ghidra L8438–8446

```cpp
void FUN_41da8ccd(undefined4 param_1)

{
  undefined1 local_10 [12];
  
  FUN_41da8dc9(param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231ec4);
}
```

## throwSecondMessageError · 0x41da8ced

Ghidra L8424–8432

```cpp
void FUN_41da8ced(undefined4 param_1)

{
  undefined1 local_10 [12];
  
  FUN_41da8e03(param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231f00);
}
```

## throwThirdMessageError · 0x41da8d0d

Ghidra L9795–9803

```cpp
void FUN_41da8d0d(undefined4 param_1)

{
  undefined1 local_10 [12];
  
  FUN_41da8e3d(param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231f3c);
}
```

## throwCustomMessageError · 0x41da8d2d

Ghidra L16363–16371

```cpp
void FUN_41da8d2d(undefined4 param_1)

{
  undefined1 local_10 [12];
  
  FUN_41b5f930(param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42220a30);
}
```

## throwMissingCallable · 0x41da8dac

Ghidra L16873–16881

```cpp
void FUN_41da8dac(void)

{
  undefined1 local_10 [12];
  
  FUN_41da8d4d();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_42231f78);
}
```

## throwRegexError · 0x41da8e77

Ghidra L17334–17342

```cpp
void FUN_41da8e77(undefined4 param_1)

{
  undefined1 local_14 [16];
  
  __0regex_error_std__QAE_W4error_type_regex_constants_1__Z(param_1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_14,&DAT_42231fb0);
}
```

## copyAndRaiseException · 0x41da9213

Ghidra L17779–17840

```cpp
/* WARNING: Function: __alloca_probe_16 replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Unable to track spacebase fully for stack */

void FUN_41da9213(undefined4 *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  int *piStack_74;
  int iStack_70;
  int local_58 [4];
  int *local_48;
  int local_44;
  undefined1 *local_40;
  int local_3c;
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  if ((int *)*param_1 == (int *)0x0) {
    iStack_70 = 0x41da9236;
    __0bad_exception_std__QAE_XZ();
    iStack_70 = (int)&DAT_42231fec;
    piStack_74 = (int *)&stack0xffffff9c;
                    /* WARNING: Subroutine does not return */
    uStack_78 = 0x41da9244;
    __CxxThrowException_8();
  }
  piVar2 = (int *)*param_1;
  piVar3 = local_58;
  for (iVar1 = 0x14; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar3 = *piVar2;
    piVar2 = piVar2 + 1;
    piVar3 = piVar3 + 1;
  }
  if (((local_58[0] == -0x1f928c9d) && (local_48 == (int *)0x3)) &&
     ((local_44 == 0x19930520 ||
      (((local_44 == 0x19930521 || (local_44 == 0x19930522)) || (local_44 == 0x1994000)))))) {
    if (((local_40 == (undefined1 *)0x0) || (local_3c == 0)) ||
       ((piVar2 = *(int **)(local_3c + 0xc), piVar2 == (int *)0x0 || (*piVar2 < 1)))) {
                    /* WARNING: Subroutine does not return */
      iStack_70 = 0x41da92dc;
      FUN_4202f699();
    }
    iStack_70 = 0x41da92a0;
    iVar1 = -*(int *)(piVar2[1] + 0x14);
    *(int *)((int)&iStack_70 + iVar1) = piVar2[1];
    *(undefined1 **)((int)&piStack_74 + iVar1) = local_40;
    *(int *)((int)&uStack_78 + iVar1) = (int)local_58 + iVar1 + -0x14;
    *(undefined4 *)((int)&uStack_7c + iVar1) = 0x41da92ac;
    __CopyExceptionObject__A0x026ba49f__YAXPAXPBXQBU_s_CatchableType___Z();
    local_40 = (undefined1 *)((int)local_58 + iVar1 + -0x14);
  }
  iStack_70 = (int)&local_44;
  piStack_74 = local_48;
  uStack_78 = local_58[1];
  (*DAT_421b8f14)();
  return;
}
```

## routeRuntimeDiagnostic · 0x41dcd210

Ghidra L24015–24062

```cpp
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_41dcd210(int *param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  int *unaff_FS_OFFSET;
  undefined **local_4c;
  code *local_48;
  undefined1 local_44;
  undefined1 local_40 [44];
  uint local_14;
  int local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_42052b6d;
  local_10 = *unaff_FS_OFFSET;
  local_14 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&local_10;
  if (*param_1 != 3) {
    if (DAT_425189d0 != 2) {
      local_4c = &PTR_LAB_420a6060;
      local_48 = FUN_41dcd6b0;
      local_44 = 0;
      local_8 = 0;
      FUN_41de9820(&DAT_425189d0,&local_4c,local_14);
      local_4c = &PTR_LAB_420a5c34;
    }
    puVar2 = DAT_425189e4;
    local_8 = 0xffffffff;
    (*DAT_421b8d4c)(*DAT_425189e4);
    bVar1 = 0 < DAT_425189e0;
    (*DAT_421b8ec4)(*puVar2);
    if (bVar1) goto LAB_41dcd2be;
  }
  (*(code *)PTR_FUN_42262904)(*param_1,param_1[1],param_1[2],param_1 + 3);
LAB_41dcd2be:
  if (*param_1 != 3) {
    *unaff_FS_OFFSET = local_10;
    return;
  }
  FUN_41dcd470(param_1[1],param_1[2],param_1 + 3);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_40,&DAT_42232544);
}
```

## throwArrayLengthFromHelper · 0x41e024ec

Ghidra L21028–21036

```cpp
void FUN_41e024ec(void)

{
  undefined1 local_10 [12];
  
  FUN_41da8937();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_10,&DAT_421baf9c);
}
```

## throwLibraryError · 0x41e52010

Ghidra L22233–22243

```cpp
void FUN_41e52010(void)

{
  undefined1 local_30 [40];
  uint local_8;
  
  local_8 = DAT_42262700 ^ (uint)&stack0xfffffffc;
  FUN_41e50fc0();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_30,&DAT_4223664c);
}
```

## throwComError · 0x41f70f90

Ghidra L15577–15585

```cpp
void FUN_41f70f90(undefined4 param_1,undefined4 param_2)

{
  undefined1 local_14 [16];
  
  __0_com_error__QAE_JPAUIErrorInfo___N_Z(param_1,param_2,0);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_14,&DAT_42237814);
}
```

## raiseCppExceptionTail · 0x4200a118

r2 / SDK / traces

```cpp
┌ 108: error_handler (int32_t arg_8h, int32_t arg_ch);
│ `- args(sp[0x4..0x8]) vars(4:sp[0x8..0x14])
│           0x4200a118      55             push ebp
│           0x4200a119      8bec           mov ebp, esp
│           0x4200a11b      83ec14         sub esp, 0x14
│           0x4200a11e      8b4508         mov eax, dword [arg_8h]
│           0x4200a121      53             push ebx
│           0x4200a122      57             push edi
│           0x4200a123      8b7d0c         mov edi, dword [arg_ch]
│           0x4200a126      bb20059319     mov ebx, 0x19930520
│           0x4200a12b      8945f0         mov dword [var_10h], eax
│           0x4200a12e      85ff           test edi, edi
│       ┌─< 0x4200a130      742d           je 0x4200a15f
│       │   0x4200a132      f60710         test byte [edi], 0x10
│      ┌──< 0x4200a135      741e           je 0x4200a155
│      ││   0x4200a137      8b08           mov ecx, dword [eax]
│      ││   0x4200a139      83e904         sub ecx, 4
│      ││   0x4200a13c      56             push esi
│      ││   0x4200a13d      51             push ecx
│      ││   0x4200a13e      8b01           mov eax, dword [ecx]
│      ││   0x4200a140      8b7020         mov esi, dword [eax + 0x20]
│      ││   0x4200a143      8bce           mov ecx, esi
│      ││   0x4200a145      8b7818         mov edi, dword [eax + 0x18]
│      ││   0x4200a148      ff1500905242   call dword [0x42529000]
│      ││   0x4200a14e      ffd6           call esi
│      ││   0x4200a150      5e             pop esi
│      ││   0x4200a151      85ff           test edi, edi
│     ┌───< 0x4200a153      740a           je 0x4200a15f
│     │└──> 0x4200a155      f60708         test byte [edi], 8
│     │┌──< 0x4200a158      7405           je 0x4200a15f
│     │││   0x4200a15a      bb00409901     mov ebx, 0x1994000
│     └└└─> 0x4200a15f      8b45f0         mov eax, dword [var_10h]
│           0x4200a162      8945f8         mov dword [var_8h], eax
│           0x4200a165      8d45f4         lea eax, [var_ch]
│           0x4200a168      50             push eax
│           0x4200a169      6a03           push 3                      ; 3
│           0x4200a16b      6a01           push 1                      ; 1
│           0x4200a16d      6863736de0     push 0xe06d7363
│           0x4200a172      895df4         mov dword [var_ch], ebx
│           0x4200a175      897dfc         mov dword [var_4h], edi
│           0x4200a178      ff15148f1b42   call dword [0x421b8f14]
│           0x4200a17e      5f             pop edi
│           0x4200a17f      5b             pop ebx
│           0x4200a180      c9             leave
└           0x4200a181      c20800         ret 8
```

## adjustDynamicCast · 0x4200a6db

Ghidra L9159–9205

```cpp
/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

int FUN_4200a6db(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 *unaff_FS_OFFSET;
  undefined1 local_28 [20];
  undefined4 local_14;
  undefined4 uStack_c;
  undefined4 local_8;
  
  uStack_c = 0x4200a6e7;
  if (param_1 != (int *)0x0) {
    local_8 = 0;
    iVar2 = *(int *)(*param_1 + -4);
    iVar3 = (int)param_1 +
            (-(-(uint)(*(int *)(iVar2 + 8) != 0) & *(uint *)((int)param_1 - *(int *)(iVar2 + 8))) -
            *(int *)(iVar2 + 4));
    uVar1 = *(uint *)(*(int *)(iVar2 + 0x10) + 4);
    if ((uVar1 & 1) == 0) {
      iVar2 = FUN_4200a92b(iVar2,param_3);
    }
    else if ((uVar1 & 2) == 0) {
      iVar2 = FUN_4200aa14();
    }
    else {
      iVar2 = FUN_4200aafd(iVar3,iVar2,param_3,(int)param_1 + (-iVar3 - param_2),param_4);
    }
    if (iVar2 != 0) {
      iVar2 = _PMDtoOffset__YAHPAXABUPMD___Z(iVar3,iVar2 + 8);
      iVar2 = iVar2 + iVar3;
      goto LAB_4200a6f0;
    }
    if (param_5 != 0) {
      FUN_4200a85b(local_28,s_Bad_dynamic_cast__421a6284);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_28,&DAT_421c548c);
    }
  }
  iVar2 = 0;
LAB_4200a6f0:
  *unaff_FS_OFFSET = local_14;
  return iVar2;
}
```

## recordThreadException · 0x42035c07

Ghidra L9809–9826

```cpp
/* WARNING: Function: __EH_prolog3_catch replaced with injection: EH_prolog3 */

void FUN_42035c07(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = ___vcrt_getptd();
  if (*(int *)(iVar1 + 0x1c) == 0) {
    FUN_4204c87e();
    iVar1 = ___vcrt_getptd();
    *(undefined4 *)(iVar1 + 0x1c) = param_1;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(0,0);
  }
                    /* WARNING: Subroutine does not return */
  FUN_4202f699();
}
```

## dispatchExceptionState · 0x42035fb6

Ghidra L11395–11583

```cpp
void FUN_42035fb6(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,uint *param_5,
                 undefined4 param_6,int param_7,int param_8)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int local_68 [4];
  undefined4 *local_58;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  int *local_44;
  int *local_40 [2];
  int *local_38;
  uint *local_34;
  undefined4 local_30;
  int *local_2c;
  int local_28;
  int *local_24;
  int local_20;
  uint local_1c;
  undefined4 *local_18;
  int local_14;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_1c = local_1c & 0xffffff00;
  local_c = _GetCurrentState___FrameHandler3__SAHPAUEHRegistrationNode__PAXPBU_s_FuncInfo___Z
                      (param_2,param_4,param_5);
  if ((local_c < -1) || ((int)param_5[1] <= local_c)) goto LAB_42036355;
  if (((*param_1 == -0x1f928c9d) && (param_1[4] == 3)) &&
     ((((param_1[5] == 0x19930520 || (param_1[5] == 0x19930521)) || (param_1[5] == 0x19930522)) &&
      (param_1[7] == 0)))) {
    iVar2 = ___vcrt_getptd();
    if (*(int *)(iVar2 + 0x10) == 0) {
      return;
    }
    iVar2 = ___vcrt_getptd();
    param_1 = *(int **)(iVar2 + 0x10);
    iVar2 = ___vcrt_getptd();
    local_1c = CONCAT31(local_1c._1_3_,1);
    local_8 = *(undefined4 *)(iVar2 + 0x14);
    if ((param_1 == (int *)0x0) ||
       ((((*param_1 == -0x1f928c9d && (param_1[4] == 3)) &&
         ((param_1[5] == 0x19930520 || ((param_1[5] == 0x19930521 || (param_1[5] == 0x19930522))))))
        && (param_1[7] == 0)))) goto LAB_42036355;
    iVar2 = ___vcrt_getptd();
    if (*(int *)(iVar2 + 0x1c) != 0) {
      iVar2 = ___vcrt_getptd();
      local_10 = *(int **)(iVar2 + 0x1c);
      iVar2 = ___vcrt_getptd();
      *(undefined4 *)(iVar2 + 0x1c) = 0;
      cVar1 = FUN_42035b6d(param_1,local_10);
      piVar4 = local_10;
      if (cVar1 == '\0') {
        if (0 < *local_10) {
          do {
            cVar1 = __8type_info__QBE_NABV0__Z(&PTR_PTR_424ae928);
            if (cVar1 != '\0') {
              ___DestructExceptionObject(param_1,1);
              __0bad_exception_std__QAE_XZ();
                    /* WARNING: Subroutine does not return */
              __CxxThrowException_8(local_40,&DAT_42231fec);
            }
            local_14 = local_14 + 1;
          } while (local_14 < *piVar4);
        }
        goto LAB_420362f4;
      }
    }
  }
  else {
    local_8 = param_3;
  }
  local_34 = param_5;
  local_30 = 0;
  if (((*param_1 == -0x1f928c9d) && (param_1[4] == 3)) &&
     ((param_1[5] == 0x19930520 || ((param_1[5] == 0x19930521 || (param_1[5] == 0x19930522)))))) {
    if (param_5[3] != 0) {
      FUN_4200a32c(&local_44,&local_34,local_c,param_4,param_5,param_7);
      local_2c = local_44;
      local_10 = local_40[0];
      if (local_40[0] < local_38) {
        local_20 = (int)local_40[0] * 0x14;
        piVar4 = local_40[0];
        do {
          iVar6 = local_c;
          piVar5 = (int *)(*(int *)(*local_2c + 0x10) + local_20);
          piVar7 = local_68;
          local_10 = piVar4;
          for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
            *piVar7 = *piVar5;
            piVar5 = piVar5 + 1;
            piVar7 = piVar7 + 1;
          }
          if (((local_68[0] <= iVar6) && (iVar6 <= local_68[1])) && (local_14 = 0, local_68[3] != 0)
             ) {
            iVar2 = param_1[7];
            local_28 = **(int **)(iVar2 + 0xc);
            local_24 = *(int **)(iVar2 + 0xc) + 1;
            local_18 = local_58;
            do {
              local_54 = *local_18;
              uStack_50 = local_18[1];
              uStack_4c = local_18[2];
              uStack_48 = local_18[3];
              piVar5 = local_24;
              piVar4 = local_10;
              for (iVar6 = local_28; local_10 = piVar4, 0 < iVar6; iVar6 = iVar6 + -1) {
                iVar2 = FID_conflict____TypeMatch(&local_54,*piVar5,iVar2);
                if (iVar2 != 0) {
                  ___CatchIt_V__FrameHandler3____YAXPAUEHExceptionRecord__PAUEHRegistrationNode__PAU_CONTEXT__PAXPBU_s_FuncInfo__PBU_s_HandlerType__PBU_s_CatchableType__PBU_s_TryBlockMapEntry__H1EE_Z
                            (param_1,param_2,local_8,param_4,param_5,&local_54,*piVar5,local_68,
                             param_7,param_8,local_1c,param_6);
                  piVar4 = local_10;
                  goto LAB_4203623f;
                }
                iVar2 = param_1[7];
                piVar5 = piVar5 + 1;
                piVar4 = local_10;
              }
              local_14 = local_14 + 1;
              local_18 = local_18 + 4;
            } while (local_14 != local_68[3]);
          }
LAB_4203623f:
          piVar4 = (int *)((int)piVar4 + 1);
          local_20 = local_20 + 0x14;
          local_10 = piVar4;
        } while (piVar4 < local_38);
      }
    }
    if ((char)param_6 != '\0') {
      ___DestructExceptionObject(param_1,1);
    }
    if (0x19930520 < (*param_5 & 0x1fffffff)) {
      if (param_5[7] == 0) {
        if (((param_5[8] >> 2 & 1) != 0) && (param_7 == 0)) {
LAB_42036298:
          iVar2 = ___vcrt_getptd();
          *(int **)(iVar2 + 0x10) = param_1;
          iVar2 = ___vcrt_getptd();
          *(undefined4 *)(iVar2 + 0x14) = local_8;
LAB_420362f4:
                    /* WARNING: Subroutine does not return */
          FUN_4203434a();
        }
      }
      else {
        if ((param_5[8] >> 2 & 1) != 0) goto LAB_42036298;
        cVar1 = FUN_42035b6d(param_1,param_5[7]);
        if (cVar1 == '\0') {
          iVar2 = ___vcrt_getptd();
          *(int **)(iVar2 + 0x10) = param_1;
          iVar2 = ___vcrt_getptd();
          *(undefined4 *)(iVar2 + 0x14) = local_8;
          if (param_8 == 0) {
            param_8 = param_2;
          }
          __UnwindNestedFrames__YGXPAUEHRegistrationNode__PAUEHExceptionRecord___Z(param_8,param_1);
          _FrameUnwindToEmptyState___FrameHandler3__SAXPAUEHRegistrationNode__PAXPBU_s_FuncInfo___Z
                    (param_2,param_4,param_5);
          uVar3 = FUN_41e41580(param_5);
          FUN_42035c07(uVar3);
          goto LAB_42036355;
        }
      }
    }
  }
  else if (param_5[3] != 0) {
    if ((char)param_6 != '\0') goto LAB_42036355;
    FUN_420363db(param_1,param_2,local_8,param_4,param_5,local_c,param_7,param_8);
  }
  iVar2 = ___vcrt_getptd();
  if (*(int *)(iVar2 + 0x1c) == 0) {
    return;
  }
LAB_42036355:
                    /* WARNING: Subroutine does not return */
  FUN_4202f699();
}
```
