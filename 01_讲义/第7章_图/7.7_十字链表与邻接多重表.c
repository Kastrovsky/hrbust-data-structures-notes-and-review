/* 7.7 十字链表与邻接多重表 —— 配套演示
 * 对照讲义：7.7_十字链表与邻接多重表.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 7.7.exe 7.7_十字链表与邻接多重表.c
 *
 * 十字链表用的有向图：4 顶点 A B C D，5 条弧 A→B A→C B→D C→D D→A
 * 邻接多重表用的无向图取课件第 39 页的 6 条边：
 *   (a,b) (a,d) (c,d) (c,b) (c,e) (e,b)，顶点 a b c d e 编号 0~4
 */
#include <stdio.h>
#include <stdlib.h>

/* ======================= 一、十字链表（有向图） ======================= */

typedef struct ArcBox {
    int tailvex, headvex;              /* 弧尾、弧头顶点下标 */
    struct ArcBox *hlink, *tlink;      /* 同弧头链（入弧）、同弧尾链（出弧） */
} ArcBox;

typedef struct {
    char data;
    ArcBox *firstin, *firstout;
} VexNode;

#define NV 4
static VexNode OL[NV] = {
    {'A', NULL, NULL}, {'B', NULL, NULL}, {'C', NULL, NULL}, {'D', NULL, NULL}
};

/* 尾插，保证链上顺序与边的给出顺序一致，便于对账 */
static void AddArc(int t, int h) {
    ArcBox *e = (ArcBox *)malloc(sizeof(ArcBox));
    ArcBox **p;
    if (e == NULL) return;
    e->tailvex = t;
    e->headvex = h;
    e->hlink = NULL;
    e->tlink = NULL;

    for (p = &OL[t].firstout; *p != NULL; p = &(*p)->tlink) { }  /* 挂到出弧链尾 */
    *p = e;

    for (p = &OL[h].firstin; *p != NULL; p = &(*p)->hlink) { }   /* 挂到入弧链尾 */
    *p = e;
}

static void ShowOL(void) {
    int i;
    ArcBox *p;
    /* 表头直接给整串：中文为多字节，用 %-Ns 补空格按字节算，对不齐 */
    printf("  顶点 出弧链（= 邻接表）      入弧链（= 逆邻接表）\n");
    for (i = 0; i < NV; i++) {
        printf("  %-6c ", OL[i].data);
        for (p = OL[i].firstout; p != NULL; p = p->tlink)
            printf("%c→%c ", OL[p->tailvex].data, OL[p->headvex].data);
        printf("%-6s", "");
        printf("  ");
        for (p = OL[i].firstin; p != NULL; p = p->hlink)
            printf("%c→%c ", OL[p->tailvex].data, OL[p->headvex].data);
        printf("\n");
    }
}

/* ======================= 二、邻接多重表（无向图） ======================= */

typedef struct EBox {
    int mark;
    int ivex, jvex;
    struct EBox *ilink, *jlink;
} EBox;

typedef struct {
    char data;
    EBox *firstedge;
} VexBox;

#define NU 5
static VexBox AM[NU] = {
    {'a', NULL}, {'b', NULL}, {'c', NULL}, {'d', NULL}, {'e', NULL}
};

/* 取 e 中"属于顶点 v"的那个链域地址（插入时用） */
static EBox **SlotOf(EBox *e, int v) {
    return (e->ivex == v) ? &e->ilink : &e->jlink;
}

/* 取 e 中"属于顶点 v"的链域的值（遍历时用） */
static EBox *NextOf(EBox *e, int v) {
    return (e->ivex == v) ? e->ilink : e->jlink;
}

static EBox *EList[16];   /* 按插入顺序记录，便于按原顺序打印 */
static int ECount = 0;

static void AddEdge(int i, int j) {
    EBox *e = (EBox *)malloc(sizeof(EBox));
    EBox **p;
    if (e == NULL) return;
    e->mark = 0;
    e->ivex = i;
    e->jvex = j;
    e->ilink = NULL;
    e->jlink = NULL;

    EList[ECount++] = e;
    for (p = &AM[i].firstedge; *p != NULL; p = SlotOf(*p, i)) { }   /* 挂到 i 的边链尾 */
    *p = e;
    for (p = &AM[j].firstedge; *p != NULL; p = SlotOf(*p, j)) { }   /* 挂到 j 的边链尾 */
    *p = e;
}

static void ShowAM(void) {
    int i;
    EBox *p;
    printf("  %-6s %s\n", "顶点", "依附于它的边链");
    for (i = 0; i < NU; i++) {
        printf("  %-6c ", AM[i].data);
        for (p = AM[i].firstedge; p != NULL; p = NextOf(p, i)) {
            printf("(%c,%c) ", AM[p->ivex].data, AM[p->jvex].data);
        }
        printf("\n");
    }
    printf("\n  %-8s %-6s %-6s %-8s %s\n", "边结点", "ivex", "jvex", "ilink→", "jlink→");
    for (i = 0; i < ECount; i++) {
        p = EList[i];
        printf("  %-8s %-6c %-6c %-8s %s\n", "E",
               AM[p->ivex].data, AM[p->jvex].data,
               p->ilink ? "有" : "空", p->jlink ? "有" : "空");
    }
}

int main(void) {
    printf("【一】十字链表：4 顶点 5 条弧 A→B A→C B→D C→D D→A\n");
    AddArc(0, 1);
    AddArc(0, 2);
    AddArc(1, 3);
    AddArc(2, 3);
    AddArc(3, 0);
    ShowOL();
    printf("\n  每条弧只出现一次（5 个弧结点），出弧链与入弧链各串起全部弧各一回\n\n");

    printf("【二】邻接多重表：无向图 6 条边，取课件第 39 页那组\n");
    AddEdge(0, 1);   /* a-b */
    AddEdge(0, 3);   /* a-d */
    AddEdge(2, 3);   /* c-d */
    AddEdge(2, 1);   /* c-b */
    AddEdge(2, 4);   /* c-e */
    AddEdge(4, 1);   /* e-b */
    ShowAM();
    printf("\n  6 条边只有 6 个边结点（邻接表要 12 个），删一条边不必找它的孪生结点\n");
    return 0;
}
