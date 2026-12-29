/*
 * ============================================================================
 * 第2章 线性表 —— 2.1 顺序表 SqList
 * 对应教材：2.2 线性表的顺序表示和实现
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、顺序表是什么
 *    用一段“地址连续”的存储单元依次存放线性表的元素。逻辑相邻 ⇒ 物理相邻。
 *    严书采用“动态分配”结构：基址指针 elem + 当前长度 length + 当前容量 listsize。
 *
 * 二、核心特性
 *    (1) 随机存取：第 i 个元素地址 = elem + (i-1)，读取 O(1)。
 *    (2) 插入/删除：需移动元素，平均 O(n)。
 *    (3) 表长可增长：length==listsize 时 realloc 扩容 LISTINCREMENT 个。
 *
 * 三、下标约定(重要)
 *    教材元素从 1 计数：第 i 个元素在 elem[i-1]。GetElem(L,i,e) 返回 elem[i-1]。
 *    严书原算法用 C++ 引用 &，本文件统一改为指针参数以保证纯 C 可编译：
 *      修改型：SqList *L；带回型：ElemType *e。
 *
 * 四、两个经典应用
 *    算法2.1 Union：把不在 La 中的元素并入 La（集合并集）。
 *    算法2.2 MergeList：两个“非递减有序”表归并为新的非递减有序表。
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
#define LIST_INIT_SIZE 100    /* 线性表存储空间初始分配量 */
#define LISTINCREMENT  10     /* 线性表存储空间分配增量 */
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
#define OVERFLOW -1
typedef int   Status;         /* 状态返回类型 */
typedef int   ElemType;       /* 元素类型，本例取 int */

/* 顺序表结构（动态分配） */
typedef struct
{
    ElemType *elem;   /* 存储空间基址 */
    int       length; /* 当前长度 */
    int       listsize; /* 当前分配的存储容量（以 ElemType 为单位） */
} SqList;

/* ---------- 基本操作声明 ---------- */
Status InitList(SqList *L);
Status DestroyList(SqList *L);
Status ClearList(SqList *L);
Status ListEmpty(SqList L);
int    ListLength(SqList L);
Status GetElem(SqList L, int i, ElemType *e);
int    LocateElem(SqList L, ElemType e);
Status PriorElem(SqList L, ElemType cur_e, ElemType *pre_e);
Status NextElem(SqList L, ElemType cur_e, ElemType *next_e);
Status ListInsert(SqList *L, int i, ElemType e);
Status ListDelete(SqList *L, int i, ElemType *e);
void   ListTraverse(SqList L);
void   Union(SqList *La, SqList Lb);
void   MergeList(SqList La, SqList Lb, SqList *Lc);

/* ===================== 函数实现 ===================== */

/* 构造空线性表 L，分配初始空间 */
Status InitList(SqList *L)
{
    L->elem = (ElemType *)malloc(LIST_INIT_SIZE * sizeof(ElemType));
    if (!L->elem) exit(OVERFLOW);
    L->length = 0;
    L->listsize = LIST_INIT_SIZE;
    return OK;
}

/* 销毁线性表 L，释放空间 */
Status DestroyList(SqList *L)
{
    free(L->elem);
    L->elem = NULL;
    L->length = 0;
    L->listsize = 0;
    return OK;
}

/* 将 L 重置为空表（仅清长度，不释放空间） */
Status ClearList(SqList *L)
{
    L->length = 0;
    return OK;
}

/* 判空 */
Status ListEmpty(SqList L)
{
    return (L.length == 0) ? TRUE : FALSE;
}

/* 返回元素个数 */
int ListLength(SqList L)
{
    return L.length;
}

/* 取第 i 个元素（1<=i<=length） */
Status GetElem(SqList L, int i, ElemType *e)
{
    if (i < 1 || i > L.length) return ERROR;
    *e = L.elem[i - 1];
    return OK;
}

/* 定位：返回首个值等于 e 的元素位置(1..n)，找不到返回 0 */
int LocateElem(SqList L, ElemType e)
{
    for (int i = 0; i < L.length; i++)
        if (L.elem[i] == e) return i + 1;
    return 0;
}

/* 求 cur_e 的前驱，存入 *pre_e（首元素无前驱返回 ERROR） */
Status PriorElem(SqList L, ElemType cur_e, ElemType *pre_e)
{
    for (int i = 0; i < L.length; i++)
        if (L.elem[i] == cur_e) {
            if (i == 0) return ERROR;   /* 首元素无前驱 */
            *pre_e = L.elem[i - 1];
            return OK;
        }
    return ERROR;   /* 未找到 */
}

/* 求 cur_e 的后继，存入 *next_e（尾元素无后继返回 ERROR） */
Status NextElem(SqList L, ElemType cur_e, ElemType *next_e)
{
    for (int i = 0; i < L.length; i++)
        if (L.elem[i] == cur_e) {
            if (i == L.length - 1) return ERROR;  /* 尾元素无后继 */
            *next_e = L.elem[i + 1];
            return OK;
        }
    return ERROR;
}

/* 在第 i 个位置(1<=i<=length+1)前插入 e（算法2.4 思路） */
Status ListInsert(SqList *L, int i, ElemType e)
{
    if (i < 1 || i > L->length + 1) return ERROR;

    /* 空间不足则扩容 */
    if (L->length >= L->listsize) {
        ElemType *newbase = (ElemType *)realloc(L->elem,
            (L->listsize + LISTINCREMENT) * sizeof(ElemType));
        if (!newbase) exit(OVERFLOW);
        L->elem = newbase;
        L->listsize += LISTINCREMENT;
    }

    ElemType *q = &(L->elem[i - 1]);                 /* q 指向插入位置 */
    for (ElemType *p = &(L->elem[L->length - 1]); p >= q; --p)
        *(p + 1) = *p;                              /* 元素后移一位 */
    *q = e;                                          /* 放入新元素 */
    ++L->length;
    return OK;
}

/* 删除第 i 个元素(1<=i<=length)，其值由 *e 带回（算法2.5 思路） */
Status ListDelete(SqList *L, int i, ElemType *e)
{
    if (i < 1 || i > L->length) return ERROR;

    ElemType *p = &(L->elem[i - 1]);                 /* p 指向被删元素 */
    *e = *p;
    ElemType *q = L->elem + L->length - 1;           /* q 指向表尾 */
    for (++p; p <= q; ++p)
        *(p - 1) = *p;                               /* 元素前移一位 */
    --L->length;
    return OK;
}

/* 遍历输出 */
void ListTraverse(SqList L)
{
    for (int i = 0; i < L.length; i++)
        printf("%d ", L.elem[i]);
    printf("\n");
}

/* 算法2.1：将 Lb 中不在 La 里的元素并入 La（结果 La 为并集） */
void Union(SqList *La, SqList Lb)
{
    ElemType e;
    for (int i = 1; i <= Lb.length; i++) {
        GetElem(Lb, i, &e);            /* 取 Lb 第 i 个元素 */
        if (!LocateElem(*La, e))       /* La 中不存在 */
            ListInsert(La, La->length + 1, e);  /* 追加到 La 末尾 */
    }
}

/* 算法2.2：La、Lb 均为非递减有序表，归并为非递减有序表 Lc */
void MergeList(SqList La, SqList Lb, SqList *Lc)
{
    InitList(Lc);
    int i = 1, j = 1, k = 0;
    ElemType ai, bj;
    while (i <= La.length && j <= Lb.length) {
        GetElem(La, i, &ai);
        GetElem(Lb, j, &bj);
        if (ai <= bj) { ListInsert(Lc, ++k, ai); i++; }
        else          { ListInsert(Lc, ++k, bj); j++; }
    }
    while (i <= La.length) { GetElem(La, i++, &ai); ListInsert(Lc, ++k, ai); }
    while (j <= Lb.length) { GetElem(Lb, j++, &bj); ListInsert(Lc, ++k, bj); }
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SqList L;
    ElemType x;

    InitList(&L);
    /* 依次插入 1,2,3,4,5 */
    for (int i = 1; i <= 5; i++) ListInsert(&L, i, i * 10);
    printf("顺序表 L："); ListTraverse(L);
    printf("长度 = %d，是否为空：%s\n", ListLength(L), ListEmpty(L) ? "是" : "否");

    GetElem(L, 3, &x);  printf("第 3 个元素 = %d\n", x);
    PriorElem(L, 30, &x); printf("30 的前驱 = %d\n", x);
    NextElem(L, 30, &x); printf("30 的后继 = %d\n", x);

    ListDelete(&L, 2, &x);
    printf("删除第 2 个元素(%d)后：", x); ListTraverse(L);

    /* Union 演示 */
    SqList A, B;
    InitList(&A); InitList(&B);
    int a[] = {1, 2, 3}, b[] = {2, 3, 4};
    for (int i = 0; i < 3; i++) { ListInsert(&A, i + 1, a[i]); ListInsert(&B, i + 1, b[i]); }
    printf("并集前 A："); ListTraverse(A);
    Union(&A, B);
    printf("A ∪ B = "); ListTraverse(A);

    /* MergeList 演示 */
    SqList C;
    MergeList(A, B, &C);
    printf("有序归并(A∪B 与 B) = "); ListTraverse(C);

    DestroyList(&L); DestroyList(&A); DestroyList(&B); DestroyList(&C);
    return 0;
}
