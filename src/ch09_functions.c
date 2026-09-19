/*
 * ch09_functions.c —— 第9章 函数
 *
 * 覆盖《C Primer Plus》第9章全部知识点：
 *   1. 函数原型与 ANSI 原型
 *   2. 函数定义：返回值类型 + 函数名 + 形参表 + 函数体
 *   3. 形参与实参
 *   4. return 的用法
 *   5. 按值传递：形参是实参的副本
 *   6. 局部变量与块作用域（内层遮蔽外层）
 *   7. 递归：步骤拆解（factorial）
 *   8. 二分递归：Fibonacci
 *   9. 函数声明位置
 *
 * 本文件零交互，全部演示真实运行并打印结果。
 * 辅助函数全部 static，避免外部链接污染。
 */

#include "demo.h"

/* ---- 辅助函数：原型集中声明（演示“函数声明位置”） ---- */
static int  add(int a, int b);
static long factorial(int n);
static int  fib(int n);
static int  try_change(int x);
static void hanoi(int n, char from, char via, char to);   /* 综合示例：汉诺塔 */
static void demo_whole(void);

/* 统计 fib 的调用次数（演示二分递归的指数膨胀） */
static int fib_calls = 0;

/* ---- 函数定义 ---- */
static int add(int a, int b)
{
    return a + b;
}

static long factorial(int n)
{
    if (n <= 1)
        return 1;              /* 基线条件：递归终止 */
    return n * factorial(n - 1);   /* 递归调用：向基线逼近 */
}

static int fib(int n)
{
    fib_calls++;
    if (n <= 1)
        return n;              /* 基线：fib(0)=0, fib(1)=1 */
    return fib(n - 1) + fib(n - 2);   /* 二分递归：一分为二 */
}

static int try_change(int x)
{
    return x + 10;             /* 只修改形参副本 */
}

void run_ch09(void)
{
    demo_title("第9章 函数");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "函数原型与 ANSI 原型");
    demo_pt(2, "函数定义的结构");
    demo_pt(3, "形参与实参");
    demo_pt(4, "return 的用法");
    demo_pt(5, "按值传递：形参是实参的副本");
    demo_pt(6, "局部变量与块作用域");
    demo_pt(7, "递归：步骤拆解");
    demo_pt(8, "二分递归：Fibonacci");
    demo_pt(9, "函数声明位置");
    demo_line("-");

    /* ---- 1. 函数原型 ---- */
    demo_h3("1. 函数原型与 ANSI 原型");
    demo_wrap("函数原型（prototype）声明函数的返回类型、名字与形参类型，让"
              "编译器在调用前就能检查参数个数与类型。ANSI/ISO C 的原型写法："
              "type name(形参类型表);。K&R 时代不写参数类型的旧式声明已废弃。");
    printf("  本文件顶部原型：static int add(int a, int b);\n");
    printf("  调用 add(3, 4) 的结果 = %d\n", add(3, 4));
    demo_kv("add(3, 4)", "7");

    /* ---- 2. 函数定义 ---- */
    demo_h3("2. 函数定义的结构");
    demo_wrap("定义是函数的完整实现：返回值类型 函数名(形参表) { 函数体 }。"
              "返回类型 void 表示不返回值；无参函数应写作 (void) 而不是 ()。"
              "定义里的形参是局部变量，函数体是复合语句。");
    printf("  int add(int a, int b) { return a + b; }   ← 完整定义\n");
    printf("  定义与原型必须一致：返回类型、函数名、形参类型逐一对应\n");

    /* ---- 3. 形参与实参 ---- */
    demo_h3("3. 形参与实参");
    demo_wrap("形参（parameter）是定义/原型括号里的变量；实参（argument）是"
              "调用时传入的值。调用 add(3, 4) 时，3 和 4 是实参，被拷贝给形参"
              "a、b。实参与形参的个数、类型要匹配（不匹配时编译器报警告）。");
    demo_band("形参 / 实参对照");
    const char *h1[] = {"项", "内容", "说明"};
    const int   w1[] = {6, 22, 24};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"原型", "int add(int a, int b);", "a、b 是形参"},
              w1, 3, 0);
    demo_trow((const char *[]){"调用", "add(3, 4)", "3、4 是实参"},
              w1, 3, 0);
    demo_trow((const char *[]){"结果", "返回 7", "实参拷贝进形参后运算"},
              w1, 3, 0);

    /* ---- 4. return ---- */
    demo_h3("4. return 的用法");
    demo_wrap("return 表达式; 立即结束函数并把值返回给调用者；return;（不带值）"
              "用于 void 函数提前结束。函数一旦执行到 return 或函数体末尾就"
              "返回。返回类型与 return 表达式的类型不一致时会被自动转换。");
    printf("  factorial(5) 的 return 链：5 × factorial(4) …… 逐层返回\n");
    printf("  add(3, 4) 执行 return a + b，把 7 交回调用处\n");

    /* ---- 5. 按值传递 ---- */
    demo_h3("5. 按值传递：形参是实参的副本");
    demo_wrap("C 的参数按值传递：实参的值被拷贝给形参，函数内修改形参不会"
              "影响实参。想真正修改实参必须传地址（指针，第10章）。下面演示"
              "修改形参不影响实参。");
    {
        int a = 5;
        int r = try_change(a);      /* 形参 x 被改成 15，a 不受影响 */
        printf("  try_change(5) 返回 %d，实参 a 仍为 %d（未被修改）\n", r, a);
    }
    demo_note("这就是“形参是实参的副本”：函数内 x += 10 只改了副本。"
              "数组名作实参是唯一的例外（退化为指针），第10章详述。");

    /* ---- 6. 局部变量与块作用域 ---- */
    demo_h3("6. 局部变量与块作用域");
    demo_wrap("函数内声明的变量是局部变量（自动存储期），只在所在块（花括号"
              "内）可见；内层块可声明同名变量遮蔽外层。块结束变量即失效。");
    {
        int n = 1;
        printf("  外层块 n = %d\n", n);
        {
            int n = 2;              /* 遮蔽外层同名变量 */
            printf("  内层块 n = %d（遮蔽外层）\n", n);
        }
        printf("  离开内层块后 n = %d（恢复外层值）\n", n);
    }

    /* ---- 7. 递归 ---- */
    demo_h3("7. 递归：步骤拆解");
    demo_wrap("递归是函数调用自身。必须满足两个条件：1) 每次递归调用都向"
              "终止条件逼近；2) 有明确的终止条件（基线条件）。以 factorial(n) "
              "= n × factorial(n-1) 为例，factorial(4) 的展开过程：");
    demo_band("factorial(4) 递归展开");
    printf("  factorial(4) = 4 × factorial(3)\n");
    printf("              = 4 × (3 × factorial(2))\n");
    printf("              = 4 × (3 × (2 × factorial(1)))\n");
    printf("              = 4 × (3 × (2 × 1))\n");
    printf("              = 24\n");
    printf("  实际计算：factorial(10) = %ld\n", factorial(10));
    demo_kv("factorial(10)", "3628800");
    demo_note("每一层递归都持有自己的局部变量副本，直到基线条件后开始“回溯”"
              "逐层返回。层数过深会耗尽栈空间，超深递归要慎用。");

    /* ---- 8. 二分递归 ---- */
    demo_h3("8. 二分递归：Fibonacci");
    demo_wrap("fib(n) = fib(n-1) + fib(n-2) 是“二分递归”的典型：每次调用又"
              "分出两个调用，调用树呈指数膨胀，因此这种简单写法效率极低。"
              "调用次数 ≈ 2 的 n 次方。");
    {
        int n = 20;
        int r;
        fib_calls = 0;              /* 重置计数器 */
        r = fib(n);
        printf("  fib(%d) = %d\n", n, r);
        printf("  计算过程中 fib 函数被调用了 %d 次\n", fib_calls);
    }
    demo_note("fib(20) 就需要 2 万多次调用；fib(40) 约 3 亿次。实际工程应改"
              "用迭代或记忆化（把已算结果存起来，第10章数组可做）。");

    /* ---- 9. 函数声明位置 ---- */
    demo_h3("9. 函数声明位置");
    demo_wrap("调用函数之前必须有声明（原型）。习惯做法：原型集中在文件顶部"
              "或头文件里，定义放在后面；也可在调用处之前临时声明，但分散"
              "声明不易维护。本文件把 4 个辅助函数的原型集中放在 run_ch09 "
              "之前，定义紧随其后。");
    printf("  文件结构：原型（顶部）→ 定义（中部）→ run_ch09（调用）\n");

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("下面把本章知识点组合成一个完整的小程序：汉诺塔问题——把 n 个盘子"
              "从 A 柱借助 B 柱移到 C 柱。移动规则用递归实现：每层递归持有自己的 "
              "n/from/via/to 形参副本，正是按值传递；全局计数器记录总步数，顺带"
              "复习函数原型、定义与调用的完整流程。完整代码见本文件底部的 "
              "static demo_whole() 函数，可直接复制学习。");
    demo_band("示例：汉诺塔移动步骤（3 个盘子，A → C，运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第9章 结束：函数是代码复用的核心，下一章学数组与指针");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（本章语法组合示例，可整段复制运行）
 * 组合知识点：函数原型 / 定义 / 调用、按值传递、递归（双递归分支）
 * ================================================================ */
static int move_count = 0;

static void hanoi(int n, char from, char via, char to)
{
    if (n == 1) {
        printf("    把盘 1 从 %c 移到 %c\n", from, to);
        move_count++;
    } else {
        hanoi(n - 1, from, to, via);
        printf("    把盘 %d 从 %c 移到 %c\n", n, from, to);
        move_count++;
        hanoi(n - 1, via, from, to);
    }
}

static void demo_whole(void)
{
    move_count = 0;
    printf("  汉诺塔：3 个盘子从 A 移到 C（递归 + 按值传递）：\n");
    hanoi(3, 'A', 'B', 'C');
    printf("  共移动 %d 步（最少步数 = 2^3 - 1 = 7）\n", move_count);
}
