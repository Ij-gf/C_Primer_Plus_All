/*
 * ch13_files.c —— 第13章 文件输入/输出
 *
 * 覆盖《C Primer Plus》第13章全部知识点：
 *   1. 文件流概念与 fopen 打开模式（r/w/a/r+/w+/a+）
 *   2. fclose 关闭与返回值
 *   3. 字符级 IO：getc / fputc
 *   4. 行级 IO：fgets / fputs
 *   5. 格式化 IO：fprintf / fscanf 与 EOF 返回值
 *   6. 二进制文件：fwrite / fread
 *   7. 随机访问：rewind / fseek / ftell / feof
 *   8. 标准流 stdin / stdout / stderr
 *
 * 演示真实运行：在当前目录自动创建 demo_data.txt（文本）与
 * demo_data.bin（二进制），程序结束保留，下次运行自动重建。
 * 全程零交互：fgets 只从文件读，绝不读键盘。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\*.c -o cpp_demo.exe -lm
 */

#include "demo.h"

/* 综合示例函数的前向声明（定义见本文件底部） */
static void demo_whole13(void);

void run_ch13(void)
{
    demo_title("第13章 文件输入/输出");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "文件流概念与 fopen 模式 r/w/a/r+/w+/a+");
    demo_pt(2, "fclose 关闭与返回值检查");
    demo_pt(3, "字符级 IO：getc / fputc");
    demo_pt(4, "行级 IO：fgets / fputs");
    demo_pt(5, "格式化 IO：fprintf / fscanf 与 EOF 返回");
    demo_pt(6, "二进制文件：fwrite / fread");
    demo_pt(7, "随机访问：rewind / fseek / ftell / feof");
    demo_pt(8, "标准流 stdin / stdout / stderr");
    demo_line("-");

    /* ---- 1. fopen 模式 ---- */
    demo_h3("1. 文件流与 fopen 打开模式");
    demo_wrap("文件在 C 中体现为流（stream）：fopen 打开文件并返回 FILE* 流"
              "指针，失败时返回 NULL。文本模式自动转换换行符（Windows 上 "
              "\\r\\n ↔ \\n），二进制模式原样读写。以下演示全部在当前目录"
              "自动生成文件，重跑自动重建，无需任何交互。");
    demo_band("fopen 常用模式");
    const char *h1[] = {"模式", "含义", "文件不存在时"};
    const int   w1[] = {6, 26, 26};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"r", "只读", "打开失败"},
              w1, 3, 0);
    demo_trow((const char *[]){"w", "只写（清空原内容）", "自动创建"},
              w1, 3, 0);
    demo_trow((const char *[]){"a", "追加写", "自动创建"},
              w1, 3, 0);
    demo_trow((const char *[]){"r+", "读写（不清空）", "打开失败"},
              w1, 3, 0);
    demo_trow((const char *[]){"w+", "读写（清空）", "自动创建"},
              w1, 3, 0);
    demo_trow((const char *[]){"a+", "读 + 追加写", "自动创建"},
              w1, 3, 0);

    /* ---- 2. 创建文本文件并写入 ---- */
    demo_h3("2. 创建文本文件：fputc / fputs / fprintf 写入");
    FILE *fp = fopen("demo_data.txt", "w");
    if (fp == NULL) {
        demo_note("无法创建 demo_data.txt（当前目录不可写？）");
        return;
    }
    fputs("Hello File IO 123\n", fp);         /* 第1行：纯 ASCII，供 getc 演示 */
    fputs("第2行：这是用 fputs 写入的中文行\n", fp);
    fputc('X', fp);                           /* 字符级写入 */
    fputc('\n', fp);
    fprintf(fp, "第4行：数字 %d、浮点 %.1f、字符串 %s\n", 42, 3.14, "demo");
    fclose(fp);
    printf("  已创建 demo_data.txt：写入 4 行（fputs×2、fputc×2、fprintf×1）\n");

    /* ---- 3. 读回文本文件 ---- */
    demo_h3("3. 读回文本文件：fgets 逐行读取");
    fp = fopen("demo_data.txt", "r");
    if (fp == NULL) {
        demo_note("打开 demo_data.txt 失败");
        return;
    }
    char line[128];
    int lno = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        lno++;
        line[strcspn(line, "\n")] = '\0';     /* 去掉行尾换行 */
        printf("  [%d] %s\n", lno, line);
    }
    fclose(fp);

    /* ---- 4. 字符级读取 ---- */
    demo_h3("4. 字符级读取：getc 逐字符");
    fp = fopen("demo_data.txt", "r");
    if (fp == NULL) {
        demo_note("打开 demo_data.txt 失败");
        return;
    }
    printf("  逐字符读第一行前 16 个字符（纯 ASCII，逐字节安全）：");
    for (int i = 0; i < 16; i++) {
        int ch = getc(fp);                    /* 返回 int，含 EOF 哨兵 */
        if (ch == EOF)
            break;
        putchar(ch);
    }
    putchar('\n');
    fclose(fp);

    /* ---- 5. 格式化读写 ---- */
    demo_h3("5. 格式化 IO：fprintf / fscanf 与 EOF");
    fp = fopen("demo_data.txt", "a");
    if (fp == NULL) {
        demo_note("打开 demo_data.txt 失败");
        return;
    }
    fprintf(fp, "10 20 scanme\n");            /* 追加一行整数+单词 */
    fclose(fp);

    fp = fopen("demo_data.txt", "r");
    if (fp == NULL) {
        demo_note("打开 demo_data.txt 失败");
        return;
    }
    int x, y;
    char tok[32];
    int got = fscanf(fp, "%d %d %31s", &x, &y, tok);
    printf("  直接 fscanf（文件头是字母）：返回 %d（%d 读到字母即失败）\n",
           got, got);
    fseek(fp, 0, SEEK_END);                   /* 移到文件末尾 */
    int eof_ret = fscanf(fp, "%d", &x);
    printf("  指针在文件尾时 fscanf：返回 %d（即 EOF，值为 -1）\n", eof_ret);
    rewind(fp);                               /* 回到开头 */
    char buf2[128];
    int skip = 0;
    while (skip < 4 && fgets(buf2, sizeof(buf2), fp) != NULL)
        skip++;                               /* 跳过前 4 行文本 */
    got = fscanf(fp, "%d %d %31s", &x, &y, tok);
    printf("  定位到数字行后 fscanf：返回 %d（成功读 3 项）\n", got);
    if (got == 3)
        printf("    读得 x=%d、y=%d、word=%s\n", x, y, tok);
    fclose(fp);
    demo_note("fscanf 按格式从文件读取：遇到与格式不符的内容立即返回已匹配"
              "项数；读到文件结尾返回 EOF（-1）。%31s 限制字符串宽度防溢出。");

    /* ---- 6. 二进制文件 ---- */
    demo_h3("6. 二进制文件：fwrite / fread");
    demo_wrap("二进制文件按内存中的字节原样存储，不转换换行符。fwrite 把内存"
              "块整体写入文件，fread 读回，常用于批量存取结构体数组。");
    typedef struct {
        int    id;
        char   name[16];
        double score;
    } Rec;
    Rec recs[3] = {{1, "Alice", 91.5}, {2, "Bob", 82.0}, {3, "Cindy", 77.5}};
    FILE *fb = fopen("demo_data.bin", "wb");
    if (fb == NULL) {
        demo_note("无法创建 demo_data.bin");
        return;
    }
    size_t wrote = fwrite(recs, sizeof(Rec), 3, fb);
    fclose(fb);
    printf("  fwrite 写入 %zu 条记录（每条 %zu 字节）到 demo_data.bin\n",
           wrote, sizeof(Rec));

    Rec back[3];
    fb = fopen("demo_data.bin", "rb");
    if (fb == NULL) {
        demo_note("打开 demo_data.bin 失败");
        return;
    }
    size_t rd = fread(back, sizeof(Rec), 3, fb);
    fclose(fb);
    printf("  fread 读回 %zu 条：\n", rd);
    for (size_t i = 0; i < rd; i++)
        printf("    id=%d  name=%s  score=%.1f\n",
               back[i].id, back[i].name, back[i].score);

    /* ---- 7. 随机访问 ---- */
    demo_h3("7. 随机访问：rewind / fseek / ftell / feof");
    fb = fopen("demo_data.bin", "rb");
    if (fb == NULL) {
        demo_note("打开 demo_data.bin 失败");
        return;
    }
    long off = (long)(1 * sizeof(Rec));       /* 第 2 条记录的位置 */
    if (fseek(fb, off, SEEK_SET) == 0) {
        long now = ftell(fb);
        printf("  fseek 到偏移 %ld，ftell 确认当前位置 = %ld\n", off, now);
        Rec one;
        if (fread(&one, sizeof(Rec), 1, fb) == 1)
            printf("  随机读到第 2 条：id=%d name=%s score=%.1f\n",
                   one.id, one.name, one.score);
    }
    rewind(fb);
    printf("  rewind 后 ftell = %ld（回到文件开头）\n", ftell(fb));
    Rec tmp;
    while (fread(&tmp, sizeof(Rec), 1, fb) == 1) {
        /* 空读：把所有记录读完，使文件指针到达文件尾 */
    }
    if (feof(fb))
        printf("  全部读完：feof(fb) 为真，已到达文件结尾\n");
    fclose(fb);

    /* ---- 8. 标准流 ---- */
    demo_h3("8. 标准流 stdin / stdout / stderr");
    demo_band("三种标准流");
    const char *h2[] = {"流", "默认设备", "典型用途"};
    const int   w2[] = {8, 12, 30};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"stdin", "键盘", "标准输入，fgets/scanf 的数据源"},
              w2, 3, 0);
    demo_trow((const char *[]){"stdout", "屏幕", "标准输出，printf 的目标"},
              w2, 3, 0);
    demo_trow((const char *[]){"stderr", "屏幕", "错误信息，不随重定向丢弃"},
              w2, 3, 0);
    fprintf(stderr, "  通过 fprintf(stderr, …) 输出：stderr 是标准错误流\n");
    demo_note("程序启动时自动打开 stdin/stdout/stderr 三个标准流；stderr 不"
              "受输出重定向影响，适合报告错误。");

    demo_note("运行结束时 demo_data.txt 与 demo_data.bin 保留在当前目录，"
              "下次运行会自动重建（覆盖）。");

    /* ---- 9. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("这个小程序是一个“通讯录档案”管理工具：fopen 以二进制模式创建"
              "文件、fwrite 一次写入 3 条联系人记录、fread 读回核对、fseek"
              " 定位到指定记录直接读取（ftell 报告当前位置），每次打开文件都"
              "判 NULL、所有句柄全部 fclose。完整代码见本文件底部的 static"
              " demo_whole13() 函数，可直接复制学习。");
    demo_band("示例：通讯录档案（二进制读写 + 随机定位，运行输出如下）");
    demo_whole13();

    demo_line("=");
    demo_center("第13章 结束：文件 IO 是程序与外部世界持久交换数据的通道");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（第13章）
 * ================================================================ */

/* 联系人记录：结构体数组 + 二进制文件读写 */
typedef struct {
    int  id;
    char name[16];
    char phone[16];
} Contact;

static void demo_whole13(void)
{
    Contact c[3] = {{1, "Alice",  "13800001111"},
                    {2, "Bob",    "13900002222"},
                    {3, "Cindy",  "13700003333"}};
    FILE *f = fopen("demo_contact.bin", "wb");
    if (f == NULL) {
        printf("  无法创建 demo_contact.bin，示例终止\n");
        return;
    }
    size_t w = fwrite(c, sizeof(Contact), 3, f);
    fclose(f);
    printf("  通讯录：fwrite 写入 %zu 条记录到 demo_contact.bin\n", w);

    Contact back[3];
    f = fopen("demo_contact.bin", "rb");
    if (f == NULL) {
        printf("  无法打开 demo_contact.bin，示例终止\n");
        return;
    }
    size_t r = fread(back, sizeof(Contact), 3, f);
    fclose(f);
    printf("  fread 读回 %zu 条：\n", r);
    for (size_t i = 0; i < r; i++)
        printf("    %d  %-8s %s\n", back[i].id, back[i].name, back[i].phone);

    f = fopen("demo_contact.bin", "rb");
    if (f == NULL) {
        printf("  无法打开 demo_contact.bin，示例终止\n");
        return;
    }
    long off = (long)(1 * sizeof(Contact));  /* 第 2 条记录的字节偏移 */
    if (fseek(f, off, SEEK_SET) == 0) {
        Contact one;
        if (fread(&one, sizeof(Contact), 1, f) == 1)
            printf("  fseek 定位到第 2 条：%d  %-8s %s（ftell=%ld）\n",
                   one.id, one.name, one.phone, ftell(f));
    }
    fclose(f);
    printf("  示例结束，demo_contact.bin 保留在当前目录\n");
}
