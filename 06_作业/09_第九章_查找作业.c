/* 08_第九章_查找作业.c —— 第九章作业四道题的验算程序
 *
 * 覆盖：
 *   第 1、2 题  散列表基本思想与冲突处理方法（概念题，用第 3 题的实例说明）
 *   第 3 题      散列表 a（线性探测）/ b（二次探测），落位、探测次数、成功与失败 ASL
 *   第 4 题      折半查找的递归算法（成功返回位序，失败返回 0）+ 比较次数
 *
 * 编译：gcc -Wall -Wextra -std=c11 08_第九章_查找作业.c -o 08
 */
#include <stdio.h>

#define M 10            /* 散列表长 10，地址 0..9 */
#define P 7             /* 哈希函数 H(key) = key MOD 7，值域 0..6 */
#define EMPTY (-1)

static const int KEYS[] = {19, 24, 10, 17, 15, 38, 18, 40};
#define NKEY ((int)(sizeof KEYS / sizeof KEYS[0]))

/* ------------------------------------------------------------------ */
/* 第 3 题：线性探测再散列  di = 1,2,3,...                             */
/* 参数：t 散列表；key 待插入关键字；pos 回填落位                          */
/* 返回：本次插入的比较（探测）次数                                       */
/* ------------------------------------------------------------------ */
static int InsertLinear(int t[], int key, int *pos)
{
    int h = key % P, i = 0, probes = 0, addr;

    for (;;) {
        addr = (h + i) % M;
        probes++;
        if (t[addr] == EMPTY) {
            t[addr] = key;
            *pos = addr;
            return probes;
        }
        i++;
    }
}

/* ------------------------------------------------------------------ */
/* 第 3 题：二次探测再散列  di = 1^2, -1^2, 2^2, -2^2, ...              */
/* 注意：m=10 时平方数只覆盖 {0,1,4,9,6,5} 六个偏移，不能保证走遍全表，     */
/*      所以这里给定 OFF 表上限，找到空位即返回，找不到返回 -1。            */
/* ------------------------------------------------------------------ */
static int InsertQuad(int t[], int key, int *pos)
{
    static const int OFF[] = {0, 1, -1, 4, -4, 9, -9, 16, -16};
    int h = key % P, k, probes = 0, addr;
    int n = (int)(sizeof OFF / sizeof OFF[0]);

    for (k = 0; k < n; k++) {
        addr = ((h + OFF[k]) % M + M) % M;
        probes++;
        if (t[addr] == EMPTY) {
            t[addr] = key;
            *pos = addr;
            return probes;
        }
    }
    *pos = -1;
    return probes;
}

/* 打印散列表一行（下标 + 内容） */
static void PrintTable(const char *name, const int t[])
{
    int i;
    printf("  %s 下标 :", name);
    for (i = 0; i < M; i++) printf("%4d", i);
    printf("\n  %s 内容 :", name);
    for (i = 0; i < M; i++) {
        if (t[i] == EMPTY) printf("%4s", "--");
        else               printf("%4d", t[i]);
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/* 第 3 题：线性探测的失败 ASL                                           */
/* 约定：从哈希地址 i（i = 0..P-1）出发，探测到空位为止的比较次数求和，     */
/*      分母取哈希函数值域 P（教材口径）；若分母取表长 M，见注释。          */
/* ------------------------------------------------------------------ */
static void FailASL(const int t[])
{
    int i, j, sum = 0;

    for (i = 0; i < P; i++) {
        int probes = 0, addr;
        for (j = 0; j < M; j++) {
            addr = (i + j) % M;
            probes++;
            if (t[addr] == EMPTY) break;
        }
        printf("    H=%d 出发探测到空位共 %d 次\n", i, probes);
        sum += probes;
    }
    printf("  失败 ASL = %d / %d = %.4f（分母取 H 值域 %d）\n",
           sum, P, (double)sum / P, P);
    printf("            = %d / %d = %.4f（若分母取表长 %d）\n",
           sum, M, (double)sum / M, M);
}

static void DemoHash(void)
{
    int ta[M], tb[M], pos, i, sumA = 0, sumB = 0, probes;

    for (i = 0; i < M; i++) { ta[i] = EMPTY; tb[i] = EMPTY; }

    printf("== 第 3 题：H(key) = key MOD %d，表长 %d ==\n", P, M);
    printf("关键字逐个插入（比较次数 = 探测过的地址个数，含首次命中空位那次）\n");

    printf("\n[表 a] 线性探测 di = 1,2,3,...\n");
    printf("  关键字  H(key)  探测序列            落位  次数\n");
    for (i = 0; i < NKEY; i++) {
        int h = KEYS[i] % P;
        probes = InsertLinear(ta, KEYS[i], &pos);
        sumA += probes;
        printf("  %5d   %4d    从 %d 起连续 %d 个   %3d   %3d\n",
               KEYS[i], h, h, probes, pos, probes);
    }
    PrintTable("a", ta);
    printf("  成功 ASL = %d / %d = %.2f\n", sumA, NKEY, (double)sumA / NKEY);

    printf("\n[表 b] 二次探测 di = 1,-1,4,-4,9,-9,...\n");
    printf("  关键字  H(key)  落位  次数\n");
    for (i = 0; i < NKEY; i++) {
        probes = InsertQuad(tb, KEYS[i], &pos);
        sumB += probes;
        printf("  %5d   %4d    %3d   %3d\n", KEYS[i], KEYS[i] % P, pos, probes);
    }
    PrintTable("b", tb);
    printf("  成功 ASL = %d / %d = %.2f\n", sumB, NKEY, (double)sumB / NKEY);

    printf("\n[表 a] 失败 ASL\n");
    FailASL(ta);

    printf("\n[表 b] 失败 ASL：不适用常规算法\n");
    printf("  di 取平方数，模 %d 后只落在 {0,1,4,9,6,5} 这几种偏移上；\n", M);
    printf("  从某些地址出发会在已占用位置间循环，永远碰不到空位。\n");
    printf("  例：从 H=2 出发只会经过 2,3,1,6,8,…，{0,4,7,9} 一次都到不了。\n");
}

/* ------------------------------------------------------------------ */
/* 第 4 题：折半查找（递归）                                             */
/* 参数：a 有序表（升序，下标 0..n-1）；low/high 当前区间；key 待查         */
/* 返回：成功返回位序（1..n），失败返回 0                                 */
/* ------------------------------------------------------------------ */
static int BinSearchRec(const int a[], int low, int high, int key, int *cmps)
{
    int mid;

    if (low > high) return 0;              /* 区间为空 ⇒ 失败 */
    mid = (low + high) / 2;
    (*cmps)++;
    if (a[mid] == key) return mid + 1;     /* 位序 = 下标 + 1，避开 0 号歧义 */
    if (a[mid] < key)  return BinSearchRec(a, mid + 1, high, key, cmps);
    return BinSearchRec(a, low, mid - 1, key, cmps);
}

static void DemoBinSearch(void)
{
    /* 教材例：11 个元素的有序表 */
    static const int a[] = {5, 13, 19, 21, 37, 56, 64, 75, 80, 88, 92};
    static const int probe[] = {21, 85, 5, 92, 100, 37};
    int n = (int)(sizeof a / sizeof a[0]);
    int i, cmps, r;

    printf("\n== 第 4 题：折半查找（递归），表长 n = %d ==\n", n);
    printf("  有序表：");
    for (i = 0; i < n; i++) printf("%3d", a[i]);
    printf("\n\n  查找 key   返回   含义              比较次数\n");
    for (i = 0; i < (int)(sizeof probe / sizeof probe[0]); i++) {
        cmps = 0;
        r = BinSearchRec(a, 0, n - 1, probe[i], &cmps);
        printf("  %8d   %4d   %-16s   %2d\n",
               probe[i], r, r ? "成功（位序）" : "失败返回 0", cmps);
    }
    printf("\n  判定树高 = ceil(log2(n+1)) = 4，最多比较 4 次\n");
}

int main(void)
{
    DemoHash();
    DemoBinSearch();
    return 0;
}
