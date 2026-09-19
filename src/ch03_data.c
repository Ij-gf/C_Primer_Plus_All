/*
 * ch03_data.c —— 第3章 数据和C
 *
 * 覆盖《C Primer Plus》第3章全部知识点：
 *   1. 整数类型家族：int/short/long/long long 与 unsigned/signed 组合
 *   2. 各整数类型的字节数与取值范围（sizeof + limits.h 实测）
 *   3. char 与字符字面量
 *   4. _Bool 布尔类型（C99 起）
 *   5. 浮点类型 float/double/long double
 *   6. 进制：十进制 / 八进制 / 十六进制字面量
 *   7. sizeof 运算符（%zu 打印）
 *   8. limits.h 与 float.h 极值宏
 *   9. 整数溢出与回绕
 *   10. 浮点舍入误差
 *   11. char 与 int 的关系
 *
 * 注意：MinGW 的 printf 不支持 %Lf（打印 long double 会得到 0.000000），
 *       本文件对 long double 一律先强转 (double) 再打印。
 *
 * 编译：gcc -std=c11 -Wall -Wextra ch03_data.c -o ch03
 */

#include "demo.h"

/* 综合示例：完整小程序（第3章：类型家族 + sizeof + 进制 + 极值宏） */
static void demo_whole(void);

void run_ch03(void)
{
    demo_title("第3章 数据和C");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "整数类型家族：int/short/long/long long 与 unsigned 组合");
    demo_pt(2, "各整数类型的字节数与取值范围");
    demo_pt(3, "char 与字符字面量");
    demo_pt(4, "_Bool 布尔类型（C99）");
    demo_pt(5, "浮点类型 float/double/long double");
    demo_pt(6, "进制：十进制 / 八进制 / 十六进制");
    demo_pt(7, "sizeof 运算符与 limits.h / float.h 极值");
    demo_pt(8, "整数溢出与浮点舍入误差");
    demo_pt(9, "char 与 int 的关系");
    demo_line("-");

    /* ---- 1. 整数类型家族 ---- */
    demo_h3("1. 整数类型家族");
    demo_wrap("整数类型按位数与符号分为 int、short、long、long long；加 "
              "unsigned 前缀后符号位也用来表示数值，范围翻倍。字面量后缀："
              "L 表示 long、LL 表示 long long、U 表示 unsigned。");
    int    a = 42;
    short  b = 100;
    long   c = 100000L;
    long long d = 123456789012345LL;
    unsigned int  ui = 42u;
    unsigned short us = 7u;
    unsigned long  ul = 1000UL;
    unsigned long long ull = 999ULL;
    signed char sc = -5;
    printf("  int      a   = %d\n", a);
    printf("  short    b   = %d\n", b);
    printf("  long     c   = %ld\n", c);
    printf("  long long d  = %lld\n", d);
    printf("  unsigned int   ui = %u\n", ui);
    printf("  unsigned short us = %u（提升后打印）\n", (unsigned)us);
    printf("  unsigned long  ul = %lu\n", ul);
    printf("  unsigned long long ull = %llu\n", ull);
    printf("  signed char sc = %d\n", sc);
    demo_note("short 与 char 传给 printf 会提升为 int；long long 至少 "
              "64 位（随平台）。");

    /* ---- 2. 大小与取值范围 ---- */
    demo_h3("2. 整数类型的大小与取值范围（本平台实测）");
    char b_char[8], b_short[8], b_int[8], b_long[8], b_ll[8];
    snprintf(b_char,  sizeof(b_char),  "%zu", sizeof(char));
    snprintf(b_short, sizeof(b_short), "%zu", sizeof(short));
    snprintf(b_int,   sizeof(b_int),   "%zu", sizeof(int));
    snprintf(b_long,  sizeof(b_long),  "%zu", sizeof(long));
    snprintf(b_ll,    sizeof(b_ll),    "%zu", sizeof(long long));
    char v_char[48], v_short[48], v_int[48], v_long[48], v_ll[48];
    snprintf(v_char,  sizeof(v_char),  "%d ~ %d",    (int)CHAR_MIN,  (int)CHAR_MAX);
    snprintf(v_short, sizeof(v_short), "%d ~ %d",    (int)SHRT_MIN,  (int)SHRT_MAX);
    snprintf(v_int,   sizeof(v_int),   "%d ~ %d",    INT_MIN,  INT_MAX);
    snprintf(v_long,  sizeof(v_long),  "%ld ~ %ld",  LONG_MIN, LONG_MAX);
    snprintf(v_ll,    sizeof(v_ll),    "%lld ~ %lld", LLONG_MIN, LLONG_MAX);
    const char *h1[] = {"类型", "字节", "取值范围"};
    const int   w1[] = {10, 8, 46};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"char", b_char, v_char}, w1, 3, 0);
    demo_trow((const char *[]){"short", b_short, v_short}, w1, 3, 0);
    demo_trow((const char *[]){"int", b_int, v_int}, w1, 3, 0);
    demo_trow((const char *[]){"long", b_long, v_long}, w1, 3, 0);
    demo_trow((const char *[]){"long long", b_ll, v_ll}, w1, 3, 0);
    demo_note("上表由 limits.h 宏实测生成；unsigned int 从 0 到 2^N-1，"
              "最大为 UINT_MAX。");

    /* ---- 3. char 与字符字面量 ---- */
    demo_h3("3. char 与字符字面量");
    char ch = 'A';
    printf("  char ch = 'A';  用 %%c 打印 = %c\n", ch);
    printf("  'A' 的整数值（%%d）= %d\n", ch);
    printf("  'a' 的整数值 = %d，'0' 的整数值 = %d\n", 'a', '0');
    demo_note("字符字面量用单引号；char 是能存一个字符的小整数，是否带"
              "符号由实现决定。");

    /* ---- 4. _Bool ---- */
    demo_h3("4. _Bool 布尔类型（C99 起）");
    _Bool flag = 1;
    printf("  _Bool flag = 1   → 打印 %%d = %d\n", flag);
    flag = 100;
    printf("  再把 flag = 100  → 实际值仍为 %d（非零值一律归一为 1）\n", flag);

    /* ---- 5. 浮点类型 ---- */
    demo_h3("5. 浮点类型");
    float  fv = 3.14f;
    double dv = 3.141592653589793;
    long double ld = 3.14159265358979323846L;
    printf("  float       = %.6f\n", fv);
    printf("  double      = %.15f\n", dv);
    printf("  long double = %.20f （MinGW 不支持 %%Lf，"
           "强转 (double)）\n", (double)ld);
    char fb_float[8], fb_double[8], fb_ld[8];
    snprintf(fb_float,  sizeof(fb_float),  "%zu", sizeof(float));
    snprintf(fb_double, sizeof(fb_double), "%zu", sizeof(double));
    snprintf(fb_ld,     sizeof(fb_ld),     "%zu", sizeof(long double));
    char fm_float[8], fm_double[8], fm_ld[8];
    snprintf(fm_float,  sizeof(fm_float),  "%d", FLT_DIG);
    snprintf(fm_double, sizeof(fm_double), "%d", DBL_DIG);
    snprintf(fm_ld,     sizeof(fm_ld),     "%d", LDBL_DIG);
    const char *h2[] = {"类型", "字节", "有效位", "约最大值"};
    const int   w2[] = {12, 6, 8, 14};
    demo_trow(h2, w2, 4, 1);
    demo_trow((const char *[]){"float", fb_float, fm_float, "3.4e38"}, w2, 4, 0);
    demo_trow((const char *[]){"double", fb_double, fm_double, "1.8e308"}, w2, 4, 0);
    demo_trow((const char *[]){"long double", fb_ld, fm_ld, "约 1.2e4932"}, w2, 4, 0);
    demo_note("有效位数来自 float.h 的 FLT_DIG / DBL_DIG / LDBL_DIG 宏。");

    /* ---- 6. 进制 ---- */
    demo_h3("6. 进制：十进制 / 八进制 / 十六进制");
    printf("  十进制  42    = %d\n", 42);
    printf("  八进制  052   = %d （052 = 5×8 + 2）\n", 052);
    printf("  十六进制 0x2a = %d （0x2a = 2×16 + 10）\n", 0x2a);
    printf("  三值相等：42 == 052 == 0x2a → %s\n",
           (42 == 052 && 052 == 0x2a) ? "真" : "假");
    printf("  用 %%o 打印 42 = %o；用 %%x 打印 42 = %x\n", 42, 42);
    const char *h3[] = {"进制", "字面量", "十进制值"};
    const int   w3[] = {8, 10, 10};
    demo_trow(h3, w3, 3, 1);
    demo_trow((const char *[]){"十进制", "42", "42"}, w3, 3, 0);
    demo_trow((const char *[]){"八进制", "052", "42"}, w3, 3, 0);
    demo_trow((const char *[]){"十六进制", "0x2a", "42"}, w3, 3, 0);
    demo_note("八进制字面量以 0 开头，十六进制以 0x 开头；%o/%x 反向打印"
              "八/十六进制。");

    /* ---- 7. sizeof ---- */
    demo_h3("7. sizeof 运算符");
    printf("  sizeof(char)      = %zu 字节\n", sizeof(char));
    printf("  sizeof(int)       = %zu 字节\n", sizeof(int));
    printf("  sizeof(long long) = %zu 字节\n", sizeof(long long));
    printf("  sizeof(float)     = %zu 字节\n", sizeof(float));
    printf("  sizeof(double)    = %zu 字节\n", sizeof(double));
    demo_note("sizeof 是运算符（非函数），返回 size_t，打印用 %zu，对表达"
              "式不执行。");

    /* ---- 8. 极值宏 ---- */
    demo_h3("8. limits.h 与 float.h 极值宏");
    printf("  CHAR_BIT = %d（每字节的位数）\n", CHAR_BIT);
    printf("  INT_MAX = %d，INT_MIN = %d\n", INT_MAX, INT_MIN);
    printf("  UINT_MAX = %u\n", UINT_MAX);
    printf("  FLT_EPSILON = %g（float 可分辨的最小增量）\n", FLT_EPSILON);
    printf("  DBL_MAX = %g\n", DBL_MAX);

    /* ---- 9. 整数溢出 ---- */
    demo_h3("9. 整数溢出");
    unsigned um = UINT_MAX;
    um = um + 1u;
    printf("  UINT_MAX + 1 = %u（无符号回绕到 0，定义良好）\n", um);
    int im = INT_MAX;
    unsigned ibits = (unsigned)im + 1u;
    printf("  INT_MAX + 1 = %d（补码机器上回绕为 INT_MIN）\n", (int)ibits);
    demo_note("有符号溢出是未定义行为。用无符号算术取位模式转回 int，仅观"
              "察回绕现象。");

    /* ---- 10. 浮点舍入误差 ---- */
    demo_h3("10. 浮点舍入误差");
    float  ft = 2.0f / 3.0f;
    double db = 2.0 / 3.0;
    printf("  float  2.0/3.0 = %.20f\n", ft);
    printf("  double 2.0/3.0 = %.20f\n", db);
    printf("  0.1 + 0.2      = %.17f（≠ 0.3）\n", 0.1 + 0.2);
    demo_note("二进制无法精确表示 0.1、0.3 等十进制小数；比较浮点数应使用"
              "容差而不是 ==。");

    /* ---- 11. char 与 int ---- */
    demo_h3("11. char 与 int 的关系");
    char ch2 = 'A';
    printf("  'A' 用 %%c 打印 = %c，用 %%d 打印 = %d\n", ch2, ch2);
    printf("  'A' + 3 = %c（字符可参与算术得到后面的字符）\n", ch2 + 3);
    printf("  98 用 %%c 打印 = %c（整数按 ASCII 解释）\n", 98);
    demo_note("char 是整数类型的特例：它是小整数，用 %c 按字符解释、%d "
              "按数值解释。");

    /* ---- 12. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把本章的整数/浮点类型家族、sizeof 运算符、十进制/八进制/十六"
              "进制字面量与 limits.h 极值宏组合成一个完整小程序：摄氏转华氏的"
              "温度换算程序，double 做运算、float 强转保存、long double 演示"
              "后缀字面量并 (double) 强转打印，全程零交互、数据全在代码里。"
              "完整代码见本文件底部的 static demo_whole() 函数，可直接复制学习。");
    demo_band("示例：温度换算的完整小程序（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第3章 结束：数据类型是全书基石，下一章学习字符串与格式化 I/O");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（摄氏转华氏温度换算）
 * 组合第3章知识点：double/float/long double 多种类型、sizeof 实测、
 * 十六/八进制字面量、limits.h 极值宏、(double) 强转打印。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static void demo_whole(void)
{
    double c = 100.0;                        /* double：换算基准 */
    float f = (float)(c * 9.0 / 5.0 + 32.0); /* float：强制转换保存 */
    int scale = 0x0A;                        /* 十六进制字面量 0x0A = 10 */
    long double half = 0.5L;                 /* long double 后缀 L */
    printf("  摄氏 %.1f 度 = 华氏 %.1f 度\n", c, f);
    printf("  float 用 %zu 字节存储（sizeof 实测）\n", sizeof(f));
    printf("  十六进制 0x0A = %d，八进制 012 = %d\n", scale, 012);
    printf("  long double 0.5L = %.1f（(double) 强转打印）\n", (double)half);
    printf("  INT_MAX = %d（limits.h 极值宏）\n", INT_MAX);
}
