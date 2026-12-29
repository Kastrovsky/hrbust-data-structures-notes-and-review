/*
 * ============================================================================
 * 第2章 线性表 —— 2.3 静态链表 StaticLinkList
 * 对应教材：2.3.3 静态单链表
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、静态链表是什么
 *    用“数组”来模拟链表：每个分量 = { data, cur }，cur 存放“下一结点在数组中的下标”。
 *    这样在没有指针的语言(如早期 FORTRAN)中也能实现链表的逻辑。
 *
 * 二、备用链表(space)
 *    整块数组 space 中，未使用的分量通过 space[0].cur 串成一条“空闲链”。
 *    space[0] 是空闲链的头；space[0].cur = 0 表示无空闲分量。
 *    链表的“表尾”用 cur = 0 表示（与空闲链区分：空闲链用下标 0 作头哨兵）。
 *
 * 三、严书算法对照
 *    算法2.13 InitSpace_SL  初始化备用空间（把所有分量串成空闲链）
 *    算法2.14 Malloc_SL     从空闲链取一个分量
 *    算法2.15 Free_SL       把一个分量归还空闲链
 *    本文件在此之上实现 初始化表/插入/删除/遍历，演示完整用法。
 *
 * 四、优点
 *    插入、删除只改 cur 指针，不移动元素（O(1) 定位后），克服顺序表移动之痛；
 *    但需预先分配大数组，且无法像真指针那样动态伸缩。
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
#define MAXSIZE 1000   /* 静态链表最大容量 */
#define OK       1
#define ERROR    0
typedef int   Status;
typedef int   ElemType;

/* 分量：数据 + 游标(下个结点下标) */
typedef struct
{
    ElemType data;
    int      cur;
} component, SLinkList[MAXSIZE];

/* ---------- 函数声明 ---------- */
void InitSpace_SL(SLinkList space);
int  Malloc_SL(SLinkList space);
void Free_SL(SLinkList space, int k);
int  InitList_SL(SLinkList space);                 /* 建表，返回头结点下标 */
Status ListInsert_SL(SLinkList space, int S, int i, ElemType e);
Status ListDelete_SL(SLinkList space, int S, int i, ElemType *e);
void   ListTraverse_SL(SLinkList space, int S);

/* ===================== 函数实现 ===================== */

/* 算法2.13：将整块空间初始化为空闲链 */
void InitSpace_SL(SLinkList space)
{
    for (int i = 0; i < MAXSIZE - 1; i++)
        space[i].cur = i + 1;       /* 每个分量指向下一个 */
    space[MAXSIZE - 1].cur = 0;     /* 末尾 cur=0 表示空闲链尾 */
}

/* 算法2.14：从空闲链分配一个分量，返回其下标（0 表示无空间） */
int Malloc_SL(SLinkList space)
{
    int i = space[0].cur;           /* 取空闲链首结点 */
    if (space[0].cur)
        space[0].cur = space[i].cur;/* 空闲链头后移 */
    return i;
}

/* 算法2.15：把下标 k 的分量归还空闲链 */
void Free_SL(SLinkList space, int k)
{
    space[k].cur = space[0].cur;
    space[0].cur = k;
}

/* 建一个空链表：分配头结点，返回头结点下标 S */
int InitList_SL(SLinkList space)
{
    int S = Malloc_SL(space);
    space[S].cur = 0;               /* 空表：头结点 cur=0 */
    return S;
}

/* 在第 i 个位置(1..n+1)前插入 e */
Status ListInsert_SL(SLinkList space, int S, int i, ElemType e)
{
    int k = S, j = 0;
    while (k && j < i - 1) { k = space[k].cur; j++; }  /* 找第 i-1 个结点 */
    if (!k || j > i - 1) return ERROR;

    int m = Malloc_SL(space);       /* 取新分量 */
    space[m].data = e;
    space[m].cur = space[k].cur;    /* 新结点链上原后继 */
    space[k].cur = m;               /* 前驱链上新结点 */
    return OK;
}

/* 删除第 i 个元素，值存入 *e */
Status ListDelete_SL(SLinkList space, int S, int i, ElemType *e)
{
    int k = S, j = 0;
    while (space[k].cur && j < i - 1) { k = space[k].cur; j++; }
    if (!(space[k].cur) || j > i - 1) return ERROR;

    int m = space[k].cur;           /* 待删结点 */
    *e = space[m].data;
    space[k].cur = space[m].cur;    /* 跳过 */
    Free_SL(space, m);              /* 归还空闲链 */
    return OK;
}

/* 从头结点出发，沿 cur 遍历输出 */
void ListTraverse_SL(SLinkList space, int S)
{
    int k = space[S].cur;
    while (k) {
        printf("%d ", space[k].data);
        k = space[k].cur;
    }
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SLinkList space;
    InitSpace_SL(space);            /* 先初始化空闲链 */

    int S = InitList_SL(space);     /* 建空表，S 为头结点下标 */
    ListInsert_SL(space, S, 1, 10);
    ListInsert_SL(space, S, 2, 20);
    ListInsert_SL(space, S, 3, 30);
    printf("静态链表："); ListTraverse_SL(space, S);

    ElemType x;
    ListDelete_SL(space, S, 2, &x);
    printf("删除第 2 个元素(%d)后：", x); ListTraverse_SL(space, S);

    return 0;
}
