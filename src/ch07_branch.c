/*
 * ch07_branch.c —— 第7章 C控制语句：分支和跳转
 *
 * 覆盖《C Primer Plus》第7章全部知识点：
 *   1. if / if else / else if 链（成绩分段演示）
 *   2. 逻辑运算符 && || ! 与短路求值
 *   3. ctype.h 字符分类函数
 *   4. 条件运算符 ?:
 *   5. switch 与 case 标签：default、无 break 贯穿、整型标签
 *   6. break / continue 跳转
 *   7. goto 跳出嵌套循环
 *
 * 本文件零交互，全部演示真实运行并打印结果。
 */

#include "demo.h"

/* 综合示例辅助函数（定义见文件底部） */
static void demo_whole(void);

/* 辅助函数：用 switch 把数字 1~7 翻译成星期几（演示整型标签与 default） */
static void print_day(int day)
{
    switch (day) {
    case 1:  printf("星期一");   break;
    case 2:  printf("星期二");   break;
    case 3:  printf("星期三");   break;
    case 4:  printf("星期四");   break;
    case 5:  printf("星期五");   break;
    case 6:  printf("星期六");   break;
    case 7:  printf("星期日");   break;
    default: printf("非法输入（仅 1~7）");
    }
    printf("\n");
}

void run_ch07(void)
{
    demo_title("第7章 C控制语句：分支和跳转");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "if / if else / else if 链");
    demo_pt(2, "逻辑运算符 && || ! 与短路求值");
    demo_pt(3, "ctype.h 字符分类函数");
    demo_pt(4, "条件运算符 ?:");
    demo_pt(5, "switch 与 case 标签（default / 贯穿 / 整型标签）");
    demo_pt(6, "break / continue 跳转");
    demo_pt(7, "goto 跳出嵌套循环");
    demo_line("-");

    /* ---- 1. if / if else / else if 链 ---- */
    demo_h3("1. if / if else / else if 链");
    demo_wrap("if (条件) 语句 是最简单的分支；if else 提供两条路径；多个 else "
              "if 组成多分支链，自上而下匹配第一个为真的条件，命中即止。下面"
              "用成绩分段演示：≥90 优秀，≥80 良好，≥70 中等，≥60 及格，否则"
              "不及格。");
    {
        int score = 86;
        const char *grade;
        if (score >= 90)      grade = "优秀";
        else if (score >= 80) grade = "良好";
        else if (score >= 70) grade = "中等";
        else if (score >= 60) grade = "及格";
        else                  grade = "不及格";
        printf("  成绩 %d 分 → %s\n", score, grade);
        demo_kv("86 分", "良好");
        score = 45;
        if (score >= 90)      grade = "优秀";
        else if (score >= 80) grade = "良好";
        else if (score >= 70) grade = "中等";
        else if (score >= 60) grade = "及格";
        else                  grade = "不及格";
        printf("  成绩 %d 分 → %s\n", score, grade);
        demo_kv("45 分", "不及格");
    }
    demo_note("else 与最近的未配对 if 结合；if 后若只有一条语句可省花括号，"
              "但多语句必须用 { } 括成复合语句。");

    /* ---- 2. 逻辑运算符与短路 ---- */
    demo_h3("2. 逻辑运算符与短路求值");
    demo_wrap("&& 逻辑与、|| 逻辑或、! 逻辑非。&& 与 || 具有短路特性：左侧"
              "结果已能决定整体值时，右侧不再求值。短路常用来做防御式判断，"
              "例如先检查除数不为 0 再执行除法。");
    {
        int a = 0, b = 0;
        int r = (a != 0) && (b = 10);   /* a 为假，右侧不执行，b 保持 0 */
        printf("  (a!=0) && (b=10) → 结果 %d，b 仍为 %d（右侧被短路）\n", r, b);
        r = (a == 0) || (b = 20);       /* a==0 为真，右侧不执行，b 保持 0 */
        printf("  (a==0) || (b=20) → 结果 %d，b 仍为 %d（右侧被短路）\n", r, b);
        printf("  真值表：!0 = %d，!7 = %d（非 0 取反得 0）\n", !0, !7);
    }
    demo_note("优先级：! 高于 && 高于 ||。典型用法：x >= 0 && x < N 判断下标"
              "范围；if (p != NULL && *p == 'A') 先查指针再解引用。");

    /* ---- 3. ctype.h ---- */
    demo_h3("3. ctype.h 字符分类函数");
    demo_wrap("ctype.h 提供字符分类与转换函数，参数为 int（以便容纳 EOF）。"
              "常用：isalpha 字母、isdigit 数字、isalnum 字母或数字、isspace "
              "空白、isupper/islower 大小写；toupper/tolower 负责大小写转换。");
    demo_band("字符分类演示（对 'a' '5' ' ' 'A' 四个字符）");
    const char *h1[] = {"函数", "'a'", "'5'", "' '", "'A'"};
    const int   w1[] = {10, 5, 5, 5, 5};
    demo_trow(h1, w1, 5, 1);
    demo_trow((const char *[]){"isalpha", "1", "0", "0", "1"}, w1, 5, 0);
    demo_trow((const char *[]){"isdigit", "0", "1", "0", "0"}, w1, 5, 0);
    demo_trow((const char *[]){"isspace", "0", "0", "1", "0"}, w1, 5, 0);
    demo_trow((const char *[]){"isupper", "0", "0", "0", "1"}, w1, 5, 0);
    demo_trow((const char *[]){"toupper", "'A'", "'5'", "' '", "'A'"}, w1, 5, 0);
    demo_note("分类函数返回非 0 即真，表中 1 表示真、0 表示假；toupper 对"
              "非字母原样返回。isupper('a') = 0，isalpha('a') = 1。");

    /* ---- 4. 条件运算符 ---- */
    demo_h3("4. 条件运算符 ?:");
    demo_wrap("表达式 条件 ? 值1 : 值2 —— 条件为真取 值1，否则取 值2。它是"
              "if-else 的紧凑表达式形式，可出现在赋值右侧或作为实参。可嵌套"
              "但可读性差，慎用。");
    {
        int x = 7;
        const char *parity = (x % 2 == 0) ? "偶数" : "奇数";
        printf("  %d 是%s（x %% 2 == 0 ? “偶数” : “奇数”）\n", x, parity);
        int max = (10 > 20) ? 10 : 20;
        printf("  (10 > 20) ? 10 : 20 → %d\n", max);
        int y = -3;
        printf("  abs 技巧：%d < 0 取反 → %d（y < 0 ? -y : y）\n", y,
               (y < 0) ? -y : y);
    }
    demo_note("?: 优先级仅高于赋值与逗号，所以多数表达式需要加括号；"
              "三目嵌套（a?b:c?d:e）极难读，建议改用 if-else。");

    /* ---- 5. switch ---- */
    demo_h3("5. switch 与 case 标签");
    demo_wrap("switch (整型表达式) 按 case 标签跳转：case 后必须是整型常量"
              "表达式；break 跳出整个 switch；没有匹配的标签时执行 default；"
              "漏写 break 会发生“贯穿”（fall-through），把后续 case 依次执行。");
    demo_band("switch 输出星期（整型标签 1~7，含 default）");
    printf("  day = 4 → ");
    print_day(4);
    printf("  day = 9 → ");
    print_day(9);
    demo_kv("switch 标签", "整型常量表达式，如 1、'A'");
    demo_band("无 break 的贯穿效果（fall-through）");
    {
        int c = 2;
        printf("  c = %d 时：", c);
        switch (c) {
        case 1: printf("case1 ");
                /* fall through */
        case 2: printf("case2 ");   /* 故意不写 break，演示贯穿 */
                /* fall through */
        case 3: printf("case3 ");
                /* fall through */
        default: printf("default ");
        }
        printf("（从 case2 一路贯穿到 default）\n");
    }
    demo_note("case 标签不能重复；多个标签可共用一个语句块，如 case 1: case 2: "
              "同一处理。贯穿有时刻意使用：如把多个值归为同一分支后 break。");

    /* ---- 6. break / continue ---- */
    demo_h3("6. break / continue");
    demo_wrap("break 立即退出所在循环或 switch；continue 跳过本次循环剩余"
              "语句，直接进入下一次迭代。continue 只作用于最近的循环，不能"
              "用于 switch 之外跳转。");
    {
        printf("  1~10 跳过偶数（continue）：");
        for (int i = 1; i <= 10; i++) {
            if (i % 2 == 0)
                continue;
            printf("%d ", i);
        }
        printf("\n");
        int found = 0;
        for (int i = 1; i <= 10; i++) {
            if (i * i > 50) {          /* 找第一个平方大于 50 的数 */
                found = i;
                break;
            }
        }
        printf("  第一个 i*i>50 的是 i = %d（break 提前终止循环）\n", found);
    }

    /* ---- 7. goto ---- */
    demo_h3("7. goto 跳出嵌套循环");
    demo_wrap("goto 无条件跳到本函数内的标签处（标识符后跟冒号）。现代编程"
              "不推荐滥用，但“从多层嵌套循环中直接跳出”时，goto 比层层设置"
              "标志位再逐个 break 更清晰、不易出错。");
    {
        int row = 0, col = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (i * j == 6) {
                    row = i;
                    col = j;
                    goto found;        /* 直接跳出两层循环 */
                }
            }
        }
    found:
        printf("  5×5 嵌套循环中首个 i*j==6 出现在 i=%d, j=%d\n", row, col);
        printf("  （goto found 直接跳出两层循环，无需标志位）\n");
    }
    demo_note("标签与 goto 必须在同一函数内；goto 不能跳进另一个变量作用域"
              "（会跳过初始化）。本例 i*j==6 首个解是 2×3，故 i=2, j=3。");

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("下面把本章知识点组合成一个完整的小程序：先用 if/else if 链给成绩"
              "评级，再用逻辑运算符 && 与 || 组合闰年判断，并用条件运算符 ?: "
              "输出结果，最后用 switch 驱动一个小菜单计算器（break 跳出分支、"
              "default 兜底非法选项）。完整代码见本文件底部的 static "
              "demo_whole() 函数，可直接复制学习。");
    demo_band("示例：成绩评级 + 闰年判断 + 菜单计算器（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第7章 结束：分支与跳转让程序能“做选择”，下一章学字符 I/O");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（本章语法组合示例，可整段复制运行）
 * 组合知识点：if/else if 链 / 逻辑运算符 / 条件运算符 ?: / switch / break / default
 * ================================================================ */
static void demo_whole(void)
{
    int a = 12, b = 3, year = 2024;
    int leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

    printf("  成绩评级（if/else if 链）：\n");
    for (int s = 95; s >= 45; s -= 25) {
        const char *grade;
        if (s >= 90)      grade = "优秀";
        else if (s >= 80) grade = "良好";
        else if (s >= 70) grade = "中等";
        else if (s >= 60) grade = "及格";
        else              grade = "不及格";
        printf("    %d 分 → %s\n", s, grade);
    }
    printf("  %d 年 → %s（&& || 组合 + 条件运算符 ?:）\n",
           year, leap ? "闰年" : "平年");

    printf("  小菜单计算器（switch + break + default）：\n");
    for (int menu = 1; menu <= 5; menu++) {
        printf("    [%d] ", menu);
        switch (menu) {
        case 1: printf("%d+%d=%d", a, b, a + b); break;
        case 2: printf("%d-%d=%d", a, b, a - b); break;
        case 3: printf("%d×%d=%d", a, b, a * b); break;
        case 4: printf("%d÷%d=%d", a, b, a / b); break;
        default: printf("非法选项，请选 1~4");
        }
        printf("\n");
    }
}
