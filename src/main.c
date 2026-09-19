/*
 * main.c —— C Primer Plus 全语法学习系统 主程序
 *
 * 本项目以《C Primer Plus》(第6版) 为纲，把全书全部语法知识点做成
 * 一套交互式逐章学习系统：
 *   - 启动时显示上次学习进度（进度保存在 learn_progress.txt）
 *   - 输入章节号（1~17）直接跳到对应章节学习，输入 0 从头开始
 *   - 每章学完后由用户决定是否进入下一章，进度自动保存
 *   - 终端排版精美、自适应宽度（ANSI 颜色 + box-drawing 表格）
 *
 * 运行：直接运行 cpp_demo（Windows）/ ./cpp_demo（Linux/macOS）
 *
 * 编译（项目根目录）：
 *   gcc -std=c11 -Wall -Wextra -O2 -Iinclude src 目录下全部 .c 文件 -o cpp_demo -lm
 */

#include "demo.h"
#include <time.h>

/* ---------- 章节入口表 ---------- */
/* 数组顺序：第1~10章、第12~17章；第11章因需要 argc/argv 单独处理 */
static void (*const chapters[])(void) = {
    run_ch01, run_ch02, run_ch03, run_ch04, run_ch05, run_ch06,
    run_ch07, run_ch08, run_ch09, run_ch10, run_ch12, run_ch13,
    run_ch14, run_ch15, run_ch16, run_ch17
};

static const char *const titles[] = {
    "第1章  预备知识",
    "第2章  初步认识C语言",
    "第3章  数据和C",
    "第4章  字符串和格式化I/O",
    "第5章  运算符、表达式和语句",
    "第6章  C控制语句：循环",
    "第7章  C控制语句：分支和跳转",
    "第8章  字符I/O和输入验证",
    "第9章  函数",
    "第10章 数组和指针",
    "第12章 存储/链接/内存管理",
    "第13章 文件输入/输出",
    "第14章 结构和其他数据形式",
    "第15章 位操作",
    "第16章 C预处理器和C库",
    "第17章 高级数据表示"
};

#define CHAPTER_COUNT ((int)(sizeof(chapters) / sizeof(chapters[0])))
#define LESSON_COUNT  17     /* 全书共 17 章（第11章不在 chapters 表内） */

/* 第11章需要 argc/argv 演示命令行参数，单独处理 */
extern void run_ch11(int argc, char *argv[]);

/* ---------- 进度文件 ---------- */
#define PROGRESS_FILE "learn_progress.txt"

/* 返回某章标题（1~17） */
static const char *lesson_title(int no)
{
    if (no >= 1 && no <= 10) return titles[no - 1];
    if (no == 11) return "第11章 字符串和字符串函数";
    if (no >= 12 && no <= 17) return titles[no - 2];
    return "";
}

/* 读取进度：返回上次学到的章节号（0 表示无记录）；timebuf 带回时间串 */
static int load_progress(char *timebuf, size_t buflen)
{
    timebuf[0] = '\0';
    FILE *f = fopen(PROGRESS_FILE, "r");
    if (!f) return 0;

    int no = 0;
    if (fscanf(f, "%d", &no) != 1) {
        fclose(f);
        return 0;
    }
    /* 跳过第一行剩余字符 */
    int c;
    while ((c = fgetc(f)) != '\n' && c != EOF) { /* 丢弃 */ }
    /* 第二行是学习时间（可选） */
    if (fgets(timebuf, (int)buflen, f)) {
        size_t n = strlen(timebuf);
        while (n > 0 && (timebuf[n - 1] == '\n' || timebuf[n - 1] == '\r'))
            timebuf[--n] = '\0';
    } else {
        timebuf[0] = '\0';
    }
    fclose(f);
    return (no >= 1 && no <= LESSON_COUNT) ? no : 0;
}

/* 保存进度：记录学到的章节号与当前时间 */
static void save_progress(int no)
{
    FILE *f = fopen(PROGRESS_FILE, "w");
    if (!f) return;

    char ts[32];
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    if (tm) {
        strftime(ts, sizeof ts, "%Y-%m-%d %H:%M", tm);
    } else {
        strcpy(ts, "now");
    }
    fprintf(f, "%d\n%s\n", no, ts);
    fclose(f);
}

/* ---------- 封面（含上次进度提示） ---------- */
static void cover(int last, const char *ts)
{
    demo_line("═");
    demo_center("C Primer Plus 全语法学习系统");
    demo_center("《C Primer Plus》(第6版) 全部语法知识点 · 交互式逐章学习");
    demo_center("章节按原书目录编排 · 进度自动保存 · 终端排版自适应宽度");
    demo_line("═");
    printf("\n");

    if (last >= 1) {
        printf("%s◆ 上次学习进度：%s", K_YEL, lesson_title(last));
        if (ts[0]) printf("（%s）", ts);
        printf("%s\n\n", K_RST);
    } else {
        demo_note("首次使用：还没有学习记录，将从第 1 章开始。");
        printf("\n");
    }

    demo_wrap("使用方法：输入章节号直接学习对应章节，输入 0 从头开始，直接"
              "回车则从上次进度继续。每章学完后可自行决定是否进入下一章；"
              "学习进度自动保存到 learn_progress.txt，下次运行会显示上次"
              "学到哪里。");
    printf("\n");
}

/* ---------- 章节选择菜单 ---------- */
static int choose_lesson(int last)
{
    demo_h2("章节菜单（共 17 章）");
    for (int i = 1; i <= LESSON_COUNT; i++) {
        printf("%s%2d%s  %s\n", K_YEL, i, K_RST, lesson_title(i));
    }
    printf("\n");
    printf("  0   从头开始学习\n");
    printf("  回车  从上次进度继续（第 %d 章）\n", (last >= 1) ? last : 1);

    char buf[32];
    for (;;) {
        printf("\n%s▶ 请输入章节号（0~17）：%s", K_CYA, K_RST);
        fflush(stdout);
        if (!fgets(buf, sizeof buf, stdin)) return 0;   /* 输入结束（EOF） */

        /* 去掉末尾换行/回车 */
        size_t n = strlen(buf);
        while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r'))
            buf[--n] = '\0';

        if (n == 0)   /* 直接回车：从上次进度继续 */
            return (last >= 1) ? last : 1;

        char *end = NULL;
        long v = strtol(buf, &end, 10);
        if (end != buf && v >= 0 && v <= LESSON_COUNT)
            return (int)v;

        printf("%s  输入无效，请输入 0~17 的章节号。%s\n", K_RED, K_RST);
    }
}

/* ---------- 运行单个章节 ---------- */
static void run_lesson(int no, int argc, char *argv[])
{
    if (no == 11) {
        run_ch11(argc, argv);
    } else if (no >= 1 && no <= 10) {
        chapters[no - 1]();
    } else if (no >= 12 && no <= 17) {
        chapters[no - 2]();
    }
}

/* ---------- 每章学完后询问是否继续 ---------- */
static int ask_next(int cur)
{
    char buf[16];
    for (;;) {
        printf("\n%s◆ 第 %d 章学习完毕。是否继续学习第 %d 章？%s\n",
               K_GRN, cur, cur + 1, K_RST);
        printf("   y 继续下一章   n 保存进度并退出   q 退出：");
        fflush(stdout);
        if (!fgets(buf, sizeof buf, stdin)) return 0;   /* EOF */
        int c = buf[0];
        if (c == 'y' || c == 'Y') return 1;
        if (c == 'n' || c == 'N' || c == 'q' || c == 'Q') return 0;
        printf("%s   输入无效，请输入 y / n / q。%s\n", K_RED, K_RST);
    }
}

/* ---------- 结尾总览 ---------- */
static void summary(void)
{
    printf("\n\n");
    demo_line("═");
    demo_center("全书总览");
    demo_line("═");
    printf("\n");

    const char *h[] = {"#", "章节", "核心语法覆盖"};
    const int   w[] = {3, 26, 39};
    demo_trow(h, w, 3, 1);

    const char *desc[] = {
        "C语言概述 · 编译流程 · 关键字全表 · 标识符",
        "程序结构 · main · 预处理 · 自定义函数",
        "全部数据类型 · sizeof · 溢出 · 进制",
        "字符串 · printf/scanf · #define · const",
        "全部运算符 · 类型转换 · 优先级表",
        "while/for/do-while · 嵌套循环",
        "if/switch/逻辑运算 · continue/break/goto",
        "getchar · EOF · 输入验证 · ctype.h",
        "原型/定义/调用 · 传值 · 递归",
        "数组与指针 · 多维数组 · 复合字面量",
        "存储类别 · 链接 · malloc 族 · 动态数组",
        "文本/二进制文件 · 随机访问 · 标准流",
        "struct/union/enum/typedef · 函数指针",
        "位运算 · 掩码 · 位字段 · 对齐",
        "宏与预处理 · 条件编译 · _Generic · 变参",
        "链表 · 队列 · 栈 · 二叉搜索树 · 泛型"
    };
    /* 注意：ch11 在 chapters 表之外单独运行，此处总览也要补上 */
    const char *title11 = "第11章 字符串和字符串函数";
    const char *desc11  = "字符串形式 · fgets · string.h · argc/argv";

    for (int i = 0; i < CHAPTER_COUNT; i++) {
        char no[8];
        snprintf(no, sizeof no, "%d", i + 1);
        demo_trow((const char *[]){no, titles[i], desc[i]}, w, 3, 0);
    }
    demo_trow((const char *[]){"11", title11, desc11}, w, 3, 0);
    demo_tline(w, 3);

    printf("\n");
    demo_note("演示过程中生成的文件：demo_data.txt、demo_data.bin（第13章"
              "文件 IO 的产物）与 learn_progress.txt（学习进度）。"
              "重新运行会自动重建。");
    printf("\n");
}

int main(int argc, char *argv[])
{
    demo_init();   /* 检测终端、启用颜色、读取宽度 */

    char ts[40];
    int last = load_progress(ts, sizeof ts);
    cover(last, ts);

    int no = choose_lesson(last);   /* 0=从头，1~17=指定章节 */
    int cur = (no == 0) ? 1 : no;

    while (cur <= LESSON_COUNT) {
        if (cur > 1) printf("\n\n");   /* 章节之间的间隔 */
        run_lesson(cur, argc, argv);
        save_progress(cur);            /* 学完即保存进度 */

        if (cur == LESSON_COUNT) {
            printf("\n\n");
            demo_line("=");
            demo_center("恭喜！你已学完全部 17 章，掌握了《C Primer Plus》"
                        "的全部语法知识");
            demo_line("=");
            break;
        }

        if (ask_next(cur) == 0) break;   /* 保存进度并退出 */
        cur++;
    }

    summary();
    return 0;
}
