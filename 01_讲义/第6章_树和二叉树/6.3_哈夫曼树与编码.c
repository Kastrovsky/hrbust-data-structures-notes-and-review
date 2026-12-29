/*
 * ============================================================================
 * 第6章 树和二叉树 —— 6.3 哈夫曼树（最优二叉树）与哈夫曼编码
 * 对应教材：6.6 赫夫曼树（哈夫曼树）/ 算法 6.10 选最小 / 算法 6.12 编码
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * ───────────────── 一、几个概念 ─────────────────
 *  路径长度：两结点间路径上的分支数。树的路径长度 = 所有结点（或所有叶）到根路径长之和。
 *  带权路径长度 WPL = Σ(wi * li)，wi 为叶子权值，li 为该叶到根的路径长度。
 *  哈夫曼树（最优二叉树）：在“给定 n 个带权叶子”的所有二叉树中，WPL 最小的那个。
 *  应用：哈夫曼编码（前缀编码，用于数据压缩）。
 *
 * ───────────────── 二、建哈夫曼树（贪心，算法 6.10/6.12 思路） ─────────────────
 *  1) 把 n 个叶子作为 n 棵“单结点树”，组成一个森林；下标 1..n 存叶子，n+1..2n-1 存内部结点。
 *  2) 反复执行：从森林中选出“根权值最小的两棵树” s1、s2（要求 parent==0），
 *     合并为一棵新树：新结点 i 的权 = s1+s2 的权，s1、s2 分别作为它的左右孩子，parent=i。
 *  3) 共做 n-1 次合并，得到 2n-1 个结点的哈夫曼树；根在 2n-1。
 *  特点：没有度为 1 的结点（正则二叉树）；共 2n-1 个结点，n 个叶子。
 *
 * ───────────────── 三、哈夫曼编码（算法 6.12 思路） ─────────────────
 *  从每个叶子出发，向上走到根：若当前结点是其父的“左孩子”记 '0'，是“右孩子”记 '1'；
 *  把沿途比特反转即得该叶子的编码（从根到叶）。哈夫曼编码是“前缀码”——任一编码都不是
 *  另一编码的前缀，故可无歧义译码。
 *
 * ───────────────── 四、复杂度与适用 ─────────────────
 *  建树 O(n^2)（朴素 Select）或 O(n log n)（堆优化）；编码 O(n * 树高)。空间 O(n)。
 *  适用于“带权路径最短”场景：文件压缩、信道编码等。WPL 计算、建树、编码是 408/期末高频。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 宏与类型 ---------- */
#define OK     1
#define ERROR  0
typedef int   Status;

/* 哈夫曼树结点（顺序存储，下标 1 起）：weight 权值，parent/lchild/rchild 双亲与左右孩子 */
typedef struct
{
    int weight;
    int parent;
    int lchild;
    int rchild;
} HTNode, *HuffmanTree;

/* 哈夫曼编码：每个叶子一条字符串（'0'/'1'） */
typedef char **HuffmanCode;

/* ---------- 在 HT[1..n] 中（parent==0 的）选两个根权最小的两棵树的序号 s1、s2 ---------- */
void Select(HuffmanTree HT, int n, int *s1, int *s2)
{
    int i;
    /* 先找最小的 s1 */
    for (i = 1; i <= n; i++)
        if (HT[i].parent == 0) { *s1 = i; break; }
    for (i = 1; i <= n; i++)
        if (HT[i].parent == 0 && HT[i].weight < HT[*s1].weight) *s1 = i;

    /* 再找次小的 s2（排除 s1） */
    for (i = 1; i <= n; i++)
        if (HT[i].parent == 0 && i != *s1) { *s2 = i; break; }
    for (i = 1; i <= n; i++)
        if (HT[i].parent == 0 && i != *s1 && HT[i].weight < HT[*s2].weight) *s2 = i;
}

/* ---------- 建哈夫曼树 + 生成编码 ---------- */
/* w：n 个叶子权值；HT 返回树（大小为 2n）；HC 返回编码（大小 n+1，下标 1..n） */
void HuffmanCoding(int w[], int n, HuffmanTree *HT, HuffmanCode *HC)
{
    if (n <= 1) return;
    int m = 2 * n - 1;                       /* 总结点数 */
    *HT = (HTNode *)malloc((m + 1) * sizeof(HTNode));   /* 下标 0 闲置 */
    HuffmanTree ht = *HT;

    /* 1) 初始化：1..n 为叶子，n+1..m 为待建内部结点 */
    for (int i = 1; i <= n; i++) {
        ht[i].weight = w[i - 1];
        ht[i].parent = ht[i].lchild = ht[i].rchild = 0;
    }
    for (int i = n + 1; i <= m; i++) {
        ht[i].weight = ht[i].parent = ht[i].lchild = ht[i].rchild = 0;
    }

    /* 2) 建树：合并 n-1 次 */
    int s1, s2;
    for (int i = n + 1; i <= m; i++) {
        Select(ht, i - 1, &s1, &s2);         /* 从已有根中选最小的两个 */
        ht[s1].parent = ht[s2].parent = i;
        ht[i].lchild = s1;                   /* 约定：左孩子权较小 */
        ht[i].rchild = s2;
        ht[i].weight = ht[s1].weight + ht[s2].weight;
    }

    /* 3) 生成编码：自底向上走，再反转 */
    *HC = (char **)malloc((n + 1) * sizeof(char *));
    char *cd = (char *)malloc(n * sizeof(char));   /* 临时编码缓冲，最长 n-1 位 */
    cd[n - 1] = '\0';
    for (int i = 1; i <= n; i++) {
        int start = n - 1;                   /* 从缓冲末尾向前填 */
        int c = i, f = ht[i].parent;
        while (f != 0) {                     /* 未到根 */
            start--;
            if (ht[f].lchild == c) cd[start] = '0';  /* 左孩子记 0 */
            else                   cd[start] = '1';  /* 右孩子记 1 */
            c = f; f = ht[f].parent;
        }
        (*HC)[i] = (char *)malloc((n - start) * sizeof(char));
        strcpy((*HC)[i], &cd[start]);         /* 拷贝该叶编码 */
    }
    free(cd);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    /* 教材经典权值集合：{5,29,7,8,14,23,3,11}，n=8 */
    int w[] = {5, 29, 7, 8, 14, 23, 3, 11};
    int n = 8;
    char leaf[] = {'A','B','C','D','E','F','G','H'};  /* 仅用于演示标注 */

    HuffmanTree HT;
    HuffmanCode HC;
    HuffmanCoding(w, n, &HT, &HC);

    printf("===== 哈夫曼树（叶子 %d 个，总结点 %d）=====\n", n, 2 * n - 1);
    printf("结点序 | 权值 | 双亲 | 左孩子 | 右孩子\n");
    for (int i = 1; i <= 2 * n - 1; i++)
        printf("  %2d   |  %2d  |  %2d  |   %2d   |  %2d\n",
               i, HT[i].weight, HT[i].parent, HT[i].lchild, HT[i].rchild);

    printf("\n===== 各叶子哈夫曼编码 =====\n");
    int WPL = 0;
    for (int i = 1; i <= n; i++) {
        int len = (int)strlen(HC[i]);
        WPL += w[i - 1] * len;               /* WPL = Σ 权值 × 编码长度 */
        printf("  %c(权%2d) : %s  (长度 %d)\n", leaf[i - 1], w[i - 1], HC[i], len);
    }
    printf("带权路径长度 WPL = %d\n", WPL);

    /* 释放 */
    for (int i = 1; i <= n; i++) free(HC[i]);
    free(HC);
    free(HT);
    return 0;
}
