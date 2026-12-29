/*
 * 第四章 串作业 —— 串基本函数 + KMP 的 next / nextval 计算
 *
 * 对应作业题：
 *   一、简单题（共 2 小题，第 1 小题 40 分，第 2 小题 60 分，共 100 分）
 *   1、设 s = "I AM A STUDENT"，t = "GOOD"。求下列函数结果：
 *      StrLen(s), StrLen(t), StrSub(s,8,7), StrSub(t,2,1),
 *      Index(s,"A"), Index(s,t),
 *      StrConcat(StrSub(s,6,2), StrConcat(t, StrSub(s,7,8)))
 *   2、令 s = "aaab"，t = "abcabaa"，u = "abcaabbabcabaacbacba"。
 *      试分别求出它们的 next 函数值和 nextval 函数值。
 *
 * 编译：gcc -Wall -Wextra -std=c11 04_第四章_串作业.c -o ch04
 *
 * 约定（严格按严蔚敏《数据结构》C 语言版）：
 *   - 串的下标从 1 开始；
 *   - next[1] = 0，nextval[1] = 0；
 *   - Index 找不到时返回 0。
 */

#include <stdio.h>

#define MAXLEN 256

/* ============================ 一、串基本运算 ============================ */

/*
 * 函数：StrLen
 * 功能：求串长
 * 参数：s —— 以 '\0' 结尾的串
 * 返回：串中字符个数（不含结束符）
 */
int StrLen(const char *s)
{
    int n = 0;

    while (s[n] != '\0') {
        n++;
    }
    return n;
}

/*
 * 函数：StrSub
 * 功能：取子串，即求 SubString(sub, s, pos, len)
 * 参数：s   —— 源串
 *       pos —— 起始位置（从 1 开始计）
 *       len —— 取出的字符个数
 *       out —— 出参缓冲区，需能容纳 len + 1 个字符
 * 返回：1 成功，0 参数越界
 * 逻辑：把 s 中第 pos 个字符起连续 len 个字符复制出来，末尾补 '\0'
 */
int StrSub(const char *s, int pos, int len, char *out)
{
    int n = StrLen(s);
    int i;

    if (pos < 1 || pos > n || len < 0 || pos - 1 + len > n) {
        out[0] = '\0';
        return 0;
    }
    for (i = 0; i < len; i++) {
        out[i] = s[pos - 1 + i];
    }
    out[len] = '\0';
    return 1;
}

/*
 * 函数：Index
 * 功能：求子串 t 在主串 s 中第一次出现的位置（朴素匹配，即模式匹配的 BF 算法）
 * 参数：s —— 主串；t —— 模式串
 * 返回：位置（从 1 开始）；找不到返回 0
 * 逻辑：i 指向主串、j 指向模式串，逐字符比较；
 *       失配则 i 回溯到本趟起点 +1，j 回到 1，从头再比。
 */
int Index(const char *s, const char *t)
{
    int i = 0, j = 0;

    if (t[0] == '\0') {
        return 1;                       /* 空串是任何串的子串，位置记为 1 */
    }
    while (s[i] != '\0' && t[j] != '\0') {
        if (s[i] == t[j]) {
            i++;
            j++;
        } else {
            i = i - j + 1;              /* 本趟起点后移一位 */
            j = 0;
        }
    }
    if (t[j] == '\0') {
        return i - j + 1;               /* 转成 1 起计的位置 */
    }
    return 0;
}

/*
 * 函数：StrConcat
 * 功能：串连接，把 t 接到 s 之后
 * 参数：s、t —— 待连接的两个串；out —— 出参缓冲区
 * 返回：结果串长度
 */
int StrConcat(const char *s, const char *t, char *out)
{
    int i = 0, j = 0;

    while (s[i] != '\0') {
        out[i] = s[i];
        i++;
    }
    while (t[j] != '\0') {
        out[i + j] = t[j];
        j++;
    }
    out[i + j] = '\0';
    return i + j;
}

/* ========================= 二、next 与 nextval ========================= */

/*
 * 函数：GetNext
 * 功能：求模式串的 next 函数值（严蔚敏教材定义，下标从 1 开始）
 * 参数：p    —— 模式串
 *       next —— 出参数组，next[1..n]，调用者保证长度够用
 * 返回：模式串长度
 * 逻辑：next[j] = k 表示 p[1..k-1] == p[j-k+1..j-1] 的最大 k。
 *       递推求法：已知 next[j] = k，比较 p[j] 与 p[k]，
 *         相等则 next[j+1] = k+1；
 *         不等则令 k = next[k] 继续回退，直到 k == 0。
 */
int GetNext(const char *p, int next[])
{
    int n = StrLen(p);
    char ps[MAXLEN + 1];
    int i, j;

    ps[0] = '\0';
    for (i = 1; i <= n; i++) {
        ps[i] = p[i - 1];               /* 转成 1 起计的下标 */
    }
    next[1] = 0;
    i = 1;
    j = 0;
    while (i < n) {
        if (j == 0 || ps[i] == ps[j]) {
            i++;
            j++;
            next[i] = j;
        } else {
            j = next[j];
        }
    }
    return n;
}

/*
 * 函数：GetNextVal
 * 功能：求模式串的 nextval 函数值（next 的修正值）
 * 参数：p       —— 模式串
 *         nextval —— 出参数组
 * 返回：模式串长度
 * 逻辑：nextval[1] = 0；对 j >= 2，
 *         若 p[j] == p[next[j]]，说明回退后仍会失配，直接取 nextval[next[j]]；
 *         否则 nextval[j] = next[j]。
 */
int GetNextVal(const char *p, int nextval[])
{
    int next[MAXLEN + 1];
    int n = GetNext(p, next);
    char ps[MAXLEN + 1];
    int i, j;

    ps[0] = '\0';
    for (i = 1; i <= n; i++) {
        ps[i] = p[i - 1];
    }
    nextval[1] = 0;
    for (j = 2; j <= n; j++) {
        if (ps[j] == ps[next[j]]) {
            nextval[j] = nextval[next[j]];
        } else {
            nextval[j] = next[j];
        }
    }
    return n;
}

/*
 * 函数：PrintArr
 * 功能：按 "下标 / 字符 / 数组值" 三行打印，方便与手算表逐列对照
 * 参数：tag —— 数组名；p —— 模式串；a —— 数组；n —— 串长
 */
void PrintArr(const char *tag, const char *p, const int *a, int n)
{
    int i;

    printf("  %-8s: ", "下标");
    for (i = 1; i <= n; i++) {
        printf("%3d", i);
    }
    printf("\n  %-8s: ", "字符");
    for (i = 1; i <= n; i++) {
        printf("%3c", p[i - 1]);
    }
    printf("\n  %-8s: ", tag);
    for (i = 1; i <= n; i++) {
        printf("%3d", a[i]);
    }
    printf("\n");
}

/* ================================ 测试 ================================ */

int main(void)
{
    const char *s = "I AM A STUDENT";
    const char *t = "GOOD";
    char buf1[MAXLEN], buf2[MAXLEN], buf3[MAXLEN];
    const char *pats[3] = {"aaab", "abcabaa", "abcaabbabcabaacbacba"};
    int next[MAXLEN + 1];
    int nextval[MAXLEN + 1];
    int k;

    printf("========== 一、题 1：串函数求值 ==========\n");
    printf("  s = \"%s\"（长度 %d）\n", s, StrLen(s));
    printf("  t = \"%s\"（长度 %d）\n\n", t, StrLen(t));

    printf("  1) StrLen(s) = %d\n", StrLen(s));
    printf("  2) StrLen(t) = %d\n", StrLen(t));

    StrSub(s, 8, 7, buf1);
    printf("  3) StrSub(s,8,7) = \"%s\"\n", buf1);

    StrSub(t, 2, 1, buf1);
    printf("  4) StrSub(t,2,1) = \"%s\"\n", buf1);

    printf("  5) Index(s,\"A\") = %d\n", Index(s, "A"));
    printf("  6) Index(s,t) = %d  （0 表示 t 不是 s 的子串）\n", Index(s, t));

    /* 7) 由内向外算：先把里层的两层算完，再算外层 */
    StrSub(s, 6, 2, buf1);              /* "A " */
    StrSub(s, 7, 8, buf2);              /* " STUDENT" */
    StrConcat(t, buf2, buf3);           /* "GOOD STUDENT" */
    StrConcat(buf1, buf3, buf2);
    printf("  7) StrConcat(StrSub(s,6,2), StrConcat(t,StrSub(s,7,8)))\n");
    printf("     StrSub(s,6,2) = \"%s\"\n", buf1);
    StrSub(s, 7, 8, buf3);
    printf("     StrSub(s,7,8) = \"%s\"\n", buf3);
    StrConcat(t, buf3, buf2);
    printf("     StrConcat(t, StrSub(s,7,8)) = \"%s\"\n", buf2);
    StrConcat(buf1, buf2, buf3);
    printf("     最终结果 = \"%s\"\n\n", buf3);

    printf("========== 二、题 2：next 与 nextval ==========\n");
    for (k = 0; k < 3; k++) {
        int n = StrLen(pats[k]);
        GetNext(pats[k], next);
        GetNextVal(pats[k], nextval);
        printf("  模式串 p = \"%s\"，长度 %d\n", pats[k], n);
        PrintArr("next", pats[k], next, n);
        PrintArr("nextval", pats[k], nextval, n);
        printf("\n");
    }

    return 0;
}
