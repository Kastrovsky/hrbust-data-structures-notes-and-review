/* 07_第七章_图作业.c —— 第七章作业四道大题的验算程序
 *
 * 覆盖：
 *   第 1 题  n 个顶点连通无向图 / 强连通有向图 / 弱连通有向图的边数极值
 *   第 2 题  Kruskal 构造最小生成树（12 条边、7 个顶点）
 *   第 3 题  AOE 网：事件最早/最迟发生时间、关键活动、关键路径与最短工期
 *   第 4 题  有向网的 DFS / BFS 序列 + Dijkstra 求 a 到各点最短路径
 *
 * 编译：gcc -Wall -Wextra -std=c11 07_第七章_图作业.c -o 07
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define INF 0x3f3f3f3f

/* ==================== 第 2 题：Kruskal ==================== */

#define KV 7            /* 顶点数，编号 1..7 */
#define KE 12           /* 边数 */

/* 边：u、v 为两端点，w 为权值 */
typedef struct { int u, v, w; } Edge;

/* 并查集父数组，find 时路径压缩 */
static int parent[KV + 1];

/* 并查集查找：返回 x 所在集合的代表元；带路径压缩，均摊近常数 */
static int Find(int x)
{
    if (parent[x] != x) parent[x] = Find(parent[x]);
    return parent[x];
}

/* 并查集合并：把两个集合连起来；返回 1 表示原本不在同一集合（可加入），0 表示会成环 */
static int Union(int a, int b)
{
    int ra = Find(a), rb = Find(b);
    if (ra == rb) return 0;
    parent[ra] = rb;
    return 1;
}

/* 按权值升序的边表，顺序即 Kruskal 的扫描顺序（手算已核对） */
static Edge kEdges[KE] = {
    {1, 6,  4}, {2, 3,  5}, {1, 7,  6}, {6, 7,  7},
    {2, 4,  8}, {4, 3, 10}, {2, 5, 12}, {5, 4, 15},
    {1, 2, 18}, {6, 4, 20}, {1, 5, 23}, {6, 5, 25}
};

/* Kruskal 演示：按权值从小到大扫边，用并查集判环，凑够 KV-1 条即停。
 * 无参数、无返回；结果直接打印，供与手算逐步对照。 */
static void DemoKruskal(void)
{
    int i, picked = 0, total = 0;

    printf("【第 2 题】Kruskal 构造最小生成树（7 个顶点，需选 6 条边）\n");
    printf("  按权值升序扫描：\n");

    for (i = 1; i <= KV; i++) parent[i] = i;   /* 每个顶点各自成一个集合 */

    for (i = 0; i < KE && picked < KV - 1; i++) {
        Edge e = kEdges[i];
        if (Union(e.u, e.v)) {
            picked++;
            total += e.w;
            printf("    ✓ 选 (%d,%d) 权 %2d   —— 第 %d 条，累计 %d\n",
                   e.u, e.v, e.w, picked, total);
        } else {
            printf("    ✗ 弃 (%d,%d) 权 %2d   —— 两端已连通，加入会成环\n",
                   e.u, e.v, e.w);
        }
    }
    printf("  最小生成树总权 = %d\n", total);
}

/* ==================== 第 3 题：AOE 关键路径 ==================== */

#define AV 6            /* 事件数，编号 1..6 */
#define AA 8            /* 活动数 */

/* 活动：从 u 到 v，持续时间 d，名字 name */
typedef struct { int u, v, d; const char *name; } Act;

/* AOE 网的活动表（与题图 A~H 一一对应） */
static Act acts[AA] = {
    {1, 2, 3, "A"}, {1, 3, 2, "B"}, {2, 4, 2, "C"}, {2, 5, 3, "D"},
    {3, 4, 4, "E"}, {3, 6, 3, "F"}, {4, 6, 2, "G"}, {5, 6, 1, "H"}
};

/* 拓扑序（本例是简单的 1→2→3→4→5→6，手算已核对） */
static int topo[AV] = {1, 2, 3, 4, 5, 6};

/* AOE 演示：正向推 ve（最早），逆向推 vl（最迟），再逐活动算 e/l，e==l 即关键活动。
 * 无参数、无返回；打印三张表：事件 ve/vl、活动 e/l、关键路径。 */
static void DemoAOE(void)
{
    int ve[AV + 1], vl[AV + 1];
    int i, j, dur;

    for (i = 1; i <= AV; i++) ve[i] = 0;

    /* 正向：ve[v] = max(ve[u] + d) */
    for (i = 0; i < AV; i++) {
        int v = topo[i];
        for (j = 0; j < AA; j++)
            if (acts[j].u == v && ve[acts[j].v] < ve[v] + acts[j].d)
                ve[acts[j].v] = ve[v] + acts[j].d;
    }

    dur = ve[AV];                     /* 汇点的 ve 就是最短工期 */
    for (i = 1; i <= AV; i++) vl[i] = dur;

    /* 逆向：vl[u] = min(vl[v] - d) */
    for (i = AV - 1; i >= 0; i--) {
        int u = topo[i];
        for (j = 0; j < AA; j++)
            if (acts[j].u == u && vl[u] > vl[acts[j].v] - acts[j].d)
                vl[u] = vl[acts[j].v] - acts[j].d;
    }

    printf("\n【第 3 题】AOE 网（6 个事件，8 项活动）\n");
    printf("  事件    ve(最早)   vl(最迟)   vl-ve\n");
    for (i = 1; i <= AV; i++)
        printf("   v%-2d      %2d         %2d        %2d%s\n",
               i, ve[i], vl[i], vl[i] - ve[i],
               (vl[i] - ve[i] == 0) ? "   ← 关键事件" : "");

    printf("\n  活动  起点→终点  时长    e(最早)  l(最迟)   时差\n");
    for (j = 0; j < AA; j++) {
        int e = ve[acts[j].u];
        int l = vl[acts[j].v] - acts[j].d;
        printf("   %s     v%d→v%d     %d       %2d       %2d      %2d%s\n",
               acts[j].name, acts[j].u, acts[j].v, acts[j].d,
               e, l, l - e, (e == l) ? "   ← 关键活动" : "");
    }

    printf("\n  关键路径：");
    for (j = 0; j < AA; j++)
        if (ve[acts[j].u] == vl[acts[j].v] - acts[j].d)
            printf("%s(v%d→v%d) ", acts[j].name, acts[j].u, acts[j].v);
    printf("\n  最短工期 = %d\n", dur);
}

/* ==================== 第 4 题：DFS / BFS / Dijkstra ==================== */

#define GV 7            /* 顶点 a..g，对应下标 0..6 */

static const char *vName = "abcdefg";

/* 邻接矩阵：mw[i][j] 为弧 i→j 的权值，INF 表示无弧 */
static int mw[GV][GV];

/* 邻接表（供 DFS/BFS 用）：ajHead[i] 是 i 的第一条出边下标，-1 表示无出边 */
static int ajHead[GV];
static int ajNext[64], ajTo[64];
static int ajCnt;

/* 建图：把题图的 11 条弧分别写进邻接矩阵与邻接表。
 * 邻接表按字母序插入，保证 DFS/BFS 序列可复现。
 * 注意最后一条 g→b 权 4：它使 b→e→g→b 成环，是第 (3) 问的陷阱。
 * 无参数、无返回。 */
static void BuildNet(void)
{
    /* 11 条弧：a→b15 a→c2 a→d12 b→e6 c→e8 c→f4 d→f5 d→g3 e→g9 f→g10 g→b4 */
    static const int E[11][3] = {
        {0, 1, 15}, {0, 2,  2}, {0, 3, 12}, {1, 4,  6}, {2, 4,  8},
        {2, 5,  4}, {3, 5,  5}, {3, 6,  3}, {4, 6,  9}, {5, 6, 10},
        {6, 1,  4}
    };
    int i, j;

    for (i = 0; i < GV; i++) {
        ajHead[i] = -1;
        for (j = 0; j < GV; j++) mw[i][j] = INF;
    }
    ajCnt = 0;

    /* 反向插入，使邻接表顺着字母序出链 */
    for (i = 10; i >= 0; i--) {
        int u = E[i][0], v = E[i][1], w = E[i][2];
        mw[u][v] = w;
        ajTo[ajCnt] = v;
        ajNext[ajCnt] = ajHead[u];
        ajHead[u] = ajCnt++;
    }
}

static int visited[GV];

/* DFS 递归：从 u 出发深搜，访问到的顶点依次写进 out，k 是写入位置指针 */
static void DfsRec(int u, char *out, int *k)
{
    int e;
    visited[u] = 1;
    out[(*k)++] = vName[u];
    for (e = ajHead[u]; e != -1; e = ajNext[e]) {
        int v = ajTo[e];
        if (!visited[v]) DfsRec(v, out, k);   /* 注意：本题沿用矩阵权值，DFS 不看权 */
    }
}

/* DFS 演示：从 a 出发，输出一条深度优先遍历序列 */
static void DemoDFS(void)
{
    char out[GV + 1];
    int k = 0, i;

    for (i = 0; i < GV; i++) visited[i] = 0;
    DfsRec(0, out, &k);
    out[k] = '\0';
    printf("\n【第 4 题(1)】DFS 序列（从 a 出发，邻接表按字母序）：%s\n", out);
}

/* BFS 演示：从 a 出发，用数组当队列，输出层次遍历序列 */
static void DemoBFS(void)
{
    int q[GV], head = 0, tail = 0, i, k = 0;
    char out[GV + 1];

    for (i = 0; i < GV; i++) visited[i] = 0;
    visited[0] = 1;
    q[tail++] = 0;
    while (head < tail) {
        int u = q[head++], e;
        out[k++] = vName[u];
        for (e = ajHead[u]; e != -1; e = ajNext[e]) {
            int v = ajTo[e];
            if (!visited[v]) { visited[v] = 1; q[tail++] = v; }
        }
    }
    out[k] = '\0';
    printf("【第 4 题(1)】BFS 序列（从 a 出发，邻接表按字母序）：%s\n", out);
}

/* Dijkstra 演示：从 a 出发求到各点最短路径，逐轮打印 dist 与选中点。
 * 无参数、无返回；输出可直接抄进作业的过程表。 */
static void DemoDijkstra(void)
{
    int dist[GV], done[GV], prev[GV];
    int i, j, round;

    for (i = 0; i < GV; i++) {
        dist[i] = INF;
        done[i] = 0;
        prev[i] = -1;
    }
    dist[0] = 0;

    /* 先把源点的出边松弛一轮，否则首轮选不出任何点 */
    for (j = 0; j < GV; j++)
        if (mw[0][j] < INF) { dist[j] = mw[0][j]; prev[j] = 0; }
    done[0] = 1;

    printf("\n【第 4 题(2)】Dijkstra 求 a 到各点最短路径\n");
    printf("  轮次  选中点  dist: ");
    for (i = 0; i < GV; i++) printf("%c   ", vName[i]);
    printf("\n");

    for (round = 1; round < GV; round++) {
        int u = -1, best = INF;
        for (i = 0; i < GV; i++)
            if (!done[i] && dist[i] < best) { best = dist[i]; u = i; }
        if (u < 0) break;
        done[u] = 1;

        /* 松弛 u 的出边 */
        for (j = 0; j < GV; j++)
            if (mw[u][j] < INF && !done[j] && dist[u] + mw[u][j] < dist[j]) {
                dist[j] = dist[u] + mw[u][j];
                prev[j] = u;
            }

        printf("   %d     %c      ", round, vName[u]);
        for (i = 0; i < GV; i++) {
            if (dist[i] >= INF) printf("∞   ");
            else                printf("%-3d ", dist[i]);
        }
        printf("\n");
    }

    printf("\n  终点  最短距离  路径（逆推）\n");
    for (i = 1; i < GV; i++) {
        char buf[32];
        int k = 0, p = i;
        while (p != -1 && k < 30) { buf[k++] = vName[p]; p = prev[p]; }
        buf[k] = '\0';
        /* 反转 */
        for (j = 0; j < k / 2; j++) { char t = buf[j]; buf[j] = buf[k - 1 - j]; buf[k - 1 - j] = t; }
        printf("   %c      %2d       %s\n", vName[i], dist[i], buf);
    }
}

/* 拓扑排序演示：Kahn 算法——反复取出入度为 0 的顶点。
 * 若排出的顶点数少于 GV，说明剩下的顶点互相牵制，图上存在回路。
 * 本题 g→b 与 b→e→g 构成回路，正好用这一步把它暴露出来。
 * 无参数、无返回。 */
static void DemoTopo(void)
{
    int indeg[GV], i, e, k = 0, head = 0, tail = 0;
    int q[GV];
    char out[GV + 2];

    for (i = 0; i < GV; i++) indeg[i] = 0;
    for (i = 0; i < GV; i++)
        for (e = ajHead[i]; e != -1; e = ajNext[e])
            indeg[ajTo[e]]++;

    for (i = 0; i < GV; i++)
        if (indeg[i] == 0) q[tail++] = i;

    while (head < tail) {
        int u = q[head++];
        out[k++] = vName[u];
        for (e = ajHead[u]; e != -1; e = ajNext[e]) {
            int v = ajTo[e];
            if (--indeg[v] == 0) q[tail++] = v;
        }
    }
    out[k] = '\0';

    printf("\n【第 4 题(3)】拓扑排序（Kahn 算法，反复取入度为 0 的点）\n");
    printf("  排出顶点数 %d / %d，序列：%s\n", k, GV, (k > 0) ? out : "（空）");
    if (k < GV) {
        printf("  排不进来的顶点：");
        for (i = 0; i < GV; i++)
            if (indeg[i] > 0) printf("%c(入度仍为%d) ", vName[i], indeg[i]);
        printf("\n  → 存在回路 b→e→g→b（g→b 4 + b→e 6 + e→g 9），"
               "该图不是 DAG，不存在拓扑序列\n");
    } else {
        printf("  → 该图是 DAG，上面这个序列即合法拓扑序列\n");
    }
}

/* ==================== 第 1 题：边数极值 ==================== */

/* 打印 n 个顶点三种图的边数极值公式与 n=5 的具体数值。
 * 无参数、无返回。 */
static void DemoEdgeCount(void)
{
    int n = 5;
    printf("【第 1 题】n 个顶点的边数极值（取 n=%d 举例）\n", n);
    printf("  连通无向图    ：最多 n(n-1)/2 = %d ，最少 n-1 = %d\n",
           n * (n - 1) / 2, n - 1);
    printf("  强连通有向图  ：最多 n(n-1)   = %d ，最少 n   = %d\n",
           n * (n - 1), n);
    printf("  弱连通有向图  ：最多 n(n-1)   = %d ，最少 n-1 = %d\n",
           n * (n - 1), n - 1);
}

/* 主函数：按题号顺序跑四个演示，数据全部写死，不读输入 */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    BuildNet();

    DemoEdgeCount();
    DemoKruskal();
    DemoAOE();
    DemoDFS();
    DemoBFS();
    DemoDijkstra();
    DemoTopo();

    return 0;
}
