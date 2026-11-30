/*
请注意，你的代码不能出现任何 int/short/char/float/double/auto 等局部变量/函数传参，我们仅允许使用 reg 定义的寄存器变量。
其中 reg 等价于一个 int。

你不能自己申请额外的内存，即不能使用 new/malloc，作为补偿我们传入了一段 buffer，大小为 BUFFER_SIZE = 64，你可以视情况使用。

我们的数组按照 A, B, C, buffer 的顺序在内存上连续紧密排列，且 &A = 0x30000000（这是模拟的设定，不是 A 的真实地址）

如果你需要以更自由的方式访问内存，你可以以相对 A 的方式访问，比如 A[100]，用 *(0x30000000) 是无法访问到的。

如果你有定义常量的需求（更严谨的说法是，你想定义的是汇编层面的立即数，不应该占用寄存器），请参考下面这种方式使用宏定义来完成。
*/

#include "cachelab.h"

#define m case0_m
#define n case0_n
#define p case0_p

// 我们用这个 2*2*2 的矩阵乘法来演示寄存器是怎么被分配的
void gemm_case0(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{ // allocate 0 1 2 3
  for (reg i = 0; i < m; ++i)
  { // allocate 4
    for (reg j = 0; j < p; ++j)
    {               // allocate 5
      reg tmpc = 0; // allocate 6
      for (reg k = 0; k < n; ++k)
      {                          // allocate 7
        reg tmpa = A[i * n + k]; // allocate 8
        reg tmpb = B[k * p + j]; // allocate 9
        tmpc += tmpa * tmpb;
      } // free 9 8
      // free 7
      C[i * p + j] = tmpc;
    } // free 6
    // free 5
  }
  // free 4
} // free 3 2 1 0

#undef m
#undef n
#undef p

#define m case1_m
#define n case1_n
#define p case1_p

void gemm_case1(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  for (reg i(0); i < m; i += 4)
  {
    for (reg j(0); j < p; j += 4)
    {
      reg c00(0), c01(0), c02(0), c03(0);
      reg c10(0), c11(0), c12(0), c13(0);
      reg c20(0), c21(0), c22(0), c23(0);
      reg c30(0), c31(0), c32(0), c33(0);

      for (reg k(0); k < n; ++k)
      {
        reg a0(A[i * n + k]);
        reg a1(0), a2(0), a3(0);
        if (i + 1 < m) a1 = A[(i + 1) * n + k];
        if (i + 2 < m) a2 = A[(i + 2) * n + k];
        if (i + 3 < m) a3 = A[(i + 3) * n + k];

        reg b0(B[k * p + j]);
        reg b1(0), b2(0), b3(0);
        if (j + 1 < p) b1 = B[k * p + j + 1];
        if (j + 2 < p) b2 = B[k * p + j + 2];
        if (j + 3 < p) b3 = B[k * p + j + 3];

        c00 += a0 * b0;
        c01 += a0 * b1;
        c02 += a0 * b2;
        c03 += a0 * b3;
        c10 += a1 * b0;
        c11 += a1 * b1;
        c12 += a1 * b2;
        c13 += a1 * b3;
        c20 += a2 * b0;
        c21 += a2 * b1;
        c22 += a2 * b2;
        c23 += a2 * b3;
        c30 += a3 * b0;
        c31 += a3 * b1;
        c32 += a3 * b2;
        c33 += a3 * b3;
      }

      C[i * p + j] = c00;
      if (j + 1 < p) C[i * p + j + 1] = c01;
      if (j + 2 < p) C[i * p + j + 2] = c02;
      if (j + 3 < p) C[i * p + j + 3] = c03;
      if (i + 1 < m)
      {
        C[(i + 1) * p + j] = c10;
        if (j + 1 < p) C[(i + 1) * p + j + 1] = c11;
        if (j + 2 < p) C[(i + 1) * p + j + 2] = c12;
        if (j + 3 < p) C[(i + 1) * p + j + 3] = c13;
      }
      if (i + 2 < m)
      {
        C[(i + 2) * p + j] = c20;
        if (j + 1 < p) C[(i + 2) * p + j + 1] = c21;
        if (j + 2 < p) C[(i + 2) * p + j + 2] = c22;
        if (j + 3 < p) C[(i + 2) * p + j + 3] = c23;
      }
      if (i + 3 < m)
      {
        C[(i + 3) * p + j] = c30;
        if (j + 1 < p) C[(i + 3) * p + j + 1] = c31;
        if (j + 2 < p) C[(i + 3) * p + j + 2] = c32;
        if (j + 3 < p) C[(i + 3) * p + j + 3] = c33;
      }
    }
  }
}

#undef m
#undef n
#undef p

#define m case2_m
#define n case2_n
#define p case2_p

void gemm_case2(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  for (reg i(0); i < m; i += 4)
  {
    for (reg j(0); j < p; j += 4)
    {
      reg c00(0), c01(0), c02(0), c03(0);
      reg c10(0), c11(0), c12(0), c13(0);
      reg c20(0), c21(0), c22(0), c23(0);
      reg c30(0), c31(0), c32(0), c33(0);

      for (reg k(0); k < n; ++k)
      {
        reg a0(A[i * n + k]);
        reg a1(0), a2(0), a3(0);
        if (i + 1 < m) a1 = A[(i + 1) * n + k];
        if (i + 2 < m) a2 = A[(i + 2) * n + k];
        if (i + 3 < m) a3 = A[(i + 3) * n + k];

        reg b0(B[k * p + j]);
        reg b1(0), b2(0), b3(0);
        if (j + 1 < p) b1 = B[k * p + j + 1];
        if (j + 2 < p) b2 = B[k * p + j + 2];
        if (j + 3 < p) b3 = B[k * p + j + 3];

        c00 += a0 * b0;
        c01 += a0 * b1;
        c02 += a0 * b2;
        c03 += a0 * b3;
        c10 += a1 * b0;
        c11 += a1 * b1;
        c12 += a1 * b2;
        c13 += a1 * b3;
        c20 += a2 * b0;
        c21 += a2 * b1;
        c22 += a2 * b2;
        c23 += a2 * b3;
        c30 += a3 * b0;
        c31 += a3 * b1;
        c32 += a3 * b2;
        c33 += a3 * b3;
      }

      C[i * p + j] = c00;
      if (j + 1 < p) C[i * p + j + 1] = c01;
      if (j + 2 < p) C[i * p + j + 2] = c02;
      if (j + 3 < p) C[i * p + j + 3] = c03;
      if (i + 1 < m)
      {
        C[(i + 1) * p + j] = c10;
        if (j + 1 < p) C[(i + 1) * p + j + 1] = c11;
        if (j + 2 < p) C[(i + 1) * p + j + 2] = c12;
        if (j + 3 < p) C[(i + 1) * p + j + 3] = c13;
      }
      if (i + 2 < m)
      {
        C[(i + 2) * p + j] = c20;
        if (j + 1 < p) C[(i + 2) * p + j + 1] = c21;
        if (j + 2 < p) C[(i + 2) * p + j + 2] = c22;
        if (j + 3 < p) C[(i + 2) * p + j + 3] = c23;
      }
      if (i + 3 < m)
      {
        C[(i + 3) * p + j] = c30;
        if (j + 1 < p) C[(i + 3) * p + j + 1] = c31;
        if (j + 2 < p) C[(i + 3) * p + j + 2] = c32;
        if (j + 3 < p) C[(i + 3) * p + j + 3] = c33;
      }
    }
  }
}

#undef m
#undef n
#undef p

#define m case3_m
#define n case3_n
#define p case3_p

void gemm_case3(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  for (reg i(0); i < m; i += 4)
  {
    for (reg j(0); j < p; j += 4)
    {
      reg c00(0), c01(0), c02(0), c03(0);
      reg c10(0), c11(0), c12(0), c13(0);
      reg c20(0), c21(0), c22(0), c23(0);
      reg c30(0), c31(0), c32(0), c33(0);

      for (reg k(0); k < n; ++k)
      {
        reg a0(A[i * n + k]);
        reg a1(0), a2(0), a3(0);
        if (i + 1 < m) a1 = A[(i + 1) * n + k];
        if (i + 2 < m) a2 = A[(i + 2) * n + k];
        if (i + 3 < m) a3 = A[(i + 3) * n + k];

        reg b0(B[k * p + j]);
        reg b1(0), b2(0), b3(0);
        if (j + 1 < p) b1 = B[k * p + j + 1];
        if (j + 2 < p) b2 = B[k * p + j + 2];
        if (j + 3 < p) b3 = B[k * p + j + 3];

        c00 += a0 * b0;
        c01 += a0 * b1;
        c02 += a0 * b2;
        c03 += a0 * b3;
        c10 += a1 * b0;
        c11 += a1 * b1;
        c12 += a1 * b2;
        c13 += a1 * b3;
        c20 += a2 * b0;
        c21 += a2 * b1;
        c22 += a2 * b2;
        c23 += a2 * b3;
        c30 += a3 * b0;
        c31 += a3 * b1;
        c32 += a3 * b2;
        c33 += a3 * b3;
      }

      C[i * p + j] = c00;
      if (j + 1 < p) C[i * p + j + 1] = c01;
      if (j + 2 < p) C[i * p + j + 2] = c02;
      if (j + 3 < p) C[i * p + j + 3] = c03;
      if (i + 1 < m)
      {
        C[(i + 1) * p + j] = c10;
        if (j + 1 < p) C[(i + 1) * p + j + 1] = c11;
        if (j + 2 < p) C[(i + 1) * p + j + 2] = c12;
        if (j + 3 < p) C[(i + 1) * p + j + 3] = c13;
      }
      if (i + 2 < m)
      {
        C[(i + 2) * p + j] = c20;
        if (j + 1 < p) C[(i + 2) * p + j + 1] = c21;
        if (j + 2 < p) C[(i + 2) * p + j + 2] = c22;
        if (j + 3 < p) C[(i + 2) * p + j + 3] = c23;
      }
      if (i + 3 < m)
      {
        C[(i + 3) * p + j] = c30;
        if (j + 1 < p) C[(i + 3) * p + j + 1] = c31;
        if (j + 2 < p) C[(i + 3) * p + j + 2] = c32;
        if (j + 3 < p) C[(i + 3) * p + j + 3] = c33;
      }
    }
  }
}

#undef m
#undef n
#undef p