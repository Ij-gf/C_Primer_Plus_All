/*
 * ch11_strings.c —— 第11章 字符串和字符串函数
 *
 * 覆盖《C Primer Plus》第11章全部知识点：
 *   1. 字符串字面量与两种字符串变量（可改数组 vs 只读指针）
 *   2. 输入安全：gets 已被淘汰，改用 fgets / puts
 *   3. string.h 家族：strlen / strcat / strncat / strcmp / strncmp
 *   4. string.h 家族：strcpy / strncpy / strchr / strstr / sprintf / strtol
 *   5. 字符串排序：strcmp 驱动选择排序
 *   6. 命令行参数：main 的 argc 与 argv
 *
 * 注意：本函数由 main 传入 argc/argv，用于演示命令行参数。
 *       涉及键盘输入的函数（fgets 等）只用字符数组模拟已填充的缓冲区，
 *       绝不真正读取键盘（本项目零交互）。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\*.c -o cpp_demo.exe -lm
 */

#include "demo.h"

/* ---- 辅助函数（static） ---- */

/* 综合示例函数的前向声明（定义见本文件底部） */
static void demo_whole11(void);

/* 用 strcmp 驱动的选择排序：对指针数组按字符串字典序排序 */
static void sort_strings(char *arr[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[j], arr[i]) < 0) {
                char *t = arr[i];
                arr[i] = arr[j];
                arr[j] = t;
            }
        }
    }
}

void run_ch11(int argc, char *argv[])
{
    demo_title("第11章 字符串和字符串函数");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "字符串字面量与两种字符串变量（可改数组 vs 只读指针）");
    demo_pt(2, "输入安全：gets 的危险与 fgets/puts");
    demo_pt(3, "string.h：strlen/strcat/strncat/strcmp/strncmp");
    demo_pt(4, "string.h：strcpy/strncpy/strchr/strstr/sprintf/strtol");
    demo_pt(5, "字符串排序（strcmp 驱动）");
    demo_pt(6, "命令行参数 argc 与 argv");
    demo_line("-");

    /* ---- 1. 字符串字面量 ---- */
    demo_h3("1. 字符串字面量：可改数组 vs 只读指针");
    demo_wrap("char str[] = “Hello” 会在栈上复制一份可修改的副本；"
              "char *p = “Hello” 则让 p 指向字面量本身（通常位于只读区），"
              "通过 p 修改它是未定义行为。");
    char str[] = "Hello";
    char *p    = "Hello";
    str[0] = 'M';            /* 合法：str 是可修改的副本 */
    printf("  修改副本 str[0]='M' 后：str = %s\n", str);
    printf("  字面量指针 p 指向：p = %s（不可通过 p 修改）\n", p);

    demo_band("两种字符串变量的区别");
    const char *h1[] = {"写法", "存储位置", "可否修改"};
    const int   w1[] = {22, 18, 16};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"char str[] = “Hello”", "栈上副本（自动）", "可修改"},
              w1, 3, 0);
    demo_trow((const char *[]){"char *p = “Hello”", "字面量（只读区）", "不可修改"},
              w1, 3, 0);
    demo_trow((const char *[]){"“Hello” 字面量", "静态存储区", "编译器合并复用"},
              w1, 3, 0);
    demo_note("补充：字符串以 \\0 结尾，所以 char s[10] 最多存 9 个可见字符，"
              "strlen 计数不含 \\0，sizeof 则包含。");

    /* ---- 2. gets 的危险与 fgets ---- */
    demo_h3("2. 输入安全：gets 的危险与 fgets/puts");
    demo_wrap("gets() 不检查缓冲区大小，输入超长会把数据写到缓冲区之外"
              "（缓冲区溢出），C11 已将其从标准库移除。fgets(buf, size, "
              "stream) 最多读入 size-1 个字符并自动补 \\0，是安全替代。");
    demo_wrap("演示 gets 的溢出风险：char s[6]，若输入超过 5 个字符，gets 仍"
              "会全部写入、越出边界；strcpy 同样不检查目标大小，因此只应"
              "在确定目标空间足够时使用。");
    demo_band("用字符数组模拟 fgets 的读入结果（不真读键盘）");
    char line[32];
    strcpy(line, "hello world\n");        /* 模拟 fgets(line,32,stdin) 的结果 */
    printf("  模拟读入 line：strlen=%zu（含结尾换行符）\n", strlen(line));
    line[strcspn(line, "\n")] = '\0';     /* 去掉结尾换行 */
    printf("  去掉换行后 line = “%s”（puts 会自动补换行）\n", line);
    printf("  puts(line) → ");
    puts(line);
    demo_note("fgets 保留换行符，处理时常用 strcspn 或手动置 \\0 去掉；"
              "puts 会自动补一个换行，fputs 不会。");

    /* ---- 3. 长度与拼接 ---- */
    demo_h3("3. string.h 家族：长度与拼接");
    char s1[64] = "C ";
    char s2[]   = "Primer Plus";
    printf("  strlen(“%s”) = %zu\n", s2, strlen(s2));
    strcat(s1, s2);                       /* 追加：需保证 s1 空间足够 */
    printf("  strcat(s1, s2) → s1 = “%s”\n", s1);
    char s3[64] = "Hello";
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-truncation"
    strncat(s3, " World!!!", 6);          /* 最多追加 6 个字符 */
#pragma GCC diagnostic pop
    printf("  strncat(s3, “ World!!!”, 6) → s3 = “%s”\n", s3);

    demo_band("长度与拼接函数对照");
    const char *h2[] = {"函数", "作用", "返回值"};
    const int   w2[] = {16, 30, 16};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"strlen(s)", "返回字符串长度（不含 \\0）", "size_t"},
              w2, 3, 0);
    demo_trow((const char *[]){"strcat(d,s)", "把 s 追加到 d 末尾", "返回 d"},
              w2, 3, 0);
    demo_trow((const char *[]){"strncat(d,s,n)", "最多追加 n 个字符", "返回 d"},
              w2, 3, 0);
    demo_trow((const char *[]){"strlen 常见用途", "strlen(s)+1 分配内存", "见第12章 malloc"},
              w2, 3, 0);

    /* ---- 4. 比较 ---- */
    demo_h3("4. string.h 家族：比较");
    printf("  strcmp(“apple”, “banana”) = %d（负数：前者小）\n",
           strcmp("apple", "banana"));
    printf("  strcmp(“apple”, “apple”)  = %d（相等）\n",
           strcmp("apple", "apple"));
    printf("  strncmp(“abcdef”, “abcxyz”, 3) = %d（前 3 字符相同）\n",
           strncmp("abcdef", "abcxyz", 3));
    demo_note("strcmp 按字典序比较：返回负数 / 0 / 正数，分别表示小于 / 等于 / "
              "大于。strncmp 只比较前 n 个字符，常用于比较前缀。");

    /* ---- 5. 复制 ---- */
    demo_h3("5. string.h 家族：复制");
    char dst[16];
    strcpy(dst, "copy me");
    printf("  strcpy(dst, “copy me”) → dst = “%s”\n", dst);
    strncpy(dst, "exactly twelve!!", sizeof(dst) - 1);
    dst[sizeof(dst) - 1] = '\0';          /* strncpy 不保证补 \\0 */
    printf("  strncpy(dst, “exactly twelve!!”, 15) → dst = “%s”\n", dst);
    demo_note("strcpy 不检查目标大小，目标必须足够大；strncpy 最多拷贝 n 个"
              "字符，但 n 不足时不会自动补 \\0，需手动补。");

    /* ---- 6. 查找与格式化 ---- */
    demo_h3("6. string.h 家族：查找与格式化");
    const char *hay = "The quick brown fox";
    char *found = strchr(hay, 'q');
    printf("  strchr(“%s”, 'q') → 位置偏移 %td\n", hay, found - hay);
    char *sub = strstr(hay, "brown");
    printf("  strstr(“%s”, “brown”) → “%s”\n", hay, sub);
    char buf[64];
    sprintf(buf, "%s-%d", "item", 42);    /* 格式化到字符串 */
    printf("  sprintf(buf, “%%s-%%d”, “item”, 42) → buf = “%s”\n", buf);
    const char *numstr = "  123abc45";
    char *endp;
    long num = strtol(numstr, &endp, 10); /* 字符串转长整数 */
    printf("  strtol(“%s”, …) → 解析出 %ld，剩余 “%s”\n", numstr, num, endp);
    demo_note("strtol 的第二个参数传出“停止位置”，据此可知有多少字符被成功"
              "解析；结尾字符是 \\0 表示整串都是合法数字。");

    /* ---- 7. 字符串排序 ---- */
    demo_h3("7. 字符串排序（strcmp 驱动选择排序）");
    char *words[] = {"pear", "apple", "orange", "banana", "grape"};
    int wn = (int)(sizeof(words) / sizeof(words[0]));
    printf("  排序前：");
    for (int i = 0; i < wn; i++)
        printf("%s ", words[i]);
    putchar('\n');
    sort_strings(words, wn);
    printf("  排序后：");
    for (int i = 0; i < wn; i++)
        printf("%s ", words[i]);
    putchar('\n');
    demo_note("技巧：对“指针数组”排序只需交换指针，字符串本体不动，开销极小。");

    /* ---- 8. argc 与 argv ---- */
    demo_h3("8. 命令行参数：argc 与 argv");
    demo_wrap("main(int argc, char *argv[]) 中，argc 是参数个数（含程序名），"
              "argv 是指向每个参数字符串的指针数组：argv[0] 是程序名，"
              "argv[1] 起是各命令行参数。下面打印本次运行收到的全部参数。");
    printf("  argc = %d（参数总个数，含程序名）\n", argc);
    for (int i = 0; i < argc; i++)
        printf("  argv[%d] = “%s”\n", i, argv[i]);
    if (argc == 1)
        demo_note("提示：本次未带附加参数。可带参数运行，例如：cpp_demo "
                  "alpha beta 123，这些参数会出现在上面的 argv 列表中。");

    demo_band("argc 与 argv 速查");
    const char *h3[] = {"要素", "含义", "示例"};
    const int   w3[] = {10, 26, 24};
    demo_trow(h3, w3, 3, 1);
    demo_trow((const char *[]){"argc", "参数个数（含程序名）", "cpp_demo a b → 3"},
              w3, 3, 0);
    demo_trow((const char *[]){"argv[0]", "程序名", "cpp_demo"},
              w3, 3, 0);
    demo_trow((const char *[]){"argv[1..]", "各命令行参数", "“a” “b”"},
              w3, 3, 0);

    /* ---- 9. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("这个小程序是一个“书架登记”小工具：把 4 本书名当作 fgets 读入"
              "的缓冲区（数据内置，不真读键盘），用 strcspn 去掉结尾换行、"
              "strlen 统计书名长度、strcmp 驱动排序、strcpy 拷入二维数组，"
              "最后用 puts 输出。命令行参数版只需把书名放进 argv 即可（本章"
              "上文已演示 argc/argv）。完整代码见本文件底部的 static"
              " demo_whole11() 函数，可直接复制学习。");
    demo_band("示例：书架书名登记与排序（运行输出如下）");
    demo_whole11();

    demo_line("=");
    demo_center("第11章 结束：字符串处理与命令行参数是 C 程序的日常主力");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（第11章）
 * ================================================================ */

static void demo_whole11(void)
{
    char books[4][40];                       /* 二维字符数组存放书名 */
    /* 模拟 fgets 读入：数据在代码里给定，含结尾换行符 */
    strcpy(books[0], "C Primer Plus\n");
    strcpy(books[1], "The C Programming Language\n");
    strcpy(books[2], "C Traps and Pitfalls\n");
    strcpy(books[3], "Expert C Programming\n");
    const int n = 4;
    printf("  模拟 fgets 读入 4 本书名（strcspn 去掉换行）：\n");
    for (int i = 0; i < n; i++) {
        books[i][strcspn(books[i], "\n")] = '\0';
        printf("    %d. %s（strlen=%zu）\n", i + 1, books[i], strlen(books[i]));
    }
    char *ptrs[4];                           /* 指针数组：排序只换指针 */
    for (int i = 0; i < n; i++)
        ptrs[i] = books[i];
    sort_strings(ptrs, n);                   /* strcmp 驱动的排序 */
    printf("  按书名排序后：\n");
    for (int i = 0; i < n; i++)
        printf("    %d. %s\n", i + 1, ptrs[i]);
    printf("  用 puts 输出排序第一本：");
    puts(ptrs[0]);
}
