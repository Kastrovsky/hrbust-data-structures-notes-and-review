/*
 * ============================================================================
 * 第2章 线性表 —— 2.6 双向链表 DuLinkList（带头结点的双向循环链表）
 * 对应教材：2.3.4 双向链表
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、双向链表是什么
 *    每个结点有两个指针：prior 指向前驱、next 指向后继。
 *    单链表找前驱必须从头再走一遍 O(n)，双向链表用 p->prior 一步到位 O(1)。
 *    教材给出的是"双向循环链表"：头结点的 prior 指表尾、next 指首元，
 *    空表时两个指针都指自己。
 *
 * 二、结点定义
 *    typedef struct DuLNode {
 *        ElemType data;
 *        struct DuLNode *prior, *next;
 *    } DuLNode, *DuLinkList;
 *
 * 三、插入必须先接好新结点的两头（唯一考点）
 *    在第 i 个结点 p 之前插入 s，四步：
 *        ① s->prior = p->prior;      新结点的前驱
 *        ② s->next  = p;             新结点的后继
 *        ③ p->prior->next = s;       前驱的后继越过 p 指向 s
 *        ④ p->prior = s;             p 的前驱改成 s
 *    ①② 先把新结点"两头挂好"，③④ 再让两边认它。
 *    ④ 必须放最后：一旦 p->prior 先被改成 s，第 ③ 步的 p->prior->next
 *    就变成了 s->next，指向错误，链表被写坏。
 *
 * 四、删除只要两句
 *        p->prior->next = p->next;
 *        p->next->prior = p->prior;
 *    两句顺序无关，但都不能少；少写第二句，反向（prior）方向就断了。
 *
 * 五、复杂度
 *      取第 i 个：仍是 O(n)（要一个个走过去，双向并不随机存取）。
 *      已知结点找前驱 / 找后继：O(1)。
 *      定位后的插入、删除：O(1)。
 *      空间：每结点 2 个指针，比单链表多一倍。
 *
 * 说明：演示数据写死在 main 里（不走 scanf），编译运行即可看到确定结果。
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

/* 双向链表结点：data + prior（前驱）+ next（后继） */
typedef struct DuLNode
{
    ElemType data;
    struct DuLNode *prior;
    struct DuLNode *next;
} DuLNode, *DuLinkList;   /* DuLinkList 即 DuLNode*，表示头指针 */

/* ---------- 基本操作声明 ---------- */
Status   InitList_DuL(DuLinkList *L);                        /* 建空双向循环表 */
Status   ClearList_DuL(DuLinkList L);                        /* 清空 */
Status   ListEmpty_DuL(DuLinkList L);                        /* 判空 */
int      ListLength_DuL(DuLinkList L);                       /* 求表长 */
DuLNode *GetElemP_DuL(DuLinkList L, int i);                  /* 返回第 i 个结点指针 */
Status   ListInsert_DuL(DuLinkList L, int i, ElemType e);    /* 第 i 个位置前插入 */
Status   ListDelete_DuL(DuLinkList L, int i, ElemType *e);   /* 删除第 i 个元素 */
void     CreateList_DuL_Tail(DuLinkList L, const ElemType a[], int n); /* 尾插建表 */
void     ListTraverse_DuL_Forward(DuLinkList L);             /* 正向遍历 */
void     ListTraverse_DuL_Backward(DuLinkList L);            /* 反向遍历 */

/* ===================== 函数实现 ===================== */

/*
 * 初始化：建立头结点，prior 和 next 都指向自己 —— 这就是"空双向循环表"。
 * 参数：L —— 头指针的地址（要改头指针本身，所以传二级指针）
 * 返回：OK / ERROR
 */
Status InitList_DuL(DuLinkList *L)
{
    *L = (DuLNode *)malloc(sizeof(DuLNode));
    if (!*L) return ERROR;
    (*L)->prior = *L;       /* 空表：前驱是自己 */
    (*L)->next  = *L;       /* 空表：后继也是自己 */
    return OK;
}

/*
 * 清空：从首元结点开始沿着 next 逐个释放，最后把头结点恢复成自环。
 * 参数：L —— 头指针
 * 返回：OK
 */
Status ClearList_DuL(DuLinkList L)
{
    DuLNode *p = L->next, *q;
    while (p != L)
    {
        q = p->next;
        free(p);
        p = q;
    }
    L->next  = L;           /* 恢复空表：两个指针都指自己 */
    L->prior = L;
    return OK;
}

/*
 * 判空：两个方向都要指回头结点才算空。
 * 参数：L —— 头指针
 * 返回：TRUE 空 / FALSE 非空
 */
Status ListEmpty_DuL(DuLinkList L)
{
    return (L->next == L && L->prior == L) ? TRUE : FALSE;
}

/*
 * 求表长：沿 next 方向数到回到头结点。
 * 参数：L —— 头指针
 * 返回：元素个数
 */
int ListLength_DuL(DuLinkList L)
{
    int len = 0;
    DuLNode *p = L->next;
    while (p != L)
    {
        ++len;
        p = p->next;
    }
    return len;
}

/*
 * 返回第 i 个结点的指针（i 从 1 起）。
 * 参数：L —— 头指针；i —— 位序
 * 返回：第 i 个结点指针；i = 表长+1 时返回头结点 L（表示"插在表尾"）；
 *       i 越界或小于 1 时返回 NULL
 */
DuLNode *GetElemP_DuL(DuLinkList L, int i)
{
    DuLNode *p = L->next;
    int j = 1;
    if (i < 1) return NULL;
    while (j < i && p != L)     /* 走 i-1 步 */
    {
        p = p->next;
        ++j;
    }
    return (j == i) ? p : NULL; /* 走到表尾仍不够 i 步，说明越界 */
}

/*
 * 插入：在第 i 个位置前插入 e（i = 表长+1 表示插在表尾）。
 * 参数：L —— 头指针；i —— 位序；e —— 待插入元素
 * 返回：OK / ERROR
 *
 * 四步的顺序是本函数唯一的考点，注释里的 ①②③④ 与教材一致。
 */
Status ListInsert_DuL(DuLinkList L, int i, ElemType e)
{
    DuLNode *p = GetElemP_DuL(L, i), *s;
    if (!p) return ERROR;               /* 位置不存在 */
    s = (DuLNode *)malloc(sizeof(DuLNode));
    if (!s) return ERROR;
    s->data  = e;
    s->prior = p->prior;        /* ① 新结点的前驱 = p 原来的前驱 */
    s->next  = p;               /* ② 新结点的后继 = p */
    p->prior->next = s;         /* ③ 原来的前驱改为指向 s */
    p->prior = s;               /* ④ p 的前驱改为 s（必须最后一步） */
    return OK;
}

/*
 * 删除第 i 个元素，用 e 带回被删的值。
 * 参数：L —— 头指针；i —— 位序；e —— 带回被删元素
 * 返回：OK / ERROR
 */
Status ListDelete_DuL(DuLinkList L, int i, ElemType *e)
{
    DuLNode *p = GetElemP_DuL(L, i);
    if (!p || p == L) return ERROR;     /* 越界，或空表时取到的是头结点 */
    *e = p->data;
    p->prior->next = p->next;           /* ① 前驱越过 p */
    p->next->prior = p->prior;          /* ② 后继回指 p 的前驱 */
    free(p);                            /* ③ 归还空间 */
    return OK;
}

/*
 * 尾插法建表：把数组 a 依次接到表尾。
 * 参数：L —— 头指针（已初始化）；a —— 数据数组；n —— 个数
 * 返回：无
 *
 * 双向链表建表比单链表多一件事：每接一个结点，要把"新结点 prior 指旧表尾"
 * 和"头结点 prior 指新表尾"两处都维护好，否则反向遍历会断。
 */
void CreateList_DuL_Tail(DuLinkList L, const ElemType a[], int n)
{
    DuLNode *r = L;         /* r 始终是当前表尾 */
    int k;
    for (k = 0; k < n; ++k)
    {
        DuLNode *s = (DuLNode *)malloc(sizeof(DuLNode));
        if (!s) return;
        s->data  = a[k];
        s->prior = r;       /* 新结点的前驱 = 旧表尾 */
        s->next  = L;       /* 新结点的后继 = 头结点（保持循环） */
        r->next  = s;       /* 旧表尾的后继 = 新结点 */
        L->prior = s;       /* 头结点的前驱 = 新表尾 */
        r = s;              /* 表尾后移 */
    }
}

/*
 * 正向遍历：沿 next 走一圈。
 * 参数：L —— 头指针
 * 返回：无
 */
void ListTraverse_DuL_Forward(DuLinkList L)
{
    DuLNode *p = L->next;
    if (p == L)                     /* 空表先判，避免访问到头结点 */
    {
        printf("(空表)\n");
        return;
    }
    while (p != L)
    {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

/*
 * 反向遍历：从表尾沿 prior 走回表头 —— 这是双向链表独有的能力。
 * 参数：L —— 头指针
 * 返回：无
 *
 * 起点不是 L，而是 L->prior：头结点的 prior 恰好就是表尾，
 * 所以不需要先 O(n) 找表尾，这也是"双向循环"相对普通双向表的优势。
 */
void ListTraverse_DuL_Backward(DuLinkList L)
{
    DuLNode *p = L->prior;          /* 一步拿到表尾 */
    if (p == L)
    {
        printf("(空表)\n");
        return;
    }
    while (p != L)
    {
        printf("%d ", p->data);
        p = p->prior;
    }
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    DuLinkList L;
    DuLNode *p;
    ElemType e;
    ElemType demo[] = {10, 20, 30, 40};

    /* ---- ① 建表：正向 + 反向各走一遍 ---- */
    InitList_DuL(&L);
    printf("=== 建表后是否空表：%s\n", ListEmpty_DuL(L) ? "是" : "否");
    CreateList_DuL_Tail(L, demo, 4);
    printf("正向遍历："); ListTraverse_DuL_Forward(L);
    printf("反向遍历："); ListTraverse_DuL_Backward(L);
    printf("表长 = %d\n", ListLength_DuL(L));

    /* ---- ② 取前驱 O(1)：这是双向链表存在的理由 ---- */
    p = GetElemP_DuL(L, 3);
    printf("\n=== 第 3 个结点 = %d，它的前驱 = %d，后继 = %d\n",
           p->data, p->prior->data, p->next->data);

    /* ---- ③ 插入：四步顺序 ---- */
    printf("\n=== 在第 3 个位置前插入 25：");
    ListInsert_DuL(L, 3, 25);
    ListTraverse_DuL_Forward(L);
    printf("反向核对："); ListTraverse_DuL_Backward(L);

    printf("=== 在表尾（第 6 个位置）插入 50：");
    ListInsert_DuL(L, 6, 50);
    ListTraverse_DuL_Forward(L);
    printf("反向核对："); ListTraverse_DuL_Backward(L);

    /* ---- ④ 删除 ---- */
    printf("\n=== 删除第 2 个元素：");
    if (ListDelete_DuL(L, 2, &e) == OK) printf("被删元素 = %d，删除后：", e);
    ListTraverse_DuL_Forward(L);
    printf("反向核对："); ListTraverse_DuL_Backward(L);

    printf("=== 删除越界位置 99：%s\n",
           ListDelete_DuL(L, 99, &e) == OK ? "竟然成功（错误）" : "正确返回 ERROR");

    /* ---- ⑤ 清空后判空 ---- */
    ClearList_DuL(L);
    printf("\n=== 清空后是否空表：%s", ListEmpty_DuL(L) ? "是" : "否");
    printf("，表长 = %d\n", ListLength_DuL(L));
    printf("清空后正向："); ListTraverse_DuL_Forward(L);
    printf("清空后反向："); ListTraverse_DuL_Backward(L);

    free(L);
    printf("\n双向链表内存已释放。\n");
    return 0;
}
