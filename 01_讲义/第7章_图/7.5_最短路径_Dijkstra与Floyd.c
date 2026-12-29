/*
 * ============================================================================
 * 第7章 图 —— 7.5 最短路径：Dijkstra 算法 与 Floyd 算法
 * 对应教材：7.5.1 单源最短路径 Dijkstra / 7.5.2 所有顶点对 Floyd
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、最短路径问题
 *    - 单源最短路径：求一个源点到其余各顶点的最短距离与路径 → Dijkstra。
 *    - 每对顶点间最短路径：求所有点对 → Floyd（也可对每个点跑 Dijkstra）。
 *
 * 二、Dijkstra 算法（单源，边权非负）
 *    思想：维护 dist[i]（源到 i 当前最短距离）、final[i]（是否已确定最短）、path[i]（前驱）。
 *          每轮从未确定顶点中选 dist 最小的 k，将其“锁定”（final[k]=1），
 *          再用 k 去松弛它的邻接点：dist[i] > dist[k]+w(k,i) 则更新。
 *    复杂度：O(n^2)。要求边权非负（有负权则失效）。
 *
 * 三、Floyd 算法（多源，动态规划）
 *    思想：递推 D(k)[i][j] = min(D(k-1)[i][j], D(k-1)[i][k]+D(k-1)[k][j])。
 *          即允许经过前 k 个顶点的条件下，i 到 j 的最短距离。
 *          三重循环即可，同时用 P[i][j] 记录路径前驱以便回溯。
 *    复杂度：O(n^3)。
 *
 * 四、路径回溯
 *    用前驱数组 path（Dijkstra）或 P（Floyd）递归打印：从源到目标沿前驱链回退。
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

/* ---------- Dijkstra 单源最短路径 ---------- */
void Dijkstra(const MGraph *G, int v0)
{
    int dist[MAXVEX];     /* 源到各点当前最短距离 */
    int path[MAXVEX];     /* 最短路径上前驱顶点 */
    int final_[MAXVEX];   /* 是否已确定最短路径 */

    for (int i = 0; i < G->vexnum; i++) {
        dist[i] = G->arcs[v0][i];
        final_[i] = 0;
        path[i] = (dist[i] != INFINITY && i != v0) ? v0 : -1;
    }
    final_[v0] = 1; dist[v0] = 0;

    for (int cnt = 1; cnt < G->vexnum; cnt++) {
        int min = INFINITY, k = -1;
        for (int i = 0; i < G->vexnum; i++)
            if (!final_[i] && dist[i] < min) { min = dist[i]; k = i; }
        if (k == -1) break;
        final_[k] = 1;
        for (int i = 0; i < G->vexnum; i++)
            if (!final_[i] && dist[k] + G->arcs[k][i] < dist[i]) {
                dist[i] = dist[k] + G->arcs[k][i];
                path[i] = k;
            }
    }

    printf("Dijkstra 从源点 %c 出发：\n", G->vexs[v0]);
    for (int i = 0; i < G->vexnum; i++) {
        if (dist[i] == INFINITY) {
            printf("  到 %c：不可达\n", G->vexs[i]);
        } else {
            /* 沿前驱 path[] 回溯，把路径顶点压栈后正序输出 */
            int stk[MAXVEX], top = -1;
            for (int k = i; k != -1; k = path[k]) stk[++top] = k;
            printf("  到 %c：距离=%2d  路径：", G->vexs[i], dist[i]);
            while (top >= 0) {
                printf("%c", G->vexs[stk[top]]);
                if (top > 0) printf("->");
                top--;
            }
            printf("\n");
        }
    }
}

/* 用前驱矩阵 P 递归回溯并打印 i 到 j 的最短路径（Floyd 用） */
static void PrintPathF(const MGraph *G, int P[][MAXVEX], int i, int j)
{
    if (i == j) { printf("%c", G->vexs[j]); return; }
    if (P[i][j] == -1) { printf("%c->%c", G->vexs[i], G->vexs[j]); return; }
    PrintPathF(G, P, i, P[i][j]);
    printf("->%c", G->vexs[j]);
}

/* ---------- Floyd 多源最短路径 ---------- */
void Floyd(const MGraph *G)
{
    int D[MAXVEX][MAXVEX];   /* 距离矩阵 */
    int P[MAXVEX][MAXVEX];   /* 路径前驱矩阵 */

    for (int i = 0; i < G->vexnum; i++)
        for (int j = 0; j < G->vexnum; j++) {
            D[i][j] = G->arcs[i][j];
            P[i][j] = (G->arcs[i][j] != INFINITY && i != j) ? i : -1;
        }

    /* 动态规划：依次允许经过顶点 k 中转 */
    for (int k = 0; k < G->vexnum; k++)
        for (int i = 0; i < G->vexnum; i++)
            for (int j = 0; j < G->vexnum; j++)
                if (D[i][k] != INFINITY && D[k][j] != INFINITY &&
                    D[i][k] + D[k][j] < D[i][j]) {
                    D[i][j] = D[i][k] + D[k][j];
                    P[i][j] = P[k][j];
                }

    printf("\nFloyd 最终距离矩阵（inf 表示不可达）：\n      ");
    for (int j = 0; j < G->vexnum; j++) printf("%5c", G->vexs[j]);
    printf("\n");
    for (int i = 0; i < G->vexnum; i++) {
        printf("%5c", G->vexs[i]);
        for (int j = 0; j < G->vexnum; j++)
            if (D[i][j] == INFINITY) printf("%5s", "inf");
            else                     printf("%5d", D[i][j]);
        printf("\n");
    }

    /* 打印源点 A(下标0) 到其余各点的真实最短路径 */
    printf("\n示例：A 到各点的最短路径（经前驱矩阵 P 回溯）：\n");
    for (int j = 0; j < G->vexnum; j++) {
        if (D[0][j] == INFINITY) {
            printf("  A->%c：不可达\n", G->vexs[j]);
        } else {
            printf("  A->%c：距离=%2d  路径：", G->vexs[j], D[0][j]);
            PrintPathF(G, P, 0, j);
            printf("\n");
        }
    }
}

/* ---------- 有向弧（上面的 AddArc 是对称的，这里只加单向一条） ---------- */
void AddArcDir(MGraph *G, VertexType v1, VertexType v2, ArcType w)
{
    int i = LocateVex(G, v1), j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;
    G->arcs[i][j] = w;          /* 只写 i -> j 一个方向，反向仍为 INFINITY */
    G->arcnum++;
}

/* 打印一个 dist 值：不可达时 INFINITY 打印成 inf，比 65535 直观 */
static void PrintDist(int d)
{
    if (d == INFINITY) printf("inf");
    else               printf("%d", d);
}

/* ============================================================================
 * DijkstraTrace：与 Dijkstra() 算法完全相同，但把每一轮的"锁定 + 松弛"打出来。
 * 用途：课堂上那道 6 顶点例题要求填 dist 表格，需要看中间过程而不是只看结果。
 * 参数：G 邻接矩阵图；v0 源点下标。
 * ============================================================================ */
void DijkstraTrace(const MGraph *G, int v0)
{
    int dist[MAXVEX], path[MAXVEX], final_[MAXVEX];
    int n = G->vexnum;

    for (int i = 0; i < n; i++) {
        dist[i]   = G->arcs[v0][i];                        /* 初值是"直达边权" */
        final_[i] = 0;
        path[i]   = (dist[i] != INFINITY && i != v0) ? v0 : -1;
    }
    final_[v0] = 1; dist[v0] = 0;                          /* 源点自身先锁定 */

    printf("初值 dist（源点直达，inf 表示无直达弧）：\n  ");
    for (int i = 0; i < n; i++) {
        printf("v%c=", G->vexs[i]);
        PrintDist(dist[i]);
        printf("  ");
    }
    printf("\n\n");

    int round = 0;
    while (1) {
        int k = -1, best = INFINITY;
        for (int i = 0; i < n; i++)                        /* ① 选未锁定中最小的 */
            if (!final_[i] && dist[i] < best) { best = dist[i]; k = i; }
        if (k < 0) break;                                  /* 剩下的都不可达 */
        final_[k] = 1;
        round++;
        printf("第%d轮：锁定 v%c（dist=%d）", round, G->vexs[k], dist[k]);

        int done = 0;
        for (int i = 0; i < n; i++) {                      /* ② 松弛它的邻接点 */
            if (!final_[i] && dist[k] + G->arcs[k][i] < dist[i]) {
                printf("%s v%c: ", done ? "；" : " → 松弛", G->vexs[i]);
                PrintDist(dist[i]);
                dist[i] = dist[k] + G->arcs[k][i];
                path[i] = k;
                printf(" → %d", dist[i]);
                done = 1;
            }
        }
        if (!done) printf(" → 无可松弛");
        printf("\n");
    }

    printf("\n最终结果：\n");
    for (int i = 0; i < n; i++) {
        printf("  v%c → v%c：", G->vexs[v0], G->vexs[i]);
        if (dist[i] == INFINITY) {
            printf("不可达\n");
        } else {
            int stk[MAXVEX], top = -1;
            for (int t = i; t != -1; t = path[t]) stk[++top] = t;
            printf("距离=%2d  路径：", dist[i]);
            while (top >= 0) {
                printf("v%c", G->vexs[stk[top]]);
                if (top > 0) printf(" → ");
                top--;
            }
            printf("\n");
        }
    }
}

/* ============================================================================
 * Demo65：课堂幻灯片 7.5.1 那道例题（6 顶点有向图，源点 v0）。
 *   弧：0→5(100) 0→4(30) 0→2(10) 4→5(60) 4→3(20) 3→5(10) 2→3(50) 1→2(5)
 * 说明：v1 只有出边 1→2、没有入边，所以从 v0 出发到不了 v1，是最容易被忽略的点。
 * ============================================================================ */
void Demo65(void)
{
    MGraph G;
    const VertexType vs[6] = {'0', '1', '2', '3', '4', '5'};

    InitMGraph(&G, 6, vs);
    AddArcDir(&G, '0', '5', 100);
    AddArcDir(&G, '0', '4',  30);
    AddArcDir(&G, '0', '2',  10);
    AddArcDir(&G, '4', '5',  60);
    AddArcDir(&G, '4', '3',  20);
    AddArcDir(&G, '3', '5',  10);
    AddArcDir(&G, '2', '3',  50);
    AddArcDir(&G, '1', '2',   5);

    printf("\n========== 课堂例题：6 顶点有向图的 Dijkstra（源点 v0）==========\n");
    printf("邻接矩阵（inf = 无弧）：\n      ");
    for (int j = 0; j < G.vexnum; j++) printf("%6c", G.vexs[j]);
    printf("\n");
    for (int i = 0; i < G.vexnum; i++) {
        printf("  v%c ", G.vexs[i]);
        for (int j = 0; j < G.vexnum; j++) {
            if (i == j)                  printf("%6s", "-");
            else if (G.arcs[i][j] == INFINITY) printf("%6s", "inf");
            else                         printf("%6d", G.arcs[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    DijkstraTrace(&G, 0);
}

/* ============================================================================
 * DemoV5：课堂幻灯片（第 80 页）那道 5 顶点图，源点 v0。
 *   弧：0→1(10) 0→3(30) 0→4(100) 1→2(50) 2→4(10) 3→2(20) 3→4(60)
 * 看点：v4 有 4 条候选路径 100(直连) / 90(经v3) / 70(经v1,v2) / 60(经v3,v2)，
 *       但算法里 dist[v4] 只经历 100→90→60 两次修改，70 从未成为 dist 的值。
 * ============================================================================ */
void DemoV5(void)
{
    MGraph G;
    const VertexType vs[5] = {'0', '1', '2', '3', '4'};

    InitMGraph(&G, 5, vs);
    AddArcDir(&G, '0', '1',  10);
    AddArcDir(&G, '0', '3',  30);
    AddArcDir(&G, '0', '4', 100);
    AddArcDir(&G, '1', '2',  50);
    AddArcDir(&G, '2', '4',  10);
    AddArcDir(&G, '3', '2',  20);
    AddArcDir(&G, '3', '4',  60);

    printf("\n========== 课堂例题：5 顶点图 v0 到 v1~v4 ==========\n");
    DijkstraTrace(&G, 0);
    printf("\n提示：v4 的 4 条候选路径是 100 / 90 / 70 / 60，\n");
    printf("      但 dist[v4] 只走 100 → 90 → 60，70 那条因 dist[v2] 已变 50 而作废。\n");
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

    printf("========== 7.5 最短路径 Dijkstra 与 Floyd 演示 ==========\n");
    Dijkstra(&G, 0);    /* 源点 A */
    Floyd(&G);

    Demo65();           /* 课堂幻灯片那道 6 顶点有向图例题 */
    DemoV5();           /* 课堂幻灯片第 80 页那道 5 顶点图 */
    return 0;
}
