/*
 * ============================================================================
 * 第4章 串 —— 4.3 串的模式匹配：KMP 算法（next / nextval 手算与修正全解）
 * 对应教材：4.3.2 KMP 算法 / 算法 4.9 Index_KMP、算法 4.10 get_next
 * 对应 PPT：第4章 串 第 10～12 页（Index / Index_KMP / get_next）
 * ============================================================================
 *
 * 【知识点讲解】（本文件最核心，请重点阅读）
 *
 * ─────────────────────────── 一、next 数组是什么 ───────────────────────────
 *  next[j] 的含义：模式串第 j 个字符 T[j] 与主串"失配"时，下一次应当拿模式串
 *  的第 next[j] 个字符，去和主串"当前这个"字符继续比对。
 *  失配时"主串指针 i 不动"，只把模式串指针改成 j = next[j]（模式串右滑）——
 *  这是 KMP 比 BF 快的根本原因：i 只增不减，最坏 O(n*m) 降到 O(n+m)。
 *  next 只取决于模式串自身，与主串无关，因此可以预处理一次、反复使用。
 *
 * ────────────────────── 二、手工算 next 的三种方法（必会） ──────────────────────
 *  【方法一：定义法】最稳，不会算错
 *    next[1] = 0；
 *    j >= 2 时： next[j] = ( T[1..j-1] 的"最长相等真前后缀"长度 ) + 1
 *    "真"= 长度必须小于 j-1（不能取 T[1..j-1] 整体）。
 *    例 T="abcac"：
 *      j=2 看 "a"     无相等前后缀      k=0 → next[2]=1
 *      j=3 看 "ab"    无                k=0 → next[3]=1
 *      j=4 看 "abc"   无                k=0 → next[4]=1
 *      j=5 看 "abca"  "a" 长 1          k=1 → next[5]=2
 *      ⇒ next = [0, 1, 1, 1, 2]
 *
 *  【方法二：递推法】考试要求的写法，即本文件的 get_next（i、j 双指针）
 *      next[1] = 0;  i = 1, j = 0;
 *      while (i < T[0])
 *          若 j == 0 或 T[i] == T[j]： i++, j++, next[i] = j;
 *          否则                      ： j = next[j];
 *    逐步推 T="abaabcac"（PPT 第 11~12 页的例子）：
 *      初值 next[1]=0
 *      j==0        → i=2,j=1  next[2]=1
 *      'b'!='a'    → j=next[1]=0
 *      j==0        → i=3,j=1  next[3]=1
 *      'a'=='a'    → i=4,j=2  next[4]=2
 *      'a'!='b'    → j=next[2]=1
 *      'a'=='a'    → i=5,j=2  next[5]=2
 *      'b'=='b'    → i=6,j=3  next[6]=3
 *      'c'!='a'    → j=next[3]=1
 *      'c'!='a'    → j=next[1]=0
 *      j==0        → i=7,j=1  next[7]=1
 *      'a'=='a'    → i=8,j=2  next[8]=2
 *      ⇒ next = [0, 1, 1, 2, 2, 3, 1, 2]（与 PPT 表格一致）
 *
 *  【方法三：速算口诀】先写 next[1]=0、next[2]=1；再从 j=3 起"往回看"，
 *    在 T[1..j-1] 中找最长的"前缀==后缀"（不能取整体），长度 k ⇒ next[j]=k+1；
 *    找不到时 next[j]=1。一句话：next[j] = 前面那段串自己和自己重叠的长度 + 1。
 *
 * ──────────────────────── 三、next 的特殊情况（易错清单） ────────────────────────
 *   1. next[1] = 0 恒成立；匹配中 j==0 表示"模式串整体右移一位、i 前进"。
 *   2. next[2] = 1 恒成立（T[1..1] 没有"真"前后缀）。
 *   3. 没有相等真前后缀时 next[j] = 1（不是 0！只有 next[1] 才是 0）。
 *   4. 取值范围 0 <= next[j] <= j-1；j>=2 时 1 <= next[j] <= j-1。
 *   5. 全同字符段 T="aaaaab"：next = [0,1,2,3,4,5]（不是 [0,1,1,1,1,1]）。
 *   6. 周期串 "abab"→[0,1,1,2]、"abcabc"→[0,1,1,1,2,3]；前后缀允许"重叠"。
 *   7. m=1：next=[0]；m=2：next=[0,1]（边界别漏位）。
 *   8. 下标从 0 起的教材常写 next[0] = -1，其余各位比严书小 1，答题先看下标起点。
 *   9. next[j] = 最长相等真前后缀"长度 + 1"，少加 1 是最常见扣分点。
 *  10. 递推回退必须 j = next[j]，用 j-- 或 j-1 会退化成 O(n*m)。
 *  11. 忽略"真"字（取整体）⇒ 任何串都会得到 next[j] = j，必错。
 *  12. next 与主串无关，别把主串内容掺进 next 的计算。
 *
 * ─────────────────────── 四、next 的修正：nextval（改进 next） ───────────────────────
 *  为什么修正：失配后若 T[j] == T[next[j]]，那么"换到 next[j] 再比"必然还是失配，
 *    白比一次。极端例子 S="aaabaaaab"、T="aaaab"（next=[0,1,2,3,4]）：
 *    S[5]='b' 与 T[5]='a' 失配后，next 会依次拿 T[4]、T[3]、T[2]、T[1] 去比，
 *    全是 'a'，4 次注定失败；用 nextval=[0,0,0,0,4] 则 j=0 直接让 i 前进。
 *    （本文件第 4 组演示会打印两种做法的比较次数：13 次 vs 10 次。）
 *
 *  修正规则（两条，必背）：
 *    nextval[1] = 0；
 *    j >= 2：若 T[j] == T[next[j]] 则 nextval[j] = nextval[next[j]]（继承已修正值）
 *            否则                  nextval[j] = next[j]      （照抄 next）
 *    口诀：相等就继承，不等就照抄。必须先算 next、再从左到右逐位修正。
 *
 *  手工三步法：① 用上面的方法算出 next；② 逐位比较 T[j] 与 T[next[j]]；
 *    ③ 按规则赋值（"继承"时用的是已经修正过的 nextval）。
 *  例 T="abcac"，next=[0,1,1,1,2]：
 *    j=2: T[2]='b' != T[1]='a' ⇒ nextval[2]=next[2]=1
 *    j=3: T[3]='c' != T[1]='a' ⇒ nextval[3]=next[3]=1
 *    j=4: T[4]='a' == T[1]='a' ⇒ nextval[4]=nextval[1]=0   ← 修正发生
 *    j=5: T[5]='c' != T[2]='b' ⇒ nextval[5]=next[5]=2
 *    ⇒ nextval = [0, 1, 1, 0, 2]
 *
 *  直接法（与修正法完全等价，见下面 get_nextval）：在求 next 的过程中，
 *    若 T[i] == T[j] 就写 nextval[i] = nextval[j]，否则写 j；回退时用 nextval[j]。
 *
 * ────────────────────────── 五、匹配过程与复杂度 ──────────────────────────
 *  i = pos, j = 1;
 *  while (i <= S[0] && j <= T[0])
 *      if (j == 0 || S[i] == T[j]) { i++; j++; }   —— 匹配，或 j 回退到 0 后整体右移
 *      else j = next[j];                           —— 失配，只移动模式串指针
 *  结束：j > T[0] ⇒ 成功，返回 i - T[0]；i > S[0] ⇒ 失败，返回 0。
 *  用 next 还是 nextval，这个匹配函数一个字都不用改，只换数组即可。
 *  复杂度：求 next/nextval O(m)，匹配 O(n)，合计 O(n+m)，额外空间 O(m)。
 *
 * ────────────────────── 六、本文件运行后能看到什么 ──────────────────────
 *  【1】教材例子 S="ababcabcacbab"、T="abcac"：next / nextval / 首次匹配位置。
 *  【2】"三法互验"表：对 6 个模式串同时给出 next(递推)、next(定义法)、
 *       nextval(由 next 修正)、nextval(直接法)，并打印一致性检查结果。
 *       注意 "aaaaab"、"aabaabaaa" 这两个特殊情况（全同字符 / 前缀自我重叠）。
 *  【3】PPT 例题 T="abaabcac" 的手算结果复核。
 *  【4】用 next 与 nextval 匹配同一组串时的比较次数对比（体现"修正"的价值）。
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 串的定长顺序存储（与 4.1/4.2 一致） ---------- */
#define MAXSTRLEN 255
#define OK       1
#define ERROR    0
typedef int   Status;                          /* 状态返回类型 */
typedef unsigned char SString[MAXSTRLEN + 1];  /* s[0] 存长度 */

/* 由 C 字符串生成 SString */
Status StrAssign(SString T, const char *chars)
{
    int len = (int)strlen(chars);
    if (len > MAXSTRLEN) return ERROR;
    T[0] = (unsigned char)len;
    for (int i = 0; i < len; i++) T[i + 1] = (unsigned char)chars[i];
    return OK;
}

/* 输出串 */
void StrPrint(SString S)
{
    for (int i = 1; i <= S[0]; i++) putchar((char)S[i]);
    printf("\n");
}

/* ---------- 算法 4.10：get_next（递推法求经典 next） ---------- */
/* next 下标 1..T[0]；调用方保证 next 大小 >= MAXSTRLEN+1 */
void get_next(SString T, int next[])
{
    int i = 1, j = 0;
    next[1] = 0;                       /* 递推初值：j=1 失配时整体右移 */
    while (i < T[0]) {                 /* 用 i 扫描模式串自身 */
        if (j == 0 || T[i] == T[j]) {
            i++; j++;
            next[i] = j;               /* next[i] = 最长相等真前后缀长度 + 1 */
        } else {
            j = next[j];               /* 不匹配则 j 回退，继续比 */
        }
    }
}

/* ---------- 定义法求 next（暴力枚举"最长相等真前后缀"，用于校验手算） ---------- */
/* 复杂度 O(m^3)，只作教学/校验用；结果必须与 get_next 完全相同 */
void get_next_by_def(SString T, int next[])
{
    int m = T[0];
    next[1] = 0;
    for (int j = 2; j <= m; j++) {
        int best = 0;                          /* 最长相等真前后缀的长度 k */
        for (int k = 1; k <= j - 2; k++) {     /* 真前后缀：长度必须 < j-1 */
            int same = 1;
            for (int x = 1; x <= k; x++) {     /* T[1..k] 与 T[j-k..j-1] 逐位比 */
                if (T[x] != T[j - k + x - 1]) { same = 0; break; }
            }
            if (same) best = k;                /* 取最大的 k */
        }
        next[j] = best + 1;                    /* 关键：最后 +1 */
    }
}

/* ---------- 算法：get_nextval（直接法，一次算出改进的 nextval） ---------- */
void get_nextval(SString T, int nextval[])
{
    int i = 1, j = 0;
    nextval[1] = 0;
    while (i < T[0]) {
        if (j == 0 || T[i] == T[j]) {
            i++; j++;
            if (T[i] != T[j]) nextval[i] = j;        /* 不相同：与 next 一样 */
            else              nextval[i] = nextval[j]; /* 相同：继承修正值 */
        } else {
            j = nextval[j];                         /* 注意：回退用 nextval */
        }
    }
}

/* ---------- 由 next 修正得到 nextval（考试手算的三步法，逐步等价实现） ---------- */
void nextval_from_next(SString T, const int next[], int nextval[])
{
    nextval[1] = 0;
    for (int j = 2; j <= T[0]; j++) {
        if (T[j] == T[next[j]]) nextval[j] = nextval[next[j]]; /* 相等：继承 */
        else                    nextval[j] = next[j];          /* 不等：照抄 */
    }
}

/* ---------- 算法 4.9：Index_KMP（匹配，同时统计比较轮数） ---------- */
/* 返回匹配首位置(1..n)，失败返回 0；*cmp 返回比较轮数（可为 NULL） */
int Index_KMP_Cmp(SString S, SString T, int pos, int next[], int *cmp)
{
    int i = pos;   /* 主串指针（只增不减） */
    int j = 1;     /* 模式串指针 */
    int cnt = 0;
    while (i <= S[0] && j <= T[0]) {
        cnt++;
        if (j == 0 || S[i] == T[j]) {
            i++; j++;                       /* 匹配，或 j 回退到 0 后强制前进 */
        } else {
            j = next[j];                    /* 失配：仅移动模式串指针，i 不动 */
        }
    }
    if (cmp) *cmp = cnt;
    if (j > T[0]) return i - T[0];          /* 成功 */
    else          return 0;                 /* 失败 */
}

int Index_KMP(SString S, SString T, int pos, int next[])
{
    return Index_KMP_Cmp(S, T, pos, next, NULL);
}

/* ---------- BF 匹配（对照用，统计比较轮数） ---------- */
int Index_BF_Cmp(SString S, SString T, int pos, int *cmp)
{
    int i = pos, j = 1, cnt = 0;
    while (i <= S[0] && j <= T[0]) {
        cnt++;
        if (S[i] == T[j]) { i++; j++; }
        else { i = i - j + 2; j = 1; }      /* 主串指针回退——BF 慢在这里 */
    }
    if (cmp) *cmp = cnt;
    return (j > T[0]) ? i - T[0] : 0;
}

/* ---------- 工具：打印一个模式串的 next / nextval 四种算法结果并校验 ---------- */
static void print_array(const char *name, const int a[], int m)
{
    printf("  %-18s", name);
    for (int i = 1; i <= m; i++) printf("%3d", a[i]);
    printf("\n");
}

static int same_array(const int a[], const int b[], int m)
{
    for (int i = 1; i <= m; i++) if (a[i] != b[i]) return 0;
    return 1;
}

void show_pattern(const char *chars)
{
    SString T;
    int next1[MAXSTRLEN + 1], next2[MAXSTRLEN + 1];
    int nv1[MAXSTRLEN + 1], nv2[MAXSTRLEN + 1];
    int m;

    StrAssign(T, chars);
    m = T[0];

    get_next(T, next1);            /* 递推法 */
    get_next_by_def(T, next2);     /* 定义法 */
    nextval_from_next(T, next1, nv1);  /* 由 next 修正 */
    get_nextval(T, nv2);           /* 直接法 */

    printf("模式串 T = \"%s\"（长度 %d）\n", chars, m);
    print_array("next(递推法)", next1, m);
    print_array("next(定义法)", next2, m);
    print_array("nextval(修正)", nv1, m);
    print_array("nextval(直接法)", nv2, m);
    printf("  校验：两法 next %s，两法 nextval %s\n",
           same_array(next1, next2, m) ? "一致 √" : "不一致 ×",
           same_array(nv1, nv2, m) ? "一致 √" : "不一致 ×");
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SString S, T;
    int next[MAXSTRLEN + 1], nextval[MAXSTRLEN + 1];
    int pos, pos2, cmp1, cmp2, cmp0;

    StrAssign(S, "ababcabcacbab");
    StrAssign(T, "abcac");

    printf("【1】教材例子：S = \"ababcabcacbab\"，T = \"abcac\"\n");
    printf("    主串   S："); StrPrint(S);
    printf("    模式串 T："); StrPrint(T);

    get_next(T, next);
    printf("    next 数组：");
    for (int i = 1; i <= T[0]; i++) printf("next[%d]=%d  ", i, next[i]);
    printf("\n");

    get_nextval(T, nextval);
    printf("    nextval（由 next 修正）：");
    for (int i = 1; i <= T[0]; i++) printf("nextval[%d]=%d  ", i, nextval[i]);
    printf("\n");

    pos = Index_KMP(S, T, 1, next);
    pos2 = Index_KMP(S, T, 1, nextval);
    printf("    KMP(经典 next)   匹配位置 = %d（首次出现于主串第 %d 个字符）\n", pos, pos);
    printf("    KMP(改进 nextval)匹配位置 = %d（与上面相同：修正只减少比较次数）\n\n", pos2);

    printf("【2】三法互验：6 个模式串的 next / nextval（含特殊情况）\n\n");
    show_pattern("abcac");        /* 教材例子 */
    show_pattern("abaabcac");     /* PPT 第 11~12 页例子 */
    show_pattern("aaaaab");       /* 特殊情况：全同字符段 ⇒ next=0,1,2,3,4,5 */
    show_pattern("aabaabaaa");    /* 特殊情况：前缀自我重叠 ⇒ 修正量较大 */
    show_pattern("ababaaaba");    /* 综合练习 */
    show_pattern("abcabcac");     /* 周期串 */

    printf("【3】PPT 例题复核：T = \"abaabcac\" 应为 next = 0 1 1 2 2 3 1 2、nextval = 0 1 0 2 1 3 0 2\n\n");

    printf("【4】nextval 的价值：同一组串，比较次数对比\n");
    StrAssign(S, "aaabaaaab");
    StrAssign(T, "aaaab");
    get_next(T, next);
    get_nextval(T, nextval);
    pos  = Index_KMP_Cmp(S, T, 1, next, &cmp1);
    pos2 = Index_KMP_Cmp(S, T, 1, nextval, &cmp2);
    cmp0 = 0; Index_BF_Cmp(S, T, 1, &cmp0);
    printf("    S = \"aaabaaaab\"，T = \"aaaab\"\n");
    printf("    next    = [0,1,2,3,4]  → 失配后要拿 T[4]、T[3]、T[2]、T[1] 反复比 'a'，全是无用比较\n");
    printf("    nextval = [0,0,0,0,4]  → j 直接回退到 0，i 前进\n");
    printf("    匹配位置都是 %d；比较轮数：BF %d 次，用 next %d 次，用 nextval %d 次（省 %d 次）\n\n",
           pos, cmp0, cmp1, cmp2, cmp1 - cmp2);

    printf("【5】结论提醒：\n");
    printf("    · next[j] = T[1..j-1] 的最长相等\"真\"前后缀长度 + 1；next[1]=0、next[2]=1 恒成立。\n");
    printf("    · 无相等前后缀时 next[j]=1（不是 0）；全同字符段 next 为 0,1,2,3,…。\n");
    printf("    · 修正规则：T[j]==T[next[j]] ⇒ nextval[j]=nextval[next[j]]；否则 nextval[j]=next[j]。\n");
    printf("    · nextval 不改变匹配位置，只减少\"注定失配\"的比较次数。\n");

    return 0;
}
