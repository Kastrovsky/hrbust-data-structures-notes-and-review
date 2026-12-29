/*
 * ============================================================================
 * 第4章 串 —— 4.1 串的定长顺序存储表示 SString 及基本操作
 * 对应教材：4.1 串的类型定义 / 4.2 串的存储表示 / 4.2.1 定长顺序存储表示
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、串(String)是什么
 *    由零个或多个字符组成的有限序列，是一种“元素限定为字符”的特殊线性表。
 *    相关术语：长度、空串("")、空格串、子串、主串、串相等。
 *
 * 二、严书“定长顺序存储”定义（重点约定）
 *    #define MAXSTRLEN 255
 *    typedef unsigned char SString[MAXSTRLEN + 1];
 *    即：SString s 是一个长度 256 的字符数组，约定——
 *        s[0] 存放“串的实际长度”（0..255）；字符存放在 s[1]..s[s[0]]。
 *    这种“0 号单元存长度”的写法是严书经典设计：
 *      - 取长度 O(1)：直接读 s[0]；
 *      - 下标从 1 开始，与后面 BF/KMP 算法完全对齐（第 1 个字符是 s[1]）。
 *    元素用 unsigned char，便于把 0..255 的长度值存进 s[0]。
 *
 * 三、本文件实现的基本操作（对应教材 4.2.2/4.2.3）
 *    StrAssign 赋值 / StrCopy 复制 / StrEmpty 判空 / StrLength 求长 /
 *    StrCompare 比较 / ClearString 清空 / Concat 连接 / SubString 求子串 / StrPrint 输出
 *
 * 四、复杂度
 *    赋值/求长/判空 O(1)；比较/连接/求子串 O(n)（与串长成正比）。
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 宏与类型 ---------- */
#define MAXSTRLEN 255          /* 用户可在 255 以内定义最大串长 */
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
typedef int   Status;                         /* 状态返回类型 */
typedef unsigned char SString[MAXSTRLEN + 1];  /* s[0] 存长度，s[1..] 存字符 */

/* ---------- 函数声明 ---------- */
Status StrAssign(SString T, const char *chars);
Status StrCopy(SString T, SString S);
Status StrEmpty(SString S);
int    StrLength(SString S);
int    StrCompare(SString S, SString T);
Status ClearString(SString S);
Status Concat(SString T, SString S1, SString S2);
Status SubString(SString Sub, SString S, int pos, int len);
void   StrPrint(SString S);

/* ===================== 函数实现 ===================== */

/* 由 C 风格字符串 chars 生成串 T（自动填充 T[0] 为长度） */
Status StrAssign(SString T, const char *chars)
{
    int len = (int)strlen(chars);
    if (len > MAXSTRLEN) return ERROR;     /* 超长则报错 */
    T[0] = (unsigned char)len;
    for (int i = 0; i < len; i++)
        T[i + 1] = (unsigned char)chars[i];
    return OK;
}

/* 串复制：T ← S */
Status StrCopy(SString T, SString S)
{
    for (int i = 0; i <= S[0]; i++) T[i] = S[i];
    return OK;
}

/* 判空：长度为 0 即空串 */
Status StrEmpty(SString S)
{
    return (S[0] == 0) ? TRUE : FALSE;
}

/* 求串长 */
int StrLength(SString S)
{
    return S[0];
}

/* 串比较：S>T 返回 >0，S==T 返回 0，S<T 返回 <0（字典序） */
int StrCompare(SString S, SString T)
{
    int i = 1;
    while (i <= S[0] && i <= T[0]) {
        if (S[i] != T[i]) return S[i] - T[i];
        i++;
    }
    return S[0] - T[0];   /* 前面都相等，长者更大 */
}

/* 清空 */
Status ClearString(SString S)
{
    S[0] = 0;
    return OK;
}

/* 连接 S1 与 S2 → T。未截断返回 OK，截断返回 ERROR（T[0] 取 MAXSTRLEN） */
Status Concat(SString T, SString S1, SString S2)
{
    if (S1[0] + S2[0] <= MAXSTRLEN) {
        for (int i = 1; i <= S1[0]; i++) T[i] = S1[i];
        for (int i = 1; i <= S2[0]; i++) T[S1[0] + i] = S2[i];
        T[0] = (unsigned char)(S1[0] + S2[0]);
        return OK;
    } else {                              /* 超出最大长度，截断 S2 */
        for (int i = 1; i <= S1[0]; i++) T[i] = S1[i];
        for (int i = 1; i <= MAXSTRLEN - S1[0]; i++) T[S1[0] + i] = S2[i];
        T[0] = MAXSTRLEN;
        return ERROR;
    }
}

/* 求子串：取主串 S 第 pos 个字符起、长度为 len 的子串 Sub（算法4.3 思路） */
Status SubString(SString Sub, SString S, int pos, int len)
{
    if (pos < 1 || pos > S[0] || len < 0 || len > S[0] - pos + 1)
        return ERROR;
    for (int i = 1; i <= len; i++)
        Sub[i] = S[pos + i - 1];
    Sub[0] = (unsigned char)len;
    return OK;
}

/* 输出串（便于查看） */
void StrPrint(SString S)
{
    for (int i = 1; i <= S[0]; i++) putchar((char)S[i]);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SString s, t, sub, cat;

    StrAssign(s, "data structure");
    StrAssign(t, "structure");
    printf("s = "); StrPrint(s);
    printf("t = "); StrPrint(t);
    printf("StrLength(s) = %d\n", StrLength(s));
    printf("StrEmpty(s) = %s\n", StrEmpty(s) ? "TRUE" : "FALSE");
    printf("StrCompare(s, t) = %d (非0表示不等)\n", StrCompare(s, t));

    /* 取子串：s 第 6 个字符起长度为 9 -> "structure" */
    SubString(sub, s, 6, 9);
    printf("SubString(s,6,9) = "); StrPrint(sub);

    /* 连接 */
    Concat(cat, s, t);
    printf("Concat(s, t) = "); StrPrint(cat);

    return 0;
}
