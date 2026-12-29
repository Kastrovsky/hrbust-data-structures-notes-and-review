/*
 * ============================================================================
 * 第7章 图 —— 7.6 拓扑排序 与 关键路径
 * 对应教材：7.6.1 AOV 网与拓扑排序 / 7.6.2 AOE 网与关键路径
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、AOV 网与拓扑排序
 *    AOV 网：用顶点表示“活动”、有向边表示“活动间的优先关系”的有向无环图(DAG)。
 *    拓扑排序：构造一个线性序列，使若 <i,j> 有边，则 i 必排在 j 之前。
 *    算法(Kahn)：反复找“入度为 0”的顶点输出并从图中删去它及其出边；直至全部输出。
 *    若最终输出顶点数 < 总顶点数，说明存在环（无法拓扑排序）。
 *
 * 二、AOE 网与关键路径
 *    AOE 网：用顶点表示“事件”、有向边表示“活动”、边权表示“活动持续时间”的 DAG。
 *    关键路径：从源点到汇点的最长路径（决定整个工程的最短完工时间）。
 *    求法四个时间：
 *      ve(i) 事件 i 最早发生时间；vl(i) 事件 i 最迟发生时间。
 *      ee(k) 活动 k 最早开始 = ve(其起点)；el(k) 活动 k 最迟开始 = vl(其终点)-活动时长。
 *      ee == el 的活动为“关键活动”，由关键活动连成的路径即关键路径。
 *
 * 三、复杂度
 *    拓扑排序 O(n+e)；求关键路径在拓扑序基础上 O(n+e)。两者都要求 DAG。
 * ============================================================================
 */

#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define MAXVEX  100
#define OK      1
#define ERROR   0
#define TRUE    1
#define FALSE   0
typedef int   Status;
typedef char  VertexType;

/* 有向图（拓扑排序用 0/1 表示有无边；关键路径用权值表示活动时长，0 表示无边） */
typedef struct
{
    VertexType vexs[MAXVEX];
    int        arcs[MAXVEX][MAXVEX];
    int        vexnum;
    int        arcnum;
} DGraph;

int LocateVex(const DGraph *G, VertexType v)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->vexs[i] == v) return i;
    return -1;
}

void InitDGraph(DGraph *G, int vexnum, const VertexType vexs[])
{
    G->vexnum = vexnum; G->arcnum = 0;
    for (int i = 0; i < vexnum; i++) {
        G->vexs[i] = vexs[i];
        for (int j = 0; j < vexnum; j++) G->arcs[i][j] = 0;
    }
}

void AddDirArc(DGraph *G, VertexType v1, VertexType v2, int w)
{
    int i = LocateVex(G, v1), j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;
    G->arcs[i][j] = w; G->arcnum++;
}

/* 拓扑排序：返回序列到 topo[]，返回 1 表示无环、0 表示有环 */
int TopologicalSort(const DGraph *G, int topo[])
{
    int indeg[MAXVEX] = {0};
    for (int i = 0; i < G->vexnum; i++)
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[i][j] > 0) indeg[j]++;

    int stack[MAXVEX], top = -1;
    for (int i = 0; i < G->vexnum; i++)
        if (indeg[i] == 0) stack[++top] = i;   /* 入度为 0 入栈 */

    int cnt = 0;
    while (top >= 0) {
        int v = stack[top--];
        topo[cnt++] = v;                       /* 输出顶点 */
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[v][j] > 0 && --indeg[j] == 0)
                stack[++top] = j;              /* 删边后入度归零则入栈 */
    }
    return (cnt == G->vexnum) ? 1 : 0;         /* 是否全部输出 = 是否无环 */
}

/* ---------- AOV 拓扑排序演示 ---------- */
void DemoTopoSort(void)
{
    DGraph G;
    VertexType vexs[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    InitDGraph(&G, 6, vexs);
    AddDirArc(&G, 'A', 'B', 1);
    AddDirArc(&G, 'A', 'C', 1);
    AddDirArc(&G, 'B', 'D', 1);
    AddDirArc(&G, 'C', 'D', 1);
    AddDirArc(&G, 'C', 'E', 1);
    AddDirArc(&G, 'D', 'F', 1);
    AddDirArc(&G, 'E', 'F', 1);

    int topo[MAXVEX];
    printf("AOV 网拓扑排序：\n");
    if (TopologicalSort(&G, topo)) {
        printf("  一个合法拓扑序列：");
        for (int i = 0; i < G.vexnum; i++) printf("%c ", G.vexs[topo[i]]);
        printf("\n");
    } else {
        printf("  图中存在环，无法拓扑排序！\n");
    }
}

/* ---------- AOE 关键路径演示 ---------- */
void DemoCriticalPath(void)
{
    DGraph G;
    /* 用数字字符 '0'~'5' 表示 6 个事件 */
    VertexType vexs[6] = {'0', '1', '2', '3', '4', '5'};
    InitDGraph(&G, 6, vexs);
    /* 活动(边)及持续时间 */
    AddDirArc(&G, '0', '1', 3);
    AddDirArc(&G, '0', '2', 2);
    AddDirArc(&G, '1', '3', 4);
    AddDirArc(&G, '2', '3', 1);
    AddDirArc(&G, '2', '4', 5);
    AddDirArc(&G, '3', '5', 6);
    AddDirArc(&G, '4', '5', 3);

    int topo[MAXVEX], ve[MAXVEX], vl[MAXVEX];
    printf("\nAOE 网关键路径：\n");
    if (!TopologicalSort(&G, topo)) {
        printf("  存在环，无法求关键路径！\n");
        return;
    }

    /* 1) 正向求 ve：按拓扑序，ve[j]=max(ve[i]+w(i,j)) */
    for (int i = 0; i < G.vexnum; i++) ve[i] = 0;
    for (int t = 0; t < G.vexnum; t++) {
        int u = topo[t];
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0 && ve[u] + G.arcs[u][v] > ve[v])
                ve[v] = ve[u] + G.arcs[u][v];
    }

    /* 2) 反向求 vl：初值=汇点 ve，vl[i]=min(vl[j]-w(i,j)) */
    int sink = topo[G.vexnum - 1];
    for (int i = 0; i < G.vexnum; i++) vl[i] = ve[sink];
    for (int t = G.vexnum - 1; t >= 0; t--) {
        int u = topo[t];
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0 && vl[u] > vl[v] - G.arcs[u][v])
                vl[u] = vl[v] - G.arcs[u][v];
    }

    printf("  事件最早/最迟时间：\n");
    for (int i = 0; i < G.vexnum; i++)
        printf("    事件 %c: ve=%d, vl=%d\n", G.vexs[i], ve[i], vl[i]);

    /* 3) 逐活动求 ee/el，ee==el 即关键活动 */
    printf("  活动   ee   el  slack  关键?\n");
    for (int u = 0; u < G.vexnum; u++)
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0) {
                int ee = ve[u];
                int el = vl[v] - G.arcs[u][v];
                printf("   %c->%c  %3d  %3d  %3d   %s\n",
                       G.vexs[u], G.vexs[v], ee, el, el - ee,
                       (ee == el) ? "是" : "否");
            }
    printf("  关键路径长度(工程最短工期) = %d\n", ve[sink]);
}

/* ---------- 课堂原图 1：6 顶点 AOV 网（第 104 页）拓扑排序 ---------- */
void DemoTopoSortSlide(void)
{
    DGraph G;
    VertexType vexs[6] = {'0', '1', '2', '3', '4', '5'};
    InitDGraph(&G, 6, vexs);
    AddDirArc(&G, '0', '1', 1);
    AddDirArc(&G, '0', '2', 1);
    AddDirArc(&G, '0', '3', 1);
    AddDirArc(&G, '2', '4', 1);
    AddDirArc(&G, '3', '4', 1);
    AddDirArc(&G, '5', '3', 1);
    AddDirArc(&G, '5', '4', 1);

    int topo[MAXVEX];
    printf("\n【课堂原图】6 顶点 AOV 网拓扑排序：\n");
    if (TopologicalSort(&G, topo)) {
        printf("  输出序列：");
        for (int i = 0; i < G.vexnum; i++)
            printf("v%c%s", G.vexs[topo[i]], (i + 1 == G.vexnum) ? "\n" : " ");
        printf("  共 %d 个顶点 = n，无环，排序正常结束\n", G.vexnum);
        printf("  （具体顺序由压栈次序决定，手算与程序不同都合法）\n");
    } else {
        printf("  图中存在环，无法拓扑排序！\n");
    }
}

/* ---------- 课堂原图 2：9 事件 11 活动 AOE 网（第 105~110 页） ---------- */
/* 沿关键活动做 DFS，枚举所有从源点到汇点的关键路径 */
static void DfsCritical(const DGraph *G, int u, int sink,
                        int crit[MAXVEX][MAXVEX], int path[], int depth)
{
    path[depth] = u;
    if (u == sink) {
        printf("  关键路径：");
        for (int i = 0; i <= depth; i++)
            printf("%c%s", G->vexs[path[i]], (i == depth) ? "\n" : " -> ");
        return;
    }
    for (int v = 0; v < G->vexnum; v++)
        if (crit[u][v]) DfsCritical(G, v, sink, crit, path, depth + 1);
}

void DemoAoe11(void)
{
    /* 顶点 '1'~'9' 对应事件 1~9，1 为源点、9 为汇点 */
    DGraph G;
    VertexType vexs[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    InitDGraph(&G, 9, vexs);
    AddDirArc(&G, '1', '2', 6);   /* a1  */
    AddDirArc(&G, '1', '3', 4);   /* a2  */
    AddDirArc(&G, '1', '4', 5);   /* a3  */
    AddDirArc(&G, '2', '5', 1);   /* a4  */
    AddDirArc(&G, '3', '5', 1);   /* a5  */
    AddDirArc(&G, '4', '6', 2);   /* a6  */
    AddDirArc(&G, '5', '7', 9);   /* a7  */
    AddDirArc(&G, '5', '8', 7);   /* a8  */
    AddDirArc(&G, '6', '8', 4);   /* a9  */
    AddDirArc(&G, '7', '9', 2);   /* a10 */
    AddDirArc(&G, '8', '9', 4);   /* a11 */

    int topo[MAXVEX], ve[MAXVEX], vl[MAXVEX];
    int key[MAXVEX][MAXVEX] = {{0}};   /* key[u][v]=1 表示该弧为关键活动 */
    int path[MAXVEX];

    printf("\n【课堂原图】9 事件 11 活动 AOE 网关键路径：\n");
    if (!TopologicalSort(&G, topo)) {
        printf("  存在环，无法求关键路径！\n");
        return;
    }

    /* ① 正向：ve[j] = max(ve[j], ve[i] + w) —— 等所有前驱都完工 */
    for (int i = 0; i < G.vexnum; i++) ve[i] = 0;
    for (int t = 0; t < G.vexnum; t++) {
        int u = topo[t];
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0 && ve[u] + G.arcs[u][v] > ve[v])
                ve[v] = ve[u] + G.arcs[u][v];
    }

    /* ② 逆向：vl[i] = min(vl[i], vl[j] - w) —— 不拖累任一后继 */
    int sink = topo[G.vexnum - 1];
    for (int i = 0; i < G.vexnum; i++) vl[i] = ve[sink];
    for (int t = G.vexnum - 1; t >= 0; t--) {
        int u = topo[t];
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0 && vl[v] - G.arcs[u][v] < vl[u])
                vl[u] = vl[v] - G.arcs[u][v];
    }

    printf("  事件    ve   vl  余量\n");
    for (int i = 0; i < G.vexnum; i++)
        printf("   v%c   %3d  %3d  %3d\n", G.vexs[i], ve[i], vl[i], vl[i] - ve[i]);

    /* ③ 逐活动：e = ve(弧尾)，l = vl(弧头) - 时长；l-e == 0 即关键活动 */
    printf("  活动   e    l   l-e  关键?\n");
    for (int u = 0; u < G.vexnum; u++)
        for (int v = 0; v < G.vexnum; v++)
            if (G.arcs[u][v] > 0) {
                int e  = ve[u];
                int l  = vl[v] - G.arcs[u][v];
                int is = (e == l);
                key[u][v] = is;
                printf("  %c->%c  %3d  %3d  %3d   %s\n",
                       G.vexs[u], G.vexs[v], e, l, l - e, is ? "是 ★" : "否");
            }

    /* ④ 关键活动串起来就是关键路径，可能不止一条 */
    DfsCritical(&G, topo[0], sink, key, path, 0);
    printf("  工程最短工期 = ve(v%c) = %d\n", G.vexs[sink], ve[sink]);
}

/* =====================================================================
 * 课堂思考题（第 114 / 116 / 118 页）
 *   思考题 2：8 顶点有向图 —— DFS / BFS / 拓扑序 / 1→8 最短路径
 *   思考题 3：V0–V5 有向网 —— DFS / BFS / Dijkstra 逐轮填表
 * 说明：为使程序输出与手算逐字对得上，邻接点一律按顶点下标从小到大取；
 *       拓扑排序改用“入度为 0 的顶点中取最小下标”，保证序列唯一。
 * ===================================================================== */

#define INF 0x3f3f3f3f          /* 用足够大的整数代表 ∞，加边权不会溢出 */

/* ---------- 深度优先遍历（递归版） ---------- */
static void DfsOrder(const DGraph *G, int u, int visited[], int seq[], int *cnt)
{
    visited[u] = 1;
    seq[(*cnt)++] = u;
    for (int v = 0; v < G->vexnum; v++)
        if (G->arcs[u][v] > 0 && !visited[v])
            DfsOrder(G, v, visited, seq, cnt);
}

/* ---------- 广度优先遍历（队列版） ---------- */
static void BfsOrder(const DGraph *G, int s, int seq[], int *cnt)
{
    int visited[MAXVEX] = {0};
    int queue[MAXVEX], head = 0, tail = -1;
    visited[s] = 1;
    queue[++tail] = s;                          /* 起点入队 */
    *cnt = 0;
    while (head <= tail) {
        int u = queue[head++];                  /* 出队即访问 */
        seq[(*cnt)++] = u;
        for (int v = 0; v < G->vexnum; v++)
            if (G->arcs[u][v] > 0 && !visited[v]) {
                visited[v] = 1;
                queue[++tail] = v;              /* 未访问的邻接点全部入队 */
            }
    }
}

/* ---------- Kahn 拓扑排序的“最小下标优先”版 ---------- */
static int TopoMinFirst(const DGraph *G, int topo[])
{
    int indeg[MAXVEX] = {0}, cnt = 0;
    for (int i = 0; i < G->vexnum; i++)
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[i][j] > 0) indeg[j]++;
    for (int step = 0; step < G->vexnum; step++) {
        int pick = -1;
        for (int i = 0; i < G->vexnum; i++)
            if (indeg[i] == 0) { pick = i; break; }   /* 取最小的零入度点 */
        if (pick < 0) return 0;                       /* 卡住 = 有环 */
        topo[cnt++] = pick;
        indeg[pick] = -1;                             /* 标记已输出 */
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[pick][j] > 0) indeg[j]--;     /* 删去它的出边 */
    }
    return 1;
}

/* ---------- Dijkstra：dist[] 最短距离、pre[] 前驱下标 ---------- */
static void Dijkstra(const DGraph *G, int s, int dist[], int pre[])
{
    int done[MAXVEX] = {0};
    for (int i = 0; i < G->vexnum; i++) { dist[i] = INF; pre[i] = -1; }
    dist[s] = 0;
    for (int j = 0; j < G->vexnum; j++)            /* 起点先松驰一轮 */
        if (G->arcs[s][j] > 0) { dist[j] = G->arcs[s][j]; pre[j] = s; }
    done[s] = 1;                                   /* 源点直接并入 S */

    for (int round = 1; round < G->vexnum; round++) {
        int vj = -1;
        for (int i = 0; i < G->vexnum; i++)        /* 在 V-S 中挑 D 最小者 */
            if (!done[i] && dist[i] < INF && (vj < 0 || dist[i] < dist[vj])) vj = i;
        if (vj < 0) break;                         /* 剩下的都不可达 */
        done[vj] = 1;
        for (int j = 0; j < G->vexnum; j++)        /* 以 vj 为中转松弛 */
            if (G->arcs[vj][j] > 0 && dist[vj] + G->arcs[vj][j] < dist[j]) {
                dist[j] = dist[vj] + G->arcs[vj][j];
                pre[j]  = vj;
            }
    }
}

/* ---------- 顺着 pre[] 回溯，打印 (V0,V4,V3) 形式的路径 ----------
 * 参数 vp：顶点名前缀，思考题 3 传 "V"，思考题 2 传 ""
 */
static void PrintPath(const DGraph *G, const int pre[], int s, int v, const char *vp)
{
    char buf[MAXVEX];
    int n = 0, cur = v;
    while (cur >= 0 && n < MAXVEX) { buf[n++] = G->vexs[cur]; cur = pre[cur]; }
    if (cur >= 0 || n == 0) { printf("不可达"); return; }
    (void)s;                                       /* 路径由 pre 链自然终止于源点 */
    printf("(");
    for (int i = n - 1; i >= 0; i--) printf("%s%c%s", vp, buf[i], i ? "," : "");
    printf(")");
}

/* ---------- 思考题 2：8 顶点有向图（第 114 页） ---------- */
void DemoThinking2(void)
{
    DGraph G;
    VertexType vexs[8] = {'1', '2', '3', '4', '5', '6', '7', '8'};
    InitDGraph(&G, 8, vexs);
    AddDirArc(&G, '1', '2', 6);
    AddDirArc(&G, '1', '4', 1);
    AddDirArc(&G, '1', '6', 50);
    AddDirArc(&G, '2', '3', 43);
    AddDirArc(&G, '2', '4', 11);
    AddDirArc(&G, '2', '5', 6);
    AddDirArc(&G, '4', '5', 12);
    AddDirArc(&G, '6', '5', 1);
    AddDirArc(&G, '6', '7', 12);
    AddDirArc(&G, '5', '3', 38);
    AddDirArc(&G, '5', '7', 24);
    AddDirArc(&G, '3', '8', 8);
    AddDirArc(&G, '7', '8', 20);

    int seq[MAXVEX], cnt, visited[MAXVEX] = {0};
    int topo[MAXVEX], dist[MAXVEX], pre[MAXVEX];

    printf("\n【课堂思考题 2】8 个顶点的有向图（第 114 页）：\n");

    cnt = 0;
    DfsOrder(&G, LocateVex(&G, '1'), visited, seq, &cnt);
    printf("  (1) 深度优先遍历（从 1 出发）：");
    for (int i = 0; i < cnt; i++) printf("%c%s", G.vexs[seq[i]], (i + 1 == cnt) ? "\n" : " ");

    BfsOrder(&G, LocateVex(&G, '1'), seq, &cnt);
    printf("  (2) 广度优先遍历（从 1 出发）：");
    for (int i = 0; i < cnt; i++) printf("%c%s", G.vexs[seq[i]], (i + 1 == cnt) ? "\n" : " ");

    if (TopoMinFirst(&G, topo)) {
        printf("  (3) 一个拓扑序列：");
        for (int i = 0; i < G.vexnum; i++) printf("%c%s", G.vexs[topo[i]], (i + 1 == G.vexnum) ? "\n" : " ");
    } else {
        printf("  (3) 图中有环，排不出拓扑序列\n");
    }

    Dijkstra(&G, LocateVex(&G, '1'), dist, pre);
    int t = LocateVex(&G, '8');
    printf("  (4) 1 到 8 的最短路径长度 = %d，顶点序列 ", dist[t]);
    PrintPath(&G, pre, 0, t, "");
    printf("\n      各点 D 值：");
    for (int i = 0; i < G.vexnum; i++) {
        if (dist[i] >= INF) printf("%c=∞ ", G.vexs[i]);
        else                printf("%c=%d ", G.vexs[i], dist[i]);
    }
    printf("\n");
}

/* ---------- 思考题 3：V0–V5 有向网 + Dijkstra 逐轮填表（第 116/118 页） ---------- */
void DemoThinking3(void)
{
    DGraph G;
    VertexType vexs[6] = {'0', '1', '2', '3', '4', '5'};   /* 打印时前面加 V */
    InitDGraph(&G, 6, vexs);
    AddDirArc(&G, '0', '5', 100);
    AddDirArc(&G, '0', '4', 30);
    AddDirArc(&G, '0', '2', 10);
    AddDirArc(&G, '4', '5', 60);
    AddDirArc(&G, '4', '3', 20);
    AddDirArc(&G, '3', '5', 10);
    AddDirArc(&G, '2', '3', 50);
    AddDirArc(&G, '1', '2', 5);

    int seq[MAXVEX], cnt, visited[MAXVEX] = {0};
    printf("\n【课堂思考题 3】V0–V5 有向网（第 116 页，答案见第 118 页）：\n");
    printf("  边表：V0->V5:100 V0->V4:30 V0->V2:10 V4->V5:60 V4->V3:20 V3->V5:10 V2->V3:50 V1->V2:5\n");

    cnt = 0;
    DfsOrder(&G, LocateVex(&G, '0'), visited, seq, &cnt);
    printf("  (1) 深度优先遍历（从 V0 出发）：");
    for (int i = 0; i < cnt; i++) printf("V%c%s", G.vexs[seq[i]], (i + 1 == cnt) ? "\n" : " ");

    BfsOrder(&G, LocateVex(&G, '0'), seq, &cnt);
    printf("      广度优先遍历（从 V0 出发）：");
    for (int i = 0; i < cnt; i++) printf("V%c%s", G.vexs[seq[i]], (i + 1 == cnt) ? "\n" : " ");

    /* (2) 逐轮填表：表头一行 D(V1)..D(V5)，每行 = 本轮开始时的 D 值 + 本轮选中的 vj */
    int dist[MAXVEX], pre[MAXVEX], done[MAXVEX] = {0};
    for (int i = 0; i < G.vexnum; i++) { dist[i] = INF; pre[i] = -1; }
    dist[0] = 0;
    for (int j = 0; j < G.vexnum; j++)              /* V0 先松驰一轮，第 1 行的 D 值即为初始状态 */
        if (G.arcs[0][j] > 0) { dist[j] = G.arcs[0][j]; pre[j] = 0; }
    done[0] = 1;

    printf("  (2) 迪杰斯特拉逐轮填表（每行为本轮开始时的 D 值，vj 为本轮选中的点）：\n");
    printf("     i    D(V1)  D(V2)  D(V3)  D(V4)  D(V5)   vj\n");
    for (int round = 1; round < G.vexnum; round++) {
        int vj = -1;
        for (int i = 1; i <= 5; i++)
            if (!done[i] && dist[i] < INF && (vj < 0 || dist[i] < dist[vj])) vj = i;
        if (vj < 0) {
            printf("    轮次结束：V-S 中已无可选点（V1 由 V0 不可达，D 恒为 ∞）\n");
            break;
        }
        printf("    %2d   ", round);
        for (int i = 1; i <= 5; i++) {
            if (dist[i] >= INF) printf("    ∞ ");
            else                printf("%5d ", dist[i]);
        }
        printf("   V%c\n", G.vexs[vj]);
        done[vj] = 1;
        for (int j = 0; j < G.vexnum; j++)
            if (G.arcs[vj][j] > 0 && dist[vj] + G.arcs[vj][j] < dist[j]) {
                dist[j] = dist[vj] + G.arcs[vj][j];
                pre[j]  = vj;
            }
    }

    printf("  最终结果：\n");
    for (int i = 1; i < G.vexnum; i++) {
        printf("    V0 -> V%c ：", G.vexs[i]);
        if (dist[i] >= INF) printf("∞（不可达）\n");
        else {
            printf("%3d  ", dist[i]);
            PrintPath(&G, pre, 0, i, "V");
            printf("\n");
        }
    }
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    printf("========== 7.6 拓扑排序 与 关键路径 演示 ==========\n");
    DemoTopoSort();
    DemoCriticalPath();
    DemoTopoSortSlide();
    DemoAoe11();
    DemoThinking2();
    DemoThinking3();
    return 0;
}
