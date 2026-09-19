/*
 * ch04_string_io.c —— 第4章 字符串和格式化输入/输出
 *
 * 覆盖《C Primer Plus》第4章全部知识点：
 *   1. 字符串字面量与字符数组、\0 结尾
 *   2. strlen 与 sizeof 的区别
 *   3. printf 全部转换说明：%d %i %o %x %X %u %c %s %p %f %e %E %g %G %%
 *   4. 长度修饰符：%hd %ld %lld %hhu %zu 等
 *   5. 标志：- + 0 空格 #
 *   6. 字段宽度与精度（%8d、%-8d、%08d、%.2f、%.5s）
 *   7. scanf 转换说明（本项目零交互，仅列表说明规则）
 *   8. printf 的返回值
 *   9. #define 宏
 *   10. const 限定符
 *
 * 编译：gcc -std=c11 -Wall -Wextra ch04_string_io.c -o ch04
 */

#include "demo.h"

/* #define 宏：预处理阶段做纯文本替换 */
#define PI 3.14159
#define SQUARE(x) ((x) * (x))

/* 综合示例：完整小程序（第4章：#define + const + 转换说明 + 宽度精度） */
static void demo_whole(void);

void run_ch04(void)
{
    demo_title("第4章 字符串和格式化输入/输出");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "字符串字面量与字符数组、\\0 结尾");
    demo_pt(2, "strlen 与 sizeof 的区别");
    demo_pt(3, "printf 全部转换说明");
    demo_pt(4, "长度修饰符 %hd %ld %lld %hhu %zu");
    demo_pt(5, "标志：- + 0 空格 #");
    demo_pt(6, "字段宽度与精度");
    demo_pt(7, "scanf 转换说明（仅列表，零交互）");
    demo_pt(8, "printf 的返回值");
    demo_pt(9, "#define 宏与 const 限定符");
    demo_line("-");

    /* ---- 1. 字符串 ---- */
    demo_h3("1. 字符串字面量与字符数组");
    char greeting[8] = "Hello!";
    printf("  char greeting[8] = \"Hello!\"; → %s\n", greeting);
    char manual[] = {'H', 'i', '\0'};
    printf("  手动数组 {'H','i','\\0'}        → %s\n", manual);
    demo_wrap("字符串以空字符 \\0 结尾，它不计入字符串内容但占存储。字符数"
              "组若缺少 \\0，printf 的 %s 会越界一直读到内存中第一个 \\0 为"
              "止，这是常见 bug 的来源。");

    /* ---- 2. strlen vs sizeof ---- */
    demo_h3("2. strlen 与 sizeof 的区别");
    char msg[] = "C Primer Plus";
    printf("  字符串 “C Primer Plus”：\n");
    printf("    strlen = %zu（不含 \\0）\n", strlen(msg));
    printf("    sizeof = %zu（含 \\0）\n", sizeof(msg));
    demo_note("strlen 是函数，数到 \\0 为止；sizeof 是运算符，得数组总字"
              "节，二者差 1。");

    /* ---- 3. printf 转换说明 ---- */
    demo_h3("3. printf 转换说明全表");
    const char *h1[] = {"转换说明", "含义"};
    const int   w1[] = {10, 40};
    demo_trow(h1, w1, 2, 1);
    demo_trow((const char *[]){"%d", "有符号十进制整数"}, w1, 2, 0);
    demo_trow((const char *[]){"%i", "有符号十进制整数（同 %d）"}, w1, 2, 0);
    demo_trow((const char *[]){"%o", "无符号八进制整数"}, w1, 2, 0);
    demo_trow((const char *[]){"%x / %X", "无符号十六进制（小写/大写字母）"}, w1, 2, 0);
    demo_trow((const char *[]){"%u", "无符号十进制整数"}, w1, 2, 0);
    demo_trow((const char *[]){"%c", "单个字符"}, w1, 2, 0);
    demo_trow((const char *[]){"%s", "字符串（以 \\0 结尾）"}, w1, 2, 0);
    demo_trow((const char *[]){"%p", "指针地址"}, w1, 2, 0);
    demo_trow((const char *[]){"%f", "浮点数（十进制小数）"}, w1, 2, 0);
    demo_trow((const char *[]){"%e / %E", "科学计数法（小写/大写 e）"}, w1, 2, 0);
    demo_trow((const char *[]){"%g / %G", "自动选 %f 与 %e 的较短者"}, w1, 2, 0);
    demo_trow((const char *[]){"%%", "输出一个百分号"}, w1, 2, 0);

    demo_band("转换说明实跑");
    int ival = 42;
    printf("  %%d = %d   %%i = %i   %%u = %u\n", ival, ival, ival);
    printf("  %%o = %o   %%x = %x   %%X = %X\n", ival, ival, ival);
    printf("  %%c = %c   %%s = %s\n", 'A', "C11");
    printf("  %%p = %p\n", (void *)&ival);
    printf("  %%f = %f   %%e = %e   %%E = %E\n", 12345.678, 12345.678, 12345.678);
    printf("  %%g = %g   %%G = %G\n", 12345.678, 12345.678);
    printf("  完成度 100%%（%% 输出一个百分号）\n");

    /* ---- 4. 长度修饰符 ---- */
    demo_h3("4. 长度修饰符");
    short   sv = 10;
    long    lv = 100000L;
    long long llv = 10000000000LL;
    unsigned char ucv = 200;
    printf("  %%hd  = %hd（short）\n", sv);
    printf("  %%ld  = %ld（long）\n", lv);
    printf("  %%lld = %lld（long long）\n", llv);
    printf("  %%hhu = %hhu（unsigned char）\n", ucv);
    printf("  %%zu  = %zu（size_t，如 sizeof）\n", sizeof(sv));
    const char *h2[] = {"长度修饰", "配合类型"};
    const int   w2[] = {12, 30};
    demo_trow(h2, w2, 2, 1);
    demo_trow((const char *[]){"%hd / %hu", "short / unsigned short"}, w2, 2, 0);
    demo_trow((const char *[]){"%ld / %lu", "long / unsigned long"}, w2, 2, 0);
    demo_trow((const char *[]){"%lld / %llu", "long long / unsigned long long"}, w2, 2, 0);
    demo_trow((const char *[]){"%hhu", "unsigned char"}, w2, 2, 0);
    demo_trow((const char *[]){"%zu", "size_t（sizeof/strlen 的返回类型）"}, w2, 2, 0);

    /* ---- 5. 标志 ---- */
    demo_h3("5. 标志：-  +  0  空格  #");
    printf("  %%8d   = %8d （右对齐，宽 8）\n", 42);
    printf("  %%-8d  = %-8d|（左对齐，宽 8）\n", 42);
    printf("  %%08d  = %08d （补零到 8 位）\n", 42);
    printf("  %%+d   = %+d / %+d （正数也带符号）\n", 42, -42);
    printf("  %% d   = % d （正数前留一个空格）\n", 42);
    printf("  %%#o   = %#o （八进制前缀 0）\n", 42);
    printf("  %%#x   = %#x （十六进制前缀 0x）\n", 42);
    printf("  %%#.0f = %#.0f （强制保留小数点）\n", 3.0);

    /* ---- 6. 宽度与精度 ---- */
    demo_h3("6. 字段宽度与精度");
    printf("  %%8d    = %8d （宽 8 右对齐）\n", 12345);
    printf("  %%-8d   = %-8d|（宽 8 左对齐）\n", 12345);
    printf("  %%.2f   = %.2f（保留 2 位小数）\n", 3.14159);
    printf("  %%.5s   = %.5s（字符串只取前 5 个字符）\n", "Hello, C");
    printf("  %%8.2f = %8.2f（宽 8 且 2 位小数）\n", 3.14159);

    /* ---- 7. scanf ---- */
    demo_h3("7. scanf 转换说明（本项目零交互，仅列表）");
    const char *h3[] = {"转换说明", "读取类型", "要点"};
    const int   w3[] = {10, 12, 26};
    demo_trow(h3, w3, 3, 1);
    demo_trow((const char *[]){"%d", "int", "必须传 & 取地址"}, w3, 3, 0);
    demo_trow((const char *[]){"%ld", "long", "同样需要 &"}, w3, 3, 0);
    demo_trow((const char *[]){"%f", "float", "scanf 用 %f 读 float"}, w3, 3, 0);
    demo_trow((const char *[]){"%lf", "double", "double 需 %lf"}, w3, 3, 0);
    demo_trow((const char *[]){"%c", "char", "读入单个字符"}, w3, 3, 0);
    demo_trow((const char *[]){"%s", "char[]", "遇空白停止，有溢出风险"}, w3, 3, 0);
    demo_note("scanf 的参数是指针：int n; scanf(\"%%d\", &n); 本项目零交"
              "互，仅列规则。");

    /* ---- 8. printf 返回值 ---- */
    demo_h3("8. printf 的返回值");
    int nchar = printf("Hello, C!");
    printf("\n  ↑ 上一行共输出 %d 个字符（printf 的返回值）\n", nchar);
    demo_note("printf 返回成功输出的字符数；发生错误时返回负值，可用于计数"
              "与出错判断。");

    /* ---- 9. #define ---- */
    demo_h3("9. #define 宏");
    printf("  PI 宏 = %.5f（编译期替换为 3.14159）\n", PI);
    printf("  SQUARE(5)   = %d\n", SQUARE(5));
    printf("  SQUARE(3+2) = %d（宏参数用括号保护）\n", SQUARE(3 + 2));
    demo_note("宏在预处理阶段做文本替换；#define 名字 替换体，行尾不能加"
              "分号。");

    /* ---- 10. const ---- */
    demo_h3("10. const 限定符");
    const double rate = 0.08;
    printf("  const double rate = 0.08 → %.2f\n", rate);
    demo_wrap("const 修饰的变量初始化后不可修改，编译器会阻止后续赋值。与 "
              "#define 相比，const 有类型、遵循作用域规则，是 C 中定义只读"
              "常量的首选方式。");

    /* ---- 11. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把本章的字符串、#define 宏、const 限定符、多种转换说明与宽度/"
              "精度控制组合成一个完整小程序：打印一张货物价格单，%s 输出货物"
              "名，%d 输出数量，%.2f 与 %8.2f 控制单价/合计的小数与宽度，%% "
              "输出百分号，并用本章的 PI、SQUARE 宏参与计算。"
              "完整代码见本文件底部的 static demo_whole() 函数，可直接复制学习。");
    demo_band("示例：货物价格单的完整小程序（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第4章 结束：格式化 I/O 是程序与用户交互的窗口");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（货物价格单）
 * 组合第4章知识点：#define 宏（PI/SQUARE）、const 只读常量、
 * %s/%d/%.2f/%8.2f/%% 多种转换说明、宽度与精度控制排版。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static void demo_whole(void)
{
    const int count = 5;         /* const：只读常量，初始化后不可改 */
    const double price = 29.90;  /* 单价（元） */
    char goods[] = "C Primer Plus"; /* 字符串：以 \0 结尾 */
    printf("  货物：%s\n", goods);
    printf("  数量：%d 本\n", count);
    printf("  单价：%8.2f 元\n", price);
    printf("  合计：%8.2f 元（%d × %.2f）\n", count * price, count, price);
    printf("  折扣 10%%：实付 %8.2f 元\n", count * price * 0.9);
    printf("  宏展开：PI = %.2f，SQUARE(4) = %d\n", PI, SQUARE(4));
}
