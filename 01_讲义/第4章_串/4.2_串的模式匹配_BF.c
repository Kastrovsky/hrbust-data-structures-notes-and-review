/*
 * ============================================================================
 * 第4章 串 —— 4.2 串的模式匹配：BF(朴素/暴风)算法
 * 对应教材：4.3 串的模式匹配算法 / 4.3.1 求子串位置的定位函数 Index
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、问题
 *    给定主串 S、模式串 T，求 T 在 S 中“首次出现”的位置(从 1 计)；
 *    若不存在返回 0。这是串最重要的操作之一（文本搜索、DNA 匹配等）。
 *
 * 二、BF 算法思想（穷举 / 滑动窗口）
 *    设 i 指向主串当前比对位置(从 pos 起)，j 指向模式串当前比对位置(从 1 起)。
 *    逐字符比较 S[i] 与 T[j]：
 *      - 相等：i++, j++，继续比对下一对；
 *      - 不等：主串“回退”到本趟起始的下一个位置，即 i = i - j + 2；模式串复位 j = 1，
 *              开启新的一趟比较。
 *    结束条件：
 *      - j > T[0]（模式串比完）→ 匹配成功，返回首位置 i - T[0]；
 *      - i > S[0]（主串扫完仍不匹配）→ 失败返回 0。
 *
 * 三、主串指针为什么回退
 *    BF 每失配就把主串指针拉回“本趟起点+1”，再从模式串头重新开始——这正是它低效的根因。
 *    KMP(见 4.3) 的核心改进就是“主串指针 i 永不回退”。
 *
 * 四、复杂度
 *    最好 O(n+m)（首趟即匹配）；最坏 O(n*m)（每趟都在末位失配，主串大量回退）。
 *    n=|S|, m=|T|。BF 实现简单、无额外空间，适合模式短或匹配率高的场景。
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 串的定长顺序存储（与 4.1 一致） ---------- */
#define MAXSTRLEN 255
#define OK       1
#define ERROR    0
typedef int   Status;                         /* 状态返回类型 */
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

/* ---------- BF 朴素匹配（定位函数 Index） ---------- */
/* S:主串  T:模式串  pos:从主串第 pos 个字符起匹配(从1计)
 * 返回：匹配首位置(1..n)，失败返回 0 */
int Index_BF(SString S, SString T, int pos)
{
    int i = pos;   /* 主串指针（从 pos 起） */
    int j = 1;     /* 模式串指针（从 1 起） */
    while (i <= S[0] && j <= T[0]) {
        if (S[i] == T[j]) {
            i++; j++;                       /* 当前字符相等，双指针前进 */
        } else {
            i = i - j + 2;                  /* 失配：主串回退到本趟起点+1 */
            j = 1;                          /* 模式串复位到头 */
        }
    }
    if (j > T[0]) return i - T[0];          /* 匹配成功，返回首位置 */
    else          return 0;                 /* 失败 */
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SString S, T;
    StrAssign(S, "ababcabcacbab");
    StrAssign(T, "abcac");

    printf("主串 S："); StrPrint(S);
    printf("模式串 T："); StrPrint(T);

    /* 带过程追踪的 BF */
    int i = 1, j = 1, found = 0, step = 0;
    while (i <= S[0] && j <= T[0]) {
        step++;
        if (S[i] == T[j]) {
            printf("第%d步: S[%d]=T[%d]='%c' 相等 → i++,j++ (i=%d,j=%d)\n",
                   step, i, j, (char)S[i], i + 1, j + 1);
            i++; j++;
        } else {
            int ni = i - j + 2;
            printf("第%d步: S[%d]='%c' != T[%d]='%c' 失配 → 主串回退 i=%d, j=1\n",
                   step, i, (char)S[i], j, (char)T[j], ni);
            i = ni; j = 1;
        }
    }
    if (j > T[0]) found = i - T[0];
    printf("BF 追踪结果：%s，首位置 = %d\n", found ? "匹配成功" : "匹配失败", found);

    /* 用函数再验证一次 */
    int r = Index_BF(S, T, 1);
    printf("Index_BF 返回值 = %d （应在第 6 个位置匹配）\n", r);

    return 0;
}
