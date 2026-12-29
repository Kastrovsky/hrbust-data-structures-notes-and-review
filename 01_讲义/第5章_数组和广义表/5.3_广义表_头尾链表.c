/*
 * ============================================================================
 * 第5章 数组和广义表 —— 5.3 广义表的头尾链表存储
 * 对应教材：5.5 广义表的存储结构（头尾链表）/ 5.4 广义表的递归算法（深度、表头、表尾）
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * ───────────────── 一、广义表是什么 ─────────────────
 *  广义表（Lists）是线性表的推广：表中元素可以是“原子”（不可再分），也可以是
 *  “子表”（广义表）。记作 LS = (a1, a2, ..., an)，n 为长度；若 n=0 为空表 ()。
 *  关键：表头 Head(LS) = a1；表尾 Tail(LS) = (a2, ..., an)（注意表尾一定是“表”）。
 *
 * ───────────────── 二、头尾链表存储结构（教材 5.5） ─────────────────
 *  每个结点统一结构，用 tag 区分：
 *    tag == ATOM(0)：原子结点，存 atom 值；
 *    tag == LIST(1)：表结点，含两个指针 hp（表头指针）、tp（表尾指针）。
 *  一个广义表 = 一个“表结点”，其 hp 指向第一个元素（原子或子表），
 *  tp 指向“由剩余元素构成的表”（又是一个表结点链）。这种“ hp 指内容、tp 串元素”
 *  的链式结构天然契合“递归定义”。
 *    typedef enum { ATOM, LIST } ElemTag;
 *    typedef struct GLNode {
 *        ElemTag tag;
 *        union { char atom; struct { struct GLNode *hp,*tp; } ptr; } un;
 *    } GLNode;
 *
 * ───────────────── 三、求深度（算法 5.5） ─────────────────
 *  广义表深度 = 括号的最大嵌套层数。规则：
 *    空表 ()           深度 = 1；
 *    原子              深度 = 0；
 *    非空表 L          深度 = 1 + max{ depth(每个元素) }。
 *  实现用递归：对 L 的每个元素 ai（即 L->ptr.hp），求其深度并取最大值，再加 1。
 *
 * ───────────────── 四、取表头 / 取表尾 ─────────────────
 *  GetHead(L)：返回 L->ptr.hp（第一个元素，可能是原子或子表）。
 *  GetTail(L)：返回 L->ptr.tp（剩余元素组成的表，必为表结点或 NULL）。
 *  例：D=(a,(b,c),d) → Head(D)=a；Tail(D)=((b,c),d)。
 *
 * ───────────────── 五、复杂度与适用 ─────────────────
 *  深度、表头、表尾均为递归/O(n) 或 O(1)；空间为存储本身 O(结点数)。
 *  头尾链表最贴合广义表的递归语义，是教材与考试（填空表头表尾、算深度）的重点。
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
#define OK     1
#define ERROR  0
typedef int   Status;

/* 结点标志：原子 / 表 */
typedef enum { ATOM = 0, LIST = 1 } ElemTag;

/* 广义表结点（头尾链表） */
typedef struct GLNode
{
    ElemTag tag;                 /* ATOM 原子；LIST 表 */
    union {
        char atom;               /* tag==ATOM 时：原子值（本例用单个字符） */
        struct {
            struct GLNode *hp;   /* 表头指针：指向第一个元素 */
            struct GLNode *tp;   /* 表尾指针：指向剩余元素构成的表 */
        } ptr;
    } un;
} GLNode;

/* ---------- 构造辅助 ---------- */
/* 造一个原子结点 */
GLNode *MakeAtom(char c)
{
    GLNode *n = (GLNode *)malloc(sizeof(GLNode));
    n->tag = ATOM;
    n->un.atom = c;
    return n;
}

/* 造一个表结点：hp 为表头，tp 为表尾 */
GLNode *MakeList(GLNode *hp, GLNode *tp)
{
    GLNode *n = (GLNode *)malloc(sizeof(GLNode));
    n->tag = LIST;
    n->un.ptr.hp = hp;
    n->un.ptr.tp = tp;
    return n;
}

/* ---------- 算法 5.5：求广义表深度 ---------- */
int GListDepth(GLNode *L)
{
    if (L == NULL) return 1;             /* 空表 () 深度为 1 */
    if (L->tag == ATOM) return 0;        /* 原子深度为 0 */

    int max = 0;
    /* 遍历 L 的每一个元素：p 为“元素框”表结点，p->ptr.hp 才是真实元素 */
    for (GLNode *p = L; p != NULL; p = p->un.ptr.tp) {
        int d = GListDepth(p->un.ptr.hp);/* 递归求该元素深度 */
        if (d > max) max = d;
    }
    return max + 1;                      /* 整体深度 = 1 + 最大元素深度 */
}

/* ---------- 取表头 Head ---------- */
GLNode *GetHead(GLNode *L)
{
    if (L == NULL || L->tag != LIST) return NULL;
    return L->un.ptr.hp;
}

/* ---------- 取表尾 Tail ---------- */
GLNode *GetTail(GLNode *L)
{
    if (L == NULL || L->tag != LIST) return NULL;
    return L->un.ptr.tp;
}

/* ---------- 打印广义表（括号表示法） ---------- */
void PrintGList(GLNode *L)
{
    if (L == NULL) { printf("()"); return; }
    if (L->tag == ATOM) { printf("%c", L->un.atom); return; }
    /* 表结点：打印 (e1,e2,...,en) */
    printf("(");
    for (GLNode *p = L; p != NULL; p = p->un.ptr.tp) {
        PrintGList(p->un.ptr.hp);
        if (p->un.ptr.tp != NULL) printf(",");
    }
    printf(")");
}

/* ---------- 释放广义表 ---------- */
void DestroyGList(GLNode *L)
{
    if (L == NULL) return;
    if (L->tag == LIST) {
        DestroyGList(L->un.ptr.hp);
        DestroyGList(L->un.ptr.tp);
    }
    free(L);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    /* 构造 D = (a, (b, c), d) */
    GLNode *inner = MakeList(MakeAtom('b'),
                             MakeList(MakeAtom('c'), NULL));      /* (b,c) */
    GLNode *D = MakeList(MakeAtom('a'),
                         MakeList(inner,
                                  MakeList(MakeAtom('d'), NULL))); /* (a,(b,c),d) */

    printf("广义表 D = ");
    PrintGList(D);
    printf("\n");

    printf("D 的深度 = %d （预期 2：外层一层，子表 (b,c) 再一层）\n", GListDepth(D));

    /* 空表 () 深度 */
    GLNode *empty = NULL;
    printf("空表 () 的深度 = %d （预期 1）\n", GListDepth(empty));

    /* 取表头 / 表尾 */
    GLNode *h = GetHead(D);
    printf("Head(D) = ");
    PrintGList(h);
    printf(" （预期 a）\n");

    GLNode *t = GetTail(D);
    printf("Tail(D) = ");
    PrintGList(t);
    printf(" （预期 ((b,c),d)）\n");

    /* 对子表再取表头表尾 */
    GLNode *h2 = GetHead(t);     /* Head(Tail(D)) = (b,c) */
    printf("Head(Tail(D)) = ");
    PrintGList(h2);
    printf(" （预期 (b,c)）\n");

    DestroyGList(D);
    return 0;
}
