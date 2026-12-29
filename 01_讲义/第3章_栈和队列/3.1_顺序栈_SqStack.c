/*
 * ============================================================================
 * 第3章 栈和队列 —— 3.1 顺序栈 SqStack
 * 对应教材：3.1 栈 / 3.1.2 栈的顺序表示和实现
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、栈的定义
 *    限定“仅在表尾(栈顶)进行插入和删除”的线性表，LIFO(后进先出)。
 *    栈顶(top)：可操作端；栈底(base)：固定端。
 *
 * 二、顺序栈结构
 *    用数组实现：base(栈底基址) + top(栈顶指针) + stacksize(容量)。
 *    约定 top 指向“栈顶元素的下一个位置”：
 *      - 判空：top == base
 *      - 判满：top - base == stacksize
 *      - 进栈：*top = e; top++
 *      - 出栈：top--; *e = *top
 *
 * 三、严书算法对照
 *    算法3.1 InitStack / 3.2 DestroyStack / 3.3 ClearStack / 3.4 StackEmpty /
 *    3.5 StackLength / 3.6 GetTop / 3.7 Push / 3.8 Pop
 *    （原书用 C++ 引用，本文件改为指针参数。）
 *
 * 四、复杂度：入栈/出栈/取顶均为 O(1)。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 宏与类型 ---------- */
#define STACK_INIT_SIZE 100
#define STACKINCREMENT  10
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
#define OVERFLOW -1
typedef int   Status;
typedef int   SElemType;   /* 栈元素类型 */

typedef struct
{
    SElemType *base;    /* 栈底基址 */
    SElemType *top;     /* 栈顶指针（指向栈顶元素的上一个位置） */
    int        stacksize; /* 当前容量 */
} SqStack;

/* ---------- 函数声明 ---------- */
Status InitStack(SqStack *S);
Status DestroyStack(SqStack *S);
Status ClearStack(SqStack *S);
Status StackEmpty(SqStack S);
int    StackLength(SqStack S);
Status GetTop(SqStack S, SElemType *e);
Status Push(SqStack *S, SElemType e);
Status Pop(SqStack *S, SElemType *e);
void   StackTraverse(SqStack S);

/* ===================== 函数实现 ===================== */

/* 算法3.1：构造空栈 */
Status InitStack(SqStack *S)
{
    S->base = (SElemType *)malloc(STACK_INIT_SIZE * sizeof(SElemType));
    if (!S->base) exit(OVERFLOW);
    S->top = S->base;
    S->stacksize = STACK_INIT_SIZE;
    return OK;
}

/* 算法3.2：销毁栈 */
Status DestroyStack(SqStack *S)
{
    free(S->base);
    S->base = S->top = NULL;
    S->stacksize = 0;
    return OK;
}

/* 算法3.3：清空栈（保留空间） */
Status ClearStack(SqStack *S)
{
    S->top = S->base;
    return OK;
}

/* 算法3.4：判空 */
Status StackEmpty(SqStack S)
{
    return (S.top == S.base) ? TRUE : FALSE;
}

/* 算法3.5：求栈长 */
int StackLength(SqStack S)
{
    return (int)(S.top - S.base);
}

/* 算法3.6：取栈顶元素（不弹出） */
Status GetTop(SqStack S, SElemType *e)
{
    if (S.top == S.base) return ERROR;   /* 空栈 */
    *e = *(S.top - 1);
    return OK;
}

/* 算法3.7：入栈 */
Status Push(SqStack *S, SElemType e)
{
    if (S->top - S->base >= S->stacksize) {        /* 满则扩容 */
        S->base = (SElemType *)realloc(S->base,
            (S->stacksize + STACKINCREMENT) * sizeof(SElemType));
        if (!S->base) exit(OVERFLOW);
        S->top = S->base + S->stacksize;
        S->stacksize += STACKINCREMENT;
    }
    *(S->top) = e;
    S->top++;
    return OK;
}

/* 算法3.8：出栈 */
Status Pop(SqStack *S, SElemType *e)
{
    if (S->top == S->base) return ERROR;   /* 空栈 */
    S->top--;
    *e = *(S->top);
    return OK;
}

/* 自底向顶遍历输出 */
void StackTraverse(SqStack S)
{
    for (SElemType *p = S.base; p < S.top; p++)
        printf("%d ", *p);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SqStack S;
    SElemType x;

    InitStack(&S);
    Push(&S, 1); Push(&S, 2); Push(&S, 3);
    printf("入栈 1,2,3 后，栈内容(底→顶)："); StackTraverse(S);
    printf("栈长 = %d，空栈？%s\n", StackLength(S), StackEmpty(S) ? "是" : "否");

    GetTop(S, &x); printf("栈顶元素 = %d\n", x);

    Pop(&S, &x);
    printf("出栈元素 = %d，出栈后栈内容：", x); StackTraverse(S);

    DestroyStack(&S);
    return 0;
}
