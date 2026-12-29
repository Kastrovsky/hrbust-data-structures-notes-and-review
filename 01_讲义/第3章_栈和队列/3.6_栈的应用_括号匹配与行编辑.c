/* 3.6 栈的应用：括号匹配 + 行编辑程序 —— 配套演示
 * 对照讲义：3.6_栈的应用_括号匹配与行编辑.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 3.6.exe 3.6_栈的应用_括号匹配与行编辑.c
 */
#include <stdio.h>
#include <string.h>

#define MAXS 64

typedef struct {
    char data[MAXS];
    int top;
} SqStack;

static void Init(SqStack *S) { S->top = 0; }
static int Empty(SqStack *S) { return S->top == 0; }
static int Push(SqStack *S, char e) {
    if (S->top >= MAXS) return 0;
    S->data[S->top++] = e;
    return 1;
}
static int Pop(SqStack *S, char *e) {
    if (S->top == 0) return 0;
    *e = S->data[--S->top];
    return 1;
}
static int GetTop(SqStack *S, char *e) {
    if (S->top == 0) return 0;
    *e = S->data[S->top - 1];
    return 1;
}

/* 把栈内容打成 < 底 ... 顶 > 形式，便于逐步对账 */
static void Show(SqStack *S) {
    int i;
    printf("<");
    for (i = 0; i < S->top; i++) printf("%c", S->data[i]);
    printf(">");
}

/* 括号匹配：左括号入栈，右括号与栈顶比对，结束看栈空 */
static int Match(const char *exp) {
    SqStack S;
    char c, top;
    int i, n = (int)strlen(exp);

    Init(&S);
    printf("  输入 %-12s\n", exp);
    printf("  %-4s %-4s %-8s %-16s %s\n", "步", "读入", "动作", "栈（底→顶）", "说明");
    for (i = 0; i < n; i++) {
        c = exp[i];
        printf("  %-4d %-4c ", i + 1, c);
        if (c == '(' || c == '[') {
            Push(&S, c);
            printf("%-8s ", "入栈");
            Show(&S);
            printf("       左括号，新的期待");
        } else {
            if (!GetTop(&S, &top)) {
                printf("%-8s %-16s %s\n", "报错", "-", "栈空却来了右括号：右括号多余");
                return 0;
            }
            if ((c == ')' && top == '(') || (c == ']' && top == '[')) {
                Pop(&S, &top);
                printf("%-8s ", "出栈");
                Show(&S);
                printf("       与栈顶 %c 匹配，消解一层", top);
            } else {
                printf("%-8s ", "报错");
                Show(&S);
                printf("       栈顶是 %c，与 %c 不匹配（不期而遇）\n", top, c);
                return 0;
            }
        }
        printf("\n");
    }
    printf("  %-4s %-4s %-8s ", "", "结束", Empty(&S) ? "通过" : "报错");
    Show(&S);
    printf("       %s\n\n", Empty(&S) ? "栈空，全部配对" : "栈不空，左括号有余");
    return Empty(&S);
}

/* 行编辑程序：'#' 删前一个字符，'@' 清空当前行 */
static void LineEdit(const char *in) {
    SqStack S;
    char c;
    int i, n = (int)strlen(in);

    Init(&S);
    for (i = 0; i < n; i++) {
        c = in[i];
        if (c == '#') {
            Pop(&S, &c);
        } else if (c == '@') {
            S.top = 0;
        } else {
            Push(&S, c);
        }
    }
    printf("  输入 %s\n", in);
    printf("  有效 ");
    for (i = 0; i < S.top; i++) printf("%c", S.data[i]);
    printf("\n");
}

int main(void) {
    printf("【一】括号匹配\n\n");
    printf("  (a) 正确格式\n");
    Match("[([][])]");
    printf("  (b) 右括号与栈顶不匹配\n");
    Match("[(])");
    printf("  (c) 右括号多余（栈已空）\n");
    Match("()]");
    printf("  (d) 左括号有余（结束时栈不空）\n");
    Match("(()");

    printf("【二】行编辑程序\n\n");
    LineEdit("outcha@putchar(*s=#++);");
    LineEdit("whli##ilr#e(s#*s)");
    return 0;
}
