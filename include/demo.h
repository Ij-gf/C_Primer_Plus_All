/*
 * demo.h —— C Primer Plus 全语法演示项目 公共头文件
 *
 * 项目：C_Primer_Plus_All
 * 目标：覆盖《C Primer Plus》(第6版) 全书全部语法知识点，每章一个源文件，
 *       纯自动顺序演示（零交互），终端排版精美、自适应宽度。
 *
 * 本文件提供统一的"终端渲染 + 排版"工具，所有章节文件必须只用这套 API
 * 输出，以保证全项目风格一致：
 *   - ANSI 颜色（自动检测终端，非终端 / 重定向时自动关闭）
 *   - 中英文混合文本的显示宽度计算（CJK 按 2 列宽）
 *   - 自动换行、居中、章节横幅、知识点清单、键值行
 *   - box-drawing 字符表格
 *
 * 编译要求：C11，gcc -std=c11 -Wall -Wextra
 */

#ifndef DEMO_H
#define DEMO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
#include <stdarg.h>
#include <ctype.h>

/* ================================================================
 * 分章入口函数：main.c 按顺序自动调用
 * ================================================================ */
void run_ch01(void);   /* 第1章 预备知识：C语言概览与关键字全表 */
void run_ch02(void);   /* 第2章 初步认识C：程序基本结构 */
void run_ch03(void);   /* 第3章 数据和C：全部数据类型 */
void run_ch04(void);   /* 第4章 字符串和格式化输入/输出 */
void run_ch05(void);   /* 第5章 运算符、表达式和语句 */
void run_ch06(void);   /* 第6章 C控制语句：循环 */
void run_ch07(void);   /* 第7章 C控制语句：分支和跳转 */
void run_ch08(void);   /* 第8章 字符输入/输出和输入验证 */
void run_ch09(void);   /* 第9章 函数 */
void run_ch10(void);   /* 第10章 数组和指针 */
void run_ch11(int argc, char *argv[]);   /* 第11章 字符串和字符串函数 */
void run_ch12(void);   /* 第12章 存储类别、链接和内存管理 */
void run_ch13(void);   /* 第13章 文件输入/输出 */
void run_ch14(void);   /* 第14章 结构和其他数据形式 */
void run_ch15(void);   /* 第15章 位操作 */
void run_ch16(void);   /* 第16章 C预处理器和C库 */
void run_ch17(void);   /* 第17章 高级数据表示 */

/* ================================================================
 * 终端初始化
 * ================================================================ */

/* 必须在 main() 开头调用一次：
 *   1. 检测 stdout 是否为终端，决定是否启用 ANSI 颜色
 *   2. Windows 上把控制台输出代码页切到 UTF-8（保证中文/制表符正常）
 *   3. 读取终端宽度（失败时用默认 78） */
void demo_init(void);

/* ================================================================
 * ANSI 颜色（颜色被禁用时全部变为空字符串）
 * 用法：printf("%s文字%s\n", K_CYA, K_RST);
 * ================================================================ */
extern const char *K_RST;   /* 复位 */
extern const char *K_BOLD;  /* 加粗 */
extern const char *K_DIM;   /* 暗淡 */
extern const char *K_UND;   /* 下划线 */
extern const char *K_RED;   /* 红 */
extern const char *K_GRN;   /* 绿 */
extern const char *K_YEL;   /* 黄 */
extern const char *K_BLU;   /* 蓝 */
extern const char *K_MAG;   /* 品红 */
extern const char *K_CYA;   /* 青 */
extern const char *K_WHT;   /* 白 */

/* ================================================================
 * 排版工具
 * ================================================================ */

/* 当前显示宽度（列数），已自适应终端，范围 [48, 160]，默认 78 */
int demo_w(void);

/* 字符串的显示宽度：ASCII 为 1 列，中文/全角字符为 2 列 */
int demo_cjk(const char *s);

/* 打印 s 并补空格到指定显示宽度（s 本身超过宽度时不截断） */
void demo_pad(const char *s, int width);

/* 按 demo_w() 宽度自动折行打印；保留 s 前导空格作为缩进 */
void demo_wrap(const char *s);

/* 居中打印（以 demo_w() 为基准） */
void demo_center(const char *s);

/* 打印一行字符串图案（如 "-" "=" "─"），重复到 demo_w() 宽度 */
void demo_line(const char *pat);

/* 章节大标题横幅，例如：
 *   ╔════════════════════════════════╗
 *   ║  第3章 数据和C                   ║
 *   ╚════════════════════════════════╝
 */
void demo_title(const char *s);

/* 小节标题：── 小节标题 ─────────── */
void demo_h2(const char *s);

/* 知识点小标题：◈ 知识点名称 */
void demo_h3(const char *s);

/* 知识点清单条目（章节开头列大纲用）：编号 + 内容，自动折行续行对齐 */
void demo_pt(int no, const char *s);

/* 键值对齐行：键名（加粗、补齐宽度） + "：" + 值 */
void demo_kv(const char *key, const char *val);

/* 说明/备注文字（暗淡色 + 自动折行，前缀 ※） */
void demo_note(const char *s);

/* 分隔带（如 ── 演示 ──） */
void demo_band(const char *s);

/* ================================================================
 * 表格（box-drawing 字符）
 * 用法：
 *   const char *h[] = {"运算符", "含义"};
 *   const int   w[] = {14, 20};
 *   demo_trow(h, w, 2, 1);              // 表头（带上下框线）
 *   demo_trow((const char*[]){"+", "加法"}, w, 2, 0);
 * 注意：列宽 w[i] 是"内容显示宽度"，每列实际还含两侧空格；
 *       所有列内容宽度之和 + 边框应 ≤ demo_w()-4，保证不溢出。
 * ================================================================ */
void demo_trow(const char *const *cells, const int *widths, int n, int head);
void demo_tline(const int *widths, int n);   /* 表格分隔线 */

#endif /* DEMO_H */
