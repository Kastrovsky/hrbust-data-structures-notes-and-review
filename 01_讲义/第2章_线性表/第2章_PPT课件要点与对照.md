# 第2章 线性表 · PPT 课件要点与对照

> 来源：学习资料/PPT课件文本/《数据结构》（C语言版-第2版）第2章 线性表_文本.md（共 24 页）；本章 PPT 要点与仓库现有讲解的对照补充。

---

## 一、PPT 逐节要点

### 2.0 线性结构的基本特征与线性表定义（PPT 第 2–3 页）

- **第 2 页**线性结构是**数据元素的序列**，其基本特征 4 条：① 元素集合中必存在唯一的“第一元素”；② 必存在唯一的“最后元素”；③ 除最后元素之外均有唯一的（直接）**后继**；④ 除第一元素之外均有唯一的（直接）**前驱**。
- **第 3 页**线性表（linear_list / list）是 n 个数据元素的**有限序列**；数据元素的具体含义与应用场景相关（如 26 个大写英文字母表 `(A,B,…,Z)`、整数表 `(6,17,28,50,92,188)`）；较复杂的线性表中一个数据元素可由若干**数据项(item)** 组成，此时常把数据元素称**记录(record)**，含大量记录的线性表又称**文件(file)**。
- **第 3 页**图2.1 学生健康情况登记表：每个学生为一个记录，由姓名、学号、性别、年龄、班级、健康状况 **6 个数据项**组成。
- **第 3 页**记法 `(a1,…,ai−1,ai,ai+1,…,an)`（式 2-1）：`ai−1` 领先于 `ai`，称 `ai−1` 是 `ai` 的直接前驱元素、`ai+1` 是 `ai` 的直接后继元素；`i=1,…,n−1` 时 `ai` 有且仅有一个直接后继，`i=2,…,n` 时有且仅有一个直接前驱；元素个数 n（n≥0）为线性表的**长度**，n=0 称**空表**；非空表中每个元素有确定位置，`i` 为 `ai` 的**位序**。

### 2.1 线性表的类型定义（PPT 第 4–8 页）

- **第 4 页** ADT List：数据对象 `D={ai | ai∈ElemSet, i=1,2,…,n, n≥0}`；数据关系 `R1={<ai−1,ai> | ai−1,ai∈D, i=2,…,n}`；基本操作 **12 个**：`InitList()`（构造并返回空表）、`FreeList(L)`（回收 L，返回 NULL）、`ClearList(L)`（重置为空表）、`ListEmpty(L)`、`ListLen(L)`、`GetElem(L,i)`（1≤i≤ListLen(L)，返回第 i 个元素的值）、`LocateElem(L,e,equal())`（返回第 1 个与 e 满足 equal() 的元素位置，无则返回 0 或 null）、`PrevElem(L,e)`、`NextElem(L,e)`、`ListInsert(L,i,e)`（1≤i≤ListLen(L)+1）、`ListDelete(L,i)`（1≤i≤ListLen(L)）、`ListTraverse(L,visit())`（依次对每个元素调用 visit()，一旦 visit() 失败则操作失败）。
- **第 4 页**失败返回的约定：`GetElem`/`PrevElem`/`NextElem`/`ListDelete` 在元素不存在时返回**出错值 errV**；`FreeList` 返回 NULL。
- **第 5 页**例2-1 集合求并 A=A∪B 与**算法 2.1**：`void Union(List La, List Lb)`——取 La 长度 m、Lb 长度 n，`for(i=1;i<=n;i++)` 用 `GetElem(Lb,i)` 取元素 e，`if (0 == LocateElem(La,e,equal)) ListInsert(La, ++m, e);` 即“Lb 中不在 La 里就插到 La 表尾”。调用线性表的 **4 个基本操作**（ListLen、GetElem、LocateElem、ListInsert）；`LocateElem` 的第三个参数是判等函数；La 是引用形参，实参 LA 需传地址，结果才能回到 A。
- **第 6 页**同一例子给出另一版本 `Status union(List La, List Lb)`（标注“算法2.1 求集合的并集”），内部用 `ListLength(La)`、`GetElem(Lb,i,e)`、`LocateElem(La,e,equal)`、`ListInsert(La, ++La_len, e)`；页面配 LA、LB 逐个元素比较—插入的演示图与备注（依次取 LB 元素，不在 LA 中则插入 LA 表尾）。注意此页的 `ListLength` 与 `GetElem(Lb,i,e)` 写法与第 4 页 ADT 中的 `ListLen`、`GetElem(L,i)` 不一致，属 PPT 内部写法差异。
- **第 7 页**例2-2 集合“去重”：允许重复元素的集合称“包(bag)”，与不含重复元素的“纯”集 set 相对；已知非纯集合 B，构造只含 B 中彼此相异元素的集合 A；做法与例2-1 完全相同，唯一差异是**把算法 2.1 第一行 `int m = ListLen(La);` 换成 `ClearList(La); int m = 0;`**（确保 La 为空表）并传入一个空线性表。
- **第 8 页**例2-3 判别两集合是否相等与**算法 2.2**：`Status IsEqual(List La, List Lb)`——两集合相等的充要条件是元素相同；以线性表表示时，两表长度必须相等，且一个表中的每个元素都能在另一个表中找到相等元素（**长度相等就不必双向验证**）；算法先 `if (m != n) return FALSE;`，再 `while (i<=m && found)` 逐个 `LocateElem(Lb, e, equal)`，只要有一个找不到就 `found = FALSE`。
- **第 8 页**复杂度：两个算法的时间复杂度取决于 ADT List 中基本操作的实现；若 La、Lb 长度为 m、n，`GetElem` 与 `ListInsert` 执行时间与表长无关、`LocateElem` 与表长成正比，则两个算法都是 **O(m×n)**；后面改变存储结构或元素排列次序，效率可得到数量级意义的提升。

### 2.2 线性表的顺序表示和实现（PPT 第 9–16 页）

- **第 9 页**顺序表示用一组**地址连续**的存储单元依次存储线性表元素；设每个元素占 l 个存储单元，则 `LOC(ai+1) = LOC(ai) + l`，一般地 **`LOC(ai) = LOC(a1) + (i−1)×l`（式 2-2）**；`LOC(a1)` 称起始位置或**基地址（基址）**；这种机内表示称**顺序存储结构**或**顺序映像(sequential mapping)**，相应线性表称**顺序表**；特点是为相邻元素 `ai`、`ai+1` 赋以相邻存储位置，即用“物理位置相邻”表示逻辑关系；l 即元素大小（可用 `sizeof(ElemType)` 求得）。
- **第 9 页**结论：只要确定起始位置，表中任一元素都可**随机存取**，故顺序存储结构是随机存取的存储结构（图2.2(a)(b)）。
- **第 10 页**顺序表的**结构记录**定义（动态分配顺序存储结构）：`typedef struct { ElemType *elem; int len; int size; int inc; } *SqList, *List;`——`elem` 是元素存储空间基址（可作一维数组用）、`len` 是当前长度、`size` 是当前分配容量（以 sizeof(ElemType) 为单位）、`inc` 是每次扩容增量；`SqList` 与 `List` **两个类型名等价**，前者以 Sq 打头区分不同存储表示，后者正是算法 2.1、2.2 所用的线性表类型名；类型定义为**指针类型**，`SqList L;` 声明的 L 是指针变量，**必须调用初始化操作才能使用**；封装做得好，使用者不必了解存储结构与实现细节。
- **第 11 页**算法 2.3 顺序表的初始化：`SqList InitList(int size, int inc)`——先 `malloc(sizeof(*L))` 分配结构记录，再 `L->elem = (ElemType*)malloc(size*sizeof(ElemType))`，失败 `exit(OVERFLOW)`；然后 `L->len = 0; L->size = size; L->inc = inc; return L;`。页面同时给出调用侧写法 `SqList L; if (!(L = (SqList)malloc(sizeof(*L)))) exit(OVERFLOW);`。
- **第 12–14 页****算法 2.4 顺序表的插入**：`Status ListInsert(SqList L, int i, ElemType e)`，分三步——① **插入位置合法性检查**：`if (!L || i<1 || i>L->len+1) return ERROR;`（长度 6 的表插入位置只能是 1~7）；② **空间检查与扩容**：若 `L->len >= L->size`，则 `L->elem = (ElemType*)realloc(L->elem, (L->size + L->inc)*sizeof(ElemType)); if (!L->elem) exit(OVERFLOW); L->size += L->inc;`（页面示例容量由 6 扩为 9）；③ **腾位并插入**：`memmove(L->elem+i, L->elem+i-1, (L->len-i+1)*sizeof(ElemType)); L->elem[i-1] = e; L->len++; return OK;`，并给出等价的下标写法 `int j=i-1; for (int i=L->len-1; i>=j; --i) L->elem[i+1] = L->elem[i];`；备注指出指针访问比下标访问效率高（下标每次要由基址和下标表达式算地址），学习存储结构实现时要重视指针运用。
- **第 15 页****算法 2.5 删除顺序表的第 i 个元素**：`ElemType ListDelete(SqList L, int i)`——① `if (!L || i<1 || i>L->len) return errV;`；② `ElemType *p = &(L->elem[i-1]); ElemType e = *p;`；③ `memmove(p, p+1, (L->len-i)*sizeof(ElemType));`（被删元素之后的元素全部前移 1 位）；④ `--L->len; return e;`。
- **第 16 页****算法 2.7 归并有序顺序表**：`SqList MergeList_Sq(SqList La, SqList Lb)`，三步——① 初始化 Lc：`Lc = InitList(La->len + Lb->len, La->inc); Lc->len = Lc->size;`，`pc = Lc->elem;`，`pa_end = La->elem + La->len-1; pb_end = Lb->elem + Lb->len-1;`；② 双指针取小：`while (pa<=pa_end && pb<=pb_end) if (*pa<=*pb) *pc++ = *pa++; else *pc++ = *pb++;`；③ 把未处理完的一表剩余元素复制到 Lc（两个 while 收尾），返回 Lc。备注说明 La、Lb 为有序顺序表，空间分配失败返回 OVERFLOW，并逐步演示 pa、pb 各自前移与 Lc 增长的过程。

### 2.3 线性表的链式表示（PPT 第 17–21 页，本 PPT 只给插入/建表/归并与双向链表）

- **第 17 页****算法 2.9 带头结点的单链表第 i 个元素前插入**：`Status ListInsert_L(LinkList L, int i, ElemType e)`——`LNode *s, *p = L; int j = 0;`，`while (p && j<i-1) { p = p->next; ++j; }` 令 p 指向第 i−1 个结点；`if (!p) return ERROR;`（p 空说明 i 大于表长+1，不合法）；再 `s = (LinkList)malloc(sizeof(LNode))`，失败 exit(OVERFLOW)；最后 `s->data = e; s->next = p->next; p->next = s; return OK;`。页面另有 `if (!L || i<1) return ERROR;` 的合法性判断与头结点示意图。
- **第 18 页****算法 2.11 构建单链线性表**：`LinkList CreateList(int n, ElemType s[])`——由元素序列 s 的头 n 个元素建立并返回**带表头结点**的单链线性表；`if (!(L = p = (LinkList)calloc(1, sizeof(LNode)))) exit(OVERFLOW);` 建立头结点并用尾指针 p 指向表尾；`for (i=0; i<n; ++i) { p->next = malloc(sizeof(LNode)); p = p->next; p->data = s[i]; }` 逐个在**表尾**插入；最后 `p->next = NULL;`。备注强调：链表空间“随用随取”，构建过程是从只含一个头结点的空表开始逐个插入结点；`LinkList` 与 `LNode*` **等价、可互换**；辅助指针 p 称尾指针；示例序列为 “a,b,c,d”。
- **第 19 页****算法 2.12 有序单链表的合并**：`LinkList MergeList(LinkList La, LinkList Lb)`——La、Lb **非递减有序**；`pa = La->next; pb = Lb->next;`；`Lc = pc = La;`（**用 La 的头结点作为 Lc 的头结点**）；`while (pa && pb)` 比较 `pa->data <= pb->data`，小者接到 pc 之后并后移 pa/pb、pc；循环结束后 `pc->next = pa ? pa : pb;`（把剩余整段一次接上）；`free(Lb); return Lc;`。页面另有 `if (!La || !Lb) return NULL;`。
- **第 20 页****算法 2.15 双向链表的插入**：`Status ListInsert(DuLinkList L, int i, ElemType e)`——在带头结点的**双向循环**线性表 L 中第 i 个元素结点之前插入（1≤i≤表长+1）；`if (!L || i<1) return ERROR;`；`p = GetElemPos(L, i-1)`（p 空则报错）；分配新结点 s 后四步：① `s->next = p->next;` ② `p->next->prev = s;` ③ `s->prev = p;` ④ `p->next = s;`——PPT 明确注明 **④ 与上一行语句不能对调**。
- **第 21 页****算法 2.16 双向链表的删除**：`ElemType ListDelete(DuLinkList L, int i)`——删除第 i 个元素（1≤i≤表长）；`p = GetElemPos(L, i)`；`ElemType e = p->data;`；① `p->prev->next = p->next;` ② `p->next->prev = p->prev;` 然后 `free(p); return e;`。

### 2.4 一元多项式的表示及相加（PPT 第 22–24 页）

- **第 22 页**一元 n 次多项式 `Pn(x) = p1·x^e1 + p2·x^e2 + … + pm·x^em`（式 2-7），其中 pi 是指数为 ei 的项的非零系数且满足 **`0 ≤ e1 < e2 < … < em = n`**；用一个长度为 m、每个元素含“系数项 + 指数项”的线性表 `((p1,e1),(p2,e2),…,(pm,em))`（式 2-8）便可唯一确定该多项式；最坏情况下 n+1 个系数全非零时比“只存系数”多一倍数据，但对稀疏多项式大大节省空间。
- **第 22 页**一元稀疏多项式的顺序表类型：`typedef struct { float coef; int expn; } Term;`、`typedef struct { Term *term; int termNum; } *Poly;`（指针类型，需动态生成、可彻底回收）；图2.16 以 `S(x) = 1 + 3x^10000 + 2x^20000` 说明压缩存储。
- **第 23 页****算法 2.19 构建一元稀疏多项式**：辅助操作 `Poly allocPoly(int m)`——`malloc(sizeof(*Q))` 分配结构记录、`malloc(m*sizeof(Term))` 分配 m 项空间，失败 exit(OVERFLOW)；主操作 `Poly CreatePoly(Term ts[], int m)`——`allocPoly(m)` 后 `for (i=0;i<m;i++) P->term[i] = ts[i]; P->termNum = m; return P;`。图2.17 以构建 `7+3x+9x⁸+5x¹⁷` 与 `8x+22x⁷−9x⁸` 为例（`Term tsa[] = {{7,0},{3,1},{9,8},{5,17}}; Poly pa = CreatePoly(tsa, 4);`）。
- **第 24 页****算法 2.21 一元稀疏多项式相加**：`Poly AddPoly(Poly pa, Poly pb)`——`i=j=k=0`，取两项数 `pam=pa->termNum`、`pbn=pb->termNum`，**按最大需求预分配** `pc = allocPoly(pam + pbn)`；`while (i<pam && j<pbn)` 用 `Compare(pa->term[i].expn, pb->term[j].expn)` 分支：`case -1` 复制 pa 当前项、`case 1` 复制 pb 当前项、`case 0` 系数相加 `c = pa->term[i].coef + pb->term[j].coef`，**仅当 c≠0 才写入和项，c=0 则消去此项**，i、j 同时后移；一表处理完后用 `memcpy` 把另一表剩余项整体接到 pc 之后；若实际项数 k 小于预分配的 pam+pbn，则 `realloc(pc->term, k*sizeof(Term))` 按实际缩小；最后 `pc->termNum = k; return pc;`。页面注释说明 `pc->termNum++` 与 k 同步，是为了支持 AnyviewC 实时可视跟踪。

---

## 二、与现有讲解的对照

现有文件：`2.1_顺序表_SqList.md/.c`、`2.2_单链表_LinkList.md/.c`、`2.3_静态链表_StaticLinkList.md/.c`、`2.4_一元多项式表示及相加.md/.c`、`第2章_例题与考法解析.md`。

| 对比项 | 新版 PPT（页码） | 仓库现有文件 | 差异性质 |
|---|---|---|---|
| 线性表定义与线性结构特征 | 第 2–3 页：线性结构 4 条基本特征（唯一第一/最后元素、唯一直接后继/前驱）、位序、直接前驱/后继、记录与文件的概念 | 4 个知识文件都直接从存储实现讲起，无这 4 条特征与记录/文件定义 | **新增** |
| ADT List 操作集 | 第 4 页 12 个操作：`InitList()`、`FreeList`、`ClearList`、`ListEmpty`、`ListLen`、`GetElem(L,i)`、`LocateElem(L,e,equal())`、`PrevElem`、`NextElem`、`ListInsert`、`ListDelete`、`ListTraverse(L,visit())`；取元素/删除**直接返回值**，失败返回 **errV** | `2.1_顺序表_SqList.c` 用 `InitList/DestroyList/ClearList/ListEmpty/ListLength/GetElem(L,i,&e)/LocateElem/PriorElem/NextElem/ListInsert(ListDelete 经指针带回)/ListTraverse(L)`：有 DestroyList 无 FreeList，取元素/删除用指针带回，ListTraverse 无 visit() 参数 | **操作改名 / 接口语义不同** |
| 算法编号 | 第 5–16 页：算法 2.1 `Union`、2.2 `IsEqual`、2.3 `InitList`、2.4 `ListInsert`、2.5 `ListDelete`、2.7 `MergeList_Sq` | `2.1_顺序表_SqList.md` 称“算法 2.1 Union、**算法 2.2 MergeList**”，`.c` 注释同样写“算法2.2 MergeList” | **编号不同**（PPT 的 2.2 是 IsEqual，归并是 2.7） |
| 顺序表结构记录 | 第 10 页：`typedef struct { ElemType *elem; int len; int size; int inc; } *SqList, *List;`——**指针类型**、4 个域、`SqList L` 即指针 | `2.1_顺序表_SqList.md/.c`：`typedef struct { ElemType *elem; int length; int listsize; } SqList;`——**值类型**、2 个域，扩容用宏 `LIST_INIT_SIZE 100` / `LISTINCREMENT 10` | **域名/域数/类型类别不同** |
| 初始化 | 第 11 页：算法 2.3 `SqList InitList(int size, int inc)` 带两个参数、返回顺序表指针，容量与增量由调用者给定 | `2.1_…_.c`：`Status InitList(SqList *L)` 无参数，容量取宏常量 | **函数签名不同** |
| 插入/删除实现写法 | 第 12–15 页：用 `memmove` 腾位/前移（第三参数乘 `sizeof(ElemType)`），并给出等价下标循环；扩容用 `realloc` + `L->size += L->inc` | `2.1_…_.c`：用 for 循环逐元素后移/前移，扩容加 `LISTINCREMENT` | **写法不同**（语义一致） |
| 有序归并 | 第 16 页：算法 2.7 `MergeList_Sq(SqList La, SqList Lb)` 返回**新建的 Lc**，并先把 `Lc->len = Lc->size` 当写指针用 | `2.1_…_.c`：`MergeList(SqList La, SqList Lb, SqList *Lc)` 通过指针形参返回结果 | **接口与编号不同** |
| 单链表插入/建表 | 第 17–18 页：算法 2.9 `ListInsert_L(LinkList L, int i, ElemType e)`；算法 2.11 `CreateList(int n, ElemType s[])` 是**尾插法**（尾指针 p，输入顺序=链表顺序） | `2.2_单链表_LinkList.md/.c`：算法 2.9 `ListInsert_L(LinkList *L, …)` 用二级指针；md 把算法 2.11 记为 `CreateList_L` **头插法（输入逆序）**，另补尾插法函数 | **同名编号、相反建表顺序**；指针传参方式不同 |
| 单链表归并 | 第 19 页：算法 2.12 `MergeList(LinkList La, LinkList Lb)`，复用 La 的头结点作 Lc 头结点、循环后 `pc->next = pa ? pa : pb;`、`free(Lb)` | 仓库无单链表归并实现（2.1 的归并是顺序表版本） | **新增**（PPT 有、仓库缺） |
| 双向链表 | 第 20–21 页：算法 2.15 双向（循环）链表插入、算法 2.16 双向链表删除，用辅助 `GetElemPos` | 仓库 2.3 中“算法 2.15”是静态链表的 `Free_SL`，没有双向链表文件 | **同编号不同算法**；双向链表为缺口 |
| 静态链表 | 第 2 章 24 页 PPT 文本中**没有出现“静态链表”**内容 | `2.3_静态链表_StaticLinkList.md/.c`：算法 2.13 `InitSpace_SL`、2.14 `Malloc_SL`、2.15 `Free_SL` | **PPT 缺口**（仓库独有） |
| 一元多项式 | 第 22–24 页：**顺序存储**（`Term` 数组 + `termNum`，`Poly` 为指针类型），指数**递增** `0≤e1<…<em`；算法 2.19 构建、2.21 相加（预分配 pam+pbn、`Compare` 分支、memcpy 剩余、realloc 缩小） | `2.4_一元多项式表示及相加.md/.c`：**带头结点单链表**（`PNode{coef,expn,next}`、`Polynomial`），md 称指数**递减**，相加为“尾插新建”，并注明严书原算法 2.18/2.19/2.20 是“指针重排、零新建” | **存储结构、指数次序、算法编号均不同** |
| ADT 层算法复杂度 | 第 8 页：Union 与 IsEqual 在“GetElem/ListInsert 与表长无关、LocateElem 与表长成正比”的假设下均为 **O(m×n)**，并指出换存储结构可数量级提升 | 现有例题文件只在顺序表部分给出 O(1)/O(n)/均摊，未从 ADT 基本操作的实现角度讨论复杂度 | **新增视角** |
| 例题题型 | 例2-1 并集、例2-2 去重、例2-3 判两集合相等 | `第2章_例题与考法解析.md` 的题 2-1~2-8：平均移动次数、删除最小值、就地逆置、链表逆置、删除 x、快慢指针判环、有序归并、选型 | **题源不同**（PPT 的“去重/判等”仓库无对应） |

---

## 三、易错点 / 考试提醒

1. **插入与删除的合法区间不同**：顺序表插入 `1 ≤ i ≤ len+1`（可插到表尾），删除 `1 ≤ i ≤ len`（第 12、15 页）；链表插入同样允许 `i = 表长+1`。
2. **先扩容、后移动、再插入**：扩容必须在腾位之前完成，且 `realloc` 改的是 **`L->elem` 元素区**而不是结构记录；扩容成功后要 `L->size += L->inc`（第 13 页）。
3. **`memmove` 的第三参数是字节数**，必须乘 `sizeof(ElemType)`；插入时源地址是 `L->elem+i-1`、目的地址是 `L->elem+i`，删除时是把 `p+1` 起的 `len-i` 个元素移到 `p`（第 14、15 页）。
4. **归并时 Lc 的 len 语义特殊**：PPT 用 `Lc->len = Lc->size` 先把长度当作容量/写指针上界，阅读代码时不要按“len 是有效元素个数”去理解（第 16 页）。
5. **链表插入指针顺序不能反**：单链表 `s->next = p->next; p->next = s;`；双向链表四步中 PPT 明确 ④`p->next = s` 不能与 ③`s->prev = p` 对调（第 17、20 页）。
6. **双向链表删除两句都要写**（①改 next 链、②改 prev 链），并 `free(p)`；缺少任一句都会留下悬挂链（第 21 页）。
7. **单链表归并的两个细节**：复用 La 的头结点（`Lc = pc = La`）以减少分配；循环结束后用 `pc->next = pa ? pa : pb;` 一次接上剩余段，然后 `free(Lb)`（第 19 页）。
8. **不要脱离存储结构谈 ADT 算法的复杂度**：Union/IsEqual 的 O(m×n) 是在“LocateElem 与表长成正比”等假设下得到的（第 8 页），换存储结构结论就变。
9. **多项式相加**：指数相等且系数和为 0 时必须**消去该项**；预分配 `pam+pbn` 后要按实际项数 k 用 `realloc` 缩小；指数按**递增**有序（第 22、24 页），与仓库链表版“指数递减”相反，比较时先确认方向。
10. **PPT 页面写法提醒**（照抄时核对）：第 6 页用 `ListLength`/`GetElem(Lb,i,e)`，与第 4 页 ADT 的 `ListLen`/`GetElem(L,i)` 不一致；第 23 页示例 `Term tsb[]` 含 4 项但调用 `CreatePoly(tsb, 3)`；第 14 页代码注释与示意图里出现 `ListInsert_Sq`、`length` 等名称，与第 10 页定义（`ListInsert`、`len`）写法混用。这些属 PPT 原样，做题按题意取一种即可。

---

## 四、本章 PPT 出现的算法/函数清单

| PPT 页 | 算法编号 | 函数（PPT 原名） | 仓库对应文件 |
|---|---|---|---|
| 第 5–6 页 | 算法 2.1 | `void Union(List La, List Lb)` / `Status union(List La, List Lb)` | `2.1_顺序表_SqList.c`（`Union(SqList *La, SqList Lb)`） |
| 第 8 页 | 算法 2.2 | `Status IsEqual(List La, List Lb)` | 无（仓库 2.1 把“算法2.2”用于 MergeList，两者不是同一个算法） |
| 第 11 页 | 算法 2.3 | `SqList InitList(int size, int inc)` | `2.1_顺序表_SqList.c`（`InitList(SqList *L)`，签名不同） |
| 第 12–14 页 | 算法 2.4 | `Status ListInsert(SqList L, int i, ElemType e)` | `2.1_顺序表_SqList.c`（`ListInsert(SqList *L, int i, ElemType e)`） |
| 第 15 页 | 算法 2.5 | `ElemType ListDelete(SqList L, int i)` | `2.1_顺序表_SqList.c`（`ListDelete(SqList *L, int i, ElemType *e)`） |
| 第 16 页 | 算法 2.7 | `SqList MergeList_Sq(SqList La, SqList Lb)` | `2.1_顺序表_SqList.c`（`MergeList(SqList La, SqList Lb, SqList *Lc)`） |
| 第 17 页 | 算法 2.9 | `Status ListInsert_L(LinkList L, int i, ElemType e)` | `2.2_单链表_LinkList.c`（`ListInsert_L(LinkList *L, …)`） |
| 第 18 页 | 算法 2.11 | `LinkList CreateList(int n, ElemType s[])`（尾插法） | `2.2_单链表_LinkList.c`（`CreateList_L_Tail` 为尾插、`CreateList_L_Head` 为头插；md 将 2.11 记为头插） |
| 第 19 页 | 算法 2.12 | `LinkList MergeList(LinkList La, LinkList Lb)` | 无 |
| 第 20 页 | 算法 2.15 | `Status ListInsert(DuLinkList L, int i, ElemType e)` | 无（仓库 2.3 的算法 2.15 是静态链表的 `Free_SL`） |
| 第 21 页 | 算法 2.16 | `ElemType ListDelete(DuLinkList L, int i)` | 无 |
| 第 20–21 页 | 无编号 | `GetElemPos(L, i)`（双向链表按位序取结点，PPT 作为辅助操作调用） | 无 |
| 第 23 页 | 算法 2.19 | `Poly allocPoly(int m)`、`Poly CreatePoly(Term ts[], int m)` | `2.4_一元多项式表示及相加.c`（`CreatePoly(Polynomial *P, int n)`，链表版） |
| 第 24 页 | 算法 2.21 | `Poly AddPoly(Poly pa, Poly pb)` | `2.4_一元多项式表示及相加.c`（`AddPoly(Polynomial Pa, Polynomial Pb)`，链表版） |

补充：本章 PPT 文本中**没有出现**算法 2.6、2.8、2.10、2.13、2.14、2.17、2.18、2.20（其中 2.8、2.10 在仓库 `2.2_单链表_LinkList.c` 中有实现，2.13/2.14 在 `2.3_静态链表_StaticLinkList.c` 中有实现，2.18/2.20 仅被 `2.4_一元多项式表示及相加.md` 提及为严书原算法）。

---

## 五、结论：本章 PPT 相对现有内容的价值/缺口

1. **价值：同一结构给出“第二套写法”**。PPT 的顺序表是指针类型 + `len/size/inc` + 算法 2.3 带参初始化 + `memmove` 移动 + `realloc` 扩容，与仓库“值类型 + `length/listsize` + 宏常量 + 循环移动”形成对照；对照阅读可避免把某一种写法当成唯一标准答案。
2. **价值：补上“ADT 层算法分析”这一环**。例2-1/2-2/2-3 与 O(m×n) 的讨论把“数据结构 + 基本操作 + 算法效率”串起来，是现有例题文件（只讲存储实现与题目）缺失的层次；例2-2 的“去重”只需把算法 2.1 首行改成 `ClearList(La); int m = 0;`，是很好的“一改即通”示例。
3. **缺口：PPT 有而仓库无**——双向（循环）链表的插入/删除（算法 2.15/2.16）与辅助操作 `GetElemPos`、有序**单链表**归并（算法 2.12）、集合判等 `IsEqual`（算法 2.2）、多项式相加的顺序存储版本（算法 2.19/2.21）。
4. **反向缺口：仓库有而 PPT 无**——静态链表（`2.3`，含算法 2.13/2.14/2.15）与例题文件中的链表逆置、删除 x、快慢指针判环等高频道题；引用编号时必须注明来源（PPT/第 2 版 vs 仓库），因为算法 2.2、2.11、2.15 三处在两套材料中指向不同算法。
5. **建议**：把 PPT 的多项式**顺序存储**版本与仓库的**链表**版本并列为“一题两解”（指数次序相反、预分配 + realloc 缩小 vs 尾插新建），既覆盖 PPT 考点，又保留仓库可编译实现的优势。
