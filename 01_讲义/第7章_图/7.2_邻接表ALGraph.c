/*
 * ============================================================================
 * 第7章 图 —— 7.2 图的邻接表表示 ALGraph
 * 对应教材：7.2.2 邻接表（链式）存储表示
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、邻接表是什么
 *    对图的每个顶点建立一个“单链表”，链表中结点表示依附于该顶点的边（或弧）。
 *    由两部分组成：
 *      - 顶点结点 VNode：存顶点信息 data + 指向第一条边的指针 firstarc。
 *      - 边结点 ArcNode：存邻接点位置 adjvex + 边权 info + 指向下一条边的 nextarc。
 *    所有顶点结点顺序存于邻接表 vertices[]，故 ALGraph = 顶点表数组 + 顶点数 + 边数。
 *
 * 二、结构定义（严书风格）
 *    typedef struct ArcNode {
 *        int            adjvex;   // 该边所指向的顶点在顶点表中的位置
 *        struct ArcNode *nextarc;  // 指向下一条边
 *        int            weight;    // 边上的权值（无向网）
 *    } ArcNode;
 *    typedef struct VNode {
 *        VertexType     data;      // 顶点信息
 *        ArcNode       *firstarc;  // 指向第一条依附该顶点的边
 *    } VNode, AdjList[MAXVEX];
 *    typedef struct {
 *        AdjList vertices; int vexnum, arcnum;
 *    } ALGraph;
 *
 * 三、核心特性
 *    (1) 无向图：边 (i,j) 在两个顶点的链表中各出现一次，故边结点数 = 2×边数。
 *    (2) 求顶点 i 的度：扫描其链表长度，O(边度)；比矩阵快（无需扫整行）。
 *    (3) 空间复杂度 O(n + e)，与边数成正比，适合稀疏图。
 *    (4) 有向图可建“出边表”（求入度不便）或“逆邻接表”（求入度方便）。
 *
 * 四、适用场景
 *    稀疏图、需要快速遍历某顶点的所有邻接点、DFS/BFS 的常用存储方式。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define MAXVEX  100      /* 最大顶点数 */
#define OK      1
#define ERROR   0
#define TRUE    1
#define FALSE   0
typedef int   Status;
typedef char  VertexType;  /* 顶点类型 */

/* 边结点 */
typedef struct ArcNode
{
    int            adjvex;   /* 该弧所指向的顶点在顶点表中的位置 */
    struct ArcNode *nextarc; /* 指向下一条弧 */
    int            weight;   /* 边上的权值（无向网） */
} ArcNode;

/* 顶点结点 */
typedef struct VNode
{
    VertexType data;         /* 顶点信息 */
    ArcNode   *firstarc;     /* 指向第一条依附该顶点的弧 */
} VNode, AdjList[MAXVEX];

/* 邻接表图 */
typedef struct
{
    AdjList vertices;        /* 邻接表 */
    int     vexnum;          /* 顶点数 */
    int     arcnum;          /* 边数 */
} ALGraph;

/* 返回顶点 v 在顶点表中的下标，找不到返回 -1 */
int LocateVex(const ALGraph *G, VertexType v)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->vertices[i].data == v) return i;
    return -1;
}

/* 初始化邻接表（清空各顶点链表） */
void InitALGraph(ALGraph *G, int vexnum, const VertexType vexs[])
{
    G->vexnum = vexnum;
    G->arcnum = 0;
    for (int i = 0; i < vexnum; i++) {
        G->vertices[i].data = vexs[i];
        G->vertices[i].firstarc = NULL;
    }
}

/* 添加一条无向边 (v1,v2)，权值 w（无向图要在两个顶点的链表各插入一个边结点） */
void AddArc(ALGraph *G, VertexType v1, VertexType v2, int w)
{
    int i = LocateVex(G, v1);
    int j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;

    /* 头插法：在顶点 i 的链表插入 (i -> j) */
    ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
    p->adjvex = j; p->weight = w;
    p->nextarc = G->vertices[i].firstarc;
    G->vertices[i].firstarc = p;

    /* 无向图对称：在顶点 j 的链表插入 (j -> i) */
    ArcNode *q = (ArcNode *)malloc(sizeof(ArcNode));
    q->adjvex = i; q->weight = w;
    q->nextarc = G->vertices[j].firstarc;
    G->vertices[j].firstarc = q;

    G->arcnum++;
}

/* 输出邻接表（每个顶点及它的边链表） */
void PrintALGraph(const ALGraph *G)
{
    printf("顶点数 vexnum = %d，边数 arcnum = %d\n", G->vexnum, G->arcnum);
    for (int i = 0; i < G->vexnum; i++) {
        printf("顶点 %c：", G->vertices[i].data);
        ArcNode *p = G->vertices[i].firstarc;
        while (p) {
            printf("-> %c(权%d) ", G->vertices[p->adjvex].data, p->weight);
            p = p->nextarc;
        }
        printf("\n");
    }
}

/* 释放所有边结点，避免内存泄漏 */
void DestroyALGraph(ALGraph *G)
{
    for (int i = 0; i < G->vexnum; i++) {
        ArcNode *p = G->vertices[i].firstarc;
        while (p) {
            ArcNode *t = p;
            p = p->nextarc;
            free(t);
        }
        G->vertices[i].firstarc = NULL;
    }
    G->vexnum = 0;
    G->arcnum = 0;
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    ALGraph G;
    VertexType vexs[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    InitALGraph(&G, 6, vexs);

    /* 与 7.1 同一张带权无向图 */
    AddArc(&G, 'A', 'B', 6);
    AddArc(&G, 'A', 'C', 1);
    AddArc(&G, 'A', 'D', 5);
    AddArc(&G, 'B', 'C', 5);
    AddArc(&G, 'C', 'D', 5);
    AddArc(&G, 'C', 'E', 3);
    AddArc(&G, 'C', 'F', 6);
    AddArc(&G, 'D', 'E', 2);
    AddArc(&G, 'E', 'F', 6);

    printf("========== 7.2 邻接表 ALGraph 演示 ==========\n");
    PrintALGraph(&G);

    DestroyALGraph(&G);
    return 0;
}
