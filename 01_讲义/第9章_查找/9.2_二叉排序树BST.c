/*
 * ============================================================================
 * 第9章 查找 —— 9.2 二叉排序树（BST，Binary Search Tree）
 * 对应教材：9.3 动态查找表 / 9.3.1 二叉排序树 和 二叉平衡树
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、二叉排序树是什么
 *    一棵二叉树，满足：左子树所有结点关键字 < 根；右子树所有结点关键字 > 根；
 *    左右子树也分别是 BST。中序遍历 BST 得到“关键字递增”的有序序列（核心性质）。
 *
 * 二、基本操作
 *   (1) SearchBST：从根出发，key<当前则走左、key>当前则走右，找到或遇空为止。
 *   (2) InsertBST：先 Search，若不存在则挂在“查找路径最后一个空位”上。
 *       不插入重复关键字（保持定义）。
 *   (3) DeleteBST（最复杂）：
 *        · 删叶子结点 → 直接删（父指针置空）。
 *        · 删单支结点 → 用其唯一子树替换自身。
 *        · 删双支结点 → 用“中序前驱”（左子树最右/最大结点）或“中序后继”覆盖，
 *          再把前驱/后继原位置删除（它至多一个子树，退化成前两种情况）。
 *
 * 三、性能
 *    最好/平均 ASL = O(log2 n)（接近平衡树）；最坏退化为单支链表 ASL = O(n)。
 *
 * 四、适用场景
 *    需要“边查边动态增删”且希望中序有序时，用 BST；若要求稳定 O(log n)，
 *    改用 AVL / 红黑树（见 9.3）。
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

/* 二叉排序树结点 */
typedef struct BSTNode {
    KeyType key;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BSTree;

/* ---------- SearchBST ----------
 * 在 T 中找 key；f 为当前结点双亲（递归初 NULL），结果 *p 指向命中结点或最后访问结点。
 * 返回 TRUE 找到 / FALSE 未找到。
 */
Status SearchBST(BSTree T, KeyType key, BSTree f, BSTree *p)
{
    if (!T) { *p = f; return FALSE; }                 /* 空 → 未找到 */
    if (key == T->key) { *p = T; return TRUE; }
    else if (key < T->key)  return SearchBST(T->lchild, key, T, p);
    else                    return SearchBST(T->rchild, key, T, p);
}

/* ---------- InsertBST ----------
 * 若 key 不存在则插入（成为新叶子）。返回 TRUE 插入成功 / FALSE 已存在。
 */
Status InsertBST(BSTree *T, KeyType key)
{
    BSTree p, s;
    if (!SearchBST(*T, key, NULL, &p)) {              /* 不存在才插入 */
        s = (BSTree)malloc(sizeof(BSTNode));
        s->key = key; s->lchild = s->rchild = NULL;
        if (!*T) *T = s;                              /* 空树 */
        else if (key < p->key) p->lchild = s;         /* 挂为左孩子 */
        else                   p->rchild = s;         /* 挂为右孩子 */
        return TRUE;
    }
    return FALSE;                                     /* 已存在 */
}

/* ---------- Delete（内部）：删除 *p 指向的结点，p 为父指针的地址 ---------- */
Status Delete(BSTree *p)
{
    BSTree q, s;
    if (!(*p)->lchild) {                              /* 左子树空 → 右子树接上 */
        q = *p; *p = (*p)->rchild; free(q);
    }
    else if (!(*p)->rchild) {                        /* 右子树空 → 左子树接上 */
        q = *p; *p = (*p)->lchild; free(q);
    }
    else {                                           /* 左右均不空：用中序前驱替代 */
        q = *p; s = (*p)->lchild;                    /* 找左子树“最右(最大)”结点 s */
        while (s->rchild) { q = s; s = s->rchild; }
        (*p)->key = s->key;                          /* 用前驱值覆盖 */
        if (q != *p) q->rchild = s->lchild;          /* 前驱有左子树，接到 q 右 */
        else         q->lchild = s->lchild;          /* 前驱就是 *p 左孩子 */
        free(s);
    }
    return TRUE;
}

/* ---------- DeleteBST（外部）：删除关键字 key ---------- */
Status DeleteBST(BSTree *T, KeyType key)
{
    if (!*T) return FALSE;                           /* 空树或不存在 */
    if (key == (*T)->key)       return Delete(T);
    else if (key < (*T)->key)   return DeleteBST(&(*T)->lchild, key);
    else                        return DeleteBST(&(*T)->rchild, key);
}

/* ---------- 中序遍历（应得到递增序列） ---------- */
void InOrder(BSTree T)
{
    if (T) { InOrder(T->lchild); printf("%d ", T->key); InOrder(T->rchild); }
}

/* ---------- 销毁，避免内存泄漏 ---------- */
void DestroyBST(BSTree T)
{
    if (T) { DestroyBST(T->lchild); DestroyBST(T->rchild); free(T); }
}

/* ==================================================================
 * 以下为 2026-11-24 课堂投影（第 90 / 42 / 46 页）的配套验算
 * 讲义里出现的每个数字都由这里打印，改代码后要同步改讲义
 * ================================================================== */

/* ---------- 打印每个结点的层号（中序，层号从 1 起） ----------
 * 用途：BST 里“比较次数 = 结点层号”，层号一出来 ASL 就能手算核对
 */
void PrintLevels(BSTree T, int depth)
{
    if (!T) return;
    PrintLevels(T->lchild, depth + 1);
    printf("%d层%d ", T->key, depth);
    PrintLevels(T->rchild, depth + 1);
}

/* ---------- 查找并打印比较路径与次数，返回比较次数 ----------
 * key：待查关键字；沿途每比一个结点 cnt 加 1，这个数正是命中结点的层号
 */
int SearchTrace(BSTree T, KeyType key)
{
    int cnt = 0;
    printf("  查 %-3d 路径：", key);
    while (T) {
        if (cnt) printf(" → ");
        cnt++;
        printf("%d", T->key);
        if (key == T->key) {
            printf("    命中，共 %d 次\n", cnt);
            return cnt;
        }
        T = (key < T->key) ? T->lchild : T->rchild;
    }
    printf("    失败，共 %d 次\n", cnt);
    return cnt;
}

/* ---------- 统计 ASL 的分子与分母：层号之和 / 结点个数 ----------
 * depth 传 1；*sum 累加层号，*n 累加结点数，比值即 ASL
 */
void CalcASL(BSTree T, int depth, int *sum, int *n)
{
    if (!T) return;
    *sum += depth;
    (*n)++;
    CalcASL(T->lchild, depth + 1, sum, n);
    CalcASL(T->rchild, depth + 1, sum, n);
}

/* ---------- 判断两棵 BST 是否同形（关键字与结构都相同） ---------- */
int SameShape(BSTree a, BSTree b)
{
    if (!a && !b) return 1;
    if (!a || !b) return 0;
    return a->key == b->key
        && SameShape(a->lchild, b->lchild)
        && SameShape(a->rchild, b->rchild);
}

/* ---------- 课堂第 90 页：在同一棵树上查 50 / 35 / 90 ---------- */
void DemoFind(void)
{
    BSTree T = NULL;
    int seq[] = {50, 30, 20, 40, 35, 32, 80, 90, 85, 88};
    int n = (int)(sizeof(seq) / sizeof(seq[0]));
    int i, sum = 0, cnt = 0;

    printf("\n【课堂第 90 页】BST 查找：小走左、大走右，比较次数 = 层号\n");
    printf("  建树序列：");
    for (i = 0; i < n; i++) { printf("%d ", seq[i]); InsertBST(&T, seq[i]); }
    printf("\n  中序：");
    InOrder(T);
    printf("\n  各结点层号（中序）：");
    PrintLevels(T, 1);
    printf("\n");

    SearchTrace(T, 50);
    SearchTrace(T, 35);
    SearchTrace(T, 90);

    CalcASL(T, 1, &sum, &cnt);
    printf("  层号和 %d ÷ 结点数 %d → ASL = %.2f\n", sum, cnt, (double)sum / cnt);

    DestroyBST(T);
}

/* ---------- 课堂第 42 页：逐点插入建树，每步打一次中序 ---------- */
void DemoBuild(void)
{
    BSTree T = NULL;
    int step[] = {30, 20, 40, 10, 25, 45};
    int n = (int)(sizeof(step) / sizeof(step[0]));
    int i;

    printf("\n【课堂第 42 页】建树六步（新点总落在查找失败的那个空指针上）\n");
    for (i = 0; i < n; i++) {
        InsertBST(&T, step[i]);
        printf("  插入 %-2d 后中序：", step[i]);
        InOrder(T);
        printf("\n");
    }
    DestroyBST(T);
}

/* ---------- 课堂第 42 页补充：换序是否得到同一棵树 ---------- */
void DemoOrder(void)
{
    int a[] = {30, 20, 40, 10, 25, 45};
    int b[] = {30, 40, 45, 20, 10, 25};
    int c[] = {45, 30, 20, 10, 25, 40};
    int *sets[3];
    const char *tag[3] = {"a", "b", "c"};
    BSTree t[3] = {NULL, NULL, NULL};
    int i, j, sum, cnt;

    sets[0] = a; sets[1] = b; sets[2] = c;

    printf("\n【课堂第 42 页】三种插入次序的对比\n");
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 6; i++) InsertBST(&t[j], sets[j][i]);
        sum = 0; cnt = 0;
        CalcASL(t[j], 1, &sum, &cnt);
        printf("  次序（%s）：", tag[j]);
        for (i = 0; i < 6; i++) printf("%d ", sets[j][i]);
        printf("│ 层号和 %d ÷ %d → ASL = %.2f", sum, cnt, (double)sum / cnt);
        if (j > 0) printf("，与 a 同形：%s", SameShape(t[0], t[j]) ? "是" : "否");
        printf("\n");
    }
    for (j = 0; j < 3; j++) DestroyBST(t[j]);
}

/* ---------- 课堂第 46 页：同 n 不同树形，ASL 差多少 ---------- */
void DemoASL(void)
{
    int s1[] = {1, 2, 3, 4, 5};
    int s2[] = {3, 1, 2, 5, 4};
    int *sets[2];
    const char *tag[2] = {"1,2,3,4,5（有序 → 右斜单支树）", "3,1,2,5,4（较平衡）"};
    BSTree t[2] = {NULL, NULL};
    int i, j, sum, cnt;

    sets[0] = s1; sets[1] = s2;

    printf("\n【课堂第 46 页】同 5 个关键字、不同插入次序的 ASL\n");
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) InsertBST(&t[j], sets[j][i]);
        printf("  %s\n    层号：", tag[j]);
        PrintLevels(t[j], 1);
        sum = 0; cnt = 0;
        CalcASL(t[j], 1, &sum, &cnt);
        printf("\n    ASL = %d / %d = %.2f\n", sum, cnt, (double)sum / cnt);
    }
    for (j = 0; j < 2; j++) DestroyBST(t[j]);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    BSTree T = NULL;
    int data[] = {50, 30, 80, 20, 40, 90, 35, 85, 10, 60};
    int n = (int)(sizeof(data) / sizeof(data[0]));

    printf("插入序列：");
    for (int i = 0; i < n; i++) { printf("%d ", data[i]); InsertBST(&T, data[i]); }
    printf("\n");

    printf("中序遍历（应为递增有序）：");
    InOrder(T);
    printf("\n");

    int key = 40;
    printf("查找 %d：%s\n", key, SearchBST(T, key, NULL, &(BSTree){0}) ? "找到" : "未找到");

    printf("删除叶子/单支/双支结点演示：\n");
    DeleteBST(&T, 10);   /* 叶子 */
    printf("  删叶子 10  后中序："); InOrder(T); printf("\n");
    DeleteBST(&T, 20);   /* 单支(只有右孩子40) */
    printf("  删单支 20  后中序："); InOrder(T); printf("\n");
    DeleteBST(&T, 30);   /* 双支(用中序前驱20已删，此时左子树为40->35...) */
    printf("  删双支 30  后中序："); InOrder(T); printf("\n");

    DestroyBST(T);

    /* 课堂补充的三组验算 */
    DemoFind();
    DemoBuild();
    DemoOrder();
    DemoASL();

    return 0;
}
