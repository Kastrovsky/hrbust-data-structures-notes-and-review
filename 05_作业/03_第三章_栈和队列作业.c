/*
 * 第三章 栈和队列作业 —— 出栈序列判定 + 括号配对算法
 *
 * 对应作业题：
 *   二．简答（共 1 小题，共 30 分）
 *   若元素的进栈序列为 A、B、C、D、E，运用栈操作，
 *   能否得到出栈序列 B、C、A、E、D 和 D、B、A、C、E？为什么？
 *   三．算法设计（共 1 小题，共 40 分）
 *   设表达式以字符形式已存入数组 E[n] 中，'#' 为表达式的结束符，
 *   试写出判断表达式中括号（'(' 和 ')'）是否配对的算法：EXYX(E)。
 *
 * 编译：gcc -Wall -Wextra -std=c11 03_第三章_栈和队列作业.c -o ch03
 */

#include <stdio.h>

#define MAXSIZE 100

/* ============================== 顺序栈 ============================== */

/*
 * 顺序栈：top 为栈顶下标，空栈时 top == -1
 */
typedef struct {
    char data[MAXSIZE];
    int top;
} Stack;

/*
 * 函数：InitStack
 * 功能：把栈置为空栈
 * 参数：s —— 栈指针
 * 返回：无
 */
void InitStack(Stack *s)
{
    s->top = -1;
}

/*
 * 函数：StackEmpty
 * 功能：判断栈是否为空
 * 参数：s —— 栈指针
 * 返回：1 空，0 非空
 * 注意：作业原答案写成 s->top >= 1，属笔误。空栈判据是 top == -1；
 *       写成 >= 1 会把"只有 1 个元素"和"空栈"都算成不空，括号算法会出错。
 */
int StackEmpty(Stack *s)
{
    return s->top == -1;
}

/*
 * 函数：StackFull
 * 功能：判断栈是否已满
 * 参数：s —— 栈指针
 * 返回：1 满，0 未满
 */
int StackFull(Stack *s)
{
    return s->top == MAXSIZE - 1;
}

/*
 * 函数：Push
 * 功能：元素入栈
 * 参数：s —— 栈指针；x —— 待入栈字符
 * 返回：1 成功，0 栈满失败
 */
int Push(Stack *s, char x)
{
    if (StackFull(s)) {
        return 0;
    }
    s->data[++s->top] = x;              /* 先移栈顶指针，再放元素 */
    return 1;
}

/*
 * 函数：Pop
 * 功能：元素出栈
 * 参数：s —— 栈指针；x —— 出参，接收被弹出的字符（可为 NULL，表示只弹不取）
 * 返回：1 成功，0 栈空失败
 * 说明：作业原答案把 Pop 写成 void Pop(Stack *s)。判定出栈序列时需要拿
 *       被弹出的字符做比较，故这里增加一个回参，其余逻辑不变。
 */
int Pop(Stack *s, char *x)
{
    if (StackEmpty(s)) {
        return 0;
    }
    if (x != NULL) {
        *x = s->data[s->top];
    }
    s->top--;
    return 1;
}

/*
 * 函数：StackTop
 * 功能：读栈顶元素但不弹出
 * 参数：s —— 栈指针；x —— 出参，接收栈顶字符
 * 返回：1 成功，0 栈空
 */
int StackTop(Stack *s, char *x)
{
    if (StackEmpty(s)) {
        return 0;
    }
    *x = s->data[s->top];
    return 1;
}

/*
 * 函数：PeekIs
 * 功能：判断栈顶元素是否等于 ch
 * 参数：s —— 栈指针；ch —— 待比较字符
 * 返回：1 相等，0 不相等或栈空
 */
int PeekIs(Stack *s, char ch)
{
    char c;

    if (!StackTop(s, &c)) {
        return 0;
    }
    return c == ch;
}

/*
 * 函数：PrintStack
 * 功能：把栈内元素按"栈底 -> 栈顶"打印出来，用于逐步追踪
 * 参数：s —— 栈指针；op —— 刚刚发生的操作描述
 */
void PrintStack(Stack *s, const char *op)
{
    int t;

    printf("    %-12s 栈内容(底->顶): [", op);
    for (t = 0; t <= s->top; t++) {
        printf("%c", s->data[t]);
        if (t < s->top) {
            printf(" ");
        }
    }
    printf("]\n");
}

/* ======================= 题 2：出栈序列的合法性判定 ======================= */

/*
 * 函数：CheckPopSeq
 * 功能：判断输出序列 out 能否由输入序列 in 经一个栈得到
 * 参数：in      —— 进栈序列（以 '\0' 结尾）
 *       out     —— 待判定的出栈序列（长度与 in 相同）
 *       verbose —— 非 0 时打印每一步的进栈/出栈过程
 * 返回：1 可行，0 不可行
 * 逻辑（模拟法）：
 *   1) 栈顶不等于 out 中当前要匹配的字符时，就不断把 in 的字符压栈；
 *   2) 若 in 已读完而栈顶仍不等于目标字符，说明目标被压在栈里，判为不可行；
 *   3) 栈顶等于目标字符则弹栈，目标指针后移；
 *   4) 全部匹配完且栈空，则可行。
 */
int CheckPopSeq(const char *in, const char *out, int verbose)
{
    Stack S;
    int i = 0;                          /* in 中下一个待进栈字符的下标 */
    int k = 0;                          /* out 中下一个待匹配字符的下标 */
    char c;

    InitStack(&S);
    if (verbose) {
        printf("    初始: 栈空，待进栈序列 = %s\n", in);
    }
    while (out[k] != '\0') {
        /* 目标不在栈顶，就继续压栈，直到目标出现在栈顶或输入耗尽 */
        while (in[i] != '\0' && !PeekIs(&S, out[k])) {
            Push(&S, in[i]);
            i++;
            if (verbose) {
                char op[32];
                snprintf(op, sizeof(op), "push %c", in[i - 1]);
                PrintStack(&S, op);
            }
        }
        if (!PeekIs(&S, out[k])) {      /* 输入用完仍取不到目标 */
            if (verbose) {
                printf("    需要 %c，但栈顶是别的字符且已无法进栈 -> 失败\n", out[k]);
            }
            return 0;
        }
        Pop(&S, &c);
        k++;
        if (verbose) {
            char op[32];
            snprintf(op, sizeof(op), "pop %c (第%d个)", c, k);
            PrintStack(&S, op);
        }
    }
    return StackEmpty(&S) ? 1 : 0;
}

/* ======================= 题 3：括号配对算法 EXYX ======================= */

/*
 * 函数：EXYX
 * 功能：判断以 '#' 结尾的表达式里圆括号是否配对
 * 参数：E —— 表达式字符数组，'#' 为结束符
 * 返回：1 配对，0 不配对
 * 逻辑：
 *   1) 遇 '(' 入栈，记住一个尚未被匹配的左括号；
 *   2) 遇 ')' 时若栈空说明右括号多余，直接判错；否则弹出一个左括号与之抵消；
 *   3) 扫到 '#' 结束，栈空则所有左括号都被抵消，配对成功。
 * 复杂度：时间 O(n)，空间 O(左括号个数)。
 */
int EXYX(const char *E)
{
    Stack S;
    int j = 0;

    InitStack(&S);
    while (E[j] != '#') {
        if (E[j] == '(') {
            if (!Push(&S, '(')) {       /* 栈满，实际不会发生 */
                return 0;
            }
        } else if (E[j] == ')') {
            if (StackEmpty(&S)) {       /* 右括号多余 */
                return 0;
            }
            Pop(&S, NULL);
        }
        j++;
    }
    return StackEmpty(&S);              /* 栈空即左括号没有剩余 */
}

/* ================================ 测试 ================================ */

int main(void)
{
    const char *in = "ABCDE";
    const char *outs[2] = {"BCAED", "DBACE"};
    const char *cases[] = {
        "(a+b)*(c-d)#",
        "((a+b)*c)#",
        "(a+b))*c#",
        "a+b*(c+d)#",
        "((()))#",
        "#",
    };
    int t, m;

    printf("========== 题 2：进栈序列 ABCDE，判定两个出栈序列 ==========\n");
    for (t = 0; t < 2; t++) {
        printf("  待判定序列 %s：\n", outs[t]);
        if (CheckPopSeq(in, outs[t], 1)) {
            printf("  => 可行\n\n");
        } else {
            printf("  => 不可行\n\n");
        }
    }

    printf("========== 题 3：EXYX 括号配对 ==========\n");
    m = (int)(sizeof(cases) / sizeof(cases[0]));
    for (t = 0; t < m; t++) {
        int r = EXYX(cases[t]);
        printf("  E = %-14s  EXYX = %d  (%s)\n", cases[t], r, r ? "配对" : "不配对");
    }

    return 0;
}
