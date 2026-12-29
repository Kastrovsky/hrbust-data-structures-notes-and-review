/* 6.5 树与森林：三种存储结构、遍历、树↔二叉树对应 —— 配套演示
 * 对照讲义：6.5_树与森林_存储与转换.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 6.5.exe 6.5_树与森林_存储与转换.c
 *
 * 用课件（第6章 PPT 第 55 页）给出的遍历序列反推出的一棵树，共 11 个结点：
 *   先根 A B E F C D G H I J K
 *   后根 E F B C I J K H G D A
 *   层次 A B C D E F G H I J K
 * 反推出的结构：A 的孩子 B C D；B 的孩子 E F；D 的孩子 G；G 的孩子 H；H 的孩子 I J K。
 */
#include <stdio.h>
#include <string.h>

#define N 11
#define MAXC 4

/* 结点按 0..10 编号，对应 A..K */
static char name[N] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K'};

/* 每个结点的孩子（按从左到右顺序），-1 结束 */
static int child[N][MAXC] = {
    {1, 2, 3, -1},   /* A: B C D */
    {4, 5, -1, -1},  /* B: E F   */
    {-1, -1, -1, -1},{6, -1, -1, -1}, /* C 叶、D: G */
    {-1, -1, -1, -1},{-1, -1, -1, -1},
    {7, -1, -1, -1}, /* G: H     */
    {8, 9, 10, -1},  /* H: I J K */
    {-1, -1, -1, -1},{-1, -1, -1, -1},{-1, -1, -1, -1}
};
static int parentOf[N];

/* ---- 孩子兄弟链表（二叉链表）等价结构：firstChild / nextSib ---- */
static int firstChild[N];
static int nextSib[N];

static void BuildCS(void) {
    int i, k, prev;
    for (i = 0; i < N; i++) { firstChild[i] = -1; nextSib[i] = -1; parentOf[i] = -1; }
    for (i = 0; i < N; i++) {
        prev = -1;
        for (k = 0; k < MAXC && child[i][k] >= 0; k++) {
            int c = child[i][k];
            parentOf[c] = i;
            if (prev < 0) firstChild[i] = c;
            else nextSib[prev] = c;
            prev = c;
        }
    }
}

/* 先根遍历 = 对应二叉树的前序遍历 */
static void PreRoot(int x) {
    int c;
    if (x < 0) return;
    printf("%c ", name[x]);
    for (c = firstChild[x]; c >= 0; c = nextSib[c]) PreRoot(c);
}

/* 后根遍历 = 对应二叉树的中序遍历 */
static void PostRoot(int x) {
    int c;
    if (x < 0) return;
    for (c = firstChild[x]; c >= 0; c = nextSib[c]) PostRoot(c);
    printf("%c ", name[x]);
}

/* 层次遍历：用数组当队列 */
static void Level(void) {
    int q[N], head = 0, tail = 0, c;
    q[tail++] = 0;                      /* 根 A */
    while (head < tail) {
        int x = q[head++];
        printf("%c ", name[x]);
        for (c = firstChild[x]; c >= 0; c = nextSib[c]) q[tail++] = c;
    }
}

/* 对应二叉树的"结点形态"：左孩子=firstChild，右孩子=nextSib */
static void ShowBSTShape(void) {
    int i;
    printf("  %-6s %-8s %-8s %-8s\n", "结点", "firstChild", "nextSib", "说明");
    for (i = 0; i < N; i++) {
        char l[8] = "-", r[8] = "-";
        if (firstChild[i] >= 0) { l[0] = name[firstChild[i]]; l[1] = '\0'; }
        if (nextSib[i] >= 0)    { r[0] = name[nextSib[i]];    r[1] = '\0'; }
        printf("  %-6c %-10s %-8s %s\n", name[i], l, r,
               firstChild[i] < 0 && nextSib[i] < 0 ? "叶子" : "");
    }
}

int main(void) {
    int i;

    BuildCS();

    printf("【一】双亲表示法（每个结点只记父亲，求孩子要扫全表）\n");
    printf("  %-4s %-4s %-6s\n", "下标", "数据", "parent");
    for (i = 0; i < N; i++) {
        printf("  %-4d %-4c %-6d\n", i, name[i], parentOf[i]);
    }
    printf("  根是 %c（parent = -1）\n\n", name[0]);

    printf("【二】孩子表示法（每个结点挂一条孩子链）\n");
    for (i = 0; i < N; i++) {
        int k = 0;
        printf("  %c → ", name[i]);
        if (child[i][0] < 0) printf("(无孩子)");
        for (k = 0; k < MAXC && child[i][k] >= 0; k++) {
            printf("%c ", name[child[i][k]]);
        }
        printf("\n");
    }
    printf("\n");

    printf("【三】三种遍历\n");
    printf("  先根：");
    PreRoot(0);
    printf("\n  后根：");
    PostRoot(0);
    printf("\n  层次：");
    Level();
    printf("\n\n");

    printf("【四】孩子兄弟链表（等价于二叉链表：左=第一个孩子，右=下一个兄弟）\n");
    ShowBSTShape();
    printf("\n");

    printf("【五】对应关系验证\n");
    printf("  树的先根 = 二叉树的先序遍历 = ");
    PreRoot(0);
    printf("\n");
    printf("  树的后根 = 二叉树的中序遍历 = ");
    PostRoot(0);
    printf("\n");
    printf("  这棵二叉树没有右子树从根算起？根 A 的 nextSib = %s\n",
           nextSib[0] < 0 ? "空（树转二叉树，根必无右子树）" : "非空");
    return 0;
}
