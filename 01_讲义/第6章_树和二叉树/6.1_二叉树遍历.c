/*
 * ============================================================================
 * 第6章 树和二叉树 —— 6.1 二叉树的遍历
 * 对应教材：6.2 二叉链表存储 / 6.3 二叉树的遍历（先/中/后序、层序）
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * ───────────────── 一、二叉链表存储（教材 6.2） ─────────────────
 *  每个结点含：数据 data、左孩子 lchild、右孩子 rchild。空指针表示“无此孩子”。
 *    typedef char TElemType;
 *    typedef struct BiTNode {
 *        TElemType data; struct BiTNode *lchild,*rchild;
 *    } BiTNode, *BiTree;
 *  n 个结点的二叉链表共有 2n 个指针域，其中 n-1 个指向孩子，n+1 个为空（线索化的由来）。
 *
 * ───────────────── 二、四种遍历（核心） ─────────────────
 *  遍历 = 按某种规则“访问”每个结点一次。均以“左子树先于右子树”为序，区别在“根”何时访问：
 *    先序（根左右 DLR）：先访问根，再左，再右；  递归：visit(T); Pre(L); Pre(R);
 *    中序（左根右 LDR）：先左，再根，再右；      递归：In(L); visit(T); In(R);
 *    后序（左右根 LRD）：先左，再右，再根；      递归：Post(L); Post(R); visit(T);
 *    层序：从根起“逐层、每层从左到右”访问，借助队列实现（非递归）。
 *
 * ───────────────── 三、非递归遍历（栈实现） ─────────────────
 *  递归本质是用系统栈；非递归需自己用栈模拟。
 *  非递归先序：栈保存“待访问的右子树根”。流程：
 *      沿最左链一路访问并压栈右孩子，到底后弹栈，转向其右子树继续。
 *  非递归中序：栈保存“路过但未访问的根”。流程：
 *      一路把左孩子压栈，到底后弹栈访问，再转向右子树（同样先压左链）。
 *  非递归后序较复杂（需记录“是否刚从右子树返回”），本文件按题目要求只演示先序与中序；
 *  后序的非递归写法见 6.4_二叉树基本操作.c 的 PostOrderNonRec。
 *
 * ───────────────── 四、复杂度与适用 ─────────────────
 *  四种遍历时间均为 O(n)（每个结点访问一次），空间：递归 O(h)（h 为树高），
 *  层序/非递归用队列或栈，辅助空间 O(n) 或 O(h)。遍历是二叉树所有算法的基础（建树、
 *  求深度、复制、线索化等都依赖它），必考。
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
#define TRUE   1
#define FALSE  0
typedef int   Status;
typedef char  TElemType;     /* 本例用字符作结点值 */

/* 二叉链表结点 */
typedef struct BiTNode
{
    TElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

/* ---------- 构造示例树（手动建，避免交互输入） ----------
 *         A
 *        / \
 *       B   C
 *      / \   \
 *     D   E   F
 */
BiTree CreateSampleTree(void)
{
    BiTNode *A = (BiTNode *)malloc(sizeof(BiTNode)); A->data = 'A';
    BiTNode *B = (BiTNode *)malloc(sizeof(BiTNode)); B->data = 'B';
    BiTNode *C = (BiTNode *)malloc(sizeof(BiTNode)); C->data = 'C';
    BiTNode *D = (BiTNode *)malloc(sizeof(BiTNode)); D->data = 'D';
    BiTNode *E = (BiTNode *)malloc(sizeof(BiTNode)); E->data = 'E';
    BiTNode *F = (BiTNode *)malloc(sizeof(BiTNode)); F->data = 'F';
    A->lchild = B; A->rchild = C;
    B->lchild = D; B->rchild = E;
    C->lchild = NULL; C->rchild = F;
    D->lchild = D->rchild = NULL;
    E->lchild = E->rchild = NULL;
    F->lchild = F->rchild = NULL;
    return A;
}

/* 释放整棵树：后序释放（先孩子后根），避免悬空指针 */
void DestroyTree(BiTree T)
{
    if (!T) return;
    DestroyTree(T->lchild);
    DestroyTree(T->rchild);
    free(T);
}

/* ============ 递归遍历 ============ */
/* 先序遍历（DLR）：先访问根，再递归左子树，最后递归右子树 */
void PreOrder(BiTree T)
{
    if (!T) return;              /* 空树直接返回（递归终止条件） */
    printf("%c ", T->data);      /* 访问根（D） */
    PreOrder(T->lchild);         /* 遍历左子树（L） */
    PreOrder(T->rchild);         /* 遍历右子树（R） */
}

/* 中序遍历（LDR）：先递归左子树，再访问根，最后递归右子树 */
void InOrder(BiTree T)
{
    if (!T) return;
    InOrder(T->lchild);          /* 遍历左子树（L） */
    printf("%c ", T->data);      /* 访问根（D） */
    InOrder(T->rchild);          /* 遍历右子树（R） */
}

/* 后序遍历（LRD）：先递归左子树，再递归右子树，最后访问根 */
void PostOrder(BiTree T)
{
    if (!T) return;
    PostOrder(T->lchild);       /* 遍历左子树（L） */
    PostOrder(T->rchild);        /* 遍历右子树（R） */
    printf("%c ", T->data);      /* 访问根（D） */
}

/* ============ 层序遍历（队列，非递归） ============
 * 用数组模拟环形队列：根先入队；每次出队一个结点并访问，
 * 再把它的左右孩子依次入队，保证"逐层、每层从左到右"。 */
#define QMAX 100
static BiTree qbuf[QMAX];
void LevelOrder(BiTree T)
{
    if (!T) return;
    int front = 0, rear = 0;
    qbuf[rear++] = T;                 /* 根入队 */
    while (front < rear) {
        BiTree p = qbuf[front++];     /* 队首出队 */
        printf("%c ", p->data);       /* 访问该结点 */
        if (p->lchild) qbuf[rear++] = p->lchild;  /* 左孩子入队 */
        if (p->rchild) qbuf[rear++] = p->rchild;  /* 右孩子入队 */
    }
}

/* ============ 非递归先序（栈） ============
 * 栈中保存"待访问的右子树根"。沿最左链一路访问根、把右孩子压栈、向左推进；
 * 到底后弹栈，转向其右子树继续。 */
#define SMAX 100
static BiTree sbuf[SMAX];
void PreOrderNonRec(BiTree T)
{
    int top = 0;
    BiTree p = T;
    while (p || top > 0) {
        while (p) {                  /* 沿最左链：访问根、压右孩子、向左 */
            printf("%c ", p->data);
            if (p->rchild) sbuf[top++] = p->rchild;
            p = p->lchild;
        }
        if (top > 0) p = sbuf[--top];  /* 弹栈，转向右子树 */
    }
}

/* ============ 非递归中序（栈） ============
 * 栈中保存"路过但未访问的根"。一路把左孩子压栈；到底后弹栈访问，
 * 再转向其右子树（进入右子树同样先压左链）。 */
void InOrderNonRec(BiTree T)
{
    int top = 0;
    BiTree p = T;
    while (p || top > 0) {
        while (p) {                  /* 一路把左孩子压栈 */
            sbuf[top++] = p;
            p = p->lchild;
        }
        p = sbuf[--top];             /* 弹栈并访问 */
        printf("%c ", p->data);
        p = p->rchild;               /* 转向右子树 */
    }
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    BiTree T = CreateSampleTree();

    printf("示例二叉树（A(B(D,E),C(,F))）：\n");
    printf("递归先序："); PreOrder(T);      printf("\n");
    printf("递归中序："); InOrder(T);       printf("\n");
    printf("递归后序："); PostOrder(T);     printf("\n");
    printf("层序    ："); LevelOrder(T);    printf("\n");
    printf("非递归先序："); PreOrderNonRec(T); printf("\n");
    printf("非递归中序："); InOrderNonRec(T);  printf("\n");

    DestroyTree(T);
    return 0;
}
