/*
 * ch08_char_io.c —— 第8章 字符输入/输出和输入验证
 *
 * 覆盖《C Primer Plus》第8章全部知识点：
 *   1. 单字符 I/O：getchar / putchar
 *   2. 缓冲区概念：行缓冲与无缓冲
 *   3. EOF 与文件尾：EOF 的值、标准读循环
 *   4. 重定向输入：< 与 | 的概念（附逐字符统计演示）
 *   5. 整行输入与混合输入问题（scanf 留回车）
 *   6. 输入验证方法：逐字符检查
 *   7. ctype.h 的 isalpha / isdigit / isspace 在验证中的应用
 *
 * 零交互约定：本文件不实际调用 scanf / getchar 等待键盘输入。所有输入
 * 函数的行为用打印语句与“预先准备好的数据”演示，经典输入代码以
 * 伪代码文本形式呈现。
 */

#include "demo.h"

/* 综合示例辅助函数（定义见文件底部） */
static void demo_whole(void);

void run_ch08(void)
{
    demo_title("第8章 字符输入/输出和输入验证");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "单字符 I/O：getchar / putchar");
    demo_pt(2, "缓冲区概念：行缓冲与无缓冲");
    demo_pt(3, "EOF 与文件尾：值、标准读循环");
    demo_pt(4, "重定向输入：< 与 | 的概念");
    demo_pt(5, "整行输入与混合输入问题（scanf 留回车）");
    demo_pt(6, "输入验证方法：逐字符检查");
    demo_pt(7, "ctype.h 字符分类在验证中的应用");
    demo_line("-");
    demo_note("零交互说明：本演示不读取键盘。getchar/scanf 等函数的行为"
              "以打印语句和预置数据展示，经典输入代码以“伪代码”呈现。");

    /* ---- 1. 单字符 I/O ---- */
    demo_h3("1. 单字符 I/O：getchar / putchar");
    demo_wrap("getchar() 从标准输入读取下一个字符，并以 int 返回——用 int "
              "是为了能容纳 EOF（-1）。putchar(ch) 把单个字符写到标准输出。"
              "它们是逐字符处理程序的基石。");
    demo_band("getchar / putchar 行为演示（不真正读键盘）");
    printf("  putchar 逐个输出字符：");
    putchar('H');
    putchar('i');
    putchar('!');
    putchar('\n');
    printf("  getchar() 读到 'A' 时返回 int 值 %d（即 'A' 的编码）\n", 'A');
    printf("  getchar() 读到文件尾时返回 %d（即 EOF 宏的值）\n", EOF);

    /* ---- 2. 缓冲区概念 ---- */
    demo_h3("2. 缓冲区概念");
    demo_wrap("缓冲 I/O 分两类：行缓冲——输入先暂存进缓冲区，用户按下回车"
              "才把整行交给程序（大多数交互终端的默认行为）；无缓冲——按一个"
              "键立即返回（如 getch）。getchar 在行缓冲模式下，回车之前输入"
              "的字符都在缓冲区内排队。");
    demo_band("缓冲区行为示意");
    printf("  用户输入：H e l l o ⏎（⏎ 表示回车）\n");
    printf("  回车前：字符在缓冲区内排队，程序还在等待\n");
    printf("  回车后：整行一次性交给程序，getchar 逐个取走字符\n");
    demo_note("ANSI C 把缓冲交给实现决定：交互终端常为行缓冲，重定向自文件"
              "或管道时则为全缓冲。换行符 \\n 也会作为字符被读到。");

    /* ---- 3. EOF 与文件尾 ---- */
    demo_h3("3. EOF 与文件尾");
    demo_wrap("EOF 是 stdio.h 定义的宏，通常等于 -1，表示“文件尾或出错”。"
              "getchar 返回 int 正是为了区分普通字符与 EOF。判断文件尾的"
              "标准写法是 while ((ch = getchar()) != EOF)。");
    {
        int eof_val = EOF;
        printf("  本环境 EOF 宏的值 = %d（通常为 -1）\n", eof_val);
        printf("  int 能保存 EOF：char 只有 8 位，装不下 -1 与字符的区分；\n"
               "  这正是 getchar 返回 int 而非 char 的原因。\n");
    }
    demo_kv("getchar 返回类型", "int");
    demo_kv("EOF 值", "-1（本环境）");

    /* ---- 4. 重定向输入 ---- */
    demo_h3("4. 重定向输入：< 与 | 的概念");
    demo_wrap("程序并不感知输入来自哪里。命令行写 cpp_demo < data.txt 可让 "
              "stdin 来自文件；cpp_demo | 另一程序 则把输出接给后者。于是"
              "getchar 从文件读到 EOF 自然结束。下面用预置字符串模拟“文件"
              "输入”的逐字符统计（经典字数统计程序的逻辑）。");
    demo_band("模拟重定向：逐字符统计（words 程序逻辑）");
    {
        const char input[] = "hello world, C Primer Plus\n";
        int words = 0, chars = 0, lines = 1, inword = 0;
        for (int i = 0; input[i] != '\0'; i++) {
            chars++;
            if (input[i] == '\n')
                lines++;
            if (input[i] == ' ' || input[i] == '\n') {
                inword = 0;
            } else {
                if (!inword) {
                    inword = 1;
                    words++;
                }
            }
        }
        printf("  模拟输入内容：hello world, C Primer Plus（末尾换行）\n");
        printf("  统计结果：字符 %d 个、单词 %d 个、行 %d 行\n",
               chars, words, lines);
    }
    demo_note("inword 变量记录“当前是否在一个单词里”：遇空白置 0，遇非空白"
              "且原先不在单词里则单词数 +1。这就是书 8.7 节单词计数程序的"
              "核心。");

    /* ---- 5. 混合输入问题 ---- */
    demo_h3("5. 整行输入与混合输入问题（scanf 留回车）");
    demo_wrap("scanf(\"%d\") 读到数字后，输入缓冲里通常还残留一个回车（用户"
              "按下的 Enter）。下一次 getchar 或 scanf(\"%c\") 会直接读走这个"
              "回车，造成“输入被跳过”的假象。这是初学者最常见的坑之一。");
    demo_band("混合输入问题演示（预先算好的结果）");
    printf("  用户输入“42⏎”后：\n");
    printf("    scanf(“%%d”, &n) 读走 42，缓冲区留下换行符\n");
    printf("    紧接着 getchar() 读到的是换行符，而非用户新输入的字符\n");
    printf("    补救一：scanf 之后补一个 getchar() 吃掉回车\n");
    printf("    补救二：用 fgets 读整行，再用 sscanf 解析\n");
    demo_note("fgets(buf, n, stdin) 读取整行（含换行）更安全；sscanf 对已读入"
              "的字符串做格式化解析，第11章会详细展开。");

    /* ---- 6. 输入验证方法 ---- */
    demo_h3("6. 输入验证方法：逐字符检查");
    demo_wrap("验证输入是否合法：逐个字符检查，遇到非法字符就判定失败。"
              "经典模式是 while (scanf(“%d”, &n) != 1) { 清空缓冲; 提示重输; }。"
              "下面用预置的三行输入演示“必须全部是数字”的逐字符校验逻辑。");
    demo_band("模拟验证：判断输入是否全为数字");
    {
        const char *lines[] = {"2026", "3.14", "12ab"};
        for (int k = 0; k < 3; k++) {
            const char *s = lines[k];
            int ok = 1;
            for (int i = 0; s[i] != '\0'; i++) {
                if (!isdigit((unsigned char)s[i])) {
                    ok = 0;
                    break;
                }
            }
            printf("  输入“%s” → %s\n", s, ok ? "合法（纯数字）" : "非法（含非数字）");
        }
    }
    demo_note("isdigit 等函数要求参数是 unsigned char 或 EOF：把 char 先转成 "
              "unsigned char 再传，可避免负值 char 触发未定义行为。");

    /* ---- 7. ctype.h 组合验证 ---- */
    demo_h3("7. ctype.h 在输入验证中的应用");
    demo_wrap("第7章介绍的 ctype.h 是输入验证的主力：isalpha 判断字母、"
              "isdigit 判断数字、isspace 判断空白、isalnum 判断字母或数字。"
              "组合它们可实现身份证号、密码强度等各类校验。");
    demo_band("组合验证演示（对 'A' '9' ' ' 三个字符）");
    const char *h[] = {"字符", "isalpha", "isdigit", "isspace", "isalnum"};
    const int   w[] = {6, 9, 9, 9, 9};
    demo_trow(h, w, 5, 1);
    demo_trow((const char *[]){"'A'", "1", "0", "0", "1"}, w, 5, 0);
    demo_trow((const char *[]){"'9'", "0", "1", "0", "1"}, w, 5, 0);
    demo_trow((const char *[]){"' '", "0", "0", "1", "0"}, w, 5, 0);
    printf("  大小写转换：toupper('a') = %c，tolower('A') = %c\n",
           toupper('a'), tolower('A'));
    demo_note("1 表示真、0 表示假。isspace 还涵盖 \\t、\\n、\\v、\\f、\\r 等"
              "空白；验证身份证号可组合 isdigit + isX 判断。");

    /* ---- 经典读循环（伪代码） ---- */
    demo_band("经典读-复制循环（伪代码展示，不真正执行）");
    printf("  int ch;\n");
    printf("  while ((ch = getchar()) != EOF) {\n");
    printf("      putchar(ch);    // 回显每个字符\n");
    printf("  }\n");
    printf("  // 输入“hi⏎”并结束输入后，输出：hi\n");

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("下面把本章知识点组合成一个完整的小程序：用预置字符串模拟“读取"
              "输入”，对每个字符用 putchar 回显，并用 isalpha / isdigit / "
              "isspace 分类统计一行文本里字母、数字、空白的个数；字符串结束符 "
              "'\\0' 扮演 EOF 的角色，示意标准读循环 while ((ch = getchar()) "
              "!= EOF) 的结束机制。完整代码见本文件底部的 static demo_whole() "
              "函数，可直接复制学习。");
    demo_band("示例：模拟逐字符读取并分类统计（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第8章 结束：字符 I/O 是文本处理的根基，下一章学函数");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（本章语法组合示例，可整段复制运行）
 * 组合知识点：putchar 输出 / isalpha isdigit isspace 分类 / EOF 概念 /
 *            模拟 getchar 读循环（逐字符处理）
 * ================================================================ */
static void demo_whole(void)
{
    const char line[] = "C Primer Plus 6th, Hello 2026!";
    int letters = 0, digits = 0, spaces = 0, others = 0;

    printf("  模拟读取并回显一行文本：\n   ");
    for (int i = 0; line[i] != '\0'; i++) {
        int ch = line[i];
        putchar(ch);
        if (isalpha(ch))
            letters++;
        else if (isdigit(ch))
            digits++;
        else if (isspace(ch))
            spaces++;
        else
            others++;
    }
    printf("\n");
    printf("  分类统计：字母 %d 个、数字 %d 个、空白 %d 个、其他 %d 个\n",
           letters, digits, spaces, others);
    printf("  字符串的 '\\0' 结束符等价于 EOF：while ((ch = getchar()) != EOF)\n");
}
