/*
 * ch17_adt.c —— 第17章 高级数据表示
 *
 * 覆盖《C Primer Plus》第17章全部知识点：
 *   1. 抽象数据类型（ADT）思想
 *   2. 链表：节点 struct + 动态分配、头插/尾插/遍历/删除/释放
 *   3. 队列：链式 FIFO（先进先出）
 *   4. 栈：后进先出（LIFO）
 *   5. 二叉搜索树：节点插入 / 中序遍历 / 查找
 *   6. void* 泛型指针
 *   7. 接口与实现分离的概念
 *
 * 全部数据结构在本文件内真实运行：插入、遍历、查找、释放，
 * 程序结束前所有 malloc 的内存均被 free。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\ch17_adt.c -lm
 */

#include "demo.h"

/* ---------- 2. 链表：节点 struct + 动态分配 ---------- */
struct Node {
    int data;
    struct Node *next;
};

/* 头插：新节点成为新的头 */
static struct Node *list_insert_head(struct Node *head, int val)
{
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (p == NULL) {
        printf("  malloc 失败\n");
        return head;
    }
    p->data = val;
    p->next = head;
    return p;
}

/* 尾插：新节点追加到链表末尾 */
static struct Node *list_append(struct Node *head, int val)
{
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (p == NULL) {
        printf("  malloc 失败\n");
        return head;
    }
    p->data = val;
    p->next = NULL;
    if (head == NULL)
        return p;
    struct Node *cur = head;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = p;
    return head;
}

/* 删除第一个值等于 val 的节点（返回新头） */
static struct Node *list_delete(struct Node *head, int val)
{
    struct Node *cur = head;
    struct Node *prev = NULL;
    while (cur != NULL && cur->data != val) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL)
        return head;                 /* 没找到 */
    if (prev == NULL)
        head = cur->next;            /* 删除的是头节点 */
    else
        prev->next = cur->next;
    free(cur);
    return head;
}

/* 遍历打印 */
static void list_print(const struct Node *head)
{
    for (const struct Node *p = head; p != NULL; p = p->next)
        printf("%d%s", p->data, p->next ? " → " : "\n");
}

/* 释放全部节点 */
static void list_free(struct Node *head)
{
    while (head != NULL) {
        struct Node *p = head;
        head = head->next;
        free(p);
    }
}

/* ---------- 3. 队列：链式 FIFO ---------- */
struct QNode {
    int data;
    struct QNode *next;
};

struct Queue {
    struct QNode *front;   /* 队首（出队端） */
    struct QNode *rear;    /* 队尾（入队端） */
};

static void queue_init(struct Queue *q)
{
    q->front = NULL;
    q->rear = NULL;
}

static void queue_push(struct Queue *q, int val)
{
    struct QNode *p = (struct QNode *)malloc(sizeof(struct QNode));
    if (p == NULL) {
        printf("  malloc 失败\n");
        return;
    }
    p->data = val;
    p->next = NULL;
    if (q->rear == NULL)
        q->front = q->rear = p;      /* 空队列：首尾都指向新节点 */
    else {
        q->rear->next = p;
        q->rear = p;
    }
}

static int queue_pop(struct Queue *q)
{
    struct QNode *p = q->front;
    int v = p->data;
    q->front = p->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(p);
    return v;
}

static bool queue_empty(const struct Queue *q)
{
    return q->front == NULL;
}

static void queue_free(struct Queue *q)
{
    while (q->front != NULL) {
        struct QNode *p = q->front;
        q->front = p->next;
        free(p);
    }
    q->rear = NULL;
}

/* ---------- 4. 栈：静态数组模拟 LIFO ---------- */
#define STACK_CAP 8

struct Stack {
    int buf[STACK_CAP];
    int top;               /* 栈顶下标，-1 表示空 */
};

static void stack_init(struct Stack *s)
{
    s->top = -1;
}

static void stack_push(struct Stack *s, int v)
{
    if (s->top + 1 >= STACK_CAP) {
        printf("  栈满\n");
        return;
    }
    s->buf[++s->top] = v;
}

static int stack_pop(struct Stack *s)
{
    return s->buf[s->top--];
}

static bool stack_empty(const struct Stack *s)
{
    return s->top < 0;
}

/* ---------- 5. 二叉搜索树 ---------- */
struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* 插入：比根小走左子树，比根大走右子树，相等则忽略 */
static struct TreeNode *tree_insert(struct TreeNode *root, int val)
{
    if (root == NULL) {
        struct TreeNode *p = (struct TreeNode *)malloc(sizeof(struct TreeNode));
        if (p == NULL) {
            printf("  malloc 失败\n");
            return NULL;
        }
        p->data = val;
        p->left = NULL;
        p->right = NULL;
        return p;
    }
    if (val < root->data)
        root->left = tree_insert(root->left, val);
    else if (val > root->data)
        root->right = tree_insert(root->right, val);
    return root;
}

/* 中序遍历：左-根-右，输出正好升序 */
static void tree_inorder(const struct TreeNode *root)
{
    if (root == NULL)
        return;
    tree_inorder(root->left);
    printf("%d ", root->data);
    tree_inorder(root->right);
}

/* 查找：利用有序性缩小范围 */
static bool tree_search(const struct TreeNode *root, int val)
{
    if (root == NULL)
        return false;
    if (val == root->data)
        return true;
    if (val < root->data)
        return tree_search(root->left, val);
    return tree_search(root->right, val);
}

/* 释放整棵树（后序：先子树后根） */
static void tree_free(struct TreeNode *root)
{
    if (root == NULL)
        return;
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

/* ---------- 6. void* 泛型指针 ---------- */

/* 通用“取大”函数：对任意类型，只要提供比较函数即可 */
static void *my_max(const void *a, const void *b,
                    int (*cmp)(const void *, const void *))
{
    return cmp(a, b) >= 0 ? (void *)a : (void *)b;
}

static int cmp_vi(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static int cmp_vd(const void *a, const void *b)
{
    double x = *(const double *)a;
    double y = *(const double *)b;
    return (x > y) - (x < y);
}

static void demo_whole(void);   /* 综合示例入口（定义在文件底部） */

void run_ch17(void)
{
    demo_title("第17章 高级数据表示");

    /* ---- 本章知识点大纲 ---- */
    demo_h2("本章知识点");
    demo_pt(1, "抽象数据类型（ADT）思想");
    demo_pt(2, "链表：动态分配、头插/尾插/删除/释放");
    demo_pt(3, "队列：链式 FIFO");
    demo_pt(4, "栈：后进先出 LIFO");
    demo_pt(5, "二叉搜索树：插入/中序遍历/查找");
    demo_pt(6, "void* 泛型指针");
    demo_pt(7, "接口与实现分离");
    demo_line("-");

    /* ---- 1. ADT 思想 ---- */
    demo_h3("1. 抽象数据类型（ADT）思想");
    demo_wrap("ADT 把“数据 + 对数据的操作”封装成整体，使用者只关心接口"
              "（能做什么），不关心实现（怎么做）。 例如“栈”这个 ADT，对外"
              "只暴露 push / pop / empty，至于内部用数组还是链表实现，"
              "调用方无需知道。 下面依次实现四种经典 ADT。");
    demo_band("四种数据结构一览");
    const char *h1[] = {"结构", "特点", "核心操作"};
    const int   w1[] = {10, 24, 24};
    demo_trow(h1, w1, 3, 1);
    demo_trow((const char *[]){"链表", "动态分配、非连续存储", "头插/遍历/删除/释放"}, w1, 3, 0);
    demo_trow((const char *[]){"队列", "先进先出 FIFO", "入队 push / 出队 pop"}, w1, 3, 0);
    demo_trow((const char *[]){"栈", "后进先出 LIFO", "压栈 push / 弹栈 pop"}, w1, 3, 0);
    demo_trow((const char *[]){"二叉树", "左小右大的有序树", "插入/中序遍历/查找"}, w1, 3, 0);

    /* ---- 2. 链表 ---- */
    demo_h3("2. 链表（动态内存 + 头插/尾插/删除/释放）");
    struct Node *head = NULL;
    head = list_insert_head(head, 30);
    head = list_insert_head(head, 20);
    head = list_insert_head(head, 10);
    printf("  头插 30/20/10 后：");
    list_print(head);                     /* 10 20 30 */
    head = list_append(head, 40);
    printf("  尾插 40 后：");
    list_print(head);                     /* 10 20 30 40 */
    head = list_delete(head, 20);
    printf("  删除 20 后：");
    list_print(head);                     /* 10 30 40 */
    list_free(head);
    printf("  已释放全部节点内存\n");

    /* ---- 3. 队列 ---- */
    demo_h3("3. 队列（链式 FIFO）");
    struct Queue q;
    queue_init(&q);
    queue_push(&q, 1);
    queue_push(&q, 2);
    queue_push(&q, 3);
    printf("  入队 1、2、3，出队序列（先进先出）：");
    while (!queue_empty(&q))
        printf("%d ", queue_pop(&q));
    printf("\n");
    queue_free(&q);

    /* ---- 4. 栈 ---- */
    demo_h3("4. 栈（静态数组模拟 LIFO）");
    struct Stack st;
    stack_init(&st);
    stack_push(&st, 1);
    stack_push(&st, 2);
    stack_push(&st, 3);
    printf("  压栈 1、2、3，弹栈序列（后进先出）：");
    while (!stack_empty(&st))
        printf("%d ", stack_pop(&st));
    printf("\n");

    /* ---- 5. 二叉搜索树 ---- */
    demo_h3("5. 二叉搜索树（插入 / 中序遍历 / 查找）");
    struct TreeNode *root = NULL;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    int nv = (int)(sizeof(vals) / sizeof(vals[0]));
    printf("  依次插入：");
    for (int i = 0; i < nv; i++) {
        root = tree_insert(root, vals[i]);
        printf("%d ", vals[i]);
    }
    printf("\n");
    printf("  中序遍历（应升序）：");
    tree_inorder(root);
    printf("\n");
    printf("  查找 40：%s；查找 65：%s\n",
           tree_search(root, 40) ? "找到" : "未找到",
           tree_search(root, 65) ? "找到" : "未找到");
    tree_free(root);
    printf("  已释放整棵树的内存\n");

    /* ---- 6. void* 泛型 ---- */
    demo_h3("6. void* 泛型指针");
    demo_wrap("void* 是“无类型指针”，可指向任意类型；使用时必须转回原类型。"
              "qsort 的比较函数参数就是 const void*。下面用 void* 写一个"
              "通用取大函数，int 与 double 都能用：");
    int ia = 10, ib = 42;
    int *pi = (int *)my_max(&ia, &ib, cmp_vi);
    printf("  my_max(10, 42)     = %d（按 int 比较）\n", *pi);
    double da = 3.14, db = 2.71;
    double *pd = (double *)my_max(&da, &db, cmp_vd);
    printf("  my_max(3.14, 2.71) = %.2f（按 double 比较）\n", *pd);

    /* ---- 7. 接口与实现分离 ---- */
    demo_h3("7. 接口与实现分离");
    demo_wrap("ADT 的实践要点是接口（.h 声明）与实现（.c 定义）分离：接口只"
              "暴露操作函数，实现隐藏数据结构细节。 调用方只依赖接口，底层"
              "从数组换成链表、从链表换成树，都不用改调用代码。 本节的链表 "
              "struct Node 细节仅在本文件内部，外部只能通过 insert_head / "
              "append / delete / print / free 等函数操作——这就是最小的 ADT。");

    /* ---- 综合示例：完整小程序 ---- */
    demo_h3("综合示例：完整小程序");
    demo_wrap("把链表、栈、二叉搜索树与内存管理组合成一个“图书列表 + 撤销栈"
              " + 排序树”微型演示：链表插入几本书名并打印，栈模拟“撤销”操作"
              "（后进先出），二叉搜索树插入数字后中序遍历即得升序，结束时链表"
              "与树的内存全部 free。完整代码见本文件底部的 static demo_whole() "
              "函数，可直接复制学习。");
    demo_band("示例：图书列表 + 撤销栈 + 排序树（运行输出如下）");
    demo_whole();

    demo_line("=");
    demo_center("第17章 结束：全书语法知识点演示完毕，祝你写出结构清晰的大程序");
    printf("\n");
}

/* ================================================================
 * 综合示例：完整小程序（图书列表 + 撤销栈 + 排序树）
 * 组合第17章知识点：链表（插入/遍历/释放）、栈 push/pop 模拟撤销、
 * 二叉搜索树插入后中序遍历（升序输出）、全部 malloc 内存结束时 free。
 * 可直接复制为独立 .c 文件编译运行。
 * ================================================================ */
static void demo_whole(void)
{
    static const char *names[] = {"C Primer Plus", "算法导论", "三体", "红楼梦"};
    struct Node *list = NULL;
    list = list_append(list, 0); list = list_append(list, 2); list = list_append(list, 3);
    printf("  书架（链表）：");
    for (const struct Node *p = list; p != NULL; p = p->next)
        printf("%s%s", names[p->data], p->next ? " → " : "\n");
    list_free(list);

    struct Stack undo; stack_init(&undo);
    stack_push(&undo, 1); stack_push(&undo, 2); stack_push(&undo, 3);
    printf("  撤销序列（栈 LIFO）：");
    while (!stack_empty(&undo)) printf("%d ", stack_pop(&undo));
    printf("\n");

    struct TreeNode *root = NULL;
    int vals[] = {7, 3, 9, 1, 5};
    for (int i = 0; i < 5; i++) root = tree_insert(root, vals[i]);
    printf("  排序输出（BST 中序）：");
    tree_inorder(root);
    printf("\n");
    tree_free(root);

    printf("  链表与二叉树内存已全部 free\n");
}
