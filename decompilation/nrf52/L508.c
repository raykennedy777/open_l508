/* Ghidra pseudocode for Magene L508 v0.116. Inferred types. Not buildable source. */

/* 00026200  runtime_start */

void runtime_start(void)

{
  runtime_memory_init();
  (*DAT_0002620c)();
  return;
}



/* 00026208  main */

void main(void)

{
  (*DAT_0002620c)();
  return;
}



/* 00026214  FUN_00026214 */

undefined4 FUN_00026214(undefined4 *param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined4 uVar2;
  
  do {
    ExclusiveAccess(param_1);
    uVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = param_2;
  *param_3 = param_2;
  return uVar2;
}



/* 0002622c  FUN_0002622c */

void FUN_0002622c(uint *param_1,uint param_2,uint *param_3)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess(param_1);
    uVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = uVar2 | param_2;
  *param_3 = uVar2 | param_2;
  return;
}



/* 00026246  FUN_00026246 */

void FUN_00026246(uint *param_1,uint param_2,uint *param_3)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess(param_1);
    uVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = uVar2 & param_2;
  *param_3 = uVar2 & param_2;
  return;
}



/* 00026260  FUN_00026260 */

void FUN_00026260(uint *param_1,uint param_2,uint *param_3)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess(param_1);
    uVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = uVar2 ^ param_2;
  *param_3 = uVar2 ^ param_2;
  return;
}



/* 0002627a  FUN_0002627a */

void FUN_0002627a(int *param_1,int param_2,int *param_3)

{
  bool bVar1;
  int iVar2;
  
  do {
    ExclusiveAccess(param_1);
    iVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = iVar2 + param_2;
  *param_3 = iVar2 + param_2;
  return;
}



/* 00026294  FUN_00026294 */

void FUN_00026294(int *param_1,int param_2,int *param_3)

{
  bool bVar1;
  int iVar2;
  
  do {
    ExclusiveAccess(param_1);
    iVar2 = *param_1;
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = iVar2 - param_2;
  *param_3 = iVar2 - param_2;
  return;
}



/* 000262ae  FUN_000262ae */

undefined4 FUN_000262ae(int *param_1,int *param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  
  do {
    uVar2 = 0;
    ExclusiveAccess(param_1);
    iVar3 = *param_1;
    bVar4 = iVar3 == *param_2;
    if (bVar4) {
      bVar1 = (bool)hasExclusiveAccess(param_1);
      param_4 = 1;
      if (bVar1) {
        param_4 = 0;
        *param_1 = param_3;
      }
    }
    if (bVar4) {
      uVar2 = 1;
    }
    else {
      bVar1 = (bool)hasExclusiveAccess(param_1);
      param_4 = 1;
      if (bVar1) {
        param_4 = 0;
        *param_1 = iVar3;
      }
    }
    if (!bVar4) {
      *param_2 = iVar3;
    }
  } while (param_4 != 0);
  return uVar2;
}



/* 000262d8  FUN_000262d8 */

void FUN_000262d8(uint *param_1,uint param_2,uint *param_3)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess(param_1);
    uVar2 = *param_1;
    if (param_2 <= uVar2) {
      uVar2 = uVar2 - param_2;
    }
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = uVar2;
  *param_3 = uVar2;
  return;
}



/* 000262f8  FUN_000262f8 */

undefined4 FUN_000262f8(int param_1,uint *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  while( true ) {
    ExclusiveAccess((uint *)(param_1 + 4));
    uVar3 = *(uint *)(param_1 + 4);
    uVar4 = (uVar3 & 0xffff) + (uint)*(ushort *)(param_1 + 0xe);
    if (*(ushort *)(param_1 + 0xc) <= uVar4) {
      uVar4 = uVar4 - *(ushort *)(param_1 + 0xc);
    }
    if (uVar4 == *(ushort *)(param_1 + 8)) break;
    bVar1 = (bool)hasExclusiveAccess((uint *)(param_1 + 4));
    if (bVar1) {
      *(uint *)(param_1 + 4) = uVar4 & 0xffff | uVar3 & 0xffff0000;
      uVar2 = 1;
LAB_0002632a:
      *param_2 = uVar3;
      return uVar2;
    }
  }
  ClearExclusiveLocal();
  uVar2 = 0;
  goto LAB_0002632a;
}



/* 00026330  FUN_00026330 */

void FUN_00026330(int param_1)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess((uint *)(param_1 + 4));
    uVar2 = *(uint *)(param_1 + 4);
    bVar1 = (bool)hasExclusiveAccess((uint *)(param_1 + 4));
  } while (!bVar1);
  *(uint *)(param_1 + 4) = uVar2 & 0xffff | uVar2 << 0x10;
  return;
}



/* 00026342  FUN_00026342 */

undefined4 FUN_00026342(int param_1,uint *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  do {
    ExclusiveAccess((uint *)(param_1 + 8));
    uVar3 = *(uint *)(param_1 + 8);
    if (uVar3 >> 0x10 == (uint)*(ushort *)(param_1 + 6)) {
      ClearExclusiveLocal();
      uVar2 = 0;
      goto LAB_00026376;
    }
    uVar4 = (uVar3 >> 0x10) + (uint)*(ushort *)(param_1 + 0xe);
    if (*(ushort *)(param_1 + 0xc) <= uVar4) {
      uVar4 = uVar4 - *(ushort *)(param_1 + 0xc);
    }
    bVar1 = (bool)hasExclusiveAccess((uint *)(param_1 + 8));
  } while (!bVar1);
  *(uint *)(param_1 + 8) = uVar3 & 0xffff | uVar4 << 0x10;
  uVar2 = 1;
LAB_00026376:
  *param_2 = uVar3;
  return uVar2;
}



/* 0002637c  FUN_0002637c */

void FUN_0002637c(int param_1)

{
  bool bVar1;
  uint uVar2;
  
  do {
    ExclusiveAccess((uint *)(param_1 + 8));
    uVar2 = *(uint *)(param_1 + 8);
    bVar1 = (bool)hasExclusiveAccess((uint *)(param_1 + 8));
  } while (!bVar1);
  *(uint *)(param_1 + 8) = uVar2 & 0xffff0000 | (int)uVar2 >> 0x10 & 0xffffU;
  return;
}



/* 0002638e  FUN_0002638e */

undefined4 FUN_0002638e(int param_1)

{
  ushort uVar1;
  bool bVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  do {
    ExclusiveAccess((uint *)(param_1 + 8));
    uVar4 = *(uint *)(param_1 + 8);
    uVar1 = *(ushort *)(param_1 + 6);
    uVar3 = 0;
    if (uVar4 == (uVar4 >> 0x10 | uVar4 << 0x10)) {
      uVar4 = CONCAT22(uVar1,uVar1);
      uVar5 = *(uint *)(param_1 + 4);
      if (uVar5 == (uVar5 >> 0x10 | uVar5 << 0x10)) {
        uVar3 = 1;
      }
    }
    else {
      uVar4 = uVar4 & 0xffff | (uint)uVar1 << 0x10;
    }
    bVar2 = (bool)hasExclusiveAccess((uint *)(param_1 + 8));
  } while (!bVar2);
  *(uint *)(param_1 + 8) = uVar4;
  return uVar3;
}



/* 000263c0  Reset_Handler */

void Reset_Handler(void)

{
  (*DAT_000263dc)();
                    /* WARNING: Could not recover jumptable at 0x000263c6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_000263e0)();
  return;
}



/* 000263e4  FUN_000263e4 */

longlong FUN_000263e4(uint param_1,int param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  undefined8 uVar6;
  longlong lVar7;
  
  lVar1 = 0;
  iVar3 = 0x40;
  while (iVar4 = iVar3 + -1, 0 < iVar3) {
    uVar6 = FUN_000268d8(param_1,param_2,iVar4);
    uVar2 = (uint)((ulonglong)uVar6 >> 0x20);
    iVar3 = iVar4;
    if (param_4 < uVar2 || uVar2 - param_4 < (uint)(param_3 <= (uint)uVar6)) {
      uVar6 = FUN_00026446(param_3,param_4,iVar4);
      bVar5 = param_1 < (uint)uVar6;
      param_1 = param_1 - (uint)uVar6;
      param_2 = (param_2 - (int)((ulonglong)uVar6 >> 0x20)) - (uint)bVar5;
      lVar7 = FUN_00026446(1,0,iVar4);
      lVar1 = lVar7 + lVar1;
    }
  }
  return lVar1;
}



/* 00026446  FUN_00026446 */

longlong FUN_00026446(uint param_1,int param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 << (param_3 & 0xff) | param_1 >> (0x20 - param_3 & 0xff),
                    param_1 << (param_3 & 0xff));
  }
  return (ulonglong)(param_1 << (param_3 - 0x20 & 0xff)) << 0x20;
}



/* 00026464  block_copy */

void block_copy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 uVar1;
  bool bVar2;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    for (; 3 < param_3; param_3 = param_3 - 4) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  while (bVar2 = param_3 != 0, param_3 = param_3 - 1, bVar2) {
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_2 = (undefined4 *)((int)param_2 + 1);
  }
  return;
}



/* 00026488  FUN_00026488 */

void FUN_00026488(undefined1 *param_1,int param_2,undefined1 param_3)

{
  bool bVar1;
  
  while (bVar1 = param_2 != 0, param_2 = param_2 + -1, bVar1) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  return;
}



/* 00026496  clear_bytes */

void clear_bytes(undefined4 param_1,undefined4 param_2)

{
  FUN_00026488(param_1,param_2,0);
  return;
}



/* 0002649a  FUN_0002649a */

undefined4 FUN_0002649a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_00026488(param_1,param_3,param_2);
  return param_1;
}



/* 000264ac  FUN_000264ac */

int FUN_000264ac(char *param_1)

{
  char cVar1;
  char *pcVar3;
  char *pcVar2;
  
  pcVar3 = param_1;
  do {
    pcVar2 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar2;
  } while (cVar1 != '\0');
  return (int)pcVar2 - (int)(param_1 + 1);
}



/* 000264ba  FUN_000264ba */

uint FUN_000264ba(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  ulonglong uVar11;
  longlong lVar12;
  
  iVar1 = (int)(param_2 ^ param_4) >> 0x1f;
  iVar2 = -iVar1;
  uVar7 = param_3;
  uVar9 = param_4;
  if ((param_2 & 0x7fffffff) <= (param_4 & 0x7fffffff) &&
      (uint)(param_3 <= param_1) <= (param_2 & 0x7fffffff) - (param_4 & 0x7fffffff)) {
    uVar7 = param_1;
    uVar9 = param_2;
    param_2 = param_4;
    param_1 = param_3;
  }
  if ((uVar9 & 0x7fffffff) == 0 && uVar7 == 0) {
    return param_1;
  }
  uVar8 = param_2 >> 0x14;
  uVar3 = uVar8 & 0x7ff;
  iVar4 = uVar3 - ((uVar9 & 0x7fffffff) >> 0x14);
  if (iVar4 < 0x40) {
    uVar9 = uVar9 & 0xfffff | 0x100000;
    if (iVar2 != 0) {
      bVar10 = uVar7 != 0;
      uVar7 = -uVar7;
      uVar9 = -(uint)bVar10 - uVar9;
    }
    uVar11 = FUN_00026446(uVar7,uVar9,0x40 - iVar4);
    uVar6 = (uint)(uVar11 >> 0x20);
    uVar5 = (uint)uVar11;
    lVar12 = FUN_000268f8(uVar7,uVar9,iVar4);
    lVar12 = lVar12 + CONCAT44(param_2,param_1);
    param_1 = (uint)lVar12;
    uVar7 = (uint)((ulonglong)lVar12 >> 0x20);
    if ((param_2 ^ uVar7) >> 0x14 != 0) {
      if (iVar2 == 0) {
        uVar11 = CONCAT44(uVar6 >> 1 | param_1 * -0x80000000,
                          (uint)((uVar11 & 0x100000000) != 0) << 0x1f | uVar5 >> 1);
        param_1 = (uint)((uVar7 + 0x100000 & 1) != 0) << 0x1f | param_1 >> 1;
      }
      else {
        if (iVar4 < 2) {
          uVar7 = FUN_000269a8(param_1,uVar7 + uVar8 * -0x100000 + 0x100000,uVar5,uVar6,0,
                               (uVar8 & 0x800) << 0x14,uVar3);
          return uVar7;
        }
        param_1 = param_1 * 2 | uVar6 >> 0x1f;
        uVar11 = CONCAT44(uVar6 * 2 + (uint)CARRY4(uVar5,uVar5),uVar5 * 2);
      }
    }
  }
  else {
    uVar11 = CONCAT44(-(uint)(1 < (uint)(iVar1 * -2)),iVar1 * 2 + 1);
    param_1 = param_1 + iVar1;
  }
  if (((longlong)uVar11 < 0) &&
     (param_1 = param_1 + 1,
     (uVar11 & 0x7fffffff) == 0 &&
     (int)(uVar11 >> 0x20) * 2 + (uint)CARRY4((uint)uVar11,(uint)uVar11) == 0)) {
    param_1 = param_1 & 0xfffffffe;
  }
  return param_1;
}



/* 000265fc  FUN_000265fc */

void FUN_000265fc(void)

{
  FUN_000264ba();
  return;
}



/* 00026602  FUN_00026602 */

void FUN_00026602(undefined4 param_1,uint param_2)

{
  FUN_000264ba(param_1,param_2 ^ 0x80000000);
  return;
}



/* 00026608  FUN_00026608 */

void FUN_00026608(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  if ((param_1 != 0 || (param_2 & 0x7fffffff) != 0) && (param_3 != 0 || (param_4 & 0x7fffffff) != 0)
     ) {
    uVar6 = (uint)((ulonglong)param_1 * (ulonglong)param_3);
    uVar2 = param_2 & 0xfffff | 0x100000;
    uVar3 = param_4 & 0xfffff | 0x100000;
    uVar4 = param_1 >> 10 | param_2 << 0x16;
    uVar8 = param_3 >> 10 | param_4 << 0x16;
    lVar1 = (ulonglong)uVar4 * (ulonglong)uVar8;
    uVar7 = (uint)lVar1;
    iVar5 = uVar4 * (uVar3 >> 10) + (uVar2 >> 10) * uVar8 + (int)((ulonglong)lVar1 >> 0x20);
    uVar8 = ((param_1 * uVar3 +
             uVar2 * param_3 + (int)((ulonglong)param_1 * (ulonglong)param_3 >> 0x20)) -
            (iVar5 * 0x100000 | uVar7 >> 0xc)) - (uint)(uVar6 < uVar7 * 0x100000);
    uVar4 = param_1 >> 0x1a | uVar2 << 6;
    uVar2 = param_3 >> 0x1a | uVar3 << 6;
    uVar3 = uVar6 + uVar7 * -0x100000 >> 0x14 | uVar8 * 0x1000;
    lVar1 = (ulonglong)uVar4 * (ulonglong)uVar2 +
            (ulonglong)((iVar5 - uVar4 * uVar2) + (uVar8 >> 0x14) + (uint)CARRY4(uVar3,uVar7));
    FUN_000269a8((int)lVar1,(int)((ulonglong)lVar1 >> 0x20),uVar6 * 0x1000,uVar3 + uVar7,0,
                 (param_2 ^ param_4) & 0x80000000,
                 ((param_4 & 0x7fffffff) >> 0x14) + ((param_2 & 0x7fffffff) >> 0x14) + -0x3ff);
  }
  return;
}



/* 000266ec  FUN_000266ec */

undefined8 FUN_000266ec(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  bool bVar10;
  
  if ((param_1 != 0 || (param_2 & 0x7fffffff) != 0) && (param_3 != 0 || (param_4 & 0x7fffffff) != 0)
     ) {
    uVar5 = param_4 & 0xfffff | 0x100000;
    uVar4 = param_2 & 0xfffff | 0x100000;
    iVar7 = ((param_2 & 0x7fffffff) >> 0x14) - ((param_4 & 0x7fffffff) >> 0x14);
    iVar8 = iVar7 + 0x3fd;
    if (uVar5 < uVar4 || uVar4 - uVar5 < (uint)(param_3 <= param_1)) {
      iVar8 = iVar7 + 0x3fe;
    }
    else {
      bVar10 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar4 = uVar4 * 2 + (uint)bVar10;
    }
    if (-1 < iVar8) {
      uVar3 = 0x100000;
      uVar6 = 0;
      uVar9 = 0;
      for (uVar2 = 0; uVar2 != 0 || uVar3 != 0; uVar2 = (uint)(uVar1 != 0) << 0x1f | uVar2 >> 1) {
        if (uVar5 < uVar4 || uVar4 - uVar5 < (uint)(param_3 <= param_1)) {
          bVar10 = param_1 < param_3;
          param_1 = param_1 - param_3;
          uVar4 = (uVar4 - uVar5) - (uint)bVar10;
          uVar6 = uVar6 | uVar2;
          uVar9 = uVar9 | uVar3;
        }
        uVar1 = uVar3 & 1;
        uVar3 = uVar3 >> 1;
        bVar10 = CARRY4(param_1,param_1);
        param_1 = param_1 * 2;
        uVar4 = uVar4 * 2 + (uint)bVar10;
      }
      if (param_1 != 0 || uVar4 != 0) {
        if (param_1 == param_3 && uVar4 == uVar5) {
          param_1 = 0;
          uVar4 = 0x80000000;
        }
        else if (uVar5 < uVar4 || uVar4 - uVar5 < (uint)(param_3 <= param_1)) {
          param_1 = 0xfffffffe;
          uVar4 = 0xffffffff;
        }
        else {
          param_1 = 1;
          uVar4 = 0;
        }
      }
      iVar7 = uVar9 + iVar8 * 0x100000 + ((param_2 ^ param_4) & 0x80000000);
      if ((int)uVar4 < 0) {
        bVar10 = 0xfffffffe < uVar6;
        uVar6 = uVar6 + 1;
        iVar7 = iVar7 + (uint)bVar10;
        if ((param_1 & 0x7fffffff) == 0 && uVar4 * 2 + (uint)CARRY4(param_1,param_1) == 0) {
          uVar6 = uVar6 & 0xfffffffe;
        }
      }
      return CONCAT44(iVar7,uVar6);
    }
  }
  return 0;
}



/* 000267ca  FUN_000267ca */

void FUN_000267ca(uint param_1)

{
  uint uVar1;
  
  uVar1 = (int)param_1 >> 0x1f;
  FUN_000269a8((param_1 ^ uVar1) - uVar1,0,0,0,0,uVar1 * -0x80000000,0x433);
  return;
}



/* 000267ec  FUN_000267ec */

undefined8 FUN_000267ec(uint param_1)

{
  if ((param_1 & 0x7fffffff) == 0) {
    return 0;
  }
  return CONCAT44(param_1 & 0x80000000 | (((param_1 & 0x7fffffff) >> 0x17) + 0x380) * 0x100000 |
                  (param_1 & 0x7fffff) >> 3,param_1 << 0x1d);
}



/* 00026814  FUN_00026814 */

int FUN_00026814(int param_1,int param_2)

{
  if (-1 < param_2) {
    param_1 = -param_1;
  }
  return param_1;
}



/* 00026844  FUN_00026844 */

int FUN_00026844(int param_1,int param_2)

{
  if (-1 < param_2) {
    param_1 = -param_1;
  }
  return param_1;
}



/* 00026874  FUN_00026874 */

uint FUN_00026874(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  if (param_1 != 0 || (param_2 & 0x7fffffff) != 0) {
    iVar2 = ((param_2 & 0x7fffffff) >> 0x14) - 0x380;
    if (0 < iVar2) {
      uVar1 = (param_1 >> 0x1d | (param_2 & 0xfffff) << 3) + (param_2 & 0x80000000) +
              iVar2 * 0x800000;
      if (-1 < (int)(param_1 * 8)) {
        return uVar1;
      }
      uVar1 = uVar1 + 1;
      if ((param_1 & 0xfffffff) == 0) {
        uVar1 = uVar1 & 0xfffffffe;
      }
      return uVar1;
    }
  }
  return 0;
}



/* 000268ac  FUN_000268ac */

int FUN_000268ac(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = 0;
  uVar2 = 0x20;
  while (uVar3 = uVar2 - 1, 0 < (int)uVar2) {
    uVar2 = uVar3;
    if (param_2 <= param_1 >> (uVar3 & 0xff)) {
      param_1 = param_1 - (param_2 << (uVar3 & 0xff));
      iVar1 = iVar1 + (1 << (uVar3 & 0xff));
    }
  }
  return iVar1;
}



/* 000268d8  FUN_000268d8 */

ulonglong FUN_000268d8(uint param_1,uint param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 >> (param_3 & 0xff),
                    param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff));
  }
  return (ulonglong)(param_2 >> (param_3 - 0x20 & 0xff));
}



/* 000268f8  FUN_000268f8 */

undefined8 FUN_000268f8(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((int)param_3 < 0x20) {
    iVar2 = (int)param_2 >> (param_3 & 0xff);
    uVar1 = param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff);
  }
  else {
    uVar1 = (int)param_2 >> (param_3 - 0x20 & 0xff);
    iVar2 = (int)(param_2 | uVar1) >> 0x1f;
  }
  return CONCAT44(iVar2,uVar1);
}



/* 0002692e  FUN_0002692e */

uint FUN_0002692e(int param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = LZCOUNT(param_1);
  uVar1 = param_1 << iVar3;
  if (uVar1 == 0 && param_2 == 0) {
    return uVar1;
  }
  if (param_2 != 0) {
    uVar1 = uVar1 | (uint)(param_2 << iVar3 != 0) | param_2 >> (0x20U - iVar3 & 0xff);
  }
  iVar3 = (param_4 - iVar3) + 7;
  if (iVar3 < 0) {
    return 0;
  }
  uVar2 = (uVar1 >> 8) + iVar3 * 0x800000 + param_3;
  if (-1 < (int)(uVar1 * 0x1000000)) {
    return uVar2;
  }
  uVar2 = uVar2 + 1;
  if ((uVar1 & 0x7f) == 0) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  return uVar2;
}



/* 000269a8  FUN_000269a8 */

ulonglong FUN_000269a8(undefined4 param_1,int param_2,int param_3,int param_4,uint param_5,
                      int param_6,int param_7)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  bool bVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  longlong lVar7;
  
  if (param_2 == 0) {
    iVar2 = LZCOUNT(param_1) + 0x20;
  }
  else {
    iVar2 = LZCOUNT(param_2);
  }
  uVar5 = FUN_00026446();
  uVar3 = (uint)(uVar5 >> 0x20);
  if (((uint)uVar5 != 0 || param_3 != 0) || (uVar3 != 0 || param_4 != 0)) {
    if (param_3 != 0 || param_4 != 0) {
      uVar6 = FUN_000268d8(param_3,param_4,0x40 - iVar2);
      lVar7 = FUN_00026446(param_3,param_4,iVar2);
      uVar5 = CONCAT44(uVar3 | (uint)((ulonglong)uVar6 >> 0x20),
                       (uint)uVar5 | (uint)uVar6 | (uint)(lVar7 != 0));
    }
    uVar3 = (uint)(uVar5 >> 0xb);
    iVar2 = (param_7 - iVar2) + 10;
    if (-1 < iVar2) {
      uVar1 = uVar3 + param_5;
      iVar2 = iVar2 * 0x100000 + (int)((uVar5 >> 0xb) >> 0x20) + param_6 +
              (uint)CARRY4(uVar3,param_5);
      if ((int)uVar5 * 0x200000 < 0) {
        bVar4 = 0xfffffffe < uVar1;
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + (uint)bVar4;
        if ((uVar5 & 0x3ff) == 0) {
          uVar1 = uVar1 & 0xfffffffe;
        }
      }
      return CONCAT44(iVar2,uVar1);
    }
    uVar5 = 0;
  }
  return uVar5;
}



/* 00026a44  FUN_00026a44 */

undefined8 FUN_00026a44(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  if ((param_2 & 0x7fffffff) != 0 || param_1 != 0) {
    uVar2 = (param_2 & 0x7fffffff) >> 0x14;
    iVar1 = -(uint)(uVar2 != 0);
    iVar3 = (int)param_3 >> 0x1f;
    bVar4 = -uVar2 < param_3;
    if ((int)((iVar1 - iVar3) - (uint)bVar4) < 0 !=
        (SBORROW4(iVar1,iVar3) != SBORROW4(iVar1 - iVar3,(uint)bVar4))) {
      return CONCAT44(param_2 + param_3 * 0x100000,param_1);
    }
    param_1 = 0;
    param_2 = 0;
  }
  return CONCAT44(param_2,param_1);
}



/* 00026a74  runtime_memory_init */

undefined8 runtime_memory_init(void)

{
  longlong lVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  int extraout_r2;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  uint uVar8;
  uint uVar9;
  int unaff_r6;
  int iVar10;
  bool bVar11;
  undefined8 uVar12;
  longlong lVar13;
  undefined4 *puVar14;
  
  puVar14 = puRam00026a94;
  for (puVar7 = puRam00026a90; puVar7 < puVar14; puVar7 = puVar7 + 4) {
    (*(code *)puVar7[3])(*puVar7,puVar7[1],puVar7[2]);
  }
  uVar12 = main();
  uVar9 = (uint)((ulonglong)uVar12 >> 0x20);
  uVar8 = (uint)uVar12;
  *(short *)(extraout_r2 + (int)puVar14) = (short)puVar7;
  *(short *)(unaff_r6 + (int)puVar14) = (short)puVar7;
  uVar6 = -uVar8;
  if ((int)(-(uint)(uVar8 != 0) - uVar9) < 0 ==
      (SBORROW4(0,uVar9) != SBORROW4(-uVar9,(uint)(uVar8 != 0)))) {
    return 0;
  }
  uVar5 = (uVar9 & 0x7fffffff) >> 0x14;
  uVar9 = uVar9 & 0xfffff | 0x100000;
  if ((uVar5 & 1) == 0) {
    bVar11 = CARRY4(uVar8,uVar8);
    uVar8 = uVar8 * 2;
    uVar9 = uVar9 * 2 + (uint)bVar11;
    uVar5 = uVar5 - 1;
  }
  lVar2 = 0;
  iVar10 = 0;
  do {
    lVar13 = FUN_000268d8(0,0x100000,iVar10,uVar6,puVar7,puVar14);
    lVar1 = lVar13 + lVar2 + lVar2;
    uVar6 = (uint)lVar1;
    uVar3 = (uint)((ulonglong)lVar1 >> 0x20);
    if (uVar3 < uVar9 || uVar9 - uVar3 < (uint)(uVar6 <= uVar8)) {
      bVar11 = uVar8 < uVar6;
      uVar8 = uVar8 - uVar6;
      uVar9 = (uVar9 - uVar3) - (uint)bVar11;
      lVar2 = lVar13 + lVar2;
    }
    iVar4 = (int)((ulonglong)lVar2 >> 0x20);
    uVar3 = (uint)lVar2;
    bVar11 = CARRY4(uVar8,uVar8);
    uVar8 = uVar8 * 2;
    iVar10 = iVar10 + 1;
    uVar9 = uVar9 * 2 + (uint)bVar11;
  } while (iVar10 < 0x35);
  uVar6 = iVar4 * 2 + (uint)CARRY4(uVar3,uVar3);
  if (uVar9 < uVar6 || uVar6 - uVar9 < (uint)(uVar8 <= uVar3 * 2)) {
    uVar6 = 0;
    iVar10 = 0;
  }
  else {
    uVar6 = 0xffffffff;
    iVar10 = -1;
  }
  iVar4 = iVar4 + (((int)uVar5 >> 1) + 0x1ff) * 0x100000;
  if (iVar10 < 0) {
    bVar11 = 0xfffffffe < uVar3;
    uVar3 = uVar3 + 1;
    iVar4 = iVar4 + (uint)bVar11;
    if ((uVar6 & 0x7fffffff) == 0 && iVar10 * 2 + (uint)CARRY4(uVar6,uVar6) == 0) {
      uVar3 = uVar3 & 0xfffffffe;
    }
  }
  return CONCAT44(iVar4,uVar3);
}



/* 00026a98  FUN_00026a98 */

undefined8 FUN_00026a98(uint param_1,uint param_2)

{
  longlong lVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  bool bVar9;
  longlong lVar10;
  
  uVar6 = -param_1;
  if ((int)(-(uint)(param_1 != 0) - param_2) < 0 ==
      (SBORROW4(0,param_2) != SBORROW4(-param_2,(uint)(param_1 != 0)))) {
    return 0;
  }
  uVar5 = (param_2 & 0x7fffffff) >> 0x14;
  uVar7 = param_2 & 0xfffff | 0x100000;
  if ((uVar5 & 1) == 0) {
    bVar9 = CARRY4(param_1,param_1);
    param_1 = param_1 * 2;
    uVar7 = uVar7 * 2 + (uint)bVar9;
    uVar5 = uVar5 - 1;
  }
  lVar2 = 0;
  iVar8 = 0;
  do {
    lVar10 = FUN_000268d8(0,0x100000,iVar8,uVar6);
    lVar1 = lVar10 + lVar2 + lVar2;
    uVar6 = (uint)lVar1;
    uVar3 = (uint)((ulonglong)lVar1 >> 0x20);
    if (uVar3 < uVar7 || uVar7 - uVar3 < (uint)(uVar6 <= param_1)) {
      bVar9 = param_1 < uVar6;
      param_1 = param_1 - uVar6;
      uVar7 = (uVar7 - uVar3) - (uint)bVar9;
      lVar2 = lVar10 + lVar2;
    }
    iVar4 = (int)((ulonglong)lVar2 >> 0x20);
    uVar3 = (uint)lVar2;
    bVar9 = CARRY4(param_1,param_1);
    param_1 = param_1 * 2;
    iVar8 = iVar8 + 1;
    uVar7 = uVar7 * 2 + (uint)bVar9;
  } while (iVar8 < 0x35);
  uVar6 = iVar4 * 2 + (uint)CARRY4(uVar3,uVar3);
  if (uVar7 < uVar6 || uVar6 - uVar7 < (uint)(param_1 <= uVar3 * 2)) {
    uVar6 = 0;
    iVar8 = 0;
  }
  else {
    uVar6 = 0xffffffff;
    iVar8 = -1;
  }
  iVar4 = iVar4 + (((int)uVar5 >> 1) + 0x1ff) * 0x100000;
  if (iVar8 < 0) {
    bVar9 = 0xfffffffe < uVar3;
    uVar3 = uVar3 + 1;
    iVar4 = iVar4 + (uint)bVar9;
    if ((uVar6 & 0x7fffffff) == 0 && iVar8 * 2 + (uint)CARRY4(uVar6,uVar6) == 0) {
      uVar3 = uVar3 & 0xfffffffe;
    }
  }
  return CONCAT44(iVar4,uVar3);
}



/* 00026b3a  expand_initial_data */

undefined4 expand_initial_data(byte *param_1,byte *param_2,int param_3)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  
  pbVar5 = param_2 + param_3;
  do {
    uVar6 = (uint)*param_1;
    uVar4 = uVar6 & 7;
    pbVar1 = param_1 + 1;
    if ((*param_1 & 7) == 0) {
      pbVar1 = param_1 + 2;
      uVar4 = (uint)param_1[1];
    }
    uVar2 = (int)uVar6 >> 4;
    if (uVar2 == 0) {
      uVar2 = (uint)*pbVar1;
      pbVar1 = pbVar1 + 1;
    }
    while (uVar4 = uVar4 - 1, uVar4 != 0) {
      *param_2 = *pbVar1;
      pbVar1 = pbVar1 + 1;
      param_2 = param_2 + 1;
    }
    if ((int)(uVar6 << 0x1c) < 0) {
      param_1 = pbVar1 + 1;
      iVar3 = uVar2 + 2;
      pbVar1 = param_2 + -(uint)*pbVar1;
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        *param_2 = *pbVar1;
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
    else {
      while (uVar2 = uVar2 - 1, param_1 = pbVar1, -1 < (int)uVar2) {
        *param_2 = 0;
        param_2 = param_2 + 1;
      }
    }
  } while (param_2 < pbVar5);
  return 0;
}



/* 00026b90  gpio_irq */

void gpio_irq(void)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  uint uVar7;
  undefined4 local_20;
  
  iVar1 = DAT_00026c2c;
  uVar5 = 0;
  sVar6 = 0x100;
  uVar4 = 1;
  uVar7 = 0;
  local_20 = 0;
  do {
    iVar2 = FUN_000310cc(sVar6);
    if ((iVar2 != 0) && ((*(uint *)(iVar1 + 0x304) & uVar4) != 0)) {
      FUN_000310b8(sVar6);
      uVar5 = uVar5 | uVar4;
    }
    sVar6 = sVar6 + 4;
    uVar4 = uVar4 << 1;
    uVar7 = uVar7 + 1;
  } while (uVar7 < 8);
  iVar2 = FUN_000310cc(0x17c);
  if (iVar2 != 0) {
    FUN_000310b8(0x17c);
    uVar5 = uVar5 | 0x80000000;
    FUN_00031020(0,1,&local_20);
  }
  if ((uVar5 & 0xff) != 0) {
    uVar7 = 1;
    uVar4 = 0;
    do {
      if ((uVar7 & uVar5) != 0) {
        iVar2 = iVar1 + uVar4 * 4;
        pcVar3 = *(code **)(DAT_00026c30 + uVar4 * 4);
        if (pcVar3 != (code *)0x0) {
          (*pcVar3)((*(uint *)(iVar2 + 0x510) & 0x1fff) >> 8,
                    (*(uint *)(iVar2 + 0x510) & 0x3ffff) >> 0x10);
        }
      }
      uVar7 = uVar7 << 1;
      uVar4 = uVar4 + 1;
    } while (uVar4 < 8);
  }
  if ((int)uVar5 < 0) {
    FUN_00032bdc(&local_20);
  }
  return;
}



/* 00026c34  pwm0_irq */

void pwm0_irq(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_00026c40;
  puVar1 = DAT_00026c3c;
  iVar3 = FUN_000310dc(DAT_00026c40,0x110);
  if (((iVar3 != 0) &&
      (FUN_000310e6(uVar2,0x110), (int)((uint)*(byte *)((int)puVar1 + 5) << 0x1d) < 0)) &&
     ((code *)*puVar1 != (code *)0x0)) {
    (*(code *)*puVar1)(1);
  }
  iVar3 = FUN_000310dc(uVar2,0x114);
  if (((iVar3 != 0) &&
      (FUN_000310e6(uVar2,0x114), (int)((uint)*(byte *)((int)puVar1 + 5) << 0x1c) < 0)) &&
     ((code *)*puVar1 != (code *)0x0)) {
    (*(code *)*puVar1)(2);
  }
  iVar3 = FUN_000310dc(uVar2,0x11c);
  if (((iVar3 != 0) &&
      (FUN_000310e6(uVar2,0x11c), -1 < (int)((uint)*(byte *)((int)puVar1 + 5) << 0x1b))) &&
     ((code *)*puVar1 != (code *)0x0)) {
    (*(code *)*puVar1)(0);
  }
  iVar3 = FUN_000310dc(uVar2,0x104);
  if (iVar3 != 0) {
    FUN_000310e6(uVar2,0x104);
    *(undefined1 *)(puVar1 + 1) = 1;
    if ((code *)*puVar1 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0002c310. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)*puVar1)(3);
      return;
    }
  }
  return;
}



/* 00026c44  rtc1_irq */

void rtc1_irq(undefined4 param_1,undefined4 param_2,uint param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  uint uVar8;
  int iVar9;
  uint local_20;
  uint local_1c;
  
  iVar9 = DAT_00026c64;
  *(undefined4 *)(DAT_00026c64 + 0x140) = 0;
  *(undefined4 *)(iVar9 + 0x144) = 0;
  *(undefined4 *)(iVar9 + 0x148) = 0;
  *(undefined4 *)(iVar9 + 0x14c) = 0;
  *(undefined4 *)(iVar9 + 0x100) = 0;
  *(undefined4 *)(iVar9 + 0x104) = 0;
  pcVar3 = DAT_00033d68;
  if (*(uint **)(DAT_00033d68 + 4) == (uint *)0x0) {
    return;
  }
  iVar9 = 0;
  uVar8 = *DAT_00033d6c - *(int *)(DAT_00033d68 + 8) & 0xffffff;
  puVar6 = *(uint **)(DAT_00033d68 + 4);
  local_20 = param_3;
  local_1c = param_4;
  do {
    uVar4 = *puVar6;
    if (uVar8 < uVar4) break;
    uVar8 = uVar8 - uVar4;
    iVar9 = iVar9 + uVar4;
    puVar7 = (uint *)puVar6[7];
    if ((char)puVar6[4] != '\0') {
      *(undefined1 *)(puVar6 + 4) = 0;
      local_20 = puVar6[5];
      local_1c = puVar6[6];
      iVar5 = enqueue_event(&local_20,8,DAT_00033d70);
      if (iVar5 != 0) {
        FUN_00029390();
      }
    }
    puVar6 = puVar7;
  } while (puVar7 != (uint *)0x0);
  cVar1 = pcVar3[1];
  if ((*pcVar3 == cVar1) && (pcVar3[1] = cVar1 + '\x01', cVar1 == '\x01')) {
    pcVar3[1] = '\0';
  }
  bVar2 = pcVar3[1];
  *(int *)(DAT_00033d68 + (uint)bVar2 * 4 + 0xc) = iVar9;
  FUN_00027270(0x14,(uint)bVar2,local_20,local_1c);
  return;
}



/* 00026c68  adc_irq */

void adc_irq(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  ushort uVar6;
  int iVar7;
  uint uVar8;
  uint local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  local_28 = param_2;
  local_24 = param_3;
  local_20 = param_4;
  iVar4 = FUN_000311dc(0x104);
  puVar3 = DAT_00026dac;
  puVar2 = DAT_00026da8;
  if (iVar4 == 0) {
LAB_00026cc2:
    if (*(char *)((int)puVar3 + 0x2e) == '\0') goto LAB_00026d22;
  }
  else {
    FUN_000311ec(0x104);
    if ((*(char *)((int)puVar3 + 0x2e) == '\0') || (*(char *)((int)puVar3 + 0x2f) != '\0')) {
      local_28 = local_28 & 0xffffff00;
      local_24 = puVar3[1];
      local_20 = CONCAT22(local_20._2_2_,*(undefined2 *)(puVar3 + 2));
      if (puVar3[3] == 0) {
        *(undefined1 *)(puVar3 + 4) = 0;
      }
      else {
        *(undefined2 *)((int)puVar3 + 0x1a) = *(undefined2 *)(puVar3 + 6);
        puVar3[1] = puVar3[3];
        *(undefined2 *)(puVar3 + 2) = *(undefined2 *)(puVar3 + 6);
        puVar3[3] = 0;
        if (*(char *)((int)puVar3 + 0x2e) == '\0') {
          *puVar2 = 1;
        }
      }
      (*(code *)*puVar3)(&local_28);
      *(undefined1 *)((int)puVar3 + 0x2f) = 0;
      goto LAB_00026cc2;
    }
  }
  iVar4 = FUN_000311dc(0x100);
  if (iVar4 == 0) goto LAB_00026d22;
  FUN_000311ec(0x100);
  uVar1 = *(ushort *)((int)puVar3 + 0x1a);
  uVar6 = (ushort)*(byte *)((int)puVar3 + 0x2d);
  if (uVar6 < uVar1) {
    *(ushort *)((int)puVar3 + 0x1a) = uVar1 - uVar6;
    iVar4 = puVar3[1] + ((uint)*(ushort *)(puVar3 + 2) - (uint)(ushort)(uVar1 - uVar6)) * 2;
LAB_00026d06:
    FUN_000311b8(iVar4);
  }
  else {
    if ((uVar1 == uVar6) && (iVar4 = puVar3[3], iVar4 != 0)) {
      *(undefined1 *)((int)puVar3 + 0x2f) = 1;
      *(undefined2 *)((int)puVar3 + 0x1a) = 0;
      goto LAB_00026d06;
    }
    if (uVar1 == uVar6) {
      *(undefined1 *)((int)puVar3 + 0x2f) = 1;
      *(undefined2 *)((int)puVar3 + 0x1a) = 0;
    }
  }
  FUN_000311ec(0x104);
  DAT_00026da8[1] = 1;
LAB_00026d22:
  iVar4 = FUN_000311dc(0x110);
  if (iVar4 != 0) {
    FUN_000311ec(0x110);
    *(undefined1 *)(puVar3 + 4) = 0;
    local_28 = CONCAT31(local_28._1_3_,2);
    (*(code *)*puVar3)(&local_28);
  }
  iVar4 = FUN_000311dc(0x114);
  if (iVar4 == 0) {
    uVar8 = puVar3[5];
    while (uVar8 != 0) {
      uVar5 = LZCOUNT(uVar8);
      iVar7 = uVar5 * 4 + 0x118;
      uVar8 = uVar8 & ~(0x80000000U >> uVar5);
      iVar4 = FUN_000311dc(iVar7);
      if (iVar4 != 0) {
        FUN_000311ec(iVar7);
        local_28 = CONCAT31(local_28._1_3_,1);
        local_24._0_2_ = CONCAT11((char)((int)(uVar5 << 0x1f) >> 0x1f) + '\x01',(char)(uVar5 >> 1));
        (*(code *)*puVar3)(&local_28);
      }
    }
  }
  else {
    FUN_000311ec(0x114);
    *(undefined1 *)(puVar3 + 4) = 0;
  }
  return;
}



/* 00026db0  serial0_irq */

void serial0_irq(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  undefined1 local_40 [4];
  undefined1 auStack_3c [20];
  undefined4 *local_28;
  
  iVar2 = DAT_00026dbc;
  puVar1 = DAT_00026db8;
  iVar5 = FUN_00031572(DAT_00026dbc,0x124);
  if (iVar5 != 0) {
    FUN_0003157c(iVar2,0x124);
    iVar5 = FUN_00031572(iVar2,0x104);
    if (iVar5 == 0) {
      *(undefined4 *)(iVar2 + 0x308) = puVar1[2];
      puVar1[2] = 2;
      *(undefined4 *)(iVar2 + 0x304) = puVar1[2];
      iVar5 = FUN_00031572(iVar2,0x160);
      if ((iVar5 == 0) || (-1 < *(int *)(iVar2 + 0x200) << 0x16)) {
        *(undefined4 *)(iVar2 + 0x20) = 1;
        *(undefined4 *)(iVar2 + 0x14) = 1;
      }
      *(undefined1 *)((int)puVar1 + 0x2e) = 1;
      return;
    }
  }
  iVar5 = FUN_00031572(iVar2,0x104);
  uVar3 = DAT_00033ff0;
  local_28 = puVar1 + 3;
  if (iVar5 == 0) {
    FUN_0003157c(iVar2,0x148);
    if (*(char *)(puVar1 + 3) != '\0') {
      *(undefined4 *)(iVar2 + 0x200) = 0x200;
      puVar1[2] = 0x202;
      *(undefined4 *)(iVar2 + 0x308) = uVar3;
      *(undefined4 *)(iVar2 + 0x304) = puVar1[2];
      *(undefined4 *)(iVar2 + 8) = 1;
      *(undefined4 *)(iVar2 + 0x20) = 1;
      return;
    }
    block_copy(auStack_3c,local_28,0x14);
    if (*(char *)(puVar1 + 0xc) != '\0') goto LAB_00033f96;
  }
  else {
    FUN_0003157c(iVar2,0x104);
    if ((-1 < (int)((uint)*(byte *)(puVar1 + 8) << 0x19)) && (*(char *)((int)puVar1 + 0x2e) == '\0')
       ) {
      bVar4 = FUN_00034b4c(iVar2,puVar1);
      *(byte *)((int)puVar1 + 0x2e) = bVar4 ^ 1;
    }
    if ((int)((uint)*(byte *)(puVar1 + 8) << 0x1d) < 0) goto LAB_00033f96;
    block_copy(auStack_3c,local_28,0x14);
    FUN_0003157c(iVar2,0x160);
    FUN_0003157c(iVar2,0x15c);
    if ((*(char *)(puVar1 + 0xc) != '\0') && (*(char *)((int)puVar1 + 0x2e) == '\0'))
    goto LAB_00033f96;
  }
  *(undefined4 *)(iVar2 + 0x200) = 0;
  puVar1[2] = 0;
  *(undefined4 *)(iVar2 + 0x308) = uVar3;
  FUN_0002718c((iVar2 << 0xc) >> 0x18);
LAB_00033f96:
  uVar6 = *(uint *)(iVar2 + 0x4c4);
  *(uint *)(iVar2 + 0x4c4) = uVar6;
  if ((int)(uVar6 << 0x1e) < 0) {
    local_40[0] = 1;
  }
  else if ((int)(uVar6 << 0x1d) < 0) {
    local_40[0] = 2;
  }
  else if ((uVar6 & 1) == 0) {
    if (*(char *)((int)puVar1 + 0x2e) == '\0') {
      local_40[0] = 0;
    }
    else {
      local_40[0] = 4;
    }
  }
  else {
    local_40[0] = 3;
  }
  if (*(char *)(puVar1 + 0xc) == '\0') {
    *(undefined1 *)((int)puVar1 + 0x2f) = 0;
  }
  if ((-1 < (int)((uint)*(byte *)(puVar1 + 8) << 0x1d)) || (*(char *)((int)puVar1 + 0x2e) != '\0'))
  {
    (*(code *)*puVar1)(local_40,puVar1[1]);
  }
  return;
}



/* 00026dc0  pwm1_irq */

void pwm1_irq(void)

{
                    /* WARNING: Could not recover jumptable at 0x00026dc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_00026dc8)();
  return;
}



/* 00026dcc  swi0_irq */

void swi0_irq(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  uint in_r3;
  uint *puVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uStack_28;
  
  iVar1 = DAT_00033c04;
  uVar8 = *(undefined4 *)(DAT_00033c04 + 4);
  iVar7 = *(int *)(DAT_00033c04 + 8);
  uStack_28 = in_r3;
  iVar2 = FUN_0002b7a0(&uStack_28);
  if (iVar2 == 0) {
    iVar2 = FUN_0002c3a0(0);
    if (iVar2 == 0) goto LAB_00033bfc;
  }
  else {
    iVar2 = 0;
    puVar3 = *(uint **)(iVar1 + 4);
    uVar5 = uStack_28;
    puVar6 = (uint *)0x0;
    while (puVar4 = puVar3, puVar4 != (uint *)0x0) {
      uVar9 = *puVar4;
      if (uVar5 < uVar9) {
        *puVar4 = uVar9 - uVar5;
        break;
      }
      uVar5 = uVar5 - uVar9;
      iVar2 = iVar2 + uVar9;
      *puVar4 = 0;
      puVar3 = (uint *)puVar4[7];
      if (puVar4[3] != 0) {
        puVar4[1] = iVar7 + iVar2 & 0xffffff;
        puVar4[2] = puVar4[3];
        puVar4[7] = (uint)puVar6;
        puVar6 = puVar4;
      }
    }
    *(uint **)(iVar1 + 4) = puVar4;
    FUN_0002c3a0(puVar6);
  }
  FUN_0002ad6c(uVar8);
LAB_00033bfc:
  *(undefined1 *)(iVar1 + 3) = 0;
  return;
}



/* 00026dd0  swi2_irq */

void swi2_irq(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 *puStack_8;
  
  uStack_10 = param_2;
  uStack_c = param_3;
  puStack_8 = param_4;
  FUN_00031524(&uStack_10,DAT_000314bc);
  while (puStack_8 != (undefined4 *)0x0) {
    (*(code *)*puStack_8)(puStack_8[1]);
    FUN_00031552(&uStack_10);
  }
  return;
}



/* 00026dd4  system_init */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void system_init(void)

{
  undefined4 *puVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar4 = _DAT_10000134;
  uVar3 = _DAT_10000130;
  uVar6 = *DAT_0002713c;
  uVar5 = (uint)(*DAT_00027140 >> 4);
  if (_DAT_10000130 == 0xffffffff) {
    uVar8 = uVar6 & 0xff;
    uVar7 = uVar5;
  }
  else {
    uVar7 = _DAT_10000134;
    uVar8 = _DAT_10000130;
  }
  if ((uVar8 == 6) && ((((uVar7 == 3 || (uVar7 == 4)) || (uVar7 == 5)) || (uVar7 == 6)))) {
    *DAT_00027144 = (_DAT_10000324 & 0x1fff) >> 8;
  }
  if (((uVar6 & 0xff) == 6) && (uVar5 == 3)) {
    *(undefined4 *)(DAT_0002714c + 0x74) = DAT_00027148;
  }
  if (uVar3 == 0xffffffff) {
    uVar8 = uVar6 & 0xff;
    uVar7 = uVar5;
  }
  else {
    uVar7 = uVar4;
    uVar8 = uVar3;
  }
  if ((uVar8 == 6) && (((uVar7 == 3 || (uVar7 == 4)) || ((uVar7 == 5 || (uVar7 == 6)))))) {
    *DAT_00027150 = (_DAT_10000244 & 0xffff) >> 0xd;
  }
  if (((uVar6 & 0xff) == 6) && (uVar5 == 3)) {
    *DAT_00027154 = *DAT_00027154 & 0xfeffffff;
  }
  if (uVar3 == 0xffffffff) {
    uVar8 = uVar6 & 0xff;
    uVar7 = uVar5;
  }
  else {
    uVar7 = uVar4;
    uVar8 = uVar3;
  }
  if ((uVar8 == 6) && ((((uVar7 == 3 || (uVar7 == 4)) || (uVar7 == 5)) || (uVar7 == 6)))) {
    _DAT_4000010c = 0;
    _DAT_40000110 = 0;
    DAT_00027150[-1] = 0;
  }
  if (((uVar6 & 0xff) == 6) && (uVar5 == 3)) {
    DAT_00027150[0x19] = 3;
  }
  puVar1 = DAT_00027158;
  if (((uVar6 & 0xff) == 6) && (uVar5 == 3)) {
    *DAT_00027158 = 5;
    DAT_00027158[0x1e] = 1;
    DAT_00027158[2] = 0;
    puVar1[1] = 0x3f;
  }
  puVar1 = DAT_00027160;
  if (uVar3 == 0xffffffff) {
    uVar8 = uVar6 & 0xff;
    uVar7 = uVar5;
  }
  else {
    uVar7 = uVar4;
    uVar8 = uVar3;
  }
  if ((((uVar8 == 6) && (uVar7 != 3)) && (uVar7 != 4)) && ((uVar7 == 5 || (uVar7 == 6)))) {
    *DAT_00027160 = *DAT_0002715c;
    puVar1[1] = DAT_0002715c[1];
    puVar1[2] = DAT_0002715c[2];
    puVar1[3] = DAT_0002715c[3];
    puVar1[4] = DAT_0002715c[4];
    puVar1[5] = DAT_0002715c[5];
    puVar1 = DAT_00027160;
    DAT_00027160[8] = DAT_0002715c[6];
    puVar1[9] = DAT_0002715c[7];
    puVar1[10] = DAT_0002715c[8];
    puVar1[0xb] = DAT_0002715c[9];
    puVar1[0xc] = DAT_0002715c[10];
    puVar1[0xd] = DAT_0002715c[0xb];
    puVar1 = DAT_00027160;
    DAT_00027160[0x10] = DAT_0002715c[0xc];
    puVar1[0x11] = DAT_0002715c[0xd];
    puVar1[0x12] = DAT_0002715c[0xe];
    puVar1[0x13] = DAT_0002715c[0xf];
    puVar1[0x14] = DAT_0002715c[0x10];
  }
  if (uVar3 == 0xffffffff) {
    uVar8 = uVar6 & 0xff;
    uVar7 = uVar5;
  }
  else {
    uVar7 = uVar4;
    uVar8 = uVar3;
  }
  if ((uVar8 == 6) && (((uVar7 == 3 || (uVar7 == 4)) || ((uVar7 == 5 || (uVar7 == 6)))))) {
    *DAT_00027164 = _DAT_10000258 & 0x4f;
  }
  if (uVar3 == 0xffffffff) {
    uVar6 = uVar6 & 0xff;
  }
  else {
    uVar5 = uVar4;
    uVar6 = uVar3;
  }
  if (((uVar6 == 6) && ((((uVar5 == 3 || (uVar5 == 4)) || (uVar5 == 5)) || (uVar5 == 6)))) &&
     ((*DAT_00027168 & 1) != 0)) {
    *DAT_00027168 = 0xfffffffe;
  }
  if (((uVar3 == 6) && (uVar4 != 3)) && ((uVar4 != 4 && ((uVar4 != 5 && (uVar4 == 6)))))) {
    *DAT_0002716c = *DAT_0002716c | 0x400;
  }
  DAT_00027154[-0x1d] = DAT_00027154[-0x1d] | 0xf00000;
  piVar2 = DAT_00027174;
  puVar1 = DAT_00027170;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  if ((_DAT_1000120c & 1) == 0) {
    if ((-1 < _DAT_10001200) && (-1 < _DAT_10001204)) goto LAB_00027130;
    *DAT_00027170 = 1;
    do {
    } while (*piVar2 == 0);
    _DAT_10001200 = 0x15;
    do {
    } while (*piVar2 == 0);
    _DAT_10001204 = 0x15;
    do {
    } while (*piVar2 == 0);
    *puVar1 = 0;
    do {
    } while (*piVar2 == 0);
  }
  else {
    *DAT_00027170 = 1;
    do {
    } while (*piVar2 == 0);
    _DAT_1000120c = _DAT_1000120c & 0xfffffffe;
    do {
    } while (*piVar2 == 0);
    *puVar1 = 0;
    do {
    } while (*piVar2 == 0);
  }
  FUN_000272ac();
LAB_00027130:
  *DAT_0002717c = DAT_00027178;
  return;
}



/* 00027180  uart0_irq */

void uart0_irq(void)

{
                    /* WARNING: Could not recover jumptable at 0x00027184. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_00027188)();
  return;
}



/* 0002718c  FUN_0002718c */

void FUN_0002718c(uint param_1)

{
  if (-1 < (int)param_1) {
    *(int *)((param_1 >> 5) * 4 + -0x1fff1d80) = 1 << (param_1 & 0x1f);
  }
  return;
}



/* 000271a8  FUN_000271a8 */

undefined4 FUN_000271a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_10 = param_1;
  local_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  uVar1 = FUN_00028500(param_2,&uStack_8,&uStack_10,DAT_000271cc);
  FUN_00028842(0,&uStack_10);
  return uVar1;
}



/* 000271d0  FUN_000271d0 */

uint FUN_000271d0(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_1 != 0 || (param_2 & 0xfffff) != 0) {
    uVar1 = 4;
  }
  if ((param_2 & 0x7fffffff) >> 0x14 != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((param_2 & 0x7fffffff) >> 0x14 == 0x7ff) {
    uVar1 = uVar1 | 2;
  }
  if (uVar1 == 1) {
    uVar1 = 5;
  }
  return uVar1;
}



/* 00027200  FUN_00027200 */

void FUN_00027200(uint param_1)

{
  if (-1 < (int)param_1) {
    *(int *)((param_1 >> 5) * 4 + -0x1fff1d80) = 1 << (param_1 & 0x1f);
  }
  return;
}



/* 0002723c  FUN_0002723c */

void FUN_0002723c(uint param_1)

{
  if (-1 < (int)param_1) {
    *(int *)(&DAT_e000e100 + (param_1 >> 5) * 4) = 1 << (param_1 & 0x1f);
  }
  return;
}



/* 00027270  FUN_00027270 */

void FUN_00027270(uint param_1)

{
  if (-1 < (int)param_1) {
    *(int *)((param_1 >> 5) * 4 + -0x1fff1e00) = 1 << (param_1 & 0x1f);
  }
  return;
}



/* 0002728a  FUN_0002728a */

void FUN_0002728a(uint param_1,char param_2)

{
  if ((int)param_1 < 0) {
    *(char *)((param_1 & 0xf) + 0xe000ed14) = param_2 << 5;
    return;
  }
  *(char *)(param_1 + 0xe000e400) = param_2 << 5;
  return;
}



/* 000272ac  FUN_000272ac */

void FUN_000272ac(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_000272c8 = *DAT_000272c8 & 0x700 | DAT_000272cc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 000272d0  FUN_000272d0 */

undefined4 FUN_000272d0(undefined4 param_1)

{
  return param_1;
}



/* 000272e8  FUN_000272e8 */

undefined4 FUN_000272e8(void)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar13;
  undefined4 uVar12;
  undefined4 unaff_r4;
  int iVar14;
  uint uVar15;
  undefined8 *puVar16;
  undefined4 unaff_lr;
  char cVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  ulonglong in_d0;
  undefined8 uVar20;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 local_18;
  
  iVar14 = 0;
  local_18._0_4_ = (int)in_d0;
  local_18._4_4_ = (uint)(in_d0 >> 0x20);
  if ((int)local_18._4_4_ < (int)DAT_00027650) {
    if (((local_18._4_4_ & 0x7fffffff) <= DAT_00027650) &&
       (((local_18._4_4_ & 0x7fffffff) != DAT_00027650 || ((int)local_18 == 0)))) {
      uVar3 = local_18._4_4_;
      uVar1 = in_d0;
      if ((int)local_18._4_4_ < 0x100000) {
        if ((int)local_18 == 0 && (in_d0 & 0x7fffffff00000000) == 0) {
          FUN_000284f4(2);
          uVar7 = FUN_000283f8();
          return uVar7;
        }
        if ((longlong)in_d0 < 0) {
          FUN_000284f4(1);
          uVar7 = (undefined4)((ulonglong)DAT_00028468 >> 0x20);
          uVar7 = FUN_000266ec((int)DAT_00028468,uVar7,(int)DAT_00028468,uVar7,unaff_r4,unaff_lr);
          return uVar7;
        }
        iVar14 = -0x36;
        local_18 = FUN_00026608((int)local_18,local_18._4_4_,(int)DAT_00027658,
                                (int)((ulonglong)DAT_00027658 >> 0x20));
        uVar3 = (uint)(local_18 >> 0x20);
        local_18 = local_18 & 0xffffffff;
        uVar1 = local_18;
      }
      local_18 = uVar1;
      uVar15 = uVar3 & 0xfffff;
      uVar2 = DAT_00027660 + uVar15 & 0x100000;
      iVar14 = iVar14 + ((int)uVar3 >> 0x14) + -0x3ff + ((int)uVar2 >> 0x14);
      uVar23 = FUN_000265fc((int)local_18,uVar2 ^ 0x3ff00000 | uVar15,(int)DAT_00027668,
                            (int)((ulonglong)DAT_00027668 >> 0x20));
      uVar8 = (undefined4)((ulonglong)uVar23 >> 0x20);
      uVar7 = (undefined4)uVar23;
      uVar3 = uVar15 + 2 & 0xfffff;
      puVar16 = (undefined8 *)(DAT_00027680 + 0x273c0);
      cVar17 = uVar3 == 3;
      uVar21 = (undefined4)DAT_00027670;
      uVar12 = (undefined4)((ulonglong)DAT_00027670 >> 0x20);
      uVar22 = (undefined4)DAT_00027678;
      uVar13 = (undefined4)((ulonglong)DAT_00027678 >> 0x20);
      if (uVar3 < 3) {
        uVar20 = *puVar16;
        FUN_00026814(uVar7,uVar8,(int)uVar20,(int)((ulonglong)uVar20 >> 0x20));
        if (cVar17 == '\0') {
          uVar20 = FUN_00026608(uVar7,uVar8,(int)DAT_00027688,(int)((ulonglong)DAT_00027688 >> 0x20)
                               );
          uVar20 = FUN_00026602((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)DAT_00027690,
                                (int)((ulonglong)DAT_00027690 >> 0x20));
          uVar24 = FUN_00026608(uVar7,uVar8,uVar7,uVar8);
          uVar20 = FUN_00026608((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar20,
                                (int)((ulonglong)uVar20 >> 0x20));
          uVar4 = (undefined4)((ulonglong)uVar20 >> 0x20);
          if (iVar14 != 0) {
            uVar23 = FUN_000267ca(iVar14,uVar4);
            uVar5 = (undefined4)((ulonglong)uVar23 >> 0x20);
            uVar24 = FUN_00026608((int)uVar23,uVar5,uVar21,uVar12);
            uVar20 = FUN_00026602((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar20,uVar4);
            uVar20 = FUN_000265fc((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),uVar7,uVar8);
            uVar23 = FUN_00026608((int)uVar23,uVar5,uVar22,uVar13);
          }
          uVar7 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar20,
                               (int)((ulonglong)uVar20 >> 0x20));
        }
        else {
          if (iVar14 == 0) {
            return (int)*puVar16;
          }
          uVar23 = FUN_000267ca(iVar14);
          uVar7 = (undefined4)((ulonglong)uVar23 >> 0x20);
          uVar20 = FUN_00026608((int)uVar23,uVar7,uVar21,uVar12);
          uVar23 = FUN_00026608((int)uVar23,uVar7,uVar22,uVar13);
          uVar7 = FUN_000264ba((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar20,
                               (int)((ulonglong)uVar20 >> 0x20));
        }
      }
      else {
        uVar23 = FUN_000264ba(uVar7,uVar8,(int)DAT_00027698,(int)((ulonglong)DAT_00027698 >> 0x20));
        uVar23 = FUN_000266ec(uVar7,uVar8,(int)uVar23,(int)((ulonglong)uVar23 >> 0x20));
        uVar9 = (undefined4)((ulonglong)uVar23 >> 0x20);
        uVar4 = (undefined4)uVar23;
        uVar23 = FUN_000267ca(iVar14);
        uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
        uVar5 = (undefined4)uVar23;
        uVar23 = FUN_00026608(uVar4,uVar9,uVar4,uVar9);
        uVar11 = (undefined4)((ulonglong)uVar23 >> 0x20);
        uVar6 = (undefined4)uVar23;
        uVar3 = uVar15 + DAT_000276a0;
        uVar23 = FUN_00026608(uVar6,uVar11,uVar6,uVar11);
        uVar19 = (undefined4)uVar23;
        uVar18 = FUN_00028300(uVar19,DAT_000276a4 + 0x27506,3);
        uVar23 = FUN_00026608(uVar18,extraout_s1,uVar19,(int)((ulonglong)uVar23 >> 0x20));
        uVar19 = FUN_00028300(uVar19,DAT_000276a8 + 0x27528,4);
        uVar20 = FUN_00026608(uVar19,extraout_s1_00,uVar6,uVar11);
        uVar23 = FUN_000264ba((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)uVar23,
                              (int)((ulonglong)uVar23 >> 0x20));
        uVar19 = (undefined4)((ulonglong)uVar23 >> 0x20);
        uVar6 = (undefined4)uVar23;
        if ((int)(0x6b851 - uVar15 | uVar3) < 1) {
          if (iVar14 == 0) {
            uVar23 = FUN_000265fc(uVar7,uVar8,uVar6,uVar19);
            uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar4,uVar9);
            uVar7 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar7,uVar8);
          }
          else {
            uVar23 = FUN_00026608(uVar5,uVar10,uVar21,uVar12);
            uVar20 = FUN_000265fc(uVar7,uVar8,uVar6,uVar19);
            uVar20 = FUN_00026608((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),uVar4,uVar9);
            uVar23 = FUN_000265fc((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)uVar23,
                                  (int)((ulonglong)uVar23 >> 0x20));
            uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar7,uVar8);
            uVar20 = FUN_00026608(uVar5,uVar10,uVar22,uVar13);
            uVar7 = FUN_000265fc((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)uVar23,
                                 (int)((ulonglong)uVar23 >> 0x20));
          }
        }
        else {
          uVar23 = FUN_00026608(uVar7,uVar8,(int)DAT_00027690,(int)((ulonglong)DAT_00027690 >> 0x20)
                               );
          uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar7,uVar8);
          uVar18 = (undefined4)((ulonglong)uVar23 >> 0x20);
          uVar11 = (undefined4)uVar23;
          if (iVar14 == 0) {
            uVar23 = FUN_000264ba(uVar11,uVar18,uVar6,uVar19);
            uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar4,uVar9);
            uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar11,uVar18);
            uVar7 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar7,uVar8);
          }
          else {
            uVar23 = FUN_00026608(uVar5,uVar10,uVar21,uVar12);
            uVar20 = FUN_000264ba(uVar11,uVar18,uVar6,uVar19);
            uVar20 = FUN_00026608((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),uVar4,uVar9);
            uVar23 = FUN_000264ba((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)uVar23,
                                  (int)((ulonglong)uVar23 >> 0x20));
            uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar11,uVar18);
            uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar7,uVar8);
            uVar20 = FUN_00026608(uVar5,uVar10,uVar22,uVar13);
            uVar7 = FUN_000265fc((int)uVar20,(int)((ulonglong)uVar20 >> 0x20),(int)uVar23,
                                 (int)((ulonglong)uVar23 >> 0x20));
          }
        }
      }
      return uVar7;
    }
  }
  uVar7 = FUN_000264ba((int)local_18,local_18._4_4_,(int)local_18,local_18._4_4_);
  return uVar7;
}



/* 000276b0  FUN_000276b0 */

/* WARNING: Type propagation algorithm not settling */

int FUN_000276b0(void)

{
  bool bVar1;
  ulonglong uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 extraout_r1;
  undefined4 extraout_r1_00;
  undefined4 extraout_r1_01;
  undefined4 extraout_r1_02;
  undefined4 extraout_r1_03;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 unaff_r4;
  int iVar13;
  uint uVar14;
  uint uVar15;
  undefined4 unaff_lr;
  undefined1 uVar16;
  char cVar17;
  undefined1 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  ulonglong in_d0;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  ulonglong in_d1;
  ulonglong uVar21;
  undefined4 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  ulonglong uVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  longlong lVar29;
  undefined4 uStack_a4;
  undefined4 local_a0;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 local_88;
  int local_30;
  uint uStack_2c;
  uint local_28;
  uint uStack_24;
  
  uVar5 = DAT_00027ae0;
  uVar21 = DAT_00027ad8;
  uStack_2c = (uint)(in_d0 >> 0x20);
  local_28 = (uint)in_d1;
  uStack_24 = (uint)(in_d1 >> 0x20);
  local_30 = (int)in_d0;
  uVar14 = uStack_2c & 0x7fffffff;
  uVar15 = uStack_24 & 0x7fffffff;
  if (((uint)(local_30 != 0) + uStack_2c * 2 + DAT_00027ad0 < (uint)(DAT_00027ad0 >> 1)) ||
     ((uint)(local_28 != 0) + uStack_24 * 2 + DAT_00027ad0 < DAT_00027ad4)) goto LAB_0002843c;
  iVar6 = (int)DAT_00027ad8;
  if ((in_d1 & 0x7fffffff00000000) == 0 && local_28 == 0) {
    return iVar6;
  }
  if (uStack_2c == DAT_00027ae0) {
    if (local_30 == 0) {
      return iVar6;
    }
LAB_00027720:
    iVar7 = 1;
  }
  else {
    if (local_30 != 0) goto LAB_00027720;
    iVar7 = 0;
  }
  if ((0xffe00000 < iVar7 + uStack_2c * 2) ||
     (uVar8 = (uint)(local_28 != 0) + uStack_24 * 2, 0xffe00000 < uVar8)) {
LAB_0002843c:
    iVar6 = FUN_000264ba(local_30,uStack_2c,local_28,uStack_24);
    return iVar6;
  }
  iVar7 = 0;
  if ((longlong)in_d0 < 0) {
    uVar8 = DAT_00027ae4;
  }
  if ((longlong)in_d0 < 0 && (int)uVar15 < (int)uVar8) {
    if ((int)uVar15 < DAT_00027ae8) {
      if ((int)DAT_00027ae0 <= (int)uVar15) {
        iVar9 = DAT_00027aec + ((int)uVar15 >> 0x14);
        if (iVar9 < 0x15) {
          if ((local_28 == 0) &&
             (uVar8 = uVar15 >> (0x14U - iVar9 & 0xff), uVar8 << (0x14U - iVar9 & 0xff) == uVar15))
          goto LAB_0002779e;
        }
        else {
          uVar8 = local_28 >> (0x34U - iVar9 & 0xff);
          if (uVar8 << (0x34U - iVar9 & 0xff) == local_28) {
LAB_0002779e:
            iVar7 = 2 - (uVar8 & 1);
          }
        }
      }
    }
    else {
      iVar7 = 2;
    }
  }
  if (((in_d0 & 0x7fffffff00000000) == 0 && local_30 == 0) && ((longlong)in_d1 < 0)) {
    if ((uStack_2c == 0 || iVar7 == 2) || (iVar7 != 1)) {
      FUN_000284f4(2);
      iVar6 = FUN_000283f8();
      return iVar6;
    }
    FUN_000284f4(2);
    iVar6 = FUN_000283f8();
    return iVar6;
  }
  uVar4 = (undefined4)(DAT_00027ad8 >> 0x20);
  uVar2 = (ulonglong)DAT_00027af0 >> 0x20;
  iVar13 = (int)DAT_00027af0;
  iVar9 = (int)DAT_00027af8;
  if (local_28 == 0) {
    if (uVar15 == DAT_00027ae4) {
      if (in_d0 == 0xbff0000000000000) {
        return iVar6;
      }
      if ((int)uVar14 < (int)DAT_00027ae0) {
        if ((longlong)in_d1 < 0) {
          return 0;
        }
      }
      else if (-1 < (longlong)in_d1) {
        return 0;
      }
      return (int)*(undefined8 *)(DAT_00027b00 + 0x2784a);
    }
    if (uVar15 == DAT_00027ae0) {
      if (-1 < (longlong)in_d1) {
        return local_30;
      }
      if ((in_d0 & 0x7fffffff00000000) == 0) {
        if (local_30 == 0) {
          return iVar13;
        }
        FUN_000284f4(2);
        iVar6 = FUN_00028470();
        return iVar6;
      }
      if (uVar14 == DAT_00027ae4) {
        if (local_30 == 0) {
          return iVar9;
        }
        return local_30;
      }
      if ((int)uVar14 < (int)DAT_00027ae4) {
        iVar6 = FUN_000266ec(iVar6,uVar4,local_30,uStack_2c);
        return iVar6;
      }
      return local_30;
    }
    if ((int)uVar14 < (int)DAT_00027ae4) {
      uVar26 = in_d0;
      if (uStack_24 == 0x40000000) goto LAB_000282a8;
      if ((uStack_24 == 0x3fe00000) && (-1 < (longlong)in_d0)) {
        iVar6 = FUN_000338e8(local_30,uStack_2c);
        return iVar6;
      }
    }
  }
  uVar23 = FUN_0002bb5c(local_30,uStack_2c);
  uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar3 = (undefined4)uVar23;
  uVar26 = CONCAT44(uStack_2c,uVar3) & 0x7fffffffffffffff;
  if (local_30 == 0) {
    if ((in_d0 & 0x7fffffff00000000) == 0) {
      if (iVar7 == 2 || uStack_2c == 0) {
        return iVar9;
      }
      if (iVar7 != 1) {
        return iVar9;
      }
      if ((longlong)in_d0 < 0) {
        return (int)DAT_00027b08;
      }
      return iVar9;
    }
    if (uVar14 == 0x7ff00000) {
      if ((0xffffffff < (longlong)in_d0) && (-1 < (longlong)in_d1)) {
        return iVar13;
      }
      if ((0xffffffff < (longlong)in_d0) && ((longlong)in_d1 < 0)) {
        return iVar9;
      }
      if (((longlong)in_d0 < 0) && (-1 < (longlong)in_d1)) {
        if (iVar7 == 1) {
          return (int)DAT_00027b10;
        }
        return iVar13;
      }
      if ((longlong)in_d0 < 0 && (longlong)in_d1 < 0) {
        if (iVar7 == 1) {
          return (int)DAT_00027b08;
        }
        return iVar9;
      }
    }
    else if (uVar14 == uVar5) {
      if ((-1 < (longlong)in_d0) || (iVar7 != 0)) {
        if (iVar7 == 2) {
          uVar4 = 1;
        }
        else {
          uVar4 = 0xffffffff;
        }
        iVar6 = FUN_000267ca(uVar4);
        return iVar6;
      }
      goto LAB_000279fe;
    }
  }
  if ((longlong)in_d0 < 0 && iVar7 == 0) {
LAB_000279fe:
    FUN_000284f4(1);
    uVar4 = (undefined4)((ulonglong)DAT_00028468 >> 0x20);
    iVar6 = FUN_000266ec((int)DAT_00028468,uVar4,(int)DAT_00028468,uVar4,unaff_r4,unaff_lr);
    return iVar6;
  }
  if ((longlong)in_d0 < 0 && iVar7 == 1) {
    uVar21 = DAT_00027b18;
  }
  if (DAT_00027b20 < (int)uVar15) {
    if (DAT_00027b24 < (int)uVar15) {
      if (DAT_00027b28 < (int)uVar14) {
        if ((int)uVar14 < (int)uVar5) goto LAB_00027a1e;
joined_r0x00027a2e:
        if (0 < (int)uStack_24) goto LAB_00027a30;
        goto LAB_00027a5e;
      }
    }
    else {
LAB_00027a1e:
      if (DAT_00027b28 <= (int)uVar14) {
        if ((int)uVar5 < (int)uVar14) goto joined_r0x00027a2e;
        uVar23 = FUN_000265fc(uVar3,uVar10,iVar6,uVar4);
        uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
        uVar3 = (undefined4)uVar23;
        uVar23 = FUN_00026608(uVar3,uVar10,(int)DAT_00027b30,(int)((ulonglong)DAT_00027b30 >> 0x20))
        ;
        uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)DAT_00027b38,
                              (int)((ulonglong)DAT_00027b38 >> 0x20));
        uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar3,uVar10);
        uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)DAT_00027b40,
                              (int)((ulonglong)DAT_00027b40 >> 0x20));
        uVar24 = FUN_00026608(uVar3,uVar10,uVar3,uVar10);
        uVar23 = FUN_00026608((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar23,
                              (int)((ulonglong)uVar23 >> 0x20));
        uVar24 = FUN_00026608(uVar3,uVar10,(int)DAT_00027f68,(int)((ulonglong)DAT_00027f68 >> 0x20))
        ;
        uVar20 = (undefined4)((ulonglong)uVar24 >> 0x20);
        uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)DAT_00027f70,
                              (int)((ulonglong)DAT_00027f70 >> 0x20));
        uVar25 = FUN_00026608(uVar3,uVar10,(int)DAT_00027f78,(int)((ulonglong)DAT_00027f78 >> 0x20))
        ;
        uVar23 = FUN_000265fc((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar23,
                              (int)((ulonglong)uVar23 >> 0x20));
        uVar3 = (undefined4)((ulonglong)uVar23 >> 0x20);
        FUN_000264ba((int)uVar24,uVar20,(int)uVar23,uVar3);
        uVar24 = FUN_000265fc(0,extraout_r1,(int)uVar24,uVar20);
        uVar23 = FUN_00026602((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar23,uVar3);
        uStack_a4 = extraout_r1;
        goto LAB_00027f2c;
      }
    }
    if ((longlong)in_d1 < 0) {
LAB_00027a30:
      FUN_000284f4(2);
      iVar6 = FUN_00028470();
      FUN_00026608((int)uVar21,(int)(uVar21 >> 0x20),iVar13,(int)uVar2);
      return iVar6;
    }
    goto LAB_00027a5e;
  }
  iVar7 = 0;
  if (uVar14 < 0x100000) {
    uVar26 = FUN_00026608(uVar3,uVar10,(int)DAT_00027f80,(int)((ulonglong)DAT_00027f80 >> 0x20));
    iVar7 = -0x35;
  }
  uVar5 = (uint)(uVar26 >> 0x20);
  local_88 = (undefined4)uVar26;
  iVar7 = iVar7 + ((int)uVar5 >> 0x14);
  iVar9 = iVar7 + -0x3ff;
  uVar5 = uVar5 & 0xfffff;
  uVar14 = uVar5 | 0x3ff00000;
  if (DAT_00027f88 < (int)uVar5) {
    if ((int)uVar5 < DAT_00027f8c) {
      iVar13 = 1;
    }
    else {
      iVar13 = 0;
      uVar14 = uVar14 - 0x100000;
      iVar9 = iVar7 + -0x3fe;
    }
  }
  else {
    iVar13 = 0;
  }
  uVar23 = *(undefined8 *)(DAT_00027f90 + 0x27c46 + iVar13 * 8);
  uVar11 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar19 = (undefined4)uVar23;
  uVar23 = FUN_000265fc(local_88,uVar14,uVar19,uVar11);
  uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar24 = FUN_000264ba(local_88,uVar14,uVar19,uVar11);
  uVar24 = FUN_000266ec(iVar6,uVar4,(int)uVar24,(int)((ulonglong)uVar24 >> 0x20));
  uVar20 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar25 = FUN_00026608((int)uVar23,uVar10,(int)uVar24,uVar20);
  uVar12 = (undefined4)((ulonglong)uVar25 >> 0x20);
  uVar3 = (undefined4)uVar25;
  iVar7 = ((int)uVar14 >> 1 | 0x20000000U) + iVar13 * 0x40000 + 0x80000;
  local_a0 = (undefined4)*(undefined8 *)(DAT_00027f94 + 0x27ca0);
  uVar25 = FUN_000265fc(local_a0,iVar7,uVar19,uVar11);
  uVar25 = FUN_00026602((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),local_88,uVar14);
  uVar25 = FUN_00026608(0,uVar12,(int)uVar25,(int)((ulonglong)uVar25 >> 0x20));
  uVar27 = FUN_00026608(0,uVar12,local_a0,iVar7);
  uVar23 = FUN_00026602((int)uVar27,(int)((ulonglong)uVar27 >> 0x20),(int)uVar23,uVar10);
  uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar25,
                        (int)((ulonglong)uVar25 >> 0x20));
  uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar24,uVar20);
  uVar20 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar24 = FUN_00026608(uVar3,uVar12,uVar3,uVar12);
  uVar11 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar10 = (undefined4)uVar24;
  uVar19 = FUN_00028300(uVar10,DAT_00027f98 + 0x27d3e,6);
  uVar24 = FUN_00026608(uVar10,uVar11,uVar10,uVar11);
  uVar24 = FUN_00026608((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),uVar19,extraout_s1);
  uVar25 = FUN_000264ba(0,uVar12,uVar3,uVar12);
  uVar25 = FUN_00026608((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar23,uVar20);
  uVar24 = FUN_000264ba((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar24,
                        (int)((ulonglong)uVar24 >> 0x20));
  uVar10 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar25 = FUN_00026608(0,uVar12,0,uVar12);
  uVar11 = (undefined4)((ulonglong)uVar25 >> 0x20);
  uVar19 = (undefined4)((ulonglong)DAT_00027fa0 >> 0x20);
  uVar22 = (undefined4)DAT_00027fa0;
  uVar27 = FUN_000264ba((int)uVar25,uVar11,uVar22,uVar19);
  FUN_000264ba((int)uVar27,(int)((ulonglong)uVar27 >> 0x20),(int)uVar24,uVar10);
  uVar27 = FUN_000265fc(0,extraout_r1_00,uVar22,uVar19);
  uVar25 = FUN_000265fc((int)uVar27,(int)((ulonglong)uVar27 >> 0x20),(int)uVar25,uVar11);
  uVar24 = FUN_00026602((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar24,uVar10);
  uVar25 = FUN_00026608(0,uVar12,0,extraout_r1_00);
  uVar10 = (undefined4)((ulonglong)uVar25 >> 0x20);
  uVar24 = FUN_00026608((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),uVar3,uVar12);
  uVar23 = FUN_00026608((int)uVar23,uVar20,0,extraout_r1_00);
  uVar23 = FUN_000264ba((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar24,
                        (int)((ulonglong)uVar24 >> 0x20));
  uVar3 = (undefined4)((ulonglong)uVar23 >> 0x20);
  FUN_000264ba((int)uVar25,uVar10,(int)uVar23,uVar3);
  uVar24 = FUN_000265fc(0,extraout_r1_01,(int)uVar25,uVar10);
  uVar23 = FUN_00026602((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar23,uVar3);
  uVar24 = FUN_00026608(0,extraout_r1_01,(int)DAT_00027fa8,(int)((ulonglong)DAT_00027fa8 >> 0x20));
  uVar3 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar23 = FUN_00026608((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)DAT_00027fb0,
                        (int)((ulonglong)DAT_00027fb0 >> 0x20));
  uVar25 = FUN_00026608(0,extraout_r1_01,(int)DAT_00027fb8,(int)((ulonglong)DAT_00027fb8 >> 0x20));
  uVar25 = FUN_000264ba((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar23,
                        (int)((ulonglong)uVar23 >> 0x20));
  uVar23 = *(undefined8 *)(DAT_00027fc0 + 0x27ea2 + iVar13 * 8);
  uVar25 = FUN_000264ba((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar23,
                        (int)((ulonglong)uVar23 >> 0x20));
  uVar10 = (undefined4)((ulonglong)uVar25 >> 0x20);
  uVar27 = FUN_000267ca(iVar9);
  uVar20 = (undefined4)((ulonglong)uVar27 >> 0x20);
  uVar28 = FUN_000264ba((int)uVar24,uVar3,(int)uVar25,uVar10);
  uVar23 = *(undefined8 *)(DAT_00027fc4 + 0x27ed8 + iVar13 * 8);
  uVar12 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar11 = (undefined4)uVar23;
  uVar23 = FUN_000264ba((int)uVar28,(int)((ulonglong)uVar28 >> 0x20),uVar11,uVar12);
  FUN_000264ba((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar27,uVar20);
  uVar23 = FUN_000265fc(0,extraout_r1_02,(int)uVar27,uVar20);
  uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar11,uVar12);
  uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar24,uVar3);
  uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar25,uVar10);
  uStack_a4 = extraout_r1_02;
LAB_00027f2c:
  lVar29 = (ulonglong)uStack_24 << 0x20;
  uVar23 = FUN_00026608(local_28,uStack_24,(int)uVar23,(int)((ulonglong)uVar23 >> 0x20),0,uStack_24)
  ;
  uVar24 = FUN_000265fc(local_28,uStack_24,(int)lVar29,(int)((ulonglong)lVar29 >> 0x20));
  uVar24 = FUN_00026608((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),0,uStack_a4);
  uVar23 = FUN_000264ba((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar23,
                        (int)((ulonglong)uVar23 >> 0x20));
  uVar20 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar3 = (undefined4)uVar23;
  uVar23 = FUN_00026608((int)lVar29,(int)((ulonglong)lVar29 >> 0x20),0,uStack_a4);
  uVar12 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar10 = (undefined4)uVar23;
  lVar29 = FUN_000264ba(uVar3,uVar20,uVar10,uVar12);
  uVar5 = (uint)((ulonglong)lVar29 >> 0x20);
  iVar7 = (int)lVar29;
  if ((int)uVar5 < (int)DAT_000282b0) {
    uVar18 = DAT_000282c0 <= (uVar5 & 0x7fffffff);
    if ((bool)uVar18) {
      bVar1 = DAT_000282c4 + uVar5 == 0;
      uVar16 = iVar7 == 0 && bVar1;
      if (iVar7 != 0 || !bVar1) {
LAB_00027a5e:
        FUN_000284f4(2);
        iVar6 = FUN_00028490();
        return iVar6;
      }
      uVar24 = FUN_000265fc(iVar7,uVar5,uVar10,uVar12);
      FUN_00026844((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),uVar3,uVar20);
      if (!(bool)uVar18 || (bool)uVar16) goto LAB_00027a5e;
    }
  }
  else {
    cVar17 = DAT_000282b0 <= uVar5;
    if (iVar7 != 0 || uVar5 != DAT_000282b0) {
LAB_00028044:
      FUN_000284f4(2);
      iVar6 = FUN_00028470();
      return iVar6;
    }
    uVar24 = FUN_000265fc(iVar7,uVar5,uVar10,uVar12);
    uVar25 = FUN_000264ba(uVar3,uVar20,(int)DAT_000282b8,(int)((ulonglong)DAT_000282b8 >> 0x20));
    FUN_00026844((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar24,
                 (int)((ulonglong)uVar24 >> 0x20));
    if (cVar17 == '\0') goto LAB_00028044;
  }
  uVar14 = 0;
  if (DAT_000282cc < (int)(uVar5 & 0x7fffffff)) {
    uVar5 = (0x100000U >> (DAT_000282c8 + ((int)(uVar5 & 0x7fffffff) >> 0x14) + 1U & 0xff)) + uVar5;
    uVar15 = ((uVar5 & 0x7fffffff) >> 0x14) - 0x3ff;
    uVar14 = (uVar5 & 0xfffff | 0x100000) >> (0x14 - uVar15 & 0xff);
    local_a0 = (undefined4)*(undefined8 *)(DAT_000282d0 + 0x280c8);
    if (lVar29 < 0) {
      uVar14 = -uVar14;
    }
    uVar23 = FUN_000265fc(uVar10,uVar12,local_a0,uVar5 & ~(DAT_000282d4 >> (uVar15 & 0xff)));
  }
  uStack_8c = (undefined4)((ulonglong)uVar23 >> 0x20);
  local_90 = (undefined4)uVar23;
  FUN_000264ba(uVar3,uVar20,local_90,uStack_8c);
  uVar23 = FUN_00026608(0,extraout_r1_03,(int)DAT_000282d8,(int)((ulonglong)DAT_000282d8 >> 0x20));
  uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar24 = FUN_00026608(0,extraout_r1_03,(int)DAT_000282e0,(int)((ulonglong)DAT_000282e0 >> 0x20));
  uVar25 = FUN_000265fc(0,extraout_r1_03,local_90,uStack_8c);
  uVar25 = FUN_00026602((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),uVar3,uVar20);
  uVar25 = FUN_00026608((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)DAT_000282e8,
                        (int)((ulonglong)DAT_000282e8 >> 0x20));
  uVar24 = FUN_000264ba((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar24,
                        (int)((ulonglong)uVar24 >> 0x20));
  uVar20 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar25 = FUN_000264ba((int)uVar23,uVar10,(int)uVar24,uVar20);
  uVar12 = (undefined4)((ulonglong)uVar25 >> 0x20);
  uVar3 = (undefined4)uVar25;
  uVar23 = FUN_000265fc(uVar3,uVar12,(int)uVar23,uVar10);
  uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),(int)uVar24,uVar20);
  uVar10 = (undefined4)((ulonglong)uVar23 >> 0x20);
  uVar24 = FUN_00026608(uVar3,uVar12,uVar3,uVar12);
  uVar20 = FUN_00028300((int)uVar24,DAT_000282f0 + 0x281d0,5);
  uVar24 = FUN_00026608(uVar20,extraout_s1_00,(int)uVar24,(int)((ulonglong)uVar24 >> 0x20));
  uVar24 = FUN_00026602((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),uVar3,uVar12);
  uVar20 = (undefined4)((ulonglong)uVar24 >> 0x20);
  uVar25 = FUN_00026608(uVar3,uVar12,(int)uVar23,uVar10);
  uVar23 = FUN_000264ba((int)uVar25,(int)((ulonglong)uVar25 >> 0x20),(int)uVar23,uVar10);
  uVar25 = FUN_000265fc((int)uVar24,uVar20,(int)DAT_000282f8,(int)((ulonglong)DAT_000282f8 >> 0x20))
  ;
  uVar24 = FUN_00026608(uVar3,uVar12,(int)uVar24,uVar20);
  uVar24 = FUN_000266ec((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar25,
                        (int)((ulonglong)uVar25 >> 0x20));
  uVar23 = FUN_000265fc((int)uVar24,(int)((ulonglong)uVar24 >> 0x20),(int)uVar23,
                        (int)((ulonglong)uVar23 >> 0x20));
  uVar23 = FUN_000265fc((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),uVar3,uVar12);
  uVar23 = FUN_00026602((int)uVar23,(int)((ulonglong)uVar23 >> 0x20),iVar6,uVar4);
  iVar7 = (int)((ulonglong)uVar23 >> 0x20);
  uVar4 = (undefined4)uVar23;
  iVar6 = iVar7 + uVar14 * 0x100000;
  in_d0 = CONCAT44(iVar6,uVar4);
  uVar26 = uVar21;
  if (iVar6 >> 0x14 < 1) {
    FUN_00026a44(uVar4,iVar7,uVar14);
    iVar6 = FUN_000271d0();
    if (iVar6 == 4) {
      FUN_00028490();
    }
    in_d0 = FUN_00026a44(uVar4,iVar7,uVar14);
  }
LAB_000282a8:
  iVar6 = FUN_00026608((int)uVar26,(int)(uVar26 >> 0x20),(int)in_d0,(int)(in_d0 >> 0x20));
  return iVar6;
}



/* 00028300  FUN_00028300 */

undefined4 FUN_00028300(undefined8 *param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 in_d0;
  undefined8 uVar5;
  undefined4 uVar6;
  
  uVar3 = param_2 - 1;
  uVar5 = param_1[uVar3];
  while( true ) {
    uVar4 = (undefined4)uVar5;
    uVar1 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if ((uVar3 & 0xfffffff9) == 0) break;
    uVar5 = FUN_00026608(uVar4,uVar1);
    uVar3 = uVar3 - 1;
    uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[uVar3],
                         (int)((ulonglong)param_1[uVar3] >> 0x20));
  }
  uVar6 = (undefined4)in_d0;
  uVar2 = (undefined4)((ulonglong)in_d0 >> 0x20);
  if (uVar3 != 2) {
    if (uVar3 != 4) {
      if (uVar3 != 6) {
        return uVar4;
      }
      uVar5 = FUN_00026608(uVar4,uVar1,uVar6,uVar2);
      uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[5],
                           (int)((ulonglong)param_1[5] >> 0x20));
      uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar6,uVar2);
      uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[4],
                           (int)((ulonglong)param_1[4] >> 0x20));
    }
    uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar6,uVar2);
    uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[3],
                         (int)((ulonglong)param_1[3] >> 0x20));
    uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar6,uVar2);
    uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[2],
                         (int)((ulonglong)param_1[2] >> 0x20));
  }
  uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar6,uVar2);
  uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)param_1[1],
                       (int)((ulonglong)param_1[1] >> 0x20));
  uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar6,uVar2);
  uVar1 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)*param_1,
                       (int)((ulonglong)*param_1 >> 0x20));
  return uVar1;
}



/* 000283f8  FUN_000283f8 */

undefined4 FUN_000283f8(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_000266ec((int)DAT_00028420,(int)((ulonglong)DAT_00028420 >> 0x20),(int)DAT_00028418,
                       (int)((ulonglong)DAT_00028418 >> 0x20));
  return uVar1;
}



/* 00028470  FUN_00028470 */

undefined4 FUN_00028470(void)

{
  undefined4 uVar1;
  
  uVar1 = (undefined4)((ulonglong)DAT_00028488 >> 0x20);
  uVar1 = FUN_00026608((int)DAT_00028488,uVar1,(int)DAT_00028488,uVar1);
  return uVar1;
}



/* 00028490  FUN_00028490 */

undefined4 FUN_00028490(void)

{
  undefined4 uVar1;
  
  uVar1 = (undefined4)((ulonglong)DAT_000284a8 >> 0x20);
  uVar1 = FUN_00026608((int)DAT_000284a8,uVar1,(int)DAT_000284a8,uVar1);
  return uVar1;
}



/* 000284c0  startup_zero_region */

void startup_zero_region(undefined4 param_1,undefined4 *param_2,int param_3)

{
  for (; param_3 != 0; param_3 = param_3 + -4) {
    *param_2 = 0;
    param_2 = param_2 + 1;
  }
  return;
}



/* 000284d0  FUN_000284d0 */

undefined4 FUN_000284d0(uint param_1)

{
  uint uVar1;
  
  if ((int)param_1 < 0x20) {
    uVar1 = 1 << (param_1 & 0xff) & DAT_000284f0;
  }
  else {
    if (0x3f < (int)param_1) {
      return 1;
    }
    uVar1 = 1 << (param_1 - 0x20 & 0xff);
  }
  if (uVar1 == 0) {
    return 0;
  }
  return 1;
}



/* 000284f4  FUN_000284f4 */

void FUN_000284f4(undefined4 param_1)

{
  *DAT_000284fc = param_1;
  return;
}



/* 00028500  FUN_00028500 */

int FUN_00028500(byte *param_1,uint *param_2,undefined4 param_3,code *param_4)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char extraout_r1;
  int *piVar6;
  uint uVar7;
  uint uVar8;
  byte *pbVar9;
  int iVar10;
  uint *puVar11;
  uint uVar12;
  uint uVar13;
  undefined1 *puVar14;
  bool bVar15;
  undefined1 local_60;
  undefined1 local_5f;
  undefined1 local_41;
  int local_40;
  undefined1 local_3c [4];
  int local_38;
  byte *pbStack_34;
  uint *puStack_30;
  undefined4 local_2c;
  code *pcStack_28;
  
  pcStack_28 = param_4;
  local_2c = param_3;
  puStack_30 = param_2;
  pbStack_34 = param_1;
  iVar10 = 0;
  do {
    while( true ) {
      bVar1 = *param_1;
      if (bVar1 == 0) {
        return iVar10;
      }
      if (bVar1 == 0x25) break;
      (*pcStack_28)(bVar1,local_2c);
      param_1 = param_1 + 1;
      iVar10 = iVar10 + 1;
    }
    uVar8 = 0;
    uVar12 = 0;
    uVar13 = 0;
    while( true ) {
      pbVar9 = param_1 + 1;
      uVar2 = 1 << (*pbVar9 - 0x20 & 0xff);
      if ((uVar2 & DAT_000287ec) == 0) break;
      uVar8 = uVar8 | uVar2;
      param_1 = pbVar9;
    }
    if (*pbVar9 == 0x2a) {
      puVar11 = param_2 + 1;
      uVar12 = *param_2;
      if ((int)uVar12 < 0) {
        uVar8 = uVar8 | 0x2000;
        uVar12 = -uVar12;
      }
      uVar8 = uVar8 | 2;
      pbVar9 = param_1 + 2;
    }
    else {
      while( true ) {
        puVar11 = param_2;
        if (9 < *pbVar9 - 0x30) break;
        uVar8 = uVar8 | 2;
        uVar12 = (uint)*pbVar9 + uVar12 * 10 + -0x30;
        pbVar9 = pbVar9 + 1;
      }
    }
    param_1 = pbVar9;
    param_2 = puVar11;
    if (*pbVar9 == 0x2e) {
      param_1 = pbVar9 + 1;
      uVar8 = uVar8 | 4;
      if (*param_1 == 0x2a) {
        param_2 = puVar11 + 1;
        uVar13 = *puVar11;
        param_1 = pbVar9 + 2;
      }
      else {
        for (; *param_1 - 0x30 < 10; param_1 = param_1 + 1) {
          uVar13 = (uint)*param_1 + uVar13 * 10 + -0x30;
        }
      }
    }
    bVar1 = *param_1;
    if (bVar1 == 0x6c) {
      uVar8 = uVar8 | 0x100000;
LAB_000285ec:
      if (param_1[1] == bVar1) {
        uVar8 = uVar8 + 0x100000;
        param_1 = param_1 + 1;
      }
LAB_000285f8:
      param_1 = param_1 + 1;
    }
    else {
      if (bVar1 < 0x6d) {
        if (bVar1 != 0x4c) {
          if (bVar1 == 0x68) {
            uVar8 = uVar8 | 0x300000;
            goto LAB_000285ec;
          }
          if (bVar1 != 0x6a) goto LAB_000285fa;
          uVar8 = uVar8 | 0x200000;
        }
        goto LAB_000285f8;
      }
      if ((bVar1 == 0x74) || (bVar1 == 0x7a)) goto LAB_000285f8;
    }
LAB_000285fa:
    bVar1 = *param_1;
    if (bVar1 == 0x69) {
LAB_000286cc:
      uVar2 = *param_2;
      uVar7 = (uVar8 & 0x7fffff) >> 0x14;
      if (uVar7 == 3) {
        uVar2 = (uint)(short)uVar2;
      }
      if (uVar7 == 4) {
        uVar2 = (uint)(char)uVar2;
      }
      if ((int)uVar2 < 0) {
        uVar2 = -uVar2;
        local_3c[0] = 0x2d;
      }
      else if ((int)(uVar8 << 0x14) < 0) {
        local_3c[0] = 0x2b;
      }
      else {
        if ((uVar8 & 1) == 0) goto LAB_00028724;
        local_3c[0] = 0x20;
      }
      local_40 = 1;
LAB_00028706:
      piVar6 = &local_40;
      while (uVar2 != 0) {
        uVar2 = FUN_000268ac(uVar2,10);
        piVar6 = (int *)((int)piVar6 + -1);
        *(char *)piVar6 = extraout_r1 + '0';
      }
      puVar14 = local_3c + (-4 - (int)piVar6);
      if ((int)(uVar8 << 0x1d) < 0) {
        uVar8 = uVar8 & 0xfffeffff;
      }
      else {
        uVar13 = 1;
      }
      if ((int)puVar14 < (int)uVar13) {
        iVar4 = uVar13 - (int)puVar14;
      }
      else {
        iVar4 = 0;
      }
      local_38 = uVar12 - (int)(puVar14 + local_40 + iVar4);
      if (-1 < (int)(uVar8 << 0xf)) {
        iVar5 = FUN_00028814(uVar12 - (int)(puVar14 + local_40 + iVar4),uVar8,local_2c,pcStack_28);
        iVar10 = iVar10 + iVar5;
      }
      for (iVar5 = 0; iVar5 < local_40; iVar5 = iVar5 + 1) {
        (*pcStack_28)(local_3c[iVar5],local_2c);
        iVar10 = iVar10 + 1;
      }
      if ((int)(uVar8 << 0xf) < 0) {
        iVar5 = FUN_00028814(local_38,uVar8,local_2c,pcStack_28);
        iVar10 = iVar10 + iVar5;
      }
      for (; 0 < iVar4; iVar4 = iVar4 + -1) {
        (*pcStack_28)(0x30,local_2c);
        iVar10 = iVar10 + 1;
      }
      for (; 0 < (int)puVar14; puVar14 = puVar14 + -1) {
        (*pcStack_28)((char)*piVar6,local_2c);
        iVar10 = iVar10 + 1;
        piVar6 = (int *)((int)piVar6 + 1);
      }
      iVar4 = local_38;
LAB_000287de:
      param_2 = param_2 + 1;
      iVar4 = FUN_000287f0(iVar4,uVar8,local_2c,pcStack_28);
      iVar10 = iVar10 + iVar4;
    }
    else if (bVar1 < 0x6a) {
      if (bVar1 == 0) {
        return iVar10;
      }
      if (bVar1 == 99) {
        local_60 = (char)*param_2;
        local_5f = 0;
        iVar4 = 1;
        puVar14 = &local_60;
LAB_00028676:
        iVar5 = 0;
        if ((int)(uVar8 << 0x1d) < 0) {
          for (; (iVar5 < (int)uVar13 && ((iVar5 < iVar4 || (puVar14[iVar5] != '\0'))));
              iVar5 = iVar5 + 1) {
          }
        }
        else {
          for (; (iVar5 < iVar4 || (puVar14[iVar5] != '\0')); iVar5 = iVar5 + 1) {
          }
        }
        iVar4 = uVar12 - iVar5;
        iVar3 = FUN_00028814(iVar4,uVar8,local_2c,pcStack_28);
        iVar10 = iVar3 + iVar10 + iVar5;
        while (bVar15 = iVar5 != 0, iVar5 = iVar5 + -1, bVar15) {
          (*pcStack_28)(*puVar14,local_2c);
          puVar14 = puVar14 + 1;
        }
        goto LAB_000287de;
      }
      if (bVar1 == 100) goto LAB_000286cc;
LAB_0002861c:
      (*pcStack_28)(bVar1,local_2c);
      iVar10 = iVar10 + 1;
    }
    else {
      if (bVar1 != 0x6e) {
        if (bVar1 == 0x73) {
          puVar14 = (undefined1 *)*param_2;
          iVar4 = -1;
          goto LAB_00028676;
        }
        if (bVar1 != 0x75) goto LAB_0002861c;
        uVar2 = *param_2;
        uVar7 = (uVar8 & 0x7fffff) >> 0x14;
        if (uVar7 == 3) {
          uVar2 = uVar2 & 0xffff;
        }
        if (uVar7 == 4) {
          uVar2 = uVar2 & 0xff;
        }
LAB_00028724:
        local_40 = 0;
        goto LAB_00028706;
      }
      uVar12 = (uVar8 & 0x7fffff) >> 0x14;
      if (uVar12 == 2) {
        piVar6 = (int *)*param_2;
        *piVar6 = iVar10;
        piVar6[1] = iVar10 >> 0x1f;
      }
      else if (uVar12 == 3) {
        *(short *)*param_2 = (short)iVar10;
      }
      else if (uVar12 == 4) {
        *(char *)*param_2 = (char)iVar10;
      }
      else {
        *(int *)*param_2 = iVar10;
      }
      param_2 = param_2 + 1;
    }
    param_1 = param_1 + 1;
  } while( true );
}



/* 000287f0  FUN_000287f0 */

int FUN_000287f0(int param_1,int param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 << 0x12 < 0) {
    while (param_1 = param_1 + -1, -1 < param_1) {
      (*param_4)(0x20,param_3);
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}



/* 00028814  FUN_00028814 */

int FUN_00028814(int param_1,int param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = 0;
  if (param_2 << 0xf < 0) {
    uVar2 = 0x30;
  }
  else {
    uVar2 = 0x20;
  }
  if (-1 < param_2 << 0x12) {
    while (param_1 = param_1 + -1, -1 < param_1) {
      (*param_4)(uVar2,param_3);
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}



/* 00028842  FUN_00028842 */

void FUN_00028842(undefined1 param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)*param_2;
  *param_2 = puVar1 + 1;
  *puVar1 = param_1;
  return;
}



/* 0002884c  FUN_0002884c */

undefined4 FUN_0002884c(uint param_1)

{
  if ((param_1 & 3) == 0) {
    return 1;
  }
  return 0;
}



/* 00028858  FUN_00028858 */

undefined4 FUN_00028858(int param_1,uint param_2,int param_3)

{
  if ((param_2 < *(uint *)(param_1 + 0xc)) || (*(uint *)(param_1 + 0x10) < (param_2 + param_3) - 1))
  {
    return 0;
  }
  return 1;
}



/* 00028870  FUN_00028870 */

void FUN_00028870(void)

{
  int iVar1;
  undefined1 local_f0 [3];
  undefined1 local_ed;
  undefined2 local_e0;
  undefined4 *local_dc;
  undefined1 auStack_b4 [36];
  undefined2 *local_90;
  ushort local_78 [2];
  ushort local_74 [2];
  byte local_70 [4];
  undefined2 local_6c [2];
  ushort local_68;
  undefined1 *local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  int local_58;
  uint local_54;
  int local_50;
  uint local_4c;
  undefined1 local_48 [8];
  undefined4 local_40;
  undefined2 local_3c;
  undefined1 local_34;
  undefined1 local_33;
  undefined1 auStack_30 [36];
  
  local_78[0] = 0x1f;
  local_74[0] = 0x1f;
  local_70[0] = 0;
  FUN_000305fc(auStack_30,local_70);
  clear_bytes(local_f0,0x3c);
  local_60 = *(undefined4 *)(DAT_00028950 + 8);
  uStack_5c = *(undefined4 *)(DAT_00028950 + 0xc);
  local_dc = &local_60;
  local_f0[0] = 2;
  local_e0 = 2;
  local_ed = 5;
  iVar1 = FUN_00029a6a(local_f0,DAT_00028954,local_78);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  clear_bytes(auStack_b4,0x3c);
  local_6c[0] = 0xffff;
  local_64 = auStack_30;
  local_68 = (ushort)local_70[0];
  local_90 = local_6c;
  iVar1 = FUN_00029a6a(auStack_b4,DAT_00028954 + 0x1f,local_74);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  *DAT_00028958 = 0xff;
  local_58 = DAT_00028954;
  local_54 = (uint)local_78[0];
  local_50 = DAT_00028954 + 0x1f;
  local_4c = (uint)local_74[0];
  clear_bytes(local_48,0x18);
  local_33 = 1;
  local_48[0] = 1;
  local_40 = 200;
  local_3c = 10000;
  local_34 = 0;
  software_interrupt(0x72);
  if (DAT_00028958 != (undefined1 *)0x0) {
    FUN_00029390(DAT_00028958,&local_58,local_48);
  }
  return;
}



/* 0002895c  FUN_0002895c */

undefined8 FUN_0002895c(byte *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)param_1[1];
  uVar1 = (uint)*param_1;
  software_interrupt(0xc2);
  if (uVar1 == 0) {
    uVar2 = (uint)*(ushort *)(param_1 + 6);
    uVar1 = (uint)*param_1;
    software_interrupt(0xd3);
    if (uVar1 == 0) {
      uVar2 = (uint)param_1[3];
      uVar1 = (uint)*param_1;
      software_interrupt(0xcd);
      if (((uVar1 == 0) && (uVar2 = (uint)param_1[2] << 0x1f, uVar2 == 0)) &&
         (uVar2 = (uint)*(ushort *)(param_1 + 8), uVar2 != 0)) {
        uVar1 = (uint)*param_1;
        software_interrupt(0xd1);
      }
    }
  }
  return CONCAT44(uVar2,uVar1);
}



/* 00028998  FUN_00028998 */

void FUN_00028998(undefined2 *param_1,undefined2 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  *(undefined1 *)(param_2 + 2) = *(undefined1 *)(param_1 + 2);
  *(undefined1 *)((int)param_2 + 5) = *(undefined1 *)((int)param_1 + 5);
  *(undefined1 *)(param_2 + 3) = *(undefined1 *)(param_1 + 3);
  return;
}



/* 000289ae  FUN_000289ae */

void FUN_000289ae(int param_1,undefined1 *param_2)

{
  undefined2 uVar1;
  
  FUN_00026488(param_1,2,0xff);
  *(undefined1 *)(param_1 + 2) = *param_2;
  uVar1 = *(undefined2 *)(param_2 + 4);
  *(char *)(param_1 + 5) = (char)uVar1;
  *(char *)(param_1 + 6) = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_2 + 2);
  *(char *)(param_1 + 3) = (char)uVar1;
  *(char *)(param_1 + 4) = (char)((ushort)uVar1 >> 8);
  return;
}



/* 000289d2  FUN_000289d2 */

void FUN_000289d2(undefined1 *param_1,undefined1 *param_2)

{
  undefined4 uVar1;
  
  *param_1 = 0xff;
  param_1[1] = *param_2;
  param_1[2] = param_2[1];
  uVar1 = *(undefined4 *)(param_2 + 4);
  param_1[3] = (char)uVar1;
  param_1[4] = (char)((uint)uVar1 >> 8);
  param_1[5] = (char)((uint)uVar1 >> 0x10);
  param_1[6] = (char)((uint)uVar1 >> 0x18);
  return;
}



/* 000289f0  FUN_000289f0 */

void FUN_000289f0(int param_1,int param_2)

{
  FUN_00026488(param_1,1,0xff);
  *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_2 + 3);
  *(undefined1 *)(param_1 + 5) = *(undefined1 *)(param_2 + 7);
  *(undefined1 *)(param_1 + 6) = *(undefined1 *)(param_2 + 8);
  *(undefined2 *)(param_1 + 2) = *(undefined2 *)(param_2 + 4);
  *(undefined1 *)(param_1 + 4) = *(undefined1 *)(param_2 + 6);
  return;
}



/* 00028a14  FUN_00028a14 */

void FUN_00028a14(undefined1 *param_1,int param_2)

{
  undefined4 uVar1;
  
  *param_1 = 0xff;
  param_1[1] = *(byte *)(param_2 + 1) & 0xf | *(byte *)(param_2 + 1) & 0x30 |
               *(byte *)(param_2 + 1) & 0xc0;
  param_1[2] = *(undefined1 *)(param_2 + 2);
  uVar1 = *(undefined4 *)(param_2 + 4);
  param_1[3] = (char)uVar1;
  param_1[4] = (char)((uint)uVar1 >> 8);
  param_1[5] = (char)((uint)uVar1 >> 0x10);
  param_1[6] = (char)((uint)uVar1 >> 0x18);
  return;
}



/* 00028b44  FUN_00028b44 */

void FUN_00028b44(void)

{
  return;
}



/* 00028b46  FUN_00028b46 */

void FUN_00028b46(int param_1,int param_2)

{
  FUN_00026488(param_1,4,0xff);
  *(undefined1 *)(param_1 + 4) = *(undefined1 *)(param_2 + 4);
  *(char *)(param_1 + 5) = (char)((ushort)*(undefined2 *)(param_2 + 4) >> 8);
  *(undefined1 *)(param_1 + 6) = *(undefined1 *)(param_2 + 6);
  return;
}



/* 00028b64  FUN_00028b64 */

void FUN_00028b64(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  param_2[3] = param_1[3];
  param_2[4] = param_1[4];
  param_2[5] = param_1[5];
  param_2[6] = param_1[6];
  return;
}



/* 00028b82  FUN_00028b82 */

void FUN_00028b82(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[3];
  param_1[4] = param_2[4];
  param_1[5] = param_2[5];
  param_1[6] = param_2[6];
  return;
}



/* 00028ba0  FUN_00028ba0 */

void FUN_00028ba0(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[3];
  param_1[4] = param_2[4];
  param_1[5] = (char)((ushort)*(undefined2 *)(param_2 + 4) >> 8);
  param_1[6] = param_2[6];
  return;
}



/* 00028bc0  FUN_00028bc0 */

void FUN_00028bc0(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  return;
}



/* 00028bca  FUN_00028bca */

void FUN_00028bca(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = 0;
  *(undefined4 *)(param_1 + 2) = 0;
  param_1[6] = 0;
  return;
}



/* 00028bda  FUN_00028bda */

void FUN_00028bda(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  param_2[3] = param_1[3];
  *(undefined2 *)(param_2 + 4) = *(undefined2 *)(param_1 + 4);
  param_2[6] = param_1[6];
  return;
}



/* 00028bf4  FUN_00028bf4 */

void FUN_00028bf4(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  param_2[3] = param_1[3];
  param_2[4] = param_1[4];
  param_2[5] = param_1[5];
  param_2[6] = param_1[6];
  return;
}



/* 00028c12  FUN_00028c12 */

void FUN_00028c12(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[3];
  param_1[4] = param_2[4];
  param_1[5] = param_2[5];
  param_1[6] = param_2[6];
  return;
}



/* 00028c30  FUN_00028c30 */

void FUN_00028c30(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = *param_1;
  *(undefined2 *)(param_2 + 2) = *(undefined2 *)(param_1 + 2);
  param_2[4] = param_1[4];
  param_2[5] = param_1[5];
  param_2[6] = param_1[6];
  return;
}



/* 00028c46  FUN_00028c46 */

void FUN_00028c46(undefined1 *param_1,undefined1 *param_2)

{
  undefined2 uVar1;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  uVar1 = *(undefined2 *)(param_2 + 2);
  param_1[2] = (char)uVar1;
  param_1[3] = (char)((ushort)uVar1 >> 8);
  param_1[4] = param_2[4];
  param_1[5] = param_2[5];
  param_1[6] = param_2[6];
  return;
}



/* 00028c64  FUN_00028c64 */

undefined1 FUN_00028c64(undefined1 *param_1)

{
  if (param_1[2] == '\x03') {
    param_1[2] = 1;
    software_interrupt(0xc5);
    return *param_1;
  }
  return 0;
}



/* 00028d38  FUN_00028d38 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00028d38(undefined1 *param_1,undefined1 *param_2,int *param_3)

{
  uint3 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  *(int *)(param_1 + 8) = param_3[1];
  iVar8 = *param_3;
  *(int *)(param_1 + 4) = iVar8;
  *(undefined1 *)(iVar8 + 3) = 0;
  *(undefined1 *)(iVar8 + 1) = 1;
  param_1[1] = 0;
  param_1[2] = 0;
  puVar2 = DAT_00028b40;
  *param_1 = *param_2;
  uVar5 = *(undefined4 *)((int)puVar2 + 10);
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)((int)puVar2 + 6);
  local_18._0_2_ = (undefined2)uVar5;
  *(undefined2 *)(param_1 + 0x10) = (undefined2)local_18;
  local_18._2_1_ = (undefined1)((uint)uVar5 >> 0x10);
  param_1[0x12] = local_18._2_1_;
  uVar5 = puVar2[6];
  *(undefined4 *)(param_1 + 0x30) = puVar2[5];
  *(undefined4 *)(param_1 + 0x34) = uVar5;
  uVar5 = puVar2[8];
  *(undefined4 *)(param_1 + 0x48) = puVar2[7];
  *(undefined4 *)(param_1 + 0x4c) = uVar5;
  uVar5 = puVar2[10];
  *(undefined4 *)(param_1 + 0x60) = puVar2[9];
  *(undefined4 *)(param_1 + 100) = uVar5;
  local_1c = *puVar2;
  local_18 = puVar2[1];
  uVar4 = FUN_00030650();
  local_18 = CONCAT22(local_18._2_2_,uVar4);
  *(undefined4 *)(param_1 + 0x68) = local_1c;
  *(undefined2 *)(param_1 + 0x6c) = uVar4;
  uVar5 = _DAT_10001080;
  *(undefined4 *)(param_1 + 0x70) = puVar2[0xd];
  *(undefined4 *)(param_1 + 0x74) = uVar5;
  uVar5 = puVar2[0xc];
  *(undefined4 *)(param_1 + 0x58) = puVar2[0xb];
  *(undefined4 *)(param_1 + 0x5c) = uVar5;
  local_28 = puVar2[0x11];
  uStack_24 = puVar2[0x12];
  uStack_20 = puVar2[0x13];
  block_copy(param_1 + 0x78,&local_28,9);
  uVar6 = 0;
  do {
    local_1c = *(undefined4 *)((int)puVar2 + 0xd);
    uVar1 = *(uint3 *)((int)puVar2 + 0x11);
    local_18 = (uint)uVar1;
    uVar3 = local_18;
    *(undefined4 *)(param_1 + uVar6 * 7 + 0x13) = local_1c;
    local_18._0_2_ = (undefined2)uVar1;
    *(undefined2 *)(param_1 + uVar6 * 7 + 0x17) = (undefined2)local_18;
    local_18._2_1_ = (undefined1)(uVar1 >> 0x10);
    uVar7 = uVar6 + 1 & 0xff;
    param_1[uVar6 * 7 + 0x19] = local_18._2_1_;
    uVar6 = uVar7;
  } while (uVar7 < 4);
  local_18 = uVar3;
  FUN_0002895c(param_2);
  return;
}



/* 00028d4c  FUN_00028d4c */

ulonglong FUN_00028d4c(byte *param_1,uint param_2)

{
  if (param_1[2] == 0) {
    param_1[2] = 2;
    FUN_00028ff0(param_1);
    software_interrupt(0xc4);
    return (ulonglong)*param_1;
  }
  return (ulonglong)param_2 << 0x20;
}



/* 00028dc4  FUN_00028dc4 */

void FUN_00028dc4(int param_1,char *param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  int iVar6;
  
  iVar6 = *(int *)(param_1 + 4);
  cVar1 = *(char *)(iVar6 + 1);
  if (*(char *)(iVar6 + 3) < '\x01') {
    *(undefined1 *)(iVar6 + 1) = 0x46;
  }
  else {
    *(char *)(iVar6 + 3) = *(char *)(iVar6 + 3) + -1;
  }
  *param_2 = cVar1;
  iVar6 = DAT_00028e50;
  if (cVar1 == ' ') {
    FUN_00028bca(param_2 + 1,param_1 + 0x40);
  }
  else if (cVar1 == '\"') {
    FUN_00028c12(param_2 + 1,param_1 + 0x50);
  }
  else if (cVar1 == 'F') {
    bVar2 = *(byte *)(param_1 + 1);
    bVar3 = *(byte *)(DAT_00028e50 + 3);
    bVar4 = *(byte *)(DAT_00028e50 + 2);
    *(byte *)(DAT_00028e50 + 2) = bVar4 + 1;
    if ((bVar4 & 1) != 0) {
      *(byte *)(iVar6 + 3) = bVar3 + 1;
    }
    *(byte *)(param_1 + 0x58) = (bVar3 - bVar2 * (bVar3 / bVar2)) + '\x02';
    FUN_00028c46(param_2 + 1,param_1 + 0x58);
  }
  cVar5 = param_2[1];
  param_2[1] = *param_2;
  *param_2 = cVar5;
                    /* WARNING: Could not recover jumptable at 0x00028e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 8))(param_1,cVar1);
  return;
}



/* 00028e54  FUN_00028e54 */

ulonglong FUN_00028e54(byte *param_1,uint param_2)

{
  if (param_1[2] == 0) {
    param_1[2] = 2;
    FUN_0002901a(param_1);
    software_interrupt(0xc4);
    return (ulonglong)*param_1;
  }
  return (ulonglong)param_2 << 0x20;
}



/* 00028ee8  FUN_00028ee8 */

/* WARNING: Removing unreachable block (ram,0x00028f70) */
/* WARNING: Removing unreachable block (ram,0x00028f7c) */

uint FUN_00028ee8(uint param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  if ((*(byte *)(param_1 + 0x2c) == *param_2) && (bVar1 = *(byte *)(param_1 + 0x2d), bVar1 != 3)) {
    if (bVar1 < 4) {
      if (bVar1 == 1) {
        param_2[2] = 1;
        param_1 = (uint)*param_2;
        software_interrupt(0xc5);
      }
      else if ((bVar1 == 2) && (param_1 = (uint)*(byte *)(param_1 + 1), param_1 == 0x40)) {
        local_18 = 0;
        local_14 = 0;
        FUN_00028b82((int)&local_18 + 1,param_2 + 0xc);
        local_18._0_2_ = CONCAT11(1,param_2[0xc]);
        software_interrupt(199);
        uVar2 = 0;
        if (*param_2 != 0) {
          uVar2 = FUN_00029390(*param_2,8,&local_18);
        }
        return uVar2;
      }
    }
    else {
      if (bVar1 == 7) {
        software_interrupt(0xc3);
        if (*param_2 != 0) {
          FUN_00029390();
        }
        param_2[2] = 0;
        return 0;
      }
      if (bVar1 == 0x80) {
        param_2[2] = 3;
        bVar1 = *(byte *)(param_1 + 4);
        *(byte *)(param_1 + 4) = *(byte *)(param_1 + 3);
        *(byte *)(param_1 + 3) = bVar1;
        if (bVar1 == 0x22) {
          FUN_00028bf4(param_1 + 4,param_2 + 0x50);
        }
        else if (bVar1 < 0x23) {
          if (bVar1 == 1) {
            if (*(byte *)(param_1 + 4) - 2 < 4) {
              FUN_00028b64(param_1 + 4,param_2 + 0xc);
            }
          }
          else if (bVar1 == 0x12) {
            FUN_00028b44(param_1 + 4,param_2 + 0x38);
          }
          else if (bVar1 == 0x20) {
            FUN_00028bc0(param_1 + 4,param_2 + 0x40);
          }
        }
        else if (bVar1 == 0x46) {
          FUN_00028c30(param_1 + 4,param_2 + 0x58);
        }
                    /* WARNING: Could not recover jumptable at 0x00028ee6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar2 = (**(code **)(param_2 + 8))(param_2,bVar1);
        return uVar2;
      }
    }
  }
  return param_1;
}



/* 00028fa8  FUN_00028fa8 */

void FUN_00028fa8(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_10 = param_3;
  uStack_c = param_4;
  FUN_00033518(param_1,&uStack_10);
  cVar1 = *param_1;
  if ((int)((uint)(byte)param_1[0x32] << 0x18) < 0) {
    software_interrupt(200);
    if (cVar1 != '\0') {
      FUN_00029390(cVar1,8,&uStack_10);
    }
  }
  else {
    software_interrupt(199);
  }
  iVar2 = FUN_0002f128();
  if (iVar2 != 0) {
    enqueue_event(&uStack_10,8,DAT_00028fec);
  }
  if (cVar1 != '\0') {
    FUN_00029390();
  }
  return;
}



/* 00028ff0  FUN_00028ff0 */

void FUN_00028ff0(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_10 = param_3;
  uStack_c = param_4;
  FUN_000335b4(param_1,&uStack_10);
  if ((int)((uint)(byte)param_1[100] << 0x18) < 0) {
    software_interrupt(200);
  }
  else {
    software_interrupt(199);
  }
  if (*param_1 != '\0') {
    FUN_00029390(*param_1,8,&uStack_10);
  }
  return;
}



/* 0002901a  FUN_0002901a */

void FUN_0002901a(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_10 = param_3;
  uStack_c = param_4;
  FUN_00028dc4(param_1,&uStack_10);
  if (**(char **)(param_1 + 4) == '\0') {
    software_interrupt(199);
  }
  else {
    software_interrupt(200);
  }
  if (*param_1 != '\0') {
    FUN_00029390(*param_1,8,&uStack_10);
  }
  return;
}



/* 00029044  FUN_00029044 */

void FUN_00029044(undefined4 param_1)

{
  if ((code *)*DAT_00029054 == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0002904e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_00029054)(param_1,8);
  return;
}



/* 00029058  FUN_00029058 */

void FUN_00029058(void)

{
  software_interrupt(0xcc);
  return;
}



/* 00029064  FUN_00029064 */

void FUN_00029064(undefined4 param_1)

{
  *DAT_0002906c = param_1;
  return;
}



/* 0002912c  FUN_0002912c */

void FUN_0002912c(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[3];
  param_1[4] = param_2[4];
  param_1[5] = param_2[5];
  param_1[6] = param_2[6];
  return;
}



/* 0002914a  FUN_0002914a */

void FUN_0002914a(byte *param_1,byte *param_2)

{
  *param_2 = *param_2 & 0xfc | *param_1 & 3;
  return;
}



/* 00029156  FUN_00029156 */

void FUN_00029156(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  iVar2 = ((byte)param_2[3] & 0x3f) << 6;
  iVar1 = ((byte)param_2[4] & 0x3f) << 0xc;
  bVar3 = param_2[5];
  param_1[2] = param_2[2] & 0x3f | (byte)iVar2;
  param_1[3] = (byte)((uint)iVar2 >> 8) | (byte)((uint)iVar1 >> 8);
  param_1[4] = (byte)((uint)iVar1 >> 0x10) | (byte)(((uint)bVar3 << 0x12) >> 0x10);
  bVar3 = param_2[7];
  param_1[5] = param_2[6];
  param_1[6] = bVar3 & 0xf | (byte)(((uint)(bVar3 >> 4) << 0xc) >> 8);
  return;
}



/* 000291ce  FUN_000291ce */

void FUN_000291ce(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  iVar2 = ((byte)param_2[3] & 0x3f) << 6;
  iVar1 = ((byte)param_2[4] & 0x3f) << 0xc;
  bVar3 = param_2[5];
  param_1[2] = param_2[2] & 0x3f | (byte)iVar2;
  param_1[3] = (byte)((uint)iVar2 >> 8) | (byte)((uint)iVar1 >> 8);
  param_1[4] = (byte)((uint)iVar1 >> 0x10) | (byte)(((uint)bVar3 << 0x12) >> 0x10);
  bVar3 = param_2[7];
  param_1[5] = param_2[6];
  param_1[6] = bVar3 & 0xf | (byte)(((uint)(bVar3 >> 4) << 0xc) >> 8);
  return;
}



/* 00029246  FUN_00029246 */

undefined1 FUN_00029246(undefined1 *param_1)

{
  if (param_1[5] == '\x03') {
    param_1[5] = 1;
    software_interrupt(0xc5);
    return *param_1;
  }
  return 0;
}



/* 000292e0  FUN_000292e0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000292e0(undefined1 *param_1,undefined1 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined1 *)(*(int *)(param_1 + 8) + 1) = 0;
  param_1[5] = 0;
  puVar4 = (undefined1 *)*param_3;
  *(undefined1 **)(param_1 + 8) = puVar4;
  *(undefined4 *)(param_1 + 0xc) = param_3[1];
  *puVar4 = 0x50;
  *param_1 = *param_2;
  puVar1 = DAT_00029128;
  param_1[2] = 0;
  param_1[1] = 0;
  uVar3 = puVar1[5];
  *(undefined4 *)(param_1 + 0x10) = puVar1[4];
  local_18._0_2_ = (undefined2)uVar3;
  *(undefined2 *)(param_1 + 0x14) = (undefined2)local_18;
  local_18._2_1_ = (undefined1)((uint)uVar3 >> 0x10);
  param_1[0x16] = local_18._2_1_;
  uVar3 = *(undefined4 *)((int)puVar1 + 10);
  *(undefined4 *)(param_1 + 0x17) = *(undefined4 *)((int)puVar1 + 6);
  local_18._0_2_ = (undefined2)uVar3;
  *(undefined2 *)(param_1 + 0x1b) = (undefined2)local_18;
  local_18._2_1_ = (undefined1)((uint)uVar3 >> 0x10);
  param_1[0x1d] = local_18._2_1_;
  *(undefined4 *)(param_1 + 0x1e) = 0;
  *(undefined4 *)(param_1 + 0x22) = 0;
  *(undefined4 *)(param_1 + 0x26) = 0;
  *(undefined4 *)(param_1 + 0x2a) = 0;
  uVar3 = puVar1[7];
  *(undefined4 *)(param_1 + 0x2e) = puVar1[6];
  *(undefined4 *)(param_1 + 0x32) = uVar3;
  local_1c = *puVar1;
  local_18 = puVar1[1];
  uVar2 = FUN_00030650();
  local_18 = CONCAT22(local_18._2_2_,uVar2);
  *(undefined4 *)(param_1 + 0x36) = local_1c;
  *(undefined2 *)(param_1 + 0x3a) = uVar2;
  uVar3 = _DAT_10001080;
  *(undefined4 *)(param_1 + 0x3c) = puVar1[8];
  *(undefined4 *)(param_1 + 0x40) = uVar3;
  local_28 = puVar1[0xe];
  uStack_24 = puVar1[0xf];
  uStack_20 = puVar1[0x10];
  block_copy(param_1 + 0x44,&local_28,9);
  uVar3 = puVar1[0xb];
  *(undefined4 *)(param_1 + 0x50) = puVar1[10];
  *(undefined4 *)(param_1 + 0x54) = uVar3;
  FUN_0002895c(param_2);
  return;
}



/* 00029300  FUN_00029300 */

ulonglong FUN_00029300(byte *param_1,uint param_2)

{
  if (param_1[5] == 0) {
    param_1[5] = 2;
    FUN_00028fa8(param_1);
    software_interrupt(0xc4);
    return (ulonglong)*param_1;
  }
  return (ulonglong)param_2 << 0x20;
}



/* 0002931e  FUN_0002931e */

undefined8 FUN_0002931e(byte *param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  
  if ((param_1[1] == 0) && (param_1[2] == 0)) {
    return CONCAT44(param_2,7);
  }
  uVar2 = (uint)param_1[4];
  uVar1 = (uint)*param_1;
  software_interrupt(0xd7);
  if (uVar1 == 0) {
    uVar2 = (uint)*(ushort *)(param_1 + 6);
    uVar1 = (uint)*param_1;
    software_interrupt(0xd5);
    if (uVar1 == 0) {
      uVar2 = (uint)param_1[2];
      uVar1 = (uint)*param_1;
      software_interrupt(0xd6);
      if (uVar1 == 0) {
        uVar2 = (uint)param_1[1];
        uVar1 = (uint)*param_1;
        software_interrupt(0xda);
        if (uVar1 == 0) {
          uVar2 = (uint)param_1[3];
          uVar1 = (uint)*param_1;
          software_interrupt(0xd8);
        }
      }
    }
  }
  return CONCAT44(uVar2,uVar1);
}



/* 00029360  FUN_00029360 */

void FUN_00029360(void)

{
  disableIRQinterrupts();
  if ((*DAT_00029388 & 1) != 0) {
    software_bkpt(0);
  }
  DataSynchronizationBarrier(0xf);
  DAT_00029388[-0x39] = DAT_00029388[-0x39] & 0x700 | DAT_0002938c;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 00029390  FUN_00029390 */

void FUN_00029390(undefined4 param_1)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_10 = 0;
  local_c = 0;
  uStack_8 = param_1;
  FUN_00029360(0x4001,0,&local_10);
  return;
}



/* 000293a6  FUN_000293a6 */

undefined4 FUN_000293a6(int param_1)

{
  if (*(int *)(param_1 + 0xc) == *(int *)(param_1 + 8)) {
    return 5;
  }
  FUN_0002bd88();
  return 0;
}



/* 000293bc  FUN_000293bc */

undefined4 FUN_000293bc(int *param_1,int param_2,uint param_3)

{
  if (param_2 == 0) {
    return 0xe;
  }
  if ((param_3 == 0) || ((param_3 - 1 & param_3) != 0)) {
    return 9;
  }
  *param_1 = param_2;
  *(short *)(param_1 + 1) = (short)(param_3 - 1);
  param_1[2] = 0;
  param_1[3] = 0;
  return 0;
}



/* 000293dc  FUN_000293dc */

undefined4 FUN_000293dc(int param_1)

{
  if ((uint)*(ushort *)(param_1 + 4) < (uint)(*(int *)(param_1 + 0xc) - *(int *)(param_1 + 8))) {
    return 4;
  }
  FUN_0002bd9c();
  return 0;
}



/* 000293f6  FUN_000293f6 */

int FUN_000293f6(char *param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (*(int *)(param_1 + 4) <= iVar1) {
      return 0;
    }
    if ((*(char *)(*(int *)(param_1 + 8) + iVar1 * 8) == *param_1) &&
       (*(byte *)(*(int *)(param_1 + 8) + iVar1 * 8 + 1) == param_2)) break;
    iVar1 = iVar1 + 1;
  }
  return *(int *)(param_1 + 8) + iVar1 * 8;
}



/* 00029428  enqueue_event */

undefined4 enqueue_event(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint local_28;
  
  pcVar1 = DAT_000294c4;
  if (*(ushort *)(DAT_000294c4 + 2) < param_2) {
    uVar4 = 9;
  }
  else {
    local_28 = param_4 & 0xffffff00;
    FUN_000297fc(&local_28);
    if ((ushort)(byte)pcVar1[1] < *(ushort *)(pcVar1 + 4)) {
      cVar2 = pcVar1[1] + 1;
    }
    else {
      cVar2 = '\0';
    }
    if (cVar2 == *pcVar1) {
      FUN_00029844(local_28 & 0xff);
    }
    else {
      uVar5 = (uint)(byte)pcVar1[1];
      if ((ushort)(byte)pcVar1[1] < *(ushort *)(pcVar1 + 4)) {
        cVar2 = pcVar1[1] + 1;
      }
      else {
        cVar2 = '\0';
      }
      pcVar1[1] = cVar2;
      FUN_00029844(local_28 & 0xff);
      if (uVar5 != 0xffff) {
        iVar3 = *(int *)(pcVar1 + 8);
        *(undefined4 *)(iVar3 + uVar5 * 8) = param_3;
        if ((param_1 == 0) || (param_2 == 0)) {
          *(undefined2 *)(iVar3 + uVar5 * 8 + 4) = 0;
        }
        else {
          block_copy(uVar5 * *(ushort *)(pcVar1 + 2) + *(int *)(pcVar1 + 0xc),param_1,param_2);
          *(short *)(*(int *)(pcVar1 + 8) + uVar5 * 8 + 4) = (short)param_2;
        }
        return 0;
      }
    }
    uVar4 = 4;
  }
  return uVar4;
}



/* 000294c8  dispatch_scheduled_events */

void dispatch_scheduled_events(void)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  
  pbVar1 = DAT_00029504;
  while (pbVar1[1] != *pbVar1) {
    uVar3 = (uint)*pbVar1;
    (**(code **)(*(int *)(pbVar1 + 8) + uVar3 * 8))
              (uVar3 * *(ushort *)(pbVar1 + 2) + *(int *)(pbVar1 + 0xc),
               *(undefined2 *)(*(int *)(pbVar1 + 8) + uVar3 * 8 + 4));
    if ((ushort)*pbVar1 < *(ushort *)(pbVar1 + 4)) {
      bVar2 = *pbVar1 + 1;
    }
    else {
      bVar2 = 0;
    }
    *pbVar1 = bVar2;
  }
  return;
}



/* 00029508  init_event_queue */

undefined4 init_event_queue(undefined2 param_1,short param_2,uint param_3)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_00029530;
  if ((param_3 & 3) == 0) {
    *(uint *)(DAT_00029530 + 8) = param_3;
    *(uint *)(puVar1 + 0xc) = param_3 + (ushort)(param_2 * 8 + 8);
    puVar1[1] = 0;
    *puVar1 = 0;
    *(undefined2 *)(puVar1 + 2) = param_1;
    *(short *)(puVar1 + 4) = param_2;
    return 0;
  }
  return 7;
}



/* 00029534  app_callback_14 */

void app_callback_14(void)

{
  *(undefined4 *)(DAT_00029540 + 0x38) = *(undefined4 *)(DAT_00029540 + 0x3c);
  apply_selected_light_mode();
  return;
}



/* 00029544  app_callback_10 */

void app_callback_10(void)

{
  return;
}



/* 00029548  timer_create */

int timer_create(clockid_t __clock_id,sigevent *__evp,timer_t *__timerid)

{
  int iVar1;
  
  if (*(char *)(DAT_0002956c + 2) != '\0') {
    if ((__timerid == (timer_t *)0x0) || (__clock_id == 0)) {
      return 7;
    }
    iVar1 = *(int *)__clock_id;
    if (*(char *)(iVar1 + 0x10) == '\0') {
      *(undefined1 *)(iVar1 + 0x10) = 0;
      *(char *)(iVar1 + 0x11) = (char)__evp;
      *(timer_t **)(iVar1 + 0x14) = __timerid;
      return 0;
    }
  }
  return 8;
}



/* 00029570  FUN_00029570 */

undefined4 FUN_00029570(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  
  FUN_000333d8();
  puVar2 = DAT_000295bc;
  puVar1 = DAT_000295b8;
  *DAT_000295b8 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0x15;
  *(undefined4 *)(puVar2 + 4) = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  FUN_00027200(0x14);
  FUN_0002728a(0x14,6);
  FUN_0002723c(0x14);
  *DAT_000295c0 = 1;
  FUN_0002728a(0x11,6);
  *(undefined4 *)(puVar2 + 8) = DAT_000295c0[-1];
  return 0;
}



/* 000295c4  timer_start */

undefined4 timer_start(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  uint local_28;
  undefined4 local_24;
  
  iVar1 = DAT_0002964c;
  if ((*(char *)(DAT_0002964c + 2) != '\0') && (param_1 != 0)) {
    if (DAT_00029650 <= param_2 - 5U) {
      return 7;
    }
    if (*(int *)(param_1 + 0x14) != 0) {
      if (*(char *)(param_1 + 0x11) == '\x01') {
        iVar5 = param_2;
      }
      else {
        iVar5 = 0;
      }
      uVar4 = 0;
      local_28 = param_3 & 0xffffff00;
      local_24 = param_4;
      FUN_000297fc(&local_28);
      puVar3 = (undefined1 *)FUN_00034794(&local_24);
      if (puVar3 == (undefined1 *)0x0) {
        uVar4 = 4;
        FUN_00029844(local_28 & 0xff);
      }
      else {
        *puVar3 = 1;
        puVar2 = DAT_00029654;
        *(int *)(puVar3 + 4) = param_1;
        *(undefined4 *)(puVar3 + 8) = *puVar2;
        *(int *)(puVar3 + 0xc) = param_2;
        *(int *)(puVar3 + 0x10) = iVar5;
        *(uint *)(puVar3 + 0x14) = param_3;
        *(undefined1 *)(iVar1 + 1) = (undefined1)local_24;
        FUN_00029844(local_28 & 0xff);
        FUN_00027270(0x14);
      }
      return uVar4;
    }
  }
  return 8;
}



/* 00029658  timer_stop */

undefined4 timer_stop(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint local_18;
  undefined4 local_14;
  
  if (((*(char *)(DAT_00029674 + 2) == '\0') || (param_1 == 0)) || (*(int *)(param_1 + 0x14) == 0))
  {
    return 8;
  }
  *(undefined1 *)(param_1 + 0x10) = 0;
  uVar3 = 0;
  local_18 = param_3 & 0xffffff00;
  local_14 = param_4;
  FUN_000297fc(&local_18);
  puVar2 = (undefined1 *)FUN_00034794(&local_14);
  if (puVar2 == (undefined1 *)0x0) {
    uVar3 = 4;
    FUN_00029844(local_18 & 0xff);
  }
  else {
    *puVar2 = 2;
    iVar1 = DAT_00033ce8;
    *(int *)(puVar2 + 4) = param_1;
    *(undefined1 *)(iVar1 + 1) = (undefined1)local_14;
    FUN_00029844(local_18 & 0xff);
    FUN_00027270(0x14);
  }
  return uVar3;
}



/* 00029678  FUN_00029678 */

undefined4 FUN_00029678(void)

{
  int iVar1;
  byte *pbVar2;
  
  iVar1 = DAT_000296cc;
  pbVar2 = DAT_000296c8 + 0xc;
  if (*(char *)(DAT_000296cc + (uint)*DAT_000296c8) == '\0') {
    FUN_000321c4(pbVar2);
  }
  else {
    FUN_00032510(DAT_000296c8 + 4);
  }
  if (*(char *)(iVar1 + (uint)*DAT_000296c8) == '\0') {
    FUN_00032280(pbVar2);
  }
  else {
    FUN_000325e8(DAT_000296c8 + 4);
  }
  if (*(char *)(iVar1 + (uint)*DAT_000296c8) == '\0') {
    FUN_000322d0(pbVar2);
  }
  else {
    FUN_0003263c(DAT_000296c8 + 4);
  }
  return 0;
}



/* 000296d0  FUN_000296d0 */

undefined4 FUN_000296d0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = DAT_000296fc;
  cVar1 = *(char *)(DAT_000296fc + 2);
  uVar2 = FUN_000293a6(DAT_00029700,param_1);
  if (cVar1 != '\0') {
    *(undefined1 *)(iVar3 + 2) = 0;
    iVar3 = FUN_00030c30(iVar3 + 8,iVar3 + 1,1);
    if (iVar3 != 0) {
      FUN_00029390();
    }
  }
  return uVar2;
}



/* 00029704  uart_fifo_init */

int uart_fifo_init(int *param_1,undefined4 *param_2,undefined4 param_3,undefined1 param_4)

{
  int iVar1;
  int iVar2;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined1 local_24;
  undefined1 local_23;
  int local_20;
  undefined1 local_1c;
  
  iVar1 = DAT_00029798;
  *(undefined4 *)(DAT_00029798 + 4) = param_3;
  if (param_2 == (undefined4 *)0x0) {
    iVar2 = 7;
  }
  else {
    iVar2 = FUN_000293bc(DAT_0002979c,*param_2,*(undefined2 *)(param_2 + 1));
    if ((iVar2 == 0) &&
       (iVar2 = FUN_000293bc(DAT_0002979c + 0x10,param_2[2],*(undefined2 *)(param_2 + 3)),
       iVar2 == 0)) {
      block_copy(&local_38,DAT_000297a0,0x20);
      local_20 = param_1[5];
      local_24 = (char)param_1[4] != '\0';
      local_23 = 0;
      if (*(char *)((int)param_1 + 0x11) != '\0') {
        local_23 = 0xe;
      }
      local_30 = param_1[3];
      local_2c = param_1[2];
      local_34 = *param_1;
      local_38 = param_1[1];
      local_1c = param_4;
      iVar2 = FUN_00030bc8(DAT_00029798 + 8,&local_38,DAT_000297a4);
      if (iVar2 == 0) {
        *(undefined1 *)(iVar1 + 2) = 0;
        iVar2 = 0;
        if (*param_1 != -1) {
          iVar2 = FUN_00030c30(DAT_00029798 + 8,DAT_00029798 + 1,1);
        }
      }
    }
  }
  return iVar2;
}



/* 000297a8  FUN_000297a8 */

int FUN_000297a8(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_000293dc(DAT_000297f0,param_1);
  if (iVar1 == 0) {
    if (*(char *)(DAT_000297f8 + (uint)*DAT_000297f4) == '\0') {
      iVar2 = FUN_000322b0(DAT_000297f4 + 0xc);
    }
    else {
      iVar2 = FUN_00032620(DAT_000297f4 + 4);
    }
    if ((iVar2 == 0) && (iVar2 = FUN_000293a6(DAT_000297f0,DAT_000297f4 + -8), iVar2 == 0)) {
      iVar1 = FUN_00030c50(DAT_000297f4,DAT_000297f4 + -8,1);
    }
  }
  return iVar1;
}



/* 000297fc  FUN_000297fc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000297fc(undefined1 *param_1)

{
  bool bVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  
  puVar2 = DAT_0002983c;
  iVar4 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    iVar4 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (DAT_0002983c[2] == 0) {
    DAT_0002983c[2] = 1;
    uVar3 = DAT_00029840;
    *puVar2 = _DAT_e000e180 & DAT_00029840;
    _DAT_e000e180 = uVar3;
    puVar2[1] = _DAT_e000e184;
    _DAT_e000e184 = 0xffffffff;
    *param_1 = 0;
  }
  else {
    *param_1 = 1;
  }
  if (iVar4 == 0) {
    enableIRQinterrupts();
  }
  return;
}



/* 00029844  FUN_00029844 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00029844(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((DAT_00029874[2] != 0) && (param_1 == 0)) {
    iVar2 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      iVar2 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    _DAT_e000e100 = *DAT_00029874;
    _DAT_e000e104 = DAT_00029874[1];
    DAT_00029874[2] = 0;
    if (iVar2 == 0) {
      enableIRQinterrupts();
    }
  }
  return;
}



/* 00029878  FUN_00029878 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00029878(int *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  
  if (*param_2 != 0xffffffff) {
    _DAT_50000508 = 1 << (*param_2 & 0xff);
    FUN_00030fd6(*param_2);
  }
  if (param_2[1] != 0xffffffff) {
    FUN_00030f8a(param_2[1],0);
  }
  *(uint *)(*param_1 + 0x524) = param_2[6];
  *(uint *)(*param_1 + 0x56c) = (uint)(byte)(*(byte *)((int)param_2 + 0x15) | (byte)param_2[5]);
  uVar2 = *param_2;
  iVar1 = *param_1;
  *(uint *)(iVar1 + 0x514) = param_2[1];
  *(uint *)(iVar1 + 0x50c) = uVar2;
  if ((char)param_2[5] == '\x01') {
    if (param_2[2] != 0xffffffff) {
      FUN_00030f8a(param_2[2],0);
    }
    if (param_2[3] != 0xffffffff) {
      _DAT_50000508 = 1 << (param_2[3] & 0xff);
      FUN_00030fd6(param_2[3]);
    }
    uVar2 = param_2[2];
    iVar1 = *param_1;
    *(uint *)(iVar1 + 0x508) = param_2[3];
    *(uint *)(iVar1 + 0x510) = uVar2;
  }
  return;
}



/* 00029900  FUN_00029900 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00029900(int *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  
  if (*param_2 != 0xffffffff) {
    _DAT_50000508 = 1 << (*param_2 & 0xff);
    FUN_00030fea(*param_2);
  }
  if (param_2[1] != 0xffffffff) {
    FUN_00030f9c(param_2[1],0);
  }
  *(uint *)(*param_1 + 0x524) = param_2[6];
  *(uint *)(*param_1 + 0x56c) = (uint)(byte)(*(byte *)((int)param_2 + 0x15) | (byte)param_2[5]);
  uVar2 = param_2[1];
  iVar1 = *param_1;
  *(uint *)(iVar1 + 0x50c) = *param_2;
  *(uint *)(iVar1 + 0x514) = uVar2;
  if ((char)param_2[5] == '\x01') {
    if (param_2[2] != 0xffffffff) {
      FUN_00030f9c(param_2[2],0);
    }
    if (param_2[3] != 0xffffffff) {
      _DAT_50000508 = 1 << (param_2[3] & 0xff);
      FUN_00030fea(param_2[3]);
    }
    uVar2 = param_2[2];
    iVar1 = *param_1;
    *(uint *)(iVar1 + 0x508) = param_2[3];
    *(uint *)(iVar1 + 0x510) = uVar2;
  }
  return;
}



/* 00029988  bat_critical_callback_14 */

void bat_critical_callback_14(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 0002998c  bat_critical_callback_10 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void bat_critical_callback_10(void)

{
  byte bVar1;
  uint uVar2;
  
  FUN_0002f784();
  bVar1 = *DAT_0002f7c8;
  *DAT_0002f7c8 = bVar1 + 1;
  uVar2 = 1 << *(sbyte *)(DAT_0002f7cc + (uint)(byte)(bVar1 + 1) % 3);
  _DAT_50000508 = uVar2 & ~_DAT_50000504;
  _DAT_5000050c = uVar2 & _DAT_50000504;
  return;
}



/* 00029990  battery_full_callback_14 */

void battery_full_callback_14(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 00029994  battery_full_callback_10 */

void battery_full_callback_10(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 00029998  FUN_00029998 */

void FUN_00029998(int param_1,int param_2)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 local_50 [3];
  undefined1 local_4a;
  undefined2 local_46;
  undefined2 local_42;
  undefined1 *local_40;
  undefined2 local_3c [2];
  undefined2 local_38;
  undefined2 local_36;
  undefined1 *local_34;
  byte local_2f;
  undefined1 local_2b;
  undefined1 local_29;
  undefined1 local_18 [4];
  undefined1 auStack_14 [4];
  
  local_18[0] = *(undefined1 *)(param_2 + 0xc);
  clear_bytes(local_3c,0x20);
  local_3c[0] = 0x2a19;
  local_38 = 1;
  local_36 = 1;
  local_34 = local_18;
  local_2f = local_2f & 0xef | (*(byte *)(param_1 + 0x11) & 1) << 4 | 2;
  local_29 = *(undefined1 *)(param_2 + 0xe);
  local_2b = *(undefined1 *)(param_2 + 0xd);
  iVar2 = FUN_0002ab68(*(undefined2 *)(param_1 + 4),local_3c,param_1 + 6);
  if (iVar2 == 0) {
    if (*(int *)(param_2 + 8) == 0) {
      *(undefined2 *)(param_1 + 0xe) = 0;
    }
    else {
      uVar1 = FUN_0002aa88(auStack_14);
      clear_bytes(local_50,0x14);
      local_50[0] = 0x2908;
      local_4a = *(undefined1 *)(param_2 + 0xf);
      local_40 = auStack_14;
      local_46 = uVar1;
      local_42 = uVar1;
      FUN_0002b06c(*(undefined2 *)(param_1 + 6),local_50,param_1 + 0xe);
    }
  }
  return;
}



/* 00029a34  power_danger_callback_14 */

void power_danger_callback_14(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 00029a3a  power_danger_callback_10 */

void power_danger_callback_10(void)

{
  FUN_0002f744(0x1b);
  post_pending_action(2);
  return;
}



/* 00029a4c  FUN_00029a4c */

undefined8 FUN_00029a4c(undefined4 param_1,undefined4 param_2)

{
  software_interrupt(0xae);
  return CONCAT44(param_1,param_2);
}



/* 00029a58  acc_brake_callback_14 */

void acc_brake_callback_14(void)

{
  *(undefined4 *)(DAT_00029a64 + 0x38) = *(undefined4 *)(DAT_00029a64 + 0x3c);
  apply_selected_light_mode();
  return;
}



/* 00029a68  acc_brake_callback_10 */

void acc_brake_callback_10(void)

{
  return;
}



/* 00029a6a  FUN_00029a6a */

undefined1 * FUN_00029a6a(char *param_1,int param_2,ushort *param_3,uint param_4,undefined1 param_5)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  short sVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  uint uVar7;
  bool bVar8;
  undefined1 uStack00000000;
  ushort *local_28;
  uint uStack_24;
  
  uVar7 = (uint)*param_3;
  *param_3 = 0;
  local_28 = param_3;
  uStack_24 = param_4;
  if ((param_1[0x2d] != '\0') &&
     (puVar5 = (undefined1 *)FUN_0002a0bc(param_2,param_3,uVar7), puVar5 != (undefined1 *)0x0)) {
    return puVar5;
  }
  puVar5 = (undefined1 *)0x0;
  if (param_1[2] == '\0') {
LAB_00029ade:
    if (param_1[3] != '\0') {
      cVar2 = param_1[3];
      if (uVar7 < *param_3 + 3) goto LAB_00029aa0;
      *(undefined1 *)(param_2 + (uint)*param_3) = 2;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 1;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(char *)(param_2 + (uint)(ushort)(uVar1 + 1)) = cVar2;
      *param_3 = *param_3 + 1;
    }
    if (*(undefined1 **)(param_1 + 4) != (undefined1 *)0x0) {
      uVar3 = **(undefined1 **)(param_1 + 4);
      if (uVar7 < *param_3 + 3) goto LAB_00029aa0;
      *(undefined1 *)(param_2 + (uint)*param_3) = 2;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 10;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = uVar3;
      *param_3 = *param_3 + 1;
    }
    if (*(short *)(param_1 + 8) == 0) goto LAB_00029b66;
    local_28 = param_3;
    uStack_24 = uVar7;
    puVar5 = (undefined1 *)FUN_000347c4(param_1 + 8,2,6,param_2);
    bVar8 = puVar5 == (undefined1 *)0x0;
LAB_00029b64:
    do {
      if (!bVar8) {
        return puVar5;
      }
LAB_00029b66:
      if (*(short *)(param_1 + 0x10) != 0) {
        local_28 = param_3;
        uStack_24 = uVar7;
        puVar6 = (undefined1 *)FUN_000347c4(param_1 + 0x10,3,7,param_2);
        puVar5 = (undefined1 *)0x0;
        if (puVar6 != (undefined1 *)0x0) {
          return puVar6;
        }
      }
      if (*(short *)(param_1 + 0x18) != 0) {
        local_28 = param_3;
        uStack_24 = uVar7;
        puVar6 = (undefined1 *)FUN_000347c4(param_1 + 0x18,0x14,0x15,param_2);
        puVar5 = (undefined1 *)0x0;
        if (puVar6 != (undefined1 *)0x0) {
          return puVar6;
        }
      }
      if (*(int *)(param_1 + 0x20) != 0) {
        puVar5 = (undefined1 *)FUN_0002aebc(*(int *)(param_1 + 0x20),param_2,param_3,uVar7);
        bVar8 = puVar5 == (undefined1 *)0x0;
        if (!bVar8) goto LAB_00029b64;
      }
      if (*(int *)(param_1 + 0x24) != 0) {
        puVar5 = (undefined1 *)FUN_0002c538(*(int *)(param_1 + 0x24),param_2,param_3,uVar7);
        bVar8 = puVar5 == (undefined1 *)0x0;
        if (!bVar8) goto LAB_00029b64;
      }
      if (param_1[0x2c] != '\0') {
        puVar5 = (undefined1 *)FUN_0003365c(param_1,param_2,param_3,uVar7);
        bVar8 = puVar5 == (undefined1 *)0x0;
        if (!bVar8) goto LAB_00029b64;
      }
      if (*param_1 == '\0') break;
      puVar5 = (undefined1 *)FUN_000306b0(param_1,param_2,param_3,uVar7);
      bVar8 = puVar5 == (undefined1 *)0x0;
    } while (!bVar8);
  }
  else {
    if (*param_3 + 4 <= uVar7) {
      software_interrupt(0x79);
      if (&param_5 != &Reserved4) {
        return (undefined1 *)&local_28;
      }
      *(undefined1 *)(param_2 + (uint)*param_3) = 3;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 0x19;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      sVar4 = FUN_000346ce((uint)local_28 & 0xffff,(uint)(ushort)(uVar1 + 1) + param_2);
      *param_3 = sVar4 + *param_3;
      goto LAB_00029ade;
    }
LAB_00029aa0:
    puVar5 = &HardFault;
  }
  return puVar5;
}



/* 00029bec  FUN_00029bec */

int FUN_00029bec(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint local_c;
  
  local_c = param_4 & 0xffff0000;
  iVar1 = FUN_00029c0c(param_1,param_2,&local_c,param_3);
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = (local_c & 0xffff) + param_1;
  }
  return iVar2;
}



/* 00029c0c  FUN_00029c0c */

uint FUN_00029c0c(int param_1,uint param_2,ushort *param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  
  if ((param_1 != 0) && (param_3 != (ushort *)0x0)) {
    uVar2 = 0;
    while ((uVar2 + 1 < param_2 &&
           ((uVar2 < *param_3 || (*(byte *)(param_1 + uVar2 + 1) != param_4))))) {
      uVar2 = (uint)*(byte *)(param_1 + uVar2) + uVar2 + 1 & 0xffff;
    }
    if (uVar2 < param_2) {
      uVar1 = (uint)*(byte *)(param_1 + uVar2);
      if (uVar1 != 0) {
        uVar1 = uVar1 - 1;
      }
      uVar1 = uVar1 & 0xffff;
      if ((uVar1 != 0) && ((uVar2 + 2 & 0xffff) + uVar1 <= param_2)) {
        *param_3 = (ushort)(uVar2 + 2);
        return uVar1;
      }
    }
  }
  return 0;
}



/* 00029cbc  FUN_00029cbc */

char * FUN_00029cbc(char *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  char cVar4;
  bool bVar5;
  
  if (*param_1 == '\0') {
    return &NMI;
  }
  param_1[2] = (char)param_2;
  param_1[0xea] = '\0';
  param_1[0xeb] = '\0';
  param_1[0xec] = '\0';
  param_1[0xed] = '\0';
  param_1[0xee] = '\0';
  param_1[0xef] = '\0';
  param_1[0xf0] = '\0';
  if (((param_1[6] != '\0') && (param_2 == 1)) ||
     ((param_1[7] != '\0' && ((param_2 == 1 || (param_2 == 2)))))) {
    if (*(code **)(param_1 + 0x34) == (code *)0x0) {
      param_1[0xf1] = '\0';
    }
    else {
      param_1[0xf1] = '\x01';
      (**(code **)(param_1 + 0x34))(8);
    }
  }
  uVar1 = 0;
  do {
    if (param_1[uVar1 + 0xeb] != '\0') {
      bVar5 = true;
      goto LAB_00029d1e;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 6);
  bVar5 = false;
LAB_00029d1e:
  if (param_2 == 1) {
    if (((param_1[6] == '\0') || (param_1[0x24] != '\0')) || (!bVar5)) goto LAB_00029d4c;
    cVar4 = '\x01';
  }
  else if (param_2 == 2) {
LAB_00029d4c:
    if ((param_1[7] == '\0') || (!bVar5)) goto LAB_00029d56;
    cVar4 = '\x02';
  }
  else if (param_2 == 3) {
LAB_00029d56:
    if (param_1[8] == '\0') goto LAB_00029d5e;
    cVar4 = '\x03';
  }
  else {
    if (param_2 == 4) {
LAB_00029d5e:
      if (param_1[9] != '\0') {
        cVar4 = '\x04';
        goto LAB_00029d68;
      }
    }
    cVar4 = '\0';
  }
LAB_00029d68:
  param_1[2] = cVar4;
  if ((((*(code **)(param_1 + 0x34) == (code *)0x0) || ((cVar4 != '\x03' && (cVar4 != '\x04')))) ||
      (param_1[5] == '\0')) || (param_1[0xf2] != '\0')) {
    param_1[0xf3] = '\0';
  }
  else {
    param_1[0xf4] = '\0';
    param_1[0xf3] = '\x01';
    (**(code **)(param_1 + 0x34))(7);
  }
  clear_bytes(param_1 + 0x3c,0x18);
  param_1[0x3c] = '\x01';
  iVar2 = FUN_00032b18(param_1 + 0x2c);
  if (iVar2 == 0) {
    param_1[0x51] = '\x01';
  }
  else {
    param_1[0x51] = param_1[0x2c];
  }
  if (param_1[0x24] != '\0') {
    iVar2 = FUN_00032b18(param_1 + 0x28);
    if (iVar2 == 0) {
      param_1[0x52] = '\x01';
    }
    else {
      param_1[0x52] = param_1[0x28];
    }
  }
  param_1[0x50] = '\0';
  switch(param_1[2]) {
  case '\0':
    param_1[0x31] = '\0';
    goto LAB_00029eaa;
  case '\x01':
    param_1[0x31] = '\x01';
    param_1[0xe4] = '\0';
    param_1[0xe5] = '\0';
    param_1[0xe6] = '\0';
    param_1[0xe7] = '\0';
    *(char **)(param_1 + 0x40) = param_1 + 0xea;
    param_1[0x44] = '\0';
    param_1[0x45] = '\0';
    param_1[0x46] = '\0';
    param_1[0x47] = '\0';
    param_1[0x3c] = '\x02';
    param_1[0x48] = -0x80;
    param_1[0x49] = '\0';
    goto LAB_00029e8a;
  case '\x02':
    param_1[0x31] = '\x02';
    param_1[0x3c] = '\x03';
    *(undefined2 *)(param_1 + 0x48) = *(undefined2 *)(param_1 + 0x10);
    param_1[0xe4] = '\0';
    param_1[0xe5] = '\0';
    param_1[0xe6] = '\0';
    param_1[0xe7] = '\0';
    *(char **)(param_1 + 0x40) = param_1 + 0xea;
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0xc);
    goto LAB_00029e8a;
  case '\x03':
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x14);
    *(undefined2 *)(param_1 + 0x48) = *(undefined2 *)(param_1 + 0x18);
    param_1[0x3c] = '\x01';
    iVar2 = FUN_0003477c(param_1);
    if (iVar2 == 0) {
      param_1[0x31] = '\x03';
    }
    else {
      param_1[0x50] = '\x02';
      iVar2 = FUN_0002bdb8(param_1,4);
      if (iVar2 != 0) break;
      cVar4 = '\x05';
LAB_00029e78:
      param_1[0x31] = cVar4;
    }
LAB_00029e82:
    *(char **)(param_1 + 0xe4) = param_1 + 0xd4;
    break;
  case '\x04':
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    *(undefined2 *)(param_1 + 0x48) = *(undefined2 *)(param_1 + 0x20);
    param_1[0x3c] = '\x01';
    iVar2 = FUN_0003477c(param_1);
    if (iVar2 == 0) {
      param_1[0x31] = '\x04';
      goto LAB_00029e82;
    }
    param_1[0x50] = '\x02';
    iVar2 = FUN_0002bdb8(param_1,4);
    if (iVar2 == 0) {
      cVar4 = '\x06';
      goto LAB_00029e78;
    }
  }
  if (param_1[2] != '\0') {
LAB_00029e8a:
    pcVar3 = param_1 + 0x54;
    software_interrupt(0x72);
    bVar5 = pcVar3 == (char *)0x0;
    do {
      if (!bVar5) {
        return pcVar3;
      }
      pcVar3 = (char *)(uint)(byte)param_1[0x54];
      software_interrupt(0x73);
      bVar5 = pcVar3 == (char *)0x0;
    } while (!bVar5);
  }
LAB_00029eaa:
  if (*(code **)(param_1 + 0x34) != (code *)0x0) {
    (**(code **)(param_1 + 0x34))(param_1[0x31]);
  }
  return (char *)0x0;
}



/* 00029ec0  FUN_00029ec0 */

/* WARNING: Removing unreachable block (ram,0x00029ef8) */
/* WARNING: Removing unreachable block (ram,0x00029f6c) */
/* WARNING: Removing unreachable block (ram,0x00029f02) */
/* WARNING: Removing unreachable block (ram,0x00029f38) */
/* WARNING: Removing unreachable block (ram,0x00029f64) */
/* WARNING: Removing unreachable block (ram,0x00029f4c) */
/* WARNING: Removing unreachable block (ram,0x00029f5a) */
/* WARNING: Removing unreachable block (ram,0x00029f6e) */
/* WARNING: Removing unreachable block (ram,0x00029f5c) */
/* WARNING: Removing unreachable block (ram,0x00029f62) */
/* WARNING: Removing unreachable block (ram,0x00029f6a) */
/* WARNING: Removing unreachable block (ram,0x00029f2c) */

undefined4 FUN_00029ec0(int param_1,char param_2)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0xe;
  }
  else if (*(char *)(param_1 + 0x10) == param_2) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffff;
    software_interrupt(0xac);
  }
  return uVar1;
}



/* 00029f80  FUN_00029f80 */

/* WARNING: Removing unreachable block (ram,0x00029fb0) */

undefined4 FUN_00029f80(undefined4 *param_1,undefined4 *param_2)

{
  if ((param_1 == (undefined4 *)0x0) || (param_2 == (undefined4 *)0x0)) {
    return 0xe;
  }
  *param_1 = *param_2;
  *(undefined1 *)((int)param_1 + 0x11) = *(undefined1 *)(param_2 + 1);
  *(undefined1 *)(param_1 + 4) = 0xff;
  software_interrupt(0xa8);
  return 1;
}



/* 00029fbe  FUN_00029fbe */

void FUN_00029fbe(short *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  if ((((param_2 != (int *)0x0) && (param_1 != (short *)0x0)) && (*param_1 == 0x50)) &&
     (((*(char *)((int)param_2 + 0x11) != '\0' && (param_1[3] == *(short *)((int)param_2 + 10))) &&
      ((param_1[8] == 2 && (*param_2 != 0)))))) {
    local_10 = param_4;
    iVar1 = FUN_0002aa80(param_1 + 9);
    local_10 = CONCAT31(local_10._1_3_,iVar1 == 0);
    local_10 = CONCAT22(param_1[2],(undefined2)local_10);
    (*(code *)*param_2)(param_2,&local_10);
  }
  return;
}



/* 0002a010  FUN_0002a010 */

undefined4 * FUN_0002a010(int *param_1)

{
  timer_t *__timerid;
  undefined4 *puVar1;
  undefined4 *puVar2;
  int *__clock_id;
  int iVar3;
  
  if (param_1 == (int *)0x0) {
    puVar2 = (undefined4 *)0xe;
  }
  else {
    block_copy(DAT_0002a06c,param_1,0x1c);
    puVar2 = DAT_0002a070;
    *DAT_0002a06c = (int)DAT_0002a070;
    puVar1 = (undefined4 *)*param_1;
    if (puVar1 == (undefined4 *)0x0) {
      software_interrupt(0x7b);
      if (DAT_0002a070 != (undefined4 *)0x0) {
        return DAT_0002a070;
      }
    }
    else {
      software_interrupt(0x7a);
      if (puVar1 != (undefined4 *)0x0) {
        return puVar1;
      }
      puVar1 = (undefined4 *)*param_1;
      *puVar2 = *puVar1;
      puVar2[1] = puVar1[1];
    }
    __timerid = DAT_0002a074;
    __clock_id = DAT_0002a06c + -4;
    *(undefined2 *)(DAT_0002a06c + -5) = 0xffff;
    *__clock_id = (int)(DAT_0002a06c + -0xd);
    iVar3 = timer_create((clockid_t)__clock_id,(sigevent *)0x0,__timerid);
    puVar2 = (undefined4 *)0x0;
    if (iVar3 != 0) {
      return (undefined4 *)0x3;
    }
  }
  return puVar2;
}



/* 0002a078  FUN_0002a078 */

void FUN_0002a078(undefined4 param_1)

{
  FUN_0002ae7e(param_1,*(undefined4 *)(DAT_0002a080 + 4));
  return;
}



/* 0002a084  FUN_0002a084 */

undefined4 FUN_0002a084(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = FUN_0002a0a8();
  if (iVar1 != 0) {
    iVar1 = FUN_00030918(DAT_0002a0a4,param_1);
    if (iVar1 == 0) {
      uVar2 = 1;
    }
    else {
      uVar2 = 2;
    }
  }
  return uVar2;
}



/* 0002a0a8  FUN_0002a0a8 */

undefined4 FUN_0002a0a8(uint param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 0x14) {
    uVar1 = FUN_00030918(DAT_0002a0b8,param_1);
    return uVar1;
  }
  return 0;
}



/* 0002a0bc  FUN_0002a0bc */

byte * FUN_0002a0bc(int param_1,ushort *param_2,uint param_3,undefined4 param_4)

{
  ushort uVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  byte local_18;
  undefined3 local_17;
  undefined1 uStack_14;
  undefined2 local_13;
  
  uStack_14 = (undefined1)param_4;
  local_13 = (undefined2)((uint)param_4 >> 8);
  pbVar2 = &local_18;
  if (param_3 < *param_2 + 9) {
    pbVar2 = &HardFault;
  }
  else {
    software_interrupt(0x6d);
    if (pbVar2 == (byte *)0x0) {
      *(undefined1 *)(param_1 + (uint)*param_2) = 8;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      *(undefined1 *)(param_1 + (uint)(ushort)(uVar1 + 1)) = 0x1b;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      puVar3 = (undefined4 *)((uint)(ushort)(uVar1 + 1) + param_1);
      local_17 = (undefined3)(param_3 >> 8);
      *puVar3 = CONCAT13(uStack_14,local_17);
      *(undefined2 *)(puVar3 + 1) = local_13;
      uVar1 = *param_2;
      *param_2 = uVar1 + 6;
      local_18 = (byte)param_3;
      *(bool *)(param_1 + (uint)(ushort)(uVar1 + 6)) = local_18 >> 1 != 0;
      *param_2 = *param_2 + 1;
      return (byte *)0x0;
    }
  }
  return pbVar2;
}



/* 0002a11c  FUN_0002a11c */

int FUN_0002a11c(void)

{
  int iVar1;
  
  iVar1 = FUN_00030b50();
  if (iVar1 == 0) {
    software_interrupt(0);
    iVar1 = DAT_0002a13c;
    if (DAT_0002a13c == 0) {
      software_interrupt(0x13);
      return DAT_00030b74;
    }
  }
  return iVar1;
}



/* 0002a140  FUN_0002a140 */

undefined4 FUN_0002a140(int param_1)

{
  if (param_1 == 0) {
    return 0xe;
  }
  *DAT_0002a150 = param_1;
  return 0;
}



/* 0002a180  FUN_0002a180 */

undefined4 FUN_0002a180(void)

{
  (**(code **)(*DAT_0002a194 + 0x14))(0);
  software_interrupt(0x3d);
  software_interrupt(0x3c);
  (**(code **)(DAT_0002a17c + 0x14))(1);
  FUN_0003117c(2);
  return 0;
}



/* 0002a198  FUN_0002a198 */

void FUN_0002a198(undefined1 *param_1)

{
  undefined2 local_28;
  undefined1 local_26;
  undefined2 local_24;
  undefined1 local_1c;
  byte local_1b;
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  
  clear_bytes(&local_28,0x20);
  local_28 = 3;
  local_26 = *param_1;
  local_1b = local_1b | 0x28;
  local_18 = 1;
  local_15 = 1;
  local_24 = 0x17;
  local_16 = 1;
  local_1c = 1;
  local_17 = 1;
  FUN_0002ab68(*(undefined2 *)(param_1 + 2),&local_28,param_1 + 6);
  return;
}



/* 0002a1e8  FUN_0002a1e8 */

/* WARNING: Removing unreachable block (ram,0x0002a238) */
/* WARNING: Removing unreachable block (ram,0x0002a242) */

int FUN_0002a1e8(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_0002a250;
  if (param_1 == (int *)0x0) {
    iVar2 = 0xe;
  }
  else {
    *(undefined2 *)(DAT_0002a250 + 4) = 0xffff;
    iVar1 = *param_1;
    *(int *)(iVar2 + 0x14) = iVar1;
    *(undefined1 *)(iVar2 + 0x18) = 0;
    if (iVar1 == 0) {
      *(undefined4 *)(iVar2 + 0x14) = DAT_0002a254;
    }
    iVar2 = FUN_0002a140(DAT_0002a250);
    if (iVar2 == 0) {
      iVar2 = 1;
      software_interrupt(0xa8);
    }
  }
  return iVar2;
}



/* 0002a258  FUN_0002a258 */

void FUN_0002a258(short *param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined1 auStack_14 [8];
  
  iVar3 = DAT_00032878;
  iVar4 = DAT_0002a2d4;
  if (param_1 == (short *)0x0) {
    return;
  }
  sVar2 = *param_1;
  if (sVar2 == 0x10) {
    sVar2 = param_1[2];
  }
  else {
    if (sVar2 != 0x11) {
      if (sVar2 == 0x51) {
        if (param_1[2] != *(short *)(DAT_0002a2d4 + 4)) {
          return;
        }
        if ((char)param_1[3] != '\x02') {
          return;
        }
        if (param_1[4] != *(short *)(DAT_0002a2d4 + 6)) {
          return;
        }
        cVar1 = (char)param_1[7];
        if (cVar1 == '\x04') {
          return;
        }
        if (cVar1 == '\x06') {
          return;
        }
        if (cVar1 == '\x05') {
          return;
        }
        local_30 = 2;
        local_2c = 0;
        local_28 = 0;
        local_24 = 0;
        local_20 = *DAT_00032874;
        local_1c = auStack_14;
        software_interrupt(0xad);
        if ((*(short *)(DAT_00032878 + 4) == 0) &&
           (iVar4 = FUN_0002aa78(auStack_14,*(undefined2 *)(DAT_00032878 + 10),&local_20),
           iVar4 != 0)) {
          local_2c = CONCAT13(local_2c._3_1_,0x10000);
        }
        else {
          local_2c = CONCAT22(local_2c._2_2_,0x1fd);
        }
        do {
          software_interrupt(0xb0);
        } while (*(short *)(iVar3 + 4) == 0x11);
        if ((short)local_2c == 0) {
          FUN_0002a2d8(param_1 + 4,&local_30);
        }
        return;
      }
      if (sVar2 != 0x53) {
        return;
      }
      if (param_1[3] != *(short *)(DAT_0002a2d4 + 6)) {
        return;
      }
      if (*(char *)(DAT_0002a2d4 + 0x18) == '\0') {
        return;
      }
      iVar3 = FUN_0002a180();
      if (iVar3 == 0) {
        return;
      }
                    /* WARNING: Could not recover jumptable at 0x0002a294. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(iVar4 + 0x14))(2);
      return;
    }
    if (*(short *)(DAT_0002a2d4 + 4) != param_1[2]) {
      return;
    }
    sVar2 = -1;
  }
  *(short *)(DAT_0002a2d4 + 4) = sVar2;
  return;
}



/* 0002a2d8  FUN_0002a2d8 */

void FUN_0002a2d8(int param_1)

{
  int *piVar1;
  int iVar2;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 uVar3;
  
  iVar2 = DAT_0002a38c;
  piVar1 = DAT_0002a388;
  uVar3 = 4;
  if (*(char *)(param_1 + 0xc) == '\x01') {
    if (*(char *)(*DAT_0002a388 + 0x19) != '\0') {
      iVar2 = FUN_0002a3f0(1,6);
      if (iVar2 == 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = *(code **)(*piVar1 + 0x14);
      uVar3 = 3;
      goto LAB_0002a30a;
    }
    *(undefined1 *)(*DAT_0002a388 + 0x18) = 1;
    iVar2 = FUN_0002a3f0(1);
    if (iVar2 == 0) {
      return;
    }
    *(undefined1 *)(*piVar1 + 0x18) = 0;
    if (iVar2 == 0x11) {
      uVar3 = 6;
    }
  }
  else if (*(char *)(param_1 + 0xc) == '\x02') {
    if ((*(byte *)(param_1 + 0xd) < 0x15) && (*(byte *)(param_1 + 0xd) != 0)) {
      block_copy(DAT_0002a38c + 4,param_1 + 0xe);
      *(uint *)(iVar2 + 0x18) = (uint)*(byte *)(param_1 + 0xd);
      if ((*(char *)(*piVar1 + 0x19) == '\0') &&
         (iVar2 = (**(code **)(iVar2 + -0xc))(iVar2,iVar2 + -4), iVar2 == 0)) {
        *(undefined1 *)(*piVar1 + 0x19) = 1;
        return;
      }
    }
    else {
      uVar3 = 5;
    }
  }
  else {
    uVar3 = 2;
  }
  iVar2 = FUN_0002a3f0(*(undefined1 *)(param_1 + 0xc),uVar3);
  if (iVar2 != 0) {
    (**(code **)(*piVar1 + 0x14))(3);
  }
  UNRECOVERED_JUMPTABLE = *(code **)(*piVar1 + 0x14);
  uVar3 = 2;
LAB_0002a30a:
                    /* WARNING: Could not recover jumptable at 0x0002a30e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar3);
  return;
}



/* 0002a390  FUN_0002a390 */

void FUN_0002a390(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  code *UNRECOVERED_JUMPTABLE;
  
  if (((*DAT_0002a3e8 == 0) || ((code *)DAT_0002a3e8[1] == (code *)0x0)) ||
     (iVar2 = (*(code *)DAT_0002a3e8[1])(param_1,DAT_0002a3e8 + 2), piVar1 = DAT_0002a3ec,
     iVar2 == 8)) {
    return;
  }
  *(undefined1 *)(*DAT_0002a3ec + 0x19) = 0;
  if (iVar2 == 0) {
    iVar2 = FUN_0002a3f0(2,1);
    if (iVar2 == 0) {
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(*piVar1 + 0x14);
    uVar3 = 3;
  }
  else {
    iVar2 = FUN_0002a3f0(2,6);
    if (iVar2 != 0) {
      (**(code **)(*piVar1 + 0x14))(3);
    }
    UNRECOVERED_JUMPTABLE = *(code **)(*piVar1 + 0x14);
    uVar3 = 2;
  }
                    /* WARNING: Could not recover jumptable at 0x0002a3d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar3);
  return;
}



/* 0002a3f0  FUN_0002a3f0 */

/* WARNING: Removing unreachable block (ram,0x0002a438) */

undefined8 FUN_0002a3f0(void)

{
  undefined1 *puVar1;
  undefined1 local_14 [20];
  
  puVar1 = local_14;
  software_interrupt(0xae);
  if (*(ushort *)(DAT_0002a440 + 4) == 0) {
    puVar1 = (undefined1 *)0x3;
  }
  return CONCAT44(puVar1,(uint)*(ushort *)(DAT_0002a440 + 4));
}



/* 0002a444  FUN_0002a444 */

/* WARNING: Removing unreachable block (ram,0x0002a462) */
/* WARNING: Removing unreachable block (ram,0x0002a466) */
/* WARNING: Removing unreachable block (ram,0x0002a47e) */
/* WARNING: Removing unreachable block (ram,0x0002a482) */
/* WARNING: Removing unreachable block (ram,0x0002a49a) */
/* WARNING: Removing unreachable block (ram,0x0002a49e) */
/* WARNING: Removing unreachable block (ram,0x0002a4b6) */
/* WARNING: Removing unreachable block (ram,0x0002a4ba) */
/* WARNING: Removing unreachable block (ram,0x0002a4d2) */
/* WARNING: Removing unreachable block (ram,0x0002a4d6) */
/* WARNING: Removing unreachable block (ram,0x0002a4ee) */
/* WARNING: Removing unreachable block (ram,0x0002a4f2) */
/* WARNING: Removing unreachable block (ram,0x0002a50a) */
/* WARNING: Removing unreachable block (ram,0x0002a50e) */
/* WARNING: Removing unreachable block (ram,0x0002a52e) */
/* WARNING: Removing unreachable block (ram,0x0002a532) */
/* WARNING: Removing unreachable block (ram,0x0002a54c) */
/* WARNING: Removing unreachable block (ram,0x0002a550) */
/* WARNING: Removing unreachable block (ram,0x0002a574) */

undefined4 FUN_0002a444(void)

{
  software_interrupt(0xa8);
  return 1;
}



/* 0002a580  FUN_0002a580 */

void FUN_0002a580(short *param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  byte bVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint local_80;
  undefined2 local_7c [20];
  uint local_54;
  undefined1 auStack_50 [48];
  
  puVar5 = DAT_0002a684;
  sVar1 = *param_1;
  uVar2 = param_1[2];
  if (sVar1 != 0x10) {
    if (sVar1 == 0x11) {
      FUN_00030902(DAT_0002a684,uVar2);
      return;
    }
    puVar5 = DAT_0002a684 + 4;
    if (sVar1 == 0x19) {
      if ((char)param_1[4] != '\0') {
        return;
      }
      uVar6 = (*(byte *)((int)param_1 + 9) & 0xf) >> 3;
    }
    else {
      if (sVar1 != 0x1a) {
        return;
      }
      bVar4 = *(byte *)(param_1 + 4) >> 4;
      FUN_0002bdae(puVar5,uVar2,3 < bVar4);
      FUN_0002bdae(DAT_0002a684 + 3,uVar2,2 < bVar4);
      uVar6 = (uint)(1 < bVar4);
      puVar5 = DAT_0002a684 + 2;
    }
    FUN_0002bdae(puVar5,uVar2,uVar6);
    return;
  }
  local_54 = ~*DAT_0002a684;
  FUN_00030954(&local_54,DAT_0002a684[-1]);
  FUN_0002ae7e(auStack_50,local_54);
  block_copy(&local_80,auStack_50,0x2c);
  for (uVar6 = 0; uVar6 < local_80; uVar6 = uVar6 + 1) {
    uVar7 = 0;
    uVar3 = local_7c[uVar6];
    do {
      FUN_00030902(puVar5 + (uVar7 - 1),uVar3);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 0x1e);
  }
  if (uVar2 < 0x14) {
    FUN_0003092e(puVar5,uVar2);
    FUN_0003092e(puVar5 + -1,uVar2);
    return;
  }
  FUN_00029390(4);
  return;
}



/* 0002a688  FUN_0002a688 */

void FUN_0002a688(short *param_1)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  short sVar3;
  short *psVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined4 uVar7;
  undefined1 auStack_a0 [128];
  
  iVar5 = DAT_0002a77c;
  sVar3 = *param_1;
  if (sVar3 == 0x10) {
    sVar3 = param_1[2];
    if (*(char *)((int)param_1 + 0xf) != '\x01') {
      return;
    }
    psVar4 = (short *)FUN_0002c1dc(0xffff);
    if (psVar4 == (short *)0x0) {
      iVar5 = 4;
LAB_0002a746:
      FUN_00033508(iVar5);
      return;
    }
    *psVar4 = sVar3;
    *(undefined1 *)(psVar4 + 4) = 0;
    puVar1 = DAT_0002a780;
    *(undefined4 *)(psVar4 + 5) = *DAT_0002a780;
    *(undefined4 *)(psVar4 + 7) = puVar1[1];
    uVar2 = FUN_0002c324(psVar4 + 5,param_1 + 8,499,0xffff);
    *(undefined1 *)((int)psVar4 + 9) = uVar2;
    if (*(short *)(iVar5 + 0xe) != 0) {
      return;
    }
  }
  else {
    if (sVar3 == 0x11) {
      puVar6 = (undefined2 *)FUN_0002c1dc(param_1[2]);
      if (puVar6 == (undefined2 *)0x0) {
        return;
      }
      iVar5 = timer_stop(*(undefined4 *)(puVar6 + 2));
      if (iVar5 != 0) {
        FUN_00033508();
      }
      *puVar6 = 0xffff;
      return;
    }
    if (sVar3 == 0x12) {
      sVar3 = param_1[2];
      psVar4 = (short *)FUN_0002c1dc(sVar3);
      if (psVar4 == (short *)0x0) {
        return;
      }
      uVar2 = FUN_0002c324(psVar4 + 5,param_1 + 4,499,0xffff);
      *(undefined1 *)((int)psVar4 + 9) = uVar2;
    }
    else {
      if (((sVar3 != 0x50) || (param_1[3] != *(short *)(DAT_0002a77c + 0xe))) || (param_1[8] != 2))
      {
        return;
      }
      sVar3 = param_1[2];
      psVar4 = (short *)FUN_0002c1dc(sVar3);
      if (psVar4 == (short *)0x0) {
        return;
      }
      iVar5 = FUN_0002aa80(param_1 + 9);
      if (iVar5 == 0) {
        iVar5 = timer_stop(*(undefined4 *)(psVar4 + 2));
        if (iVar5 == 0) {
          return;
        }
        goto LAB_0002a746;
      }
    }
  }
  iVar5 = DAT_0002af8c;
  if (*(char *)((int)psVar4 + 9) == '\0') {
    if ((char)psVar4[4] == '\0') {
      uVar7 = *(undefined4 *)(DAT_0002af8c + 4);
    }
    else {
      uVar7 = *(undefined4 *)(DAT_0002af8c + 8);
    }
    iVar5 = timer_start(*(undefined4 *)(psVar4 + 2),uVar7,sVar3);
    if (iVar5 != 0) {
      FUN_00033508();
      return;
    }
  }
  else {
    *(undefined1 *)(psVar4 + 4) = 0;
    if (*(code **)(iVar5 + 0x14) != (code *)0x0) {
      (**(code **)(iVar5 + 0x14))(auStack_a0 + 0x90);
    }
  }
  return;
}



/* 0002a784  FUN_0002a784 */

void FUN_0002a784(ushort *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  int iVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 local_10;
  
  iVar2 = DAT_0002a838;
  uVar1 = *param_1;
  if (uVar1 == 0x14) {
    uVar4 = 0;
    sVar3 = *(short *)(DAT_0002a838 + 2);
    software_interrupt(0x86);
  }
  else if (uVar1 < 0x15) {
    if (uVar1 == 0x10) {
      local_10 = *DAT_0002a83c;
      software_interrupt(0x8f);
      if (param_1[2] != 0) {
        FUN_00029390(param_1[2],&local_10);
      }
      *(ushort *)(iVar2 + 2) = param_1[2];
      FUN_0002e66c(1);
      return;
    }
    if (uVar1 == 0x11) {
      local_10 = DAT_0002a83c[1];
      software_interrupt(0x8f);
      *(undefined2 *)(DAT_0002a838 + 2) = 0xffff;
      FUN_00029064(0,&local_10);
      if ((char)param_1[4] == '\x16') {
        return;
      }
      FUN_0002eeb4();
      FUN_0002e66c(2);
      FUN_0002d9c4(0xd);
      return;
    }
    if (uVar1 != 0x13) {
      return;
    }
    uVar4 = 0x85;
    sVar3 = *(short *)(DAT_0002a838 + 2);
    software_interrupt(0x7f);
  }
  else {
    if (uVar1 == 0x21) {
      local_10 = 0;
      software_interrupt(0x8f);
      if (param_1[2] == 0) {
        return;
      }
      FUN_00029390(param_1[2],&local_10);
      return;
    }
    if (uVar1 == 0x26) {
      return;
    }
    if (uVar1 != 0x52) {
      return;
    }
    uVar4 = 0;
    sVar3 = *(short *)(DAT_0002a838 + 2);
    software_interrupt(0xb1);
  }
  if (sVar3 == 0) {
    return;
  }
  local_10 = param_4;
  FUN_00029390(sVar3,uVar4,0,param_4);
  return;
}



/* 0002a840  FUN_0002a840 */

void FUN_0002a840(short *param_1,int param_2)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 extraout_r3;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  FUN_0002a784();
  sVar1 = *param_1;
  if (sVar1 == 0x10) {
    if (*(char *)((int)param_1 + 0xf) == '\x01') {
      *(short *)(param_2 + 0xe8) = param_1[2];
    }
  }
  else {
    if (sVar1 == 0x11) {
      *(undefined1 *)(param_2 + 0xf2) = 0;
      if (param_1[2] != *(short *)(param_2 + 0xe8)) {
        return;
      }
      if (*(char *)(param_2 + 4) != '\0') {
        return;
      }
      uVar2 = 1;
      uVar4 = 0x11;
    }
    else {
      if (sVar1 != 0x26) {
        return;
      }
      if ((char)param_1[4] == '\x01') {
        return;
      }
      if ((char)param_1[4] != '\x02') {
        return;
      }
      uVar2 = *(byte *)(param_2 + 2) + 1;
      uVar4 = uVar2 / 5;
      uVar2 = uVar2 % 5;
    }
    iVar3 = FUN_00029cbc(param_2,uVar2,uVar4,extraout_r3,unaff_r4,unaff_lr);
    if ((iVar3 != 0) && (*(code **)(param_2 + 0x38) != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00029c90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(param_2 + 0x38))();
      return;
    }
  }
  return;
}



/* 0002a856  FUN_0002a856 */

undefined8 FUN_0002a856(int param_1,undefined1 *param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  undefined1 local_20 [16];
  
  if (param_1 == 0) {
    uVar1 = 0xe;
  }
  else if (*(short *)(param_1 + 2) == -1) {
    uVar1 = 5;
  }
  else if ((param_4 == 0xcc02) || (param_4 == 0xcc03)) {
    uVar1 = (uint)*(ushort *)(param_1 + 2);
    software_interrupt(0xae);
    param_2 = local_20;
  }
  else {
    uVar1 = 7;
  }
  return CONCAT44(param_2,uVar1);
}



/* 0002a8a8  FUN_0002a8a8 */

/* WARNING: Removing unreachable block (ram,0x0002a8e4) */
/* WARNING: Removing unreachable block (ram,0x0002a930) */
/* WARNING: Removing unreachable block (ram,0x0002a97a) */

undefined1 * FUN_0002a8a8(int param_1)

{
  undefined1 *puVar1;
  undefined1 local_28 [24];
  
  if (param_1 == 0) {
    puVar1 = (undefined1 *)0xe;
  }
  else {
    puVar1 = local_28;
    software_interrupt(0x62);
    if (puVar1 == (undefined1 *)0x0) {
      puVar1 = (undefined1 *)0x1;
      software_interrupt(0xa8);
    }
  }
  return puVar1;
}



/* 0002a9d8  FUN_0002a9d8 */

void FUN_0002a9d8(short *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  short sVar3;
  code *UNRECOVERED_JUMPTABLE;
  short *psVar4;
  undefined4 local_10;
  
  if ((param_2 != 0) && (param_1 != (short *)0x0)) {
    sVar3 = *param_1;
    if (sVar3 == 0x10) {
      sVar3 = param_1[2];
    }
    else {
      if (sVar3 != 0x11) {
        if (sVar3 != 0x50) {
          return;
        }
        sVar3 = param_1[3];
        psVar4 = param_1 + 9;
        local_10 = param_4;
        if (((sVar3 == *(short *)(param_2 + 0xc)) &&
            (UNRECOVERED_JUMPTABLE = *(code **)(param_2 + 0x24),
            UNRECOVERED_JUMPTABLE != (code *)0x0)) ||
           ((sVar3 == *(short *)(param_2 + 0x14) &&
            (UNRECOVERED_JUMPTABLE = *(code **)(param_2 + 0x28),
            UNRECOVERED_JUMPTABLE != (code *)0x0)))) {
                    /* WARNING: Could not recover jumptable at 0x000328a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*UNRECOVERED_JUMPTABLE)(psVar4,(char)param_1[8]);
          return;
        }
        if (sVar3 == *(short *)(param_2 + 0x10)) {
          if (param_1[8] != 2) {
            return;
          }
          if (*(int *)(param_2 + 8) == 0) {
            return;
          }
          iVar2 = FUN_0002aa80(psVar4);
          if (iVar2 == 0) {
            uVar1 = 1;
          }
          else {
            uVar1 = 0;
          }
        }
        else {
          if (sVar3 != *(short *)(param_2 + 0x18)) {
            return;
          }
          if (param_1[8] != 2) {
            return;
          }
          if (*(int *)(param_2 + 8) == 0) {
            return;
          }
          iVar2 = FUN_0002aa80(psVar4);
          if (iVar2 == 0) {
            uVar1 = 3;
          }
          else {
            uVar1 = 2;
          }
        }
        local_10 = CONCAT31(local_10._1_3_,uVar1);
        (**(code **)(param_2 + 8))(param_2,&local_10);
        return;
      }
      sVar3 = -1;
    }
    *(short *)(param_2 + 2) = sVar3;
  }
  return;
}



/* 0002aa02  FUN_0002aa02 */

void FUN_0002aa02(short *param_1,int param_2)

{
  short sVar1;
  int iVar2;
  
  if ((param_2 != 0) && (param_1 != (short *)0x0)) {
    sVar1 = *param_1;
    if (sVar1 == 0x10) {
      sVar1 = param_1[2];
    }
    else {
      if (sVar1 != 0x11) {
        if (sVar1 != 0x50) {
          return;
        }
        if ((param_1[3] == *(short *)(param_2 + 8)) && (param_1[8] == 2)) {
          iVar2 = FUN_0002aa80();
          if (iVar2 == 0) {
            *(undefined1 *)(param_2 + 0xe) = 0;
            return;
          }
          *(undefined1 *)(param_2 + 0xe) = 1;
          return;
        }
        if (param_1[3] != *(short *)(param_2 + 4)) {
          return;
        }
        if (*(code **)(param_2 + 0x10) == (code *)0x0) {
          return;
        }
                    /* WARNING: Could not recover jumptable at 0x0002aa46. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(param_2 + 0x10))(param_2,param_1 + 9,param_1[8]);
        return;
      }
      *(undefined1 *)(param_2 + 0xe) = 0;
      sVar1 = -1;
    }
    *(short *)(param_2 + 0xc) = sVar1;
  }
  return;
}



/* 0002aa66  FUN_0002aa66 */

void FUN_0002aa66(undefined2 *param_1,undefined4 param_2)

{
  undefined2 uVar1;
  
  uVar1 = FUN_000264ac(param_2);
  *param_1 = uVar1;
  *(undefined4 *)(param_1 + 2) = param_2;
  return;
}



/* 0002aa78  FUN_0002aa78 */

uint FUN_0002aa78(byte *param_1)

{
  return (*param_1 & 3) >> 1;
}



/* 0002aa80  FUN_0002aa80 */

byte FUN_0002aa80(byte *param_1)

{
  return *param_1 & 1;
}



/* 0002aa88  FUN_0002aa88 */

undefined4 FUN_0002aa88(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  return 2;
}



/* 0002aa94  FUN_0002aa94 */

void FUN_0002aa94(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_0002aaac;
  *(undefined4 *)(DAT_0002aaac + param_1 * 4) = 0xffffffff;
  if (7 < param_1) {
    *(undefined1 *)(param_1 + iVar1 + 0x4c) = 0xff;
  }
  return;
}



/* 0002aab0  FUN_0002aab0 */

int FUN_0002aab0(int param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = DAT_0002aaf4;
  if (param_3 == 0) {
    uVar3 = 8;
    uVar4 = 0xd;
  }
  else {
    uVar3 = 0;
    uVar4 = 8;
  }
  while( true ) {
    if (uVar4 <= uVar3) {
      return -1;
    }
    if (*(int *)(DAT_0002aaf4 + uVar3 * 4) == -1) break;
    uVar3 = uVar3 + 1;
  }
  cVar1 = (char)uVar3;
  *(char *)(DAT_0002aaf4 + param_1 + 0x34) = cVar1;
  *(undefined4 *)(iVar2 + uVar3 * 4) = param_2;
  if (param_3 == 0) {
    *(char *)(iVar2 + uVar3 + 0x4c) = (char)param_1;
    return (int)cVar1;
  }
  return (int)cVar1;
}



/* 0002aaf8  FUN_0002aaf8 */

int FUN_0002aaf8(int param_1)

{
  return (int)*(char *)(param_1 + DAT_0002ab04 + 0x34);
}



/* 0002ab08  FUN_0002ab08 */

void FUN_0002ab08(undefined2 param_1,int param_2,int param_3,undefined1 param_4,undefined4 param_5)

{
  undefined2 local_38 [2];
  undefined2 local_34;
  undefined2 local_32;
  int local_30;
  byte local_2b;
  undefined1 local_27;
  
  if (param_2 == 0) {
    FUN_00029390(0);
  }
  if (param_3 == 0) {
    FUN_00029390(0);
  }
  clear_bytes(local_38,0x20);
  local_34 = (undefined2)param_3;
  local_2b = local_2b | 2;
  local_38[0] = param_1;
  local_32 = local_34;
  local_30 = param_2;
  local_27 = param_4;
  FUN_0002ab68(*DAT_0002ab64,local_38,param_5);
  return;
}



/* 0002ab68  FUN_0002ab68 */

undefined8 FUN_0002ab68(undefined4 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  byte bVar3;
  char cVar4;
  undefined4 local_60;
  undefined4 local_5c;
  undefined1 local_58;
  undefined1 local_57;
  undefined4 local_54;
  undefined2 local_50;
  undefined2 local_4e;
  undefined4 *local_48;
  undefined4 *local_44;
  undefined2 *local_3c;
  undefined1 *puStack_38;
  undefined2 local_34;
  undefined2 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined2 local_24;
  char local_22;
  
  local_22 = *(char *)(param_2 + 1);
  if (local_22 == '\0') {
    local_22 = '\x01';
  }
  local_24 = *param_2;
  local_60 = 0;
  FUN_00033786(*(undefined1 *)((int)param_2 + 0x11),&local_60);
  FUN_00033786(*(undefined1 *)(param_2 + 9),(int)&local_60 + 1);
  if (*(char *)((int)param_2 + 0xf) == '\0') {
    bVar3 = local_60._2_1_ & 0xf7;
  }
  else {
    bVar3 = local_60._2_1_ | 8;
  }
  if (*(char *)(param_2 + 8) == '\0') {
    bVar3 = bVar3 & 0xef;
  }
  else {
    bVar3 = bVar3 | 0x10;
  }
  if (*(char *)(param_2 + 6) == '\0') {
    bVar3 = bVar3 & 0xfe;
  }
  else {
    bVar3 = bVar3 | 1;
  }
  if (*(char *)(param_2 + 10) == '\0') {
    cVar4 = '\x01';
  }
  else {
    cVar4 = '\x02';
  }
  local_60._0_3_ = CONCAT12(bVar3 & 0xf9 | cVar4 << 1,(undefined2)local_60);
  clear_bytes(&local_58,0x1c);
  if (((int)((uint)*(byte *)((int)param_2 + 0xd) << 0x1b) < 0) ||
     ((int)((uint)*(byte *)((int)param_2 + 0xd) << 0x1a) < 0)) {
    local_28 = 0;
    FUN_00033786(*(undefined1 *)((int)param_2 + 0x13),(int)&local_28 + 1);
    uVar1 = local_28;
    local_28 = CONCAT31(local_28._1_3_,0x11);
    uVar2 = local_28;
    local_28._2_1_ = SUB41(uVar1,2);
    bVar3 = local_28._2_1_ & 0xf9;
    local_28._3_1_ = SUB41(uVar1,3);
    local_28._0_3_ = CONCAT12(bVar3 + 2,(short)uVar2);
    local_44 = &local_28;
  }
  local_58 = *(undefined1 *)((int)param_2 + 0xd);
  local_57 = *(undefined1 *)(param_2 + 7);
  clear_bytes(&local_3c,0x14);
  local_3c = &local_24;
  local_30 = param_2[2];
  if (*(int *)(param_2 + 4) != 0) {
    local_34 = param_2[3];
    local_2c = *(undefined4 *)(param_2 + 4);
  }
  if (*(undefined2 **)(param_2 + 0xc) != (undefined2 *)0x0) {
    local_5c = 0;
    local_50 = **(undefined2 **)(param_2 + 0xc);
    local_48 = &local_5c;
    local_4e = *(undefined2 *)(*(int *)(param_2 + 0xc) + 2);
    local_54 = *(undefined4 *)(*(int *)(param_2 + 0xc) + 4);
    puStack_38 = (undefined1 *)&local_60;
    FUN_00033786(*(undefined1 *)(*(int *)(param_2 + 0xc) + 0xc),&local_5c);
    FUN_00033786(*(undefined1 *)(*(int *)(param_2 + 0xc) + 0xd),(int)&local_5c + 1);
  }
  software_interrupt(0xaa);
  return CONCAT44(&local_58,param_1);
}



/* 0002acf8  charge_blink_callback_14 */

void charge_blink_callback_14(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 0002acfc  charge_blink_callback_10 */

void charge_blink_callback_10(void)

{
  FUN_0002f750(0x19);
  return;
}



/* 0002ad02  charge_error_callback_10 */

/* WARNING: Removing unreachable block (ram,0x000310b2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void charge_error_callback_10(void)

{
  _DAT_50000508 = 0x8000000;
  return;
}



/* 0002ad08  charge_out_callback_14 */

void charge_out_callback_14(void)

{
  FUN_0002f744(0x1b);
  post_pending_action(5);
  return;
}



/* 0002ad1a  charge_out_callback_10 */

void charge_out_callback_10(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 0002ad20  FUN_0002ad20 */

void FUN_0002ad20(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_0002e888;
  if ((param_1 != 0x1d) || (param_2 != 3)) {
    return;
  }
  timer_stop(*(undefined4 *)(DAT_0002e888 + 8));
  iVar1 = timer_start(*(undefined4 *)(iVar1 + 8),0x333,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ad2e  FUN_0002ad2e */

void FUN_0002ad2e(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_0002e888;
  if ((param_1 != 5) || (param_2 != 3)) {
    return;
  }
  timer_stop(*(undefined4 *)(DAT_0002e888 + 8));
  iVar1 = timer_start(*(undefined4 *)(iVar1 + 8),0x333,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ad3c  charging_callback_14 */

void charging_callback_14(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 0002ad42  charging_callback_10 */

void charging_callback_10(void)

{
  FUN_0002f744(0x1b);
  post_pending_action(3);
  return;
}



/* 0002ad54  FUN_0002ad54 */

char FUN_0002ad54(int param_1,uint param_2)

{
  uint uVar1;
  char cVar2;
  
  cVar2 = '\0';
  for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1 & 0xffff) {
    cVar2 = cVar2 + *(char *)(param_1 + uVar1);
  }
  return cVar2;
}



/* 0002ad6c  FUN_0002ad6c */

void FUN_0002ad6c(void)

{
  int iVar1;
  uint *puVar2;
  undefined4 *puVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  
  puVar3 = DAT_0002ae14;
  puVar2 = DAT_0002ae10;
  iVar1 = DAT_0002ae0c;
  if (*(uint **)(DAT_0002ae0c + 4) == (uint *)0x0) {
    FUN_000333d8();
    return;
  }
  uVar7 = **(uint **)(DAT_0002ae0c + 4);
  uVar5 = *DAT_0002ae10;
  iVar8 = *(int *)(DAT_0002ae0c + 8);
  uVar6 = (uVar5 - iVar8 & 0xffffff) + 3;
  if (*(char *)(DAT_0002ae0c + 2) == '\0') {
    DAT_0002ae14[0xd1] = 0x10000;
    puVar3[0xc1] = 0x10000;
    FUN_00027200(0x11);
    FUN_0002723c(0x11);
    *puVar3 = 1;
    FUN_000315e0(0x2f);
    *(undefined1 *)(iVar1 + 2) = 1;
  }
  if (uVar6 < uVar7) {
    uVar6 = uVar7;
  }
  puVar4 = DAT_0002ae10 + 0xf;
  uVar6 = uVar6 + iVar8 & 0xffffff;
  *puVar4 = uVar6;
  if ((uVar6 - uVar5 & 0xffffff) < (*puVar2 - uVar5 & 0xffffff) + 3) {
    *puVar4 = *puVar2;
    FUN_000315e0(0x2f);
    FUN_00027270(0x11);
    return;
  }
  return;
}



/* 0002ae18  FUN_0002ae18 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_0002ae18(int *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int *local_24;
  int iStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  uStack_1c = param_3;
  iStack_20 = param_2;
  local_24 = param_1;
  uVar4 = 0;
  do {
    bVar1 = *(byte *)(param_2 + uVar4);
    if (bVar1 == 0xff) {
      (&local_24)[uVar4] = (int *)0xffffffff;
    }
    else {
      piVar3 = (int *)(bVar1 & 0xffffff7f);
      (&local_24)[uVar4] = piVar3;
      if ((char)bVar1 < '\0') {
        _DAT_50000508 = 1 << (int)piVar3;
      }
      else {
        _DAT_5000050c = 1 << (int)piVar3;
      }
      *(undefined4 *)((int)piVar3 * 4 + 0x50000700) = 3;
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 4);
  iVar2 = *param_1;
  uVar4 = 0;
  do {
    *(int **)(iVar2 + uVar4 * 4 + 0x560) = (&local_24)[uVar4];
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 4);
  return CONCAT44(iStack_20,local_24);
}



/* 0002ae7e  FUN_0002ae7e */

void FUN_0002ae7e(undefined4 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int local_48;
  undefined2 auStack_44 [22];
  undefined4 uStack_18;
  int local_14;
  
  local_48 = 0;
  uStack_18 = param_1;
  local_14 = param_2;
  if (param_2 != 0) {
    uVar2 = 0;
    do {
      iVar1 = FUN_00030918(&local_14,uVar2);
      if (iVar1 != 0) {
        auStack_44[local_48] = (short)uVar2;
        local_48 = local_48 + 1;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x14);
  }
  block_copy(param_1,&local_48,0x2c);
  return;
}



/* 0002aebc  FUN_0002aebc */

undefined4 FUN_0002aebc(ushort *param_1,int param_2,ushort *param_3,uint param_4)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined4 uVar4;
  
  if (param_4 < *param_3 + 6) {
    uVar4 = 0xc;
  }
  else {
    uVar1 = *param_1;
    if (((uVar1 < 6) ||
        ((((0xc80 < uVar1 && (uVar1 != 0xffff)) || (uVar2 = param_1[1], uVar2 < 6)) ||
         ((0xc80 < uVar2 && (uVar2 != 0xffff)))))) ||
       ((uVar1 != 0xffff && ((uVar2 != 0xffff && (uVar2 < uVar1)))))) {
      uVar4 = 7;
    }
    else {
      *(undefined1 *)(param_2 + (uint)*param_3) = 5;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 0x12;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      sVar3 = FUN_000346ce(*param_1,(uint)(ushort)(uVar1 + 1) + param_2);
      uVar1 = *param_3;
      *param_3 = sVar3 + uVar1;
      sVar3 = FUN_000346ce(param_1[1],(uint)(ushort)(sVar3 + uVar1) + param_2);
      *param_3 = sVar3 + *param_3;
      uVar4 = 0;
    }
  }
  return uVar4;
}



/* 0002af44  FUN_0002af44 */

void FUN_0002af44(undefined4 param_1)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_10 = 0;
  uStack_c = 0;
  uStack_8 = param_1;
  FUN_00029360(0x4001,0,&uStack_10);
  return;
}



/* 0002af90  FUN_0002af90 */

void FUN_0002af90(void)

{
  software_interrupt(0x90);
  return;
}



/* 0002afae  debugging_callback_14 */

void debugging_callback_14(void)

{
  FUN_0002f744(0x1a);
  return;
}



/* 0002afb4  debugging_callback_10 */

/* WARNING: Removing unreachable block (ram,0x000310b2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void debugging_callback_10(void)

{
  _DAT_50000508 = 0x4000000;
  return;
}



/* 0002afbc  FUN_0002afbc */

void FUN_0002afbc(int param_1)

{
  short *psVar1;
  
  psVar1 = DAT_0002afdc;
  if ((param_1 == 0) && (*DAT_0002afdc != DAT_0002afdc[-0xb])) {
    *DAT_0002afdc = 0x640;
    psVar1[1] = 0x640;
    psVar1[2] = 0x640;
    psVar1[3] = 0x640;
  }
  return;
}



/* 0002afe0  FUN_0002afe0 */

int FUN_0002afe0(uint param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  uint local_28;
  int local_24;
  undefined2 *local_20;
  undefined4 local_1c;
  
  if (param_1 == 0) {
    cVar1 = *(char *)(param_2 + 4);
    local_28 = param_1;
    if (cVar1 == '\0') {
      *(undefined1 *)(param_2 + 4) = 2;
      local_20 = (undefined2 *)0x0;
      local_1c = 0;
      local_24 = *(int *)(param_2 + 0xc);
      iVar3 = FUN_0003329c(&local_24,&local_28);
      if (iVar3 == 0) {
        iVar3 = 0x8609;
      }
      else {
        *(undefined2 *)(param_2 + 6) = local_20[2];
        *(undefined2 *)(param_2 + 8) = *local_20;
        iVar3 = FUN_00033398(local_20,local_28 & 0xffff);
      }
    }
    else {
      if (cVar1 == '\x01') {
        local_24 = param_2;
        local_20 = (undefined2 *)param_3;
        local_1c = param_4;
        iVar3 = FUN_0003320c(param_2 + 6,0,&local_28,DAT_0002b068);
        puVar2 = DAT_0002b068;
        if (iVar3 == 0) {
          iVar3 = FUN_00033398(local_24,*(undefined2 *)(DAT_0002b068 + 1));
        }
        else {
          *DAT_0002b068 = 0;
          puVar2[1] = 0;
        }
        if (iVar3 != 0x8609) {
          return iVar3;
        }
      }
      else if (cVar1 != '\x02') {
        return 0x860e;
      }
      iVar3 = 0x1d1d;
    }
  }
  else {
    iVar3 = 0x8600;
  }
  return iVar3;
}



/* 0002b06c  FUN_0002b06c */

undefined8 FUN_0002b06c(undefined4 param_1,undefined2 *param_2)

{
  undefined1 uStack_30;
  undefined1 auStack_2f [3];
  undefined2 *local_2c [5];
  undefined2 local_18;
  char local_16;
  
  clear_bytes(local_2c,0x14);
  local_16 = *(char *)(param_2 + 1);
  if (local_16 == '\0') {
    local_16 = '\x01';
  }
  local_18 = *param_2;
  local_2c[0] = &local_18;
  FUN_00033786(*(undefined1 *)(param_2 + 3),&uStack_30);
  FUN_00033786(*(undefined1 *)((int)param_2 + 7),auStack_2f);
  software_interrupt(0xab);
  return CONCAT44(local_2c,param_1);
}



/* 0002b118  FUN_0002b118 */

void FUN_0002b118(void)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 extraout_r3;
  undefined4 unaff_r4;
  uint uVar4;
  undefined4 unaff_lr;
  
  puVar1 = DAT_0002b14c;
  uVar4 = *DAT_0002b14c;
  uVar2 = FUN_000317a4(uVar4);
  FUN_0002f34c(uVar4 & 0xff,(byte)puVar1[1] == uVar2);
  if (DAT_0002b14c[2] == 0 && DAT_0002b14c[3] == 0) {
    return;
  }
  iVar3 = timer_start(*(undefined4 *)(DAT_0002f348 + 8),0x19a,0,extraout_r3,unaff_r4,unaff_lr);
  if (iVar3 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002b150  FUN_0002b150 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002b150(void)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = DAT_0002b18c;
  if ((_DAT_50000510 >> 0x14 & 1) != 0) {
    FUN_0002f5b0();
    return;
  }
  bVar2 = *(char *)(DAT_0002b18c + 1) + 1;
  *(byte *)(DAT_0002b18c + 1) = bVar2;
  if (bVar2 < 0xa0) {
    return;
  }
  FUN_0002f5b0();
                    /* WARNING: Could not recover jumptable at 0x0002b188. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar1 + 4))(*(undefined4 *)(DAT_0002b190 + 0xc),*(undefined4 *)(DAT_0002b190 + 0x10))
  ;
  return;
}



/* 0002b194  FUN_0002b194 */

void FUN_0002b194(int param_1,undefined1 param_2)

{
  if (*DAT_0002b1b4 == param_1) {
    *(undefined1 *)((int)DAT_0002b1b4 + 5) = param_2;
  }
  return;
}



/* 0002b1b8  light_mode_1_pwm */

void light_mode_1_pwm(int param_1)

{
  uint *puVar1;
  int iVar2;
  ushort *puVar3;
  ushort uVar4;
  short sVar5;
  int iVar6;
  uint in_fpscr;
  undefined4 uVar7;
  float fVar8;
  uint uVar9;
  
  iVar6 = DAT_0002b26c;
  if (param_1 == 0) {
    fVar8 = (float)VectorUnsignedToFloat
                             (*(uint *)(DAT_0002b26c + 0xc) >> 0xf & 0xfffefffe,
                              (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar8 * *(float *)(DAT_0002b26c + -0x18),3);
    sVar5 = (short)(uVar9 & 0xff);
    if ((uVar9 & 0xff) < 3) {
      sVar5 = 0;
    }
    puVar1 = (uint *)(DAT_0002b26c + 0x2c);
    fVar8 = (float)VectorUnsignedToFloat
                             (*(uint *)(DAT_0002b26c + 0xc) * 2 + 0x14 & 0xffff,
                              (byte)(in_fpscr >> 0x16) & 3);
    uVar7 = VectorFloatToUnsigned(fVar8 * *(float *)(DAT_0002b26c + -0x18),3);
    uVar9 = *(int *)(DAT_0002b26c + -0x14) + 1;
    *(uint *)(DAT_0002b26c + -0x14) = uVar9;
    iVar2 = DAT_0002b26c;
    puVar3 = (ushort *)(DAT_0002b26c + -8);
    if (((*puVar1 >> 2) * 10000) / 1000 <= uVar9) {
      *(undefined4 *)(iVar6 + -0x14) = 0;
      iVar6 = (short)(100 - ((ushort)uVar7 & 0xff)) * 0x640;
      if (iVar6 / 100 == (uint)*puVar3) {
        uVar4 = (ushort)(((short)(100 - sVar5) * 0x640) / 100);
      }
      else {
        uVar4 = (ushort)(iVar6 / 100);
      }
      *puVar3 = uVar4;
      *(ushort *)(iVar2 + -6) = uVar4;
      *(ushort *)(iVar2 + -4) = uVar4;
      *(ushort *)(iVar2 + -2) = *puVar3;
    }
  }
  return;
}



/* 0002b270  light_mode_9_pwm */

void light_mode_9_pwm(int param_1)

{
  short *psVar1;
  
  psVar1 = DAT_0002b28c;
  if ((param_1 == 0) && (*DAT_0002b28c != 0x280)) {
    *DAT_0002b28c = 0x280;
    psVar1[1] = 0x280;
    psVar1[2] = 0x280;
    psVar1[3] = 0x280;
  }
  return;
}



/* 0002b290  light_mode_2_pwm */

void light_mode_2_pwm(int param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint in_fpscr;
  undefined4 uVar9;
  uint uVar10;
  float fVar11;
  uint uVar12;
  float fVar13;
  
  iVar1 = DAT_0002b3ac;
  if (param_1 != 0) {
    return;
  }
  pcVar3 = (char *)(DAT_0002b3ac + -0x20);
  fVar11 = (float)VectorUnsignedToFloat
                            (*(uint *)(DAT_0002b3ac + 0x10) >> 0xf & 0xfffefffe,
                             (byte)(in_fpscr >> 0x16) & 3);
  uVar12 = VectorFloatToUnsigned(fVar11 * *(float *)(DAT_0002b3ac + -0x18),3);
  sVar4 = (short)(uVar12 & 0xff);
  if ((uVar12 & 0xff) < 2) {
    sVar4 = 0;
  }
  fVar11 = (float)VectorUnsignedToFloat
                            (*(uint *)(DAT_0002b3ac + 0x10) * 2 + 0x14 & 0xffff,
                             (byte)(in_fpscr >> 0x16) & 3);
  uVar9 = VectorFloatToUnsigned(fVar11 * *(float *)(DAT_0002b3ac + -0x18),3);
  uVar6 = ((short)(100 - ((ushort)uVar9 & 0xff)) * 0x640) / 100;
  uVar7 = uVar6 & 0xffff;
  uVar12 = ((short)(100 - sVar4) * 0x640) / 100 & 0xffff;
  uVar8 = uVar12 - uVar7;
  if (0x630 < uVar12) {
    uVar12 = 0x630;
  }
  fVar11 = (float)VectorUnsignedToFloat
                            (*(undefined4 *)(DAT_0002b3ac + 0x30),(byte)(in_fpscr >> 0x16) & 3);
  fVar13 = (float)VectorUnsignedToFloat(uVar8 & 0xffff,(byte)(in_fpscr >> 0x16) & 3);
  uVar10 = VectorFloatToUnsigned((fVar11 * 0.5) / fVar13,3);
  uVar8 = *(int *)(DAT_0002b3ac + -0x14) + 1;
  *(uint *)(DAT_0002b3ac + -0x14) = uVar8;
  iVar2 = DAT_0002b3ac;
  if (uVar8 < ((uVar10 & 0xffff) * 10000) / 1000) {
    return;
  }
  *(undefined4 *)(iVar1 + -0x14) = 0;
  uVar8 = (uint)*(ushort *)(iVar1 + -0x1c);
  if ((uVar8 < uVar7) || (uVar12 < uVar8)) {
    *(short *)(iVar1 + -0x1c) = (short)uVar12;
    *pcVar3 = '\0';
  }
  else if (*pcVar3 != '\0') {
    *(short *)(iVar1 + -0x1c) = (short)(uVar8 - 1);
    if ((uVar8 - 1 & 0xffff) <= uVar7) {
      *pcVar3 = '\0';
      *(short *)(iVar1 + -0x1c) = (short)uVar6;
    }
    goto LAB_0002b398;
  }
  uVar5 = *(short *)(iVar1 + -0x1c) + 1;
  *(ushort *)(iVar1 + -0x1c) = uVar5;
  if (uVar12 <= uVar5) {
    *pcVar3 = '\x01';
    *(short *)(iVar1 + -0x1c) = (short)uVar12;
  }
LAB_0002b398:
  uVar5 = *(ushort *)(iVar1 + -0x1c);
  if (0x620 < uVar5) {
    uVar5 = 0x640;
  }
  *(ushort *)(iVar2 + -8) = uVar5;
  *(ushort *)(iVar2 + -6) = uVar5;
  *(ushort *)(iVar2 + -4) = uVar5;
  *(ushort *)(iVar2 + -2) = uVar5;
  return;
}



/* 0002b3b0  light_mode_4_pwm */

void light_mode_4_pwm(int param_1)

{
  int iVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  ushort uVar5;
  uint in_fpscr;
  float fVar6;
  undefined4 uVar7;
  uint uVar8;
  
  iVar4 = DAT_0002b47c;
  if (param_1 == 0) {
    fVar6 = (float)VectorUnsignedToFloat
                             (*(uint *)(DAT_0002b47c + 0x14) * 2 + 0x14 & 0xffff,
                              (byte)(in_fpscr >> 0x16) & 3);
    uVar7 = VectorFloatToUnsigned(fVar6 * *(float *)(DAT_0002b47c + -0x18),3);
    fVar6 = (float)VectorUnsignedToFloat
                             (*(uint *)(DAT_0002b47c + 0x14) >> 0xf & 0xfffefffe,
                              (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar6 * *(float *)(DAT_0002b47c + -0x18),3);
    uVar5 = (ushort)(uVar8 & 0xff);
    if ((uVar8 & 0xff) < 3) {
      uVar5 = 0;
    }
    cVar2 = *(char *)(DAT_0002b47c + -0x1f);
    if (((uint)(*(int *)(DAT_0002b47c + 0x34) * 10000) / 1000 & 0xffff) <
        *(uint *)(DAT_0002b47c + -0x14)) {
      cVar2 = cVar2 + -1;
      *(undefined4 *)(DAT_0002b47c + -0x14) = 0;
      *(char *)(iVar4 + -0x1f) = cVar2;
      if (cVar2 < '\x01') {
        *(undefined1 *)(iVar4 + -0x1f) = 4;
        return;
      }
    }
    else {
      *(uint *)(DAT_0002b47c + -0x14) = *(uint *)(DAT_0002b47c + -0x14) + 1;
      uVar8 = 1;
      do {
        uVar3 = (ushort)uVar7 & 0xff;
        if ((int)cVar2 == uVar8) {
          uVar3 = uVar5;
        }
        iVar1 = uVar8 * 2;
        uVar8 = uVar8 + 1 & 0xff;
        *(short *)(iVar4 + iVar1 + -10) = (short)(((short)(100 - uVar3) * 0x640) / 100);
      } while (uVar8 < 5);
    }
  }
  return;
}



/* 0002b480  light_mode_5_pwm */

void light_mode_5_pwm(int param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 *puVar3;
  short sVar4;
  uint uVar5;
  uint in_fpscr;
  float fVar6;
  int iVar7;
  undefined4 uVar8;
  
  puVar3 = DAT_0002b534;
  if (param_1 != 0) {
    return;
  }
  fVar6 = (float)VectorUnsignedToFloat
                           (*(undefined4 *)(DAT_0002b534 + 0x10),(byte)(in_fpscr >> 0x16) & 3);
  iVar7 = VectorFloatToUnsigned((fVar6 * DAT_0002b538) / DAT_0002b53c,3);
  fVar6 = (float)VectorUnsignedToFloat(iVar7 + 2U & 0xff,(byte)(in_fpscr >> 0x16) & 3);
  uVar8 = VectorFloatToUnsigned(fVar6 * *(float *)(DAT_0002b534 + -8),3);
  uVar2 = (ushort)uVar8 & 0xff;
  uVar5 = *(int *)(DAT_0002b534 + -6) + 1;
  *(uint *)(DAT_0002b534 + -6) = uVar5;
  if (uVar5 < 0x4e21) {
    if (uVar5 < 0x2af9) {
      if (uVar5 < 0x2711) {
        if ((3000 < uVar5) || ((uVar5 < 0x7d1 && (1000 < uVar5)))) goto LAB_0002b512;
        sVar4 = 100 - uVar2;
      }
      else {
        sVar4 = 0x55 - uVar2;
      }
      *puVar3 = (short)((sVar4 * 0x640) / 100);
      goto LAB_0002b528;
    }
  }
  else {
    *(undefined4 *)(puVar3 + -6) = 0;
  }
LAB_0002b512:
  *puVar3 = 0x640;
LAB_0002b528:
  uVar1 = *puVar3;
  puVar3[1] = uVar1;
  puVar3[2] = uVar1;
  puVar3[3] = uVar1;
  return;
}



/* 0002b540  light_mode_0_pwm */

void light_mode_0_pwm(int param_1)

{
  ushort *puVar1;
  uint in_fpscr;
  float fVar2;
  int iVar3;
  undefined4 uVar4;
  
  puVar1 = DAT_0002b5c0;
  if (param_1 == 0) {
    fVar2 = (float)VectorUnsignedToFloat
                             (*(undefined4 *)(DAT_0002b5c0 + 6),(byte)(in_fpscr >> 0x16) & 3);
    iVar3 = VectorFloatToUnsigned((fVar2 * DAT_0002b5c4) / DAT_0002b5c8,3);
    fVar2 = (float)VectorUnsignedToFloat(iVar3 + 0xfU & 0xff,(byte)(in_fpscr >> 0x16) & 3);
    uVar4 = VectorFloatToUnsigned(fVar2 * *(float *)(DAT_0002b5c0 + -8),3);
    iVar3 = (short)(100 - ((ushort)uVar4 & 0xff)) * 0x640;
    if (iVar3 / 100 != (uint)*DAT_0002b5c0) {
      *DAT_0002b5c0 = (ushort)(iVar3 / 100);
      puVar1[1] = (ushort)(iVar3 / 100);
      puVar1[2] = (ushort)(iVar3 / 100);
      puVar1[3] = (ushort)(iVar3 / 100);
    }
  }
  return;
}



/* 0002b5cc  light_mode_10_pwm */

void light_mode_10_pwm(int param_1)

{
  short *psVar1;
  
  psVar1 = DAT_0002b5e8;
  if ((param_1 == 0) && (*DAT_0002b5e8 != 0x5f0)) {
    *DAT_0002b5e8 = 0x5f0;
    psVar1[1] = 0x5f0;
    psVar1[2] = 0x5f0;
    psVar1[3] = 0x5f0;
  }
  return;
}



/* 0002b5ec  light_mode_3_pwm */

void light_mode_3_pwm(int param_1)

{
  ushort *puVar1;
  int iVar2;
  uint in_fpscr;
  float fVar3;
  undefined4 uVar4;
  
  puVar1 = DAT_0002b658;
  if (param_1 == 0) {
    fVar3 = (float)VectorUnsignedToFloat
                             (*(undefined4 *)(DAT_0002b658 + 8),(byte)(in_fpscr >> 0x16) & 3);
    uVar4 = VectorFloatToUnsigned(((fVar3 * 10.0) / DAT_0002b65c) * *(float *)(DAT_0002b658 + -8),3)
    ;
    iVar2 = (short)(100 - ((short)uVar4 + 2U & 0xff)) * 0x640;
    if (iVar2 / 100 != (uint)*DAT_0002b658) {
      *DAT_0002b658 = (ushort)(iVar2 / 100);
      puVar1[1] = (ushort)(iVar2 / 100);
      puVar1[2] = (ushort)(iVar2 / 100);
      puVar1[3] = (ushort)(iVar2 / 100);
    }
  }
  return;
}



/* 0002b660  light_mode_7_pwm */

void light_mode_7_pwm(int param_1)

{
  short *psVar1;
  short sVar2;
  int iVar3;
  
  psVar1 = DAT_0002b698;
  if (param_1 == 0) {
    iVar3 = *(int *)(DAT_0002b698 + -6);
    *(uint *)(DAT_0002b698 + -6) = iVar3 + 1U;
    if (999 < iVar3 + 1U) {
      psVar1[-0xffffffff00000006] = 0;
      psVar1[-0xffffffff00000005] = 0;
      sVar2 = 0x640;
      if (*psVar1 == 0x640) {
        sVar2 = 0x5f0;
      }
      *psVar1 = sVar2;
      psVar1[1] = sVar2;
      psVar1[2] = sVar2;
      psVar1[3] = *psVar1;
    }
  }
  return;
}



/* 0002b69c  light_mode_8_pwm */

void light_mode_8_pwm(int param_1)

{
  int iVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  float fVar8;
  
  iVar1 = DAT_0002b72c;
  iVar5 = *(int *)(DAT_0002b72c + 0x3c);
  if (iVar5 == 0) {
    fVar8 = 30.0;
  }
  else {
    if ((iVar5 == 3) || (iVar5 == 6)) {
      uVar4 = 5;
      goto LAB_0002b6d0;
    }
    fVar8 = 20.0;
  }
  uVar7 = VectorFloatToUnsigned(*(float *)(DAT_0002b72c + -0x18) * fVar8,3);
  uVar4 = (ushort)uVar7 & 0xff;
LAB_0002b6d0:
  if (0 < *(int *)(DAT_0002b72c + 0x40)) {
    uVar4 = 0x28;
  }
  if (param_1 == 0) {
    uVar6 = *(int *)(DAT_0002b72c + -0x14) + 1;
    puVar2 = (undefined2 *)(DAT_0002b72c + -8);
    *(uint *)(DAT_0002b72c + -0x14) = uVar6;
    if (uVar6 < 0x3a99) {
      uVar3 = 0x640;
      if ((uVar6 < 0x1f41) && ((uVar6 / 500 & 1) == 0)) {
        uVar3 = (undefined2)(((short)(100 - uVar4) * 0x640) / 100);
      }
      *puVar2 = uVar3;
    }
    else {
      *(undefined4 *)(iVar1 + -0x14) = 0;
    }
    uVar3 = *puVar2;
    *(undefined2 *)(iVar1 + -6) = uVar3;
    *(undefined2 *)(iVar1 + -4) = uVar3;
    *(undefined2 *)(iVar1 + -2) = uVar3;
  }
  return;
}



/* 0002b730  FUN_0002b730 */

void FUN_0002b730(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0002f6e0(DAT_0002b744,0x6c,param_1,param_2,param_3);
  return;
}



/* 0002b748  FUN_0002b748 */

void FUN_0002b748(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined1 *puVar1;
  uint local_18;
  
  puVar1 = DAT_0002b794;
  *DAT_0002b794 = (char)param_1;
  local_18 = param_4 & 0xffffff00;
  if ((param_1 != 0x10) && (param_1 != 9)) {
    FUN_0002c59c(&local_18);
    if (((local_18 & 0xff) != 0) && ((local_18 & 0xff) != 1)) {
      FUN_0002f938(1,0);
    }
  }
  block_copy(puVar1 + 1,param_2,param_3);
  FUN_0002f72c(DAT_0002b798,0x6c,DAT_0002b794,param_3 + 1U & 0xff);
  return;
}



/* 0002b79c  FUN_0002b79c */

void FUN_0002b79c(void)

{
  return;
}



/* 0002b7a0  FUN_0002b7a0 */

undefined4 FUN_0002b7a0(int *param_1)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  
  pbVar2 = DAT_0002b7dc;
  bVar1 = *DAT_0002b7dc;
  if (bVar1 == DAT_0002b7dc[1]) {
    *param_1 = 0;
    return 0;
  }
  *DAT_0002b7dc = bVar1 + 1;
  if (bVar1 == 1) {
    *pbVar2 = 0;
  }
  iVar3 = *(int *)(DAT_0002b7dc + (uint)*pbVar2 * 4 + 0xc);
  *param_1 = iVar3;
  *(uint *)(pbVar2 + 8) = *(int *)(pbVar2 + 8) + iVar3 & 0xffffff;
  return 1;
}



/* 0002b7e0  FUN_0002b7e0 */

undefined4 FUN_0002b7e0(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if (DAT_0002b7f0 <= param_2) {
    uVar1 = 2;
  }
  return uVar1;
}



/* 0002b7f4  pack_target_fields */

void pack_target_fields(int param_1)

{
  byte bVar1;
  byte *pbVar2;
  float fVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  
  fVar3 = DAT_0002ba20;
  pbVar2 = DAT_0002ba1c;
  uVar4 = 0;
  uVar6 = 0;
  uVar5 = 0;
  uVar7 = 0;
  switch(*(undefined4 *)(param_1 + 4)) {
  case 8:
    iVar8 = VectorFloatToUnsigned(*(float *)(param_1 + 0x44) / DAT_0002ba20 + 0.5,3);
    uVar7 = (uint)DAT_0002ba1c[7] << 8 | iVar8 << 0x1c;
    uVar5 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x40));
    uVar5 = (uVar5 & 3) << 6;
  case 7:
    uVar4 = VectorFloatToUnsigned(*(float *)(param_1 + 0x3c) / fVar3 + 0.5,3);
    uVar7 = uVar7 & 0xffff00 | (uint)pbVar2[6] | (uVar7 >> 0x18 | uVar4 & 0xf) << 0x18;
    uVar4 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x38));
    uVar5 = uVar5 | (uVar4 & 3) << 4;
  case 6:
    bVar1 = pbVar2[5];
    uVar4 = VectorFloatToUnsigned(*(float *)(param_1 + 0x34) / fVar3 + 0.5,3);
    uVar7 = uVar7 | (uVar4 & 0xf) << 0x14;
    uVar4 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x30));
    uVar5 = (uint)bVar1 << 0x18 | uVar5 | (uVar4 & 3) << 2;
  case 5:
    bVar1 = pbVar2[4];
    uVar4 = VectorFloatToUnsigned(*(float *)(param_1 + 0x2c) / fVar3 + 0.5,3);
    uVar7 = uVar7 & 0xff00ffff | (uVar7 >> 0x10 & 0xff | uVar4 & 0xf) << 0x10;
    uVar4 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x28));
    uVar5 = uVar5 & 0xffffff00 | (uint)bVar1 << 0x10 | uVar5 & 0xff | uVar4 & 3;
  case 4:
    iVar8 = VectorFloatToUnsigned(*(float *)(param_1 + 0x24) / fVar3 + 0.5,3);
    uVar6 = (uint)pbVar2[3] << 8 | iVar8 << 0x1c;
    uVar4 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x20));
    uVar4 = (uVar4 & 3) << 6;
  case 3:
    uVar9 = VectorFloatToUnsigned(*(float *)(param_1 + 0x1c) / fVar3 + 0.5,3);
    uVar6 = uVar6 & 0xffff00 | (uint)pbVar2[2] | (uVar6 >> 0x18 | uVar9 & 0xf) << 0x18;
    uVar9 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x18));
    uVar4 = uVar4 | (uVar9 & 3) << 4;
  case 2:
    bVar1 = pbVar2[1];
    uVar9 = VectorFloatToUnsigned(*(float *)(param_1 + 0x14) / fVar3 + 0.5,3);
    uVar6 = uVar6 | (uVar9 & 0xf) << 0x14;
    uVar9 = FUN_0002b7e0(*(undefined4 *)(param_1 + 0x10));
    uVar4 = (uint)bVar1 << 0x18 | uVar4 | (uVar9 & 3) << 2;
  case 1:
    bVar1 = *pbVar2;
    uVar9 = VectorFloatToUnsigned(*(float *)(param_1 + 0xc) / fVar3 + 0.5,3);
    uVar6 = uVar6 & 0xff00ffff | (uVar6 >> 0x10 & 0xff | uVar9 & 0xf) << 0x10;
    uVar9 = FUN_0002b7e0(*(undefined4 *)(param_1 + 8));
    uVar4 = uVar4 & 0xffffff00 | (uint)bVar1 << 0x10 | uVar4 & 0xff | uVar9 & 3;
  default:
    iVar8 = DAT_0002ba24;
    *(uint *)(DAT_0002ba24 + 0x1e) = uVar4;
    *(uint *)(iVar8 + 0x22) = uVar6;
    *(uint *)(iVar8 + 0x26) = uVar5;
    *(uint *)(iVar8 + 0x2a) = uVar7;
    *(undefined1 *)(iVar8 + 2) = *(undefined1 *)(param_1 + 4);
    return;
  }
}



/* 0002ba28  FUN_0002ba28 */

undefined4 FUN_0002ba28(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uStack_20;
  
  puVar1 = DAT_0002ba70;
  uStack_20 = param_4;
  puVar2 = (undefined4 *)FUN_000308aa(*DAT_0002ba70,&uStack_20);
  if (puVar2 == (undefined4 *)0x0) {
    uVar3 = 4;
  }
  else {
    clear_bytes(puVar2,0x1c);
    *(undefined1 *)(puVar2 + 1) = 1;
    puVar2[5] = param_3;
    *puVar2 = param_1;
    puVar2[2] = param_4;
    puVar2[3] = param_2 >> 0xc;
    FUN_000308ec(*puVar1,&uStack_20);
    FUN_00032f50();
    uVar3 = 0;
  }
  return uVar3;
}



/* 0002ba74  FUN_0002ba74 */

void FUN_0002ba74(undefined1 *param_1,undefined1 *param_2)

{
  switch(*param_1) {
  case 1:
    *param_2 = 0;
    break;
  case 2:
    *param_2 = 1;
    *(undefined2 *)(param_2 + 0xc) = *(undefined2 *)(param_1 + 8);
    *(undefined2 *)(param_2 + 0xe) = *(undefined2 *)(param_1 + 4);
    *(undefined4 *)(param_2 + 8) = *(undefined4 *)(param_1 + 0xc);
    param_2[0x10] = 0;
    return;
  case 3:
    *param_2 = 2;
    *(undefined2 *)(param_2 + 0xc) = *(undefined2 *)(param_1 + 8);
    *(undefined2 *)(param_2 + 0xe) = *(undefined2 *)(param_1 + 4);
    *(undefined4 *)(param_2 + 8) = *(undefined4 *)(param_1 + 0xc);
    param_2[0x10] = param_1[0x16] == '\x06';
    return;
  case 4:
    *param_2 = 3;
    *(undefined2 *)(param_2 + 0xc) = *(undefined2 *)(param_1 + 6);
    *(undefined2 *)(param_2 + 0xe) = *(undefined2 *)(param_1 + 8);
    *(undefined4 *)(param_2 + 8) = *(undefined4 *)(param_1 + 0xc);
    return;
  case 5:
    *param_2 = 4;
    *(undefined2 *)(param_2 + 0xc) = *(undefined2 *)(param_1 + 6);
    *(undefined2 *)(param_2 + 0xe) = 0;
    *(undefined4 *)(param_2 + 8) = 0;
    return;
  case 6:
    *param_2 = 5;
    return;
  }
  return;
}



/* 0002bae8  FUN_0002bae8 */

void FUN_0002bae8(int *param_1,undefined4 param_2)

{
  undefined1 local_28 [4];
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  
  if (*(int *)(*param_1 + 8) == 0) {
    return;
  }
  clear_bytes(local_28,0x18);
  local_14 = param_1[2];
  if ((char)param_1[1] == '\0') {
    local_28[0] = 1;
    local_20 = param_1[4];
    local_1c = param_1[3];
  }
  else {
    if ((char)param_1[1] != '\x01') goto LAB_0002bb30;
    local_28[0] = 2;
    local_20 = param_1[3] << 0xc;
  }
  local_18 = param_1[5];
LAB_0002bb30:
  local_24 = param_2;
  (**(code **)(*param_1 + 8))(local_28);
  return;
}



/* 0002bb3c  FUN_0002bb3c */

void FUN_0002bb3c(undefined4 param_1)

{
  int iVar1;
  code *pcVar2;
  uint uVar3;
  
  iVar1 = DAT_0002bb58;
  uVar3 = 0;
  do {
    pcVar2 = *(code **)(iVar1 + uVar3 * 4);
    if (pcVar2 != (code *)0x0) {
      (*pcVar2)(param_1);
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 4);
  return;
}



/* 0002bb5c  FUN_0002bb5c */

ulonglong FUN_0002bb5c(undefined4 param_1,undefined4 param_2)

{
  return CONCAT44(param_2,param_1) & 0x7fffffffffffffff;
}



/* 0002bb74  FUN_0002bb74 */

void FUN_0002bb74(void)

{
  return;
}



/* 0002bb78  FUN_0002bb78 */

undefined4 FUN_0002bb78(void)

{
  undefined1 *puVar1;
  undefined4 in_r3;
  undefined4 uStack_8;
  
  if (*DAT_0002bbb0 == '\0') {
    return 0x8601;
  }
  uStack_8 = in_r3;
  puVar1 = (undefined1 *)FUN_00032dcc(&uStack_8);
  if (puVar1 == (undefined1 *)0x0) {
    return 0x8607;
  }
  *puVar1 = 6;
  FUN_00032de8(&uStack_8);
  if (*DAT_0002bbb4 != '\0') {
    DAT_0002bbb4[0xc] = '\x01';
  }
  FUN_00032f74();
  return 0;
}



/* 0002bbb8  FUN_0002bbb8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0002bbb8(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 uVar5;
  undefined1 auStack_30 [20];
  undefined1 auStack_1c [8];
  
  clear_bytes(auStack_30,0x14);
  pcVar1 = DAT_0002bc88;
  if (*DAT_0002bc88 != '\0') {
LAB_0002bbca:
    FUN_0002bb3c(auStack_30);
    return 0;
  }
  iVar2 = FUN_00030942(DAT_0002bc88 + 4);
  iVar3 = DAT_0002bc8c;
  if (iVar2 != 0) {
    return 0;
  }
  iVar2 = _DAT_00000ff8;
  if (_DAT_00000ff8 == -1) {
    iVar2 = _DAT_10001014;
  }
  if (iVar2 == -1) {
    iVar2 = _DAT_10000014 * _DAT_10000010;
  }
  *(int *)(DAT_0002bc8c + 0x10) = iVar2;
  *(int *)(iVar3 + 0xc) = iVar2 + -0x3000;
  iVar3 = FUN_00030cbe(iVar3,DAT_0002bc90,0);
  if (iVar3 != 0) {
    return iVar3;
  }
  FUN_00030884(*DAT_0002bc98,DAT_0002bc94,0x8c,0x1c);
  iVar3 = FUN_000329e8();
  if ((iVar3 == 0) || (iVar3 == 2)) {
    return 0x860a;
  }
  if (iVar3 == 6) {
    *pcVar1 = '\x01';
    pcVar1[4] = '\0';
    pcVar1[5] = '\0';
    pcVar1[6] = '\0';
    pcVar1[7] = '\0';
    goto LAB_0002bbca;
  }
  puVar4 = (undefined1 *)FUN_00032dcc(auStack_1c);
  if (puVar4 == (undefined1 *)0x0) {
    return 0x8607;
  }
  *puVar4 = 1;
  switch(iVar3) {
  case 1:
  case 3:
    puVar4[4] = 0;
    break;
  case 5:
  case 7:
    puVar4[4] = 1;
    break;
  case 9:
  case 0xb:
    uVar5 = 3;
    goto LAB_0002bc72;
  case 10:
    uVar5 = 2;
LAB_0002bc72:
    puVar4[4] = uVar5;
  }
  FUN_00032de8(auStack_1c);
  FUN_00032f74();
  return 0;
}



/* 0002bc9c  FUN_0002bc9c */

undefined4 FUN_0002bc9c(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint local_10;
  
  if (param_1 == 0) {
    return 0x8604;
  }
  local_10 = param_4;
  iVar1 = FUN_0003329c(param_1,&local_10);
  if (iVar1 == 0) {
    return 0x8609;
  }
  iVar1 = DAT_0002bce0 + (local_10 & 0xffff) * 0x14;
  if ((*(int *)(iVar1 + 0xc) == 0) || (*(char *)(param_1 + 10) == '\0')) {
    return 0x8605;
  }
  *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + -1;
  *(undefined1 *)(param_1 + 10) = 0;
  return 0;
}



/* 0002bce4  FUN_0002bce4 */

void FUN_0002bce4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_18 = param_1;
  uStack_14 = param_2;
  uStack_10 = param_3;
  uStack_c = param_4;
  FUN_0003320c(&uStack_18,&uStack_14);
  return;
}



/* 0002bcf4  FUN_0002bcf4 */

undefined4 FUN_0002bcf4(int param_1,undefined4 *param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint local_18;
  
  if ((param_1 == 0) || (param_2 == (undefined4 *)0x0)) {
    return 0x8604;
  }
  local_18 = param_4;
  iVar1 = FUN_0003329c(param_1,&local_18);
  if (iVar1 == 0) {
    return 0x8609;
  }
  uVar2 = *(undefined4 *)(param_1 + 4);
  FUN_00030948(DAT_0002bd3c + (local_18 & 0xffff) * 0x14 + 0xc,1);
  *param_2 = uVar2;
  param_2[1] = *(int *)(param_1 + 4) + 0xc;
  *(undefined1 *)(param_1 + 10) = 1;
  return 0;
}



/* 0002bd40  FUN_0002bd40 */

/* WARNING: Removing unreachable block (ram,0x00034918) */
/* WARNING: Removing unreachable block (ram,0x0003495c) */

int FUN_0002bd40(undefined4 *param_1,short *param_2)

{
  short sVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  uint auStack_28 [2];
  
  if (param_1 == (undefined4 *)0x0) {
    return 0x8604;
  }
  auStack_28[1] = 3;
  auStack_28[0] = 0;
  if (*DAT_000349d4 == '\0') {
    iVar2 = 0x8601;
  }
  else if (param_2 == (short *)0x0) {
    iVar2 = 0x8604;
  }
  else if ((*param_2 == -1) || (param_2[1] == 0)) {
    iVar2 = 0x8603;
  }
  else {
    iVar2 = FUN_0002c368(*(undefined4 *)(param_2 + 2));
    if (iVar2 == 0) {
      iVar2 = 0x8602;
    }
    else {
      sVar1 = param_2[4];
      iVar2 = FUN_00034aec(sVar1,auStack_28);
      if (iVar2 == 0) {
        puVar3 = (undefined1 *)FUN_00032dcc(auStack_28 + 1);
        if (puVar3 == (undefined1 *)0x0) {
          FUN_00034ad4(sVar1,auStack_28[0] & 0xffff);
          iVar2 = 0x8607;
        }
        else {
          *puVar3 = 3;
          puVar3[0x16] = 0;
          *(undefined2 *)(puVar3 + 0x14) = (undefined2)auStack_28[0];
          *(undefined4 *)(puVar3 + 0x10) = *(undefined4 *)(param_2 + 2);
          uVar4 = FUN_00030948(DAT_000349d4 + -0xc,1);
          *(undefined4 *)(puVar3 + 0xc) = uVar4;
          *(short *)(puVar3 + 8) = *param_2;
          *(short *)(puVar3 + 4) = param_2[1];
          *(short *)(puVar3 + 6) = sVar1;
          puVar3[0x16] = 4;
          *(undefined4 *)(puVar3 + 0x18) = *param_1;
          *(undefined2 *)(puVar3 + 10) = 0;
          FUN_00032de8(auStack_28 + 1);
          if (param_1 != (undefined4 *)0x0) {
            param_1[1] = 0;
            iVar2 = DAT_000349d8;
            *param_1 = *(undefined4 *)(puVar3 + 0xc);
            *(undefined1 *)((int)param_1 + 10) = 0;
            *(undefined2 *)(param_1 + 2) = *(undefined2 *)(iVar2 + 8);
          }
          FUN_00032f74();
          iVar2 = 0;
        }
      }
    }
  }
  return iVar2;
}



/* 0002bd50  FUN_0002bd50 */

/* WARNING: Removing unreachable block (ram,0x00034918) */
/* WARNING: Removing unreachable block (ram,0x000349a4) */

int FUN_0002bd50(undefined4 *param_1,short *param_2)

{
  short sVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  uint local_28 [2];
  
  local_28[1] = 2;
  local_28[0] = 0;
  if (*DAT_000349d4 == '\0') {
    iVar2 = 0x8601;
  }
  else if (param_2 == (short *)0x0) {
    iVar2 = 0x8604;
  }
  else if ((*param_2 == -1) || (param_2[1] == 0)) {
    iVar2 = 0x8603;
  }
  else {
    iVar2 = FUN_0002c368(*(undefined4 *)(param_2 + 2));
    if (iVar2 == 0) {
      iVar2 = 0x8602;
    }
    else {
      sVar1 = param_2[4];
      iVar2 = FUN_00034aec(sVar1,local_28);
      if (iVar2 == 0) {
        puVar3 = (undefined1 *)FUN_00032dcc(local_28 + 1);
        if (puVar3 == (undefined1 *)0x0) {
          FUN_00034ad4(sVar1,local_28[0] & 0xffff);
          iVar2 = 0x8607;
        }
        else {
          *puVar3 = 2;
          puVar3[0x16] = 0;
          *(undefined2 *)(puVar3 + 0x14) = (undefined2)local_28[0];
          *(undefined4 *)(puVar3 + 0x10) = *(undefined4 *)(param_2 + 2);
          uVar4 = FUN_00030948(DAT_000349d4 + -0xc,1);
          *(undefined4 *)(puVar3 + 0xc) = uVar4;
          *(short *)(puVar3 + 8) = *param_2;
          *(short *)(puVar3 + 4) = param_2[1];
          *(short *)(puVar3 + 6) = sVar1;
          *(undefined2 *)(puVar3 + 10) = 0;
          FUN_00032de8(local_28 + 1);
          if (param_1 != (undefined4 *)0x0) {
            param_1[1] = 0;
            iVar2 = DAT_000349d8;
            *param_1 = *(undefined4 *)(puVar3 + 0xc);
            *(undefined1 *)((int)param_1 + 10) = 0;
            *(undefined2 *)(param_1 + 2) = *(undefined2 *)(iVar2 + 8);
          }
          FUN_00032f74();
          iVar2 = 0;
        }
      }
    }
  }
  return iVar2;
}



/* 0002bd58  FUN_0002bd58 */

undefined4 FUN_0002bd58(undefined4 param_1)

{
  if (*(int *)(DAT_0002bd80 + 0x10) == 4) {
    return 0x860b;
  }
  *(undefined4 *)(DAT_0002bd84 + *(int *)(DAT_0002bd80 + 0x10) * 4) = param_1;
  FUN_00030948(DAT_0002bd80 + 0x10,1);
  return 0;
}



/* 0002bd88  FUN_0002bd88 */

void FUN_0002bd88(int *param_1,undefined1 *param_2)

{
  *param_2 = *(undefined1 *)(*param_1 + (param_1[2] & (uint)*(ushort *)(param_1 + 1)));
  param_1[2] = param_1[2] + 1;
  return;
}



/* 0002bd9c  FUN_0002bd9c */

void FUN_0002bd9c(int *param_1,undefined1 param_2)

{
  *(undefined1 *)(*param_1 + (param_1[3] & (uint)*(ushort *)(param_1 + 1))) = param_2;
  param_1[3] = param_1[3] + 1;
  return;
}



/* 0002bdae  FUN_0002bdae */

void FUN_0002bdae(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 0) {
    FUN_00030902();
    return;
  }
  FUN_0003092e();
  return;
}



/* 0002bdb8  FUN_0002bdb8 */

undefined8 FUN_0002bdb8(int param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)
           FUN_00029bec(*(undefined4 *)(param_1 + 0xd4),*(undefined2 *)(param_1 + 0xd8),1);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = param_2;
  }
  software_interrupt(0x72);
  return CONCAT44(param_1 + 0xd4,param_1 + 0x54);
}



/* 0002bde6  FUN_0002bde6 */

void FUN_0002bde6(void)

{
  undefined2 uVar1;
  undefined1 uStack00000000;
  undefined1 auStack_30 [32];
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  local_8[0] = 0x11;
  clear_bytes(auStack_30,0x20);
  FUN_000305c4(auStack_30);
  uVar1 = FUN_000264ac(auStack_30);
  software_interrupt(0x7c);
  if (local_8 != (undefined1 *)0x0) {
    FUN_00029390(local_8,auStack_30,uVar1);
  }
  local_c = 0x1900000;
  local_10 = 0x64000a;
  software_interrupt(0x7a);
  if (&uStack00000000 != &MemManage) {
    FUN_00029390();
  }
  return;
}



/* 0002be4c  FUN_0002be4c */

void FUN_0002be4c(undefined4 param_1,short *param_2)

{
  if ((param_2[1] == *(short *)(DAT_0002be68 + 2)) && (*param_2 == 0xa77)) {
    *(short *)(DAT_0002be68 + 4) = param_2[2] + -3;
  }
  return;
}



/* 0002be6c  FUN_0002be6c */

undefined4 FUN_0002be6c(int param_1)

{
  byte *pbVar1;
  undefined4 uVar2;
  
  pbVar1 = DAT_0002bee8;
  if (param_1 != 0) {
    return 0x8600;
  }
  if (DAT_0002bee8[0xc] == 0) {
    FUN_0002bfd0();
  }
  else {
    DAT_0002bee8[0xc] = 0;
  }
  if (*pbVar1 < 8) {
                    /* WARNING: Could not recover jumptable at 0x0002be8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*(code *)(&switchD_0002be8c::switchdataD_0002be90 +
                      (uint)(&switchD_0002be8c::switchdataD_0002be90)[*pbVar1] * 2))();
    return uVar2;
  }
  return 0x860e;
}



/* 0002bfd0  FUN_0002bfd0 */

void FUN_0002bfd0(void)

{
  uint uVar1;
  
  uVar1 = (uint)*DAT_0002c038;
  if (uVar1 < 8) {
                    /* WARNING: Could not recover jumptable at 0x0002bfdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0002bfdc::switchdataD_0002bfe0 +
              (uint)(&switchD_0002bfdc::switchdataD_0002bfe0)[uVar1] * 2))(uVar1,1);
    return;
  }
  return;
}



/* 0002c040  FUN_0002c040 */

void FUN_0002c040(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = DAT_0002c068;
  uVar3 = *DAT_0002c068;
  iVar2 = DAT_0002c06c + -0x28 + (uint)*(ushort *)(DAT_0002c06c + 2) * 0x14;
  *DAT_0002c068 = *(undefined4 *)(iVar2 + 4);
  *(undefined4 *)(iVar2 + 4) = uVar3;
  *(undefined2 *)(iVar2 + 8) = *(undefined2 *)(puVar1 + 1);
  *(undefined2 *)(puVar1 + 1) = 2;
  *(undefined1 *)(iVar2 + 0x10) = 0;
  return;
}



/* 0002c070  FUN_0002c070 */

undefined4 FUN_0002c070(short *param_1,short *param_2)

{
  if (param_2 < param_1 + (uint)(ushort)param_1[1] * 2 + 6) {
    return 2;
  }
  if (((param_1[2] == -1) || (*param_1 == 0)) || (*(int *)(param_1 + 4) == -1)) {
    return 1;
  }
  return 0;
}



/* 0002c09c  FUN_0002c09c */

undefined4 FUN_0002c09c(int *param_1,int *param_2)

{
  if ((param_1 < param_2) && (*param_1 != -1)) {
    return 1;
  }
  return 0;
}



/* 0002c0ae  idle_blink_callback_14 */

void idle_blink_callback_14(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 0002c0b2  idle_blink_callback_10 */

void idle_blink_callback_10(void)

{
  FUN_0002f750(0x1b);
  return;
}



/* 0002c0b8  idle_callback_14 */

void idle_callback_14(void)

{
  return;
}



/* 0002c0ba  idle_callback_10 */

void idle_callback_10(void)

{
  undefined1 auStack_48 [40];
  uint local_20;
  uint local_10;
  
  FUN_0002f744(0x1b);
  FUN_0002df2c(auStack_48);
  if ((local_20 & 1 << (local_10 & 0xff)) != 0) {
    post_pending_action(4);
  }
  return;
}



/* 0002c0e0  FUN_0002c0e0 */

undefined4 FUN_0002c0e0(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  *(int *)(param_1 + 4) = DAT_0002c10c;
  iVar2 = FUN_00030942(DAT_0002c110);
  if (iVar2 == 0) {
    uVar1 = FUN_000314c0();
    iVar2 = DAT_0002c110;
    *(undefined1 *)(DAT_0002c110 + 0x10) = uVar1;
    FUN_00030884(*(undefined4 *)(DAT_0002c10c + -4),iVar2 + -0x8c,0x8c,0x1c);
  }
  return 0;
}



/* 0002c114  FUN_0002c114 */

undefined4 FUN_0002c114(int param_1,int param_2)

{
  char cVar1;
  ushort uVar2;
  undefined1 *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  
  iVar4 = DAT_0002c1d4;
  puVar3 = DAT_0002c1d0;
  if (param_1 != 0) {
    *(undefined4 *)(DAT_0002c1d0 + 4) = 0;
    return 0x8600;
  }
  cVar1 = *(char *)(param_2 + 4);
  if (cVar1 == '\0') {
    *(undefined1 *)(param_2 + 4) = 1;
    iVar6 = FUN_000329c4();
  }
  else if (cVar1 == '\x01') {
    uVar5 = 0;
    while (*(char *)(DAT_0002c1d4 + uVar5 * 0x14) != '\x02') {
      uVar5 = uVar5 + 1 & 0xffff;
      if (1 < uVar5) {
        *DAT_0002c1d0 = 1;
        *(undefined4 *)(puVar3 + 4) = 0;
        return 0x1d1d;
      }
    }
    *(undefined1 *)(DAT_0002c1d4 + uVar5 * 0x14) = 0;
    iVar6 = FUN_000329a8(*(undefined4 *)(iVar4 + uVar5 * 0x14 + 4));
  }
  else {
    puVar9 = (undefined4 *)(DAT_0002c1d0 + 8);
    if (cVar1 == '\x02') {
      *(undefined1 *)(param_2 + 4) = 0;
      *(undefined2 *)(puVar3 + 0xc) = 2;
      iVar6 = FUN_00030c70(DAT_0002c1d8,*puVar9,1,0);
    }
    else {
      if (cVar1 != '\x03') goto LAB_0002c1c8;
      *(undefined1 *)(param_2 + 4) = 0;
      iVar6 = FUN_000329a8(*puVar9);
      uVar8 = *puVar9;
      uVar2 = *(ushort *)(DAT_0002c1d4 + 0x2a);
      iVar7 = iVar4 + (uint)uVar2 * 0x14;
      *puVar9 = *(undefined4 *)(iVar7 + 4);
      *(undefined4 *)(iVar7 + 4) = uVar8;
      *(undefined2 *)(iVar7 + 8) = *(undefined2 *)(puVar3 + 0xc);
      *(undefined2 *)(puVar3 + 0xc) = 2;
      *(undefined1 *)(iVar4 + (uint)uVar2 * 0x14) = 0;
    }
  }
  if (iVar6 == 0) {
    return 0;
  }
LAB_0002c1c8:
  *(undefined4 *)(puVar3 + 4) = 0;
  return 0x860d;
}



/* 0002c1dc  FUN_0002c1dc */

ushort * FUN_0002c1dc(uint param_1)

{
  ushort *puVar1;
  
  puVar1 = DAT_0002c1ec;
  if (*DAT_0002c1ec != param_1) {
    puVar1 = (ushort *)0x0;
  }
  return puVar1;
}



/* 0002c1f0  FUN_0002c1f0 */

void FUN_0002c1f0(int *param_1,char param_2)

{
  uint uVar1;
  
  FUN_000315b4(*param_1,0x110);
  FUN_000315b4(*param_1,0x120);
  FUN_000315b4(*param_1,0x124);
  FUN_000315b4(*param_1,0x144);
  FUN_000315b4(*param_1,0x158);
  *(undefined4 *)(*param_1 + 0x304) = DAT_0002c274;
  uVar1 = (*param_1 << 0xc) >> 0x18;
  if ((int)uVar1 < 0) {
    *(char *)((uVar1 & 0xf) + 0xe000ed14) = param_2 << 5;
  }
  else {
    *(char *)(uVar1 + 0xe000e400) = param_2 << 5;
  }
  uVar1 = (*param_1 << 0xc) >> 0x18;
  if (-1 < (int)uVar1) {
    *(int *)(&DAT_e000e100 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
  }
  return;
}



/* 0002c324  FUN_0002c324 */

undefined4 FUN_0002c324(ushort *param_1,int param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = (uint)param_1[2];
  uVar1 = param_3;
  if (uVar4 <= param_3) {
    uVar1 = uVar4;
  }
  uVar2 = (uint)param_1[3];
  uVar3 = param_4;
  if (uVar2 <= param_4) {
    uVar3 = uVar2;
  }
  if ((((*(ushort *)(param_2 + 2) < *param_1) || (param_1[1] < *(ushort *)(param_2 + 2))) ||
      ((uint)*(ushort *)(param_2 + 4) < uVar4 - uVar1)) ||
     (((uVar4 + param_3 < (uint)*(ushort *)(param_2 + 4) ||
       ((uint)*(ushort *)(param_2 + 6) < uVar2 - uVar3)) ||
      (uVar2 + param_4 < (uint)*(ushort *)(param_2 + 6))))) {
    return 0;
  }
  return 1;
}



/* 0002c368  FUN_0002c368 */

undefined4 FUN_0002c368(uint param_1)

{
  if ((param_1 & 3) == 0) {
    return 1;
  }
  return 0;
}



/* 0002c374  light_observer_callback_14 */

void light_observer_callback_14(void)

{
  return;
}



/* 0002c376  light_observer_callback_10 */

void light_observer_callback_10(void)

{
  return;
}



/* 0002c378  light_recovery_callback_14 */

void light_recovery_callback_14(void)

{
  *(undefined4 *)(DAT_0002c384 + 0x38) = *(undefined4 *)(DAT_0002c384 + 0x3c);
  apply_selected_light_mode();
  return;
}



/* 0002c388  light_recovery_callback_10 */

void light_recovery_callback_10(void)

{
  return;
}



/* 0002c38a  FUN_0002c38a */

void FUN_0002c38a(undefined2 *param_1)

{
  *param_1 = 0xfb;
  param_1[1] = 0x17;
  *(undefined1 *)(param_1 + 2) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0;
  *(undefined1 *)(param_1 + 3) = 0xfb;
  *(undefined1 *)((int)param_1 + 7) = 0x1b;
  return;
}



/* 0002c3a0  FUN_0002c3a0 */

undefined4 FUN_0002c3a0(int *param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  byte *pbVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  
  pbVar4 = DAT_0002c490;
  iVar3 = DAT_0002c48c;
  bVar2 = false;
  iVar10 = *(int *)(DAT_0002c48c + 4);
  do {
    if (param_1 == (int *)0x0) {
      do {
        while( true ) {
          if (*pbVar4 == pbVar4[1]) {
            if ((bVar2) || (*(int *)(iVar3 + 4) != iVar10)) {
              uVar7 = 1;
            }
            else {
              uVar7 = 0;
            }
            return uVar7;
          }
LAB_0002c3c0:
          uVar8 = (uint)*pbVar4;
          *pbVar4 = (byte)(uVar8 + 1);
          if ((uVar8 + 1 & 0xff) == (uint)pbVar4[2]) {
            *pbVar4 = 0;
          }
          piVar5 = *(int **)(pbVar4 + uVar8 * 0x18 + 8);
          bVar1 = pbVar4[uVar8 * 0x18 + 4];
          if (bVar1 == 1) break;
          if (bVar1 == 2) {
            iVar6 = FUN_00033c44();
            if (iVar6 != 0) {
              bVar2 = true;
            }
            *(undefined1 *)(piVar5 + 4) = 0;
          }
          else if (bVar1 == 3) {
            for (iVar6 = *(int *)(iVar3 + 4); iVar6 != 0; iVar6 = *(int *)(iVar6 + 0x1c)) {
              *(undefined1 *)(iVar6 + 0x10) = 0;
            }
            *(undefined4 *)(iVar3 + 4) = 0;
          }
        }
      } while ((char)piVar5[4] != '\0');
      piVar5[1] = *(int *)(pbVar4 + uVar8 * 0x18 + 0xc);
      piVar5[2] = *(int *)(pbVar4 + uVar8 * 0x18 + 0x10);
      piVar5[3] = *(int *)(pbVar4 + uVar8 * 0x18 + 0x14);
      piVar5[6] = *(int *)(pbVar4 + uVar8 * 0x18 + 0x18);
      piVar9 = param_1;
      if (*(char *)(iVar3 + 3) != '\0') {
        piVar5[1] = 0;
      }
    }
    else {
      if (param_1 == (int *)0x0) goto LAB_0002c3c0;
      piVar9 = (int *)param_1[7];
      piVar5 = param_1;
    }
    uVar8 = piVar5[1] - *(int *)(iVar3 + 8) & 0xffffff;
    if (uVar8 < DAT_0002c494) {
      iVar6 = uVar8 + piVar5[2];
LAB_0002c450:
      *piVar5 = iVar6;
    }
    else {
      uVar8 = *(int *)(iVar3 + 8) - piVar5[1] & 0xffffff;
      if (uVar8 < (uint)piVar5[2]) {
        iVar6 = piVar5[2] - uVar8;
        goto LAB_0002c450;
      }
      *piVar5 = 0;
    }
    piVar5[1] = 0;
    piVar5[2] = 0;
    *(undefined1 *)(piVar5 + 4) = 1;
    piVar5[7] = 0;
    FUN_00033c08(piVar5);
    param_1 = piVar9;
  } while( true );
}



/* 0002c498  main */

void main(void)

{
  int iVar1;
  
  iVar1 = FUN_0002a11c();
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00029570();
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = init_event_queue(8,0x100,DAT_0002c534);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00031110();
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_000305dc();
  FUN_00030630();
  FUN_0002eef0();
  thunk_FUN_0002f5cc();
  FUN_0002d904();
  load_light_settings();
  FUN_0002cec8();
  FUN_0002c928();
  FUN_0002eea4();
  reset_light_outputs();
  init_status_and_blink_tables();
  FUN_0002eb70();
  FUN_0002d9a0();
  init_periodic_tick();
  FUN_00030240();
  FUN_0002e2d4();
  FUN_0002d818();
  FUN_0002e788();
  FUN_0002ea2c();
  init_battery_measurement();
  FUN_0002eeb4();
  FUN_0002bb78();
  do {
    dispatch_scheduled_events();
    service_uart_transactions();
    dispatch_pending_action();
    idle_wait();
  } while( true );
}



/* 0002c538  FUN_0002c538 */

undefined4 FUN_0002c538(undefined2 *param_1,int param_2,ushort *param_3,uint param_4)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = param_1[2];
  if ((param_4 < uVar1 + 4 + (uint)*param_3) || (0xfe < uVar1 + 2)) {
    return 0xc;
  }
  *(char *)(param_2 + (uint)*param_3) = (char)uVar1 + '\x03';
  uVar1 = *param_3;
  *param_3 = uVar1 + 1;
  *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 0xff;
  uVar1 = *param_3;
  *param_3 = uVar1 + 1;
  sVar2 = FUN_000346ce(*param_1,(uint)(ushort)(uVar1 + 1) + param_2);
  uVar1 = *param_3;
  *param_3 = sVar2 + uVar1;
  if (param_1[2] != 0) {
    if (*(int *)(param_1 + 4) == 0) {
      return 7;
    }
    block_copy((uint)(ushort)(sVar2 + uVar1) + param_2);
    *param_3 = *param_3 + param_1[2];
  }
  return 0;
}



/* 0002c59c  FUN_0002c59c */

void FUN_0002c59c(byte *param_1)

{
  FUN_0002b730(0x10,param_1,1);
  *param_1 = *param_1 & 7;
  return;
}



/* 0002c5b4  FUN_0002c5b4 */

void FUN_0002c5b4(void)

{
  undefined4 in_r3;
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)in_r3 >> 8),0x42);
  FUN_0002b748(0xf,&local_8,1);
  return;
}



/* 0002c5c8  FUN_0002c5c8 */

void FUN_0002c5c8(int param_1,int param_2,undefined4 param_3,uint param_4)

{
  uint local_8;
  
  local_8 = param_4 & 0xffffff00;
  if ((param_1 == 6) && (param_2 == 2)) {
    enqueue_event(&local_8,1,DAT_0002c5e4);
  }
  return;
}



/* 0002c650  FUN_0002c650 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002c650(void)

{
  char cVar1;
  char *pcVar2;
  undefined2 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 in_r3;
  undefined4 uVar7;
  undefined4 local_18;
  
  pcVar2 = DAT_0002c84c;
  uVar7 = 3;
  cVar1 = *DAT_0002c84c;
  DAT_0002c84c[0x101] = cVar1;
  uVar4 = (uint)(byte)pcVar2[1];
  pcVar2[0x102] = pcVar2[1];
  local_18 = in_r3;
  if (cVar1 != 'W') goto LAB_0002c6d6;
  if (uVar4 == 0x10) {
    iVar5 = FUN_0002d2b0();
    if (iVar5 == 0) {
      pcVar2[0x103] = '\x01';
    }
    goto LAB_0002c6d6;
  }
  if (uVar4 < 0x11) {
    if (uVar4 < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x0002c676. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_0002c676::switchdataD_0002c67a +
                (uint)(&switchD_0002c676::switchdataD_0002c67a)[uVar4] * 2))();
      return;
    }
  }
  else {
    if (uVar4 == 0x23) goto LAB_0002c6d6;
    if (0x23 < uVar4) {
      if (uVar4 == 0x43) {
        iVar5 = FUN_0002dd04();
      }
      else if (uVar4 < 0x44) {
        if (uVar4 == 0x40) {
          iVar5 = FUN_0002dabc();
        }
        else if (uVar4 == 0x41) {
          iVar5 = FUN_0002dc20();
        }
        else {
          if (uVar4 != 0x42) goto switchD_0002c676_default;
          iVar5 = FUN_0002dd60();
        }
      }
      else if (uVar4 == 0x44) {
        iVar5 = FUN_0002de38();
      }
      else {
        if (uVar4 != 0x45) {
          if (uVar4 == 0x55) {
            uVar3 = 0;
            if (_DAT_10001088 < 0x10000) {
              uVar3 = (undefined2)_DAT_10001088;
            }
            pcVar2[0x104] = (char)uVar3;
            pcVar2[0x105] = (char)((ushort)uVar3 >> 8);
            uVar7 = 5;
            goto LAB_0002c6d6;
          }
          goto switchD_0002c676_default;
        }
        iVar5 = FUN_0002e10c();
      }
      if ((pcVar2[2] == '\x01') && (iVar6 = FUN_000346d8(pcVar2 + 3), iVar6 != iVar5)) {
        pcVar2[0x103] = '\x01';
      }
      FUN_000346e2(iVar5,pcVar2 + 0x104);
      uVar7 = 7;
      goto LAB_0002c6d6;
    }
    if (uVar4 == 0x14) {
      FUN_0002e014();
      goto LAB_0002c6d6;
    }
    if (uVar4 < 0x15) {
      if (uVar4 == 0x11) {
        iVar5 = FUN_0002eb3c(&local_18);
        if (iVar5 == 0) {
          pcVar2[0x103] = '\x01';
        }
        pcVar2[0x104] = (char)local_18;
        uVar7 = 4;
        goto LAB_0002c6d6;
      }
      if (uVar4 == 0x12) {
        FUN_0002d9c4(2);
        goto LAB_0002c6d6;
      }
      if (uVar4 == 0x13) {
        DataSynchronizationBarrier(0xf);
        *DAT_0002c858 = *DAT_0002c858 & 0x700 | DAT_0002c85c;
        DataSynchronizationBarrier(0xf);
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
    }
    else {
      if (uVar4 == 0x20) goto LAB_0002c6d6;
      if (uVar4 == 0x21) {
        if (pcVar2[0x103] == '\0') {
          uVar7 = 0xf3;
        }
        goto LAB_0002c6d6;
      }
      if (uVar4 == 0x22) goto LAB_0002c6d6;
    }
  }
switchD_0002c676_default:
  pcVar2[0x103] = '\x06';
LAB_0002c6d6:
  FUN_0002f14c(DAT_0002c850,uVar7);
  FUN_00026488(DAT_0002c84c,0x101,0xff,local_18);
  return;
}



/* 0002c860  FUN_0002c860 */

void FUN_0002c860(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined4 extraout_r1;
  undefined4 uVar2;
  undefined8 uVar3;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = param_3;
  uStack_c = param_4;
  uVar3 = FUN_00028c64(DAT_0002c898);
  uVar2 = (undefined4)((ulonglong)uVar3 >> 0x20);
  if ((int)uVar3 != 0) {
    FUN_00029390();
    uVar2 = extraout_r1;
  }
  bVar1 = *(byte *)(DAT_0002c898 + 0xc);
  if ((bVar1 < 2) && (bVar1 != 0)) {
    local_10 = CONCAT22((short)((uint)local_10 >> 0x10),0x2000);
    FUN_0002cbcc(0x20,&local_10);
    FUN_000301b4();
    return;
  }
  FUN_0002c89c(bVar1,uVar2,local_10,uStack_c);
  return;
}



/* 0002c89c  FUN_0002c89c */

void FUN_0002c89c(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  FUN_0002cb5c();
  FUN_0002cc18();
  iVar1 = DAT_0002c8dc;
  *(undefined1 *)(DAT_0002c8dc + 1) = 1;
  uVar2 = 0;
  *(undefined1 *)(iVar1 + 0xc) = 0;
  *(undefined1 *)(iVar1 + 0x30) = 0;
  do {
    iVar3 = uVar2 * 7 + iVar1;
    *(undefined4 *)(iVar3 + 0x13) = *(undefined4 *)(iVar1 + 0xc);
    *(undefined2 *)(iVar3 + 0x17) = *(undefined2 *)(iVar1 + 0x10);
    uVar2 = uVar2 + 1 & 0xff;
    *(undefined1 *)(iVar3 + 0x19) = *(undefined1 *)(iVar1 + 0x12);
  } while (uVar2 < 4);
  uVar4 = *(undefined4 *)(DAT_0002c8e0 + 0x10);
  *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(DAT_0002c8e0 + 0xc);
  *(undefined4 *)(iVar1 + 0x3c) = uVar4;
  return;
}



/* 0002c928  FUN_0002c928 */

void FUN_0002c928(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  undefined4 local_8;
  
  local_8 = in_r3;
  iVar2 = timer_create(DAT_0002c960,(sigevent *)0x0,DAT_0002c95c);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  FUN_000305b8(&local_8);
  iVar1 = DAT_0002c964;
  iVar2 = DAT_0002c960;
  *(undefined2 *)(DAT_0002c964 + 6) = (undefined2)local_8;
  iVar2 = FUN_00028d38(DAT_0002c968,iVar1,iVar2 + 4);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002c96c  FUN_0002c96c */

void FUN_0002c96c(void)

{
  int iVar1;
  
  iVar1 = FUN_0002d8ea();
  if (iVar1 == 0) {
    return;
  }
  iVar1 = FUN_00028d4c(DAT_0002c98c);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  sample_battery();
  return;
}



/* 0002cb5c  FUN_0002cb5c */

void FUN_0002cb5c(void)

{
  int iVar1;
  
  iVar1 = FUN_00028c64(DAT_0002cb74);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002cb78  FUN_0002cb78 */

void FUN_0002cb78(uint param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002cbc4;
  iVar2 = DAT_0002cbc0;
  if ((*(char *)(DAT_0002cbc0 + 2) == '\0') && ((param_1 & 0xff) == 1)) {
    *(char *)(DAT_0002cbc4 + 4) = (char)((uint)param_2 >> 0x10);
    *(short *)(iVar1 + 6) = (short)param_2;
    iVar1 = FUN_00028d38(iVar2,iVar1,DAT_0002cbc8);
    if (iVar1 != 0) {
      FUN_00029390();
    }
    *(undefined1 *)(*(int *)(iVar2 + 4) + 1) = 0x46;
    *(char *)(iVar2 + 1) = (char)(param_1 >> 8);
    iVar2 = FUN_00028e54(DAT_0002cbc0);
    if (iVar2 != 0) {
      FUN_00029390();
      return;
    }
  }
  return;
}



/* 0002cbcc  FUN_0002cbcc */

void FUN_0002cbcc(int param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = DAT_0002cc14;
  *(char *)(*(int *)(DAT_0002cc14 + 4) + 1) = (char)param_1;
  *(undefined1 *)(*(int *)(iVar1 + 4) + 3) = 5;
  if (param_1 == 0x20) {
    **(undefined1 **)(iVar1 + 4) = 1;
    *(undefined4 *)(iVar1 + 0x40) = *param_2;
    *(undefined2 *)(iVar1 + 0x44) = *(undefined2 *)(param_2 + 1);
    *(undefined1 *)(iVar1 + 0x46) = *(undefined1 *)((int)param_2 + 6);
    return;
  }
  if (param_1 == 0x22) {
    *(undefined4 *)(iVar1 + 0x50) = *param_2;
    *(undefined2 *)(iVar1 + 0x54) = *(undefined2 *)(param_2 + 1);
    *(undefined1 *)(iVar1 + 0x56) = *(undefined1 *)((int)param_2 + 6);
    return;
  }
  *(undefined1 *)(*(int *)(iVar1 + 4) + 1) = 0x46;
  return;
}



/* 0002cc18  FUN_0002cc18 */

void FUN_0002cc18(void)

{
  int iVar1;
  
  iVar1 = FUN_00028c64(DAT_0002cc30);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ccdc  FUN_0002ccdc */

void FUN_0002ccdc(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  byte bVar4;
  
  iVar2 = DAT_0002cd78;
  bVar1 = *(byte *)(DAT_0002cd78 + 0x11);
  bVar4 = bVar1 & 3;
  switch(param_1) {
  case 0:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar4 + 0x10 & 0xfd;
    uVar3 = 0x28;
    break;
  case 1:
    bVar4 = bVar4 + 0x18;
    goto LAB_0002cd1a;
  case 2:
    bVar4 = bVar4 - 8;
LAB_0002cd1a:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar4 & 0xfd;
    *(undefined1 *)(iVar2 + 0x12) = 0x1e;
    goto switchD_0002ccec_caseD_7;
  case 3:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar4 + 0x14 & 0xfd;
    uVar3 = 10;
    break;
  case 4:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar1 & 0xfd | 0xfc;
    uVar3 = 0x14;
    break;
  case 5:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar4 + 0x1c & 0xfd;
    uVar3 = 0xf;
    break;
  case 6:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar1 & 1;
    uVar3 = 0;
    break;
  default:
    goto switchD_0002ccec_caseD_7;
  case 9:
    *(byte *)(DAT_0002cd78 + 0x11) = bVar4 + 4 | 2;
    uVar3 = 0xfd;
  }
  *(undefined1 *)(iVar2 + 0x12) = uVar3;
switchD_0002ccec_caseD_7:
  if (*(byte *)(iVar2 + 0x13) <= *(byte *)(iVar2 + 0xc)) {
    *(undefined4 *)(iVar2 + 0x13) = *(undefined4 *)(iVar2 + 0xc);
    *(undefined2 *)(iVar2 + 0x17) = *(undefined2 *)(iVar2 + 0x10);
    *(undefined1 *)(iVar2 + 0x19) = *(undefined1 *)(iVar2 + 0x12);
  }
  *(undefined1 *)(*(int *)(iVar2 + 4) + 2) = 1;
  *(undefined1 *)(*(int *)(iVar2 + 4) + 3) = 3;
  return;
}



/* 0002cd7c  FUN_0002cd7c */

void FUN_0002cd7c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 local_14;
  undefined1 uStack_12;
  
  iVar1 = DAT_0002cdfc;
  *(undefined1 *)(DAT_0002cdfc + 3) = 0;
  *(undefined1 *)(iVar1 + 4) = 0;
  FUN_0002eb24();
  iVar1 = DAT_0002ce00;
  *(undefined1 *)(DAT_0002ce00 + 2) = 0;
  iVar2 = FUN_00029246(iVar1);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  iVar2 = DAT_0002ce04;
  uVar3 = *(undefined4 *)(DAT_0002ce04 + 0x14);
  *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(DAT_0002ce04 + 0x10);
  local_14 = (undefined2)uVar3;
  *(undefined2 *)(iVar1 + 0x14) = local_14;
  uStack_12 = (undefined1)((uint)uVar3 >> 0x10);
  *(undefined1 *)(iVar1 + 0x16) = uStack_12;
  uVar3 = *(undefined4 *)(iVar2 + 10);
  *(undefined4 *)(iVar1 + 0x17) = *(undefined4 *)(iVar2 + 6);
  local_14 = (undefined2)uVar3;
  *(undefined2 *)(iVar1 + 0x1b) = local_14;
  uStack_12 = (undefined1)((uint)uVar3 >> 0x10);
  *(undefined1 *)(iVar1 + 0x1d) = uStack_12;
  *(undefined4 *)(iVar1 + 0x1e) = 0;
  *(undefined4 *)(iVar1 + 0x22) = 0;
  *(undefined4 *)(iVar1 + 0x26) = 0;
  *(undefined4 *)(iVar1 + 0x2a) = 0;
  uVar3 = *(undefined4 *)(iVar2 + 0x24);
  *(undefined4 *)(iVar1 + 0x2e) = *(undefined4 *)(iVar2 + 0x20);
  *(undefined4 *)(iVar1 + 0x32) = uVar3;
  uVar3 = *(undefined4 *)(iVar2 + 0x2c);
  *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(iVar2 + 0x28);
  *(undefined4 *)(iVar1 + 0x54) = uVar3;
  return;
}



/* 0002ce08  handle_radio_page */

void handle_radio_page(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  
  iVar1 = DAT_0002ce84;
  if (param_2 != 0x46) {
    if (param_2 < 0x47) {
      if (param_2 != 1) {
        if (param_2 == 2) {
          *(byte *)(param_1 + 0x10) = (*(byte *)(param_1 + 0x10) & 0xfc) + 2;
          *(undefined1 *)(param_1 + 4) = 0x14;
          return;
        }
        if (param_2 == 0x30) {
          if (4 < *(byte *)(DAT_0002ce84 + 2)) {
            return;
          }
        }
        else {
          if (param_2 != 0x31) {
            return;
          }
          if (*(byte *)(DAT_0002ce84 + 2) < 5) {
            return;
          }
        }
LAB_0002ce2a:
        prepare_radar_report();
        return;
      }
    }
    else {
      if ((param_2 == 0x50) || (param_2 == 0x51)) goto LAB_0002ce2a;
      if (param_2 == 0x52) {
        prepare_radar_report();
        iVar2 = DAT_0002ce84;
        iVar4 = *(int *)(DAT_0002ce84 + 0x48) + 8;
        *(char *)(DAT_0002ce84 + 0x48) = (char)iVar4;
        *(char *)(iVar2 + 0x49) = (char)((uint)iVar4 >> 8);
        *(char *)(iVar2 + 0x4a) = (char)((uint)iVar4 >> 0x10);
        pbVar3 = DAT_0002ce88;
        *(byte *)(iVar1 + 0x4b) = DAT_0002ce88[2];
        *(byte *)(iVar1 + 0x4c) = *pbVar3 | pbVar3[1] << 4 | 0x80;
      }
    }
  }
  return;
}



/* 0002ce8c  increment_report_counter */

void increment_report_counter(void)

{
  *(char *)(DAT_0002ce98 + 3) = *(char *)(DAT_0002ce98 + 3) + '\x01';
  return;
}



/* 0002ce9c  FUN_0002ce9c */

void FUN_0002ce9c(byte param_1)

{
  int iVar1;
  
  iVar1 = DAT_0002ceac;
  *(undefined1 *)(DAT_0002ceac + 4) = 0x14;
  *(byte *)(iVar1 + 0x10) = *(byte *)(iVar1 + 0x10) & 0xfc | param_1 & 3;
  return;
}



/* 0002ceb0  FUN_0002ceb0 */

void FUN_0002ceb0(void)

{
  int iVar1;
  
  iVar1 = DAT_0002cec4;
  *(undefined1 *)(DAT_0002cec4 + 4) = 0x14;
  *(byte *)(iVar1 + 0x10) = (*(byte *)(iVar1 + 0x10) & 0xfc) + 2;
  return;
}



/* 0002cec8  FUN_0002cec8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002cec8(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 in_r3;
  undefined4 local_8;
  
  local_8 = in_r3;
  FUN_000305b8(&local_8);
  uVar2 = DAT_0002cf00;
  iVar1 = DAT_0002cefc;
  *(undefined2 *)(DAT_0002cefc + 6) = (undefined2)local_8;
  FUN_000292e0(DAT_0002cf04,iVar1,uVar2);
  iVar1 = DAT_0002cf04;
  *(undefined4 *)(DAT_0002cf04 + 0x40) = _DAT_10001080;
  *(undefined1 *)(iVar1 + 0x3d) = 1;
  *(undefined1 *)(iVar1 + 0x3c) = 0x10;
  return;
}



/* 0002cf08  FUN_0002cf08 */

void FUN_0002cf08(void)

{
  int iVar1;
  
  iVar1 = FUN_0002d8ea();
  if (iVar1 == 0) {
    return;
  }
  iVar1 = FUN_00029300(DAT_0002cf28);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  sample_battery();
  return;
}



/* 0002cf2c  FUN_0002cf2c */

void FUN_0002cf2c(float param_1,uint param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  uint in_fpscr;
  undefined4 uVar3;
  uint uVar4;
  float fVar5;
  
  puVar1 = DAT_0002cf84;
  uVar4 = VectorFloatToUnsigned(param_1,3);
  fVar5 = (float)VectorUnsignedToFloat(uVar4 & 0xff,(byte)(in_fpscr >> 0x16) & 3);
  *DAT_0002cf84 = (char)uVar4;
  uVar3 = VectorFloatToUnsigned((param_1 - fVar5) * DAT_0002cf88,3);
  puVar1[2] = (char)uVar3;
  param_2 = param_2 / 5;
  if (param_2 < 0x11) {
    if (param_2 < 10) {
      if (param_2 < 5) {
        if (param_2 < 2) {
          uVar2 = 5;
        }
        else {
          uVar2 = 4;
        }
      }
      else {
        uVar2 = 3;
      }
    }
    else {
      uVar2 = 2;
    }
  }
  else {
    uVar2 = 1;
  }
  puVar1[1] = uVar2;
  return;
}



/* 0002cf8c  prepare_radar_report */

void prepare_radar_report(void)

{
  undefined1 auStack_58 [84];
  
  clear_bytes(auStack_58,0x50);
  copy_filtered_report(auStack_58);
  quantize_target_ranges(auStack_58);
  pack_target_fields(auStack_58);
  check_radar_freshness();
  return;
}



/* 0002cfb4  FUN_0002cfb4 */

void FUN_0002cfb4(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = DAT_0002cff8;
  cVar2 = (*(byte *)(DAT_0002cff8 + 0x51) & 0x3f) + 0x80;
  if (param_1 == 1) {
    *(char *)(DAT_0002cff8 + 0x51) = cVar2;
    *(undefined4 *)(iVar1 + 0x54) = 0x2656;
  }
  else {
    *(char *)(DAT_0002cff8 + 0x51) = cVar2;
    if (param_1 == 2) {
      *(undefined4 *)(iVar1 + 0x54) = 0x504;
      request_status(2);
    }
  }
  *(byte *)(iVar1 + 0x51) = *(byte *)(iVar1 + 0x51) & 0xf0 | (byte)param_1 & 0xf;
  return;
}



/* 0002d0a4  FUN_0002d0a4 */

void FUN_0002d0a4(void)

{
  char *pcVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  uint uVar5;
  undefined8 *puVar6;
  uint uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined4 extraout_s1;
  undefined8 uVar12;
  undefined8 local_70 [4];
  undefined8 local_50 [5];
  
  pcVar1 = DAT_0002d270;
  if (*(short *)(DAT_0002d26c + 0x36) < -399) {
    *DAT_0002d270 = *DAT_0002d270 + '\x01';
    uVar3 = FUN_000267ca((int)*(short *)(DAT_0002d26c + 0x6a));
    FUN_0002d67e(uVar3,DAT_0002d26c - 0x70,7);
    FUN_0002d564(DAT_0002d26c - 0x70,DAT_0002d26c - 0xa8,DAT_0002d270 + 0x40,7,DAT_0002d270 + 8,7);
    FUN_0002d67e(DAT_0002d26c - 0x38,7);
    uVar5 = DAT_0002d26c;
    if ('\x06' < *pcVar1) {
      *pcVar1 = '\a';
      FUN_0002d644(uVar5 - 0x38,local_70,5);
      puVar6 = (undefined8 *)0x0;
      uVar5 = DAT_0002d26c - 0x38;
      uVar8 = uVar5 == 0;
      bVar2 = 0x37 < DAT_0002d26c;
      do {
        uVar9 = bVar2;
        puVar4 = (undefined8 *)(uVar5 + (int)puVar6 * 8);
        uVar10 = *puVar4;
        uVar12 = puVar4[1];
        FUN_00026814((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),(int)uVar12,
                     (int)((ulonglong)uVar12 >> 0x20));
LAB_0002d13c:
        if (!(bool)uVar9 || (bool)uVar8) {
          return;
        }
        puVar6 = (undefined8 *)((uint)((int)puVar6 + 1) & 0xff);
        uVar9 = (undefined8 *)0x3 < puVar6;
        uVar8 = puVar6 == (undefined8 *)&Reset;
        bVar2 = false;
      } while (!(bool)uVar9);
      FUN_00026844((int)*(undefined8 *)(uVar5 + 0x20),
                   (int)((ulonglong)*(undefined8 *)(uVar5 + 0x20) >> 0x20),(int)DAT_0002d274,
                   (int)((ulonglong)DAT_0002d274 >> 0x20));
      do {
        uVar10 = DAT_0002d27c;
        if (!(bool)uVar9 || (bool)uVar8) {
          return;
        }
        block_copy(local_70 + 4,DAT_0002d284,0x28);
        uVar7 = 0;
        uVar12 = uVar10;
        do {
          uVar11 = *(undefined8 *)(uVar5 + uVar7 * 8);
          uVar12 = FUN_000264ba((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),(int)uVar11,
                                (int)((ulonglong)uVar11 >> 0x20));
          uVar7 = uVar7 + 1 & 0xff;
        } while (uVar7 < 5);
        uVar12 = FUN_000266ec((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),(int)DAT_0002d288,
                              (int)((ulonglong)DAT_0002d288 >> 0x20));
        puVar6 = (undefined8 *)0x0;
        do {
          uVar11 = *(undefined8 *)(uVar5 + (int)puVar6 * 8);
          uVar11 = FUN_000265fc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),(int)uVar12,
                                (int)((ulonglong)uVar12 >> 0x20));
          uVar11 = FUN_00026608((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),
                                (int)local_70[(int)((int)puVar6 + 4)],
                                (int)((ulonglong)local_70[(int)((int)puVar6 + 4)] >> 0x20));
          uVar10 = FUN_000264ba((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),(int)uVar10,
                                (int)((ulonglong)uVar10 >> 0x20));
          puVar6 = (undefined8 *)((uint)((int)puVar6 + 1) & 0xff);
          uVar9 = &Reset < puVar6;
          uVar8 = puVar6 == (undefined8 *)0x5;
        } while (!(bool)uVar9);
        uVar10 = FUN_000266ec((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),(int)DAT_0002d290,
                              (int)((ulonglong)DAT_0002d290 >> 0x20));
        FUN_00026844((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),(int)DAT_0002d298,
                     (int)((ulonglong)DAT_0002d298 >> 0x20));
        while( true ) {
          if (!(bool)uVar9 || (bool)uVar8) goto LAB_0002d13c;
          uVar3 = FUN_000272d0((int)local_70[0]);
          FUN_00026844(uVar3,extraout_s1,(int)DAT_0002d2a0,(int)((ulonglong)DAT_0002d2a0 >> 0x20));
          if (!(bool)uVar9 || (bool)uVar8) goto LAB_0002d13c;
          FUN_00026844((int)local_70[3],(int)((ulonglong)local_70[3] >> 0x20),(int)DAT_0002d2a8,
                       (int)((ulonglong)DAT_0002d2a8 >> 0x20));
          if (!(bool)uVar9 || (bool)uVar8) break;
          uVar5 = 0;
          uVar8 = true;
          puVar6 = local_70;
          while (FUN_00026814((int)puVar6[uVar5],(int)((ulonglong)puVar6[uVar5] >> 0x20),
                              (int)local_70[uVar5 + 1],(int)((ulonglong)local_70[uVar5 + 1] >> 0x20)
                             ), (bool)uVar9 && !(bool)uVar8) {
            uVar5 = uVar5 + 1 & 0xff;
            uVar8 = uVar5 == 3;
            uVar9 = 0;
            if (2 < uVar5) {
              FUN_0002db94();
              return;
            }
          }
        }
      } while( true );
    }
  }
  else {
    *DAT_0002d270 = -10;
  }
  return;
}



/* 0002d2b0  FUN_0002d2b0 */

undefined4 FUN_0002d2b0(void)

{
  if ((((int)*DAT_0002d2e0 + 0x32U < 0x65) && ((int)DAT_0002d2e0[1] + 0x32U < 0x65)) &&
     (0x31e < (int)DAT_0002d2e0[2] + 399U)) {
    return 1;
  }
  return 0;
}



/* 0002d2e4  FUN_0002d2e4 */

undefined8 FUN_0002d2e4(undefined4 param_1,undefined2 param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint in_fpscr;
  float fVar19;
  undefined2 uStack_2e;
  
  iVar8 = DAT_0002d454;
  iVar5 = 0;
  *(undefined4 *)(DAT_0002d454 + 0xe) = param_1;
  iVar7 = DAT_0002d454;
  *(undefined2 *)(iVar8 + 0x12) = param_2;
  iVar8 = 0;
  iVar10 = 0;
  uVar6 = 0;
  do {
    puVar12 = (undefined4 *)(iVar7 + -0x1c + uVar6 * 6);
    *puVar12 = *(undefined4 *)((int)puVar12 + 6);
    *(short *)(puVar12 + 1) = *(short *)((int)puVar12 + 10);
    iVar16 = DAT_0002d458;
    iVar4 = DAT_0002d454;
    iVar18 = uVar6 * 6;
    uVar6 = uVar6 + 1 & 0xff;
    iVar5 = iVar5 + *(short *)(iVar7 + -0x1c + iVar18);
    iVar8 = iVar8 + *(short *)((int)puVar12 + 2);
    iVar10 = iVar10 + *(short *)((int)puVar12 + 10);
  } while (uVar6 < 7);
  fVar19 = (float)VectorSignedToFloat(iVar5,(byte)(in_fpscr >> 0x16) & 3);
  uVar1 = (undefined2)(int)(fVar19 / 7.0);
  fVar19 = (float)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
  uVar2 = (undefined2)(int)(fVar19 / 7.0);
  fVar19 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
  iVar14 = 0;
  iVar15 = 0;
  iVar17 = 0;
  uVar6 = 0;
  uVar3 = (undefined2)(int)(fVar19 / 7.0);
  iVar8 = 0x7fff;
  *(uint *)(DAT_0002d454 + -0x22) = CONCAT22(uVar2,uVar1);
  iVar10 = 0x7fff;
  iVar7 = 0x7fff;
  *(undefined2 *)(iVar4 + -0x1e) = uVar3;
  iVar5 = iVar16;
  iVar18 = iVar16;
  do {
    iVar11 = DAT_0002d454 + -0x58 + uVar6 * 6;
    *(undefined4 *)(iVar11 + 0xc) = *(undefined4 *)(iVar11 + 0x12);
    *(undefined2 *)(iVar11 + 0x10) = *(undefined2 *)(iVar11 + 0x16);
    iVar4 = DAT_0002d454;
    iVar9 = (int)*(short *)(iVar11 + 0xc);
    iVar13 = (int)*(short *)(iVar11 + 0xe);
    iVar11 = (int)*(short *)(iVar11 + 0x10);
    iVar14 = iVar14 + iVar9;
    iVar15 = iVar15 + iVar13;
    iVar17 = iVar17 + iVar11;
    if (iVar18 < iVar9) {
      iVar18 = iVar9;
    }
    if (iVar9 < iVar10) {
      iVar10 = iVar9;
    }
    if (iVar5 < iVar13) {
      iVar5 = iVar13;
    }
    if (iVar13 < iVar7) {
      iVar7 = iVar13;
    }
    if (iVar16 < iVar11) {
      iVar16 = iVar11;
    }
    if (iVar11 < iVar8) {
      iVar8 = iVar11;
    }
    uVar6 = uVar6 + 1 & 0xff;
  } while (uVar6 < 7);
  fVar19 = (float)VectorSignedToFloat(iVar14,(byte)(in_fpscr >> 0x16) & 3);
  *(short *)(DAT_0002d454 + -0x58) = (short)(int)(fVar19 / 7.0);
  fVar19 = (float)VectorSignedToFloat(iVar15,(byte)(in_fpscr >> 0x16) & 3);
  *(short *)(iVar4 + -0x56) = (short)(int)(fVar19 / 7.0);
  fVar19 = (float)VectorSignedToFloat(iVar17,(byte)(in_fpscr >> 0x16) & 3);
  *(short *)(iVar4 + -0x54) = (short)(int)(fVar19 / 7.0);
  *(short *)(iVar4 + -0x52) = (short)iVar18 - (short)iVar10;
  *(short *)(iVar4 + -0x50) = (short)iVar5 - (short)iVar7;
  *(short *)(iVar4 + -0x4e) = (short)iVar16 - (short)iVar8;
  return CONCAT26(uStack_2e,CONCAT24(uVar3,CONCAT22(uVar2,uVar1)));
}



/* 0002d4ac  FUN_0002d4ac */

void FUN_0002d4ac(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  
  uVar1 = *(ushort *)(DAT_0002d518 + 6);
  uVar2 = *(ushort *)(DAT_0002d518 + 8);
  uVar3 = *(ushort *)(DAT_0002d518 + 10);
  uVar5 = FUN_0002ecf0();
  iVar6 = FUN_0002d8f4();
  iVar7 = FUN_0002ecf0();
  puVar4 = DAT_0002d51c;
  if (((uVar1 < 0xb) && (uVar2 < 0xb)) && (uVar3 < 0xb)) {
    if (0x32 < (uint)(iVar7 - *(int *)(DAT_0002d51c + 4))) {
      DAT_0002d51c[1] = 1;
      *puVar4 = 0xf6;
      FUN_0002f938(2,0);
      return;
    }
  }
  else {
    iVar7 = FUN_0002d9b8();
    if ((iVar7 == 4) && (iVar6 != 0)) {
      FUN_0002d9c4(8);
      return;
    }
    puVar4[1] = 0;
    *(undefined4 *)(puVar4 + 4) = uVar5;
  }
  return;
}



/* 0002d564  FUN_0002d564 */

undefined8
FUN_0002d564(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,
            undefined4 param_5)

{
  uint uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 extraout_s4;
  undefined4 extraout_s5;
  
  if ((int)(uint)*DAT_0002d5d8 < (int)param_4) {
    uVar1 = *DAT_0002d5d8 + 1;
    *DAT_0002d5d8 = (ushort)uVar1;
    uVar1 = uVar1 & 0xffff;
  }
  else {
    uVar1 = param_4;
  }
  uVar2 = FUN_0002d5dc(param_5,uVar1,param_1,param_4);
  uVar3 = FUN_0002d5dc(param_3,uVar1,param_2,param_4);
  uVar2 = FUN_000265fc((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)uVar3,
                       (int)((ulonglong)uVar3 >> 0x20));
  FUN_0002d67e((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_2,param_4);
  return CONCAT44(extraout_s5,extraout_s4);
}



/* 0002d5dc  FUN_0002d5dc */

undefined4 FUN_0002d5dc(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  iVar1 = 0;
  uVar4 = DAT_0002d63c;
  if (param_4 <= param_2) {
    param_2 = param_4;
  }
  for (; iVar1 < param_2; iVar1 = iVar1 + 1) {
    uVar3 = *(undefined8 *)(param_3 + (param_4 - iVar1) * 8 + -8);
    uVar2 = *(undefined8 *)(param_1 + iVar1 * 8);
    uVar2 = FUN_00026608((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)uVar3,
                         (int)((ulonglong)uVar3 >> 0x20));
    uVar4 = FUN_000264ba((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)uVar4,
                         (int)((ulonglong)uVar4 >> 0x20));
  }
  return (int)uVar4;
}



/* 0002d644  FUN_0002d644 */

void FUN_0002d644(int param_1,int param_2,int param_3)

{
  undefined8 *puVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  for (iVar2 = 1; iVar2 <= param_3; iVar2 = iVar2 + 1) {
    puVar1 = (undefined8 *)(param_1 + iVar2 * 8);
    uVar3 = puVar1[-1];
    uVar4 = *puVar1;
    uVar3 = FUN_000265fc((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),(int)uVar3,
                         (int)((ulonglong)uVar3 >> 0x20));
    *(undefined8 *)(param_2 + iVar2 * 8) = uVar3;
  }
  return;
}



/* 0002d67e  FUN_0002d67e */

void FUN_0002d67e(int param_1,int param_2)

{
  uint uVar1;
  undefined8 *puVar2;
  undefined8 in_d0;
  
  for (uVar1 = 0; (int)uVar1 < param_2 + -1; uVar1 = uVar1 + 1 & 0xffff) {
    puVar2 = (undefined8 *)(param_1 + uVar1 * 8);
    *puVar2 = puVar2[1];
  }
  *(undefined8 *)(param_1 + param_2 * 8 + -8) = in_d0;
  return;
}



/* 0002d6a4  FUN_0002d6a4 */

void FUN_0002d6a4(void)

{
  FUN_0002d9c4(2);
  return;
}



/* 0002d6ac  init_battery_measurement */

void init_battery_measurement(void)

{
  int iVar1;
  
  if (*DAT_0002d6e4 != '\0') {
    return;
  }
  *DAT_0002d6e4 = '\x01';
  FUN_0002f2f0(0);
  iVar1 = timer_create(DAT_0002d6ec,(sigevent *)0x0,DAT_0002d6e8);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_0002f1ec(0,DAT_0002d6e4 + 1);
  sample_battery();
  return;
}



/* 0002d6f0  sample_battery */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sample_battery(void)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  uint uVar6;
  byte bVar7;
  int iVar8;
  uint in_fpscr;
  undefined4 uVar9;
  float fVar10;
  float fVar11;
  
  if (*DAT_0002d7cc == '\0') {
    return;
  }
  uVar6 = 0;
  iVar8 = 0;
  bVar7 = 0;
  do {
    iVar3 = FUN_0002f314(0);
    bVar7 = bVar7 + 1;
    iVar8 = iVar8 + iVar3;
  } while (bVar7 < 5);
  fVar10 = (float)FUN_0002f214(DAT_0002d7cc + 1,(int)(short)((iVar8 + 3) / 5));
  fVar10 = fVar10 * 4.0;
  uVar4 = 0;
  do {
    fVar11 = *(float *)(DAT_0002d7d0 + uVar4 * 4);
    uVar1 = in_fpscr & 0xfffffff | (uint)(fVar11 == fVar10) << 0x1e;
    in_fpscr = uVar1 | (uint)(fVar10 <= fVar11) << 0x1d;
    if (!(bool)((byte)(in_fpscr >> 0x1d) & 1) || SUB41(uVar1 >> 0x1e,0)) {
      uVar6 = 100 - uVar4 & 0xff;
      if (4 < uVar6) {
        if (uVar6 < 0x10) {
          request_status(5);
        }
        uVar6 = uVar6 + 5 & 0xff;
        if (100 < uVar6) {
          uVar6 = 100;
        }
        FUN_0002d9c4(0xe);
        goto LAB_0002c990;
      }
      break;
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 100);
  iVar8 = FUN_0002d9b8();
  if (iVar8 == 2) {
    FUN_0002cfb4(1);
    iVar8 = timer_start(*(undefined4 *)(DAT_0002d7d0 + -4),0x28000,0);
    if (iVar8 != 0) {
      FUN_00029390();
    }
  }
  else {
    request_status();
  }
LAB_0002c990:
  FUN_0002efd4(uVar6);
  FUN_0002cf2c(fVar10,uVar6);
  puVar2 = _DAT_0002ca0c;
  uVar4 = VectorFloatToUnsigned(fVar10,3);
  *_DAT_0002ca0c = (char)uVar4;
  fVar11 = (float)VectorUnsignedToFloat(uVar4 & 0xff,(byte)(in_fpscr >> 0x16) & 3);
  uVar9 = VectorFloatToUnsigned((fVar10 - fVar11) * _UNK_0002ca10,3);
  puVar2[2] = (char)uVar9;
  iVar8 = _DAT_0002ca14;
  uVar6 = uVar6 / 5;
  if (uVar6 < 0x11) {
    if (uVar6 < 10) {
      if (uVar6 < 5) {
        if (uVar6 < 2) {
          cVar5 = '\x05';
        }
        else {
          cVar5 = '\x04';
        }
      }
      else {
        cVar5 = '\x03';
      }
    }
    else {
      cVar5 = '\x02';
    }
  }
  else {
    cVar5 = '\x01';
  }
  puVar2[1] = cVar5;
  *(byte *)(iVar8 + 0xd) = *(byte *)(iVar8 + 0xd) & 0x1f | cVar5 << 5;
  if (*(byte *)(iVar8 + 0x13) <= *(byte *)(iVar8 + 0xc)) {
    *(undefined4 *)(iVar8 + 0x13) = *(undefined4 *)(iVar8 + 0xc);
    *(undefined2 *)(iVar8 + 0x17) = *(undefined2 *)(iVar8 + 0x10);
    *(undefined1 *)(iVar8 + 0x19) = *(undefined1 *)(iVar8 + 0x12);
  }
  return;
}



/* 0002d7d4  FUN_0002d7d4 */

void FUN_0002d7d4(void)

{
  if (*DAT_0002d7e8 == '\0') {
    return;
  }
  *DAT_0002d7e8 = '\0';
  FUN_0002f200(0);
  return;
}



/* 0002d7ec  FUN_0002d7ec */

void FUN_0002d7ec(int param_1,uint param_2)

{
  undefined4 uVar1;
  
  if (param_1 != 0x14) {
switchD_0002d7fa_caseD_3:
    return;
  }
  switch((param_2 & 0xffff) >> 8) {
  default:
    goto switchD_0002d7fa_caseD_3;
  case 6:
    uVar1 = 2;
    break;
  case 9:
    uVar1 = 1;
    break;
  case 10:
    uVar1 = 3;
  }
  FUN_0002d9c4(uVar1);
  return;
}



/* 0002d818  FUN_0002d818 */

void FUN_0002d818(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 in_r3;
  undefined4 uVar3;
  undefined4 local_18;
  
  *(undefined4 *)(DAT_0002f55c + 4) = DAT_0002d820;
  local_18 = in_r3;
  iVar2 = FUN_00031884();
  if ((iVar2 == 0) && (iVar2 = FUN_00031810(), iVar2 != 0)) {
    FUN_00029390();
  }
  puVar1 = DAT_0002f560;
  local_18._2_2_ = (undefined2)((uint)*DAT_0002f560 >> 0x10);
  local_18._0_2_ = CONCAT11(3,(char)*DAT_0002f560);
  uVar3 = *(undefined4 *)(DAT_0002f55c + 8);
  FUN_000317b8(uVar3);
  iVar2 = FUN_000316d8(uVar3,&local_18,DAT_0002f564);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  FUN_00031638(uVar3,1);
  iVar2 = timer_create((clockid_t)(DAT_0002f560 + 1),(sigevent *)0x1,DAT_0002f568);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  iVar2 = timer_create((clockid_t)(DAT_0002f560 + 2),(sigevent *)0x0,DAT_0002f56c);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  iVar2 = timer_start(puVar1[1],0x19a,0);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002d8ea  FUN_0002d8ea */

undefined4 FUN_0002d8ea(void)

{
  return 1;
}



/* 0002d8ee  thunk_FUN_0002f5cc */

void thunk_FUN_0002f5cc(void)

{
  int iVar1;
  
  iVar1 = FUN_0002bd58(DAT_0002f5ec);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_0002bbb8();
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002d8f4  FUN_0002d8f4 */

int FUN_0002d8f4(void)

{
  return *DAT_0002d900 * 0x3c;
}



/* 0002d904  FUN_0002d904 */

undefined4 FUN_0002d904(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar1 = FUN_0002f5f0(1,&local_8);
  if (iVar1 == 0) {
    return *DAT_0002d924;
  }
  uVar2 = *local_8;
  *DAT_0002d924 = uVar2;
  return uVar2;
}



/* 0002d928  FUN_0002d928 */

bool FUN_0002d928(int param_1)

{
  int local_8;
  
  if (param_1 != -1) {
    local_8 = param_1;
    FUN_0002f63c(1,&local_8,4);
  }
  return param_1 != -1;
}



/* 0002d940  FUN_0002d940 */

undefined4 FUN_0002d940(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar1 = FUN_0002f5f0(6,&local_8);
  if (iVar1 == 0) {
    return *(undefined4 *)(DAT_0002d960 + 4);
  }
  uVar2 = *local_8;
  *(undefined4 *)(DAT_0002d960 + 4) = uVar2;
  return uVar2;
}



/* 0002d964  FUN_0002d964 */

bool FUN_0002d964(int param_1)

{
  int local_8;
  
  if (param_1 != -1) {
    local_8 = param_1;
    FUN_0002f63c(6,&local_8,4);
  }
  return param_1 != -1;
}



/* 0002d97c  FUN_0002d97c */

void FUN_0002d97c(undefined1 *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = FUN_000293f6(DAT_0002d99c,*param_1);
  puVar1 = DAT_0002d99c;
  if (iVar2 != 0) {
    if ((*(code **)(iVar2 + 4) == (code *)0x0) || (iVar3 = (**(code **)(iVar2 + 4))(), iVar3 != 0))
    {
      *puVar1 = *(undefined1 *)(iVar2 + 2);
    }
  }
  return;
}



/* 0002d9a0  FUN_0002d9a0 */

void FUN_0002d9a0(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0002d9b0;
  *DAT_0002d9b0 = 1;
  *(undefined4 *)(puVar1 + 4) = 0x1e;
  *(undefined4 *)(puVar1 + 8) = DAT_0002d9b4;
  return;
}



/* 0002d9b8  FUN_0002d9b8 */

undefined1 FUN_0002d9b8(void)

{
  return *DAT_0002d9c0;
}



/* 0002d9c4  FUN_0002d9c4 */

void FUN_0002d9c4(undefined1 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)param_4 >> 8),param_1);
  enqueue_event(&local_8,1,DAT_0002d9d8);
  return;
}



/* 0002d9dc  init_status_and_blink_tables */

void init_status_and_blink_tables(void)

{
  undefined4 *puVar1;
  
  FUN_0002f754();
  puVar1 = DAT_0002da10;
  init_event_table(DAT_0002da14,*DAT_0002da10,DAT_0002da0c,0xc);
  FUN_0002fd90(DAT_0002da14,0);
  init_event_table(DAT_0002da14 + 0x1c,puVar1[1],DAT_0002da0c + -0x48,3);
  return;
}



/* 0002da18  request_status */

void request_status(undefined4 param_1)

{
  request_event(DAT_0002da20,param_1);
  return;
}



/* 0002da24  dispatch_pending_action */

void dispatch_pending_action(void)

{
  byte bVar1;
  
  bVar1 = *DAT_0002da54;
  *DAT_0002da54 = 0;
  if (bVar1 < 6) {
                    /* WARNING: Could not recover jumptable at 0x0002da30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0002da30::switchdataD_0002da34 +
              (uint)(&switchD_0002da30::switchdataD_0002da34)[bVar1] * 2))();
    return;
  }
  return;
}



/* 0002da58  post_pending_action */

void post_pending_action(char param_1)

{
  if (*DAT_0002da64 == '\0') {
    *DAT_0002da64 = param_1;
  }
  return;
}



/* 0002da68  FUN_0002da68 */

void FUN_0002da68(void)

{
  FUN_0002fc6e(DAT_0002da7c);
  request_status(6);
  return;
}



/* 0002da80  request_blink */

void request_blink(undefined4 param_1)

{
  request_event(DAT_0002da88,param_1);
  return;
}



/* 0002da8c  FUN_0002da8c */

void FUN_0002da8c(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002dab8;
  if (param_1 - 100U < 0xf3d) {
    iVar2 = DAT_0002dab8 + 0x2c;
    *(int *)(DAT_0002dab8 + 0x2c) = param_1;
    FUN_0002f63c(4,iVar2);
    *(undefined4 *)(iVar1 + 0x38) = 1;
    apply_selected_light_mode();
    return;
  }
  return;
}



/* 0002dabc  FUN_0002dabc */

uint FUN_0002dabc(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar2 = FUN_0002f5f0(0xc,&local_8);
  iVar1 = DAT_0002dae8;
  if (iVar2 != 0) {
    *(undefined4 *)(DAT_0002dae8 + 0xc) = *local_8;
  }
  uVar3 = *(uint *)(iVar1 + 0xc);
  if (uVar3 < 0x50006) {
    return uVar3;
  }
  *(undefined4 *)(iVar1 + 0xc) = 0x50005;
  return 0x50005;
}



/* 0002daec  FUN_0002daec */

void FUN_0002daec(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002db14;
  if (0x50005 < param_1) {
    param_1 = 0x50005;
  }
  iVar2 = DAT_0002db14 + 0xc;
  *(uint *)(DAT_0002db14 + 0xc) = param_1;
  FUN_0002f63c(0xc,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 1;
  apply_selected_light_mode();
  return;
}



/* 0002db18  FUN_0002db18 */

undefined4 FUN_0002db18(void)

{
  int iVar1;
  int iVar2;
  int *local_8;
  
  local_8 = (int *)0x0;
  iVar2 = FUN_0002f5f0(4,&local_8);
  iVar1 = DAT_0002db4c;
  if (iVar2 == 0) {
    iVar2 = *(int *)(DAT_0002db4c + 0x2c);
  }
  else {
    iVar2 = *local_8;
    *(int *)(DAT_0002db4c + 0x2c) = iVar2;
  }
  if (iVar2 - 100U < 0xf3d) {
    return *(undefined4 *)(iVar1 + 0x2c);
  }
  *(undefined4 *)(iVar1 + 0x2c) = 2000;
  return 2000;
}



/* 0002db50  FUN_0002db50 */

void FUN_0002db50(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(8,&local_8);
  iVar1 = DAT_0002db78;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002db78 + 0x20);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002db78 + 0x20) = uVar3;
  }
  if (0x7f < uVar3) {
    *(undefined4 *)(iVar1 + 0x20) = 0x7f;
  }
  return;
}



/* 0002db7c  FUN_0002db7c */

void FUN_0002db7c(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_0002db90;
  if (param_1 < 0x80) {
    *(uint *)(DAT_0002db90 + 0x20) = param_1;
    FUN_0002f63c(8,iVar1 + 0x20,4);
    return;
  }
  return;
}



/* 0002db94  FUN_0002db94 */

void FUN_0002db94(void)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined1 auStack_40 [52];
  
  puVar1 = DAT_0002dbe8;
  uVar2 = DAT_0002dbe8[0xe];
  if ((((DAT_0002dbe8[8] & 1 << (uVar2 & 0xff)) == 0) || (*(char *)(DAT_0002dbe8 + -1) == '\0')) ||
     (6 < uVar2)) {
    return;
  }
  DAT_0002dbe8[0xf] = uVar2;
  reset_light_outputs();
  puVar1[0xe] = 9;
  FUN_0002ccdc();
  block_copy(auStack_40,puVar1 + 4,0x34);
  select_light_output(*puVar1,puVar1[1],puVar1[2],puVar1[3]);
  request_event(DAT_0002dbec,0x10);
  return;
}



/* 0002dbf0  FUN_0002dbf0 */

void FUN_0002dbf0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002dc1c;
  if (param_1 - 1000U < 0x1b59) {
    iVar2 = DAT_0002dc1c + 0x30;
    *(int *)(DAT_0002dc1c + 0x30) = param_1;
    FUN_0002f63c(5,iVar2,4);
    *(undefined4 *)(iVar1 + 0x38) = 2;
    apply_selected_light_mode();
    return;
  }
  return;
}



/* 0002dc20  FUN_0002dc20 */

uint FUN_0002dc20(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar2 = FUN_0002f5f0(0xd,&local_8);
  iVar1 = DAT_0002dc4c;
  if (iVar2 != 0) {
    *(undefined4 *)(DAT_0002dc4c + 0x10) = *local_8;
  }
  uVar3 = *(uint *)(iVar1 + 0x10);
  if (uVar3 < 0x50006) {
    return uVar3;
  }
  *(undefined4 *)(iVar1 + 0x10) = 0x50005;
  return 0x50005;
}



/* 0002dc50  FUN_0002dc50 */

void FUN_0002dc50(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002dc78;
  if (0x50005 < param_1) {
    param_1 = 0x50005;
  }
  iVar2 = DAT_0002dc78 + 0x10;
  *(uint *)(DAT_0002dc78 + 0x10) = param_1;
  FUN_0002f63c(0xd,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 2;
  apply_selected_light_mode();
  return;
}



/* 0002dc7c  FUN_0002dc7c */

undefined4 FUN_0002dc7c(void)

{
  int iVar1;
  int iVar2;
  int *local_8;
  
  local_8 = (int *)0x0;
  iVar2 = FUN_0002f5f0(5,&local_8);
  iVar1 = DAT_0002dcb0;
  if (iVar2 == 0) {
    iVar2 = *(int *)(DAT_0002dcb0 + 0x30);
  }
  else {
    iVar2 = *local_8;
    *(int *)(DAT_0002dcb0 + 0x30) = iVar2;
  }
  if (iVar2 - 1000U < 0x1b59) {
    return *(undefined4 *)(iVar1 + 0x30);
  }
  *(undefined4 *)(iVar1 + 0x30) = 4000;
  return 4000;
}



/* 0002dd04  FUN_0002dd04 */

undefined4 FUN_0002dd04(void)

{
  int iVar1;
  int iVar2;
  int *local_8;
  
  local_8 = (int *)0x0;
  iVar2 = FUN_0002f5f0(0xf,&local_8);
  iVar1 = DAT_0002dd30;
  if (iVar2 == 0) {
    iVar2 = *(int *)(DAT_0002dd30 + 0x34);
  }
  else {
    iVar2 = *local_8;
    *(int *)(DAT_0002dd30 + 0x34) = iVar2;
  }
  if (iVar2 - 0x32U < 0xfb) {
    return *(undefined4 *)(iVar1 + 0x34);
  }
  *(undefined4 *)(iVar1 + 0x34) = 100;
  return 100;
}



/* 0002dd34  FUN_0002dd34 */

void FUN_0002dd34(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002dd5c;
  if (param_1 - 0x32U < 0xfb) {
    iVar2 = DAT_0002dd5c + 0x34;
    *(int *)(DAT_0002dd5c + 0x34) = param_1;
    FUN_0002f63c(0xf,iVar2,4);
    *(undefined4 *)(iVar1 + 0x38) = 4;
    apply_selected_light_mode();
    return;
  }
  return;
}



/* 0002dd60  FUN_0002dd60 */

uint FUN_0002dd60(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar2 = FUN_0002f5f0(0xe,&local_8);
  iVar1 = DAT_0002dd8c;
  if (iVar2 != 0) {
    *(undefined4 *)(DAT_0002dd8c + 0x14) = *local_8;
  }
  uVar3 = *(uint *)(iVar1 + 0x14);
  if (uVar3 < 0x50006) {
    return uVar3;
  }
  *(undefined4 *)(iVar1 + 0x14) = 0x50005;
  return 0x50005;
}



/* 0002dd90  FUN_0002dd90 */

void FUN_0002dd90(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002ddb8;
  if (0x50005 < param_1) {
    param_1 = 0x50005;
  }
  iVar2 = DAT_0002ddb8 + 0x14;
  *(uint *)(DAT_0002ddb8 + 0x14) = param_1;
  FUN_0002f63c(0xe,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 4;
  apply_selected_light_mode();
  return;
}



/* 0002ddbc  consider_radar_warning */

void consider_radar_warning(void)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  undefined1 auStack_40 [52];
  
  puVar2 = DAT_0002de30;
  uVar6 = DAT_0002de30[0xe];
  uVar4 = 1 << (uVar6 & 0xff);
  if (((DAT_0002de30[10] & uVar4) != 0) && (puVar1 = DAT_0002de30 + 7, (*puVar1 & uVar4) != 0)) {
    iVar5 = DAT_0002de30[0x10] + -1;
    DAT_0002de30[0x10] = iVar5;
    if ((uVar4 & *puVar1 >> 0x10) == 0) {
      if (iVar5 < 1) {
        puVar2[0x10] = 0;
      }
    }
    else if (iVar5 < 1) {
      puVar2[0x10] = 0;
      return;
    }
    puVar3 = DAT_0002de30;
    if ((*(char *)(DAT_0002de30 + -1) != '\0') && (uVar6 < 7)) {
      puVar2[0xf] = uVar6;
      reset_light_outputs();
      puVar2[0xe] = 8;
      block_copy(auStack_40,puVar3 + 4,0x34);
      select_light_output(*puVar3,puVar3[1],puVar3[2],puVar3[3]);
      request_event(DAT_0002de34,0xf);
      return;
    }
  }
  return;
}



/* 0002de38  FUN_0002de38 */

void FUN_0002de38(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(0x10,&local_8);
  puVar1 = DAT_0002de68;
  if (iVar2 == 0) {
    uVar3 = *DAT_0002de68;
  }
  else {
    uVar3 = *local_8;
    *DAT_0002de68 = uVar3;
  }
  if (uVar3 < 0x65) {
    if (0x31 < uVar3) {
      return;
    }
    uVar3 = 0x32;
  }
  else {
    uVar3 = 100;
  }
  *puVar1 = uVar3;
  return;
}



/* 0002de6c  FUN_0002de6c */

void FUN_0002de6c(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0002de90;
  if (param_1 < 0x65) {
    if (param_1 < 0x32) {
      param_1 = 0x32;
    }
  }
  else {
    param_1 = 100;
  }
  *DAT_0002de90 = param_1;
  FUN_0002f63c(0x10,puVar1,4);
  apply_selected_light_mode();
  return;
}



/* 0002de94  load_light_settings */

void load_light_settings(void)

{
  FUN_0002dfa8();
  FUN_0002df5c();
  FUN_0002db50();
  FUN_0002e268();
  FUN_0002e160();
  FUN_0002db18();
  FUN_0002dc7c();
  FUN_0002ded8();
  FUN_0002e06c();
  FUN_0002dabc();
  FUN_0002dc20();
  FUN_0002dd60();
  FUN_0002dd04();
  FUN_0002e10c();
  FUN_0002de38();
  return;
}



/* 0002ded8  FUN_0002ded8 */

void FUN_0002ded8(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(10,&local_8);
  iVar1 = DAT_0002df00;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002df00 + 4);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002df00 + 4) = uVar3;
  }
  if (200 < uVar3) {
    *(undefined4 *)(iVar1 + 4) = 200;
  }
  return;
}



/* 0002df04  FUN_0002df04 */

void FUN_0002df04(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002df28;
  if (200 < param_1) {
    param_1 = 200;
  }
  iVar2 = DAT_0002df28 + 4;
  *(uint *)(DAT_0002df28 + 4) = param_1;
  FUN_0002f63c(10,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 0;
  apply_selected_light_mode();
  return;
}



/* 0002df2c  FUN_0002df2c */

void FUN_0002df2c(undefined4 param_1)

{
  block_copy(param_1,DAT_0002df34,0x44);
  return;
}



/* 0002df38  init_light_events */

void init_light_events(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined1 auStack_40 [56];
  
  init_event_table(DAT_0002df58,*DAT_0002df54,DAT_0002df50,6);
  puVar1 = DAT_0002e104;
  if (DAT_0002e104[0xe] == 6) {
    DAT_0002e104[0xf] = 6;
    reset_light_outputs();
    puVar2 = DAT_0002e104;
    puVar1[0xe] = 10;
    block_copy(auStack_40,puVar2 + 4,0x34);
    select_light_output(*DAT_0002e104,DAT_0002e104[1],DAT_0002e104[2],DAT_0002e104[3]);
    request_event(DAT_0002e108,0x12);
    return;
  }
  apply_selected_light_mode();
  return;
}



/* 0002df5c  FUN_0002df5c */

void FUN_0002df5c(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(7,&local_8);
  iVar1 = DAT_0002df88;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002df88 + 0x24);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002df88 + 0x24) = uVar3;
  }
  if (0x7f < uVar3) {
    uVar3 = 0x7f;
    *(undefined4 *)(iVar1 + 0x24) = 0x7f;
  }
  *(uint *)(iVar1 + 0x24) = uVar3 | 0x40;
  return;
}



/* 0002df8c  FUN_0002df8c */

void FUN_0002df8c(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_0002dfa4;
  if (param_1 < 0x80) {
    *(uint *)(DAT_0002dfa4 + 0x24) = param_1 | 0x40;
    FUN_0002f63c(7,iVar1 + 0x24,4);
    return;
  }
  return;
}



/* 0002dfa8  FUN_0002dfa8 */

uint FUN_0002dfa8(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  byte *local_10;
  
  iVar1 = DAT_0002dfdc;
  uVar2 = *(uint *)(DAT_0002dfdc + 0x38);
  if (uVar2 != 0xb) {
    if (6 < uVar2) {
      uVar2 = *(uint *)(DAT_0002dfdc + 0x3c);
    }
    return uVar2;
  }
  local_10 = (byte *)0x0;
  iVar3 = FUN_0002f5f0(2,&local_10);
  if (iVar3 == 0) {
    uVar2 = *(uint *)(iVar1 + 0x38);
  }
  else {
    uVar2 = (uint)*local_10;
    *(uint *)(iVar1 + 0x38) = uVar2;
  }
  if (6 < uVar2) {
    *(undefined4 *)(iVar1 + 0x38) = 0;
  }
  return *(uint *)(iVar1 + 0x38);
}



/* 0002dfe0  FUN_0002dfe0 */

void FUN_0002dfe0(void)

{
  uint local_8;
  
  local_8 = *(uint *)(DAT_0002dffc + 0x38);
  if (6 < local_8) {
    local_8 = *(uint *)(DAT_0002dffc + 0x3c);
  }
  FUN_0002f63c(2,&local_8,4);
  return;
}



/* 0002e014  FUN_0002e014 */

void FUN_0002e014(void)

{
  char *pcVar1;
  undefined1 auStack_40 [52];
  
  pcVar1 = DAT_0002e064;
  if ((*DAT_0002e064 == '\0') || (6 < *(uint *)(DAT_0002e064 + 0x3c))) {
    return;
  }
  pcVar1[0x3c] = '\x06';
  pcVar1[0x3d] = '\0';
  pcVar1[0x3e] = '\0';
  pcVar1[0x3f] = '\0';
  FUN_0002dfe0();
  *(undefined4 *)(pcVar1 + 0x40) = *(undefined4 *)(pcVar1 + 0x3c);
  reset_light_outputs();
  pcVar1[0x3c] = '\n';
  pcVar1[0x3d] = '\0';
  pcVar1[0x3e] = '\0';
  pcVar1[0x3f] = '\0';
  block_copy(auStack_40,pcVar1 + 0x14,0x34);
  select_light_output(*(undefined4 *)(pcVar1 + 4),*(undefined4 *)(pcVar1 + 8),
                      *(undefined4 *)(pcVar1 + 0xc),*(undefined4 *)(pcVar1 + 0x10));
  request_event(DAT_0002e068,0x13);
  return;
}



/* 0002e06c  FUN_0002e06c */

void FUN_0002e06c(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(0xb,&local_8);
  iVar1 = DAT_0002e094;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002e094 + 8);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002e094 + 8) = uVar3;
  }
  if (100 < uVar3) {
    *(undefined4 *)(iVar1 + 8) = 100;
  }
  return;
}



/* 0002e098  FUN_0002e098 */

void FUN_0002e098(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002e0bc;
  if (100 < param_1) {
    param_1 = 100;
  }
  iVar2 = DAT_0002e0bc + 8;
  *(uint *)(DAT_0002e0bc + 8) = param_1;
  FUN_0002f63c(0xb,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 3;
  apply_selected_light_mode();
  return;
}



/* 0002e10c  FUN_0002e10c */

void FUN_0002e10c(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(0x11,&local_8);
  iVar1 = DAT_0002e134;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002e134 + 0x18);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002e134 + 0x18) = uVar3;
  }
  if (200 < uVar3) {
    *(undefined4 *)(iVar1 + 0x18) = 200;
  }
  return;
}



/* 0002e138  FUN_0002e138 */

void FUN_0002e138(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002e15c;
  if (200 < param_1) {
    param_1 = 200;
  }
  iVar2 = DAT_0002e15c + 0x18;
  *(uint *)(DAT_0002e15c + 0x18) = param_1;
  FUN_0002f63c(0x11,iVar2,4);
  *(undefined4 *)(iVar1 + 0x38) = 5;
  apply_selected_light_mode();
  return;
}



/* 0002e160  FUN_0002e160 */

void FUN_0002e160(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *local_8;
  
  local_8 = (uint *)0x0;
  iVar2 = FUN_0002f5f0(3,&local_8);
  iVar1 = DAT_0002e18c;
  if (iVar2 == 0) {
    uVar3 = *(uint *)(DAT_0002e18c + 0x28);
  }
  else {
    uVar3 = *local_8;
    *(uint *)(DAT_0002e18c + 0x28) = uVar3;
  }
  if (0x7f < uVar3) {
    uVar3 = 0x7f;
    *(undefined4 *)(iVar1 + 0x28) = 0x7f;
  }
  *(uint *)(iVar1 + 0x28) = uVar3 | 0x40;
  return;
}



/* 0002e190  FUN_0002e190 */

void FUN_0002e190(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  if (0x7f < param_1) {
    return;
  }
  uVar1 = (uint)*(byte *)(DAT_0002e1d0 + 0x38);
  if (6 < uVar1) {
    uVar1 = (uint)*(byte *)(DAT_0002e1d0 + 0x3c);
  }
  uVar2 = *(uint *)(DAT_0002e1d0 + 0x28);
  *(uint *)(DAT_0002e1d0 + 0x28) = param_1 | 0x40;
  if (((param_1 | 0x40) & uVar2 & 1 << uVar1 & 0xffU) == 0) {
    apply_selected_light_mode();
  }
  FUN_0002f63c(3,DAT_0002e1d0 + 0x28,4);
  return;
}



/* 0002e1d4  recover_after_quiet */

void recover_after_quiet(void)

{
  int iVar1;
  
  iVar1 = DAT_0002e1f4;
  *(undefined4 *)(DAT_0002e1f4 + 0x40) = 6;
  if ((*(char *)(iVar1 + -4) == '\0') || (*(int *)(iVar1 + 0x38) != 8)) {
    return;
  }
  request_event(DAT_0002e1f8,0x14);
  return;
}



/* 0002e1fc  FUN_0002e1fc */

void FUN_0002e1fc(void)

{
  *DAT_0002e208 = 0;
  reset_light_outputs();
  return;
}



/* 0002e20c  apply_selected_light_mode */

void apply_selected_light_mode(void)

{
  char *pcVar1;
  uint uVar2;
  uint uVar3;
  undefined1 auStack_48 [56];
  
  pcVar1 = DAT_0002e264;
  if (*DAT_0002e264 != '\0') {
    uVar3 = *(uint *)(DAT_0002e264 + 0x3c);
    uVar2 = *(uint *)(DAT_0002e264 + 0x28);
    while( true ) {
      if (6 < uVar3) {
        pcVar1[0x3c] = '\0';
        pcVar1[0x3d] = '\0';
        pcVar1[0x3e] = '\0';
        pcVar1[0x3f] = '\0';
      }
      if ((uVar2 & 1 << (*(uint *)(pcVar1 + 0x3c) & 0xff)) != 0) break;
      uVar3 = *(uint *)(pcVar1 + 0x3c) + 1;
      *(uint *)(pcVar1 + 0x3c) = uVar3;
    }
    reset_light_outputs();
    FUN_0002e66c(0);
    FUN_0002ccdc(pcVar1[0x3c]);
    block_copy(auStack_48,DAT_0002e264 + 0x14,0x34);
    select_light_output(*(undefined4 *)(pcVar1 + 4),*(undefined4 *)(pcVar1 + 8),
                        *(undefined4 *)(pcVar1 + 0xc),*(undefined4 *)(pcVar1 + 0x10));
  }
  return;
}



/* 0002e268  FUN_0002e268 */

undefined4 FUN_0002e268(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  iVar1 = FUN_0002f5f0(9,&local_8);
  if (iVar1 == 0) {
    return *(undefined4 *)(DAT_0002e288 + 0x1c);
  }
  uVar2 = *local_8;
  *(undefined4 *)(DAT_0002e288 + 0x1c) = uVar2;
  return uVar2;
}



/* 0002e28c  FUN_0002e28c */

void FUN_0002e28c(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = DAT_0002e29c;
  *(undefined4 *)(DAT_0002e29c + 0x1c) = param_1;
  FUN_0002f63c(9,iVar1 + 0x1c,4);
  return;
}



/* 0002e2a0  FUN_0002e2a0 */

void FUN_0002e2a0(undefined1 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_0002e2cc;
  *(undefined1 *)(DAT_0002e2cc + 2) = param_1;
  if (param_2 != 0) {
    block_copy(iVar1 + 3);
  }
  iVar1 = timer_start(*DAT_0002e2d0,0x666,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002e2d4  FUN_0002e2d4 */

void FUN_0002e2d4(void)

{
  int iVar1;
  
  iVar1 = timer_create(DAT_0002e300,(sigevent *)0x0,DAT_0002e2fc);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_00026488(DAT_0002e304,0x101);
  *DAT_0002f16c = DAT_0002e308;
  return;
}



/* 0002e30c  FUN_0002e30c */

void FUN_0002e30c(undefined4 param_1,int param_2)

{
  undefined1 local_110;
  undefined1 local_10f;
  undefined1 local_10e;
  undefined1 auStack_10d [261];
  
  local_110 = 0x57;
  local_10f = 9;
  local_10e = 0;
  block_copy(auStack_10d,param_1,param_2);
  FUN_0002f14c(&local_110,param_2 + 3);
  return;
}



/* 0002e33c  FUN_0002e33c */

/* WARNING: Removing unreachable block (ram,0x0003042a) */
/* WARNING: Removing unreachable block (ram,0x0003040a) */

void FUN_0002e33c(char *param_1,uint param_2)

{
  char *pcVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 extraout_r3;
  undefined4 extraout_r3_00;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  pcVar1 = DAT_0002e530;
  if ((param_2 == 0) || (*DAT_0002e530 != -1)) {
    return;
  }
  clear_bytes(DAT_0002e530 + 0x101,0x102);
  *pcVar1 = *param_1;
  pcVar1[1] = param_1[1];
  uVar3 = extraout_r3;
  if (2 < param_2) {
    block_copy(pcVar1 + 2,param_1 + 2,param_2 - 2);
    uVar3 = extraout_r3_00;
  }
  if (*pcVar1 == 'W') {
    uVar4 = (uint)(byte)pcVar1[1];
    if (uVar4 != 0x10) {
      if (uVar4 < 0x11) {
        if (uVar4 < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x0002e388. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)(&switchD_0002e388::switchdataD_0002e38c +
                    (uint)(&switchD_0002e388::switchdataD_0002e38c)[uVar4] * 2))();
          return;
        }
      }
      else {
        if (uVar4 == 0x23) {
          block_copy(DAT_0003040c,param_1,0xf0,uVar3,unaff_r4,unaff_lr);
          uVar2 = 0xae;
          goto LAB_00030464;
        }
        if (uVar4 < 0x24) {
          if (0x14 < uVar4) {
            if (uVar4 == 0x20) {
              if (param_2 < 0xf2) {
                uVar3 = 5;
                goto LAB_0002e4ee;
              }
              block_copy(DAT_0003042c,pcVar1 + 2,0xf0,uVar3,unaff_r4,unaff_lr);
              uVar2 = 0xab;
LAB_00030464:
              FUN_0002e66c(4);
              *DAT_00030474 = uVar2;
              return;
            }
            if (uVar4 == 0x21) {
              uVar2 = 0xac;
              goto LAB_00030464;
            }
            if (uVar4 == 0x22) {
              FUN_0002d9c4(0xc);
              uVar2 = 0xad;
              goto LAB_00030464;
            }
          }
        }
        else if (uVar4 == 0x43) {
          if (pcVar1[2] == '\x01') {
            FUN_000346d8(pcVar1 + 3);
            FUN_0002dd34();
          }
        }
        else if (uVar4 < 0x44) {
          if (uVar4 == 0x40) {
            if (pcVar1[2] == '\x01') {
              FUN_000346d8(pcVar1 + 3);
              FUN_0002daec();
            }
          }
          else if (uVar4 == 0x41) {
            if (pcVar1[2] == '\x01') {
              FUN_000346d8(pcVar1 + 3);
              FUN_0002dc50();
            }
          }
          else if ((uVar4 == 0x42) && (pcVar1[2] == '\x01')) {
            FUN_000346d8(pcVar1 + 3);
            FUN_0002dd90();
          }
        }
        else if (uVar4 == 0x44) {
          if (pcVar1[2] == '\x01') {
            FUN_000346d8(pcVar1 + 3);
            FUN_0002de6c();
          }
        }
        else if ((uVar4 == 0x45) && (pcVar1[2] == '\x01')) {
          FUN_000346d8(pcVar1 + 3);
          FUN_0002e138();
        }
      }
    }
    uVar3 = 0;
  }
  else {
    uVar3 = 6;
  }
LAB_0002e4ee:
  FUN_0002e2a0(uVar3,0);
  return;
}



/* 0002e534  FUN_0002e534 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002e534(void)

{
  bool bVar1;
  float *pfVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  uint in_fpscr;
  float fVar4;
  undefined4 extraout_s1;
  undefined8 uVar5;
  
  uVar3 = FUN_0002f314(1);
  fVar4 = (float)VectorSignedToFloat(uVar3,(byte)(in_fpscr >> 0x16) & 3);
  fVar4 = fVar4 * 6.0 * DAT_0002e610 * DAT_0002e614;
  uVar3 = FUN_000267ec(((fVar4 * DAT_0002e618) / (DAT_0002e61c - fVar4)) / DAT_0002e618);
  uVar3 = FUN_000272e8(uVar3);
  uVar5 = FUN_000266ec(uVar3,extraout_s1,(int)DAT_0002e620,(int)((ulonglong)DAT_0002e620 >> 0x20),
                       in_r3);
  uVar5 = FUN_000264ba((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)DAT_0002e628,
                       (int)((ulonglong)DAT_0002e628 >> 0x20));
  uVar5 = FUN_000266ec((int)DAT_0002e630,(int)((ulonglong)DAT_0002e630 >> 0x20),(int)uVar5,
                       (int)((ulonglong)uVar5 >> 0x20));
  FUN_000265fc((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)DAT_0002e638,
               (int)((ulonglong)DAT_0002e638 >> 0x20));
  fVar4 = (float)FUN_00026874();
  pfVar2 = DAT_0002e640;
  DAT_0002e640[1] = fVar4;
  software_interrupt(0x4c);
  fVar4 = (float)VectorSignedToFloat(0,(byte)(in_fpscr >> 0x16) & 3);
  *pfVar2 = fVar4 * 0.25;
  bVar1 = (int)pfVar2[1] + 0xbf800000U < 0x1bc0001;
  if (bVar1) {
    FUN_0003104c(0x16);
  }
  else {
    _DAT_50000508 = 0x400000;
  }
  FUN_0002e758(bVar1);
  return;
}



/* 0002e644  FUN_0002e644 */

void FUN_0002e644(void)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = *(char *)(DAT_0002e668 + 1);
  if (cVar1 == '\x02') {
    uVar2 = 10;
  }
  else if (cVar1 == '\x01') {
    uVar2 = 8;
  }
  else {
    if (cVar1 != '\x03') {
      return;
    }
    uVar2 = 7;
  }
  request_status(uVar2);
  return;
}



/* 0002e66c  FUN_0002e66c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002e66c(int param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auStack_68 [40];
  uint local_40;
  uint local_30;
  
  iVar2 = FUN_0002e7e0();
  FUN_0002df2c(auStack_68);
  uVar4 = 3;
  if (param_1 == 0) {
LAB_0002e6b8:
    uVar4 = 1;
  }
  else {
    if (param_1 == 1) {
      iVar3 = FUN_0002d9b8();
      if (iVar3 == 1) {
        return;
      }
    }
    else {
      if (param_1 == 3) {
        local_40 = 0;
        goto LAB_0002e6b8;
      }
      if (param_1 != 4) goto LAB_0002e6ba;
    }
    local_40 = 0xffffffff;
  }
LAB_0002e6ba:
  pcVar1 = DAT_0002e73c;
  if ((local_40 & 1 << (local_30 & 0xff)) == 0) {
    if (iVar2 != 0) {
      *DAT_0002e73c = '\x01';
      FUN_0002ce9c(uVar4);
      FUN_00032cd0();
      FUN_00030fc2(0xb);
      _DAT_5000050c = 0x800;
      FUN_00030b30(1);
      set_brightness_factor(0);
    }
  }
  else if (iVar2 == 0) {
    FUN_00032cf8();
    reset_serial_buffer();
    FUN_00030fc2(0xb);
    _DAT_50000508 = 0x800;
    FUN_00030b30(1);
    if (param_1 == 4) {
      *pcVar1 = '\x01';
      FUN_0002ce9c(uVar4);
      FUN_00032cd0();
    }
    else {
      if (*pcVar1 != '\0') {
        FUN_0002ceb0();
      }
      *pcVar1 = '\0';
      FUN_0002cf08();
      FUN_0002c96c();
    }
  }
  return;
}



/* 0002e740  FUN_0002e740 */

void FUN_0002e740(void)

{
  FUN_0002cd7c();
  FUN_0002c860();
  *DAT_0002e754 = 0;
  return;
}



/* 0002e758  FUN_0002e758 */

void FUN_0002e758(int param_1)

{
  char cVar1;
  
  cVar1 = *(char *)(DAT_0002e784 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x03')) {
    if (param_1 == 0) {
      *(undefined1 *)(DAT_0002e784 + 1) = 4;
      request_status(0xb);
      return;
    }
  }
  else if ((cVar1 == '\x04') && (param_1 == 1)) {
    FUN_0002e7f4(0);
    return;
  }
  return;
}



/* 0002e788  FUN_0002e788 */

void FUN_0002e788(void)

{
  int iVar1;
  
  FUN_00030f78(0x1d,0);
  FUN_00030f78(5,0);
  FUN_0002e7f4(0);
  FUN_0002e644();
  FUN_00032d04();
  iVar1 = timer_create(DAT_0002e7d8,(sigevent *)0x0,DAT_0002e7d4);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = timer_create(DAT_0002e7d8 + 4,(sigevent *)0x0,DAT_0002e7dc);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002e7e0  FUN_0002e7e0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_0002e7e0(void)

{
  return (_DAT_50000504 >> 0xb & 1) != 0;
}



/* 0002e7f4  FUN_0002e7f4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002e7f4(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  bool bVar4;
  
  bVar4 = (_DAT_50000510 >> 5 & 1) == 0;
  if ((_DAT_50000510 >> 0x1d & 1) == 0) {
    FUN_0002ec1c();
    if (bVar4) {
      uVar2 = 1;
    }
    else {
      uVar2 = 4;
    }
  }
  else {
    FUN_0002ebdc();
    if (bVar4) {
      uVar2 = 3;
    }
    else {
      uVar2 = 2;
    }
  }
  cVar1 = *(char *)(DAT_0002e860 + 1);
  *(undefined1 *)(DAT_0002e860 + 1) = uVar2;
  if (cVar1 == '\0') {
switchD_0002e844_caseD_0:
    return;
  }
  switch(uVar2) {
  default:
    goto switchD_0002e844_caseD_0;
  case 1:
    uVar3 = 5;
    break;
  case 2:
    uVar3 = 4;
    break;
  case 3:
    uVar3 = 6;
  }
  FUN_0002d9c4(uVar3);
  return;
}



/* 0002e88c  handle_target_frame */

void handle_target_frame(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined1 auStack_60 [84];
  
  clear_bytes(auStack_60,0x50);
  if (*DAT_0002e8f8 == '\0') {
    block_copy(auStack_60,param_1 + 5,0x50);
  }
  else {
    FUN_0002ea74(auStack_60);
  }
  block_copy(DAT_0002e8fc,auStack_60,0x50);
  reconcile_target_history(auStack_60);
  block_copy(DAT_0002e900,auStack_60,0x50);
  update_presence(auStack_60);
  uVar2 = 0;
  iVar3 = DAT_0002e900 + 0x50;
  do {
    iVar1 = iVar3 + uVar2 * 0x50;
    block_copy(iVar1,iVar1 + 0x50,0x50);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x28);
  return;
}



/* 0002e978  FUN_0002e978 */

void FUN_0002e978(void)

{
  undefined1 auStack_48 [40];
  uint local_20;
  uint local_10;
  
  FUN_0002df2c(auStack_48);
  if ((local_20 & 1 << (local_10 & 0xff)) != 0) {
    *DAT_0002e9a0 = 1;
    request_status(9);
  }
  return;
}



/* 0002e9a4  check_radar_freshness */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void check_radar_freshness(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  
  iVar2 = DAT_0002ea20;
  iVar3 = DAT_0002ea1c;
  cVar1 = *(char *)(DAT_0002ea1c + 3);
  if (cVar1 == *(char *)(DAT_0002ea20 + 4)) {
    bVar4 = *(char *)(DAT_0002ea20 + 3) + 1;
    *(byte *)(DAT_0002ea20 + 3) = bVar4;
    if (0x32 < bVar4) {
      *(undefined1 *)(iVar2 + 3) = 0;
      *(undefined1 *)(iVar3 + 2) = 0;
      *(undefined4 *)(iVar3 + 0x1e) = 0;
      *(undefined4 *)(iVar3 + 0x22) = 0;
      *(undefined4 *)(iVar3 + 0x26) = 0;
      *(undefined4 *)(iVar3 + 0x2a) = 0;
      iVar3 = FUN_0002d9b8();
      if (iVar3 == 2) {
        FUN_0002cfb4();
      }
    }
    if ((*(char *)(iVar2 + 3) == '\x1e') && (iVar3 = FUN_0002d9b8(), iVar3 == 2)) {
      reset_serial_buffer();
      FUN_0002eb24();
      *(undefined4 *)(DAT_0002ea24 + 0x700) = 3;
      _DAT_5000050c = 0x800;
      (*DAT_0002ea28)(64000);
      _DAT_50000508 = 0x800;
      return;
    }
  }
  else {
    *(undefined1 *)(DAT_0002ea20 + 3) = 0;
    *(char *)(iVar2 + 4) = cVar1;
  }
  return;
}



/* 0002ea2c  FUN_0002ea2c */

void FUN_0002ea2c(void)

{
  return;
}



/* 0002ea30  update_presence */

void update_presence(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_0002ea70;
  if (*(int *)(param_1 + 4) == 0) {
    if (*(char *)(DAT_0002ea70 + 1) != '\0') {
      bVar2 = *(char *)(DAT_0002ea70 + 2) + 1;
      *(byte *)(DAT_0002ea70 + 2) = bVar2;
      if (9 < bVar2) {
        *(undefined1 *)(iVar1 + 1) = 0;
        recover_after_quiet();
        *(undefined1 *)(iVar1 + 2) = 0;
      }
    }
    uVar3 = 1;
  }
  else {
    *(undefined1 *)(DAT_0002ea70 + 1) = 1;
    *(undefined1 *)(iVar1 + 2) = 0;
    consider_radar_warning();
    uVar3 = 0;
  }
  set_brightness_factor(uVar3);
  increment_report_counter();
  return;
}



/* 0002ea74  FUN_0002ea74 */

void FUN_0002ea74(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint in_fpscr;
  undefined4 uVar8;
  float fVar9;
  
  iVar2 = DAT_0002eb20;
  iVar1 = DAT_0002eb1c;
  bVar3 = *(char *)(DAT_0002eb1c + 4) + 1;
  *(byte *)(DAT_0002eb1c + 4) = bVar3;
  if (((uint)bVar3 % 0x3c < 0x1e) && (*(int *)(iVar2 + 4) < 1)) {
    uVar4 = *(byte *)(iVar1 + 3) + 1;
    *(char *)(iVar1 + 3) = (char)uVar4;
    *(uint *)(iVar2 + 4) = (uVar4 & 7) + 1;
    iVar5 = 0;
    while (iVar5 < *(int *)(iVar2 + 4)) {
      iVar7 = iVar5 * 5;
      iVar6 = iVar2 + iVar5 * 8;
      iVar5 = iVar5 + 1;
      uVar8 = VectorSignedToFloat(*(int *)(iVar2 + 4) * -5 + iVar7 + 0x96,
                                  (byte)(in_fpscr >> 0x16) & 3);
      *(undefined4 *)(iVar6 + 8) = uVar8;
      *(undefined4 *)(iVar6 + 0xc) = 0x41400000;
    }
  }
  iVar5 = 0;
  do {
    if (*(int *)(iVar2 + 4) <= iVar5) {
LAB_0002eb0e:
      *(byte *)(iVar1 + 4) = bVar3;
      block_copy(param_1,DAT_0002eb20,0x50);
      return;
    }
    iVar7 = iVar2 + iVar5 * 8;
    fVar9 = *(float *)(iVar7 + 8) - *(float *)(iVar7 + 0xc) * 0.125;
    *(float *)(iVar7 + 8) = fVar9;
    if (fVar9 <= 0.0) {
      bVar3 = 0x1e;
      *(undefined4 *)(iVar2 + 4) = 0;
      goto LAB_0002eb0e;
    }
    iVar5 = iVar5 + 1;
  } while( true );
}



/* 0002eb24  FUN_0002eb24 */

void FUN_0002eb24(void)

{
  clear_bytes(DAT_0002eb2c,0x50);
  return;
}



/* 0002eb30  copy_filtered_report */

void copy_filtered_report(undefined4 param_1)

{
  block_copy(param_1,DAT_0002eb38,0x50);
  return;
}



/* 0002eb3c  FUN_0002eb3c */

undefined4 FUN_0002eb3c(char *param_1)

{
  int iVar1;
  
  iVar1 = (int)(*DAT_0002eb6c - DAT_0002eb6c[1]);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  *param_1 = (char)(int)DAT_0002eb6c[1] + -0x80;
  if (iVar1 < 6) {
    return 1;
  }
  return 0;
}



/* 0002eb70  FUN_0002eb70 */

void FUN_0002eb70(void)

{
  int iVar1;
  
  FUN_0002f2f0(0);
  iVar1 = timer_create(DAT_0002eba8,(sigevent *)0x0,DAT_0002eba4);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = timer_create(DAT_0002eba8 + 4,(sigevent *)0x1,DAT_0002ebac);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ebb0  FUN_0002ebb0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002ebb0(void)

{
  int iVar1;
  
  _DAT_50000508 = 0x80000000;
  iVar1 = timer_start(*DAT_0002ebd8,0xccd,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ebdc  FUN_0002ebdc */

void FUN_0002ebdc(void)

{
  int iVar1;
  
  FUN_00030fae(0x1f);
  FUN_00030fae(0x16);
  FUN_0003104c(0x16);
  FUN_0002f1ec(1,DAT_0002ec14);
  iVar1 = timer_start(*(undefined4 *)(DAT_0002ec18 + 4),0x8000,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ec1c  FUN_0002ec1c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002ec1c(void)

{
  timer_stop(*(undefined4 *)(DAT_0002ec54 + 4));
  FUN_0003104c(0x1f);
  _DAT_50000508 = 0x400000;
  FUN_0002f200(1);
  FUN_00030f66(0x1f,0);
  FUN_00030f66(0x16,0);
  return;
}



/* 0002ec58  FUN_0002ec58 */

void FUN_0002ec58(void)

{
  FUN_0002e534();
  FUN_0003104c(0x1f);
  return;
}



/* 0002ec68  periodic_tick */

void periodic_tick(void)

{
  uint *puVar1;
  undefined1 uVar2;
  undefined4 local_10;
  
  puVar1 = DAT_0002ecb0;
  *DAT_0002ecb0 = *DAT_0002ecb0 + 1;
  local_10 = 0;
  thunk_FUN_0002fc28();
  if (*puVar1 % 0x12d == 0) {
    uVar2 = 2;
  }
  else {
    if (*puVar1 % 9 != 0) goto LAB_0002eca2;
    uVar2 = 1;
  }
  local_10 = CONCAT31(local_10._1_3_,uVar2);
LAB_0002eca2:
  enqueue_event(&local_10,1,DAT_0002ecb4);
  return;
}



/* 0002ecb8  init_periodic_tick */

void init_periodic_tick(void)

{
  int iVar1;
  
  iVar1 = timer_create((clockid_t)DAT_0002ecec,(sigevent *)0x1,DAT_0002ece8);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = timer_start(*DAT_0002ecec,0x4000,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002ecf0  FUN_0002ecf0 */

undefined4 FUN_0002ecf0(void)

{
  return *DAT_0002ecf8;
}



/* 0002ed18  parse_uart_frame */

void parse_uart_frame(void)

{
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  char cVar5;
  uint uVar6;
  undefined1 auStack_118 [260];
  
  iVar1 = DAT_0002edb8;
  uVar3 = 0;
  uVar6 = (uint)*(ushort *)(DAT_0002edb8 + 4);
  if (7 < uVar6) {
    for (; (int)uVar3 < (int)(uVar6 - 1); uVar3 = uVar3 + 1 & 0xff) {
      if ((*(char *)(DAT_0002edbc + uVar3) == 'A') && (*(char *)(DAT_0002edbc + uVar3 + 1) == 'T'))
      {
        if (uVar3 != 0) {
          iVar4 = uVar3 + DAT_0002edbc;
          *(ushort *)(DAT_0002edb8 + 4) = *(ushort *)(DAT_0002edb8 + 4) - (short)uVar3;
          block_copy(auStack_118,iVar4);
          block_copy(DAT_0002edbc,auStack_118,*(undefined2 *)(iVar1 + 4));
          return;
        }
        break;
      }
    }
    uVar3 = (uint)*(byte *)(DAT_0002edbc + 3);
    if (uVar3 <= uVar6) {
      uVar6 = uVar3 - 2 & 0xff;
      if ((*(char *)(DAT_0002edbc + uVar6) == '\r') && (*(char *)(DAT_0002edbc + uVar6 + 1) == '\n')
         ) {
        cVar5 = '\0';
        for (uVar6 = 0; uVar6 < (uVar3 - 3 & 0xffff); uVar6 = uVar6 + 1 & 0xffff) {
          cVar5 = cVar5 + *(char *)(DAT_0002edbc + uVar6);
        }
        if (*(char *)(uVar3 + DAT_0002edbc + -3) == cVar5) {
          *(undefined2 *)(DAT_0002edb8 + 4) = 0;
          uVar2 = dispatch_uart_frame(DAT_0002edbc);
          *(undefined1 *)(iVar1 + 1) = uVar2;
          return;
        }
      }
      else {
        thunk_FUN_0002fc28();
      }
      *(undefined2 *)(iVar1 + 4) = 0;
    }
  }
  return;
}



/* 0002edc0  service_uart_transactions */

void service_uart_transactions(void)

{
  char *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = DAT_0002ee20;
  pcVar1 = DAT_0002ee1c;
  if (*DAT_0002ee1c != '\0') {
    return;
  }
  if (DAT_0002ee1c[2] == -1) {
    iVar3 = FUN_00030458();
    pcVar1[2] = (char)iVar3;
    if (iVar3 != 0xff) {
      send_pending_request();
      iVar3 = timer_start(*puVar2,0x28000,0);
      if (iVar3 != 0) {
        FUN_00029390();
      }
    }
  }
  else if ((DAT_0002ee1c[1] != -1) && (DAT_0002ee1c[2] == DAT_0002ee1c[1])) {
    iVar3 = timer_stop(*DAT_0002ee20);
    if (iVar3 != 0) {
      FUN_00029390();
    }
    pcVar1[1] = -1;
    pcVar1[2] = -1;
  }
  parse_uart_frame();
  return;
}



/* 0002ee24  init_serial_link */

void init_serial_link(void)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = DAT_0002ee4c;
  if (*DAT_0002ee4c != '\0') {
    install_uart_receiver(DAT_0002ee50);
    iVar2 = timer_create(DAT_0002ee58,(sigevent *)0x0,DAT_0002ee54);
    if (iVar2 != 0) {
      FUN_00029390();
    }
    *pcVar1 = '\0';
  }
  return;
}



/* 0002ee5c  reset_serial_buffer */

void reset_serial_buffer(void)

{
  int iVar1;
  
  iVar1 = DAT_0002ee78;
  *(undefined2 *)(DAT_0002ee78 + 4) = 0;
  clear_bytes(DAT_0002ee7c,0x100);
  *(undefined1 *)(iVar1 + 1) = 0xff;
  *(undefined1 *)(iVar1 + 2) = 0xff;
  return;
}



/* 0002ee80  FUN_0002ee80 */

void FUN_0002ee80(void)

{
  if (*DAT_0002ee9c == '\0') {
    *DAT_0002ee9c = '\x01';
    reset_serial_buffer();
    *DAT_0002fc24 = 0;
    FUN_00029678();
    FUN_00030f56(2);
    FUN_00030f56(3);
    return;
  }
  return;
}



/* 0002eea0  thunk_FUN_0002fc28 */

void thunk_FUN_0002fc28(void)

{
  *(undefined4 *)(DAT_0003279c + (uint)*DAT_0002fc30 * 4 + 0x600) = DAT_00032798;
  return;
}



/* 0002eea4  FUN_0002eea4 */

void FUN_0002eea4(void)

{
  FUN_0002fc34();
  FUN_0002fc28();
  return;
}



/* 0002eeb4  FUN_0002eeb4 */

void FUN_0002eeb4(void)

{
  char cVar1;
  
  if (*(short *)(DAT_0002eee0 + 2) == -1) {
    software_interrupt(0x74);
    cVar1 = *DAT_0002eee0;
    software_interrupt(0x73);
    if ((cVar1 != '\0') && (cVar1 != '\b')) {
      FUN_00029390(cVar1,1);
      return;
    }
  }
  return;
}



/* 0002eef0  FUN_0002eef0 */

void FUN_0002eef0(void)

{
  int iVar1;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  iVar1 = FUN_00031400();
  if (iVar1 != 0) {
    FUN_00029390();
  }
  local_28 = 0;
  iVar1 = FUN_000312a0(1,&local_28);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00031338(&local_28);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00031210();
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00029058(0);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_000309a6(DAT_0002ef94,DAT_0002ef90);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_0002bde6();
  FUN_0002f008();
  FUN_0002f1a4();
  FUN_0002efa0();
  FUN_0002f020();
  FUN_00028870();
  clear_bytes(&local_28,0x1c);
  local_28 = 0;
  uStack_24 = 0x14000;
  local_20 = 0x28000;
  local_1c = 3;
  local_14 = DAT_0002ef98;
  local_10 = DAT_0002ef9c;
  local_18 = 0;
  iVar1 = FUN_0002a010(&local_28);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002efa0  FUN_0002efa0 */

undefined8 FUN_0002efa0(void)

{
  int iVar1;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = 0;
  local_10 = 0;
  local_c = 0x1010100;
  local_14 = 1;
  iVar1 = FUN_00029f80(DAT_0002efd0,&local_18);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  return CONCAT44(local_14,local_18);
}



/* 0002efd4  FUN_0002efd4 */

void FUN_0002efd4(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00029ec0(DAT_0002f004,param_1,0xfffe);
  if ((((iVar1 != 0) && (iVar1 != 8)) && (iVar1 != 0x13)) && ((iVar1 != 0x11 && (iVar1 != 0x3401))))
  {
    FUN_00029390();
  }
  *(undefined1 *)(DAT_0002f004 + 0x10) = 0;
  return;
}



/* 0002f008  FUN_0002f008 */

void FUN_0002f008(void)

{
  int iVar1;
  undefined4 local_8;
  
  local_8 = 0;
  iVar1 = FUN_0002a1e8(&local_8);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002f020  FUN_0002f020 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002f020(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 auStack_90 [8];
  undefined2 local_88;
  undefined4 *local_84;
  undefined2 local_80;
  undefined4 *local_7c;
  undefined2 local_78;
  undefined4 *local_74;
  undefined2 local_70;
  undefined4 *local_6c;
  undefined2 local_68;
  undefined4 *local_64;
  undefined1 local_54;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  clear_bytes(auStack_90,0x40);
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_80 = FUN_000271a8(&local_1c,&DAT_0002f0c8,_DAT_10001080);
  local_7c = &local_1c;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  uVar1 = FUN_00030650();
  local_88 = FUN_000271a8(&local_3c,&DAT_0002f0cc,uVar1);
  local_84 = &local_3c;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_78 = FUN_000271a8(&local_2c,&DAT_0002f0cc,1);
  local_74 = &local_2c;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_70 = FUN_000271a8(&local_4c,"%d.%03d",0,0x74);
  local_6c = &local_4c;
  local_68 = local_70;
  local_64 = local_6c;
  FUN_0002aa66(auStack_90,"Qingdao Magene Intelligence Technology Co., Ltd");
  local_54 = 1;
  iVar2 = FUN_0002a444(auStack_90);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002f128  FUN_0002f128 */

undefined4 FUN_0002f128(void)

{
  if (*(short *)(DAT_0002f13c + 2) == -1) {
    return 0;
  }
  return 1;
}



/* 0002f14c  FUN_0002f14c */

void FUN_0002f14c(undefined4 param_1,undefined4 param_2)

{
  undefined4 uStack_c;
  
  uStack_c = param_2;
  FUN_0002a856(DAT_0002f160,param_1,&uStack_c,0xcc02,param_1);
  return;
}



/* 0002f17c  FUN_0002f17c */

void FUN_0002f17c(undefined4 param_1,undefined4 param_2)

{
  undefined4 uStack_c;
  
  uStack_c = param_2;
  FUN_0002a856(DAT_0002f190,param_1,&uStack_c,0xcc03,param_1);
  return;
}



/* 0002f1a4  FUN_0002f1a4 */

void FUN_0002f1a4(void)

{
  int iVar1;
  undefined1 auStack_30 [44];
  
  clear_bytes(auStack_30,0x2c);
  block_copy(auStack_30,DAT_0002f1d8,0x2c);
  block_copy(DAT_0002f1dc,auStack_30,0x2c);
  iVar1 = FUN_0002a8a8(DAT_0002f1dc);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002f1e0  FUN_0002f1e0 */

undefined2 FUN_0002f1e0(void)

{
  return *(undefined2 *)(DAT_0002f1e8 + 4);
}



/* 0002f1ec  FUN_0002f1ec */

void FUN_0002f1ec(void)

{
  int iVar1;
  
  iVar1 = FUN_00031aec();
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f200  FUN_0002f200 */

void FUN_0002f200(void)

{
  int iVar1;
  
  iVar1 = FUN_00031b98();
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f214  FUN_0002f214 */

/* WARNING: Heritage AFTER dead removal. Example location: s1 : 0x0002f286 */
/* WARNING: Restarted to delay deadcode elimination for space: register */

undefined4 FUN_0002f214(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint in_fpscr;
  float fVar3;
  undefined4 extraout_s1;
  float fVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  if (*(char *)(param_3 + 3) == '\0') {
    fVar4 = DAT_0002f2d8;
  }
  else {
    fVar4 = DAT_0002f2d4;
  }
  uVar2 = DAT_0002f2d0;
  switch(*(undefined1 *)(param_3 + 2)) {
  case 0:
    uVar2 = DAT_0002f2dc;
    break;
  case 1:
    uVar2 = DAT_0002f2e0;
    break;
  case 2:
    uVar2 = 0x3e800000;
    break;
  case 3:
    uVar2 = DAT_0002f2e4;
    break;
  case 4:
    uVar2 = 0x3f000000;
    break;
  case 5:
    uVar2 = 0x3f800000;
    break;
  case 6:
    uVar2 = 0x40000000;
    break;
  case 7:
    uVar2 = 0x40800000;
  }
  uVar1 = FUN_000267ca(0xc - (uint)(*(char *)(param_3 + 5) != '\0'));
  uVar1 = FUN_000276b0((int)DAT_0002f2e8,param_2,uVar1);
  uVar5 = FUN_000267ec(uVar2);
  uVar5 = FUN_00026608((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uVar1,extraout_s1);
  fVar3 = (float)VectorSignedToFloat(param_4,(byte)(in_fpscr >> 0x16) & 3);
  uVar6 = FUN_000267ec(fVar3 * fVar4);
  FUN_000266ec((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20)
              );
  uVar2 = FUN_00026874();
  return uVar2;
}



/* 0002f2f0  FUN_0002f2f0 */

void FUN_0002f2f0(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00031bdc(DAT_0002f30c,DAT_0002f308);
  if (iVar1 != 0) {
    *DAT_0002f310 = param_1;
  }
  return;
}



/* 0002f314  FUN_0002f314 */

int FUN_0002f314(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  uint local_8;
  
  local_8 = param_4 & 0xffff0000;
  FUN_00031cf0(param_1,&local_8);
  return (int)(short)local_8;
}



/* 0002f34c  FUN_0002f34c */

void FUN_0002f34c(int param_1,int param_2,undefined4 param_3,uint param_4)

{
  int *piVar1;
  undefined8 uVar2;
  uint local_28;
  
  local_28 = param_4;
  uVar2 = FUN_00026446(1,0,param_1);
  piVar1 = DAT_0002f4cc;
  if (*DAT_0002f4cc == param_1) {
    if (*(byte *)((int)DAT_0002f4cc + 5) < 0xb) {
                    /* WARNING: Could not recover jumptable at 0x0002f38e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_0002f38e::switchdataD_0002f392 +
                (uint)(&switchD_0002f38e::switchdataD_0002f392)[*(byte *)((int)DAT_0002f4cc + 5)] *
                2))((char)DAT_0002f4cc[-2] + '\x01',DAT_0002f4cc + -1,DAT_0002f4cc[-1]);
      return;
    }
  }
  else if (param_2 != 0) {
    FUN_0002b194(param_1,1);
    local_28 = local_28 & 0xffffff00;
    FUN_000297fc(&local_28);
    piVar1[2] = (uint)uVar2 | piVar1[2];
    piVar1[3] = (uint)((ulonglong)uVar2 >> 0x20) | piVar1[3];
    FUN_00029844(local_28 & 0xff);
  }
  return;
}



/* 0002f570  FUN_0002f570 */

void FUN_0002f570(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 1;
  if (*DAT_0002f5ac == param_1) {
    uVar3 = (uint)*(byte *)(DAT_0002f5ac + 1);
  }
  uVar2 = FUN_000317a4();
  if ((uVar3 != uVar2) || (DAT_0002f5ac[2] != 0 || DAT_0002f5ac[3] != 0)) {
    return;
  }
  iVar1 = timer_start(*(undefined4 *)(DAT_0002f348 + 8),0x19a,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f5b0  FUN_0002f5b0 */

void FUN_0002f5b0(void)

{
  int iVar1;
  
  iVar1 = timer_stop(*(undefined4 *)(DAT_0002f5c8 + 4));
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f5cc  FUN_0002f5cc */

void FUN_0002f5cc(void)

{
  int iVar1;
  
  iVar1 = FUN_0002bd58(DAT_0002f5ec);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_0002bbb8();
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f5f0  FUN_0002f5f0 */

undefined4 FUN_0002f5f0(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 auStack_20 [4];
  undefined4 local_1c;
  undefined1 auStack_18 [12];
  
  local_28 = 0;
  local_24 = 0;
  iVar1 = FUN_0002bce4(param_1 + 0x1111,param_1 + 0x2222,auStack_18,&local_28);
  if (iVar1 == 0) {
    iVar1 = FUN_0002bcf4(auStack_18,auStack_20);
    if (iVar1 != 0) {
      FUN_00029390();
    }
    *param_2 = local_1c;
    iVar1 = FUN_0002bc9c(auStack_18);
    if (iVar1 != 0) {
      FUN_00029390();
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



/* 0002f63c  FUN_0002f63c */

void FUN_0002f63c(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined4 local_18;
  uint uStack_14;
  
  clear_bytes(DAT_0002f6c0,10);
  block_copy(DAT_0002f6c0,param_2,param_3);
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  uStack_14 = param_3 + 3U >> 2;
  local_18 = DAT_0002f6c0;
  local_1c = (undefined2)(param_1 + 0x1111);
  local_1a = (undefined2)(param_1 + 0x2222);
  iVar1 = FUN_0002bce4(param_1 + 0x1111,param_1 + 0x2222,&local_28,&local_30);
  if (iVar1 == 0) {
    iVar1 = FUN_0002bd40(&local_28,&local_1c);
  }
  else if (iVar1 == 0x8609) {
    iVar1 = FUN_0002bd50(&local_28,&local_1c);
  }
  if (iVar1 == 0x8606) {
    FUN_0002bb78();
  }
  else if (iVar1 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002f6e0  FUN_0002f6e0 */

void FUN_0002f6e0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_1c = param_3;
  uStack_18 = param_4;
  iVar1 = FUN_00030bb8(param_1,param_2,&uStack_1c,1,1,param_1,param_2);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00031ef4(param_1 + 4,param_2,param_4,param_5);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  return;
}



/* 0002f718  FUN_0002f718 */

void FUN_0002f718(int param_1)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  
  FUN_00031db0(param_1 + 4);
  piVar1 = (int *)(param_1 + 4);
  piVar3 = (int *)(DAT_00031fc8 + (uint)*(byte *)(param_1 + 8) * 0x34);
  if ((*piVar3 != 0) && (uVar2 = (*piVar1 << 0xc) >> 0x18, -1 < (int)uVar2)) {
    *(int *)(&DAT_e000e180 + (uVar2 >> 5) * 4) = 1 << (uVar2 & 0x1f);
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  FUN_00031db0(piVar1);
  FUN_000318f2(*piVar1);
  if (*(char *)((int)piVar3 + 0x32) == '\0') {
    FUN_00030f44(*(undefined4 *)(*piVar1 + 0x508));
    FUN_00030f44(*(undefined4 *)(*piVar1 + 0x50c));
  }
  *(undefined1 *)((int)piVar3 + 0x2d) = 0;
  return;
}



/* 0002f72c  FUN_0002f72c */

void FUN_0002f72c(void)

{
  int iVar1;
  
  iVar1 = FUN_00030bb8();
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0002f744  FUN_0002f744 */

/* WARNING: Removing unreachable block (ram,0x000310ac) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002f744(uint param_1)

{
  _DAT_5000050c = 1 << (param_1 & 0xff);
  return;
}



/* 0002f750  FUN_0002f750 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002f750(uint param_1)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 & 0xff);
  _DAT_50000508 = uVar1 & ~_DAT_50000504;
  _DAT_5000050c = uVar1 & _DAT_50000504;
  return;
}



/* 0002f754  FUN_0002f754 */

void FUN_0002f754(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f780;
  uVar2 = 0;
  do {
    *(undefined4 *)((uint)*(byte *)(iVar1 + uVar2) * 4 + 0x50000700) = 3;
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 0002f784  FUN_0002f784 */

void FUN_0002f784(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 0002f7a0  FUN_0002f7a0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0002f7a0(void)

{
  byte bVar1;
  uint uVar2;
  
  FUN_0002f784();
  bVar1 = *DAT_0002f7c8;
  *DAT_0002f7c8 = bVar1 + 1;
  uVar2 = 1 << *(sbyte *)(DAT_0002f7cc + (uint)(byte)(bVar1 + 1) % 3);
  _DAT_50000508 = uVar2 & ~_DAT_50000504;
  _DAT_5000050c = uVar2 & _DAT_50000504;
  return;
}



/* 0002f7d0  select_light_output */

void select_light_output(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        )

{
  uint uVar1;
  int iVar2;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_20 = *DAT_0002f864;
  uStack_1c = DAT_0002f864[1];
  uStack_18 = DAT_0002f864[2];
  uStack_10 = param_1;
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  block_copy(DAT_0002f868,&uStack_10,0x44);
  uVar1 = *(uint *)(DAT_0002f868 + 0x38);
  if (uVar1 < 0xb) {
                    /* WARNING: Could not recover jumptable at 0x0002f7f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0002f7f0::switchdataD_0002f7f4 +
              (uint)(&switchD_0002f7f0::switchdataD_0002f7f4)[uVar1] * 2))();
    return;
  }
  if (uVar1 != 6) {
    iVar2 = FUN_00031904(DAT_0002f868 + -0x10,&local_20,DAT_0002f86c);
    if (iVar2 != 0) {
      FUN_00029390();
    }
    FUN_00031a0c(DAT_0002f868 + -0x10,DAT_0002f864 + -4,1,2);
  }
  iVar2 = DAT_0002f868;
  *(undefined2 *)(DAT_0002f868 + -8) = 0x640;
  *(undefined2 *)(iVar2 + -6) = 0x640;
  *(undefined2 *)(iVar2 + -4) = 0x640;
  *(undefined2 *)(iVar2 + -2) = 0x640;
  return;
}



/* 0002f898  set_brightness_factor */

void set_brightness_factor(int param_1)

{
  undefined4 uVar1;
  uint in_fpscr;
  float fVar2;
  
  uVar1 = 100;
  if (param_1 != 0) {
    uVar1 = *DAT_0002f8bc;
  }
  fVar2 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
  DAT_0002f8bc[-6] = fVar2 / DAT_0002f8c0;
  return;
}



/* 0002f8c4  reset_light_outputs */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_light_outputs(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        )

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_0002f934;
  *DAT_0002f934 = 0x640;
  puVar1[1] = 0x640;
  puVar1[2] = 0x640;
  puVar1[3] = 0x640;
  FUN_00031a7c(puVar1 + -4,1,param_3,param_4,param_3,param_4);
  FUN_00031aac(DAT_0002f934 + -4);
  puVar1 = DAT_0002f934;
  *(undefined4 *)(DAT_0002f934 + -6) = 0;
  puVar1[-10] = 0x640;
  uVar3 = 0;
  do {
    uVar2 = uVar3 + 0x10;
    FUN_00030eea(uVar2,1,1,0,0,0);
    _DAT_5000050c = 1 << (uVar2 & 0xff);
    FUN_00030eea(uVar2,0,1,0,0,0);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  return;
}



/* 0002f938  FUN_0002f938 */

void FUN_0002f938(byte param_1,byte param_2,undefined4 param_3,undefined4 param_4)

{
  byte local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)param_4 >> 8),param_1 | param_2);
  FUN_0002b748(0x10,&local_8,1);
  return;
}



/* 0002f94c  FUN_0002f94c */

undefined4 FUN_0002f94c(void)

{
  uint in_r3;
  uint local_8;
  
  local_8 = in_r3 & 0xffffff00;
  FUN_0002b730(0x18,&local_8,1);
  if ((char)local_8 == 'q') {
    return 1;
  }
  return 0;
}



/* 0002f9f8  FUN_0002f9f8 */

void FUN_0002f9f8(void)

{
  uint in_r3;
  uint local_10;
  
  local_10 = in_r3 & 0xffffff00;
  FUN_0002b730(9,&local_10,1);
  local_10 = local_10 & 0xffffff00;
  FUN_0002b748(9,&local_10,1);
  return;
}



/* 0002fa1a  FUN_0002fa1a */

void FUN_0002fa1a(undefined1 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)param_4 >> 8),param_1);
  FUN_0002b748(0x17,&local_8,1);
  return;
}



/* 0002fa2c  FUN_0002fa2c */

void FUN_0002fa2c(undefined1 *param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  int local_18;
  uint local_14;
  undefined4 local_10;
  
  local_18._1_3_ = (uint3)((uint)param_2 >> 8);
  local_18._0_1_ = 1;
  local_14 = param_3 & 0xffffff00;
  local_10 = param_4;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,*param_1) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18._0_1_ = 2;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,param_1[1]) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18._0_1_ = 3;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,param_1[2]) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18._0_1_ = 5;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,param_1[3]) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18._0_1_ = 6;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,param_1[4]) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18._0_1_ = 7;
  FUN_0002b748(0x14,&local_18,1);
  local_14 = CONCAT31(local_14._1_3_,param_1[5]) & 0xffffff07;
  FUN_0002b748(0x13,&local_14,1);
  local_18 = (uint)local_18._1_3_ << 8;
  FUN_0002b748(0x14,&local_18,1);
  local_10._0_1_ = param_1[6] | param_1[7];
  FUN_0002b748(0x13,&local_10,1);
  local_10 = CONCAT31(local_10._1_3_,8);
  FUN_0002b748(0x14,&local_10,1);
  return;
}



/* 0002fb5c  FUN_0002fb5c */

void FUN_0002fb5c(undefined2 *param_1)

{
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 0;
  local_c = 0;
  FUN_0002b730(2,&local_10,6);
  *param_1 = (undefined2)local_10;
  param_1[1] = local_10._2_2_;
  param_1[2] = (undefined2)local_c;
  return;
}



/* 0002fb84  FUN_0002fb84 */

void FUN_0002fb84(int param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  
  piVar1 = DAT_0002fbb4;
  uVar3 = 0;
  do {
    if (param_2 <= uVar3) {
      return;
    }
    do {
      iVar2 = FUN_000297a8(*(undefined1 *)(param_1 + uVar3));
      if (iVar2 == 0) break;
      FUN_0002fc28();
    } while (*piVar1 != 0);
    uVar3 = uVar3 + 1 & 0xffff;
  } while( true );
}



/* 0002fbb8  install_uart_receiver */

void install_uart_receiver(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_30 [24];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_c;
  
  block_copy(auStack_30,DAT_0002fbf4,0x18);
  local_18 = DAT_0002fbf8;
  local_14 = 0x100;
  uStack_10 = DAT_0002fbfc;
  local_c = 0x100;
  iVar1 = uart_fifo_init(auStack_30,&local_18,DAT_0002fc00,7);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  *DAT_0002fc04 = param_1;
  return;
}



/* 0002fc28  FUN_0002fc28 */

void FUN_0002fc28(void)

{
  *(undefined4 *)(DAT_0003279c + (uint)*DAT_0002fc30 * 4 + 0x600) = DAT_00032798;
  return;
}



/* 0002fc34  FUN_0002fc34 */

void FUN_0002fc34(void)

{
  int iVar1;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = *(undefined4 *)(DAT_0002fc60 + 8);
  uStack_c = *(undefined4 *)(DAT_0002fc60 + 0xc);
  iVar1 = FUN_000327b8(&local_10,0);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  iVar1 = FUN_00032744(DAT_0002fc64);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_000327a0();
  return;
}



/* 0002fc6e  FUN_0002fc6e */

void FUN_0002fc6e(undefined4 *param_1)

{
  int iVar1;
  code *pcVar2;
  
  iVar1 = event_index(param_1,*(undefined1 *)((int)param_1 + 6));
  if (iVar1 < 0) {
    return;
  }
  *(undefined1 *)(param_1[3] + iVar1 * 0x18 + 4) = 1;
  pcVar2 = *(code **)(param_1[3] + iVar1 * 0x18 + 0x14);
  if (pcVar2 != (code *)0x0) {
    (*pcVar2)();
  }
  *param_1 = 0;
  *(undefined1 *)((int)param_1 + 6) = 0xff;
  *(undefined1 *)(param_1 + 1) = 0xff;
  timer_stop(param_1[6]);
  return;
}



/* 0002fcb0  event_index */

uint event_index(int param_1,uint param_2)

{
  uint uVar1;
  
  if (param_2 != 0xff) {
    for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 5); uVar1 = uVar1 + 1 & 0xff) {
      if (*(byte *)(*(int *)(param_1 + 0xc) + uVar1 * 0x18 + 6) == param_2) {
        return uVar1;
      }
    }
  }
  return 0xffffffff;
}



/* 0002fce0  FUN_0002fce0 */

undefined4 FUN_0002fce0(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    if (*(byte *)(param_1 + 5) <= uVar1) {
      return 0;
    }
    if (*(byte *)(*(int *)(param_1 + 0xc) + uVar1 * 0x18 + 6) == param_2) break;
    uVar1 = uVar1 + 1 & 0xff;
  }
  return 1;
}



/* 0002fd0c  init_event_table */

undefined4 init_event_table(int param_1,undefined4 param_2,int param_3,undefined1 param_4)

{
  uint uVar1;
  int iVar2;
  
  clear_bytes(param_1,0x1c);
  *(int *)(param_1 + 0xc) = param_3;
  *(undefined1 *)(param_1 + 5) = param_4;
  *(undefined1 *)(param_1 + 9) = 0;
  *(undefined4 *)(param_1 + 0x18) = param_2;
  *(undefined1 *)(param_1 + 6) = 0xff;
  *(undefined1 *)(param_1 + 4) = 0xff;
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 5); uVar1 = uVar1 + 1 & 0xff) {
    *(undefined1 *)(param_3 + uVar1 * 0x18 + 4) = 0;
  }
  iVar2 = timer_create(param_1 + 0x18,(sigevent *)0x0,DAT_0002fd64);
  if (iVar2 != 0) {
    FUN_00029390();
  }
  *(undefined1 *)(param_1 + 9) = 1;
  return 0;
}



/* 0002fd68  request_event */

undefined4 request_event(undefined4 *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  code *pcVar4;
  uint uVar5;
  
  iVar1 = event_index();
  if (iVar1 == -1) {
    return 7;
  }
  if (*(byte *)((int)param_1 + 6) == param_2) {
    return 0;
  }
  iVar1 = FUN_0002fce0();
  if (iVar1 == 0) {
    uVar3 = 5;
  }
  else {
    iVar1 = event_index(param_1,param_2);
    if (iVar1 == -1) {
      uVar3 = 7;
    }
    else {
      iVar2 = iVar1 * 0x18 + 4;
      if (*(char *)(param_1[3] + iVar2) != '\0') {
        *(undefined1 *)(param_1[3] + iVar2) = 0;
      }
      iVar2 = event_index(param_1,*(undefined1 *)((int)param_1 + 6));
      uVar5 = (uint)*(byte *)((int)param_1 + 6);
      if ((uVar5 == 0xff) || (*(byte *)(param_1[3] + iVar1 * 0x18 + 5) <= *(byte *)(param_1 + 1))) {
        if (uVar5 != param_2) {
          if ((uVar5 != 0xff) && (iVar2 != -1)) {
            pcVar4 = *(code **)(param_1[3] + iVar2 * 0x18 + 0x14);
            if (pcVar4 != (code *)0x0) {
              (*pcVar4)();
            }
            *param_1 = 0;
            timer_stop(param_1[6]);
          }
          *(char *)((int)param_1 + 6) = (char)param_2;
          *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_1[3] + iVar1 * 0x18 + 5);
          *param_1 = *(undefined4 *)(param_1[3] + iVar1 * 0x18 + 8);
        }
        advance_event(param_1);
        uVar3 = 0;
      }
      else {
        uVar3 = 8;
      }
    }
  }
  return uVar3;
}



/* 0002fd90  FUN_0002fd90 */

undefined4 FUN_0002fd90(int param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = event_index();
  if (iVar1 == -1) {
    return 5;
  }
  *(undefined1 *)(param_1 + 8) = param_2;
  *(undefined1 *)(param_1 + 7) = 1;
  return 0;
}



/* 0002fdac  FUN_0002fdac */

int FUN_0002fdac(int *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  
  iVar3 = event_index(param_1,*(undefined1 *)((int)param_1 + 6));
  iVar3 = param_1[3] + iVar3 * 0x18;
  if (*(char *)(iVar3 + 4) == '\0') {
    if (*param_1 != 0) {
      cVar1 = *(char *)(iVar3 + 6);
      iVar3 = FUN_0002fce0();
      if (iVar3 == 0) {
        iVar3 = 5;
      }
      else {
        iVar3 = event_index(param_1,cVar1);
        if (iVar3 == -1) {
          iVar3 = 7;
        }
        else {
          iVar4 = iVar3 * 0x18 + 4;
          if (*(char *)(param_1[3] + iVar4) != '\0') {
            *(undefined1 *)(param_1[3] + iVar4) = 0;
          }
          iVar4 = event_index(param_1,*(undefined1 *)((int)param_1 + 6));
          cVar2 = *(char *)((int)param_1 + 6);
          if ((cVar2 == -1) || (*(byte *)(param_1[3] + iVar3 * 0x18 + 5) <= *(byte *)(param_1 + 1)))
          {
            if (cVar2 != cVar1) {
              if ((cVar2 != -1) && (iVar4 != -1)) {
                pcVar5 = *(code **)(param_1[3] + iVar4 * 0x18 + 0x14);
                if (pcVar5 != (code *)0x0) {
                  (*pcVar5)();
                }
                *param_1 = 0;
                timer_stop(param_1[6]);
              }
              *(char *)((int)param_1 + 6) = cVar1;
              *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_1[3] + iVar3 * 0x18 + 5);
              *param_1 = *(int *)(param_1[3] + iVar3 * 0x18 + 8);
            }
            advance_event(param_1);
            iVar3 = 0;
          }
          else {
            iVar3 = 8;
          }
        }
      }
      return iVar3;
    }
  }
  else {
    *(undefined1 *)(iVar3 + 4) = 0;
  }
  return iVar3;
}



/* 0002fdde  advance_event */

void advance_event(int *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar2 = event_index(param_1,*(undefined1 *)((int)param_1 + 6));
  iVar2 = param_1[3] + iVar2 * 0x18;
  if (*(char *)(iVar2 + 4) == '\0') {
    if (*param_1 == 0) {
                    /* WARNING: Could not recover jumptable at 0x0002fe74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(iVar2 + 0x10))();
      return;
    }
    cVar1 = *(char *)((int)param_1 + 6);
    (**(code **)(iVar2 + 0x10))();
    if (cVar1 == *(char *)((int)param_1 + 6)) {
      if (*param_1 != -1) {
        *param_1 = *param_1 + -1;
      }
      if (*param_1 == 0) {
        if (*(code **)(iVar2 + 0x14) != (code *)0x0) {
          (**(code **)(iVar2 + 0x14))();
        }
        *(undefined1 *)((int)param_1 + 6) = 0xff;
        *(undefined1 *)(param_1 + 1) = 0xff;
        if (*(char *)((int)param_1 + 7) != '\0') {
          request_event(param_1,(char)param_1[2]);
          return;
        }
      }
      else {
        uVar3 = *(uint *)(iVar2 + 0xc);
        if (uVar3 < 6) {
          uVar3 = 5;
        }
        uVar4 = FUN_000263e4(uVar3 * 0x8000 + 1000,
                             (uVar3 >> 0x11) + (uint)(0xfffffc17 < uVar3 * 0x8000),2000,0);
        iVar2 = timer_start(param_1[6],uVar4,param_1);
        if (iVar2 != 0) {
          FUN_00029390();
          return;
        }
      }
    }
  }
  else {
    *(undefined1 *)(iVar2 + 4) = 0;
  }
  return;
}



/* 0002fe78  FUN_0002fe78 */

void FUN_0002fe78(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_0002fea4;
  _local_10 = CONCAT13(7,(int3)DAT_0002fea0);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  return;
}



/* 0002fea8  FUN_0002fea8 */

void FUN_0002fea8(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_0002fee0;
  _local_10 = CONCAT13(7,(int3)DAT_0002fedc);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  clear_bytes(DAT_0002fee4,0x108);
  return;
}



/* 0002fee8  FUN_0002fee8 */

void FUN_0002fee8(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_0002ff14;
  _local_10 = CONCAT13(7,(int3)DAT_0002ff10);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  return;
}



/* 0002ff18  FUN_0002ff18 */

void FUN_0002ff18(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_0002ff44;
  _local_10 = CONCAT13(7,(int3)DAT_0002ff40);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  return;
}



/* 0002ff48  FUN_0002ff48 */

void FUN_0002ff48(void)

{
  char *pcVar1;
  char cVar2;
  uint uVar3;
  char local_108 [6];
  undefined1 local_102;
  undefined1 local_101;
  undefined1 auStack_100 [248];
  
  clear_bytes(local_108,0x100);
  pcVar1 = DAT_0002ffc4;
  builtin_strncpy(local_108,"MG\x04",4);
  local_108[4] = (char)((ushort)*(undefined2 *)(DAT_0002ffc4 + 2) >> 8);
  local_108[5] = (char)*(undefined2 *)(DAT_0002ffc4 + 2);
  local_102 = (undefined1)((ushort)*(undefined2 *)DAT_0002ffc4 >> 8);
  local_101 = (undefined1)*(undefined2 *)DAT_0002ffc4;
  block_copy(auStack_100,DAT_0002ffc4 + 8);
  uVar3 = (uint)(byte)(*pcVar1 + 8);
  local_108[3] = *pcVar1 + '\v';
  cVar2 = FUN_0002ad54(local_108,uVar3);
  local_108[uVar3] = cVar2;
  local_108[uVar3 + 1] = '\r';
  local_108[uVar3 + 2] = '\n';
  FUN_0002fb84(local_108,uVar3 + 3);
  return;
}



/* 0002ffc8  FUN_0002ffc8 */

undefined8 FUN_0002ffc8(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 local_18;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined4 uStack_c;
  
  uStack_c = DAT_0003003c;
  local_18 = CONCAT13(0xe,(int3)DAT_00030030);
  local_14 = *DAT_00030040;
  local_13 = (undefined1)((ushort)*(undefined2 *)(DAT_00030040 + 2) >> 8);
  local_12 = (undefined1)*(undefined2 *)(DAT_00030040 + 2);
  uVar2 = *(undefined4 *)(DAT_00030040 + 4);
  local_11 = (undefined1)((uint)uVar2 >> 0x18);
  local_d = (undefined1)((uint)DAT_00030038 >> 0x18);
  _local_10 = CONCAT12((char)uVar2,CONCAT11((char)((uint)uVar2 >> 8),(char)((uint)uVar2 >> 0x10)));
  uVar1 = FUN_0002ad54(&local_18,0xb);
  _local_10 = CONCAT13(uVar1,_local_10);
  FUN_0002fb84(&local_18,0xe);
  clear_bytes(DAT_00030044,0x108);
  clear_bytes(DAT_00030048,0x90c);
  return CONCAT17(local_11,CONCAT16(local_12,CONCAT15(local_13,CONCAT14(local_14,local_18))));
}



/* 0003004c  FUN_0003004c */

void FUN_0003004c(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_00030078;
  _local_10 = CONCAT13(7,(int3)DAT_00030074);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  return;
}



/* 0003007c  FUN_0003007c */

void FUN_0003007c(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined2 local_c;
  undefined2 local_a;
  undefined4 uStack_8;
  
  uStack_8 = DAT_000300b8;
  _local_10 = CONCAT13(9,(int3)DAT_000300b0);
  _local_c = CONCAT22((short)((uint)DAT_000300b4 >> 0x10),*DAT_000300bc);
  uVar1 = FUN_0002ad54(&local_10,6);
  _local_c = CONCAT12(uVar1,local_c);
  FUN_0002fb84(&local_10,9);
  return;
}



/* 000300c0  FUN_000300c0 */

void FUN_000300c0(void)

{
  undefined4 local_100;
  undefined1 auStack_fc [240];
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  
  clear_bytes(auStack_fc,0xf3);
  local_100 = *DAT_00030104;
  block_copy(auStack_fc,DAT_00030108,0xf0);
  local_c = FUN_0002ad54(&local_100,0xf4);
  local_b = 0xd;
  local_a = 10;
  FUN_0002fb84(&local_100,0xf7);
  return;
}



/* 0003010c  FUN_0003010c */

void FUN_0003010c(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 local_100;
  undefined4 local_fc [60];
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  
  if (param_1 == 0) {
    local_fc[0] = DAT_0003017c;
    local_100 = CONCAT13(7,(int3)DAT_00030178);
    uVar1 = FUN_0002ad54(&local_100,4);
    local_fc[0] = CONCAT31(local_fc[0]._1_3_,uVar1);
    uVar2 = 7;
  }
  else {
    clear_bytes(local_fc,0xf3);
    local_100 = *(undefined4 *)(DAT_00030170 + 4);
    block_copy(local_fc,DAT_00030174,0xf0);
    local_c = FUN_0002ad54(&local_100,0xf4);
    local_b = 0xd;
    local_a = 10;
    uVar2 = 0xf7;
  }
  FUN_0002fb84(&local_100,uVar2);
  return;
}



/* 00030180  FUN_00030180 */

void FUN_00030180(void)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_000301ac;
  _local_10 = CONCAT13(7,(int3)DAT_000301a8);
  uVar1 = FUN_0002ad54(&local_10,4);
  local_c = CONCAT31(local_c._1_3_,uVar1);
  FUN_0002fb84(&local_10,7);
  return;
}



/* 000301b0  thunk_FUN_0002c89c */

void thunk_FUN_0002c89c(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  FUN_0002cb5c();
  FUN_0002cc18();
  iVar1 = DAT_0002c8dc;
  *(undefined1 *)(DAT_0002c8dc + 1) = 1;
  uVar2 = 0;
  *(undefined1 *)(iVar1 + 0xc) = 0;
  *(undefined1 *)(iVar1 + 0x30) = 0;
  do {
    iVar3 = uVar2 * 7 + iVar1;
    *(undefined4 *)(iVar3 + 0x13) = *(undefined4 *)(iVar1 + 0xc);
    *(undefined2 *)(iVar3 + 0x17) = *(undefined2 *)(iVar1 + 0x10);
    uVar2 = uVar2 + 1 & 0xff;
    *(undefined1 *)(iVar3 + 0x19) = *(undefined1 *)(iVar1 + 0x12);
  } while (uVar2 < 4);
  uVar4 = *(undefined4 *)(DAT_0002c8e0 + 0x10);
  *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(DAT_0002c8e0 + 0xc);
  *(undefined4 *)(iVar1 + 0x3c) = uVar4;
  return;
}



/* 000301b4  FUN_000301b4 */

void FUN_000301b4(void)

{
  int iVar1;
  
  iVar1 = timer_start(*DAT_000301d4,0x2000,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 0003020c  FUN_0003020c */

void FUN_0003020c(undefined1 param_1)

{
  int iVar1;
  
  clear_bytes(DAT_00030238,0xff);
  *(undefined1 *)(DAT_00030238 + 7) = param_1;
  iVar1 = timer_start(*DAT_0003023c,0x10,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 00030240  FUN_00030240 */

void FUN_00030240(void)

{
  int iVar1;
  
  clear_bytes(DAT_00030270,0xfe);
  clear_bytes(DAT_00030270 + 0xfe,0xff);
  iVar1 = timer_create(DAT_00030278,(sigevent *)0x0,DAT_00030274);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  *(undefined4 *)(DAT_0002f19c + 4) = DAT_0003027c;
  return;
}



/* 00030280  FUN_00030280 */

void FUN_00030280(undefined4 param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_r3;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  pcVar1 = DAT_0003035c;
  if ((6 < param_2) && (*DAT_0003035c == '\0')) {
    block_copy(DAT_0003035c,param_1,0xfe);
    if (*pcVar1 != 'Q') {
      clear_bytes(DAT_00030204,0xff);
      *(undefined1 *)(DAT_00030204 + 7) = 6;
      iVar2 = timer_start(*DAT_00030208,0x666,0,extraout_r3,unaff_r4,unaff_lr);
      if (iVar2 == 0) {
        return;
      }
      FUN_00029390();
      return;
    }
    uVar3 = (uint)(byte)pcVar1[1];
    if (uVar3 - 0x20 < 0xc) {
                    /* WARNING: Could not recover jumptable at 0x000302a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_000302a6::switchdataD_000302aa + (uint)*(byte *)(uVar3 + 0x3028a) * 2))();
      return;
    }
  }
  return;
}



/* 00030360  FUN_00030360 */

void FUN_00030360(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0003037c;
  *DAT_0003037c = 0;
  puVar1[1] = 0;
  *(undefined2 *)(puVar1 + 2) = 0;
  *puVar1 = *(undefined4 *)(param_1 + 5);
  puVar1[1] = *(undefined4 *)(param_1 + 9);
  *(undefined2 *)(puVar1 + 2) = *(undefined2 *)(param_1 + 0xd);
  return;
}



/* 000303dc  FUN_000303dc */

void FUN_000303dc(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_000303ec;
  *param_1 = *DAT_000303ec;
  param_1[1] = puVar1[1];
  *(undefined2 *)(param_1 + 2) = *(undefined2 *)(puVar1 + 2);
  return;
}



/* 00030430  FUN_00030430 */

undefined4 FUN_00030430(void)

{
  if (((*(char *)(DAT_00030454 + 4) == '\x01') && (*(byte *)(DAT_00030454 + 5) >> 4 == 3)) &&
     ((*(byte *)(DAT_00030454 + 5) & 0xf) == 3)) {
    return 1;
  }
  return 0;
}



/* 00030458  FUN_00030458 */

undefined1 FUN_00030458(void)

{
  return *DAT_00030460;
}



/* 00030478  send_pending_request */

void send_pending_request(void)

{
  byte *pbVar1;
  uint uVar2;
  undefined4 uVar3;
  
  pbVar1 = DAT_000304f8;
  uVar2 = (uint)*DAT_000304f8;
  if (uVar2 == 6) {
    FUN_0003004c();
  }
  else if (uVar2 < 7) {
    if (uVar2 < 6) {
                    /* WARNING: Could not recover jumptable at 0x00030488. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_00030488::switchdataD_0003048c +
                (uint)(&switchD_00030488::switchdataD_0003048c)[uVar2] * 2))();
      return;
    }
  }
  else if (uVar2 == 0xac) {
    FUN_00030180();
  }
  else {
    if (uVar2 < 0xad) {
      if (uVar2 == 7) {
        FUN_0003007c();
        goto switchD_00030488_default;
      }
      if (uVar2 != 0xab) goto switchD_00030488_default;
      uVar3 = 1;
    }
    else {
      if (uVar2 != 0xad) {
        if (uVar2 == 0xae) {
          FUN_000300c0();
        }
        goto switchD_00030488_default;
      }
      uVar3 = 0;
    }
    FUN_0003010c(uVar3);
  }
switchD_00030488_default:
  *pbVar1 = 0xff;
  return;
}



/* 000304fc  dispatch_uart_frame */

undefined1 dispatch_uart_frame(int param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  bVar1 = *(byte *)(param_1 + 2);
  if (bVar1 == 6) {
    uVar2 = *(undefined1 *)(param_1 + 4);
  }
  else {
    if (6 < bVar1) {
      if (bVar1 == 0xac) {
        uVar3 = 0xf0;
        iVar4 = param_1 + 4;
LAB_000305ae:
        FUN_0002e2a0(0,iVar4,uVar3);
      }
      else {
        if (bVar1 < 0xad) {
          if (bVar1 == 7) {
            FUN_0003020c(*(undefined1 *)(param_1 + 4));
            request_status(4);
            uVar3 = 10;
          }
          else {
            if (bVar1 == 0xaa) {
              handle_target_frame(param_1);
              goto LAB_000305b4;
            }
            if (bVar1 != 0xab) {
              return 0xff;
            }
            FUN_0002e2a0(0,0);
            uVar3 = 0xb;
          }
        }
        else {
          if (bVar1 != 0xad) {
            if (bVar1 != 0xae) {
              return 0xff;
            }
            uVar3 = 0;
            iVar4 = 0;
            goto LAB_000305ae;
          }
          FUN_0002e2a0(0,0);
          uVar3 = 0xc;
        }
        FUN_0002d9c4(uVar3);
      }
      goto LAB_000305b4;
    }
    switch(bVar1) {
    case 0:
      FUN_00030360(param_1);
    case 2:
    case 3:
    case 4:
    case 5:
      uVar2 = 0;
      break;
    case 1:
      FUN_0002cd7c();
      FUN_0002c860();
      FUN_0002d7d4();
      FUN_0002d9c4(9);
      request_status(3);
      FUN_0003020c(0);
      FUN_0002e1fc();
      goto LAB_000305b4;
    default:
      return 0xff;
    }
  }
  FUN_0003020c(uVar2);
LAB_000305b4:
  return *(undefined1 *)(param_1 + 2);
}



/* 000305b8  FUN_000305b8 */

void FUN_000305b8(undefined2 *param_1)

{
  *param_1 = *DAT_000305c0;
  return;
}



/* 000305c4  FUN_000305c4 */

void FUN_000305c4(undefined4 param_1)

{
  FUN_000271a8(param_1,"%d-%d",*DAT_000305d0,5);
  return;
}



/* 000305dc  FUN_000305dc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000305dc(void)

{
  short sVar1;
  short *psVar2;
  uint uVar3;
  
  psVar2 = DAT_000305f8;
  uVar3 = _DAT_10000060 & 0xffff;
  sVar1 = (short)_DAT_10000060;
  *DAT_000305f8 = sVar1;
  if (uVar3 < 0x3e9) {
    *psVar2 = sVar1 + 0x3039;
  }
  return;
}



/* 000305fc  FUN_000305fc */

void FUN_000305fc(undefined1 *param_1,undefined1 *param_2)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  
  *param_1 = 0x6b;
  puVar2 = DAT_0003062c;
  param_1[1] = 0;
  uVar1 = *puVar2;
  param_1[2] = (char)uVar1;
  param_1[3] = (char)((ushort)uVar1 >> 8);
  param_1[4] = 5;
  uVar1 = puVar2[1];
  param_1[5] = (char)uVar1;
  param_1[6] = (char)((ushort)uVar1 >> 8);
  param_1[7] = 1;
  param_1[8] = 0;
  param_1[9] = 0x74;
  *param_2 = 10;
  return;
}



/* 00030630  FUN_00030630 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00030630(void)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)_DAT_10001084;
  if ((_DAT_10001084 & 0xffff) != 0x118) {
    uVar1 = 0x140;
  }
  *(undefined2 *)(DAT_0003064c + 2) = uVar1;
  return;
}



/* 00030650  FUN_00030650 */

undefined2 FUN_00030650(void)

{
  return *(undefined2 *)(DAT_00030658 + 2);
}



/* 0003065c  FUN_0003065c */

void FUN_0003065c(int param_1,char *param_2)

{
  byte bVar1;
  char cVar2;
  undefined4 uVar3;
  
  if (*(char *)(param_1 + 0x2c) != '\x01') {
    return;
  }
  if (*(char *)(param_1 + 0x2c) != *param_2) {
    return;
  }
  cVar2 = *(char *)(param_1 + 0x2d);
  if (cVar2 == '\x03') {
    FUN_00028ff0(param_2);
    param_2[2] = '\x03';
    return;
  }
  if (cVar2 == '\x05') {
    if (param_2[100] == -0x80) {
      uVar3 = *(undefined4 *)(DAT_00028d34 + 0x40);
      *(undefined4 *)(param_2 + 0x60) = *(undefined4 *)(DAT_00028d34 + 0x3c);
      *(undefined4 *)(param_2 + 100) = uVar3;
      return;
    }
    return;
  }
  if (cVar2 == '\a') {
    param_2[2] = '\0';
    return;
  }
  if (cVar2 != -0x80) {
    return;
  }
  bVar1 = *(byte *)(param_1 + 3);
  if (bVar1 == 0x21) {
    FUN_00028bda(param_1 + 4,param_2 + 0x48);
    cVar2 = param_2[0x4a];
  }
  else if (bVar1 < 0x22) {
    if (bVar1 == 0x12) {
      FUN_00028b44(param_1 + 4,param_2 + 0x38);
      goto LAB_00028d0e;
    }
    if (bVar1 != 0x20) goto LAB_00028d0e;
    FUN_00028bc0(param_1 + 4,param_2 + 0x40);
    cVar2 = param_2[0x41];
  }
  else {
    if (bVar1 != 0x22) {
      if (bVar1 == 0x46) {
        FUN_00028998(param_1 + 4,param_2 + 0x60);
      }
      goto LAB_00028d0e;
    }
    FUN_00028bf4(param_1 + 4,param_2 + 0x50);
    cVar2 = param_2[0x52];
  }
  param_2[0xf] = cVar2;
LAB_00028d0e:
                    /* WARNING: Could not recover jumptable at 0x00028d18. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_2 + 8))(param_2,bVar1);
  return;
}



/* 0003066a  FUN_0003066a */

void FUN_0003066a(int param_1,char *param_2)

{
  byte bVar1;
  char cVar2;
  
  if (*(char *)(param_1 + 0x2c) != '\x03') {
    return;
  }
  if (*(char *)(param_1 + 0x2c) == *param_2) {
    cVar2 = *(char *)(param_1 + 0x2d);
    if (cVar2 == '\x03') {
      param_2[2] = '\x03';
      FUN_0002901a(param_2);
      return;
    }
    if (cVar2 == '\x05') {
      **(undefined1 **)(param_2 + 4) = 0;
      *(undefined1 *)(*(int *)(param_2 + 4) + 3) = 0;
    }
    else {
      if (cVar2 == '\a') {
        software_interrupt(0xc3);
        if (*param_2 != '\0') {
          FUN_00029390();
        }
        param_2[2] = '\0';
        return;
      }
      if (cVar2 == -0x80) {
        param_2[2] = '\x03';
        bVar1 = *(byte *)(param_1 + 4);
        *(byte *)(param_1 + 4) = *(byte *)(param_1 + 3);
        *(byte *)(param_1 + 3) = bVar1;
        if (bVar1 == 0x22) {
          FUN_00028bf4(param_1 + 4,param_2 + 0x50);
        }
        else if (bVar1 < 0x23) {
          if (bVar1 == 1) {
            if (*(byte *)(param_1 + 4) - 2 < 4) {
              FUN_00028b64(param_1 + 4,param_2 + 0xc);
            }
          }
          else if (bVar1 == 0x12) {
            FUN_00028b44(param_1 + 4,param_2 + 0x38);
          }
          else if (bVar1 == 0x20) {
            FUN_00028bc0(param_1 + 4,param_2 + 0x40);
          }
        }
        else if (bVar1 == 0x46) {
          FUN_00028c30(param_1 + 4,param_2 + 0x58);
        }
                    /* WARNING: Could not recover jumptable at 0x00028ee6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(param_2 + 8))(param_2,bVar1);
        return;
      }
    }
  }
  return;
}



/* 00030678  FUN_00030678 */

void FUN_00030678(int param_1)

{
  if (*(char *)(param_1 + 0x2c) == '\x02') {
    FUN_00028ee8();
    if (*(char *)(DAT_00030698 + 2) == '\0') {
      FUN_000301b4();
      return;
    }
  }
  return;
}



/* 0003069c  FUN_0003069c */

void FUN_0003069c(int param_1)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  
  pcVar2 = DAT_000306ac;
  if (*(char *)(param_1 + 0x2c) != '\0') {
    return;
  }
  if (*(char *)(param_1 + 0x2c) == *DAT_000306ac) {
    cVar1 = *(char *)(param_1 + 0x2d);
    if (cVar1 == '\x03') {
      FUN_00028fa8(DAT_000306ac);
      pcVar2[5] = '\x03';
    }
    else if (cVar1 == '\x05') {
      if (DAT_000306ac[0x32] == -0x80) {
        uVar3 = *(undefined4 *)(DAT_000292dc + 0x34);
        *(undefined4 *)(DAT_000306ac + 0x2e) = *(undefined4 *)(DAT_000292dc + 0x30);
        *(undefined4 *)(pcVar2 + 0x32) = uVar3;
        return;
      }
    }
    else {
      if (cVar1 == '\a') {
        DAT_000306ac[5] = '\0';
        return;
      }
      if ((cVar1 == -0x80) && (*(char *)(param_1 + 1) == 'O')) {
        if (*(char *)(param_1 + 3) == '\x02') {
          FUN_0002914a(param_1 + 4,DAT_000306ac + 0x17);
        }
        else {
          if (*(char *)(param_1 + 3) != 'F') {
            return;
          }
          FUN_00028998(param_1 + 4,DAT_000306ac + 0x2e);
        }
                    /* WARNING: Could not recover jumptable at 0x000292a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(pcVar2 + 0xc))(pcVar2,*(undefined1 *)(param_1 + 3));
        return;
      }
    }
  }
  return;
}



/* 000306b0  FUN_000306b0 */

longlong FUN_000306b0(byte *param_1,int param_2,ushort *param_3,uint param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint local_18;
  
  puVar5 = &local_18;
  local_18 = (uint)*param_1;
  if ((local_18 == 1) && (param_1[1] == 0)) {
    iVar4 = 7;
    puVar5 = (uint *)0x1;
LAB_000306d2:
    return CONCAT44(puVar5,iVar4);
  }
  uVar3 = (uint)*param_3;
  if ((uVar3 + 2 <= param_4) &&
     ((local_18 != 1 || (local_18 = param_1[1] + uVar3 + 2, local_18 <= param_4)))) {
    uVar3 = (param_4 - uVar3) - 2;
    local_18 = uVar3 & 0xffff;
    iVar4 = param_2 + 2 + (uint)*param_3;
    software_interrupt(0x7d);
    if (iVar4 != 0) goto LAB_000306d2;
    if ((*param_1 == 2) || (local_18 <= param_1[1])) {
      uVar2 = 9;
    }
    else {
      uVar2 = 8;
      if ((*param_1 == 1) && ((uint)param_1[1] <= (uVar3 & 0xffff))) {
        local_18 = (uint)param_1[1];
      }
      else {
        local_18 = uVar3 & 0xffff;
      }
    }
    if (local_18 < 0xff) {
      *(char *)(param_2 + (uint)*param_3) = (char)local_18 + '\x01';
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = uVar2;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *param_3 = uVar1 + 1 + (ushort)local_18;
      return (ulonglong)(ushort)local_18 << 0x20;
    }
  }
  return CONCAT44(local_18,0xc);
}



/* 00030756  FUN_00030756 */

char FUN_00030756(int param_1)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  bVar1 = *(byte *)(param_1 + 0x32);
  pcVar3 = *(char **)(param_1 + 8);
  if (bVar1 == 0x80) {
    return *(char *)(param_1 + 0x33);
  }
  if ((bVar1 & 0x7f) != 0) {
    *(byte *)(param_1 + 0x32) = bVar1 & 0x80 | bVar1 - 1 & 0x7f;
    return *(char *)(param_1 + 0x33);
  }
  if (((*(byte *)(param_1 + 0x10) & 3) != 0) && ((pcVar3[1] & 1U) == 0)) {
    cVar2 = *(char *)(param_1 + 4) + -1;
    *(char *)(param_1 + 4) = cVar2;
    if (cVar2 < '\x01') {
      *(byte *)(param_1 + 0x10) = *(byte *)(param_1 + 0x10) & 0xfc;
    }
    return '\x01';
  }
  if (*(byte *)(param_1 + 0x51) >> 6 != 0) {
    return 'W';
  }
  if (*(byte *)(param_1 + 2) < 5) {
    cVar2 = '0';
    if ((pcVar3[1] & 0x3fU) == 0) {
      cVar2 = *pcVar3;
      *pcVar3 = cVar2 + '\x01';
      if (0x52 < (byte)(cVar2 + 1U)) {
        *pcVar3 = 'P';
      }
    }
  }
  else {
    if ((pcVar3[1] & 1U) != 0) {
      cVar2 = '1';
      if (4 < *(byte *)(param_1 + 1)) goto LAB_000307de;
      pcVar3[1] = pcVar3[1] + 1;
    }
    cVar2 = '0';
  }
LAB_000307de:
  *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_1 + 2);
  return cVar2;
}



/* 000307e8  FUN_000307e8 */

byte FUN_000307e8(int param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 4);
  if ('\0' < *(char *)(iVar4 + 3)) {
    *(char *)(iVar4 + 3) = *(char *)(iVar4 + 3) + -1;
    return *(byte *)(iVar4 + 2);
  }
  bVar2 = *(byte *)(param_1 + 100);
  bVar1 = *(byte *)(iVar4 + 1);
  if (bVar2 == 0x80) {
    return *(byte *)(param_1 + 0x65);
  }
  if ((bVar2 & 0x7f) != 0) {
    *(byte *)(param_1 + 100) = bVar2 & 0x80 | bVar2 - 1 & 0x7f;
    return *(byte *)(param_1 + 0x65);
  }
  if (bVar1 == 0x51) {
    uVar3 = 0x52;
  }
  else if (bVar1 < 0x52) {
    if (bVar1 == 1) {
      *DAT_00030870 = 0;
LAB_0003085e:
      *(undefined1 *)(iVar4 + 1) = 0xff;
      return bVar1;
    }
    if (bVar1 == 2) {
      uVar3 = 0x50;
    }
    else {
      if (bVar1 != 0x50) goto LAB_00030840;
      uVar3 = 0x51;
    }
  }
  else {
    if ((bVar1 == 0x52) || (bVar1 != 0xff)) {
LAB_00030840:
      *(undefined1 *)(iVar4 + 1) = 1;
      return bVar1;
    }
    bVar2 = *DAT_00030870;
    *DAT_00030870 = bVar2 + 1;
    if ((byte)(bVar2 + 1) < *(byte *)(param_1 + 1)) goto LAB_0003085e;
    uVar3 = 2;
  }
  *(undefined1 *)(iVar4 + 1) = uVar3;
  return bVar1;
}



/* 00030874  FUN_00030874 */

undefined4 FUN_00030874(void)

{
  int iVar1;
  
  iVar1 = FUN_0002638e();
  if (iVar1 == 0) {
    return 0x11;
  }
  return 0;
}



/* 00030884  FUN_00030884 */

undefined4 FUN_00030884(int *param_1,int param_2,uint param_3,uint param_4)

{
  if (param_2 == 0) {
    return 0xe;
  }
  if (param_3 == param_4 * (param_3 / param_4)) {
    *param_1 = param_2;
    param_1[1] = 0;
    param_1[2] = 0;
    *(short *)(param_1 + 3) = (short)param_3;
    *(short *)((int)param_1 + 0xe) = (short)param_4;
    return 0;
  }
  return 9;
}



/* 000308aa  FUN_000308aa */

int FUN_000308aa(int *param_1,ushort *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_000262f8();
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = *param_1 + (uint)*param_2;
  }
  return iVar2;
}



/* 000308c0  FUN_000308c0 */

undefined4 FUN_000308c0(undefined4 param_1,short *param_2)

{
  if (*param_2 == param_2[1]) {
    FUN_0002637c();
    return 1;
  }
  return 0;
}



/* 000308d6  FUN_000308d6 */

int FUN_000308d6(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00026342();
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = *param_1 + (uint)*(ushort *)(param_2 + 2);
  }
  return iVar2;
}



/* 000308ec  FUN_000308ec */

undefined4 FUN_000308ec(undefined4 param_1,short *param_2)

{
  if (*param_2 == param_2[1]) {
    FUN_00026330();
    return 1;
  }
  return 0;
}



/* 00030902  FUN_00030902 */

void FUN_00030902(int param_1,uint param_2)

{
  FUN_00030954(param_1 + (param_2 >> 5) * 4,~(1 << (param_2 & 0x1f)));
  return;
}



/* 00030918  FUN_00030918 */

bool FUN_00030918(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + (param_2 >> 5) * 4) & 1 << (param_2 & 0x1f)) != 0;
}



/* 0003092e  FUN_0003092e */

uint FUN_0003092e(int param_1,uint param_2)

{
  uint local_8;
  
  local_8 = param_2 & 0x1f;
  FUN_0002622c(param_1 + (param_2 >> 5) * 4,1 << local_8,&local_8);
  return local_8;
}



/* 00030942  FUN_00030942 */

void FUN_00030942(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_8;
  
  uStack_8 = param_4;
  FUN_0002622c(param_1,1,&uStack_8);
  return;
}



/* 00030948  FUN_00030948 */

undefined4 FUN_00030948(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_8;
  
  local_8 = param_4;
  FUN_0002627a(param_1,param_2,&local_8);
  return local_8;
}



/* 00030954  FUN_00030954 */

undefined4 FUN_00030954(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_8;
  
  local_8 = param_4;
  FUN_00026246(param_1,param_2,&local_8);
  return local_8;
}



/* 00030960  FUN_00030960 */

void FUN_00030960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_8;
  
  uStack_8 = param_4;
  FUN_0002627a(param_1,param_2,&uStack_8);
  return;
}



/* 00030974  FUN_00030974 */

void FUN_00030974(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_8;
  
  uStack_8 = param_4;
  FUN_00026214(param_1,param_2,&uStack_8);
  return;
}



/* 0003098a  FUN_0003098a */

undefined4 FUN_0003098a(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_8;
  
  local_8 = param_4;
  FUN_00026294(param_1,param_2,&local_8);
  return local_8;
}



/* 00030996  FUN_00030996 */

uint FUN_00030996(uint param_1,int param_2)

{
  return 1 << (param_1 & 7) & (uint)*(byte *)(param_2 + (param_1 >> 3));
}



/* 000309a6  FUN_000309a6 */

undefined4 FUN_000309a6(undefined2 *param_1,undefined4 param_2)

{
  if (param_1 == (undefined2 *)0x0) {
    return 0xe;
  }
  *(undefined4 *)(param_1 + 8) = param_2;
  *param_1 = 0xfb;
  param_1[1] = 0xfb;
  *(undefined1 *)(param_1 + 2) = 0xfb;
  FUN_0002c38a(param_1 + 3);
  return 0;
}



/* 000309c8  FUN_000309c8 */

/* WARNING: Removing unreachable block (ram,0x00030a1e) */
/* WARNING: Removing unreachable block (ram,0x00030a22) */
/* WARNING: Removing unreachable block (ram,0x00030a28) */

void FUN_000309c8(ushort *param_1,ushort *param_2)

{
  uint *puVar1;
  ushort uVar2;
  byte bVar3;
  uint *puVar4;
  code *pcVar5;
  uint local_50;
  ushort local_4c;
  undefined2 uStack_4a;
  undefined2 local_28;
  undefined2 uStack_26;
  undefined1 local_24;
  undefined3 uStack_23;
  
  puVar1 = DAT_00030b2c;
  puVar4 = &local_50;
  if (param_1[2] != 0) {
    return;
  }
  uVar2 = *param_1;
  if (uVar2 == 0x24) {
    block_copy(&local_50,param_1 + 2,0x28);
    *(char *)((int)param_2 + (local_50 & 0xffff) * 8 + 0xd) = (char)_local_4c;
    if (*(int *)(param_2 + 8) == 0) goto LAB_00030b0a;
    _local_28 = CONCAT22((undefined2)local_50,(short)puVar1[4]);
    _local_24 = CONCAT31((int3)(puVar1[5] >> 8),
                         *(undefined1 *)((int)param_2 + (local_50 & 0xffff) * 8 + 0xd));
    pcVar5 = *(code **)(param_2 + 8);
    puVar4 = (uint *)&local_28;
  }
  else {
    if (uVar2 < 0x25) {
      if (uVar2 == 0x10) {
        *(char *)(param_2 + 6) = (char)param_2[2];
        if (*(char *)((int)param_1 + 0xf) == '\x01') {
          param_2[3] = *param_2;
        }
        if (param_2[4] < param_2[3]) {
          software_interrupt(0xa5);
          *(undefined1 *)((int)param_2 + 0xb) = 1;
        }
        bVar3 = (byte)param_2[6];
        if (bVar3 <= *(byte *)((int)param_2 + 0xd)) goto LAB_00030b0a;
      }
      else {
        if (uVar2 == 0x11) {
          FUN_0002c38a(param_2 + 3);
          goto LAB_00030b0a;
        }
        if (uVar2 != 0x23) goto LAB_00030b0a;
        bVar3 = (byte)param_1[4];
        if ((byte)param_2[6] < (byte)param_1[4]) {
          bVar3 = (byte)param_2[6];
        }
      }
      FUN_0002af90(0,bVar3);
      goto LAB_00030b0a;
    }
    if (uVar2 == 0x3a) {
      uVar2 = param_1[5];
      if (param_2[3] <= param_1[5]) {
        uVar2 = param_2[3];
      }
      param_2[4] = uVar2;
      if (uVar2 < 0x17) {
        uVar2 = 0x17;
      }
      param_2[4] = uVar2;
      if ((*(int *)(param_2 + 8) != 0) && (*(char *)((int)param_2 + 0xb) != '\0')) {
        local_50 = *puVar1 & 0xffff;
        uStack_4a = (undefined2)(puVar1[1] >> 0x10);
        _local_4c = CONCAT22(uStack_4a,param_2[4]);
        (**(code **)(param_2 + 8))(param_2,&local_50);
      }
      *(undefined1 *)((int)param_2 + 0xb) = 0;
      *(undefined1 *)(param_2 + 5) = 0;
      return;
    }
    if (uVar2 != 0x55) goto LAB_00030b0a;
    uVar2 = param_1[3];
    if (uVar2 < 0x17) {
      uVar2 = 0x17;
    }
    if (param_2[3] <= uVar2) {
      uVar2 = param_2[3];
    }
    param_2[4] = uVar2;
    *(undefined1 *)(param_2 + 5) = 0;
    software_interrupt(0xb5);
    if ((*(char *)((int)param_2 + 0xb) != '\0') || (*(int *)(param_2 + 8) == 0)) goto LAB_00030b0a;
    local_50 = puVar1[2] & 0xffff;
    uStack_4a = (undefined2)(puVar1[3] >> 0x10);
    _local_4c = CONCAT22(uStack_4a,param_2[4]);
    pcVar5 = *(code **)(param_2 + 8);
  }
  (*pcVar5)(param_2,puVar4);
LAB_00030b0a:
  if ((char)param_2[5] != '\0') {
    software_interrupt(0xa5);
    *(undefined1 *)(param_2 + 5) = 0;
    *(undefined1 *)((int)param_2 + 0xb) = 1;
  }
  return;
}



/* 00030b30  FUN_00030b30 */

void FUN_00030b30(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00030b4c;
  for (; param_1 != 0; param_1 = param_1 + -1) {
    (*(code *)(iVar1 + 1))(64000);
  }
  return;
}



/* 00030b50  FUN_00030b50 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00030b50(void)

{
  int iVar1;
  
  iVar1 = _DAT_00000ff8;
  if (_DAT_00000ff8 == -1) {
    iVar1 = _DAT_10001014;
  }
  if (iVar1 == -1) {
    return 4;
  }
  software_interrupt(0x13);
  return iVar1;
}



/* 00030b78  FUN_00030b78 */

undefined4 FUN_00030b78(byte *param_1,undefined4 *param_2,int param_3,undefined4 param_4)

{
  byte *pbVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_r4;
  uint uVar5;
  int *piVar6;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_lr;
  
  iVar4 = DAT_00030bb0;
  uVar5 = (uint)*param_1;
  *(int *)(DAT_00030bb0 + uVar5 * 4) = param_3;
  *(undefined4 *)(iVar4 + 8 + uVar5 * 4) = param_4;
  if (*(char *)((int)param_2 + 0xd) != '\0') {
    FUN_00033d74(param_2);
  }
  if (param_3 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = DAT_00030bb4;
  }
  pbVar1 = param_1 + 4;
  piVar6 = (int *)(DAT_00031eec + (uint)param_1[8] * 0x34);
  if (*(char *)((int)piVar6 + 0x2d) == '\0') {
    iVar3 = FUN_000318b8(*(undefined4 *)pbVar1,*(undefined4 *)(DAT_00031ef0 + (uint)param_1[8] * 4),
                         DAT_00031eec,uVar5,iVar4,uVar5,unaff_r4,unaff_r5,unaff_r6,unaff_r7,unaff_r8
                         ,unaff_lr);
    if (iVar3 == 0) {
      *piVar6 = iVar4;
      piVar6[1] = uVar5;
      piVar6[2] = 0;
      *(undefined1 *)(piVar6 + 0xc) = 0;
      *(undefined1 *)((int)piVar6 + 0x2f) = 0;
      *(undefined1 *)((int)piVar6 + 0x32) = *(undefined1 *)((int)param_2 + 0xd);
      FUN_00030ec6(*param_2,0,0,3,6,0);
      FUN_00030ec6(param_2[1],0,0,3,6,0);
      uVar2 = param_2[1];
      iVar4 = *(int *)pbVar1;
      *(undefined4 *)(iVar4 + 0x508) = *param_2;
      *(undefined4 *)(iVar4 + 0x50c) = uVar2;
      *(undefined4 *)(iVar4 + 0x524) = param_2[2];
      if (*piVar6 != 0) {
        uVar5 = (*(int *)pbVar1 << 0xc) >> 0x18;
        if ((int)uVar5 < 0) {
          *(char *)((uVar5 & 0xf) + 0xe000ed14) = *(char *)(param_2 + 3) << 5;
        }
        else {
          *(char *)(uVar5 + 0xe000e400) = *(char *)(param_2 + 3) << 5;
        }
        uVar5 = (*(int *)pbVar1 << 0xc) >> 0x18;
        if (-1 < (int)uVar5) {
          *(int *)(&DAT_e000e100 + (uVar5 >> 5) * 4) = 1 << (uVar5 & 0x1f);
        }
      }
      *(undefined1 *)((int)piVar6 + 0x2d) = 1;
      uVar2 = 0;
    }
    else {
      uVar2 = 0x11;
    }
  }
  else {
    uVar2 = 8;
  }
  return uVar2;
}



/* 00030bb8  FUN_00030bb8 */

void FUN_00030bb8(int param_1)

{
  FUN_00031f24(param_1 + 4);
  return;
}



/* 00030bc8  FUN_00030bc8 */

void FUN_00030bc8(byte *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined1 auStack_38 [16];
  uint local_28;
  
  uVar2 = (uint)*param_1;
  *(int *)(DAT_00030c24 + uVar2 * 4) = param_3;
  iVar3 = DAT_00030c24 + -4;
  *(undefined4 *)(DAT_00030c24 + 4 + uVar2 * 4) = *(undefined4 *)(param_2 + 0x10);
  *(undefined1 *)(iVar3 + uVar2) = *(undefined1 *)(param_2 + 0x1d);
  block_copy(auStack_38,param_2,0x20);
  local_28 = uVar2;
  if (*(char *)(iVar3 + (uint)*param_1) == '\0') {
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = DAT_00030c2c;
    }
    FUN_00032004(param_1 + 0xc,auStack_38,uVar1);
  }
  else {
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = DAT_00030c28;
    }
    FUN_000323a0(param_1 + 4,auStack_38,uVar1);
  }
  return;
}



/* 00030c30  FUN_00030c30 */

undefined4 FUN_00030c30(byte *param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  byte *pbVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  
  iVar6 = DAT_0003250c;
  if (*(char *)(DAT_00030c4c + (uint)*param_1) != '\0') {
    pbVar2 = param_1 + 4;
    iVar7 = DAT_0003250c + (uint)param_1[8] * 0x24;
    iVar3 = FUN_00031898(param_2);
    if (iVar3 == 0) {
      uVar8 = 0x10;
    }
    else {
      bVar1 = false;
      if (*(int *)(iVar7 + 4) != 0) {
        *(undefined4 *)(*(int *)pbVar2 + 0x308) = 0x210;
      }
      if (*(int *)(iVar7 + 0x18) == 0) {
        *(undefined4 *)(iVar7 + 0xc) = param_2;
        *(undefined4 *)(iVar7 + 0x18) = param_3;
        *(undefined4 *)(iVar7 + 0x1c) = 0;
      }
      else {
        if (*(int *)(iVar7 + 0x1c) != 0) {
          if (*(int *)(iVar7 + 4) != 0) {
            *(undefined4 *)(*(int *)pbVar2 + 0x304) = 0x210;
          }
          return 0x11;
        }
        *(undefined4 *)(iVar7 + 0x1c) = param_3;
        bVar1 = true;
        *(undefined4 *)(iVar7 + 0x10) = param_2;
      }
      uVar8 = 0;
      FUN_000315b4(*(undefined4 *)pbVar2,0x110);
      FUN_000315b4(*(undefined4 *)pbVar2,0x144);
      iVar3 = *(int *)pbVar2;
      *(undefined4 *)(iVar3 + 0x534) = param_2;
      *(undefined4 *)(iVar3 + 0x538) = param_3;
      puVar4 = *(undefined4 **)pbVar2;
      if (bVar1) {
        puVar4[0x80] = puVar4[0x80] | 0x20;
      }
      else {
        *puVar4 = 1;
      }
      if (*(int *)(iVar6 + (uint)param_1[8] * 0x24 + 4) == 0) {
        do {
          iVar3 = FUN_000315aa(*(undefined4 *)pbVar2,0x110);
          iVar7 = FUN_000315aa(*(undefined4 *)pbVar2,0x144);
          iVar5 = FUN_000315aa(*(undefined4 *)pbVar2,0x124);
        } while ((iVar3 == 0 && iVar7 == 0) && iVar5 == 0);
        *(undefined4 *)(iVar6 + (uint)param_1[8] * 0x24 + 0x18) = 0;
        if (iVar5 != 0) {
          uVar8 = 3;
        }
        if (iVar7 != 0) {
          uVar8 = 0xf;
        }
      }
      else {
        *(undefined4 *)(*(int *)pbVar2 + 0x304) = 0x210;
      }
    }
    return uVar8;
  }
  pbVar2 = param_1 + 0xc;
  iVar6 = DAT_000321c0 + (uint)param_1[0x10] * 0x2c;
  bVar1 = false;
  if (*(int *)(iVar6 + 4) != 0) {
    *(undefined4 *)(*(int *)pbVar2 + 0x308) = 0x204;
  }
  if (*(int *)(iVar6 + 0x18) == 0) {
    *(undefined4 *)(iVar6 + 0x24) = 0;
    *(undefined4 *)(iVar6 + 0x18) = param_3;
    *(undefined4 *)(iVar6 + 0xc) = param_2;
    *(undefined4 *)(iVar6 + 0x1c) = 0;
  }
  else {
    if (*(int *)(iVar6 + 0x1c) != 0) {
      if (*(int *)(iVar6 + 4) != 0) {
        *(undefined4 *)(*(int *)pbVar2 + 0x304) = 0x204;
      }
      return 0x11;
    }
    *(undefined4 *)(iVar6 + 0x1c) = param_3;
    bVar1 = true;
    *(undefined4 *)(iVar6 + 0x10) = param_2;
  }
  if (*(char *)(iVar6 + 0x29) == '\0' && !bVar1) {
    FUN_0003347a(pbVar2);
  }
  if (*(int *)(iVar6 + 4) == 0) {
    FUN_00031592(*(int *)pbVar2,0x144);
    do {
      do {
        iVar3 = FUN_00031588(*(undefined4 *)pbVar2,0x124);
        iVar7 = FUN_00031588(*(undefined4 *)pbVar2,0x108);
        iVar5 = FUN_00031588(*(undefined4 *)pbVar2,0x144);
      } while ((iVar7 == 0 && iVar5 == 0) && iVar3 == 0);
    } while ((iVar3 == 0 && iVar5 == 0) &&
            (FUN_0003341c(*(undefined4 *)pbVar2,iVar6),
            *(uint *)(iVar6 + 0x24) < *(uint *)(iVar6 + 0x18)));
    *(undefined4 *)(iVar6 + 0x18) = 0;
    if (iVar3 != 0) {
      return 3;
    }
    if (iVar5 != 0) {
      return 0xf;
    }
    if (*(char *)(iVar6 + 0x29) == '\0') {
      (*(undefined4 **)pbVar2)[1] = 1;
    }
    else {
      **(undefined4 **)pbVar2 = 1;
    }
  }
  else {
    *(undefined4 *)(*(int *)pbVar2 + 0x304) = 0x204;
  }
  return 0;
}



/* 00030c50  FUN_00030c50 */

undefined4 FUN_00030c50(byte *param_1,undefined4 param_2,undefined4 param_3)

{
  byte *pbVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  int iVar6;
  uint uVar7;
  
  if (*(char *)(DAT_00030c6c + (uint)*param_1) != '\0') {
    pbVar1 = param_1 + 4;
    iVar6 = DAT_000325e4 + (uint)param_1[8] * 0x24;
    iVar2 = FUN_00031898(param_2);
    if (iVar2 == 0) {
      uVar3 = 0x10;
    }
    else {
      iVar2 = FUN_00032620(pbVar1);
      if (iVar2 == 0) {
        *(undefined4 *)(iVar6 + 0x14) = param_3;
        *(undefined4 *)(iVar6 + 8) = param_2;
        uVar3 = 0;
        FUN_000315b4(*(undefined4 *)pbVar1,0x120);
        FUN_000315b4(*(undefined4 *)pbVar1,0x158);
        iVar2 = *(int *)pbVar1;
        uVar5 = *(undefined4 *)(iVar6 + 0x14);
        *(undefined4 *)(iVar2 + 0x544) = *(undefined4 *)(iVar6 + 8);
        *(undefined4 *)(iVar2 + 0x548) = uVar5;
        *(undefined4 *)(*(int *)pbVar1 + 8) = 1;
        if (*(int *)(iVar6 + 4) == 0) {
          do {
            iVar2 = FUN_000315aa(*(undefined4 *)pbVar1,0x120);
            iVar4 = FUN_000315aa(*(undefined4 *)pbVar1,0x158);
          } while (iVar2 == 0 && iVar4 == 0);
          if (iVar4 == 0) {
            *(undefined4 *)(*(int *)pbVar1 + 0xc) = 1;
            do {
              iVar2 = FUN_000315aa(*(undefined4 *)pbVar1,0x158);
            } while (iVar2 == 0);
          }
          else {
            uVar3 = 0xf;
          }
          *(undefined4 *)(iVar6 + 0x14) = 0;
        }
      }
      else {
        uVar3 = 0x11;
      }
    }
    return uVar3;
  }
  pbVar1 = param_1 + 0xc;
  iVar6 = DAT_0003227c + (uint)param_1[0x10] * 0x2c;
  iVar2 = FUN_000322b0(pbVar1,DAT_0003227c,param_3,param_2);
  if (iVar2 == 0) {
    *(undefined4 *)(iVar6 + 0x14) = extraout_r2;
    *(undefined4 *)(iVar6 + 0x20) = 0;
    *(undefined4 *)(iVar6 + 8) = extraout_r3;
    *(undefined1 *)(iVar6 + 0x28) = 0;
    uVar3 = 0;
    FUN_00031592(*(undefined4 *)pbVar1,0x11c);
    *(undefined4 *)(*(int *)pbVar1 + 8) = 1;
    FUN_0003428c(*(undefined4 *)pbVar1,iVar6);
    if (*(int *)(iVar6 + 4) == 0) {
      uVar5 = *(undefined4 *)pbVar1;
      uVar7 = *(uint *)(iVar6 + 0x14);
      while (*(uint *)(iVar6 + 0x20) < uVar7) {
        while (iVar2 = FUN_00031588(uVar5,0x11c), iVar2 == 0) {
          if (*(char *)(iVar6 + 0x28) != '\0') {
            uVar3 = 0xf;
            goto LAB_00032272;
          }
        }
        FUN_0003428c(uVar5,iVar6);
      }
      do {
        iVar2 = FUN_00031588(*(undefined4 *)pbVar1,0x11c);
      } while (iVar2 == 0);
      *(undefined4 *)(*(int *)pbVar1 + 0xc) = 1;
LAB_00032272:
      *(undefined4 *)(iVar6 + 0x14) = 0;
    }
  }
  else {
    uVar3 = 0x11;
  }
  return uVar3;
}



/* 00030c70  FUN_00030c70 */

undefined4 FUN_00030c70(int *param_1,uint param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == (int *)0x0) {
    uVar2 = 0xe;
  }
  else if (*param_1 == 0) {
    uVar2 = 8;
  }
  else if (param_3 == 0) {
    uVar2 = 9;
  }
  else {
    if (((*(int *)param_1[1] - 1U & param_2) == 0) &&
       (iVar1 = FUN_00028858(param_1,param_2,param_3 * *(int *)param_1[1]), iVar1 != 0)) {
                    /* WARNING: Could not recover jumptable at 0x00030caa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar2 = (**(code **)(*param_1 + 0x10))(param_1,param_2,param_3,param_4);
      return uVar2;
    }
    uVar2 = 0x10;
  }
  return uVar2;
}



/* 00030cbe  FUN_00030cbe */

undefined4 FUN_00030cbe(int *param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((param_1 == (int *)0x0) || (param_2 == (undefined4 *)0x0)) {
    return 0xe;
  }
  *param_1 = (int)param_2;
                    /* WARNING: Could not recover jumptable at 0x00030cc8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*(code *)*param_2)(param_1,param_3);
  return uVar1;
}



/* 00030cd0  FUN_00030cd0 */

undefined4 FUN_00030cd0(void)

{
  int iVar1;
  
  iVar1 = DAT_00030ce4;
  *(undefined1 *)(DAT_00030ce4 + 0x11) = 1;
  if (*(char *)(iVar1 + 8) == '\0') {
    return 1;
  }
  return 0;
}



/* 00030ce8  FUN_00030ce8 */

/* WARNING: Removing unreachable block (ram,0x00030d7e) */
/* WARNING: Removing unreachable block (ram,0x00030d10) */
/* WARNING: Removing unreachable block (ram,0x00030d2e) */
/* WARNING: Removing unreachable block (ram,0x00030d32) */
/* WARNING: Removing unreachable block (ram,0x00030d76) */

uint FUN_00030ce8(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  char *pcVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint extraout_r3;
  uint extraout_r3_00;
  uint unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  uint uStack_18;
  uint uStack_14;
  uint uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  iVar5 = DAT_00030d04;
  if ((param_1 != 1) && (param_1 != 3)) {
    return param_1;
  }
  *(undefined1 *)(DAT_00030d04 + 0x11) = 0;
  *(bool *)(iVar5 + 0x10) = param_1 == 1;
  do {
    piVar3 = DAT_00032ea4;
    iVar5 = DAT_00032ea0;
    uStack_18 = unaff_r4;
    uStack_14 = unaff_r5;
    uStack_10 = unaff_r6;
    if (*(char *)(DAT_00032ea0 + 8) == '\0') {
      iVar6 = FUN_000308d6(*DAT_00032ea8,DAT_00032ea4 + 1);
      *piVar3 = iVar6;
      param_4 = extraout_r3_00;
      if (iVar6 == 0) {
        *(undefined4 *)(iVar5 + 4) = 0;
        return 0;
      }
    }
    *(undefined1 *)(iVar5 + 8) = 2;
    iVar6 = DAT_00030da4;
    iVar8 = *piVar3;
    if (*(char *)(iVar8 + 4) == '\0') {
      param_4 = *(uint *)(iVar8 + 0x18);
      iVar8 = *(int *)(iVar8 + 0x10) + param_4;
      software_interrupt(0x29);
    }
    else {
      if (*(char *)(iVar8 + 4) != '\x01') goto LAB_00032e76;
      iVar8 = *(int *)(iVar8 + 0xc) + *(int *)(iVar8 + 0x10);
      software_interrupt(0x28);
    }
    if (iVar8 != 0) {
      if (iVar8 == 0x11) {
        *(undefined1 *)(iVar5 + 8) = 1;
        return 0x11;
      }
LAB_00032e76:
      FUN_0002bae8(*piVar3,3);
      *(undefined1 *)(iVar5 + 8) = 0;
      *(undefined4 *)(iVar5 + 4) = 0;
      uVar7 = FUN_00032df8();
      return uVar7;
    }
    if (*(byte *)(iVar5 + 0x10) != 0) {
      return (uint)*(byte *)(iVar5 + 0x10);
    }
    uStack_c = uStack_14;
    uStack_8 = uStack_10;
    cVar1 = *(char *)(DAT_00030da4 + 8);
    if (cVar1 == '\0') {
      return 0;
    }
    uStack_10 = uStack_18;
    if ((cVar1 != '\x01') && (cVar1 == '\x02')) {
      param_4 = 0;
      iVar5 = *DAT_00030da8;
      *(undefined4 *)(DAT_00030da4 + 0xc) = 0;
      if (*(char *)(iVar5 + 4) == '\0') {
        uVar7 = *(int *)(iVar5 + 0x14) - *(int *)(iVar5 + 0x18);
        if (0xfff < uVar7) {
          uVar7 = 0x1000;
        }
        iVar8 = uVar7 + *(int *)(iVar5 + 0x18);
        *(int *)(iVar5 + 0x18) = iVar8;
        if (iVar8 == *(int *)(iVar5 + 0x14)) {
          *(undefined1 *)(iVar6 + 8) = 0;
          goto LAB_00030d94;
        }
      }
      else if ((*(char *)(iVar5 + 4) == '\x01') &&
              (iVar8 = *(int *)(iVar5 + 0x10) + 1, *(int *)(iVar5 + 0x10) = iVar8,
              iVar8 == *(int *)(iVar5 + 0x14))) {
        *(undefined1 *)(iVar6 + 8) = 0;
LAB_00030d94:
        FUN_0002bae8(iVar5,0);
        FUN_00032df8();
        param_4 = extraout_r3;
      }
    }
    uVar4 = uStack_c;
    uStack_14 = uStack_10;
    pcVar2 = DAT_000313fc;
    if (*(char *)(iVar6 + 0x11) != '\0') {
      if (DAT_000314e4[2] == '\0') {
        return 8;
      }
      if (*DAT_000314e4 == '\0') {
        uVar7 = FUN_00031400();
        return uVar7;
      }
      uStack_c = uStack_8;
      uStack_10 = uVar4;
      if (*DAT_000313fc == '\0') {
        return 8;
      }
      DAT_000313fc[2] = '\x01';
      uStack_18 = param_4;
      iVar5 = FUN_000334ac();
      if (iVar5 != 0x11) {
        FUN_000334dc(2);
        uStack_18 = uStack_18 & 0xffffff00;
        uVar7 = FUN_000297fc(&uStack_18);
        software_interrupt(0x11);
        *pcVar2 = '\0';
        FUN_00029844(uStack_18 & 0xff);
        if (uVar7 != 0) {
          return uVar7;
        }
        pcVar2[2] = '\0';
        FUN_00033850();
        FUN_000334dc(3);
      }
      return 0;
    }
    unaff_r4 = uStack_10;
    unaff_r5 = uStack_c;
    unaff_r6 = uStack_8;
  } while( true );
}



/* 00030d08  FUN_00030d08 */

uint FUN_00030d08(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  uint extraout_r3;
  uint extraout_r3_00;
  uint unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  uint local_18;
  uint uStack_14;
  uint uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_c = unaff_r5;
  uStack_10 = unaff_r6;
  do {
    iVar5 = DAT_00030da4;
    if ((param_1 != 2) && (param_1 != 3)) {
      return param_1;
    }
    cVar1 = *(char *)(DAT_00030da4 + 8);
    if (cVar1 == '\0') {
      return 0;
    }
    uStack_8 = uStack_10;
    if ((cVar1 != '\x01') && (cVar1 == '\x02')) {
      param_4 = 0;
      iVar4 = *DAT_00030da8;
      if (param_1 == 2) {
        *(undefined4 *)(DAT_00030da4 + 0xc) = 0;
        if (*(char *)(iVar4 + 4) == '\0') {
          uVar7 = *(int *)(iVar4 + 0x14) - *(int *)(iVar4 + 0x18);
          if (0xfff < uVar7) {
            uVar7 = 0x1000;
          }
          iVar6 = uVar7 + *(int *)(iVar4 + 0x18);
          *(int *)(iVar4 + 0x18) = iVar6;
          if (iVar6 == *(int *)(iVar4 + 0x14)) goto LAB_00030d78;
        }
        else if ((*(char *)(iVar4 + 4) == '\x01') &&
                (iVar6 = *(int *)(iVar4 + 0x10) + 1, *(int *)(iVar4 + 0x10) = iVar6,
                iVar6 == *(int *)(iVar4 + 0x14))) {
          *(undefined1 *)(iVar5 + 8) = 0;
          goto LAB_00030d94;
        }
      }
      else if ((param_1 == 3) &&
              (uVar7 = *(int *)(DAT_00030da4 + 0xc) + 1, *(uint *)(DAT_00030da4 + 0xc) = uVar7,
              8 < uVar7)) {
        *(undefined4 *)(iVar5 + 0xc) = 0;
LAB_00030d78:
        *(undefined1 *)(iVar5 + 8) = 0;
        if (param_1 == 2) {
LAB_00030d94:
          uVar8 = 0;
        }
        else {
          uVar8 = 0xd;
        }
        uStack_10 = unaff_r4;
        FUN_0002bae8(iVar4,uVar8);
        FUN_00032df8();
        param_4 = extraout_r3;
        unaff_r4 = uStack_10;
      }
    }
    uStack_10 = unaff_r4;
    uVar8 = uStack_c;
    uVar7 = uStack_10;
    piVar3 = DAT_00032ea4;
    iVar4 = DAT_00032ea0;
    pcVar2 = DAT_000313fc;
    if (*(char *)(iVar5 + 0x11) != '\0') {
      if (DAT_000314e4[2] == '\0') {
        return 8;
      }
      if (*DAT_000314e4 == '\0') {
        uVar7 = FUN_00031400();
        return uVar7;
      }
      uStack_c = uStack_8;
      uStack_10 = uVar8;
      uStack_14 = uVar7;
      if (*DAT_000313fc == '\0') {
        return 8;
      }
      DAT_000313fc[2] = '\x01';
      local_18 = param_4;
      iVar5 = FUN_000334ac();
      if (iVar5 != 0x11) {
        FUN_000334dc(2);
        local_18 = local_18 & 0xffffff00;
        uVar7 = FUN_000297fc(&local_18);
        software_interrupt(0x11);
        *pcVar2 = '\0';
        FUN_00029844(local_18 & 0xff);
        if (uVar7 != 0) {
          return uVar7;
        }
        pcVar2[2] = '\0';
        FUN_00033850();
        FUN_000334dc(3);
      }
      return 0;
    }
    uStack_10 = uStack_8;
    uStack_14 = uStack_c;
    local_18 = uVar7;
    if (*(char *)(DAT_00032ea0 + 8) == '\0') {
      iVar5 = FUN_000308d6(*DAT_00032ea8,DAT_00032ea4 + 1);
      *piVar3 = iVar5;
      param_4 = extraout_r3_00;
      if (iVar5 == 0) {
        *(undefined4 *)(iVar4 + 4) = 0;
        return 0;
      }
    }
    *(undefined1 *)(iVar4 + 8) = 2;
    iVar5 = *piVar3;
    if (*(char *)(iVar5 + 4) == '\0') {
      param_4 = *(uint *)(iVar5 + 0x18);
      iVar5 = *(int *)(iVar5 + 0x10) + param_4;
      software_interrupt(0x29);
    }
    else {
      if (*(char *)(iVar5 + 4) != '\x01') goto LAB_00032e76;
      iVar5 = *(int *)(iVar5 + 0xc) + *(int *)(iVar5 + 0x10);
      software_interrupt(0x28);
    }
    if (iVar5 != 0) {
      if (iVar5 == 0x11) {
        *(undefined1 *)(iVar4 + 8) = 1;
        return 0x11;
      }
LAB_00032e76:
      FUN_0002bae8(*piVar3,3);
      *(undefined1 *)(iVar4 + 8) = 0;
      *(undefined4 *)(iVar4 + 4) = 0;
      uVar7 = FUN_00032df8();
      return uVar7;
    }
    if (*(byte *)(iVar4 + 0x10) != 0) {
      return (uint)*(byte *)(iVar4 + 0x10);
    }
    param_1 = 2;
    unaff_r4 = local_18;
    uStack_c = uStack_14;
  } while( true );
}



/* 00030dac  FUN_00030dac */

undefined4 FUN_00030dac(int *param_1,undefined4 param_2,int param_3,uint param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((param_1 == (int *)0x0) || (param_3 == 0)) {
    uVar1 = 0xe;
  }
  else if (*param_1 == 0) {
    uVar1 = 8;
  }
  else if ((param_4 == 0) ||
          (param_4 != *(uint *)(param_1[1] + 4) * (param_4 / *(uint *)(param_1[1] + 4)))) {
    uVar1 = 9;
  }
  else {
    iVar2 = FUN_0002884c(param_2);
    if ((iVar2 == 0) ||
       ((iVar2 = FUN_0002884c(param_3), iVar2 == 0 ||
        (iVar2 = FUN_00028858(param_1,param_2,param_4), iVar2 == 0)))) {
      uVar1 = 0x10;
    }
    else {
      uVar1 = (**(code **)(*param_1 + 0xc))(param_1,param_2,param_3,param_4,param_5);
    }
  }
  return uVar1;
}



/* 00030e12  FUN_00030e12 */

void FUN_00030e12(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030e36  FUN_00030e36 */

void FUN_00030e36(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030e5a  FUN_00030e5a */

void FUN_00030e5a(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030e7e  FUN_00030e7e */

void FUN_00030e7e(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030ea2  FUN_00030ea2 */

void FUN_00030ea2(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030ec6  FUN_00030ec6 */

void FUN_00030ec6(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030eea  FUN_00030eea */

void FUN_00030eea(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  *(uint *)(param_1 * 4 + 0x50000700) =
       param_2 | param_3 << 1 | param_4 << 2 | param_5 << 8 | param_6 << 0x10;
  return;
}



/* 00030f0e  FUN_00030f0e */

void FUN_00030f0e(undefined4 param_1)

{
  FUN_00030e5a(param_1,0,1,0,0,0);
  return;
}



/* 00030f20  FUN_00030f20 */

void FUN_00030f20(undefined4 param_1)

{
  FUN_00030e7e(param_1,0,1,0,0,0);
  return;
}



/* 00030f32  FUN_00030f32 */

void FUN_00030f32(undefined4 param_1)

{
  FUN_00030ea2(param_1,0,1,0,0,0);
  return;
}



/* 00030f44  FUN_00030f44 */

void FUN_00030f44(undefined4 param_1)

{
  FUN_00030ec6(param_1,0,1,0,0,0);
  return;
}



/* 00030f56  FUN_00030f56 */

void FUN_00030f56(int param_1)

{
  *(undefined4 *)(param_1 * 4 + 0x50000700) = 2;
  return;
}



/* 00030f66  FUN_00030f66 */

void FUN_00030f66(undefined4 param_1,undefined4 param_2)

{
  FUN_00030e12(param_1,0,0,param_2,0,0);
  return;
}



/* 00030f78  FUN_00030f78 */

void FUN_00030f78(undefined4 param_1,undefined4 param_2)

{
  FUN_00030e36(param_1,0,0,param_2,0,0);
  return;
}



/* 00030f8a  FUN_00030f8a */

void FUN_00030f8a(undefined4 param_1,undefined4 param_2)

{
  FUN_00030e5a(param_1,0,0,param_2,0,0);
  return;
}



/* 00030f9c  FUN_00030f9c */

void FUN_00030f9c(undefined4 param_1,undefined4 param_2)

{
  FUN_00030e7e(param_1,0,0,param_2,0,0);
  return;
}



/* 00030fae  FUN_00030fae */

void FUN_00030fae(undefined4 param_1)

{
  FUN_00030e12(param_1,1,1,0,0,0);
  return;
}



/* 00030fc2  FUN_00030fc2 */

void FUN_00030fc2(undefined4 param_1)

{
  FUN_00030e36(param_1,1,1,0,0,0);
  return;
}



/* 00030fd6  FUN_00030fd6 */

void FUN_00030fd6(undefined4 param_1)

{
  FUN_00030e5a(param_1,1,1,0,0,0);
  return;
}



/* 00030fea  FUN_00030fea */

void FUN_00030fea(undefined4 param_1)

{
  FUN_00030e7e(param_1,1,1,0,0,0);
  return;
}



/* 00030ffe  FUN_00030ffe */

void FUN_00030ffe(int param_1,int param_2)

{
  param_1 = param_1 * 4;
  *(uint *)(param_1 + 0x50000700) = *(uint *)(param_1 + 0x50000700) & 0xfffcffff;
  *(uint *)(param_1 + 0x50000700) = *(uint *)(param_1 + 0x50000700) | param_2 << 0x10;
  return;
}



/* 00031020  FUN_00031020 */

void FUN_00031020(uint param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int local_10;
  
  uVar2 = param_1 + param_2;
  local_10 = *DAT_00031048;
  for (; param_1 < uVar2; param_1 = param_1 + 1) {
    iVar1 = (&local_10)[param_1];
    uVar3 = *(undefined4 *)(iVar1 + 0x520);
    *param_3 = uVar3;
    param_3 = param_3 + 1;
    *(undefined4 *)(iVar1 + 0x520) = uVar3;
  }
  return;
}



/* 0003104c  FUN_0003104c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0003104c(uint param_1)

{
  _DAT_5000050c = 1 << (param_1 & 0xff);
  return;
}



/* 0003105a  FUN_0003105a */

undefined4 FUN_0003105a(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_1 >> 5 == 0) {
    uVar1 = 0xffffffff;
  }
  if ((1 << (param_1 & 0x1f) & uVar1) == 0) {
    return 0;
  }
  return 1;
}



/* 00031078  FUN_00031078 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00031078(uint param_1)

{
  _DAT_50000508 = 1 << (param_1 & 0xff);
  return;
}



/* 000310b8  FUN_000310b8 */

void FUN_000310b8(int param_1)

{
  *(undefined4 *)(param_1 + DAT_000310c8) = 0;
  return;
}



/* 000310cc  FUN_000310cc */

bool FUN_000310cc(int param_1)

{
  return *(int *)(param_1 + DAT_000310d8) == 1;
}



/* 000310dc  FUN_000310dc */

bool FUN_000310dc(int param_1,int param_2)

{
  return *(int *)(param_1 + param_2) != 0;
}



/* 000310e6  FUN_000310e6 */

void FUN_000310e6(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + param_2) = 0;
  return;
}



/* 000310f2  FUN_000310f2 */

void FUN_000310f2(int param_1,int param_2,undefined4 *param_3)

{
  param_1 = param_1 + param_2 * 0x20;
  *(undefined4 *)(param_1 + 0x520) = *param_3;
  *(uint *)(param_1 + 0x524) = (uint)*(ushort *)(param_3 + 1);
  *(undefined4 *)(param_1 + 0x528) = param_3[2];
  *(undefined4 *)(param_1 + 0x52c) = param_3[3];
  return;
}



/* 00031110  FUN_00031110 */

undefined4 FUN_00031110(void)

{
  int iVar1;
  
  iVar1 = DAT_0003112c;
  *(undefined1 *)(DAT_0003112c + 1) = 0;
  *(undefined4 *)(iVar1 + 4) = 0;
  DataMemoryBarrier(0x1f);
  FUN_00031524(DAT_00031134,DAT_00031130);
  return 0;
}



/* 00031138  idle_wait */

void idle_wait(void)

{
  int iVar1;
  uint in_r3;
  uint local_8;
  
  local_8 = in_r3 & 0xffffff00;
  FUN_000297fc(&local_8);
  DataMemoryBarrier(0x1f);
  *(undefined4 *)(DAT_00031178 + 0x280) = 0x40;
  FUN_00029844(local_8 & 0xff);
  iVar1 = FUN_000314c0();
  if (iVar1 == 0) {
    WaitForEvent();
    WaitForEvent();
    return;
  }
  software_interrupt(0x41);
  return;
}



/* 0003117c  FUN_0003117c */

void FUN_0003117c(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = FUN_00030974(DAT_000311b4,1);
  puVar1 = DAT_000311b4;
  DataMemoryBarrier(0x1f);
  if (iVar2 != 0) {
    return;
  }
  if (param_1 != 4) {
    if (*(char *)((int)DAT_000311b4 + -3) != '\0') goto LAB_000311a0;
    *(char *)(DAT_000311b4 + -1) = (char)param_1;
    *(undefined1 *)((int)puVar1 + -3) = 1;
  }
  FUN_000337b8();
LAB_000311a0:
  DataMemoryBarrier(0x1f);
  *puVar1 = 0;
  return;
}



/* 000311b8  FUN_000311b8 */

void FUN_000311b8(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_000311c4;
  *DAT_000311c4 = param_1;
  puVar1[1] = param_2;
  return;
}



/* 000311c8  FUN_000311c8 */

void FUN_000311c8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = DAT_000311d8 + param_1 * 0x10;
  *(undefined4 *)(iVar1 + 0x514) = param_3;
  *(undefined4 *)(iVar1 + 0x510) = param_2;
  return;
}



/* 000311dc  FUN_000311dc */

bool FUN_000311dc(int param_1)

{
  return *(int *)(param_1 + DAT_000311e8) != 0;
}



/* 000311ec  FUN_000311ec */

void FUN_000311ec(int param_1)

{
  *(undefined4 *)(param_1 + DAT_000311fc) = 0;
  return;
}



/* 00031200  FUN_00031200 */

int FUN_00031200(uint param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = 0x80;
  }
  else {
    iVar1 = 0x40;
  }
  return iVar1 << ((param_1 & 0x7f) << 1);
}



/* 00031210  FUN_00031210 */

void FUN_00031210(void)

{
  undefined1 uStack00000000;
  
  software_interrupt(0xfa);
  if (&uStack00000000 == &MemManage) {
    *DAT_00031230 = 1;
  }
  return;
}



/* 00031234  FUN_00031234 */

void FUN_00031234(void)

{
  undefined1 auStack_48 [44];
  undefined1 uStack_1c;
  undefined1 auStack_1b [3];
  undefined1 auStack_18 [8];
  undefined4 *local_10;
  
  if (*DAT_00031284 != '\0') {
    while (software_interrupt(0xc1), &uStack_1c == (undefined1 *)0x0) {
      FUN_00031524(auStack_18,DAT_00031288,auStack_48);
      while (local_10 != (undefined4 *)0x0) {
        (*(code *)*local_10)(auStack_48,local_10[1]);
        FUN_00031552(auStack_18);
      }
    }
    if (&uStack_1c != (undefined1 *)0x5) {
      FUN_00029390(&uStack_1c,auStack_1b);
      return;
    }
  }
  return;
}



/* 0003128c  FUN_0003128c */

undefined4 FUN_0003128c(undefined4 *param_1)

{
  if (param_1 == (undefined4 *)0x0) {
    return 0xe;
  }
  *param_1 = *DAT_0003129c;
  return 0;
}



/* 000312a0  FUN_000312a0 */

undefined8 FUN_000312a0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_20;
  
  iVar1 = FUN_0003128c(param_2);
  local_20 = param_2;
  if (iVar1 == 0) {
    software_interrupt(0x69);
    software_interrupt(0x69);
    software_interrupt(0x69);
    software_interrupt(0x69);
    software_interrupt(0x69);
    local_20 = 0;
    software_interrupt(0x69);
    iVar1 = 0;
  }
  return CONCAT44(local_20,iVar1);
}



/* 00031338  FUN_00031338 */

void FUN_00031338(int param_1)

{
  software_interrupt(0x60);
  if (param_1 == 0) {
    *DAT_00031348 = 1;
  }
  return;
}



/* 0003134c  FUN_0003134c */

void FUN_0003134c(void)

{
  undefined1 uStack00000000;
  undefined1 auStack_218 [516];
  undefined4 *local_14;
  undefined2 local_10 [2];
  
  if (*DAT_000313a4 != '\0') {
    while( true ) {
      local_10[0] = 0x1fc;
      software_interrupt(0x61);
      if (&uStack00000000 != (undefined1 *)0x218) break;
      FUN_00031524(0x1fc,DAT_000313a8);
      while (local_14 != (undefined4 *)0x0) {
        (*(code *)*local_14)(0,local_14[1]);
        FUN_00031552(0x1fc);
      }
    }
    if (&uStack00000000 != (undefined1 *)0x21d) {
      FUN_00029390(auStack_218,local_10);
      return;
    }
  }
  return;
}



/* 00031400  FUN_00031400 */

undefined4 * FUN_00031400(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  uint local_18;
  undefined4 local_14;
  
  pcVar1 = DAT_00031468;
  if (*DAT_00031468 != '\0') {
    return (undefined4 *)&NMI;
  }
  DAT_00031468[2] = '\x01';
  local_18 = param_3;
  local_14 = param_4;
  iVar3 = FUN_000334ac(0);
  if (iVar3 != 0x11) {
    FUN_000334dc(0);
    local_14 = *DAT_0003146c;
    local_18 = local_18 & 0xffffff00;
    FUN_000297fc(&local_18);
    uVar2 = DAT_00031498;
    software_interrupt(0x10);
    *pcVar1 = &local_14 == (undefined4 *)0x0;
    FUN_00029844(local_18 & 0xff,uVar2,"4618-03e4-f575-ad59-18b6-d8f9-1621-5c21");
    if (&local_14 != (undefined4 *)0x0) {
      return &local_14;
    }
    pcVar1[2] = '\0';
    pcVar1[1] = '\0';
    FUN_00033890();
    FUN_000334dc(1);
  }
  return (undefined4 *)0x0;
}



/* 0003149c  FUN_0003149c */

void FUN_0003149c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 *local_8;
  
  uStack_10 = param_2;
  uStack_c = param_3;
  local_8 = param_4;
  FUN_00031524(&uStack_10,DAT_000314bc);
  while (local_8 != (undefined4 *)0x0) {
    (*(code *)*local_8)(local_8[1]);
    FUN_00031552(&uStack_10);
  }
  return;
}



/* 000314c0  FUN_000314c0 */

undefined1 FUN_000314c0(void)

{
  return *DAT_000314c8;
}



/* 000314e8  FUN_000314e8 */

undefined4
FUN_000314e8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
            undefined1 param_5)

{
  undefined4 uVar1;
  undefined1 uStack00000000;
  
  while (software_interrupt(0x4b), &param_5 == &UsageFault) {
    FUN_00031524(4,DAT_00031520);
    while (param_4 != (undefined4 *)0x0) {
      (*(code *)*param_4)(param_1,param_4[1]);
      FUN_00031552(4);
    }
  }
  if (&param_5 == (undefined1 *)0x1d) {
    return param_1;
  }
  uVar1 = FUN_00029390();
  return uVar1;
}



/* 00031524  FUN_00031524 */

void FUN_00031524(int *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  
  *param_1 = (int)param_2;
  param_1[1] = *param_2;
  piVar1 = (int *)param_1[1];
  while (piVar1 != *(int **)(*param_1 + 4)) {
    iVar2 = *piVar1;
    if (iVar2 != piVar1[1]) goto LAB_00031548;
    piVar1 = piVar1 + 2;
    param_1[1] = (int)piVar1;
  }
  iVar2 = 0;
LAB_00031548:
  param_1[2] = iVar2;
  return;
}



/* 00031552  FUN_00031552 */

void FUN_00031552(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  if (param_1[2] != 0) {
    iVar2 = *(int *)(*param_1 + 8) + param_1[2];
    param_1[2] = iVar2;
    if (iVar2 == *(int *)(param_1[1] + 4)) {
      param_1[1] = param_1[1] + 8;
      piVar1 = (int *)param_1[1];
      while (piVar1 != *(int **)(*param_1 + 4)) {
        iVar2 = *piVar1;
        if (iVar2 != piVar1[1]) goto LAB_00031548;
        piVar1 = piVar1 + 2;
        param_1[1] = (int)piVar1;
      }
      iVar2 = 0;
LAB_00031548:
      param_1[2] = iVar2;
      return;
    }
  }
  return;
}



/* 00031572  FUN_00031572 */

bool FUN_00031572(int param_1,int param_2)

{
  return *(int *)(param_1 + param_2) != 0;
}



/* 0003157c  FUN_0003157c */

void FUN_0003157c(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + param_2) = 0;
  return;
}



/* 00031588  FUN_00031588 */

bool FUN_00031588(int param_1,int param_2)

{
  return *(int *)(param_1 + param_2) != 0;
}



/* 00031592  FUN_00031592 */

void FUN_00031592(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + param_2) = 0;
  return;
}



/* 0003159e  FUN_0003159e */

bool FUN_0003159e(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + 0x304) & param_2) != 0;
}



/* 000315aa  FUN_000315aa */

bool FUN_000315aa(int param_1,int param_2)

{
  return *(int *)(param_1 + param_2) != 0;
}



/* 000315b4  FUN_000315b4 */

void FUN_000315b4(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + param_2) = 0;
  return;
}



/* 000315c0  FUN_000315c0 */

void FUN_000315c0(int param_1)

{
  if (param_1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000315c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_000315cc)(param_1 << 6);
  return;
}



/* 000315d0  FUN_000315d0 */

void FUN_000315d0(int param_1)

{
  if (param_1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000315d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_000315dc)(param_1 << 6);
  return;
}



/* 000315e0  FUN_000315e0 */

void FUN_000315e0(int param_1)

{
  if (param_1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000315e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_000315ec)(param_1 << 6);
  return;
}



/* 000315f0  FUN_000315f0 */

void FUN_000315f0(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = FUN_00032b78();
  if (iVar1 != 0) {
    FUN_00030ffe(param_1,0);
    return;
  }
  iVar1 = FUN_00032b90(param_1);
  if (iVar1 != 0) {
    uVar2 = FUN_0002aaf8(param_1);
    iVar1 = DAT_00031634;
    iVar3 = DAT_00031634 + uVar2 * 4;
    *(uint *)(iVar3 + 0x510) = *(uint *)(iVar3 + 0x510) & 0xfffffffe;
    *(int *)(iVar1 + 0x308) = 1 << (uVar2 & 0xff);
  }
  return;
}



/* 00031638  FUN_00031638 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00031638(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = FUN_00032b78();
  if (iVar1 == 0) {
    iVar1 = FUN_00032b90(param_1);
    if (iVar1 != 0) {
      uVar2 = FUN_0002aaf8(param_1);
      iVar1 = DAT_000316d0;
      iVar3 = DAT_000316d0 + uVar2 * 4;
      *(uint *)(iVar3 + 0x510) = *(uint *)(iVar3 + 0x510) | 1;
      FUN_000310b8(uVar2 * 4 + 0x100 & 0xffff);
      if ((param_2 != 0) && (iVar3 = FUN_0002aaf8(param_1), *(int *)(DAT_000316d4 + iVar3 * 4) != 0)
         ) {
        *(int *)(iVar1 + 0x304) = 1 << (uVar2 & 0xff);
      }
    }
    return;
  }
  iVar1 = FUN_0002aaf8();
  iVar1 = FUN_00032c90(iVar1 + -8);
  if (iVar1 == 3) {
    if ((_DAT_50000510 >> (param_1 & 0xff) & 1) == 0) goto LAB_0003167a;
  }
  else if (iVar1 == 1) {
LAB_0003167a:
    uVar4 = 2;
    goto LAB_00031670;
  }
  uVar4 = 3;
LAB_00031670:
  FUN_00030ffe(param_1,uVar4);
  return;
}



/* 000316d8  FUN_000316d8 */

undefined4 FUN_000316d8(uint param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar4 = DAT_00031798;
  uVar5 = 0;
  if (*(char *)(DAT_00031798 + param_1 + 0x34) < '\0') {
    iVar3 = FUN_0002aab0(param_1,param_3,(param_2[2] & 3) >> 1,param_3,param_3,param_4);
    if (iVar3 == -1) {
      uVar5 = 4;
    }
    else {
      if (-1 < (int)((uint)param_2[2] << 0x1d)) {
        if ((param_2[2] & 1) == 0) {
          FUN_00030ea2(param_1,0,0,param_2[1],0,0);
        }
        else {
          *(uint *)(param_1 * 4 + 0x50000700) = *(uint *)(param_1 * 4 + 0x50000700) & 0xfffffffd;
        }
        FUN_00032b5c(param_1);
      }
      if ((int)((uint)param_2[2] << 0x1e) < 0) {
        bVar2 = *param_2;
        iVar4 = DAT_0003179c + iVar3 * 4;
        *(uint *)(iVar4 + 0x510) = *(uint *)(iVar4 + 0x510) & DAT_000317a0;
        *(uint *)(iVar4 + 0x510) =
             (param_1 & 0x1f) << 8 | (bVar2 & 3) << 0x10 | *(uint *)(iVar4 + 0x510);
      }
      else {
        pbVar1 = (byte *)(iVar4 + iVar3 + 0x4c);
        *pbVar1 = *pbVar1 | *param_2 << 6;
      }
    }
  }
  else {
    uVar5 = 8;
  }
  return uVar5;
}



/* 000317a4  FUN_000317a4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_000317a4(uint param_1)

{
  return (_DAT_50000510 >> (param_1 & 0xff) & 1) != 0;
}



/* 000317b8  FUN_000317b8 */

void FUN_000317b8(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  FUN_000315f0();
  iVar2 = FUN_00032b90(param_1);
  if (iVar2 != 0) {
    iVar2 = FUN_0002aaf8(param_1);
    *(undefined4 *)(DAT_00031808 + iVar2 * 4 + 0x510) = 0;
  }
  iVar2 = FUN_00032b2c(param_1);
  if (iVar2 != 0) {
    FUN_00030f32(param_1);
    FUN_00032b40(param_1);
  }
  uVar1 = FUN_0002aaf8(param_1);
  FUN_0002aa94(uVar1);
  *(undefined1 *)(DAT_0003180c + param_1 + 0x34) = 0xff;
  return;
}



/* 00031810  FUN_00031810 */

undefined4 FUN_00031810(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  uint uVar5;
  
  iVar1 = DAT_00031878;
  if (*(char *)(DAT_00031878 + 0x5d) != '\0') {
    return 8;
  }
  uVar5 = 0;
  do {
    iVar3 = FUN_0003105a(uVar5);
    if (iVar3 != 0) {
      *(undefined1 *)(iVar1 + uVar5 + 0x34) = 0xff;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0x20);
  bVar4 = 0;
  do {
    FUN_0002aa94(bVar4);
    iVar3 = DAT_00031880;
    bVar4 = bVar4 + 1;
  } while (bVar4 < 0xd);
  *(undefined4 *)(iVar1 + 0x59) = 0;
  iVar2 = DAT_0003187c;
  *(undefined1 *)(iVar3 + 0x400) = 0xc0;
  *(undefined4 *)(iVar3 + 0xfa) = 0x40;
  FUN_000310b8(0x17c);
  *(int *)(iVar2 + 0x304) = iVar2 << 0x12;
  *(undefined1 *)(iVar1 + 0x5d) = 1;
  return 0;
}



/* 00031884  FUN_00031884 */

bool FUN_00031884(void)

{
  return *(char *)(DAT_00031894 + 0x5d) != '\0';
}



/* 00031898  FUN_00031898 */

undefined4 FUN_00031898(uint param_1)

{
  if (param_1 >> 0x1d == 1) {
    return 1;
  }
  return 0;
}



/* 000318a8  FUN_000318a8 */

undefined4 FUN_000318a8(uint param_1)

{
  if (param_1 >> 0x1d == 1) {
    return 1;
  }
  return 0;
}



/* 000318b8  FUN_000318b8 */

undefined4 FUN_000318b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  undefined4 *puVar1;
  uint local_10;
  
  local_10 = param_4;
  puVar1 = (undefined4 *)FUN_00032da4();
  if (puVar1 != (undefined4 *)0x0) {
    local_10 = local_10 & 0xffffff00;
    FUN_000297fc(&local_10);
    if (*(char *)(puVar1 + 1) != '\0') {
      FUN_00029844(local_10 & 0xff);
      return 0x11;
    }
    *puVar1 = param_2;
    *(undefined1 *)(puVar1 + 1) = 1;
    FUN_00029844(local_10 & 0xff);
  }
  return 0;
}



/* 000318f2  FUN_000318f2 */

void FUN_000318f2(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00032da4();
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
    *(undefined1 *)(puVar1 + 1) = 0;
  }
  return;
}



/* 00031904  FUN_00031904 */

undefined4 FUN_00031904(int *param_1,int param_2,int param_3)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  
  piVar7 = (int *)(DAT_000319d8 + (uint)*(byte *)(param_1 + 1) * 8);
  if ((char)piVar7[1] == '\0') {
    *piVar7 = param_3;
    FUN_0002ae18(param_1,param_2);
    *(undefined4 *)(*param_1 + 0x500) = 1;
    iVar5 = *param_1;
    bVar1 = *(byte *)(param_2 + 6);
    uVar2 = *(ushort *)(param_2 + 8);
    *(uint *)(iVar5 + 0x50c) = (uint)*(byte *)(param_2 + 5);
    *(uint *)(iVar5 + 0x504) = (uint)bVar1;
    *(uint *)(iVar5 + 0x508) = (uint)uVar2;
    *(uint *)(*param_1 + 0x510) = (uint)*(ushort *)(param_2 + 10);
    *(undefined4 *)(*param_1 + 0x200) = 0;
    *(undefined4 *)(*param_1 + 0x300) = 0;
    FUN_000310e6(*param_1,0x11c);
    FUN_000310e6(*param_1,0x110);
    FUN_000310e6(*param_1,0x114);
    FUN_000310e6(*param_1,0x104);
    if (*piVar7 != 0) {
      uVar6 = (*param_1 << 0xc) >> 0x18;
      cVar3 = *(char *)(param_2 + 4) << 5;
      if ((int)uVar6 < 0) {
        *(char *)((uVar6 & 0xf) + 0xe000ed14) = cVar3;
      }
      else {
        *(char *)(uVar6 + 0xe000e400) = cVar3;
      }
      uVar6 = (*param_1 << 0xc) >> 0x18;
      if (-1 < (int)uVar6) {
        *(int *)(&DAT_e000e100 + (uVar6 >> 5) * 4) = 1 << (uVar6 & 0x1f);
      }
    }
    *(undefined1 *)(piVar7 + 1) = 1;
    uVar4 = 0;
  }
  else {
    uVar4 = 8;
  }
  return uVar4;
}



/* 000319dc  FUN_000319dc */

bool FUN_000319dc(undefined4 *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_00031a08 + (uint)*(byte *)(param_1 + 1) * 8;
  cVar1 = *(char *)(iVar3 + 4);
  iVar2 = FUN_000310dc(*param_1,0x104);
  if (iVar2 != 0) {
    *(undefined1 *)(iVar3 + 4) = 1;
  }
  return iVar2 != 0 || cVar1 != '\x02';
}



/* 00031a0c  FUN_00031a0c */

int FUN_00031a0c(int *param_1,undefined4 param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  int *piVar4;
  undefined4 unaff_lr;
  
  piVar4 = (int *)(DAT_00031a78 + (uint)*(byte *)(param_1 + 1) * 8);
  FUN_000310f2(*param_1,0,param_2);
  FUN_000310f2(*param_1,1,param_2);
  uVar2 = param_3 & 1;
  *(uint *)(*param_1 + 0x514) = uVar2 + (param_3 >> 1);
  if ((param_4 & 1) == 0) {
    if ((int)(param_4 << 0x1e) < 0) {
      if (uVar2 == 0) {
        uVar1 = 4;
      }
      else {
        uVar1 = 8;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0x10;
  }
  *(undefined4 *)(*param_1 + 0x200) = uVar1;
  if (uVar2 == 0) {
    iVar3 = 8;
  }
  else {
    iVar3 = 0xc;
  }
  *(undefined1 *)(piVar4 + 1) = 2;
  *(char *)((int)piVar4 + 5) = (char)param_4;
  if (*piVar4 != 0) {
    uVar2 = 0x82;
    if ((int)(param_4 << 0x1d) < 0) {
      uVar2 = 0x92;
    }
    if ((int)(param_4 << 0x1c) < 0) {
      uVar2 = uVar2 | 0x20;
    }
    if ((int)(param_4 << 0x1b) < 0) {
      uVar2 = uVar2 & 0xffffff7f;
    }
    *(uint *)(*param_1 + 0x300) = uVar2;
  }
  FUN_000310e6(*param_1,0x104,param_4 & 0xff,iVar3,unaff_r4,unaff_r5,unaff_r6,unaff_lr);
  if ((int)(param_4 << 0x18) < 0) {
    return *param_1 + iVar3;
  }
  *(undefined4 *)(*param_1 + iVar3) = 1;
  return 0;
}



/* 00031a7c  FUN_00031a7c */

undefined4 FUN_00031a7c(int *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  *(undefined4 *)(*param_1 + 0x200) = 0;
  *(undefined4 *)(*param_1 + 4) = 1;
  iVar1 = FUN_000319dc(param_1);
  if (iVar1 == 0) {
    do {
      iVar1 = FUN_000319dc(param_1);
      if (iVar1 != 0) goto LAB_00031aa0;
    } while (param_2 != 0);
  }
  else {
LAB_00031aa0:
    uVar2 = 1;
  }
  return uVar2;
}



/* 00031aac  FUN_00031aac */

void FUN_00031aac(int *param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = DAT_00031ae8 + (uint)*(byte *)(param_1 + 1) * 8;
  uVar1 = (*param_1 << 0xc) >> 0x18;
  if (-1 < (int)uVar1) {
    *(int *)(&DAT_e000e180 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  *(undefined4 *)(*param_1 + 0x500) = 0;
  *(undefined1 *)(iVar2 + 4) = 0;
  return;
}



/* 00031aec  FUN_00031aec */

undefined4 FUN_00031aec(int param_1,byte *param_2)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  puVar3 = DAT_00031b90;
  iVar2 = DAT_00031b8c;
  if (*(char *)(DAT_00031b8c + 0x10) != '\0') {
    return 0x11;
  }
  if ((param_2[4] == 0) || (param_2[4] == 1)) {
    *DAT_00031b90 = 0;
  }
  iVar4 = iVar2 + param_1 * 2;
  if (*(char *)(iVar4 + 0x1c) == '\0') {
    pcVar1 = (char *)(iVar2 + 0x2d);
    *pcVar1 = *pcVar1 + '\x01';
  }
  *(byte *)(iVar4 + 0x1c) = param_2[7];
  *(byte *)(iVar4 + 0x1d) = param_2[8];
  *(uint *)(DAT_00031b94 + param_1 * 0x10 + 0x518) =
       *param_2 & 3 | (param_2[1] & 3) << 4 | (param_2[2] & 7) << 8 | (param_2[3] & 1) << 0xc |
       (param_2[4] & 7) << 0x10 | (param_2[5] & 1) << 0x14 | (param_2[6] & 1) << 0x18;
  FUN_000311c8(param_1,param_2[7],param_2[8]);
  if ((param_2[4] == 0) || (param_2[4] == 1)) {
    *puVar3 = 1;
  }
  return 0;
}



/* 00031b98  FUN_00031b98 */

undefined4 FUN_00031b98(int param_1)

{
  int iVar1;
  
  if (*(char *)(DAT_00031bd8 + 0x10) != '\0') {
    return 0x11;
  }
  iVar1 = DAT_00031bd8 + param_1 * 2;
  if (*(char *)(iVar1 + 0x1c) != '\0') {
    *(char *)(DAT_00031bd8 + 0x2d) = *(char *)(DAT_00031bd8 + 0x2d) + -1;
  }
  *(undefined1 *)(iVar1 + 0x1c) = 0;
  *(undefined1 *)(iVar1 + 0x1d) = 0;
  FUN_000311c8(param_1,0,0);
  FUN_00031c70(param_1,0xfffff800);
  return 0;
}



/* 00031bdc  FUN_00031bdc */

undefined4 FUN_00031bdc(byte *param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  
  puVar1 = DAT_00031c60;
  if (*(char *)(DAT_00031c60 + 0xb) == '\0') {
    puVar6 = DAT_00031c60 + 4;
    *DAT_00031c60 = param_2;
    puVar2 = DAT_00031c64;
    *DAT_00031c64 = (uint)*param_1;
    puVar2[1] = (uint)param_1[1];
    *(byte *)((int)puVar1 + 0x2e) = param_1[3];
    *(undefined1 *)(puVar1 + 0xb) = 1;
    *(undefined1 *)puVar6 = 0;
    *(undefined1 *)((int)puVar1 + 0x2d) = 0;
    puVar1[5] = 0;
    iVar3 = DAT_00031c68;
    *(undefined1 *)((int)puVar1 + 0x2f) = 0;
    *(undefined4 *)(iVar3 + 0x308) = 0x7fffffff;
    FUN_000311ec(0x104);
    FUN_000311ec(iVar3 >> 0x16);
    FUN_000311ec(0x114);
    iVar4 = DAT_00031c6c;
    *(byte *)(DAT_00031c6c + 0x400) = param_1[2] << 5;
    *(undefined4 *)(iVar4 + 0xf9) = 0x80;
    *(undefined4 *)(iVar3 + 0x304) = 2;
    if (*(char *)((int)puVar1 + 0x2e) != '\0') {
      *(undefined4 *)(iVar3 + 0x304) = 1;
    }
    DAT_00031c64[-0x3c] = 1;
    uVar5 = 0;
  }
  else {
    uVar5 = 8;
  }
  return uVar5;
}



/* 00031c70  FUN_00031c70 */

void FUN_00031c70(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar1 = DAT_00031ce8;
  *(uint *)(DAT_00031ce8 + param_1 * 0x10 + 0x51c) = param_2 & 0xffff | param_3 << 0x10;
  uVar3 = FUN_00031200(param_1,0);
  iVar2 = DAT_00031cec;
  uVar4 = 0x80000000 >> (param_1 * 2 + 1 & 0xff);
  if (param_2 == 0xfffff800) {
    *(uint *)(DAT_00031cec + 0x14) = *(uint *)(DAT_00031cec + 0x14) & ~uVar4;
    *(undefined4 *)(iVar1 + 0x308) = uVar3;
  }
  else {
    *(uint *)(DAT_00031cec + 0x14) = *(uint *)(DAT_00031cec + 0x14) | uVar4;
    *(undefined4 *)(iVar1 + 0x304) = uVar3;
  }
  uVar3 = FUN_00031200(param_1,1);
  uVar4 = 0x80000000 >> ((param_1 & 0x7f) << 1);
  if (param_3 == 0x7ff) {
    *(uint *)(iVar2 + 0x14) = *(uint *)(iVar2 + 0x14) & ~uVar4;
    *(undefined4 *)(iVar1 + 0x308) = uVar3;
  }
  else {
    *(uint *)(iVar2 + 0x14) = *(uint *)(iVar2 + 0x14) | uVar4;
    *(undefined4 *)(iVar1 + 0x304) = uVar3;
  }
  return;
}



/* 00031cf0  FUN_00031cf0 */

undefined4 FUN_00031cf0(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar1 = DAT_00031da8;
  if (*(char *)(DAT_00031da8 + 0x10) == '\0') {
    *(undefined1 *)(DAT_00031da8 + 0x10) = 1;
    puVar2 = DAT_00031dac;
    DAT_00031dac[0xc2] = 3;
    FUN_000311b8(param_2,1);
    if (1 < *(byte *)(iVar1 + 0x2d)) {
      uVar6 = 0;
      do {
        FUN_000311c8(uVar6 & 0xff,0);
        uVar6 = uVar6 + 1;
      } while (uVar6 < 8);
    }
    iVar4 = iVar1 + param_1 * 2;
    FUN_000311c8(param_1,*(undefined1 *)(iVar4 + 0x1c),*(undefined1 *)(iVar4 + 0x1d));
    *puVar2 = 1;
    DAT_00031dac[1] = 1;
    iVar4 = 10000;
    do {
      iVar5 = FUN_000311dc(0x104);
      if (iVar5 != 0) break;
      FUN_000315c0(0);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    FUN_000311ec(0x100);
    FUN_000311ec(0x104);
    if (1 < *(byte *)(iVar1 + 0x2d)) {
      uVar6 = 0;
      do {
        iVar4 = iVar1 + uVar6 * 2;
        FUN_000311c8(uVar6 & 0xff,*(undefined1 *)(iVar4 + 0x1c),*(undefined1 *)(iVar4 + 0x1d));
        uVar6 = uVar6 + 1;
      } while (uVar6 < 8);
    }
    if (*(char *)(iVar1 + 0x2e) == '\0') {
      uVar3 = 2;
    }
    else {
      uVar3 = 3;
    }
    puVar2[0xc1] = uVar3;
    uVar3 = 0;
    *(undefined1 *)(iVar1 + 0x10) = 0;
  }
  else {
    uVar3 = 0x11;
  }
  return uVar3;
}



/* 00031db0  FUN_00031db0 */

void FUN_00031db0(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_1;
  iVar2 = DAT_00031de4 + (uint)*(byte *)(param_1 + 1) * 0x34;
  *(undefined4 *)(iVar2 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x308) = DAT_00031de8;
  *(uint *)(iVar1 + 0x200) = *(uint *)(iVar1 + 0x200) & 0xffffe87f;
  *(undefined4 *)(iVar1 + 0x500) = 0;
  *(undefined1 *)(iVar2 + 0x2d) = 1;
  return;
}



/* 00031ef4  FUN_00031ef4 */

void FUN_00031ef4(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uStack_28;
  undefined1 local_27;
  undefined4 local_24;
  undefined4 local_1c;
  
  block_copy(&uStack_28,DAT_00031f20,0x14);
  local_27 = param_2;
  local_24 = param_4;
  local_1c = param_3;
  FUN_00031fcc(param_1,&uStack_28,0);
  return;
}



/* 00031f24  FUN_00031f24 */

void FUN_00031f24(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  undefined4 uVar1;
  undefined1 uStack_30;
  undefined1 local_2f;
  undefined4 local_2c;
  undefined4 local_24;
  
  clear_bytes(&uStack_30,0x14);
  if (param_5 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x20;
  }
  local_2f = param_2;
  local_2c = param_4;
  local_24 = param_3;
  FUN_00031fcc(param_1,&uStack_30,uVar1);
  return;
}



/* 00031fcc  FUN_00031fcc */

undefined4 FUN_00031fcc(int *param_1,char *param_2,uint param_3)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int *piVar8;
  undefined4 uVar9;
  int iVar10;
  
  iVar4 = *param_1;
  piVar8 = (int *)(DAT_00031ff0 + (uint)*(byte *)(param_1 + 1) * 0x34);
  uVar9 = 0;
  *(undefined1 *)((int)piVar8 + 0x2e) = 0;
  iVar10 = 8;
  iVar5 = FUN_000318a8(*(undefined4 *)(param_2 + 0xc));
  if (iVar5 == 0) {
    return 0x10;
  }
  *(undefined4 *)(iVar4 + 0x308) = DAT_00034288;
  if (*(char *)((int)piVar8 + 0x2f) != '\0') {
    *(int *)(iVar4 + 0x304) = piVar8[2];
    return 0x11;
  }
  if (((int)(param_3 << 0x1d) < 0) || ((int)(param_3 << 0x1b) < 0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  *(undefined1 *)((int)piVar8 + 0x2f) = uVar3;
  block_copy(piVar8 + 3,param_2,0x14);
  *(char *)(piVar8 + 0xc) = (char)((param_3 & 0x1f) >> 4);
  piVar8[8] = param_3;
  *(uint *)(iVar4 + 0x588) = (uint)(byte)param_2[1];
  FUN_0003157c(iVar4,0x104);
  FUN_0003157c(iVar4,0x124);
  FUN_0003157c(iVar4,0x160);
  FUN_0003157c(iVar4,0x148);
  *(uint *)(iVar4 + 0x550) = (uint)((param_3 & 1) != 0);
  *(uint *)(iVar4 + 0x540) = (uint)((int)(param_3 << 0x1e) < 0);
  cVar1 = *param_2;
  if (cVar1 == '\0') {
    uVar7 = *(undefined4 *)(param_2 + 4);
    *(undefined4 *)(iVar4 + 0x544) = *(undefined4 *)(param_2 + 0xc);
    *(undefined4 *)(iVar4 + 0x548) = uVar7;
    if (-1 < (int)(param_3 << 0x1a)) {
      uVar7 = 0x200;
      goto LAB_000341a0;
    }
    *(undefined4 *)(iVar4 + 0x200) = 0x100;
    iVar5 = 0x40000;
LAB_000341a6:
    piVar8[2] = iVar5;
  }
  else {
    if (cVar1 != '\x01') {
      if (cVar1 != '\x02') {
        if (cVar1 == '\x03') {
          iVar5 = FUN_000318a8(*(undefined4 *)(param_2 + 0x10));
          if (iVar5 == 0) {
            return 0x10;
          }
          *(undefined4 *)(iVar4 + 0x200) = 0x100;
          uVar7 = *(undefined4 *)(param_2 + 4);
          *(undefined4 *)(iVar4 + 0x544) = *(undefined4 *)(param_2 + 0xc);
          *(undefined4 *)(iVar4 + 0x548) = uVar7;
          FUN_0003157c(iVar4,0x150);
          *(undefined4 *)(iVar4 + 0x20) = 1;
          *(undefined4 *)(iVar4 + 8) = 1;
          do {
            iVar5 = FUN_00031572(iVar4,0x150);
          } while (iVar5 == 0);
          FUN_0003157c(iVar4,0x150);
          uVar7 = *(undefined4 *)(param_2 + 8);
          *(undefined4 *)(iVar4 + 0x544) = *(undefined4 *)(param_2 + 0x10);
          *(undefined4 *)(iVar4 + 0x548) = uVar7;
          piVar8[2] = 0x40000;
        }
        else {
          uVar9 = 7;
        }
        goto LAB_000340ba;
      }
      uVar7 = *(undefined4 *)(param_2 + 4);
      *(undefined4 *)(iVar4 + 0x544) = *(undefined4 *)(param_2 + 0xc);
      *(undefined4 *)(iVar4 + 0x548) = uVar7;
      iVar5 = FUN_000318a8(*(undefined4 *)(param_2 + 0x10));
      if (iVar5 == 0) {
        return 0x10;
      }
      uVar7 = *(undefined4 *)(param_2 + 8);
      *(undefined4 *)(iVar4 + 0x534) = *(undefined4 *)(param_2 + 0x10);
      *(undefined4 *)(iVar4 + 0x538) = uVar7;
      uVar7 = 0x1080;
LAB_000341a0:
      *(undefined4 *)(iVar4 + 0x200) = uVar7;
      iVar5 = 2;
      goto LAB_000341a6;
    }
    uVar7 = *(undefined4 *)(param_2 + 4);
    *(undefined4 *)(iVar4 + 0x534) = *(undefined4 *)(param_2 + 0xc);
    *(undefined4 *)(iVar4 + 0x538) = uVar7;
    *(undefined4 *)(iVar4 + 0x200) = 0x1000;
    piVar8[2] = 2;
    iVar10 = 0;
  }
  *(undefined4 *)(iVar4 + 0x20) = 1;
LAB_000340ba:
  if ((-1 < (int)(param_3 << 0x1c)) && (*param_2 != '\x03')) {
    *(undefined4 *)(iVar4 + iVar10) = 1;
  }
  if (*piVar8 == 0) {
    bVar2 = false;
LAB_000341d4:
    do {
      iVar5 = FUN_00031572(iVar4,0x148);
      if (iVar5 != 0) {
        bVar2 = true;
      }
      iVar5 = FUN_00031572(iVar4,0x104);
      if (iVar5 != 0) {
        FUN_0003157c(iVar4,0x104);
        bVar2 = true;
      }
      iVar5 = FUN_00031572(iVar4,0x124);
      if (iVar5 != 0) {
        FUN_0003157c(iVar4,0x124);
        iVar5 = FUN_00031572(iVar4,0x160);
        if (-1 < (int)((-iVar5 & *(uint *)(iVar4 + 0x200)) << 0x16)) {
          *(undefined4 *)(iVar4 + 0x20) = 1;
          *(undefined4 *)(iVar4 + 0x14) = 1;
          bVar2 = false;
        }
        if ((iVar5 != 0) && ((int)(*(uint *)(iVar4 + 0x200) << 0x17) < 0)) {
          FUN_0003157c(iVar4,0x148);
          bVar2 = false;
          goto LAB_000341d4;
        }
      }
    } while (!bVar2);
    uVar6 = *(uint *)(iVar4 + 0x4c4);
    *(uint *)(iVar4 + 0x4c4) = uVar6;
    *(undefined1 *)((int)piVar8 + 0x2f) = 0;
    if (uVar6 == 0) {
      if ((-1 < (int)(param_3 << 0x19)) && (iVar4 = FUN_00034b4c(iVar4,piVar8), iVar4 == 0)) {
        uVar9 = 3;
      }
    }
    else {
      uVar9 = 3;
      if ((uVar6 & 1) != 0) {
        uVar9 = 0x8200;
      }
      if ((int)(uVar6 << 0x1e) < 0) {
        uVar9 = 0x8201;
      }
      if ((int)(uVar6 << 0x1d) < 0) {
        uVar9 = 0x8202;
      }
    }
  }
  else {
    if ((int)(param_3 << 0x1d) < 0) {
      piVar8[2] = 0;
    }
    if (-1 < (int)(param_3 << 0x19)) {
      piVar8[2] = piVar8[2] | 2;
    }
    piVar8[2] = piVar8[2] | 0x200;
    *(int *)(iVar4 + 0x304) = piVar8[2];
  }
  return uVar9;
}



/* 00032004  FUN_00032004 */

undefined4 FUN_00032004(int *param_1,int param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  puVar5 = (undefined4 *)(DAT_000320cc + (uint)*(byte *)(param_1 + 1) * 0x2c);
  if (*(char *)((int)puVar5 + 0x2a) == '\0') {
    iVar3 = FUN_000318b8(*param_1,*(undefined4 *)(DAT_000320d0 + (uint)*(byte *)(param_1 + 1) * 4));
    if (iVar3 == 0) {
      FUN_00029878(param_1,param_2);
      puVar5[1] = param_3;
      *puVar5 = *(undefined4 *)(param_2 + 0x10);
      if (param_3 != 0) {
        cVar1 = *(char *)(param_2 + 0x1c);
        FUN_00031592(*param_1,0x11c);
        FUN_00031592(*param_1,0x144);
        *(undefined4 *)(*param_1 + 0x304) = DAT_000320d4;
        cVar1 = cVar1 << 5;
        uVar4 = (*param_1 << 0xc) >> 0x18;
        if ((int)uVar4 < 0) {
          *(char *)((uVar4 & 0xf) + 0xe000ed14) = cVar1;
        }
        else {
          *(char *)(uVar4 + 0xe000e400) = cVar1;
        }
        uVar4 = (*param_1 << 0xc) >> 0x18;
        if (-1 < (int)uVar4) {
          *(int *)(&DAT_e000e100 + (uVar4 >> 5) * 4) = 1 << (uVar4 & 0x1f);
        }
      }
      *(undefined4 *)(*param_1 + 0x500) = 4;
      uVar2 = 0;
      puVar5[6] = 0;
      puVar5[7] = 0;
      *(undefined1 *)((int)puVar5 + 0x29) = 0;
      puVar5[5] = 0;
      *(undefined1 *)((int)puVar5 + 0x2a) = 1;
    }
    else {
      uVar2 = 0x11;
    }
  }
  else {
    uVar2 = 8;
  }
  return uVar2;
}



/* 000321c4  FUN_000321c4 */

void FUN_000321c4(int *param_1)

{
  *(undefined4 *)(*param_1 + 0x308) = 0x204;
  *(undefined4 *)(*param_1 + 4) = 1;
  return;
}



/* 00032280  FUN_00032280 */

void FUN_00032280(int *param_1)

{
  int iVar1;
  
  iVar1 = DAT_000322ac + (uint)*(byte *)(param_1 + 1) * 0x2c;
  *(undefined1 *)(iVar1 + 0x28) = 1;
  *(undefined4 *)(*param_1 + 0xc) = 1;
  if (*(int *)(iVar1 + 4) == 0) {
    return;
  }
  FUN_000342ac(iVar1,*(undefined4 *)(iVar1 + 0x20));
  return;
}



/* 000322b0  FUN_000322b0 */

bool FUN_000322b0(int param_1)

{
  return *(int *)(DAT_000322cc + (uint)*(byte *)(param_1 + 4) * 0x2c + 0x14) != 0;
}



/* 000322d0  FUN_000322d0 */

void FUN_000322d0(int *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = DAT_00032388 + (uint)*(byte *)(param_1 + 1) * 0x2c;
  *(undefined4 *)(*param_1 + 0x500) = 0;
  if (*(int *)(iVar6 + 4) != 0) {
    *(undefined4 *)(*param_1 + 0x308) = DAT_0003238c;
    uVar1 = (*param_1 << 0xc) >> 0x18;
    if (-1 < (int)uVar1) {
      *(int *)(&DAT_e000e180 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
      DataSynchronizationBarrier(0xf);
      InstructionSynchronizationBarrier(0xf);
    }
  }
  iVar2 = *param_1;
  iVar3 = *(int *)(iVar2 + 0x50c);
  iVar7 = *(int *)(iVar2 + 0x514);
  iVar5 = *(int *)(iVar2 + 0x508);
  iVar4 = *(int *)(iVar2 + 0x510);
  *(undefined4 *)(iVar2 + 0x514) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x50c) = 0xffffffff;
  iVar2 = *param_1;
  *(undefined4 *)(iVar2 + 0x508) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x510) = 0xffffffff;
  if (iVar3 != -1) {
    FUN_00030f0e(iVar3);
  }
  if (iVar7 != -1) {
    FUN_00030f0e(iVar7);
  }
  if (iVar4 != -1) {
    FUN_00030f0e(iVar4);
  }
  if (iVar5 != -1) {
    FUN_00030f0e(iVar5);
  }
  FUN_000318f2(*param_1);
  *(undefined1 *)(iVar6 + 0x2a) = 0;
  *(undefined4 *)(iVar6 + 4) = 0;
  return;
}



/* 000323a0  FUN_000323a0 */

undefined4 FUN_000323a0(int *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar3 = (undefined4 *)(DAT_00032404 + (uint)*(byte *)(param_1 + 1) * 0x24);
  if (*(char *)(puVar3 + 8) == '\0') {
    iVar2 = FUN_000318b8(*param_1,*(undefined4 *)(DAT_00032408 + (uint)*(byte *)(param_1 + 1) * 4));
    if (iVar2 == 0) {
      FUN_00029900(param_1,param_2);
      puVar3[1] = param_3;
      *puVar3 = *(undefined4 *)(param_2 + 0x10);
      if (param_3 != 0) {
        FUN_0002c1f0(param_1,*(undefined1 *)(param_2 + 0x1c));
      }
      *(undefined4 *)(*param_1 + 0x500) = 8;
      uVar1 = 0;
      puVar3[6] = 0;
      puVar3[7] = 0;
      puVar3[5] = 0;
      *(undefined1 *)(puVar3 + 8) = 1;
    }
    else {
      uVar1 = 0x11;
    }
  }
  else {
    uVar1 = 8;
  }
  return uVar1;
}



/* 00032510  FUN_00032510 */

void FUN_00032510(int *param_1)

{
  if (*(int *)(DAT_00032538 + (uint)*(byte *)(param_1 + 1) * 0x24 + 0x1c) != 0) {
    *(uint *)(*param_1 + 0x200) = *(uint *)(*param_1 + 0x200) & 0xffffffdf;
  }
  *(undefined4 *)(*param_1 + 4) = 1;
  return;
}



/* 000325e8  FUN_000325e8 */

void FUN_000325e8(int *param_1)

{
  int iVar1;
  
  iVar1 = DAT_0003261c + (uint)*(byte *)(param_1 + 1) * 0x24;
  FUN_000315b4(*param_1,0x158);
  *(undefined4 *)(*param_1 + 0xc) = 1;
  iVar1 = *(int *)(iVar1 + 4);
  while (iVar1 == 0) {
    iVar1 = FUN_000315aa(*param_1,0x158);
  }
  return;
}



/* 00032620  FUN_00032620 */

bool FUN_00032620(int param_1)

{
  return *(int *)(DAT_00032638 + (uint)*(byte *)(param_1 + 4) * 0x24 + 0x14) != 0;
}



/* 0003263c  FUN_0003263c */

void FUN_0003263c(int *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = DAT_0003273c + (uint)*(byte *)(param_1 + 1) * 0x24;
  iVar4 = *param_1;
  if (*(int *)(iVar5 + 4) != 0) {
    *(undefined4 *)(iVar4 + 0x308) = DAT_00032740;
    uVar1 = (*param_1 << 0xc) >> 0x18;
    if (-1 < (int)uVar1) {
      *(int *)(&DAT_e000e180 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
      DataSynchronizationBarrier(0xf);
      InstructionSynchronizationBarrier(0xf);
    }
  }
  *(uint *)(iVar4 + 0x200) = *(uint *)(iVar4 + 0x200) & 0xffffffdf;
  if (*(int *)(iVar5 + 0x18) != 0) {
    FUN_000315b4(iVar4,0x144);
    *(undefined4 *)(iVar4 + 4) = 1;
  }
  FUN_000315b4(iVar4,0x158);
  *(undefined4 *)(iVar4 + 0xc) = 1;
  do {
    do {
      iVar2 = FUN_000315aa(iVar4,0x158);
    } while (iVar2 == 0);
  } while ((*(int *)(iVar5 + 0x18) != 0) && (iVar2 = FUN_000315aa(iVar4,0x144), iVar2 == 0));
  *(undefined4 *)(iVar4 + 0x500) = 0;
  iVar2 = *param_1;
  iVar3 = *(int *)(iVar2 + 0x50c);
  iVar8 = *(int *)(iVar2 + 0x514);
  iVar7 = *(int *)(iVar2 + 0x508);
  iVar6 = *(int *)(iVar2 + 0x510);
  *(undefined4 *)(iVar2 + 0x50c) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x514) = 0xffffffff;
  iVar2 = *param_1;
  *(undefined4 *)(iVar2 + 0x508) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x510) = 0xffffffff;
  if (iVar3 != -1) {
    FUN_00030f20(iVar3);
  }
  if (iVar8 != -1) {
    FUN_00030f20(iVar8);
  }
  if (iVar6 != -1) {
    FUN_00030f20(iVar6);
  }
  if (iVar7 != -1) {
    FUN_00030f20(iVar7);
  }
  FUN_000318f2(iVar4);
  *(undefined1 *)(iVar5 + 0x20) = 0;
  *(undefined4 *)(iVar5 + 4) = 0;
  return;
}



/* 00032744  FUN_00032744 */

undefined4 FUN_00032744(byte *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  uint local_10;
  
  local_10 = param_4 & 0xffffff00;
  FUN_000297fc(&local_10);
  iVar2 = DAT_00032780;
  bVar1 = *(byte *)(DAT_00032780 + 1);
  if (bVar1 < 8) {
    *param_1 = bVar1;
    *(byte *)(iVar2 + 1) = bVar1 + 1;
    *DAT_00032784 = *DAT_00032784 | 1 << (uint)bVar1;
    uVar3 = 0;
  }
  else {
    uVar3 = 4;
  }
  FUN_00029844(local_10 & 0xff);
  return uVar3;
}



/* 000327a0  FUN_000327a0 */

void FUN_000327a0(void)

{
  *DAT_000327b0 = 1;
  *DAT_000327b4 = 2;
  return;
}



/* 000327b8  FUN_000327b8 */

undefined4 FUN_000327b8(byte *param_1)

{
  uint uVar1;
  
  if (*DAT_000327ec == '\0') {
    *DAT_000327ec = '\x01';
    *DAT_000327f0 = (uint)*param_1;
    uVar1 = FUN_000263e4(*(uint *)(param_1 + 4) << 0xf,*(uint *)(param_1 + 4) >> 0x11,1000,0);
    DAT_000327f0[-2] = uVar1;
    return 0;
  }
  return 8;
}



/* 000327f4  FUN_000327f4 */

void FUN_000327f4(char *param_1)

{
  if (*param_1 == '\0') {
    software_interrupt(0x76);
    if (*(short *)(DAT_0003280c + 2) != 0) {
      FUN_00029390(*(short *)(DAT_0003280c + 2),0x3b);
      return;
    }
  }
  return;
}



/* 000328fc  FUN_000328fc */

int FUN_000328fc(int *param_1)

{
  int iVar1;
  
  if (((param_1 == (int *)0x0) || (*param_1 != DAT_00032918)) ||
     ((iVar1 = param_1[1] + DAT_0003291c, iVar1 != 0 && (iVar1 != 1)))) {
    iVar1 = 3;
  }
  return iVar1;
}



/* 00032920  FUN_00032920 */

void FUN_00032920(int param_1,int param_2)

{
  if (2 < *(byte *)(param_2 + 0x16)) {
    *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + *(short *)(param_2 + 6) + 3;
  }
  *(short *)(param_1 + 10) = (*(short *)(param_1 + 10) - *(short *)(param_2 + 6)) + -3;
  return;
}



/* 0003293c  FUN_0003293c */

void FUN_0003293c(int param_1,short *param_2,undefined1 *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  *param_2 = 2;
  iVar1 = DAT_000329a4;
  iVar3 = param_1 + 8;
  do {
    iVar2 = FUN_0002c09c(iVar3,param_1 + 0x1000);
    if (iVar2 == 0) {
      return;
    }
    iVar2 = FUN_0002c070(iVar3,param_1 + 0x1000);
    if (iVar2 == 0) {
      if (*(uint *)(iVar1 + 0x14) < *(uint *)(iVar3 + 8)) {
        *(uint *)(iVar1 + 0x14) = *(uint *)(iVar3 + 8);
      }
    }
    else {
      if (param_3 != (undefined1 *)0x0) {
        *param_3 = 1;
      }
      if (iVar2 == 2) {
        *param_2 = 0x400;
        return;
      }
    }
    *param_2 = *param_2 + *(short *)(iVar3 + 2) + 3;
    iVar3 = iVar3 + (uint)*(ushort *)(iVar3 + 2) * 4 + 0xc;
  } while( true );
}



/* 000329a8  FUN_000329a8 */

void FUN_000329a8(undefined4 param_1)

{
  FUN_00030dac(DAT_000329c0,param_1,DAT_000329bc,8,0);
  return;
}



/* 000329c4  FUN_000329c4 */

void FUN_000329c4(void)

{
  FUN_00030dac(DAT_000329e4,*DAT_000329dc,DAT_000329e0,8,0);
  return;
}



/* 000329e8  FUN_000329e8 */

byte FUN_000329e8(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  uint uVar9;
  int *piVar10;
  byte bVar11;
  uint uVar12;
  
  iVar3 = DAT_00032b0c;
  iVar2 = DAT_00032b08;
  bVar11 = 0;
  uVar9 = 0;
  uVar5 = 3;
  bVar1 = false;
  uVar12 = 0;
  do {
    piVar10 = (int *)(*(int *)(iVar2 + 0xc) + uVar12 * 0x1000);
    iVar6 = FUN_000328fc(piVar10);
    piVar8 = DAT_00032b14;
    if (iVar6 == 0) {
      *(undefined1 *)(iVar3 + uVar9 * 0x14) = 0;
      iVar6 = iVar3 + uVar9 * 0x14;
      *(int **)(iVar6 + 4) = piVar10;
      FUN_0003293c(piVar10,iVar6 + 8,iVar6 + 0x10);
      bVar11 = bVar11 | 2;
LAB_00032a48:
      uVar9 = uVar9 + 1 & 0xffff;
    }
    else if (iVar6 == 1) {
      if (bVar1) {
        *(undefined1 *)(iVar3 + uVar9 * 0x14) = 2;
        iVar6 = iVar3 + uVar9 * 0x14;
        *(int *)(iVar6 + 4) = *piVar8;
        *(undefined2 *)(iVar6 + 8) = 2;
        *(short *)(DAT_00032b0c + 0x2a) = (short)uVar9;
        uVar9 = uVar9 + 1 & 0xffff;
      }
      piVar8 = DAT_00032b14 + 1;
      *DAT_00032b14 = (int)piVar10;
      FUN_0003293c(piVar10,piVar8,0);
      if ((short)DAT_00032b14[1] == 2) {
        bVar4 = 4;
      }
      else {
        bVar4 = 8;
      }
      bVar11 = bVar11 | bVar4;
    }
    else if (iVar6 == 3) {
      if ((*piVar10 != -1) && (*piVar10 != DAT_00032b10)) {
LAB_00032a30:
        uVar5 = uVar5 - 1;
        *(int **)(iVar3 + uVar9 * 0x14 + 4) = piVar10;
        *(undefined1 *)(iVar3 + uVar9 * 0x14) = 3;
        goto LAB_00032a48;
      }
      uVar7 = 1;
      do {
        if (piVar10[uVar7] != -1) goto LAB_00032a30;
        uVar7 = uVar7 + 1;
      } while (uVar7 < 0x400);
      if (*DAT_00032b14 == 0) {
        *DAT_00032b14 = (int)piVar10;
        *(undefined2 *)(piVar8 + 1) = 2;
        bVar1 = true;
      }
      else {
        *(undefined1 *)(iVar3 + uVar9 * 0x14) = 2;
        iVar6 = iVar3 + uVar9 * 0x14;
        *(int **)(iVar6 + 4) = piVar10;
        *(undefined2 *)(iVar6 + 8) = 2;
        *(short *)(DAT_00032b0c + 0x2a) = (short)uVar9;
        uVar9 = uVar9 + 1 & 0xffff;
      }
      bVar11 = bVar11 | 1;
    }
    uVar12 = uVar12 + 1 & 0xffff;
    if (2 < uVar12) {
      if (uVar5 < 2) {
        bVar11 = 0;
      }
      return bVar11;
    }
  } while( true );
}



/* 00032b18  FUN_00032b18 */

undefined4 FUN_00032b18(int *param_1)

{
  if ((*param_1 == 1) || (*param_1 == 2)) {
    return 1;
  }
  return 0;
}



/* 00032b2c  FUN_00032b2c */

bool FUN_00032b2c(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00030996(param_1,DAT_00032b3c);
  return iVar1 != 0;
}



/* 00032b40  FUN_00032b40 */

void FUN_00032b40(uint param_1)

{
  *(byte *)(DAT_00032b58 + (param_1 >> 3)) =
       *(byte *)(DAT_00032b58 + (param_1 >> 3)) & ~(byte)(1 << (param_1 & 7));
  return;
}



/* 00032b5c  FUN_00032b5c */

void FUN_00032b5c(uint param_1)

{
  *(byte *)(DAT_00032b74 + (param_1 >> 3)) =
       *(byte *)(DAT_00032b74 + (param_1 >> 3)) | (byte)(1 << (param_1 & 7));
  return;
}



/* 00032b78  FUN_00032b78 */

undefined4 FUN_00032b78(int param_1)

{
  if (*(char *)(param_1 + DAT_00032b8c + 0x34) < '\b') {
    return 0;
  }
  return 1;
}



/* 00032b90  FUN_00032b90 */

undefined4 FUN_00032b90(int param_1)

{
  if (*(byte *)(param_1 + DAT_00032ba4 + 0x34) < 8) {
    return 1;
  }
  return 0;
}



/* 00032ba8  FUN_00032ba8 */

void FUN_00032ba8(undefined1 *param_1,undefined1 *param_2)

{
  undefined2 uVar1;
  
  if (param_2 == (undefined1 *)0x0) {
    FUN_00029390(0);
  }
  if (param_1 == (undefined1 *)0x0) {
    FUN_00029390(0);
  }
  *param_1 = *param_2;
  uVar1 = *(undefined2 *)(param_2 + 2);
  param_1[1] = (char)uVar1;
  param_1[2] = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_2 + 4);
  param_1[3] = (char)uVar1;
  param_1[4] = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_2 + 6);
  param_1[5] = (char)uVar1;
  param_1[6] = (char)((ushort)uVar1 >> 8);
  return;
}



/* 00032bdc  FUN_00032bdc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00032bdc(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  code *pcVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  iVar1 = DAT_00032c8c;
  do {
    uVar6 = 0;
    do {
      iVar2 = iVar1 + uVar6;
      if (*(char *)(iVar2 + 0x54) != -1) {
        uVar7 = *(byte *)(iVar2 + 0x54) & 0xffffff3f;
        iVar2 = FUN_00030996(uVar7,param_1);
        if (iVar2 != 0) {
          iVar2 = FUN_00032c90(uVar6);
          uVar8 = (*(uint *)(uVar7 * 4 + 0x50000700) & 0x3ffff) >> 0x10;
          if (uVar8 == 2) {
            uVar4 = 3;
          }
          else {
            uVar4 = 2;
          }
          FUN_00030ffe(uVar7,uVar4);
          _DAT_50000520 = 1 << uVar7;
          iVar3 = FUN_0002aaf8(uVar7);
          pcVar5 = *(code **)(iVar1 + iVar3 * 4);
          if (pcVar5 != (code *)0x0) {
            if (iVar2 == 3) {
LAB_00032c6c:
              (*pcVar5)(uVar7,iVar2);
            }
            else if (uVar8 == 2) {
              if (iVar2 == 1) goto LAB_00032c6c;
            }
            else if ((uVar8 == 3) && (iVar2 == 2)) goto LAB_00032c6c;
          }
        }
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < 5);
    FUN_00031020(0,1,param_1);
    if (*param_1 == 0) {
      return;
    }
  } while( true );
}



/* 00032c90  FUN_00032c90 */

byte FUN_00032c90(int param_1)

{
  return *(byte *)(param_1 + DAT_00032c9c + 0x54) >> 6;
}



/* 00032ca0  FUN_00032ca0 */

void FUN_00032ca0(void)

{
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 0;
  local_c = 0;
  FUN_0002fb5c(&local_10);
  FUN_0002d2e4(local_10,local_c);
  FUN_0002d4ac();
  FUN_0002d0a4();
  FUN_0002f9f8();
  return;
}



/* 00032cc4  power_blink_callback_14 */

void power_blink_callback_14(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 00032cca  power_blink_callback_10 */

void power_blink_callback_10(void)

{
  FUN_0002f750(0x1b);
  return;
}



/* 00032cd0  FUN_00032cd0 */

void FUN_00032cd0(void)

{
  int iVar1;
  
  FUN_00032cf8();
  iVar1 = timer_start(*(undefined4 *)(DAT_00032cf4 + 4),0x4000,0);
  if (iVar1 == 0) {
    return;
  }
  FUN_00029390();
  return;
}



/* 00032cf8  FUN_00032cf8 */

void FUN_00032cf8(void)

{
  timer_stop(*(undefined4 *)(DAT_00032d00 + 4));
  return;
}



/* 00032d04  FUN_00032d04 */

void FUN_00032d04(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 local_8;
  
  local_8 = in_r3;
  iVar1 = FUN_00031884();
  if ((iVar1 == 0) && (iVar1 = FUN_00031810(), iVar1 != 0)) {
    FUN_00029390();
  }
  local_8 = *DAT_00032d50;
  iVar1 = FUN_000316d8(0x1d,&local_8,DAT_00032d54);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_00031638(0x1d,1);
  iVar1 = FUN_000316d8(5,&local_8,DAT_00032d58);
  if (iVar1 != 0) {
    FUN_00029390();
  }
  FUN_00031638(5,1);
  return;
}



/* 00032d5c  power_off_callback_14 */

void power_off_callback_14(void)

{
  FUN_0002ee80();
  FUN_0002e1fc();
  FUN_0002f744(0x1b);
  post_pending_action(1);
  return;
}



/* 00032d78  power_off_callback_10 */

void power_off_callback_10(void)

{
  FUN_0002f750(0x1b);
  *(undefined1 *)(DAT_00032d8c + 7) = 0;
  return;
}



/* 00032d90  power_on_callback_14 */

void power_on_callback_14(void)

{
  *(undefined4 *)(DAT_00032d9c + 0x38) = *(undefined4 *)(DAT_00032d9c + 0x3c);
  apply_selected_light_mode();
  return;
}



/* 00032da0  power_on_callback_10 */

void power_on_callback_10(void)

{
  return;
}



/* 00032da4  FUN_00032da4 */

int FUN_00032da4(int param_1)

{
  if (param_1 == DAT_00032dc0) {
    return DAT_00032dc4;
  }
  if (param_1 == DAT_00032dc8) {
    return DAT_00032dc4 + 8;
  }
  return 0;
}



/* 00032dcc  FUN_00032dcc */

undefined4 FUN_00032dcc(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_000308aa(*DAT_00032de4,param_1);
  clear_bytes(uVar1,0x1c);
  return uVar1;
}



/* 00032de8  FUN_00032de8 */

void FUN_00032de8(undefined4 param_1)

{
  FUN_000308ec(*DAT_00032df4,param_1);
  return;
}



/* 00032df8  FUN_00032df8 */

void FUN_00032df8(void)

{
  FUN_000308c0(*DAT_00032e08,DAT_00032e04);
  return;
}



/* 00032f50  FUN_00032f50 */

/* WARNING: Removing unreachable block (ram,0x00030d7e) */
/* WARNING: Removing unreachable block (ram,0x00030d10) */
/* WARNING: Removing unreachable block (ram,0x00030d2e) */
/* WARNING: Removing unreachable block (ram,0x00030d32) */
/* WARNING: Removing unreachable block (ram,0x00030d76) */

uint FUN_00032f50(void)

{
  char cVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint extraout_r3;
  uint extraout_r3_00;
  uint extraout_r3_01;
  uint unaff_r4;
  undefined4 unaff_r5;
  uint uStack_18;
  uint uStack_14;
  uint uStack_10;
  undefined4 uStack_c;
  
  iVar4 = DAT_00032f70;
  uVar6 = FUN_00030942(DAT_00032f70 + 4);
  if ((uVar6 != 0) || (uVar6 = (uint)*(byte *)(iVar4 + 0x11), uVar6 != 0)) {
    return uVar6;
  }
  uVar6 = extraout_r3_01;
  do {
    piVar3 = DAT_00032ea4;
    iVar4 = DAT_00032ea0;
    uStack_18 = unaff_r4;
    uStack_14 = unaff_r5;
    if (*(char *)(DAT_00032ea0 + 8) == '\0') {
      iVar5 = FUN_000308d6(*DAT_00032ea8,DAT_00032ea4 + 1);
      *piVar3 = iVar5;
      uVar6 = extraout_r3_00;
      if (iVar5 == 0) {
        *(undefined4 *)(iVar4 + 4) = 0;
        return 0;
      }
    }
    *(undefined1 *)(iVar4 + 8) = 2;
    iVar5 = DAT_00030da4;
    iVar8 = *piVar3;
    if (*(char *)(iVar8 + 4) == '\0') {
      uVar6 = *(uint *)(iVar8 + 0x18);
      iVar8 = *(int *)(iVar8 + 0x10) + uVar6;
      software_interrupt(0x29);
    }
    else {
      if (*(char *)(iVar8 + 4) != '\x01') goto LAB_00032e76;
      iVar8 = *(int *)(iVar8 + 0xc) + *(int *)(iVar8 + 0x10);
      software_interrupt(0x28);
    }
    if (iVar8 != 0) {
      if (iVar8 == 0x11) {
        *(undefined1 *)(iVar4 + 8) = 1;
        return 0x11;
      }
LAB_00032e76:
      FUN_0002bae8(*piVar3,3);
      *(undefined1 *)(iVar4 + 8) = 0;
      *(undefined4 *)(iVar4 + 4) = 0;
      uVar6 = FUN_00032df8();
      return uVar6;
    }
    if (*(byte *)(iVar4 + 0x10) != 0) {
      return (uint)*(byte *)(iVar4 + 0x10);
    }
    uStack_10 = uStack_18;
    uStack_c = uStack_14;
    cVar1 = *(char *)(DAT_00030da4 + 8);
    if (cVar1 == '\0') {
      return 0;
    }
    if ((cVar1 != '\x01') && (cVar1 == '\x02')) {
      uVar6 = 0;
      iVar4 = *DAT_00030da8;
      *(undefined4 *)(DAT_00030da4 + 0xc) = 0;
      if (*(char *)(iVar4 + 4) == '\0') {
        uVar7 = *(int *)(iVar4 + 0x14) - *(int *)(iVar4 + 0x18);
        if (0xfff < uVar7) {
          uVar7 = 0x1000;
        }
        iVar8 = uVar7 + *(int *)(iVar4 + 0x18);
        *(int *)(iVar4 + 0x18) = iVar8;
        if (iVar8 == *(int *)(iVar4 + 0x14)) {
          *(undefined1 *)(iVar5 + 8) = 0;
          goto LAB_00030d94;
        }
      }
      else if ((*(char *)(iVar4 + 4) == '\x01') &&
              (iVar8 = *(int *)(iVar4 + 0x10) + 1, *(int *)(iVar4 + 0x10) = iVar8,
              iVar8 == *(int *)(iVar4 + 0x14))) {
        *(undefined1 *)(iVar5 + 8) = 0;
LAB_00030d94:
        FUN_0002bae8(iVar4,0);
        FUN_00032df8();
        uVar6 = extraout_r3;
      }
    }
    uStack_14 = uStack_10;
    pcVar2 = DAT_000313fc;
    if (*(char *)(iVar5 + 0x11) != '\0') {
      if (DAT_000314e4[2] == '\0') {
        return 8;
      }
      if (*DAT_000314e4 == '\0') {
        uVar6 = FUN_00031400();
        return uVar6;
      }
      uStack_10 = uStack_c;
      if (*DAT_000313fc == '\0') {
        return 8;
      }
      DAT_000313fc[2] = '\x01';
      uStack_18 = uVar6;
      iVar4 = FUN_000334ac();
      if (iVar4 != 0x11) {
        FUN_000334dc(2);
        uStack_18 = uStack_18 & 0xffffff00;
        uVar6 = FUN_000297fc(&uStack_18);
        software_interrupt(0x11);
        *pcVar2 = '\0';
        FUN_00029844(uStack_18 & 0xff);
        if (uVar6 != 0) {
          return uVar6;
        }
        pcVar2[2] = '\0';
        FUN_00033850();
        FUN_000334dc(3);
      }
      return 0;
    }
    unaff_r4 = uStack_10;
    unaff_r5 = uStack_c;
  } while( true );
}



/* 00032f74  FUN_00032f74 */

void FUN_00032f74(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 auStack_28 [4];
  int local_24;
  
  iVar4 = FUN_00030960(DAT_00032f8c,1);
  puVar2 = DAT_00032f4c;
  iVar1 = DAT_00032f48;
  if (iVar4 != 0) {
    return;
  }
  do {
    puVar3 = *(undefined1 **)(iVar1 + 4);
    if (puVar3 == (undefined1 *)0x0) {
      puVar3 = (undefined1 *)FUN_000308d6(*puVar2,DAT_00032f48 + 8);
      *(undefined1 **)(iVar1 + 4) = puVar3;
    }
    switch(*puVar3) {
    default:
      iVar4 = 0x860e;
      goto LAB_00032f04;
    case 1:
      iVar4 = FUN_0002c114(0);
      break;
    case 2:
    case 3:
      iVar4 = FUN_000349dc(0);
      break;
    case 4:
    case 5:
      iVar4 = FUN_0002afe0(0);
      break;
    case 6:
      iVar4 = FUN_0002be6c(0,puVar3);
    }
    if (iVar4 == 0) {
      return;
    }
LAB_00032f04:
    clear_bytes(auStack_28,0x14);
    if (iVar4 == 0x1d1d) {
      iVar4 = 0;
    }
    local_24 = iVar4;
    FUN_0002ba74(*(undefined4 *)(iVar1 + 4),auStack_28);
    FUN_0002bb3c(auStack_28);
    iVar4 = DAT_00032f48;
    *(undefined4 *)(iVar1 + 4) = 0;
    FUN_000308c0(*puVar2,iVar4 + 8);
    iVar4 = FUN_0003098a(DAT_00032f48 + 0xc,1);
    if (iVar4 == 0) {
      return;
    }
  } while( true );
}



/* 00032f90  radar_danger_callback_14 */

void radar_danger_callback_14(void)

{
  *(undefined4 *)(DAT_00032f9c + 0x38) = *(undefined4 *)(DAT_00032f9c + 0x3c);
  apply_selected_light_mode();
  return;
}



/* 00032fa0  radar_danger_callback_10 */

void radar_danger_callback_10(void)

{
  return;
}



/* 00032fa4  quantize_target_ranges */

void quantize_target_ranges(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar1 = DAT_00033020;
  iVar3 = DAT_0003301c;
  *(undefined4 *)(DAT_0003301c + 5) = 0;
  uVar2 = DAT_00033024;
  *(undefined4 *)(iVar3 + 9) = 0;
  iVar3 = DAT_0003301c + 5;
  for (uVar4 = 0; (int)uVar4 < *(int *)(param_1 + 4); uVar4 = uVar4 + 1 & 0xff) {
    iVar5 = param_1 + uVar4 * 8;
    if (*(int *)(iVar5 + 8) < iVar1) {
      *(undefined4 *)(iVar5 + 8) = uVar2;
    }
    uVar6 = VectorFloatToUnsigned(*(float *)(iVar5 + 8) / 3.125 + 0.5,3);
    *(byte *)(iVar3 + uVar4) = (byte)uVar6 & 0x3f;
  }
  if (1 < *(int *)(param_1 + 4)) {
    for (uVar4 = 0; (int)uVar4 < *(int *)(param_1 + 4) + -1; uVar4 = uVar4 + 1 & 0xff) {
      if (*(byte *)(iVar3 + uVar4 + 1) <= *(byte *)(iVar3 + uVar4)) {
        *(byte *)(iVar3 + uVar4 + 1) = *(byte *)(iVar3 + uVar4) + 1;
      }
    }
  }
  return;
}



/* 00033028  reconcile_target_history */

void reconcile_target_history(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint in_fpscr;
  float fVar7;
  float local_68;
  int local_64;
  float local_60 [18];
  
  iVar4 = DAT_000331f0;
  iVar6 = *(int *)(param_1 + 4);
  if (iVar6 < 1) {
    uVar1 = 0x1c;
    do {
      if (0 < *(int *)(DAT_000331f0 + uVar1 * 0x50 + 4)) {
        if (uVar1 < 0x28) goto LAB_0003306c;
        break;
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x28);
    clear_bytes(DAT_000331f0,0xcd0);
  }
  else {
LAB_0003306c:
    uVar1 = 0;
    uVar5 = 0;
    uVar2 = 0;
    do {
      uVar3 = *(uint *)(DAT_000331f0 + uVar2 * 0x50 + 4);
      if ((int)uVar5 <= (int)uVar3) {
        uVar5 = uVar3 & 0xff;
        uVar1 = uVar2;
      }
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x28);
    clear_bytes(&local_68,0x50);
    if (iVar6 < (int)uVar5) {
      block_copy(&local_68,iVar4 + uVar1 * 0x50,0x50);
      uVar2 = 0;
      while ((int)uVar2 < local_64) {
        fVar7 = (float)VectorUnsignedToFloat(0x28 - uVar1 & 0xff,(byte)(in_fpscr >> 0x16) & 3);
        local_60[uVar2 * 2] = local_60[uVar2 * 2] - local_60[uVar2 * 2 + 1] * 0.125 * fVar7;
        uVar2 = uVar2 + 1 & 0xff;
      }
      for (uVar1 = 0; (int)uVar1 < *(int *)(param_1 + 4); uVar1 = uVar1 + 1 & 0xff) {
        uVar2 = 0;
        iVar4 = param_1 + uVar1 * 8;
LAB_0003315e:
        if (local_64 <= (int)uVar2) {
          uVar5 = *(byte *)(param_1 + 4) - uVar1 & 0xff;
          for (uVar2 = 0; uVar2 < uVar5; uVar2 = uVar2 + 1 & 0xff) {
            iVar4 = param_1 + (uVar1 + uVar2) * 8;
            iVar6 = (local_64 - uVar5 & 0xff) + uVar2;
            local_60[iVar6 * 2] = *(float *)(iVar4 + 8);
            local_60[iVar6 * 2 + 1] = *(float *)(iVar4 + 0xc);
          }
          break;
        }
        fVar7 = *(float *)(iVar4 + 8);
        if (local_60[uVar2 * 2] <= fVar7) goto LAB_0003315a;
        if ((uVar2 != 0) &&
           (fVar7 = *(float *)(iVar4 + 8),
           fVar7 < (local_60[uVar2 * 2] + local_60[uVar2 * 2 + -2]) * 0.5)) {
          uVar2 = uVar2 - 1 & 0xff;
        }
        local_60[uVar2 * 2] = fVar7;
        local_60[uVar2 * 2 + 1] = *(float *)(iVar4 + 0xc);
      }
      uVar1 = 0;
      for (uVar2 = 0; ((int)uVar2 < local_64 && (0xbe000000 < (uint)local_60[uVar2 * 2]));
          uVar2 = uVar2 + 1 & 0xff) {
        uVar1 = uVar1 + 1 & 0xff;
      }
      if (uVar1 != 0) {
        for (uVar2 = 0; (int)uVar2 < (int)(local_64 - uVar1); uVar2 = uVar2 + 1 & 0xff) {
          local_60[uVar2 * 2] = local_60[(uVar2 + uVar1) * 2];
          local_60[uVar2 * 2 + 1] = local_60[(uVar2 + uVar1) * 2 + 1];
        }
        local_64 = local_64 - uVar1;
      }
      block_copy(param_1,&local_68,0x50);
    }
  }
  return;
LAB_0003315a:
  uVar2 = uVar2 + 1 & 0xff;
  goto LAB_0003315e;
}



/* 000331f4  radar_null_callback_14 */

void radar_null_callback_14(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0002f79c;
  uVar2 = 0;
  do {
    FUN_0002f744(*(undefined1 *)(iVar1 + uVar2));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return;
}



/* 000331f8  radar_null_callback_10 */

/* WARNING: Removing unreachable block (ram,0x000310b2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void radar_null_callback_10(void)

{
  _DAT_50000508 = 0x8000000;
  return;
}



/* 000331fe  FUN_000331fe */

undefined4 FUN_000331fe(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  block_copy(param_3,param_2,param_4);
  return 0;
}



/* 0003320c  FUN_0003320c */

undefined4 FUN_0003320c(short *param_1,short *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = DAT_00033298;
  if (*DAT_00033294 == '\0') {
    uVar4 = 0x8601;
  }
  else if ((param_3 == (undefined4 *)0x0) || (param_4 == (undefined4 *)0x0)) {
    uVar4 = 0x8604;
  }
  else {
    while (*(ushort *)(param_4 + 1) < 2) {
      if (*(char *)(iVar1 + (uint)*(ushort *)(param_4 + 1) * 0x14) == '\0') {
        while (iVar3 = FUN_0003333c(*(undefined2 *)(param_4 + 1),param_4), iVar3 != 0) {
          psVar2 = (short *)*param_4;
          if (((param_1 == (short *)0x0) || (psVar2[2] == *param_1)) &&
             ((param_2 == (short *)0x0 || (*psVar2 == *param_2)))) {
            *param_3 = *(undefined4 *)(psVar2 + 4);
            param_3[1] = *param_4;
            *(undefined2 *)(param_3 + 2) = *(undefined2 *)(DAT_00033298 + 0x30);
            return 0;
          }
        }
        *param_4 = 0;
      }
      *(short *)(param_4 + 1) = *(short *)(param_4 + 1) + 1;
    }
    uVar4 = 0x8609;
  }
  return uVar4;
}



/* 0003329c  FUN_0003329c */

undefined4 FUN_0003329c(int *param_1,ushort *param_2,undefined4 param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int local_18;
  
  iVar2 = DAT_00033334;
  uVar3 = param_1[1];
  if (((((uVar3 == 0) || (uVar3 < *(uint *)(DAT_00033338 + 0xc))) ||
       (*(uint *)(DAT_00033338 + 0x10) < uVar3)) ||
      ((local_18 = param_4, iVar4 = FUN_0002c368(), iVar4 == 0 ||
       ((short)param_1[2] != *(short *)(iVar2 + 8))))) ||
     (uVar3 = param_1[1], *param_1 != *(int *)(uVar3 + 8))) {
    *param_2 = 0;
    do {
      local_18 = 0;
      while (iVar4 = FUN_0003333c(*param_2,&local_18), iVar4 != 0) {
        if (*(int *)(local_18 + 8) == *param_1) {
          param_1[1] = local_18;
          *(undefined2 *)(param_1 + 2) = *(undefined2 *)(iVar2 + 8);
          return 1;
        }
      }
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
    } while ((ushort)(uVar1 + 1) < 2);
  }
  else {
    uVar5 = 0;
    do {
      uVar6 = *(uint *)(iVar2 + uVar5 * 0x14 + -0x24);
      if ((uVar6 < uVar3) && (uVar3 < uVar6 + 0x1000)) {
        *param_2 = (ushort)uVar5;
        return 1;
      }
      uVar5 = uVar5 + 1 & 0xffff;
    } while (uVar5 < 2);
  }
  return 0;
}



/* 0003333c  FUN_0003333c */

undefined4 FUN_0003333c(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(DAT_00033394 + param_1 * 0x14 + 4);
  iVar1 = *param_2;
  iVar3 = iVar2 + 0x1000;
  if (iVar1 == 0) {
    iVar1 = iVar2 + 8;
    goto LAB_00033382;
  }
  iVar1 = iVar1 + (uint)*(ushort *)(iVar1 + 2) * 4;
  do {
    iVar1 = iVar1 + 0xc;
LAB_00033382:
    while( true ) {
      iVar2 = FUN_0002c09c(iVar1,iVar3);
      if (iVar2 == 0) {
        return 0;
      }
      iVar2 = FUN_0002c070(iVar1,iVar3);
      if (iVar2 == 0) {
        *param_2 = iVar1;
        return 1;
      }
      if (iVar2 == 1) break;
      if (iVar2 == 2) {
        return 0;
      }
    }
    iVar1 = iVar1 + (uint)*(ushort *)(iVar1 + 2) * 4;
  } while( true );
}



/* 00033398  FUN_00033398 */

undefined4 FUN_00033398(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_00030dac(DAT_000333cc,param_1,DAT_000333c8,4,0);
  if (iVar1 == 0) {
    *(undefined1 *)(DAT_000333d0 + param_2 * 0x14 + 0x10) = 1;
    return 0;
  }
  return 0x860d;
}



/* 000333d8  FUN_000333d8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000333d8(void)

{
  int iVar1;
  
  iVar1 = DAT_00033414;
  _DAT_e000e180 = 0x20000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  *(undefined4 *)(DAT_00033414 + 0x348) = 0x10000;
  *(undefined4 *)(iVar1 + 0x308) = 0x10000;
  *(undefined4 *)(iVar1 + 4) = 1;
  FUN_000315e0(0x2f);
  *(undefined4 *)(iVar1 + 8) = 1;
  iVar1 = DAT_00033418;
  *(undefined4 *)(DAT_00033418 + 8) = 0;
  FUN_000315e0(0x2f);
  *(undefined1 *)(iVar1 + 2) = 0;
  return;
}



/* 0003341c  FUN_0003341c */

int FUN_0003341c(int param_1,int param_2)

{
  int iVar1;
  
  if (*(int *)(param_2 + 0x18) == 0) {
    FUN_00031592(param_1,0x108);
    return *(int *)(param_1 + 0x518);
  }
  FUN_00031592(param_1,0x108);
  *(char *)(*(int *)(param_2 + 0xc) + *(int *)(param_2 + 0x24)) =
       (char)*(undefined4 *)(param_1 + 0x518);
  iVar1 = *(int *)(param_2 + 0x24) + 1;
  *(int *)(param_2 + 0x24) = iVar1;
  return iVar1;
}



/* 0003344e  FUN_0003344e */

undefined8
FUN_0003344e(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = CONCAT31((int3)((uint)param_1 >> 8),1);
  local_14 = param_3;
  uStack_10 = param_2;
  uStack_c = param_4;
  (*(code *)param_1[1])(&local_18,*param_1);
  return CONCAT44(local_14,local_18);
}



/* 00033464  FUN_00033464 */

undefined8
FUN_00033464(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = CONCAT31((int3)((uint)param_1 >> 8),1);
  local_14 = param_3;
  uStack_10 = param_2;
  uStack_c = param_4;
  (*(code *)param_1[1])(&local_18,*param_1);
  return CONCAT44(local_14,local_18);
}



/* 0003347a  FUN_0003347a */

void FUN_0003347a(undefined4 *param_1)

{
  FUN_00031592(*param_1,0x124);
  FUN_00031592(*param_1,0x108);
  *(undefined4 *)*param_1 = 1;
  return;
}



/* 0003349c  FUN_0003349c */

void FUN_0003349c(void)

{
  if ((code *)*DAT_000334a8 == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000334a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_000334a8)();
  return;
}



/* 000334ac  FUN_000334ac */

longlong FUN_000334ac(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 *param_4)

{
  int iVar1;
  uint uStack_18;
  undefined4 uStack_14;
  undefined4 *local_10;
  
  uStack_18 = param_2;
  uStack_14 = param_3;
  local_10 = param_4;
  FUN_00031524(&uStack_18,DAT_000334d8);
  while( true ) {
    if (local_10 == (undefined4 *)0x0) {
      return (ulonglong)uStack_18 << 0x20;
    }
    iVar1 = (*(code *)*local_10)(param_1,local_10[1]);
    if (iVar1 == 0) break;
    FUN_00031552(&uStack_18);
  }
  return CONCAT44(uStack_18,0x11);
}



/* 000334dc  FUN_000334dc */

void FUN_000334dc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 *local_10;
  
  uStack_18 = param_2;
  uStack_14 = param_3;
  local_10 = param_4;
  FUN_00031524(&uStack_18,DAT_00033504);
  while (local_10 != (undefined4 *)0x0) {
    (*(code *)*local_10)(param_1,local_10[1]);
    FUN_00031552(&uStack_18);
  }
  return;
}



/* 00033508  FUN_00033508 */

void FUN_00033508(void)

{
  if (*(code **)(DAT_00033514 + 0x18) == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00033510. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(DAT_00033514 + 0x18))();
  return;
}



/* 00033518  FUN_00033518 */

void FUN_00033518(int param_1,byte *param_2)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  bVar1 = FUN_00030756();
  *param_2 = bVar1;
  *(char *)(iVar2 + 1) = *(char *)(iVar2 + 1) + '\x01';
  bVar1 = *param_2;
  if (bVar1 == 0x51) {
    FUN_000289d2(param_2 + 1,param_1 + 0x3c);
  }
  else if (bVar1 < 0x52) {
    if (bVar1 == 1) {
      FUN_0002912c(param_2 + 1,param_1 + 0x10);
    }
    else if (bVar1 == 0x30) {
      FUN_00029156(param_2 + 1,param_1 + 0x1e);
    }
    else if (bVar1 == 0x31) {
      FUN_000291ce(param_2 + 1,param_1 + 0x26);
    }
    else if (bVar1 == 0x50) {
      FUN_000289ae(param_2 + 1,param_1 + 0x36);
    }
  }
  else if (bVar1 == 0x52) {
    FUN_000289f0(param_2 + 1,param_1 + 0x44);
  }
  else if ((bVar1 != 0x55) && (bVar1 == 0x57)) {
    FUN_00028a14(param_2 + 1,param_1 + 0x50);
  }
                    /* WARNING: Could not recover jumptable at 0x000335b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 0xc))(param_1,*param_2);
  return;
}



/* 000335b4  FUN_000335b4 */

void FUN_000335b4(int param_1,undefined1 *param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = FUN_000307e8();
  iVar2 = DAT_00033658;
  *param_2 = (char)iVar3;
  if (iVar3 == 0x50) {
    FUN_000289ae(param_2 + 1,param_1 + 0x68);
  }
  else if (iVar3 < 0x51) {
    if (iVar3 == 1) {
      *(undefined1 *)(iVar2 + 1) = 0;
      FUN_00028b82(param_2 + 1,param_1 + 0xc);
    }
    else if (iVar3 == 2) {
      FUN_00028ba0(param_2 + 1,param_1 + 0x30);
    }
    else if (iVar3 == 0x12) {
      FUN_00028b46(param_2 + 1,param_1 + 0x38);
    }
  }
  else if (iVar3 == 0x51) {
    FUN_000289d2(param_2 + 1,param_1 + 0x70);
  }
  else if (iVar3 == 0x52) {
    FUN_000289f0(param_2 + 1,param_1 + 0x78);
  }
  else if (iVar3 == 0xff) {
    bVar1 = *(byte *)(iVar2 + 1);
    *(byte *)(iVar2 + 1) = bVar1 + 1;
    FUN_00028b82(param_2 + 1,(uint)bVar1 * 7 + param_1 + 0x13);
    *param_2 = 1;
  }
                    /* WARNING: Could not recover jumptable at 0x00033656. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 8))(param_1,iVar3);
  return;
}



/* 0003365c  FUN_0003365c */

undefined4 FUN_0003365c(int param_1,int param_2,ushort *param_3)

{
  ushort uVar1;
  short sVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined2 *puVar5;
  
  if (*(int *)(param_1 + 0x28) == 0) {
LAB_000336e0:
    uVar3 = 7;
  }
  else {
    for (uVar4 = 0; uVar4 < *(byte *)(param_1 + 0x2c); uVar4 = uVar4 + 1 & 0xff) {
      puVar5 = (undefined2 *)(*(int *)(param_1 + 0x28) + uVar4 * 0xc);
      if (0xfe < (ushort)puVar5[2] + 2) {
        return 0xc;
      }
      *(char *)(param_2 + (uint)*param_3) = (char)puVar5[2] + '\x03';
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      *(undefined1 *)(param_2 + (uint)(ushort)(uVar1 + 1)) = 0x16;
      uVar1 = *param_3;
      *param_3 = uVar1 + 1;
      sVar2 = FUN_000346ce(*puVar5,(uint)(ushort)(uVar1 + 1) + param_2);
      uVar1 = *param_3;
      *param_3 = sVar2 + uVar1;
      if (puVar5[2] != 0) {
        if (*(int *)(puVar5 + 4) == 0) goto LAB_000336e0;
        block_copy((uint)(ushort)(sVar2 + uVar1) + param_2);
        *param_3 = *param_3 + puVar5[2];
      }
    }
    uVar3 = 0;
  }
  return uVar3;
}



/* 00033786  FUN_00033786 */

void FUN_00033786(undefined4 param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  
  *param_2 = 0;
  switch(param_1) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 0x11;
    break;
  case 2:
    uVar1 = 0x21;
    break;
  case 3:
    uVar1 = 0x31;
    break;
  case 4:
    uVar1 = 0x12;
    break;
  case 5:
    uVar1 = 0x22;
    break;
  default:
    goto switchD_00033792_default;
  }
  *param_2 = uVar1;
switchD_00033792_default:
  return;
}



/* 000337b8  FUN_000337b8 */

void FUN_000337b8(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  
  pcVar2 = DAT_00033818;
  iVar4 = DAT_00033814;
  while (*(undefined4 **)(iVar4 + 8) != (undefined4 *)0x0) {
    iVar3 = (*(code *)**(undefined4 **)(iVar4 + 8))(*pcVar2);
    if (iVar3 == 0) {
      return;
    }
    FUN_00031552(DAT_00033814);
  }
  cVar1 = *pcVar2;
  if ((cVar1 == '\x03') || (cVar1 == '\x02')) {
    DataSynchronizationBarrier(0xf);
    *DAT_00033820 = *DAT_00033820 & 0x700 | DAT_00033824;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar4 = FUN_000314c0();
  if (iVar4 != 0) {
    software_interrupt(0x33);
  }
  *DAT_0003381c = 1;
  DataSynchronizationBarrier(0xf);
  do {
    WaitForEvent();
  } while( true );
}



/* 00033850  FUN_00033850 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00033850(void)

{
  int iVar1;
  
  iVar1 = FUN_000284d0(0x16);
  if (iVar1 == 0) {
    FUN_00029390(0x2001);
    return;
  }
  if (DAT_0003388c[2] == 0) {
    _DAT_e000e180 = 0x400000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    return;
  }
  *DAT_0003388c = *DAT_0003388c & 0xffbfffff;
  return;
}



/* 00033890  FUN_00033890 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00033890(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_000284d0(0x16);
  if (iVar1 == 0) {
    uVar3 = 0x2001;
  }
  else {
    uVar2 = (uint)(*(byte *)(DAT_000338e0 + 0x400) >> 5);
    if ((uVar2 < 8) && ((1 << uVar2 & 0xecU) != 0)) {
      if (DAT_000338e4[2] == 0) {
        _DAT_e000e100 = 0x400000;
        return;
      }
      *DAT_000338e4 = *DAT_000338e4 | 0x400000;
      return;
    }
    uVar3 = 0x2002;
  }
  FUN_00029390(uVar3);
  return;
}



/* 000338e8  FUN_000338e8 */

undefined8 FUN_000338e8(int param_1,uint param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_00026a98();
  if (((int)(0x7ff00000 - ((uint)((int)uVar1 != 0) | (uint)((ulonglong)uVar1 >> 0x20) & 0x7fffffff))
       < 0) && (-1 < (int)(0x7ff00000 - (param_2 & 0x7fffffff | (uint)(param_1 != 0))))) {
    FUN_000284f4(1);
  }
  return uVar1;
}



/* 000339a2  FUN_000339a2 */

void FUN_000339a2(undefined1 *param_1,undefined4 *param_2)

{
  if (param_2 == (undefined4 *)0x0) {
    FUN_00029390(0);
  }
  if (param_1 == (undefined1 *)0x0) {
    FUN_00029390(0);
  }
  *param_1 = *(undefined1 *)param_2;
  param_1[1] = (char)((ushort)*(undefined2 *)param_2 >> 8);
  param_1[2] = (char)((uint)*param_2 >> 0x10);
  param_1[3] = (char)((uint)*param_2 >> 0x18);
  param_1[4] = *(undefined1 *)(param_2 + 1);
  param_1[5] = *(undefined1 *)(param_2 + 2);
  param_1[6] = (char)((ushort)*(undefined2 *)(param_2 + 2) >> 8);
  param_1[7] = (char)((uint)param_2[2] >> 0x10);
  return;
}



/* 000339e4  FUN_000339e4 */

void FUN_000339e4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = DAT_00033b50;
  puVar2 = (undefined4 *)(DAT_00033b50 + -0x80);
  *(undefined4 *)(DAT_00033b50 + 0x7e) = *puVar2;
  *(undefined2 *)(iVar1 + 0x82) = *(undefined2 *)(iVar1 + -0x7c);
  *(undefined1 *)(iVar1 + 0x84) = *(undefined1 *)(iVar1 + -0x7a);
  if (*(byte *)(iVar1 + 0x7f) - 0x20 < 0xc) {
                    /* WARNING: Could not recover jumptable at 0x00033a22. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00033a22::switchdataD_00033a26 +
              (uint)*(byte *)(*(byte *)(iVar1 + 0x7f) + 0x33a06) * 2))(DAT_00033b54,8);
    return;
  }
  *(undefined1 *)(iVar1 + 0x85) = 6;
  FUN_0002f17c(DAT_00033b50 + 0x7e,8,puVar2,5,param_2,param_3,param_4);
  clear_bytes(DAT_00033b50 + -0x80,0xfe);
  return;
}



/* 00033b58  FUN_00033b58 */

void FUN_00033b58(undefined4 *param_1,int param_2)

{
  if (param_2 != 8) {
    FUN_00029390(0);
  }
                    /* WARNING: Could not recover jumptable at 0x00033b6e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*param_1)(param_1[1]);
  return;
}



/* 00033b88  FUN_00033b88 */

void FUN_00033b88(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  uint in_r3;
  uint *puVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint local_28;
  
  iVar1 = DAT_00033c04;
  uVar8 = *(undefined4 *)(DAT_00033c04 + 4);
  iVar7 = *(int *)(DAT_00033c04 + 8);
  local_28 = in_r3;
  iVar2 = FUN_0002b7a0(&local_28);
  if (iVar2 == 0) {
    iVar2 = FUN_0002c3a0(0);
    if (iVar2 == 0) goto LAB_00033bfc;
  }
  else {
    iVar2 = 0;
    puVar3 = *(uint **)(iVar1 + 4);
    uVar5 = local_28;
    puVar6 = (uint *)0x0;
    while (puVar4 = puVar3, puVar4 != (uint *)0x0) {
      uVar9 = *puVar4;
      if (uVar5 < uVar9) {
        *puVar4 = uVar9 - uVar5;
        break;
      }
      uVar5 = uVar5 - uVar9;
      iVar2 = iVar2 + uVar9;
      *puVar4 = 0;
      puVar3 = (uint *)puVar4[7];
      if (puVar4[3] != 0) {
        puVar4[1] = iVar7 + iVar2 & 0xffffff;
        puVar4[2] = puVar4[3];
        puVar4[7] = (uint)puVar6;
        puVar6 = puVar4;
      }
    }
    *(uint **)(iVar1 + 4) = puVar4;
    FUN_0002c3a0(puVar6);
  }
  FUN_0002ad6c(uVar8);
LAB_00033bfc:
  *(undefined1 *)(iVar1 + 3) = 0;
  return;
}



/* 00033c08  FUN_00033c08 */

void FUN_00033c08(uint *param_1)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  
  iVar1 = DAT_00033c40;
  puVar2 = *(uint **)(DAT_00033c40 + 4);
  if (puVar2 != (uint *)0x0) {
    uVar3 = *param_1;
    if (*puVar2 < uVar3) {
      puVar4 = puVar2;
      do {
        puVar5 = puVar2;
        uVar6 = *puVar5;
        if (uVar3 <= uVar6) {
          *puVar5 = uVar6 - uVar3;
          puVar2 = puVar5;
          puVar5 = puVar4;
          break;
        }
        puVar2 = (uint *)puVar5[7];
        uVar3 = uVar3 - uVar6;
        puVar4 = puVar5;
      } while (puVar2 != (uint *)0x0);
      *param_1 = uVar3;
      param_1[7] = (uint)puVar2;
      puVar5[7] = (uint)param_1;
      return;
    }
    *puVar2 = *puVar2 - uVar3;
    param_1[7] = (uint)puVar2;
  }
  *(uint **)(iVar1 + 4) = param_1;
  return;
}



/* 00033c44  FUN_00033c44 */

undefined4 FUN_00033c44(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  iVar1 = DAT_00033c9c;
  piVar6 = *(int **)(DAT_00033c9c + 4);
  piVar3 = piVar6;
  piVar5 = piVar6;
  while( true ) {
    piVar4 = piVar3;
    if (piVar4 == (int *)0x0) {
      return 0;
    }
    if (piVar4 == param_1) break;
    piVar3 = (int *)piVar4[7];
    piVar5 = piVar4;
  }
  if (piVar4 == (int *)0x0) {
    return 0;
  }
  if ((piVar5 == piVar4) && (iVar2 = piVar6[7], *(int *)(DAT_00033c9c + 4) = iVar2, iVar2 == 0)) {
    *(undefined4 *)(DAT_00033ca0 + 8) = 1;
    *(undefined4 *)(iVar1 + 8) = 0;
    *(undefined1 *)(iVar1 + 3) = 1;
    FUN_000315e0(0x2f);
  }
  iVar2 = *piVar4;
  piVar3 = (int *)piVar4[7];
  piVar5[7] = (int)piVar3;
  if (piVar3 != (int *)0x0) {
    *piVar3 = iVar2 + *piVar3;
  }
  if (piVar6 == *(int **)(iVar1 + 4)) {
    return 0;
  }
  return 1;
}



/* 00033d74  FUN_00033d74 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00033d74(byte *param_1)

{
  int iVar1;
  
  *(undefined4 *)(*(int *)param_1 * 4 + 0x50000700) = 0x60c;
  *(undefined4 *)(*(int *)(param_1 + 4) * 4 + 0x50000700) = 0x60c;
  FUN_00031078(*(undefined4 *)param_1);
  FUN_00031078(*(undefined4 *)(param_1 + 4));
  *(undefined4 *)(*(int *)param_1 * 4 + 0x50000700) = 0x60d;
  *(undefined4 *)(*(int *)(param_1 + 4) * 4 + 0x50000700) = 0x60d;
  FUN_000315d0(4);
  iVar1 = 0;
  do {
    if ((_DAT_50000510 >> (uint)param_1[4] & 1) != 0) {
      if (iVar1 == 0) {
        return;
      }
      break;
    }
    _DAT_5000050c = 1 << (uint)*param_1;
    FUN_000315d0(4);
    FUN_00031078(*(undefined4 *)param_1);
    FUN_000315d0(4);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 9);
  _DAT_5000050c = 1 << param_1[4];
  FUN_000315d0(4);
  FUN_00031078(*(undefined4 *)(param_1 + 4));
  return;
}



/* 00033e20  FUN_00033e20 */

undefined8 FUN_00033e20(undefined1 *param_1,int param_2)

{
  undefined4 local_18;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = CONCAT31((int3)((uint)param_1 >> 8),*param_1);
  local_14 = param_1[4];
  local_13 = param_1[5];
  local_12 = param_1[8];
  local_11 = param_1[0xc];
  local_10 = *(undefined4 *)(param_1 + 0x10);
  local_c = *(undefined4 *)(param_1 + 0x14);
  (**(code **)(DAT_00033e5c + -8 + param_2 * 4))
            (&local_18,*(undefined4 *)(DAT_00033e5c + param_2 * 4));
  return CONCAT17(local_11,CONCAT16(local_12,CONCAT15(local_13,CONCAT14(local_14,local_18))));
}



/* 0003428c  FUN_0003428c */

void FUN_0003428c(int param_1,int param_2)

{
  byte bVar1;
  
  FUN_00031592(param_1,0x11c);
  bVar1 = *(byte *)(*(int *)(param_2 + 8) + *(int *)(param_2 + 0x20));
  *(int *)(param_2 + 0x20) = *(int *)(param_2 + 0x20) + 1;
  *(uint *)(param_1 + 0x51c) = (uint)bVar1;
  return;
}



/* 000342ac  FUN_000342ac */

undefined8
FUN_000342ac(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_18 = (uint)param_1 & 0xffffff00;
  local_14 = param_1[2];
  param_1[5] = 0;
  local_10 = param_2;
  uStack_c = param_4;
  (*(code *)param_1[1])(&local_18,*param_1);
  return CONCAT44(local_14,local_18);
}



/* 000342c6  FUN_000342c6 */

undefined8
FUN_000342c6(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_18 = (uint)param_1 & 0xffffff00;
  local_14 = param_1[2];
  param_1[5] = 0;
  local_10 = param_2;
  uStack_c = param_4;
  (*(code *)param_1[1])(&local_18,*param_1);
  return CONCAT44(local_14,local_18);
}



/* 000342e0  receive_serial_byte */

void receive_serial_byte(undefined1 *param_1)

{
  ushort uVar1;
  char *pcVar2;
  uint uVar3;
  
  pcVar2 = DAT_00034300;
  if (*DAT_00034300 == '\0') {
    uVar1 = *(ushort *)(DAT_00034300 + 4);
    *(undefined1 *)(DAT_00034304 + (uint)uVar1) = *param_1;
    uVar3 = uVar1 + 1;
    *(short *)(pcVar2 + 4) = (short)uVar3;
    if ((uVar3 & 0xffff) < 0x100) {
      return;
    }
  }
  pcVar2[4] = '\0';
  pcVar2[5] = '\0';
  return;
}



/* 00034308  uart_dfu_off_callback_14 */

void uart_dfu_off_callback_14(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 0003430e  uart_dfu_off_callback_10 */

void uart_dfu_off_callback_10(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 00034314  uart_dfu_on_callback_14 */

void uart_dfu_on_callback_14(void)

{
  FUN_0002f744(0x1b);
  return;
}



/* 0003431a  uart_dfu_on_callback_10 */

void uart_dfu_on_callback_10(void)

{
  FUN_0002f750(0x1b);
  return;
}



/* 00034320  FUN_00034320 */

void FUN_00034320(char *param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_18;
  int local_14;
  
  iVar2 = DAT_000343bc;
  cVar1 = *param_1;
  local_18 = param_3;
  local_14 = param_4;
  if (cVar1 == '\0') {
    iVar4 = FUN_000293a6(DAT_000343c0 + 0x10,DAT_000343bc);
    if (iVar4 == 0) {
      FUN_00030c50(DAT_000343bc + 8,DAT_000343bc,1);
      return;
    }
    local_18 = CONCAT31(local_18._1_3_,3);
LAB_000343a6:
    (**(code **)(iVar2 + 4))(&local_18);
    return;
  }
  if (cVar1 != '\x01') {
    if (cVar1 != '\x02') {
      return;
    }
    local_18._1_3_ = (uint3)((uint)param_3 >> 8);
    local_18 = CONCAT31(local_18._1_3_,2);
    local_14 = *(int *)(param_1 + 0xc);
    FUN_00030c30(DAT_000343bc + 8,DAT_000343bc + 1,1);
    goto LAB_000343a6;
  }
  if (param_1[8] == '\0') goto LAB_00034360;
  iVar3 = FUN_000293dc(DAT_000343c0,**(undefined1 **)(param_1 + 4));
  iVar4 = DAT_000343c0;
  if (iVar3 == 0) {
    if (*(int *)(DAT_000343c0 + 0xc) != *(int *)(DAT_000343c0 + 8)) {
      local_18 = (uint)local_18._1_3_ << 8;
      goto LAB_0003437c;
    }
  }
  else {
    local_18 = CONCAT31(local_18._1_3_,1);
    local_14 = iVar3;
LAB_0003437c:
    (**(code **)(iVar2 + 4))(&local_18);
  }
  if ((uint)*(ushort *)(iVar4 + 4) < (uint)(*(int *)(iVar4 + 0xc) - *(int *)(iVar4 + 8))) {
    *(undefined1 *)(iVar2 + 2) = 1;
    return;
  }
LAB_00034360:
  FUN_00030c30(DAT_000343bc + 8,DAT_000343bc + 1,1);
  return;
}



/* 000343c4  FUN_000343c4 */

undefined8 FUN_000343c4(undefined1 *param_1,int param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined3 uStack_f;
  undefined4 local_c;
  
  local_18 = CONCAT31((int3)((uint)param_1 >> 8),*param_1);
  local_14 = *(undefined4 *)(param_1 + 4);
  _local_10 = CONCAT31((int3)((uint)param_3 >> 8),param_1[8]);
  local_c = *(undefined4 *)(param_1 + 0xc);
  (**(code **)(DAT_000343f0 + -4 + param_2 * 4))
            (&local_18,*(undefined4 *)(DAT_000343f0 + param_2 * 4));
  return CONCAT44(local_14,local_18);
}



/* 000343f4  uart_fifo_event */

void uart_fifo_event(char *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  uint local_10;
  
  piVar1 = DAT_00034428;
  local_10 = param_4 & 0xffffff00;
  if (*param_1 == '\0') {
    do {
      iVar2 = FUN_000296d0(&local_10);
      if (iVar2 == 0) {
        pcVar3 = (code *)*piVar1;
        if (pcVar3 == (code *)0x0) {
          return;
        }
        (*pcVar3)(&local_10,1);
        return;
      }
      FUN_0002fc28();
    } while (*piVar1 != 0);
  }
  return;
}



/* 0003442c  FUN_0003442c */

undefined4 *
FUN_0003442c(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *local_30;
  undefined4 *local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  local_30 = param_1;
  local_2c = param_2;
  local_28 = param_3;
  local_24 = param_4;
  iVar1 = FUN_0003159e(param_1,0x200);
  if ((iVar1 == 0) || (iVar1 = FUN_00031588(param_1,0x124), iVar1 == 0)) {
    iVar1 = FUN_0003159e(param_1,4);
    if ((iVar1 != 0) &&
       ((iVar1 = FUN_00031588(param_1,0x108), iVar1 != 0 &&
        (FUN_0003341c(param_1,param_2), param_2[6] == param_2[9])))) {
      if (param_2[7] == 0) {
        if (*(char *)((int)param_2 + 0x29) == '\0') {
          param_1[1] = 1;
        }
        param_1[0xc2] = 0x204;
        param_2[6] = 0;
        uVar4 = param_2[3];
        uVar3 = param_2[9];
      }
      else {
        uVar4 = param_2[3];
        uVar3 = param_2[9];
        param_2[6] = param_2[7];
        param_2[7] = 0;
        param_2[9] = 0;
        param_2[3] = param_2[4];
      }
      FUN_0003344e(param_2,uVar3,uVar4);
    }
  }
  else {
    FUN_00031592(param_1,0x124);
    param_1[0xc2] = 0x204;
    if (*(char *)((int)param_2 + 0x29) == '\0') {
      param_1[1] = 1;
    }
    local_30 = (undefined4 *)CONCAT31(local_30._1_3_,2);
    local_24 = param_1[0x120];
    param_1[0x120] = local_24;
    local_28 = param_2[6];
    local_2c = (undefined4 *)param_2[3];
    param_2[6] = 0;
    param_2[7] = 0;
    (*(code *)param_2[1])(&local_30,*param_2);
  }
  iVar1 = FUN_00031588(param_1,0x11c);
  if (iVar1 != 0) {
    if (((uint)param_2[8] < (uint)param_2[5]) && (*(char *)(param_2 + 10) == '\0')) {
      FUN_0003428c(param_1,param_2);
    }
    else {
      FUN_00031592(param_1,0x11c);
      if (param_2[5] != 0) {
        FUN_000342ac(param_2,param_2[5]);
      }
    }
  }
  iVar1 = FUN_00031588(param_1,0x144);
  if (iVar1 != 0) {
    FUN_00031592(param_1,0x144);
    if (*(char *)((int)param_2 + 0x29) != '\0') {
      *param_1 = 1;
    }
    if (param_2[6] != 0) {
      param_2[6] = 0;
      puVar2 = (undefined4 *)FUN_0003344e(param_2,param_2[9],param_2[3]);
      return puVar2;
    }
  }
  return local_30;
}



/* 00034558  FUN_00034558 */

void FUN_00034558(void)

{
  int iVar1;
  
  iVar1 = DAT_00034588;
  if (*(byte *)(DAT_00034588 + 2) - 0xab < 4) {
    FUN_0002e2a0(4,0);
  }
  else {
    FUN_0003020c(4);
  }
  FUN_0002cfb4(2);
  FUN_0002d9c4(10);
  *(undefined1 *)(iVar1 + 2) = 0xff;
  return;
}



/* 0003458c  FUN_0003458c */

undefined8 FUN_0003458c(undefined1 *param_1,int param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined3 uStack_f;
  undefined4 local_c;
  
  local_18 = CONCAT31((int3)((uint)param_1 >> 8),*param_1);
  local_14 = *(undefined4 *)(param_1 + 4);
  _local_10 = CONCAT31((int3)((uint)param_3 >> 8),param_1[8]);
  local_c = *(undefined4 *)(param_1 + 0xc);
  (**(code **)(DAT_000345b8 + -4 + param_2 * 4))
            (&local_18,*(undefined4 *)(DAT_000345b8 + param_2 * 4));
  return CONCAT44(local_14,local_18);
}



/* 000345bc  FUN_000345bc */

int FUN_000345bc(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  int local_28;
  undefined4 *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_28 = param_1;
  local_24 = param_2;
  local_20 = param_3;
  local_1c = param_4;
  iVar1 = FUN_000315aa(param_1,0x124);
  if (iVar1 == 0) {
    iVar1 = FUN_000315aa(param_1,0x110);
    if (iVar1 != 0) {
      FUN_000315b4(param_1,0x110);
      iVar1 = *(int *)(param_1 + 0x53c);
      if (param_2[6] == iVar1) {
        if (param_2[7] == 0) {
          param_2[6] = 0;
          uVar2 = param_2[3];
        }
        else {
          uVar2 = param_2[3];
          *(uint *)(param_1 + 0x200) = *(uint *)(param_1 + 0x200) & 0xffffffdf;
          param_2[6] = param_2[7];
          param_2[7] = 0;
          param_2[3] = param_2[4];
        }
        FUN_00033464(param_2,iVar1,uVar2);
      }
    }
  }
  else {
    FUN_000315b4(param_1,0x124);
    local_28 = CONCAT31(local_28._1_3_,2);
    local_1c = *(undefined4 *)(param_1 + 0x480);
    *(undefined4 *)(param_1 + 0x480) = local_1c;
    local_20 = *(undefined4 *)(param_1 + 0x53c);
    local_24 = (undefined4 *)param_2[3];
    param_2[6] = 0;
    param_2[7] = 0;
    (*(code *)param_2[1])(&local_28,*param_2);
  }
  iVar1 = FUN_000315aa(param_1,0x144);
  if ((iVar1 != 0) && (FUN_000315b4(param_1,0x144), param_2[6] != 0)) {
    param_2[6] = 0;
    param_2[7] = 0;
    FUN_00033464(param_2,*(undefined4 *)(param_1 + 0x53c),param_2[3]);
  }
  iVar1 = FUN_000315aa(param_1,0x120);
  if (iVar1 != 0) {
    FUN_000315b4(param_1,0x120);
    *(undefined4 *)(param_1 + 0xc) = 1;
    if (param_2[5] != 0) {
      FUN_000342c6(param_2,*(undefined4 *)(param_1 + 0x54c));
    }
  }
  iVar1 = FUN_000315aa(param_1,0x158);
  if ((iVar1 == 0) || (FUN_000315b4(param_1,0x158), param_2[5] == 0)) {
    return local_28;
  }
  iVar1 = FUN_000342c6(param_2,*(undefined4 *)(param_1 + 0x54c));
  return iVar1;
}



/* 000346ce  FUN_000346ce */

undefined4 FUN_000346ce(undefined4 param_1,undefined1 *param_2)

{
  *param_2 = (char)param_1;
  param_2[1] = (char)((uint)param_1 >> 8);
  return 2;
}



/* 000346d8  FUN_000346d8 */

uint FUN_000346d8(uint *param_1)

{
  return *param_1 & 0xffffff | (uint)*(byte *)((int)param_1 + 3) << 0x18;
}



/* 000346e2  FUN_000346e2 */

undefined4 FUN_000346e2(undefined4 param_1,undefined1 *param_2)

{
  *param_2 = (char)param_1;
  param_2[1] = (char)((uint)param_1 >> 8);
  param_2[2] = (char)((uint)param_1 >> 0x10);
  param_2[3] = (char)((uint)param_1 >> 0x18);
  return 4;
}



/* 000346f4  FUN_000346f4 */

undefined4 FUN_000346f4(void)

{
  clear_bytes(DAT_0003470c,0x14);
  FUN_00030874(*DAT_00034710);
  return 0;
}



/* 00034714  FUN_00034714 */

void FUN_00034714(short param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  undefined4 extraout_r2;
  uint local_18;
  
  local_18 = param_4;
  iVar2 = FUN_0002c1dc(param_1);
  iVar1 = DAT_00034778;
  if (iVar2 != 0) {
    if (*(byte *)(iVar2 + 8) < *(byte *)(DAT_00034778 + 0xc)) {
      software_interrupt(0x75);
      if (param_1 == 0) {
        *(char *)(iVar2 + 8) = *(char *)(iVar2 + 8) + '\x01';
      }
      else if (param_1 != 0x11) {
        FUN_00033508(param_1,iVar2 + 10,extraout_r2,local_18);
        return;
      }
    }
    else {
      *(undefined1 *)(iVar2 + 8) = 0;
      if (*(char *)(iVar1 + 0x10) != '\0') {
        software_interrupt(0x76);
        if ((param_1 != 0) && (param_1 != 8)) {
          FUN_00033508(param_1,0x3b);
        }
      }
      pcVar3 = *(code **)(iVar1 + 0x14);
      if (pcVar3 != (code *)0x0) {
        local_18 = CONCAT22(param_1,(short)local_18) & 0xffffff00;
        (*pcVar3)(&local_18);
        return;
      }
    }
  }
  return;
}



/* 0003477c  FUN_0003477c */

undefined4 FUN_0003477c(int param_1)

{
  if (((*(char *)(param_1 + 5) == '\0') || (*(char *)(param_1 + 0xf2) != '\0')) ||
     (*(char *)(param_1 + 0xf4) == '\0')) {
    return 0;
  }
  return 1;
}



/* 00034794  FUN_00034794 */

char * FUN_00034794(char *param_1)

{
  char *pcVar1;
  char cVar2;
  
  pcVar1 = DAT_000347c0;
  cVar2 = DAT_000347c0[1] + '\x01';
  if (DAT_000347c0[2] == cVar2) {
    cVar2 = '\0';
  }
  if (*DAT_000347c0 == cVar2) {
    return (char *)0x0;
  }
  *param_1 = cVar2;
  return pcVar1 + (uint)(byte)pcVar1[1] * 0x18 + 4;
}



/* 000347c4  FUN_000347c4 */

void FUN_000347c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  
  iVar1 = FUN_000347f4(param_1,param_2,2,param_4,param_5,param_6);
  if (iVar1 == 0) {
    FUN_000347f4(param_1,param_3,0x10,param_4,param_5,param_6);
  }
  return;
}



/* 000347f4  FUN_000347f4 */

undefined8
FUN_000347f4(ushort *param_1,undefined1 *param_2,uint param_3,int param_4,ushort *param_5,
            undefined1 *param_6)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  byte local_30 [4];
  undefined1 local_2c [4];
  
  bVar2 = false;
  uVar1 = *param_5;
  pbVar6 = param_2;
  for (iVar7 = 0; iVar7 < (int)(uint)*param_1; iVar7 = iVar7 + 1) {
    puVar4 = local_2c;
    software_interrupt(100);
    pbVar6 = local_30;
    if (puVar4 != (undefined1 *)0x0) goto LAB_00034886;
    local_30[0] = (byte)param_3;
    pbVar6 = local_30;
    if ((param_3 & 0xff) == param_3) {
      if (bVar2) {
        iVar5 = 0;
      }
      else {
        iVar5 = 2;
      }
      pbVar6 = (byte *)((uint)*param_5 + (param_3 & 0xff) + iVar5);
      if (param_6 < pbVar6) goto LAB_00034884;
      if (!bVar2) {
        uVar3 = *param_5 + 1;
        *param_5 = (ushort)uVar3;
        *(char *)(param_4 + (uVar3 & 0xffff)) = (char)param_2;
        *param_5 = *param_5 + 1;
        bVar2 = true;
      }
      puVar4 = local_2c;
      software_interrupt(100);
      pbVar6 = local_30;
      if (puVar4 != (undefined1 *)0x0) goto LAB_00034886;
      pbVar6 = (byte *)(param_3 & 0xff);
      *param_5 = *param_5 + (ushort)local_30[0];
    }
  }
  if (bVar2) {
    uVar3 = ((uint)*param_5 - (uint)uVar1) - 1 & 0xffff;
    if (0xff < uVar3) {
LAB_00034884:
      puVar4 = &HardFault;
      goto LAB_00034886;
    }
    *(char *)(param_4 + (uint)uVar1) = (char)uVar3;
  }
  puVar4 = (undefined1 *)0x0;
LAB_00034886:
  return CONCAT44(pbVar6,puVar4);
}



/* 00034898  FUN_00034898 */

undefined4
FUN_00034898(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uStack_28;
  
  puVar1 = DAT_000348e4;
  uStack_28 = param_4;
  puVar2 = (undefined4 *)FUN_000308aa(*DAT_000348e4,&uStack_28);
  if (puVar2 == (undefined4 *)0x0) {
    uVar3 = 4;
  }
  else {
    clear_bytes(puVar2,0x1c);
    *(undefined1 *)(puVar2 + 1) = 0;
    *puVar2 = param_1;
    puVar2[4] = param_2;
    puVar2[5] = param_4;
    puVar2[2] = param_5;
    puVar2[3] = param_3;
    FUN_000308ec(*puVar1,&uStack_28);
    FUN_00032f50();
    uVar3 = 0;
  }
  return uVar3;
}



/* 000349dc  FUN_000349dc */

int FUN_000349dc(int param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar3 = DAT_00034ac8;
  iVar6 = DAT_00034ac8 + (uint)*(ushort *)(param_2 + 0x14) * 0x14;
  if (param_1 != 0) {
    FUN_00032920(iVar6,param_2);
    return 0x8600;
  }
  iVar5 = 0;
  iVar7 = *(int *)(iVar6 + 4) + (uint)*(ushort *)(iVar6 + 8) * 4;
  puVar2 = (undefined4 *)(DAT_00034ac8 + -0xa8);
  switch(param_2[0x16]) {
  case '\x01':
    if (*param_2 == '\x03') {
      cVar1 = '\x05';
    }
    else {
      cVar1 = '\x06';
    }
    param_2[0x16] = cVar1;
    iVar3 = 4;
    pcVar4 = param_2 + 8;
    iVar7 = iVar7 + 4;
    break;
  case '\x02':
    if (*(int *)(param_2 + 0x10) == 0) {
      cVar1 = '\x01';
    }
    else {
      cVar1 = '\x03';
    }
    param_2[0x16] = cVar1;
    iVar3 = 4;
    pcVar4 = param_2 + 0xc;
    iVar7 = iVar7 + 8;
    break;
  case '\x03':
    param_2[0x16] = '\x01';
    iVar7 = iVar7 + 0xc;
    iVar3 = (uint)*(ushort *)(param_2 + 6) << 2;
    pcVar4 = *(char **)(param_2 + 0x10);
    break;
  case '\x04':
    *(undefined4 *)(DAT_00034ac8 + -0xa4) = 0;
    *puVar2 = *(undefined4 *)(param_2 + 0x18);
    iVar3 = FUN_0003329c(DAT_00034ac8 + -0xa8,DAT_00034acc);
    if (iVar3 == 0) {
      return 0x8609;
    }
  case '\0':
    param_2[0x16] = '\x02';
    iVar3 = 4;
    pcVar4 = param_2 + 4;
    break;
  case '\x05':
    param_2[0x16] = '\x06';
    iVar5 = FUN_00033398(*(undefined4 *)(iVar3 + -0xa4),*DAT_00034acc,iVar3,param_4,param_4);
    if (iVar5 == 0) {
      return 0;
    }
    goto LAB_00034abc;
  case '\x06':
    iVar5 = 0x1d1d;
    goto LAB_00034abc;
  default:
    iVar5 = 0x860e;
    goto LAB_00034abc;
  }
  iVar3 = FUN_00030dac(DAT_00034ad0,iVar7,pcVar4,iVar3,0);
  if (iVar3 != 0) {
    iVar5 = 0x860d;
LAB_00034abc:
    FUN_00032920(iVar6,param_2);
  }
  return iVar5;
}



/* 00034ad4  FUN_00034ad4 */

void FUN_00034ad4(short param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_00034ae8 + param_2 * 0x14;
  *(short *)(iVar1 + 10) = (*(short *)(iVar1 + 10) - param_1) + -3;
  return;
}



/* 00034aec  FUN_00034aec */

undefined4 FUN_00034aec(short param_1,undefined2 *param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_00034b48;
  uVar1 = param_1 + 3;
  if (0x3fe < uVar1) {
    return 0x8608;
  }
  uVar2 = 0;
  while ((*(char *)(DAT_00034b48 + uVar2 * 0x14) != '\0' ||
         (iVar4 = DAT_00034b48 + uVar2 * 0x14,
         0x400 < (ushort)(*(short *)(iVar4 + 8) + uVar1 + *(short *)(iVar4 + 10))))) {
    uVar2 = uVar2 + 1 & 0xffff;
    if (1 < uVar2) {
      return 0x8606;
    }
  }
  *param_2 = (short)uVar2;
  iVar3 = iVar3 + uVar2 * 0x14;
  *(ushort *)(iVar3 + 10) = *(short *)(iVar3 + 10) + uVar1;
  return 0;
}



/* 00034b4c  FUN_00034b4c */

undefined4 FUN_00034b4c(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  cVar1 = *(char *)(param_2 + 0xc);
  if (cVar1 == '\0') {
    iVar3 = *(int *)(param_1 + 0x54c);
LAB_00034b98:
    iVar2 = *(int *)(param_2 + 0x10);
  }
  else {
    if (cVar1 == '\x01') {
      iVar3 = *(int *)(param_1 + 0x53c);
      goto LAB_00034b98;
    }
    if (cVar1 == '\x02') {
      if (*(int *)(param_1 + 0x54c) != *(int *)(param_2 + 0x10)) goto LAB_00034b9e;
      iVar3 = *(int *)(param_1 + 0x53c);
    }
    else {
      if (cVar1 != '\x03') {
        return 1;
      }
      if ((*(int *)(param_2 + 8) << 0xd < 0) &&
         (*(int *)(param_1 + 0x54c) != *(int *)(param_2 + 0x10))) goto LAB_00034b9e;
      if (*(int *)(param_2 + 8) << 0xd < 0) {
        return 1;
      }
      iVar3 = *(int *)(param_1 + 0x54c);
    }
    iVar2 = *(int *)(param_2 + 0x14);
  }
  if (iVar3 == iVar2) {
    return 1;
  }
LAB_00034b9e:
  *(undefined4 *)(param_1 + 0x500) = 0;
  *(undefined4 *)(param_1 + 0x500) = 6;
  return 0;
}



/* 00034c10  FUN_00034c10 */

void FUN_00034c10(uint param_1)

{
  bool bVar1;
  
  do {
    bVar1 = 2 < param_1;
    param_1 = param_1 - 3;
  } while (bVar1 && param_1 != 0);
  return;
}



/* 00035100  FUN_00035100 */

void FUN_00035100(uint param_1)

{
  bool bVar1;
  
  do {
    bVar1 = 2 < param_1;
    param_1 = param_1 - 3;
  } while (bVar1 && param_1 != 0);
  return;
}


