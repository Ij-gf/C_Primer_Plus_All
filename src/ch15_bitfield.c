/*
 * ch15_bitfield.c —— 第15章 位操作
 *
 * 覆盖《C Primer Plus》第15章全部知识点：
 *   1. 二进制与补码概念
 *   2. 按位运算符 & | ^ ~ << >>
 *   3. 按位与掩码：取位 / 提取字节
 *   4. 按位或置位、按位异或翻转、按位取反
 *   5. 移位：左移等价乘 2^n、右移等价除 2^n
 *   6. 位字段 struct 位域（:n 语法）
 *   7. _Alignas / _Alignof 对齐
 *   8. 位运算应用：权限标志、RGB 打包
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\ch15_bitfield.c -lm
 */

#include "demo.h"

/* 6. 位字段：用 :n 指定每个成员占用的位数（C11 标准语法） */
struct BDate {
    unsigned day   : 5;    /* 日 1..31，需 5 位 */
    unsigned month : 4;    /* 月 1..12，需 4 位 */
    unsigned year  : 12;   /* 年 0..4095，需 12 位 */
};

/* 位字段：把一个字节拆成高低两半 */
struct Bits8 {
    unsigned low  : 4;
    unsigned high : 4;
};

/* 7. 对齐演示结构：成员按各自对齐要求插入填充字节 */
struct AlignA { char a; int b; };      /* 1 + 填充3 + 4 = 8 */
struct AlignB { char a; double b; };   /* 1 + 填充7 + 8 = 16 */

/* 8. 权限标志：枚举 + 移位常量（位 0/1/2 各代表一种权限） */
enum Perm { P_READ = 1u << 0, P_WRITE = 1u << 1, P_EXEC = 1u << 2 };

/* 把 unsigned 值按低 n 位以二进制形式打印（辅助函数，static） */
static void print_bits(unsigned int v, int n)
{
    for (int i = n - 1; i >= 0; i--)
        printf("%c", ((v >> i) & 1u) ? '1' : '0');
}

static void demo_whole(void);   /* 综合示例入口（定义在文件底部） */

void run_ch15(void)
{
    demo_title("第15章 位操作");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "二进制与补码概念");
    demo_pt(2, "按位运算符 & | ^ ~ << >>");
    demo_pt(3, "按位与掩码：取位 / 提取字节");
    demo_pt(4, "按位或置位、异或翻转、取反");
    demo_pt(5, "移位：左移乘 2、右移除 2");
    demo_pt(6, "位字段 struct 位域（:n 语法）");
    demo_pt(7, "_Alignas / _Alignof 对齐");
    demo_pt(8, "位运算应用：权限标志、RGB 打包");
    demo_line("-");

    /* ---- 1. 二进制与补码 ---- */
    demo_h3("1. 二进制与补码概念");
    demo_wrap("计算机内部一切数据都是二进制。整数用补码表示：正数原码，负数"
              "取反加一。例如 -1 的补码是全 1。这样加减法可以统一用加法电路"
              "完成。验证如下：");
    printf("  -1 的 32 位补码：0x%08X\n", (unsigned int)(-1));
    printf("  -2 的 32 位补码：0x%08X\n", (unsigned int)(-2));
    printf("  取反加一：~5 + 1 = %d（= -5，验证补码规则）\n", ~5 + 1);

    /* ---- 2. 按位运算符表 ---- */
    demo_h3("2. 按位运算符总览");
    demo_band("六个位运算符（作用于整数类型的每一位）");
    const char *h1[] = {"运算符", "名称", "作用"};
    const int   w1[] = {6, 12, 32};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"&", "按位与", "全 1 才 1，用于取位/清零"}, w1, 3, 0);
    demo_trow((const char *[]){"|", "按位或", "有 1 即 1，用于置位"}, w1, 3, 0);
    demo_trow((const char *[]){"^", "按位异或", "相异为 1，用于翻转"}, w1, 3, 0);
    demo_trow((const char *[]){"~", "按位取反", "单目运算，0/1 互换"}, w1, 3, 0);
    demo_trow((const char *[]){"<<", "左移", "右边补 0，等价乘 2 的 n 次方"}, w1, 3, 0);
    demo_trow((const char *[]){" >>", "右移", "无符号左边补 0，等价除 2 的 n 次方"}, w1, 3, 0);

    demo_h3("2.1 逐位演示（12 与 25 的低 8 位）");
    unsigned int a = 12u, b = 25u;
    printf("  12 = "); print_bits(a, 8); printf("\n");
    printf("  25 = "); print_bits(b, 8); printf("\n");
    printf("  ---------------------------------\n");
    printf("  12 & 25 = %2u = ", a & b); print_bits(a & b, 8);
    printf("   按位与：全 1 才 1\n");
    printf("  12 | 25 = %2u = ", a | b); print_bits(a | b, 8);
    printf("   按位或：有 1 即 1\n");
    printf("  12 ^ 25 = %2u = ", a ^ b); print_bits(a ^ b, 8);
    printf("   按位异或：相异为 1\n");
    printf("  ~12    = %2u = ", ~a & 0xFFu); print_bits(~a & 0xFFu, 8);
    printf("   按位取反（显示低 8 位）\n");

    /* ---- 3. 掩码：取位 / 提取字节 ---- */
    demo_h3("3. 按位与掩码：取位 / 提取字节");
    unsigned char c8 = 0xB4u;               /* 二进制 1011 0100 */
    printf("  0xB4 = "); print_bits(c8, 8); printf("\n");
    printf("  第 5 位 = %u（(c8 >> 5) & 1 提取特定位）\n", (c8 >> 5) & 1u);
    printf("  第 6 位 = %u\n", (c8 >> 6) & 1u);

    unsigned int word = 0x12345678u;
    printf("  word = 0x%08X，用掩码 0xFF 提取 4 个字节：\n", word);
    printf("  字节0 = 0x%02X   （word & 0xFF）\n", word & 0xFFu);
    printf("  字节1 = 0x%02X   （(word >> 8) & 0xFF）\n", (word >> 8) & 0xFFu);
    printf("  字节2 = 0x%02X   （(word >> 16) & 0xFF）\n", (word >> 16) & 0xFFu);
    printf("  字节3 = 0x%02X   （(word >> 24) & 0xFF）\n", (word >> 24) & 0xFFu);

    /* ---- 4. 置位 / 翻转 / 清零 ---- */
    demo_h3("4. 置位 · 翻转 · 清零");
    unsigned char fl = 0x00u;
    fl |= 1u << 3;      /* 置位第 3 位 */
    printf("  置位后 fl = 0x%02X = ", fl); print_bits(fl, 8); printf("\n");
    fl ^= 1u << 3;      /* 异或翻转第 3 位 */
    printf("  翻转后 fl = 0x%02X = ", fl); print_bits(fl, 8); printf("\n");
    fl ^= 1u << 3;      /* 再翻转回来 */
    printf("  再翻转 fl = 0x%02X = ", fl); print_bits(fl, 8); printf("\n");
    fl &= ~(1u << 2);   /* 清零第 2 位（与 取反 组合） */
    printf("  清零第2位 fl = 0x%02X = ", fl); print_bits(fl, 8); printf("\n");

    /* ---- 5. 移位 ---- */
    demo_h3("5. 移位：左移乘 2、右移除 2");
    printf("  5 << 1 = %d（左移 1 位 = 乘 2）\n", 5 << 1);
    printf("  5 << 3 = %d（左移 3 位 = 乘 8）\n", 5 << 3);
    printf("  40 >> 3 = %d（右移 3 位 = 除 8）\n", 40 >> 3);
    demo_note("无符号右移左边补 0；负数右移是实现定义行为（多数为算术移位），"
              "应避免。");

    /* ---- 6. 位字段 ---- */
    demo_h3("6. 位字段 struct 位域（:n 语法）");
    demo_wrap("位字段允许按“位”声明结构成员，写法是 成员名 : 位数。"
              "多个位字段可以紧凑打包，节省内存，常用于硬件寄存器与"
              "协议解析。以下 BDate 把日期 21 位打包：");
    struct BDate bd;
    bd.day = 25; bd.month = 12; bd.year = 2026;
    printf("  写入：day=25 month=12 year=2026（5+4+12 = 21 位）\n");
    printf("  读出：%u-%u-%u（打包后按字段解包）\n", bd.year, bd.month, bd.day);
    printf("  sizeof(struct BDate) = %zu（21 位实际占用 4 字节）\n",
           sizeof(struct BDate));

    demo_band("位字段拼装字节");
    struct Bits8 bt;
    bt.low = 0x5u;
    bt.high = 0xAu;
    printf("  low=0x%X high=0x%X\n", bt.low, bt.high);
    unsigned char byte = (unsigned char)((bt.high << 4) | bt.low);
    printf("  拼装 (high<<4)|low = 0x%02X（等价一个字节两半）\n", byte);

    /* ---- 7. 对齐 ---- */
    demo_h3("7. _Alignas / _Alignof 对齐（C11）");
    demo_wrap("_Alignof(类型) 返回该类型的对齐要求（单位字节）；_Alignas(n) 声明"
              "变量按 n 字节对齐。结构体成员之间会自动插入填充字节，使每个成员"
              "满足对齐要求：");
    printf("  _Alignof(char)   = %zu\n", _Alignof(char));
    printf("  _Alignof(int)    = %zu\n", _Alignof(int));
    printf("  _Alignof(double) = %zu\n", _Alignof(double));
    printf("  sizeof(AlignA) = %zu（char 1 + 填充 3 + int 4 = 8）\n",
           sizeof(struct AlignA));
    printf("  sizeof(AlignB) = %zu（char 1 + 填充 7 + double 8 = 16）\n",
           sizeof(struct AlignB));
    _Alignas(16) char buf16[32];
    printf("  _Alignas(16) 数组地址 %% 16 = %llu（应为 0，即 16 字节对齐）\n",
           (unsigned long long)((uintptr_t)&buf16 % 16));

    /* ---- 8. 应用：权限标志 / RGB ---- */
    demo_h3("8. 位运算应用：权限标志 / RGB 打包");
    demo_band("权限标志：每一位表示一种权限");
    unsigned int perm = P_READ | P_EXEC;
    printf("  perm = 0x%X（P_READ | P_EXEC）\n", perm);
    printf("  检查 P_READ ：%s\n", (perm & P_READ) ? "有" : "无");
    printf("  检查 P_WRITE：%s\n", (perm & P_WRITE) ? "有" : "无");
    printf("  检查 P_EXEC ：%s\n", (perm & P_EXEC) ? "有" : "无");

    demo_band("RGB 打包：把 3 个颜色分量挤进一个 24 位整数");
    unsigned int rgb = (0x33u << 16) | (0x66u << 8) | 0x99u;
    printf("  打包 (0x33<<16)|(0x66<<8)|0x99 = 0x%06X\n", rgb);
    printf("  解包 R=0x%02X G=0x%02X B=0x%02X\n",
           (rgb >> 16) & 0xFFu, (rgb >> 8) & 0xFFu, rgb & 0xFFu);

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把按位或置位、按位与掩码判断、位字段打包与移位解包组合成一个"
              "“权限标志 + 日期打包”小程序：先用按位或一次授予读/写/执行三种"
              "权限，再用掩码判断、按位与取反撤销，最后用位字段把日期打包成"
              "20 位并用移位 + 掩码重新解出。完整代码见本文件底部的 static "
              "demo_whole() 函数，可直接复制学习。");
    demo_band("示例：权限标志与日期打包（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第15章 结束：位运算擅长压缩状态与底层控制，第16章将转入预处理与标准库");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（权限标志 + 日期打包）
 * 组合第15章知识点：枚举 + 移位生成权限位、按位或置位、按位与掩码
 * 判断、按位与取反撤销、位字段打包日期、移位 + 掩码解包。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
enum Flag { FLAG_READ = 1u << 0, FLAG_WRITE = 1u << 1, FLAG_EXEC = 1u << 2 };

struct PackDate {
    unsigned day  : 5;
    unsigned mon  : 4;
    unsigned year : 11;
};

/* 按位与掩码判断：perm 里是否含 bit 这一位 */
static const char *has_perm(unsigned int perm, unsigned int bit)
{
    return (perm & bit) ? "有" : "无";
}

static void demo_whole(void)
{
    unsigned int perm = FLAG_READ | FLAG_WRITE | FLAG_EXEC;   /* 按位或置位 */
    printf("  初始权限 perm = 0x%X = ", perm);
    print_bits(perm, 8);
    printf("\n");
    printf("  读 %s，写 %s，执行 %s（按位与掩码判断）\n",
           has_perm(perm, FLAG_READ), has_perm(perm, FLAG_WRITE), has_perm(perm, FLAG_EXEC));

    perm &= ~FLAG_WRITE;                      /* 按位与取反：撤销“写”权限 */
    printf("  撤销写后：写 %s（perm = 0x%X）\n", has_perm(perm, FLAG_WRITE), perm);

    struct PackDate d = {20u, 9u, 2026u};
    printf("  位字段打包日期：%u-%02u-%02u（共 %zu 字节）\n",
           d.year, d.mon, d.day, sizeof(struct PackDate));

    unsigned int packed = ((unsigned int)d.year << 9) |
                          ((unsigned int)d.mon << 5) | d.day;
    printf("  移位打包 0x%X：年=%u 月=%u 日=%u（移位+掩码解包）\n",
           packed, packed >> 9, (packed >> 5) & 0xFu, packed & 0x1Fu);
}
