/*
 * ============================================================================
 * 第9章 查找 —— 9.5 B 树与 B+ 树（课件编号 9.2.4）
 * 对应教材：9.2.4 B 树和 B+ 树
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、B-树的定义（m 阶）
 *    或为空树，或为满足下列特性的 m 叉树：
 *      (1) 每个结点至多有 m 棵子树；
 *      (2) 若根结点不是叶子，则至少有 2 棵子树；
 *      (3) 所有非终端结点含信息 (n, A0, k1, A1, k2, ..., kn, An)，
 *          其中 ki 为关键字且 ki < ki+1，Ai 为指向子树根的指针，
 *          Ai-1 所指子树的关键字全小于 ki，Ai 所指的全大于 ki；
 *      (4) 关键字个数 n 满足 ⌈m/2⌉-1 ≤ n ≤ m-1（非根非叶结点），
 *          n+1 即子树个数。
 *    推论：3 阶 B 树每个结点 1~2 个关键字、2~3 棵子树，是最常见的小阶情形。
 *
 * 二、插入
 *    1) 沿查找路径下到叶子层，把关键字插进该叶子（保持有序）；
 *    2) 若该结点关键字数变成 m（超过上限 m-1），把它"分裂"：
 *       中间第 ⌈m/2⌉ 个关键字上移到父结点，左右两半各自成结点；
 *    3) 父结点可能因此也溢出，继续向上分裂；若根溢出，则新建根，
 *       树高加一——这是 B 树唯一长高的方式。
 *
 * 三、与二叉排序树的区别
 *    BST/AVL 一个结点存一个关键字、两个孩子；B 树一个结点存多个关键字、
 *    多棵子树，结点"矮胖"，同样的关键字总数下树高远小于二叉树，
 *    磁盘 I/O 次数少，因此是文件索引与数据库索引的基础结构。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif

#define M        3                      /* 阶数：最多 M 棵子树 */
#define MAXKEY   (M - 1)                /* 关键字上限 m-1 */
#define MINKEY   ((M + 1) / 2 - 1)      /* 非根非叶下限 ⌈m/2⌉-1 */

/* 结点：key[1..n] 存关键字，child[0..n] 存 n+1 棵子树（1 起下标，与教材对齐） */
typedef struct BTNode {
    int n;
    int key[M + 1];
    struct BTNode *child[M + 2];
} BTNode, *BTree;

/* ---------- 新建空结点（calloc 保证孩子指针全为 NULL） ---------- */
static BTree NewNode(void)
{
    BTree p = (BTree)calloc(1, sizeof(BTNode));
    if (!p) { printf("内存分配失败\n"); exit(1); }
    return p;
}

/* ---------- 造一个只填了关键字的结点（演示建树用） ---------- */
static BTree MakeNode(int n, const int *keys)
{
    BTree p = NewNode();
    p->n = n;
    for (int i = 1; i <= n; i++) p->key[i] = keys[i - 1];
    return p;
}

/* ---------- 在结点内定位：返回最后一个满足 key[i] < k 的 i ----------
 * 返回值就是下一步该下探的子树下标，也是 k 应插入位置的前一格。
 */
static int PosOf(BTree p, int k)
{
    int i = 0;
    while (i < p->n && k > p->key[i + 1]) i++;
    return i;
}

/* ---------- 递归插入 ----------
 * 返回 1 表示当前结点溢出并已分裂：*upkey 为要上移的关键字，
 * *upnode 为分裂出来的右兄弟（要挂到上移关键字的右边）。
 */
static int Ins(BTree p, int k, int *upkey, BTree *upnode)
{
    int i = PosOf(p, k);
    int mid;
    BTree nn;

    if (p->child[i] == NULL) {
        /* 叶子层：直接插入并保持有序 */
        for (int j = p->n; j > i; j--) p->key[j + 1] = p->key[j];
        p->key[i + 1] = k;
        p->n++;
    } else {
        /* 内部结点：先让子树插，子树若分裂就把上移的关键字接住 */
        if (Ins(p->child[i], k, &mid, &nn)) {
            for (int j = p->n; j > i; j--) {
                p->key[j + 1]   = p->key[j];
                p->child[j + 1] = p->child[j];
            }
            p->key[i + 1]   = mid;
            p->child[i + 1] = nn;
            p->n++;
        }
    }

    if (p->n <= MAXKEY) return 0;          /* 没超上限，不必分裂 */

    /* 溢出：第 mid 个关键字上移，左右各成一半 */
    mid = (M + 1) / 2;                     /* m=3 时 mid=2，即中间那个 */
    nn = NewNode();
    nn->n = p->n - mid;
    for (int j = 1; j <= nn->n; j++) {
        nn->key[j]   = p->key[mid + j];
        nn->child[j] = p->child[mid + j];
    }
    nn->child[0] = p->child[mid];
    p->n = mid - 1;

    *upkey  = p->key[mid];
    *upnode = nn;
    return 1;
}

/* ---------- 对外插入：根溢出时新建根，树高 +1 ---------- */
static void Insert(BTree *T, int k)
{
    int up;
    BTree upnode;

    if (!Ins(*T, k, &up, &upnode)) return;

    BTree r = NewNode();
    r->n = 1;
    r->key[1]   = up;
    r->child[0] = *T;
    r->child[1] = upnode;
    *T = r;
}

/* ---------- 按层缩进打印，便于对照讲义的树形 ---------- */
static void PrintTree(BTree p, int depth)
{
    if (!p) return;
    for (int i = 0; i < depth; i++) printf("    ");
    printf("[");
    for (int i = 1; i <= p->n; i++) {
        if (i == 1) printf("%d", p->key[i]);
        else        printf(" %d", p->key[i]);
    }
    printf("]\n");
    for (int i = 0; i <= p->n; i++) PrintTree(p->child[i], depth + 1);
}

/* ---------- 校验 B 树性质：关键字有序、区间合法、n 在范围内、叶子同深度 ---------- */
static void Check(BTree p, int isRoot, int lo, int hi,
                  int depth, int *leafDepth, int *ok)
{
    if (!p) return;

    if (p->n > MAXKEY) *ok = 0;
    if (!isRoot && p->n < MINKEY) *ok = 0;

    for (int i = 1; i <= p->n; i++) {
        if (p->key[i] <= lo || p->key[i] >= hi) *ok = 0;
        if (i > 1 && p->key[i - 1] >= p->key[i]) *ok = 0;
    }

    if (p->child[0] == NULL) {             /* 叶子：记录深度，要求全树一致 */
        if (*leafDepth < 0)      *leafDepth = depth;
        else if (*leafDepth != depth) *ok = 0;
        return;
    }

    for (int i = 0; i <= p->n; i++) {
        int l = (i == 0)      ? lo : p->key[i];
        int h = (i == p->n)   ? hi : p->key[i + 1];
        Check(p->child[i], 0, l, h, depth + 1, leafDepth, ok);
    }
}

/* ---------- 打印一棵树的合法性结论与树高 ---------- */
static void Report(BTree T, const char *tag)
{
    int ok = 1, leafDepth = -1;
    Check(T, 1, -100000, 100000, 1, &leafDepth, &ok);
    printf("    %s：%s，树高 %d，叶子在第 %d 层\n",
           tag, ok ? "合法 B 树" : "★ 不合法", leafDepth, leafDepth);
}

/* ---------- 释放 ---------- */
static void Destroy(BTree p)
{
    if (!p) return;
    for (int i = 0; i <= p->n; i++) Destroy(p->child[i]);
    free(p);
}

/* ---------- 课件第 63 页：一棵 m=3 的 B-树（含叶子层 10~97） ---------- */
static BTree BuildSlide63(void)
{
    int k[] = {50, 80};          BTree root = MakeNode(2, k);
    int k1[] = {20, 40};         BTree L = MakeNode(2, k1);
    int k2[] = {55, 70};         BTree M2 = MakeNode(2, k2);
    int k3[] = {90};             BTree R = MakeNode(1, k3);

    root->child[0] = L;  root->child[1] = M2;  root->child[2] = R;

    int a[] = {10, 19};  BTree l0 = MakeNode(2, a);
    int b[] = {22};      BTree l1 = MakeNode(1, b);
    int c[] = {43};      BTree l2 = MakeNode(1, c);
    L->child[0] = l0;  L->child[1] = l1;  L->child[2] = l2;

    int d[] = {53};      BTree m0 = MakeNode(1, d);
    int e[] = {60};      BTree m1 = MakeNode(1, e);
    int f[] = {75};      BTree m2 = MakeNode(1, f);
    M2->child[0] = m0;  M2->child[1] = m1;  M2->child[2] = m2;

    int g[] = {88};      BTree r0 = MakeNode(1, g);
    int h[] = {97};      BTree r1 = MakeNode(1, h);
    R->child[0] = r0;  R->child[1] = r1;

    return root;
}

/* ---------- 课件第 75~77 页：插入 30, 26, 85, 7 的那棵树（略去叶子） ----------
 * 课件原树（略去叶子层，只画内部结点）：
 *        [45]
 *      /      \
 *   [24]     [53 90]
 *   /  \     /  |  \
 * [3 12][37][50][61 70][100]
 */
static BTree BuildSlide75(void)
{
    int k[] = {45};            BTree a = MakeNode(1, k);
    int kb[] = {24};           BTree b = MakeNode(1, kb);
    int ke[] = {53, 90};       BTree e = MakeNode(2, ke);
    int kc[] = {3, 12};        BTree c = MakeNode(2, kc);
    int kd[] = {37};           BTree d = MakeNode(1, kd);
    int kf[] = {50};           BTree f = MakeNode(1, kf);
    int kg[] = {61, 70};       BTree g = MakeNode(2, kg);
    int kh[] = {100};          BTree h = MakeNode(1, kh);

    a->child[0] = b;  a->child[1] = e;
    b->child[0] = c;  b->child[1] = d;
    e->child[0] = f;  e->child[1] = g;  e->child[2] = h;
    return a;
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    int seq[] = {30, 26, 85, 7};
    int i;

    /* ---- 第 63 页：一棵完整的 3 阶 B 树 ---- */
    printf("【课件第 63 页】一棵 m=3 阶的 B-树（有 1≤n≤2，2≤n+1≤3）\n");
    BTree T63 = BuildSlide63();
    PrintTree(T63, 0);
    Report(T63, "整棵树");
    printf("    注：叶子层每个框末尾的 ^ 表示空指针，框首数字是关键字个数 n\n");
    Destroy(T63);

    /* ---- 第 75~77 页：插入演示 ---- */
    printf("\n【课件第 75~77 页】在 3 阶 B 树（略去叶子）中插入 %d,%d,%d,%d\n",
           seq[0], seq[1], seq[2], seq[3]);
    BTree T = BuildSlide75();
    printf("  初始：\n");
    PrintTree(T, 1);
    Report(T, "初始树");

    for (i = 0; i < 4; i++) {
        Insert(&T, seq[i]);
        printf("\n  插入 %-2d 后：\n", seq[i]);
        PrintTree(T, 1);
        Report(T, "插入后");
    }

    Destroy(T);
    return 0;
}
