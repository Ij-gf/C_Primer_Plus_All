/*
 * ch02_intro.c —— 第2章 初步认识C语言
 *
 * 覆盖《C Primer Plus》第2章全部知识点：
 *   1. 程序基本结构：main 函数、花括号、语句与分号
 *   2. 标准头文件与 #include 预处理指令
 *   3. 注释的两种形式：// 行注释 与 块注释
 *   4. 变量声明与赋值
 *   5. printf 首次使用（%d 转换说明）
 *   6. 自定义函数：函数原型与定义、return 语句
 *   7. 多函数程序的调用组织
 *   8. 调试概念：语法错误、语义错误、编译警告
 *
 * 编译：gcc -std=c11 -Wall -Wextra ch02_intro.c -o ch02
 */

#include "demo.h"

/* 自定义函数原型：调用之前必须先让编译器看到签名 */
static int square(int n);        /* 带参、带返回值 */
static int add(int a, int b);    /* 带参、带返回值 */
static int get_answer(void);     /* 无参、有返回值 */

/* 综合示例：完整小程序（第2章：程序结构 + 自定义函数 + 赋值 + printf） */
static void demo_whole(void);                 /* 充当 main，调用下面两个函数 */
static double feet_to_cm(double ft);          /* 有返回值：英尺转厘米 */
static void print_cm_note(double cm);         /* 无返回值：输出换算说明 */

void run_ch02(void)
{
    demo_title("第2章 初步认识C语言");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "程序基本结构：main 函数、花括号、语句与分号");
    demo_pt(2, "标准头文件与 #include 预处理指令");
    demo_pt(3, "注释的两种形式：// 行注释 与 块注释");
    demo_pt(4, "变量声明与赋值");
    demo_pt(5, "printf 首次使用");
    demo_pt(6, "自定义函数：原型、定义、return");
    demo_pt(7, "多函数程序的调用组织");
    demo_pt(8, "调试概念：语法错误、语义错误、警告");
    demo_line("-");

    /* ---- 1. 程序基本结构 ---- */
    demo_h3("1. 程序基本结构");
    demo_wrap("C 程序由一个或多个函数组成，其中 main 函数是入口：程序总是从 "
              "main 的第一条语句开始执行。函数体用一对花括号 {} 括起来，"
              "语句以分号 ; 结尾。");
    demo_band("一个最小程序的组成");
    const char *h1[] = {"组成", "示例", "说明"};
    const int   w1[] = {14, 20, 24};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"#include 指令", "#include <stdio.h>", "引入头文件"},
              w1, 3, 0);
    demo_trow((const char *[]){"main 函数", "int main(void)", "程序入口点"},
              w1, 3, 0);
    demo_trow((const char *[]){"函数体", "{ ... }", "花括号括起语句块"},
              w1, 3, 0);
    demo_trow((const char *[]){"语句", "printf(\"...\");", "以分号结尾"},
              w1, 3, 0);

    /* ---- 2. 头文件与 #include ---- */
    demo_h3("2. 标准头文件与 #include");
    demo_wrap("#include 是预处理指令：编译前把指定头文件的内容原样插入到这一"
              "行。stdio.h 提供 printf 等输入输出函数声明，limits.h、float.h "
              "提供各类型极值，string.h 提供字符串函数。本项目统一由 "
              "demo.h 聚合引入。");

    /* ---- 3. 注释 ---- */
    demo_h3("3. 注释的两种形式");
    demo_band("注释演示");
    printf("  // 这是行注释，从 // 到行尾结束（C99 起标准支持）\n");
    printf("  /* 这是块注释，可以跨行 */\n");
    demo_note("块注释不能嵌套：遇到第一个 */ 即结束。注释会被预处理器"
              "替换为一个空格。");

    /* ---- 4. 变量声明与赋值 ---- */
    demo_h3("4. 变量声明与赋值");
    int num;                 /* 先声明：分配一块 int 空间 */
    num = 1;                 /* 再赋值 */
    printf("  int num; 然后 num = 1       → num = %d\n", num);
    num = num + 2;
    printf("  num = num + 2               → num = %d\n", num);
    int toes = 10;           /* 声明的同时初始化 */
    printf("  int toes = 10（声明即初始化）→ toes = %d\n", toes);
    demo_note("C11 允许在语句块内任意位置声明变量；未初始化变量值是随机"
              "的，务必先赋值。");

    /* ---- 5. printf 首次使用 ---- */
    demo_h3("5. printf 首次使用");
    printf("  %sI am a simple %s", K_GRN, K_RST);
    printf("computer.\n");
    printf("  我的数字是 %d。\n", num);
    demo_note("printf 格式串里的 %d 是转换说明：把后面的整数值按十进制"
              "打印出来。");

    /* ---- 6. 自定义函数 ---- */
    demo_h3("6. 自定义函数：原型、定义与 return");
    demo_wrap("调用函数之前，必须先让编译器看到它的原型——原型给出函数名、"
              "参数类型与返回值类型，以分号结尾；定义则包含函数体。return "
              "语句把结果值送回调用处。");
    printf("  int square(int n);                  ← 函数原型\n");
    printf("  int square(int n) { return n * n; } ← 函数定义\n");
    demo_band("自定义函数实跑");
    printf("  square(5)    = %d\n", square(5));
    printf("  add(3, 4)    = %d\n", add(3, 4));
    printf("  get_answer() = %d\n", get_answer());

    /* ---- 7. 多函数程序 ---- */
    demo_h3("7. 多函数程序");
    demo_wrap("一个程序可以拆成多个小函数，每个函数只做一件事，main 负责调"
              "用它们。函数彼此独立、便于复用，是模块化编程的基础。");
    demo_band("本演示的函数组织");
    const char *h2[] = {"函数", "原型", "作用"};
    const int   w2[] = {10, 24, 24};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"main", "int main(void)", "入口，依次调用各函数"},
              w2, 3, 0);
    demo_trow((const char *[]){"square", "int square(int n)", "返回 n 的平方"},
              w2, 3, 0);
    demo_trow((const char *[]){"add", "int add(int a, int b)", "返回 a + b"},
              w2, 3, 0);
    demo_trow((const char *[]){"get_answer", "int get_answer(void)", "无参，返回 42"},
              w2, 3, 0);

    /* ---- 8. 调试概念 ---- */
    demo_h3("8. 调试概念");
    demo_wrap("程序出错大致分三类：语法错误能被编译器立即发现；语义错误是编"
              "译通过但逻辑不对；另外编译器还会给出警告，提示可疑写法。");
    demo_kv("语法错误", "如漏写分号、括号不匹配，编译直接报错");
    demo_kv("语义错误", "如把 + 写成 -，输出与预期不符");
    demo_kv("编译警告", "如声明了未使用的变量，能运行但应修复");
    demo_note("本项目编译一律开启 -Wall -Wextra 并要求零警告，从源头减少"
              "调试成本。");

    /* ---- 9. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把本章的程序结构、main 入口、自定义函数（有/无返回值）、变量"
              "声明赋值与 printf 输出组合成一个完整小程序：demo_whole 充当 "
              "main，依次调用两个自定义函数完成“身高英尺转厘米”换算——"
              "feet_to_cm 带回返回值，print_cm_note 只打印不返回。"
              "完整代码见本文件底部的 static demo_whole() 函数，可直接复制学习。");
    demo_band("示例：身高英尺转厘米的完整小程序（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第2章 结束：掌握了程序骨架，下一章进入数据类型");
    printf("\n");
}

/* ---- 函数定义 ---- */
static int square(int n) { return n * n; }
static int add(int a, int b) { return a + b; }
static int get_answer(void) { return 42; }

/* ================================================================
 * 综合示例：完整小程序（身高英尺转厘米）
 * demo_whole 充当 main：声明赋值 → 调用有返回值函数 feet_to_cm →
 * 调用无返回值函数 print_cm_note。可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static double feet_to_cm(double ft)
{
    return ft * 30.48;           /* 1 英尺 = 30.48 厘米 */
}

static void print_cm_note(double cm)
{
    printf("  换算完成：%.1f 厘米（%s）\n", cm,
           cm >= 100.0 ? "已超过一米" : "不足一米");
}

static void demo_whole(void)
{
    double feet = 5.7;            /* 变量声明与赋值 */
    double inches = 3.0;          /* 另加 3 英寸 */
    double cm = feet_to_cm(feet) + inches * 2.54; /* 调用函数并组合计算 */
    printf("  身高 %.1f 英尺 %.1f 英寸 = %.1f 厘米\n", feet, inches, cm);
    print_cm_note(cm);            /* 调用无返回值的自定义函数 */
}
