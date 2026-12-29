/*
 * ============================================================================
 * 第6章 树和二叉树 —— 6.4 二叉树的基本操作（深度 / 计数 / 复制 / 建树 / 重建）
 * 对应教材：6.3 遍历之后的一系列"度量与改造"算法（严蔚敏《数据结构》C 语言版）
 * ============================================================================
 *
 * 【本文件解决什么】
 *   6.1 只讲了"遍历"，但期末考试与 408 大题还常考：
 *     - 求二叉树深度（高度）            BiTreeDepth
 *     - 求结点总数 / 叶子数 / 度为 2、度为 1 的结点数
 *     - 复制一棵二叉树、交换左右子树
 *     - 由"先序序列"建树、由"先序+中序"重建二叉树
 *     - 非递归后序遍历、输出所有"根→叶子"路径
 *   这些算法几乎都是"遍历的变形"，核心思路都建立在递归上。
 *
 * 【通用约定】
 *   - 结点定义与 6.1 完全一致（二叉链表）。
 *   - 空树以 NULL 表示；空指针即"无此孩子"。
 *   - 所有"度量"函数对空树返回 0；"改造"函数对空树直接返回。
 *   - 复杂度：每个算法都只访问每个结点常数次，时间 O(n)、空间 O(h)（递归栈深 = 树高）。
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

/* 二叉链表结点：左孩子 lchild、右孩子 rchild */
typedef struct BiTNode
{
    TElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

/* 队列容量上限（层次遍历类算法用） */
#define QMAX 100

/* ---------------------------------------------------------------------------
 * 构造示例树（手动建，避免交互输入，便于演示与对照）
 *         A
 *        / \
 *       B   C
 *      / \   \
 *     D   E   F
 * ------------------------------------------------------------------------- */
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

/* 释放整棵树（后序释放，先孩子后根，防止悬空指针） */
void DestroyTree(BiTree T)
{
    if (!T) return;
    DestroyTree(T->lchild);
    DestroyTree(T->rchild);
    free(T);
}

/* ============================================================================
 * 一、求二叉树深度（高度）
 * ----------------------------------------------------------------------------
 * 递归定义（教材标准写法）：
 *     Depth(NULL) = 0
 *     Depth(T)    = 1 + max( Depth(T->lchild), Depth(T->rchild) )
 * 即：当前树深 = 1（根这一层）+ 左右子树中较深者。
 * 示例树深度 = 1 + max(深度(B 子树), 深度(C 子树)) = 1 + max(2, 1) = 3。
 * ========================================================================== */
int BiTreeDepth(BiTree T)
{
    if (!T) return 0;                       /* 空树深度为 0 */
    int leftDepth  = BiTreeDepth(T->lchild); /* 递归求左子树深度 */
    int rightDepth = BiTreeDepth(T->rchild); /* 递归求右子树深度 */
    /* 返回 1 + 左右子树深度的较大值；用三目避免引入 <algorithm> */
    return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
}

/* ----------------------------------------------------------------------------
 * 求深度（层次遍历法，非递归，O(n)）
 * 思路：用队列做层次遍历，每"扫完一层"深度 +1；当某一层结点全部出队时，
 * 下一层已全部入队，此时再 +1。最终层数即为树深。
 * 这种方法在"需要同时知道各层结点"时很有用（如按层打印）。
 * -------------------------------------------------------------------------- */
int BiTreeDepth_Level(BiTree T)
{
    if (!T) return 0;
    BiTree q[QMAX];
    int front = 0, rear = 0;
    q[rear++] = T;                          /* 根入队，第 1 层 */
    int depth = 0;
    while (front < rear) {
        int levelCount = rear - front;      /* 当前层的结点个数 */
        depth++;                            /* 进入新的一层 */
        for (int i = 0; i < levelCount; i++) {
            BiTree p = q[front++];          /* 逐个出队 */
            if (p->lchild) q[rear++] = p->lchild; /* 左孩子入队（下一层） */
            if (p->rchild) q[rear++] = p->rchild; /* 右孩子入队（下一层） */
        }
    }
    return depth;
}

/* ============================================================================
 * 二、结点计数类
 * ----------------------------------------------------------------------------
 * 2.1 结点总数：空树 0；否则 1 + 左子树结点数 + 右子树结点数。
 * 2.2 叶子数：空树 0；若左右均空（无孩子）则为 1；否则左右叶子数之和。
 * 2.3 度为 2 的结点数：左右孩子都存在时 +1，再递归左右子树。
 * 2.4 度为 1 的结点数：恰好只有一个孩子时 +1，再递归左右子树。
 * 性质：对任意二叉树，叶子数 n0 = 度为 2 的结点数 n2 + 1（验证下方示例）。
 * ========================================================================== */

/* 结点总数 */
int NodeCount(BiTree T)
{
    if (!T) return 0;
    return 1 + NodeCount(T->lchild) + NodeCount(T->rchild);
}

/* 叶子结点数（度为 0） */
int LeafCount(BiTree T)
{
    if (!T) return 0;
    if (!T->lchild && !T->rchild) return 1; /* 无左右孩子 ⇒ 叶子 */
    return LeafCount(T->lchild) + LeafCount(T->rchild);
}

/* 度为 2 的结点数（左右孩子均存在） */
int NodeCountD2(BiTree T)
{
    if (!T) return 0;
    int self = (T->lchild && T->rchild) ? 1 : 0; /* 自己是否为双分支结点 */
    return self + NodeCountD2(T->lchild) + NodeCountD2(T->rchild);
}

/* 度为 1 的结点数（恰有一个孩子） */
int NodeCountD1(BiTree T)
{
    if (!T) return 0;
    int self = ((T->lchild && !T->rchild) || (!T->lchild && T->rchild)) ? 1 : 0;
    return self + NodeCountD1(T->lchild) + NodeCountD1(T->rchild);
}

/* ============================================================================
 * 三、复制与交换
 * ----------------------------------------------------------------------------
 * 3.1 复制：先复制根，再递归复制左右子树；空树复制为 NULL。
 * 3.2 交换左右子树：交换当前结点左右指针，再对左右子树各自递归交换。
 *     常用于"求二叉树的镜像"。
 * ========================================================================== */

/* 复制一棵二叉树，返回新树根（与原树互不干扰） */
BiTree CopyBiTree(BiTree T)
{
    if (!T) return NULL;
    BiTree N = (BiTree)malloc(sizeof(BiTNode)); /* 新建结点 */
    N->data = T->data;                          /* 拷贝数据 */
    N->lchild = CopyBiTree(T->lchild);          /* 递归复制左子树 */
    N->rchild = CopyBiTree(T->rchild);          /* 递归复制右子树 */
    return N;
}

/* 交换每个结点的左右子树（镜像翻转），原地修改 */
void ExchangeLR(BiTree T)
{
    if (!T) return;
    BiTree tmp   = T->lchild;  /* 暂存左孩子 */
    T->lchild    = T->rchild;  /* 左 ← 右 */
    T->rchild    = tmp;        /* 右 ← 原左 */
    ExchangeLR(T->lchild);     /* 递归处理左子树（已被换到左边） */
    ExchangeLR(T->rchild);     /* 递归处理右子树 */
}

/* ============================================================================
 * 四、建树与重建
 * ----------------------------------------------------------------------------
 * 4.1 由"先序序列字符串"建树：约定 '#' 表示空。按先序顺序读字符，
 *     遇到 '#' 返回 NULL，否则建结点并依次递归建左右子树。
 *     示例串 "ABD##E##C#F##" 对应的正是本示例树。
 * 4.2 由"先序 + 中序"重建（非交互）：
 *     先序首字符 = 根；在中序中找到根，左边是左子树中序、右边是右子树中序；
 *     按左子树长度在"先序去掉根后"的部分里切出左、右先序，递归重建。
 *     注意：必须先序+中序（或后序+中序）才能唯一确定一棵二叉树。
 * ========================================================================== */

/* 4.1 用先序字符串建树（'#' 表示空）。s 为指向字符串当前位置的双重指针。 */
BiTree BuildPre(const char **s)
{
    char ch = **s;          /* 读取当前字符 */
    (*s)++;                 /* 指针后移，准备读下一个 */
    if (ch == '#') return NULL;   /* 空结点 */
    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = ch;
    T->lchild = BuildPre(s);      /* 递归建左子树（先序：左在前） */
    T->rchild = BuildPre(s);      /* 递归建右子树 */
    return T;
}

/* 4.2 由先序 pre 与中序 in（长度均为 n）重建二叉树。
 *     pi 为"先序已消耗位置"指针，随递归推进，保证左右子树各取所需。 */
BiTree BuildFromPreIn(char *pre, char *in, int n, int *pi)
{
    if (n <= 0) return NULL;            /* 长度为 0 ⇒ 空子树 */
    char root = pre[*pi];               /* 当前子树根 = 先序首字符 */
    (*pi)++;                            /* 先序位置后移 */
    int k = 0;
    while (k < n && in[k] != root) k++; /* 在中序里找到根的下标 k */
    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = root;
    T->lchild = NULL; T->rchild = NULL;
    /* 左子树长度 k，右子树长度 n-k-1 */
    T->lchild = BuildFromPreIn(pre, in, k, pi);
    T->rchild = BuildFromPreIn(pre, in + k + 1, n - k - 1, pi);
    return T;
}

/* ============================================================================
 * 五、非递归后序遍历 & 输出根到叶路径
 * ========================================================================== */

/* 非递归后序（单栈 + 记录"上次访问结点 last"，O(1) 额外标记）
 * 思路：
 *   1) 一路把最左链压栈；
 *   2) 看栈顶 p：若其右子树为空，或右子树刚被访问过（p->rchild == last），
 *      则可访问 p 并把 p 出栈，令 last = p；
 *   3) 否则转向 p 的右子树继续压左链。 */
#define SMAX 100
static BiTree sbuf[SMAX];
void PostOrderNonRec(BiTree T)
{
    int top = 0;
    BiTree p = T, last = NULL;
    while (p || top > 0) {
        while (p) { sbuf[top++] = p; p = p->lchild; } /* 最左链压栈 */
        p = sbuf[top - 1];                            /* 窥视栈顶 */
        if (!p->rchild || p->rchild == last) {        /* 右子树已处理完 */
            printf("%c ", p->data);                   /* 访问根 */
            last = p;                                 /* 标记刚访问 */
            top--;                                    /* 出栈 */
            p = NULL;                                 /* 强制回到栈顶判断 */
        } else {
            p = p->rchild;                            /* 转向右子树 */
        }
    }
}

/* 先序打印 path[0..len-1]（一条根到叶的路径） */
static void PrintOnePath(char path[], int len)
{
    for (int i = 0; i < len; i++) printf("%c%c", path[i], (i < len - 1) ? '-' : ' ');
    printf("\n");
}

/* 递归收集路径：走到叶子就把当前 path 打印出来 */
static void PrintPathsRec(BiTree T, char path[], int len)
{
    if (!T) return;
    path[len] = T->data;                 /* 把当前结点加入路径 */
    len++;
    if (!T->lchild && !T->rchild) {      /* 到达叶子 ⇒ 输出整条路径 */
        PrintOnePath(path, len);
    } else {
        PrintPathsRec(T->lchild, path, len);
        PrintPathsRec(T->rchild, path, len);
    }
}

/* 输出所有"根 → 叶子"路径 */
void PrintAllPaths(BiTree T)
{
    char path[100];
    PrintPathsRec(T, path, 0);
}

/* ============================================================================
 * 六、演示主函数
 * ========================================================================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    BiTree T = CreateSampleTree();

    printf("示例树 A(B(D,E),C(,F))：\n");
    printf("  递归求深度       = %d   （层次法 = %d）\n", BiTreeDepth(T), BiTreeDepth_Level(T));
    printf("  结点总数         = %d\n", NodeCount(T));
    printf("  叶子数 n0        = %d\n", LeafCount(T));
    printf("  度为2的结点数 n2 = %d\n", NodeCountD2(T));
    printf("  度为1的结点数 n1 = %d\n", NodeCountD1(T));
    printf("  性质校验 n0 = n2 + 1 ? %s\n", (LeafCount(T) == NodeCountD2(T) + 1) ? "成立" : "不成立");

    /* 复制 + 交换演示 */
    BiTree C2 = CopyBiTree(T);
    printf("  复制树的前序（应为 A B D E C F）：\n    ");
    /* 复用 6.1 的先序逻辑，这里内联一个简单先序打印 */
    void PrePrint(BiTree); /* 声明见下方 */
    PrePrint(C2); printf("\n");

    printf("  交换左右子树（镜像）后前序：\n    ");
    ExchangeLR(C2);
    PrePrint(C2); printf("\n");

    /* 非递归后序 */
    printf("  原树非递归后序（应为 D E B F C A）：\n    ");
    PostOrderNonRec(T); printf("\n");

    /* 所有根到叶路径 */
    printf("  所有根→叶路径：\n");
    PrintAllPaths(T);

    /* 由先序+中序重建，验证与示例树一致 */
    char pre[] = "ABDECF", in[] = "DBEACF";
    int pi = 0;
    BiTree R = BuildFromPreIn(pre, in, 6, &pi);
    printf("  由先序[%s]+中序[%s]重建后前序：\n    ", pre, in);
    PrePrint(R); printf("\n");

    /* 由先序字符串建树（'#' 表示空） */
    const char *s = "ABD##E##C#F##";
    BiTree S = BuildPre(&s);
    printf("  由先序串\"ABD##E##C#F##\"建树后前序：\n    ");
    PrePrint(S); printf("\n");

    DestroyTree(T); DestroyTree(C2); DestroyTree(R); DestroyTree(S);
    return 0;
}

/* 辅助：先序打印（仅供本文件 main 演示用，不计入对外算法） */
void PrePrint(BiTree T)
{
    if (!T) return;
    printf("%c ", T->data);
    PrePrint(T->lchild);
    PrePrint(T->rchild);
}
