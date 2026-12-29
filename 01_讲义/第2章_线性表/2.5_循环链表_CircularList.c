/*
 * ============================================================================
 * 第2章 线性表 —— 2.5 循环链表 CircularList（带头结点）
 * 对应教材：2.3.3 循环链表（含教材算法 2.13 两循环链表合并的思想）
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、循环链表是什么
 *    把单链表尾结点的 next 由 NULL 改成"指回头结点"，整条链就闭合成环。
 *    最大好处：从任意一个结点出发，沿着 next 一直走都能回到它自己，
 *    也就一定能走遍全表 —— 单链表从中间某点出发只能走一半。
 *
 * 二、三个判断全部换写法（这是最容易漏的地方）
 *    空表        L->next == L        （单链表是 L->next == NULL）
 *    到表尾      p->next == L        （单链表是 p->next == NULL）
 *    表长循环    while (p != L)      （单链表是 while (p != NULL)）
 *    只要是"沿表向后走"的代码，NULL 一律换成头指针 L。
 *
 * 三、遍历必须用 do-while
 *    因为 p 一开始停在首元结点，用 while (p != L) 先判断会立刻退出（空表）
 *    或漏掉首元（非空表）；正确写法是先访问、再前移、最后判断是否回到 L。
 *
 * 四、为什么循环链表偏爱"尾指针"R
 *    设头指针 L：找表头 O(1)，找表尾要 O(n)。
 *    设尾指针 R：找表尾 O(1)（就是 R），找表头也是 O(1)（R->next 即头结点）。
 *    所以两个循环链表合并用尾指针只要 O(1)：改 4 个指针、释放 1 个头结点。
 *
 * 五、经典应用：约瑟夫环（Josephus）
 *    n 个人围成一圈，从第 1 个开始报数，报到 m 的人出圈，下一个人重新从 1 报。
 *    循环链表天然就是一个"圈"，出圈 = 删除结点，报数 = 沿 next 走 m-1 步。
 *
 * 六、复杂度
 *    取第 i 个 / 插入 / 删除：O(n)（都要先走到位置）。
 *    求表长、找表尾：O(n)；设尾指针后找表头、两表合并：O(1)。
 *    约瑟夫环：O(n * m)。
 *
 * 说明：本文件的演示数据写死在 main 里（不走 scanf），
 *      这样直接编译运行就能看到确定的结果，便于核对。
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
typedef int Status;
typedef int ElemType;

/* 循环链表结点：和单链表完全一样，区别只在"尾结点指向谁" */
typedef struct CLNode
{
    ElemType data;
    struct CLNode *next;
} CLNode, *CircularList;   /* CircularList 即 CLNode*，表示头指针 */

/* ---------- 基本操作声明 ---------- */
Status  InitList_CL(CircularList *L);                       /* 建空循环表（只有头结点） */
Status  ClearList_CL(CircularList L);                       /* 清空（保留头结点） */
Status  ListEmpty_CL(CircularList L);                       /* 判空 */
int     ListLength_CL(CircularList L);                      /* 求表长 */
Status  GetElem_CL(CircularList L, int i, ElemType *e);     /* 取第 i 个元素 */
Status  ListInsert_CL(CircularList L, int i, ElemType e);   /* 第 i 个位置前插入 */
Status  ListDelete_CL(CircularList L, int i, ElemType *e);  /* 删除第 i 个元素 */
void    CreateList_CL_Tail(CircularList L, const ElemType a[], int n); /* 尾插建表 */
void    ListTraverse_CL(CircularList L);                    /* 遍历输出 */
CLNode *GetTail_CL(CircularList L);                         /* 找表尾结点 */
void    MergeList_CL(CLNode **RA, CLNode **RB);             /* 尾指针合并两表 O(1) */
void    Josephus(int n, int m);                             /* 约瑟夫环 */

/* ===================== 函数实现 ===================== */

/*
 * 初始化：建立头结点，并让它的 next 指向自己 —— 这就是"空循环表"。
 * 参数：L —— 头指针的地址（要修改头指针本身，所以传二级指针）
 * 返回：OK
 */
Status InitList_CL(CircularList *L)
{
    *L = (CLNode *)malloc(sizeof(CLNode));
    if (!*L) return ERROR;
    (*L)->next = *L;        /* 关键：空表的头结点自己指向自己 */
    return OK;
}

/*
 * 清空：逐个释放首元结点，最后让头结点重新只指向自己。
 * 参数：L —— 头指针
 * 返回：OK
 */
Status ClearList_CL(CircularList L)
{
    CLNode *p = L->next, *q;
    while (p != L)          /* 一直走到回到头结点 */
    {
        q = p->next;
        free(p);
        p = q;
    }
    L->next = L;            /* 恢复成空表 */
    return OK;
}

/*
 * 判空：循环表的空表条件是 L->next == L，不是 L->next == NULL。
 * 参数：L —— 头指针
 * 返回：TRUE 空 / FALSE 非空
 */
Status ListEmpty_CL(CircularList L)
{
    return (L->next == L) ? TRUE : FALSE;
}

/*
 * 求表长：从首元结点开始数，数到回到头结点为止。
 * 参数：L —— 头指针
 * 返回：元素个数
 */
int ListLength_CL(CircularList L)
{
    int len = 0;
    CLNode *p = L->next;
    while (p != L)          /* 循环表永远不会遇到 NULL，只能靠 p == L 退出 */
    {
        ++len;
        p = p->next;
    }
    return len;
}

/*
 * 取第 i 个元素：从头结点出发走 i 步，走不到就说明 i 越界。
 * 参数：L —— 头指针；i —— 位序（1 起）；e —— 带回元素值
 * 返回：OK / ERROR
 */
Status GetElem_CL(CircularList L, int i, ElemType *e)
{
    CLNode *p = L->next;
    int j = 1;
    if (i < 1) return ERROR;
    while (p != L && j < i)     /* 走 i-1 步，p 停在第 i 个 */
    {
        p = p->next;
        ++j;
    }
    if (p == L || j != i) return ERROR;   /* 走回表头仍没到 i，说明越界 */
    *e = p->data;
    return OK;
}

/*
 * 插入：在第 i 个位置前插入 e（i = 表长+1 表示插在表尾）。
 * 参数：L —— 头指针；i —— 位序；e —— 待插入元素
 * 返回：OK / ERROR
 *
 * 思路：先找第 i-1 个结点 p（即插入位置的前驱），再把 s 接到 p 之后。
 *       "找前驱"的循环条件由 p->next != NULL 改成 p->next != L。
 */
Status ListInsert_CL(CircularList L, int i, ElemType e)
{
    CLNode *p = L, *s;
    int j = 0;
    if (i < 1) return ERROR;
    while (j < i - 1 && p->next != L)   /* 走到表尾就停，防越界 */
    {
        p = p->next;
        ++j;
    }
    if (j != i - 1) return ERROR;       /* i 超过 表长+1 */
    s = (CLNode *)malloc(sizeof(CLNode));
    if (!s) return ERROR;
    s->data = e;
    s->next = p->next;      /* ① 新结点先接住后继 */
    p->next = s;            /* ② 前驱再指向新结点（顺序不能反） */
    return OK;
}

/*
 * 删除第 i 个元素，用 e 带回被删的值。
 * 参数：L —— 头指针；i —— 位序；e —— 带回被删元素
 * 返回：OK / ERROR
 */
Status ListDelete_CL(CircularList L, int i, ElemType *e)
{
    CLNode *p = L, *q;
    int j = 0;
    if (i < 1) return ERROR;
    while (j < i - 1 && p->next != L)   /* 找第 i-1 个结点 */
    {
        p = p->next;
        ++j;
    }
    if (j != i - 1 || p->next == L) return ERROR;  /* 越界：位置不存在 */
    q = p->next;            /* q 就是要删的结点 */
    *e = q->data;
    p->next = q->next;      /* 跨过 q */
    free(q);
    return OK;
}

/*
 * 尾插法建表：把数组 a 的元素依次接在表尾。
 * 参数：L —— 头指针（已初始化）；a —— 数据数组；n —— 个数
 * 返回：无
 *
 * 注意：循环表没有 NULL 尾，所以必须用一个指针 r 一直记着"当前表尾"，
 *       每插一个就把 r 后移；插完不用手动闭合，因为新结点的 next 就是 L。
 */
void CreateList_CL_Tail(CircularList L, const ElemType a[], int n)
{
    CLNode *r = L;          /* r 始终指向当前表尾，初始时表尾就是头结点 */
    int k;
    for (k = 0; k < n; ++k)
    {
        CLNode *s = (CLNode *)malloc(sizeof(CLNode));
        if (!s) return;
        s->data = a[k];
        s->next = L;        /* 新结点先指向头结点，天然保持环形 */
        r->next = s;        /* 挂到表尾 */
        r = s;              /* 表尾后移 */
    }
}

/*
 * 遍历输出：必须用 do-while。
 * 参数：L —— 头指针
 * 返回：无
 */
void ListTraverse_CL(CircularList L)
{
    CLNode *p = L->next;
    if (p == L)             /* 空表要先单独处理，否则 do-while 会访问到头结点 */
    {
        printf("(空表)\n");
        return;
    }
    do
    {
        printf("%d ", p->data);   /* 先访问 */
        p = p->next;              /* 再前移 */
    } while (p != L);             /* 回到头结点就停 */
    printf("\n");
}

/*
 * 找表尾结点：从 L 一直走，直到某个结点的 next 指回头结点。
 * 参数：L —— 头指针
 * 返回：表尾结点指针（空表时返回头结点本身）
 */
CLNode *GetTail_CL(CircularList L)
{
    CLNode *p = L;
    while (p->next != L) p = p->next;
    return p;
}

/*
 * 合并两个循环链表（教材算法 2.13 的思想），参数是两个"尾指针"。
 * 参数：RA —— 表 A 的尾指针的地址；RB —— 表 B 的尾指针的地址
 * 返回：无（结果写回 *RA，*RA 变成新表的尾指针）
 *
 * 图解（A = 1,2,3；B = 4,5）：
 *   合并前  [头A]→1→2→3↺      [头B]→4→5↺
 *   合并后  [头A]→1→2→3→4→5↺ （头B 被释放）
 * 全过程只有 4 次指针赋值 + 1 次 free，与表的长度无关。
 */
void MergeList_CL(CLNode **RA, CLNode **RB)
{
    CLNode *p = (*RA)->next;            /* ① 暂存 A 的头结点 */
    (*RA)->next = (*RB)->next->next;    /* ② B 的首元接到 A 的表尾 */
    free((*RB)->next);                  /* ③ 释放 B 的头结点 */
    (*RB)->next = p;                    /* ④ B 的表尾改指 A 的头结点，成环 */
    *RA = *RB;                          /* ⑤ 新表的表尾就是原 B 的表尾 */
}

/*
 * 约瑟夫环：n 个人围成一圈，报到 m 的人出圈，输出出圈顺序。
 * 参数：n —— 人数（编号 1~n）；m —— 报数上限
 * 返回：无
 *
 * 这里刻意不带头结点：数据结点直接围成圈，更贴合"人围成一圈"的直观。
 * prev 始终记着 p 的前驱，因为循环表里删除 p 必须先拿到它的前驱。
 */
void Josephus(int n, int m)
{
    CLNode *head = NULL, *tail = NULL, *p, *prev;
    int i;
    for (i = 1; i <= n; ++i)            /* 建 n 个结点并串起来 */
    {
        p = (CLNode *)malloc(sizeof(CLNode));
        if (!p) return;
        p->data = i;
        if (!head) head = p;
        else       tail->next = p;
        tail = p;
    }
    if (!head) return;
    tail->next = head;                  /* 首尾相接，成环 */

    prev = tail;
    p = head;
    while (p->next != p)                /* 只剩一个人时停止 */
    {
        for (i = 1; i < m; ++i)         /* 报数 m-1 次，p 停在报到 m 的人 */
        {
            prev = p;
            p = p->next;
        }
        printf("%d ", p->data);         /* 报到 m，出圈 */
        prev->next = p->next;
        free(p);
        p = prev->next;                 /* 从下一个人重新从 1 报 */
    }
    printf("%d\n", p->data);            /* 最后剩下的那个 */
    free(p);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    CircularList L, A, B;
    CLNode *RA, *RB;
    ElemType e;
    ElemType demo[] = {10, 20, 30, 40};
    ElemType da[]   = {1, 2, 3};
    ElemType db[]   = {4, 5};

    /* ---- ① 建表与遍历 ---- */
    InitList_CL(&L);
    printf("=== 建表后是否空表：%s\n", ListEmpty_CL(L) ? "是" : "否");
    CreateList_CL_Tail(L, demo, 4);
    printf("尾插法建表 (10 20 30 40)："); ListTraverse_CL(L);
    printf("表长 = %d，尾结点 data = %d\n", ListLength_CL(L), GetTail_CL(L)->data);

    /* ---- ② 取元素 ---- */
    printf("\n=== 取第 3 个元素：");
    if (GetElem_CL(L, 3, &e) == OK) printf("成功，值 = %d\n", e);
    else                            printf("失败\n");

    /* ---- ③ 插入 ---- */
    printf("\n=== 在第 2 个位置前插入 15：");
    ListInsert_CL(L, 2, 15);
    ListTraverse_CL(L);

    printf("=== 在表尾（第 6 个位置）插入 50：");
    ListInsert_CL(L, 6, 50);
    ListTraverse_CL(L);

    /* ---- ④ 删除 ---- */
    printf("\n=== 删除第 3 个元素：");
    if (ListDelete_CL(L, 3, &e) == OK) printf("被删元素 = %d，删除后：", e);
    ListTraverse_CL(L);

    printf("=== 删除越界位置 99：%s\n",
           ListDelete_CL(L, 99, &e) == OK ? "竟然成功（错误）" : "正确返回 ERROR");

    /* ---- ⑤ 两表合并（尾指针，O(1)） ---- */
    InitList_CL(&A); CreateList_CL_Tail(A, da, 3);
    InitList_CL(&B); CreateList_CL_Tail(B, db, 2);
    printf("\n=== 合并前：A = "); ListTraverse_CL(A);
    printf("             B = "); ListTraverse_CL(B);
    RA = GetTail_CL(A);
    RB = GetTail_CL(B);
    MergeList_CL(&RA, &RB);        /* 合并后 RA 是新表的尾指针 */
    {
        CLNode *headNode = RA->next;    /* 表尾的 next 就是头结点 */
        CircularList merged = headNode; /* 用头结点当新表的头指针 */
        printf("=== 合并后："); ListTraverse_CL(merged);
        printf("    新表长 = %d（应等于 3 + 2）\n", ListLength_CL(merged));
        /* 释放合并后的整表：先断开环再逐个 free，避免 ClearList_CL 依赖 L 仍有效 */
        ClearList_CL(merged);
        free(merged);
    }

    /* ---- ⑥ 约瑟夫环 ---- */
    printf("\n=== 约瑟夫环 n = 8, m = 3，出圈顺序：");
    Josephus(8, 3);

    /* ---- ⑦ 收尾 ---- */
    ClearList_CL(L);
    free(L);
    printf("\n循环链表内存已释放。\n");
    return 0;
}
