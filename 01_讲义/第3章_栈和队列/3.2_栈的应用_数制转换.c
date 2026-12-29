/*
 * ============================================================================
 * 第3章 栈和队列 —— 3.2 栈的应用：数制转换
 * 对应教材：3.1.3 栈的应用举例 / 算法3.1(Conversion)
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、问题
 *    将非负十进制整数 N 转换为 d 进制(2<=d<=16) 并输出。
 *
 * 二、原理：除基取余，逆序排列
 *    以“十进制 N 转八进制”为例：
 *      N = N / 8 取余数 r；重复直到 N == 0。
 *      先得到的余数 r 是“低位”，后得到的 r 是“高位”。
 *    栈的 LIFO 特性恰好：把余数依次“入栈”，再依次“出栈”输出，
 *    就自然得到“高位在前”的正确顺序，无需额外逆序数组。
 *
 * 三、复杂度：循环次数 = log_d(N)，每次 O(1)，故 O(log N)。
 *
 * 四、本文件自包含：内嵌一个最小顺序栈(InitStack/Push/Pop/StackEmpty/DestroyStack)，
 *    以便单独编译运行，不依赖 3.1 文件。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 最小顺序栈 ---------- */
#define STACK_INIT_SIZE 100
#define OK       1
#define ERROR    0
#define OVERFLOW -1
typedef int   Status;
typedef int   SElemType;
typedef struct { SElemType *base; SElemType *top; int stacksize; } SqStack;

Status InitStack(SqStack *S)
{
    S->base = (SElemType *)malloc(STACK_INIT_SIZE * sizeof(SElemType));
    if (!S->base) exit(OVERFLOW);
    S->top = S->base; S->stacksize = STACK_INIT_SIZE;
    return OK;
}
Status Push(SqStack *S, SElemType e)
{
    if (S->top - S->base >= S->stacksize) {
        S->base = (SElemType *)realloc(S->base,
            (S->stacksize + STACK_INIT_SIZE) * sizeof(SElemType));
        if (!S->base) exit(OVERFLOW);
        S->top = S->base + S->stacksize; S->stacksize += STACK_INIT_SIZE;
    }
    *(S->top) = e; S->top++;
    return OK;
}
Status Pop(SqStack *S, SElemType *e)
{
    if (S->top == S->base) return ERROR;
    S->top--; *e = *(S->top);
    return OK;
}
int StackEmpty(SqStack S) { return (S.top == S.base) ? 1 : 0; }
Status DestroyStack(SqStack *S) { free(S->base); S->base = S->top = NULL; S->stacksize = 0; return OK; }

/* ---------- 数制转换核心 ---------- */
/* 将非负十进制数 N 转为 d 进制(2<=d<=16)，结果打印出来 */
void conversion(int N, int d)
{
    SqStack S;
    InitStack(&S);
    int n = N;
    while (n) {                 /* 除基取余，余数入栈 */
        Push(&S, n % d);
        n /= d;
    }
    printf("%d 的 %d 进制为：", N, d);
    if (StackEmpty(S)) printf("0");   /* N==0 特例 */
    while (!StackEmpty(S)) {          /* 逆序出栈即得正确顺序 */
        int x; Pop(&S, &x);
        if (x < 10) printf("%d", x);
        else        printf("%c", 'A' + x - 10);   /* 10..15 → A..F */
    }
    printf("\n");
    DestroyStack(&S);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    conversion(1348, 8);    /* 教材经典示例：1348(10) = 2504(8) */
    conversion(255, 16);    /* 255(10) = FF(16) */
    conversion(10, 2);      /* 10(10) = 1010(2) */
    conversion(0, 8);       /* 边界：0 */
    return 0;
}
