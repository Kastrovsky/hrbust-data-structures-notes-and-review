# 第4章 串 —— PPT 课件要点与对照

> 来源：学习资料/PPT课件文本/《数据结构》（C语言版-第2版）第4章 串_文本.md（共 13 页）；本章 PPT 要点与仓库现有讲解的对照补充。
> 说明：页码对应上面那份逐页提取文本中的“第 X 页”，全部内容均取自该 PPT，未作发挥。

---

## 一、PPT 逐节要点（按讲课顺序）

### 4.1 串类型的定义（PPT 第 2 页）

- 串是由零个或多个字符组成的**有限序列**，记作 s = "a1a2…an"（n ≥ 0）；n 为**串的长度**；零个字符的串是**空串**（长度 0）。
- 串中任意个**连续**字符组成的子序列称为该串的**子串**，包含子串的串称为**主串**；字符在序列中的序号称为字符在串中的**位置**；子串在主串中的位置 = 其第一个字符在主串中的位置。
- 例子：a="BEI"、b="JING"、c="BEIJING"、d="BEI JING"：长度分别 3、4、7、8；a 在 c、d 中位置都是 1，b 在 c 中位置 4、在 d 中位置 5（d 中第 4 个字符是空格）。
- **串相等**：长度相等且对应位置字符全相等。
- 双引号不属于串值，只用于与变量名/常量区分；空格是合法字符；由空格组成的串叫**空格串**（不是空串），其长度为空格个数。PPT 强调需区分“空串”与“空格串”。

### ADT String（PPT 第 3 页）

- 数据对象 D = { ai | ai ∈ CharacterSet, i = 1..n, n ≥ 0 }；数据关系 R1 = { <a(i-1), ai> }。
- 基本操作清单（**新版命名**）：`StrNew`（由 C 串构造）、`StrFree`、`StrClear`、`StrEmpty`、`StrLen`、`StrCmp`、`StrCopy`、`StrConcat`、`StrSub(S,pos,len)`、`SStrRange(S,a,b)`（保留 [a..b] 区间串值）、`Index(S,T,pos)`（模式匹配，返回位置或 0）、`StrAssign(S,pos,cs)`（用 C 串覆盖第 pos 位起的串值）、`StrInsert(S,pos,cs)`、`StrDelete(S,pos,len)`。
- 每个操作都带“初始条件 / 操作结果”的前提约束（例如 `StrSub` 要求 1 ≤ pos ≤ StrLen(S) 且 0 < len ≤ StrLen(S)-pos+1）——考试常考**参数合法性判断**。

### 4.2.1 C 语言串的存储表示（PPT 第 4 页）

- C 的串常量（串字面值）用双引号括起，**内部表示不含双引号，但在末尾附加空字符 '\0'**，因此物理存储单元数比引号内字符数多 1；长度必须扫描完才能确定。
- 四种声明形式：`char str1[15]`（16 单元、最多 15 字符）、`char str2[] = "..."`（栈区）、`char *str3 = "..."`（指向堆/静态区）、`char *str4`（未分配空间）。
- str2 始终指向栈区基址；str3 可改指向别处，原区域可能需释放，否则内存泄漏——PPT 明确点出这是“C 语言串的内存安全问题之一”。

### 4.2.2 短串的存储表示（PPT 第 5 页）

- 长度限在 **254 以内**的串称为**短串**；表示：`#define MAXSTRLEN 254`、`typedef char *SStr;`。
- 约定：**动态分配“串长 + 2”个字符单元，0 号单元存串长，串值末尾附加 '\0'**。
- 辅助操作 `allocSStr(len)`：len 超限则截为 MAXSTRLEN，`calloc(len+2, sizeof(char))` 失败即 `exit(OVERFLOW)`；`S[0] = len` 先记录**容量**（未赋串值前还不是真实串长）。回收用 `SStrFree(S)` → `free(S)`。
- 超出预定长度的部分被舍去，称为**截断**。

### 算法 4.3～4.6（PPT 第 6～9 页）

| PPT 页 | 算法 | 函数 | 要点 |
|---|---|---|---|
| 第 6 页 | 算法 4.3 | `SStrSub(S,pos,len)` | 参数合法性检查 → `allocSStr(len)` → `memcpy(Sub+1, S+pos, len)` → `Sub[0]=len; Sub[len+1]='\0'` |
| 第 7 页 | 算法 4.4 | `SStrRange(S,a,b)` | 保留 [a-1..b-1] 区间串值：`S[0]=b-a+1`、`memcpy(S+1, S+a, S[0])`、补 '\0'；O(N) |
| 第 8 页 | 算法 4.5 | `SStrConcat(S1,S2)` | 三种分支：不截断（按需分配）／截断（S1 未满，取满 MAXSTRLEN）／仅取 S1；末尾补 '\0' |
| 第 9 页 | 算法 4.6 | `LStrConcat(S1,S2)` | **长串**表示 `typedef struct { char *sv; int len; int size; } *LStr;`（sv 串值数组、len 长度、size 容量），按 len 之和分配并 `memcpy` 拼接 |

- 连接的分支讨论是本章少见的**代码阅读/填空考点**：先判断 `S1[0]+S2[0] <= MAXSTRLEN`，再判断 `S1[0] < MAXSTRLEN`，否则只保留 S1。

### 4.3.1 定位函数 Index（BF，PPT 第 10 页）

- 算法 4.8 `Index(SStr S, SStr T, int pos)`：`i=pos, j=1`；相等则 `++i, ++j`；不等则 `i = i-j+2; j = 1`（**主串指针回退**）；`j > T[0]` 返回 `i - T[0]`，否则返回 0。
- 图示例子：S = "ababcabcacbab"（13 字符）、T = "abcac"。
- PPT 说明：算法 4.1 是调用串基本操作给出的定位函数，而算法 4.8 采用短串存储结构、**不依赖其他串操作**。

### 4.3.2 KMP 算法（PPT 第 11 页）

- 算法 4.9 `Index_KMP`：与 BF 相比只改两处 —— ① 增设模式串 next 数组；② `while` 内 `else` 子句改为 `j = next[j]`（模式串右移，**i 不动**）。
- 图 4.5 给出 T = "abaabcac" 的 next 表：**0 1 1 2 2 3 1 2**（与仓库讲解、配套代码完全一致）。

### 求 next（PPT 第 12 页）

- 算法 4.10 `get_next(SStr T, int *next)`：`i=1, j=0, next[1]=0`；`while (i < T[0])` 中若 `j==0 || T[i]==T[j]` 则 `++i; ++j; next[i]=j;`，否则 `j = next[j]`。
- 图 4.7 演示同一模式串 "abaabcac" 求 next 的过程，结果同上表。
- **注意：本章 PPT 只讲到 next，没有单独的 nextval 页**（nextval 属于教材 4.3.2 的“改进算法”延伸）；仓库已在 `4.3_串的模式匹配_KMP.md` 补齐 nextval 手算、特殊情况与修正专章。

### 4.4.2 建立词索引表（PPT 第 13 页）

- 算法 4.12 的 `main`：`WordList wdlist`（词表）+ `IdxList idxlist`（索引表），对 `bn_titles[]` 中每本书名调用 `ExtractKeyWord` 提取关键词、`InsertIdxList` 插入索引表，最后 `PrintIdxList` 输出；书号如 "005 Computer Data Structures" 等。
- PPT 建议在 **AnyviewC** 可视交互环境中跟踪算法过程；输出见教材图 4.11。
- 这是本章唯一一个“应用型综合算法”，仓库暂未实现，属于可选补充项。

---

## 二、与现有讲解的对照（差异 / 新增）

| # | 项目 | 新版 PPT（第 2 版教材） | 仓库现有讲解 | 处理建议 |
|---|---|---|---|---|
| 1 | 串的存储表示 | **短串 SStr**：`typedef char *SStr`，动态 `calloc(len+2)`，**0 号单元存长度且串值末尾补 '\0'**，上限 254 | 4.1 用**定长顺序串 SString**：`unsigned char SString[MAXSTRLEN+1]`，`s[0]` 存长度（上限 255），**不存 '\0'** | 两者都要会：写题时先看题目给的是哪种表示；共同约定都是“0 号单元存长度、1 基下标” |
| 2 | 长串表示 | 新增 **LStr**（`char *sv; int len; int size`）与**算法 4.6 LStrConcat**，含“按需扩容/容量 size”的概念 | 现有讲解未涉及长串结构体表示 | 已在 `4.2` 之外补记：长串的 len/size 区分是“长度 vs 容量”的经典考点 |
| 3 | ADT 操作命名 | `StrNew/StrFree/StrClear/StrLen/StrCmp/StrCopy/StrConcat/StrSub/SStrRange/StrAssign/StrInsert/StrDelete` | 4.1 用 `StrAssign/StrCopy/StrEmpty/StrLength/StrCompare/ClearString/Concat/SubString` | 名称不同、语义相同；考试以题目给的 ADT 名为准（`SubString` ↔ `StrSub`） |
| 4 | 算法编号 | 4.3 SStrSub、4.4 SStrRange、4.5 SStrConcat、4.6 LStrConcat、**4.8 Index（BF）**、4.9 Index_KMP、4.10 get_next | 仓库按“4.2 BF、4.3 KMP”组织文件 | 引用编号时说明版本差异，避免与书上编号对不上 |
| 5 | 截断语义 | `SStrConcat` 的三种分支 + `allocSStr` 超限自动截为 254 | 4.1 讲的是“超长返回 ERROR” | **差异明确**：老版返回错误，新版自动截断。答题按题目所给算法写 |
| 6 | 内存安全 | 专门点出 `char *` 与数组的区别、未释放导致内存泄漏 | 现有讲解未提 | 可作简答/选择题素材 |
| 7 | nextval | PPT **未讲**（只到 get_next） | 仓库 `4.3_串的模式匹配_KMP.md` 已补 nextval 手算三步法、特殊情况清单、修正规则与比较次数收益 | 仓库内容**超出 PPT**，属加分项，保留 |
| 8 | 词索引表 | 有完整应用页（算法 4.12 + 书号例子） | 仓库未收录 | 若课时覆盖“串的应用”，建议补一节；否则了解思路即可 |

---

## 三、易错点 / 考试提醒（PPT 反复强调或与常见错误相关）

1. **空串 ≠ 空格串**：`""` 长度为 0；`"   "` 长度为 3。
2. **子串必须连续**；子串位置 = 第一个字符在主串中的位置（不是 0，也不是“第几趟”）。
3. **C 串末尾 '\0' 使存储单元比字符数多 1**；“长度要扫描完才知道”是 C 串与“短串存长度”的关键区别。
4. 短串 `allocSStr` 分配的是 **len+2** 个单元：0 号存长度 + len 个字符 + 1 个 '\0'。
5. `S[0]` 在 `allocSStr` 中先记的是**容量**，赋串值后才是**真实串长**——概念别混。
6. `SStrSub/SStrRange` 必须先做**参数合法性检查**（返回 NULL / ERROR），这是算法题的得分点。
7. `SStrRange` 中 `memcpy(S+1, S+a, S[0])` 的源地址是 `S+a`（a 为 1 基起点），要理解“保留区间后前移”的含义。
8. BF 的 `i = i-j+2` 是**主串回退**；KMP 只做 `j = next[j]`，i 不动——这两句是简答题的采分点。
9. `get_next` 的循环条件是 `i < T[0]`（不是 `<=`），因为 `next[i]` 是在 `i` 自增后才填入的。
10. next 表的下标从 1 开始、`next[1]=0`；写答案时把下标标清楚。

---

## 四、本章 PPT 出现的算法/函数清单（便于对照仓库代码）

| PPT 页 | 算法/函数 | 仓库对应文件 |
|---|---|---|
| 第 5 页 | `allocSStr`、`SStrFree` | 无（新版短串表示，仓库用定长 SString） |
| 第 6 页 | 算法 4.3 `SStrSub` | `4.1_顺序串_SString.c` 的 `SubString`（同思想，老版命名/表示） |
| 第 7 页 | 算法 4.4 `SStrRange` | 无 |
| 第 8 页 | 算法 4.5 `SStrConcat` | `4.1_顺序串_SString.c` 的 `Concat` |
| 第 9 页 | 算法 4.6 `LStrConcat`（长串 LStr） | 无 |
| 第 10 页 | 算法 4.8 `Index`（BF） | `4.2_串的模式匹配_BF.c` |
| 第 11 页 | 算法 4.9 `Index_KMP` | `4.3_串的模式匹配_KMP.c` |
| 第 12 页 | 算法 4.10 `get_next` | `4.3_串的模式匹配_KMP.c`（另有 `get_nextval`、定义法校验 `get_next_by_def`） |
| 第 13 页 | 算法 4.12 词索引表 `main` | 无 |

---

## 五、结论：本章 PPT 相对仓库现有内容的价值

1. **表示法差异**是最大收获：新版短串 SStr（动态、带 '\0'、上限 254）与长串 LStr（len/size）能直接补充“串的存储表示”这一考点的完整性。
2. **算法编号与命名差异**提醒我们答题时要跟随题目给的定义与编号，不能混用两版教材的名字。
3. **next 部分完全一致**：PPT 图 4.5/4.7 的 `"abaabcac"` next = 0 1 1 2 2 3 1 2 与仓库讲解、程序输出三方吻合，说明现有 KMP 讲解可靠。
4. 仓库在 **nextval 修正**、**特殊情况清单**、**手算三步法**上已经超出 PPT 范围，属本章备考的加分内容。
5. 唯一明显缺口是 **4.4.2 词索引表（算法 4.12）** 这类串应用：仓库未实现，可按课时需要补充。
