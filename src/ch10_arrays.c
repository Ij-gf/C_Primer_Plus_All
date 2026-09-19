/*
 * ch10_arrays.c —— 第10章 数组和指针
 *
 * 覆盖《C Primer Plus》第10章全部知识点：
 *   1. 一维数组：声明、初始化、部分初始化、越界风险
 *   2. 二维数组与两种初始化写法（内层花括号 / 省略）
 *   3. const 数组与 const 指针（三种组合形态）
 *   4. 指针与数组的等价：a[i] ≡ *(a+i)
 *   5. 指针算术：p+1 移动一个元素、p++ 遍历
 *   6. 数组名是首元素地址；sizeof 数组 vs 指针
 *   7. 把数组传给函数：形参 int a[] 退化为指针
 *   8. const 形参保护数组内容、函数返回指针
 *   9. 复合字面量 (int[]){…}（C99）与变长数组 VLA
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\*.c -o cpp_demo.exe -lm
 */

#include "demo.h"

/* ---- 辅助函数（static，仅本文件可见） ---- */

/* 综合示例函数的前向声明（定义见本文件底部） */
static void demo_whole10(void);

/* 打印一维数组；形参 const int a[] 退化为 const int *a，const 保护内容 */
static void show_arr(const int *a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    putchar('\n');
}

/* 二维数组行和：形参退化为 const int (*a)[3]，const 保证只读 */
static int sum_rows(const int a[][3], int rows)
{
    int s = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < 3; c++)
            s += a[r][c];
    return s;
}

/* 返回指向最大元素的指针（函数返回指针的演示） */
static int *find_max(int *a, int n)
{
    int *pmax = a;
    for (int i = 1; i < n; i++)
        if (a[i] > *pmax)
            pmax = &a[i];
    return pmax;
}

void run_ch10(void)
{
    demo_title("第10章 数组和指针");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "一维数组：声明、初始化、部分初始化、越界风险");
    demo_pt(2, "二维数组与两种初始化写法");
    demo_pt(3, "const 数组与 const 指针（三种组合）");
    demo_pt(4, "指针与数组等价：a[i] ≡ *(a+i)");
    demo_pt(5, "指针算术：p+1 移动一个元素、p++ 遍历");
    demo_pt(6, "数组名是首元素地址；sizeof 数组 vs 指针");
    demo_pt(7, "数组传参：形参 int a[] 退化为指针、const 保护");
    demo_pt(8, "函数返回指针、指针运算");
    demo_pt(9, "复合字面量 (int[]){…}（C99）与变长数组 VLA");
    demo_line("-");

    /* ---- 1. 一维数组 ---- */
    demo_h3("1. 一维数组：声明、初始化与越界风险");
    demo_wrap("数组是“同类型元素的集合”。int a[6] 开辟 6 个 int 的连续内存，"
              "下标从 0 到 5。初始化可全部给出、部分给出（其余自动补 0），"
              "也可省略长度由编译器推算。");
    int a1[6] = {10, 20, 30, 40, 50, 60};
    printf("  数组 a1[6] 内容：");
    show_arr(a1, 6);
    int a2[5] = {1, 2, 3};                /* 部分初始化：其余自动补 0 */
    printf("  部分初始化 a2[5]={1,2,3}：");
    show_arr(a2, 5);
    int a3[] = {7, 8, 9};                 /* 省略长度：由编译器推算 */
    printf("  省略长度 a3[]={7,8,9}：sizeof=%zu，共 %d 个元素\n",
           sizeof(a3), (int)(sizeof(a3) / sizeof(a3[0])));

    demo_band("初始化方式对照");
    const char *h1[] = {"写法", "数组内容", "说明"};
    const int   w1[] = {20, 22, 18};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"int a[5]={1,2,3}", "{1,2,3,0,0}", "部分初始化补 0"},
              w1, 3, 0);
    demo_trow((const char *[]){"int b[5]={0}", "{0,0,0,0,0}", "常用清零写法"},
              w1, 3, 0);
    demo_trow((const char *[]){"int c[]={1,2,3}", "大小自动为 3", "省略长度由编译器推"},
              w1, 3, 0);
    demo_trow((const char *[]){"int d[5]={[3]=9}", "指定下标 3 处为 9", "C99 指定初始化器"},
              w1, 3, 0);
    demo_note("越界风险：C 不检查数组下标，a[6] 或 a[-1] 会访问相邻内存，"
              "属于未定义行为，可能读到无关数据甚至使程序崩溃。");

    /* ---- 2. 二维数组 ---- */
    demo_h3("2. 二维数组与初始化");
    demo_wrap("二维数组是“数组的数组”：int grid[2][3] 有 2 行 3 列，内存按行"
              "连续存放。初始化可用内层花括号逐行给出，也可省略内层花括号"
              "按行顺序一次性填充。");
    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};   /* 内层花括号分行 */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-braces"
    int flat[2][3] = {1, 2, 3, 4, 5, 6};       /* 省略内层花括号 */
#pragma GCC diagnostic pop
    printf("  grid 矩阵（内层花括号初始化）：\n");
    for (int r = 0; r < 2; r++) {
        printf("    第 %d 行：", r);
        for (int c = 0; c < 3; c++)
            printf("%d ", grid[r][c]);
        printf("→ 行和 = %d\n", sum_rows((const int (*)[3])&grid[r], 1));
    }
    printf("  省略内层花括号的 flat：行和 = %d（等价于分行写法）\n",
           sum_rows((const int (*)[3])flat, 2));

    demo_band("二维数组初始化写法");
    const char *h2[] = {"写法", "效果", "说明"};
    const int   w2[] = {26, 20, 18};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"int g[2][3]={{1,2},{3}}", "内层花括号分行", "缺失元素自动补 0"},
              w2, 3, 0);
    demo_trow((const char *[]){"int g[2][3]={1,2,3,4,5,6}", "按行顺序填充", "等价于分行写法"},
              w2, 3, 0);
    demo_trow((const char *[]){"int g[2][3]={0}", "全部清零", "每行每列均为 0"},
              w2, 3, 0);

    /* ---- 3. const 数组与 const 指针 ---- */
    demo_h3("3. const 数组与 const 指针");
    const int days[7] = {31, 28, 31, 30, 31, 30, 31};
    demo_wrap("const 数组的元素只读：声明后任何 days[i]=x 都是编译错误。"
              "const 与指针组合共有三种形态，规则是“const 修饰谁，谁就"
              "不能被改”。");
    printf("  const 数组 days 前 3 个元素：%d、%d、%d（只读）\n",
           days[0], days[1], days[2]);
    int val = 5;
    const int *p1 = &val;      /* 指向 const int：不能通过 p1 改 *p1 */
    int *const p2 = &val;      /* const 指针：p2 不能再指向别处 */
    printf("  const int *p1：*p1=%d（不可通过 p1 修改所指值）\n", *p1);
    printf("  int *const p2：*p2=%d（p2 本身不可再指向别处）\n", *p2);

    demo_band("const 与指针的三种组合");
    const char *h3[] = {"写法", "可改对象", "不可改对象"};
    const int   w3[] = {22, 14, 20};
    demo_trow(h3, w3, 3, 1);
    demo_trow((const char *[]){"const int *p", "p 本身可改", "*p 指向的值"},
              w3, 3, 0);
    demo_trow((const char *[]){"int *const p", "*p 可改", "p 本身"},
              w3, 3, 0);
    demo_trow((const char *[]){"const int *const p", "都不能改", "p 与 *p 都只读"},
              w3, 3, 0);

    /* ---- 4. 指针与数组等价 ---- */
    demo_h3("4. 指针与数组的等价：a[i] ≡ *(a+i)");
    int arr[5] = {11, 22, 33, 44, 55};
    printf("  arr[2] = %d，*(arr+2) = %d（下标写法与指针写法等价）\n",
           arr[2], *(arr + 2));
    printf("  &arr[2] = %p，arr+2   = %p（取地址也完全相同）\n",
           (void *)&arr[2], (void *)(arr + 2));
    demo_kv("等价关系", "a[i] ≡ *(a+i)，&a[i] ≡ a+i");

    /* ---- 5. 指针算术 ---- */
    demo_h3("5. 指针算术：p+1 移动一个元素");
    demo_wrap("对 int * 指针做 +1，实际地址增加 sizeof(int) 个字节，即正好"
              "移动一个元素。因此用指针步进可以遍历整个数组，与下标完全等价。");
    int *pa = arr;
    printf("  arr 首地址   = %p\n", (void *)pa);
    printf("  pa+1 的地址  = %p（相差 %td 字节 = sizeof(int)）\n",
           (void *)(pa + 1), (char *)(pa + 1) - (char *)pa);
    printf("  指针相减 arr+4 - arr = %td（元素个数差）\n", (arr + 4) - arr);
    printf("  用指针 p++ 遍历 arr：");
    for (int *p = arr; p < arr + 5; p++)
        printf("%d ", *p);
    putchar('\n');

    /* ---- 6. 数组名与 sizeof ---- */
    demo_h3("6. 数组名是首元素地址；sizeof 数组 vs 指针");
    printf("  a1 数组名   = %p\n", (void *)a1);
    printf("  &a1[0]      = %p（与数组名相同）\n", (void *)&a1[0]);
    printf("  sizeof(a1)  = %zu 字节（整个数组的大小）\n", sizeof(a1));
    int *pp = a1;
    printf("  sizeof(pp)  = %zu 字节（指针大小，与数组长度无关）\n", sizeof(pp));
    demo_note("注意：数组名不是变量，不能 a1 = other 或 a1++；但把 a1 赋给指针"
              "后就获得了完整的“移动”能力。");

    /* ---- 7. 数组传参 ---- */
    demo_h3("7. 把数组传给函数：形参退化为指针");
    demo_wrap("函数形参 int a[] 与 int *a 完全等价，编译器把数组形参退化为"
              "指针，因此函数内 sizeof(a) 是指针大小而非数组大小，必须另传"
              "长度。调用时直接传数组名即可。");
    printf("  调用 show_arr(arr, 5) → ");
    show_arr(arr, 5);
    demo_note("三种等价原型：int f(int a[], int n) ≡ int f(int *a, int n) ≡ "
              "int f(int a[5], int n)（形参里的下标数字被忽略）。");

    /* ---- 8. const 形参与返回指针 ---- */
    demo_h3("8. const 形参保护数组、函数返回指针");
    demo_wrap("若函数只需读数组，形参写 const int a[]，可防止函数体内误改"
              "数据。sum_rows 的形参即 const int a[][3]，只能读不能写。函数"
              "也可以返回指针，把数组内部某个元素的位置交还调用者。");
    printf("  sum_rows(grid, 2) = %d（二维数组整体求和，const 形参保护）\n",
           sum_rows((const int (*)[3])grid, 2));
    int *pm = find_max(arr, 5);
    printf("  find_max 返回指针：最大元素 = %d，位于 arr[%d]\n",
           *pm, (int)(pm - arr));

    /* ---- 9. 复合字面量与 VLA ---- */
    demo_h3("9. 复合字面量（C99）与变长数组 VLA");
    demo_wrap("复合字面量在表达式中直接构造“匿名数组”，无需先起名，C99 引入："
              "(int[]){1,2,3}，可直接传给函数。VLA 用变量指定数组长度，在"
              "运行时确定大小，C11 将其列为可选特性，gcc 默认支持。");
    printf("  复合字面量 (int[]){2,4,6,8} 传给函数：");
    show_arr((int[]){2, 4, 6, 8}, 4);
    printf("  二维复合字面量行和 = %d\n",
           sum_rows((const int (*)[3])(int[][3]){{1, 1, 1}, {2, 2, 2}}, 2));
    int rows_n = 3, cols_n = 4;
    int vla[rows_n][cols_n];              /* 变长二维数组：运行时定长 */
    int v = 1;
    for (int r = 0; r < rows_n; r++)
        for (int c = 0; c < cols_n; c++)
            vla[r][c] = v++;
    printf("  int vla[%d][%d] 已填 1~%d（sizeof(vla)=%zu 运行时求值）：\n",
           rows_n, cols_n, rows_n * cols_n, sizeof(vla));
    for (int r = 0; r < rows_n; r++) {
        printf("    第 %d 行：", r);
        for (int c = 0; c < cols_n; c++)
            printf("%2d ", vla[r][c]);
        putchar('\n');
    }
    demo_note("VLA 注意事项：不能用初始化器（int v[n]={0} 非法）；长度在进入"
              "块时确定；sizeof(vla) 在运行时求值。");

    /* ---- 10. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("这个小程序把本章知识点组合成一个“矩阵转置”小工具：二维数组的"
              "声明与初始化、把数组传给函数（const 形参保护内容）、指针算术"
              "逐元素遍历、复合字面量直接构造匿名数组。完整代码见本文件底部"
              "的 static demo_whole10() 函数，可直接复制学习。");
    demo_band("示例：矩阵转置与数组求和（运行输出如下）");
    demo_whole10();

    demo_line("=");
    demo_center("第10章 结束：数组与指针在 C 中浑然一体，是全书核心抽象");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（第10章）
 * ================================================================ */

/* 把二维数组传给函数（const 形参保护内容），用指针算术遍历每一行并求和 */
static int sum_all10(const int m[2][3])
{
    int s = 0;
    for (int r = 0; r < 2; r++)
        for (const int *p = m[r]; p < m[r] + 3; p++)
            s += *p;
    return s;
}

static void demo_whole10(void)
{
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};   /* 二维数组初始化 */
    int t[3][2];                            /* 转置目标：3×2 */
    printf("  原矩阵（2×3）：\n");
    for (int r = 0; r < 2; r++) {
        printf("    ");
        for (int c = 0; c < 3; c++)
            printf("%d ", m[r][c]);
        putchar('\n');
    }
    for (int r = 0; r < 2; r++)             /* 转置：行列互换 */
        for (int c = 0; c < 3; c++)
            t[c][r] = m[r][c];
    printf("  转置后矩阵（3×2）：\n");
    for (int r = 0; r < 3; r++) {
        printf("    ");
        for (int c = 0; c < 2; c++)
            printf("%d ", t[r][c]);
        putchar('\n');
    }
    printf("  矩阵元素总和 = %d（const 形参 + 指针算术）\n",
           sum_all10((const int (*)[3])m));
    int *q = (int[]){7, 8, 9};              /* 复合字面量：匿名数组 */
    printf("  复合字面量 (int[]){7,8,9} 用指针遍历：");
    for (int *p = q; p < q + 3; p++)
        printf("%d ", *p);
    putchar('\n');
}
