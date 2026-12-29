/*
 * ============================================================================
 * 第7章 图 —— 7.1 图的邻接矩阵表示 MGraph
 * 对应教材：7.2.1 图的邻接矩阵（数组）存储表示
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、邻接矩阵是什么
 *    用一个二维数组 arcs[n][n] 存储顶点间的邻接关系：
 *      - 无权图：有边记 1，无边记 0。
 *      - 带权网：有边记权值 w，无边记 ∞（用一个大数 INFINITY 表示）。
 *    顶点本身存于一维数组 vexs[]，故 MGraph = 顶点表 + 边矩阵 + 顶点数 + 边数。
 *
 * 二、结构定义（严书风格）
 *    typedef struct {
 *        VertexType vexs[MAXVEX];          // 顶点表
 *        ArcType    arcs[MAXVEX][MAXVEX];  // 邻接矩阵
 *        int        vexnum, arcnum;        // 顶点数、边数
 *    } MGraph;
 *
 * 三、核心特性
 *    (1) 无向图的邻接矩阵一定是对称矩阵（arcs[i][j] == arcs[j][i]）。
 *    (2) 判断两顶点是否邻接：O(1)。
 *    (3) 求顶点 i 的度：扫描第 i 行（或列）的非零/非∞元素个数，O(n)。
 *    (4) 空间复杂度 O(n^2)，与边数无关，适合稠密图。
 *
 * 四、适用场景
 *    稠密图、需要频繁判断边是否存在、需要快速求顶点度。
 *    稀疏图用邻接表更省空间。
 * ============================================================================
 */

#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define MAXVEX    100      /* 最大顶点数 */
#define INFINITY  65535    /* 表示“无边”的权值上界 */
#define OK        1
#define ERROR     0
#define TRUE      1
#define FALSE     0
typedef int   Status;
typedef char  VertexType;  /* 顶点类型：用字母 A,B,C... 演示 */
typedef int   ArcType;     /* 边上权值类型 */

/* 邻接矩阵结构 */
typedef struct
{
    VertexType vexs[MAXVEX];            /* 顶点表 */
    ArcType    arcs[MAXVEX][MAXVEX];    /* 邻接矩阵 */
    int        vexnum;                  /* 当前顶点数 */
    int        arcnum;                  /* 当前边数 */
} MGraph;

/* 返回顶点 v 在顶点表中的下标，找不到返回 -1 */
int LocateVex(const MGraph *G, VertexType v)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->vexs[i] == v) return i;
    return -1;
}

/* 初始化邻接矩阵：对角线 0，其余 INFINITY（无边） */
void InitMGraph(MGraph *G, int vexnum, const VertexType vexs[])
{
    G->vexnum = vexnum;
    G->arcnum = 0;
    for (int i = 0; i < vexnum; i++) {
        G->vexs[i] = vexs[i];
        for (int j = 0; j < vexnum; j++)
            G->arcs[i][j] = (i == j) ? 0 : INFINITY;
    }
}

/* 添加一条无向边 (v1,v2)，权值 w（无向图要同时置两条对称边） */
void AddArc(MGraph *G, VertexType v1, VertexType v2, ArcType w)
{
    int i = LocateVex(G, v1);
    int j = LocateVex(G, v2);
    if (i < 0 || j < 0) return;
    G->arcs[i][j] = w;
    G->arcs[j][i] = w;     /* 无向图对称 */
    G->arcnum++;
}

/* 输出邻接矩阵、顶点信息与各顶点度数 */
void PrintMGraph(const MGraph *G)
{
    printf("顶点数 vexnum = %d，边数 arcnum = %d\n", G->vexnum, G->arcnum);
    printf("顶点表：");
    for (int i = 0; i < G->vexnum; i++) printf("%c ", G->vexs[i]);
    printf("\n\n邻接矩阵（inf 表示无边）：\n      ");
    for (int j = 0; j < G->vexnum; j++) printf("%5c", G->vexs[j]);
    printf("\n");
    for (int i = 0; i < G->vexnum; i++) {
        printf("%5c", G->vexs[i]);
        for (int j = 0; j < G->vexnum; j++) {
            if (G->arcs[i][j] == INFINITY) printf("%5s", "inf");
            else                           printf("%5d", G->arcs[i][j]);
        }
        printf("\n");
    }
    /* 顺便输出各顶点的度（无向图：第 i 行非 0 非∞ 的元素个数） */
    printf("\n各顶点度数：");
    for (int i = 0; i < G->vexnum; i++) {
        int deg = 0;
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[i][j] != 0 && G->arcs[i][j] != INFINITY) deg++;
        printf("%c:%d  ", G->vexs[i], deg);
    }
    printf("\n");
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

    /* 用同一张带权无向图贯穿第 7 章（顶点 A~F） */
    AddArc(&G, 'A', 'B', 6);
    AddArc(&G, 'A', 'C', 1);
    AddArc(&G, 'A', 'D', 5);
    AddArc(&G, 'B', 'C', 5);
    AddArc(&G, 'C', 'D', 5);
    AddArc(&G, 'C', 'E', 3);
    AddArc(&G, 'C', 'F', 6);
    AddArc(&G, 'D', 'E', 2);
    AddArc(&G, 'E', 'F', 6);

    printf("========== 7.1 邻接矩阵 MGraph 演示 ==========\n");
    PrintMGraph(&G);
    return 0;
}
