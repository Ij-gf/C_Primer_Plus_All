/*
 * ch12_storage.c —— 第12章 存储类别、链接和内存管理
 *
 * 覆盖《C Primer Plus》第12章全部知识点：
 *   1. 作用域：块作用域 / 文件作用域 / 函数原型作用域
 *   2. 链接：外部链接 / 内部链接 / 无链接
 *   3. 存储期：静态 / 自动 / 动态 / 线程
 *   4. 存储类别关键字 auto / register / static / extern
 *   5. static 的应用：块内计数器与文件内部链接
 *   6. extern 跨文件引用与头文件包含
 *   7. 动态内存：malloc / calloc / realloc / free
 *   8. 悬垂指针、内存泄漏与分配失败检查（NULL 判断）
 *   9. 类型限定符 const / volatile / restrict
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\*.c -o cpp_demo.exe -lm
 */

#include "demo.h"

/* ---- 辅助函数（static，仅本文件可见，演示内部链接） ---- */

/* 综合示例函数的前向声明（定义见本文件底部） */
static void demo_whole12(void);

/* static 局部变量具有静态存储期：跨多次调用保持上一次的值 */
static int next_id(void)
{
    static int id = 0;    /* 初始化只执行一次 */
    return ++id;
}

/* restrict 用于指针形参：承诺 dst 是访问该内存的唯一途径，利于优化 */
static void fill_range(int *restrict dst, int n, int val)
{
    for (int i = 0; i < n; i++)
        dst[i] = val;
}

void run_ch12(void)
{
    demo_title("第12章 存储类别、链接和内存管理");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "作用域：块作用域 / 文件作用域 / 函数原型作用域");
    demo_pt(2, "链接：外部链接 / 内部链接 / 无链接");
    demo_pt(3, "存储期：静态 / 自动 / 动态 / 线程");
    demo_pt(4, "存储类别关键字 auto / register / static / extern");
    demo_pt(5, "static 的应用：块内计数器与文件内部链接");
    demo_pt(6, "extern 跨文件引用与头文件包含");
    demo_pt(7, "动态内存：malloc / calloc / realloc / free");
    demo_pt(8, "悬垂指针、内存泄漏与分配失败检查");
    demo_pt(9, "类型限定符 const / volatile / restrict");
    demo_line("-");

    /* ---- 1. 作用域 ---- */
    demo_h3("1. 作用域：块 / 文件 / 函数原型");
    demo_wrap("作用域决定“名字在哪些区域可见”。块作用域从声明处到所在 } 结束；"
              "文件作用域从声明处到文件末尾，整个文件可见；函数原型作用域只在"
              "原型声明的参数列表内有效。");
    {
        int x = 10;        /* 块作用域：离开花括号即失效 */
        printf("  块内 int x = %d（仅在本块内可见）\n", x);
    }
    printf("  离开块后不能访问 x（若引用将编译报错）\n");
    demo_band("作用域对照");
    const char *h1[] = {"作用域", "范围", "示例"};
    const int   w1[] = {14, 22, 24};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"块作用域", "从声明到所在块结束", "{ int x; … } 内可见"},
              w1, 3, 0);
    demo_trow((const char *[]){"文件作用域", "整个翻译单元", "函数外定义的变量"},
              w1, 3, 0);
    demo_trow((const char *[]){"函数原型作用域", "原型声明括号内", "参数名仅原型内有效"},
              w1, 3, 0);

    /* ---- 2. 链接 ---- */
    demo_h3("2. 链接：外部 / 内部 / 无");
    demo_wrap("链接描述“名字能否跨文件使用”。文件作用域变量默认外部链接，"
              "加 static 变为内部链接；块作用域变量没有链接。");
    demo_band("链接类别对照");
    const char *h2[] = {"链接", "关键字", "可见范围"};
    const int   w2[] = {12, 12, 30};
    demo_trow(h2, w2, 3, 1);
    demo_trow((const char *[]){"外部链接", "（无，默认）", "其他源文件可用（配合 extern）"},
              w2, 3, 0);
    demo_trow((const char *[]){"内部链接", "static", "仅本文件可见"},
              w2, 3, 0);
    demo_trow((const char *[]){"无链接", "块作用域变量", "仅所在块可见"},
              w2, 3, 0);

    /* ---- 3. 存储期 ---- */
    demo_h3("3. 存储期：静态 / 自动 / 动态 / 线程");
    demo_wrap("存储期决定变量“存活多久”。静态：整个程序运行期；自动：进入块"
              "分配、出块释放；动态：由 malloc/free 显式控制；线程：随线程"
              "存在（_Thread_local，C11）。");
    demo_band("四种存储期");
    const char *h3[] = {"存储期", "存活时间", "创建方式"};
    const int   w3[] = {12, 24, 22};
    demo_trow(h3, w3, 3, 1);
    demo_trow((const char *[]){"静态", "整个程序运行期", "文件作用域与 static"},
              w3, 3, 0);
    demo_trow((const char *[]){"自动", "进入块到出块", "块内普通局部变量"},
              w3, 3, 0);
    demo_trow((const char *[]){"动态", "malloc 到 free", "程序员显式控制"},
              w3, 3, 0);
    demo_trow((const char *[]){"线程", "线程整个运行期", "_Thread_local 变量"},
              w3, 3, 0);

    /* ---- 4. 存储类别关键字 ---- */
    demo_h3("4. 存储类别关键字 auto / register / static / extern");
    demo_band("关键字速查");
    const char *h4[] = {"关键字", "含义", "说明"};
    const int   w4[] = {12, 24, 26};
    demo_trow(h4, w4, 3, 1);
    demo_trow((const char *[]){"auto", "自动存储期局部变量", "块内变量默认即是，基本不写"},
              w4, 3, 0);
    demo_trow((const char *[]){"register", "建议放入寄存器", "编译器自动优化，基本忽略"},
              w4, 3, 0);
    demo_trow((const char *[]){"static", "静态存储期", "见下节详细演示"},
              w4, 3, 0);
    demo_trow((const char *[]){"extern", "声明外部定义的对象", "引用别处定义的变量"},
              w4, 3, 0);

    /* ---- 5. static 应用 ---- */
    demo_h3("5. static：块内计数器与内部链接");
    demo_wrap("static 局部变量具有静态存储期：初始化只执行一次，之后每次调用"
              "保留上一次的值，常用来做计数器。文件作用域的 static 变量与"
              "static 函数则把链接改为内部，其他源文件无法访问。");
    int i1 = next_id(), i2 = next_id(), i3 = next_id();
    printf("  next_id() 连续调用三次：%d、%d、%d（static 计数跨调用累计）\n",
           i1, i2, i3);
    demo_note("本项目大量辅助函数都声明为 static（内部链接），如本文件的 "
              "next_id 与 demo_render.c 的内部函数，正是这一用法的实例。");

    /* ---- 6. extern 与头文件 ---- */
    demo_h3("6. extern 跨文件引用与头文件包含");
    demo_wrap("extern 声明告诉编译器“该对象在别的文件（或本文件后面）定义”，"
              "链接时再解析。头文件里放 extern 声明并用 #ifndef 守卫包裹，"
              "多个源文件 #include 同一头文件也不会重复定义。");
    printf("  通过 demo.h 的 extern 声明引用 demo_render.c 的 K_RED："
           "strlen=%zu（0 表示颜色已禁用）\n", strlen(K_RED));
    demo_note("实例：本文件只 #include “demo.h”，却能使用 K_RED 等颜色变量，"
              "正是因为它们在 demo.h 中声明为 extern、在 demo_render.c 中定义。");

    /* ---- 7. 动态内存 ---- */
    demo_h3("7. 动态内存：malloc / calloc / realloc / free");
    demo_wrap("动态内存由 malloc 家族申请、free 释放，位于堆上，生存期由程序员"
              "控制。malloc 返回 void*，通常显式转换为目标类型；calloc 额外"
              "把内存清零；realloc 调整已有块的大小。");
    demo_band("用 malloc 创建动态数组并访问");
    int n = 5;
    int *dyn = (int *)malloc((size_t)n * sizeof(int));
    if (dyn == NULL) {                    /* 分配失败检查：立即判 NULL */
        demo_note("malloc 分配失败，跳过本小节");
    } else {
        for (int i = 0; i < n; i++)
            dyn[i] = (i + 1) * 10;
        printf("  动态数组 dyn[5]：");
        for (int i = 0; i < n; i++)
            printf("%d ", dyn[i]);
        putchar('\n');
        printf("  sizeof(dyn) = %zu（指针大小，非数组大小）\n", sizeof(dyn));
        free(dyn);
        printf("  free(dyn) 已释放堆内存\n");
    }

    demo_band("calloc 清零与 realloc 扩容");
    int *cz = (int *)calloc(4, sizeof(int));
    if (cz == NULL) {
        demo_note("calloc 分配失败");
    } else {
        printf("  calloc(4, sizeof(int)) 全部清零：%d %d %d %d\n",
               cz[0], cz[1], cz[2], cz[3]);
        int *big = (int *)realloc(cz, 8 * sizeof(int));
        if (big == NULL) {
            free(cz);                     /* realloc 失败：原块仍有效，需释放 */
            demo_note("realloc 扩容失败，原块已释放");
        } else {
            cz = big;
            printf("  realloc 扩容到 8 个 int 成功，前 4 个仍为 0："
                   "%d %d %d %d\n", cz[0], cz[1], cz[2], cz[3]);
            free(cz);
        }
    }

    /* ---- 8. 悬垂指针与泄漏 ---- */
    demo_h3("8. 悬垂指针、内存泄漏与分配失败检查");
    demo_wrap("free 之后指针仍保存旧地址，此时叫悬垂指针（dangling pointer），"
              "解引用它是未定义行为，应立刻置 NULL。忘记 free 则造成内存泄漏。"
              "每次 malloc 后都应立即检查返回值是否为 NULL。");
    int *dp = (int *)malloc(sizeof(int));
    if (dp == NULL) {
        demo_note("malloc 失败");
    } else {
        *dp = 42;
        printf("  动态分配一个 int：*dp = %d\n", *dp);
        free(dp);
        dp = NULL;                        /* 置空，避免悬垂指针 */
        printf("  free(dp) 后置 NULL，不再解引用\n");
    }
    demo_note("规范写法：p = malloc(n); if (p == NULL) { 处理 }——以上各小节"
              "的每次分配都按此检查，失败时给出提示并跳过后续使用。");

    /* ---- 9. 类型限定符 ---- */
    demo_h3("9. 类型限定符 const / volatile / restrict");
    demo_band("三种限定符对照");
    const char *h5[] = {"限定符", "作用", "示例"};
    const int   w5[] = {12, 30, 22};
    demo_trow(h5, w5, 3, 1);
    demo_trow((const char *[]){"const", "变量只读，不可修改", "const int LIMIT = 100"},
              w5, 3, 0);
    demo_trow((const char *[]){"volatile", "值可能被外部改变", "volatile int flag"},
              w5, 3, 0);
    demo_trow((const char *[]){"restrict", "指针是唯一访问途径", "int *restrict p"},
              w5, 3, 0);
    const int LIMIT = 100;
    volatile int flag = 0;                /* 告诉编译器 flag 可能被外部改写 */
    printf("  const int LIMIT = %d（只读）；volatile int flag = %d\n",
           LIMIT, flag);
    int rbuf[4];
    fill_range(rbuf, 4, 7);
    printf("  fill_range(rbuf, 4, 7)（形参 int *restrict）：%d %d %d %d\n",
           rbuf[0], rbuf[1], rbuf[2], rbuf[3]);
    demo_note("restrict 只影响编译器优化、不影响程序行为：承诺该指针是访问"
              "所指向内存的唯一途径，从而允许更激进的优化。");

    /* ---- 10. 综合示例 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("这个小程序是一个“动态成绩单”：用 malloc 建初始数组、容量不足时"
              "用 realloc 翻倍扩容、每次分配后立即判 NULL、static 局部变量作"
              "计数器发放学号、结束时 free 并置 NULL 防止悬垂指针。完整代码"
              "见本文件底部的 static demo_whole12() 函数，可直接复制学习。");
    demo_band("示例：动态成绩单（malloc + realloc + static 计数器，运行输出如下）");
    demo_whole12();

    demo_line("=");
    demo_center("第12章 结束：存储类别决定变量的“出生地”，malloc 家族掌控动态内存");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（第12章）
 * ================================================================ */

/* static 局部变量：跨调用保持状态，作学号计数器 */
static int student_id(void)
{
    static int id = 1001;    /* 初始化只执行一次 */
    return id++;
}

static void demo_whole12(void)
{
    int cap = 2;                             /* 初始容量 */
    double *scores = (double *)malloc((size_t)cap * sizeof(double));
    if (scores == NULL) {                    /* 分配失败立即判 NULL */
        printf("  malloc 分配失败，示例终止\n");
        return;
    }
    const double input[] = {88.5, 91.0, 76.5, 83.0, 95.5};   /* 内置成绩 */
    const int total = (int)(sizeof(input) / sizeof(input[0]));
    int count = 0;
    for (int i = 0; i < total; i++) {
        if (count == cap) {                  /* 容量不足 → realloc 扩容 */
            int newcap = cap * 2;
            double *big = (double *)realloc(scores,
                                            (size_t)newcap * sizeof(double));
            if (big == NULL) {               /* realloc 失败：原块仍有效 */
                printf("  realloc 扩容失败，保留已录入 %d 条\n", count);
                break;
            }
            scores = big;
            cap = newcap;
            printf("  realloc 扩容：容量 %d → %d\n", cap / 2, cap);
        }
        scores[count++] = input[i];
    }
    int s1 = student_id();
    int s2 = student_id();
    int s3 = student_id();
    printf("  static 计数器发学号：%d、%d、%d\n", s1, s2, s3);
    printf("  动态成绩单共 %d 条：", count);
    for (int i = 0; i < count; i++)
        printf("%.1f ", scores[i]);
    putchar('\n');
    free(scores);
    scores = NULL;                           /* 置空，避免悬垂指针 */
    printf("  free 后置 NULL，动态成绩单结束\n");
}
