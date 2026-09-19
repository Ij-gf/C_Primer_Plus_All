/*
 * ch14_struct.c —— 第14章 结构和其他数据形式
 *
 * 覆盖《C Primer Plus》第14章全部知识点：
 *   1. 结构体声明与定义（struct 模板与变量）
 *   2. 结构成员访问（. 运算符）
 *   3. 结构数组
 *   4. 嵌套结构
 *   5. 结构初始化：按位置 / 指定初始化器（.成员=）
 *   6. 结构赋值（整体赋值 = 成员级复制）
 *   7. 指向结构的指针（& 与 -> 运算符）
 *   8. 结构作为函数参数：传值 vs 传址
 *   9. 结构自引用：链表节点雏形
 *  10. union 共用体：内存重叠、大小 = 最大成员
 *  11. enum 枚举：隐式 / 显式赋值
 *  12. typedef 类型别名
 *  13. 函数指针：typedef 函数指针类型、函数指针数组调度
 *  14. 复杂声明阅读
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\ch14_struct.c -lm
 */

#include "demo.h"

/* ---------- 文件作用域的类型定义 ---------- */

/* 1. 结构体声明：struct 关键字 + 标签 Student + 成员列表 */
struct Student {
    char   name[16];   /* 成员：字符数组 */
    int    id;
    int    age;
    double score;
};

struct Point {
    int x;
    int y;
};

/* 4. 嵌套结构：成员是另一个结构变量 */
struct Rect {
    struct Point tl;   /* 左上角 */
    struct Point br;   /* 右下角 */
};

/* 9. 结构自引用：成员是指向同类结构的指针（链表节点雏形） */
struct Node {
    int data;
    struct Node *next;
};

/* 10. union 共用体：所有成员从同一地址开始，大小 = 最大成员 */
union Number {
    int    i;
    double d;
};

/* 对比用的普通结构：成员不重叠 */
struct Pair {
    int    i;
    double d;
};

/* 11. enum 枚举：隐式赋值（从 0 递增）/ 显式赋值 / 混合赋值 */
enum Color { RED, GREEN, BLUE };                /* RED=0 GREEN=1 BLUE=2 */
enum Level { LOW = 1, MID = 5, HIGH = 9 };
enum State { OFF = 0, ON, UNKNOWN = -1 };       /* ON = OFF+1 = 1 */

/* 12. typedef：为类型起别名 */
typedef struct Student Student;    /* 之后可直接写 Student，省略 struct */
typedef unsigned long long u64;
typedef int (*BinOp)(int, int);    /* 13. 函数指针类型：指向 返回int 且 两个int参数 的函数 */

/* ---------- 辅助函数（static，全部会被调用） ---------- */

/* 8a. 传值：参数是结构的副本，改副本不影响调用方 */
static void show_student(struct Student s)
{
    printf("  %s：学号 %d，年龄 %d，平均分 %.1f\n", s.name, s.id, s.age, s.score);
}

/* 8b. 传址：参数是结构指针，可通过 -> 修改原结构 */
static void bump_age(struct Student *ps)
{
    ps->age += 1;
}

/* 13. 加减乘除四个函数，用同一个函数指针类型 BinOp 指向 */
static int op_add(int a, int b) { return a + b; }
static int op_sub(int a, int b) { return a - b; }
static int op_mul(int a, int b) { return a * b; }
static int op_div(int a, int b) { return a / b; }

static void demo_whole(void);   /* 综合示例入口（定义在文件底部） */

void run_ch14(void)
{
    demo_title("第14章 结构和其他数据形式");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "结构体声明与定义（struct 模板与变量）");
    demo_pt(2, "结构成员访问（. 运算符）");
    demo_pt(3, "结构数组");
    demo_pt(4, "嵌套结构");
    demo_pt(5, "结构初始化：按位置 / 指定初始化器");
    demo_pt(6, "结构赋值与成员级复制");
    demo_pt(7, "指向结构的指针（& 与 ->）");
    demo_pt(8, "结构作为函数参数：传值 vs 传址");
    demo_pt(9, "结构自引用：链表节点雏形");
    demo_pt(10, "union 共用体：内存重叠");
    demo_pt(11, "enum 枚举：隐式/显式赋值");
    demo_pt(12, "typedef 类型别名");
    demo_pt(13, "函数指针与函数指针数组");
    demo_pt(14, "复杂声明阅读");
    demo_line("-");

    /* ---- 1. 声明与定义 ---- */
    demo_h3("1. 结构体声明与定义");
    demo_wrap("struct 关键字 + 标签 + 成员列表构成一个“模板”（即一种类型）。 "
              "模板本身不分配内存，只有用它定义变量时才真正分配内存。 "
              "例如 struct Student 这个模板，成员布局如下：");
    demo_band("struct Student 成员布局");
    const char *h1[] = {"成员", "类型", "字节"};
    const int   w1[] = {10, 10, 6};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"name", "char[16]", "16"}, w1, 3, 0);
    demo_trow((const char *[]){"id", "int", "4"}, w1, 3, 0);
    demo_trow((const char *[]){"age", "int", "4"}, w1, 3, 0);
    demo_trow((const char *[]){"score", "double", "8"}, w1, 3, 0);
    demo_note("结构大小可大于成员之和（对齐填充），见第15章。struct 可整体赋值，数组名不能。");

    /* ---- 2. 成员访问 ---- */
    demo_h3("2. 结构成员访问（. 运算符）");
    struct Student st1;              /* 定义结构变量 */
    strcpy(st1.name, "小明");
    st1.id = 1001;
    st1.age = 18;
    st1.score = 88.5;
    printf("  st1.name  = %s\n", st1.name);
    printf("  st1.id    = %d\n", st1.id);
    printf("  st1.age   = %d\n", st1.age);
    printf("  st1.score = %.1f\n", st1.score);

    /* ---- 5. 初始化（提前讲，因为下面数组初始化要用） ---- */
    demo_h3("5. 结构初始化：按位置 / 指定初始化器");
    struct Point p1 = {3, 7};               /* 按位置：x=3 y=7 */
    struct Point p2 = {.y = 10, .x = 5};    /* 指定初始化器（C99）：顺序可打乱 */
    struct Point p3 = p1;                   /* 6. 结构赋值：整体复制 */
    printf("  按位置初始化   p1 = {%d, %d}\n", p1.x, p1.y);
    printf("  指定初始化器   p2 = {.y=10, .x=5} = {%d, %d}\n", p2.x, p2.y);
    printf("  结构赋值       p3 = p1 → {%d, %d}（等价逐成员复制）\n", p3.x, p3.y);

    /* ---- 4. 嵌套结构 ---- */
    demo_h3("4. 嵌套结构");
    struct Rect r = {{2, 3}, {10, 8}};
    printf("  矩形左上角 (%d,%d) 右下角 (%d,%d)\n", r.tl.x, r.tl.y, r.br.x, r.br.y);
    printf("  宽 = %d，高 = %d（连续两次 . 访问嵌套成员）\n",
           r.br.x - r.tl.x, r.br.y - r.tl.y);

    /* ---- 3. 结构数组 ---- */
    demo_h3("3. 结构数组");
    struct Student class3[] = {
        {"小明", 1001, 18, 88.5},
        {"小红", 1002, 19, 92.0},
        {"小刚", 1003, 18, 76.5}
    };
    int n3 = (int)(sizeof(class3) / sizeof(class3[0]));
    demo_band("遍历打印结构数组（下标访问 + 成员选择）");
    const char *h2[] = {"姓名", "学号", "年龄", "平均分"};
    const int   w2[] = {10, 8, 6, 8};
    demo_trow(h2, w2, 4, 1);
    for (int i = 0; i < n3; i++) {
        char c0[128], c1[16], c2[16], c3[16];
        snprintf(c0, sizeof(c0), "%.15s", class3[i].name);   /* %.15s 消除截断警告 */
        snprintf(c1, sizeof(c1), "%d", class3[i].id);
        snprintf(c2, sizeof(c2), "%d", class3[i].age);
        snprintf(c3, sizeof(c3), "%.1f", class3[i].score);
        demo_trow((const char *[]){c0, c1, c2, c3}, w2, 4, 0);
    }
    demo_tline(w2, 4);

    /* ---- 7/8. 指针 与 传值/传址 ---- */
    demo_h3("7/8. 指向结构的指针 · 传值与传址");
    struct Student *ps = &st1;
    printf("  (*ps).name = %s，简写 ps->name = %s\n", (*ps).name, ps->name);
    printf("  ps->id = %d（-> 是 (*ps). 的简写）\n", ps->id);
    demo_band("函数调用对比：传值 vs 传址");
    printf("  调用前 st1.age = %d\n", st1.age);
    bump_age(&st1);
    printf("  bump_age(&st1) 后 st1.age = %d（传址修改了原结构）\n", st1.age);
    show_student(st1);
    demo_note("传值复制整个结构（开销大）；传址只复制一个指针，还能修改原结构。");

    /* ---- 9. 自引用 ---- */
    demo_h3("9. 结构自引用：链表节点雏形");
    struct Node node1 = {10, NULL};
    struct Node node2 = {20, NULL};
    struct Node node3 = {30, NULL};
    node1.next = &node2;
    node2.next = &node3;
    printf("  用 next 指针把三个节点串成链：\n  ");
    for (const struct Node *p = &node1; p != NULL; p = p->next)
        printf("%d%s", p->data, p->next ? " → " : "\n");
    demo_note("成员里不能放 struct Node 自身（递归），只能放指向同类结构的指针。");

    /* ---- 10. union ---- */
    demo_h3("10. union 共用体");
    union Number u;
    u.i = 42;
    printf("  存入 int：u.i = %d\n", u.i);
    u.d = 3.14;
    printf("  改存 double：u.d = %.2f\n", u.d);
    printf("  内存重叠：此时再读 u.i = %d（已被 double 覆盖）\n", u.i);
    printf("  sizeof(union Number) = %zu（取最大成员 double 的 8 字节）\n",
           sizeof(union Number));
    printf("  对比 struct Pair{i; d} = %zu（成员不重叠，大小相加）\n",
           sizeof(struct Pair));

    /* ---- 11. enum ---- */
    demo_h3("11. enum 枚举");
    enum Color col = GREEN;
    printf("  隐式赋值：RED=%d GREEN=%d BLUE=%d（从 0 递增）\n", RED, GREEN, BLUE);
    printf("  显式赋值：LOW=%d MID=%d HIGH=%d\n", LOW, MID, HIGH);
    printf("  混合赋值：OFF=%d ON=%d UNKNOWN=%d（ON 接在 OFF 后自动 +1）\n",
           OFF, ON, UNKNOWN);
    printf("  enum Color col = GREEN → %d\n", (int)col);

    /* ---- 12. typedef ---- */
    demo_h3("12. typedef 类型别名");
    Student stu2 = {"小红", 1002, 19, 92.0};   /* typedef 后省略 struct */
    u64 big = 18446744073709551615ULL;         /* u64 = unsigned long long */
    printf("  Student stu2：%s，学号 %d\n", stu2.name, stu2.id);
    printf("  u64 big = %llu（unsigned long long 的别名）\n", big);

    /* ---- 13. 函数指针 ---- */
    demo_h3("13. 函数指针与函数指针数组");
    BinOp ops[] = {op_add, op_sub, op_mul, op_div};   /* 函数指针数组 */
    const char *op_sym[] = {"+", "-", "*", "/"};
    const char *op_nm[] = {"加法", "减法", "乘法", "除法"};
    demo_band("用函数指针数组调度加减乘除（菜单/派发模式）");
    for (int i = 0; i < 4; i++)
        printf("  20 %s 5 = %2d   （%s：ops[%d](20,5)）\n",
               op_sym[i], ops[i](20, 5), op_nm[i], i);
    BinOp f = op_add;    /* 函数名本身就是函数指针 */
    printf("  函数名即指针：f(20, 5) = %d\n", f(20, 5));

    /* ---- 14. 复杂声明 ---- */
    demo_h3("14. 复杂声明阅读");
    demo_wrap("复杂声明“从内向外、先右后左”读：先找最内层标识符，看它右边的"
              "[] 或 ()（数组/函数），再看左边的 *（指针），逐层往外。注意"
              "[] 的优先级高于 *，括号可以改变结合方式：");
    demo_band("复杂声明对照表");
    const char *h3[] = {"声明", "含义"};
    const int   w3[] = {22, 40};
    demo_trow(h3, w3, 2, 1);
    demo_trow((const char *[]){"int *ap[3]", "ap 是数组，元素是 int* 指针"},
              w3, 2, 0);
    demo_trow((const char *[]){"int (*pa)[3]", "pa 是指针，指向 int[3] 数组"},
              w3, 2, 0);
    demo_trow((const char *[]){"char *(*fp)(int)", "fp 是指针，指向返回 char* 且"},
              w3, 2, 0);
    demo_trow((const char *[]){"", "形参为 int 的函数"},
              w3, 2, 0);
    demo_trow((const char *[]){"int (*ops[4])(int,int)", "ops 是数组，元素是函数指针"},
              w3, 2, 0);
    demo_trow((const char *[]){"", "（即上面 BinOp ops[] 的展开形式）"},
              w3, 2, 0);
    demo_tline(w3, 2);
    demo_note("函数指针配合 typedef 使用，如 BinOp 表示 int(*)(int,int) 类型。");

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把本章的 struct、enum、typedef、结构数组、函数指针数组组合成一个"
              "“图书管理系统”雏形：用 struct 定义图书、enum 给图书分类、typedef "
              "起别名，藏书放进结构数组，再用函数指针数组切换“按书名/按价格”两种"
              "打印动作。完整代码见本文件底部的 static demo_whole() 函数，可直接"
              "复制学习。");
    demo_band("示例：图书管理系统（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第14章 结束：结构是构建复杂数据类型的基石，第17章将基于结构实现链表与树");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（图书管理系统雏形）
 * 组合第14章知识点：struct 定义图书、enum 分类、typedef 起别名、
 * 结构数组存放藏书、函数指针数组切换“按书名/按价格”两种打印动作。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
typedef enum { IT, LIT, SCI } BookCat;      /* 图书分类：计算机/文学/科普 */
typedef struct {                            /* 图书（struct + typedef） */
    char   name[20];
    double price;
    BookCat cat;
} Book;
typedef void (*BookAction)(Book *, int);    /* 函数指针类型：打印动作 */

static const char *cat_name(BookCat c)
{
    switch (c) {
    case IT:  return "计算机";
    case LIT: return "文学";
    default:  return "科普";
    }
}

/* qsort 比较函数（static）：按书名 */
static int cmp_bname(const void *a, const void *b)
{
    return strcmp(((const Book *)a)->name, ((const Book *)b)->name);
}

/* qsort 比较函数（static）：按价格 */
static int cmp_bprice(const void *a, const void *b)
{
    double d = ((const Book *)a)->price - ((const Book *)b)->price;
    return (d > 0) - (d < 0);
}

/* 打印动作一：按书名排序后打印 */
static void show_by_name(Book *lib, int n)
{
    qsort(lib, (size_t)n, sizeof(Book), cmp_bname);
    for (int i = 0; i < n; i++)
        printf("    %-16s %5.1f 元 [%s]\n",
               lib[i].name, lib[i].price, cat_name(lib[i].cat));
}

/* 打印动作二：按价格排序后打印 */
static void show_by_price(Book *lib, int n)
{
    qsort(lib, (size_t)n, sizeof(Book), cmp_bprice);
    for (int i = 0; i < n; i++)
        printf("    %-16s %5.1f 元 [%s]\n",
               lib[i].name, lib[i].price, cat_name(lib[i].cat));
}

static void demo_whole(void)
{
    Book lib[] = {
        {"C Primer Plus", 79.0, IT},
        {"三体",          38.0, SCI},
        {"红楼梦",        29.5, LIT},
        {"算法导论",      99.0, IT}
    };
    int n = (int)(sizeof(lib) / sizeof(lib[0]));

    BookAction op[] = {show_by_name, show_by_price};   /* 函数指针数组 */
    const char *tag[] = {"按书名排序后打印", "按价格排序后打印"};

    for (int i = 0; i < 2; i++) {
        printf("  %s：\n", tag[i]);
        op[i](lib, n);                                  /* 用函数指针调度 */
    }
}
