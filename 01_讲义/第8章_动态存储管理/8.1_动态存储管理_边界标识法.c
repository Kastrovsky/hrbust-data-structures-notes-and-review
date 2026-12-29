/*
 * ============================================================================
 * 第8章 动态存储管理 —— 8.1 边界标识法（Boundary Tag Method，教学简化版）
 * 对应教材：8.2 边界标识法（可利用空间表的组织）
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、边界标识法是什么
 *    一种管理“可利用空间表（空闲块链表）”的动态存储分配方法。每个存储块在
 *    头部(Head)和尾部(Footer)各放一组“边界标识”（tag 标记 + size 块大小）。
 *    借助头/尾 tag，可在 O(1) 内找到任意块的“物理前驱块”和“物理后继块”，
 *    从而在回收时快速与左右邻块合并，避免外部碎片。
 *
 * 二、块结构（严书风格，本文件简化）
 *    Head{ tag, size, llink, rlink } + 数据区 + Footer{ tag, size }
 *      - tag：0 表示空闲，1 表示已分配。
 *      - size：整块大小（含头、尾及数据区），单位字节。
 *      - llink/rlink：仅空闲块有效，把所有空闲块串成“双向循环链表”。
 *    所有空闲块通过 avail（哨兵头结点）组织的双向循环链表管理。
 *
 * 三、分配策略：首次适应 first-fit
 *    从 avail 起沿空闲链表找到第一个 size >= 需求 的块：
 *      - 若剩余空间过小（放不下一个最小块）则整块分配；
 *      - 否则“分割”：本文件（教学版）采用“低地址部分分配给用户，高地址剩余部分
 *        作为新的空闲块留在表中”，便于阅读；
 *        ★ 注意教材算法 8.2 AllocBoundTag 相反：分配块取【高地址端】的 n+2 个字，
 *          剩余块留在低地址端（p->size -= size; f = FootLoc(p); p = f + 1;），
 *          考试答题必须按教材写法。详见 第8章_PPT课件要点与对照.md。
 *
 * 四、回收与合并
 *    释放某块时，先看“右邻块”是否空闲（用本块尾部之后的头部 tag 判断），
 *    再看“左邻块”是否空闲（用本块头部之前的尾部 tag 判断），空闲则合并，
 *    更新 size 与边界标识，再链入空闲表。
 *
 * 五、简化假设（教学版）
 *    - 用一块静态数组 pool 模拟连续内存，不做真正 malloc 系统调用。
 *    - 不做字节对齐优化；最小块判定以“能否容纳一个 head+footer”为界。
 *    - 不实现“存储紧缩”，仅演示分配/回收/合并的核心思想。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define POOL_SIZE 1024    /* 模拟内存池总大小（字节） */

/* 块头部 */
typedef struct Block
{
    int              tag;     /* 0 空闲 / 1 已分配 */
    int              size;    /* 整块大小（含头、尾、数据区） */
    struct Block    *llink;   /* 空闲链表前驱 */
    struct Block    *rlink;   /* 空闲链表后继 */
} Block;

/* 块尾部（边界标识） */
typedef struct Footer
{
    int tag;                  /* 与头部 tag 一致 */
    int size;                 /* 与头部 size 一致 */
} Footer;

static char  pool[POOL_SIZE]; /* 模拟的连续内存 */
static Block avail_node;      /* 空闲链表哨兵头结点 */
static Block *avail = &avail_node;

/* 在块 b 的尾部写入边界标识（tag + size 镜像） */
static void SetFooter(Block *b)
{
    Footer *f = (Footer *)((char *)b + b->size - sizeof(Footer));
    f->tag  = b->tag;
    f->size = b->size;
}

/* 把空闲块 b 链入空闲链表（插在 avail 之后，first-fit 从表头扫起） */
static void InsertFree(Block *b)
{
    b->llink = avail;
    b->rlink = avail->rlink;
    avail->rlink->llink = b;
    avail->rlink = b;
}

/* 把空闲块 b 从空闲链表摘除 */
static void RemoveFree(Block *b)
{
    b->llink->rlink = b->rlink;
    b->rlink->llink = b->llink;
}

/* 初始化：整个 pool 作为一个空闲块，链入 avail */
void InitBoundary(void)
{
    avail = &avail_node;
    avail->llink = avail->rlink = avail;   /* 空双向循环链表 */
    avail->tag = 1;                         /* 哨兵不视为真实块 */
    avail->size = 0;

    Block *b = (Block *)pool;
    b->size = POOL_SIZE;
    b->tag  = 0;
    SetFooter(b);
    InsertFree(b);
}

/* 首次适应分配：请求 n 字节数据区，返回数据区指针（失败返回 NULL） */
void *Allocate(int n)
{
    if (n <= 0) return NULL;
    int need = n + (int)sizeof(Block) + (int)sizeof(Footer);  /* 含头尾开销 */

    Block *p = avail->rlink;
    while (p != avail) {
        if (p->size >= need) {
            /* 剩余空间放不下一个最小空闲块 → 整块分配 */
            if (p->size - need <= (int)sizeof(Block) + (int)sizeof(Footer)) {
                RemoveFree(p);
                p->tag = 1;
                SetFooter(p);
                return (void *)((char *)p + sizeof(Block));
            }
            /* 否则分割：低地址部分 p 分配，高地址剩余 r 仍空闲 */
            Block *r = (Block *)((char *)p + need);
            r->size = p->size - need;
            r->tag  = 0;
            SetFooter(r);

            p->size = need;
            p->tag  = 1;
            SetFooter(p);

            /* 用 r 顶替 p 在空闲链表中的位置 */
            r->llink = p->llink; r->rlink = p->rlink;
            p->llink->rlink = r; p->rlink->llink = r;
            return (void *)((char *)p + sizeof(Block));
        }
        p = p->rlink;
    }
    return NULL;   /* 没有足够大的空闲块 */
}

/* 回收：释放数据区指针 ptr 所对应的块 */
void Free(void *ptr)
{
    if (!ptr) return;
    Block *b = (Block *)((char *)ptr - sizeof(Block));
    b->tag = 0;

    /* 1) 与右邻块合并 */
    char *rightAddr = (char *)b + b->size;
    if (rightAddr < pool + POOL_SIZE) {
        Block *rb = (Block *)rightAddr;
        if (rb->tag == 0) {            /* 右邻空闲 → 合并 */
            RemoveFree(rb);
            b->size += rb->size;
        }
    }
    /* 2) 与左邻块合并 */
    if ((char *)b > pool) {
        Footer *lf = (Footer *)((char *)b - sizeof(Footer));
        if (lf->tag == 0) {            /* 左邻空闲 → 合并 */
            Block *lb = (Block *)((char *)b - lf->size);
            RemoveFree(lb);
            lb->size += b->size;
            b = lb;
        }
    }
    SetFooter(b);
    InsertFree(b);
}

/* 打印当前所有空闲块（起始偏移、大小） */
void PrintFreeList(void)
{
    printf("  空闲块列表：");
    Block *p = avail->rlink;
    if (p == avail) { printf("(无空闲块)\n"); return; }
    while (p != avail) {
        int offset = (int)((char *)p - pool);
        printf("[偏移%d, 大小%d] ", offset, p->size);
        p = p->rlink;
    }
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    printf("========== 8.1 边界标识法（首次适应 + 邻块合并）演示 ==========\n");
    InitBoundary();
    printf("初始状态：\n");
    PrintFreeList();

    void *p1 = Allocate(100);
    printf("分配 100 字节 (p1) 后：\n");
    PrintFreeList();

    void *p2 = Allocate(200);
    printf("再分配 200 字节 (p2) 后：\n");
    PrintFreeList();

    Free(p1);
    printf("释放 p1 后（此时 p1 右邻 p2 仍占用，仅 p1 单独空闲）：\n");
    PrintFreeList();

    Free(p2);
    printf("再释放 p2 后（与左邻 p1 合并，且与尾部剩余块合并，恢复整块）：\n");
    PrintFreeList();

    return 0;
}
