/*
 * 第二章 线性表作业 —— 两道算法设计题的完整可运行实现
 *
 * 对应作业题：
 *   二．算法设计（共 2 小题，每小题 35 分，共 70 分）
 *   1、假设有两个按元素值递增次序排列的线性表，均以单链表形式存储。
 *      请编写算法将这两个单链表归并为一个按元素值递减次序排列的单链表，
 *      并要求利用原来两个单链表的结点存放归并后的单链表。
 *      （扩展：可以考虑再用顺序存储结构进行实现）
 *   2、顺序存储的线性表 A，其数据元素为整型，试编写一个算法，将 A 拆成 B 和 C
 *      两个表，使 A 中元素值大于等于 0 的元素放入 B，小于 0 的放入 C 中。
 *      要求：表 B 和 C 另外设置存储空间。
 *
 * 编译：gcc -Wall -Wextra -std=c11 02_第二章_线性表作业.c -o ch02
 */

#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

/* ============================ 一、单链表部分 ============================ */

/*
 * 单链表结点：带头结点的单链表
 * data 存元素值，next 指向后继结点
 */
typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

/*
 * 函数：CreateList
 * 功能：用数组 a 的元素尾插法建立一个带头结点的单链表
 * 参数：a —— 元素数组；n —— 元素个数
 * 返回：头指针（头结点的 data 不存有效值）
 * 逻辑：先建头结点，再用尾指针 r 不断接新结点，保证链表与数组同序
 */
LinkList CreateList(const int *a, int n)
{
    LinkList L = (LinkList)malloc(sizeof(LNode));
    LNode *r;
    int i;

    if (L == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    L->data = 0;
    L->next = NULL;
    r = L;                              /* r 始终指向当前表尾 */
    for (i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        if (s == NULL) {
            printf("内存分配失败\n");
            exit(1);
        }
        s->data = a[i];
        s->next = NULL;
        r->next = s;                    /* 挂到表尾 */
        r = s;                          /* 尾指针后移 */
    }
    return L;
}

/*
 * 函数：PrintList
 * 功能：按 "tag: v1 -> v2 -> ..." 的格式打印链表，便于肉眼核对
 * 参数：tag —— 表名；L —— 带头结点的单链表
 * 返回：无
 */
void PrintList(const char *tag, LinkList L)
{
    LNode *p = L->next;

    printf("%s: ", tag);
    if (p == NULL) {
        printf("(空表)\n");
        return;
    }
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf(" -> ");
        }
        p = p->next;
    }
    printf("\n");
}

/*
 * 函数：MergeDesc
 * 功能：把两个递增有序的单链表归并成一个递减有序的单链表（复用原结点）
 * 参数：La、Lb —— 两个带头结点的递增单链表
 * 返回：归并后的单链表头指针（正是 La，Lb 的头结点被释放）
 * 逻辑：
 *   1) 先令 La->next = NULL，把 La 的头结点当作结果表的空表头；
 *   2) 用 pa、pb 分别扫描两个表，每次摘走较小者 q；
 *   3) 把 q 头插到结果表最前面 —— 由于 q 是按递增顺序被摘出的，
 *      头插后新来的（更大的）元素总在最前，结果自然递减；
 *   4) 剩余段照同样办法头插到底；
 *   5) 释放 Lb 的头结点，空间复杂度 O(1)，时间 O(m+n)。
 * 说明：头插法是本题的关键 —— 若用尾插，得到的仍是递增，达不到题目要求。
 */
LinkList MergeDesc(LinkList La, LinkList Lb)
{
    LNode *pa = La->next;
    LNode *pb = Lb->next;
    LNode *q;

    La->next = NULL;                    /* 结果表初始化：只剩头结点 */

    while (pa != NULL && pb != NULL) {
        if (pa->data <= pb->data) {     /* 摘走较小者，先摘小的 */
            q = pa;
            pa = pa->next;
        } else {
            q = pb;
            pb = pb->next;
        }
        q->next = La->next;             /* 头插 */
        La->next = q;
    }
    while (pa != NULL) {                /* La 还有剩余，逐个头插 */
        q = pa;
        pa = pa->next;
        q->next = La->next;
        La->next = q;
    }
    while (pb != NULL) {                /* Lb 还有剩余，逐个头插 */
        q = pb;
        pb = pb->next;
        q->next = La->next;
        La->next = q;
    }
    free(Lb);                           /* 复用结点，只释放多余的头结点 */
    return La;
}

/* ==================== 三、题 1 的扩展：顺序存储实现 ==================== */

/*
 * 函数：MergeDescArray
 * 功能：把两个递增有序的顺序表归并成一个递减有序的顺序表（题 1 的"扩展"要求）
 * 参数：A —— 递增顺序表；m —— A 的元素个数
 *       B —— 递增顺序表；n —— B 的元素个数
 *       C —— 出参，结果数组，调用者需保证容量 >= m + n
 * 返回：结果长度 m + n
 * 逻辑：结果的第一个元素应是全局最大值，它只能在 A 尾或 B 尾，
 *       所以用 i、j 分别从 A、B 的末尾向前扫描，每轮取较大者顺序填入 C。
 *       扫描结束时把剩余的一段整体搬到 C 的尾部。
 * 复杂度：时间 O(m+n)，空间 O(m+n)（题目未要求复用 A、B 的空间）。
 */
int MergeDescArray(const int *A, int m, const int *B, int n, int *C)
{
    int i = m - 1;
    int j = n - 1;
    int k = 0;

    while (i >= 0 && j >= 0) {
        if (A[i] >= B[j]) {
            C[k++] = A[i--];
        } else {
            C[k++] = B[j--];
        }
    }
    while (i >= 0) {
        C[k++] = A[i--];
    }
    while (j >= 0) {
        C[k++] = B[j--];
    }
    return k;
}

/* ============================ 二、顺序表部分 ============================ */

/*
 * 顺序表类型：data 存放元素，length 记录当前长度（从 0 开始计）
 */
typedef struct {
    int data[MAXSIZE];
    int length;
} SqList;

/*
 * 函数：Split
 * 功能：把顺序表 A 拆成 B（元素 >= 0）和 C（元素 < 0）两个表
 * 参数：A —— 待拆分的顺序表（值传递，不改动原表）
 *       B —— 接收非负元素的表（由调用者提供存储空间）
 *       C —— 接收负元素的表（由调用者提供存储空间）
 * 返回：无
 * 逻辑：一次扫描 A，按符号分别写入 B、C 的尾部；
 *       用 B->length、C->length 自增当作写入下标，天然实现"尾插"。
 * 复杂度：时间 O(n)，空间 O(n)（题目要求 B、C 另外设置存储空间）。
 */
void Split(SqList A, SqList *B, SqList *C)
{
    int i;

    B->length = 0;
    C->length = 0;
    for (i = 0; i < A.length; i++) {
        if (A.data[i] >= 0) {
            B->data[B->length++] = A.data[i];
        } else {
            C->data[C->length++] = A.data[i];
        }
    }
}

/*
 * 函数：PrintSq
 * 功能：打印顺序表内容
 * 参数：tag —— 表名；S —— 顺序表
 * 返回：无
 */
void PrintSq(const char *tag, const SqList *S)
{
    int i;

    printf("%s (length=%d): [", tag, S->length);
    for (i = 0; i < S->length; i++) {
        printf("%d", S->data[i]);
        if (i < S->length - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

/* ================================ 测试 ================================ */

int main(void)
{
    /* ---------- 题 1：归并递减 ---------- */
    int a1[] = {1, 3, 5, 7};
    int a2[] = {2, 4, 6, 8};
    LinkList La = CreateList(a1, (int)(sizeof(a1) / sizeof(a1[0])));
    LinkList Lb = CreateList(a2, (int)(sizeof(a2) / sizeof(a2[0])));

    printf("========== 题 1：两个递增单链表归并为递减单链表 ==========\n");
    PrintList("La（递增）", La);
    PrintList("Lb（递增）", Lb);
    La = MergeDesc(La, Lb);
    PrintList("归并结果（应为递减）", La);
    printf("期望结果: 8 -> 7 -> 6 -> 5 -> 4 -> 3 -> 2 -> 1\n\n");

    /* ---------- 题 1 的扩展：顺序存储实现 ---------- */
    {
        int sa[] = {1, 3, 5, 7};
        int sb[] = {2, 4, 6, 8};
        int sc[16];
        int m = (int)(sizeof(sa) / sizeof(sa[0]));
        int n = (int)(sizeof(sb) / sizeof(sb[0]));
        int len = MergeDescArray(sa, m, sb, n, sc);
        int i;

        printf("---------- 题 1 扩展：用顺序存储结构实现 ----------\n");
        printf("A（递增）: [");
        for (i = 0; i < m; i++) {
            printf("%d%s", sa[i], (i < m - 1) ? ", " : "");
        }
        printf("]\nB（递增）: [");
        for (i = 0; i < n; i++) {
            printf("%d%s", sb[i], (i < n - 1) ? ", " : "");
        }
        printf("]\nC（递减）: [");
        for (i = 0; i < len; i++) {
            printf("%d%s", sc[i], (i < len - 1) ? ", " : "");
        }
        printf("]   长度 %d\n\n", len);
    }

    /* ---------- 题 2：拆分顺序表 ---------- */
    {
        SqList A, B, C;
        int i;
        int raw[] = {1, -2, 3, -4, 0, 5, -6, 7, -8};

        A.length = (int)(sizeof(raw) / sizeof(raw[0]));
        for (i = 0; i < A.length; i++) {
            A.data[i] = raw[i];
        }
        B.length = 0;
        C.length = 0;

        printf("========== 题 2：把顺序表 A 拆成 B(>=0) 与 C(<0) ==========\n");
        PrintSq("A（原表）", &A);
        Split(A, &B, &C);
        PrintSq("B（非负）", &B);
        PrintSq("C（负数）", &C);
        printf("核验：B.length + C.length = %d + %d = %d，A.length = %d\n",
               B.length, C.length, B.length + C.length, A.length);
    }

    return 0;
}
