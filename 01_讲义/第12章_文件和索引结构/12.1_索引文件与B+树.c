/*
 * ============================================================================
 * 第12章 文件和索引结构 —— 12.1 索引文件与 B+ 树（教学简化版）
 * 对应教材：12.3 索引文件 / 12.4 B+ 树（索引顺序文件常用结构）
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * 一、文件与索引
 *    文件是“大量性质相同的记录的集合”。当记录按某个“关键码（key）”顺序
 *    存放时，称为“索引顺序文件”；为加快查找，可在主文件之外建立“索引”。
 *      - 稠密索引：每个记录一个索引项。
 *      - 稀疏索引：每组记录一个索引项（B+ 树即一种多级稀疏索引）。
 *    大型索引文件常用 B+ 树组织：所有“记录/键”都在叶结点，内部结点只存
 *    “索引键（分隔键）”，叶结点之间用指针串成有序链表，便于范围扫描。
 *
 * 二、B+ 树是什么（与 B 树的区别）
 *    (1) 内部结点只作索引，不存记录；所有键/记录都在叶结点（B 树内部也存）。
 *    (2) 叶结点之间用 `next` 指针链式相连，支持“顺序/范围查找”高效。
 *    (3) 阶 m（本例取 3）：每个结点最多 m 个孩子、最多 m-1 个键。
 *        非根结点至少 ⌈m/2⌉ 个孩子（本简化版不强制最小度数检查，仅保证
 *        插入分裂逻辑正确）。
 *
 * 三、本实现的关键简化假设（教学版，严禁当作工业实现）
 *    - 阶 m 固定为 3（MAX_KEYS = m-1 = 2）。结点最多 2 个键。
 *    - 叶结点“记录”直接用键本身表示（未另存 value/数据），聚焦结构。
 *    - 插入采用“先插入后分裂（InsertNonFull + 分裂）”递归写法：
 *        叶溢出 → 分裂成左右两叶，右叶首键 COPIED 上提到父（B+ 特点）。
 *        内部溢出 → 分裂，中位数 MOVED 上提到父（不复制）。
 *    - 不实现删除（教材与考试重在“插入建树 + 查找”），如需删除可类比 B 树。
 *    - 不强制最小孩子数检查（仅上限 + 分裂），保证逻辑清晰、无错即可。
 *
 * 四、关键函数与作用
 *    NewNode()            ：新建一个空结点（叶/内部由调用方设置）。
 *    InsertNonFull(node)  ：在子树插入键；若孩子分裂，把分隔键与右结点上提；
 *                          本结点溢出则返回 1 并由 SplitInternal 处理。
 *    SplitLeaf()          ：叶分裂，返回上提的复制键与右叶。
 *    SplitInternal()      ：内部结点分裂，返回上提的中位键与右结点。
 *    BPlusInsert(root,key)：对外插入入口；若根分裂则新建根返回。
 *    Search(root,key)     ：查找并打印“自根到叶”的查找路径，返回是否命中。
 *    PrintTree()/PrintLeafChain()：分层打印树结构 / 沿 next 打印叶链（验证有序）。
 * 复杂度：查找、插入均为 **O(log_m n)**；叶链顺序扫描 O(n)。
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
#define M        3       /* B+ 树的阶：最多 M 个孩子、M-1 个键 */
#define MAX_KEYS (M - 1) /* 结点最多键数 = 2 */

/* B+ 树结点 */
typedef struct BPlusNode
{
    int  is_leaf;                  /* 1=叶结点，0=内部结点 */
    int  key_count;                /* 当前键数 */
    int  keys[M];                  /* 键数组（大小 M，留出分裂瞬态空间） */
    struct BPlusNode *children[M + 1]; /* 孩子指针（大小 M+1，留出瞬态空间） */
    struct BPlusNode *next;        /* 叶结点右链（仅叶结点有效） */
} BPlusNode;

/* ---------- 函数声明 ---------- */
BPlusNode *NewNode(void);
void InsertNonFull(BPlusNode *node, int key, int *promoted_key, BPlusNode **new_node);
void SplitLeaf(BPlusNode *node, int *promoted_key, BPlusNode **new_node);
void SplitInternal(BPlusNode *node, int *promoted_key, BPlusNode **new_node);
BPlusNode *BPlusInsert(BPlusNode *root, int key);
int  Search(BPlusNode *root, int key);
void PrintTree(BPlusNode *node, int depth);
void PrintLeafChain(BPlusNode *root);
void DestroyTree(BPlusNode *node);

/* ===================== 函数实现 ===================== */

/* 新建空结点 */
BPlusNode *NewNode(void)
{
    BPlusNode *n = (BPlusNode *)malloc(sizeof(BPlusNode));
    if (!n) { fprintf(stderr, "内存分配失败\n"); exit(1); }
    n->is_leaf   = 1;
    n->key_count = 0;
    n->next      = NULL;
    for (int i = 0; i < M; i++)     n->keys[i] = 0;
    for (int i = 0; i < M + 1; i++) n->children[i] = NULL;
    return n;
}

/*
 * 在子树 node 中插入 key（假设 node 非满，调用前已处理满结点的分裂）。
 * 若某孩子发生分裂，把分隔键 *promoted_key 与右结点 *new_node 上提到 node；
 * 若 node 自身因此溢出，则由其父调用方负责分裂。
 * 返回值：1 表示本结点已溢出（需分裂），0 表示未溢出。
 */
void InsertNonFull(BPlusNode *node, int key,
                   int *promoted_key, BPlusNode **new_node)
{
    if (node->is_leaf) {
        /* 叶结点：把 key 插入到有序位置 */
        int pos = node->key_count;
        while (pos > 0 && node->keys[pos - 1] > key) {
            node->keys[pos] = node->keys[pos - 1];
            pos--;
        }
        node->keys[pos] = key;
        node->key_count++;

        if (node->key_count <= MAX_KEYS) return;  /* 未溢出 */
        SplitLeaf(node, promoted_key, new_node);   /* 溢出则分裂 */
        return;
    }

    /* 内部结点：确定应下降的孩子下标 */
    int child_idx = node->key_count;
    for (int i = 0; i < node->key_count; i++) {
        if (key < node->keys[i]) { child_idx = i; break; }
    }

    int pkey; BPlusNode *cnew = NULL;
    InsertNonFull(node->children[child_idx], key, &pkey, &cnew);

    if (cnew != NULL) {
        /* 孩子分裂：把分隔键 pkey 插到 keys[child_idx]，
           把右结点 cnew 插到 children[child_idx+1] */
        for (int i = node->key_count; i > child_idx; i--)
            node->keys[i] = node->keys[i - 1];
        node->keys[child_idx] = pkey;

        for (int i = node->key_count + 1; i > child_idx + 1; i--)
            node->children[i] = node->children[i - 1];
        node->children[child_idx + 1] = cnew;

        node->key_count++;

        if (node->key_count <= MAX_KEYS) return;   /* 未溢出 */
        SplitInternal(node, promoted_key, new_node);/* 溢出则分裂 */
    }
}

/* 叶结点分裂（B+ 特点：分隔键是右叶首键的“副本”，左叶仍保留该键区间） */
void SplitLeaf(BPlusNode *node, int *promoted_key, BPlusNode **new_node)
{
    BPlusNode *right = NewNode();     /* 新结点默认 is_leaf=1 */
    int splitIndex = M / 2;           /* M=3 ⇒ 1：左留 1 个键，右得 2 个键 */

    int rightCount = node->key_count - splitIndex;
    for (int i = 0; i < rightCount; i++)
        right->keys[i] = node->keys[splitIndex + i];
    right->key_count = rightCount;

    node->key_count = splitIndex;

    /* 维护叶链：right 接到 node 之后 */
    right->next = node->next;
    node->next  = right;

    /* 上提“右叶首键的副本”作为父中的分隔键 */
    *promoted_key = right->keys[0];
    *new_node     = right;
}

/* 内部结点分裂（中位键“上移”，不在本结点保留副本） */
void SplitInternal(BPlusNode *node, int *promoted_key, BPlusNode **new_node)
{
    BPlusNode *right = NewNode();
    right->is_leaf = 0;

    int splitIndex = M / 2;           /* M=3 ⇒ 1：中位键 keys[1] 上提 */

    *promoted_key = node->keys[splitIndex];

    /* 右结点得到 keys[splitIndex+1 .. ] 与对应孩子 */
    int rightKeyCount = node->key_count - splitIndex - 1;
    for (int i = 0; i < rightKeyCount; i++)
        right->keys[i] = node->keys[splitIndex + 1 + i];
    right->key_count = rightKeyCount;

    int rightChildCount = node->key_count - splitIndex;  /* 右半孩子数 */
    for (int i = 0; i < rightChildCount; i++)
        right->children[i] = node->children[splitIndex + 1 + i];

    /* 左（原）结点只保留 children[0..splitIndex] */
    node->key_count = splitIndex;

    *new_node = right;
}

/* 对外插入入口：若根分裂，新建根 */
BPlusNode *BPlusInsert(BPlusNode *root, int key)
{
    int pkey; BPlusNode *cnew = NULL;
    InsertNonFull(root, key, &pkey, &cnew);
    if (cnew != NULL) {
        BPlusNode *nr = NewNode();
        nr->is_leaf    = 0;
        nr->key_count  = 1;
        nr->keys[0]    = pkey;
        nr->children[0] = root;
        nr->children[1] = cnew;
        return nr;
    }
    return root;
}

/* 查找：打印自根到叶的查找路径，返回是否命中 */
int Search(BPlusNode *root, int key)
{
    BPlusNode *cur = root;
    printf("查找 %d 的路径：", key);
    while (cur != NULL) {
        printf(" [");
        for (int i = 0; i < cur->key_count; i++)
            printf("%d%s", cur->keys[i], (i < cur->key_count - 1) ? "," : "");
        printf("]");
        if (cur->is_leaf) break;

        int ci = cur->key_count;       /* 默认走最右孩子 */
        for (int i = 0; i < cur->key_count; i++) {
            if (key < cur->keys[i]) { ci = i; break; }
        }
        cur = cur->children[ci];
    }
    printf("  => ");
    if (cur != NULL) {
        for (int i = 0; i < cur->key_count; i++)
            if (cur->keys[i] == key) { printf("命中\n"); return 1; }
    }
    printf("未命中\n");
    return 0;
}

/* 分层打印树结构（先序，按深度缩进） */
void PrintTree(BPlusNode *node, int depth)
{
    if (node == NULL) return;
    for (int i = 0; i < depth; i++) printf("    ");
    printf("%s[", node->is_leaf ? "叶" : "内");
    for (int i = 0; i < node->key_count; i++)
        printf("%d%s", node->keys[i], (i < node->key_count - 1) ? "," : "");
    printf("]\n");
    if (!node->is_leaf)
        for (int i = 0; i <= node->key_count; i++)
            PrintTree(node->children[i], depth + 1);
}

/* 沿 next 链打印叶结点（验证所有键有序、完整） */
void PrintLeafChain(BPlusNode *root)
{
    BPlusNode *cur = root;
    while (cur != NULL && !cur->is_leaf) cur = cur->children[0]; /* 找到最左叶 */
    printf("叶链（从左到右）：");
    while (cur != NULL) {
        printf(" [");
        for (int i = 0; i < cur->key_count; i++)
            printf("%d%s", cur->keys[i], (i < cur->key_count - 1) ? "," : "");
        printf("]");
        cur = cur->next;
    }
    printf("\n");
}

/* 释放整棵树 */
void DestroyTree(BPlusNode *node)
{
    if (node == NULL) return;
    if (!node->is_leaf)
        for (int i = 0; i <= node->key_count; i++)
            DestroyTree(node->children[i]);
    free(node);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    printf("===== 第12章 索引文件与 B+ 树（阶 m=3，教学简化版）=====\n\n");

    /* 为减少演示时的随机性，使用固定插入序列 */
    int keys[] = { 10, 20, 5, 6, 12, 30, 7, 17 };
    int n = sizeof(keys) / sizeof(keys[0]);

    BPlusNode *root = NewNode();   /* 初始为空叶（作为根） */
    printf("依次插入：");
    for (int i = 0; i < n; i++) {
        printf("%d ", keys[i]);
        root = BPlusInsert(root, keys[i]);
    }
    printf("\n\n");

    printf("【B+ 树结构（缩进表示层级）】\n");
    PrintTree(root, 0);

    printf("\n【叶结点链（应是非递减、且包含所有插入键）】\n");
    PrintLeafChain(root);

    /* 查找演示 */
    printf("\n【查找演示】\n");
    Search(root, 12);   /* 命中 */
    Search(root, 30);   /* 命中 */
    Search(root, 99);   /* 未命中 */

    DestroyTree(root);
    return 0;
}
