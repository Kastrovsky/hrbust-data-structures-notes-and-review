# 第7章 图 · PPT 课件要点与对照

> 来源：学习资料/PPT课件文本/《数据结构》（C语言版-第2版）第7章 图_文本.md（共 37 页）；本章 PPT 要点与仓库现有讲解的对照补充。

---

## 一、PPT 逐节要点

### 7.1 图的定义和术语 —— ADT Graph（PPT 第 1–2 页）

- 数据对象 V：具相同特性的数据元素的集合，称为**顶点集**；数据关系 R = {VR}，VR = { <v,w> | v,w∈V 且 P(v,w) }，其中 <v,w> 表示从 v 到 w 的**弧**，谓词 P(v,w) 定义了弧 <v,w> 的意义或信息。
- **ADT Graph 的 13 个基本操作（PPT 第 2 页）**：`MakeGraph(V, VR)`、`FreeGraph(G)`、`LocateVex(G, v)`、`GetVex(G, v)`、`PutVex(G, v, value)`、`FirstAdjvex(G, v)`、`NextAdjvex(G, v)`、`Insertvex(G, v)`、`Deletevex(G, v)`、`InsertArc(G, v, w)`、`DeleteArc(G, v, w)`、`DFSTrav(G, Visit())`、`BFSTrav(G, visit())`。
  - 细节：`FirstAdjvex`/`NextAdjvex` 在**没有邻接顶点时返回 nullP**；`InsertArc`/`DeleteArc` 对**无向图会自动增删对称弧**；`Deletevex` 要删除顶点及其相关弧。

### 7.2.1 数组（邻接矩阵）表示法（PPT 第 3–7 页）

- `typedef enum { DG, DN, UDG, UDN } GraphKind;`——{有向图, 有向网, 无向图, 无向网}（D=directed、G=graph、N=network、U=undirected）。
- 类型（PPT 第 3 页）：`typedef struct ArcCell { VRType adj; InfoType info; } ArcCell, **AdjMatrix;`（无权图用 1/0 表示相邻否，带权图存权值）；第 5 页的另一版本为 `typedef VRType **AdjMatrix;`，结构体是
  `typedef struct { VexType *vexs; AdjMatrix arcs; int n, a; GraphKind kind; int *visited; int *curs; } MGraph;`
  （第 3 页版本还多一个"内置计数器" `int count;`）。PPT 约定**顶点类型 VexType 默认是 char**。
- **算法 7.1 `CreateGraph(GraphKind kind, VexType *V, int n, ArcInfo *A, int e)`**：图的数组表示法的**统一构造接口**，按 kind 分派到 `CreateDG / CreateDN / CreateUDG / CreateUDN`（UDN 即算法 7.2）。参数里 e 条边/弧以**三元组序列**给出。
- **动态分配（PPT 第 5–6 页）**：`INFINITY` 作权值最大值；邻接矩阵是**二重指针**，由 `callocAdjMatrix(n)` 先 malloc 长度 n 的指针向量，再逐行 `calloc(n, sizeof(ArcCell))`。PPT 解释动机：C 的二维数组是静态存储分配、每行首尾相接，而二重指针**可按需分配存储空间**，访问机制与二维数组相同（可写 `p[i][j]`）。顶点向量、`visited`、`curs` 都按顶点个数动态分配；`curs` 是**迭代位标向量**，用来支持 `FirstAdjVex`、`NextAdjVex` 等基本操作。
- **算法 7.2 `CreateUDN(VexType *V, int n, ArcInfo *A, int e)`（第 7 页）**：设置 n、a、kind=UDN → 分配并填充 `vexs` → `G->arcs = callocAdjMatrix(n)` → 分配 `visited`、`curs` → **把邻接矩阵全部初始化为 INFINITY** → 对每个三元组由 `LocateVex` 求 i、j，执行 `G->arcs[i][j].adj = G->arcs[j][i].adj = A[k].weight;`（**一对对称弧同时赋值**）。
- PPT 例题（第 4、7 页）：无向网顶点 "ABCDE"，边三元组序列 `{{A,B,5},{E,C,4},{C,D,3},{D,A,8},{B,C,2},{E,B,7}}`；第 3 页给出 G1（4 顶点有向图，矩阵不对称）与 G2（5 顶点无向图，矩阵对称）的存储结构对照。

### 7.2.2 邻接表（PPT 第 8 页）

- 邻接表是图的**链式存储结构**：对每个顶点建立一条单链表，第 i 条链表中的结点表示**依附于顶点 vi 的边**（对有向图是**以 vi 为尾的弧**）。
- `typedef struct ArcNode { int adjvex; ArcNode *nextarc; WeightType weight; InfoType info; } ArcNode, *ArcNP;`
  `typedef struct { VexType data; ArcNode *firstarc; } VNode, *AdjList;`
  `typedef struct { AdjList vexs; int n, a; GraphKind kind; int *visited; ArcNP *curs; } *ALGraph;`
  （`curs` 这里是**邻接表迭代指针动态数组**；`info` 域"讨论中常忽略"。）
- PPT 第 8 页展示了**算法 7.3 构造有向图 G2 的过程**与 G2 的邻接表形态（未列出函数体）。

### 7.2.3 十字链表（PPT 第 9–10 页）

- 十字链表是**有向图**的另一种存储结构，可看作**邻接表和逆邻接表的合并集成**。
- 术语：弧 = 有向边；v→w 的弧中 **v 是弧尾、w 是弧头**，该弧是 v 的**出弧**、w 的**入弧**。
- 结点结构：**表头结点** 3 个域——`data`、`Firstin`（入弧链头指针）、`Firstout`（出弧链头指针）；**弧结点** 4 个基本域——`tailvex`、`headvex`（弧尾、弧头顶点在表头向量中的下标）、`hlink`（同弧头链）、`tlink`（同弧尾链）。
- **算法 7.4 `MakeDG(char *v, int n, ArcInfo *ve, int e)`**：分配结构记录与 `xlist` 表头向量并初始化 `firstin = firstout = NULL`；逐条弧求 i（弧尾）、j（弧头），分配弧结点存 `tailvex=i`、`headvex=j`；`p->hlink = G->xlist[j].firstin;`、`p->tlink = G->xlist[i].firstout;`，再 `G->xlist[j].firstin = G->xlist[i].firstout = p;`——即**总在入弧链、出弧链的表头插入**。
- **PPT 的两处对比（第 9 页）**：① 与**算法 5.4 稀疏矩阵十字链表**相比，稀疏矩阵的非零元必须按行、列号**递增有序**插入，而有向图的每条弧只需分别属于同弧头链、同弧尾链，**链中不必有序**，可在链头插入，较简单；② **入弧链表 ⇔ 逆邻接表，出弧链表 ⇔ 邻接表**；图的十字链表还可看成**邻接矩阵的链式表示**（弧稀疏时邻接矩阵近似稀疏矩阵，十字链表是其压缩存储）。
- PPT 例题：4 个顶点、7 条弧的有向图，弧（尾-头对）序列 `{{D,C}, {A,C}, {D,B}, {C,D}, {D,A}, {C,A}, {A,B}}`，顶点序列 {A, B, C, D}。

### 图的遍历：DFS（算法 7.5，PPT 第 11–13 页）

- **树与图的比较（第 11 页）**：树——有根、父子关系（有向）、子树是划分的互不相交、可先/中/后序与层次遍历；图——无根、平等相邻关系（有向或无向）、子图可相交重叠、只有深度优先/广度优先搜索遍历。而且**图比树多两条边，回路导致重复可达；无向图的相邻是相互的，也导致重复可达**。
- **DFS 要点（第 11 页）**：遍历要求"每个顶点访问 1 次且仅 1 次"，靠**打标记区分访问与否**；对连通图：(1) 到达 v 即访问并打 `Visited` 标记；(2) 对 v 的每个邻接顶点发起**1 次且仅 1 次**搜索——先 `FirstAdjVex(v)` 取首个，再 `NextAdjVex(v)` 逐个，依次**递归**深度优先搜索。PPT 用"单兵突进，有多远走多远"形容 DFS，与 BFS 的"步步为营"对照。
- **`DFS(Graph G, int v)`**：`G->visited[v]=Visited; VisitFunc(v);` 然后 `for (w=FirstAdjVex(G,v); w>=0; w=NextAdjVex(G,v)) if (UNVisited==G->visited[w]) DFS(G,w);`——用**全局函数变量 `VisitFunc`** 使 DFS 省略函数参数。
- **算法 7.5 的主控 `DFSTrav(G, Visit)`（第 13 页）**：`VisitFunc = Visit;` → 初始化访问标志 → `for (v=0; v<G->n; ++v) if (UNVISITED==G->visited[v]) DFS(G, v);`。PPT 明确："DFS 只遍历一个连通图，DFSTrav 在检测到顶点未被访问时调用 DFS，**实现了对任意图的深度优先搜索遍历**"。例题为图 7.3 的无向图 G3：**13 个顶点、分属 3 个连通子图**，从 0 号 A、3 号 D、6 号 G 各调用一次 DFS。
- **序列不唯一（PPT 第 12 页明确提示）**："形式上算法与具体存储结构无关，但从迭代操作获得的邻接顶点的次序实际上**与存储结构以及顶点的边（弧）的相对存储位置有关**"，因此 DFS 序列不唯一。演示给出的深度优先序列为 V1 V2 V3 V4 V5 V6 V7 V8。

### 图的遍历：BFS（算法 7.6，PPT 第 14–15 页）

- **策略（第 14 页）**：广度优先遍历"**由近到远，步步为营**"。访问一个顶点后依次访问它的所有邻接顶点，且"**先被访问的顶点的邻接点先于后被访问的顶点的邻接点被访问**"；以首访顶点为核心，其邻接顶点围成第一圈，再由邻接关系逐步外扩成第二圈、第三圈……直到最外圈。
- **三步架构**：(1) 访问任一指定顶点并令其**入队**；(2) 让排头顶点**出队**，依次对它的未访问邻接顶点访问并入队；(3) 重复第 (2) 步直到队列空——这就构成对指定顶点所有可达顶点的 BFS 基本架构；剩下不可达的顶点可仿照算法 7.5 逐个对未访问顶点发起 BFS。
- **`BFSTraverse(Graph G, Status (*Visit)(int))`（第 15 页）**：初始化 `visited` 为 UNVisited → `Q = InitQueue()` → 外层 `for (v=0; v<G->n; v++)` 找未访问顶点：置 Visited、`Visit(v)`、`EnQueue(Q, v)`；内层 `while (!QueueEmpty(Q))`：`u = DeQueue(Q)`，`for (w=FirstAdjVex(G,u); w>=0; w=NextAdjVex(G,u))` 对未访问的 w 打标记、访问、入队；最后 `FreeQueue(Q)`。
- 例题为 6 个顶点 A~F 的有向图，**广度优先序列 ACFDBE**；PPT 明确"显然该有向图的广度优先序列是**不唯一**的，相邻顶点的获取次序不同会导致访问序列的变化"。
- PPT 留了两道**思考题**：(1) 为什么没用递归算法实现广度优先遍历？能不能？(2) 如果把辅助队列换成栈，还是图的遍历算法吗？如果是，属于一种什么搜索策略？

### 深度优先生成森林（算法 7.7，PPT 第 16–18 页）

- 无向图的**深度优先生成森林不唯一**，与**图的存储结构、顶点的存储位置和边的表示方式**有关。图 7.15(c) 给出 G3（3 个连通分量）的一个深度优先生成森林，其存储采用**孩子兄弟二叉链表 `CSTree`**（`data`、`firstChild`、`nextSib`）。
- **`DFSForest(Graph G, CSTree T)`（主控）**：初始化访问标志；对每个未访问顶点 v，新建结点 `*p = { Getvex(G,v), NULL, NULL }`；若 T 为空则 `T = p`，否则 `q->nextSib = p;`（把各连通分量的生成树根串成**兄弟链**）；再 `q = DFSTree(G, v, p);` 完成该连通分量生成树的构造。
- **`DFSTree(Graph G, int v, CSTree T)`**：`G->visited[v] = Visited;` 用 `Status first = TRUE;` 区分"**第一个孩子用 firstChild、其余孩子用 nextSib**"；对 v 的每个未访问邻接点 w 建结点后递归调用 `q = DFSTree(G, w, q);`。
- PPT 提醒："**图 G 没有给定存储结构**，但可调用求首邻接顶点、求下一邻接顶点的基本操作。这影响所构建的森林 T 的形态"，并要求"理解函数返回值的作用机理"。

### 最小生成树（7.4.3，PPT 第 19–25 页）

- **1. 普里姆算法（算法 7.9，第 19–22 页）**——由连通网 G=(V,E) 构造最小生成树 T（G 的连通无回路子网）的三步：
  1. 从顶点 vi 开始，T 初始为只含 vi 且无边的图，T = ({vi}, {})；
  2. 找出集合 U（已入选 T 的顶点集）与 V−U 之间**权值最小的边** (uj, vk)（简称最小边），加入 T，把 vk 移入 U，并**更新** vk'、vk'' 与 U 顶点之间的最小边；
  3. 重复 (2) 直到 U = V，T 即为所求。
  - 实现路线（**与仓库写法最大的不同**）：`MGraph MiniSpanTree_PRIM(MGraph G, VexType u)`——`T = InitMGraph(G->vexs, G->n, UDN)` 初建"只含 G 的顶点但无边"的 T；`Heap H = InitHeap(G->n)` 建容量为顶点数的**空小顶堆**；辅助数组 `closedge[j]` 含 `adjIdx`（当前最小边在 U 中的另一端）与 `lowcost`（当前最小边权），**初始顶点 u 的信息不加入辅助数组和堆**；其余顶点 `Insert(H, j)` 入堆。
  - 主循环：`k = DelTop(H)` 取"距离最小"的顶点序号 → 若 `closedge[k].lowcost == INFINITY` 则 **break（无边可选）** → 在 T 中新增边 `(k, closedge[k].adjIdx)` 并 `T->a++` → 扫描 j：**仅当 `hpos[j] <= H->len`（j 还在堆中）且 `G->arcs[k][j].adj < closedge[j].lowcost`** 时刷新 `closedge[j]` 并 `SiftUp(H, hpos[j])`（PPT 注明"类似 Insert 中的向上调整，与 SiftDown 方向相反"）。收尾 `FreeHeap(H)`，若 `T->a < G->n-1` 则打印 "G is not connected!"。
- **2. 克鲁斯卡尔算法（算法 7.10，第 23–25 页）**——基本思想：
  1. T 初始为只含所有顶点且无边的**非连通网** T = (V, {})；
  2. 从 E 中选取当前**未被标记且权值最小**的边 e，标记 e，判断加入 T 后**是否产生回路**，不产生则加入；
  3. 重复 (2)，直到有 **n−1 条边**入选 T，算法结束。
  - PPT 明确给出复杂度对比：**与普里姆算法相比，克鲁斯卡尔算法的时间复杂度是 O(e log e)（e 为网中边的数目），因而适合于求边稀疏的网的最小生成树**。
  - PPT 指出影响效率的两个要点：① 取最小边——可用**小顶堆**，也可先把边按大小顺序存一维数组，取 e−1 条最小边的时间复杂度二者都可由 **O(e²) 降到 O(e log e)**；② **判回路——用 6.7 节的并查集**：用一个子集表示一个简单连通分量的顶点集合，对边 (v, w)，若 v 和 w 同属一个子集则加入必形成回路、放弃该边；否则合并二者分属的不同子集。
  - 实现细节：`typedef struct { int v, w; WeightType weight; } RcdType, HElemType;`；`Heap MakeEdgeHeap(ALGraph G)` 把 G 的所有边取出成数组（**用 `if (i < p->adjvex)` 只选一条代表边，避免无向图邻接表中一条边被算两次**），再由 `ReformHeap` 造成小顶堆；`Kruskal(ALGraph G)` 主流程：`InitALG` 建 T 并复制顶点集 → `InitUFSet_ALG` 建顶点并查集 → `MakeEdgeHeap` 建边堆 → 循环 `edge = DelTop(H)`，**`if (TRUE == Union(S, v+1, w+1))`** 则 `AddArc_AL(T, v, w, edge.weight)`，且 `if (T->e == G->n-1) break;` → 收尾释放堆与并查集，若 `T->e < G->n-1` 打印 "G is not connected!"。
  - 例题（第 24–25 页）：顶点 A~F 的无向网，边权按权值升序为 A-C=1、B-E=2、C-F=3、D-F=4，其后 C-D(5)、A-D(5) 因两端点**已同属一个子集**被舍弃（PPT 标注 "CD 在同一子集 / CDF 构成回路"、"AD 在同一子集 / ADC 构成回路"）。

### 7.5.1 单源最短路径 —— Dijkstra（算法 7.12，PPT 第 26–29 页）

- 迪杰斯特拉算法的目标：**按路径长度递增次序**求源点 v 到其他所有顶点的最短路径 P1, P2, …, P(n−1)，依次记为 Pi，终点记为 vi。若 P 是升序集，则有两个性质：
  - **性质 1**：P 中长度最短的路径 P1 **必定只含一条弧**，并且是从源点 v 出发的所有弧中权值最小的；
  - **性质 2**：如果已求得 P1…Pi，则下一条最短路径 P(i+1) 或者是源点 v 到 v(i+1) 的弧，或者是源点 v **经过已求得的某条最短路径 Pk（1≤k≤i）以及 vk 到 v(i+1) 的弧**。
  - PPT 给出反证法证明（假设 P(i+1) 经过其他顶点 vj 而 D(v,vj) < D(v,v(i+1))，与"j 应小于 i+1"矛盾）。
- **算法步骤（第 27 页）**：(1) 初始 U = {源点 vi}，V−U = 其余顶点；`Dist[i] = {-1, 0}`；`Dist[j] = {i, wij}`（<vi,vj>∈E）；无边则 `Dist[j].lowcost = INFINITY`。(2) 每轮：① 在 Dist 中按 `lowcost` 找最小值 `Dist[k]`，求得源点到 vk 的最短路径，**vk 加入 U 并从 V−U 删除**；② 更新 Dist——检查"经过已求得的最短路径 Pk 以及 vk 到 vj（vj∈V−U）的弧"，**若 `Dist[k].lowcost + Wkj < Dist[j].lowcost` 则 `Dist[j] = {k, Dist[k].lowcost + Wkj}`**，否则不变。
- **数据组织（第 27–28 页）**：`typedef struct { int prev; int lowcost; } DistInfo;`（prev = 当前最短路径上该顶点的**前驱顶点的位序**，lowcost = 当前最短路径长度）；全局 `DistInfo Dist[MAX_VEX_NUM];` 与 `int hpos[MAX_VEX_NUM];`（**顶点位序在小顶堆中的位置**）；小顶堆优先函数 `Status lessPrior(HElemType x, HElemType y) { return Dist[x].lowcost <= Dist[y].lowcost; }`。
- **算法 7.12 `ShortestPath_DIJ(ALGraph G, int i)`**：`Heap H = InitHeap(G->n)`；Dist 全置 `prev=-1, lowcost=INFINITY`；把源点 i 的**出弧**信息存入 Dist；除源点外各顶点序号 `Insert(H, j)`；`Dist[i].lowcost = 0;` 然后 `for (m=1; m<G->n; m++)`：`k = DelTop(H)`；遍历 k 的出弧，`j = p->adjvex; if (hpos[j] > H->len) break;`（**已出堆即已确定的顶点不再更新**）；若 `Dist[k].lowcost + p->weight < Dist[j].lowcost` 则更新 `Dist[j]`（含 `prev=k`）并 `SiftUp(H, hpos[j])`。PPT 注明"for 循环过程与求最小生成树的 Prim 算法类似"。
- **输出函数 `OutputPath(ALGraph G, DistInfo Dist[], int k)`**：`if (-1==k) return;` 否则先递归 `OutputPath(G, Dist, Dist[k].prev)` **逆向获取路径上的顶点**，再 printf 正向输出当前顶点。
- 例题（图 7.21 的 G6，源点 A=0 号）：初始化时仅有 A 的相邻弧入 Dist——A-C=10、A-E=30、A-F=100；最终 PPT 列出 A→C、A→E、A→E→D、A→E→D→F 四条路径，对应长度 **10、30、50、60**。

### 7.5.2 每一对顶点之间的最短路径 —— FLOYD（PPT 第 30 页）

- 流程：**先用三重循环把邻接矩阵复制到数组 D，初始化路径数组 P，并登记顶点之间的每条边**；**然后用四重循环求各顶点之间的最短路径**：
  ```c
  for (u=0; u<G.vexnum; ++u)            // 考察每个 u 顶点
    for (v=0; v<G.vexnum; ++v)          // 相对于从 v 顶点到 w
      for (w=0; w<G.vexnum; ++w)        // 的当前最短路径
        if (D[v][u] + D[u][w] < D[v][w]) {          // 经过 u 的路径是否更短？
          D[v][w] = D[v][u] + D[u][w];              // 更新当前最短路径长度
          for (i=0; i<G.vexnum; ++i)                // 更新各顶点之间的当前最短路径
            P[v][w][i] = P[v][u][i] || P[u][w][i];
        }
  ```
- **关键约定（PPT 原文）**："顶点到自身本无边，但约定有权值为 0 的**虚拟'边'**，即为到自身的最短路径。因此算法穷举时虽然会出现 u、v、w 中两者或三者相同的情况，但由于是加'0'，故不影响求解结果。"
- **P 是三维布尔数组** `P[v][w][i]`——记录顶点 i 是否出现在 v→w 的当前最短路径上，合并方式是**按位或**（`P[v][w][i] = P[v][u][i] || P[u][w][i]`）。
- 例题：3 个顶点 A(0)、B(1)、C(2) 的有向网，D 的初值为 `[[0,4,11],[6,0,2],[3,∞,0]]`。PPT 演示中条件三次成立：
  1. u=A、v=B、w=C 时，`D[B][A] + D[A][C] = 6 + 11 < D[B][C] = 2` **不成立**（首次出现的是不成立的对照例）；
  2. u=A、v=C、w=B 时，`3 + 4 = 7 < ∞` 成立 → `D[C][B]` 由 ∞ 改为 7，P 中登记路径 **CAB**；
  3. u=B、v=A、w=C 时，`4 + 2 = 6 < 11` 成立 → `D[A][C]` 由 11 改为 6，登记 **ABC**；
  4. u=C、v=B、w=A 时，`2 + 3 = 5 < 6` 成立 → `D[B][A]` 由 6 改为 5，登记 **BCA**。
- 注意：本章 PPT 文本中**只写作"FLOYD 算法"**，未出现中文译名，也**未给算法编号**。

### 7.6.1 有向无环图 DAG（PPT 第 31 页）

- 一个**无环的有向图**称做有向无环图（directed acycline graph），简称 **DAG 图**；DAG 是比有向树更一般的一类特殊有向图（图 7.25 给出有向树、DAG 图、有向图的例子）。
- 表达式 `((a+b)*(b*(c+d))+(c+d)*e)*((c+d)*e)` 可用**二叉树**或者**有向无环图**表示（图 7.26），后者通过共享相同子表达式减少冗余。
- **检查有向图是否存在环比无向图复杂**：对无向图，深度优先遍历中遇到**回边**（联接已访问过的顶点的边）则必定存在环；对有向图，这条回边**有可能是指向深度优先生成森林中另一棵生成树上顶点的弧**。但若从某顶点 v 出发的遍历中，**在 DFS(v) 结束之前**出现一条从 u 到 v 的回边，由于 u 在生成树上是 v 的子孙，则有向图中必定存在包含 v 和 u 的环（图 7.27）。

### 7.6.2 拓扑排序（PPT 第 32–33 页）

- 概念链：集合 S 上的关系 R 若**自反、反对称、传递**则为**偏序关系**；若对任何 x,y∈S 必有 xRy 或 yRx 则为**全序关系**。偏序指"仅有部分成员之间可比较"，全序指"全体成员之间均可比较"。由偏序得到全序的操作便是**拓扑排序**，所得序列称**拓扑有序**。
- **AOV 网**（Activity On Vertex Network）：用**顶点表示活动**、用**弧表示活动间的优先关系**的有向图。若从 i 到 j 有路径则 i 是 j 的**前驱**、j 是 i 的**后继**；若 <i,j> 是弧则 i 是 j 的**直接前驱**、j 是 i 的**直接后继**。
- AOV 网中**不应该出现有向环**（存在环意味着某项活动以自己为先决条件，工程无法进行；对数据流图则表明存在死循环）。**检测办法**：构造顶点的拓扑有序序列，若网中**所有顶点都在**该序列中则不存在环。
- **拓扑排序三步**：(1) 在有向图中任意选取一个**入度为零**的顶点并输出；(2) 从图中**删除该顶点及其所有引出弧**；(3) 重复上述两步直到图中不存在入度为零的顶点——此时若**所有顶点均已输出**，输出序列即拓扑序列；否则图中存在回路，拓扑排序失败。
- **算法 7.14 `ToplogicalSort(ALGraph G)`（PPT 原拼写如此）**：`Queue Q = InitQueue()` 链队列；`calloc` 分配入度数组（**自动清 0**）；双重循环统计各顶点入度；入度为 0 的顶点入队；`while ((i=DeQueue(Q))!=nullE)`：输出顶点并 `count++`，对 i 的每个邻接顶点执行 `if (0 == --indegree[p->adjvex]) EnQueue(Q, p->adjvex);`；最后回收数组，`if (count<G->n) return ERROR; else return OK;`（**count 不足即存在回路**）。

### 7.6.3 关键路径（PPT 第 34–37 页）

- **AOE 网**（Activity on Edge Network）：**顶点表示事件、弧表示活动、弧上的权值表示活动持续时间**的有向网。因工程只有唯一开始点与结束点，故称 AOE 网中**唯一入度为零的顶点为源点、唯一出度为零的顶点为汇点**。
- **关键路径 = 从源点到汇点的最长路径（权值之和最大的路径）**；其上的活动为**关键活动**，是影响整个工程工期进度的关键。
- **四个相关概念**（PPT 第 35 页给出递推定义）：
  - 事件 vi 的**最早发生时间 ve(i)**；事件 vi 的**最迟发生时间 vl(i)**；活动 ak 的**最早开始时间 ae(k)**——"即为 vi 事件的最早发生时间"；活动 ak 的**最迟开始时间 al(k)**——由 vl 与活动时长导出。
- **计算过程**：先**按拓扑排序**依次计算所有事件的最早发生时间——对事件 vi，更新其后继 vj：**若 ve(j) < ve(i)+Wij 则令 ve(j) = ve(i)+Wij**；再**按逆拓扑序列**依次计算最迟发生时间——对 vi 的所有后继 vj：**若 vl(i) > vl(j)−Wij 则 vl(i) = vl(j)−Wij**。
- **算法 7.15 `TopologicalSort_ve(ALGraph G, int *ve)`**：对算法 7.14 作**少量修改**——一是**增设栈 S**，从而得到并返回求关键路径所需的**逆拓扑序列**（顶点序号出队后入 S 栈）；二是在拓扑排序同时求各顶点的 **ve** 值，核心语句 `if (ve[i] + p->weight > ve[j]) ve[j] = ve[i] + p->weight;`；若 `StackLen(S) < G->n` 则返回 NULL（有回路）。
- **算法 7.16 `CriticalPath(ALGraph G)`**：`calloc` 分配 ve、`malloc` 分配 vl；用栈调用算法 7.15 得逆拓扑序列并求 ve；**vl 初值全置为汇点的 ve 值**（`vl[i] = ve[G->n-1]`）；`while ((i = Pop(S)) != nullE)` 按**拓扑逆序**遍历 i 的出弧刷新 `vl[i] = vl[j] - p->weight`；最后对每条弧判断 **`if (ve[i] == vl[p->adjvex] – p->weight) p->flag = 1;`** 标记**关键活动**弧结点。
- PPT 在演示中同时展示三张数组：**ve（最早发生时间）**、**vl（最迟发生时间）**、**ae = ve[i]（最早开始时间）**、**al = vl[p->adjvex] − p->weight（最迟开始时间）**。
- 第 36–37 页的小例题：顶点 a~f（编号 0~5），活动与持续时间（弧，权值）为 a-b=3、a-c=2、b-d=2、b-e=3、c-d=4、c-f=3、d-f=2、e-f=1。（注：PPT 文本只列出这些权值并演示 ve/vl 数组，**未直接写出该例的关键路径**；按所列表格推演，关键活动为 a→c、c→d、d→f，关键路径 a→c→d→f，长 8——此条为推导，非 PPT 原文结论。）

---

## 二、与现有讲解的对照

对照对象：`7.1_邻接矩阵MGraph.md`、`7.2_邻接表ALGraph.md`、`7.3_图的遍历_DFS与BFS.md`、`7.4_最小生成树_Prim与Kruskal.md`、`7.5_最短路径_Dijkstra与Floyd.md`、`7.6_拓扑排序与关键路径.md`、`第7章_例题与考法解析.md`（不含 `习题解析/`）。

| 对照点 | 新版 PPT（第 2 版） | 仓库现有文件 | 差异性质 |
|---|---|---|---|
| **邻接矩阵的类型与分配** | **动态分配 + 二重指针**：`typedef VRType **AdjMatrix;`、`arcs = callocAdjMatrix(n)` 逐行 calloc；结构体字段为 `vexs / arcs / n / a / kind / visited / curs`（另一版本还有 `count`）；`GraphKind` 四态 `{DG,DN,UDG,UDN}` | `7.1_邻接矩阵MGraph.md` 用**静态二维数组** `ArcType arcs[MAXVEX][MAXVEX]`；字段为 `vexs / arcs / vexnum / arcnum`；无 kind、无 visited/curs；`INFINITY = 65535` | **写法/命名不同**（动态二重指针 vs 静态数组；n/a vs vexnum/arcnum；缺 kind 与辅助向量） |
| **矩阵初始化与"自身边"** | 算法 7.2 把**整个矩阵（含对角线）初始化为 INFINITY**；直到 FLOYD 处才约定"顶点到自身有权值为 0 的虚拟边" | `InitMGraph` 是"**对角线 0，其余 ∞**" | **约定不同**（对角线语义） |
| **图的构造入口** | **算法 7.1 `CreateGraph(kind, V, n, A, e)`** 统一接口，按 kind 分派 `CreateDG/CreateDN/CreateUDG/CreateUDN`（算法 7.2 = CreateUDN）；边以**三元组序列** {v1,v2,weight} 传入 | 无 kind 分派；`InitMGraph(G, n, vexs)` + `AddArc(G, v1, v2, w)` 逐条加边 | **PPT 新增**（统一接口 + 四种图的构造族） |
| **算法编号** | 算法 **7.1/7.2**（邻接矩阵）、**7.3**（邻接表）、**7.4**（十字链表）、**7.5**（DFS+DFSTrav）、**7.6**（BFS）、**7.7**（深度优先生成森林）、**7.9**（Prim）、**7.10**（Kruskal）、**7.12**（Dijkstra）、**7.14**（拓扑排序）、**7.15/7.16**（关键路径）；FLOYD 未编号 | 7.1~7.6 六个文件**全部没有标注算法编号**，只给函数名 | **PPT 新增编号**（可直接用来补全仓库） |
| **十字链表** | 7.2.3 完整一节（第 9–10 页）：表头结点 `data/Firstin/Firstout`、弧结点 `tailvex/headvex/hlink/tlink`、**算法 7.4 `MakeDG`**、与算法 5.4 稀疏矩阵十字链表的对比、"入弧链 ⇔ 逆邻接表、出弧链 ⇔ 邻接表" | `7.2_邻接表ALGraph.md` 只有一句"有向图可建出边表（求入度不便）或逆邻接表"，**无十字链表** | **PPT 新增整节**；仓库缺口 |
| **DFS 的定位** | 给出**树与图的比较表**（有根/无根、父子/平等相邻、子树互不相交/子图可重叠、遍历方式、回路导致重复可达）、`VisitFunc` 全局函数变量省参数、`DFSTrav` 外层补扫非连通分量（G3 的 13 顶点 3 连通子图） | `7.3_图的遍历_DFS与BFS.md` 有 DFS/DFSTraverse，并注明"非连通图需对每个未访问顶点再发起一次遍历" | **思路一致，PPT 强调**（比较表是仓库没有的方法论内容） |
| **深度优先生成森林** | **算法 7.7 `DFSForest` + `DFSTree`**（第 16–18 页），用**孩子兄弟二叉链表 CSTree** 存森林，`first` 标志区分 firstChild / nextSib | `7.3` 只提到"应用：连通性判定、环检测、拓扑排序基础"，**无生成树/森林** | **PPT 新增算法**；仓库缺口 |
| **Prim 的实现路线** | **算法 7.9**：`Heap H = InitHeap(G->n)` **小顶堆** + `closedge[].adjIdx/lowcost` 辅助数组 + `hpos[]` 位置向量 + `SiftUp` 刷新；起始顶点不入堆；`lowcost == INFINITY` 时 break；`T->a < n-1` 时提示 "G is not connected!" | `7.4_最小生成树_Prim与Kruskal.md`：`lowcost[i]` + `adj[i]`，**每轮线性扫描选最小**，标注复杂度 **O(n²)** | **实现路线不同**（优先队列 O(log n) 选最小 vs 线性扫描 O(n)），**PPT 的边界处理更细** |
| **Kruskal 的实现路线** | **算法 7.10**：`MakeEdgeHeap` 对边集建**小顶堆**（用 `i < p->adjvex` **去重无向图的一条边两条对称弧**）+ `InitUFSet_ALG` 并查集 + `Union(S, v+1, w+1)` 判回路 + `AddArc_AL` 加边 + `T->e == G->n-1` 提前 break + 非连通提示；PPT 明写 **O(e log e)** 与"取 e−1 条最小边由 O(e²) 降到 O(e log e)" | `7.4`：排序 + 并查集 `Find/Union` 判环，选满 n−1 条边；标注 **O(e log e)（瓶颈在排序）** | **思路一致，PPT 新增去重条件与非连通处理**；复杂度结论两处一致，可互相印证 |
| **Dijkstra 的数据组织** | `DistInfo { int prev; int lowcost; }` + 全局 `Dist[]` + `hpos[]` + **小顶堆** + `lessPrior`；**没有 final 数组**，用 `hpos[j] > H->len` 表示"已确定、不再更新"；`OutputPath` 沿 `prev` **递归逆向**回溯后正向输出 | `7.5_最短路径_Dijkstra与Floyd.md`：三数组 `dist[] / final[] / path[]`，每轮线性扫描未锁定顶点中 `dist` 最小者；`PrintPathF` 递归回溯 | **字段/路线不同**（2 个 Dist 域 + 堆 vs 3 个并列数组 + 线性扫描） |
| **Floyd 的路径数组 P 语义** | **三维布尔数组** `P[v][w][i]`：记录顶点 i 是否在 v→w 的当前最短路径上，合并方式 `P[v][w][i] = P[v][u][i] \|\| P[u][w][i]`；正文只写 "FLOYD 算法"，**无中文译名、无算法编号** | `P[i][j]` 是**前驱矩阵**（"j 在 i→j 最短路上的前驱"），便于回溯打印路径 | **语义不同**（位向量 vs 前驱），极易考错，建议在 `7.5` 中显式区分 |
| **拓扑排序** | 算法 7.14 `ToplogicalSort(ALGraph G)`（PPT 原拼写缺一个 o）+ **链队列**；`calloc` 入度数组自动清 0；`count<G->n` 判有环 | `7.6_拓扑排序与关键路径.md`：`TopologicalSort(G, topo)` 返回 1/0 并输出 topo 数组；判据表述为"输出数 < 顶点数 ⇒ 有环" | **函数名拼写/返回约定不同**，判据等价 |
| **关键路径的算法与记号** | **两个算法**：7.15 `TopologicalSort_ve`（增设栈求**逆拓扑序列** + 求 ve）、7.16 `CriticalPath`（vl 初值全置汇点 ve，按逆拓扑出栈刷新 vl，判据 `ve[i] == vl[j]−w` 则 `p->flag = 1`）；记号用 **ve / vl / ae / al** | `7.6` 只有 `DemoCriticalPath()`；记号用 **ve / vl / ee / el**，判据"ee==el 的活动为关键活动" | **算法拆分不同、活动时间记号不同**（ae/al vs ee/el） |
| **ADT 接口层** | 第 2 页列出 ADT Graph 的 13 个操作（含 `FirstAdjvex`/`NextAdjvex`/`InsertArc`/`DeleteArc` 等） | 各文件用自定义函数（`InitMGraph`/`AddArc`/`PrintMGraph`/`DestroyALGraph`…），无 ADT 层 | **PPT 新增**（接口视角） |
| **辅助结构复用** | 显式跨章复用：**堆**（第 6 章 `InitHeap/Insert/DelTop/SiftUp/ReformHeap`）、**并查集**（第 6 章 `InitUFSet/Find/Union`）、**队列**（`InitQueue/EnQueue/DeQueue/QueueEmpty/FreeQueue`）、**栈**（`InitStack(G->n, 5)`） | 各 `.c` 文件里各自实现 `SqQueue` 等，未体现"第 6 章堆/并查集被第 7 章复用"这条主线 | **PPT 强调**（跨章主线，仓库缺失该动机说明） |
| **序列"不唯一"的说明** | 第 12 页"DFS 邻接顶点次序与存储结构、边（弧）相对存储位置有关"；第 15 页"有向图广度优先序列不唯一"；第 16 页"生成森林不唯一" | `7.3` 已注明"DFS/BFS 序列不唯一，取决于邻接点访问次序" | **一致，可互相印证** |
| **节号完整性** | PPT 文本中出现 7.1 / 7.2 / 7.2.1 / 7.2.2 / 7.2.3 / **7.4.3** / 7.5 / 7.5.1 / 7.5.2 / 7.6 / 7.6.1 / 7.6.2 / 7.6.3；**未见 7.3、7.4、7.4.1、7.4.2 的节标题** | `7.3`、`7.4` 两文件按节号组织（图的遍历、最小生成树） | **PPT 缺节标题**（遍历与最小生成树开头的节标题未出现在提取文本中，引用时按页号更稳） |
| **邻接多重表** | 第 7 章 PPT 文本中**完全没有**邻接多重表 | 仓库也没有（`7.2` 未涉及） | 两处均无；不必补 |
| **遍历例题与仓库自测数据** | BFS 例：6 顶点有向图，序列 **ACFDBE**；DFS 例：G3 的 V1~V8 | 仓库自带 A~F 带权图，DFS `A D E F C B`、BFS `A D C B E F` | 不同图，**不可直接比对序列**；仓库已注明"与教材手推示例可能不同" |

---

## 三、易错点 / 考试提醒

**PPT 明确强调的**

1. **DFS 的标记时机**：必须在递归之前 `G->visited[v] = Visited;`，否则会重复访问甚至死循环。PPT 反复讲"打标记区分访问与否"和"对每个邻接顶点发起 **1 次且仅 1 次**搜索"，两个约束缺一不可。
2. **DFS 顶点的邻接点次序决定序列**：PPT 明确"从迭代操作获得的邻接顶点的次序与存储结构以及边（弧）的相对存储位置有关"。所以同一个图用邻接矩阵和邻接表得到的 DFS/BFS 序列可能不同，答题时必须说明"按给定存储结构"。
3. **BFS 的两道思考题**：BFS 不能用递归（它是层次/圈层推进，天然需要**队列**做"先发现先扩展"）；把队列换成**栈**就不再是 BFS——遍历结果会退化为类似 DFS 的深度优先推进（PPT 只提问方向，标准答复以课堂讲解为准）。
4. **DFSTrav 必须补外层循环**：`DFS` 只走完**一个连通分量**，非连通图要靠 `DFSTrav` 的 `for` 找出每个未访问顶点再发起（G3 的 13 顶点被分 3 次调用）。漏写外层会漏访顶点。
5. **生成森林用 CSTree**：`DFSForest` 里各连通分量的生成树根是用 **`nextSib`** 串成兄弟链的，树内孩子才用 `firstChild`——`first` 标志一旦用反，森林就退化成一条链或只剩一棵树。
6. **Prim 的三个边界**：`closedge[k].lowcost == INFINITY` 时必须 **break**（说明 V−U 中再无与 U 相连的边，网不连通）；`hpos[j] <= H->len` 用于判断 j **是否仍在堆中**（已并入 T 的顶点不能再刷新）；起始顶点 u **不加入** closedge 也不入堆。
7. **Kruskal 的并查集判环**：无向图邻接表里一条边存为两条对称弧，必须像 PPT 那样用 `i < p->adjvex` **只取一条代表边**，否则边集数组里每条边出现两次、n−1 条边的判据会失效。判回路用"两端点是否同属一个子集"，合并用 `Union(S, v+1, w+1)`（注意**下标加 1**，因为并查集成员是 1..n）。
8. **Dijkstra 的"已确定"用堆位置表达**：PPT 没有 `final` 数组，改用 `hpos[j] > H->len` 表示该顶点已出堆、不再更新；刷新后要 `SiftUp(H, hpos[j])` 维持小顶堆。漏掉 SiftUp 会导致下一轮取不到真正的最小值。
9. **Floyd 的 P 是三维位向量**：`P[v][w][i] = P[v][u][i] || P[u][w][i]`，与"前驱矩阵"完全不同；另外"顶点到自身的权值 0 虚拟边"是让三重/四重穷举不出错的前提，别误以为对角线是 ∞。
10. **拓扑排序判有环的两种等价写法**：PPT 用 `count < G->n ⇒ ERROR`，仓库用"输出数 < 顶点数"；同时要记住**拓扑序列不唯一**，做题写出任意一个合法序列即可。
11. **关键路径的四个量别混**：ve 正向按拓扑序取 **max**（`ve[j] = max(ve[j], ve[i]+w)`）、vl 逆向按**逆拓扑序**取 **min**（`vl[i] = min(vl[i], vl[j]−w)`）；**vl 的初值是汇点的 ve**；活动的**最早开始 ae = 弧尾的 ve**、**最迟开始 al = 弧头的 vl − 权值**；用 `ve[i] == vl[j] − w` 判定关键活动。
12. **无向图判环用回边、有向图不能只看回边**：有向图的回边可能指向深度优先生成森林中**另一棵树**的顶点；只有"在 DFS(v) 结束之前出现 u→v 的回边、且 u 是 v 的子孙"才能断定存在含 v、u 的环。

**与常见错误相关（PPT 未直接强调）**

13. 邻接矩阵的空间是 **O(n²)**、与边数无关（适合稠密图）；邻接表是 **O(n+e)**，但**判边**要扫链表 O(度)，有向图**求入度**不方便（要用逆邻接表或十字链表）。十字链表的入弧链就是逆邻接表。
14. `INFINITY + 权值` 会溢出，所有松弛判断前应先排除"不可达"的情形；PPT 用 `INT_MAX` 作 `INFINITY`，更要当心。
15. **最小生成树总权唯一、树形可能不唯一**；Prim 是"加点"、Kruskal 是"加边"，Kruskal 适合**边稀疏**的网（O(e log e)），Prim 的复杂度 PPT 未写（仓库标注 O(n²)），引用时注明来源。
16. 提取文本中可见若干 PPT 原文笔误，直接抄写会带出错代码，务必以语义/算法 7.14 为基准核对：
    - 第 13 页 `DFSTrav` 的循环变量是 `v`，但循环体内写成 `if (UNVISITED==G->visited[w]) DFS(G, w);`（`w` 未定义）；
    - 第 7 页 `CreateUDN` 中有 `G.vexs`（应为 `G->vexs`）、`eixt`（应为 `exit`）及多余右括号；
    - 第 36 页算法 7.15 片段中 `printf` 用到未声明的 `count`、`EnQueue(Q, j)` 用了该处未赋值的 `j`、`j = p->adjvex; // 取i顶点序号` 的注释写错；
    - 第 19 页正文与图号写作"图 **9.17**"、第 34 页正文与图号写作"图 **9.32**"（属第 9 章编号，疑为跨章复制残留）；
    - 第 26 页图题写"**无向网** G6"，同页正文却写"**有向带权图** G6"，第 27、28 页又称"无向网 G6"——引用该例题时应注明"以 PPT 图题为准"或按有向网理解。
17. 第 3 页与第 5 页对 `AdjMatrix` 的 typedef 不一致（`ArcCell **` 与 `VRType **`），但正文统一按 `G->arcs[i][j].adj` 访问，按后者理解即可。

---

## 四、本章 PPT 出现的算法/函数清单

| 算法编号 | 函数名 | PPT 页 | 仓库对应文件 |
|---|---|---|---|
| 7.1 | `CreateGraph(GraphKind kind, VexType *V, int n, ArcInfo *A, int e)`（邻接矩阵统一构造接口） | 第 3–4 页 | 无（`7.1_邻接矩阵MGraph.md` 的 `InitMGraph`/`AddArc` 为自定义，无 kind 分派） |
| 7.2 | `CreateUDN(VexType *V, int n, ArcInfo *A, int e)` + `callocAdjMatrix(int n)`（无向网邻接矩阵） | 第 4–7 页 | `7.1_邻接矩阵MGraph.md`（`InitMGraph` + `AddArc`，静态数组版） |
| 7.3 | 构造有向图 G2 的邻接表（PPT 只给过程演示与 G2 邻接表形态，未列函数体） | 第 8 页 | `7.2_邻接表ALGraph.md`（`InitALGraph`/`AddArc`） |
| 7.4 | `MakeDG(char *v, int n, ArcInfo *ve, int e)`（十字链表构造有向图） | 第 9–10 页 | 无 |
| 7.5 | `DFS(Graph G, int v)`（递归 DFS，用全局 `VisitFunc`）+ 主控 `DFSTrav(G, Visit)` | 第 11–13 页 | `7.3_图的遍历_DFS与BFS.md`（`DFS` / `DFSTraverse`） |
| 7.6 | `BFSTraverse(Graph G, Status (*Visit)(int))` | 第 14–15 页 | `7.3_图的遍历_DFS与BFS.md`（`BFSTraverse`） |
| 7.7 | `DFSForest(Graph G, CSTree T)` + `DFSTree(Graph G, int v, CSTree T)`（深度优先生成森林，CSTree） | 第 16–18 页 | 无 |
| 7.9 | `MiniSpanTree_PRIM(MGraph G, VexType u)`（小顶堆 + closedge + hpos） | 第 19–22 页 | `7.4_最小生成树_Prim与Kruskal.md`（`Prim`，线性扫描版） |
| 7.10 | `Kruskal(ALGraph G)` + `MakeEdgeHeap(ALGraph G)`（边小顶堆 + 并查集判环） | 第 23–25 页 | `7.4_最小生成树_Prim与Kruskal.md`（`Kruskal` + `Find`/`Union`） |
| 7.12 | `ShortestPath_DIJ(ALGraph G, int i)` + `OutputPath(ALGraph G, DistInfo Dist[], int k)` | 第 26–29 页 | `7.5_最短路径_Dijkstra与Floyd.md`（`Dijkstra` + 回溯打印） |
| 无编号 | FLOYD（三重循环初始化 D/P + 四重循环更新，路径数组 `P[v][w][i]`） | 第 30 页 | `7.5_最短路径_Dijkstra与Floyd.md`（`Floyd`，用前驱矩阵 `P[i][j]`） |
| 7.14 | `ToplogicalSort(ALGraph G)`（邻接表 + 链队列，PPT 原拼写如此） | 第 32–33 页 | `7.6_拓扑排序与关键路径.md`（`TopologicalSort`） |
| 7.15 | `TopologicalSort_ve(ALGraph G, int *ve)`（增设栈求逆拓扑序列 + 求 ve） | 第 36 页 | 无 |
| 7.16 | `CriticalPath(ALGraph G)`（求 vl 并按 `ve[i]==vl[j]−w` 标记 `p->flag = 1`） | 第 37 页 | `7.6_拓扑排序与关键路径.md`（`DemoCriticalPath`） |

配套的非编号辅助函数（PPT 正文出现）：`callocAdjMatrix(n)`、`InitMGraph(vexs, n, UDN)`、`InitALG(n, UDN)`、`AddArc_AL(T, v, w, weight)`、`InitUFSet_ALG(vexs, n)`、`ReformHeap(edges, e)`、`InitHeap(n)` / `Insert` / `DelTop` / `SiftUp` / `FreeHeap`、`InitQueue` / `EnQueue` / `DeQueue` / `QueueEmpty` / `FreeQueue`、`InitStack(n, 5)` / `Push` / `Pop` / `StackLen`、`LocateVex`、`Getvex`、`FirstAdjVex` / `NextAdjVex`。

**PPT 中未出现的算法编号**：7.8、7.11、7.13；**未出现的存储结构**：邻接多重表；**未出现的节标题**：7.3、7.4、7.4.1、7.4.2。引用时以页号为准。

---

## 五、结论：本章 PPT 相对现有内容的价值/缺口

1. **最具体、最可核对的缺口是"实现路线"的整体升级**：第 6 章引入堆与并查集之后，第 7 章的 Prim（算法 7.9）、Dijkstra（算法 7.12）、Kruskal（算法 7.10）**全部改用优先队列 + `hpos[]` 定位向量 + `SiftUp` 刷新**，而仓库 7.4/7.5 仍是"线性扫描选最小"的 O(n²) 版。建议保留仓库版本作为原理讲解，同时补充 PPT 路线的三个关键机制（`hpos[j] > H->len` 判已确定、`SiftUp` 增量刷新、`closedge`/`Dist` 与堆下标互查），并注明"PPT 只在 Kruskal 处明写 O(e log e)，Prim 的复杂度应按 O(n log n) 这一路线理解"。
2. **存储结构缺两块、命名差异一串**：十字链表（7.2.3，算法 7.4）在仓库中完全缺失；邻接矩阵是静态二维数组而非 PPT 的动态二重指针（`AdjMatrix` + `callocAdjMatrix`），字段名 `vexnum/arcnum` vs `n/a`，且 PPT 还多出 `kind`（DG/DN/UDG/UDN）、`visited`、`curs` 三个成员与"对角线也初始化为 ∞"的约定。这些是学生对照教材时最容易困惑的地方，值得逐条列入对照表。
3. **Floyd 的 `P` 语义差异最值得单独提示**：PPT 的 `P[v][w][i]` 是"顶点 i 是否在 v→w 当前最短路径上"的**三维布尔数组**（`P[v][w][i] = P[v][u][i] || P[u][w][i]`），仓库的 `P[i][j]` 是**前驱矩阵**。两者都能还原路径，但算法与代码完全不同，混用会直接写错。
4. **本次对照可补齐整套算法编号**：7.1、7.2、7.3、7.4、7.5、7.6、7.7、7.9、7.10、7.12、7.14、7.15、7.16（缺口 7.8、7.11、7.13 说明 PPT 未覆盖对应内容，FLOYD 未编号），仓库六个文件目前一个编号都没标，补上后可支持"写出算法名与编号"类考题，也便于跨章引用。
5. **PPT 原文的笔误需要显式标注**：`ToplogicalSort` 的拼写、`DFSTrav` 用未定义变量 `w`、算法 7.15 片段里的 `count`/`j`、跨章残留的图号"图 9.17""图 9.32"、以及图 7.21 例题"无向网 / 有向带权图"的自相矛盾。建议在 `7.x` 文件中加一句"以 PPT 原文为准 / 以算法 7.14 为基准"的核对说明，避免学生照抄出错的代码与图号。
