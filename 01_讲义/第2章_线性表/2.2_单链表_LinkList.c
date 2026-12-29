/*
 * ============================================================================
 * 第2章 线性表 —— 2.2 单链表 LinkList（带头结点）
 * 对应教材：2.3 线性表的链式表示和实现
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、单链表是什么
 *    元素(结点)在内存中离散存放，每个结点含 data(数据) 与 next(指向下一结点的指针)。
 *    逻辑相邻 ≠ 物理相邻，通过指针“链”起来。
 *
 * 二、为什么“带头结点”
 *    头结点不存数据，L 指向头结点，L->next 才指向首元结点。
 *    好处：对“首元结点”的插入/删除与对其他位置的处理方式统一，无需特判。
 *
 * 三、严书算法对照（已全部改为纯 C 指针）
 *    算法2.8  GetElem_L   取第 i 个元素
 *    算法2.9  ListInsert_L 在第 i 个位置前插入
 *    算法2.10 ListDelete_L 删除第 i 个元素
 *    算法2.11 CreateList_L  头插法建表（输入逆序）
 *    本文件额外给出 尾插法建表（输入顺序与链表顺序一致，更直观）。
 *
 * 四、复杂度
 *    取第 i 个、插入、删除均需从头扫描，单结点操作 O(n)；头插/尾插建表 O(n)。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 宏与类型 ---------- */
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
typedef int   Status;
typedef int   ElemType;

/* 结点定义：data + next */
typedef struct LNode
{
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;   /* LinkList 即 LNode*，表示“头指针” */

/* ---------- 基本操作声明 ---------- */
Status InitList_L(LinkList *L);
Status DestroyList_L(LinkList *L);
Status ClearList_L(LinkList L);
Status ListEmpty_L(LinkList L);
int    ListLength_L(LinkList L);
Status GetElem_L(LinkList L, int i, ElemType *e);
Status ListInsert_L(LinkList *L, int i, ElemType e);
Status ListDelete_L(LinkList *L, int i, ElemType *e);
void   CreateList_L_Head(LinkList *L, int n);   /* 头插法 */
void   CreateList_L_Tail(LinkList *L, int n);   /* 尾插法 */
void   ListTraverse_L(LinkList L);

/* ===================== 函数实现 ===================== */

/* 初始化：建立头结点 */
Status InitList_L(LinkList *L)
{
    *L = (LinkList)malloc(sizeof(LNode));
    if (!*L) return ERROR;
    (*L)->next = NULL;
    return OK;
}

/* 销毁：释放包括头结点在內的全部结点 */
Status DestroyList_L(LinkList *L)
{
    LNode *p = *L, *q;
    while (p) { q = p->next; free(p); p = q; }
    *L = NULL;
    return OK;
}

/* 清空：保留头结点，释放所有数据结点 */
Status ClearList_L(LinkList L)
{
    LNode *p = L->next, *q;
    while (p) { q = p->next; free(p); p = q; }
    L->next = NULL;
    return OK;
}

/* 判空：头结点 next 为空即空表 */
Status ListEmpty_L(LinkList L)
{
    return (L->next == NULL) ? TRUE : FALSE;
}

/* 求表长 */
int ListLength_L(LinkList L)
{
    int n = 0;
    for (LNode *p = L->next; p; p = p->next) n++;
    return n;
}

/* 算法2.8：取第 i 个元素 */
Status GetElem_L(LinkList L, int i, ElemType *e)
{
    LNode *p = L->next;   /* p 指向首元结点 */
    int j = 1;
    while (p && j < i) { p = p->next; j++; }   /* 找第 i 个 */
    if (!p || j > i) return ERROR;             /* 不存在/位置非法 */
    *e = p->data;
    return OK;
}

/* 算法2.9：在第 i 个位置前插入 e */
Status ListInsert_L(LinkList *L, int i, ElemType e)
{
    LNode *p = *L;        /* p 指向头结点，计数器 j 从 0 开始 */
    int j = 0;
    while (p && j < i - 1) { p = p->next; j++; }  /* 找第 i-1 个结点(前驱) */
    if (!p || j > i - 1) return ERROR;

    LNode *s = (LNode *)malloc(sizeof(LNode));      /* 新建结点 */
    s->data = e;
    s->next = p->next;    /* 新结点先链上原后继 */
    p->next = s;          /* 前驱再链上新结点（顺序不能反） */
    return OK;
}

/* 算法2.10：删除第 i 个元素 */
Status ListDelete_L(LinkList *L, int i, ElemType *e)
{
    LNode *p = *L;        /* 找第 i-1 个结点 */
    int j = 0;
    while (p->next && j < i - 1) { p = p->next; j++; }
    if (!(p->next) || j > i - 1) return ERROR;

    LNode *q = p->next;   /* q 指向待删结点 */
    *e = q->data;
    p->next = q->next;    /* 跳过 q */
    free(q);              /* 释放 */
    return OK;
}

/* 算法2.11：头插法建表（输入顺序与链表顺序相反） */
void CreateList_L_Head(LinkList *L, int n)
{
    *L = (LinkList)malloc(sizeof(LNode));
    (*L)->next = NULL;
    for (int i = n; i > 0; --i) {
        LNode *p = (LNode *)malloc(sizeof(LNode));
        scanf("%d", &p->data);
        p->next = (*L)->next;   /* 新结点插到头结点之后 */
        (*L)->next = p;
    }
}

/* 尾插法建表（输入顺序 = 链表顺序，更适合顺序输入） */
void CreateList_L_Tail(LinkList *L, int n)
{
    *L = (LinkList)malloc(sizeof(LNode));
    (*L)->next = NULL;
    LNode *r = *L;   /* r 始终指向当前尾结点 */
    for (int i = 0; i < n; i++) {
        LNode *p = (LNode *)malloc(sizeof(LNode));
        scanf("%d", &p->data);
        p->next = NULL;
        r->next = p;   /* 接到尾部 */
        r = p;         /* 尾指针后移 */
    }
}

/* 遍历 */
void ListTraverse_L(LinkList L)
{
    for (LNode *p = L->next; p; p = p->next)
        printf("%d ", p->data);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    LinkList L;
    ElemType e;
    Status ret;
    int n;

    printf("=== 尾插法建表 ===\n请输入元素个数：");
    scanf("%d", &n);
    printf("请依次输入 %d 个整数：", n);
    CreateList_L_Tail(&L, n);
    printf("链表内容："); ListTraverse_L(L);
    printf("长度 = %d，空表？%s\n", ListLength_L(L), ListEmpty_L(L) ? "是" : "否");

    printf("\n=== 测试 GetElem_L：取第 2 个 ===\n");
    ret = GetElem_L(L, 2, &e);
    printf(ret == OK ? "成功，第2个元素 = %d\n" : "失败\n", e);

    printf("\n=== 测试 ListInsert_L：第 3 个位置前插入 99 ===\n");
    ListInsert_L(&L, 3, 99);
    printf("插入后："); ListTraverse_L(L);

    printf("\n=== 测试 ListDelete_L：删除第 2 个 ===\n");
    ListDelete_L(&L, 2, &e);
    printf("删除元素 = %d，删除后：", e); ListTraverse_L(L);

    DestroyList_L(&L);   /* 释放内存 */
    printf("\n链表内存已释放。\n");
    return 0;
}
