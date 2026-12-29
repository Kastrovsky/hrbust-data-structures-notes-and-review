/*
 * 第五章 数组和广义表作业 —— 多维数组地址计算 + 广义表 Head/Tail 分离
 *
 * 对应作业题：
 *   二．应用题（共 2 小题，第 1 小题 30 分，第 2 小题 40 分，共 70 分）
 *   1. 数组 A[1..8, -2..6, 0..6] 以行为主序存储，设第一个元素的首地址是 78，
 *      每个元素的长度为 4，试求元素 A[4,2,3] 的存储首地址。
 *   2. 利用广义表的 Head 和 Tail 运算，把原子 d 分别从下列广义表中分离出来：
 *      （1）L1 = (((((a),b),d),e))
 *      （2）L2 = (a,(b,((d)),e))
 *
 * 编译：gcc -Wall -Wextra -std=c11 05_第五章_数组和广义表作业.c -o ch05
 */

#include <stdio.h>
#include <stdlib.h>

/* ====================== 一、多维数组的地址计算 ====================== */

/*
 * 数组 A[1..8, -2..6, 0..6]，以行为主序（行优先）存储。
 * 三个维度的长度：d1 = 8 - 1 + 1 = 8，d2 = 6 - (-2) + 1 = 9，d3 = 6 - 0 + 1 = 7。
 */

#define D1 8
#define D2 9
#define D3 7
#define LOC_BASE 78L        /* Loc(1,-2,0)，即第一个元素的首地址 */
#define ELEM_SIZE 4L        /* 每个元素占 4 个存储单元 */

/*
 * 函数：Loc
 * 功能：求 A[i][j][k] 的存储首地址（行为主序）
 * 参数：i, j, k —— 三个维度的下标
 * 返回：该元素的存储首地址
 * 逻辑：行为主序时第一维变化最慢、第三维最快，故
 *       Loc(i,j,k) = Loc(1,-2,0) + [(i-1)*d2*d3 + (j-(-2))*d3 + (k-0)] * L
 *       其中方括号内是"该元素前面有多少个元素"。
 */
long Loc(int i, int j, int k)
{
    long idx1 = (long)(i - 1) * D2 * D3;        /* 前面整块有多少行 */
    long idx2 = (long)(j - (-2)) * D3;          /* 本块内前面有多少行 */
    long idx3 = (long)(k - 0);                  /* 本行内前面有多少个元素 */

    return LOC_BASE + (idx1 + idx2 + idx3) * ELEM_SIZE;
}

/*
 * 函数：DemoLoc
 * 功能：把 A[4,2,3] 的地址计算过程逐步打印出来，便于与手算对照
 */
void DemoLoc(void)
{
    int i = 4, j = 2, k = 3;
    long idx1 = (long)(i - 1) * D2 * D3;
    long idx2 = (long)(j - (-2)) * D3;
    long idx3 = (long)(k - 0);
    long total = idx1 + idx2 + idx3;

    printf("========== 题 1：A[1..8,-2..6,0..6] 求 Loc(4,2,3) ==========\n");
    printf("  各维长度：d1 = 8-1+1 = %d，d2 = 6-(-2)+1 = %d，d3 = 6-0+1 = %d\n",
           D1, D2, D3);
    printf("  行为主序公式：Loc(i,j,k) = 78 + [(i-1)*d2*d3 + (j+2)*d3 + (k-0)]*4\n");
    printf("  第 1 维贡献：(4-1)*9*7 = %ld\n", idx1);
    printf("  第 2 维贡献：(2+2)*7   = %ld\n", idx2);
    printf("  第 3 维贡献：(3-0)     = %ld\n", idx3);
    printf("  前面共 %ld 个元素，占 %ld * 4 = %ld 个单元\n",
           total, total, total * ELEM_SIZE);
    printf("  Loc(4,2,3) = 78 + %ld = %ld\n\n", total * ELEM_SIZE, Loc(i, j, k));
}

/* ====================== 二、广义表的 Head/Tail 运算 ====================== */

/*
 * 广义表结点（严蔚敏教材的链式表示）：
 *   tag == ATOM 时用 un.atom 存原子；
 *   tag == LIST 时用 un.ptr.hp 指向表头元素、un.ptr.tp 指向表尾（也是表结点）。
 * 注意：表尾本身要用表结点表示，表尾为空时指针为 NULL。
 */
typedef enum { ATOM = 0, LIST = 1 } ElemTag;

typedef struct GLNode {
    ElemTag tag;
    union {
        char atom;
        struct {
            struct GLNode *hp;          /* 表头指针，可指向原子结点或表结点 */
            struct GLNode *tp;          /* 表尾指针，指向下一个表结点 */
        } ptr;
    } un;
} GLNode, *GList;

/*
 * 函数：NewAtom
 * 功能：申请并初始化一个原子结点
 * 参数：c —— 原子字符
 * 返回：新结点指针
 */
GList NewAtom(char c)
{
    GList p = (GList)malloc(sizeof(GLNode));

    if (p == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    p->tag = ATOM;
    p->un.atom = c;
    return p;
}

/*
 * 函数：NewList
 * 功能：申请一个表结点
 * 参数：hp —— 表头；tp —— 表尾
 * 返回：新结点指针
 */
GList NewList(GList hp, GList tp)
{
    GList p = (GList)malloc(sizeof(GLNode));

    if (p == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    p->tag = LIST;
    p->un.ptr.hp = hp;
    p->un.ptr.tp = tp;
    return p;
}

/*
 * 函数：ListOf1
 * 功能：构造只有一个元素的广义表 (x)
 * 参数：x —— 唯一元素（原子或子表）
 * 返回：新广义表
 */
GList ListOf1(GList x)
{
    return NewList(x, NULL);
}

/*
 * 函数：ListOf2
 * 功能：构造恰好两个元素的广义表 (x, y)
 * 参数：x —— 第一个元素（原子或子表）
 *       y —— 第二个元素（原子或子表）
 * 返回：新广义表
 * 逻辑：表尾必须用表结点表示，故 tp 指向 (y) 这个单元素表
 */
GList ListOf2(GList x, GList y)
{
    return NewList(x, ListOf1(y));
}

/*
 * 函数：PrintGL
 * 功能：把广义表打印成 (a,(b),...) 的标准形式
 * 参数：L —— 广义表；若为 NULL 打印空表
 * 逻辑：从表结点出发，逐个取 hp 打印当前元素，再沿 tp 走到下一个表结点
 */
void PrintGL(GList L)
{
    printf("(");
    while (L != NULL) {
        GList e = L->un.ptr.hp;
        if (e == NULL) {
            break;
        }
        if (e->tag == ATOM) {
            printf("%c", e->un.atom);
        } else {
            PrintGL(e);
        }
        L = L->un.ptr.tp;
        if (L != NULL) {
            printf(",");
        }
    }
    printf(")");
}

/*
 * 函数：Head
 * 功能：取广义表的表头，即第一个元素（可能是原子，也可能是子表）
 * 参数：L —— 非空广义表
 * 返回：表头结点；空表返回 NULL
 */
GList Head(GList L)
{
    if (L == NULL || L->tag != LIST) {
        return NULL;
    }
    return L->un.ptr.hp;
}

/*
 * 函数：Tail
 * 功能：取广义表的表尾，即去掉表头后剩下元素构成的广义表
 * 参数：L —— 非空广义表
 * 返回：表尾广义表；空表返回 NULL
 */
GList Tail(GList L)
{
    if (L == NULL || L->tag != LIST) {
        return NULL;
    }
    return L->un.ptr.tp;
}

/*
 * 函数：IsAtomD
 * 功能：判断结点是否为原子 'd'
 * 参数：p —— 广义表结点
 * 返回：1 是，0 否
 */
int IsAtomD(GList p)
{
    return (p != NULL && p->tag == ATOM && p->un.atom == 'd') ? 1 : 0;
}

/*
 * 函数：Step
 * 功能：打印一步 Head 或 Tail 运算的结果
 * 参数：no —— 步号；expr —— 该步的表达式；r —— 运算结果
 */
void Step(int no, const char *expr, GList r)
{
    printf("  第 %d 步  %-30s = ", no, expr);
    if (r == NULL) {
        printf("(NULL)\n");
    } else if (r->tag == ATOM) {
        printf("原子 %c\n", r->un.atom);
    } else {
        PrintGL(r);
        printf("\n");
    }
}

/*
 * 函数：DemoL1
 * 功能：从 L1 = (((((a),b),d),e)) 中分离出原子 d
 * 逻辑：
 *   L1 只有一个元素，故 Head(L1) = (((a),b),d),e)；
 *   它的表头是 (((a),b),d)，即 Head(Head(L1))；
 *   该表的表尾是 (d)，故 Tail(Head(Head(L1))) = (d)；
 *   再取表头即得 d。
 */
void DemoL1(void)
{
    GList L1, s1, s2, s3, s4;

    /* 自内向外构造：先造最里层的 (a)，再一层层套 */
    GList la = ListOf1(NewAtom('a'));           /* (a)            */
    GList lc = ListOf2(la, NewAtom('b'));       /* ((a),b)        */
    GList lb = ListOf2(lc, NewAtom('d'));       /* (((a),b),d)    */
    GList la2 = ListOf2(lb, NewAtom('e'));      /* ((((a),b),d),e)*/
    L1 = ListOf1(la2);                          /* (((((a),b),d),e)) */

    printf("========== 题 2（1）：从 L1 中分离原子 d ==========\n");
    printf("  L1 = ");
    PrintGL(L1);
    printf("\n");

    s1 = Head(L1);
    Step(1, "Head(L1)", s1);
    s2 = Head(s1);
    Step(2, "Head(Head(L1))", s2);
    s3 = Tail(s2);
    Step(3, "Tail(Head(Head(L1)))", s3);
    s4 = Head(s3);
    Step(4, "Head(Tail(Head(Head(L1))))", s4);
    printf("  结果：%s\n\n", IsAtomD(s4) ? "成功分离出原子 d" : "未得到 d");
}

/*
 * 函数：DemoL2
 * 功能：从 L2 = (a,(b,((d)),e)) 中分离出原子 d
 * 逻辑：
 *   Tail(L2) = ((b,((d)),e))；
 *   Head 之得子表 (b,((d)),e)；
 *   Tail 之得 (((d)),e)；Head 之得 ((d))；再 Head 得 (d)；再 Head 得 d。
 */
void DemoL2(void)
{
    GList L2, X, t1, t2, t3, t4, t5, t6;
    GList d = NewAtom('d');
    GList p1 = ListOf1(d);                      /* (d)            */
    GList p2 = ListOf1(p1);                     /* ((d))          */

    /* X = (b,((d)),e)，三个元素：先造尾表 (((d)),e)，再套上表头 b */
    X = NewList(NewAtom('b'), ListOf2(p2, NewAtom('e')));
    L2 = NewList(NewAtom('a'), ListOf1(X));     /* (a,(b,((d)),e)) */

    printf("========== 题 2（2）：从 L2 中分离原子 d ==========\n");
    printf("  L2 = ");
    PrintGL(L2);
    printf("\n");

    t1 = Tail(L2);
    Step(1, "Tail(L2)", t1);
    t2 = Head(t1);
    Step(2, "Head(Tail(L2))", t2);
    t3 = Tail(t2);
    Step(3, "Tail(Head(Tail(L2)))", t3);
    t4 = Head(t3);
    Step(4, "Head(Tail(Head(Tail(L2))))", t4);
    t5 = Head(t4);
    Step(5, "Head(Head(Tail(Head(Tail(L2)))))", t5);
    t6 = Head(t5);
    Step(6, "Head(Head(Head(Tail(Head(Tail(L2))))))", t6);
    printf("  结果：%s\n", IsAtomD(t6) ? "成功分离出原子 d" : "未得到 d");
}

/* ================================ 测试 ================================ */

int main(void)
{
    DemoLoc();
    DemoL1();
    DemoL2();
    return 0;
}
