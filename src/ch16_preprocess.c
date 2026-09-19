/*
 * ch16_preprocess.c —— 第16章 C预处理器和C库
 *
 * 覆盖《C Primer Plus》第16章全部知识点：
 *   1. 对象宏 #define 常量
 *   2. 函数式宏：参数、副作用陷阱、# 字符串化、## 记号粘贴
 *   3. #undef 取消宏
 *   4. 条件编译：#ifdef / #ifndef / #else / #endif
 *   5. #if defined() 灵活判断
 *   6. #include 路径与头文件防重复包含 guard
 *   7. _Generic 通用选择表达式（C11）
 *   8. inline 内联函数 与 _Noreturn
 *   9. 变参函数（stdarg.h：va_list / va_start / va_arg / va_end）
 *  10. 数学库（math.h：sqrt / pow / fabs）
 *  11. 通用工具库（stdlib.h：qsort / rand/srand / abs/labs / exit/atexit）
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\ch16_preprocess.c -lm
 *
 * 说明：demo.h 已包含 stdio/stdlib/string/stdbool/limits/float/stdint/stdarg/ctype，
 *       唯独没有 math.h；本文件为演示数学库（sqrt/pow/fabs）额外引入 <math.h>，
 *       编译命令中的 -lm 即其链接选项。
 */

#include "demo.h"
#include <math.h>   /* sqrt / pow / fabs（数学库） */

/* ---------- 1. 对象宏：纯文本替换的常量 ---------- */
#define PI       3.14159
#define LIMIT    100

/* ---------- 2. 函数式宏 ---------- */
#define SQUARE(x) ((x) * (x))          /* 参数加括号，防优先级陷阱 */
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define IS_EVEN(n) ((n) % 2 == 0)
#define STR(x)   #x                    /* #x：把实参变成字符串字面量 */
#define CAT(a, b) a##b                 /* a##b：把两个记号粘成一个 */

/* ---------- 7. _Generic 通用选择：按实参类型选择结果 ---------- */
#define TYPE_NAME(x) _Generic((x), \
    int:     "int", \
    double:  "double", \
    char *:  "char*", \
    default: "其他")

/* ---------- 8. inline 内联函数（建议编译器内联展开） ---------- */
static inline int triple(int x)
{
    return 3 * x;
}

/* ---------- 9. 变参函数：参数个数由第一个实参指定 ---------- */
static double sum_n(int count, ...)
{
    va_list ap;
    double total = 0.0;
    va_start(ap, count);
    for (int i = 0; i < count; i++)
        total += va_arg(ap, double);   /* 注意：类型必须与实际传入一致 */
    va_end(ap);
    return total;
}

/* ---------- 11. qsort 用的比较函数 ---------- */
static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* ---------- 11. atexit 注册的退出清理函数 ---------- */
static void bye(void)
{
    printf("  （atexit 清理函数 bye 在程序退出时被自动调用）\n");
}

static void demo_whole(void);   /* 综合示例入口（定义在文件底部） */

void run_ch16(void)
{
    demo_title("第16章 C预处理器和C库");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "对象宏 #define 常量");
    demo_pt(2, "函数式宏：参数 / 副作用陷阱 / # / ##");
    demo_pt(3, "#undef 取消宏");
    demo_pt(4, "条件编译 #ifdef / #ifndef / #else / #endif");
    demo_pt(5, "#if defined() 灵活判断");
    demo_pt(6, "#include 路径与防重复包含 guard");
    demo_pt(7, "_Generic 通用选择表达式（C11）");
    demo_pt(8, "inline 内联函数 与 _Noreturn");
    demo_pt(9, "变参函数（stdarg.h）");
    demo_pt(10, "数学库（math.h）");
    demo_pt(11, "通用工具库（stdlib.h）");
    demo_line("-");

    /* ---- 预处理指令总览 ---- */
    demo_h3("预处理指令总览");
    demo_wrap("预处理发生在编译之前：gcc 先运行预处理器，把 # 开头的指令"
              "处理完（宏展开、条件选择、头文件粘贴），得到纯 C 源码再编译。"
              "常用指令如下：");
    demo_band("常用预处理指令");
    const char *h1[] = {"指令", "作用"};
    const int   w1[] = {18, 42};
    demo_trow(h1, w1, 2, 1);
    demo_trow((const char *[]){"#define", "定义宏（对象宏 / 函数式宏）"}, w1, 2, 0);
    demo_trow((const char *[]){"#undef", "取消宏定义"}, w1, 2, 0);
    demo_trow((const char *[]){"#ifdef / #ifndef", "宏是否已定义（不存在分支）"}, w1, 2, 0);
    demo_trow((const char *[]){"#if defined()", "更灵活的条件判断，可组合表达式"}, w1, 2, 0);
    demo_trow((const char *[]){"#include", "引入头文件：<系统路径> 或 “自定义路径”"}, w1, 2, 0);
    demo_trow((const char *[]){"#else / #endif", "条件分支与结束标记"}, w1, 2, 0);

    /* ---- 1. 对象宏 ---- */
    demo_h3("1. 对象宏（#define 常量）");
    printf("  PI    = %.5f（对象宏：预处理期纯文本替换）\n", PI);
    printf("  LIMIT = %d\n", LIMIT);
    demo_note("对象宏无类型，只是替换文本；C89 常用它定义常量，现代 C 更推荐 const。");

    /* ---- 2. 函数式宏 ---- */
    demo_h3("2. 函数式宏（带参数的宏）");
    printf("  SQUARE(5)      = %d\n", SQUARE(5));
    printf("  SQUARE(3 + 2)  = %d（参数加括号：否则会展开成 3+2*3+2）\n",
           SQUARE(3 + 2));
    printf("  MAX(7, 3)      = %d\n", MAX(7, 3));
    printf("  IS_EVEN(8)     = %s\n", IS_EVEN(8) ? "是" : "否");

    demo_h3("2.1 宏的副作用陷阱");
    int m = 3;
    int r2 = MAX(m++, 2);
    printf("  MAX(m++, 2) 结果 = %d，m = %d\n", r2, m);
    demo_note("MAX(m++,2) 展开为 ((m++)>(2)?(m++):(2))，较大的实参被求值两次，"
              "m 从 3 变成 5。写宏时宁可多用一层括号。");

    demo_h3("2.2 # 字符串化 与 ## 记号粘贴");
    /* # 的用法（注释演示）：在宏体内写 #x，预处理时把实参变成 "x" */
    printf("  STR(hello) 展开为字符串 → %s\n", STR(hello));
    /* ## 的用法（注释演示）：a##b 把两个记号粘成一个新记号 temp1 */
    int CAT(temp, 1) = 99;            /* 预处理后变成：int temp1 = 99; */
    printf("  CAT(temp,1) 展开为 temp1 → %d\n", temp1);

    /* ---- 3. #undef ---- */
    demo_h3("3. #undef 取消宏");
#define TEMP 10
    printf("  定义 TEMP 后：#ifdef 成立，TEMP = %d\n", TEMP);
#undef TEMP
#ifdef TEMP
    printf("  此分支不会执行\n");
#else
    printf("  #undef 之后：#ifdef 不成立，宏已不存在\n");
#endif

    /* ---- 4/5. 条件编译 ---- */
    demo_h3("4/5. 条件编译");
#define FEATURE_X 1
#ifdef FEATURE_X
    printf("  #ifdef FEATURE_X：功能 X 启用\n");
#else
    printf("  #ifdef FEATURE_X：功能 X 未启用\n");
#endif

#ifndef FEATURE_Y
    printf("  #ifndef FEATURE_Y：功能 Y 未定义，走默认分支\n");
#endif

#if defined(FEATURE_X) && !defined(FEATURE_Y)
    printf("  #if defined(FEATURE_X) && !defined(FEATURE_Y)：成立\n");
#endif

#if LIMIT > 50
    printf("  #if LIMIT > 50：LIMIT = %d，成立（宏可用于常量表达式）\n", LIMIT);
#endif

    /* ---- 6. #include 与 guard ---- */
    demo_h3("6. #include 路径与防重复包含 guard");
    demo_wrap("#include <math.h> 在系统头文件目录搜索；#include \"demo.h\" 先在"
              "当前目录搜索（找不到再去系统目录）。头文件顶部用 #ifndef 包裹"
              "全部内容即可防止重复包含——即 guard 宏技巧：");
#ifdef DEMO_H
    printf("  demo.h 的 guard（#ifndef DEMO_H ... #endif）已生效\n");
#endif
    demo_note("guard：先 #ifndef 再 #define 最后 #endif，第二次包含时整个文件被跳过。");

    /* ---- 7. _Generic ---- */
    demo_h3("7. _Generic 通用选择表达式（C11）");
    demo_wrap("_Generic 是 C11 的“编译期类型分派”：根据控制表达式的类型，"
              "在多个结果中选择一个。 常与宏配合实现类似 C++ 重载的效果：");
    printf("  TYPE_NAME(42)    = %s\n", TYPE_NAME(42));
    printf("  TYPE_NAME(3.14)  = %s\n", TYPE_NAME(3.14));
    printf("  TYPE_NAME(\"hi\")  = %s（字符串字面量按 char* 匹配）\n", TYPE_NAME("hi"));
    printf("  TYPE_NAME(1.0f)  = %s（float 未列出，走 default）\n", TYPE_NAME(1.0f));

    /* ---- 8. inline 与 _Noreturn ---- */
    demo_h3("8. inline 内联函数 与 _Noreturn");
    printf("  triple(7) = %d（static inline：建议编译器内联展开）\n", triple(7));
    demo_wrap("_Noreturn（C11）修饰的函数承诺“永不返回”，多用于致命错误处理，"
              "函数体内最终以 exit() 终止。语法示例：");
    printf("      _Noreturn void fatal(void);\n");
    demo_wrap("编译器据此可以省略函数返回路径的清理代码。本演示不实际调用它，"
              "以免终止整个程序。");

    /* ---- 9. 变参函数 ---- */
    demo_h3("9. 变参函数（stdarg.h）");
    demo_wrap("用省略号 ... 声明可变参数，配合 va_list / va_start / va_arg / "
              "va_end 依次取出。注意：va_arg 指定的类型必须与实际传入的类型"
              "一致，否则是未定义行为。");
    printf("  sum_n(3, 1.5, 2.5, 3.0)      = %.1f\n", sum_n(3, 1.5, 2.5, 3.0));
    printf("  sum_n(4, 1.0, 2.0, 3.0, 4.0) = %.1f\n",
           sum_n(4, 1.0, 2.0, 3.0, 4.0));

    /* ---- 10. 数学库 ---- */
    demo_h3("10. 数学库（math.h，链接需 -lm）");
    printf("  sqrt(144.0)    = %.1f（平方根）\n", sqrt(144.0));
    printf("  pow(2.0, 10.0) = %.0f（2 的 10 次方）\n", pow(2.0, 10.0));
    printf("  fabs(-7.25)    = %.2f（浮点绝对值）\n", fabs(-7.25));

    /* ---- 11. 通用工具库 ---- */
    demo_h3("11. 通用工具库（stdlib.h）");
    demo_band("qsort：用比较函数对任意数组排序");
    int arr[] = {42, 7, 99, 3, 25, 11, 66};
    size_t n = sizeof(arr) / sizeof(arr[0]);
    qsort(arr, n, sizeof(arr[0]), cmp_int);
    printf("  排序前：42 7 99 3 25 11 66\n  排序后：");
    for (size_t i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    demo_band("rand / srand：伪随机数");
    srand(2026);                          /* 固定种子，结果可复现 */
    printf("  rand() %% 100 = %d\n", rand() % 100);
    printf("  rand() %% 100 = %d（srand 固定种子，两次运行结果相同）\n",
           rand() % 100);

    demo_band("abs / labs / atexit");
    printf("  abs(-42) = %d，labs(-123456L) = %ld\n", abs(-42), labs(-123456L));
    atexit(bye);
    printf("  已注册 atexit(bye)：程序正常退出时自动调用清理函数\n");

    demo_band("常用库函数总览");
    const char *h2[] = {"函数", "头文件", "作用"};
    const int   w2[] = {14, 10, 26};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"sqrt/pow/fabs", "math.h", "平方根/幂/绝对值"}, w2, 3, 0);
    demo_trow((const char *[]){"qsort", "stdlib.h", "快速排序（配合比较函数）"}, w2, 3, 0);
    demo_trow((const char *[]){"rand/srand", "stdlib.h", "伪随机数生成"}, w2, 3, 0);
    demo_trow((const char *[]){"abs/labs", "stdlib.h", "整数/长整数绝对值"}, w2, 3, 0);
    demo_trow((const char *[]){"exit/atexit", "stdlib.h", "终止程序/注册退出钩子"}, w2, 3, 0);
    demo_trow((const char *[]){"va_list 族", "stdarg.h", "变参函数（省略号参数）"}, w2, 3, 0);

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把 _Generic 类型分派、变参函数、qsort 与数学库组合成一个"
              "“迷你成绩统计”小程序：用 _Generic 按类型打印成绩、用变参函数"
              "求平均分、用 qsort 升序排序，再用数学库的 pow 和 sqrt 计算"
              "标准差。完整代码见本文件底部的 static demo_whole() 函数，"
              "可直接复制学习。");
    demo_band("示例：迷你成绩统计（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第16章 结束：预处理器与标准库是高效编程的利器，第17章进入数据结构实现");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（迷你成绩统计）
 * 组合第16章知识点：_Generic 按类型分派打印、变参函数求平均、
 * qsort + 比较函数升序排序、数学库 pow / sqrt 计算标准差。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static void show_int(int v)
{
    printf("%d", v);
}

static void show_dbl(double v)
{
    printf("%.1f", v);
}

#define SHOW(x) _Generic((x), int: show_int, double: show_dbl)(x)

/* 变参函数：求 n 个 double 的平均分 */
static double avg(int n, ...)
{
    va_list ap;
    double s = 0.0;
    va_start(ap, n);
    for (int i = 0; i < n; i++)
        s += va_arg(ap, double);
    va_end(ap);
    return s / n;
}

/* qsort 比较函数（static）：double 升序 */
static int cmp_dbl(const void *a, const void *b)
{
    double x = *(const double *)a;
    double y = *(const double *)b;
    return (x > y) - (x < y);
}

static void demo_whole(void)
{
    double scores[] = {88.5, 72.0, 95.5, 60.0, 81.5};
    int n = (int)(sizeof(scores) / sizeof(scores[0]));

    printf("  _Generic 类型分派：SHOW(3) = "); SHOW(3);
    printf("，SHOW(3.5) = "); SHOW(3.5); printf("\n");

    printf("  成绩：");
    for (int i = 0; i < n; i++) { SHOW(scores[i]); printf(" "); }
    printf("\n");
    printf("  平均分（变参函数 avg）= %.1f\n", avg(5, 88.5, 72.0, 95.5, 60.0, 81.5));

    qsort(scores, (size_t)n, sizeof(double), cmp_dbl);
    printf("  qsort 升序后：");
    for (int i = 0; i < n; i++) { SHOW(scores[i]); printf(" "); }
    printf("\n");

    double mean = avg(5, 88.5, 72.0, 95.5, 60.0, 81.5);
    double var = 0.0;
    for (int i = 0; i < n; i++)
        var += pow(scores[i] - mean, 2.0);
    printf("  标准差（pow + sqrt 数学库）≈ %.2f\n", sqrt(var / n));
}
