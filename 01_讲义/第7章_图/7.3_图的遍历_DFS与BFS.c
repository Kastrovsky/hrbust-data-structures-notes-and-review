/*
 * ============================================================================
 * 第7章 图 —— 7.3 图的遍历：深度优先 DFS 与广度优先 BFS
 * 对应教材：7.3 图的遍历（DFS / BFS）
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、遍历是什么
 *    从图中某一顶点出发，访遍图中其余顶点，使每个顶点仅被访问一次。
 *    为避免走回已访问顶点，必须设置 visited[] 访问标志数组。
 *
 * 二、DFS（深度优先搜索，类似树的先根遍历）
 *    步骤：访问当前顶点 → 依次对其未访问的邻接点递归 DFS。
 *    用递归（系统栈）实现最直观；时间复杂度 O(n+e)（邻接表）。
 *
 * 三、BFS（广度优先搜索，类似树的层序遍历）
 *    步骤：访问当前顶点并入队 → 出队一个顶点，将其所有未访问邻接点入队。
 *    借助“队列”保证“先被发现先扩展”；时间复杂度 O(n+e)。
 *
 * 四、关键参数与约定
 *    - visited[]：布尔数组，标记顶点是否已访问。
 *    - 非连通图需对每个未访问顶点再发起一次遍历（本例连通，演示一次即可）。
 *    - 邻接点遍历次序依赖边链表插入次序（头插），故序列与教材示例可能不同。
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
#define MAXQ    200      /* 队列容量（大于顶点数即可） */
#define OK      1
#define ERROR   0
#define TRUE    1
#define FALSE   0
typedef int   Status;
typedef char  VertexType;

/* 边结点 */
typedef struct ArcNode
{
    int            adjvex;
    struct ArcNode *nextarc;
    int            weight;
} ArcNode;

/* 顶点结点 */
typedef struct VNode
{
    VertexType data;
    ArcNode   *firstarc;
} VNode, AdjList[MAXVEX];

/* 邻接表图 */
typedef struct
{
    AdjList vertices;
    int     vexnum;
    int     arcnum;
} ALGraph;

/* 简单循环队列（BFS 用） */
typedef struct
{
    int data[MAXQ];
    int front;
    int rear;
} SqQueue;

/* ---------- 基本操作（自包含） ---------- */
int LocateVex(const ALGraph *G, VertexType v)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->vertices[i].data == v) return i;
    return -1;
}

void InitALGraph(ALGraph *G, int vexnum, const VertexType vexs[])
{
    G->vexnum = vexnum;
    G->arcnum = 0;
    for (int i = 0; i < vexnum; i++) {
        G->vertices[i].data = vexs[i];
        G->vertices[i].firstarc = NULL;
    }
}

void AddArc(ALGraph *G, VertexType v1, VertexType v2, int w)
{
    int i = LocateVex(G, v1);
    int j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;
    ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
    p->adjvex = j; p->weight = w;
    p->nextarc = G->vertices[i].firstarc;
    G->vertices[i].firstarc = p;
    ArcNode *q = (ArcNode *)malloc(sizeof(ArcNode));
    q->adjvex = i; q->weight = w;
    q->nextarc = G->vertices[j].firstarc;
    G->vertices[j].firstarc = q;
    G->arcnum++;
}

void DestroyALGraph(ALGraph *G)
{
    for (int i = 0; i < G->vexnum; i++) {
        ArcNode *p = G->vertices[i].firstarc;
        while (p) { ArcNode *t = p; p = p->nextarc; free(t); }
        G->vertices[i].firstarc = NULL;
    }
    G->vexnum = 0; G->arcnum = 0;
}

/* ---------- 队列操作 ---------- */
void InitQueue(SqQueue *Q) { Q->front = Q->rear = 0; }
void EnQueue(SqQueue *Q, int x) { Q->data[Q->rear++] = x; }
int  DeQueue(SqQueue *Q) { return Q->data[Q->front++]; }
int  QueueEmpty(const SqQueue *Q) { return Q->front == Q->rear; }

/* ---------- DFS（递归） ---------- */
static int visited[MAXVEX];   /* 访问标志，DFS 全程共享 */

void DFS(const ALGraph *G, int v)
{
    visited[v] = TRUE;
    printf("%c ", G->vertices[v].data);          /* 访问顶点 v */
    ArcNode *p = G->vertices[v].firstarc;
    while (p) {
        if (!visited[p->adjvex])                 /* 未访问则递归 */
            DFS(G, p->adjvex);
        p = p->nextarc;
    }
}

void DFSTraverse(const ALGraph *G)
{
    for (int i = 0; i < G->vexnum; i++) visited[i] = FALSE;  /* 重置标志 */
    for (int i = 0; i < G->vexnum; i++)
        if (!visited[i]) DFS(G, i);
    printf("\n");
}

/* ---------- BFS（队列） ---------- */
void BFSTraverse(const ALGraph *G)
{
    int vis[MAXVEX];
    for (int i = 0; i < G->vexnum; i++) vis[i] = FALSE;

    SqQueue Q; InitQueue(&Q);
    for (int i = 0; i < G->vexnum; i++) {
        if (!vis[i]) {
            vis[i] = TRUE;
            printf("%c ", G->vertices[i].data);
            EnQueue(&Q, i);
            while (!QueueEmpty(&Q)) {
                int v = DeQueue(&Q);
                ArcNode *p = G->vertices[v].firstarc;
                while (p) {
                    if (!vis[p->adjvex]) {
                        vis[p->adjvex] = TRUE;
                        printf("%c ", G->vertices[p->adjvex].data);
                        EnQueue(&Q, p->adjvex);
                    }
                    p = p->nextarc;
                }
            }
        }
    }
    printf("\n");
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
    AddArc(&G, 'A', 'B', 6);
    AddArc(&G, 'A', 'C', 1);
    AddArc(&G, 'A', 'D', 5);
    AddArc(&G, 'B', 'C', 5);
    AddArc(&G, 'C', 'D', 5);
    AddArc(&G, 'C', 'E', 3);
    AddArc(&G, 'C', 'F', 6);
    AddArc(&G, 'D', 'E', 2);
    AddArc(&G, 'E', 'F', 6);

    printf("========== 7.3 图的遍历 DFS 与 BFS 演示 ==========\n");
    printf("DFS 遍历序列："); DFSTraverse(&G);
    printf("BFS 遍历序列："); BFSTraverse(&G);

    DestroyALGraph(&G);
    return 0;
}
