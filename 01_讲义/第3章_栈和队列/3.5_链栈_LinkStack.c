/* 3.5 链栈 LinkStack —— 配套演示
 * 对照讲义：3.5_链栈_LinkStack.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 3.5_链栈_LinkStack.exe 3.5_链栈_LinkStack.c
 * 说明：main 里写死演示数据，不用 scanf，输出与讲义中的表格逐行对应。
 */
#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

/* 链栈结点：不设头结点，栈顶就是第一个结点 */
typedef struct StackNode {
    ElemType data;
    struct StackNode *next;
} StackNode, *LinkStack;

/* 初始化：空栈即空指针 */
void InitStack(LinkStack *S) { *S = NULL; }

/* 判空 */
int StackEmpty(LinkStack S) { return S == NULL; }

/* 入栈：头插法。① 先接上原栈顶 ② 再前移栈顶指针 */
int Push(LinkStack *S, ElemType e) {
    StackNode *p = (StackNode *)malloc(sizeof(StackNode));
    if (p == NULL) return 0;
    p->data = e;
    p->next = *S;
    *S = p;
    return 1;
}

/* 出栈：① 先取值 ② 栈顶后移 ③ 最后 free */
int Pop(LinkStack *S, ElemType *e) {
    StackNode *p;
    if (*S == NULL) return 0;
    p = *S;
    *e = p->data;
    *S = p->next;
    free(p);
    return 1;
}

/* 取栈顶：只读不删 */
int GetTop(LinkStack S, ElemType *e) {
    if (S == NULL) return 0;
    *e = S->data;
    return 1;
}

/* 自栈顶向栈底打印，便于和讲义里的链表图对照 */
static void ShowStack(const char *tag, LinkStack S) {
    StackNode *p = S;
    printf("  %-12s 栈顶→ ", tag);
    if (p == NULL) {
        printf("(空栈)\n");
        return;
    }
    while (p != NULL) {
        printf("%c ", p->data);
        p = p->next;
    }
    printf("→栈底\n");
}

int main(void) {
    LinkStack S;
    ElemType e;
    int i;
    const char *seq = "abcde";

    printf("【1】初始化与判空\n");
    InitStack(&S);
    ShowStack("Init 之后", S);
    printf("  StackEmpty = %d（1 表示空栈）\n\n", StackEmpty(S));

    printf("【2】入栈：依次压入 a b c d e（头插，故栈顶是最后压入的 e）\n");
    for (i = 0; seq[i] != '\0'; i++) {
        Push(&S, seq[i]);
        printf("  Push('%c') 后：", seq[i]);
        {
            StackNode *p = S;
            while (p != NULL) {
                printf("%c", p->data);
                p = p->next;
            }
        }
        printf("（自栈顶向栈底）\n");
    }
    printf("\n");

    printf("【3】取栈顶 GetTop：只读不删\n");
    if (GetTop(S, &e)) printf("  GetTop = '%c'，栈未变\n", e);
    ShowStack("GetTop 之后", S);
    printf("\n");

    printf("【4】出栈 Pop：连续弹两次\n");
    for (i = 0; i < 2; i++) {
        if (Pop(&S, &e)) printf("  第 %d 次 Pop = '%c'\n", i + 1, e);
    }
    ShowStack("两次 Pop 之后", S);
    printf("\n");

    printf("【5】弹空后再 Pop：应报错而不是崩溃\n");
    while (Pop(&S, &e)) {
        /* 清空剩余元素 */
    }
    ShowStack("全部弹出后", S);
    printf("  StackEmpty = %d（1 表示已回到空栈）\n", StackEmpty(S));
    printf("  空栈再 Pop 返回 %d（0 表示失败）\n", Pop(&S, &e));

    return 0;
}
