/*
 * ch01_intro.c —— 第1章 预备知识
 *
 * 覆盖《C Primer Plus》第1章的全部知识点：
 *   1. C 语言的发展与特点（极简概述）
 *   2. 程序的生成流程：预处理 → 编译 → 汇编 → 链接
 *   3. 源文件与多文件程序的组织
 *   4. 标识符（identifier）的命名规则
 *   5. 关键字（keyword）完整清单：C89 32 个 + C99 5 个 + C11 7 个
 *   6. 注释的写法与本项目统一头注释风格
 *
 * 本文件同时是"排版风格示范"：所有章节都必须使用 demo.h 提供的
 * demo_title / demo_h2 / demo_h3 / demo_pt / demo_kv / demo_trow /
 * demo_wrap / demo_note / demo_band 等工具输出，保证全项目一致。
 */

#include "demo.h"

/* 综合示例：完整小程序（第1章知识点：注释 + 标识符 + 简单输出） */
static void demo_whole(void);

void run_ch01(void)
{
    demo_title("第1章 预备知识");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "C 语言概述与特点");
    demo_pt(2, "程序的生成流程：预处理、编译、汇编、链接");
    demo_pt(3, "源文件命名与多文件程序组织");
    demo_pt(4, "标识符命名规则");
    demo_pt(5, "关键字完整清单（C89/C99/C11 共 44 个）");
    demo_pt(6, "注释写法与头注释规范");
    demo_line("-");

    /* ---- 1. 概述 ---- */
    demo_h3("1. C 语言概述");
    demo_wrap("C 语言由 Dennis Ritchie 于 1972 年在贝尔实验室设计，用于重写 "
              "UNIX 操作系统。它是一门中层语言：既有高级语言的表达力，又能"
              "直接操作内存与硬件，是操作系统、嵌入式、驱动开发的主流语言。"
              "《C Primer Plus》强调以通俗易懂的方式讲透语法，本项目的章节"
              "划分即按该书第 6 版目录进行。");
    demo_kv("创始人", "Dennis Ritchie（丹尼斯·里奇）");
    demo_kv("诞生年份", "1972 年");
    demo_kv("主要标准", "C89/C90、C99、C11、C17、C23");
    demo_kv("典型应用", "操作系统、嵌入式、编译器、数据库");

    /* ---- 2. 生成流程 ---- */
    demo_h3("2. 程序生成流程（四个阶段）");
    demo_wrap("源代码（.c）到可执行文件要经过四个阶段，可用 gcc -v 观察"
              "完整过程。本项目统一使用 gcc 的 -std=c11 编译。");
    demo_band("编译流程演示");
    const char *h1[] = {"阶段", "产物", "作用"};
    const int   w1[] = {10, 14, 26};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"预处理", "hello.i", "展开 #include 与 #define"},
              w1, 3, 0);
    demo_trow((const char *[]){"编译", "hello.s", "生成汇编代码"},
              w1, 3, 0);
    demo_trow((const char *[]){"汇编", "hello.o", "生成机器码目标文件"},
              w1, 3, 0);
    demo_trow((const char *[]){"链接", "hello.exe", "合并库与目标文件"},
              w1, 3, 0);

    /* ---- 3. 程序组织 ---- */
    demo_h3("3. 源文件与多文件程序组织");
    demo_wrap("一个大型程序通常拆成多个 .c 文件与 .h 头文件：头文件放声明与"
              "宏，源文件放实现。本项目正是这样的结构：include/demo.h 是公共"
              "头文件，src/ 下每个章节一个 .c 文件，main.c 负责编排顺序。");

    /* ---- 4. 标识符 ---- */
    demo_h3("4. 标识符（identifier）命名规则");
    demo_wrap("标识符是变量、函数、类型等的名字，必须遵守以下规则：只能由"
              "字母、数字、下划线组成；不能以数字开头；不能与关键字重名；"
              "大小写敏感。C 标准只保证外部标识符前 31 个字符有意义。");
    demo_band("合法 / 非法对照");
    const char *h2[] = {"合法", "非法", "原因"};
    const int   w2[] = {18, 14, 20};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"count", "2count", "不能以数字开头"},
              w2, 3, 0);
    demo_trow((const char *[]){"_tmp", "int", "int 是关键字"},
              w2, 3, 0);
    demo_trow((const char *[]){"myVar", "my-var", "不能含减号"},
              w2, 3, 0);
    demo_trow((const char *[]){"MAX_SIZE", "my var", "不能含空格"},
              w2, 3, 0);

    /* ---- 5. 关键字全表 ---- */
    demo_h3("5. 关键字完整清单（44 个）");
    demo_wrap("关键字是语言保留字，不能用作标识符。下表列出 C89/C99/C11 "
              "全部 44 个标准关键字，覆盖贯穿全书各章。");
    demo_band("C89 基本关键字（32 个）");
    const char *h3[] = {"类别", "关键字"};
    const int   w3[] = {14, 46};
    demo_trow(h3, w3, 2, 1);
    demo_trow((const char *[]){"类型", "int char float double void"},
              w3, 2, 0);
    demo_trow((const char *[]){"修饰", "short long signed unsigned const"},
              w3, 2, 0);
    demo_trow((const char *[]){"存储", "auto register static extern"},
              w3, 2, 0);
    demo_trow((const char *[]){"控制", "if else switch case default for"},
              w3, 2, 0);
    demo_trow((const char *[]){"循环", "while do break continue return"},
              w3, 2, 0);
    demo_trow((const char *[]){"其他", "struct union enum typedef goto"},
              w3, 2, 0);
    demo_trow((const char *[]){"运算符", "sizeof"},
              w3, 2, 0);
    demo_note("说明：C89 的 32 个关键字是 auto break case char const continue "
              "default do double else enum extern float for goto if int long "
              "register return short signed sizeof static struct switch "
              "typedef union unsigned void volatile while。");

    demo_band("C99 新增（5 个）与 C11 新增（7 个）");
    const char *h4[] = {"标准", "关键字", "用途"};
    const int   w4[] = {8, 22, 30};
    demo_trow(h4, w4, 3, 1);
    demo_trow((const char *[]){"C99", "_Bool", "布尔类型"},
              w4, 3, 0);
    demo_trow((const char *[]){"C99", "_Complex", "复数类型"},
              w4, 3, 0);
    demo_trow((const char *[]){"C99", "_Imaginary", "纯虚数类型"},
              w4, 3, 0);
    demo_trow((const char *[]){"C99", "inline", "建议内联函数"},
              w4, 3, 0);
    demo_trow((const char *[]){"C99", "restrict", "指针唯一访问修饰"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Alignas", "对齐控制"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Alignof", "查询对齐要求"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Atomic", "原子类型"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Generic", "泛型选择"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Noreturn", "函数不返回"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Static_assert", "编译期断言"},
              w4, 3, 0);
    demo_trow((const char *[]){"C11", "_Thread_local", "线程局部存储"},
              w4, 3, 0);
    demo_note("本项目全程使用 C11 标准编译（gcc -std=c11），其中 _Generic、"
              "_Static_assert 等特性在第16章有专门演示。");

    /* ---- 6. 注释 ---- */
    demo_h3("6. 注释的写法");
    demo_wrap("C 支持两种注释：/* 块注释 */（可跨行，不能嵌套）和 // 行注释"
              "（从 // 到行尾，C99 起标准支持）。每个源文件头部都应有说明性"
              "注释，说明文件用途与编译方式——本项目所有章节文件都遵循这一"
              "风格。");

    /* ---- 7. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把本章的注释写法、标识符命名规则与 printf 简单输出组合成一个"
              "真正可运行的小程序，从源码就能直接看出第1章的每个知识点："
              "块注释与行注释说明程序意图，变量命名遵循标识符规则，经过"
              "预处理、编译、汇编、链接四个阶段后由 printf 打印结果。"
              "完整代码见本文件底部的 static demo_whole() 函数，可直接复制学习。");
    demo_band("示例：注释 + 标识符 + 输出的完整小程序（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第1章 结束：以上为全书预备知识，下一章开始进入语法正文");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序
 * 本函数即“示例程序”：块注释 + 行注释、合法标识符、声明与赋值、
 * printf 简单输出。可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static void demo_whole(void)
{
    /* 块注释：本小程序演示第1章知识点——注释、标识符与简单输出 */
    int chapterNum = 1;         /* 标识符：字母开头，大小写敏感 */
    int bookCount = 6;          /* 标识符：字母/数字/下划线组成 */
    int total;                  /* 先声明：分配一块 int 空间 */
    total = chapterNum + bookCount; /* 后赋值：编译链接后运行 */
    printf("  chapterNum = %d\n", chapterNum);
    printf("  bookCount  = %d\n", bookCount);
    printf("  total      = %d\n", total);
    // 行注释：程序到这里结束
    printf("  注释 + 标识符 + 输出：第1章知识点已全部串起\n");
}
