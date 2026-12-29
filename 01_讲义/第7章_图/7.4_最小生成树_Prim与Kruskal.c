/*
 * ============================================================================
 * 第7章 图 —— 7.4 最小生成树：Prim 算法 与 Kruskal 算法
 * 对应教材：7.4.1 最小生成树 / 7.4.2 Prim / 7.4.3 Kruskal
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、最小生成树 MST 是什么
 *    连通网的所有生成树中，各边权值之和最小的生成树。性质：含 n 个顶点、n-1 条边、
 *    无环、连通。构造 MST 的两大经典算法：Prim（加点）与 Kruskal（加边）。
 *
 * 二、Prim 算法（顶点归并法，适合稠密图）
 *    思想：初始 U={u0}，每次从“U 与 V-U 之间的割边”中选权最小的一条，把对应顶点并入 U，
 *          直到 U 含全部顶点。用 closedge[] 维护“U 到各未入 U 顶点的最小边”。
 *    复杂度：O(n^2)（与边数 e 无关，稠密图友好）。
 *
 * 三、Kruskal 算法（边归并法，适合稀疏图）
 *    思想：把边按权值升序排序，依次考察每条边；若它的两顶点分属不同连通分量（并查集判断），
 *          则选入 MST，否则舍弃（会成环）。直到选满 n-1 条边。
 *    复杂度：O(e log e)（瓶颈在排序）。
 *
 * 四、并查集（Kruskal 判环用）
 *    parent[] 记录每个顶点的根；Find 查根，Union 合并两棵树。保证所选边不会构成环。
 * ============================================================================
 */

#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define MAXVEX    100
#define INFINITY  65535
#define OK        1
#define ERROR     0
#define TRUE      1
#define FALSE     0
typedef int   Status;
typedef char  VertexType;
typedef int   ArcType;

/* 邻接矩阵图 */
typedef struct
{
    VertexType vexs[MAXVEX];
    ArcType    arcs[MAXVEX][MAXVEX];
    int        vexnum;
    int        arcnum;
} MGraph;

/* 边结构（Kruskal 用） */
typedef struct
{
    int u, v, w;   /* 边 (u,v) 及其权值 w */
} Edge;

/* 并查集 */
static int parent[MAXVEX];

int LocateVex(const MGraph *G, VertexType v)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->vexs[i] == v) return i;
    return -1;
}

void InitMGraph(MGraph *G, int vexnum, const VertexType vexs[])
{
    G->vexnum = vexnum; G->arcnum = 0;
    for (int i = 0; i < vexnum; i++) {
        G->vexs[i] = vexs[i];
        for (int j = 0; j < vexnum; j++)
            G->arcs[i][j] = (i == j) ? 0 : INFINITY;
    }
}

void AddArc(MGraph *G, VertexType v1, VertexType v2, ArcType w)
{
    int i = LocateVex(G, v1), j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;
    G->arcs[i][j] = w; G->arcs[j][i] = w; G->arcnum++;
}

/* ---------- 并查集操作 ---------- */
int Find(int x)
{
    while (parent[x] != x) x = parent[x];   /* 沿父指针找到根 */
    return x;
}
void Union(int x, int y)
{
    parent[x] = y;                          /* 把 x 的根挂到 y 的根下 */
}

/* ---------- Prim 算法：从 start 顶点出发构造 MST ---------- */
void Prim(const MGraph *G, int start)
{
    int lowcost[MAXVEX];   /* lowcost[i]：当前 U 到顶点 i 的最小边权 */
    int adj[MAXVEX];       /* adj[i]：该最小边在 U 中的另一端顶点 */
    int inU[MAXVEX] = {0}; /* 标记顶点是否已并入 U */
    int total = 0;

    inU[start] = TRUE;
    for (int i = 0; i < G->vexnum; i++) {
        lowcost[i] = G->arcs[start][i];
        adj[i] = start;
    }

    printf("Prim 选边过程（起点 %c）：\n", G->vexs[start]);
    for (int cnt = 1; cnt < G->vexnum; cnt++) {
        /* 在未入 U 的顶点中找 lowcost 最小者 */
        int min = INFINITY, k = -1;
        for (int i = 0; i < G->vexnum; i++)
            if (!inU[i] && lowcost[i] < min) { min = lowcost[i]; k = i; }
        if (k == -1) break;                 /* 图不连通 */

        printf("  选边 (%c, %c) 权=%d\n", G->vexs[adj[k]], G->vexs[k], min);
        total += min;
        inU[k] = TRUE;

        /* 用新入 U 的顶点 k 更新其余未入 U 顶点的最小边 */
        for (int i = 0; i < G->vexnum; i++)
            if (!inU[i] && G->arcs[k][i] < lowcost[i]) {
                lowcost[i] = G->arcs[k][i];
                adj[i] = k;
            }
    }
    printf("  Prim 生成树总权值 = %d\n", total);
}

/* ---------- Kruskal 算法 ---------- */
void Kruskal(const MGraph *G)
{
    Edge edges[MAXVEX * MAXVEX];
    int m = 0;

    /* 收集所有无向边（上三角即可，避免重复） */
    for (int i = 0; i < G->vexnum; i++)
        for (int j = i + 1; j < G->vexnum; j++)
            if (G->arcs[i][j] != 0 && G->arcs[i][j] != INFINITY) {
                edges[m].u = i; edges[m].v = j; edges[m].w = G->arcs[i][j];
                m++;
            }

    /* 边按权值升序排序（简单选择排序，教学够用） */
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (edges[j].w > edges[j + 1].w) {
                Edge t = edges[j]; edges[j] = edges[j + 1]; edges[j + 1] = t;
            }

    /* 初始化并查集：每个顶点自成一棵树 */
    for (int i = 0; i < G->vexnum; i++) parent[i] = i;

    printf("\nKruskal 选边过程：\n");
    int cnt = 0, total = 0;
    for (int i = 0; i < m && cnt < G->vexnum - 1; i++) {
        int ru = Find(edges[i].u);
        int rv = Find(edges[i].v);
        if (ru != rv) {                     /* 分属不同连通分量 → 不会成环 */
            Union(ru, rv);
            printf("  选边 (%c, %c) 权=%d\n",
                   G->vexs[edges[i].u], G->vexs[edges[i].v], edges[i].w);
            total += edges[i].w;
            cnt++;
        }
    }
    printf("  Kruskal 生成树总权值 = %d\n", total);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    MGraph G;
    VertexType vexs[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    InitMGraph(&G, 6, vexs);
    AddArc(&G, 'A', 'B', 6);
    AddArc(&G, 'A', 'C', 1);
    AddArc(&G, 'A', 'D', 5);
    AddArc(&G, 'B', 'C', 5);
    AddArc(&G, 'C', 'D', 5);
    AddArc(&G, 'C', 'E', 3);
    AddArc(&G, 'C', 'F', 6);
    AddArc(&G, 'D', 'E', 2);
    AddArc(&G, 'E', 'F', 6);

    printf("========== 7.4 最小生成树 Prim 与 Kruskal 演示 ==========\n");
    Prim(&G, 0);        /* 从顶点 A(下标0) 开始 */
    Kruskal(&G);
    return 0;
}
