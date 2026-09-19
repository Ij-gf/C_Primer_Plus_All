/*
 * demo_render.c —— 终端渲染与排版工具的实现
 * 对应头文件：include/demo.h
 */

#include "demo.h"

/* ---------- 控制台宽度探测 ---------- */
#ifdef _WIN32
#include <io.h>
#include <windows.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#endif

/* ---------- 全局状态 ---------- */
static int g_width = 78;     /* 当前显示宽度 */
static int g_color = 1;      /* 颜色开关 */

const char *K_RST  = "";
const char *K_BOLD = "";
const char *K_DIM  = "";
const char *K_UND  = "";
const char *K_RED  = "";
const char *K_GRN  = "";
const char *K_YEL  = "";
const char *K_BLU  = "";
const char *K_MAG  = "";
const char *K_CYA  = "";
const char *K_WHT  = "";

void demo_init(void)
{
    int tty = 0;

#ifdef _WIN32
    tty = _isatty(_fileno(stdout));
    if (tty) {
        /* 切到 UTF-8 输出代码页，保证中文与制表符正常显示 */
        SetConsoleOutputCP(65001);
        /* 读取控制台窗口宽度 */
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO info;
        if (GetConsoleScreenBufferInfo(h, &info)) {
            int w = info.srWindow.Right - info.srWindow.Left + 1;
            if (w >= 48 && w <= 300)
                g_width = w;
        }
    }
#else
    tty = isatty(STDOUT_FILENO);
    if (tty) {
        struct winsize ws;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) {
            if (ws.ws_col >= 48 && ws.ws_col <= 300)
                g_width = ws.ws_col;
        }
    }
#endif

    if (tty) {
        g_color = 1;
        K_RST  = "\x1b[0m";
        K_BOLD = "\x1b[1m";
        K_DIM  = "\x1b[2m";
        K_UND  = "\x1b[4m";
        K_RED  = "\x1b[31m";
        K_GRN  = "\x1b[32m";
        K_YEL  = "\x1b[33m";
        K_BLU  = "\x1b[34m";
        K_MAG  = "\x1b[35m";
        K_CYA  = "\x1b[36m";
        K_WHT  = "\x1b[37m";
    } else {
        g_color = 0;
    }
}

int demo_w(void)
{
    return g_width;
}

/* ---------- CJK 显示宽度 ---------- */
int demo_cjk(const char *s)
{
    int w = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        if (*p < 0x80) {
            w++;
            p++;
        } else if ((*p & 0xE0) == 0xC0) {
            w++;            /* 2 字节（拉丁扩展等），按 1 列 */
            p += 2;
        } else if ((*p & 0xF0) == 0xE0) {
            w += 2;         /* 3 字节（CJK 等），按 2 列 */
            p += 3;
        } else if ((*p & 0xF8) == 0xF0) {
            w += 2;         /* 4 字节（emoji 等），按 2 列 */
            p += 4;
        } else {
            w++;
            p++;
        }
    }
    return w;
}

/* ---------- 补齐打印 ---------- */
void demo_pad(const char *s, int width)
{
    int cw = demo_cjk(s);
    printf("%s", s);
    while (cw < width) {
        putchar(' ');
        cw++;
    }
}

/* ---------- 自动折行（保留前导空格作缩进） ---------- */

/* 返回第一个字符占用的字节数及显示宽度 */
static int utf8_step(const char *s, int *colw)
{
    const unsigned char *p = (const unsigned char *)s;
    int step;
    if (*p < 0x80) { step = 1; *colw = 1; }
    else if ((*p & 0xE0) == 0xC0) { step = 2; *colw = 1; }
    else if ((*p & 0xF0) == 0xE0) { step = 3; *colw = 2; }
    else if ((*p & 0xF8) == 0xF0) { step = 4; *colw = 2; }
    else { step = 1; *colw = 1; }
    return step;
}

void demo_wrap(const char *s)
{
    int maxw = g_width;
    const char *p = s;
    int indent = 0;
    while (*p == ' ' || *p == '\t') indent++;
    if (indent > maxw - 4) indent = maxw - 4;   /* 缩进防溢出 */

    int col = 0;         /* 当前行已用列数 */
    int line_first = 1;  /* 行首时不补空格 */

#define WRAP_FLUSH() do { \
        putchar('\n'); \
        for (int i = 0; i < indent; i++) putchar(' '); \
        col = indent; line_first = 1; \
    } while (0)

    char word[512];
    int  wlen = 0;
    const char *q = p;

    while (*q) {
        if (*q == ' ' || *q == '\t') {
            if (wlen > 0) {
                word[wlen] = '\0';
                int ww = demo_cjk(word);
                if (ww > maxw - indent) {
                    /* 单个超长词：按字符折行 */
                    const char *r = word;
                    while (*r) {
                        int cw;
                        int step = utf8_step(r, &cw);
                        if (col + cw > maxw) WRAP_FLUSH();
                        for (int i = 0; i < step; i++) putchar(*r++);
                        col += cw;
                    }
                    line_first = 0;
                } else {
                    if (col + ww > maxw) WRAP_FLUSH();
                    if (!line_first) { putchar(' '); col++; }
                    printf("%s", word);
                    col += ww;
                    line_first = 0;
                }
                wlen = 0;
            }
            while (*q == ' ' || *q == '\t') q++;
        } else {
            if (wlen < (int)sizeof(word) - 1)
                word[wlen++] = *q;
            q++;
        }
    }
    if (wlen > 0) {
        word[wlen] = '\0';
        int ww = demo_cjk(word);
        if (ww > maxw - indent) {
            const char *r = word;
            while (*r) {
                int cw;
                int step = utf8_step(r, &cw);
                if (col + cw > maxw) WRAP_FLUSH();
                for (int i = 0; i < step; i++) putchar(*r++);
                col += cw;
            }
        } else {
            if (col + ww > maxw) WRAP_FLUSH();
            if (!line_first) { putchar(' '); col++; }
            printf("%s", word);
        }
    }
    putchar('\n');
#undef WRAP_FLUSH
}

/* ---------- 居中 ---------- */
void demo_center(const char *s)
{
    int cw = demo_cjk(s);
    int pad = (g_width - cw) / 2;
    if (pad < 1) pad = 1;
    for (int i = 0; i < pad; i++) putchar(' ');
    printf("%s\n", s);
}

/* ---------- 整行图案 ---------- */
void demo_line(const char *pat)
{
    int w = demo_cjk(pat);
    if (w < 1) w = 1;
    int n = g_width / w;
    for (int i = 0; i < n; i++)
        printf("%s", pat);
    putchar('\n');
}

/* ---------- 章节大标题横幅 ---------- */
void demo_title(const char *s)
{
    int w = g_width - 2;
    if (w < 20) w = 20;

    printf("%s", K_CYA);
    printf("╔");
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╗");
    printf("%s\n", K_RST);

    /* 内容行居中 */
    int cw = demo_cjk(s);
    int left = (w - 2 - cw) / 2;
    if (left < 1) left = 1;
    printf("%s║%s", K_CYA, K_BOLD);
    for (int i = 0; i < left; i++) putchar(' ');
    printf("%s", s);
    for (int i = 0; i < w - 2 - left - cw; i++) putchar(' ');
    printf("%s║%s\n", K_CYA, K_RST);

    printf("%s╚", K_CYA);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╝");
    printf("%s\n\n", K_RST);
}

/* ---------- 小节标题 ---------- */
void demo_h2(const char *s)
{
    printf("\n%s", K_BOLD);
    printf("── %s ", s);
    /* 补足横线到宽度 */
    int used = 3 + demo_cjk(s) + 1;
    while (used < g_width - 1) {
        printf("─");
        used++;
    }
    printf("%s\n", K_RST);
}

/* ---------- 知识点小标题 ---------- */
void demo_h3(const char *s)
{
    printf("%s◈ %s%s\n", K_CYA, s, K_RST);
}

/* ---------- 知识点清单条目 ---------- */
void demo_pt(int no, const char *s)
{
    char head[16];
    snprintf(head, sizeof(head), "%2d. ", no);
    printf("%s%s%s", K_YEL, head, K_RST);
    int col = 4;
    int maxw = g_width;
    /* 简单折行：按字符走 */
    const char *p = s;
    while (*p) {
        if (col >= maxw) {
            putchar('\n');
            printf("     ");
            col = 4;
        }
        int step = ((*p & 0xF0) == 0xF0) ? 4 :
                   ((*p & 0xE0) == 0xE0) ? 3 :
                   ((*p & 0xC0) == 0xC0) ? 2 : 1;
        for (int i = 0; i < step; i++) putchar(*p++);
        col += (step >= 3) ? 2 : 1;
    }
    putchar('\n');
}

/* ---------- 键值对齐行 ---------- */
void demo_kv(const char *key, const char *val)
{
    printf("%s%s%s", K_GRN, key, K_RST);
    demo_pad("", 18 - demo_cjk(key) - demo_cjk("："));  /* 键列宽 18（含冒号） */
    printf("：%s\n", val);
}

/* ---------- 说明/备注 ---------- */
void demo_note(const char *s)
{
    printf("%s※ %s%s\n", K_DIM, s, K_RST);
}

/* ---------- 分隔带 ---------- */
void demo_band(const char *s)
{
    printf("%s", K_MAG);
    printf("┌─ %s ", s);
    int used = 4 + demo_cjk(s);
    while (used < g_width - 1) { printf("─"); used++; }
    printf("┐");
    printf("%s\n", K_RST);
}

/* ---------- 表格 ---------- */
void demo_tline(const int *widths, int n)
{
    printf("├");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < widths[i] + 2; j++) printf("─");
        if (i < n - 1) printf("┼");
    }
    printf("┤");
    putchar('\n');
}

void demo_trow(const char *const *cells, const int *widths, int n, int head)
{
    if (head) demo_tline(widths, n);
    printf("%s", head ? K_BOLD : "");
    printf("│");
    for (int i = 0; i < n; i++) {
        putchar(' ');
        demo_pad(cells[i], widths[i]);
        putchar(' ');
        printf("│");
    }
    printf("%s\n", K_RST);
    if (head) demo_tline(widths, n);
}
