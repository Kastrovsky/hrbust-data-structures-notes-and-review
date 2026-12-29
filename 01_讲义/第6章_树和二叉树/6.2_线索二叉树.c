/*
 * ============================================================================
 * 第6章 树和二叉树 —— 6.2 线索二叉树（中序线索化与遍历）
 * 对应教材：6.4 线索二叉树（线索化 / 算法 6.5 遍历线索树 / 算法 6.6、6.7 建线索）
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * ───────────────── 一、为什么要线索化 ─────────────────
 *  n 个结点的二叉链表有 n+1 个空指针。若把这些“空指针”利用起来指向“前驱/后继”，
 *  就能在线性时间内完成遍历且无需栈（递归栈或显式栈）。被指向前驱/后继的指针叫“线索”。
 *
 * ───────────────── 二、线索二叉树的结点结构 ─────────────────
 *  在二叉链表上加两个标志位，区分指针是指向“孩子”还是“线索”：
 *    LTag == Link(0)：lchild 指向左孩子；  LTag == Thread(1)：lchild 指向前驱。
 *    RTag == Link(0)：rchild 指向右孩子；  RTag == Thread(1)：rchild 指向后继。
 *    typedef enum { Link=0, Thread=1 } PointerTag;
 *    typedef struct BiThrNode {
 *        TElemType data; struct BiThrNode *lchild,*rchild;
 *        PointerTag LTag, RTag;
 *    } BiThrNode, *BiThrTree;
 *
 * ───────────────── 三、中序线索化（算法 6.6 / 6.7） ─────────────────
 *  在中序遍历过程中“顺便”加线索，用全局指针 pre 记录刚访问过的结点：
 *    · 若当前结点 p 无左孩子：p->LTag=Thread，p->lchild = pre（前驱）；
 *    · 若前驱 pre 无右孩子：pre->RTag=Thread，pre->rchild = p（后继）；
 *    · 每访问一个结点后 pre = p。
 *  为形成“闭环”、方便遍历，引入头结点 Thrt：Thrt->lchild 指向根、Thrt->rchild
 *  指向中序最后一个结点；首结点前驱、末结点后继都指向 Thrt。
 *
 * ───────────────── 四、遍历线索树（算法 6.5，不借助栈） ─────────────────
 *  从 Thrt->lchild（根）出发：
 *    先沿“最左”走到中序首结点；访问它；
 *    只要 RTag==Thread 且未回到 Thrt，就沿右线索 p=p->rchild 连续访问后继；
 *    然后 p=p->rchild（跳到右子树）继续。直到 p 回到 Thrt 结束。
 *  时间 O(n)，空间 O(1)（无栈），线性化遍历的优势所在。
 *
 * ───────────────── 五、复杂度与适用 ─────────────────
 *  线索化 O(n)；线索树遍历 O(n) 且无需栈。代价：插入/删除需维护线索，较麻烦，
 *  故“经常遍历、很少修改”的场景最合算。中序线索化是考试重点（常考标志位含义与遍历）。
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
#define OK     1
#define ERROR  0
typedef int   Status;
typedef char  TElemType;

/* 指针标志：Link 指向孩子，Thread 指向前驱/后继 */
typedef enum { Link = 0, Thread = 1 } PointerTag;

/* 线索二叉树结点 */
typedef struct BiThrNode
{
    TElemType data;
    struct BiThrNode *lchild, *rchild;
    PointerTag LTag, RTag;
} BiThrNode, *BiThrTree;

/* 线索化过程中记录“前驱”的全局指针（教材用全局/引用，这里用文件级变量） */
static BiThrTree pre;

/* ---------- 构造示例树（同 6.1） ----------
 *         A
 *        / \
 *       B   C
 *      / \   \
 *     D   E   F
 */
BiThrTree CreateSampleThreadTree(void)
{
    BiThrNode *A = (BiThrNode *)malloc(sizeof(BiThrNode)); A->data='A'; A->LTag=Link; A->RTag=Link;
    BiThrNode *B = (BiThrNode *)malloc(sizeof(BiThrNode)); B->data='B'; B->LTag=Link; B->RTag=Link;
    BiThrNode *C = (BiThrNode *)malloc(sizeof(BiThrNode)); C->data='C'; C->LTag=Link; C->RTag=Link;
    BiThrNode *D = (BiThrNode *)malloc(sizeof(BiThrNode)); D->data='D'; D->LTag=Link; D->RTag=Link;
    BiThrNode *E = (BiThrNode *)malloc(sizeof(BiThrNode)); E->data='E'; E->LTag=Link; E->RTag=Link;
    BiThrNode *F = (BiThrNode *)malloc(sizeof(BiThrNode)); F->data='F'; F->LTag=Link; F->RTag=Link;
    A->lchild=B; A->rchild=C;
    B->lchild=D; B->rchild=E;
    C->lchild=NULL; C->rchild=F;
    D->lchild=NULL; D->rchild=NULL;
    E->lchild=NULL; E->rchild=NULL;
    F->lchild=NULL; F->rchild=NULL;
    return A;
}

/* ---------- 中序线索化递归过程（算法 6.6 思路） ---------- */
void InThreading(BiThrTree p)
{
    if (!p) return;
    InThreading(p->lchild);                 /* 左子树线索化 */

    if (!p->lchild) { p->LTag = Thread; p->lchild = pre; }  /* 无左孩子→指前驱 */
    if (pre && !pre->rchild) { pre->RTag = Thread; pre->rchild = p; } /* 前驱无右孩子→指后继 */
    pre = p;                                /* 更新前驱 */

    InThreading(p->rchild);                 /* 右子树线索化 */
}

/* ---------- 建中序线索链表（算法 6.7 思路，带头结点 Thrt） ---------- */
Status InOrderThreading(BiThrTree *Thrt, BiThrTree T)
{
    *Thrt = (BiThrNode *)malloc(sizeof(BiThrNode));   /* 头结点 */
    (*Thrt)->LTag = Link; (*Thrt)->RTag = Thread;
    (*Thrt)->rchild = *Thrt;                /* 右指针初始回指自己 */
    if (!T) {
        (*Thrt)->lchild = *Thrt;            /* 空树：左指针也回指自己 */
    } else {
        (*Thrt)->lchild = T;                /* 头结点左指针指向根 */
        pre = *Thrt;                        /* 前驱初始为头结点 */
        InThreading(T);                     /* 线索化 */
        pre->rchild = *Thrt; pre->RTag = Thread;  /* 末结点右线索回指头结点 */
        (*Thrt)->rchild = pre;              /* 头结点右线索指向末结点 */
    }
    return OK;
}

/* ---------- 遍历线索树（算法 6.5，不借助栈） ---------- */
void InOrderTraverse_Thr(BiThrTree Thrt)
{
    BiThrNode *p = Thrt->lchild;            /* p 指向根 */
    while (p != Thrt) {                     /* 未回到头结点则继续 */
        while (p->LTag == Link) p = p->lchild;   /* 走到最左（中序首元） */
        printf("%c ", p->data);                  /* 访问 */
        while (p->RTag == Thread && p->rchild != Thrt) {  /* 沿右线索连续访问后继 */
            p = p->rchild;
            printf("%c ", p->data);
        }
        p = p->rchild;                      /* 转向右子树 */
    }
}

/* ---------- 释放（含头结点）：只跟随 Link 指针，避免重复释放线索 ---------- */
static void FreeThr(BiThrNode *p)
{
    if (!p) return;
    if (p->LTag == Link)  FreeThr(p->lchild);   /* 仅释放“真实孩子” */
    if (p->RTag == Link)  FreeThr(p->rchild);   /* Thread 线索不跟随，防重复释放 */
    free(p);
}

void DestroyThrTree(BiThrTree Thrt)
{
    FreeThr(Thrt);   /* Thrt 本身也是结点；其 lchild=根(Link)，rchild=Thread 不跟随 */
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    BiThrTree T = CreateSampleThreadTree();
    BiThrTree Thrt;

    InOrderThreading(&Thrt, T);
    printf("中序线索化后，遍历线索树（无栈）：\n  ");
    InOrderTraverse_Thr(Thrt);
    printf("\n（预期：D B E A C F）\n");

    DestroyThrTree(Thrt);
    return 0;
}
