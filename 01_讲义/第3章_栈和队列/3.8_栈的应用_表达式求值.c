/* 3.8 栈的应用：表达式求值（算符优先法）—— 配套演示
 * 对照讲义：3.8_栈的应用_表达式求值.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 3.8.exe 3.8_栈的应用_表达式求值.c
 * 算法按课件 3.2.5：OPTR 运算符栈（栈底为 #）、OPND 操作数栈，逐个字符比较优先级。
 */
#include <stdio.h>
#include <string.h>

#define MAXS 32

/* 只处理个位整数与 + - * / ( ) # 七种符号 */
static int isn_[200];   /* 栈内优先级 */
static int icp_[200];   /* 栈外优先级 */

static void InitPri(void) {
    int i;
    for (i = 0; i < 200; i++) { isn_[i] = -1; icp_[i] = -1; }
    isn_['+'] = 3; icp_['+'] = 2;
    isn_['-'] = 3; icp_['-'] = 2;
    isn_['*'] = 5; icp_['*'] = 4;
    isn_['/'] = 5; icp_['/'] = 4;
    isn_['('] = 1; icp_['('] = 6;
    isn_[')'] = 6; icp_[')'] = 1;
    isn_['#'] = 0; icp_['#'] = 0;
}

typedef struct { char data[MAXS]; int top; } OpStack;
typedef struct { int data[MAXS]; int top; } NumStack;

static void OpInit(OpStack *s) { s->top = 0; }
static void NumInit(NumStack *s) { s->top = 0; }
static void OpPush(OpStack *s, char c) { s->data[s->top++] = c; }
static char OpPop(OpStack *s) { return s->data[--s->top]; }
static char OpTop(OpStack *s) { return s->data[s->top - 1]; }
static void NumPush(NumStack *s, int v) { s->data[s->top++] = v; }
static int NumPop(NumStack *s) { return s->data[--s->top]; }

static int OpToChar(OpStack *s, char *buf) {
    int i;
    for (i = 0; i < s->top; i++) buf[i] = s->data[i];
    buf[s->top] = '\0';
    return s->top;
}

static void ShowNum(NumStack *s) {
    int i;
    printf("[");
    for (i = 0; i < s->top; i++) {
        if (i) printf(",");
        printf("%d", s->data[i]);
    }
    printf("]");
}

/* 取一个运算符的优先级；非法符号返回 -1 由调用方报错 */
static int Calc(int a, char op, int b) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return b == 0 ? 0 : a / b;
    default:  return 0;
    }
}

static int Evaluate(const char *exp, int verbose) {
    OpStack optr;
    NumStack opnd;
    char c, theta, buf[MAXS];
    int i = 0, a, b, step = 0;

    OpInit(&optr);
    NumInit(&opnd);
    OpPush(&optr, '#');

    if (verbose) {
        printf("  %-4s %-6s %-10s %-12s %-10s %s\n",
               "步", "读入", "OPTR", "OPND", "动作", "说明");
    }

    do {
        c = exp[i];
        if (c >= '0' && c <= '9') {
            int v = 0;
            while (exp[i] >= '0' && exp[i] <= '9') {   /* 支持多位数 */
                v = v * 10 + (exp[i] - '0');
                i++;
            }
            NumPush(&opnd, v);
            if (verbose) {
                OpToChar(&optr, buf);
                printf("  %-4d %-6d %-10s ", ++step, v, buf);
                ShowNum(&opnd);
                printf("      %-12s %s\n", "操作数入栈", "数字直接进 OPND");
            }
        } else if (isn_[(int)c] < 0) {
            printf("  非法字符 '%c'\n", c);
            return 0;
        } else if (isn_[(int)OpTop(&optr)] < icp_[(int)c]) {
            OpPush(&optr, c);
            i++;
            if (verbose) {
                OpToChar(&optr, buf);
                printf("  %-4d %-6c %-10s ", ++step, c, buf);
                ShowNum(&opnd);
                printf("      %-12s %s\n", "运算符入栈", "新来的优先级更高，等它算完");
            }
        } else if (isn_[(int)OpTop(&optr)] > icp_[(int)c]) {
            theta = OpPop(&optr);
            b = NumPop(&opnd);
            a = NumPop(&opnd);
            NumPush(&opnd, Calc(a, theta, b));
            if (verbose) {
                OpToChar(&optr, buf);
                printf("  %-4d %-6c %-10s ", ++step, c, buf);
                ShowNum(&opnd);
                printf("      %-12s %d%c%d = %d\n", "退栈并计算",
                       a, theta, b, Calc(a, theta, b));
            }
        } else {                       /* 优先级相等：脱括号或收尾 */
            theta = OpPop(&optr);
            i++;
            if (verbose) {
                OpToChar(&optr, buf);
                printf("  %-4d %-6c %-10s ", ++step, c, buf);
                ShowNum(&opnd);
                printf("      %-12s %s\n", "脱括号",
                       theta == '(' ? "左右括号配对，弹出 (" : "遇到结束符 #，收尾");
            }
        }
    } while (c != '#' || OpTop(&optr) != '#');

    return NumPop(&opnd);
}

int main(void) {
    InitPri();

    printf("【1】课件原例 2+4-3*6#（OPTR 栈底固定为 #）\n");
    printf("  结果 %d\n\n", Evaluate("2+4-3*6#", 1));
    printf("  手算核对：2+4-3*6 = 6-18 = -12\n\n");

    printf("【2】课件 3.2.5 的引例 4+2*3-10/5#\n");
    printf("  结果 %d\n", Evaluate("4+2*3-10/5#", 0));
    printf("  手算核对：4+6-2 = 8\n\n");

    printf("【3】带括号 (3+4)*5#\n");
    printf("  结果 %d\n", Evaluate("(3+4)*5#", 0));
    printf("  手算核对：(3+4)*5 = 35\n");
    return 0;
}
