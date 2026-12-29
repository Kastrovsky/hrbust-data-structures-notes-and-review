/*
 * 第六章 树和二叉树作业 —— 二叉树重建/遍历/最大宽度 + Huffman 树与编码
 *
 * 对应作业题：
 *   3、设一棵二叉树的前序序列为 ABDGECFH，中序序列为 DGBEAFHC，试画出该二叉树。（10 分）
 *   4、给定集合 {15,3,14,2,6,9,16,17}（30 分）
 *      (1) 构造相应的 huffman 树；(2) 计算带权路径长度；(3) 写出 huffman 编码。
 *   5、二叉树采用二叉链表存储：编写计算二叉树最大宽度的算法
 *      （最大宽度指二叉树所有层中结点个数的最大值）。（40 分）
 *
 * 编译：gcc -Wall -Wextra -std=c11 06_第六章_树和二叉树作业.c -o ch06
 */

#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

/* ==================== 一、二叉链表与由前序+中序建树 ==================== */

/*
 * 二叉链表结点：data 存字符，lchild / rchild 分别为左右孩子指针
 */
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

/*
 * 函数：BuildFromPreIn
 * 功能：由前序序列和中序序列唯一确定并建立一棵二叉树
 * 参数：pre —— 前序序列；mid —— 中序序列
 *       p1, p2 —— pre 的起止下标；m1, m2 —— mid 的起止下标
 * 返回：子树根指针
 * 逻辑：
 *   1) 前序的第一个字符就是根；
 *   2) 在中序中找到该根的位置 k，k 左边是左子树的中序，右边是右子树的中序；
 *   3) 左子树结点数为 k-m1，据此把前序切成左、右两段；
 *   4) 对左右两段递归执行 1~3。
 */
BiTree BuildFromPreIn(const char *pre, const char *mid,
                      int p1, int p2, int m1, int m2)
{
    BiTree T;
    int k, leftLen;

    if (p1 > p2) {
        return NULL;
    }
    T = (BiTree)malloc(sizeof(BiTNode));
    if (T == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    T->data = pre[p1];
    T->lchild = NULL;
    T->rchild = NULL;

    for (k = m1; k <= m2; k++) {            /* 在中序里定位根 */
        if (mid[k] == pre[p1]) {
            break;
        }
    }
    leftLen = k - m1;                       /* 左子树结点个数 */
    T->lchild = BuildFromPreIn(pre, mid, p1 + 1, p1 + leftLen, m1, k - 1);
    T->rchild = BuildFromPreIn(pre, mid, p1 + leftLen + 1, p2, k + 1, m2);
    return T;
}

/*
 * 函数：PreOrder / InOrder / PostOrder
 * 功能：前序、中序、后序遍历，把结果依次写入 out
 * 参数：T —— 树根；out —— 输出缓冲区；k —— 当前写入位置
 */
void PreOrder(BiTree T, char *out, int *k)
{
    if (T == NULL) {
        return;
    }
    out[(*k)++] = T->data;
    PreOrder(T->lchild, out, k);
    PreOrder(T->rchild, out, k);
}

void InOrder(BiTree T, char *out, int *k)
{
    if (T == NULL) {
        return;
    }
    InOrder(T->lchild, out, k);
    out[(*k)++] = T->data;
    InOrder(T->rchild, out, k);
}

void PostOrder(BiTree T, char *out, int *k)
{
    if (T == NULL) {
        return;
    }
    PostOrder(T->lchild, out, k);
    PostOrder(T->rchild, out, k);
    out[(*k)++] = T->data;
}

/*
 * 函数：LevelOrder
 * 功能：层次遍历
 * 参数：T —— 树根；out —— 输出缓冲区；k —— 当前写入位置
 * 逻辑：借助一个简单的数组队列，出队一个就把它的左右孩子入队
 */
void LevelOrder(BiTree T, char *out, int *k)
{
    BiTree Q[MAXSIZE];
    int front = 0, rear = 0;

    if (T == NULL) {
        return;
    }
    Q[rear++] = T;
    while (front < rear) {
        BiTree p = Q[front++];
        out[(*k)++] = p->data;
        if (p->lchild != NULL) {
            Q[rear++] = p->lchild;
        }
        if (p->rchild != NULL) {
            Q[rear++] = p->rchild;
        }
    }
}

/*
 * 函数：ShowTree
 * 功能：把二叉树按"缩进 + 左/右标记"的形式打印出来，代替手画的树形图
 * 参数：T —— 当前子树；prefix —— 缩进字符串；isLeft —— 1 表示左孩子、0 右孩子、-1 根
 */
void ShowTree(BiTree T, const char *prefix, int isLeft)
{
    char buf[128];

    if (T == NULL) {
        return;
    }
    if (isLeft == -1) {
        printf("      %c\n", T->data);
    } else {
        printf("      %s%s%c\n", prefix, isLeft ? "<- " : "-> ", T->data);
    }
    snprintf(buf, sizeof(buf), "%s%s", prefix, isLeft == -1 ? "" : "   ");
    ShowTree(T->lchild, buf, 1);
    ShowTree(T->rchild, buf, 0);
}

/*
 * 函数：MaxWidth
 * 功能：求二叉树的宽度（各层结点个数的最大值）—— 本题第 5 小题的答案
 * 参数：T —— 树根
 * 返回：最大宽度；空树返回 0
 * 逻辑（按层扫描的 BFS）：
 *   1) 用数组队列存放待处理结点，初始只有根；
 *   2) 每一轮开始时，队列里的元素恰好是同一层的全部结点，
 *      故 len = rear - front 就是本层结点数，用它去更新最大值；
 *   3) 只把这一层的 len 个结点出队，并把它们的孩子入队，
 *      于是下一轮队列里又恰好是下一层的全部结点；
 *   4) 队列空则结束。
 * 复杂度：每个结点进出队各一次，时间 O(n)，空间 O(树的宽度)。
 */
int MaxWidth(BiTree T)
{
    BiTree Q[MAXSIZE];
    int front = 0, rear = 0;
    int maxw = 0;

    if (T == NULL) {
        return 0;
    }
    Q[rear++] = T;
    while (front < rear) {
        int len = rear - front;         /* 当前层的结点数 */
        int i;

        if (len > maxw) {
            maxw = len;
        }
        for (i = 0; i < len; i++) {     /* 只出队本层的结点 */
            BiTree p = Q[front++];
            if (p->lchild != NULL) {
                Q[rear++] = p->lchild;
            }
            if (p->rchild != NULL) {
                Q[rear++] = p->rchild;
            }
        }
    }
    return maxw;
}

/* ==================== 二、Huffman 树、WPL 与编码 ==================== */

/*
 * Huffman 树结点（静态三叉链表表示）：
 *   weight 为权值，parent / lchild / rchild 存下标，0 表示空
 */
typedef struct {
    int weight;
    int parent, lchild, rchild;
} HTNode;

/*
 * 函数：SelectTwo
 * 功能：在 1..range 中挑出 parent 为 0 且权值最小的两个结点
 * 参数：ht —— 结点数组；range —— 搜索范围；s1、s2 —— 出参，返回两个最小结点的下标
 * 逻辑：两次扫描，先找最小，再找次小；相同权值时下标小者优先，保证结果可复现
 */
void SelectTwo(const HTNode *ht, int range, int *s1, int *s2)
{
    int i;
    int a = 0, b = 0;                   /* a 最小，b 次小 */

    for (i = 1; i <= range; i++) {
        if (ht[i].parent != 0) {
            continue;
        }
        if (a == 0 || ht[i].weight < ht[a].weight) {
            b = a;
            a = i;
        } else if (b == 0 || ht[i].weight < ht[b].weight) {
            b = i;
        }
    }
    *s1 = a;
    *s2 = b;
}

/*
 * 函数：HuffmanCoding
 * 功能：由 n 个权值构造 Huffman 树，并算出每个叶子的编码与 WPL
 * 参数：w —— 权值数组（1..n）；n —— 权值个数
 *       code —— 出参，code[i] 存第 i 个权值的编码字符串
 * 返回：带权路径长度 WPL
 * 逻辑：
 *   1) 前 n 个位置放叶子，后 n-1 个位置放合并出来的内部结点；
 *   2) 每轮挑两个最小的无父结点，造一个新结点作为它们的父结点；
 *   3) 合并值之和累加起来正好等于 WPL（每条边的权被累加了 depth 次）；
 *   4) 从每个叶子沿 parent 回溯到根，左分支记 0、右分支记 1，逆序得到编码。
 */
long HuffmanCoding(const int *w, int n, char code[][32])
{
    int m = 2 * n - 1;
    HTNode *ht = (HTNode *)malloc(sizeof(HTNode) * (size_t)(m + 1));
    long wpl = 0;
    int i, k, s1, s2;

    if (ht == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    /* 初始化 1..m */
    for (i = 1; i <= m; i++) {
        ht[i].weight = 0;
        ht[i].parent = 0;
        ht[i].lchild = 0;
        ht[i].rchild = 0;
    }
    for (i = 1; i <= n; i++) {
        ht[i].weight = w[i - 1];
    }

    printf("  Huffman 树构造过程（按合并顺序）：\n");
    for (i = n + 1; i <= m; i++) {
        SelectTwo(ht, i - 1, &s1, &s2);
        ht[s1].parent = i;
        ht[s2].parent = i;
        ht[i].lchild = s1;              /* 小者作左孩子 */
        ht[i].rchild = s2;
        ht[i].weight = ht[s1].weight + ht[s2].weight;
        wpl += ht[i].weight;
        printf("    %2d + %2d = %2d   （新结点编号 %d）\n",
               ht[s1].weight, ht[s2].weight, ht[i].weight, i);
    }

    printf("\n  Huffman 树各结点状态（1..%d，0 表示空）：\n", m);
    printf("    %4s %6s %6s %6s %6s\n", "编号", "权值", "双亲", "左孩子", "右孩子");
    for (i = 1; i <= m; i++) {
        printf("    %4d %6d %6d %6d %6d\n",
               i, ht[i].weight, ht[i].parent, ht[i].lchild, ht[i].rchild);
        if (i == n) {
            printf("    ---- 以上为叶子结点，以下为内部结点 ----\n");
        }
    }

    /* 逐叶回溯求编码 */
    for (k = 1; k <= n; k++) {
        char tmp[32];
        int len = 0;
        int c = k, p = ht[k].parent;

        while (p != 0) {
            tmp[len++] = (ht[p].lchild == c) ? '0' : '1';
            c = p;
            p = ht[p].parent;
        }
        for (i = 0; i < len; i++) {     /* 逆序写入，得到从根到叶的编码 */
            code[k - 1][i] = tmp[len - 1 - i];
        }
        code[k - 1][len] = '\0';
    }

    free(ht);
    return wpl;
}

/*
 * 函数：DemoHuffman
 * 功能：对集合 {15,3,14,2,6,9,16,17} 完整演示第 4 小题
 */
void DemoHuffman(void)
{
    int w[] = {15, 3, 14, 2, 6, 9, 16, 17};
    int n = (int)(sizeof(w) / sizeof(w[0]));
    char code[8][32];
    long wpl;
    int i;

    printf("========== 第 4 题：{15,3,14,2,6,9,16,17} 的 Huffman 树 ==========\n");
    wpl = HuffmanCoding(w, n, code);

    printf("\n  (2) 带权路径长度 WPL = %ld\n", wpl);
    printf("      即各叶子权值乘其码长之和：");
    for (i = 0; i < n; i++) {
        int len = 0;
        while (code[i][len] != '\0') {
            len++;
        }
        printf("%d*%d%s", w[i], len, (i == n - 1) ? "" : " + ");
    }
    printf(" = %ld\n", wpl);
    printf("\n  (3) Huffman 编码（约定左分支 0、右分支 1）：\n");
    printf("      %6s %8s %10s %12s\n", "权值", "编码", "码长", "权值*码长");
    for (i = 0; i < n; i++) {
        int len = 0;
        while (code[i][len] != '\0') {
            len++;
        }
        printf("      %6d %8s %10d %12d\n", w[i], code[i], len, w[i] * len);
    }
    printf("\n  说明：左右子树互换可得到另一组合法编码，但 WPL 不变；\n");
    printf("        编码不唯一，唯一的是 WPL 与每个叶子的码长。\n");
}

/* ================================ 测试 ================================ */

int main(void)
{
    const char *pre = "ABDGECFH";
    const char *mid = "DGBEAFHC";
    int preLen = 8, midLen = 8;
    BiTree T;
    char out[64];
    int k;

    printf("========== 第 3 题：由前序 ABDGECFH、中序 DGBEAFHC 建树 ==========\n");
    T = BuildFromPreIn(pre, mid, 0, preLen - 1, 0, midLen - 1);

    printf("  还原出的二叉树（<- 左孩子，-> 右孩子）：\n");
    ShowTree(T, "  ", -1);

    k = 0;
    PreOrder(T, out, &k);
    out[k] = '\0';
    printf("\n  前序：%s  （原题给出 ABDGECFH，%s）\n",
           out, (k == preLen) ? "一致" : "不一致");

    k = 0;
    InOrder(T, out, &k);
    out[k] = '\0';
    printf("  中序：%s  （原题给出 DGBEAFHC，%s）\n",
           out, (k == midLen) ? "一致" : "不一致");

    k = 0;
    PostOrder(T, out, &k);
    out[k] = '\0';
    printf("  后序：%s  （可用于自检）\n", out);

    k = 0;
    LevelOrder(T, out, &k);
    out[k] = '\0';
    printf("  层次：%s\n", out);

    printf("\n========== 第 5 题：二叉树最大宽度 ==========\n");
    printf("  MaxWidth(T) = %d\n", MaxWidth(T));
    printf("  中间结果：第 1 层 1 个，第 2 层 2 个，第 3 层 3 个，第 4 层 2 个\n");
    printf("  故最大宽度为 3（出现在第 3 层）。\n\n");

    DemoHuffman();

    return 0;
}
