/*
 * ============================================================================
 * 第2章 线性表 —— 2.4 一元多项式的表示及相加
 * 对应教材：2.4 一元多项式的表示及相加
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、如何表示一元多项式
 *    一元多项式可按“指数递减”用单链表存储，每个结点 = { coef系数, expn指数, next }。
 *    只存非零项，例如 5x^4 + 3x^2 + 1 存为 (5,4)->(3,2)->(1,0)。
 *
 * 二、相加算法(AddPoly)
 *    同时扫描两链表 Pa、Pb：
 *      - 指数相同：系数相加；若和不为 0，生成新结点链入结果（为 0 则丢弃）。
 *      - 指数不同：取“指数大”的结点复制进结果，对应指针后移。
 *    任一表扫完，把另一表剩余结点依次复制进结果。
 *    时间复杂度 O(n+m)，n、m 为两多项式项数。
 *
 * 三、与教材的关系
 *    严书算法2.18/2.19/2.20 采用“指针重排、零新建”在原空间合并；本文件给出
 *    “尾插新建”版本，逻辑等价、更易读懂，且同样贴合教材的数据组织方式。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 多项式结点：系数 coef + 指数 expn + 指针 next */
typedef struct PNode
{
    float coef;              /* 系数 */
    int   expn;              /* 指数 */
    struct PNode *next;
} PNode, *Polynomial;

/* ---------- 函数声明 ---------- */
void CreatePoly(Polynomial *P, int n);
void PrintPoly(Polynomial P);
Polynomial AddPoly(Polynomial Pa, Polynomial Pb);

/* ===================== 函数实现 ===================== */

/* 输入 n 个(系数,指数)建立多项式（假设按指数递减输入） */
void CreatePoly(Polynomial *P, int n)
{
    *P = (Polynomial)malloc(sizeof(PNode));   /* 头结点 */
    (*P)->next = NULL;
    PNode *r = *P;                            /* 尾指针 */
    for (int i = 0; i < n; i++) {
        PNode *s = (PNode *)malloc(sizeof(PNode));
        printf("请输入第 %d 项的系数和指数(空格分隔)：", i + 1);
        scanf("%f %d", &s->coef, &s->expn);
        s->next = NULL;
        r->next = s;
        r = s;
    }
}

/* 打印多项式 */
void PrintPoly(Polynomial P)
{
    PNode *p = P->next;
    if (!p) { printf("0\n"); return; }
    while (p) {
        printf("%.1f x^%d", p->coef, p->expn);
        if (p->next) printf(" + ");
        p = p->next;
    }
    printf("\n");
}

/* 两个多项式相加，返回新多项式 */
Polynomial AddPoly(Polynomial Pa, Polynomial Pb)
{
    PNode *p = Pa->next, *q = Pb->next;
    Polynomial Pc = (Polynomial)malloc(sizeof(PNode));  /* 结果头结点 */
    PNode *r = Pc;
    while (p && q) {
        if (p->expn > q->expn) {                /* Pa 当前项指数大，直接复制 */
            PNode *s = (PNode *)malloc(sizeof(PNode));
            s->coef = p->coef; s->expn = p->expn; s->next = NULL;
            r->next = s; r = s; p = p->next;
        } else if (p->expn < q->expn) {         /* Pb 当前项指数大，复制 */
            PNode *s = (PNode *)malloc(sizeof(PNode));
            s->coef = q->coef; s->expn = q->expn; s->next = NULL;
            r->next = s; r = s; q = q->next;
        } else {                                /* 指数相等，系数相加 */
            float sum = p->coef + q->coef;
            if (sum != 0.0f) {                  /* 和不为 0 才保留 */
                PNode *s = (PNode *)malloc(sizeof(PNode));
                s->coef = sum; s->expn = p->expn; s->next = NULL;
                r->next = s; r = s;
            }
            p = p->next; q = q->next;
        }
    }
    while (p) {                                /* Pa 剩余 */
        PNode *s = (PNode *)malloc(sizeof(PNode));
        s->coef = p->coef; s->expn = p->expn; s->next = NULL;
        r->next = s; r = s; p = p->next;
    }
    while (q) {                                /* Pb 剩余 */
        PNode *s = (PNode *)malloc(sizeof(PNode));
        s->coef = q->coef; s->expn = q->expn; s->next = NULL;
        r->next = s; r = s; q = q->next;
    }
    return Pc;
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    Polynomial Pa, Pb, Pc;
    int n;

    printf("=== 多项式 A ===\n");
    printf("请输入 A 的项数："); scanf("%d", &n);
    CreatePoly(&Pa, n);

    printf("\n=== 多项式 B ===\n");
    printf("请输入 B 的项数："); scanf("%d", &n);
    CreatePoly(&Pb, n);

    printf("\nA = "); PrintPoly(Pa);
    printf("B = "); PrintPoly(Pb);

    Pc = AddPoly(Pa, Pb);
    printf("A + B = "); PrintPoly(Pc);

    return 0;
}
