/*
 * ============================================================================
 * 第9章 查找 —— 9.3 平衡二叉树（AVL，Adelson-Velsky & Landis）
 * 对应教材：9.3.2 平衡二叉树（AVL 树）
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、AVL 是什么
 *    一种“高度平衡”的二叉排序树：每个结点的【平衡因子 bf = 左子树高 - 右子树高】
 *    必须 ∈ {-1, 0, +1}。任一结点的 bf 超界即失衡，必须旋转调整回平衡。
 *    性质：树高 h = O(log2 n)，查找/插入/删除均 O(log2 n)（稳定的动态查找）。
 *
 * 二、四种失衡与旋转
 *    记新插结点位于某子树“外侧/内侧”，失衡结点 *T：
 *    (1) LL 型（左孩子的左子树过高）→ 对 *T 做“右旋”R_Rotate。
 *    (2) RR 型（右孩子的右子树过高）→ 对 *T 做“左旋”L_Rotate。
 *    (3) LR 型（左孩子的右子树过高）→ 先对左孩子左旋，再对 *T 右旋。
 *    (4) RL 型（右孩子的左子树过高）→ 先对右孩子右旋，再对 *T 左旋。
 *    旋转后需“修正相关结点 bf”，使恢复 balanced。
 *
 * 三、插入流程（InsertAVL）
 *    1) 递归找到插入位置，新结点 bf=0；
 *    2) 回溯过程用 taller 标记“该子树是否长高”；
 *    3) 若 *T 原 bf=0 → 变为 ±1 且 taller=TRUE（更不平衡但仍合法）；
 *       若 *T 原 bf 与插入方向一致（如原左高又插左）→ 失衡，调用平衡函数并 taller=FALSE。
 *
 * 四、中序遍历仍为递增（仍是 BST），故 AVL 在保持有序的同时把查找复杂度锁死在 O(log n)。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
typedef int   Status;
typedef int   KeyType;

typedef struct AVLNode {
    KeyType key;
    int     bf;                 /* 平衡因子 ∈ {-1,0,1} */
    struct AVLNode *lchild, *rchild;
} AVLNode, *AVLTree;

/* ---------- 右旋（LL 型） ---------- */
void R_Rotate(AVLTree *p)
{
    AVLTree lc = (*p)->lchild;
    (*p)->lchild = lc->rchild;
    lc->rchild = *p;
    *p = lc;
}

/* ---------- 左旋（RR 型） ---------- */
void L_Rotate(AVLTree *p)
{
    AVLTree rc = (*p)->rchild;
    (*p)->rchild = rc->lchild;
    rc->lchild = *p;
    *p = rc;
}

/* ---------- 左平衡（*T 的左子树偏高：处理 LL / LR） ---------- */
void LeftBalance(AVLTree *T)
{
    AVLTree lc = (*T)->lchild;
    switch (lc->bf) {
    case 1:                               /* LL：直接对 *T 右旋 */
        (*T)->bf = lc->bf = 0;
        R_Rotate(T);
        break;
    case -1:                             /* LR：先左后右 */
        {
            AVLTree rd = lc->rchild;
            switch (rd->bf) {
            case 1:  (*T)->bf = -1; lc->bf = 0;  break;
            case 0:  (*T)->bf = lc->bf = 0;       break;
            case -1: (*T)->bf = 0;  lc->bf = 1;   break;
            }
            rd->bf = 0;
            L_Rotate(&(*T)->lchild);     /* 左孩子先左旋 */
            R_Rotate(T);                 /* *T 再右旋 */
        }
        break;
    }
}

/* ---------- 右平衡（*T 的右子树偏高：处理 RL / RR） ---------- */
void RightBalance(AVLTree *T)
{
    AVLTree rc = (*T)->rchild;
    switch (rc->bf) {
    case -1:                             /* RR：直接对 *T 左旋 */
        (*T)->bf = rc->bf = 0;
        L_Rotate(T);
        break;
    case 1:                              /* RL：先右后左 */
        {
            AVLTree ld = rc->lchild;
            switch (ld->bf) {
            case 1:  (*T)->bf = 0;  rc->bf = -1;  break;
            case 0:  (*T)->bf = rc->bf = 0;       break;
            case -1: (*T)->bf = 1;  rc->bf = 0;   break;
            }
            ld->bf = 0;
            R_Rotate(&(*T)->rchild);     /* 右孩子先右旋 */
            L_Rotate(T);                 /* *T 再左旋 */
        }
        break;
    }
}

/* ---------- InsertAVL ----------
 * 在 *T 中插入 key；taller 带回“该子树是否长高”。
 * 返回 TRUE 插入成功 / FALSE 重复。
 */
Status InsertAVL(AVLTree *T, KeyType key, int *taller)
{
    if (!*T) {                                          /* 到达插入点 */
        *T = (AVLTree)malloc(sizeof(AVLNode));
        (*T)->key = key; (*T)->lchild = (*T)->rchild = NULL; (*T)->bf = 0;
        *taller = TRUE;
        return TRUE;
    }
    if (key == (*T)->key) { *taller = FALSE; return FALSE; }   /* 重复不插 */

    if (key < (*T)->key) {
        if (!InsertAVL(&(*T)->lchild, key, taller)) return FALSE;
        if (*taller) {                                   /* 插在左子树 */
            switch ((*T)->bf) {
            case -1: (*T)->bf = 0;  *taller = FALSE; break; /* 原右高→平衡 */
            case  0: (*T)->bf = 1;  *taller = TRUE;  break; /* 原平衡→左高 */
            case  1: LeftBalance(T); *taller = FALSE; break; /* 失衡→调整 */
            }
        }
    } else {
        if (!InsertAVL(&(*T)->rchild, key, taller)) return FALSE;
        if (*taller) {                                   /* 插在右子树 */
            switch ((*T)->bf) {
            case  1: (*T)->bf = 0;  *taller = FALSE; break; /* 原左高→平衡 */
            case  0: (*T)->bf = -1; *taller = TRUE;  break; /* 原平衡→右高 */
            case -1: RightBalance(T); *taller = FALSE; break; /* 失衡→调整 */
            }
        }
    }
    return TRUE;
}

/* ---------- 中序遍历 ---------- */
void InOrder(AVLTree T)
{
    if (T) { InOrder(T->lchild); printf("%d(bf=%d) ", T->key, T->bf); InOrder(T->rchild); }
}

/* ---------- 销毁 ---------- */
void DestroyAVL(AVLTree T)
{
    if (T) { DestroyAVL(T->lchild); DestroyAVL(T->rchild); free(T); }
}

/* ==================================================================
 * 以下为 2026-11-24 课堂投影（课件 9.2.2）的配套验算
 * 讲义里出现的每棵树、每个 bf 都由这里打印，改代码后要同步改讲义
 * ================================================================== */

/* ---------- 返回树高，空树记 0 ---------- */
int TreeHeight(AVLTree T)
{
    int lh, rh;
    if (!T) return 0;
    lh = TreeHeight(T->lchild);
    rh = TreeHeight(T->rchild);
    return 1 + (lh > rh ? lh : rh);
}

/* ---------- 后序重算每个结点的 bf，顺便检查是否失衡 ----------
 * depth 只用于缩进；*bad 累计失衡点个数；返回该子树高度
 * 必须自底向上算：先有左右子树高度，才谈得上本结点的 bf
 */
int CheckBalance(AVLTree T, int depth, int *bad)
{
    int lh, rh;
    if (!T) return 0;
    lh = CheckBalance(T->lchild, depth + 1, bad);
    rh = CheckBalance(T->rchild, depth + 1, bad);
    T->bf = lh - rh;
    printf("    %*s%-3d 左高%d 右高%d → bf=%+d%s\n",
           (depth - 1) * 2, "", T->key, lh, rh, T->bf,
           (T->bf > 1 || T->bf < -1) ? "  ← 失衡" : "");
    if (T->bf > 1 || T->bf < -1) (*bad)++;
    return 1 + (lh > rh ? lh : rh);
}

/* ---------- 只按 BST 规则插入、不做任何旋转 ----------
 * 目的：先搭出一棵真正失衡的树，才能手动演示“旋转前后”的差别
 */
void InsertRaw(AVLTree *T, KeyType key)
{
    if (!*T) {
        *T = (AVLTree)malloc(sizeof(AVLNode));
        if (!*T) { printf("内存分配失败\n"); exit(1); }
        (*T)->key  = key;
        (*T)->bf   = 0;
        (*T)->lchild = (*T)->rchild = NULL;
        return;
    }
    if (key < (*T)->key)      InsertRaw(&(*T)->lchild, key);
    else if (key > (*T)->key) InsertRaw(&(*T)->rchild, key);
}

/* ---------- 检查一棵树并打印结论，返回失衡点个数 ---------- */
int ReportTree(AVLTree T, const char *name)
{
    int bad = 0;
    printf("  %s\n", name);
    CheckBalance(T, 1, &bad);
    printf("    → 失衡点 %d 个，树高 %d；中序：", bad, TreeHeight(T));
    InOrder(T);
    printf("\n");
    return bad;
}

/* ---------- 课堂练一练：四棵无关键字示例树，用序列造出同样形状 ---------- */
void DemoJudge(void)
{
    int s1[] = {4, 2, 1, 6};                  /* 4(2(1), 6)               */
    int s2[] = {5, 2, 1, 8, 6, 9, 10};        /* 5(2(1), 8(6, 9(,10)))    */
    int s3[] = {10, 5, 2, 7, 8, 12};          /* 10(5(2, 7(8,)), 12)      */
    int s4[] = {10, 5, 2, 8, 15, 20, 18};     /* 10(5(2,8), 15(,20(18)))  */
    int *sets[4];
    int len[4];
    int i, j, bad;
    AVLTree T;

    sets[0] = s1; sets[1] = s2; sets[2] = s3; sets[3] = s4;
    len[0] = 4;   len[1] = 7;   len[2] = 6;   len[3] = 7;

    printf("\n【课堂练一练】四棵示例树：逐点算 bf，|bf| 一超过 1 就失衡\n");
    for (j = 0; j < 4; j++) {
        T = NULL;
        for (i = 0; i < len[j]; i++) InsertRaw(&T, sets[j][i]);
        bad = 0;
        printf("  第 %d 棵：\n", j + 1);
        CheckBalance(T, 1, &bad);
        printf("    → 树高 %d，失衡点 %d 个 → %s\n\n",
               TreeHeight(T), bad, bad ? "不平衡" : "平衡");
        DestroyAVL(T);
    }
}

/* ---------- 四种旋转的实演：先搭失衡树，再按讲义顺序转 ---------- */
void DemoRotate(void)
{
    int ll[] = {50, 30, 20, 40, 60, 10};
    int rr[] = {50, 40, 70, 60, 80, 90};
    int lr[] = {50, 30, 20, 40, 70, 35, 45};
    int rl[] = {50, 30, 70, 80, 60, 55, 65};
    AVLTree T;
    int i;

    /* LL：50 左重两层，对 50 右旋，30 上位 */
    T = NULL;
    for (i = 0; i < 6; i++) InsertRaw(&T, ll[i]);
    printf("\n【LL 型】序列 50,30,20,40,60,10\n");
    ReportTree(T, "旋转前：");
    R_Rotate(&T);
    ReportTree(T, "对 50 顺时针（右）旋一次后：30 上位，40 改挂 50 的左子树");
    DestroyAVL(T);

    /* RR：50 右重两层，对 50 左旋，70 上位 */
    T = NULL;
    for (i = 0; i < 6; i++) InsertRaw(&T, rr[i]);
    printf("\n【RR 型】序列 50,40,70,60,80,90\n");
    ReportTree(T, "旋转前：");
    L_Rotate(&T);
    ReportTree(T, "对 50 逆时针（左）旋一次后：70 上位，60 改挂 50 的右子树");
    DestroyAVL(T);

    /* LR：先对 30 左旋掰成 LL，再对 50 右旋 */
    T = NULL;
    for (i = 0; i < 7; i++) InsertRaw(&T, lr[i]);
    printf("\n【LR 型】序列 50,30,20,40,70,35,45\n");
    ReportTree(T, "旋转前：50 左重两层，而左孩子 30 却是右重");
    L_Rotate(&T->lchild);
    ReportTree(T, "① 对 30 逆时针（左）旋后：40 顶到 50 的左孩子位，A-C-B 成 LL 型");
    R_Rotate(&T);
    ReportTree(T, "② 对 50 顺时针（右）旋后：40 上位");
    DestroyAVL(T);

    /* RL：先对 70 右旋掰成 RR，再对 50 左旋 */
    T = NULL;
    for (i = 0; i < 7; i++) InsertRaw(&T, rl[i]);
    printf("\n【RL 型】序列 50,30,70,80,60,55,65\n");
    ReportTree(T, "旋转前：50 右重两层，而右孩子 70 却是左重");
    R_Rotate(&T->rchild);
    ReportTree(T, "① 对 70 顺时针（右）旋后：60 顶到 50 的右孩子位，A-C-B 成 RR 型");
    L_Rotate(&T);
    ReportTree(T, "② 对 50 逆时针（左）旋后：60 上位");
    DestroyAVL(T);
}

/* ---------- 后序重算每个结点的 bf，返回树高（打印前调用） ---------- */
int FixBF(AVLTree T)
{
    int lh, rh;
    if (!T) return 0;
    lh = FixBF(T->lchild);
    rh = FixBF(T->rchild);
    T->bf = lh - rh;
    return 1 + (lh > rh ? lh : rh);
}

/* ---------- 缩进打印树形，每行带 bf ---------- */
void PrintAVL(AVLTree T, int depth)
{
    if (!T) return;
    for (int i = 0; i < depth; i++) printf("    ");
    printf("%d(bf=%+d)\n", T->key, T->bf);
    PrintAVL(T->lchild, depth + 1);
    PrintAVL(T->rchild, depth + 1);
}

/* ---------- 全树是否处处平衡 ---------- */
int AllBalanced(AVLTree T)
{
    if (!T) return 1;
    if (T->bf > 1 || T->bf < -1) return 0;
    return AllBalanced(T->lchild) && AllBalanced(T->rchild);
}

/* ---------- 插入一个关键字并打一份快照 ---------- */
static void StepInsert(AVLTree *T, KeyType k, int *taller)
{
    InsertAVL(T, k, taller);
    FixBF(*T);
    printf("  插入 %-3d 后：\n", k);
    PrintAVL(*T, 2);
    printf("    → %s，树高 %d\n", AllBalanced(*T) ? "平衡" : "★ 失衡", TreeHeight(*T));
}

/* ---------- 课件第 55 页：依次插入 5,4,2,8,6,9 ---------- */
void DemoSlide55(void)
{
    int s[] = {5, 4, 2, 8, 6, 9};
    AVLTree T = NULL;
    int taller = 0, i;

    printf("\n【课件第 55 页】依次插入 5,4,2,8,6,9：中途两次旋转，最终 6 为根\n");
    for (i = 0; i < 6; i++) StepInsert(&T, s[i], &taller);
    DestroyAVL(T);
}

/* ---------- 课件第 55 页思考题：依次插入 37,24,16,100,116,28,108 ---------- */
void DemoThinking(void)
{
    int s[] = {37, 24, 16, 100, 116, 28, 108};
    AVLTree T = NULL;
    int taller = 0, i;

    printf("\n【课件第 55 页·思考】依次插入 37,24,16,100,116,28,108\n");
    printf("  要求每次插入后仍保持平衡\n");
    for (i = 0; i < 7; i++) StepInsert(&T, s[i], &taller);
    printf("  中序（应递增）：");
    InOrder(T);
    printf("\n");
    DestroyAVL(T);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    AVLTree T = NULL;
    int taller;

    /* 演示 LL：依次插入 30,20,10 触发对根右旋 */
    printf("【LL 旋转】插入 30,20,10：\n");
    int ll[] = {30, 20, 10};
    for (int i = 0; i < 3; i++) { InsertAVL(&T, ll[i], &taller); }
    printf("  中序："); InOrder(T); printf("\n");
    DestroyAVL(T); T = NULL;

    /* 演示 RR：依次插入 10,20,30 触发对根左旋 */
    printf("【RR 旋转】插入 10,20,30：\n");
    int rr[] = {10, 20, 30};
    for (int i = 0; i < 3; i++) { InsertAVL(&T, rr[i], &taller); }
    printf("  中序："); InOrder(T); printf("\n");
    DestroyAVL(T); T = NULL;

    /* 演示 LR：插入 30,10,20 触发 LR */
    printf("【LR 旋转】插入 30,10,20：\n");
    int lr[] = {30, 10, 20};
    for (int i = 0; i < 3; i++) { InsertAVL(&T, lr[i], &taller); }
    printf("  中序："); InOrder(T); printf("\n");
    DestroyAVL(T); T = NULL;

    /* 演示 RL：插入 10,30,20 触发 RL */
    printf("【RL 旋转】插入 10,30,20：\n");
    int rl[] = {10, 30, 20};
    for (int i = 0; i < 3; i++) { InsertAVL(&T, rl[i], &taller); }
    printf("  中序："); InOrder(T); printf("\n");
    DestroyAVL(T); T = NULL;

    /* 综合插入，验证始终平衡、中序有序 */
    printf("【综合】插入 50,30,80,20,40,90,35,85,10,60：\n");
    int data[] = {50, 30, 80, 20, 40, 90, 35, 85, 10, 60};
    for (int i = 0; i < 10; i++) { InsertAVL(&T, data[i], &taller); }
    printf("  中序（应递增且各结点的 bf∈{-1,0,1}）：");
    InOrder(T); printf("\n");

    DestroyAVL(T);

    /* 课堂补充：四棵判平衡树 + 四种旋转逐步实演 */
    DemoJudge();
    DemoRotate();

    /* 课件第 55 页：完整插入演示与思考题 */
    DemoSlide55();
    DemoThinking();

    return 0;
}
