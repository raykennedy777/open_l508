/* Ghidra pseudocode for Magene L508 AT32F403A radar DSP v0.112 (ea64fb9). */

/* 08005184  FUN_08005184 */

void FUN_08005184(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  int iVar2;
  undefined4 *puVar3;
  
  iVar1 = DAT_080051b0;
  puVar3 = (undefined4 *)((int)&DAT_080051b0 + DAT_080051b0);
  iVar2 = DAT_080051b0 + 0x80051af;
  if (puVar3 == (undefined4 *)((int)&DAT_080051b0 + DAT_080051b4)) {
    FUN_080052fc();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(iVar1 + 0x80051bc);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(iVar2 - (int)UNRECOVERED_JUMPTABLE);
  }
                    /* WARNING: Could not recover jumptable at 0x080051ae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (*puVar3,*(undefined4 *)((int)&DAT_080051b4 + iVar1),*(undefined4 *)(iVar1 + 0x80051b8))
  ;
  return;
}



/* 08005230  FUN_08005230 */

void FUN_08005230(int param_1,int param_2,int param_3)

{
  ushort *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  
  if (param_2 + 1U < 2) {
    return;
  }
  puVar1 = (ushort *)(param_3 + 2);
  uVar3 = param_2 + 1U >> 2;
  do {
    puVar7 = (undefined4 *)((uint)puVar1[2] + param_1);
    puVar8 = (undefined4 *)((uint)puVar1[1] + param_1);
    puVar2 = (undefined4 *)((uint)*puVar1 + param_1);
    puVar9 = (undefined4 *)((uint)puVar1[-1] + param_1);
    uVar6 = *puVar8;
    uVar5 = *puVar2;
    uVar4 = *puVar9;
    *puVar8 = *puVar7;
    *puVar7 = uVar6;
    *puVar9 = uVar5;
    *puVar2 = uVar4;
    uVar6 = puVar8[1];
    uVar5 = puVar2[1];
    uVar4 = puVar9[1];
    puVar8[1] = puVar7[1];
    puVar7[1] = uVar6;
    puVar9[1] = uVar5;
    puVar2[1] = uVar4;
    puVar1 = puVar1 + 4;
    uVar3 = uVar3 - 1;
  } while (uVar3 != 0);
  return;
}



/* 080052f0  FUN_080052f0 */

undefined8 FUN_080052f0(undefined4 param_1,undefined4 param_2)

{
  FUN_08011cda();
  return CONCAT44(param_2,param_1);
}



/* 080052f8  FUN_080052f8 */

void FUN_080052f8(void)

{
  return;
}



/* 080052fc  FUN_080052fc */

/* WARNING: This function may have set the stack pointer */

void FUN_080052fc(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined8 uVar2;
  
  uVar1 = FUN_080077a4();
  FUN_080052f0(uVar1,extraout_r2);
  FUN_0800dc42();
  uVar2 = FUN_080077ee();
  FUN_080052f8();
  FUN_08007800((int)uVar2,(int)((ulonglong)uVar2 >> 0x20));
  (*DAT_08005360)();
  (*DAT_08005364)();
                    /* WARNING: Could not recover jumptable at 0x0800533c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_08005368)();
  return;
}



/* 0800531c  Reset_Handler */

/* WARNING: This function may have set the stack pointer */

void Reset_Handler(void)

{
  (*DAT_08005360)();
  (*DAT_08005364)();
                    /* WARNING: Could not recover jumptable at 0x0800533c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_08005368)();
  return;
}



/* 08005354  FUN_08005354 */

undefined8 FUN_08005354(void)

{
  return CONCAT44(DAT_08005370,DAT_0800536c);
}



/* 0800537c  FUN_0800537c */

void FUN_0800537c(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,uint param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  for (uVar5 = param_4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    uVar9 = param_1[1];
    uVar8 = param_2[1];
    uVar1 = FUN_08011c3c(*param_1,*param_2);
    uVar2 = param_1[2];
    uVar7 = param_2[2];
    uVar8 = FUN_08011c3c(uVar9,uVar8);
    uVar10 = param_1[3];
    *param_3 = uVar1;
    uVar9 = param_2[3];
    uVar1 = FUN_08011c3c(uVar2,uVar7);
    param_3[1] = uVar8;
    uVar2 = FUN_08011c3c(uVar10,uVar9);
    param_3[2] = uVar1;
    param_3[3] = uVar2;
    param_3 = param_3 + 4;
    param_2 = param_2 + 4;
    param_1 = param_1 + 4;
  }
  uVar5 = param_4 & 3;
  if (uVar5 == 0) {
    return;
  }
  if (0x7fffffff < uVar5) {
    do {
      uVar1 = FUN_08011c3c(*param_1,*param_2);
      param_2 = param_2 + 1;
      *param_3 = uVar1;
      uVar5 = uVar5 - 1;
      param_1 = param_1 + 1;
      param_3 = param_3 + 1;
    } while (uVar5 != 0);
    return;
  }
  if (uVar5 == 0) {
    return;
  }
  puVar3 = param_3 + -1;
  puVar4 = param_2 + -1;
  puVar6 = param_1 + -1;
  if ((param_4 & 1) != 0) {
    uVar1 = FUN_08011c3c(*param_1,*param_2);
    *param_3 = uVar1;
    puVar3 = param_3;
    puVar4 = param_2;
    puVar6 = param_1;
  }
  uVar5 = uVar5 >> 1;
  if (uVar5 == 0) {
    return;
  }
  do {
    uVar1 = FUN_08011c3c(puVar6[1],puVar4[1]);
    puVar3[1] = uVar1;
    puVar4 = puVar4 + 2;
    puVar6 = puVar6 + 2;
    uVar1 = FUN_08011c3c(*puVar6,*puVar4);
    puVar3 = puVar3 + 2;
    *puVar3 = uVar1;
    uVar5 = uVar5 - 1;
  } while (uVar5 != 0);
  return;
}



/* 08005468  FUN_08005468 */

void FUN_08005468(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  for (uVar6 = param_3 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    uVar4 = *param_1;
    uVar1 = FUN_08011c3c(param_1[1],param_1[1]);
    uVar4 = FUN_08011c3c(uVar4);
    uVar2 = FUN_08011bfe(uVar4,uVar1);
    if (uVar2 < 0x80800000) {
      uVar1 = FUN_0800f9d0();
      *param_2 = uVar1;
    }
    else {
      *param_2 = 0;
    }
    uVar4 = param_1[2];
    uVar1 = FUN_08011c3c(param_1[3],param_1[3]);
    uVar4 = FUN_08011c3c(uVar4);
    uVar2 = FUN_08011bfe(uVar4,uVar1);
    if (uVar2 < 0x80800000) {
      uVar1 = FUN_0800f9d0();
      param_2[1] = uVar1;
    }
    else {
      param_2[1] = 0;
    }
    uVar4 = param_1[4];
    uVar1 = FUN_08011c3c(param_1[5],param_1[5]);
    uVar4 = FUN_08011c3c(uVar4);
    uVar2 = FUN_08011bfe(uVar4,uVar1);
    puVar5 = param_2 + 3;
    if (uVar2 < 0x80800000) {
      uVar1 = FUN_0800f9d0();
      param_2[2] = uVar1;
    }
    else {
      param_2[2] = 0;
    }
    puVar3 = param_1 + 7;
    uVar4 = param_1[6];
    param_1 = param_1 + 8;
    uVar1 = FUN_08011c3c(*puVar3,*puVar3);
    uVar4 = FUN_08011c3c(uVar4);
    uVar2 = FUN_08011bfe(uVar4,uVar1);
    param_2 = param_2 + 4;
    if (uVar2 < 0x80800000) {
      uVar1 = FUN_0800f9d0();
      *puVar5 = uVar1;
    }
    else {
      *puVar5 = 0;
    }
  }
  param_3 = param_3 & 3;
  if (param_3 == 0) {
    return;
  }
  do {
    puVar5 = param_1 + 1;
    uVar4 = *param_1;
    param_1 = param_1 + 2;
    uVar1 = FUN_08011c3c(*puVar5,*puVar5);
    uVar4 = FUN_08011c3c(uVar4);
    uVar6 = FUN_08011bfe(uVar4,uVar1);
    if (uVar6 < 0x80800000) {
      uVar1 = FUN_0800f9d0();
      *param_2 = uVar1;
    }
    else {
      *param_2 = 0;
    }
    param_3 = param_3 - 1;
    param_2 = param_2 + 1;
  } while (param_3 != 0);
  return;
}



/* 08005590  FUN_08005590 */

void FUN_08005590(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,uint param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  
  for (uVar6 = param_4 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    uVar4 = param_1[1];
    uVar9 = *param_2;
    uVar7 = param_1[2];
    uVar1 = FUN_08011c3c(*param_1,uVar9);
    uVar11 = param_1[3];
    uVar4 = FUN_08011c3c(uVar4,uVar9);
    uVar9 = param_2[1];
    uVar10 = param_1[4];
    uVar7 = FUN_08011c3c(uVar7,uVar9);
    uVar2 = param_1[5];
    uVar8 = param_2[2];
    uVar9 = FUN_08011c3c(uVar11,uVar9);
    uVar11 = param_1[6];
    uVar10 = FUN_08011c3c(uVar10,uVar8);
    uVar3 = param_1[7];
    uVar2 = FUN_08011c3c(uVar2,uVar8);
    uVar8 = param_2[3];
    *param_3 = uVar1;
    uVar1 = FUN_08011c3c(uVar11,uVar8);
    param_3[1] = uVar4;
    uVar4 = FUN_08011c3c(uVar3,uVar8);
    param_3[2] = uVar7;
    param_3[3] = uVar9;
    param_3[6] = uVar1;
    param_3[7] = uVar4;
    param_3[4] = uVar10;
    param_3[5] = uVar2;
    param_3 = param_3 + 8;
    param_1 = param_1 + 8;
    param_2 = param_2 + 4;
  }
  param_4 = param_4 & 3;
  if (param_4 == 0) {
    return;
  }
  if (0x7fffffff < param_4) {
    do {
      uVar4 = *param_2;
      uVar1 = FUN_08011c3c(*param_1,uVar4);
      puVar5 = param_3 + 1;
      *param_3 = uVar1;
      uVar1 = FUN_08011c3c(param_1[1],uVar4);
      param_1 = param_1 + 2;
      param_3 = param_3 + 2;
      *puVar5 = uVar1;
      param_4 = param_4 - 1;
      param_2 = param_2 + 1;
    } while (param_4 != 0);
    return;
  }
  if (param_4 == 0) {
    return;
  }
  do {
    uVar4 = *param_2;
    uVar1 = FUN_08011c3c(*param_1,uVar4);
    *param_3 = uVar1;
    uVar1 = FUN_08011c3c(param_1[1],uVar4);
    param_3[1] = uVar1;
    param_3 = param_3 + 2;
    param_1 = param_1 + 2;
    param_4 = param_4 - 1;
    param_2 = param_2 + 1;
  } while (param_4 != 0);
  return;
}



/* 080056b0  FUN_080056b0 */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_080056b0(undefined4 *param_1,uint param_2,undefined4 *param_3,uint param_4,
                 undefined4 *param_5)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  uint uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 *local_84;
  undefined4 local_74;
  undefined4 *local_6c;
  undefined4 local_68;
  undefined4 *local_64;
  int local_60;
  uint local_50;
  uint local_48;
  uint local_30;
  uint local_28;
  
  local_6c = param_3;
  local_64 = param_1;
  local_30 = param_2;
  local_28 = param_4;
  if (param_2 < param_4) {
    local_6c = param_1;
    local_64 = param_3;
    local_30 = param_4;
    local_28 = param_2;
  }
  uVar2 = (local_30 - local_28) + 1;
  uVar17 = 1;
  local_48 = local_28 - 1;
  local_84 = param_5;
  puVar10 = local_6c;
  for (uVar4 = local_48; uVar4 != 0; uVar4 = uVar4 - 1) {
    uVar16 = 0;
    uVar12 = uVar17 >> 2;
    puVar8 = local_64;
    if (uVar12 != 0) {
      if (uVar12 < 0x80000000) {
        uVar14 = uVar12;
        puVar9 = puVar10;
        if (uVar12 != 0) {
          do {
            uVar3 = FUN_08011c3c(*puVar8,*puVar9);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar8[1],puVar9[-1]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar8[2],puVar9[-2]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar8[3],puVar9[-3]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar14 = uVar14 - 1;
            puVar9 = puVar9 + -4;
            puVar8 = puVar8 + 4;
          } while (uVar14 != 0);
          puVar8 = local_64 + uVar12 * 4;
          puVar10 = puVar10 + uVar12 * -4;
        }
      }
      else {
        do {
          uVar3 = FUN_08011c3c(*puVar8,*puVar10);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar8[1],puVar10[-1]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar8[2],puVar10[-2]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar8[3],puVar10[-3]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          puVar8 = puVar8 + 4;
          puVar10 = puVar10 + -4;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
      }
    }
    uVar12 = uVar17 & 3;
    if (uVar12 != 0) {
      if (uVar12 < 0x80000000) {
        if (uVar12 != 0) {
          puVar11 = puVar8 + -1;
          puVar9 = puVar10 + 1;
          if ((uVar17 & 1) != 0) {
            uVar3 = FUN_08011c3c(*puVar8,*puVar10);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            puVar11 = puVar8;
            puVar9 = puVar10;
          }
          for (uVar12 = uVar12 >> 1; uVar12 != 0; uVar12 = uVar12 - 1) {
            uVar3 = FUN_08011c3c(puVar11[1],puVar9[-1]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            puVar9 = puVar9 + -2;
            puVar11 = puVar11 + 2;
            uVar3 = FUN_08011c3c(*puVar11,*puVar9);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
          }
        }
      }
      else {
        do {
          uVar3 = FUN_08011c3c(*puVar8,*puVar10);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          puVar8 = puVar8 + 1;
          puVar10 = puVar10 + -1;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
      }
    }
    *local_84 = uVar16;
    local_84 = local_84 + 1;
    puVar10 = local_6c + uVar17;
    uVar17 = uVar17 + 1;
  }
  local_6c = local_6c + local_28;
  puVar8 = local_6c + -1;
  local_60 = 0;
  puVar10 = local_64;
  if (local_28 < 4) {
    for (; uVar2 != 0; uVar2 = uVar2 - 1) {
      uVar16 = 0;
      if (local_28 != 0) {
        puVar9 = puVar8;
        uVar4 = local_28;
        if (local_28 < 0x80000000) {
          if (0 < (int)local_28) {
            puVar11 = puVar10 + -1;
            puVar9 = local_6c;
            if ((local_28 & 1) != 0) {
              uVar16 = FUN_08011c3c(*puVar10,*puVar8);
              uVar16 = FUN_08011bfe(uVar16,0);
              puVar11 = puVar10;
              puVar9 = puVar8;
            }
            for (iVar13 = (int)local_28 >> 1; iVar13 != 0; iVar13 = iVar13 + -1) {
              uVar3 = FUN_08011c3c(puVar11[1],puVar9[-1]);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              puVar9 = puVar9 + -2;
              puVar11 = puVar11 + 2;
              uVar3 = FUN_08011c3c(*puVar11,*puVar9);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
            }
          }
        }
        else {
          do {
            uVar3 = FUN_08011c3c(*puVar10,*puVar9);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            puVar10 = puVar10 + 1;
            puVar9 = puVar9 + -1;
            uVar4 = uVar4 - 1;
          } while (uVar4 != 0);
        }
      }
      *local_84 = uVar16;
      local_84 = local_84 + 1;
      local_60 = local_60 + 1;
      puVar10 = local_64 + local_60;
    }
  }
  else {
    local_50 = uVar2 >> 2;
    if (local_50 != 0) {
      do {
        uVar3 = 0;
        local_68 = 0;
        local_74 = *puVar10;
        uVar15 = puVar10[1];
        puVar9 = puVar10 + 3;
        uVar16 = puVar10[2];
        uVar18 = 0;
        uVar19 = 0;
        puVar10 = puVar8;
        uVar4 = local_28 >> 2;
        do {
          uVar5 = *puVar10;
          uVar6 = *puVar9;
          uVar7 = FUN_08011c3c(local_74,uVar5);
          uVar3 = FUN_08011bfe(uVar7,uVar3);
          uVar7 = FUN_08011c3c(uVar15,uVar5);
          uVar18 = FUN_08011bfe(uVar7,uVar18);
          uVar7 = FUN_08011c3c(uVar16,uVar5);
          uVar19 = FUN_08011bfe(uVar7,uVar19);
          uVar5 = FUN_08011c3c(uVar6,uVar5);
          uVar5 = FUN_08011bfe(uVar5,local_68);
          uVar7 = puVar10[-1];
          local_74 = puVar9[1];
          uVar15 = FUN_08011c3c(uVar15,uVar7);
          uVar3 = FUN_08011bfe(uVar15,uVar3);
          uVar15 = FUN_08011c3c(uVar16,uVar7);
          uVar18 = FUN_08011bfe(uVar15,uVar18);
          uVar15 = FUN_08011c3c(uVar6,uVar7);
          uVar19 = FUN_08011bfe(uVar15,uVar19);
          uVar15 = FUN_08011c3c(local_74,uVar7);
          uVar5 = FUN_08011bfe(uVar15,uVar5);
          puVar11 = puVar10 + -3;
          uVar7 = puVar10[-2];
          uVar15 = puVar9[2];
          uVar16 = FUN_08011c3c(uVar16,uVar7);
          uVar3 = FUN_08011bfe(uVar16,uVar3);
          uVar16 = FUN_08011c3c(uVar6,uVar7);
          uVar18 = FUN_08011bfe(uVar16,uVar18);
          uVar16 = FUN_08011c3c(local_74,uVar7);
          uVar19 = FUN_08011bfe(uVar16,uVar19);
          uVar16 = FUN_08011c3c(uVar15,uVar7);
          uVar5 = FUN_08011bfe(uVar16,uVar5);
          puVar10 = puVar10 + -4;
          uVar7 = *puVar11;
          uVar16 = puVar9[3];
          puVar9 = puVar9 + 4;
          uVar6 = FUN_08011c3c(uVar6,uVar7);
          uVar3 = FUN_08011bfe(uVar6,uVar3);
          uVar6 = FUN_08011c3c(local_74,uVar7);
          uVar18 = FUN_08011bfe(uVar6,uVar18);
          uVar6 = FUN_08011c3c(uVar15,uVar7);
          uVar19 = FUN_08011bfe(uVar6,uVar19);
          uVar6 = FUN_08011c3c(uVar16,uVar7);
          local_68 = FUN_08011bfe(uVar6,uVar5);
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
        for (uVar4 = local_28 & 3; uVar5 = uVar15, uVar4 != 0; uVar4 = uVar4 - 1) {
          uVar15 = *puVar10;
          uVar6 = *puVar9;
          uVar7 = FUN_08011c3c(local_74,uVar15);
          uVar3 = FUN_08011bfe(uVar7,uVar3);
          uVar7 = FUN_08011c3c(uVar5,uVar15);
          uVar18 = FUN_08011bfe(uVar7,uVar18);
          uVar7 = FUN_08011c3c(uVar16,uVar15);
          uVar19 = FUN_08011bfe(uVar7,uVar19);
          uVar15 = FUN_08011c3c(uVar6,uVar15);
          local_68 = FUN_08011bfe(uVar15,local_68);
          uVar15 = uVar16;
          puVar10 = puVar10 + -1;
          uVar16 = uVar6;
          puVar9 = puVar9 + 1;
          local_74 = uVar5;
        }
        *local_84 = uVar3;
        local_84[1] = uVar18;
        local_84[2] = uVar19;
        local_84[3] = local_68;
        local_84 = local_84 + 4;
        local_60 = local_60 + 4;
        puVar10 = local_64 + local_60;
        local_50 = local_50 - 1;
      } while (local_50 != 0);
    }
    uVar2 = uVar2 & 3;
    if (uVar2 != 0) {
      uVar4 = local_28 >> 2;
      uVar17 = (local_28 & 3) >> 1;
      do {
        uVar16 = 0;
        puVar9 = puVar8;
        if (uVar4 != 0) {
          uVar12 = uVar4;
          if (uVar4 < 0x80000000) {
            puVar11 = puVar10;
            if (uVar4 != 0) {
              do {
                uVar3 = FUN_08011c3c(*puVar11,*puVar9);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                uVar3 = FUN_08011c3c(puVar11[1],puVar9[-1]);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                uVar3 = FUN_08011c3c(puVar11[2],puVar9[-2]);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                uVar3 = FUN_08011c3c(puVar11[3],puVar9[-3]);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                uVar12 = uVar12 - 1;
                puVar9 = puVar9 + -4;
                puVar11 = puVar11 + 4;
              } while (uVar12 != 0);
              puVar10 = puVar10 + uVar4 * 4;
              puVar9 = puVar8 + uVar4 * -4;
            }
          }
          else {
            do {
              uVar3 = FUN_08011c3c(*puVar10,*puVar9);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              uVar3 = FUN_08011c3c(puVar10[1],puVar9[-1]);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              uVar3 = FUN_08011c3c(puVar10[2],puVar9[-2]);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              uVar3 = FUN_08011c3c(puVar10[3],puVar9[-3]);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              puVar10 = puVar10 + 4;
              puVar9 = puVar9 + -4;
              uVar12 = uVar12 - 1;
            } while (uVar12 != 0);
          }
        }
        uVar12 = local_28 & 3;
        if (uVar12 != 0) {
          if (uVar12 < 0x80000000) {
            if (uVar12 != 0) {
              puVar11 = puVar9 + 1;
              puVar1 = puVar10 + -1;
              uVar12 = uVar17;
              if ((local_28 & 1) != 0) {
                uVar3 = FUN_08011c3c(*puVar10,*puVar9);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                puVar11 = puVar9;
                puVar1 = puVar10;
              }
              for (; uVar12 != 0; uVar12 = uVar12 - 1) {
                uVar3 = FUN_08011c3c(puVar1[1],puVar11[-1]);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                uVar3 = FUN_08011c3c(puVar1[2],puVar11[-2]);
                uVar16 = FUN_08011bfe(uVar3,uVar16);
                puVar11 = puVar11 + -2;
                puVar1 = puVar1 + 2;
              }
            }
          }
          else {
            do {
              uVar3 = FUN_08011c3c(*puVar10,*puVar9);
              uVar16 = FUN_08011bfe(uVar3,uVar16);
              puVar10 = puVar10 + 1;
              puVar9 = puVar9 + -1;
              uVar12 = uVar12 - 1;
            } while (uVar12 != 0);
          }
        }
        *local_84 = uVar16;
        local_84 = local_84 + 1;
        local_60 = local_60 + 1;
        puVar10 = local_64 + local_60;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
  }
  local_64 = local_64 + (local_30 - local_28);
  local_6c = local_6c + -1;
  if (local_48 == 0) {
    return;
  }
  do {
    local_64 = local_64 + 1;
    uVar16 = 0;
    uVar2 = local_48 >> 2;
    puVar10 = local_64;
    puVar8 = local_6c;
    if (uVar2 != 0) {
      if (uVar2 < 0x80000000) {
        uVar4 = uVar2;
        if (uVar2 != 0) {
          do {
            uVar3 = FUN_08011c3c(*puVar10,*puVar8);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar10[1],puVar8[-1]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar10[2],puVar8[-2]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar3 = FUN_08011c3c(puVar10[3],puVar8[-3]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            uVar4 = uVar4 - 1;
            puVar8 = puVar8 + -4;
            puVar10 = puVar10 + 4;
          } while (uVar4 != 0);
          puVar10 = local_64 + uVar2 * 4;
          puVar8 = local_6c + uVar2 * -4;
        }
      }
      else {
        do {
          uVar3 = FUN_08011c3c(*puVar10,*puVar8);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar10[1],puVar8[-1]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar10[2],puVar8[-2]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          uVar3 = FUN_08011c3c(puVar10[3],puVar8[-3]);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          puVar10 = puVar10 + 4;
          puVar8 = puVar8 + -4;
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
    }
    uVar2 = local_48 & 3;
    if (uVar2 != 0) {
      if (uVar2 < 0x80000000) {
        if (uVar2 != 0) {
          puVar11 = puVar10 + -1;
          puVar9 = puVar8 + 1;
          if ((local_48 & 1) != 0) {
            uVar3 = FUN_08011c3c(*puVar10,*puVar8);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            puVar11 = puVar10;
            puVar9 = puVar8;
          }
          for (uVar2 = uVar2 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
            uVar3 = FUN_08011c3c(puVar11[1],puVar9[-1]);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
            puVar9 = puVar9 + -2;
            puVar11 = puVar11 + 2;
            uVar3 = FUN_08011c3c(*puVar11,*puVar9);
            uVar16 = FUN_08011bfe(uVar3,uVar16);
          }
        }
      }
      else {
        do {
          uVar3 = FUN_08011c3c(*puVar10,*puVar8);
          uVar16 = FUN_08011bfe(uVar3,uVar16);
          puVar10 = puVar10 + 1;
          puVar8 = puVar8 + -1;
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
    }
    *local_84 = uVar16;
    local_84 = local_84 + 1;
    local_48 = local_48 - 1;
  } while (local_48 != 0);
  return;
}



/* 08005e50  FUN_08005e50 */

void FUN_08005e50(ushort *param_1,undefined4 *param_2)

{
  ushort uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 *puVar18;
  undefined4 *puVar19;
  undefined4 *puVar20;
  undefined4 *puVar21;
  undefined4 *puVar22;
  undefined4 *puVar23;
  undefined4 *puVar24;
  uint uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  
  uVar1 = *param_1;
  puVar20 = param_2 + uVar1;
  uVar2 = (uint)(uVar1 >> 1);
  puVar22 = param_2 + uVar2;
  puVar24 = *(undefined4 **)(param_1 + 2);
  puVar23 = puVar20 + uVar2;
  puVar21 = puVar20;
  puVar19 = param_2;
  for (uVar25 = (uint)(uVar1 >> 3); uVar25 != 0; uVar25 = uVar25 - 1) {
    uVar17 = *puVar19;
    uVar11 = puVar19[1];
    uVar12 = puVar19[2];
    uVar13 = puVar19[3];
    uVar10 = *puVar21;
    uVar3 = puVar21[1];
    uVar4 = puVar21[2];
    uVar5 = puVar21[3];
    uVar6 = *puVar22;
    uVar14 = puVar22[1];
    uVar15 = puVar22[2];
    uVar16 = puVar22[3];
    uVar26 = *puVar23;
    uVar7 = puVar23[1];
    uVar8 = puVar23[2];
    uVar27 = puVar23[3];
    uVar9 = FUN_08011bfe(uVar17);
    *puVar19 = uVar9;
    uVar9 = FUN_08011bfe(uVar11,uVar3);
    puVar19[1] = uVar9;
    uVar9 = FUN_08011bfe(uVar12,uVar4);
    puVar18 = puVar19 + 3;
    puVar19[2] = uVar9;
    uVar9 = FUN_08011bfe(uVar13,uVar5);
    puVar19 = puVar19 + 4;
    *puVar18 = uVar9;
    uVar9 = FUN_08011cee(uVar17,uVar10);
    uVar3 = FUN_08011cee(uVar11,uVar3);
    uVar4 = FUN_08011cee(uVar12,uVar4);
    uVar5 = FUN_08011cee(uVar13,uVar5);
    uVar10 = FUN_08011bfe(uVar6,uVar26);
    *puVar22 = uVar10;
    uVar10 = FUN_08011bfe(uVar14,uVar7);
    puVar22[1] = uVar10;
    uVar10 = FUN_08011bfe(uVar15,uVar8);
    puVar18 = puVar22 + 3;
    puVar22[2] = uVar10;
    uVar10 = FUN_08011bfe(uVar16,uVar27);
    puVar22 = puVar22 + 4;
    *puVar18 = uVar10;
    uVar6 = FUN_08011cee(uVar26,uVar6);
    uVar7 = FUN_08011cee(uVar7,uVar14);
    uVar8 = FUN_08011cee(uVar8,uVar15);
    uVar10 = FUN_08011cee(uVar27,uVar16);
    uVar11 = *puVar24;
    uVar14 = puVar24[1];
    uVar12 = FUN_08011c3c(uVar9,uVar11);
    uVar13 = FUN_08011c3c(uVar3,uVar14);
    uVar3 = FUN_08011c3c(uVar3,uVar11);
    uVar9 = FUN_08011c3c(uVar9,uVar14);
    uVar12 = FUN_08011bfe(uVar12,uVar13);
    *puVar21 = uVar12;
    uVar3 = FUN_08011cee(uVar3,uVar9);
    puVar21[1] = uVar3;
    uVar3 = FUN_08011c3c(uVar6,uVar14);
    uVar9 = FUN_08011c3c(uVar7,uVar11);
    uVar7 = FUN_08011c3c(uVar7,uVar14);
    uVar6 = FUN_08011c3c(uVar6,uVar11);
    uVar3 = FUN_08011cee(uVar3,uVar9);
    *puVar23 = uVar3;
    uVar3 = FUN_08011bfe(uVar7,uVar6);
    puVar23[1] = uVar3;
    puVar18 = puVar24 + 3;
    uVar3 = puVar24[2];
    puVar24 = puVar24 + 4;
    uVar9 = *puVar18;
    uVar6 = FUN_08011c3c(uVar4,uVar3);
    uVar7 = FUN_08011c3c(uVar5,uVar9);
    uVar5 = FUN_08011c3c(uVar5,uVar3);
    uVar4 = FUN_08011c3c(uVar4,uVar9);
    uVar6 = FUN_08011bfe(uVar6,uVar7);
    puVar18 = puVar21 + 3;
    puVar21[2] = uVar6;
    uVar4 = FUN_08011cee(uVar5,uVar4);
    puVar21 = puVar21 + 4;
    *puVar18 = uVar4;
    uVar4 = FUN_08011c3c(uVar8,uVar9);
    uVar5 = FUN_08011c3c(uVar10,uVar3);
    uVar6 = FUN_08011c3c(uVar10,uVar9);
    uVar3 = FUN_08011c3c(uVar8,uVar3);
    uVar4 = FUN_08011cee(uVar4,uVar5);
    puVar18 = puVar23 + 3;
    puVar23[2] = uVar4;
    uVar3 = FUN_08011bfe(uVar6,uVar3);
    puVar23 = puVar23 + 4;
    *puVar18 = uVar3;
  }
  FUN_08006c90(param_2,uVar2,*(undefined4 *)(param_1 + 2),2);
  FUN_08006c90(puVar20,uVar2,*(undefined4 *)(param_1 + 2),2);
  return;
}



/* 080060a8  FUN_080060a8 */

void FUN_080060a8(ushort *param_1,undefined4 *param_2)

{
  ushort uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  uint uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  uint uVar28;
  undefined4 *puVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 *puVar34;
  undefined4 *puVar35;
  undefined4 *puVar36;
  undefined4 *puVar37;
  undefined4 *puVar38;
  undefined4 *puVar39;
  undefined4 *puVar40;
  undefined4 *puVar41;
  undefined4 *puVar42;
  undefined4 *puVar43;
  undefined4 *puVar44;
  
  uVar1 = *param_1 >> 1;
  puVar35 = param_2 + uVar1;
  puVar39 = puVar35 + uVar1;
  puVar37 = puVar39 + uVar1;
  puVar43 = puVar37 + -1;
  puVar42 = puVar43 + uVar1;
  puVar29 = *(undefined4 **)(param_1 + 2);
  uVar11 = (uint)(*param_1 >> 2);
  uVar12 = *puVar39;
  uVar13 = *param_2;
  puVar44 = puVar35 + -1;
  puVar41 = puVar39 + -1;
  uVar14 = FUN_08011bfe(uVar13,uVar12);
  uVar12 = FUN_08011cee(uVar13,uVar12);
  uVar13 = puVar39[1];
  uVar15 = param_2[1];
  uVar16 = FUN_08011bfe(uVar15,uVar13);
  uVar13 = FUN_08011cee(uVar15,uVar13);
  uVar15 = puVar35[1];
  FUN_08011bfe(uVar12,uVar15);
  uVar30 = puVar37[1];
  uVar17 = FUN_08011cee();
  uVar18 = *puVar35;
  FUN_08011cee(uVar13,uVar18);
  uVar31 = *puVar37;
  uVar19 = FUN_08011bfe();
  uVar20 = FUN_08011cee(uVar14,uVar18);
  uVar20 = FUN_08011cee(uVar20,uVar31);
  uVar21 = FUN_08011cee(uVar16,uVar15);
  uVar21 = FUN_08011cee(uVar21,uVar30);
  uVar12 = FUN_08011cee(uVar12,uVar15);
  uVar12 = FUN_08011bfe(uVar12,uVar30);
  uVar13 = FUN_08011bfe(uVar13,uVar18);
  uVar13 = FUN_08011cee(uVar13,uVar31);
  uVar14 = FUN_08011bfe(uVar14,uVar18);
  uVar14 = FUN_08011bfe(uVar14,uVar31);
  *param_2 = uVar14;
  uVar14 = FUN_08011bfe(uVar16,puVar35[1]);
  uVar14 = FUN_08011bfe(uVar14,puVar37[1]);
  param_2[1] = uVar14;
  *puVar35 = uVar17;
  puVar35[1] = uVar19;
  *puVar39 = uVar20;
  puVar39[1] = uVar21;
  *puVar37 = uVar12;
  puVar37[1] = uVar13;
  uVar22 = uVar11 - 2 >> 1;
  puVar34 = param_2;
  puVar36 = puVar35;
  puVar40 = puVar39;
  puVar38 = puVar37;
  puVar9 = puVar29;
  puVar10 = puVar29;
  while( true ) {
    puVar8 = puVar10 + 6;
    puVar7 = puVar9 + 4;
    puVar6 = puVar29 + 2;
    puVar5 = puVar38 + 2;
    puVar4 = puVar40 + 2;
    puVar3 = puVar36 + 2;
    puVar2 = puVar34 + 2;
    if (uVar22 == 0) break;
    uVar12 = *puVar4;
    uVar13 = *puVar2;
    uVar14 = FUN_08011bfe(uVar13,uVar12);
    uVar12 = FUN_08011cee(uVar13,uVar12);
    uVar13 = puVar40[3];
    uVar15 = puVar34[3];
    uVar16 = FUN_08011bfe(uVar15,uVar13);
    uVar13 = FUN_08011cee(uVar15,uVar13);
    uVar15 = puVar36[3];
    FUN_08011bfe(uVar12,uVar15);
    uVar30 = puVar38[3];
    uVar17 = FUN_08011cee();
    uVar18 = *puVar3;
    FUN_08011cee(uVar13,uVar18);
    uVar31 = *puVar5;
    uVar19 = FUN_08011bfe();
    uVar20 = FUN_08011cee(uVar14,uVar18);
    uVar20 = FUN_08011cee(uVar20,uVar31);
    uVar21 = FUN_08011cee(uVar16,uVar15);
    uVar21 = FUN_08011cee(uVar21,uVar30);
    uVar12 = FUN_08011cee(uVar12,uVar15);
    uVar12 = FUN_08011bfe(uVar12,uVar30);
    uVar13 = FUN_08011bfe(uVar13,uVar18);
    uVar13 = FUN_08011cee(uVar13,uVar31);
    uVar14 = FUN_08011bfe(uVar14,uVar18);
    uVar14 = FUN_08011bfe(uVar14,uVar31);
    *puVar2 = uVar14;
    uVar14 = FUN_08011bfe(uVar16,puVar36[3]);
    uVar14 = FUN_08011bfe(uVar14,puVar38[3]);
    puVar34[3] = uVar14;
    uVar14 = puVar43[-1];
    uVar15 = puVar44[-1];
    uVar16 = FUN_08011bfe(uVar15,uVar14);
    uVar14 = FUN_08011cee(uVar15,uVar14);
    uVar15 = *puVar43;
    uVar18 = *puVar44;
    uVar30 = FUN_08011bfe(uVar18,uVar15);
    uVar15 = FUN_08011cee(uVar18,uVar15);
    uVar18 = *puVar42;
    uVar31 = *puVar41;
    uVar23 = FUN_08011cee(uVar31,uVar18);
    uVar24 = FUN_08011bfe(uVar23,uVar14);
    uVar32 = puVar41[-1];
    FUN_08011cee(uVar15);
    uVar33 = puVar42[-1];
    uVar25 = FUN_08011bfe();
    uVar26 = FUN_08011cee(uVar16,uVar32);
    uVar26 = FUN_08011cee(uVar26,uVar33);
    uVar27 = FUN_08011cee(uVar30,uVar31);
    uVar28 = FUN_08011cee(uVar27,uVar18);
    uVar14 = FUN_08011cee(uVar23,uVar14);
    uVar23 = FUN_08011cee(uVar33,uVar32);
    uVar15 = FUN_08011cee(uVar23,uVar15);
    uVar30 = FUN_08011bfe(uVar30,uVar31);
    uVar18 = FUN_08011bfe(uVar30,uVar18);
    *puVar44 = uVar18;
    puVar34 = puVar44 + -1;
    uVar16 = FUN_08011bfe(uVar16,puVar41[-1]);
    uVar16 = FUN_08011bfe(uVar16,puVar42[-1]);
    puVar44 = puVar44 + -2;
    *puVar34 = uVar16;
    uVar16 = *puVar6;
    uVar31 = puVar29[3];
    uVar18 = FUN_08011c3c(uVar17,uVar16);
    uVar30 = FUN_08011c3c(uVar19,uVar31);
    uVar19 = FUN_08011c3c(uVar19,uVar16);
    uVar17 = FUN_08011c3c(uVar17,uVar31);
    uVar18 = FUN_08011bfe(uVar18,uVar30);
    *puVar3 = uVar18;
    uVar17 = FUN_08011cee(uVar19,uVar17);
    puVar36[3] = uVar17;
    uVar17 = FUN_08011c3c(uVar25,uVar31);
    uVar18 = FUN_08011c3c(uVar24,uVar16);
    uVar19 = FUN_08011c3c(uVar24,uVar31);
    uVar16 = FUN_08011c3c(uVar25,uVar16);
    uVar17 = FUN_08011cee(uVar17,uVar18);
    puVar34 = puVar41 + -1;
    *puVar41 = uVar17;
    uVar16 = FUN_08011bfe(uVar19,uVar16);
    puVar41 = puVar41 + -2;
    *puVar34 = uVar16;
    uVar16 = *puVar7;
    uVar17 = puVar9[5];
    uVar18 = FUN_08011c3c(uVar20,uVar16);
    uVar19 = FUN_08011c3c(uVar21,uVar17);
    uVar21 = FUN_08011c3c(uVar21,uVar16);
    uVar20 = FUN_08011c3c(uVar20,uVar17);
    uVar18 = FUN_08011bfe(uVar18,uVar19);
    *puVar4 = uVar18;
    uVar18 = FUN_08011cee(uVar21,uVar20);
    puVar40[3] = uVar18;
    uVar18 = FUN_08011c3c(uVar28 ^ 0x80000000,uVar16);
    uVar19 = FUN_08011c3c(uVar26,uVar17);
    uVar16 = FUN_08011c3c(uVar26,uVar16);
    uVar17 = FUN_08011c3c(uVar28,uVar17);
    uVar18 = FUN_08011cee(uVar18,uVar19);
    puVar34 = puVar43 + -1;
    *puVar43 = uVar18;
    uVar16 = FUN_08011cee(uVar17,uVar16);
    puVar43 = puVar43 + -2;
    *puVar34 = uVar16;
    uVar16 = *puVar8;
    uVar17 = puVar10[7];
    uVar18 = FUN_08011c3c(uVar12,uVar16);
    uVar19 = FUN_08011c3c(uVar13,uVar17);
    uVar13 = FUN_08011c3c(uVar13,uVar16);
    uVar12 = FUN_08011c3c(uVar12,uVar17);
    uVar18 = FUN_08011bfe(uVar18,uVar19);
    *puVar5 = uVar18;
    uVar12 = FUN_08011cee(uVar13,uVar12);
    puVar38[3] = uVar12;
    uVar12 = FUN_08011c3c(uVar15,uVar17);
    uVar13 = FUN_08011c3c(uVar14,uVar16);
    uVar14 = FUN_08011c3c(uVar14,uVar17);
    uVar15 = FUN_08011c3c(uVar15,uVar16);
    uVar12 = FUN_08011cee(uVar12,uVar13);
    puVar34 = puVar42 + -1;
    *puVar42 = uVar12;
    uVar12 = FUN_08011bfe(uVar14,uVar15);
    puVar42 = puVar42 + -2;
    *puVar34 = uVar12;
    uVar22 = uVar22 - 1;
    puVar34 = puVar2;
    puVar36 = puVar3;
    puVar40 = puVar4;
    puVar38 = puVar5;
    puVar29 = puVar6;
    puVar9 = puVar7;
    puVar10 = puVar8;
  }
  uVar13 = *puVar4;
  uVar14 = *puVar2;
  uVar12 = FUN_08011bfe(uVar14,uVar13);
  uVar13 = FUN_08011cee(uVar14,uVar13);
  uVar16 = puVar40[3];
  uVar15 = puVar34[3];
  uVar14 = FUN_08011bfe(uVar15,uVar16);
  uVar15 = FUN_08011cee(uVar15,uVar16);
  uVar16 = puVar36[3];
  uVar17 = FUN_08011bfe(uVar13,uVar16);
  uVar31 = puVar38[3];
  uVar17 = FUN_08011cee(uVar17,uVar31);
  uVar18 = *puVar3;
  FUN_08011cee(uVar15,uVar18);
  uVar30 = *puVar5;
  uVar19 = FUN_08011bfe();
  uVar20 = FUN_08011cee(uVar12,uVar18);
  uVar20 = FUN_08011cee(uVar20,uVar30);
  uVar21 = FUN_08011cee(uVar14,uVar16);
  uVar21 = FUN_08011cee(uVar21,uVar31);
  uVar13 = FUN_08011cee(uVar13,uVar16);
  uVar13 = FUN_08011bfe(uVar13,uVar31);
  uVar15 = FUN_08011bfe(uVar15,uVar18);
  uVar15 = FUN_08011cee(uVar15,uVar30);
  uVar12 = FUN_08011bfe(uVar12,uVar18);
  uVar12 = FUN_08011bfe(uVar12,uVar30);
  *puVar2 = uVar12;
  uVar12 = FUN_08011bfe(uVar14,puVar36[3]);
  uVar12 = FUN_08011bfe(uVar12,puVar38[3]);
  puVar34[3] = uVar12;
  uVar18 = *puVar6;
  uVar12 = puVar29[3];
  uVar14 = FUN_08011c3c(uVar17,uVar18);
  uVar16 = FUN_08011c3c(uVar19,uVar12);
  uVar18 = FUN_08011c3c(uVar19,uVar18);
  uVar12 = FUN_08011c3c(uVar17,uVar12);
  uVar14 = FUN_08011bfe(uVar14,uVar16);
  *puVar3 = uVar14;
  uVar12 = FUN_08011cee(uVar18,uVar12);
  puVar36[3] = uVar12;
  uVar16 = *puVar7;
  uVar17 = puVar9[5];
  uVar12 = FUN_08011c3c(uVar20,uVar16);
  uVar14 = FUN_08011c3c(uVar21,uVar17);
  uVar16 = FUN_08011c3c(uVar21,uVar16);
  uVar17 = FUN_08011c3c(uVar20,uVar17);
  uVar12 = FUN_08011bfe(uVar12,uVar14);
  *puVar4 = uVar12;
  uVar12 = FUN_08011cee(uVar16,uVar17);
  puVar40[3] = uVar12;
  uVar16 = *puVar8;
  uVar17 = puVar10[7];
  uVar12 = FUN_08011c3c(uVar13,uVar16);
  uVar14 = FUN_08011c3c(uVar15,uVar17);
  uVar15 = FUN_08011c3c(uVar15,uVar16);
  uVar13 = FUN_08011c3c(uVar13,uVar17);
  uVar12 = FUN_08011bfe(uVar12,uVar14);
  *puVar5 = uVar12;
  uVar12 = FUN_08011cee(uVar15,uVar13);
  puVar38[3] = uVar12;
  FUN_08006c90(param_2,uVar11,*(undefined4 *)(param_1 + 2),4);
  FUN_08006c90(puVar35,uVar11,*(undefined4 *)(param_1 + 2),4);
  FUN_08006c90(puVar39,uVar11,*(undefined4 *)(param_1 + 2),4);
  FUN_08006c90(puVar37,uVar11,*(undefined4 *)(param_1 + 2),4);
  return;
}



/* 08006754  FUN_08006754 */

void FUN_08006754(ushort *param_1,undefined4 *param_2,int param_3,int param_4)

{
  ushort uVar1;
  uint *puVar2;
  uint *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 *puVar7;
  
  uVar1 = *param_1;
  if ((param_3 == 1) && (puVar2 = param_2 + 1, uVar1 != 0)) {
    puVar3 = param_2 + -1;
    if ((uVar1 & 1) != 0) {
      *puVar2 = *puVar2 ^ 0x80000000;
      puVar3 = puVar2;
    }
    for (uVar6 = (uint)(uVar1 >> 1); uVar6 != 0; uVar6 = uVar6 - 1) {
      puVar2 = puVar3 + 2;
      puVar3 = puVar3 + 4;
      *puVar2 = *puVar2 ^ 0x80000000;
      *puVar3 = *puVar3 ^ 0x80000000;
    }
  }
  if (uVar1 == 0x100) {
LAB_080067d6:
    FUN_080060a8(param_1,param_2);
    goto LAB_080067ec;
  }
  if (uVar1 < 0x101) {
    if (uVar1 != 0x10) {
      if (uVar1 == 0x20) goto LAB_080067d6;
      if (uVar1 == 0x40) goto LAB_080067e0;
      if (uVar1 != 0x80) goto LAB_080067ec;
    }
LAB_080067cc:
    FUN_08005e50(param_1,param_2);
  }
  else {
    if (uVar1 != 0x200) {
      if (uVar1 == 0x400) goto LAB_080067cc;
      if (uVar1 == 0x800) goto LAB_080067d6;
      if (uVar1 != 0x1000) goto LAB_080067ec;
    }
LAB_080067e0:
    FUN_08006c90(param_2,uVar1,*(undefined4 *)(param_1 + 2),1);
  }
LAB_080067ec:
  if (param_4 != 0) {
    FUN_08005230(param_2,param_1[6],*(undefined4 *)(param_1 + 4));
  }
  if (param_3 != 1) {
    return;
  }
  uVar4 = FUN_08011c2e(uVar1);
  uVar4 = FUN_08011c1c(0x3f800000,uVar4);
  if (uVar1 == 0) {
    return;
  }
  puVar7 = param_2 + -2;
  if ((uVar1 & 1) != 0) {
    uVar5 = FUN_08011c3c(*param_2,uVar4);
    *param_2 = uVar5;
    uVar5 = FUN_08011c3c(param_2[1] ^ 0x80000000,uVar4);
    param_2[1] = uVar5;
    puVar7 = param_2;
  }
  uVar6 = (uint)(uVar1 >> 1);
  if (uVar6 == 0) {
    return;
  }
  do {
    uVar5 = FUN_08011c3c(puVar7[2],uVar4);
    puVar7[2] = uVar5;
    uVar5 = FUN_08011c3c(puVar7[3] ^ 0x80000000,uVar4);
    puVar7[3] = uVar5;
    uVar5 = FUN_08011c3c(puVar7[4],uVar4);
    puVar7[4] = uVar5;
    uVar5 = FUN_08011c3c(puVar7[5] ^ 0x80000000,uVar4);
    puVar7[5] = uVar5;
    puVar7 = puVar7 + 4;
    uVar6 = uVar6 - 1;
  } while (uVar6 != 0);
  return;
}



/* 08006982  FUN_08006982 */

void FUN_08006982(ushort *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  
  puVar6 = *(undefined4 **)(param_1 + 10);
  uVar8 = *param_2;
  uVar10 = param_2[1];
  iVar7 = *param_1 - 1;
  uVar1 = FUN_08011bfe(uVar8,uVar10);
  uVar1 = FUN_08011d64(uVar1,0xffffffff);
  *param_3 = uVar1;
  uVar1 = FUN_08011cee(uVar8,uVar10);
  uVar1 = FUN_08011d64(uVar1,0xffffffff);
  puVar9 = param_2 + iVar7 * 2;
  param_3[1] = uVar1;
  if (iVar7 != 0) {
    do {
      uVar1 = puVar9[1];
      uVar13 = *puVar9;
      uVar8 = param_2[2];
      uVar10 = param_2[3];
      uVar12 = puVar6[2];
      uVar11 = puVar6[3];
      uVar2 = FUN_08011cee(uVar8,uVar13);
      uVar3 = FUN_08011bfe(uVar10,uVar1);
      uVar4 = FUN_08011c3c(uVar12,uVar2);
      uVar5 = FUN_08011c3c(uVar11,uVar3);
      uVar2 = FUN_08011c3c(uVar11,uVar2);
      uVar3 = FUN_08011c3c(uVar12,uVar3);
      uVar8 = FUN_08011bfe(uVar8,uVar13);
      uVar8 = FUN_08011cee(uVar8,uVar4);
      uVar8 = FUN_08011cee(uVar8,uVar5);
      uVar8 = FUN_08011d64(uVar8,0xffffffff);
      param_3[2] = uVar8;
      uVar1 = FUN_08011cee(uVar10,uVar1);
      uVar1 = FUN_08011bfe(uVar1,uVar2);
      uVar1 = FUN_08011cee(uVar1,uVar3);
      uVar1 = FUN_08011d64(uVar1,0xffffffff);
      param_3[3] = uVar1;
      iVar7 = iVar7 + -1;
      puVar9 = puVar9 + -2;
      param_3 = param_3 + 2;
      puVar6 = puVar6 + 2;
      param_2 = param_2 + 2;
    } while (iVar7 != 0);
    return;
  }
  return;
}



/* 08006a7e  FUN_08006a7e */

void FUN_08006a7e(ushort *param_1,undefined4 *param_2,undefined4 *param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  
  *param_1 = param_1[8] >> 1;
  if (param_4 != 0) {
    FUN_08006982(param_1);
    FUN_08006754(param_1,param_3,param_4,1);
    return;
  }
  FUN_08006754(param_1,param_2,0,1);
  puVar6 = *(undefined4 **)(param_1 + 10);
  uVar7 = param_2[1];
  iVar9 = *param_1 - 1;
  uVar1 = FUN_08011bfe(*param_2);
  uVar7 = FUN_08011bfe(uVar7);
  uVar2 = FUN_08011bfe(uVar1,uVar7);
  uVar2 = FUN_08011d64(uVar2,0xffffffff);
  *param_3 = uVar2;
  uVar1 = FUN_08011cee(uVar1,uVar7);
  uVar1 = FUN_08011d64(uVar1,0xffffffff);
  puVar8 = param_2 + iVar9 * 2;
  param_3[1] = uVar1;
  do {
    uVar11 = *puVar8;
    uVar10 = puVar8[1];
    uVar12 = param_2[2];
    uVar1 = param_2[3];
    uVar7 = puVar6[2];
    uVar2 = puVar6[3];
    uVar3 = FUN_08011cee(uVar11,uVar12);
    uVar4 = FUN_08011bfe(uVar10,uVar1);
    uVar5 = FUN_08011c3c(uVar7,uVar3);
    uVar3 = FUN_08011c3c(uVar2,uVar3);
    uVar7 = FUN_08011c3c(uVar7,uVar4);
    uVar2 = FUN_08011c3c(uVar2,uVar4);
    uVar4 = FUN_08011bfe(uVar12,uVar11);
    uVar4 = FUN_08011bfe(uVar4,uVar5);
    uVar2 = FUN_08011bfe(uVar4,uVar2);
    uVar2 = FUN_08011d64(uVar2,0xffffffff);
    param_3[2] = uVar2;
    uVar1 = FUN_08011cee(uVar1,uVar10);
    uVar1 = FUN_08011bfe(uVar1,uVar3);
    uVar1 = FUN_08011cee(uVar1,uVar7);
    uVar1 = FUN_08011d64(uVar1,0xffffffff);
    puVar8 = puVar8 + -2;
    param_3[3] = uVar1;
    iVar9 = iVar9 + -1;
    param_3 = param_3 + 2;
    puVar6 = puVar6 + 2;
    param_2 = param_2 + 2;
  } while (iVar9 != 0);
  return;
}



/* 08006ac0  FUN_08006ac0 */

undefined4 FUN_08006ac0(undefined2 *param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = param_2 >> 1;
  *param_1 = (short)uVar2;
  param_1[8] = (short)param_2;
  if (uVar2 == 0x100) {
    param_1[6] = 0x1b8;
    *(undefined4 *)(param_1 + 4) = DAT_08006bac;
    uVar1 = DAT_08006bb4;
    *(undefined4 *)(param_1 + 2) = DAT_08006bb0;
  }
  else if (uVar2 < 0x101) {
    if (uVar2 == 0x10) {
      param_1[6] = 0x14;
      *(undefined4 *)(param_1 + 4) = DAT_08006bdc;
      uVar1 = DAT_08006be4;
      *(undefined4 *)(param_1 + 2) = DAT_08006be0;
    }
    else if (uVar2 == 0x20) {
      param_1[6] = 0x30;
      *(undefined4 *)(param_1 + 4) = DAT_08006bd0;
      uVar1 = DAT_08006bd8;
      *(undefined4 *)(param_1 + 2) = DAT_08006bd4;
    }
    else if (uVar2 == 0x40) {
      param_1[6] = 0x38;
      *(undefined4 *)(param_1 + 4) = DAT_08006bc4;
      uVar1 = DAT_08006bcc;
      *(undefined4 *)(param_1 + 2) = DAT_08006bc8;
    }
    else {
      if (uVar2 != 0x80) {
        return 0xffffffff;
      }
      param_1[6] = 0xd0;
      *(undefined4 *)(param_1 + 4) = DAT_08006bb8;
      uVar1 = DAT_08006bc0;
      *(undefined4 *)(param_1 + 2) = DAT_08006bbc;
    }
  }
  else if (uVar2 == 0x200) {
    param_1[6] = 0x1c0;
    *(undefined4 *)(param_1 + 4) = DAT_08006ba0;
    uVar1 = DAT_08006ba8;
    *(undefined4 *)(param_1 + 2) = DAT_08006ba4;
  }
  else if (uVar2 == 0x400) {
    param_1[6] = 0x708;
    *(undefined4 *)(param_1 + 4) = DAT_08006b94;
    uVar1 = DAT_08006b9c;
    *(undefined4 *)(param_1 + 2) = DAT_08006b98;
  }
  else {
    if (uVar2 != 0x800) {
      return 0xffffffff;
    }
    param_1[6] = 0xee0;
    *(undefined4 *)(param_1 + 4) = DAT_08006b88;
    uVar1 = DAT_08006b90;
    *(undefined4 *)(param_1 + 2) = DAT_08006b8c;
  }
  *(undefined4 *)(param_1 + 10) = uVar1;
  return 0;
}



/* 08006be8  FUN_08006be8 */

void FUN_08006be8(undefined4 *param_1,uint param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  uVar7 = 0;
  for (uVar3 = param_2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    uVar1 = *param_1;
    uVar6 = param_1[1];
    puVar2 = param_1 + 3;
    uVar5 = param_1[2];
    param_1 = param_1 + 4;
    uVar4 = *puVar2;
    uVar7 = FUN_08011bfe(uVar7,uVar1);
    uVar7 = FUN_08011bfe(uVar7,uVar6);
    uVar7 = FUN_08011bfe(uVar7,uVar5);
    uVar7 = FUN_08011bfe(uVar7,uVar4);
  }
  uVar3 = param_2 & 3;
  if (uVar3 != 0) {
    if (uVar3 < 0x80000000) {
      if (uVar3 != 0) {
        puVar2 = param_1 + -1;
        if ((param_2 & 1) != 0) {
          uVar7 = FUN_08011bfe(uVar7,*param_1);
          puVar2 = param_1;
        }
        for (uVar3 = uVar3 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar7 = FUN_08011bfe(uVar7,puVar2[1]);
          puVar2 = puVar2 + 2;
          uVar7 = FUN_08011bfe(uVar7,*puVar2);
        }
      }
    }
    else {
      do {
        uVar7 = FUN_08011bfe(uVar7,*param_1);
        param_1 = param_1 + 1;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
  }
  uVar1 = FUN_08011c2e(param_2);
  uVar7 = FUN_08011c1c(uVar7,uVar1);
  *param_3 = uVar7;
  return;
}



/* 08006c90  FUN_08006c90 */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_08006c90(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  int iVar20;
  int iVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined4 uVar38;
  uint uVar39;
  uint uVar40;
  uint uVar41;
  int iVar42;
  int iVar43;
  int iVar44;
  int iVar45;
  int iVar46;
  int iVar47;
  int iVar48;
  undefined4 uStack_94;
  undefined4 uStack_8c;
  undefined4 uStack_28;
  
  uVar39 = param_2;
  uStack_28 = param_4;
  do {
    uVar40 = uVar39 >> 3;
    uVar41 = 0;
    do {
      iVar45 = uVar41 + uVar40;
      iVar44 = iVar45 + uVar40;
      iVar43 = iVar44 + uVar40;
      iVar46 = iVar43 + uVar40;
      iVar1 = iVar46 + uVar40;
      iVar42 = iVar1 + uVar40;
      iVar2 = iVar42 + uVar40;
      uVar3 = *(undefined4 *)(param_1 + iVar46 * 8);
      uVar4 = *(undefined4 *)(param_1 + uVar41 * 8);
      uVar5 = FUN_08011bfe(uVar4,uVar3);
      uVar4 = FUN_08011cee(uVar4,uVar3);
      uVar3 = *(undefined4 *)(param_1 + iVar1 * 8);
      uVar6 = *(undefined4 *)(param_1 + iVar45 * 8);
      uVar7 = FUN_08011bfe(uVar6,uVar3);
      uVar6 = FUN_08011cee(uVar6,uVar3);
      uVar3 = *(undefined4 *)(param_1 + iVar42 * 8);
      uVar8 = *(undefined4 *)(param_1 + iVar44 * 8);
      uVar9 = FUN_08011bfe(uVar8,uVar3);
      uVar8 = FUN_08011cee(uVar8,uVar3);
      uVar3 = *(undefined4 *)(param_1 + iVar2 * 8);
      uVar10 = *(undefined4 *)(param_1 + iVar43 * 8);
      uVar11 = FUN_08011bfe(uVar10,uVar3);
      uVar10 = FUN_08011cee(uVar10,uVar3);
      uVar3 = FUN_08011cee(uVar5,uVar9);
      uVar5 = FUN_08011bfe(uVar5,uVar9);
      uVar9 = FUN_08011cee(uVar7,uVar11);
      uVar7 = FUN_08011bfe(uVar7,uVar11);
      uVar11 = FUN_08011bfe(uVar5,uVar7);
      *(undefined4 *)(param_1 + uVar41 * 8) = uVar11;
      uVar5 = FUN_08011cee(uVar5,uVar7);
      *(undefined4 *)(param_1 + iVar46 * 8) = uVar5;
      iVar46 = param_1 + iVar46 * 8;
      uVar5 = *(undefined4 *)(iVar46 + 4);
      iVar47 = param_1 + uVar41 * 8;
      uVar7 = *(undefined4 *)(iVar47 + 4);
      uVar11 = FUN_08011bfe(uVar7,uVar5);
      uVar5 = FUN_08011cee(uVar7,uVar5);
      iVar12 = param_1 + iVar1 * 8;
      uVar7 = *(undefined4 *)(iVar12 + 4);
      iVar13 = param_1 + iVar45 * 8;
      uVar14 = *(undefined4 *)(iVar13 + 4);
      uVar15 = FUN_08011bfe(uVar14,uVar7);
      uVar7 = FUN_08011cee(uVar14,uVar7);
      iVar16 = param_1 + iVar42 * 8;
      uVar14 = *(undefined4 *)(iVar16 + 4);
      iVar17 = param_1 + iVar44 * 8;
      uVar18 = *(undefined4 *)(iVar17 + 4);
      uVar19 = FUN_08011bfe(uVar18,uVar14);
      uVar14 = FUN_08011cee(uVar18,uVar14);
      iVar20 = param_1 + iVar2 * 8;
      uVar18 = *(undefined4 *)(iVar20 + 4);
      iVar21 = param_1 + iVar43 * 8;
      uVar22 = *(undefined4 *)(iVar21 + 4);
      uVar23 = FUN_08011bfe(uVar22,uVar18);
      uVar18 = FUN_08011cee(uVar22,uVar18);
      uVar22 = FUN_08011cee(uVar11,uVar19);
      uVar11 = FUN_08011bfe(uVar11,uVar19);
      uVar19 = FUN_08011cee(uVar15,uVar23);
      uVar15 = FUN_08011bfe(uVar15,uVar23);
      uVar23 = FUN_08011bfe(uVar11,uVar15);
      *(undefined4 *)(iVar47 + 4) = uVar23;
      uVar11 = FUN_08011cee(uVar11,uVar15);
      *(undefined4 *)(iVar46 + 4) = uVar11;
      uVar11 = FUN_08011bfe(uVar3,uVar19);
      *(undefined4 *)(param_1 + iVar44 * 8) = uVar11;
      uVar3 = FUN_08011cee(uVar3,uVar19);
      *(undefined4 *)(param_1 + iVar42 * 8) = uVar3;
      uVar3 = FUN_08011cee(uVar22,uVar9);
      *(undefined4 *)(iVar17 + 4) = uVar3;
      uVar3 = FUN_08011bfe(uVar22,uVar9);
      *(undefined4 *)(iVar16 + 4) = uVar3;
      uVar9 = FUN_08011cee(uVar6,uVar10);
      uVar3 = DAT_0800728c;
      uVar9 = FUN_08011c3c(uVar9,DAT_0800728c);
      uVar6 = FUN_08011bfe(uVar6,uVar10);
      uVar6 = FUN_08011c3c(uVar6,uVar3);
      uVar10 = FUN_08011cee(uVar7,uVar18);
      uVar10 = FUN_08011c3c(uVar10,uVar3);
      uVar7 = FUN_08011bfe(uVar7,uVar18);
      uVar3 = FUN_08011c3c(uVar7,uVar3);
      uVar7 = FUN_08011cee(uVar4,uVar9);
      uVar4 = FUN_08011bfe(uVar4,uVar9);
      uVar9 = FUN_08011cee(uVar8,uVar6);
      uVar6 = FUN_08011bfe(uVar8,uVar6);
      uVar8 = FUN_08011cee(uVar5,uVar10);
      uVar5 = FUN_08011bfe(uVar5,uVar10);
      uVar10 = FUN_08011cee(uVar14,uVar3);
      uVar3 = FUN_08011bfe(uVar14,uVar3);
      uVar11 = FUN_08011bfe(uVar4,uVar3);
      *(undefined4 *)(param_1 + iVar45 * 8) = uVar11;
      uVar3 = FUN_08011cee(uVar4,uVar3);
      *(undefined4 *)(param_1 + iVar2 * 8) = uVar3;
      uVar3 = FUN_08011bfe(uVar7,uVar10);
      *(undefined4 *)(param_1 + iVar1 * 8) = uVar3;
      uVar3 = FUN_08011cee(uVar7,uVar10);
      *(undefined4 *)(param_1 + iVar43 * 8) = uVar3;
      uVar3 = FUN_08011cee(uVar5,uVar6);
      *(undefined4 *)(iVar13 + 4) = uVar3;
      uVar3 = FUN_08011bfe(uVar5,uVar6);
      *(undefined4 *)(iVar20 + 4) = uVar3;
      uVar3 = FUN_08011cee(uVar8,uVar9);
      *(undefined4 *)(iVar12 + 4) = uVar3;
      uVar3 = FUN_08011bfe(uVar8,uVar9);
      *(undefined4 *)(iVar21 + 4) = uVar3;
      uVar41 = uVar41 + uVar39;
    } while (uVar41 < param_2);
    if (uVar40 < 8) {
      return;
    }
    uStack_8c = 0;
    uStack_94 = 1;
    do {
      uStack_8c = uStack_8c + uStack_28;
      uVar9 = *(undefined4 *)(param_3 + uStack_8c * 8);
      uVar10 = *(undefined4 *)(param_3 + uStack_8c * 0x10);
      uVar11 = *(undefined4 *)(param_3 + uStack_8c * 0x18);
      uVar14 = *(undefined4 *)(param_3 + uStack_8c * 0x20);
      uVar15 = *(undefined4 *)(param_3 + uStack_8c * 0x28);
      uVar18 = *(undefined4 *)(param_3 + uStack_8c * 0x30);
      uVar19 = *(undefined4 *)(param_3 + uStack_8c * 0x38);
      uVar22 = *(undefined4 *)(param_3 + uStack_8c * 8 + 4);
      uVar7 = *(undefined4 *)(param_3 + uStack_8c * 0x10 + 4);
      uVar8 = *(undefined4 *)(param_3 + uStack_8c * 0x18 + 4);
      uVar4 = *(undefined4 *)(param_3 + uStack_8c * 0x20 + 4);
      uVar5 = *(undefined4 *)(param_3 + uStack_8c * 0x28 + 4);
      uVar6 = *(undefined4 *)(param_3 + uStack_8c * 0x30 + 4);
      uVar3 = *(undefined4 *)(param_3 + uStack_8c * 0x38 + 4);
      uVar41 = uStack_94;
      do {
        iVar43 = uVar41 + uVar40;
        iVar44 = iVar43 + uVar40;
        iVar45 = iVar44 + uVar40;
        iVar47 = iVar45 + uVar40;
        iVar48 = iVar47 + uVar40;
        iVar1 = iVar48 + uVar40;
        iVar2 = iVar1 + uVar40;
        uVar23 = *(undefined4 *)(param_1 + iVar47 * 8);
        uVar24 = *(undefined4 *)(param_1 + uVar41 * 8);
        uVar25 = FUN_08011bfe(uVar24,uVar23);
        uVar23 = FUN_08011cee(uVar24,uVar23);
        uVar24 = *(undefined4 *)(param_1 + iVar48 * 8);
        uVar26 = *(undefined4 *)(param_1 + iVar43 * 8);
        uVar27 = FUN_08011bfe(uVar26,uVar24);
        uVar24 = FUN_08011cee(uVar26,uVar24);
        uVar26 = *(undefined4 *)(param_1 + iVar1 * 8);
        uVar28 = *(undefined4 *)(param_1 + iVar44 * 8);
        uVar29 = FUN_08011bfe(uVar28,uVar26);
        uVar26 = FUN_08011cee(uVar28,uVar26);
        uVar28 = *(undefined4 *)(param_1 + iVar2 * 8);
        uVar30 = *(undefined4 *)(param_1 + iVar45 * 8);
        uVar31 = FUN_08011bfe(uVar30,uVar28);
        uVar28 = FUN_08011cee(uVar30,uVar28);
        uVar30 = FUN_08011cee(uVar25,uVar29);
        uVar25 = FUN_08011bfe(uVar25,uVar29);
        uVar29 = FUN_08011cee(uVar27,uVar31);
        uVar27 = FUN_08011bfe(uVar27,uVar31);
        uVar31 = FUN_08011bfe(uVar25,uVar27);
        *(undefined4 *)(param_1 + uVar41 * 8) = uVar31;
        uVar25 = FUN_08011cee(uVar25,uVar27);
        iVar46 = param_1 + iVar47 * 8;
        uVar27 = *(undefined4 *)(iVar46 + 4);
        iVar12 = param_1 + uVar41 * 8;
        uVar31 = *(undefined4 *)(iVar12 + 4);
        uVar32 = FUN_08011bfe(uVar31,uVar27);
        uVar27 = FUN_08011cee(uVar31,uVar27);
        iVar13 = param_1 + iVar48 * 8;
        uVar31 = *(undefined4 *)(iVar13 + 4);
        iVar16 = param_1 + iVar43 * 8;
        uVar33 = *(undefined4 *)(iVar16 + 4);
        uVar34 = FUN_08011bfe(uVar33,uVar31);
        uVar31 = FUN_08011cee(uVar33,uVar31);
        iVar17 = param_1 + iVar1 * 8;
        uVar33 = *(undefined4 *)(iVar17 + 4);
        iVar20 = param_1 + iVar44 * 8;
        uVar35 = *(undefined4 *)(iVar20 + 4);
        uVar36 = FUN_08011bfe(uVar35,uVar33);
        uVar33 = FUN_08011cee(uVar35,uVar33);
        iVar21 = param_1 + iVar2 * 8;
        uVar35 = *(undefined4 *)(iVar21 + 4);
        iVar42 = param_1 + iVar45 * 8;
        uVar37 = *(undefined4 *)(iVar42 + 4);
        uVar38 = FUN_08011bfe(uVar37,uVar35);
        uVar35 = FUN_08011cee(uVar37,uVar35);
        uVar37 = FUN_08011cee(uVar32,uVar36);
        uVar32 = FUN_08011bfe(uVar32,uVar36);
        uVar36 = FUN_08011cee(uVar34,uVar38);
        uVar34 = FUN_08011bfe(uVar34,uVar38);
        uVar38 = FUN_08011bfe(uVar30,uVar36);
        uVar30 = FUN_08011cee(uVar30,uVar36);
        uVar36 = FUN_08011bfe(uVar32,uVar34);
        *(undefined4 *)(iVar12 + 4) = uVar36;
        uVar32 = FUN_08011cee(uVar32,uVar34);
        uVar34 = FUN_08011cee(uVar37,uVar29);
        uVar29 = FUN_08011bfe(uVar37,uVar29);
        uVar36 = FUN_08011c3c(uVar14,uVar25);
        uVar37 = FUN_08011c3c(uVar4,uVar32);
        uVar32 = FUN_08011c3c(uVar14,uVar32);
        uVar25 = FUN_08011c3c(uVar4,uVar25);
        uVar36 = FUN_08011bfe(uVar36,uVar37);
        *(undefined4 *)(param_1 + iVar47 * 8) = uVar36;
        uVar25 = FUN_08011cee(uVar32,uVar25);
        *(undefined4 *)(iVar46 + 4) = uVar25;
        uVar25 = FUN_08011c3c(uVar10,uVar38);
        uVar32 = FUN_08011c3c(uVar7,uVar34);
        uVar34 = FUN_08011c3c(uVar10,uVar34);
        uVar36 = FUN_08011c3c(uVar7,uVar38);
        uVar25 = FUN_08011bfe(uVar25,uVar32);
        *(undefined4 *)(param_1 + iVar44 * 8) = uVar25;
        uVar25 = FUN_08011cee(uVar34,uVar36);
        *(undefined4 *)(iVar20 + 4) = uVar25;
        uVar25 = FUN_08011c3c(uVar18,uVar30);
        uVar32 = FUN_08011c3c(uVar6,uVar29);
        uVar29 = FUN_08011c3c(uVar18,uVar29);
        uVar30 = FUN_08011c3c(uVar6,uVar30);
        uVar25 = FUN_08011bfe(uVar25,uVar32);
        *(undefined4 *)(param_1 + iVar1 * 8) = uVar25;
        uVar25 = FUN_08011cee(uVar29,uVar30);
        *(undefined4 *)(iVar17 + 4) = uVar25;
        uVar25 = FUN_08011cee(uVar24,uVar28);
        uVar25 = FUN_08011c3c(uVar25,DAT_08007504);
        uVar24 = FUN_08011bfe(uVar24,uVar28);
        uVar24 = FUN_08011c3c(uVar24,DAT_08007504);
        uVar28 = FUN_08011cee(uVar31,uVar35);
        uVar28 = FUN_08011c3c(uVar28,DAT_08007504);
        uVar29 = FUN_08011bfe(uVar31,uVar35);
        uVar29 = FUN_08011c3c(uVar29,DAT_08007504);
        uVar30 = FUN_08011cee(uVar23,uVar25);
        uVar23 = FUN_08011bfe(uVar23,uVar25);
        uVar25 = FUN_08011cee(uVar26,uVar24);
        uVar24 = FUN_08011bfe(uVar26,uVar24);
        uVar26 = FUN_08011cee(uVar27,uVar28);
        uVar27 = FUN_08011bfe(uVar27,uVar28);
        uVar28 = FUN_08011cee(uVar33,uVar29);
        uVar29 = FUN_08011bfe(uVar33,uVar29);
        uVar31 = FUN_08011bfe(uVar23,uVar29);
        uVar23 = FUN_08011cee(uVar23,uVar29);
        uVar29 = FUN_08011bfe(uVar30,uVar28);
        uVar28 = FUN_08011cee(uVar30,uVar28);
        uVar30 = FUN_08011cee(uVar27,uVar24);
        uVar24 = FUN_08011bfe(uVar27,uVar24);
        uVar27 = FUN_08011cee(uVar26,uVar25);
        uVar25 = FUN_08011bfe(uVar26,uVar25);
        uVar26 = FUN_08011c3c(uVar9,uVar31);
        uVar32 = FUN_08011c3c(uVar22,uVar30);
        uVar30 = FUN_08011c3c(uVar9,uVar30);
        uVar31 = FUN_08011c3c(uVar22,uVar31);
        uVar26 = FUN_08011bfe(uVar26,uVar32);
        *(undefined4 *)(param_1 + iVar43 * 8) = uVar26;
        uVar26 = FUN_08011cee(uVar30,uVar31);
        *(undefined4 *)(iVar16 + 4) = uVar26;
        uVar26 = FUN_08011c3c(uVar19,uVar23);
        uVar30 = FUN_08011c3c(uVar3,uVar24);
        uVar24 = FUN_08011c3c(uVar19,uVar24);
        uVar23 = FUN_08011c3c(uVar3,uVar23);
        uVar26 = FUN_08011bfe(uVar26,uVar30);
        *(undefined4 *)(param_1 + iVar2 * 8) = uVar26;
        uVar23 = FUN_08011cee(uVar24,uVar23);
        *(undefined4 *)(iVar21 + 4) = uVar23;
        uVar23 = FUN_08011c3c(uVar15,uVar29);
        uVar24 = FUN_08011c3c(uVar5,uVar27);
        uVar26 = FUN_08011c3c(uVar15,uVar27);
        uVar27 = FUN_08011c3c(uVar5,uVar29);
        uVar23 = FUN_08011bfe(uVar23,uVar24);
        *(undefined4 *)(param_1 + iVar48 * 8) = uVar23;
        uVar23 = FUN_08011cee(uVar26,uVar27);
        *(undefined4 *)(iVar13 + 4) = uVar23;
        uVar23 = FUN_08011c3c(uVar11,uVar28);
        uVar24 = FUN_08011c3c(uVar8,uVar25);
        uVar25 = FUN_08011c3c(uVar11,uVar25);
        uVar26 = FUN_08011c3c(uVar8,uVar28);
        uVar23 = FUN_08011bfe(uVar23,uVar24);
        *(undefined4 *)(param_1 + iVar45 * 8) = uVar23;
        uVar23 = FUN_08011cee(uVar25,uVar26);
        *(undefined4 *)(iVar42 + 4) = uVar23;
        uVar41 = uVar41 + uVar39;
      } while (uVar41 < param_2);
      uStack_94 = uStack_94 + 1;
    } while (uStack_94 < uVar40);
    uStack_28 = (uStack_28 & 0x1fff) << 3;
    uVar39 = uVar40;
  } while (7 < uVar40);
  return;
}



/* 08007508  FUN_08007508 */

undefined8 FUN_08007508(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  
  if (param_4 == 0 && param_3 == 0) {
    return 0;
  }
  uVar5 = 0;
  if (param_4 != 0) {
    iVar3 = LZCOUNT(param_4);
    uVar1 = param_4 << iVar3;
    uVar5 = uVar1 >> iVar3 ^ param_4 | param_3;
  }
  else {
    iVar3 = LZCOUNT(param_3);
    uVar1 = param_3 << iVar3;
  }
  uVar4 = -iVar3 + 0x20;
  if (param_4 != 0) {
    uVar1 = uVar1 | param_3 >> (uVar4 & 0xff);
    uVar4 = -iVar3 + 0x40;
  }
  uVar2 = uVar1 >> 0x10;
  if (uVar5 != 0 || (uVar1 & 0xffff) != 0) {
    uVar2 = uVar2 + 1;
  }
  iVar3 = 0;
  uVar5 = 0;
  for (; param_4 < param_2 || param_2 - param_4 < (uint)(param_3 <= param_1);
      param_2 = (param_2 -
                (uVar6 * param_4 +
                uVar8 * param_3 + (int)((ulonglong)uVar6 * (ulonglong)param_3 >> 0x20))) -
                (uint)bVar10) {
    if (param_2 != 0) {
      iVar7 = LZCOUNT(param_2);
      uVar1 = param_2 << iVar7;
    }
    else {
      iVar7 = LZCOUNT(param_1);
      uVar1 = param_1 << iVar7;
    }
    uVar8 = -iVar7 + 0x20;
    if (param_2 != 0) {
      uVar1 = uVar1 | param_1 >> (uVar8 & 0xff);
      uVar8 = -iVar7 + 0x40;
    }
    uVar9 = (uVar8 - uVar4) - 0x10;
    uVar6 = uVar1 / uVar2 >> (0x20 - (uVar9 & 0x1f) & 0xff);
    uVar8 = uVar6;
    uVar1 = uVar1 / uVar2 << (uVar9 & 0x1f);
    if ((int)uVar9 < 0) {
      uVar8 = 0;
      uVar1 = uVar6;
    }
    uVar6 = uVar1;
    if (0x1f < (int)uVar9) {
      uVar6 = 0;
      uVar8 = uVar1;
    }
    if (uVar6 == 0 && uVar8 == 0) {
      uVar6 = 1;
    }
    bVar10 = CARRY4(uVar5,uVar6);
    uVar5 = uVar5 + uVar6;
    uVar1 = (uint)((ulonglong)uVar6 * (ulonglong)param_3);
    iVar3 = iVar3 + uVar8 + bVar10;
    bVar10 = param_1 < uVar1;
    param_1 = param_1 - uVar1;
  }
  return CONCAT44(iVar3,uVar5);
}



/* 080075f6  FUN_080075f6 */

undefined8 FUN_080075f6(uint *param_1,uint *param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  byte *pbVar5;
  byte bVar6;
  undefined2 uVar7;
  byte in_r12;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  
  puVar4 = param_2;
  if (3 < param_3) {
    uVar8 = (uint)param_1 & 3;
    puVar2 = param_1;
    uVar9 = uVar8;
    if (uVar8 != 0) {
      bVar6 = (byte)*param_2;
      puVar4 = (uint *)((int)param_2 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_2 + 2);
        uVar9 = (uint)*(byte *)((int)param_2 + 1);
      }
      *(byte *)param_1 = bVar6;
      param_2 = puVar4;
      if (uVar8 < 2) {
        param_2 = (uint *)((int)puVar4 + 1);
        bVar6 = (byte)*puVar4;
      }
      param_3 = (param_3 + uVar8) - 4;
      puVar4 = (uint *)((int)param_1 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_1 + 2);
        *(byte *)((int)param_1 + 1) = (byte)uVar9;
      }
      puVar2 = puVar4;
      if (uVar8 < 2) {
        puVar2 = (uint *)((int)puVar4 + 1);
        *(byte *)puVar4 = bVar6;
      }
    }
    param_4 = (uint)param_2 & 3;
    if (param_4 == 0) {
      uVar9 = 0;
      while (uVar8 = param_3 - 0x20, 0x1f < param_3) {
        uVar9 = param_2[1];
        uVar10 = param_2[2];
        uVar11 = param_2[3];
        *puVar2 = *param_2;
        puVar2[1] = uVar9;
        puVar2[2] = uVar10;
        puVar2[3] = uVar11;
        uVar9 = param_2[4];
        uVar10 = param_2[5];
        uVar11 = param_2[6];
        uVar12 = param_2[7];
        param_2 = param_2 + 8;
        puVar2[4] = uVar9;
        puVar2[5] = uVar10;
        puVar2[6] = uVar11;
        puVar2[7] = uVar12;
        puVar2 = puVar2 + 8;
        param_3 = uVar8;
      }
      if ((uVar8 & 0x10) != 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        uVar11 = param_2[2];
        uVar12 = param_2[3];
        param_2 = param_2 + 4;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2[2] = uVar11;
        puVar2[3] = uVar12;
        puVar2 = puVar2 + 4;
      }
      if ((int)(param_3 << 0x1c) < 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        param_2 = param_2 + 2;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2 = puVar2 + 2;
      }
      puVar3 = puVar2;
      puVar4 = param_2;
      if ((uVar8 & 4) != 0) {
        puVar4 = param_2 + 1;
        uVar9 = *param_2;
        puVar3 = puVar2 + 1;
        *puVar2 = uVar9;
      }
      uVar7 = (undefined2)uVar9;
      if ((uVar8 & 3) != 0) {
        bVar1 = (uVar8 & 2) != 0;
        param_3 = param_3 << 0x1f;
        bVar13 = (int)param_3 < 0;
        puVar2 = puVar4;
        if (bVar1) {
          puVar2 = (uint *)((int)puVar4 + 2);
          uVar7 = (undefined2)*puVar4;
        }
        puVar4 = puVar2;
        if (bVar13) {
          puVar4 = (uint *)((int)puVar2 + 1);
          param_3 = (uint)(byte)*puVar2;
        }
        puVar2 = puVar3;
        if (bVar1) {
          puVar2 = (uint *)((int)puVar3 + 2);
          *(undefined2 *)puVar3 = uVar7;
        }
        puVar3 = puVar2;
        if (bVar13) {
          puVar3 = (uint *)((int)puVar2 + 1);
          *(byte *)puVar2 = (byte)param_3;
        }
        return CONCAT44(puVar4,puVar3);
      }
      return CONCAT44(puVar4,puVar3);
    }
    while( true ) {
      in_r12 = (byte)uVar9;
      if (param_3 < 8) break;
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_2 = param_2 + 2;
      uVar9 = *puVar4;
      *puVar2 = param_4;
      puVar2[1] = uVar9;
      puVar2 = puVar2 + 2;
      param_3 = param_3 - 8;
    }
    param_3 = param_3 - 4;
    param_1 = puVar2;
    puVar4 = param_2;
    if (-1 < (int)param_3) {
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_1 = puVar2 + 1;
      *puVar2 = param_4;
    }
  }
  bVar6 = (byte)param_4;
  bVar1 = (param_3 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar13 = (int)param_3 < 0;
  if (bVar1) {
    pbVar5 = (byte *)((int)puVar4 + 1);
    bVar6 = (byte)*puVar4;
    puVar4 = (uint *)((int)puVar4 + 2);
    in_r12 = *pbVar5;
  }
  puVar2 = puVar4;
  if (bVar13) {
    puVar2 = (uint *)((int)puVar4 + 1);
    param_3 = (uint)(byte)*puVar4;
  }
  if (bVar1) {
    pbVar5 = (byte *)((int)param_1 + 1);
    *(byte *)param_1 = bVar6;
    param_1 = (uint *)((int)param_1 + 2);
    *pbVar5 = in_r12;
  }
  puVar4 = param_1;
  if (bVar13) {
    puVar4 = (uint *)((int)param_1 + 1);
    *(byte *)param_1 = (byte)param_3;
  }
  return CONCAT44(puVar2,puVar4);
}



/* 08007680  FUN_08007680 */

undefined8 FUN_08007680(undefined4 *param_1,byte *param_2,uint param_3,undefined4 param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  bool bVar11;
  
  while (uVar2 = param_3 - 0x20, 0x1f < param_3) {
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    *param_1 = *(undefined4 *)param_2;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_4 = *(undefined4 *)(param_2 + 0x10);
    uVar8 = *(undefined4 *)(param_2 + 0x14);
    uVar9 = *(undefined4 *)(param_2 + 0x18);
    uVar10 = *(undefined4 *)(param_2 + 0x1c);
    param_2 = param_2 + 0x20;
    param_1[4] = param_4;
    param_1[5] = uVar8;
    param_1[6] = uVar9;
    param_1[7] = uVar10;
    param_1 = param_1 + 8;
    param_3 = uVar2;
  }
  if ((uVar2 & 0x10) != 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    param_2 = param_2 + 0x10;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_1 = param_1 + 4;
  }
  if ((int)(param_3 << 0x1c) < 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    param_2 = param_2 + 8;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1 = param_1 + 2;
  }
  puVar4 = param_1;
  pbVar5 = param_2;
  if ((uVar2 & 4) != 0) {
    pbVar5 = param_2 + 4;
    param_4 = *(undefined4 *)param_2;
    puVar4 = param_1 + 1;
    *param_1 = param_4;
  }
  uVar7 = (undefined2)param_4;
  if ((uVar2 & 3) == 0) {
    return CONCAT44(pbVar5,puVar4);
  }
  bVar1 = (uVar2 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar11 = (int)param_3 < 0;
  pbVar6 = pbVar5;
  if (bVar1) {
    pbVar6 = pbVar5 + 2;
    uVar7 = *(undefined2 *)pbVar5;
  }
  pbVar5 = pbVar6;
  if (bVar11) {
    pbVar5 = pbVar6 + 1;
    param_3 = (uint)*pbVar6;
  }
  puVar3 = puVar4;
  if (bVar1) {
    puVar3 = (undefined4 *)((int)puVar4 + 2);
    *(undefined2 *)puVar4 = uVar7;
  }
  puVar4 = puVar3;
  if (bVar11) {
    puVar4 = (undefined4 *)((int)puVar3 + 1);
    *(char *)puVar3 = (char)param_3;
  }
  return CONCAT44(pbVar5,puVar4);
}



/* 080076e4  FUN_080076e4 */

undefined4 * FUN_080076e4(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  if (param_2 < 4) {
    if ((param_2 & 2) != 0) {
      puVar2 = (undefined1 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
      param_1 = (undefined4 *)((int)param_1 + 2);
      *puVar2 = 0;
    }
    puVar1 = param_1;
    if ((int)(param_2 << 0x1f) < 0) {
      puVar1 = (undefined4 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
    }
    return puVar1;
  }
  if (((uint)param_1 & 3) != 0) {
    iVar5 = 4 - ((uint)param_1 & 3);
    puVar1 = param_1;
    if (iVar5 != 2) {
      puVar1 = (undefined4 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
    }
    param_1 = puVar1;
    if (1 < iVar5) {
      param_1 = (undefined4 *)((int)puVar1 + 2);
      *(undefined2 *)puVar1 = 0;
    }
    param_2 = param_2 - iVar5;
  }
  bVar6 = 0x1f < param_2;
  param_2 = param_2 - 0x20;
  do {
    if (bVar6) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = 0;
      param_1 = param_1 + 8;
      bVar6 = 0x1f < param_2;
      param_2 = param_2 - 0x20;
    }
  } while (bVar6);
  if ((param_2 & 0x10) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
  }
  if ((int)(param_2 << 0x1c) < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  uVar4 = param_2 << 0x1e;
  puVar1 = param_1;
  if ((param_2 << 0x1c & 0x40000000) != 0) {
    puVar1 = param_1 + 1;
    *param_1 = 0;
  }
  if (uVar4 != 0) {
    puVar3 = puVar1;
    if ((int)uVar4 < 0) {
      puVar3 = (undefined4 *)((int)puVar1 + 2);
      *(undefined2 *)puVar1 = 0;
    }
    puVar1 = puVar3;
    if ((uVar4 & 0x40000000) != 0) {
      puVar1 = (undefined4 *)((int)puVar3 + 1);
      *(undefined1 *)puVar3 = 0;
    }
    return puVar1;
  }
  return puVar1;
}



/* 08007728  FUN_08007728 */

undefined4 * FUN_08007728(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  bVar4 = 0x1f < param_2;
  param_2 = param_2 - 0x20;
  do {
    if (bVar4) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = 0;
      param_1 = param_1 + 8;
      bVar4 = 0x1f < param_2;
      param_2 = param_2 - 0x20;
    }
  } while (bVar4);
  if ((param_2 & 0x10) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
  }
  if ((int)(param_2 << 0x1c) < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  uVar3 = param_2 << 0x1e;
  puVar2 = param_1;
  if ((param_2 << 0x1c & 0x40000000) != 0) {
    puVar2 = param_1 + 1;
    *param_1 = 0;
  }
  if (uVar3 != 0) {
    puVar1 = puVar2;
    if ((int)uVar3 < 0) {
      puVar1 = (undefined4 *)((int)puVar2 + 2);
      *(undefined2 *)puVar2 = 0;
    }
    puVar2 = puVar1;
    if ((uVar3 & 0x40000000) != 0) {
      puVar2 = (undefined4 *)((int)puVar1 + 1);
      *(undefined1 *)puVar1 = 0;
    }
    return puVar2;
  }
  return puVar2;
}



/* 08007786  FUN_08007786 */

void FUN_08007786(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_08007794();
  *puVar1 = param_1;
  return;
}



/* 08007794  FUN_08007794 */

undefined4 FUN_08007794(void)

{
  return DAT_08007798;
}



/* 0800779c  FUN_0800779c */

undefined4 FUN_0800779c(void)

{
  return DAT_080077a0;
}



/* 080077a4  FUN_080077a4 */

void FUN_080077a4(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_0800779c();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_08005354();
  puVar2 = (undefined4 *)*puVar3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  return;
}



/* 080077ee  FUN_080077ee */

/* WARNING: This function may have set the stack pointer */

void FUN_080077ee(undefined4 param_1,undefined4 param_2)

{
  FUN_080052f8();
  FUN_08007800(param_1,param_2);
  (*DAT_08005360)();
  (*DAT_08005364)();
                    /* WARNING: Could not recover jumptable at 0x0800533c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_08005368)();
  return;
}



/* 08007800  FUN_08007800 */

void FUN_08007800(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0800780e  FUN_0800780e */

void FUN_0800780e(uint *param_1,uint param_2)

{
  *param_1 = ~param_2;
  return;
}



/* 08007814  FUN_08007814 */

void FUN_08007814(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xfffffffe;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 1;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* 08007826  FUN_08007826 */

void FUN_08007826(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xfffffeff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x100;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* 08007838  FUN_08007838 */

void FUN_08007838(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xffefffff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x100000;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* 0800784a  FUN_0800784a */

uint FUN_0800784a(int param_1)

{
  return *(uint *)(param_1 + 0x4c) & 0xffff;
}



/* 08007850  FUN_08007850 */

bool FUN_08007850(uint *param_1,uint param_2)

{
  return (*param_1 & param_2) != 0;
}



/* 08007860  FUN_08007860 */

void FUN_08007860(int param_1,uint *param_2)

{
  *(uint *)(param_1 + 4) =
       *(uint *)(param_1 + 4) & 0xfff0feff | (uint)(byte)param_2[1] << 8 | *param_2;
  *(uint *)(param_1 + 8) =
       *(uint *)(param_1 + 8) & DAT_080078a8 | (uint)*(byte *)((int)param_2 + 5) << 1 |
       param_2[3] | param_2[2];
  *(uint *)(param_1 + 0x2c) =
       *(uint *)(param_1 + 0x2c) & 0xff0fffff | ((byte)param_2[4] - 1 & 0xff) << 0x14;
  return;
}



/* 080078ac  FUN_080078ac */

void FUN_080078ac(int param_1,uint param_2,uint param_3,int param_4)

{
  uint uVar1;
  
  if (param_2 < 10) {
    *(uint *)(param_1 + 0x10) =
         param_4 << (param_2 * 3 & 0xff) | *(uint *)(param_1 + 0x10) & ~(7 << (param_2 * 3 & 0xff));
  }
  else {
    uVar1 = (param_2 - 10) * 3;
    *(uint *)(param_1 + 0xc) =
         param_4 << (uVar1 & 0xff) | *(uint *)(param_1 + 0xc) & ~(7 << (uVar1 & 0xff));
  }
  if (param_3 < 7) {
    uVar1 = (param_3 - 1) * 5;
    *(uint *)(param_1 + 0x34) =
         param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x34) & ~(0x1f << (uVar1 & 0xff));
    return;
  }
  if (param_3 < 0xd) {
    uVar1 = (param_3 - 7) * 5;
    *(uint *)(param_1 + 0x30) =
         param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x30) & ~(0x1f << (uVar1 & 0xff));
    return;
  }
  uVar1 = (param_3 - 0xd) * 5;
  *(uint *)(param_1 + 0x2c) =
       param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x2c) & ~(0x1f << (uVar1 & 0xff));
  return;
}



/* 0800793e  FUN_0800793e */

void FUN_0800793e(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xffafffff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x500000;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* 08007950  FUN_08007950 */

void FUN_08007950(undefined4 *param_1)

{
  *param_1 = 0;
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  return;
}



/* 08007964  FUN_08007964 */

void FUN_08007964(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  iVar1 = DAT_08007a30;
  *(undefined1 *)(DAT_08007a30 + 0xbc0) = 0x10;
  *(char *)(iVar1 + 0xbc1) = -0x5c - *(char *)(iVar1 + 0xbc0);
  FUN_0800a0e8(DAT_08007a34,0x40000000,iVar1 + 0x6a0);
  FUN_0800a0e8(DAT_08007a34,DAT_08007a38,DAT_08007a3c);
  FUN_0800a0e8(DAT_08007a34,DAT_08007a40,DAT_08007a44);
  FUN_0800a0e8(DAT_08007a34,DAT_08007a40,DAT_08007a48);
  iVar1 = DAT_08007a30;
  *(undefined2 *)(DAT_08007a30 + 2) = 0x80;
  *(undefined1 *)(iVar1 + 4) = 0x80;
  *(undefined2 *)(iVar1 + 6) = 0x11;
  *(undefined2 *)(iVar1 + 8) = 0xa4;
  iVar2 = DAT_08007a30;
  *(short *)(DAT_08007a30 + 0xc) = *(short *)(iVar1 + 2) << 1;
  iVar1 = DAT_08007a30;
  *(short *)(DAT_08007a30 + 0xe) = (short)((int)(uint)*(ushort *)(iVar2 + 0xc) >> 1);
  *(undefined4 *)(iVar1 + 0xbc4) = DAT_08007a4c;
  uVar3 = FUN_08008530(*(undefined4 *)(iVar1 + 0xbc4));
  *(undefined2 *)(DAT_08007a30 + 0xbc8) = uVar3;
  return;
}



/* 08007a50  FUN_08007a50 */

void FUN_08007a50(void)

{
  FUN_080080c0();
  FUN_08009fa4();
  FUN_0800f2e8();
  return;
}



/* 08007a60  FUN_08007a60 */

void FUN_08007a60(void)

{
  if (*DAT_08007e58 < 0xb) {
                    /* WARNING: Could not recover jumptable at 0x08007a86. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_08007a86::switchdataD_08007a8a +
              (uint)(&switchD_08007a86::switchdataD_08007a8a)[*DAT_08007e58] * 2))();
    return;
  }
  *DAT_08007f84 = 1;
  return;
}



/* 08007f88  FUN_08007f88 */

undefined4 FUN_08007f88(void)

{
  return 1;
}



/* 08007f8c  FUN_08007f8c */

void FUN_08007f8c(undefined1 *param_1)

{
  *param_1 = 1;
  return;
}



/* 08007f92  BusFault_Handler */

void BusFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 08007f94  FUN_08007f94 */

void FUN_08007f94(void)

{
  FUN_08009470(*(undefined2 *)(DAT_08007ff0 + 0xbc8));
  if (*(char *)(DAT_08007ff4 + 0x98) == '\0') {
    FUN_080086bc(DAT_08007ff8,1);
  }
  else if (*(char *)(DAT_08007ff4 + 0x98) == '\x01') {
    FUN_080086bc(DAT_08007ffc,1);
  }
  else if (*(char *)(DAT_08007ff4 + 0x98) == '\x02') {
    FUN_080086bc(DAT_08008000,1);
  }
  else if (*(char *)(DAT_08007ff4 + 0x98) == '\a') {
    FUN_080086bc(DAT_08008004,0xa4);
  }
  return;
}



/* 08008008  FUN_08008008 */

bool FUN_08008008(void)

{
  return *(char *)(DAT_08008024 + 0xb) == '\x01';
}



/* 08008028  FUN_08008028 */

void FUN_08008028(void)

{
  int iVar1;
  
  FUN_08009470(*(undefined2 *)(DAT_080080a4 + 0xbc8));
  iVar1 = DAT_080080a4;
  *(undefined1 *)(DAT_080080a4 + 10) = 1;
  *(undefined1 *)(iVar1 + 0xb) = 0;
  *(undefined1 *)(iVar1 + 0xbc2) = 0;
  if (*(char *)(DAT_080080a8 + 0x98) == '\0') {
    FUN_080086bc(DAT_080080ac,0xa4);
  }
  else if (*(char *)(DAT_080080a8 + 0x98) == '\x01') {
    FUN_080086bc(DAT_080080b0,0xa4);
  }
  else if (*(char *)(DAT_080080a8 + 0x98) == '\x02') {
    FUN_080086bc(DAT_080080b4,0xa4);
  }
  else if (*(char *)(DAT_080080a8 + 0x98) == '\a') {
    FUN_080086bc(DAT_080080b8,0xa4);
  }
  FUN_08008654(DAT_080080a4 + 0x10,*(undefined2 *)(DAT_080080a4 + 8));
  FUN_08009c4e(DAT_080080bc,1);
  return;
}



/* 080080c0  FUN_080080c0 */

void FUN_080080c0(void)

{
  FUN_080084c0();
  FUN_080080d0();
  FUN_08007964();
  return;
}



/* 080080d0  FUN_080080d0 */

void FUN_080080d0(void)

{
  FUN_0800d8c4();
  return;
}



/* 080080d8  FUN_080080d8 */

void FUN_080080d8(void)

{
  FUN_0800d8d4();
  return;
}



/* 080080e0  FUN_080080e0 */

undefined4 FUN_080080e0(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  
  iVar1 = DAT_08008304;
  iVar3 = 0;
  uVar4 = 0;
  cVar5 = *(char *)(DAT_08008304 + 0xce3);
  if (cVar5 == '\0') {
    *(undefined1 *)(DAT_08008304 + 0xce2) = 0;
    FUN_080094e8(iVar1 + 0xcd6 + (uint)*(byte *)(iVar1 + 0xce4) * 2);
    iVar1 = DAT_08008304;
    *(char *)(DAT_08008304 + 0xce4) = *(char *)(DAT_08008304 + 0xce4) + '\x01';
    if (5 < *(byte *)(iVar1 + 0xce4)) {
      *(undefined1 *)(iVar1 + 0xce4) = 0;
      *(undefined1 *)(iVar1 + 0xce2) = 1;
      *(undefined1 *)(iVar1 + 0xce3) = 1;
    }
  }
  else if (cVar5 == '\x01') {
    if (*(char *)(DAT_08008304 + 0xce2) == '\x01') {
      *(undefined2 *)(DAT_08008304 + 0xcd2) = *(undefined2 *)(DAT_08008304 + 0xcd6);
      *(undefined2 *)(iVar1 + 0xcd4) = *(undefined2 *)(iVar1 + 0xcd6);
      for (uVar2 = 0; uVar2 < 6; uVar2 = uVar2 + 1 & 0xff) {
        iVar3 = iVar3 + (uint)*(ushort *)(DAT_08008308 + uVar2 * 2);
        if (*(ushort *)(DAT_08008304 + 0xcd2) < *(ushort *)(DAT_08008308 + uVar2 * 2)) {
          *(undefined2 *)(DAT_08008304 + 0xcd2) = *(undefined2 *)(DAT_08008308 + uVar2 * 2);
        }
        else if (*(ushort *)(DAT_08008308 + uVar2 * 2) < *(ushort *)(DAT_08008304 + 0xcd4)) {
          *(undefined2 *)(DAT_08008304 + 0xcd4) = *(undefined2 *)(DAT_08008308 + uVar2 * 2);
        }
      }
      uVar6 = FUN_080084d0((iVar3 - (uint)*(ushort *)(DAT_08008304 + 0xcd2)) -
                           (uint)*(ushort *)(DAT_08008304 + 0xcd4) >> 2 & 0xffff);
      uVar2 = DAT_08008308;
      cVar5 = 0xd5 < DAT_08008308;
      *(undefined4 *)(DAT_08008308 - 0x16) = uVar6;
      uVar7 = FUN_08011ba8(*(undefined4 *)(uVar2 - 0x16));
      uVar7 = FUN_080119d4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_0800830c,
                           (int)((ulonglong)DAT_0800830c >> 0x20));
      FUN_080113c4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_08008314,
                   (int)((ulonglong)DAT_08008314 >> 0x20));
      uVar6 = FUN_080111f8();
      iVar1 = DAT_08008304;
      *(undefined4 *)(DAT_08008304 + 0xcc4) = uVar6;
      if (*(char *)(iVar1 + 0xcd0) == '\0') {
        *(undefined1 *)(iVar1 + 0xcd0) = 1;
        uVar6 = FUN_0800b6d4(*(undefined4 *)(iVar1 + 0xcc0));
        uVar7 = FUN_08011ba8(uVar6);
        FUN_08011968((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_08008320,
                     (int)((ulonglong)DAT_08008320 >> 0x20));
        if (cVar5 == '\0') {
          *(undefined4 *)(DAT_08008308 - 0xe) = DAT_0800831c;
        }
        else {
          *(undefined4 *)(DAT_08008308 - 0xe) = *(undefined4 *)(DAT_08008308 - 0x12);
        }
      }
      uVar6 = FUN_0800b6d4(*(undefined4 *)(DAT_08008308 - 0x12));
      uVar2 = DAT_08008308;
      cVar5 = 0xd5 < DAT_08008308;
      *(undefined4 *)(DAT_08008308 - 10) = uVar6;
      uVar7 = FUN_08011ba8(*(undefined4 *)(uVar2 - 10));
      FUN_08011968((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_08008328,
                   (int)((ulonglong)DAT_08008328 >> 0x20));
      if (cVar5 == '\0') {
        if ((float)*(undefined8 *)(DAT_08008308 - 0x12) <=
            (float)((ulonglong)*(undefined8 *)(DAT_08008308 - 0x12) >> 0x20)) {
          *(undefined1 *)(DAT_08008304 + 0xcd1) = 2;
        }
        else {
          *(undefined1 *)(DAT_08008304 + 0xcd1) = 1;
        }
        *(undefined4 *)(DAT_08008308 - 0xe) = *(undefined4 *)(DAT_08008308 - 0x12);
        uVar4 = 1;
      }
      *(undefined1 *)(DAT_08008304 + 0xce3) = 2;
    }
  }
  else if (cVar5 == '\x02') {
    *(undefined1 *)(DAT_08008304 + 0xce3) = 0;
  }
  return uVar4;
}



/* 08008330  FUN_08008330 */

void FUN_08008330(void)

{
  bool bVar1;
  char *pcVar2;
  undefined2 uVar3;
  int iVar4;
  undefined4 uVar5;
  char cVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  bVar1 = *(float *)(DAT_08008494 + 0xcc) == 0.0;
  iVar4 = DAT_08008494;
  do {
    if (bVar1) {
      return;
    }
    pcVar2 = (char *)(iVar4 + 0xd1);
    bVar1 = true;
    iVar4 = 0;
  } while (*pcVar2 == '\0');
  cVar6 = *(char *)(DAT_08008498 + 0xcd1) != '\0';
  if (*(char *)(DAT_08008498 + 0xcd1) == '\x01') {
    uVar7 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xcc));
    uVar7 = FUN_0801176c((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_0800849c,
                         (int)((ulonglong)DAT_0800849c >> 0x20));
    uVar8 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xe8));
    FUN_0801125c((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),(int)uVar7,
                 (int)((ulonglong)uVar7 >> 0x20));
    uVar5 = FUN_080111f8();
    *(undefined4 *)(DAT_08008498 + 0xce8) = uVar5;
  }
  else {
    cVar6 = 1 < *(byte *)(DAT_08008498 + 0xcd1);
    if (*(byte *)(DAT_08008498 + 0xcd1) == 2) {
      uVar7 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xcc));
      uVar7 = FUN_0801176c((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_0800849c,
                           (int)((ulonglong)DAT_0800849c >> 0x20));
      uVar7 = FUN_0801176c((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_080084a4,
                           (int)((ulonglong)DAT_080084a4 >> 0x20));
      uVar8 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xe8));
      FUN_0801125c((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),(int)uVar7,
                   (int)((ulonglong)uVar7 >> 0x20));
      uVar5 = FUN_080111f8();
      *(undefined4 *)(DAT_08008498 + 0xce8) = uVar5;
    }
  }
  uVar7 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xe8));
  FUN_08011968((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_080084ac,
               (int)((ulonglong)DAT_080084ac >> 0x20));
  if (cVar6 == '\0') {
    *(undefined4 *)(DAT_08008494 + 0xe8) = DAT_080084b4;
  }
  uVar7 = FUN_08011ba8(*(undefined4 *)(DAT_08008494 + 0xe8));
  FUN_0801125c((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_080084b8,
               (int)((ulonglong)DAT_080084b8 >> 0x20));
  uVar5 = FUN_080111f8();
  iVar4 = DAT_08008498;
  *(undefined4 *)(DAT_08008498 + 0xbc4) = uVar5;
  uVar3 = FUN_08008530(*(undefined4 *)(iVar4 + 0xbc4));
  *(undefined2 *)(DAT_08008498 + 0xbc8) = uVar3;
  return;
}



/* 080084c0  FUN_080084c0 */

void FUN_080084c0(void)

{
  FUN_0800d8e4();
  return;
}



/* 080084c8  FUN_080084c8 */

void FUN_080084c8(void)

{
  FUN_0800d8f4();
  return;
}



/* 080084d0  FUN_080084d0 */

undefined4 FUN_080084d0(undefined4 param_1)

{
  undefined4 uVar1;
  undefined8 uVar2;
  
  uVar2 = FUN_080116ce(DAT_0800851c,param_1);
  uVar2 = FUN_0801176c((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)DAT_08008520,
                       (int)((ulonglong)DAT_08008520 >> 0x20));
  FUN_080113c4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)DAT_08008528,
               (int)((ulonglong)DAT_08008528 >> 0x20));
  uVar1 = FUN_080111f8();
  return uVar1;
}



/* 08008530  FUN_08008530 */

undefined2 FUN_08008530(void)

{
  undefined2 uVar1;
  undefined8 uVar2;
  
  uVar2 = FUN_08011ba8();
  uVar2 = FUN_080113c4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)DAT_08008578,
                       (int)((ulonglong)DAT_08008578 >> 0x20));
  FUN_0801176c((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),(int)DAT_08008580,
               (int)((ulonglong)DAT_08008580 >> 0x20));
  uVar1 = FUN_08011674();
  return uVar1;
}



/* 08008588  FUN_08008588 */

void FUN_08008588(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 & 0xff);
  if (param_2 == 0) {
    uVar1 = *DAT_080085a0 & ~uVar1;
  }
  else {
    uVar1 = uVar1 | *DAT_080085a0;
  }
  *DAT_080085a0 = uVar1;
  return;
}



/* 080085a4  FUN_080085a4 */

void FUN_080085a4(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = ((int)DAT_080085bc >> 0x12) << (param_1 & 0xff);
  if (param_2 == 0) {
    uVar1 = *DAT_080085bc & ~uVar1;
  }
  else {
    uVar1 = uVar1 | *DAT_080085bc;
  }
  *DAT_080085bc = uVar1;
  return;
}



/* 080085c0  FUN_080085c0 */

void FUN_080085c0(uint param_1,uint *param_2)

{
  *DAT_080085f0 =
       (*param_2 | param_2[1] | param_2[3] | param_2[2]) << (param_1 & 0xff) |
       *DAT_080085f0 & ~(0xffe << (param_1 & 0xff));
  return;
}



/* 080085f4  FUN_080085f4 */

void FUN_080085f4(int param_1,undefined4 param_2)

{
  *(undefined4 *)(&DAT_40007414 + param_1) = param_2;
  return;
}



/* 0800862c  FUN_0800862c */

void FUN_0800862c(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}



/* 08008638  DMA1_Ch1_IRQHandler */

/* WARNING: Removing unreachable block (ram,0x080087c6) */
/* WARNING: Removing unreachable block (ram,0x080087c8) */

void DMA1_Ch1_IRQHandler(void)

{
  int iVar1;
  
  iVar1 = FUN_080087f4(2);
  if (iVar1 == 1) {
    FUN_08009380();
    *(undefined4 *)(DAT_080087d4 + 4) = 2;
    return;
  }
  return;
}



/* 08008654  FUN_08008654 */

void FUN_08008654(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  
  uVar1 = DAT_080086b4;
  FUN_08008878(DAT_080086b4);
  FUN_080087d8(&local_40);
  local_40 = DAT_080086b8;
  local_30 = 0;
  uStack_2c = 0x80;
  local_38 = 0;
  local_28 = 0x100;
  local_24 = 0x400;
  local_20 = 0x20;
  local_1c = 0x2000;
  uStack_18 = 0;
  uStack_3c = param_1;
  uStack_34 = param_2;
  FUN_08008824(uVar1,&local_40);
  FUN_080087a8(0xe);
  FUN_08008814(uVar1,2,1);
  FUN_08008794(uVar1,1);
  return;
}



/* 080086bc  FUN_080086bc */

void FUN_080086bc(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  
  uVar1 = DAT_08008718;
  FUN_08008878(DAT_08008718);
  FUN_080087d8(&local_40);
  local_40 = DAT_0800871c;
  local_38 = 0x10;
  local_30 = 0;
  uStack_2c = 0x80;
  local_28 = 0x100;
  local_24 = 0x400;
  local_20 = 0x20;
  local_1c = 0x2000;
  uStack_18 = 0;
  uStack_3c = param_1;
  uStack_34 = param_2;
  FUN_08008824(uVar1,&local_40);
  FUN_08008814(uVar1,2,1);
  FUN_08008794(uVar1,1);
  return;
}



/* 08008720  FUN_08008720 */

void FUN_08008720(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  uVar1 = DAT_08008770;
  FUN_08008878(DAT_08008770);
  FUN_080087d8(&local_40);
  local_38 = 0x10;
  local_30 = 0x40;
  local_2c = 0x80;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0x2000;
  local_18 = 0x4000;
  local_40 = param_2;
  uStack_3c = param_1;
  uStack_34 = param_3;
  FUN_08008824(uVar1,&local_40);
  FUN_08008794(uVar1,1);
  return;
}



/* 08008774  DMA2_Ch3_IRQHandler */

void DMA2_Ch3_IRQHandler(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  bool bVar5;
  
  uVar1 = DAT_08008790;
  iVar3 = FUN_080087f4(DAT_08008790);
  puVar2 = DAT_080087d0;
  if (iVar3 != 1) {
    return;
  }
  bVar5 = (uVar1 & 0x10000000) != 0;
  puVar4 = DAT_080087d4;
  if (bVar5) {
    *DAT_080087d0 = uVar1;
    puVar4 = puVar2;
  }
  if (!bVar5) {
    puVar4[1] = uVar1;
  }
  return;
}



/* 08008794  FUN_08008794 */

void FUN_08008794(uint *param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xfffe;
  }
  else {
    uVar1 = *param_1 | 1;
  }
  *param_1 = uVar1;
  return;
}



/* 080087a8  FUN_080087a8 */

void FUN_080087a8(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  bool bVar3;
  
  puVar1 = DAT_080087b8;
  bVar3 = (param_1 & 0x10000000) != 0;
  puVar2 = DAT_080087bc;
  if (bVar3) {
    *DAT_080087b8 = param_1;
    puVar2 = puVar1;
  }
  if (!bVar3) {
    puVar2[1] = param_1;
  }
  return;
}



/* 080087d8  FUN_080087d8 */

void FUN_080087d8(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  return;
}



/* 080087f4  FUN_080087f4 */

bool FUN_080087f4(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0800880c;
  if ((param_1 & 0x10000000) == 0) {
    puVar1 = DAT_08008810;
  }
  return (*puVar1 & param_1) != 0;
}



/* 08008814  FUN_08008814 */

void FUN_08008814(uint *param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = *param_1 & ~param_2;
  }
  else {
    param_2 = param_2 | *param_1;
  }
  *param_1 = param_2;
  return;
}



/* 08008824  FUN_08008824 */

void FUN_08008824(uint *param_1,uint *param_2)

{
  *param_1 = *param_1 & 0xffff800f |
             param_2[2] | param_2[8] | param_2[4] | param_2[5] | param_2[6] | param_2[7] |
             param_2[9] | param_2[10];
  param_1[1] = param_2[3];
  param_1[2] = *param_2;
  param_1[3] = param_2[1];
  return;
}



/* 08008878  FUN_08008878 */

void FUN_08008878(uint *param_1)

{
  uint uVar1;
  uint *puVar2;
  
  *param_1 = *param_1 & 0xfffe;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_1 == DAT_08008948) {
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf;
  }
  else if (param_1 == DAT_08008950) {
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf0;
  }
  else if (param_1 == DAT_08008954) {
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf00;
  }
  else if (param_1 == DAT_08008958) {
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf000;
  }
  else if (param_1 == DAT_0800895c) {
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf0000;
  }
  else {
    if (param_1 != DAT_08008960) {
      if (param_1 == DAT_08008964) {
        *(uint *)(DAT_0800894c + 4) = *(uint *)(DAT_0800894c + 4) | 0xf000000;
        return;
      }
      puVar2 = DAT_08008968 + -1;
      if (param_1 == DAT_08008968) {
        uVar1 = *puVar2 | 0xf;
      }
      else if (param_1 == DAT_0800896c) {
        uVar1 = *puVar2 | 0xf0;
      }
      else if (param_1 == DAT_08008970) {
        uVar1 = *puVar2 | 0xf00;
      }
      else {
        if (param_1 != DAT_08008974) {
          if (param_1 == DAT_08008978) {
            *puVar2 = *puVar2 | 0xf0000;
            return;
          }
          return;
        }
        uVar1 = *puVar2 | 0xf000;
      }
      *puVar2 = uVar1;
      return;
    }
    uVar1 = *(uint *)(DAT_0800894c + 4) | 0xf00000;
  }
  *(uint *)(DAT_0800894c + 4) = uVar1;
  return;
}



/* 0800897c  DebugMon_Handler */

void DebugMon_Handler(void)

{
  return;
}



/* 0800897e  FUN_0800897e */

void FUN_0800897e(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_0800eee4(param_1,param_2,param_3,param_4,param_5);
  return;
}



/* 080089a4  FUN_080089a4 */

void FUN_080089a4(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08008a6c;
  if (0x83fffff < param_1) {
    iVar2 = FUN_08008cf8(0xffffffff);
    if (iVar2 != 4) {
      return;
    }
    *(uint *)(iVar1 + 0x90) = *(uint *)(iVar1 + 0x90) | 2;
    *(uint *)(iVar1 + 0x94) = param_1;
    *(uint *)(iVar1 + 0x90) = *(uint *)(iVar1 + 0x90) | 0x40;
    FUN_08008cf8(0xffffffff);
    *(uint *)(iVar1 + 0x90) = *(uint *)(iVar1 + 0x90) & 0xfffffffd;
    return;
  }
  if (param_1 <= DAT_08008a70) {
    iVar2 = FUN_08008c30(0x10000000);
    if (iVar2 != 4) {
      return;
    }
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 2;
    *(uint *)(iVar1 + 0x14) = param_1;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x40;
    FUN_08008c30(0x10000000);
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xfffffffd;
    return;
  }
  if (0x7ffff < param_1 + 0xf7f80000) {
    return;
  }
  iVar2 = FUN_08008c94(0x10000000);
  if (iVar2 != 4) {
    return;
  }
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 2;
  *(uint *)(iVar1 + 0x54) = param_1;
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 0x40;
  FUN_08008c94(0x10000000);
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) & 0xfffffffd;
  return;
}



/* 08008a74  FUN_08008a74 */

void FUN_08008a74(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  iVar1 = DAT_08008aec;
  uVar3 = 0xa5;
  if ((*(uint *)(DAT_08008aec + 0x1c) & 2) != 0) {
    uVar3 = 0;
  }
  iVar2 = FUN_08008d68(0x10000000);
  if (iVar2 == 4) {
    *(undefined4 *)(iVar1 + 8) = DAT_08008af0;
    *(undefined4 *)(iVar1 + 8) = DAT_08008af4;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x20;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x40;
    iVar2 = FUN_08008d68(0x10000000);
    if (iVar2 == 4) {
      *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xffffffdf;
      *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x10;
      *DAT_08008af8 = uVar3;
      iVar2 = FUN_08008d68(0xf000);
      if (iVar2 == 5) {
        return;
      }
    }
    else if (iVar2 == 5) {
      return;
    }
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xffffffef;
    return;
  }
  return;
}



/* 08008afc  FUN_08008afc */

void FUN_08008afc(void)

{
  int iVar1;
  
  iVar1 = DAT_08008b10;
  *(uint *)(DAT_08008b10 + 0x10) = *(uint *)(DAT_08008b10 + 0x10) | 0x80;
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 0x80;
  return;
}



/* 08008b14  FUN_08008b14 */

void FUN_08008b14(undefined2 *param_1,undefined2 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = FUN_08008d68(0xf000);
  iVar1 = DAT_08008b58;
  if (iVar2 != 4) {
    return;
  }
  *(undefined4 *)(DAT_08008b58 + 8) = DAT_08008b54;
  *(undefined4 *)(iVar1 + 8) = DAT_08008b5c;
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x10;
  *param_1 = param_2;
  iVar2 = FUN_08008d68(0xf000);
  if (iVar2 == 5) {
    return;
  }
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xffffffef;
  return;
}



/* 08008b60  FUN_08008b60 */

int FUN_08008b60(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08008c0c;
  if ((undefined4 *)0x83fffff < param_1) {
    iVar2 = FUN_08008cf8(0xf000);
    if (iVar2 != 4) {
      return iVar2;
    }
    *(uint *)(iVar1 + 0x90) = *(uint *)(iVar1 + 0x90) | 1;
    *param_1 = param_2;
    iVar2 = FUN_08008cf8(0xf000);
    *(uint *)(iVar1 + 0x90) = *(uint *)(iVar1 + 0x90) & 0xfffffffe;
    return iVar2;
  }
  if (param_1 <= DAT_08008c10) {
    iVar2 = FUN_08008c30(0xf000);
    if (iVar2 != 4) {
      return iVar2;
    }
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 1;
    *param_1 = param_2;
    iVar2 = FUN_08008d68(0xf000);
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xfffffffe;
    return iVar2;
  }
  if ((undefined4 *)0x7ffff < param_1 + -0x2020000) {
    return 4;
  }
  iVar2 = FUN_08008c94(0xf000);
  if (iVar2 != 4) {
    return iVar2;
  }
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 1;
  *param_1 = param_2;
  iVar2 = FUN_08008c94(0xf000);
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) & 0xfffffffe;
  return iVar2;
}



/* 08008c14  FUN_08008c14 */

void FUN_08008c14(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_08008c28;
  uVar1 = DAT_08008c24;
  *(undefined4 *)(DAT_08008c28 + 4) = DAT_08008c24;
  uVar3 = DAT_08008c2c;
  *(undefined4 *)(iVar2 + 4) = DAT_08008c2c;
  *(undefined4 *)(iVar2 + 0x44) = uVar1;
  *(undefined4 *)(iVar2 + 0x44) = uVar3;
  return;
}



/* 08008c30  FUN_08008c30 */

int FUN_08008c30(int param_1)

{
  int iVar1;
  
  iVar1 = 4;
  if ((*(uint *)(DAT_08008c90 + 0xc) & 1) == 0) {
    if ((*(uint *)(DAT_08008c90 + 0xc) & 4) == 0) {
      if ((*(uint *)(DAT_08008c90 + 0xc) & 0x10) != 0) {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  else {
    do {
      if (param_1 == 0) {
        return 5;
      }
      iVar1 = 4;
      if ((*(uint *)(DAT_08008c90 + 0xc) & 1) == 0) {
        if ((*(uint *)(DAT_08008c90 + 0xc) & 4) == 0) {
          if ((*(uint *)(DAT_08008c90 + 0xc) & 0x10) != 0) {
            iVar1 = 3;
          }
        }
        else {
          iVar1 = 2;
        }
      }
      else {
        iVar1 = 1;
      }
      param_1 = param_1 + -1;
    } while (iVar1 == 1);
  }
  if (param_1 == 0) {
    return 5;
  }
  return iVar1;
}



/* 08008c94  FUN_08008c94 */

int FUN_08008c94(int param_1)

{
  int iVar1;
  
  iVar1 = 4;
  if ((*(uint *)(DAT_08008cf4 + 0x4c) & 1) == 0) {
    if ((*(uint *)(DAT_08008cf4 + 0x4c) & 4) == 0) {
      if ((*(uint *)(DAT_08008cf4 + 0x4c) & 0x10) != 0) {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  else {
    do {
      if (param_1 == 0) {
        return 5;
      }
      iVar1 = 4;
      if ((*(uint *)(DAT_08008cf4 + 0x4c) & 1) == 0) {
        if ((*(uint *)(DAT_08008cf4 + 0x4c) & 4) == 0) {
          if ((*(uint *)(DAT_08008cf4 + 0x4c) & 0x10) != 0) {
            iVar1 = 3;
          }
        }
        else {
          iVar1 = 2;
        }
      }
      else {
        iVar1 = 1;
      }
      param_1 = param_1 + -1;
    } while (iVar1 == 1);
  }
  if (param_1 == 0) {
    return 5;
  }
  return iVar1;
}



/* 08008cf8  FUN_08008cf8 */

int FUN_08008cf8(int param_1)

{
  int iVar1;
  
  iVar1 = 4;
  if ((*(uint *)(DAT_08008d64 + 0x8c) & 1) == 0) {
    if ((*(uint *)(DAT_08008d64 + 0x8c) & 4) == 0) {
      if ((*(uint *)(DAT_08008d64 + 0x8c) & 0x10) != 0) {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  else {
    do {
      if (param_1 == 0) {
        return 5;
      }
      iVar1 = 4;
      if ((*(uint *)(DAT_08008d64 + 0x8c) & 1) == 0) {
        if ((*(uint *)(DAT_08008d64 + 0x8c) & 4) == 0) {
          if ((*(uint *)(DAT_08008d64 + 0x8c) & 0x10) != 0) {
            iVar1 = 3;
          }
        }
        else {
          iVar1 = 2;
        }
      }
      else {
        iVar1 = 1;
      }
      param_1 = param_1 + -1;
    } while (iVar1 == 1);
  }
  if (param_1 == 0) {
    return 5;
  }
  return iVar1;
}



/* 08008d68  FUN_08008d68 */

int FUN_08008d68(int param_1)

{
  int iVar1;
  
  iVar1 = 4;
  if ((*(uint *)(DAT_08008dc8 + 0xc) & 1) == 0) {
    if ((*(uint *)(DAT_08008dc8 + 0xc) & 4) == 0) {
      if ((*(uint *)(DAT_08008dc8 + 0xc) & 0x10) != 0) {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  else {
    do {
      if (param_1 == 0) {
        return 5;
      }
      iVar1 = 4;
      if ((*(uint *)(DAT_08008dc8 + 0xc) & 1) == 0) {
        if ((*(uint *)(DAT_08008dc8 + 0xc) & 4) == 0) {
          if ((*(uint *)(DAT_08008dc8 + 0xc) & 0x10) != 0) {
            iVar1 = 3;
          }
        }
        else {
          iVar1 = 2;
        }
      }
      else {
        iVar1 = 1;
      }
      param_1 = param_1 + -1;
    } while (iVar1 == 1);
  }
  if (param_1 == 0) {
    return 5;
  }
  return iVar1;
}



/* 08008dcc  FUN_08008dcc */

void FUN_08008dcc(uint *param_1,ushort *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = 0;
  uVar4 = *(byte *)((int)param_2 + 3) & 0xf;
  if ((*(byte *)((int)param_2 + 3) & 0x10) != 0) {
    uVar4 = (byte)param_2[1] | uVar4;
  }
  if ((char)*param_2 != '\0') {
    uVar3 = *param_1;
    do {
      uVar2 = 1 << (uVar1 & 0xff);
      if ((*param_2 & uVar2) == uVar2) {
        uVar3 = uVar3 & ~(0xf << (uVar1 << 2 & 0xff)) | uVar4 << (uVar1 << 2 & 0xff);
        if (*(char *)((int)param_2 + 3) == '(') {
          param_1[5] = uVar2;
        }
        else if (*(char *)((int)param_2 + 3) == 'H') {
          param_1[4] = uVar2;
        }
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    *param_1 = uVar3;
  }
  if (*param_2 < 0x100) {
    return;
  }
  uVar3 = param_1[1];
  uVar1 = 0;
  do {
    uVar2 = 1 << (uVar1 + 8 & 0xff);
    if ((*param_2 & uVar2) == uVar2) {
      uVar3 = uVar3 & ~(0xf << (uVar1 << 2 & 0xff)) | uVar4 << (uVar1 << 2 & 0xff);
      if (*(char *)((int)param_2 + 3) == '(') {
        param_1[5] = uVar2;
      }
      if (*(char *)((int)param_2 + 3) == 'H') {
        param_1[4] = uVar2;
      }
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  param_1[1] = uVar3;
  return;
}



/* 08008e7c  FUN_08008e7c */

void FUN_08008e7c(uint param_1,int param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = DAT_080092a4;
  if (0x80000000 < param_1) {
    uVar3 = param_1 >> 7 & 0xffffff;
    uVar2 = (param_1 & 0x7f) >> 4;
    switch(uVar3) {
    case 0:
      param_3 = DAT_0800928c;
      break;
    case 1:
      param_3 = DAT_08009290;
      break;
    case 2:
      param_3 = DAT_08009294;
      break;
    case 3:
      param_3 = DAT_08009298;
      break;
    case 4:
      param_3 = DAT_0800929c;
      break;
    case 5:
      param_3 = DAT_080092a0;
    }
    if (uVar2 == 0) {
      uVar3 = *param_3 & 0xfffffff0;
    }
    else if (uVar2 == 1) {
      if (uVar3 == 1) {
        if ((param_1 & 0xf) < 5) {
          uVar3 = *param_3 & 0xffffffcf;
        }
        else {
          uVar3 = *param_3 & 0xffffff3f;
        }
      }
      else {
        uVar3 = *param_3 & 0xffffff0f;
      }
    }
    else if (uVar2 == 2) {
      uVar3 = *param_3 & 0xfffff0ff;
    }
    else if (uVar2 == 3) {
      uVar3 = *param_3 & 0xffff0fff;
    }
    else if (uVar2 == 4) {
      uVar3 = *param_3 & 0xfff0ffff;
    }
    else if (uVar2 == 5) {
      uVar3 = *param_3 & 0xff0fffff;
    }
    else if (uVar2 == 6) {
      uVar3 = *param_3 & 0xf0ffffff;
    }
    else {
      if (uVar2 != 7) goto LAB_08008f2a;
      uVar3 = *param_3 & 0xfffffff;
    }
    *param_3 = uVar3;
LAB_08008f2a:
    if (param_2 != 1) {
      return;
    }
    *param_3 = *param_3 | (param_1 & 0xf) << (uVar2 << 2);
    return;
  }
  if (param_1 != 0x40000) {
    if ((int)param_1 < 0x40001) {
      if (param_1 == 0x200) {
        *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xfffffcff;
        if (param_2 != 1) {
          return;
        }
        param_1 = *(uint *)(iVar1 + 4) | 0x200;
        goto LAB_08008fa4;
      }
      if ((int)param_1 < 0x201) {
        if (param_1 == 0x10) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffffffcf;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x10;
          goto LAB_08008fa4;
        }
        if (0x10 < (int)param_1) {
          if (param_1 == 0x30) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffffffcf;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x30;
          }
          else if (param_1 == 0x40) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffffff3f;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x40;
          }
          else if (param_1 == 0xc0) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffffff3f;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0xc0;
          }
          else {
            if (param_1 != 0x100) {
              return;
            }
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xfffffcff;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x100;
          }
          goto LAB_08008fa4;
        }
        if (param_1 == 1) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0x7ffffffe;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 1;
          goto LAB_08008fa4;
        }
        if ((param_1 != 2 && param_1 != 4) && param_1 != 8) {
          return;
        }
      }
      else {
        if (param_1 == 0x4000) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffff9fff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x4000;
          goto LAB_08008fa4;
        }
        if ((int)param_1 < 0x4001) {
          if (param_1 == 0x300) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xfffffcff;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x300;
            goto LAB_08008fa4;
          }
          if (param_1 == 0x800) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xfffff3ff;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x800;
            goto LAB_08008fa4;
          }
          if (param_1 == 0xc00) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xfffff3ff;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0xc00;
            goto LAB_08008fa4;
          }
          if (param_1 != 0x1000) {
            return;
          }
        }
        else {
          if (param_1 == 0x6000) {
            *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffff9fff;
            if (param_2 != 1) {
              return;
            }
            param_1 = *(uint *)(iVar1 + 4) | 0x6000;
            goto LAB_08008fa4;
          }
          if ((param_1 != 0x8000 && param_1 != 0x10000) && param_1 != 0x20000) {
            return;
          }
        }
      }
    }
    else {
      if (param_1 == 0x20000000) {
        *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xdfffffff;
        if (param_2 != 1) {
          return;
        }
        param_1 = *(uint *)(iVar1 + 4) | 0x20000000;
        goto LAB_08008fa4;
      }
      if (0x20000000 < (int)param_1) {
        iVar4 = param_1 - DAT_080092a8;
        if (param_1 != DAT_080092a8) {
          if ((int)param_1 < (int)DAT_080092a8) {
            if (param_1 == 0x40000000) {
              *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xbfffffff;
              if (param_2 != 1) {
                return;
              }
              param_1 = *(uint *)(iVar1 + 4) | 0x40000000;
              goto LAB_08008fa4;
            }
            iVar5 = param_1 + 0xbfffffe0;
            iVar4 = iVar5;
            if (iVar5 != 0 && iVar5 != 0x3e0) {
              iVar4 = param_1 + 0xc0000000;
            }
            if ((iVar5 != 0 && iVar5 != 0x3e0) && iVar4 != 0x20000) {
              return;
            }
          }
          else {
            if (iVar4 == 0x40000) {
              *(uint *)(DAT_080092a4 + 0x1c) = *(uint *)(DAT_080092a4 + 0x1c) & 0xffe7ffff;
              if (param_2 != 1) {
                return;
              }
              uVar2 = *(uint *)(iVar1 + 0x1c) | 0x80000;
              goto LAB_080090d8;
            }
            if (iVar4 == 0xc0000) {
              *(uint *)(DAT_080092a4 + 0x1c) = *(uint *)(DAT_080092a4 + 0x1c) & 0xffe7ffff;
              if (param_2 != 1) {
                return;
              }
              uVar2 = *(uint *)(iVar1 + 0x1c) | 0x100000;
              goto LAB_080090d8;
            }
            if (iVar4 == 0x140000) {
              *(uint *)(DAT_080092a4 + 0x1c) = *(uint *)(DAT_080092a4 + 0x1c) & 0xffe7ffff;
              if (param_2 != 1) {
                return;
              }
              uVar2 = *(uint *)(iVar1 + 0x1c) | 0x180000;
              goto LAB_080090d8;
            }
            if (iVar4 != 0x1c0000) {
              return;
            }
          }
        }
        *(uint *)(DAT_080092a4 + 0x1c) = *(uint *)(DAT_080092a4 + 0x1c) & ~(param_1 & 0x3fffff);
        if (param_2 != 1) {
          return;
        }
        uVar2 = param_1 & 0x3fffff | *(uint *)(iVar1 + 0x1c);
LAB_080090d8:
        *(uint *)(iVar1 + 0x1c) = uVar2;
        return;
      }
      if (param_1 == 0x800000) {
        *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xff7fffff;
        if (param_2 != 1) {
          return;
        }
        param_1 = *(uint *)(iVar1 + 4) | 0x800000;
        goto LAB_08008fa4;
      }
      if (0x800000 < (int)param_1) {
        if (param_1 == 0x1000000) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xf8ffffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x1000000;
        }
        else if (param_1 == 0x2000000) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xf8ffffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x2000000;
        }
        else if (param_1 == 0x4000000) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xf8ffffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x4000000;
        }
        else {
          if (param_1 != 0x10000000) {
            return;
          }
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xefffffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x10000000;
        }
        goto LAB_08008fa4;
      }
      if (param_1 != 0x80000 && param_1 != 0x100000) {
        if (param_1 == 0x200000) {
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffdfffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x200000;
        }
        else {
          if (param_1 != 0x400000) {
            return;
          }
          *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & 0xffbfffff;
          if (param_2 != 1) {
            return;
          }
          param_1 = *(uint *)(iVar1 + 4) | 0x400000;
        }
        goto LAB_08008fa4;
      }
    }
  }
  *(uint *)(DAT_080092a4 + 4) = *(uint *)(DAT_080092a4 + 4) & ~param_1;
  if (param_2 != 1) {
    return;
  }
  param_1 = param_1 | *(uint *)(iVar1 + 4);
LAB_08008fa4:
  *(uint *)(iVar1 + 4) = param_1;
  return;
}



/* 0800930c  FUN_0800930c */

void FUN_0800930c(undefined2 *param_1)

{
  *param_1 = 0xffff;
  *(undefined1 *)(param_1 + 1) = 2;
  *(undefined1 *)((int)param_1 + 3) = 4;
  return;
}



/* 0800931c  FUN_0800931c */

void FUN_0800931c(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 0) {
    *(undefined4 *)(param_1 + 0x14) = param_2;
  }
  else {
    *(undefined4 *)(param_1 + 0x10) = param_2;
  }
  return;
}



/* 08009328  FUN_08009328 */

void FUN_08009328(int param_1,undefined2 *param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08009350;
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(param_1 + uVar2) = *(undefined1 *)(iVar1 + 0x890 + uVar2);
  }
  *param_2 = 8;
  return;
}



/* 08009354  FUN_08009354 */

void FUN_08009354(int param_1,undefined2 *param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0800937c;
  for (uVar2 = 0; uVar2 < 0xf0; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(param_1 + uVar2) = *(undefined1 *)(iVar1 + 0x998 + uVar2);
  }
  *param_2 = 0xf0;
  return;
}



/* 08009380  FUN_08009380 */

void FUN_08009380(void)

{
  int iVar1;
  
  FUN_08009c4e(DAT_0800944c,0);
  FUN_08008720(DAT_08009450 + 0x10 + (uint)*(ushort *)(DAT_08009450 + 6) * 4,
               (uint)*(ushort *)(DAT_08009450 + 0xc) * (*(byte *)(DAT_08009450 + 10) - 1) +
               DAT_08009454,(*(ushort *)(DAT_08009450 + 0xe) & 0x7fff) << 1);
  do {
    iVar1 = FUN_080087f4(DAT_08009458);
  } while (iVar1 != 1);
  FUN_080087a8(DAT_08009458);
  if (*(byte *)(DAT_08009450 + 10) < *(byte *)(DAT_08009450 + 4)) {
    if (*(char *)(DAT_0800945c + 0x98) == '\0') {
      FUN_080086bc(DAT_08009460,0xa4);
    }
    else if (*(char *)(DAT_0800945c + 0x98) == '\x01') {
      FUN_080086bc(DAT_08009464,0xa4);
    }
    else if (*(char *)(DAT_0800945c + 0x98) == '\x02') {
      FUN_080086bc(DAT_08009468,0xa4);
    }
    else if (*(char *)(DAT_0800945c + 0x98) == '\a') {
      FUN_080086bc(DAT_0800946c,0xa4);
    }
    FUN_08008654(DAT_08009450 + 0x10,*(undefined2 *)(DAT_08009450 + 8));
    FUN_08009c4e(DAT_0800944c,1);
    iVar1 = DAT_08009450;
    *(char *)(DAT_08009450 + 10) = *(char *)(DAT_08009450 + 10) + '\x01';
    *(undefined1 *)(iVar1 + 0xb) = 0;
  }
  else {
    *(undefined1 *)(DAT_08009450 + 0xb) = 1;
  }
  return;
}



/* 08009470  FUN_08009470 */

/* WARNING: Removing unreachable block (ram,0x0800861e) */

void FUN_08009470(undefined4 param_1)

{
  FUN_080085f4(0,param_1);
  *DAT_08008628 = *DAT_08008628 | 2;
  return;
}



/* 08009488  FUN_08009488 */

undefined4 FUN_08009488(void)

{
  return *DAT_08009490;
}



/* 08009494  FUN_08009494 */

void FUN_08009494(void)

{
  *DAT_080094a0 = *DAT_080094a0 + 1;
  return;
}



/* 080094a4  FUN_080094a4 */

void FUN_080094a4(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_080094dc;
  if ((char)*DAT_080094dc == -2) {
    return;
  }
  FUN_08008c14();
  FUN_08008a74();
  FUN_08008b14(puVar1,0xfe);
  DataSynchronizationBarrier(0xf);
  *DAT_080094e0 = *DAT_080094e0 & 0x700 | DAT_080094e4;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 080094e8  FUN_080094e8 */

void FUN_080094e8(undefined2 *param_1)

{
  undefined4 uVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  
  uVar1 = DAT_08009534;
  FUN_0800793e(DAT_08009534,1);
  iVar3 = FUN_08007850(uVar1,2);
  if (iVar3 != 1) {
    uVar4 = 1;
    do {
      iVar3 = FUN_08007850(uVar1,2);
      bVar5 = iVar3 != 0;
      if (iVar3 != 1) {
        uVar4 = uVar4 + 1;
        bVar5 = 0xfffe < uVar4;
      }
    } while (!bVar5);
  }
  FUN_0800780e(uVar1,2);
  uVar2 = FUN_0800784a(uVar1);
  *param_1 = uVar2;
  return;
}



/* 08009538  HardFault_Handler */

void HardFault_Handler(void)

{
  FUN_080094a4();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0800953e  MemManage_Handler */

void MemManage_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 08009540  FUN_08009540 */

void FUN_08009540(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08009580;
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(iVar1 + 0x878 + uVar2) = *(undefined1 *)(DAT_08009584 + uVar2);
    *(undefined1 *)(iVar1 + 0x880 + uVar2) = *(undefined1 *)(DAT_08009588 + uVar2);
    *(undefined1 *)(iVar1 + 0x888 + uVar2) = *(undefined1 *)(DAT_0800958c + uVar2);
    *(undefined1 *)(iVar1 + 0x890 + uVar2) = *(undefined1 *)(DAT_08009590 + uVar2);
  }
  return;
}



/* 08009594  NMI_Handler */

void NMI_Handler(void)

{
  return;
}



/* 08009598  FUN_08009598 */

void FUN_08009598(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *param_1;
  if (param_1[3] != 0) {
    uVar2 = 0x700 - (*DAT_08009608 & 0x700) >> 8;
    *(char *)(bVar1 + 0xe000e400) =
         (char)((0xfU >> (uVar2 & 0xff) & (uint)param_1[2] | (uint)param_1[1] << (4 - uVar2 & 0xff))
               << 4);
    *(int *)((uint)(*param_1 >> 5) * 4 + -0x1fff1f00) = 1 << (*param_1 & 0x1f);
    return;
  }
  *(int *)((uint)(bVar1 >> 5) * 4 + -0x1fff1e80) = 1 << (bVar1 & 0x1f);
  return;
}



/* 0800960c  FUN_0800960c */

void FUN_0800960c(int param_1)

{
  *DAT_08009628 = *DAT_08009628 & 0xfffffffb;
  if (param_1 != 1) {
    WaitForEvent();
    WaitForEvent();
    return;
  }
  WaitForInterrupt();
  return;
}



/* 0800962c  PendSV_Handler */

void PendSV_Handler(void)

{
  return;
}



/* 08009630  FUN_08009630 */

void FUN_08009630(uint param_1)

{
  *(uint *)(DAT_08009644 + 4) = param_1 | *(uint *)(DAT_08009644 + 4) & 0xefff3fff;
  return;
}



/* 08009648  FUN_08009648 */

void FUN_08009648(uint param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = *(uint *)(DAT_0800965c + 0x14) & ~param_1;
  }
  else {
    param_1 = param_1 | *(uint *)(DAT_0800965c + 0x14);
  }
  *(uint *)(DAT_0800965c + 0x14) = param_1;
  return;
}



/* 08009660  FUN_08009660 */

void FUN_08009660(uint param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = *(uint *)(DAT_08009674 + 0x1c) & ~param_1;
  }
  else {
    param_1 = param_1 | *(uint *)(DAT_08009674 + 0x1c);
  }
  *(uint *)(DAT_08009674 + 0x1c) = param_1;
  return;
}



/* 08009678  FUN_08009678 */

void FUN_08009678(uint param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = *(uint *)(DAT_0800968c + 0x18) & ~param_1;
  }
  else {
    param_1 = param_1 | *(uint *)(DAT_0800968c + 0x18);
  }
  *(uint *)(DAT_0800968c + 0x18) = param_1;
  return;
}



/* 08009690  FUN_08009690 */

void FUN_08009690(uint param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = DAT_080096cc;
  *(uint *)(DAT_080096cc + 0x30) = *(uint *)(DAT_080096cc + 0x30) & 0xfffffff;
  *(uint *)(iVar1 + 0x30) = param_2 | *(uint *)(iVar1 + 0x30);
  *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) & 0xfffeffff;
  if ((param_1 & 0x10000000) != 0) {
    *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) | 0x10000;
    param_1 = param_1 & 0xfffffff;
  }
  *(uint *)(iVar1 + 4) = param_1 | *(uint *)(iVar1 + 4) & 0xf8ffffff;
  return;
}



/* 080096d0  FUN_080096d0 */

void FUN_080096d0(uint *param_1)

{
  int iVar1;
  sbyte sVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  iVar1 = DAT_080097f0;
  uVar3 = *(uint *)(DAT_080097f0 + 4) & 0xc;
  if (uVar3 == 0) {
    uVar3 = *(uint *)(DAT_080097f0 + 0x30);
    bVar6 = (uVar3 & 0x2000000) != 0;
    if (bVar6) {
      uVar3 = *(uint *)(DAT_080097f0 + 0x54);
    }
    if (bVar6 && (uVar3 & 0x200) != 0) {
      *param_1 = DAT_080097f8;
      goto LAB_08009776;
    }
  }
  else if ((uVar3 != 4) && (uVar3 == 8)) {
    uVar3 = *(uint *)(DAT_080097f0 + 4) & DAT_080097fc;
    if (((uVar3 & 0x60000000) == 0) && ((~uVar3 & 0x3c0000) != 0)) {
      iVar5 = 2;
    }
    else {
      iVar5 = 1;
    }
    iVar5 = ((uVar3 & 0x3fffff) >> 0x12 | uVar3 >> 0x19 & 0x30) + iVar5;
    if ((*(uint *)(DAT_080097f0 + 4) & 0x10000) == 0) {
      *param_1 = DAT_08009800 * iVar5;
    }
    else {
      uVar3 = DAT_080097f4;
      if ((*(uint *)(DAT_080097f0 + 4) & 0x20000) != 0) {
        uVar3 = DAT_080097f4 / ((*(uint *)(DAT_080097f0 + 0x54) >> 0xc & 3) + 2);
      }
      *param_1 = uVar3 * iVar5;
    }
    if (((*(uint *)(iVar1 + 4) & 0x80000000) == 0) && (DAT_08009804 < *param_1)) {
      *param_1 = DAT_08009804;
    }
    goto LAB_08009776;
  }
  *param_1 = DAT_080097f4;
LAB_08009776:
  iVar5 = DAT_08009808;
  if ((*(uint *)(iVar1 + 4) & 0x80) == 0) {
    sVar2 = 0;
  }
  else {
    sVar2 = *(sbyte *)(DAT_08009808 + ((*(uint *)(iVar1 + 4) & 0x7f) >> 4));
  }
  uVar3 = *param_1 >> sVar2;
  param_1[1] = uVar3;
  if ((*(uint *)(iVar1 + 4) & 0x400) == 0) {
    sVar2 = 0;
  }
  else {
    sVar2 = *(sbyte *)(iVar5 + ((*(uint *)(iVar1 + 4) & 0x3ff) >> 8));
  }
  param_1[2] = uVar3 >> sVar2;
  if ((*(uint *)(iVar1 + 4) & 0x2000) == 0) {
    sVar2 = 0;
  }
  else {
    sVar2 = *(sbyte *)(iVar5 + ((*(uint *)(iVar1 + 4) & 0x1fff) >> 0xb));
  }
  param_1[3] = uVar3 >> sVar2;
  uVar4 = (*(uint *)(iVar1 + 4) & 0xffff) >> 0xe;
  if ((*(uint *)(iVar1 + 4) & 0x10000000) != 0) {
    uVar4 = uVar4 | 4;
  }
  param_1[4] = (uVar3 >> sVar2) / (uint)*(byte *)(DAT_0800980c + uVar4);
  return;
}



/* 08009810  FUN_08009810 */

void FUN_08009810(int param_1)

{
  uint uVar1;
  
  if (param_1 == 1) {
    uVar1 = *(uint *)(DAT_08009824 + 0x54) | 0x30;
  }
  else {
    uVar1 = *(uint *)(DAT_08009824 + 0x54) & 0xffffffcf;
  }
  *(uint *)(DAT_08009824 + 0x54) = uVar1;
  return;
}



/* 08009828  FUN_08009828 */

int FUN_08009828(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = DAT_0800987c;
  iVar2 = FUN_08009ac0();
  if (iVar2 == 0) {
    iVar2 = FUN_08009a88();
    if (iVar2 == 0) {
      iVar2 = FUN_08009ad8();
      if (iVar2 == 0) {
        iVar2 = FUN_08009a8c(param_1);
        if (iVar2 == 0) {
          iVar2 = FUN_08009ac4();
          if (iVar2 == 0) {
            iVar2 = 0;
          }
          else {
            *puVar1 = (char)iVar2;
          }
        }
        else {
          *puVar1 = (char)iVar2;
        }
      }
      else {
        *puVar1 = (char)iVar2;
      }
    }
    else {
      *puVar1 = (char)iVar2;
    }
  }
  else {
    *puVar1 = (char)iVar2;
  }
  return iVar2;
}



/* 08009880  FUN_08009880 */

bool FUN_08009880(undefined4 param_1,undefined4 *param_2)

{
  char cVar1;
  char *pcVar2;
  bool bVar3;
  
  pcVar2 = DAT_08009910;
  bVar3 = false;
  cVar1 = DAT_08009910[1];
  if (cVar1 == '\0') {
    if (*DAT_08009910 == '\0') {
      DAT_08009910[1] = '\x02';
    }
    else {
      DAT_08009910[1] = '\x01';
    }
  }
  else if (cVar1 == '\x01') {
    FUN_08007f8c(DAT_08009910 + 2);
    if (pcVar2[2] == '\0') {
      *param_2 = 4;
    }
    else {
      *param_2 = 0;
      pcVar2[1] = '\x02';
    }
  }
  else if (cVar1 == '\x02') {
    FUN_08007a60();
    if (*(char *)(DAT_08009914 + 5) == '\0') {
      bVar3 = *(char *)(DAT_08009918 + 4) == '\x02';
    }
    else if (*(char *)(DAT_08009914 + 5) == '\x01') {
      bVar3 = *(char *)(DAT_08009918 + 5) == '\x02';
    }
    *param_2 = 0;
  }
  return bVar3;
}



/* 0800991c  FUN_0800991c */

undefined1 FUN_0800991c(undefined4 param_1,undefined1 *param_2,int param_3)

{
  uint *puVar1;
  undefined1 uVar2;
  undefined4 local_28;
  
  puVar1 = DAT_080099e0;
  uVar2 = 0;
  local_28 = 0;
  switch(param_1) {
  case 0:
    FUN_08009328(param_2,&local_28);
    break;
  case 1:
    *DAT_080099e0 = *DAT_080099e0 | 1;
    *(undefined1 *)(puVar1 + 1) = 1;
    if ((param_2 == (undefined1 *)0x0) || (param_3 == 0)) {
      uVar2 = 1;
    }
    else {
      FUN_08009af8(param_2,param_3);
    }
    break;
  case 2:
    *DAT_080099e0 = *DAT_080099e0 | 1;
    *(undefined1 *)(puVar1 + 1) = 0;
    break;
  case 3:
    if (param_2 == (undefined1 *)0x0) {
      uVar2 = 1;
    }
    else if (*(char *)((int)DAT_080099e0 + 5) == '\x01') {
      FUN_08009354(param_2,&local_28);
    }
    else if (*(char *)((int)DAT_080099e0 + 5) == '\0') {
      uVar2 = 4;
    }
    break;
  case 4:
    FUN_08009af6(param_2,param_3);
    break;
  case 5:
    uVar2 = param_2 == (undefined1 *)0x0;
    if (!(bool)uVar2) {
      *param_2 = *(undefined1 *)((int)DAT_080099e0 + 5);
    }
    break;
  case 7:
    if (param_2 == (undefined1 *)0x0) {
      *(undefined1 *)(DAT_080099e0 + 5) = 0x19;
    }
    else {
      *(undefined1 *)(DAT_080099e0 + 5) = *param_2;
    }
  }
  return uVar2;
}



/* 080099e4  FUN_080099e4 */

undefined4 FUN_080099e4(int param_1)

{
  ushort *puVar1;
  undefined4 uVar2;
  uint uVar3;
  
  puVar1 = DAT_08009a7c;
  uVar2 = 0;
  if (*DAT_08009a7c < 9) {
    *(uint *)(param_1 + 4) = (uint)*DAT_08009a7c;
  }
  else {
    *(undefined4 *)(param_1 + 4) = 8;
  }
  for (uVar3 = 0; (int)uVar3 < *(int *)(param_1 + 4); uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined4 *)(param_1 + 8 + uVar3 * 8) = *(undefined4 *)(puVar1 + uVar3 * 8 + 4);
    *(float *)(param_1 + uVar3 * 8 + 0xc) = *(float *)(puVar1 + uVar3 * 8 + 6) * -1.0;
  }
  for (; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined4 *)(param_1 + 8 + uVar3 * 8) = DAT_08009a80;
    *(undefined4 *)(param_1 + uVar3 * 8 + 0xc) = DAT_08009a80;
  }
  if (*(char *)(DAT_08009a84 + 5) == '\x01') {
    uVar2 = 3;
  }
  return uVar2;
}



/* 08009a88  FUN_08009a88 */

undefined4 FUN_08009a88(void)

{
  return 0;
}



/* 08009a8c  FUN_08009a8c */

undefined4 FUN_08009a8c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08009abc;
  FUN_08009540();
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(param_1 + 0x48 + uVar2) = *(undefined1 *)(iVar1 + 0x890 + uVar2);
  }
  return 0;
}



/* 08009ac0  FUN_08009ac0 */

undefined4 FUN_08009ac0(void)

{
  return 0;
}



/* 08009ac4  FUN_08009ac4 */

undefined4 FUN_08009ac4(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08007f88();
  if (iVar1 == 1) {
    uVar2 = 0;
  }
  else {
    uVar2 = 4;
  }
  return uVar2;
}



/* 08009ad8  FUN_08009ad8 */

undefined4 FUN_08009ad8(void)

{
  FUN_08007a50();
  if (*(char *)(DAT_08009af0 + 0x14) == '\0') {
    *(undefined1 *)(DAT_08009af0 + 0x14) = 0x19;
  }
  return 0;
}



/* 08009af4  SVC_Handler */

void SVC_Handler(void)

{
  return;
}



/* 08009af6  FUN_08009af6 */

void FUN_08009af6(void)

{
  return;
}



/* 08009af8  FUN_08009af8 */

void FUN_08009af8(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08009b18;
  for (uVar2 = 0; (int)uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(iVar1 + 0x8a8 + uVar2) = *(undefined1 *)(param_1 + uVar2);
  }
  return;
}



/* 08009b1c  SysTick_Handler */

void SysTick_Handler(void)

{
  *DAT_080094a0 = *DAT_080094a0 + 1;
  return;
}



/* 08009b20  FUN_08009b20 */

void FUN_08009b20(void)

{
  uint *puVar1;
  int local_c;
  
  *DAT_08009c24 = *DAT_08009c24 | 0xf00000;
  puVar1 = DAT_08009c28;
  *DAT_08009c28 = *DAT_08009c28 | 1;
  puVar1[1] = puVar1[1] & DAT_08009c2c;
  *puVar1 = *puVar1 & 0xfef6ffff;
  *puVar1 = *puVar1 & 0xfffbffff;
  puVar1[1] = puVar1[1] & 0x1700ffff;
  puVar1[0xc] = puVar1[0xc] & DAT_08009c30;
  puVar1[2] = 0x9f0000;
  local_c = 0;
  *puVar1 = *puVar1 | 1;
  do {
    local_c = local_c + 1;
    if ((*puVar1 & 2) != 0) break;
  } while (local_c != 0xffff);
  if ((*puVar1 & 2) != 0) {
    puVar1[1] = puVar1[1];
    puVar1[1] = puVar1[1] & 0xffffc7ff;
    puVar1[1] = puVar1[1] | 0x2000;
    puVar1[1] = puVar1[1] & 0xfffff8ff;
    puVar1[1] = puVar1[1] | 0x400;
    puVar1[1] = puVar1[1] & 0x1fc0ffff;
    puVar1[1] = puVar1[1] | 0xe02c0000;
    *puVar1 = *puVar1 | 0x1000000;
    do {
    } while ((*puVar1 & 0x2000000) == 0);
    FUN_08009810(1);
    puVar1[1] = puVar1[1] & 0xfffffffc;
    puVar1[1] = puVar1[1] | 2;
    do {
    } while ((puVar1[1] & 0xc) != 8);
    FUN_08009810(0);
  }
  *DAT_08009c38 = DAT_08009c34;
  return;
}



/* 08009c3c  FUN_08009c3c */

void FUN_08009c3c(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xff7f;
  }
  else {
    uVar1 = *param_1 | 0x80;
  }
  *param_1 = uVar1;
  return;
}



/* 08009c4e  FUN_08009c4e */

void FUN_08009c4e(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xfffe;
  }
  else {
    uVar1 = *param_1 | 1;
  }
  *param_1 = uVar1;
  return;
}



/* 08009c60  FUN_08009c60 */

void FUN_08009c60(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) & 0xff8f;
  *(ushort *)(param_1 + 4) = param_2 | *(ushort *)(param_1 + 4);
  return;
}



/* 08009c70  FUN_08009c70 */

void FUN_08009c70(ushort *param_1,ushort *param_2)

{
  ushort uVar1;
  ushort *puVar2;
  
  uVar1 = *param_1;
  if (param_1 != (ushort *)&UNK_40012c00 && param_1 != (ushort *)&DAT_40000000) {
    puVar2 = (ushort *)0x0;
    if (param_1 != (ushort *)&UNK_40000800) {
      puVar2 = param_1 + -0x20000000;
    }
    if (param_1 != (ushort *)&UNK_40000800 && puVar2 != (ushort *)0xc00) {
      puVar2 = (ushort *)0x0;
      if (param_1 != (ushort *)&DAT_40013400) {
        puVar2 = param_1 + -0x20000000;
      }
      if (param_1 != (ushort *)&DAT_40013400 && puVar2 != (ushort *)0x400) goto LAB_08009cb4;
    }
  }
  uVar1 = uVar1 & 0xff8f | param_2[2];
LAB_08009cb4:
  *param_1 = uVar1 & 0xfcff | param_2[6];
  *(undefined4 *)(param_1 + 0x16) = *(undefined4 *)(param_2 + 4);
  param_1[0x14] = *param_2;
  param_1[0x18] = (ushort)(byte)param_2[7];
  param_1[10] = 1;
  return;
}



/* 08009cd0  FUN_08009cd0 */

void FUN_08009cd0(undefined2 *param_1)

{
  *(undefined4 *)(param_1 + 4) = 0xffff;
  *param_1 = 0;
  param_1[6] = 0;
  *(undefined4 *)(param_1 + 2) = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  return;
}



/* 08009ce2  FUN_08009ce2 */

undefined4 FUN_08009ce2(uint *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = FUN_0800b704();
  if (uVar1 < *param_1) {
    iVar2 = FUN_0800b704();
    if (iVar2 + (-1 - *param_1) < param_1[1]) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  else {
    iVar2 = FUN_0800b704();
    if (iVar2 - *param_1 < param_1[1]) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* 08009d24  FUN_08009d24 */

void FUN_08009d24(int *param_1)

{
  *param_1 = *param_1 + param_1[1];
  return;
}



/* 08009d2e  FUN_08009d2e */

void FUN_08009d2e(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  param_1[1] = param_2;
  uVar1 = FUN_0800b704();
  *param_1 = uVar1;
  return;
}



/* 08009d3e  FUN_08009d3e */

void FUN_08009d3e(undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0800b704();
  *param_1 = uVar1;
  param_1[1] = 0;
  return;
}



/* 08009d50  FUN_08009d50 */

void FUN_08009d50(uint *param_1)

{
  uint uVar1;
  
  if ((((*param_1 != 0) || (param_1[1] != 0)) || (param_1[2] != 0)) || (param_1[3] != 0)) {
    uVar1 = FUN_0800b704();
    param_1[1] = uVar1;
    if (param_1[1] < *param_1) {
      param_1[2] = param_1[1] - *param_1;
    }
    else {
      param_1[2] = param_1[1] - *param_1;
    }
    if (param_1[3] < param_1[2]) {
      param_1[3] = param_1[2];
    }
  }
  return;
}



/* 08009d98  UART4_IRQHandler */

void UART4_IRQHandler(void)

{
  undefined2 *puVar1;
  undefined1 uVar2;
  
  puVar1 = DAT_08009db8;
  uVar2 = FUN_08009f7c(DAT_08009db8);
  FUN_08010ed4(uVar2);
  *puVar1 = 0xffdf;
  return;
}



/* 08009dbc  UART5_IRQHandler */

void UART5_IRQHandler(void)

{
  undefined4 uVar1;
  undefined1 uVar2;
  int iVar3;
  ushort uVar4;
  
  uVar1 = DAT_08009e14;
  iVar3 = FUN_08009e4a(DAT_08009e14,0x525);
  if (iVar3 == 0) {
    return;
  }
  uVar2 = FUN_08009f7c(uVar1);
  iVar3 = DAT_08009e18;
  if (0xff < *(ushort *)(DAT_08009e18 + 0x104)) {
    *(undefined2 *)(DAT_08009e18 + 0x104) = 0;
    *(undefined2 *)(iVar3 + 0x100) = 0;
    *(undefined2 *)(iVar3 + 0x102) = 0;
    return;
  }
  *(ushort *)(DAT_08009e18 + 0x104) = *(ushort *)(DAT_08009e18 + 0x104) + 1;
  *(undefined1 *)(iVar3 + (uint)*(ushort *)(iVar3 + 0x100)) = uVar2;
  uVar4 = *(short *)(iVar3 + 0x100) + 1;
  *(ushort *)(iVar3 + 0x100) = uVar4;
  if (0xff < uVar4) {
    *(undefined2 *)(iVar3 + 0x100) = 0;
  }
  return;
}



/* 08009e2a  FUN_08009e2a */

void FUN_08009e2a(int param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(ushort *)(param_1 + 0xc) & 0xdfff;
  }
  else {
    uVar1 = *(ushort *)(param_1 + 0xc) | 0x2000;
  }
  *(ushort *)(param_1 + 0xc) = uVar1;
  return;
}



/* 08009e3c  FUN_08009e3c */

bool FUN_08009e3c(ushort *param_1,ushort param_2)

{
  return (*param_1 & param_2) != 0;
}



/* 08009e4a  FUN_08009e4a */

bool FUN_08009e4a(ushort *param_1,uint param_2)

{
  ushort uVar1;
  uint uVar2;
  
  uVar2 = (param_2 & 0xff) >> 5;
  if (uVar2 == 1) {
    uVar1 = param_1[6];
  }
  else if (uVar2 == 2) {
    uVar1 = param_1[8];
  }
  else {
    uVar1 = param_1[10];
  }
  return ((uint)uVar1 & 1 << (param_2 & 0x1f)) != 0 &&
         ((uint)*param_1 & 1 << (param_2 >> 8 & 0xff)) != 0;
}



/* 08009e96  FUN_08009e96 */

void FUN_08009e96(int param_1,uint param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = (param_2 & 0xff) >> 5;
  uVar2 = 1 << (param_2 & 0x1f);
  if (uVar3 == 1) {
    puVar1 = (uint *)(param_1 + 0xc);
  }
  else if (uVar3 == 2) {
    puVar1 = (uint *)(param_1 + 0x10);
  }
  else {
    puVar1 = (uint *)(param_1 + 0x14);
  }
  if (param_3 == 0) {
    uVar2 = *puVar1 & ~uVar2;
  }
  else {
    uVar2 = uVar2 | *puVar1;
  }
  *puVar1 = uVar2;
  return;
}



/* 08009ec6  FUN_08009ec6 */

void FUN_08009ec6(undefined *param_1,undefined4 *param_2)

{
  ulonglong uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  undefined *extraout_r1;
  undefined *puVar5;
  uint uVar6;
  bool bVar7;
  undefined1 auStack_20 [8];
  uint local_18;
  uint local_14;
  
  *(ushort *)(param_1 + 0x10) = *(ushort *)(param_1 + 0x10) & 0xcfff | *(ushort *)((int)param_2 + 6)
  ;
  *(ushort *)(param_1 + 0xc) =
       *(ushort *)(param_1 + 0xc) & 0xe9f3 | *(ushort *)((int)param_2 + 10) |
       *(ushort *)(param_2 + 1) | *(ushort *)(param_2 + 2);
  *(ushort *)(param_1 + 0x14) = *(ushort *)(param_1 + 0x14) & 0xfcff | *(ushort *)(param_2 + 3);
  FUN_080096d0(auStack_20);
  puVar5 = extraout_r1;
  if (param_1 != &UNK_40013800) {
    puVar5 = param_1 + -0x40000000;
  }
  if (param_1 != &UNK_40013800 && puVar5 != (undefined *)0x16000) {
    puVar5 = (undefined *)0x0;
    if (param_1 != &UNK_40016400) {
      puVar5 = param_1 + -0x40000000;
    }
    if (param_1 != &UNK_40016400 && puVar5 != (undefined *)0x16800) goto LAB_08009f32;
  }
  local_18 = local_14;
LAB_08009f32:
  uVar1 = (ulonglong)local_18 * 1000 >> 4;
  uVar3 = FUN_08007508((int)uVar1,(int)(uVar1 >> 0x20),*param_2,0);
  uVar6 = uVar3 / 1000;
  uVar4 = (uVar3 % 1000) * 0x10;
  uVar3 = uVar4 / 1000;
  bVar7 = 499 < uVar4 % 1000;
  if (bVar7) {
    uVar3 = uVar3 + 1;
  }
  uVar2 = (ushort)uVar3;
  if (bVar7 && 0xf < uVar3) {
    uVar2 = 0;
    uVar6 = uVar6 + 1;
  }
  *(ushort *)(param_1 + 8) = uVar2 | (ushort)(uVar6 << 4);
  return;
}



/* 08009f7c  FUN_08009f7c */

ushort FUN_08009f7c(int param_1)

{
  return *(ushort *)(param_1 + 4) & 0x1ff;
}



/* 08009f84  FUN_08009f84 */

void FUN_08009f84(int param_1,int param_2)

{
  *(ushort *)(param_1 + 4) = (ushort)((uint)(param_2 << 0x17) >> 0x17);
  return;
}



/* 08009f8c  FUN_08009f8c */

void FUN_08009f8c(undefined4 *param_1)

{
  *param_1 = 0x2580;
  *(undefined2 *)(param_1 + 1) = 0;
  *(undefined2 *)((int)param_1 + 6) = 0;
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined2 *)((int)param_1 + 10) = 0xc;
  *(undefined2 *)(param_1 + 3) = 0;
  return;
}



/* 08009fa4  FUN_08009fa4 */

int FUN_08009fa4(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = DAT_0800a0c4;
  iVar1 = DAT_0800a0c0;
  for (uVar3 = 0; uVar3 < 0x20; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined1 *)(iVar2 + 0xc + uVar3) = *(undefined1 *)(DAT_0800a0c8 + uVar3);
  }
  for (uVar3 = 0; uVar3 < 0x20; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined1 *)(iVar2 + 0x2c + uVar3) = *(undefined1 *)(DAT_0800a0cc + uVar3);
  }
  for (uVar3 = 0; uVar3 < 0x20; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined1 *)(iVar2 + 0x4c + uVar3) = *(undefined1 *)(DAT_0800a0d0 + uVar3);
  }
  *(undefined2 *)(iVar2 + 0x6c) = 0;
  *(undefined2 *)(iVar2 + 0x6e) = 0;
  *(undefined2 *)(iVar2 + 0x70) = 0;
  *(undefined2 *)(iVar2 + 0x72) = 0;
  *(undefined2 *)(iVar2 + 0x74) = 0;
  *(undefined2 *)(iVar2 + 0x76) = 0;
  *(undefined2 *)(iVar2 + 0x78) = 3;
  *(undefined2 *)(iVar2 + 0x7a) = 0;
  *(undefined2 *)(iVar2 + 0x7c) = *(undefined2 *)(iVar1 + 0x10);
  *(undefined2 *)(iVar2 + 0x7e) = 0x101;
  *(undefined4 *)(iVar2 + 0x80) = 0;
  *(undefined4 *)(iVar2 + 0x84) = 0;
  *(undefined4 *)(iVar2 + 0x88) = 0;
  *(undefined2 *)(iVar2 + 0x8c) = 0;
  *(undefined4 *)(iVar2 + 0xa0) = DAT_0800a0d4;
  *(undefined4 *)(iVar2 + 0xa4) = DAT_0800a0d8;
  *(undefined4 *)(iVar2 + 0xa8) = DAT_0800a0d4;
  *(undefined4 *)(iVar2 + 0xac) = DAT_0800a0d4;
  *(undefined4 *)(iVar2 + 0xb0) = DAT_0800a0d4;
  *(undefined4 *)(iVar2 + 0xb4) = DAT_0800a0dc;
  *(undefined4 *)(iVar2 + 0xb8) = DAT_0800a0e0;
  *(undefined4 *)(iVar2 + 0xbc) = DAT_0800a0d4;
  *(undefined2 *)(iVar2 + 0xc0) = 0;
  *(undefined2 *)(iVar2 + 0xc2) = 600;
  *(undefined2 *)(iVar2 + 0xc4) = 0;
  *(undefined2 *)(iVar2 + 0xc6) = 0x5dc;
  *(undefined2 *)(iVar2 + 200) = 0;
  *(undefined2 *)(iVar2 + 0xca) = 2;
  *(undefined2 *)(iVar2 + 0xcc) = 0;
  *(undefined2 *)(iVar2 + 0xce) = 0;
  *(undefined2 *)(iVar2 + 0xd0) = 0x80;
  *(undefined2 *)(iVar2 + 0xd2) = 1;
  *(undefined2 *)(iVar2 + 0xd4) = 1;
  *(undefined2 *)(iVar2 + 0xd6) = 0x80;
  *(undefined2 *)(iVar2 + 0xd8) = 0x80;
  *(undefined2 *)(iVar2 + 0xda) = 0;
  *(undefined2 *)(iVar2 + 0xdc) = 0;
  *(undefined2 *)(iVar2 + 0xde) = 0;
  *(undefined2 *)(iVar2 + 0x1e4) = 1;
  return iVar2 + 0x98;
}



/* 0800a0e4  UsageFault_Handler */

void UsageFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0800a0e8  FUN_0800a0e8 */

void FUN_0800a0e8(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined2 uVar2;
  uint uVar3;
  uint in_fpscr;
  float fVar4;
  float fVar5;
  float fVar6;
  
  iVar1 = DAT_0800a1d8;
  *(undefined4 *)(DAT_0800a1d8 + 0x10) = param_1;
  *(undefined4 *)(iVar1 + 0x4c) = param_2;
  fVar4 = *(float *)(iVar1 + 0x4c) - *(float *)(iVar1 + 0x10);
  fVar6 = fVar4 / DAT_0800a1dc;
  for (uVar3 = 0; uVar3 < 0x10; uVar3 = uVar3 + 1 & 0xffff) {
    fVar5 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(DAT_0800a1d8 + 0x10 + uVar3 * 4) =
         *(float *)(DAT_0800a1d8 + 0x10) + (fVar4 / 15.0) * fVar5;
  }
  for (uVar3 = 0x10; uVar3 < 0xa4; uVar3 = uVar3 + 1 & 0xffff) {
    fVar4 = (float)VectorSignedToFloat(uVar3 - 0x10,(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(DAT_0800a1d8 + 0x10 + uVar3 * 4) = *(float *)(DAT_0800a1d8 + 0x4c) - fVar6 * fVar4;
  }
  for (uVar3 = 0; uVar3 < 0xa4; uVar3 = uVar3 + 1 & 0xffff) {
    uVar2 = FUN_08008530(*(undefined4 *)(DAT_0800a1d8 + 0x10 + uVar3 * 4));
    *(undefined2 *)(param_3 + uVar3 * 2) = uVar2;
  }
  return;
}



/* 0800a1e0  FUN_0800a1e0 */

uint FUN_0800a1e0(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((param_1 & 0x7fffff) != 0) {
    uVar1 = 4;
  }
  if ((param_1 & 0x7fffffff) >> 0x17 != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((~(param_1 << 1) & 0xff000000) == 0) {
    uVar1 = uVar1 | 2;
  }
  if (uVar1 == 1) {
    uVar1 = 5;
  }
  return uVar1;
}



/* 0800a208  FUN_0800a208 */

float FUN_0800a208(float param_1,float param_2)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  uVar2 = 0xe8000000;
  bVar4 = 0xe4ffffff < (int)param_1 * 2 + 0xe8000000U;
  if (!bVar4) {
    uVar2 = (int)param_2 * 2 + 0xe8000000;
  }
  fVar9 = param_1;
  fVar5 = param_2;
  if (bVar4 || 0xe4ffffff < uVar2) {
    if (0xff000000 < (uint)((int)param_1 << 1) || 0xff000000 < (uint)((int)param_2 << 1)) {
      return param_1 + param_2;
    }
    if ((((uint)param_1 | (uint)param_2) & 0x7fffffff) == 0) {
      param_2 = (float)((uint)param_2 | 0x7f800000);
      fVar5 = param_2;
    }
    else if (ABS(param_1) == INFINITY && ABS(param_2) == INFINITY) {
      fVar9 = (float)((uint)param_1 & 0xbfffffff);
      param_2 = (float)((uint)param_2 & 0xbfffffff);
      param_1 = fVar9;
      fVar5 = param_2;
    }
    else if (ABS(param_1) == INFINITY || ABS(param_2) == 0.0) {
      fVar9 = (float)((uint)param_1 | 0x7f800000);
      param_2 = (float)((uint)param_2 & 0x80000000);
    }
    else if (-1 < ((int)param_2 * 2 ^ (int)param_1 << 1)) {
      fVar5 = DAT_0800a450;
      if ((int)param_2 * 2 < 0) {
        fVar5 = DAT_0800a454;
      }
      param_2 = param_2 * fVar5;
      fVar9 = param_1 * fVar5;
      param_1 = param_1 * fVar5;
      fVar5 = param_2;
    }
  }
  iVar3 = ((uint)ABS(fVar9) >> 0x17) - ((uint)ABS(param_2) >> 0x17);
  if (0x1b < iVar3) {
    fVar5 = DAT_0800a400;
    if (((uint)fVar9 & 0x80000000) == 0) {
      fVar5 = DAT_0800a404;
    }
    return fVar5;
  }
  if (-0x1b < iVar3) {
    if ((uint)((int)fVar9 * 2) < (uint)((int)param_2 * 2) || (int)fVar9 * 2 + (int)param_2 * -2 == 0
       ) {
      fVar7 = DAT_0800a428;
      fVar8 = DAT_0800a428;
      if ((((uint)param_2 & 0x80000000) != 0) &&
         (fVar7 = DAT_0800a430, fVar8 = DAT_0800a42c, ((uint)fVar9 & 0x80000000) == 0)) {
        fVar7 = DAT_0800a438;
        fVar8 = DAT_0800a434;
      }
    }
    else {
      fVar7 = DAT_0800a414;
      fVar8 = DAT_0800a410;
      if (((uint)fVar9 & 0x80000000) == 0) {
        fVar7 = DAT_0800a41c;
        fVar8 = DAT_0800a418;
      }
      fVar6 = -param_1;
      fVar1 = -fVar9;
      fVar9 = param_2;
      param_2 = fVar1;
      param_1 = fVar5;
      fVar5 = fVar6;
    }
    if ((uint)(((int)param_2 - (int)fVar9) * 2) < 0x1000000) {
      if ((((uint)fVar9 ^ (uint)param_2) & 0x80000000) == 0) {
        fVar9 = 0.5;
        fVar8 = fVar8 + DAT_0800a420;
        fVar7 = fVar7 + DAT_0800a424;
      }
      else {
        fVar9 = -0.5;
        fVar8 = fVar8 - DAT_0800a420;
        fVar7 = fVar7 - DAT_0800a424;
      }
      param_1 = (param_1 - fVar9 * fVar5) / (fVar5 + param_1 * fVar9);
    }
    else {
      param_1 = param_1 / fVar5;
    }
    fVar9 = param_1 * param_1;
    return fVar7 + param_1 * fVar9 *
                   (DAT_0800a44c +
                   fVar9 * (DAT_0800a448 +
                           fVar9 * (DAT_0800a444 + fVar9 * (DAT_0800a440 + fVar9 * DAT_0800a43c))))
           + param_1 + fVar8;
  }
  if (((uint)param_2 & 0x80000000) == 0) {
    iVar3 = FUN_0800a1e0(param_1 / fVar5);
    if (iVar3 == 4) {
      FUN_0800b114();
    }
    return param_1 / fVar5;
  }
  fVar5 = DAT_0800a408;
  if (((uint)fVar9 & 0x80000000) != 0) {
    fVar5 = DAT_0800a40c;
  }
  return fVar5;
}



/* 0800a458  FUN_0800a458 */

float FUN_0800a458(float param_1)

{
  uint in_r3;
  float fVar1;
  uint local_8;
  
  if ((uint)((int)param_1 * 2) < DAT_0800a570) {
    if ((uint)((int)param_1 * 2) < 0x73000000) {
      local_8 = 0xffffffff;
    }
    else {
      local_8 = 0;
    }
  }
  else if ((uint)ABS(param_1) < (uint)DAT_0800a580) {
    if (((uint)param_1 & 0x80000000) == 0) {
      fVar1 = (param_1 * DAT_0800a584 + DAT_0800a588) - DAT_0800a588;
    }
    else {
      fVar1 = (param_1 * DAT_0800a584 - DAT_0800a588) + DAT_0800a588;
    }
    local_8 = (int)fVar1 & 3;
    param_1 = (((param_1 - fVar1 * DAT_0800a58c) - fVar1 * DAT_0800a590) - fVar1 * DAT_0800a594) -
              fVar1 * DAT_0800a598;
  }
  else {
    local_8 = in_r3;
    param_1 = (float)FUN_0800b124(&local_8);
  }
  if (-1 < (int)local_8) {
    fVar1 = param_1 * param_1;
    if ((local_8 & 1) != 0) {
      param_1 = param_1 + param_1 * (DAT_0800a57c + fVar1 * (DAT_0800a578 - fVar1 * DAT_0800a574)) *
                                    fVar1;
      if ((local_8 & 2) == 0) {
        param_1 = -param_1;
      }
      return param_1;
    }
    fVar1 = fVar1 * (DAT_0800a5a4 + fVar1 * (DAT_0800a5a0 + fVar1 * DAT_0800a59c)) + 1.0;
    if ((local_8 & 2) != 0) {
      fVar1 = -fVar1;
    }
    return fVar1;
  }
  if ((uint)((int)param_1 * 2) < 0xff000000) {
    return 1.0;
  }
  if ((int)param_1 * 2 == 0xff000000) {
    FUN_08007786(1);
    return DAT_0800b100 / DAT_0800b100;
  }
  return param_1 + param_1;
}



/* 0800a5a8  FUN_0800a5a8 */

float FUN_0800a5a8(float param_1)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint in_fpscr;
  float fVar5;
  float fVar6;
  
  iVar4 = 0;
  if (0x7effffff < (int)param_1 - 0x800000U) {
    if (0xff000000 < (uint)((int)param_1 << 1)) {
      return param_1 + param_1;
    }
    if (param_1 == INFINITY) {
      return INFINITY;
    }
    if (param_1 < 0.0) {
      FUN_08007786(1);
      return DAT_0800b100 / DAT_0800b100;
    }
    in_fpscr = in_fpscr & 0xfffffff | (uint)(param_1 == 0.0) << 0x1e;
    if ((byte)(in_fpscr >> 0x1e) != 0) {
      FUN_08007786(2);
      fVar1 = (float)FUN_0800b0d4();
      return -fVar1;
    }
    iVar4 = -0x17;
    param_1 = param_1 * DAT_0800a724;
  }
  iVar3 = ((int)((int)param_1 + 0x80000U) >> 0x17) + -0x7f;
  uVar2 = ((int)param_1 + 0x80000U & 0x7fffff) >> 0x14;
  fVar1 = (float)(uVar2 * 0x100000 + 0x3f800000);
  param_1 = (float)((int)param_1 + iVar3 * -0x800000);
  iVar4 = iVar4 + iVar3;
  if (iVar4 != 0 || uVar2 != 0) {
    fVar1 = (param_1 - fVar1) / (param_1 + fVar1);
    fVar5 = (float)VectorSignedToFloat(iVar4,(byte)(in_fpscr >> 0x16) & 3);
    fVar6 = (float)VectorSignedToFloat(iVar4,(byte)(in_fpscr >> 0x16) & 3);
    return *(float *)(DAT_0800a6fc + 0x800a614 + uVar2 * 4) + fVar5 * DAT_0800a700 +
           *(float *)(DAT_0800a704 + 0x800a630 + uVar2 * 4) + fVar6 * DAT_0800a708 +
           fVar1 * fVar1 * fVar1 * (DAT_0800a6f8 + fVar1 * fVar1 * DAT_0800a6f4) +
           fVar1 * DAT_0800a70c;
  }
  param_1 = param_1 - 1.0;
  return param_1 * param_1 *
         (DAT_0800a71c +
         param_1 * (DAT_0800a718 + param_1 * (DAT_0800a714 + param_1 * DAT_0800a710))) +
         param_1 * DAT_0800a720 + param_1 * 0.421875;
}



/* 0800a728  FUN_0800a728 */

float FUN_0800a728(float param_1,float param_2)

{
  float fVar1;
  float *pfVar2;
  int iVar3;
  float fVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  uint in_fpscr;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  fVar4 = 1.0;
  iVar3 = 0;
  uVar7 = (int)param_2 * 2 + 0x2000000;
  fVar10 = param_2;
  if (0x7effffff < (int)param_1 - 0x800000U) {
    if (uVar7 < 0x40000000) goto LAB_0800aba4;
LAB_0800aacc:
    if (0x7effffff < (int)param_1 + 0x7f800000U) {
      bVar9 = ((uint)param_1 & 0x80000000) != 0;
      bVar8 = ABS(param_1) == 0.0;
      uVar7 = 0;
      if (!bVar8) {
        uVar7 = 0x1000000;
      }
      if (!bVar8) {
        bVar9 = (uint)((int)param_1 * 2) <= uVar7;
      }
      if (!bVar9 || (bVar8 || uVar7 == (int)param_1 * 2)) {
        if ((int)param_1 - 0x800000U < 0x7f000000) goto LAB_0800a764;
        goto LAB_0800abe6;
      }
      iVar3 = -0x1b;
      param_1 = param_1 * DAT_0800ab8c;
      if (((uint)param_1 & 0x80000000) == 0) goto LAB_0800a764;
    }
    param_1 = ABS(param_1);
    uVar7 = (uint)ABS(param_2) >> 0x17;
    if (uVar7 < 0x7f) {
LAB_0800ab04:
      FUN_08007786(1);
      return DAT_0800b100 / DAT_0800b100;
    }
    if (uVar7 < 0x97) {
      uVar7 = 1 << (0x96 - uVar7 & 0xff);
      if ((uVar7 - 1 & (uint)param_2) != 0) goto LAB_0800ab04;
      fVar4 = 1.0;
      if ((uVar7 & (uint)param_2) != 0) {
        fVar4 = -1.0;
      }
    }
LAB_0800a764:
    if ((uint)(DAT_0800ab44 + (int)param_1) < 0x2001) {
      param_1 = param_1 - 1.0;
      fVar1 = param_1 * DAT_0800ad84 +
              -(param_1 * param_1 * (0.5 - param_1 * (DAT_0800ab48 - param_1 * 0.25))) *
              DAT_0800ad88;
      fVar12 = (float)((int)(param_1 * DAT_0800ad80 + fVar1) + 0x800U & 0xfffff000);
      fVar1 = (param_1 * DAT_0800ad80 - fVar12) + fVar1;
    }
    else {
      uVar5 = (int)param_1 + 0x40000U >> 0x13;
      uVar7 = uVar5 & 0xf;
      iVar6 = ((uVar5 & 0xfff) >> 4) - 0x7f;
      param_1 = (float)((int)param_1 + iVar6 * -0x800000);
      fVar12 = (float)VectorSignedToFloat(uVar7,(byte)(in_fpscr >> 0x16) & 3);
      fVar11 = fVar12 * DAT_0800ab4c + 1.0;
      fVar12 = (float)((int)(param_1 + fVar11) + 0x800U & 0xfffff000);
      fVar15 = 1.0 / (param_1 + fVar11);
      fVar1 = (float)((int)((param_1 - fVar11) * fVar15) + 0x800U & 0xfffff000);
      fVar15 = (((param_1 - fVar11) - fVar1 * fVar12) - fVar1 * ((fVar11 - fVar12) + param_1)) *
               fVar15;
      fVar12 = fVar1 + fVar15;
      fVar11 = fVar15 * 1.0 +
               (DAT_0800ab48 + fVar12 * fVar12 * DAT_0800ab50) * fVar12 * fVar12 * fVar12;
      fVar12 = (float)((int)(fVar1 * 1.0 + fVar11) + 0x800U & 0xfffff000);
      fVar1 = fVar12 * DAT_0800ab58 + ((fVar1 * 1.0 - fVar12) + fVar11) * DAT_0800ab5c;
      fVar11 = (float)((int)(fVar12 * DAT_0800ab54 + fVar1) + 0x800U & 0xfffff000);
      fVar1 = (fVar12 * DAT_0800ab54 - fVar11) + fVar1;
      pfVar2 = (float *)(DAT_0800ab60 + 0x800a860 + uVar7 * 8);
      fVar14 = *pfVar2;
      fVar15 = pfVar2[1];
      fVar13 = (float)VectorSignedToFloat((iVar3 + iVar6) * 0x10,(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (float)((int)(fVar1 + fVar15 + fVar11 + fVar14 + fVar13) + 0x800U & 0xfffff000);
      fVar1 = fVar1 - ((((fVar12 - fVar13) - fVar14) - fVar11) - fVar15);
    }
    fVar11 = (float)((int)fVar10 + 0x800U & 0xfffff000);
    fVar15 = fVar12 * fVar11;
    if (((int)ABS(fVar15) < 0x45800001) || (0xff000000 < (uint)((int)ABS(fVar15) << 1))) {
      fVar10 = fVar12 * (fVar10 - fVar11) + fVar1 * (fVar11 + (fVar10 - fVar11));
      fVar12 = (float)((int)(fVar15 + fVar10) + 0x800U & 0xfffff000);
      fVar10 = (fVar15 - fVar12) + fVar10;
    }
    else {
      fVar12 = (float)((uint)fVar15 & 0x80000000 | 0x45800000);
      fVar10 = DAT_0800ab40;
    }
    if (fVar12 + fVar10 < 0.0) {
      fVar1 = -0.5;
    }
    else {
      fVar1 = 0.5;
    }
    uVar7 = (uint)(fVar1 + fVar12 + fVar10);
    fVar11 = (float)VectorSignedToFloat((int)uVar7 >> 4,(byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
    fVar1 = (float)VectorSignedToFloat(uVar7,(byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
    fVar10 = (fVar12 - fVar1) + fVar10;
    uVar7 = uVar7 & 0xf;
    fVar12 = *(float *)(DAT_0800ab70 + 0x800a982 + uVar7 * 4) +
             *(float *)(DAT_0800ab74 + 0x800a98e + uVar7 * 4) *
             (DAT_0800ab6c + fVar10 * (DAT_0800ab68 + fVar10 * DAT_0800ab64)) * fVar10 +
             *(float *)(DAT_0800ab78 + 0x800a99e + uVar7 * 4);
    fVar10 = ABS(fVar11);
    if (((int)fVar10 < DAT_0800ab7c) && ((uint)((int)fVar10 << 1) < 0xff000001)) {
      fVar10 = (float)VectorFloatToUnsigned((fVar11 + DAT_0800ab80) * DAT_0800ab84,3);
      return fVar10 * fVar4 * fVar12;
    }
    if (((int)fVar10 < DAT_0800ab88) && ((uint)((int)fVar10 << 1) < 0xff000001)) {
      iVar3 = (int)fVar11 / 2;
      fVar10 = (float)(iVar3 * 0x800000 + 0x3f800000) * fVar4 * fVar12 *
               (float)(((int)fVar11 - iVar3) * 0x800000 + 0x3f800000);
      if (ABS(fVar10) == INFINITY) {
        FUN_08007786(2);
        uVar7 = FUN_0800b104();
        return (float)((uint)fVar4 & 0x80000000 | uVar7 & 0x7fffffff);
      }
      if (ABS(fVar10) != 0.0) {
        iVar3 = FUN_0800a1e0(fVar10);
        if (iVar3 == 4) {
          FUN_0800b114();
        }
        return fVar10;
      }
    }
    else if (0.0 <= fVar11) {
      FUN_08007786(2);
      uVar7 = FUN_0800b104();
      return (float)((uint)fVar4 & 0x80000000 | uVar7 & 0x7fffffff);
    }
    FUN_08007786(2);
    uVar7 = FUN_0800b114();
    return (float)((uint)fVar4 & 0x80000000 | uVar7 & 0x7fffffff);
  }
  if (0x3fffffff < uVar7) goto LAB_0800a764;
LAB_0800aba4:
  uVar7 = (int)param_2 * 2 + 0x2000000;
  if (0x1ffffff < uVar7) {
    in_fpscr = in_fpscr & 0xfffffff | (uint)(param_2 == 0.0) << 0x1e;
    if ((byte)(in_fpscr >> 0x1e) == 0) {
      param_2 = (float)((uint)param_2 & 0x80000000 | 0x1f800000);
      fVar10 = param_2;
    }
    else {
      bVar9 = ((uint)param_1 & 0x80000000) != 0;
      if (ABS(param_1) != 0.0) {
        bVar9 = (uint)((int)param_1 * 2) < 0xff000001;
      }
      if (bVar9 && (ABS(param_1) != 0.0 && (int)param_1 * 2 != 0xff000000)) {
        return 1.0;
      }
    }
    goto LAB_0800aacc;
  }
  if (uVar7 < 0x1000000) {
    fVar10 = (float)((int)param_2 - 0x800000);
    goto LAB_0800aacc;
  }
LAB_0800abe6:
  fVar4 = ABS(param_1);
  if (((int)fVar4 + 0x807fffffU < DAT_0800ad70) || ((int)ABS(param_2) + 0x807fffffU < DAT_0800ad70))
  {
LAB_0800b0ee:
    return param_1 + fVar10;
  }
  if (param_1 == 1.0 || ABS(param_2) == 0.0) {
    return 1.0;
  }
  if ((uint)fVar4 < 0x7f800001) {
    fVar4 = ABS(param_2);
  }
  if (0x7f800000 < (uint)fVar4) goto LAB_0800b0ee;
  if (param_1 == INFINITY) {
    if (((uint)param_2 & 0x80000000) != 0) {
      return DAT_0800ab40;
    }
    return DAT_0800ad78;
  }
  uVar7 = (uint)ABS(param_2) >> 0x17;
  if (uVar7 < 0x7f) {
LAB_0800ac48:
    iVar3 = 0;
  }
  else if (uVar7 < 0x97) {
    uVar7 = 1 << (0x96 - uVar7 & 0xff);
    if ((uVar7 - 1 & (uint)param_2) != 0) goto LAB_0800ac48;
    if ((uVar7 & (uint)param_2) == 0) goto LAB_0800ac5c;
    iVar3 = 1;
  }
  else {
LAB_0800ac5c:
    iVar3 = 2;
  }
  if (param_1 != -INFINITY) {
    if (param_1 == 0.0) {
      if (((uint)param_2 & 0x80000000) == 0) {
        return DAT_0800ab40;
      }
    }
    else {
      if (param_1 != -0.0) {
        if (param_1 == -1.0) {
          return 1.0;
        }
        if ((uint)(0x7effffff < (uint)((int)param_1 * 2)) != ((int)param_2 >> 0x1f) + 1U) {
          return DAT_0800ab40;
        }
        return DAT_0800ad78;
      }
      if (param_2 == INFINITY) {
        return DAT_0800ab40;
      }
      if (param_2 != -INFINITY) {
        if (((uint)param_2 & 0x80000000) == 0) {
          if (iVar3 == 0) {
            return DAT_0800ab40;
          }
          goto joined_r0x0800ac94;
        }
        if ((iVar3 != 0) && (iVar3 == 1)) {
          FUN_08007786(2);
          fVar10 = (float)FUN_0800b0d4();
          return -fVar10;
        }
      }
    }
    FUN_08007786(2);
    fVar10 = (float)FUN_0800b0d4();
    return fVar10;
  }
  if (((uint)param_2 & 0x80000000) == 0) {
    if (iVar3 != 1) {
      return DAT_0800ad78;
    }
    return DAT_0800ad74;
  }
joined_r0x0800ac94:
  if (iVar3 != 1) {
    return DAT_0800ab40;
  }
  return DAT_0800ad7c;
}



/* 0800ad8c  FUN_0800ad8c */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

float FUN_0800ad8c(float param_1)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  float fVar2;
  uint local_10;
  
  if ((uint)((int)param_1 * 2) < DAT_0800aee4) {
    if ((uint)((int)param_1 * 2) < 0x73000000) {
      local_10 = 0xffffffff;
    }
    else {
      local_10 = 0;
    }
  }
  else if ((uint)ABS(param_1) < (uint)DAT_0800aef4) {
    if (((uint)param_1 & 0x80000000) == 0) {
      fVar2 = (param_1 * DAT_0800aef8 + DAT_0800aefc) - DAT_0800aefc;
    }
    else {
      fVar2 = (param_1 * DAT_0800aef8 - DAT_0800aefc) + DAT_0800aefc;
    }
    local_10 = (int)fVar2 & 3;
    param_1 = (((param_1 - fVar2 * DAT_0800af00) - fVar2 * DAT_0800af04) - fVar2 * DAT_0800af08) -
              fVar2 * DAT_0800af0c;
  }
  else {
    param_1 = (float)FUN_0800b124(&local_10);
  }
  if (-1 < (int)local_10) {
    if ((local_10 & 1) == 0) {
      fVar2 = param_1 * param_1;
      param_1 = param_1 + param_1 * (DAT_0800af18 + fVar2 * (DAT_0800af14 - fVar2 * DAT_0800af10)) *
                                    fVar2;
      if ((local_10 & 2) == 0) {
        return param_1;
      }
    }
    else {
      param_1 = param_1 * param_1;
      param_1 = param_1 * (DAT_0800aef0 + param_1 * (DAT_0800aeec + param_1 * DAT_0800aee8)) + 1.0;
      if ((local_10 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0800adf0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        fVar2 = (float)(*UNRECOVERED_JUMPTABLE)();
        return fVar2;
      }
    }
    return -param_1;
  }
  if ((uint)((int)param_1 * 2) < 0xff000000) {
    iVar1 = FUN_0800a1e0(param_1);
    if (iVar1 == 4) {
      FUN_0800b114();
    }
    return param_1;
  }
  if ((int)param_1 * 2 == 0xff000000) {
    FUN_08007786(1);
    return DAT_0800b100 / DAT_0800b100;
  }
  return param_1 + param_1;
}



/* 0800af1c  FUN_0800af1c */

float FUN_0800af1c(float param_1)

{
  if ((0x7f800000 - (int)ABS(SQRT(param_1)) < 0) && (-1 < 0x7f800000 - (int)ABS(param_1))) {
    FUN_08007786(1);
  }
  return SQRT(param_1);
}



/* 0800af58  FUN_0800af58 */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

float FUN_0800af58(float param_1)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  float fVar2;
  uint local_10;
  
  if ((uint)((int)param_1 * 2) < DAT_0800b09c) {
    if ((uint)((int)param_1 * 2) < 0x73000000) {
      local_10 = 0xffffffff;
    }
    else {
      local_10 = 0;
    }
  }
  else if ((uint)ABS(param_1) < (uint)DAT_0800b0b8) {
    if (((uint)param_1 & 0x80000000) == 0) {
      fVar2 = (param_1 * DAT_0800b0bc + DAT_0800b0c0) - DAT_0800b0c0;
    }
    else {
      fVar2 = (param_1 * DAT_0800b0bc - DAT_0800b0c0) + DAT_0800b0c0;
    }
    local_10 = (int)fVar2 & 3;
    param_1 = (((param_1 - fVar2 * DAT_0800b0c4) - fVar2 * DAT_0800b0c8) - fVar2 * DAT_0800b0cc) -
              fVar2 * DAT_0800b0d0;
  }
  else {
    param_1 = (float)FUN_0800b124(&local_10);
  }
  if (-1 < (int)local_10) {
    fVar2 = param_1 * param_1;
    if ((local_10 & 1) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0800afd2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      fVar2 = (float)(*UNRECOVERED_JUMPTABLE)();
      return fVar2;
    }
    return -1.0 / (param_1 +
                  param_1 * (DAT_0800b0b4 +
                            fVar2 * (DAT_0800b0b0 +
                                    fVar2 * (DAT_0800b0ac +
                                            fVar2 * (DAT_0800b0a8 +
                                                    fVar2 * (DAT_0800b0a4 + fVar2 * DAT_0800b0a0))))
                            ) * fVar2);
  }
  if ((uint)((int)param_1 * 2) < 0xff000000) {
    iVar1 = FUN_0800a1e0(param_1);
    if (iVar1 == 4) {
      FUN_0800b114();
    }
    return param_1;
  }
  if ((int)param_1 * 2 == 0xff000000) {
    FUN_08007786(1);
    return DAT_0800b100 / DAT_0800b100;
  }
  return param_1 + param_1;
}



/* 0800b0d4  FUN_0800b0d4 */

float FUN_0800b0d4(void)

{
  return 1.0 / DAT_0800b0e4;
}



/* 0800b104  FUN_0800b104 */

float FUN_0800b104(void)

{
  return DAT_0800b110 * DAT_0800b110;
}



/* 0800b114  FUN_0800b114 */

float FUN_0800b114(void)

{
  return DAT_0800b120 * DAT_0800b120;
}



/* 0800b124  FUN_0800b124 */

float FUN_0800b124(float param_1,uint *param_2,uint param_3)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  float fVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint in_fpscr;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  fVar12 = DAT_0800b264;
  if (0xfeffffff < param_3 * 2) {
    *param_2 = 0xffffffff;
    return param_1;
  }
  uVar5 = param_3 << 8 | 0x80000000;
  uVar2 = ((param_3 & 0x7fffffff) >> 0x17) - 0x78;
  uVar9 = uVar2 & 0x1f;
  uVar8 = 0x20 - uVar9;
  iVar3 = DAT_0800b260 + 0x800b15c + ((int)(((param_3 & 0x7fffffff) >> 0x17) - 0x78) >> 5) * 4;
  uVar2 = *(uint *)(DAT_0800b260 + 0x800b15c + ((int)uVar2 >> 5) * 4);
  if (uVar9 == 0) {
    uVar6 = *(uint *)(iVar3 + 4);
    uVar8 = *(uint *)(iVar3 + 8);
  }
  else {
    uVar2 = uVar2 << uVar9 | *(uint *)(iVar3 + 4) >> (uVar8 & 0xff);
    uVar6 = *(uint *)(iVar3 + 4) << uVar9 | *(uint *)(iVar3 + 8) >> (uVar8 & 0xff);
    uVar8 = *(uint *)(iVar3 + 8) << uVar9 | *(uint *)(iVar3 + 0xc) >> (uVar8 & 0xff);
  }
  uVar9 = (uint)((ulonglong)uVar6 * (ulonglong)uVar5 >> 0x20);
  uVar8 = (uint)((ulonglong)uVar8 * (ulonglong)uVar5 >> 0x20);
  lVar1 = (ulonglong)uVar6 * (ulonglong)uVar5 +
          CONCAT44((int)((ulonglong)uVar2 * (ulonglong)uVar5),uVar8);
  uVar7 = (uint)lVar1;
  uVar6 = (uint)((ulonglong)lVar1 >> 0x20);
  if (uVar7 < uVar8) {
    if (uVar6 <= uVar9) {
LAB_0800b1c2:
      iVar3 = 1;
      goto LAB_0800b1c8;
    }
  }
  else if (uVar6 < uVar9) goto LAB_0800b1c2;
  iVar3 = 0;
LAB_0800b1c8:
  iVar3 = iVar3 + (int)((ulonglong)uVar2 * (ulonglong)uVar5 >> 0x20);
  fVar13 = (float)VectorSignedToFloat(iVar3 * 0x4000000 | (uVar6 >> 0x13) << 0xd,
                                      (byte)(in_fpscr >> 0x16) & 3);
  uVar2 = iVar3 + 0x20U >> 6;
  fVar10 = (float)VectorUnsignedToFloat(uVar6 * 0x2000,(byte)(in_fpscr >> 0x16) & 3);
  *param_2 = uVar2;
  fVar11 = (float)VectorUnsignedToFloat(uVar7,(byte)(in_fpscr >> 0x16) & 3);
  fVar4 = (float)((int)(fVar13 + fVar10 * fVar12 + fVar11 * DAT_0800b268) + 0x800U & 0xfffff000);
  fVar12 = fVar4 * DAT_0800b26c +
           (fVar11 * DAT_0800b268 - ((fVar4 - fVar13) - fVar10 * fVar12)) * DAT_0800b270 +
           fVar4 * DAT_0800b274;
  if ((param_3 & 0x80000000) != 0) {
    *param_2 = 0x10000000 - uVar2;
    return -fVar12;
  }
  return fVar12;
}



/* 0800b278  FUN_0800b278 */

int FUN_0800b278(int param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  for (iVar2 = 0; iVar2 < param_3; iVar2 = iVar2 + 1) {
    iVar4 = iVar3 + 1;
    bVar1 = *(byte *)(param_2 + iVar3);
    iVar3 = iVar3 + 2;
    *(undefined1 *)(param_1 + (uint)bVar1) = *(undefined1 *)(param_2 + iVar4);
    iVar5 = iVar5 + (uint)*(byte *)(param_1 + (uint)bVar1);
  }
  if (iVar5 == *(int *)(param_2 + iVar3)) {
    iVar3 = iVar3 + 4;
  }
  else {
    iVar3 = -1;
  }
  return iVar3;
}



/* 0800b2ba  FUN_0800b2ba */

void FUN_0800b2ba(void)

{
  undefined1 auStack_58 [84];
  
  FUN_08009828(auStack_58);
  return;
}



/* 0800b2c8  FUN_0800b2c8 */

bool FUN_0800b2c8(void)

{
  int iVar1;
  
  iVar1 = FUN_0800991c();
  return iVar1 == 0;
}



/* 0800b2d8  FUN_0800b2d8 */

undefined1 FUN_0800b2d8(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 auStack_18 [20];
  
  uVar1 = FUN_08009880(auStack_18,param_1);
  return uVar1;
}



/* 0800b2f4  FUN_0800b2f4 */

int FUN_0800b2f4(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  while( true ) {
    if (param_3 <= uVar1) {
      return 0;
    }
    iVar2 = param_1 + 0xb18 + uVar1 * 0xac;
    if ((*(int *)(iVar2 + 4) == -1) && (-1 < *(char *)(iVar2 + 0x18))) break;
    uVar1 = uVar1 + 1;
  }
  FUN_0800dae0(iVar2,*(undefined4 *)(param_1 + 0x14),param_2);
  FUN_0800cd58(param_1 + uVar1 * 0x514 + 0x161c,0x28,0x20,0);
  *(uint *)(param_1 + 0xb18 + uVar1 * 0xac + 0xa8) = param_1 + 0x1618 + uVar1 * 0x514;
  *(uint *)(param_1 + 0x1618 + uVar1 * 0x514) = param_1 + 0xb18 + uVar1 * 0xac;
  *(uint *)(param_1 + 0x14) = (*(int *)(param_1 + 0x14) + 1U) % 0xff;
  return iVar2;
}



/* 0800b3b0  FUN_0800b3b0 */

undefined4 FUN_0800b3b0(int param_1,int param_2,undefined2 *param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint in_fpscr;
  uint uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  undefined4 uVar13;
  float fVar14;
  
  iVar2 = DAT_0800b608;
  uVar4 = 0;
  if ((*(byte *)(param_1 + 0x2f) & 4) == (*(byte *)(param_2 + 0x2f) & 4)) {
    fVar6 = (float)FUN_0800d4e4(param_1,param_2);
    fVar7 = (float)FUN_0800cce4(*(float *)(param_1 + 8) - *(float *)(param_2 + 8));
    fVar8 = (float)FUN_0800cce4(*(float *)(param_1 + 4) - *(float *)(param_2 + 4));
    fVar9 = (float)FUN_0800cce4(*(float *)(param_1 + 0x28) - *(float *)(param_2 + 0x28));
    fVar10 = *(float *)(param_1 + 0x28) + *(float *)(param_2 + 0x28);
    fVar11 = *(float *)(iVar2 + 0x18);
    uVar5 = in_fpscr & 0xfffffff |
            (uint)(0.0 <= *(float *)(param_1 + 8) * *(float *)(param_2 + 8)) << 0x1d;
    if ((byte)(uVar5 >> 0x1d) == 0) {
      fVar11 = fVar11 + DAT_0800b610;
    }
    fVar12 = (float)FUN_0800fa10(param_1,param_2,0);
    if (fVar10 <= fVar6) {
      bVar1 = false;
      fVar9 = DAT_0800b61c;
      for (uVar3 = 1; uVar3 < 3; uVar3 = uVar3 + 1) {
        fVar12 = (float)VectorUnsignedToFloat(uVar3,(byte)((uVar5 & 0xfffffff) >> 0x16) & 3);
        fVar14 = (float)VectorUnsignedToFloat(uVar3,(byte)((uVar5 & 0xfffffff) >> 0x16) & 3);
        if ((fVar7 < (*(float *)(iVar2 + 100) * fVar14 + 1.0) * fVar11) &&
           (fVar6 < fVar10 + *(float *)(iVar2 + 0x68) * fVar12)) {
          bVar1 = true;
          break;
        }
        fVar9 = fVar9 - 10.0;
      }
      if (!bVar1) {
        fVar9 = DAT_0800b60c;
      }
    }
    else {
      fVar10 = DAT_0800b60c;
      if (fVar9 <= fVar6) {
        if (fVar11 <= fVar7) {
          if (fVar11 * 1.5 <= fVar7) {
            if (fVar11 * 2.0 <= fVar7) {
              if (fVar7 < fVar11 * 2.5) {
                fVar10 = DAT_0800b60c + DAT_0800b618;
              }
            }
            else {
              fVar10 = DAT_0800b60c + -20.0;
            }
          }
          else {
            fVar10 = DAT_0800b60c + -10.0;
          }
        }
        else {
          fVar10 = DAT_0800b60c - DAT_0800b60c;
        }
      }
      fVar9 = (fVar10 - fVar12) + fVar12 + DAT_0800b614;
      if (fVar9 <= 0.0) {
        fVar9 = DAT_0800b60c;
      }
    }
    if (*(float *)(iVar2 + 0x14) < fVar8) {
      fVar9 = fVar9 - 10.0;
    }
  }
  else {
    uVar4 = 0xf1;
    fVar9 = DAT_0800b60c;
  }
  if (param_3 != (undefined2 *)0x0) {
    if (0.0 <= fVar9) {
      uVar13 = VectorFloatToUnsigned(fVar9,3);
      *param_3 = (short)uVar13;
    }
    else {
      *param_3 = 0;
    }
  }
  return uVar4;
}



/* 0800b620  FUN_0800b620 */

undefined4 FUN_0800b620(int param_1,int param_2,float *param_3)

{
  int iVar1;
  undefined4 uVar2;
  float fVar3;
  
  iVar1 = DAT_0800b6d0;
  if ((*(byte *)(param_1 + 0xc) & 1) == (*(byte *)(param_2 + 0xc) & 1)) {
    fVar3 = (float)FUN_0800e424(param_1,param_2);
    if (param_3 != (float *)0x0) {
      *param_3 = fVar3;
    }
    if (*(float *)(iVar1 + 0x10) <= fVar3) {
      uVar2 = 0xf2;
    }
    else if (*(float *)(iVar1 + 0x18) <= ABS(*(float *)(param_1 + 8) - *(float *)(param_2 + 8))) {
      uVar2 = 0xf3;
    }
    else if (*(float *)(iVar1 + 0x14) <= ABS(*(float *)(param_1 + 4) - *(float *)(param_2 + 4))) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0xf1;
  }
  return uVar2;
}



/* 0800b6d4  FUN_0800b6d4 */

float FUN_0800b6d4(float param_1,float param_2)

{
  if (param_1 < param_2) {
    param_1 = param_2 - param_1;
  }
  else {
    param_1 = param_1 - param_2;
  }
  return param_1;
}



/* 0800b704  FUN_0800b704 */

void FUN_0800b704(void)

{
  FUN_08009488();
  return;
}



/* 0800b70c  FUN_0800b70c */

void FUN_0800b70c(float param_1,float *param_2,undefined4 param_3,float *param_4)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  iVar1 = DAT_0800b86c;
  FUN_08007680(param_2,param_3,0x30);
  *param_2 = *param_2 + param_2[2] * param_1;
  fVar2 = (float)FUN_0800cce4(param_2[2]);
  if (1.5 <= fVar2) {
    if ((int)((uint)*(byte *)(iVar1 + 2) << 0x1f) < 0) {
      fVar2 = (float)FUN_0800af58(param_2[5]);
      fVar3 = (float)FUN_0800af1c(fVar2 * fVar2 + 1.0);
      param_2[8] = *param_2 / fVar3;
      param_2[7] = param_2[8] * fVar2;
    }
    else {
      fVar2 = (float)FUN_0800a458(param_2[6]);
      fVar4 = *param_2;
      fVar3 = (float)FUN_0800ad8c(param_2[6]);
      param_2[9] = fVar3 * *param_2;
      fVar3 = (float)FUN_0800ad8c(param_2[5]);
      param_2[7] = fVar3 * fVar2 * fVar4;
      fVar3 = (float)FUN_0800a458(param_2[5]);
      param_2[8] = fVar3 * fVar2 * fVar4;
    }
  }
  else {
    param_2[7] = param_2[7] + *param_4;
    param_2[8] = param_2[8] + param_4[1];
    param_2[9] = param_2[9] + param_4[2];
    fVar2 = (float)FUN_0800f78c(param_2 + 7);
    *param_2 = fVar2;
    fVar2 = (float)FUN_0800a208(param_2[7],param_2[8]);
    param_2[5] = fVar2;
    fVar2 = (float)FUN_0800ad8c(param_2[9] / *param_2);
    param_2[6] = fVar2;
  }
  return;
}



/* 0800b870  FUN_0800b870 */

int FUN_0800b870(int param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_0800b278(param_2,param_1,0x20);
  if (iVar1 != -1) {
    FUN_08007728(DAT_0800b970,0x40);
    iVar1 = FUN_0800b278(DAT_0800b970,param_1 + iVar1,0x40);
    if (iVar1 == -1) {
      iVar1 = 2;
    }
    else if ((((*DAT_0800b970 == *DAT_0800b974) && (DAT_0800b970[1] == DAT_0800b974[1])) &&
             (DAT_0800b970[2] == DAT_0800b974[2])) && (DAT_0800b970[3] == DAT_0800b974[3])) {
      if (((uint)DAT_0800b970[4] < (uint)DAT_0800b970[0xc]) &&
         ((uint)DAT_0800b970[0xc] < (uint)DAT_0800b970[8])) {
        iVar1 = 0;
      }
      else if (DAT_0800b970[0xc] == DAT_0800b970[4]) {
        if ((uint)DAT_0800b970[5] < (uint)DAT_0800b970[0xd]) {
          iVar1 = 0;
        }
        else if (DAT_0800b970[0xd] == DAT_0800b970[5]) {
          if ((uint)DAT_0800b970[0xe] < (uint)DAT_0800b970[6]) {
            iVar1 = 1;
          }
          else {
            iVar1 = 0;
          }
        }
        else {
          iVar1 = 1;
        }
      }
      else if (DAT_0800b970[0xc] == DAT_0800b970[8]) {
        if ((uint)DAT_0800b970[0xd] < (uint)DAT_0800b970[9]) {
          iVar1 = 0;
        }
        else if (DAT_0800b970[0xd] == DAT_0800b970[9]) {
          if ((uint)DAT_0800b970[10] < (uint)DAT_0800b970[0xe]) {
            iVar1 = 1;
          }
          else {
            iVar1 = 0;
          }
        }
        else {
          iVar1 = 1;
        }
      }
      else {
        iVar1 = 1;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  return iVar1;
}



/* 0800b978  FUN_0800b978 */

void FUN_0800b978(int param_1,undefined4 param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 local_28;
  
  iVar2 = 0;
  local_28 = 0;
  for (iVar4 = 0; iVar4 < 0x20; iVar4 = iVar4 + 1) {
    iVar3 = iVar2 + 1;
    pbVar1 = (byte *)(param_1 + iVar2);
    iVar2 = iVar2 + 2;
    *(undefined1 *)(param_1 + iVar3) = *(undefined1 *)(param_3 + (uint)*pbVar1);
    local_28 = (uint)*(byte *)(param_3 + (uint)*pbVar1) + local_28;
  }
  for (iVar4 = 0x20; iVar4 < 0x48; iVar4 = iVar4 + 1) {
    if (iVar4 % 2 == 0) {
      *(char *)(param_1 + iVar2) = (char)iVar4;
      *(undefined1 *)(param_1 + iVar2 + 1) = *(undefined1 *)(param_3 + iVar4);
    }
    else {
      *(undefined1 *)(param_1 + iVar2) = *(undefined1 *)(param_3 + iVar4);
      *(char *)(param_1 + iVar2 + 1) = (char)iVar4;
    }
    iVar2 = iVar2 + 2;
    local_28 = (uint)*(byte *)(param_3 + iVar4) + local_28;
  }
  *(undefined1 *)(param_1 + iVar2) = (undefined1)local_28;
  *(undefined1 *)(param_1 + iVar2 + 1) = local_28._1_1_;
  *(undefined1 *)(param_1 + iVar2 + 2) = local_28._2_1_;
  *(undefined1 *)(param_1 + iVar2 + 3) = local_28._3_1_;
  return;
}



/* 0800ba4c  FUN_0800ba4c */

void FUN_0800ba4c(undefined4 param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_0800bacc;
  for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1) {
    iVar2 = param_2 + uVar3 * 0x30;
    if ((((*(char *)(iVar2 + 0x2e) != '\0') && (*(char *)(iVar2 + 0x2e) != -1)) &&
        ((*(byte *)(iVar2 + 0x2f) & 8) == 0)) &&
       (iVar2 = FUN_0800b2f4(param_1,iVar2,0x10), iVar2 != 0)) {
      FUN_0800c858(*(undefined4 *)(iVar1 + 0x1c),*(undefined4 *)(iVar1 + 0x20),iVar2);
      *(undefined4 *)(iVar2 + 0x60) = DAT_0800bad0;
      *(undefined4 *)(iVar2 + 100) = DAT_0800bad0;
      *(undefined4 *)(iVar2 + 0x68) = DAT_0800bad0;
    }
  }
  return;
}



/* 0800bad4  FUN_0800bad4 */

int FUN_0800bad4(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  uint in_fpscr;
  float fVar9;
  undefined4 uVar10;
  float fVar11;
  undefined4 local_48;
  float local_44;
  uint local_40;
  undefined4 local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int iStack_2c;
  uint uStack_28;
  
  iVar3 = DAT_0800bda0;
  local_34 = 0;
  local_30 = param_1;
  iStack_2c = param_2;
  uStack_28 = param_3;
  for (uVar8 = 0; uVar8 < param_3; uVar8 = uVar8 + 1) {
    iVar5 = param_2 + uVar8 * 0x28;
    fVar9 = *(float *)(iVar5 + 4);
    fVar11 = *(float *)(iVar3 + 0xc);
    uVar4 = in_fpscr & 0xfffffff | (uint)(fVar9 < fVar11) << 0x1f | (uint)(fVar9 == fVar11) << 0x1e;
    in_fpscr = uVar4 | (uint)(NAN(fVar9) || NAN(fVar11)) << 0x1c;
    bVar2 = (byte)(uVar4 >> 0x18);
    if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
      puVar6 = (undefined4 *)(local_30 + local_34 * 0x30);
      FUN_0800da6c(*(undefined4 *)(iVar3 + 8),puVar6);
      *DAT_0800bda4 = iVar5;
      local_38 = 1;
      local_40 = uVar8;
      while (local_40 = local_40 + 1, local_40 < param_3) {
        iVar7 = param_2 + local_40 * 0x28;
        fVar9 = *(float *)(iVar7 + 4);
        fVar11 = *(float *)(iVar3 + 0xc);
        uVar4 = in_fpscr & 0xfffffff | (uint)(fVar9 < fVar11) << 0x1f |
                (uint)(fVar9 == fVar11) << 0x1e;
        in_fpscr = uVar4 | (uint)(NAN(fVar9) || NAN(fVar11)) << 0x1c;
        bVar2 = (byte)(uVar4 >> 0x18);
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
          local_44 = DAT_0800bda8;
          uVar4 = FUN_0800b620(iVar5,iVar7,&local_44);
          if (uVar4 < 0xf1) {
            if (uVar4 == 1) {
              *(uint *)(iVar7 + 0xc) = *(uint *)(iVar7 + 0xc) | 4;
            }
            uVar4 = local_38 + 1;
            DAT_0800bda4[local_38] = iVar7;
            in_fpscr = in_fpscr & 0xfffffff | (uint)(local_44 <= (float)puVar6[10]) << 0x1d;
            local_38 = uVar4;
            if ((byte)(in_fpscr >> 0x1d) == 0) {
              puVar6[10] = local_44;
            }
          }
        }
      }
      uVar4 = in_fpscr & 0xfffffff;
      if (*DAT_0800bdac < (float)puVar6[10]) {
        *DAT_0800bdac = (float)puVar6[10];
      }
      fVar9 = (float)puVar6[10];
      fVar11 = *(float *)(iVar3 + 0x6c);
      uVar1 = uVar4 | (uint)(fVar9 < fVar11) << 0x1f | (uint)(fVar9 == fVar11) << 0x1e;
      in_fpscr = uVar1 | (uint)(NAN(fVar9) || NAN(fVar11)) << 0x1c;
      bVar2 = (byte)(uVar1 >> 0x18);
      if ((bool)(bVar2 >> 6 & 1) || bVar2 >> 7 != ((byte)(in_fpscr >> 0x1c) & 1)) {
        in_fpscr = uVar4 | (uint)(*(float *)(iVar3 + 8) <= (float)puVar6[10]) << 0x1d;
        if ((byte)(in_fpscr >> 0x1d) == 0) {
          puVar6[10] = *(undefined4 *)(iVar3 + 8);
        }
      }
      else {
        puVar6[10] = *(undefined4 *)(iVar3 + 0x6c);
      }
      local_3c = *(undefined4 *)(iVar5 + 0xc);
      puVar6[3] = local_3c;
      *(undefined1 *)((int)puVar6 + 0x2e) = 0;
      for (uVar4 = 0; uVar4 < local_38; uVar4 = uVar4 + 1) {
        iVar5 = DAT_0800bda4[uVar4];
        if ((*(byte *)(iVar5 + 0xc) & 4) == 0) {
          puVar6[3] = *(byte *)(iVar5 + 0xc) & 8 | puVar6[3];
          puVar6[7] = (float)puVar6[7] + *(float *)(iVar5 + 0x1c) * *(float *)(iVar5 + 4);
          puVar6[8] = (float)puVar6[8] + *(float *)(iVar5 + 0x20) * *(float *)(iVar5 + 4);
          puVar6[9] = (float)puVar6[9] + *(float *)(iVar5 + 0x24) * *(float *)(iVar5 + 4);
          puVar6[2] = (float)puVar6[2] + *(float *)(iVar5 + 8) * *(float *)(iVar5 + 4);
          puVar6[1] = (float)puVar6[1] + *(float *)(iVar5 + 4);
          *(char *)((int)puVar6 + 0x2e) = *(char *)((int)puVar6 + 0x2e) + '\x01';
        }
        *(float *)(iVar5 + 4) = -*(float *)(iVar5 + 4);
      }
      puVar6[7] = (float)puVar6[7] / (float)puVar6[1];
      puVar6[8] = (float)puVar6[8] / (float)puVar6[1];
      puVar6[9] = (float)puVar6[9] / (float)puVar6[1];
      puVar6[2] = (float)puVar6[2] / (float)puVar6[1];
      fVar9 = (float)VectorUnsignedToFloat
                               ((uint)*(byte *)((int)puVar6 + 0x2e),(byte)(in_fpscr >> 0x16) & 3);
      puVar6[1] = (float)puVar6[1] / fVar9;
      if (*(char *)((int)puVar6 + 0x2e) != '\0') {
        if ((int)((uint)*(byte *)(iVar3 + 2) << 0x1f) < 0) {
          uVar10 = FUN_0800af1c((float)puVar6[7] * (float)puVar6[7] +
                                (float)puVar6[8] * (float)puVar6[8]);
          puVar6[7] = uVar10;
          uVar10 = FUN_0800a208(puVar6[7],puVar6[8]);
          puVar6[5] = uVar10;
          puVar6[6] = DAT_0800bda8;
        }
        else {
          FUN_0800f71c(&local_48,puVar6 + 7);
          *puVar6 = local_48;
          puVar6[5] = local_44;
          puVar6[6] = local_40;
        }
      }
      iVar5 = FUN_0800fcc4(puVar6);
      if (iVar5 == 1) {
        local_34 = local_34 + 1;
      }
    }
  }
  return local_34;
}



/* 0800bdb0  FUN_0800bdb0 */

void FUN_0800bdb0(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint in_fpscr;
  float fVar4;
  float local_10;
  
  for (iVar2 = 0; iVar2 < (int)(uint)*(ushort *)(param_1 + 1); iVar2 = iVar2 + 1) {
    local_10 = 0.0;
    iVar3 = *param_1 + iVar2 * (uint)*(ushort *)((int)param_1 + 6) * 4;
    for (iVar1 = 0; iVar1 < (int)(uint)*(ushort *)((int)param_1 + 6); iVar1 = iVar1 + 1) {
      local_10 = local_10 + *(float *)(iVar3 + iVar1 * 4);
    }
    fVar4 = (float)VectorUnsignedToFloat
                             ((uint)*(ushort *)((int)param_1 + 6),(byte)(in_fpscr >> 0x16) & 3);
    for (iVar1 = 0; iVar1 < (int)(uint)*(ushort *)((int)param_1 + 6); iVar1 = iVar1 + 1) {
      *(float *)(iVar3 + iVar1 * 4) = *(float *)(iVar3 + iVar1 * 4) - local_10 / fVar4;
    }
  }
  return;
}



/* 0800be2c  FUN_0800be2c */

void FUN_0800be2c(float param_1,short param_2)

{
  short *psVar1;
  
  psVar1 = (short *)FUN_0800d4d0();
  if ((*psVar1 == 0) &&
     ((uint)(*(int *)(psVar1 + 2) + *(int *)(psVar1 + 4)) < *(uint *)*DAT_0800bec8)) {
    psVar1[1] = param_2;
    if (psVar1[1] == 0) {
      *(int *)(psVar1 + 4) = *(int *)(psVar1 + 4) + 1;
    }
    else {
      *(undefined4 *)(psVar1 + *(int *)(psVar1 + 2) * 6 + 8) = *DAT_0800becc;
      *(undefined4 *)(psVar1 + *(int *)(psVar1 + 2) * 6 + 10) = DAT_0800becc[1];
      *(undefined4 *)(psVar1 + *(int *)(psVar1 + 2) * 6 + 0xc) = DAT_0800becc[2];
      *(int *)(psVar1 + 2) = *(int *)(psVar1 + 2) + 1;
    }
    *(float *)(psVar1 + 6) = *(float *)(psVar1 + 6) + param_1;
  }
  return;
}



/* 0800bed0  FUN_0800bed0 */

float FUN_0800bed0(int param_1,int param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  uint in_fpscr;
  float fVar5;
  float fVar6;
  
  fVar5 = -1.0;
  uVar4 = 0xffffffff;
  if (param_2 == 1) {
    *DAT_0800bfe0 = -1.0;
  }
  else {
    for (uVar2 = 0; puVar1 = DAT_0800bff0, uVar2 < 5; uVar2 = uVar2 + 1) {
      fVar5 = DAT_0800bfe4;
      for (iVar3 = 0; iVar3 < 0x40; iVar3 = iVar3 + 1) {
        fVar6 = ABS(*(float *)(param_1 + iVar3 * 4) - *(float *)(DAT_0800bfe8 + uVar2 * 4));
        in_fpscr = in_fpscr & 0xfffffff | (uint)(fVar5 <= fVar6) << 0x1d;
        if ((byte)(in_fpscr >> 0x1d) == 0) {
          DAT_0800bfec[uVar2] = iVar3;
          fVar5 = fVar6;
        }
      }
      if ((int)uVar2 < 1) {
        uVar4 = *DAT_0800bfec;
      }
      else if ((int)(DAT_0800bfec[uVar2] - DAT_0800bfec[uVar2 - 1]) < 4) {
        uVar4 = DAT_0800bfec[uVar2];
      }
    }
    fVar5 = (float)VectorSignedToFloat(*DAT_0800bfec,(byte)(in_fpscr >> 0x16) & 3);
    fVar6 = (float)VectorSignedToFloat(uVar4,(byte)(in_fpscr >> 0x16) & 3);
    fVar5 = fVar5 * fVar6;
    if (*DAT_0800bfe0 <= 0.0) {
      DAT_0800bff0[2] = DAT_0800bff4;
      *puVar1 = DAT_0800bff8;
      puVar1[1] = DAT_0800bffc;
    }
    else {
      fVar5 = (float)FUN_0800dbfc(fVar5,*DAT_0800bfe0,DAT_0800bff0);
    }
    *DAT_0800bfe0 = fVar5;
  }
  return fVar5;
}



/* 0800c000  FUN_0800c000 */

float FUN_0800c000(float param_1,int param_2,uint param_3)

{
  uint uVar1;
  bool bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint in_fpscr;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  bVar2 = false;
  uVar5 = 0;
  uVar4 = 0;
  fVar12 = DAT_0800c180;
  fVar6 = DAT_0800c180;
  fVar7 = DAT_0800c180;
  fVar8 = DAT_0800c180;
  fVar13 = DAT_0800c180;
  fVar10 = DAT_0800c180;
  do {
    if (param_3 <= uVar4) {
      fVar13 = (float)VectorUnsignedToFloat(*DAT_0800c18c,(byte)(in_fpscr >> 0x16) & 3);
      uVar4 = in_fpscr & 0xfffffff | (uint)(fVar6 < fVar13) << 0x1f |
              (uint)(fVar6 == fVar13) << 0x1e;
      bVar3 = (byte)(uVar4 >> 0x18);
      fVar12 = fVar7 - param_1;
      if ((bool)(bVar3 >> 6 & 1) || (bool)(bVar3 >> 7) != (NAN(fVar6) || NAN(fVar13))) {
        fVar13 = (float)VectorUnsignedToFloat(*DAT_0800c190,(byte)(uVar4 >> 0x16) & 3);
        uVar4 = in_fpscr & 0xfffffff | (uint)(fVar6 < fVar13) << 0x1f |
                (uint)(fVar6 == fVar13) << 0x1e;
        bVar3 = (byte)(uVar4 >> 0x18);
        fVar12 = fVar8 - param_1;
        if ((!(bool)(bVar3 >> 6 & 1) && (bool)(bVar3 >> 7) == (NAN(fVar6) || NAN(fVar13))) &&
           (fVar13 = (float)VectorUnsignedToFloat(*DAT_0800c194,(byte)(uVar4 >> 0x16) & 3),
           fVar12 = fVar7 - param_1, fVar13 < fVar10 - fVar6)) {
          fVar12 = fVar8 - param_1;
        }
      }
      return fVar12;
    }
    if (*(int *)(param_2 + uVar4 * 4) == 0) {
      fVar11 = fVar8;
      fVar9 = fVar10;
      if (bVar2) {
        if (uVar5 < *DAT_0800c184) {
          uVar5 = uVar5 + 1;
          fVar11 = (float)VectorUnsignedToFloat
                                    (uVar4 * *(int *)(param_2 + uVar4 * 4),
                                     (byte)(in_fpscr >> 0x16) & 3);
          fVar13 = fVar11 + fVar13;
          fVar11 = (float)VectorUnsignedToFloat
                                    (*(undefined4 *)(param_2 + uVar4 * 4),
                                     (byte)(in_fpscr >> 0x16) & 3);
          fVar12 = fVar11 + fVar12;
        }
        else {
          uVar5 = 0;
          bVar2 = false;
          fVar11 = fVar13 / fVar12;
          if (*DAT_0800c188 <= ABS(param_1 - fVar11)) {
            uVar1 = in_fpscr & 0xfffffff | (uint)(fVar12 < fVar6) << 0x1f |
                    (uint)(fVar12 == fVar6) << 0x1e;
            in_fpscr = uVar1 | (uint)(NAN(fVar12) || NAN(fVar6)) << 0x1c;
            bVar3 = (byte)(uVar1 >> 0x18);
            if (!(bool)(bVar3 >> 6 & 1) && bVar3 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
              fVar6 = fVar12;
              fVar7 = fVar11;
            }
          }
          else {
            uVar1 = in_fpscr & 0xfffffff | (uint)(fVar12 < fVar10) << 0x1f |
                    (uint)(fVar12 == fVar10) << 0x1e;
            in_fpscr = uVar1 | (uint)(NAN(fVar12) || NAN(fVar10)) << 0x1c;
            bVar3 = (byte)(uVar1 >> 0x18);
            fVar9 = fVar12;
            if (!(bool)(bVar3 >> 6 & 1) && bVar3 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1))
            goto LAB_0800c0fc;
          }
        }
      }
      else {
LAB_0800c0fc:
        fVar8 = fVar11;
        fVar10 = fVar9;
      }
    }
    else {
      if (!bVar2) {
        bVar2 = true;
        fVar12 = DAT_0800c180;
        fVar13 = DAT_0800c180;
      }
      fVar11 = (float)VectorUnsignedToFloat
                                (uVar4 * *(int *)(param_2 + uVar4 * 4),(byte)(in_fpscr >> 0x16) & 3)
      ;
      fVar13 = fVar11 + fVar13;
      fVar11 = (float)VectorUnsignedToFloat
                                (*(undefined4 *)(param_2 + uVar4 * 4),(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = fVar11 + fVar12;
    }
    uVar4 = uVar4 + 1;
  } while( true );
}



/* 0800c198  FUN_0800c198 */

float FUN_0800c198(float param_1,float param_2,float *param_3)

{
  float fVar1;
  
  fVar1 = param_3[2] / (param_3[2] + param_3[1]);
  param_3[2] = *param_3 + (1.0 - fVar1) * param_3[2];
  return param_2 + fVar1 * (param_1 - param_2);
}



/* 0800c1e0  FUN_0800c1e0 */

void FUN_0800c1e0(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  byte bVar2;
  char *pcVar3;
  float *pfVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint in_fpscr;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  undefined4 uVar18;
  float fVar19;
  float local_84;
  float local_80;
  float local_7c;
  int local_68;
  
  pcVar3 = DAT_0800c640;
  fVar8 = *(float *)(param_1 + 0x20);
  fVar9 = (float)FUN_0800cce4(*(undefined4 *)(param_1 + 0x24));
  fVar10 = *(float *)(param_1 + 0x38);
  fVar11 = *(float *)(param_1 + 0x38);
  fVar12 = *(float *)(param_1 + 0x3c);
  fVar13 = *(float *)(param_1 + 0x3c);
  fVar14 = *(float *)(param_1 + 0x40);
  fVar15 = *(float *)(param_1 + 0x40);
  local_68 = 0;
  fVar19 = fVar9;
  for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1) {
    iVar6 = *(int *)(param_2 + uVar5 * 4);
    fVar16 = (float)FUN_0800cce4(*(undefined4 *)(iVar6 + 8));
    fVar17 = (float)FUN_0800cce4(*(float *)(iVar6 + 8) - *(float *)(param_1 + 0x24));
    uVar7 = in_fpscr & 0xfffffff;
    in_fpscr = uVar7 | (uint)(*(float *)(param_1 + 0x20) - *(float *)(iVar6 + 4) <=
                             *(float *)(pcVar3 + 0x78)) << 0x1d;
    if ((byte)(in_fpscr >> 0x1d) == 0) {
      *(undefined4 *)(iVar6 + 0x10) = 0xbf800000;
    }
    else {
      uVar1 = uVar7 | (uint)(fVar17 < 1.5) << 0x1f | (uint)(fVar17 == 1.5) << 0x1e;
      in_fpscr = uVar1 | (uint)NAN(fVar17) << 0x1c;
      bVar2 = (byte)(uVar1 >> 0x18);
      if ((bool)(bVar2 >> 6 & 1) || bVar2 >> 7 != ((byte)(in_fpscr >> 0x1c) & 1)) {
        if (fVar9 < fVar16) {
          fVar9 = fVar16;
        }
        if (fVar16 < fVar19) {
          fVar19 = fVar16;
        }
        if (fVar8 < *(float *)(iVar6 + 4)) {
          fVar8 = *(float *)(iVar6 + 4);
        }
        local_68 = local_68 + 1;
        if (fVar10 < *(float *)(iVar6 + 0x1c)) {
          fVar10 = *(float *)(iVar6 + 0x1c);
        }
        if (*(float *)(iVar6 + 0x1c) < fVar11) {
          fVar11 = *(float *)(iVar6 + 0x1c);
        }
        if (fVar12 < *(float *)(iVar6 + 0x20)) {
          fVar12 = *(float *)(iVar6 + 0x20);
        }
        if (*(float *)(iVar6 + 0x20) < fVar13) {
          fVar13 = *(float *)(iVar6 + 0x20);
        }
        if (fVar14 < *(float *)(iVar6 + 0x24)) {
          fVar14 = *(float *)(iVar6 + 0x24);
        }
        in_fpscr = uVar7 | (uint)(fVar15 <= *(float *)(iVar6 + 0x24)) << 0x1d;
        if ((byte)(in_fpscr >> 0x1d) == 0) {
          fVar15 = *(float *)(iVar6 + 0x24);
        }
      }
      else {
        *(undefined4 *)(iVar6 + 0x10) = 0xbf800000;
      }
    }
  }
  if (local_68 == 0) {
    uVar18 = FUN_0800c198(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x20),
                          param_1 + 0x90);
    *(undefined4 *)(param_1 + 0x20) = uVar18;
    uVar18 = FUN_0800c198(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x24),
                          param_1 + 0x9c);
    *(undefined4 *)(param_1 + 0x24) = uVar18;
  }
  else {
    local_84 = DAT_0800c644;
    local_80 = DAT_0800c644;
    local_7c = DAT_0800c644;
    uVar7 = 0;
    fVar10 = DAT_0800c644;
    fVar9 = DAT_0800c644;
    fVar19 = DAT_0800c644;
    for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1) {
      iVar6 = *(int *)(param_2 + uVar5 * 4);
      in_fpscr = in_fpscr & 0xfffffff | (uint)(0.0 <= *(float *)(iVar6 + 0x10)) << 0x1d;
      if (((byte)(in_fpscr >> 0x1d) != 0) &&
         ((FUN_0800cce4(*(undefined4 *)(iVar6 + 8)), *pcVar3 != '\0' ||
          ((*(byte *)(*(int *)(param_2 + uVar5 * 4) + 0x2f) & 4) == 0)))) {
        fVar11 = (float)VectorUnsignedToFloat
                                  ((uint)*(ushort *)(*(int *)(param_2 + uVar5 * 4) + 0x2c),
                                   (byte)(in_fpscr >> 0x16) & 3);
        fVar11 = *(float *)(iVar6 + 4) * fVar11;
        if (uVar7 < *(ushort *)(*(int *)(param_2 + uVar5 * 4) + 0x2c)) {
          uVar7 = (uint)*(ushort *)(*(int *)(param_2 + uVar5 * 4) + 0x2c);
        }
        local_84 = local_84 + fVar11 * *(float *)(iVar6 + 0x1c);
        local_80 = local_80 + fVar11 * *(float *)(iVar6 + 0x20);
        if (-1 < (int)((uint)(byte)pcVar3[2] << 0x1f)) {
          local_7c = local_7c + fVar11 * *(float *)(iVar6 + 0x24);
        }
        fVar19 = fVar19 + fVar11 * *(float *)(iVar6 + 8);
        fVar10 = fVar10 + fVar11;
        fVar11 = (float)VectorUnsignedToFloat
                                  ((uint)*(ushort *)(*(int *)(param_2 + uVar5 * 4) + 0x2c),
                                   (byte)(in_fpscr >> 0x16) & 3);
        fVar9 = fVar11 + fVar9;
      }
    }
    if (0.0 <= *(float *)(pcVar3 + 0x74)) {
      *DAT_0800c64c = *(float *)(pcVar3 + 0x74);
    }
    else {
      fVar11 = (float)VectorUnsignedToFloat(uVar7,(byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
      *DAT_0800c64c = (fVar11 - DAT_0800c648) / DAT_0800c648;
    }
    pfVar4 = DAT_0800c64c;
    if (*(char *)(param_1 + 0x11) != '\0') {
      fVar11 = (float)VectorUnsignedToFloat
                                ((uint)*(byte *)(param_1 + 0x11),
                                 (byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
      *DAT_0800c64c = (1.0 - *DAT_0800c64c) + fVar11 * DAT_0800c650;
      if (1.0 < *pfVar4) {
        *pfVar4 = 1.0;
      }
    }
    *(float *)(param_1 + 0x20) = (1.0 - *DAT_0800c64c) * fVar8 + *DAT_0800c64c * (fVar10 / fVar9);
    uVar18 = FUN_0800c198(local_84 / fVar10,*(undefined4 *)(param_1 + 0x38),param_1 + 0x6c);
    *(undefined4 *)(param_1 + 0x38) = uVar18;
    uVar18 = FUN_0800c198(local_80 / fVar10,*(undefined4 *)(param_1 + 0x3c),param_1 + 0x78);
    *(undefined4 *)(param_1 + 0x3c) = uVar18;
    if (-1 < (int)((uint)(byte)pcVar3[2] << 0x1f)) {
      uVar18 = FUN_0800c198(local_7c / fVar10,*(undefined4 *)(param_1 + 0x40),param_1 + 0x84);
      *(undefined4 *)(param_1 + 0x40) = uVar18;
    }
    uVar18 = FUN_0800c198(fVar10 / fVar9,*(undefined4 *)(param_1 + 0x20),param_1 + 0x90);
    *(undefined4 *)(param_1 + 0x20) = uVar18;
    uVar18 = FUN_0800c198(fVar19 / fVar10,*(undefined4 *)(param_1 + 0x24),param_1 + 0x9c);
    *(undefined4 *)(param_1 + 0x24) = uVar18;
    uVar18 = FUN_0800a208(*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x3c));
    *(undefined4 *)(param_1 + 0x30) = uVar18;
    if (-1 < (int)((uint)(byte)pcVar3[2] << 0x1f)) {
      uVar18 = FUN_0800a208(*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x3c));
      *(undefined4 *)(param_1 + 0x34) = uVar18;
    }
    uVar18 = FUN_0800f78c(param_1 + 0x38);
    *(undefined4 *)(param_1 + 0x1c) = uVar18;
  }
  *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x38) - *(float *)(param_1 + 0x60);
  *(float *)(param_1 + 100) = *(float *)(param_1 + 0x3c) - *(float *)(param_1 + 100);
  *(float *)(param_1 + 0x68) = *(float *)(param_1 + 0x40) - *(float *)(param_1 + 0x68);
  return;
}



/* 0800c6f6  FUN_0800c6f6 */

void FUN_0800c6f6(float param_1,float param_2,int param_3)

{
  float fVar1;
  float fVar2;
  
  fVar1 = (float)FUN_0800cce4(*(undefined4 *)(param_3 + 0x24));
  fVar2 = (1.0 - param_2) * param_1;
  if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1f) < 0) {
    if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1e) < 0) {
      *(char *)(param_3 + 0xe) = *(char *)(param_3 + 0xe) + '\x01';
      *(undefined1 *)(param_3 + 0xf) = 0;
    }
    else if (fVar1 <= fVar2) {
      *(char *)(param_3 + 0xf) = *(char *)(param_3 + 0xf) + -1;
      *(char *)(param_3 + 0xe) = *(char *)(param_3 + 0xe) + '\x01';
    }
    else {
      *(char *)(param_3 + 0xf) = *(char *)(param_3 + 0xf) + '\x01';
      *(undefined1 *)(param_3 + 0xe) = 0;
    }
  }
  else if (*(char *)(param_3 + 0xe) == '\0') {
    if (*(char *)(param_3 + 0xf) == '\0') {
      if (param_1 <= fVar1) {
        *(undefined1 *)(param_3 + 0xe) = 0;
        *(undefined1 *)(param_3 + 0xf) = 1;
      }
      else {
        *(undefined1 *)(param_3 + 0xe) = 1;
        *(undefined1 *)(param_3 + 0xf) = 0;
      }
    }
    else if (fVar1 <= fVar2) {
      *(undefined1 *)(param_3 + 0xf) = 0;
      *(undefined1 *)(param_3 + 0xe) = 1;
    }
    else {
      *(char *)(param_3 + 0xf) = *(char *)(param_3 + 0xf) + '\x01';
      *(undefined1 *)(param_3 + 0xe) = 0;
    }
  }
  else if ((param_2 + 1.0) * param_1 <= fVar1) {
    *(undefined1 *)(param_3 + 0xe) = 0;
    *(undefined1 *)(param_3 + 0xf) = 1;
  }
  else {
    *(char *)(param_3 + 0xe) = *(char *)(param_3 + 0xe) + '\x01';
    *(undefined1 *)(param_3 + 0xf) = 0;
  }
  return;
}



/* 0800c7f0  FUN_0800c7f0 */

void FUN_0800c7f0(undefined4 param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = param_3 + (uint)*(ushort *)(param_2 + 1) * 4;
  uVar3 = 2;
  for (iVar1 = 0; iVar1 < (int)(uint)*(ushort *)(param_2 + 1); iVar1 = iVar1 + 1) {
    FUN_08006be8(*param_2 + iVar1 * (uint)*(ushort *)((int)param_2 + 6) * 4,
                 *(undefined2 *)((int)param_2 + 6),iVar2 + iVar1 * 4);
  }
  FUN_080056b0(iVar2,(short)param_2[1],DAT_0800c850,5,param_3,uVar3);
  FUN_08010388(DAT_0800c854,param_1,param_3 + 8,(short)param_2[1]);
  return;
}



/* 0800c858  FUN_0800c858 */

undefined4 FUN_0800c858(undefined4 param_1,undefined4 param_2,int param_3)

{
  byte bVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  uint in_fpscr;
  float fVar5;
  
  pcVar2 = DAT_0800ca00;
  uVar4 = 0;
  FUN_0800c6f6(param_1,param_2,param_3);
  if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1f) < 0) {
    uVar3 = in_fpscr & 0xfffffff |
            (uint)(*(float *)(param_3 + 0x1c) == *(float *)(pcVar2 + 0x24)) << 0x1e |
            (uint)(*(float *)(pcVar2 + 0x24) <= *(float *)(param_3 + 0x1c)) << 0x1d;
    bVar1 = (byte)(uVar3 >> 0x18);
    if ((bool)(bVar1 >> 5 & 1) && !(bool)(bVar1 >> 6)) {
      fVar5 = (float)VectorUnsignedToFloat
                               ((uint)*(byte *)(param_3 + 0x11),(byte)(uVar3 >> 0x16) & 3);
      if (*(float *)(pcVar2 + 0x28) <= fVar5) {
        uVar4 = 1;
      }
      else if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1e) < 0) {
        if ((*pcVar2 != '\x01') && ((byte)pcVar2[1] < *(byte *)(param_3 + 0xe))) {
          uVar4 = 1;
        }
      }
      else if ((*(byte *)(param_3 + 0xe) < 5) || (9 < *(byte *)(param_3 + 0xf))) {
        if ((*(byte *)(param_3 + 0xe) < 9) || (0x13 < *(byte *)(param_3 + 0xf))) {
          if (10 < *(byte *)(param_3 + 0xe)) {
            *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfd) + 2;
          }
        }
        else {
          *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfd) + 2;
        }
      }
      else {
        *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfd) + 2;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  else {
    uVar3 = (uint)*(byte *)(param_3 + 0xd) + (uint)*(byte *)(param_3 + 0xc);
    if (*(char *)(param_3 + 0x11) == '\0') {
      if ((*(byte *)(param_3 + 0xd) < 3) && (4 < *(byte *)(param_3 + 0xc))) {
        *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfe) + 1;
      }
      else if ((*(byte *)(param_3 + 0xd) < 4) &&
              ((5 < *(byte *)(param_3 + 0xc) && (2 < *(byte *)(param_3 + 0x12))))) {
        *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfe) + 1;
      }
      else if ((3 < *(byte *)(param_3 + 0x12)) &&
              ((int)((uint)*(byte *)(param_3 + 0x18) << 0x19) < 0)) {
        *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfe) + 1;
      }
      if ((-1 < (int)((uint)*(byte *)(param_3 + 0x18) << 0x1f)) && (8 < uVar3)) {
        *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xbf) + 0x40;
      }
      if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1f) < 0) {
        if (*(byte *)(param_3 + 0xe) < 2) {
          *(byte *)(param_3 + 0x18) = *(byte *)(param_3 + 0x18) & 0xfd;
        }
        else {
          *(byte *)(param_3 + 0x18) = (*(byte *)(param_3 + 0x18) & 0xfd) + 2;
        }
      }
      if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x1f) < 0) {
        uVar4 = 2;
      }
    }
    else if (*(byte *)(param_3 + 0x13) < 4) {
      if (*(byte *)(param_3 + 0xc) < *(byte *)(param_3 + 0xd)) {
        uVar4 = 1;
      }
      else if ((*(char *)(param_3 + 0xd) == *(char *)(param_3 + 0xc)) && (7 < uVar3)) {
        uVar4 = 1;
      }
      else if ((int)((uint)*(byte *)(param_3 + 0x18) << 0x19) < 0) {
        uVar4 = 1;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  return uVar4;
}



/* 0800ca04  FUN_0800ca04 */

float FUN_0800ca04(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint in_fpscr;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float local_3c;
  
  fVar9 = *DAT_0800ccb8 * 2.0;
  local_3c = (float)FUN_0800c000(param_1,param_2);
  if (*DAT_0800ccbc == 0) {
    FUN_0800cd58(DAT_0800ccc0,4,0x20,0);
  }
  if (*DAT_0800ccc4 < (uint)*(ushort *)(DAT_0800ccc0 + 6)) {
    uVar3 = ((uint)*(ushort *)(DAT_0800ccc0 + 4) + (uint)*(ushort *)(DAT_0800ccc0 + 6)) -
            *DAT_0800ccc4;
    iVar8 = uVar3 - (uint)*(ushort *)(DAT_0800ccc0 + 8) * (uVar3 / *(ushort *)(DAT_0800ccc0 + 8));
    fVar11 = DAT_0800ccc8;
    fVar10 = DAT_0800cccc;
    for (uVar3 = 0; uVar3 < *DAT_0800ccc4; uVar3 = uVar3 + 1) {
      iVar4 = (iVar8 + uVar3) -
              (uint)*(ushort *)(DAT_0800ccc0 + 8) *
              ((iVar8 + uVar3) / (uint)*(ushort *)(DAT_0800ccc0 + 8));
      if (!NAN(*(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4)) && !NAN(fVar11)) {
        fVar11 = *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4);
      }
      fVar9 = *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4);
      in_fpscr = in_fpscr & 0xfffffff | (uint)(fVar9 == fVar10) << 0x1e |
                 (uint)(fVar10 <= fVar9) << 0x1d;
      bVar1 = (byte)(in_fpscr >> 0x18);
      if (!(bool)(bVar1 >> 5 & 1) || (bool)(bVar1 >> 6)) {
        fVar10 = *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4);
      }
    }
    uVar6 = 0;
    uVar7 = 0;
    fVar9 = fVar11 - fVar10;
    fVar12 = *DAT_0800ccd0;
    uVar3 = in_fpscr & 0xfffffff | (uint)(fVar9 < fVar12) << 0x1f | (uint)(fVar9 == fVar12) << 0x1e;
    bVar1 = (byte)(uVar3 >> 0x18);
    if ((bool)(bVar1 >> 6 & 1) || (bool)(bVar1 >> 7) != (NAN(fVar9) || NAN(fVar12))) {
      fVar9 = DAT_0800ccc8;
      for (uVar6 = 0; uVar6 < *DAT_0800ccc4; uVar6 = uVar6 + 1) {
        fVar9 = *(float *)(DAT_0800ccc0 + 0x10 +
                          ((iVar8 + uVar6) -
                          (uint)*(ushort *)(DAT_0800ccc0 + 8) *
                          ((iVar8 + uVar6) / (uint)*(ushort *)(DAT_0800ccc0 + 8))) * 4) + fVar9;
      }
      fVar11 = (float)VectorUnsignedToFloat(*DAT_0800ccc4,(byte)(uVar3 >> 0x16) & 3);
      fVar9 = fVar9 / fVar11;
    }
    else {
      fVar9 = DAT_0800ccc8;
      fVar12 = DAT_0800ccc8;
      for (uVar5 = 0; uVar5 < *DAT_0800ccc4; uVar5 = uVar5 + 1) {
        iVar4 = (iVar8 + uVar5) -
                (uint)*(ushort *)(DAT_0800ccc0 + 8) *
                ((iVar8 + uVar5) / (uint)*(ushort *)(DAT_0800ccc0 + 8));
        uVar3 = uVar3 & 0xfffffff;
        if (*(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4) - fVar10 <=
            fVar11 - *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4)) {
          uVar7 = uVar7 + 1;
          fVar12 = *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4) + fVar12;
        }
        else {
          uVar6 = uVar6 + 1;
          fVar9 = *(float *)(DAT_0800ccc0 + 0x10 + iVar4 * 4) + fVar9;
        }
      }
      if (uVar7 < uVar6) {
        fVar11 = (float)VectorUnsignedToFloat(uVar6,(byte)(uVar3 >> 0x16) & 3);
        fVar9 = fVar9 / fVar11;
      }
      else {
        fVar9 = (float)VectorUnsignedToFloat(uVar7,(byte)(uVar3 >> 0x16) & 3);
        fVar9 = fVar12 / fVar9;
      }
    }
    if (*DAT_0800ccd0 <= ABS(fVar9 - local_3c)) {
      *DAT_0800ccbc = *DAT_0800ccbc - 1;
    }
    else {
      FUN_0800cd80(DAT_0800ccc0,&local_3c,1);
      if (*DAT_0800ccbc < *DAT_0800ccc4) {
        *DAT_0800ccbc = *DAT_0800ccbc + 1;
      }
    }
  }
  else {
    FUN_0800cd80(DAT_0800ccc0,&local_3c,1);
    *DAT_0800ccbc = (uint)*(ushort *)(DAT_0800ccc0 + 6);
  }
  puVar2 = DAT_0800ccd8;
  if (0.0 < fVar9) {
    if (0.0 < *DAT_0800ccd4) {
      fVar11 = (float)FUN_0800dbfc(fVar9,*DAT_0800ccd4,DAT_0800ccd8);
      goto LAB_0800cca4;
    }
  }
  DAT_0800ccd8[2] = DAT_0800ccdc;
  *puVar2 = DAT_0800cce0;
  puVar2[1] = DAT_0800ccdc;
  fVar11 = fVar9;
LAB_0800cca4:
  *DAT_0800ccd4 = fVar9;
  return fVar11;
}



/* 0800cce4  FUN_0800cce4 */

float FUN_0800cce4(float param_1)

{
  return ABS(param_1);
}



/* 0800ccee  FUN_0800ccee */

void FUN_0800ccee(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_08005468(param_2,param_1,param_3);
  return;
}



/* 0800cd04  FUN_0800cd04 */

void FUN_0800cd04(int param_1,int param_2,int param_3)

{
  if (param_2 != param_1) {
    FUN_08007680(param_1,param_2,param_3 << 3);
  }
  FUN_08006754(*DAT_0800cd2c,param_1,0,1);
  return;
}



/* 0800cd30  FUN_0800cd30 */

void FUN_0800cd30(int param_1,undefined4 param_2)

{
  FUN_08006a7e(DAT_0800cd50,param_2,param_1,0);
  *(undefined4 *)(param_1 + 4) = DAT_0800cd54;
  return;
}



/* 0800cd58  FUN_0800cd58 */

int FUN_0800cd58(undefined2 *param_1,int param_2,int param_3,undefined2 param_4)

{
  *param_1 = param_4;
  param_1[4] = (short)param_3;
  param_1[5] = (short)param_2;
  param_1[3] = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  *(undefined2 **)(param_1 + 6) = param_1 + 8;
  return param_3 * param_2 + 0x10;
}



/* 0800cd80  FUN_0800cd80 */

void FUN_0800cd80(short *param_1,int param_2,uint param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  do {
    (*(code *)*DAT_0800ce18)();
    if (param_1[1] != 1) break;
  } while (*param_1 == 1);
  param_1[1] = 1;
  uVar1 = param_1[2];
  uVar2 = param_1[3];
  uVar3 = param_1[4];
  iVar6 = *(int *)(param_1 + 6);
  for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1) {
    uVar4 = (((uint)uVar1 + (uint)uVar2) - (uint)uVar3 * (((uint)uVar1 + (uint)uVar2) / (uint)uVar3)
            & 0xffff) + uVar5;
    FUN_080075f6((uint)(ushort)param_1[5] *
                 (uVar4 - (uint)(ushort)param_1[4] * (uVar4 / (ushort)param_1[4])) + iVar6,
                 (ushort)param_1[5] * uVar5 + param_2,param_1[5]);
    if (param_1[3] == param_1[4]) {
      param_1[2] = param_1[2] + 1;
      param_1[2] = param_1[2] - param_1[4] * ((ushort)param_1[2] / (ushort)param_1[4]);
    }
    else {
      param_1[3] = param_1[3] + 1;
    }
  }
  param_1[1] = 0;
  return;
}



/* 0800ce20  FUN_0800ce20 */

int FUN_0800ce20(int *param_1,int param_2,int param_3,int param_4,int param_5)

{
  ushort uVar1;
  ushort uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  uint local_44;
  int local_38;
  
  FUN_08007728(param_4,(uint)*(ushort *)((int)param_1 + 6) << 2);
  FUN_08007728(param_5,(uint)*(ushort *)(param_1 + 1) << 2);
  iVar8 = 0;
  uVar2 = *(ushort *)(param_1 + 1);
  if (*DAT_0800d054 == 0) {
    *DAT_0800d054 = 1;
  }
  if (*DAT_0800d058 == 0) {
    *DAT_0800d058 = (uVar2 - 1) - *DAT_0800d054;
  }
  else {
    uVar6 = uVar2 - 1;
    if (uVar6 < *DAT_0800d058 + *DAT_0800d054) {
      *DAT_0800d058 = uVar6 - *DAT_0800d054;
    }
  }
  if (*(ushort *)((int)param_1 + 6) < 0x20) {
    local_38 = *DAT_0800d058;
  }
  else {
    local_38 = *DAT_0800d058 * ((int)(uint)*(ushort *)((int)param_1 + 6) >> 5);
  }
  FUN_08007728(param_2,local_38 << 2);
  for (uVar6 = *DAT_0800d054; uVar6 < *DAT_0800d054 + *DAT_0800d058; uVar6 = uVar6 + 1) {
    fVar11 = *(float *)(param_3 + uVar6 * 4);
    fVar12 = *DAT_0800d05c;
    uVar2 = *(ushort *)((int)param_1 + 6);
    iVar7 = *param_1;
    puVar4 = (undefined4 *)(*param_1 + uVar6 * *(ushort *)((int)param_1 + 6) * 4);
    puVar3 = puVar4 + -1;
    uVar1 = *(ushort *)((int)param_1 + 6);
    iVar9 = *param_1;
    *DAT_0800d060 = *puVar3;
    DAT_0800d060[1] = puVar3[*(ushort *)((int)param_1 + 6) + 1];
    *puVar3 = puVar3[*(ushort *)((int)param_1 + 6)];
    puVar3[*(ushort *)((int)param_1 + 6) + 1] = *puVar4;
    for (uVar5 = 0; puVar4 = DAT_0800d060, (int)uVar5 < (int)(uint)*(ushort *)((int)param_1 + 6);
        uVar5 = uVar5 + 1) {
      fVar13 = (float)puVar3[uVar5 + 1];
      if ((((fVar11 * fVar12 < fVar13) &&
           (*(float *)(iVar7 + (uVar6 - 1) * (uint)uVar2 * 4 + uVar5 * 4) <= fVar13)) &&
          (*(float *)(iVar9 + (uVar6 + 1) * (uint)uVar1 * 4 + uVar5 * 4) < fVar13)) &&
         (((float)puVar3[uVar5] <= fVar13 && ((float)puVar3[uVar5 + 2] < fVar13)))) {
        local_44 = (uint)*(ushort *)((int)param_1 + 6) * (uVar6 - *DAT_0800d054) + uVar5;
        if (*(ushort *)((int)param_1 + 6) < 0x20) {
          uVar10 = uVar6 - *DAT_0800d054;
          local_44 = uVar5;
        }
        else {
          uVar10 = local_44 >> 5;
          local_44 = local_44 & 0x1f;
        }
        *(int *)(param_4 + uVar5 * 4) = *(int *)(param_4 + uVar5 * 4) + 1;
        *(int *)(param_5 + uVar6 * 4) = *(int *)(param_5 + uVar6 * 4) + 1;
        *(uint *)(param_2 + uVar10 * 4) = *(uint *)(param_2 + uVar10 * 4) | 1 << (local_44 & 0xff);
        iVar8 = iVar8 + 1;
      }
    }
    *puVar3 = *DAT_0800d060;
    puVar3[*(ushort *)((int)param_1 + 6) + 1] = puVar4[1];
  }
  return iVar8;
}



/* 0800d064  FUN_0800d064 */

void FUN_0800d064(int param_1,int param_2,undefined4 param_3,code *param_4)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 local_58;
  undefined4 local_3c;
  undefined4 local_38;
  
  if (param_4 != (code *)0x0) {
    local_38 = 0;
    iVar3 = (int)(uint)*(ushort *)(param_1 + 6) >> 5;
    local_3c = 0xffffffff;
    if (iVar3 == 0) {
      iVar3 = 1;
      sVar1 = *(short *)(param_1 + 6);
      if (sVar1 == 2) {
        local_3c = 3;
      }
      else if (sVar1 == 4) {
        local_3c = 0xf;
      }
      else if (sVar1 == 8) {
        local_3c = 0xff;
      }
      else if (sVar1 == 0x10) {
        local_3c = 0xffff;
      }
    }
    for (uVar2 = *DAT_0800d164; uVar2 < *DAT_0800d164 + *DAT_0800d168; uVar2 = uVar2 + 1) {
      for (iVar4 = 0; iVar4 < iVar3; iVar4 = iVar4 + 1) {
        local_58 = *(uint *)(param_2 + local_38 * 4) & local_3c;
        if (local_58 != 0) {
          for (uVar5 = 0; uVar5 < 4; uVar5 = uVar5 + 1) {
            uVar6 = local_58 & 0xff;
            if (uVar6 != 0) {
              for (uVar7 = 0; uVar7 < 8; uVar7 = uVar7 + 1) {
                if ((uVar6 & 1) != 0) {
                  (*param_4)(param_1,uVar2,iVar4 * 0x20 + uVar5 * 8 + uVar7);
                }
                uVar6 = uVar6 >> 1;
              }
            }
            local_58 = local_58 >> 8;
          }
        }
        local_38 = local_38 + 1;
      }
    }
  }
  return;
}



/* 0800d16c  FUN_0800d16c */

undefined4 FUN_0800d16c(int param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint in_fpscr;
  uint uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  uVar3 = 0;
  *(int *)(param_1 + 8) = *(int *)(param_2 + 4) + *(int *)(param_2 + 8);
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_2 + 4);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_2 + 8);
  fVar5 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_1 + 0xc),(byte)(in_fpscr >> 0x16) & 3);
  fVar6 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_1 + 8),(byte)(in_fpscr >> 0x16) & 3);
  *(float *)(param_1 + 0x14) = (fVar5 / fVar6) * DAT_0800d360;
  fVar5 = *(float *)(param_1 + 0x14);
  uVar4 = in_fpscr & 0xfffffff | (uint)(fVar5 < DAT_0800d364) << 0x1f |
          (uint)(fVar5 == DAT_0800d364) << 0x1e;
  bVar1 = (byte)(uVar4 >> 0x18);
  if ((bool)(bVar1 >> 6 & 1) || (bool)(bVar1 >> 7) != (NAN(fVar5) || NAN(DAT_0800d364))) {
    uVar3 = 0x800;
  }
  else {
    fVar5 = DAT_0800d368;
    fVar6 = DAT_0800d36c;
    fVar7 = DAT_0800d370;
    for (uVar2 = 0; uVar2 < *(uint *)(param_2 + 4); uVar2 = uVar2 + 1) {
      fVar8 = *(float *)(param_2 + 0x10 + uVar2 * 0xc);
      fVar5 = fVar5 + fVar8;
      uVar4 = uVar4 & 0xfffffff;
      if (fVar8 < fVar6) {
        fVar6 = fVar8;
      }
      if (fVar7 < fVar8) {
        fVar7 = fVar8;
      }
    }
    fVar8 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_2 + 4),(byte)(uVar4 >> 0x16) & 3);
    *(float *)(param_1 + 0x18) = fVar5 / fVar8;
    *(float *)(param_1 + 0x1c) = fVar6;
    *(float *)(param_1 + 0x20) = fVar7;
    *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(DAT_0800d374 + 8);
    fVar5 = DAT_0800d368;
    fVar6 = DAT_0800d36c;
    fVar7 = DAT_0800d370;
    for (uVar2 = 0; uVar2 < *(uint *)(param_2 + 4); uVar2 = uVar2 + 1) {
      fVar8 = *(float *)(param_2 + uVar2 * 0xc + 0x14);
      fVar5 = fVar5 + fVar8;
      uVar4 = uVar4 & 0xfffffff;
      if (fVar8 < fVar6) {
        fVar6 = fVar8;
      }
      if (fVar7 < fVar8) {
        fVar7 = fVar8;
      }
    }
    fVar8 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_2 + 4),(byte)(uVar4 >> 0x16) & 3);
    *(float *)(param_1 + 0x28) = fVar5 / fVar8;
    *(float *)(param_1 + 0x2c) = fVar6;
    *(float *)(param_1 + 0x30) = fVar7;
    *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(DAT_0800d374 + 0x10);
    fVar5 = DAT_0800d368;
    fVar6 = DAT_0800d36c;
    fVar7 = DAT_0800d370;
    for (uVar2 = 0; uVar2 < *(uint *)(param_2 + 4); uVar2 = uVar2 + 1) {
      fVar8 = *(float *)(param_2 + uVar2 * 0xc + 0x18);
      fVar5 = fVar5 + fVar8;
      uVar4 = uVar4 & 0xfffffff;
      if (fVar8 < fVar6) {
        fVar6 = fVar8;
      }
      if (fVar7 < fVar8) {
        fVar7 = fVar8;
      }
    }
    fVar8 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_2 + 4),(byte)(uVar4 >> 0x16) & 3);
    *(float *)(param_1 + 0x38) = fVar5 / fVar8;
    *(float *)(param_1 + 0x3c) = fVar6;
    *(float *)(param_1 + 0x40) = fVar7;
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(DAT_0800d374 + 0x18);
  }
  return uVar3;
}



/* 0800d378  FUN_0800d378 */

undefined4 FUN_0800d378(void)

{
  return *DAT_0800d380;
}



/* 0800d384  FUN_0800d384 */

undefined4 FUN_0800d384(void)

{
  return DAT_0800d410;
}



/* 0800d414  FUN_0800d414 */

undefined4 FUN_0800d414(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (*DAT_0800d4c4 == '\x01') {
    uVar2 = 1;
    *param_1 = *DAT_0800d4c8;
    puVar1 = DAT_0800d4c8;
    param_1[1] = DAT_0800d4c8[1];
    param_1[2] = puVar1[2];
    param_1[3] = puVar1[3];
    param_1[4] = puVar1[4];
    param_1[5] = puVar1[5];
    param_1[6] = puVar1[6];
    param_1[7] = puVar1[7];
    param_1[8] = DAT_0800d4cc;
    param_1[9] = 0xbf800000;
    param_1[10] = DAT_0800d4cc;
    param_1[0xb] = 0xbf800000;
    param_1[0xc] = 0xbf800000;
    if ((float)puVar1[7] < 0.0) {
      if ((0.0 < (float)puVar1[6]) && ((float)puVar1[6] < 20.0)) {
        param_1[0xc] = puVar1[6];
      }
    }
  }
  return uVar2;
}



/* 0800d4d0  FUN_0800d4d0 */

undefined4 FUN_0800d4d0(void)

{
  return DAT_0800d4d4;
}



/* 0800d4d8  FUN_0800d4d8 */

undefined4 FUN_0800d4d8(void)

{
  return *DAT_0800d4e0;
}



/* 0800d4e4  FUN_0800d4e4 */

undefined4 FUN_0800d4e4(float *param_1,float *param_2)

{
  undefined4 uVar1;
  float fVar2;
  
  uVar1 = FUN_0800cce4(*param_1 - *param_2);
  FUN_0800cce4(param_1[5] - param_2[5]);
  fVar2 = (float)FUN_0800cce4(param_1[6] - param_2[6]);
  if ((fVar2 <= DAT_0800d5bc) && (fVar2 <= DAT_0800d5bc)) {
    return uVar1;
  }
  uVar1 = FUN_0800af1c((param_1[7] - param_2[7]) * (param_1[7] - param_2[7]) +
                       (param_1[8] - param_2[8]) * (param_1[8] - param_2[8]) +
                       (param_1[9] - param_2[9]) * (param_1[9] - param_2[9]));
  return uVar1;
}



/* 0800d5c0  FUN_0800d5c0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d5c0(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined2 local_60;
  undefined1 local_5e;
  undefined1 local_5d;
  uint local_5c [5];
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_38;
  undefined4 local_34;
  undefined1 local_30;
  undefined1 local_2f;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined1 local_24;
  
  FUN_080096d0(local_5c);
  uVar3 = local_5c[0] / 1000 - 1;
  if (uVar3 < 0x1000000) {
    _DAT_e000e014 = uVar3;
    *(undefined1 *)(DAT_0800d89c + 0xd14) = 0xf0;
    _DAT_e000e018 = 0;
    _DAT_e000e010 = 7;
  }
  FUN_08009690(0x4000000,0xa0000000);
  FUN_08009678(0x2000);
  FUN_08009678(0x55,1);
  FUN_08009678(8,1);
  FUN_08009660(0x80000);
  FUN_08009660(0x20000000);
  FUN_08009630(0x4000);
  FUN_08009648(3,1);
  FUN_08009678(0x600,1);
  FUN_0800930c(&local_60);
  uVar1 = DAT_0800d8a0;
  local_60 = 0x10;
  local_5d = 0x10;
  local_5e = 2;
  FUN_08008dcc(DAT_0800d8a0,&local_60);
  FUN_08008e7c(0x1000000);
  FUN_0800930c(&local_60);
  local_60 = 0xc00;
  local_5d = 0x18;
  local_5e = 2;
  FUN_08008dcc(DAT_0800d8a4,&local_60);
  FUN_0800930c(&local_60);
  local_60 = 4;
  local_5d = 0x10;
  local_5e = 2;
  FUN_08008dcc(DAT_0800d8a8,&local_60);
  FUN_0800930c(&local_60);
  local_60 = 6;
  local_5d = 0;
  FUN_08008dcc(DAT_0800d8ac,&local_60);
  FUN_0800930c(&local_60);
  local_60 = 0x20;
  local_5e = 1;
  local_5d = 0x10;
  FUN_08008dcc(uVar1,&local_60);
  FUN_0800931c(uVar1,0x20,0);
  FUN_0800931c(uVar1,0x10,0);
  local_60 = 0xb;
  local_5e = 0;
  local_5d = 1;
  FUN_08009598(&local_60);
  local_60 = 0x3a;
  local_5e = 0;
  local_5d = 1;
  FUN_08009598(&local_60);
  local_60 = 0x34;
  local_5e = 0;
  local_5d = 1;
  FUN_08009598(&local_60);
  FUN_08009f8c(&local_48);
  uVar2 = DAT_0800d8b0;
  local_48 = 0x2580;
  local_44 = 0;
  local_3c = (uint)local_3c._2_2_ << 0x10;
  local_40 = 0xc0000;
  FUN_08009ec6(DAT_0800d8b0,&local_48);
  FUN_08009e96(uVar2,0x525,1);
  FUN_08009e2a(uVar2,1);
  FUN_0800862c(&local_48);
  local_48 = 0xc;
  FUN_080085c0(0,&local_48);
  FUN_080085a4(0,1);
  FUN_08008588(0,1);
  FUN_0800862c(&local_48);
  local_48 = 0x3c;
  FUN_080085c0(0x10,&local_48);
  FUN_08008588(0x10,1);
  FUN_08007950(&local_48);
  uVar2 = DAT_0800d8b4;
  local_40 = 0xc0000;
  local_3c = 0;
  local_48 = 0;
  local_44 = CONCAT22(local_44._2_2_,1);
  local_38 = 1;
  FUN_08007860(DAT_0800d8b4,&local_48);
  FUN_080078ac(uVar2,1,1,0);
  FUN_08007838(uVar2,1);
  FUN_08008e7c(DAT_0800d8b8,1);
  FUN_08007826(uVar2,1);
  FUN_08007814(uVar2,1);
  FUN_0800930c(&local_60);
  local_60 = 2;
  local_5d = 0;
  FUN_08008dcc(uVar1,&local_60);
  FUN_08007950(&local_34);
  uVar1 = DAT_0800d8bc;
  local_30 = 0;
  local_34 = 0;
  local_2f = 0;
  local_2c = 0xe0000;
  uStack_28 = 0;
  local_24 = 1;
  FUN_08007860(DAT_0800d8bc,&local_34);
  FUN_080078ac(uVar1,9,1);
  FUN_08007838(uVar1,1);
  FUN_08007814(uVar1,1);
  FUN_08009cd0(&local_48);
  uVar1 = DAT_0800d8c0;
  local_44 = 0;
  local_3c = local_3c & 0xff000000;
  local_40 = 0xe;
  local_48 = CONCAT22(local_48._2_2_,7);
  FUN_08009c70(DAT_0800d8c0,&local_48);
  FUN_08009c3c(uVar1,1);
  FUN_08009c60(uVar1,0x20);
  return;
}



/* 0800d8c4  FUN_0800d8c4 */

void FUN_0800d8c4(void)

{
  FUN_0800931c(DAT_0800d8d0,0x20,0);
  return;
}



/* 0800d8d4  FUN_0800d8d4 */

void FUN_0800d8d4(void)

{
  FUN_0800931c(DAT_0800d8e0,0x20,1);
  return;
}



/* 0800d8e4  FUN_0800d8e4 */

void FUN_0800d8e4(void)

{
  FUN_0800931c(DAT_0800d8f0,0x10,0);
  return;
}



/* 0800d8f4  FUN_0800d8f4 */

void FUN_0800d8f4(void)

{
  FUN_0800931c(DAT_0800d900,0x10,1);
  return;
}



/* 0800d904  FUN_0800d904 */

void FUN_0800d904(undefined4 *param_1,int param_2)

{
  uint uVar1;
  
  *param_1 = DAT_0800d9c0;
  param_1[3] = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  param_1[4] = param_2 + 1;
  param_1[5] = 0;
  FUN_08007728(param_1 + 6,0x500);
  FUN_08007728(param_1 + 0x146,0x600);
  for (uVar1 = 0; uVar1 < 0x10; uVar1 = uVar1 + 1) {
    FUN_0800dae0(param_1 + uVar1 * 0x2b + 0x2c6,0xffffffff);
    param_1[uVar1 + 0x576] = 0;
    FUN_0800cd58(param_1 + uVar1 * 0x145 + 0x587,0x28,0x20,0);
    param_1[uVar1 * 0x2b + 0x2f0] = param_1 + uVar1 * 0x145 + 0x586;
    param_1[uVar1 * 0x145 + 0x586] = param_1 + uVar1 * 0x2b + 0x2c6;
  }
  return;
}



/* 0800d9c4  FUN_0800d9c4 */

void FUN_0800d9c4(undefined4 *param_1,int param_2)

{
  *(undefined1 *)((int)param_1 + 0xd) = 0;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xe) = 0;
  *(undefined1 *)((int)param_1 + 0xf) = 0;
  if (param_2 == 1) {
    *param_1 = DAT_0800da14;
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined1 *)((int)param_1 + 5) = 0;
    *(undefined1 *)(param_1 + 2) = 0;
    *(undefined1 *)((int)param_1 + 9) = 0;
    *(undefined1 *)((int)param_1 + 10) = 0;
    *(undefined1 *)((int)param_1 + 0xb) = 0;
    *(undefined1 *)((int)param_1 + 6) = 0;
    *(undefined1 *)((int)param_1 + 7) = 0;
  }
  else {
    *param_1 = DAT_0800da14;
    *(undefined1 *)(param_1 + 1) = 1;
    *(undefined1 *)((int)param_1 + 5) = 0;
    *(undefined1 *)(param_1 + 2) = 1;
    *(undefined1 *)((int)param_1 + 9) = 0;
    *(undefined1 *)((int)param_1 + 10) = *(undefined1 *)(param_1 + 2);
    *(undefined1 *)((int)param_1 + 0xb) = 0;
    *(undefined1 *)((int)param_1 + 6) = 0;
    *(undefined1 *)((int)param_1 + 7) = 0;
  }
  return;
}



/* 0800da18  FUN_0800da18 */

void FUN_0800da18(byte *param_1)

{
  *param_1 = *param_1 & 0xfe;
  *param_1 = *param_1 & 0xfb;
  *param_1 = *param_1 & 0xfd;
  *param_1 = *param_1 & 0xf7;
  *param_1 = *param_1 & 0xdf;
  *param_1 = *param_1 & 0xef;
  *param_1 = *param_1 & 0xbf;
  *param_1 = *param_1 & 0x7f;
  return;
}



/* 0800da6c  FUN_0800da6c */

void FUN_0800da6c(undefined4 param_1,int param_2)

{
  FUN_0800da98(DAT_0800da94,param_1,param_2,0x80,0);
  *(undefined4 *)(param_2 + 0x28) = param_1;
  return;
}



/* 0800da98  FUN_0800da98 */

void FUN_0800da98(undefined4 param_1,undefined4 param_2,int param_3,undefined1 param_4,int param_5)

{
  undefined4 uVar1;
  
  if (param_5 == 0) {
    FUN_08007728(param_3,0x30);
  }
  else {
    FUN_08007680(param_3,param_5,0x28);
    *(undefined4 *)(param_3 + 0x28) = param_2;
    uVar1 = VectorFloatToUnsigned(param_1,3);
    *(short *)(param_3 + 0x2c) = (short)uVar1;
    *(undefined1 *)(param_3 + 0x2e) = 0;
    *(undefined1 *)(param_3 + 0x2f) = param_4;
  }
  return;
}



/* 0800dae0  FUN_0800dae0 */

void FUN_0800dae0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  *param_1 = DAT_0800db7c;
  FUN_0800db90(param_1 + 1,param_2,param_3);
  param_1[0x2a] = 0;
  param_1[0x1d] = DAT_0800db80;
  param_1[0x1b] = DAT_0800db80;
  param_1[0x1c] = DAT_0800db84;
  param_1[0x20] = DAT_0800db80;
  param_1[0x1e] = DAT_0800db80;
  param_1[0x1f] = DAT_0800db84;
  param_1[0x23] = DAT_0800db80;
  param_1[0x21] = DAT_0800db80;
  param_1[0x22] = DAT_0800db84;
  param_1[0x26] = DAT_0800db80;
  param_1[0x24] = DAT_0800db88;
  param_1[0x25] = DAT_0800db8c;
  param_1[0x29] = DAT_0800db80;
  param_1[0x27] = DAT_0800db88;
  param_1[0x28] = DAT_0800db8c;
  return;
}



/* 0800db90  FUN_0800db90 */

void FUN_0800db90(undefined4 *param_1,undefined4 param_2,int param_3)

{
  uint in_fpscr;
  undefined4 uVar1;
  
  *param_1 = param_2;
  if (param_3 == 0) {
    FUN_0800d9c4(param_1 + 1,1);
    FUN_0800da18(param_1 + 5);
    FUN_0800da98(DAT_0800dbf8,DAT_0800dbf8,param_1 + 6,0x80,0);
  }
  else {
    FUN_0800d9c4(param_1 + 1,0);
    FUN_0800da18(param_1 + 5);
    uVar1 = VectorUnsignedToFloat((uint)*(ushort *)(param_3 + 0x2c),(byte)(in_fpscr >> 0x16) & 3);
    FUN_0800da98(uVar1,*(undefined4 *)(param_3 + 0x28),param_1 + 6,*(undefined1 *)(param_3 + 0x2f),
                 param_3);
  }
  return;
}



/* 0800dbfc  FUN_0800dbfc */

float FUN_0800dbfc(float param_1,float param_2,float *param_3)

{
  float fVar1;
  
  fVar1 = param_3[2] / (param_3[2] + param_3[1]);
  param_3[2] = *param_3 + (1.0 - fVar1) * param_3[2];
  return param_2 + fVar1 * (param_1 - param_2);
}



/* 0800dc42  FUN_0800dc42 */

void FUN_0800dc42(void)

{
  FUN_0800d5c0();
  FUN_0800ded0();
  FUN_0800dc9c();
  do {
    FUN_0800e044();
    FUN_0800dcb0();
  } while( true );
}



/* 0800dc58  FUN_0800dc58 */

void FUN_0800dc58(undefined4 param_1)

{
  FUN_08007728(DAT_0800dc78,0xf0);
  FUN_080075f6(DAT_0800dc78,param_1,0xf0);
  *DAT_0800dc7c = 1;
  return;
}



/* 0800dc80  FUN_0800dc80 */

void FUN_0800dc80(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  FUN_0800b2c8(2,&uStack_8,0);
  return;
}



/* 0800dc90  FUN_0800dc90 */

void FUN_0800dc90(void)

{
  *(undefined1 *)(DAT_0800dc98 + 1) = 1;
  return;
}



/* 0800dc9c  FUN_0800dc9c */

void FUN_0800dc9c(void)

{
  FUN_0800b2ba();
  FUN_0800991c(0,DAT_0800dcac,8);
  return;
}



/* 0800dcb0  FUN_0800dcb0 */

void FUN_0800dcb0(void)

{
  char cVar1;
  char *pcVar2;
  float *pfVar3;
  byte bVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  float fVar10;
  undefined1 uStack_218;
  undefined1 uStack_217;
  undefined1 uStack_216;
  undefined1 uStack_215;
  undefined1 uStack_214;
  undefined1 auStack_213 [80];
  undefined1 uStack_1c3;
  undefined1 uStack_1c2;
  undefined1 uStack_1c1;
  undefined1 uStack_124;
  undefined1 uStack_123;
  undefined1 uStack_122;
  undefined1 auStack_118 [240];
  char acStack_28 [8];
  
  FUN_08007728(DAT_0800deb8,0x48);
  iVar6 = FUN_0800b2d8(DAT_0800deb8);
  pcVar2 = DAT_0800debc;
  if (iVar6 == 0) {
    return;
  }
  if (iVar6 != 1) {
    return;
  }
  if (*DAT_0800debc != '\0') {
    FUN_0800b2c8(1,DAT_0800dec0,0xf0);
    FUN_0800e330();
    *pcVar2 = '\0';
    return;
  }
  FUN_0800991c(5,acStack_28,0);
  if (acStack_28[0] == '\0') {
    FUN_080099e4(DAT_0800deb8);
    pfVar3 = DAT_0800dec4;
    iVar6 = DAT_0800deb8;
    iVar7 = *(int *)(DAT_0800deb8 + 4);
    if (8 < iVar7) {
      iVar7 = 8;
    }
    *(int *)(DAT_0800deb8 + 4) = iVar7;
    if (iVar7 < 1) {
      pcVar2[4] = '\0';
      pcVar2[5] = '\0';
      cVar1 = pcVar2[2];
      pcVar2[2] = cVar1 + 1U;
      if ((ushort)(byte)(cVar1 + 1U) < *(ushort *)(pcVar2 + 6)) {
        *(undefined4 *)(iVar6 + 4) = 1;
        fVar10 = *pfVar3;
        *(float *)(iVar6 + 8) = fVar10 - 0.125;
        *(undefined4 *)(iVar6 + 0xc) = 0x3f800000;
        *pfVar3 = fVar10 - 0.125;
      }
      else {
        pcVar2[2] = '\0';
        pcVar2[6] = '\0';
        pcVar2[7] = '\0';
      }
    }
    else {
      pcVar2[2] = '\0';
      pcVar2[6] = '\0';
      pcVar2[7] = '\0';
      if (iVar7 == 1) {
        uVar8 = *(undefined4 *)(iVar6 + 0xc);
        *(undefined4 *)(pcVar2 + 8) = *(undefined4 *)(iVar6 + 8);
        *(undefined4 *)(pcVar2 + 0xc) = uVar8;
        iVar6 = DAT_0800dec8;
        sVar5 = *(short *)(pcVar2 + 4);
        *(ushort *)(pcVar2 + 4) = sVar5 + 1U;
        if ((((int)*pfVar3 < iVar6) && ((int)pfVar3[1] < DAT_0800decc)) &&
           (4 < (ushort)(sVar5 + 1U))) {
          uVar9 = VectorFloatToUnsigned(*pfVar3 / pfVar3[1],3);
          *(short *)(pcVar2 + 6) = (short)uVar9;
          if ((uVar9 & 0xffff) < 4) {
            sVar5 = (short)uVar9 * 0xc;
          }
          else {
            sVar5 = 0x30;
          }
          *(short *)(pcVar2 + 6) = sVar5;
        }
      }
      else {
        pcVar2[4] = '\0';
        pcVar2[5] = '\0';
      }
    }
    iVar6 = DAT_0800deb8;
    FUN_08007728(&uStack_218,0x100);
    FUN_08007728(&uStack_218,0x100);
    uStack_218 = 0x41;
    uStack_217 = 0x54;
    uStack_216 = 0xaa;
    uStack_215 = 0;
    uStack_214 = 0;
    FUN_080075f6(auStack_213,iVar6,0x50);
    uStack_215 = 0x58;
    uStack_1c3 = FUN_0800e000(&uStack_218,0x55);
    uStack_1c2 = 0xd;
    uStack_1c1 = 10;
    FUN_0800df94(&uStack_218,uStack_215);
    bVar4 = 0;
    do {
      FUN_0800960c(1);
      bVar4 = bVar4 + 1;
    } while (bVar4 < 0x1e);
    return;
  }
  if (acStack_28[0] != '\x01') {
    return;
  }
  FUN_0800991c(3,auStack_118,0xf0);
  if (pcVar2[1] != '\0') {
    FUN_08007728(&uStack_218,0x100);
    FUN_08007728(&uStack_218,0x100);
    uStack_218 = 0x41;
    uStack_217 = 0x54;
    uStack_216 = 0xac;
    uStack_215 = 0xf7;
    FUN_080075f6(&uStack_214,auStack_118,0xf0);
    uStack_124 = FUN_0800e000(&uStack_218,0xf4);
    uStack_123 = 0xd;
    uStack_122 = 10;
    pcVar2[1] = '\0';
    FUN_0800df94(&uStack_218,uStack_215);
    return;
  }
  return;
}



/* 0800ded0  FUN_0800ded0 */

void FUN_0800ded0(void)

{
  undefined4 uVar1;
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  short local_10;
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  
  FUN_08009678(8,1);
  FUN_08009678(1);
  FUN_08009660(0x100000);
  FUN_08008e7c(DAT_0800df88,1);
  FUN_0800930c(&local_10);
  uVar1 = DAT_0800df8c;
  local_10 = 0x200;
  local_e = 2;
  local_d = 0x18;
  FUN_08008dcc(DAT_0800df8c,&local_10);
  local_10 = (short)((int)uVar1 >> 0x16);
  local_d = 4;
  FUN_08008dcc(uVar1,&local_10);
  local_c = 0x35;
  local_b = 3;
  local_a = 3;
  local_9 = 1;
  FUN_08009598(&local_c);
  uVar1 = DAT_0800df90;
  local_20 = 0x1c200;
  local_1c = 0;
  local_1a = 0;
  local_18 = 0;
  local_14 = 0;
  local_16 = 0xc;
  FUN_08009ec6(DAT_0800df90,&local_20);
  FUN_08009e96(uVar1,0x525,1);
  FUN_08009e2a(uVar1,1);
  return;
}



/* 0800df94  FUN_0800df94 */

void FUN_0800df94(int param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = DAT_0800dfc8;
  uVar3 = 0;
  if (param_2 != 0) {
    do {
      FUN_08009f84(uVar1,*(undefined1 *)(param_1 + uVar3));
      do {
        iVar2 = FUN_08009e3c(uVar1,0x40);
      } while (iVar2 == 0);
      uVar3 = uVar3 + 1 & 0xffff;
    } while (uVar3 < param_2);
    return;
  }
  return;
}



/* 0800e000  FUN_0800e000 */

char FUN_0800e000(char *param_1,uint param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  
  cVar2 = '\0';
  cVar3 = '\0';
  if (0 < (int)(param_2 - 1)) {
    pcVar4 = param_1 + -1;
    if ((param_2 & 1) == 0) {
      cVar2 = *param_1;
      pcVar4 = param_1;
    }
    cVar1 = pcVar4[1];
    cVar3 = '\0';
    for (iVar5 = (int)(param_2 - 1) >> 1; iVar5 != 0; iVar5 = iVar5 + -1) {
      cVar2 = cVar2 + cVar1;
      cVar1 = pcVar4[3];
      cVar3 = cVar3 + pcVar4[2];
      pcVar4 = pcVar4 + 2;
    }
    cVar3 = cVar2 + cVar3;
  }
  if (-1 < (int)(param_2 - 1)) {
    cVar3 = cVar3 + param_1[param_2 - 1];
  }
  return cVar3;
}



/* 0800e044  FUN_0800e044 */

void FUN_0800e044(void)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  ushort *puVar4;
  undefined1 uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  undefined1 auStack_138 [256];
  undefined4 uStack_38;
  undefined4 uStack_34;
  
  uVar2 = DAT_0800e2e4;
  iVar7 = DAT_0800e2e0;
  if (*(short *)(DAT_0800e2e0 + 0x104) == 0) {
    return;
  }
  FUN_08009e96(DAT_0800e2e4,0x525,0);
  *(short *)(iVar7 + 0x104) = *(short *)(iVar7 + 0x104) + -1;
  FUN_08009e96(uVar2,0x525,1);
  uVar5 = *(undefined1 *)(iVar7 + (uint)*(ushort *)(iVar7 + 0x102));
  uVar6 = *(ushort *)(iVar7 + 0x102) + 1;
  *(short *)(iVar7 + 0x102) = (short)uVar6;
  if (0xff < (uVar6 & 0xffff)) {
    *(undefined2 *)(iVar7 + 0x102) = 0;
  }
  puVar4 = DAT_0800e2ec;
  iVar7 = DAT_0800e2e8;
  uVar6 = 0;
  uVar1 = *DAT_0800e2ec;
  *(undefined1 *)(DAT_0800e2e8 + (uint)uVar1) = uVar5;
  uVar8 = uVar1 + 1;
  uVar9 = uVar8 & 0xffff;
  uVar1 = (ushort)uVar8;
  *puVar4 = uVar1;
  iVar3 = DAT_0800e2e8;
  if (uVar9 < 7) {
    return;
  }
  if (uVar9 < 0x100) {
    if (0 < (int)(uVar9 - 1)) {
      do {
        if ((*(char *)(iVar7 + uVar6) == 'M') && (*(char *)(iVar7 + uVar6 + 1) == 'G')) {
          if (uVar6 != 0) {
            *puVar4 = uVar1 - (short)uVar6;
            FUN_080075f6(auStack_138,iVar7 + uVar6);
            FUN_080075f6(DAT_0800e2e8,auStack_138,*puVar4);
            return;
          }
          break;
        }
        uVar6 = uVar6 + 1 & 0xff;
      } while ((int)uVar6 < (int)(uVar9 - 1));
    }
    uVar6 = (uint)*(byte *)(iVar7 + 3);
    if (uVar9 < uVar6) {
      return;
    }
    uVar8 = uVar6 - 2 & 0xff;
    if (((*(char *)(iVar7 + uVar8) == '\r') && (*(char *)(uVar8 + iVar7 + 1) == '\n')) &&
       (uVar8 = FUN_0800e000(DAT_0800e2e8,uVar6 - 3 & 0xffff),
       *(byte *)(iVar3 + uVar6 + -3) == uVar8)) {
      *puVar4 = 0;
      FUN_080076e4(DAT_0800e2e0,0x106);
      uVar6 = (uint)*(byte *)(iVar7 + 2);
      if (uVar6 == 0xab) {
        FUN_0800dc58(iVar7 + 4);
        return;
      }
      if (0xab < uVar6) {
        if (uVar6 == 0xac) {
          FUN_0800dc90();
          return;
        }
        if (uVar6 == 0xad) {
          uStack_38 = DAT_0800e328;
          uStack_34 = DAT_0800e32c;
          iVar7 = FUN_0800dc80();
          if (iVar7 != 0) {
            uStack_34 = uStack_34 & 0xffffff00;
          }
        }
        else {
          if (uVar6 != 0xae) {
            return;
          }
          uStack_38 = DAT_0800e2f4;
          uStack_34 = DAT_0800e2f8;
        }
        uStack_38 = CONCAT13(8,(undefined3)uStack_38);
        uVar5 = FUN_0800e000(&uStack_38,5);
        uStack_34._0_2_ = CONCAT11(uVar5,(undefined1)uStack_34);
        FUN_0800df94(&uStack_38,8);
        return;
      }
      if (uVar6 < 8) {
                    /* WARNING: Could not recover jumptable at 0x0800e13a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)(&switchD_0800e13a::switchdataD_0800e13e +
                  (uint)(&switchD_0800e13a::switchdataD_0800e13e)[uVar6] * 2))();
        return;
      }
      return;
    }
  }
  *puVar4 = 0;
  return;
}



/* 0800e330  FUN_0800e330 */

void FUN_0800e330(int param_1)

{
  undefined1 uVar1;
  undefined3 local_10;
  undefined1 uStack_d;
  undefined4 local_c;
  
  local_c = DAT_0800e36c;
  if (param_1 != 0) {
    local_c = DAT_0800e36c & 0xffffff00;
  }
  _local_10 = CONCAT13(8,(int3)DAT_0800e368);
  uVar1 = FUN_0800e000(&local_10,5);
  local_c._0_2_ = CONCAT11(uVar1,(undefined1)local_c);
  FUN_0800df94(&local_10,8);
  return;
}



/* 0800e370  FUN_0800e370 */

void FUN_0800e370(int *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  
  for (uVar2 = 0; uVar3 = (uint)*(ushort *)((int)param_1 + 6) * (uint)*(ushort *)(param_1 + 1),
      uVar2 <= uVar3 && uVar3 - uVar2 != 0; uVar2 = uVar2 + 1) {
    for (uVar3 = (uVar2 - (uint)*(ushort *)((int)param_1 + 6) *
                          (uVar2 / *(ushort *)((int)param_1 + 6))) * (uint)*(ushort *)(param_1 + 1)
                 + uVar2 / *(ushort *)((int)param_1 + 6); uVar2 < uVar3;
        uVar3 = (uVar3 - (uint)*(ushort *)((int)param_1 + 6) *
                         (uVar3 / *(ushort *)((int)param_1 + 6))) * (uint)*(ushort *)(param_1 + 1) +
                uVar3 / *(ushort *)((int)param_1 + 6)) {
    }
    if (uVar3 == uVar2) {
      puVar6 = (undefined4 *)(*param_1 + uVar2 * 8);
      uVar5 = *puVar6;
      uVar7 = puVar6[1];
      uVar3 = uVar2;
      for (uVar4 = (uVar2 - (uint)*(ushort *)(param_1 + 1) * (uVar2 / *(ushort *)(param_1 + 1))) *
                   (uint)*(ushort *)((int)param_1 + 6) + uVar2 / *(ushort *)(param_1 + 1);
          uVar4 != uVar2;
          uVar4 = (uVar4 - (uint)*(ushort *)(param_1 + 1) * (uVar4 / *(ushort *)(param_1 + 1))) *
                  (uint)*(ushort *)((int)param_1 + 6) + uVar4 / *(ushort *)(param_1 + 1)) {
        puVar6 = (undefined4 *)(*param_1 + uVar3 * 8);
        puVar8 = (undefined4 *)(*param_1 + uVar4 * 8);
        uVar9 = puVar8[1];
        *puVar6 = *puVar8;
        puVar6[1] = uVar9;
        uVar3 = uVar4;
      }
      puVar6 = (undefined4 *)(*param_1 + uVar3 * 8);
      *puVar6 = uVar5;
      puVar6[1] = uVar7;
    }
  }
  iVar1 = param_1[1];
  *(undefined2 *)(param_1 + 1) = *(undefined2 *)((int)param_1 + 6);
  *(short *)((int)param_1 + 6) = (short)iVar1;
  return;
}



/* 0800e424  FUN_0800e424 */

undefined4 FUN_0800e424(int param_1,int param_2)

{
  undefined4 uVar1;
  float fVar2;
  
  fVar2 = *(float *)(param_1 + 0x1c) - *(float *)(param_2 + 0x1c);
  uVar1 = FUN_0800af1c(fVar2 * fVar2 +
                       (*(float *)(param_1 + 0x20) - *(float *)(param_2 + 0x20)) *
                       (*(float *)(param_1 + 0x20) - *(float *)(param_2 + 0x20)) +
                       (*(float *)(param_1 + 0x24) - *(float *)(param_2 + 0x24)) *
                       (*(float *)(param_1 + 0x24) - *(float *)(param_2 + 0x24)));
  return uVar1;
}



/* 0800e498  FUN_0800e498 */

void FUN_0800e498(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint uVar1;
  uint in_fpscr;
  undefined4 uVar2;
  
  for (uVar1 = 0; uVar1 < (uint)(param_3 * param_4 * param_5); uVar1 = uVar1 + 1) {
    uVar2 = VectorUnsignedToFloat
                      ((uint)*(ushort *)(param_2 + uVar1 * 2),(byte)(in_fpscr >> 0x16) & 3);
    *(undefined4 *)(param_1 + uVar1 * 4) = uVar2;
  }
  return;
}



/* 0800e4c8  FUN_0800e4c8 */

undefined4 FUN_0800e4c8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  FUN_0800e504(param_2,param_3,param_4);
  if (param_1 == 0) {
    uVar1 = FUN_0800e55e(param_2,param_3,param_4);
  }
  else {
    uVar1 = FUN_0800e60c(param_2,param_3,param_4);
  }
  return uVar1;
}



/* 0800e504  FUN_0800e504 */

void FUN_0800e504(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  
  param_1[0xf] = 0x3f800000;
  param_1[0xe] = 0x40c00000;
  param_1[0xc] = 4;
  iVar1 = param_1[0xc] * 2 + 1;
  param_1[0xd] = (iVar1 * iVar1 + -1) / 2 + 1;
  param_1[0x11] = 0xbf800000;
  *(undefined1 *)(param_1 + 0x16) = 0;
  *(undefined1 *)((int)param_1 + 0x59) = 0;
  param_1[0x12] = 0x20;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  *param_1 = param_2;
  return;
}



/* 0800e55e  FUN_0800e55e */

int FUN_0800e55e(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = (uint)*(ushort *)(param_3 + 0x3e) * (uint)*(ushort *)(param_3 + 0x38);
  iVar2 = (uVar3 & 0x3fffffff) * 2;
  *(undefined4 *)(param_1 + 4) = 0;
  *(int *)(param_1 + 8) = param_2;
  *(undefined4 *)(param_1 + 0x28) = 0;
  uVar1 = *(ushort *)(param_3 + 0x38);
  *(int *)(param_1 + 0xc) = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 2;
  uVar1 = *(ushort *)(param_3 + 0x38);
  *(int *)(param_1 + 0x10) = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 4;
  uVar1 = *(ushort *)(param_3 + 0x3e);
  *(int *)(param_1 + 0x14) = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 4;
  if ((uint)((int)(uint)*(ushort *)(param_3 + 0x38) >> 1) < (uVar3 & 0x3fffffff) >> 4) {
    uVar3 = (uVar3 & 0x3fffffff) >> 4;
  }
  else {
    uVar3 = ((int)(uint)*(ushort *)(param_3 + 0x38) >> 1) << 2;
  }
  *(int *)(param_1 + 0x18) = param_2 + iVar2;
  iVar2 = iVar2 + uVar3;
  uVar1 = *(ushort *)(param_3 + 0x3e);
  *(int *)(param_1 + 0x1c) = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 4;
  uVar1 = *(ushort *)(param_3 + 0x38);
  *(int *)(param_1 + 0x20) = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 2;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(int *)(param_1 + 0x54) = param_2 + iVar2;
  iVar2 = iVar2 + *(int *)(param_1 + 0x48) * 0x10;
  uVar1 = *(ushort *)(param_3 + 0x38);
  *(int *)(param_1 + 0x24) = param_2 + iVar2;
  return iVar2 + (uint)uVar1 * 0x10;
}



/* 0800e60c  FUN_0800e60c */

int FUN_0800e60c(undefined4 *param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = (uint)*(ushort *)(param_3 + 0x38) * (uint)*(ushort *)(param_3 + 0x3e) *
          (uint)*(ushort *)(param_3 + 0x3a) * (uint)*(ushort *)(param_3 + 0x3c) * 4;
  uVar4 = (uint)*(ushort *)(param_3 + 0x38) * (uint)*(ushort *)(param_3 + 0x3e);
  iVar3 = (uVar4 & 0x3fffffff) * 2;
  param_1[1] = 0;
  param_1[2] = *param_1;
  param_1[10] = param_2 + iVar3;
  iVar3 = iVar3 + param_1[0x12] * param_1[0xd];
  if ((uint)((int)(uint)*(ushort *)(param_3 + 0x38) >> 1) < (uVar4 & 0x3fffffff) >> 4) {
    uVar4 = (uVar4 & 0x3fffffff) >> 4;
  }
  else {
    uVar4 = ((int)(uint)*(ushort *)(param_3 + 0x38) >> 1) << 2;
  }
  param_1[6] = param_2 + iVar3;
  iVar3 = iVar3 + uVar4;
  uVar1 = *(ushort *)(param_3 + 0x3e);
  param_1[7] = param_2 + iVar3;
  param_1[8] = param_2 + iVar3 + (uint)uVar1 * 4;
  uVar1 = *(ushort *)(param_3 + 0x38);
  param_1[3] = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 2;
  uVar1 = *(ushort *)(param_3 + 0x38);
  param_1[4] = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 4;
  uVar1 = *(ushort *)(param_3 + 0x3e);
  param_1[5] = param_2 + iVar2;
  iVar2 = iVar2 + (uint)uVar1 * 4;
  param_1[0xb] = param_2 + iVar2;
  iVar2 = iVar2 + param_1[0xd] * 8;
  param_1[0x15] = param_2 + iVar2;
  param_1[9] = DAT_0800e6e8;
  return iVar2 + param_1[0x12] * 0x10;
}



/* 0800e6ec  FUN_0800e6ec */

void FUN_0800e6ec(int *param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  byte bVar2;
  bool bVar3;
  float *pfVar4;
  float *pfVar5;
  uint in_fpscr;
  uint uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  pfVar5 = DAT_0800eafc;
  if (*(uint *)(*DAT_0800eaf4 + 0x4c) < *(uint *)(*DAT_0800eaf4 + 0x48)) {
    if (*(int *)(*DAT_0800eaf4 + 0x4c) == 0) {
      *DAT_0800eafc = DAT_0800eaf8;
      pfVar5[1] = DAT_0800eaf8;
      pfVar5[2] = DAT_0800eaf8;
    }
    if ((param_3 == *DAT_0800eb00) ||
       (*(uint *)(*(int *)(*DAT_0800eaf4 + 0x1c) + param_3 * 4) <= *(uint *)(*DAT_0800eb04 + 0x20)))
    {
      bVar3 = true;
      fVar12 = (float)VectorUnsignedToFloat(param_3,(byte)(in_fpscr >> 0x16) & 3);
      fVar7 = (float)VectorUnsignedToFloat(*DAT_0800eb00,(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = fVar12 - fVar7;
      if (param_4 == 0) {
        if (*(float *)(*DAT_0800eaf4 + 0x44) <= 0.0) {
          in_fpscr = in_fpscr & 0xfffffff |
                     (uint)(fVar12 <= -*(float *)(*DAT_0800eb04 + 0x1c)) << 0x1d;
          if ((byte)(in_fpscr >> 0x1d) == 0) {
            bVar3 = false;
          }
        }
        else {
          in_fpscr = in_fpscr & 0xfffffff |
                     (uint)(fVar12 <= -*(float *)(*DAT_0800eb04 + 0x18)) << 0x1d;
          if ((byte)(in_fpscr >> 0x1d) == 0) {
            bVar3 = false;
          }
        }
      }
      if (bVar3) {
        param_3 = (uint)*(ushort *)((int)param_1 + 6) * param_2 + param_3;
        fVar7 = *(float *)(*param_1 + (param_3 + -1) * 4);
        uVar1 = in_fpscr & 0xfffffff | (uint)(fVar7 < 1.0) << 0x1f | (uint)(fVar7 == 1.0) << 0x1e;
        uVar6 = uVar1 | (uint)NAN(fVar7) << 0x1c;
        bVar2 = (byte)(uVar1 >> 0x18);
        fVar7 = DAT_0800eb08;
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar6 >> 0x1c) & 1)) {
          fVar7 = (float)FUN_0800a5a8(*(undefined4 *)(*param_1 + (param_3 + -1) * 4));
        }
        fVar8 = *(float *)(*param_1 + (param_3 + 1) * 4);
        uVar1 = uVar6 & 0xfffffff | (uint)(fVar8 < 1.0) << 0x1f | (uint)(fVar8 == 1.0) << 0x1e;
        uVar6 = uVar1 | (uint)NAN(fVar8) << 0x1c;
        bVar2 = (byte)(uVar1 >> 0x18);
        fVar8 = DAT_0800eb08;
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar6 >> 0x1c) & 1)) {
          fVar8 = (float)FUN_0800a5a8(*(undefined4 *)(*param_1 + (param_3 + 1) * 4));
        }
        fVar9 = *(float *)(*param_1 + (param_3 - (uint)*(ushort *)((int)param_1 + 6)) * 4);
        uVar1 = uVar6 & 0xfffffff | (uint)(fVar9 < 1.0) << 0x1f | (uint)(fVar9 == 1.0) << 0x1e;
        uVar6 = uVar1 | (uint)NAN(fVar9) << 0x1c;
        bVar2 = (byte)(uVar1 >> 0x18);
        fVar9 = DAT_0800eb08;
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar6 >> 0x1c) & 1)) {
          fVar9 = (float)FUN_0800a5a8(*(undefined4 *)
                                       (*param_1 +
                                       (param_3 - (uint)*(ushort *)((int)param_1 + 6)) * 4));
        }
        fVar10 = *(float *)(*param_1 + ((uint)*(ushort *)((int)param_1 + 6) + param_3) * 4);
        uVar1 = uVar6 & 0xfffffff | (uint)(fVar10 < 1.0) << 0x1f | (uint)(fVar10 == 1.0) << 0x1e;
        uVar6 = uVar1 | (uint)NAN(fVar10) << 0x1c;
        bVar2 = (byte)(uVar1 >> 0x18);
        fVar10 = DAT_0800eb08;
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar6 >> 0x1c) & 1)) {
          fVar10 = (float)FUN_0800a5a8(*(undefined4 *)
                                        (*param_1 +
                                        ((uint)*(ushort *)((int)param_1 + 6) + param_3) * 4));
        }
        fVar11 = *(float *)(*param_1 + param_3 * 4);
        uVar1 = uVar6 & 0xfffffff | (uint)(fVar11 < 1.0) << 0x1f | (uint)(fVar11 == 1.0) << 0x1e;
        uVar6 = uVar1 | (uint)NAN(fVar11) << 0x1c;
        bVar2 = (byte)(uVar1 >> 0x18);
        fVar11 = DAT_0800eb08;
        if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar6 >> 0x1c) & 1)) {
          fVar11 = (float)FUN_0800a5a8(*(undefined4 *)(*param_1 + param_3 * 4));
        }
        pfVar5 = (float *)(*(int *)(*DAT_0800eaf4 + 0x54) + *(int *)(*DAT_0800eaf4 + 0x4c) * 0x10);
        pfVar5[1] = fVar12;
        fVar12 = (float)VectorUnsignedToFloat(param_2,(byte)(uVar6 >> 0x16) & 3);
        *pfVar5 = fVar12;
        fVar13 = ((fVar7 + fVar8) - fVar11 * 2.0) * 2.0;
        fVar12 = DAT_0800eb08;
        if (fVar13 != 0.0) {
          fVar12 = (fVar7 - fVar8) / fVar13;
        }
        pfVar5[1] = pfVar5[1] + fVar12;
        fVar12 = ((fVar9 + fVar10) - fVar11 * 2.0) * 2.0;
        fVar7 = DAT_0800eb08;
        if (fVar12 != 0.0) {
          fVar7 = (fVar9 - fVar10) / fVar12;
        }
        *pfVar5 = *pfVar5 + fVar7;
        pfVar5[2] = fVar11 * 20.0;
        if (*DAT_0800eb0c != param_2) {
          *DAT_0800eb0c = param_2;
          fVar7 = DAT_0800eb08;
          if (1.0 < *(float *)(*(int *)(*DAT_0800eaf4 + 0xc) + param_2 * 4)) {
            fVar7 = (float)FUN_0800a5a8(*(undefined4 *)(*(int *)(*DAT_0800eaf4 + 0xc) + param_2 * 4)
                                       );
          }
          *DAT_0800eb10 = fVar7 * 20.0;
        }
        pfVar5[3] = pfVar5[2] - *DAT_0800eb10;
        *(int *)(*DAT_0800eaf4 + 0x4c) = *(int *)(*DAT_0800eaf4 + 0x4c) + 1;
        pfVar4 = DAT_0800eafc;
        if (param_4 == 1) {
          fVar7 = ABS(pfVar5[1] * *DAT_0800eb18 - *(float *)(*DAT_0800eb14 + 0x10));
          fVar12 = ABS(pfVar5[2] - *(float *)(*DAT_0800eb14 + 0x18));
          fVar8 = ABS(*pfVar5 * *DAT_0800eb1c - *(float *)(*DAT_0800eb14 + 8));
          if ((((0.0 < *(float *)(*DAT_0800eb14 + 0xc)) && (*(float *)(*DAT_0800eb14 + 0xc) < fVar8)
               ) || ((0.0 < *(float *)(*DAT_0800eb14 + 0x14) &&
                     (*(float *)(*DAT_0800eb14 + 0x14) < fVar7)))) ||
             ((bVar3 = true, 0.0 < *(float *)(*DAT_0800eb14 + 0x1c) &&
              (*(float *)(*DAT_0800eb14 + 0x1c) < fVar12)))) {
            bVar3 = false;
          }
          if (bVar3) {
            if (fVar8 < *DAT_0800eafc) {
              *DAT_0800eafc = fVar8;
              pfVar4[1] = fVar7;
              pfVar4[2] = fVar12;
            }
          }
          else {
            *(int *)(*DAT_0800eb40 + 0x4c) = *(int *)(*DAT_0800eb40 + 0x4c) + -1;
          }
        }
      }
    }
  }
  return;
}



/* 0800eb44  FUN_0800eb44 */

void FUN_0800eb44(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0800e6ec(param_1,param_2,param_3,1);
  return;
}



/* 0800eb5a  FUN_0800eb5a */

void FUN_0800eb5a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0800e6ec(param_1,param_2,param_3,0);
  return;
}



/* 0800ecc0  FUN_0800ecc0 */

uint FUN_0800ecc0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  uint uVar4;
  
  *DAT_0800ed80 = 3;
  *DAT_0800ed84 = 0;
  puVar2 = (undefined2 *)FUN_0800d4d0();
  *DAT_0800ed88 = 0;
  FUN_08007728(DAT_0800ed8c,0x48);
  FUN_08007728(DAT_0800ed90,0x20);
  FUN_08007728(puVar2,400);
  *puVar2 = 0;
  FUN_0800f2e8();
  iVar3 = FUN_0800b870(param_3,DAT_0800ed90);
  uVar4 = FUN_0800fe88(DAT_0800ed90);
  if (uVar4 == 0) {
    *DAT_0800ed84 = 1;
    FUN_080075f6(DAT_0800ed94,param_3,0xf0);
    *DAT_0800ed88 = param_1;
    if (iVar3 == 2) {
      *DAT_0800ed80 = 2;
    }
    else if (iVar3 == 0) {
      *DAT_0800ed80 = 1;
    }
    else {
      *DAT_0800ed80 = 3;
    }
  }
  else {
    FUN_080075f6(DAT_0800ed8c,param_3,0x48);
    puVar1 = DAT_0800ed8c;
    *DAT_0800ed8c = 0;
    puVar1[1] = uVar4;
    FUN_080075f6(param_1,param_3,0xf0);
    FUN_0800b978(param_1,param_2,DAT_0800ed8c);
  }
  return uVar4 & 0xffff;
}



/* 0800ed98  FUN_0800ed98 */

int FUN_0800ed98(void)

{
  undefined4 *puVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint in_fpscr;
  float fVar6;
  float fVar7;
  
  psVar2 = (short *)FUN_0800d4d0();
  if (psVar2 == (short *)0x0) {
    iVar5 = 0x400;
  }
  else {
    uVar3 = *(int *)(psVar2 + 2) + *(int *)(psVar2 + 4);
    fVar7 = (float)VectorUnsignedToFloat(*(undefined4 *)(psVar2 + 2),(byte)(in_fpscr >> 0x16) & 3);
    fVar6 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x16) & 3);
    if (*psVar2 == 1) {
      iVar5 = 0x1000;
    }
    else if ((*(float *)(psVar2 + 6) < (float)DAT_0800eec0[1]) || ((float)DAT_0800eec0[1] <= 0.0)) {
      if (uVar3 < *DAT_0800eec0) {
        iVar5 = 1;
        if ((0xf < uVar3) && ((fVar7 / fVar6) * DAT_0800eebc < DAT_0800eec4)) {
          iVar5 = 0;
        }
      }
      else {
        iVar5 = 0;
      }
    }
    else {
      iVar5 = 0x200;
    }
  }
  if ((iVar5 != 1) && (iVar5 != 0x1000)) {
    FUN_08007728(DAT_0800eec8,0x48);
    puVar1 = DAT_0800eec8;
    if ((iVar5 == 0) || (iVar5 == 0x200)) {
      iVar4 = FUN_0800d16c(DAT_0800eec8,psVar2);
      puVar1 = DAT_0800eec8;
      if (iVar4 == 0) {
        *DAT_0800eec8 = 1;
        puVar1[1] = iVar5;
      }
      else if (iVar4 == 0x800) {
        *DAT_0800eec8 = 0;
        if (iVar5 == 0x200) {
          puVar1[1] = 0x200;
        }
        else {
          DAT_0800eec8[1] = 0x800;
        }
      }
      else {
        *DAT_0800eec8 = 0;
        puVar1[1] = 0x2000;
      }
    }
    else {
      *DAT_0800eec8 = 0;
      puVar1[1] = iVar5;
    }
    FUN_080075f6(*DAT_0800eed0,DAT_0800eecc,0xf0);
    FUN_0800b978(*DAT_0800eed0,0xf0,DAT_0800eec8);
    *psVar2 = 1;
    *DAT_0800eed4 = 0;
  }
  return iVar5;
}



/* 0800eed8  FUN_0800eed8 */

undefined1 FUN_0800eed8(void)

{
  return *DAT_0800eee0;
}



/* 0800eee4  FUN_0800eee4 */

undefined8 FUN_0800eee4(code *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  uint uVar1;
  byte bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  uint in_fpscr;
  uint uVar9;
  float fVar10;
  float fVar11;
  undefined4 uVar12;
  float fVar13;
  int local_54;
  
  piVar3 = (int *)FUN_0800f9b0(param_5);
  iVar4 = FUN_0800d414(DAT_0800f208);
  if (iVar4 == 1) {
    local_54 = FUN_0800f8e8(DAT_0800f208);
  }
  else {
    local_54 = FUN_0800f8e8(param_5 + 0x68);
  }
  iVar5 = FUN_0800f908(piVar3[2]);
  fVar13 = (float)piVar3[1];
  uVar9 = in_fpscr & 0xfffffff | (uint)(fVar13 == 10.0) << 0x1e | (uint)(10.0 <= fVar13) << 0x1d;
  bVar2 = (byte)(uVar9 >> 0x18);
  if (!(bool)(bVar2 >> 5 & 1) || (bool)(bVar2 >> 6)) {
    fVar13 = DAT_0800f20c;
  }
  FUN_0800f308(0x14);
  iVar6 = FUN_0800f2dc();
  if (iVar6 == 0) {
    (*param_1)(param_2);
    uVar7 = FUN_0800f8f8();
    FUN_080104a4();
    FUN_0800f228(iVar5,uVar7,param_2 + 0x8c);
    FUN_0800bed0(0,1);
    FUN_08010060(DAT_0800f210,fVar13,1,2);
    FUN_08010ef0(0xbf800000,fVar13,1);
    *DAT_0800f214 = 1;
    FUN_0800f2d0();
  }
  if (iVar5 == 0) {
    *DAT_0800f218 = '\x01';
    *DAT_0800f21c = '\x01';
  }
  else if (iVar5 == 1) {
    *DAT_0800f218 = '\0';
    *DAT_0800f21c = '\x01';
  }
  else if (iVar5 == 2) {
    *DAT_0800f218 = '\0';
    *DAT_0800f21c = '\x01';
  }
  else if (iVar5 == 0x400) {
    *DAT_0800f218 = '\0';
    *DAT_0800f21c = '\0';
  }
  else {
    *DAT_0800f218 = '\x01';
    *DAT_0800f21c = '\x01';
  }
  puVar8 = (undefined4 *)FUN_0800d378();
  bVar2 = *(byte *)(param_2 + 0x8c);
  iVar5 = FUN_0800f9c0((int)(uint)*(ushort *)(param_2 + 0xca) >> 1);
  FUN_0800f934(piVar3[bVar2 + 9]);
  fVar10 = (float)FUN_0800f948(piVar3[bVar2 + 0x11]);
  if (*DAT_0800f218 == '\x01') {
    puVar8[0x11] = *(undefined4 *)(param_2 + 0x2e0);
    *(undefined1 *)((int)puVar8 + 0x59) = *(undefined1 *)(param_2 + 0x364);
    *(undefined1 *)(puVar8 + 0x16) = *(undefined1 *)(param_2 + 0x365);
    goto LAB_0800f1ea;
  }
  FUN_0800e498(*puVar8,param_3,*(undefined2 *)(param_2 + 0xc4),*(undefined2 *)(param_2 + 0xca),
               *(undefined2 *)(param_2 + 0xc6));
  uVar7 = FUN_0800f394(puVar8,param_2 + 0x8c);
  FUN_0800c7f0(puVar8[3],uVar7,puVar8[9]);
  if (iVar4 == 1) {
    fVar11 = *(float *)(local_54 + 0x30);
    uVar1 = uVar9 & 0xfffffff | (uint)(fVar11 < 0.0) << 0x1f | (uint)(fVar11 == 0.0) << 0x1e;
    uVar9 = uVar1 | (uint)NAN(fVar11) << 0x1c;
    bVar2 = (byte)(uVar1 >> 0x18);
    if ((bool)(bVar2 >> 6 & 1) || bVar2 >> 7 != ((byte)(uVar9 >> 0x1c) & 1)) goto LAB_0800f0dc;
    FUN_0800f95c(*(undefined4 *)(local_54 + 0x30));
  }
  else {
LAB_0800f0dc:
    FUN_0800f95c(piVar3[3]);
  }
  FUN_0800ce20(uVar7,puVar8[6],puVar8[3],puVar8[7],puVar8[8]);
  puVar8[0x13] = 0;
  if (iVar4 == 1) {
    FUN_0800d064(uVar7,puVar8[6],puVar8[3],DAT_0800f220);
    FUN_0800be2c(fVar13,puVar8[0x13]);
  }
  else {
    if (*piVar3 == 1) {
      uVar12 = VectorUnsignedToFloat(piVar3[4],(byte)(uVar9 >> 0x16) & 3);
      uVar12 = FUN_0800ca04(uVar12,puVar8[7] + iVar5 * 4 + piVar3[4] * -4,piVar3[4] + iVar5);
      puVar8[0x11] = uVar12;
      uVar9 = uVar9 & 0xfffffff | (uint)((float)piVar3[5] <= (float)puVar8[0x11]) << 0x1d;
      if ((byte)(uVar9 >> 0x1d) == 0) {
        puVar8[0x11] = DAT_0800f210;
      }
      fVar11 = (float)VectorUnsignedToFloat(iVar5,(byte)(uVar9 >> 0x16) & 3);
      puVar8[0x11] = (float)puVar8[0x11] + fVar11;
    }
    else {
      puVar8[0x11] = 0xbf800000;
    }
    FUN_0800d064(uVar7,puVar8[6],puVar8[3],DAT_0800f224);
    fVar11 = (float)puVar8[0x11];
    uVar9 = uVar9 & 0xfffffff | (uint)(fVar11 < 0.0) << 0x1f | (uint)(fVar11 == 0.0) << 0x1e;
    bVar2 = (byte)(uVar9 >> 0x18);
    if (!(bool)(bVar2 >> 6 & 1) && (bool)(bVar2 >> 7) == NAN(fVar11)) {
      fVar11 = (float)VectorUnsignedToFloat(iVar5,(byte)(uVar9 >> 0x16) & 3);
      puVar8[0x11] = (float)puVar8[0x11] - fVar11;
      puVar8[0x11] = (float)puVar8[0x11] * fVar10;
    }
    FUN_08010060(puVar8[0x11],fVar13,0,2);
    if (*DAT_0800f21c == '\0') {
      FUN_0800f5bc(puVar8 + 10,uVar7,puVar8[0x15],puVar8[0x13]);
    }
  }
LAB_0800f1ea:
  if (iVar4 == 0) {
    FUN_0800f830(fVar13,param_4,piVar3);
  }
  return CONCAT44(param_2,param_1);
}



/* 0800f228  FUN_0800f228 */

void FUN_0800f228(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  FUN_0800e4c8(param_1,param_2,DAT_0800f2cc,param_3);
  FUN_0800f7bc(*(undefined4 *)(param_2 + 0x10),*(undefined4 *)(param_2 + 0x14),
               *(undefined2 *)(param_3 + 0x38),*(undefined2 *)(param_3 + 0x3e));
  FUN_08007728(*(undefined4 *)(param_2 + 0xc),(uint)*(ushort *)(param_3 + 0x38) << 1);
  FUN_08007728(*(undefined4 *)(param_2 + 8),
               (uint)*(ushort *)(param_3 + 0x3e) * (uint)*(ushort *)(param_3 + 0x38) * 4 >> 1);
  if (*(int *)(param_2 + 0x2c) != 0) {
    iVar4 = *(int *)(param_2 + 0x2c);
    iVar3 = 0;
    for (iVar1 = -*(int *)(param_2 + 0x30); iVar1 <= *(int *)(param_2 + 0x30); iVar1 = iVar1 + 1) {
      for (iVar2 = -*(int *)(param_2 + 0x30); iVar2 <= *(int *)(param_2 + 0x30); iVar2 = iVar2 + 1)
      {
        iVar6 = iVar1;
        if (iVar1 < 1) {
          iVar6 = -iVar1;
        }
        iVar5 = iVar2;
        if (iVar2 < 1) {
          iVar5 = -iVar2;
        }
        if (iVar5 + iVar6 <= *(int *)(param_2 + 0x30)) {
          *(int *)(iVar4 + iVar3 * 8) = iVar2;
          *(int *)(iVar4 + iVar3 * 8 + 4) = iVar1;
          iVar3 = iVar3 + 1;
        }
      }
    }
  }
  return;
}



/* 0800f2d0  FUN_0800f2d0 */

void FUN_0800f2d0(void)

{
  *DAT_0800f2d8 = 1;
  return;
}



/* 0800f2dc  FUN_0800f2dc */

int FUN_0800f2dc(void)

{
  return (int)*DAT_0800f2e4;
}



/* 0800f2e8  FUN_0800f2e8 */

void FUN_0800f2e8(void)

{
  *DAT_0800f2fc = 0;
  *DAT_0800f300 = 0xffffffff;
  *DAT_0800f304 = 0;
  return;
}



/* 0800f308  FUN_0800f308 */

void FUN_0800f308(uint param_1)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = (param_1 & 0xffffff) >> 0x10;
  if ((param_1 & 0xff) == *DAT_0800f384) {
    if (*DAT_0800f38c == 0) {
      *(uint *)(DAT_0800f390 + *DAT_0800f38c * 4) = uVar2;
      *DAT_0800f38c = *DAT_0800f38c + 1;
    }
    else {
      bVar1 = false;
      for (iVar3 = 0; iVar3 < *DAT_0800f38c; iVar3 = iVar3 + 1) {
        if (*(uint *)(DAT_0800f390 + iVar3 * 4) == uVar2) {
          bVar1 = true;
          break;
        }
      }
      if (!bVar1) {
        *DAT_0800f388 = 0;
        *(uint *)(DAT_0800f390 + *DAT_0800f38c * 4) = uVar2;
        *DAT_0800f38c = *DAT_0800f38c + 1;
      }
    }
  }
  else {
    *DAT_0800f388 = 0;
    *DAT_0800f38c = 0;
  }
  *DAT_0800f384 = param_1 & 0xff;
  return;
}



/* 0800f394  FUN_0800f394 */

int * FUN_0800f394(int *param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint in_fpscr;
  float fVar9;
  int local_38;
  int local_34;
  ushort local_30;
  ushort local_2e;
  int local_2c;
  ushort local_28;
  ushort local_26;
  
  local_38 = 0;
  local_26 = *(ushort *)(param_2 + 0x38);
  local_28 = *(ushort *)(param_2 + 0x3e);
  uVar6 = (uint)(local_28 >> 1);
  *(ushort *)((int)DAT_0800f5b8 + 6) = local_28;
  piVar1 = DAT_0800f5b8;
  *(ushort *)(DAT_0800f5b8 + 1) = local_26 >> 1;
  *piVar1 = param_1[2];
  uVar8 = (uint)*(ushort *)(param_2 + 0x3a) * (uint)*(ushort *)(param_2 + 0x3c);
  for (uVar7 = 0; uVar7 < uVar8; uVar7 = uVar7 + 1) {
    local_2c = *param_1 + (uint)local_26 * (uint)local_28 * uVar7 * 4;
    if (param_1[1] != 0) {
      local_38 = param_1[1] +
                 (uint)*(ushort *)((int)DAT_0800f5b8 + 6) * (uint)*(ushort *)(DAT_0800f5b8 + 1) *
                 uVar7 * 4;
    }
    FUN_0800bdb0(&local_2c);
    for (iVar4 = 0; iVar4 < (int)(uint)local_28; iVar4 = iVar4 + 1) {
      iVar3 = local_2c + (uint)local_26 * iVar4 * 4;
      FUN_080110ac(param_1[9],iVar3,param_1[4],local_26);
      FUN_0800cd30(iVar3,param_1[9],local_26);
    }
    local_30 = local_28;
    local_2e = (ushort)((int)(uint)local_26 >> 1);
    local_34 = local_2c;
    FUN_0800e370(&local_34);
    iVar4 = param_1[9];
    for (iVar3 = 0; iVar3 < (int)(uint)local_30; iVar3 = iVar3 + 1) {
      iVar5 = local_34 + (uint)local_2e * iVar3 * 8;
      FUN_08011090(iVar4,iVar5,param_1[5],local_2e);
      FUN_0800cd04(iVar5,iVar4,local_2e);
      FUN_0800ccee(param_1[9],iVar5,local_2e);
      iVar5 = *DAT_0800f5b8 + (uint)*(ushort *)((int)DAT_0800f5b8 + 6) * iVar3 * 4;
      if (uVar7 == 0) {
        FUN_08007728(iVar5,(uint)*(ushort *)((int)DAT_0800f5b8 + 6) << 2);
      }
      for (uVar2 = 0; uVar2 < uVar6; uVar2 = uVar2 + 1) {
        *(float *)(iVar5 + uVar2 * 4) =
             *(float *)(param_1[9] + (uVar2 + uVar6) * 4) + *(float *)(iVar5 + uVar2 * 4);
        *(float *)(iVar5 + (uVar2 + uVar6) * 4) =
             *(float *)(param_1[9] + uVar2 * 4) + *(float *)(iVar5 + (uVar2 + uVar6) * 4);
      }
      if (local_38 != 0) {
        iVar5 = local_38 + (uint)*(ushort *)((int)DAT_0800f5b8 + 6) * iVar3 * 4;
        for (uVar2 = 0; uVar2 < uVar6; uVar2 = uVar2 + 1) {
          *(undefined4 *)(iVar5 + uVar2 * 4) = *(undefined4 *)(param_1[9] + (uVar2 + uVar6) * 4);
          *(undefined4 *)(iVar5 + (uVar2 + uVar6) * 4) = *(undefined4 *)(param_1[9] + uVar2 * 4);
        }
      }
    }
  }
  if (1 < uVar8) {
    for (iVar4 = 0; iVar4 < (int)(uint)*(ushort *)(DAT_0800f5b8 + 1); iVar4 = iVar4 + 1) {
      iVar5 = *DAT_0800f5b8 + iVar4 * (uint)*(ushort *)((int)DAT_0800f5b8 + 6) * 4;
      for (iVar3 = 0; iVar3 < (int)(uint)*(ushort *)((int)DAT_0800f5b8 + 6); iVar3 = iVar3 + 1) {
        fVar9 = (float)VectorUnsignedToFloat(uVar8,(byte)(in_fpscr >> 0x16) & 3);
        *(float *)(iVar5 + iVar3 * 4) = *(float *)(iVar5 + iVar3 * 4) / fVar9;
      }
    }
  }
  return DAT_0800f5b8;
}



/* 0800f5bc  FUN_0800f5bc */

undefined8 FUN_0800f5bc(int *param_1,int *param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  float *pfVar6;
  int *piVar7;
  uint in_fpscr;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined4 uVar12;
  
  fVar8 = (float)VectorSignedToFloat((int)(uint)*(ushort *)((int)param_2 + 6) >> 1,
                                     (byte)(in_fpscr >> 0x16) & 3);
  iVar5 = 0;
  for (uVar3 = 0; uVar3 < param_4; uVar3 = uVar3 + 1) {
    pfVar6 = (float *)(param_3 + uVar3 * 0x10);
    fVar9 = *pfVar6;
    fVar10 = pfVar6[1];
    for (uVar4 = 0; uVar4 < (uint)param_1[3]; uVar4 = uVar4 + 1) {
      piVar7 = (int *)(param_1[1] + uVar4 * 8);
      iVar1 = (int)(fVar10 + 0.5 + fVar8) + *piVar7;
      iVar2 = (int)(fVar9 + 0.5) + piVar7[1];
      if ((((iVar1 < (int)(uint)*(ushort *)((int)param_2 + 6)) && (-1 < iVar1)) &&
          (iVar2 < (int)(uint)*(ushort *)(param_2 + 1))) && (-1 < iVar2)) {
        fVar11 = DAT_0800f714;
        if (1.0 < *(float *)(*param_2 + (iVar2 * (uint)*(ushort *)((int)param_2 + 6) + iVar1) * 4))
        {
          fVar11 = (float)FUN_0800a5a8(*(undefined4 *)
                                        (*param_2 +
                                        (iVar2 * (uint)*(ushort *)((int)param_2 + 6) + iVar1) * 4));
        }
        if ((float)param_1[4] < fVar11) {
          fVar11 = (float)param_1[4];
        }
        if (fVar11 < (float)param_1[5]) {
          fVar11 = (float)param_1[5];
        }
        uVar12 = VectorFloatToUnsigned
                           (((fVar11 - (float)param_1[5]) / ((float)param_1[4] - (float)param_1[5]))
                            * DAT_0800f718,3);
        *(char *)(*param_1 + iVar5) = (char)uVar12;
      }
      iVar5 = iVar5 + 1;
    }
  }
  return CONCAT44(param_2,param_1);
}



/* 0800f71c  FUN_0800f71c */

void FUN_0800f71c(float *param_1,float *param_2)

{
  float fVar1;
  
  fVar1 = (float)FUN_0800af1c(*param_2 * *param_2 + param_2[1] * param_2[1] +
                              param_2[2] * param_2[2]);
  *param_1 = fVar1;
  fVar1 = (float)FUN_0800a208(*param_2,param_2[1]);
  param_1[1] = fVar1;
  fVar1 = (float)FUN_0800ad8c(param_2[2] / *param_1);
  param_1[2] = fVar1;
  return;
}



/* 0800f78c  FUN_0800f78c */

void FUN_0800f78c(float *param_1)

{
  FUN_0800af1c(*param_1 * *param_1 + param_1[1] * param_1[1] + param_1[2] * param_1[2]);
  return;
}



/* 0800f7bc  FUN_0800f7bc */

void FUN_0800f7bc(int param_1,int param_2,uint param_3,int param_4)

{
  FUN_08006ac0(DAT_0800f818,param_3 & 0xffff);
  if (param_4 == 0x80) {
    *DAT_0800f820 = DAT_0800f81c;
  }
  else if (param_4 == 0x40) {
    *DAT_0800f820 = DAT_0800f824;
  }
  else if (param_4 == 0x20) {
    *DAT_0800f820 = DAT_0800f828;
  }
  else if (param_4 == 0x10) {
    *DAT_0800f820 = DAT_0800f82c;
  }
  if (param_1 != 0) {
    FUN_080110c8(param_1,param_3);
  }
  if (param_2 != 0) {
    FUN_080110c8(param_2,param_4);
  }
  return;
}



/* 0800f830  FUN_0800f830 */

void FUN_0800f830(undefined4 param_1,uint *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  *DAT_0800f8e0 = 0;
  uVar3 = VectorFloatToUnsigned(param_1,3);
  FUN_080106e0(DAT_0800f8e0,0,uVar3,DAT_0800f8e4);
  FUN_08010770(DAT_0800f8e0);
  if (param_2 != (uint *)0x0) {
    *param_2 = 0;
    for (uVar2 = 0; uVar2 < *DAT_0800f8e0; uVar2 = uVar2 + 1) {
      iVar1 = *(int *)(DAT_0800f8e0[1] + uVar2 * 4);
      if ((int)((uint)*(byte *)(iVar1 + 0x18) << 0x1d) < 0) {
        param_2[*param_2 * 4 + 1] = *(uint *)(iVar1 + 4);
        param_2[*param_2 * 4 + 2] = *(uint *)(iVar1 + 0x1c);
        param_2[*param_2 * 4 + 3] = *(uint *)(iVar1 + 0x24);
        param_2[*param_2 * 4 + 4] = *(uint *)(iVar1 + 0x20);
        *param_2 = *param_2 + 1;
        if (*(uint *)(param_3 + 100) <= *param_2) {
          return;
        }
      }
    }
  }
  return;
}



/* 0800f8e8  FUN_0800f8e8 */

undefined4 FUN_0800f8e8(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f8f4;
  *DAT_0800f8f4 = param_1;
  return *puVar1;
}



/* 0800f8f8  FUN_0800f8f8 */

undefined4 FUN_0800f8f8(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f904;
  *DAT_0800f904 = param_1;
  return *puVar1;
}



/* 0800f908  FUN_0800f908 */

int FUN_0800f908(int param_1)

{
  int *piVar1;
  
  piVar1 = DAT_0800f92c;
  *DAT_0800f92c = param_1;
  if (*piVar1 != *DAT_0800f930) {
    FUN_0800f2e8();
    *DAT_0800f930 = *DAT_0800f92c;
  }
  return *DAT_0800f92c;
}



/* 0800f934  FUN_0800f934 */

undefined4 FUN_0800f934(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f944;
  *DAT_0800f944 = param_1;
  return *puVar1;
}



/* 0800f948  FUN_0800f948 */

undefined4 FUN_0800f948(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f958;
  *DAT_0800f958 = param_1;
  return *puVar1;
}



/* 0800f95c  FUN_0800f95c */

void FUN_0800f95c(float param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0800f9a4;
  if (0.0 <= param_1) {
    uVar1 = FUN_0800a728(0x41200000,param_1 / 20.0);
  }
  *DAT_0800f9a8 = uVar1;
  *DAT_0800f9ac = 1;
  return;
}



/* 0800f9b0  FUN_0800f9b0 */

undefined4 FUN_0800f9b0(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f9bc;
  *DAT_0800f9bc = param_1;
  return *puVar1;
}



/* 0800f9c0  FUN_0800f9c0 */

undefined4 FUN_0800f9c0(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f9cc;
  *DAT_0800f9cc = param_1;
  return *puVar1;
}



/* 0800f9d0  FUN_0800f9d0 */

float FUN_0800f9d0(float param_1)

{
  if ((0x7f800000 - (int)ABS(SQRT(param_1)) < 0) && (-1 < 0x7f800000 - (int)ABS(param_1))) {
    FUN_08007786(1);
  }
  return SQRT(param_1);
}



/* 0800fa10  FUN_0800fa10 */

undefined4 FUN_0800fa10(undefined4 *param_1,float *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  float fVar5;
  float fVar6;
  
  if (param_3 == 1) {
    uVar4 = *param_1;
  }
  else if (param_3 == 2) {
    if (*param_2 - param_2[1] <= 2.0) {
      if (-2.0 <= *param_2 - param_2[1]) {
        fVar5 = (float)FUN_0800cce4(*param_1);
        fVar6 = (float)FUN_0800cce4(param_1[1]);
        if (fVar5 <= fVar6) {
          uVar4 = *param_1;
        }
        else {
          uVar4 = param_1[1];
        }
      }
      else {
        uVar4 = param_1[1];
      }
    }
    else {
      uVar4 = *param_1;
    }
  }
  else {
    for (iVar1 = 0; iVar2 = iVar1, iVar1 < param_3; iVar1 = iVar1 + 1) {
      while (iVar2 = iVar2 + 1, iVar2 < param_3) {
        if (param_2[iVar1] < param_2[iVar2]) {
          uVar4 = param_1[iVar1];
          param_1[iVar1] = param_1[iVar2];
          param_1[iVar2] = uVar4;
          fVar5 = param_2[iVar1];
          param_2[iVar1] = param_2[iVar2];
          param_2[iVar2] = fVar5;
        }
      }
    }
    iVar1 = 1;
    do {
      fVar5 = (float)FUN_0800cce4(param_2[iVar1] - param_2[iVar1 + -1]);
      iVar1 = iVar1 + 1;
      if (2.0 <= fVar5) break;
    } while (iVar1 < param_3);
    if (iVar1 < 3) {
      for (iVar2 = 0; iVar2 < iVar1; iVar2 = iVar2 + 1) {
        *(undefined4 *)(DAT_0800fcbc + iVar2 * 4) = param_1[iVar2];
      }
      uVar4 = FUN_0800fa10(DAT_0800fcbc,param_2,iVar1);
    }
    else {
      for (iVar2 = 0; fVar5 = DAT_0800fcc0, iVar3 = iVar2, iVar2 < iVar1; iVar2 = iVar2 + 1) {
        while (iVar3 = iVar3 + 1, iVar3 < iVar1) {
          if ((float)param_1[iVar2] < (float)param_1[iVar3]) {
            uVar4 = param_1[iVar2];
            param_1[iVar2] = param_1[iVar3];
            param_1[iVar3] = uVar4;
            fVar5 = param_2[iVar2];
            param_2[iVar2] = param_2[iVar3];
            param_2[iVar3] = fVar5;
          }
        }
      }
      iVar2 = 1;
      do {
        fVar6 = (float)FUN_0800cce4((float)param_1[iVar2] - (float)param_1[iVar2 + -1]);
        iVar2 = iVar2 + 1;
        if ((fVar5 <= fVar6) && (1 < iVar2)) break;
      } while (iVar2 < iVar1);
      if (iVar2 == (iVar2 / 2) * 2) {
        uVar4 = FUN_0800fa10(param_1 + iVar2 / 2 + -1,param_2 + iVar2 / 2 + -1,2);
      }
      else {
        uVar4 = param_1[iVar2 / 2];
      }
    }
  }
  return uVar4;
}



/* 0800fcc4  FUN_0800fcc4 */

bool FUN_0800fcc4(float *param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800fe84;
  *(undefined1 *)((int)param_1 + 0x2f) = 0;
  if (((((param_1[2] <= *(float *)(iVar1 + 0x4c)) || (*(float *)(iVar1 + 0x50) <= param_1[2])) ||
       (*param_1 <= *(float *)(iVar1 + 0x54))) ||
      ((*(float *)(iVar1 + 0x58) <= *param_1 || (param_1[5] <= *(float *)(iVar1 + 0x5c))))) ||
     (*(float *)(iVar1 + 0x60) <= param_1[5])) {
    *(undefined1 *)((int)param_1 + 0x2f) = 0x80;
  }
  else {
    if (ABS(param_1[2]) < *(float *)(iVar1 + 0x1c)) {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 4;
    }
    if ((*(float *)(iVar1 + 0x30) <= param_1[5]) || (param_1[5] <= *(float *)(iVar1 + 0x2c))) {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 2;
    }
    if ((((param_1[2] <= *(float *)(iVar1 + 0x3c)) || (*(float *)(iVar1 + 0x40) <= param_1[2])) ||
        (*param_1 <= *(float *)(iVar1 + 0x34))) ||
       (((*(float *)(iVar1 + 0x38) <= *param_1 || (param_1[1] <= *(float *)(iVar1 + 0x48))) ||
        ((ABS(param_1[2]) < *(float *)(iVar1 + 0x44) ||
         ((*(float *)(iVar1 + 0x30) <= param_1[5] || (param_1[5] <= *(float *)(iVar1 + 0x2c)))))))))
    {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 8;
    }
    if (((uint)param_1[3] & 8) != 0) {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 8;
    }
    if (((uint)param_1[3] & 0x10) != 0) {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 8;
    }
    if (((uint)param_1[3] & 8) != 0) {
      *(byte *)((int)param_1 + 0x2f) = *(byte *)((int)param_1 + 0x2f) | 8;
    }
  }
  return (*(byte *)((int)param_1 + 0x2f) | 0x80) != 0;
}



/* 0800fe88  FUN_0800fe88 */

int FUN_0800fe88(uint *param_1)

{
  int iVar1;
  float fVar2;
  
  iVar1 = 0;
  if (*param_1 < 0x21) {
    if (*param_1 < 8) {
      iVar1 = 0x102;
    }
  }
  else {
    iVar1 = 0x101;
  }
  if (((iVar1 == 0) && ((float)param_1[1] < DAT_08010050)) && (0.0 < (float)param_1[1])) {
    iVar1 = 0x103;
  }
  if (iVar1 == 0) {
    if (5.0 <= (float)param_1[2]) {
      if (DAT_08010054 < (float)param_1[2]) {
        iVar1 = 0x105;
      }
    }
    else {
      iVar1 = 0x104;
    }
  }
  if (iVar1 == 0) {
    if (0.0 < (float)param_1[3]) {
      if (DAT_08010058 < (float)param_1[3]) {
        if (5.0 < (float)param_1[3]) {
          iVar1 = 0x108;
        }
      }
      else {
        iVar1 = 0x107;
      }
    }
    else {
      iVar1 = 0x106;
    }
  }
  if ((iVar1 == 0) && (0.0 <= (float)param_1[5])) {
    if ((float)param_1[4] <= 0.0) {
      fVar2 = -(float)param_1[4];
    }
    else {
      fVar2 = (float)param_1[4];
    }
    if (30.0 < fVar2) {
      iVar1 = 0x109;
    }
  }
  if ((iVar1 == 0) && (0.0 <= (float)param_1[5])) {
    if (DAT_08010058 < (float)param_1[5]) {
      if (5.0 < (float)param_1[5]) {
        iVar1 = 0x10b;
      }
    }
    else {
      iVar1 = 0x10a;
    }
  }
  if ((iVar1 == 0) && (0.0 <= (float)param_1[7])) {
    if (0.0 <= (float)param_1[6]) {
      if ((float)param_1[6] < DAT_0801005c) {
        iVar1 = 0x10d;
      }
    }
    else {
      iVar1 = 0x10c;
    }
    if (DAT_08010054 < (float)param_1[6]) {
      iVar1 = 0x10e;
    }
  }
  if ((iVar1 == 0) && (0.0 <= (float)param_1[7])) {
    if (3.5 < (float)param_1[7]) {
      if (6.0 < (float)param_1[7]) {
        iVar1 = 0x110;
      }
    }
    else {
      iVar1 = 0x10f;
    }
  }
  return iVar1;
}



/* 08010060  FUN_08010060 */

char FUN_08010060(float param_1,float param_2,int param_3,char param_4)

{
  float fVar1;
  
  if (0.0 <= param_1) {
    if (param_3 == 0) {
      if (*DAT_080101f4 == '\x02') {
        fVar1 = *DAT_080101f8;
      }
      else {
        fVar1 = DAT_08010200;
        if (*DAT_080101f4 == '\x01') {
          fVar1 = *DAT_080101fc;
        }
      }
      if (param_1 <= fVar1) {
        if (*DAT_080101f4 == '\x01') {
          *DAT_080101f0 = *DAT_080101f0 + param_2;
          if (0.0 < *DAT_080101ec) {
            *DAT_080101ec = *DAT_080101ec - param_2;
          }
          if (*DAT_080101ec < 0.0) {
            *DAT_080101ec = DAT_080101e8;
          }
        }
      }
      else if (*DAT_080101f4 == '\x02') {
        *DAT_080101ec = *DAT_080101ec + param_2;
        if (0.0 < *DAT_080101f0) {
          *DAT_080101f0 = *DAT_080101f0 - param_2;
        }
        if (*DAT_080101f0 < 0.0) {
          *DAT_080101f0 = DAT_080101e8;
        }
      }
      if (*DAT_080101f0 < *DAT_08010204) {
        if (*DAT_08010204 <= *DAT_080101ec) {
          *DAT_080101f0 = DAT_080101e8;
          *DAT_080101ec = DAT_080101e8;
          *DAT_080101f4 = '\x01';
        }
      }
      else {
        *DAT_080101f0 = DAT_080101e8;
        *DAT_080101ec = DAT_080101e8;
        *DAT_080101f4 = '\x02';
      }
    }
    else {
      *DAT_080101ec = DAT_080101e8;
      *DAT_080101f0 = DAT_080101e8;
      *DAT_080101f4 = param_4;
    }
  }
  else {
    *DAT_080101ec = DAT_080101e8;
    *DAT_080101f0 = DAT_080101e8;
    *DAT_080101f4 = '\0';
  }
  return *DAT_080101f4;
}



/* 08010208  FUN_08010208 */

void FUN_08010208(undefined4 param_1,int param_2,uint param_3,int param_4,uint param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint in_fpscr;
  undefined4 uVar7;
  float fVar8;
  uint local_ac;
  undefined1 auStack_a8 [44];
  ushort local_7c;
  undefined1 local_7a;
  undefined1 auStack_78 [48];
  uint local_48;
  
  iVar1 = DAT_08010380;
  local_48 = 0;
  do {
    if (param_3 <= local_48) {
      return;
    }
    iVar3 = *(int *)(param_2 + local_48 * 4);
    if ((iVar3 != 0) && (*(int *)(iVar3 + 4) != -1)) {
      FUN_08007680(auStack_78,iVar3 + 0x1c,0x30);
      FUN_0800b70c(param_1,auStack_a8,iVar3 + 0x1c,iVar3 + 0x60);
      uVar7 = VectorFloatToUnsigned(*(undefined4 *)(iVar1 + 4),3);
      local_7c = (ushort)uVar7;
      iVar5 = 0;
      for (uVar6 = 0; uVar6 < param_5; uVar6 = uVar6 + 1) {
        iVar4 = param_4 + uVar6 * 0x30;
        if ((*(char *)(iVar4 + 0x2e) != '\0') && (*(char *)(iVar4 + 0x2e) != -1)) {
          local_ac = 0;
          iVar2 = FUN_0800b3b0(auStack_a8,iVar4,&local_ac);
          if (iVar2 == 0) {
            fVar8 = (float)VectorUnsignedToFloat(local_ac & 0xffff,(byte)(in_fpscr >> 0x16) & 3);
            in_fpscr = in_fpscr & 0xfffffff | (uint)(fVar8 <= *(float *)(iVar1 + 4)) << 0x1d;
            if ((byte)(in_fpscr >> 0x1d) == 0) {
              *(uint *)(DAT_08010384 + iVar5 * 4) = param_4 + uVar6 * 0x30;
              if (local_7c < (ushort)local_ac) {
                local_7c = (ushort)local_ac;
              }
              *(ushort *)(iVar4 + 0x2c) = (ushort)local_ac;
              *(undefined1 *)(iVar4 + 0x2e) = 0;
              iVar5 = iVar5 + 1;
              goto LAB_080102ea;
            }
          }
          *(undefined2 *)(iVar4 + 0x2c) = 0;
        }
LAB_080102ea:
      }
      local_7a = (undefined1)iVar5;
      if (iVar5 == 0) {
        FUN_080105e4(param_1,iVar3,auStack_a8);
      }
      else {
        FUN_080103e4(param_1,iVar3,auStack_a8,DAT_08010384,iVar5);
      }
      iVar5 = FUN_0800c858(*(undefined4 *)(iVar1 + 0x1c),*(undefined4 *)(iVar1 + 0x20),iVar3);
      if (iVar5 == 1) {
        *(undefined4 *)(iVar3 + 4) = 0xffffffff;
      }
      else {
        if (iVar5 == 2) {
          FUN_08007680(iVar3 + 0x4c,iVar3 + 0x1c,0x14);
        }
        FUN_0800cd80(*(int *)(iVar3 + 0xa8) + 4,auStack_78,1);
      }
    }
    local_48 = local_48 + 1;
  } while( true );
}



/* 08010388  FUN_08010388 */

void FUN_08010388(float param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_4; uVar1 = uVar1 + 1) {
    if (*(float *)(param_2 + uVar1 * 4) == 0.0) {
      *(undefined4 *)(param_2 + uVar1 * 4) = *(undefined4 *)(param_3 + uVar1 * 4);
    }
    else {
      *(float *)(param_2 + uVar1 * 4) =
           *(float *)(param_3 + uVar1 * 4) * (1.0 - param_1) +
           *(float *)(param_2 + uVar1 * 4) * param_1;
    }
  }
  return;
}



/* 080103e4  FUN_080103e4 */

void FUN_080103e4(undefined4 param_1,float *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  float fVar1;
  
  fVar1 = param_2[0x11];
  if ((*(char *)(param_2 + 4) == '\0') && (*param_2 != 0.0)) {
    fVar1 = *param_2;
  }
  param_2[0x18] = param_2[0xe];
  param_2[0x19] = param_2[0xf];
  param_2[0x1a] = param_2[0x10];
  FUN_08007680(param_2 + 7,param_3,0x30);
  FUN_0800c1e0(param_1,param_2,param_4,param_5);
  *(char *)(param_2 + 3) = *(char *)(param_2 + 3) + '\x01';
  if (199 < *(byte *)(param_2 + 3)) {
    *(undefined1 *)(param_2 + 3) = 200;
  }
  *(char *)(param_2 + 4) = *(char *)(param_2 + 4) + '\x01';
  if (199 < *(byte *)(param_2 + 4)) {
    *(undefined1 *)(param_2 + 4) = 200;
  }
  *(undefined1 *)((int)param_2 + 0x11) = 0;
  if (*(byte *)((int)param_2 + 0x12) < *(byte *)(param_2 + 4)) {
    *(undefined1 *)((int)param_2 + 0x12) = *(undefined1 *)(param_2 + 4);
  }
  if (*(float *)(DAT_080104a0 + 0x70) < fVar1) {
    fVar1 = *(float *)(DAT_080104a0 + 0x70);
  }
  param_2[0x11] = fVar1;
  return;
}



/* 080104a4  FUN_080104a4 */

void FUN_080104a4(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_080105b0;
  *DAT_080105b0 = 0;
  puVar1[1] = 10;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined4 *)(puVar1 + 4) = DAT_080105b4;
  *(undefined4 *)(puVar1 + 8) = 0x40000000;
  *(undefined4 *)(puVar1 + 0xc) = DAT_080105b8;
  *(undefined4 *)(puVar1 + 0x10) = 0x40600000;
  *(undefined4 *)(puVar1 + 0x14) = 0x40c00000;
  *(undefined4 *)(puVar1 + 0x18) = 0x3f800000;
  *(undefined4 *)(puVar1 + 0x1c) = 0x3fc00000;
  *(undefined4 *)(puVar1 + 0x20) = 0x3f000000;
  *(undefined4 *)(puVar1 + 0x24) = DAT_080105b8;
  *(undefined4 *)(puVar1 + 0x28) = 0x40800000;
  *(undefined4 *)(puVar1 + 0x2c) = DAT_080105bc;
  *(undefined4 *)(puVar1 + 0x30) = DAT_080105c0;
  *(undefined4 *)(puVar1 + 0x34) = 0x40a00000;
  *(undefined4 *)(puVar1 + 0x38) = DAT_080105c4;
  *(undefined4 *)(puVar1 + 0x3c) = DAT_080105c8;
  *(undefined4 *)(puVar1 + 0x40) = 0xbf000000;
  *(undefined4 *)(puVar1 + 0x44) = 0x3fc00000;
  *(undefined4 *)(puVar1 + 0x48) = 0x41800000;
  *(undefined4 *)(puVar1 + 0x4c) = DAT_080105cc;
  *(undefined4 *)(puVar1 + 0x50) = 0x3fc00000;
  *(undefined4 *)(puVar1 + 0x54) = 0x3f800000;
  *(undefined4 *)(puVar1 + 0x58) = DAT_080105d0;
  *(undefined4 *)(puVar1 + 0x5c) = DAT_080105d4;
  *(undefined4 *)(puVar1 + 0x60) = DAT_080105d8;
  *(undefined4 *)(puVar1 + 100) = 0x3f000000;
  *(undefined4 *)(puVar1 + 0x68) = 0x3f000000;
  *(undefined4 *)(puVar1 + 0x6c) = 0x40400000;
  *(undefined4 *)(puVar1 + 0x70) = 0x40c00000;
  *(undefined4 *)(puVar1 + 0x74) = DAT_080105dc;
  *(undefined4 *)(puVar1 + 0x78) = 0x40c00000;
  FUN_08007728(DAT_080105e0,0x6758);
  return;
}



/* 080105e4  FUN_080105e4 */

void FUN_080105e4(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  
  iVar1 = DAT_080106dc;
  fVar2 = param_1[0x11];
  if (*(char *)((int)param_1 + 0x11) == '\0') {
    *param_1 = fVar2;
  }
  param_1[0x18] = param_1[0x18] / 2.0;
  param_1[0x19] = param_1[0x19] / 2.0;
  param_1[0x1a] = param_1[0x1a] / 2.0;
  *(char *)((int)param_1 + 0xd) = *(char *)((int)param_1 + 0xd) + '\x01';
  if (199 < *(byte *)((int)param_1 + 0xd)) {
    *(undefined1 *)((int)param_1 + 0xd) = 200;
  }
  *(char *)((int)param_1 + 0x11) = *(char *)((int)param_1 + 0x11) + '\x01';
  if (199 < *(byte *)((int)param_1 + 0x11)) {
    *(undefined1 *)((int)param_1 + 0x11) = 200;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  if (*(byte *)((int)param_1 + 0x13) < *(byte *)((int)param_1 + 0x11)) {
    *(undefined1 *)((int)param_1 + 0x13) = *(undefined1 *)((int)param_1 + 0x11);
  }
  FUN_08007680(param_1 + 7,param_2,0x30);
  fVar3 = (float)FUN_0800c198(*(undefined4 *)(param_2 + 4),param_1[8],param_1 + 0x24);
  param_1[8] = fVar3;
  fVar3 = (float)FUN_0800c198(*(undefined4 *)(param_2 + 8),param_1[9],param_1 + 0x27);
  param_1[9] = fVar3;
  fVar2 = fVar2 + 1.0;
  if (*(float *)(iVar1 + 0x70) < fVar2) {
    fVar2 = *(float *)(iVar1 + 0x70);
  }
  param_1[0x11] = fVar2;
  return;
}



/* 080106e0  FUN_080106e0 */

void FUN_080106e0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,code *param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)FUN_08010c98(param_2,param_3);
  if (puVar1 == (undefined4 *)0x0) {
    *param_1 = 0;
    param_1[1] = 0;
  }
  else {
    uVar2 = (*param_4)(puVar1 + 6,0x20);
    puVar1[1] = uVar2;
    uVar2 = FUN_0800bad4(puVar1 + 0x146,puVar1 + 6,puVar1[1]);
    puVar1[2] = uVar2;
    FUN_08010208(*puVar1,puVar1 + 0x576,puVar1[3],puVar1 + 0x146,puVar1[2]);
    FUN_0800ba4c(puVar1,puVar1 + 0x146,puVar1[2]);
    uVar2 = FUN_08010be4(puVar1 + 0x576,puVar1 + 0x2c6,0x10);
    puVar1[3] = uVar2;
    *param_1 = puVar1[3];
    param_1[1] = puVar1 + 0x576;
    *DAT_0801076c = (int)puVar1;
  }
  return;
}



/* 08010770  FUN_08010770 */

void FUN_08010770(uint *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  
  iVar1 = FUN_0800d378();
  iVar2 = FUN_0800d4d8();
  uVar7 = 0;
  for (uVar3 = 0; uVar3 < *param_1; uVar3 = uVar3 + 1) {
    iVar4 = *(int *)(param_1[1] + uVar3 * 4);
    if (((int)((uint)*(byte *)(iVar4 + 0x18) << 0x1f) < 0) && (*(int *)(iVar4 + 4) != -1)) {
      uVar7 = uVar7 + 1;
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar4 = *(int *)(param_1[1] + uVar3 * 4);
    uVar6 = uVar3;
    while (uVar6 = uVar6 + 1, uVar6 < uVar7) {
      iVar5 = *(int *)(param_1[1] + uVar6 * 4);
      if (*(float *)(iVar5 + 0x1c) < *(float *)(iVar4 + 0x1c)) {
        *(int *)(param_1[1] + uVar6 * 4) = iVar4;
        *(int *)(param_1[1] + uVar3 * 4) = iVar5;
        iVar4 = iVar5;
      }
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar4 = *(int *)(param_1[1] + uVar3 * 4);
    if ((-1 < (int)((uint)*(byte *)(iVar4 + 0x18) << 0x1a)) &&
       (*(float *)(iVar4 + 0x4c) < DAT_08010bcc)) {
      fVar8 = -*(float *)(iVar4 + 0x4c) / *(float *)(iVar4 + 0x24);
      if ((DAT_08010bd0 <= *(float *)(iVar4 + 0x20)) || (6.5 <= fVar8)) {
        if ((25.0 <= *(float *)(iVar4 + 0x20)) || (5.0 <= fVar8)) {
          if ((*(float *)(iVar4 + 0x20) < DAT_08010bd4) && (fVar8 < 4.0)) {
            *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xdf) + 0x20;
          }
        }
        else {
          *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xdf) + 0x20;
        }
      }
      else {
        *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xdf) + 0x20;
      }
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar4 = *(int *)(param_1[1] + uVar3 * 4);
    if (-1 < (int)((uint)*(byte *)(iVar4 + 0x18) << 0x1a)) {
      if ((int)((uint)*(byte *)(iVar4 + 0x18) << 0x1b) < 0) {
        fVar8 = 20.0;
        if (ABS(*(float *)(iVar1 + 0x44) + *(float *)(iVar4 + 0x24)) < 0.5) {
          fVar8 = 40.0;
        }
        if (*(float *)(iVar4 + 0x1c) < *(float *)(iVar4 + 0x4c) - fVar8) {
          *(byte *)(iVar4 + 0x18) = *(byte *)(iVar4 + 0x18) & 0xef;
        }
      }
      else if ((DAT_08010bd8 < *(float *)(iVar4 + 0x1c)) && (0.0 <= *(float *)(iVar1 + 0x44))) {
        fVar9 = ABS(*(float *)(iVar1 + 0x44) + *(float *)(iVar4 + 0x24));
        fVar8 = (*(float *)(iVar4 + 0x20) - *(float *)(iVar2 + 0xc)) * fVar9;
        if ((*(float *)(iVar4 + 0x4c) <= DAT_08010bdc) || (0.5 <= fVar9)) {
          if (((DAT_08010be0 < *(float *)(iVar4 + 0x4c)) && (fVar8 < 15.0)) &&
             (*(float *)(iVar4 + 0x20) - *(float *)(iVar2 + 0xc) < 4.0)) {
            *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xef) + 0x10;
          }
          if ((DAT_08010bdc < *(float *)(iVar4 + 0x4c)) && (fVar8 < 10.0)) {
            *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xef) + 0x10;
          }
        }
        else {
          *(byte *)(iVar4 + 0x18) = (*(byte *)(iVar4 + 0x18) & 0xef) + 0x10;
        }
      }
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar1 = *(int *)(param_1[1] + uVar3 * 4);
    if (((-1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1d)) &&
        (-1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1a))) &&
       ((-1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1b) && (*(float *)(iVar1 + 0x24) < -1.0)))) {
      if ((int)((uint)*(byte *)(iVar1 + 0x18) << 0x1c) < 0) {
        if ((15.0 < *(float *)(iVar1 + 0x1c)) &&
           (*(byte *)(iVar1 + 0x18) =
                 *(byte *)(iVar1 + 0x18) & 0xf7 |
                 (byte)((((int)(uint)*(byte *)(iVar1 + 0x18) >> 3) + 1U & 1) << 3),
           10 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1c) >> 0x1f)) {
          *(byte *)(iVar1 + 0x18) = *(byte *)(iVar1 + 0x18) & 0xf7;
          *(byte *)(iVar1 + 0x18) = (*(byte *)(iVar1 + 0x18) & 0xfb) + 4;
        }
      }
      else {
        *(byte *)(iVar1 + 0x18) = (*(byte *)(iVar1 + 0x18) & 0xfb) + 4;
      }
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar1 = *(int *)(param_1[1] + uVar3 * 4);
    if ((((-1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1a)) &&
         (-1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1b))) &&
        ((int)((uint)*(byte *)(iVar1 + 0x18) << 0x1d) < 0)) &&
       (uVar6 = uVar3, -1 < (int)((uint)*(byte *)(iVar1 + 0x18) << 0x1c))) {
      while (uVar6 = uVar6 + 1, uVar6 < uVar7) {
        iVar2 = *(int *)(param_1[1] + uVar6 * 4);
        if (((-1 < (int)((uint)*(byte *)(iVar2 + 0x18) << 0x1a)) &&
            (-1 < (int)((uint)*(byte *)(iVar2 + 0x18) << 0x1b))) &&
           (((int)((uint)*(byte *)(iVar2 + 0x18) << 0x1d) < 0 &&
            ((ABS(*(float *)(iVar1 + 0x24) - *(float *)(iVar2 + 0x24)) < 1.0 &&
             (*(float *)(iVar2 + 0x1c) - *(float *)(iVar1 + 0x1c) < 15.0)))))) {
          *(byte *)(iVar2 + 0x18) = (*(byte *)(iVar2 + 0x18) & 0xf7) + 8;
        }
      }
    }
  }
  for (uVar3 = 0; uVar3 < uVar7; uVar3 = uVar3 + 1) {
    iVar1 = *(int *)(param_1[1] + uVar3 * 4);
    if (((int)((uint)*(byte *)(iVar1 + 0x18) << 0x1d) < 0) &&
       ((int)((uint)*(byte *)(iVar1 + 0x18) << 0x1c) < 0)) {
      *(byte *)(iVar1 + 0x18) = *(byte *)(iVar1 + 0x18) & 0xfb;
    }
  }
  return;
}



/* 08010be4  FUN_08010be4 */

int FUN_08010be4(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1) {
    iVar2 = iVar3;
    if ((*(int *)(param_2 + uVar1 * 0xac + 4) != -1) &&
       ((int)((uint)*(byte *)(param_2 + uVar1 * 0xac + 0x18) << 0x1f) < 0)) {
      iVar2 = iVar3 + 1;
      *(uint *)(param_1 + iVar3 * 4) = param_2 + uVar1 * 0xac;
    }
    iVar3 = iVar2;
  }
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1) {
    iVar2 = iVar3;
    if ((*(int *)(param_2 + uVar1 * 0xac + 4) == -1) &&
       (*(char *)(param_2 + uVar1 * 0xac + 0x18) < '\0')) {
      iVar2 = iVar3 + 1;
      *(uint *)(param_1 + iVar3 * 4) = param_2 + uVar1 * 0xac;
    }
    iVar3 = iVar2;
  }
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1) {
    iVar2 = iVar3;
    if ((*(int *)(param_2 + uVar1 * 0xac + 4) != -1) &&
       (-1 < (int)((uint)*(byte *)(param_2 + uVar1 * 0xac + 0x18) << 0x1f))) {
      iVar2 = iVar3 + 1;
      *(uint *)(param_1 + iVar3 * 4) = param_2 + uVar1 * 0xac;
    }
    iVar3 = iVar2;
  }
  return iVar3;
}



/* 08010c98  FUN_08010c98 */

float * FUN_08010c98(int param_1,undefined4 param_2)

{
  bool bVar1;
  float *pfVar2;
  uint uVar3;
  float *pfVar4;
  uint in_fpscr;
  float fVar5;
  
  pfVar2 = DAT_08010d48;
  bVar1 = false;
  while ((pfVar4 = (float *)0x0, !bVar1 &&
         (pfVar4 = DAT_08010d48, DAT_08010d48[4] != (float)(param_1 + 1)))) {
    bVar1 = true;
  }
  if (pfVar4 == (float *)0x0) {
    bVar1 = false;
    while (!bVar1) {
      if (DAT_08010d48[4] == 0.0) {
        FUN_0800d904(DAT_08010d48,param_1);
        pfVar4 = pfVar2;
        break;
      }
      bVar1 = true;
    }
  }
  if (pfVar4 != (float *)0x0) {
    fVar5 = (float)VectorUnsignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
    *pfVar4 = fVar5 * DAT_08010d4c;
    for (uVar3 = 0; uVar3 < 0x10; uVar3 = uVar3 + 1) {
      *(byte *)(pfVar4 + uVar3 * 0x2b + 0x2cc) = *(byte *)(pfVar4 + uVar3 * 0x2b + 0x2cc) & 0x7f;
    }
  }
  return pfVar4;
}



/* 08010d50  FUN_08010d50 */

void FUN_08010d50(undefined1 param_1)

{
  undefined4 *puVar1;
  undefined4 local_20;
  undefined4 local_1c;
  
  puVar1 = DAT_08010e28;
  local_1c = 0xd;
  local_20 = 10;
  *(undefined1 *)((int)DAT_08010e28 + 5) = param_1;
  (*(code *)*puVar1)((int)puVar1 + 5,1);
  if (*(char *)((int)puVar1 + 0x10e) == '\0') {
    if (((*(char *)(puVar1 + 0x42) == '\0') &&
        (*(char *)((int)puVar1 + 5) != *(char *)((int)puVar1 + 0x10a))) &&
       (*(char *)((int)puVar1 + 5) != *(char *)((int)puVar1 + 0x10b))) {
      *(undefined2 *)((int)puVar1 + 6) = 0;
      *(undefined1 *)((int)puVar1 + *(ushort *)((int)puVar1 + 6) + 8) =
           *(undefined1 *)((int)puVar1 + 5);
      *(undefined1 *)((int)puVar1 + 0x10e) = 2;
    }
  }
  else if (*(char *)((int)puVar1 + 0x10e) == '\x02') {
    if ((*(char *)((int)puVar1 + 5) == '\b') || (*(char *)((int)puVar1 + 5) == '\x7f')) {
      *(undefined1 *)((int)puVar1 + *(ushort *)((int)puVar1 + 6) + 8) = 0;
      if (*(short *)((int)puVar1 + 6) != 0) {
        *(short *)((int)puVar1 + 6) = *(short *)((int)puVar1 + 6) + -1;
      }
    }
    else {
      *(short *)((int)puVar1 + 6) = *(short *)((int)puVar1 + 6) + 1;
      if (0xfe < *(ushort *)((int)puVar1 + 6)) {
        *(undefined2 *)((int)puVar1 + 6) = 0;
      }
      *(undefined1 *)((int)puVar1 + *(ushort *)((int)puVar1 + 6) + 8) =
           *(undefined1 *)((int)puVar1 + 5);
    }
    if (*(char *)((int)puVar1 + 5) == *(char *)((int)puVar1 + 0x10a)) {
      if (*(char *)((int)puVar1 + 5) == '\r') {
        (*(code *)*puVar1)(&local_20,1);
      }
      else if (*(char *)((int)puVar1 + 5) == '\n') {
        (*(code *)*puVar1)(&local_1c,1);
      }
      *(undefined1 *)((int)puVar1 + 0x10e) = 3;
    }
  }
  return;
}



/* 08010e2c  FUN_08010e2c */

void FUN_08010e2c(undefined1 param_1)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    iVar1 = DAT_08010ed0 + uVar2 * 0x110;
    *(undefined1 *)(iVar1 + 5) = param_1;
    if (*(char *)(iVar1 + 0x10e) == '\0') {
      if ((*(char *)(iVar1 + 0x108) != '\0') && (*(char *)(iVar1 + 5) == *(char *)(iVar1 + 0x108)))
      {
        *(undefined2 *)(iVar1 + 6) = 0;
        *(undefined1 *)(iVar1 + 8 + (uint)*(ushort *)(iVar1 + 6)) = *(undefined1 *)(iVar1 + 5);
        *(undefined1 *)(iVar1 + 0x10e) = 1;
      }
    }
    else if (*(char *)(iVar1 + 0x10e) == '\x01') {
      *(short *)(iVar1 + 6) = *(short *)(iVar1 + 6) + 1;
      if (0xfe < *(ushort *)(iVar1 + 6)) {
        *(undefined2 *)(iVar1 + 6) = 0;
      }
      *(undefined1 *)(iVar1 + 8 + (uint)*(ushort *)(iVar1 + 6)) = *(undefined1 *)(iVar1 + 5);
      if ((*(char *)(iVar1 + *(ushort *)(iVar1 + 6) + 7) == *(char *)(iVar1 + 0x10a)) &&
         (*(char *)(iVar1 + 8 + (uint)*(ushort *)(iVar1 + 6)) == *(char *)(iVar1 + 0x10b))) {
        *(undefined1 *)(iVar1 + 0x10e) = 3;
      }
    }
  }
  return;
}



/* 08010ed4  FUN_08010ed4 */

void FUN_08010ed4(undefined1 param_1)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_08010eec;
  *DAT_08010eec = param_1;
  FUN_08010e2c(*puVar1);
  FUN_08010d50(*DAT_08010eec);
  return;
}



/* 08010ef0  FUN_08010ef0 */

char FUN_08010ef0(float param_1,float param_2,int param_3,char param_4)

{
  if (param_3 == 1) {
    *DAT_08011064 = -1.0;
    *DAT_08011068 = param_4;
    *DAT_0801106c = 0;
  }
  else if (*DAT_08011068 == '\x01') {
    if (*DAT_08011064 <= 0.0) {
      if (*DAT_08011078 < param_1) {
        *DAT_08011064 = param_2;
      }
    }
    else if (param_1 <= *DAT_08011070) {
      if (*DAT_08011074 < *DAT_0801106c) {
        *DAT_08011064 = -1.0;
        *DAT_0801106c = 0;
      }
      else {
        *DAT_08011064 = *DAT_08011064 + param_2;
      }
    }
    else {
      *DAT_08011064 = *DAT_08011064 + param_2;
    }
    if (*DAT_0801107c < *DAT_08011064) {
      *DAT_08011068 = '\x02';
      *DAT_08011064 = -1.0;
      *DAT_0801106c = 0;
    }
  }
  else if (*DAT_08011068 == '\x02') {
    if (*DAT_08011064 <= 0.0) {
      if (param_1 < *DAT_08011088) {
        *DAT_08011064 = param_2;
      }
    }
    else if (*DAT_08011080 <= param_1) {
      if (*DAT_08011084 < *DAT_0801106c) {
        *DAT_08011064 = -1.0;
        *DAT_0801106c = 0;
      }
      else {
        *DAT_08011064 = *DAT_08011064 + param_2;
      }
    }
    else {
      *DAT_08011064 = *DAT_08011064 + param_2;
    }
    if (*DAT_0801108c < *DAT_08011064) {
      *DAT_08011068 = '\x01';
      *DAT_08011064 = -1.0;
      *DAT_0801106c = 0;
    }
  }
  return *DAT_08011068;
}



/* 08011090  FUN_08011090 */

void FUN_08011090(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_08005590(param_2,param_3,param_1,param_4);
  return;
}



/* 080110ac  FUN_080110ac */

void FUN_080110ac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_0800537c(param_3,param_2,param_1,param_4);
  return;
}



/* 080110c8  FUN_080110c8 */

void FUN_080110c8(undefined4 param_1,undefined4 param_2)

{
  FUN_080110e0(param_1,param_2,DAT_080110dc,0);
  return;
}



/* 080110e0  FUN_080110e0 */

void FUN_080110e0(undefined4 *param_1,int param_2,float *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint in_fpscr;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  if (param_2 == 1) {
    *param_1 = 0x3f800000;
  }
  else if (1 < param_2) {
    fVar4 = (float)VectorSignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
    fVar5 = (float)VectorSignedToFloat(param_3[3],(byte)(in_fpscr >> 0x16) & 3);
    fVar4 = DAT_080111f0 / ((fVar4 - 1.0) + fVar5 * 2.0);
    iVar1 = param_2 >> 1;
    iVar2 = iVar1;
    if (param_2 % 2 == 1) {
      iVar2 = iVar1 + 1;
    }
    for (iVar3 = 0; iVar3 < iVar2; iVar3 = iVar3 + 1) {
      fVar5 = (float)VectorSignedToFloat((int)param_3[3] + iVar3,(byte)(in_fpscr >> 0x16) & 3);
      fVar5 = (float)FUN_0800a458(fVar5 * fVar4);
      fVar8 = *param_3;
      fVar6 = param_3[1];
      fVar7 = (float)VectorSignedToFloat((int)param_3[3] + iVar3,(byte)(in_fpscr >> 0x16) & 3);
      fVar7 = (float)FUN_0800a458(fVar7 * 2.0 * fVar4);
      param_1[iVar3] = (fVar8 - fVar6 * fVar5) + param_3[2] * fVar7;
    }
    if (param_4 == 0) {
      for (iVar3 = 0; iVar3 < iVar1; iVar3 = iVar3 + 1) {
        param_1[iVar2 + iVar3] = param_1[(iVar1 + -1) - iVar3];
      }
    }
  }
  return;
}



/* 080111f8  FUN_080111f8 */

uint FUN_080111f8(uint param_1,uint param_2)

{
  uint extraout_r1;
  uint uVar1;
  bool bVar2;
  
  uVar1 = (param_2 & 0x7fffffff) + 0xc8000000;
  bVar2 = uVar1 == 0x100000;
  if (0xfffff < uVar1) {
    bVar2 = uVar1 == 0xff00000;
  }
  if ((0xfffff >= uVar1 || 0xff00000 < uVar1) || bVar2) {
    if (0xfffff < (int)uVar1) {
      if (0xffdfffff < param_2 << 1) {
        FUN_080118c0(param_1);
        param_2 = extraout_r1;
      }
      return (param_2 >> 0x17 | 0xff) << 0x17;
    }
    return param_2 & 0x80000000;
  }
  bVar2 = (param_1 & 0x10000000) != 0;
  uVar1 = (param_2 & 0x80000000 | uVar1 * 8) + (param_1 >> 0x1d) + (uint)bVar2;
  if ((param_1 & 0xfffffff) == 0) {
    if (bVar2) {
      uVar1 = uVar1 & 0xfffffffe;
    }
    return uVar1;
  }
  return uVar1;
}



/* 0801125c  FUN_0801125c */

/* WARNING: Control flow encountered bad instruction data */

ulonglong FUN_0801125c(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  byte bVar13;
  
  if ((int)(param_2 ^ param_4) < 0) {
    param_4 = param_4 ^ 0x80000000;
    bVar11 = param_3 <= param_1;
    uVar6 = param_1 - param_3;
    if (param_2 <= param_4 && (uint)bVar11 <= param_2 - param_4) {
      bVar12 = CARRY4(param_3,uVar6);
      param_3 = param_3 + uVar6;
      uVar7 = (param_2 - param_4) - (uint)!bVar11 ^ 0x80000000;
      param_4 = param_4 + uVar7 + bVar12;
      bVar11 = param_1 < uVar6;
      param_1 = param_1 - uVar6;
      param_2 = (param_2 - uVar7) - (uint)bVar11;
    }
    uVar7 = param_2 >> 0x14;
    uVar6 = uVar7 - (param_4 >> 0x14);
    if ((DAT_08011ba4 & param_4 << 1) == 0 || DAT_08011ba4 == uVar7 << 0x15) {
      if (DAT_08011ba4 != uVar7 << 0x15) {
        if ((param_2 & DAT_08011ba4 >> 1) == 0) {
          param_2 = 0;
          param_1 = 0;
        }
        return CONCAT44(param_2,param_1);
      }
      FUN_080118c0();
      do {
        software_interrupt(0x40);
      } while( true );
    }
    uVar5 = -param_3;
    uVar1 = param_2 & ~(uVar7 << 0x14);
    iVar8 = ((int)DAT_08011ba4 >> 1) - (param_4 & ~((int)DAT_08011ba4 >> 1));
    if (param_3 != 0) {
      iVar8 = iVar8 + -1;
    }
    if (uVar6 < 0x21) {
      uVar2 = uVar5 >> (uVar6 & 0xff);
      uVar9 = param_1 + uVar2;
      uVar1 = uVar1 + (iVar8 >> (uVar6 & 0xff)) + (uint)CARRY4(param_1,uVar2);
      uVar10 = iVar8 << (0x20 - uVar6 & 0xff);
      uVar2 = uVar9 + uVar10;
      bVar11 = CARRY4(uVar1,(uint)CARRY4(uVar9,uVar10));
      iVar8 = uVar1 + CARRY4(uVar9,uVar10);
      uVar6 = 0x20 - uVar6;
    }
    else {
      uVar5 = (uint)(param_3 * -2 != 0) | (iVar8 * 2 + (uint)CARRY4(uVar5,uVar5)) * 2;
      uVar6 = uVar6 - 0x20;
      if (0x1d < uVar6) {
        return CONCAT44(uVar1 + uVar7 * 0x100000,param_1);
      }
      uVar9 = iVar8 >> (uVar6 & 0xff);
      uVar2 = param_1 + uVar9;
      bVar11 = uVar1 != 0 || CARRY4(uVar1 - 1,(uint)CARRY4(param_1,uVar9));
      iVar8 = (uVar1 - 1) + (uint)CARRY4(param_1,uVar9);
      uVar6 = 0x1e - uVar6;
    }
    if (-1 < iVar8) {
      iVar4 = uVar5 << (uVar6 & 0xff);
      iVar8 = iVar8 + uVar7 * 0x100000;
      if (-1 < iVar4) {
        return CONCAT44(iVar8,uVar2);
      }
      uVar2 = uVar2 + 1;
      if (uVar2 != 0 && iVar4 != -0x80000000) {
        return CONCAT44(iVar8,uVar2);
      }
      if (uVar2 == 0) {
        iVar8 = iVar8 + 1;
        uVar2 = 0;
      }
      else {
        uVar2 = uVar2 & 0xfffffffe;
      }
      return CONCAT44(iVar8,uVar2);
    }
    uVar1 = uVar6 + 1 & 0xff;
    bVar11 = uVar1 == 0 && bVar11 || uVar1 != 0 && (uVar5 << uVar1 - 1 & 0x80000000) != 0;
    uVar9 = uVar2 * 2 + (uint)bVar11;
    uVar6 = iVar8 * 2 + (uint)(CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)bVar11));
    uVar2 = uVar6 + uVar7 * 0x200000;
    bVar11 = (uVar2 >> 0x14 & 1) != 0;
    if (bVar11 && uVar2 >> 0x15 != 0) {
      uVar2 = -((int)(uVar5 << uVar1) >> 0x1f);
      uVar10 = uVar9 + uVar2;
      bVar11 = uVar10 == 0;
      iVar8 = uVar6 + uVar7 * 0x100000;
      if (!CARRY4(uVar9,uVar2)) {
        bVar11 = uVar5 << uVar1 == -0x80000000;
      }
      if (!bVar11) {
        return CONCAT44(iVar8,uVar10);
      }
      if (uVar10 == 0) {
        iVar8 = iVar8 + 1;
        uVar10 = 0;
      }
      else {
        uVar10 = uVar10 & 0xfffffffe;
      }
      return CONCAT44(iVar8,uVar10);
    }
    if (!bVar11) {
      iVar8 = uVar6 + 0x200000;
      if (iVar8 == 0) {
        uVar6 = uVar9 << LZCOUNT(uVar9);
        if (uVar6 == 0) {
          return (ulonglong)uVar9;
        }
        iVar4 = ((uVar7 & 0xfffff7ff) - LZCOUNT(uVar9)) + -0x17;
        iVar8 = uVar6 << 0x15;
        uVar6 = uVar6 >> 0xb;
      }
      else {
        uVar5 = LZCOUNT(iVar8) - 0xb;
        iVar4 = ((uVar7 & 0xfffff7ff) - uVar5) + -2;
        uVar6 = iVar8 << (uVar5 & 0xff) | uVar9 >> (0x20 - uVar5 & 0xff);
        iVar8 = uVar9 << (uVar5 & 0xff);
      }
      iVar3 = uVar6 + (param_2 & 0x80000000) + iVar4 * 0x100000;
      if (-1 < iVar4) {
        return CONCAT44(iVar3,iVar8);
      }
      return (ulonglong)(iVar3 + 0x60000000U & 0x80000000) << 0x20;
    }
    uVar7 = ((int)uVar6 >> 1) + uVar7 * 0x100000;
    uVar6 = (uint)((uVar6 & 1) != 0) << 0x1f | uVar9 >> 1;
    if (uVar7 * 2 == 0 && uVar6 == 0) {
      return (ulonglong)uVar6;
    }
    if (0x1fffff < uVar7 * 2) {
      return CONCAT44(uVar7,uVar6);
    }
    return (ulonglong)(uVar7 & 0x80000000) << 0x20;
  }
  uVar6 = param_1 - param_3;
  iVar8 = (param_2 - param_4) - (uint)(param_3 > param_1);
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    bVar11 = CARRY4(param_3,uVar6);
    param_3 = param_3 + uVar6;
    param_4 = param_4 + iVar8 + (uint)bVar11;
    bVar11 = param_1 < uVar6;
    param_1 = param_1 - uVar6;
    param_2 = (param_2 - iVar8) - (uint)bVar11;
  }
  uVar7 = param_2 >> 0x14;
  uVar6 = uVar7 - (param_4 >> 0x14);
  if ((DAT_080113a8 & param_4 << 1) == 0 || DAT_080113a8 == uVar7 << 0x15) {
    if (DAT_080113a8 != uVar7 << 0x15) {
      if ((param_2 & DAT_080113a8 >> 1) == 0) {
        param_2 = param_2 & 0x80000000;
        param_1 = 0;
      }
      return CONCAT44(param_2,param_1);
    }
    FUN_080118c0();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  param_2 = param_2 & ~(uVar7 << 0x14);
  uVar5 = param_4 & ~DAT_080113a8 | 0x100000;
  if (uVar6 < 0x21) {
    uVar9 = param_3 >> (uVar6 & 0xff);
    uVar1 = param_1 + uVar9;
    uVar10 = uVar5 << (0x20 - uVar6 & 0xff);
    uVar2 = uVar1 + uVar10;
    param_2 = param_2 + (uVar5 >> (uVar6 & 0xff)) + (uint)CARRY4(param_1,uVar9) +
              (uint)CARRY4(uVar1,uVar10);
    uVar6 = 0x20 - uVar6;
    if (param_2 < 0x100000) {
      param_2 = param_2 + uVar7 * 0x100000;
      goto LAB_080112d8;
    }
LAB_0801133a:
    bVar13 = (byte)uVar2 & 1;
    uVar5 = (uint)((param_2 + 0x100000 & 1) != 0) << 0x1f | uVar2 >> 1;
    param_2 = (param_2 + 0x100000 >> 1) + uVar7 * 0x100000;
    if ((uVar2 & 1) == 0) {
LAB_08011368:
      if (param_2 * 2 < 0xffe00000) {
        return CONCAT44(param_2,uVar5);
      }
      goto LAB_0801195c;
    }
    bVar11 = CARRY4(uVar5,(uint)bVar13);
    uVar5 = uVar5 + bVar13;
    uVar7 = uVar5;
    if (!bVar11) {
      uVar7 = param_3 << (uVar6 & 0xff);
    }
    if (uVar7 != 0) goto LAB_08011368;
  }
  else {
    param_3 = uVar5 * 2 + (uint)(param_3 != 0);
    uVar1 = uVar6 - 0x20;
    uVar6 = 0x1f - uVar1;
    if (uVar1 < 0x20) {
      uVar5 = uVar5 >> (uVar1 & 0xff);
      uVar2 = param_1 + uVar5;
    }
    else {
      uVar6 = 0;
      uVar2 = param_1;
    }
    param_2 = param_2 + uVar7 * 0x100000 + (uint)(uVar1 < 0x20 && CARRY4(param_1,uVar5));
    if (uVar7 != param_2 >> 0x14) {
      param_2 = param_2 + uVar7 * -0x100000;
      goto LAB_0801133a;
    }
LAB_080112d8:
    param_3 = param_3 << (uVar6 & 0xff);
    if (-1 < (int)param_3) {
      return CONCAT44(param_2,uVar2);
    }
    uVar5 = uVar2 + 1;
    uVar6 = uVar5;
    if (uVar2 != 0xffffffff) {
      uVar6 = param_3 & 0x7fffffff;
    }
    if (uVar6 != 0) {
      return CONCAT44(param_2,uVar5);
    }
  }
  if (uVar5 == 0) {
    param_2 = param_2 + 1;
    uVar5 = 0;
  }
  else {
    uVar5 = uVar5 & 0xfffffffe;
  }
  if (param_2 << 1 < 0xffe00000) {
    return CONCAT44(param_2,uVar5);
  }
LAB_0801195c:
  return (ulonglong)((uint)((int)(param_2 + 0xa0000000) < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 080113c4  FUN_080113c4 */

longlong FUN_080113c4(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  uint unaff_lr;
  uint uVar12;
  bool bVar13;
  
  if ((DAT_0801166c & ~(param_2 >> 4)) == 0 || (DAT_0801166c & ~(param_4 >> 4)) == 0) {
    FUN_080118c0();
    param_2 = extraout_r3;
  }
  else {
    uVar7 = param_2 ^ param_4;
    uVar4 = DAT_0801166c & param_2 >> 4;
    bVar13 = uVar4 == 0;
    uVar6 = uVar7 >> 0x1f;
    if (!bVar13) {
      uVar7 = DAT_0801166c & param_4 >> 4;
      bVar13 = uVar7 == 0;
    }
    if (bVar13) {
      if ((param_2 & DAT_0801166c << 4) == 0) {
        if ((param_4 & DAT_0801166c << 4) == 0) {
          return (ulonglong)DAT_08011670 << 0x20;
        }
        return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
      }
      param_2 = param_2 ^ param_4;
    }
    else {
      iVar5 = (uVar4 | uVar6) - uVar7;
      uVar7 = param_4 << 0xb | 0x80000000;
      uVar4 = param_2 << 0xb | 0x80000000 | param_1 >> 0x15;
      uVar3 = uVar7 | param_3 >> 0x15;
      uVar6 = iVar5 + 0x3fe0000;
      if (uVar4 == uVar3 && param_1 * 0x800 == param_3 * 0x800) {
        uVar3 = 0x100000;
        uVar4 = 0;
      }
      else {
        uVar9 = (uint)*(byte *)((uVar7 >> 0x18) + 0x801156c);
        uVar9 = uVar9 * (0x1000000 - uVar9 * (uVar7 >> 0x10)) >> 0xf;
        iVar10 = (int)((ulonglong)uVar9 * (ulonglong)uVar3);
        iVar8 = -(int)((ulonglong)uVar9 * (ulonglong)uVar3 >> 0x20);
        iVar11 = iVar8 + 0x10000;
        if (iVar10 != 0) {
          iVar11 = iVar8 + 0xffff;
        }
        uVar9 = uVar9 * iVar11 + (int)((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        lVar1 = (ulonglong)uVar9 * (ulonglong)uVar3 +
                ((ulonglong)uVar9 * (ulonglong)(param_3 * 0x800) >> 0x20);
        iVar10 = (int)lVar1;
        iVar8 = -(int)((ulonglong)lVar1 >> 0x20);
        uVar3 = iVar8 + 0x80000000;
        if (iVar10 != 0) {
          uVar3 = iVar8 + 0x7fffffff;
        }
        uVar2 = (ulonglong)uVar9 * (ulonglong)uVar3 +
                ((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        uVar9 = (uint)(uVar2 >> 0x20);
        uVar3 = (uint)((ulonglong)uVar4 * (uVar2 & 0xffffffff) >> 0x20);
        uVar12 = (uint)((ulonglong)(param_1 * 0x800) * (ulonglong)uVar9 >> 0x20);
        uVar2 = (ulonglong)uVar4 * (ulonglong)uVar9 +
                (ulonglong)CONCAT14(CARRY4(uVar3,uVar12),uVar3 + uVar12);
        iVar8 = (int)(uVar2 >> 0x20);
        unaff_lr = iVar8 + 0x70000000;
        if (!SCARRY4(iVar8,0x70000000)) {
          uVar6 = iVar5 + 0x3fd0000;
          uVar2 = CONCAT44(iVar8 * 2 + (uint)((uVar2 & 0x80000000) != 0),(int)uVar2 << 1);
        }
        uVar3 = (uint)(uVar2 + 0x80 >> 0x20);
        uVar4 = (uint)(uVar2 + 0x80) >> 8 | uVar3 * 0x1000000;
        uVar3 = uVar3 >> 8;
        if ((int)uVar2 * 0x1000000 + 0x91000000U < 0x10000001) {
          uVar9 = param_3 & 0x1fffff | (param_3 >> 0x15) << 0x15;
          iVar5 = uVar3 * uVar9 +
                  uVar4 * (uVar7 >> 0xb) + (int)((ulonglong)uVar4 * (ulonglong)uVar9 >> 0x20);
          if (-1 < (int)unaff_lr) {
            iVar5 = iVar5 + param_1 * -0x100000;
          }
          unaff_lr = iVar5 + param_1 * -0x100000 +
                     (uVar7 >> 0xc) +
                     (uint)CARRY4((uint)((ulonglong)uVar4 * (ulonglong)uVar9),
                                  uVar9 >> 1 | (uVar7 >> 0xb) << 0x1f);
          if ((int)unaff_lr < 0) {
            bVar13 = 0xfffffffe < uVar4;
            uVar4 = uVar4 + 1;
            uVar3 = uVar3 + bVar13;
          }
        }
      }
      iVar5 = uVar3 + uVar6 * -0x80000000 + (uVar6 & 0xfffffffe) * 0x10;
      if ((uVar6 & 0xfffffffe) < 0x7f00001) {
        return CONCAT44(iVar5,uVar4);
      }
      if (-1 < (int)uVar6) {
        unaff_lr = iVar5 + 0x100000;
      }
      if (-1 < (int)uVar6 && -1 < (int)(unaff_lr ^ uVar6 << 0x1f)) {
        return CONCAT44(iVar5,uVar4);
      }
      if ((int)uVar6 < 0) {
        return (ulonglong)(iVar5 + 0x60000000U & 0x80000000) << 0x20;
      }
      param_2 = iVar5 + 0xa0000000;
    }
  }
  return (ulonglong)((uint)((int)param_2 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 08011674  FUN_08011674 */

uint FUN_08011674(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  undefined2 *unaff_r4;
  uint uVar3;
  bool bVar4;
  
  iVar1 = (param_2 >> 0x14) - 0x400;
  bVar4 = SBORROW4(0x1e,iVar1);
  uVar2 = -iVar1 + 0x1e;
  uVar3 = uVar2;
  if (iVar1 < 0x1f) {
    bVar4 = SBORROW4(0x20,uVar2);
    uVar3 = 0x20 - uVar2;
  }
  if ((int)uVar3 < 0 == bVar4) {
    return (param_2 << 0xb | 0x80000000 | param_1 >> 0x15) >> (uVar2 & 0xff);
  }
  if ((int)param_2 < 0) {
    return 0;
  }
  if (0x10 < (int)uVar2) {
    return 0;
  }
  if (-iVar1 != -0x3ff) {
    return 0xffffffff;
  }
  FUN_080118c0(param_1);
  do {
    *unaff_r4 = (short)unaff_r4;
  } while( true );
}



/* 080116ce  FUN_080116ce */

undefined8 FUN_080116ce(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 << LZCOUNT(param_1);
  if (uVar1 != 0) {
    return CONCAT44((0x41d - LZCOUNT(param_1)) * 0x100000 + (uVar1 >> 0xb),uVar1 << 0x15);
  }
  return 0;
}



/* 0801176c  FUN_0801176c */

longlong FUN_0801176c(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  uint uVar6;
  int extraout_r1;
  int iVar7;
  uint uVar8;
  uint extraout_r3;
  uint unaff_r5;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  
  uVar13 = DAT_080118b8 & param_2 >> 4;
  bVar16 = uVar13 == 0;
  if (!bVar16) {
    unaff_r5 = DAT_080118b8 & param_4 >> 4;
    bVar16 = unaff_r5 == 0;
  }
  if (!bVar16) {
    bVar16 = uVar13 == DAT_080118b8;
  }
  if (!bVar16) {
    bVar16 = unaff_r5 == DAT_080118b8;
  }
  if (bVar16) {
    if (uVar13 != DAT_080118b8 && (DAT_080118b8 & param_4 >> 4) != DAT_080118b8) {
      return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
    }
    FUN_080118c0();
    uVar13 = extraout_r1 << 2 ^ extraout_r3;
  }
  else {
    uVar6 = param_2 & ~(DAT_080118b8 << 5) | 0x100000;
    uVar8 = param_4 & ~(DAT_080118b8 << 5) | 0x100000;
    iVar14 = (uVar13 | (param_2 ^ param_4) >> 0x1f) + unaff_r5;
    lVar1 = (ulonglong)uVar6 * (ulonglong)param_3;
    uVar11 = (uint)((ulonglong)lVar1 >> 0x20);
    lVar2 = (ulonglong)param_1 * (ulonglong)uVar8;
    uVar9 = (uint)((ulonglong)lVar2 >> 0x20);
    iVar15 = iVar14 + -0x3fc0000;
    lVar4 = lVar1 + lVar2;
    uVar10 = (uint)((ulonglong)lVar4 >> 0x20);
    lVar3 = (ulonglong)uVar6 * (ulonglong)uVar8;
    uVar13 = (uint)lVar3;
    uVar12 = (uint)((ulonglong)param_1 * (ulonglong)param_3 >> 0x20);
    lVar5 = lVar4 + CONCAT44(uVar13,uVar12);
    uVar8 = (uint)lVar5;
    uVar6 = (uint)((ulonglong)lVar5 >> 0x20);
    uVar13 = (int)((ulonglong)lVar3 >> 0x20) +
             (uint)(CARRY4(uVar9,uVar11) ||
                   CARRY4(uVar9 + uVar11,(uint)CARRY4((uint)lVar2,(uint)lVar1))) +
             (uint)(CARRY4(uVar10,uVar13) ||
                   CARRY4(uVar10 + uVar13,(uint)CARRY4((uint)lVar4,uVar12)));
    if ((int)((ulonglong)param_1 * (ulonglong)param_3) != 0) {
      uVar8 = uVar8 | 1;
    }
    if ((uVar13 & 0x200) == 0) {
      uVar9 = uVar8 << 0xc;
      uVar13 = uVar13 * 0x1000 | uVar6 >> 0x14;
      uVar6 = uVar6 << 0xc | uVar8 >> 0x14;
      iVar7 = -4;
    }
    else {
      uVar9 = uVar8 << 0xb;
      uVar13 = uVar13 * 0x800 | uVar6 >> 0x15;
      uVar6 = uVar6 << 0xb | uVar8 >> 0x15;
      iVar7 = -3;
    }
    uVar8 = iVar7 + (iVar15 >> 0x10);
    uVar13 = uVar13 + uVar8 * 0x100000 ^ iVar14 * -0x80000000;
    if (uVar9 != 0) {
      bVar16 = (uVar9 & 0x80000000) != 0;
      if ((uVar9 & 0x7fffffff) != 0) {
        uVar9 = 0;
      }
      uVar13 = uVar13 + CARRY4(uVar6,(uint)bVar16);
      uVar6 = uVar6 + bVar16 & ~(uVar9 >> 0x1f);
    }
    if (uVar8 < 0x7fe) {
      return CONCAT44(uVar13,uVar6);
    }
    if (iVar15 < 0x4000000) {
      return (ulonglong)(uVar13 + 0x60000000 & 0x80000000) << 0x20;
    }
    uVar13 = uVar13 + 0xa0000000;
  }
  return (ulonglong)((uint)((int)uVar13 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 080118c0  FUN_080118c0 */

int FUN_080118c0(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  uint unaff_r5;
  uint uVar2;
  uint uVar3;
  int unaff_lr;
  uint *puVar4;
  bool bVar5;
  
  puVar4 = (uint *)(unaff_lr + 2U & 0xfffffffc);
  uVar2 = *puVar4;
  if ((((int)uVar2 < 0) || (unaff_r5 = param_4 * 2 + (uint)(param_3 != 0), unaff_r5 < 0xffe00001))
     && (uVar3 = param_2 * 2 + (uint)(param_1 != 0), uVar3 < 0xffe00001)) {
    if (uVar3 == 0xffe00000) {
      uVar3 = ((int)param_2 >> 0x1f) * -3 + 2;
      if (unaff_r5 == 0xffe00000) {
        uVar3 = uVar3 + (1 - ((int)param_4 >> 0x1f));
      }
    }
    else {
      uVar3 = param_4 >> 0x1f;
    }
  }
  else {
    uVar3 = 8;
  }
  uVar2 = uVar2 >> (uVar3 * 3 & 0xff) & 7;
  switch(uVar2) {
  case 4:
    param_1 = param_3;
    param_2 = param_4;
switchD_0801192c_caseD_5:
    bVar5 = CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)(param_1 != 0));
    uVar2 = param_2 * 2 + (uint)(param_1 != 0);
    if (uVar2 != 0) {
      bVar5 = uVar2 < 0x200001;
    }
    if (bVar5 && (uVar2 != 0 && uVar2 != 0x200000)) {
      param_1 = 0;
    }
    return param_1;
  case 5:
    goto switchD_0801192c_caseD_5;
  case 6:
  case 7:
    return 0;
  default:
                    /* WARNING: Could not recover jumptable at 0x0801192a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = (*(code *)(puVar4 + uVar2 + 1))();
    return iVar1;
  }
}



/* 08011968  FUN_08011968 */

void FUN_08011968(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = param_4 | param_2;
  if ((int)uVar1 < 0) {
    if ((int)(uVar1 + 0x100000) < 0) {
      if (-1 < (int)(uVar1 - 0x100000)) {
        return;
      }
      if (param_2 == param_4) {
        return;
      }
      return;
    }
    if (param_4 << 1 < 0xffe00000 && param_2 << 1 < 0xffe00000) {
      return;
    }
  }
  else {
    bVar3 = SCARRY4(uVar1,0x100000);
    bVar2 = -1 < (int)(uVar1 + 0x100000);
    if (bVar2) {
      bVar3 = SBORROW4(uVar1,0x100000);
    }
    if (bVar2 && -1 < (int)(uVar1 - 0x100000)) {
      if (param_4 == param_2) {
        return;
      }
      return;
    }
    if (!bVar3) {
      return;
    }
    if (-1 < (int)(param_4 + 0x100000) && -1 < (int)(param_2 + 0x100000)) {
      return;
    }
  }
  FUN_080118c0(param_3,param_4,param_1,param_2);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 080119d4  FUN_080119d4 */

/* WARNING: Control flow encountered bad instruction data */

ulonglong FUN_080119d4(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  byte bVar13;
  
  if (-1 < (int)(param_2 ^ param_4)) {
    bVar11 = param_3 <= param_1;
    uVar7 = param_1 - param_3;
    if (param_2 <= param_4 && (uint)bVar11 <= param_2 - param_4) {
      bVar12 = CARRY4(param_3,uVar7);
      param_3 = param_3 + uVar7;
      uVar8 = (param_2 - param_4) - (uint)!bVar11 ^ 0x80000000;
      param_4 = param_4 + uVar8 + bVar12;
      bVar11 = param_1 < uVar7;
      param_1 = param_1 - uVar7;
      param_2 = (param_2 - uVar8) - (uint)bVar11;
    }
    uVar8 = param_2 >> 0x14;
    uVar7 = uVar8 - (param_4 >> 0x14);
    if ((DAT_08011ba4 & param_4 << 1) == 0 || DAT_08011ba4 == uVar8 << 0x15) {
      if (DAT_08011ba4 != uVar8 << 0x15) {
        if ((param_2 & DAT_08011ba4 >> 1) == 0) {
          param_2 = 0;
          param_1 = 0;
        }
        return CONCAT44(param_2,param_1);
      }
      FUN_080118c0();
      do {
        software_interrupt(0x40);
      } while( true );
    }
    uVar5 = -param_3;
    uVar2 = param_2 & ~(uVar8 << 0x14);
    iVar6 = ((int)DAT_08011ba4 >> 1) - (param_4 & ~((int)DAT_08011ba4 >> 1));
    if (param_3 != 0) {
      iVar6 = iVar6 + -1;
    }
    if (uVar7 < 0x21) {
      uVar9 = uVar5 >> (uVar7 & 0xff);
      uVar1 = param_1 + uVar9;
      uVar2 = uVar2 + (iVar6 >> (uVar7 & 0xff)) + (uint)CARRY4(param_1,uVar9);
      uVar10 = iVar6 << (0x20 - uVar7 & 0xff);
      uVar9 = uVar1 + uVar10;
      bVar11 = CARRY4(uVar2,(uint)CARRY4(uVar1,uVar10));
      iVar6 = uVar2 + CARRY4(uVar1,uVar10);
      uVar7 = 0x20 - uVar7;
    }
    else {
      uVar5 = (uint)(param_3 * -2 != 0) | (iVar6 * 2 + (uint)CARRY4(uVar5,uVar5)) * 2;
      uVar7 = uVar7 - 0x20;
      if (0x1d < uVar7) {
        return CONCAT44(uVar2 + uVar8 * 0x100000,param_1);
      }
      uVar1 = iVar6 >> (uVar7 & 0xff);
      uVar9 = param_1 + uVar1;
      bVar11 = uVar2 != 0 || CARRY4(uVar2 - 1,(uint)CARRY4(param_1,uVar1));
      iVar6 = (uVar2 - 1) + (uint)CARRY4(param_1,uVar1);
      uVar7 = 0x1e - uVar7;
    }
    if (-1 < iVar6) {
      iVar4 = uVar5 << (uVar7 & 0xff);
      iVar6 = iVar6 + uVar8 * 0x100000;
      if (-1 < iVar4) {
        return CONCAT44(iVar6,uVar9);
      }
      uVar9 = uVar9 + 1;
      if (uVar9 != 0 && iVar4 != -0x80000000) {
        return CONCAT44(iVar6,uVar9);
      }
      if (uVar9 == 0) {
        iVar6 = iVar6 + 1;
        uVar9 = 0;
      }
      else {
        uVar9 = uVar9 & 0xfffffffe;
      }
      return CONCAT44(iVar6,uVar9);
    }
    uVar2 = uVar7 + 1 & 0xff;
    bVar11 = uVar2 == 0 && bVar11 || uVar2 != 0 && (uVar5 << uVar2 - 1 & 0x80000000) != 0;
    uVar1 = uVar9 * 2 + (uint)bVar11;
    uVar7 = iVar6 * 2 + (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar11));
    uVar9 = uVar7 + uVar8 * 0x200000;
    bVar11 = (uVar9 >> 0x14 & 1) != 0;
    if (bVar11 && uVar9 >> 0x15 != 0) {
      uVar9 = -((int)(uVar5 << uVar2) >> 0x1f);
      uVar10 = uVar1 + uVar9;
      bVar11 = uVar10 == 0;
      iVar6 = uVar7 + uVar8 * 0x100000;
      if (!CARRY4(uVar1,uVar9)) {
        bVar11 = uVar5 << uVar2 == -0x80000000;
      }
      if (!bVar11) {
        return CONCAT44(iVar6,uVar10);
      }
      if (uVar10 == 0) {
        iVar6 = iVar6 + 1;
        uVar10 = 0;
      }
      else {
        uVar10 = uVar10 & 0xfffffffe;
      }
      return CONCAT44(iVar6,uVar10);
    }
    if (!bVar11) {
      iVar6 = uVar7 + 0x200000;
      if (iVar6 == 0) {
        uVar7 = uVar1 << LZCOUNT(uVar1);
        if (uVar7 == 0) {
          return (ulonglong)uVar1;
        }
        iVar4 = ((uVar8 & 0xfffff7ff) - LZCOUNT(uVar1)) + -0x17;
        iVar6 = uVar7 << 0x15;
        uVar7 = uVar7 >> 0xb;
      }
      else {
        uVar5 = LZCOUNT(iVar6) - 0xb;
        iVar4 = ((uVar8 & 0xfffff7ff) - uVar5) + -2;
        uVar7 = iVar6 << (uVar5 & 0xff) | uVar1 >> (0x20 - uVar5 & 0xff);
        iVar6 = uVar1 << (uVar5 & 0xff);
      }
      iVar3 = uVar7 + (param_2 & 0x80000000) + iVar4 * 0x100000;
      if (-1 < iVar4) {
        return CONCAT44(iVar3,iVar6);
      }
      return (ulonglong)(iVar3 + 0x60000000U & 0x80000000) << 0x20;
    }
    uVar8 = ((int)uVar7 >> 1) + uVar8 * 0x100000;
    uVar7 = (uint)((uVar7 & 1) != 0) << 0x1f | uVar1 >> 1;
    if (uVar8 * 2 == 0 && uVar7 == 0) {
      return (ulonglong)uVar7;
    }
    if (0x1fffff < uVar8 * 2) {
      return CONCAT44(uVar8,uVar7);
    }
    return (ulonglong)(uVar8 & 0x80000000) << 0x20;
  }
  param_4 = param_4 ^ 0x80000000;
  uVar7 = param_1 - param_3;
  iVar6 = (param_2 - param_4) - (uint)(param_3 > param_1);
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    bVar11 = CARRY4(param_3,uVar7);
    param_3 = param_3 + uVar7;
    param_4 = param_4 + iVar6 + (uint)bVar11;
    bVar11 = param_1 < uVar7;
    param_1 = param_1 - uVar7;
    param_2 = (param_2 - iVar6) - (uint)bVar11;
  }
  uVar8 = param_2 >> 0x14;
  uVar7 = uVar8 - (param_4 >> 0x14);
  if ((DAT_080113a8 & param_4 << 1) == 0 || DAT_080113a8 == uVar8 << 0x15) {
    if (DAT_080113a8 != uVar8 << 0x15) {
      if ((param_2 & DAT_080113a8 >> 1) == 0) {
        param_2 = param_2 & 0x80000000;
        param_1 = 0;
      }
      return CONCAT44(param_2,param_1);
    }
    FUN_080118c0();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  param_2 = param_2 & ~(uVar8 << 0x14);
  uVar5 = param_4 & ~DAT_080113a8 | 0x100000;
  if (uVar7 < 0x21) {
    uVar1 = param_3 >> (uVar7 & 0xff);
    uVar2 = param_1 + uVar1;
    uVar10 = uVar5 << (0x20 - uVar7 & 0xff);
    uVar9 = uVar2 + uVar10;
    param_2 = param_2 + (uVar5 >> (uVar7 & 0xff)) + (uint)CARRY4(param_1,uVar1) +
              (uint)CARRY4(uVar2,uVar10);
    uVar7 = 0x20 - uVar7;
    if (param_2 < 0x100000) {
      param_2 = param_2 + uVar8 * 0x100000;
      goto LAB_080112d8;
    }
LAB_0801133a:
    bVar13 = (byte)uVar9 & 1;
    uVar5 = (uint)((param_2 + 0x100000 & 1) != 0) << 0x1f | uVar9 >> 1;
    param_2 = (param_2 + 0x100000 >> 1) + uVar8 * 0x100000;
    if ((uVar9 & 1) == 0) {
LAB_08011368:
      if (param_2 * 2 < 0xffe00000) {
        return CONCAT44(param_2,uVar5);
      }
      goto LAB_0801195c;
    }
    bVar11 = CARRY4(uVar5,(uint)bVar13);
    uVar5 = uVar5 + bVar13;
    uVar8 = uVar5;
    if (!bVar11) {
      uVar8 = param_3 << (uVar7 & 0xff);
    }
    if (uVar8 != 0) goto LAB_08011368;
  }
  else {
    param_3 = uVar5 * 2 + (uint)(param_3 != 0);
    uVar2 = uVar7 - 0x20;
    uVar7 = 0x1f - uVar2;
    if (uVar2 < 0x20) {
      uVar5 = uVar5 >> (uVar2 & 0xff);
      uVar9 = param_1 + uVar5;
    }
    else {
      uVar7 = 0;
      uVar9 = param_1;
    }
    param_2 = param_2 + uVar8 * 0x100000 + (uint)(uVar2 < 0x20 && CARRY4(param_1,uVar5));
    if (uVar8 != param_2 >> 0x14) {
      param_2 = param_2 + uVar8 * -0x100000;
      goto LAB_0801133a;
    }
LAB_080112d8:
    param_3 = param_3 << (uVar7 & 0xff);
    if (-1 < (int)param_3) {
      return CONCAT44(param_2,uVar9);
    }
    uVar5 = uVar9 + 1;
    uVar7 = uVar5;
    if (uVar9 != 0xffffffff) {
      uVar7 = param_3 & 0x7fffffff;
    }
    if (uVar7 != 0) {
      return CONCAT44(param_2,uVar5);
    }
  }
  if (uVar5 == 0) {
    param_2 = param_2 + 1;
    uVar5 = 0;
  }
  else {
    uVar5 = uVar5 & 0xfffffffe;
  }
  if (param_2 << 1 < 0xffe00000) {
    return CONCAT44(param_2,uVar5);
  }
LAB_0801195c:
  return (ulonglong)((uint)((int)(param_2 + 0xa0000000) < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 08011ba8  FUN_08011ba8 */

longlong FUN_08011ba8(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = (uint)((param_1 & 0x80000000) != 0) << 0x1f;
  uVar2 = (param_1 & 0x7fffffff) >> 3;
  uVar4 = param_1 << 1 ^ param_1;
  if (uVar4 != 0) {
    param_1 = param_1 << 0x1d;
    param_2 = (uVar1 | uVar2) + 0x38000000;
  }
  if (uVar4 == 0 || (uVar4 & 0x7f000000) == 0) {
    if ((uVar2 & 0x8000000) != 0) {
      iVar3 = FUN_08011c4e(uVar1 | param_1 >> 0x1d | uVar2 << 3,param_2);
      return (ulonglong)((uint)(iVar3 < 0) << 0x1f | 0x7ff00000) << 0x20;
    }
    return (ulonglong)uVar1 << 0x20;
  }
  return CONCAT44(param_2,param_1);
}



/* 08011bfe  FUN_08011bfe */

float FUN_08011bfe(float param_1,float param_2)

{
  return param_1 + param_2;
}



/* 08011c1c  FUN_08011c1c */

float FUN_08011c1c(float param_1,float param_2)

{
  return param_1 / param_2;
}



/* 08011c2e  FUN_08011c2e */

undefined4 FUN_08011c2e(undefined4 param_1)

{
  uint in_fpscr;
  undefined4 uVar1;
  
  uVar1 = VectorUnsignedToFloat(param_1,(byte)(in_fpscr >> 0x16) & 3);
  return uVar1;
}



/* 08011c3c  FUN_08011c3c */

float FUN_08011c3c(float param_1,float param_2)

{
  return param_1 * param_2;
}



/* 08011c4e  FUN_08011c4e */

uint FUN_08011c4e(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int unaff_lr;
  uint *puVar3;
  bool bVar4;
  
  puVar3 = (uint *)(unaff_lr + 2U & 0xfffffffc);
  uVar1 = *puVar3;
  if ((((int)uVar1 < 0) || (param_3 = param_2 * 2, param_3 < 0xff000001)) &&
     (param_1 * 2 < 0xff000001)) {
    if (param_1 * 2 == 0xff000000) {
      uVar2 = ((int)param_1 >> 0x1f) * -3 + 2;
      if (param_3 == 0xff000000) {
        uVar2 = uVar2 + (1 - ((int)param_2 >> 0x1f));
      }
    }
    else {
      uVar2 = param_2 >> 0x1f;
    }
  }
  else {
    uVar2 = 8;
  }
  uVar1 = uVar1 >> (uVar2 * 3 & 0xff) & 7;
  switch(uVar1) {
  case 4:
    param_1 = param_2;
switchD_08011cb6_caseD_5:
    bVar4 = (param_1 & 0x80000000) != 0;
    uVar1 = param_1 * 2;
    if (uVar1 != 0) {
      bVar4 = uVar1 < 0x1000001;
    }
    if (bVar4 && (uVar1 != 0 && uVar1 != 0x1000000)) {
      param_1 = param_1 & 0x80000000;
    }
    return param_1;
  case 5:
    goto switchD_08011cb6_caseD_5;
  case 6:
  case 7:
    return 0x7fc00000;
  default:
                    /* WARNING: Could not recover jumptable at 0x08011cb4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(puVar3 + uVar1 + 1))();
    return uVar1;
  }
}



/* 08011cda  FUN_08011cda */

undefined4 FUN_08011cda(void)

{
  return 0x3000000;
}



/* 08011cee  FUN_08011cee */

float FUN_08011cee(float param_1,float param_2)

{
  return param_1 - param_2;
}



/* 08011d64  FUN_08011d64 */

/* WARNING: Removing unreachable block (ram,0x08011db6) */
/* WARNING: Removing unreachable block (ram,0x08011dc4) */
/* WARNING: Removing unreachable block (ram,0x08011d3c) */
/* WARNING: Removing unreachable block (ram,0x08011d30) */
/* WARNING: Removing unreachable block (ram,0x08011dbc) */
/* WARNING: Removing unreachable block (ram,0x08011d20) */
/* WARNING: Removing unreachable block (ram,0x08011d18) */
/* WARNING: Removing unreachable block (ram,0x08011d1a) */
/* WARNING: Removing unreachable block (ram,0x08011d2a) */
/* WARNING: Removing unreachable block (ram,0x08011d08) */

ulonglong FUN_08011d64(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  char in_OV;
  bool bVar2;
  bool bVar3;
  
  uVar1 = param_1 >> 0x17 & 0xff;
  bVar2 = uVar1 == 0;
  if (!bVar2) {
    param_4 = uVar1 ^ 0xff;
    bVar2 = param_4 == 0;
  }
  bVar3 = bVar2;
  if (!bVar2) {
    in_OV = SBORROW4(param_4,param_2);
    bVar3 = param_4 == param_2;
  }
  bVar2 = !bVar2 && (int)(param_4 - param_2) < 0;
  if (!bVar3 && bVar2 == (bool)in_OV) {
    in_OV = SCARRY4(param_2,uVar1);
    bVar2 = (int)(param_2 + uVar1) < 0;
    bVar3 = param_2 + uVar1 == 0;
  }
  if (!bVar3 && bVar2 == (bool)in_OV) {
    return CONCAT44(param_2,param_1 + param_2 * 0x800000);
  }
  if (uVar1 == 0) {
    return CONCAT44(param_2,param_1) & 0xffffffff80000000;
  }
  if (param_4 == 0) {
    if ((param_1 & 0x7fffff) != 0) {
      return CONCAT44(param_2,DAT_08011c18);
    }
    return CONCAT44(param_2,param_1);
  }
  param_1 = param_1 & 0x80000000;
  if (-1 < (int)param_2) {
    param_1 = param_1 | 0x7f800000;
  }
  return CONCAT44(param_2,param_1);
}


