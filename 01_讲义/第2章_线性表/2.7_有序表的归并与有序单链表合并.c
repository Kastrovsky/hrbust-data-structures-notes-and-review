/* 2.7 有序表的归并与有序单链表合并 —— 配套演示
 * 对照讲义：2.7_有序表的归并与有序单链表合并.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 2.7.exe 2.7_有序表的归并与有序单链表合并.c
 *
 * 数据取课件算法 2.7 那组：La = A D G S，Lb = B D E（都按非递减有序）。
 */
#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

/* ================= 一、顺序表的归并（算法 2.7） ================= */
static int MergeSq(const ElemType *a, int na, const ElemType *b, int nb, ElemType *c) {
    int pa = 0, pb = 0, pc = 0;
    printf("  %-4s %-16s %-16s %s\n", "步", "La 剩余", "Lb 剩余", "动作");
    while (pa < na && pb < nb) {
        printf("  %-4d ", pc + 1);
        {
            int t;
            for (t = pa; t < na; t++) printf("%c", a[t]);
            printf("%-*s", 16 - (na - pa), "");
            for (t = pb; t < nb; t++) printf("%c", b[t]);
            printf("%-*s", 16 - (nb - pb), "");
        }
        if (a[pa] <= b[pb]) {
            c[pc++] = a[pa];
            printf("a 的 %c ≤ b 的 %c，取 a\n", a[pa], b[pb]);
            pa++;
        } else {
            c[pc++] = b[pb];
            printf("b 的 %c < a 的 %c，取 b\n", b[pb], a[pa]);
            pb++;
        }
    }
    while (pa < na) { c[pc++] = a[pa]; printf("  %-4d %-16s %-16s La 未取完，%c 直接搬\n", pc, "", "", a[pa]); pa++; }
    while (pb < nb) { c[pc++] = b[pb]; printf("  %-4d %-16s %-16s Lb 未取完，%c 直接搬\n", pc, "", "", b[pb]); pb++; }
    return pc;
}

/* ================= 二、有序单链表的合并（算法 2.12） ================= */
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

static LinkList Build(const char *s) {
    LinkList L = (LinkList)malloc(sizeof(LNode));   /* 头结点 */
    LNode *tail = L;
    L->next = NULL;
    while (*s) {
        LNode *p = (LNode *)malloc(sizeof(LNode));
        p->data = *s++;
        p->next = NULL;
        tail->next = p;
        tail = p;
    }
    return L;
}

static void ShowList(const char *tag, LinkList L) {
    LNode *p = L->next;
    printf("  %-8s ", tag);
    if (p == NULL) { printf("(空表)\n"); return; }
    while (p != NULL) { printf("%c ", p->data); p = p->next; }
    printf("\n");
}

/* 用 La 的头结点当 Lc 的头结点，结点原地摘接，最后释放 Lb 的头结点 */
static LinkList MergeList(LinkList La, LinkList Lb) {
    LNode *pa = La->next, *pb = Lb->next, *pc = La;
    while (pa != NULL && pb != NULL) {
        if (pa->data <= pb->data) { pc->next = pa; pc = pa; pa = pa->next; }
        else                      { pc->next = pb; pc = pb; pb = pb->next; }
    }
    pc->next = (pa != NULL) ? pa : pb;   /* 剩余段整段接上 */
    free(Lb);                            /* Lb 的头结点没用了 */
    return La;
}

/* ================= 三、集合求并集（算法 2.1，对比用） ================= */
static int InList(const ElemType *a, int na, ElemType e) {
    int i;
    for (i = 0; i < na; i++) if (a[i] == e) return 1;
    return 0;
}

int main(void) {
    ElemType la[4] = {'A', 'D', 'G', 'S'};
    ElemType lb[3] = {'B', 'D', 'E'};
    ElemType lc[8];
    int nc, i;

    printf("【一】顺序表归并（算法 2.7）：La = A D G S，Lb = B D E\n");
    nc = MergeSq(la, 4, lb, 3, lc);
    printf("  结果 ");
    for (i = 0; i < nc; i++) printf("%c ", lc[i]);
    printf("（%d 个 = 4 + 3）\n\n", nc);

    printf("【二】有序单链表合并（算法 2.12）：同样两组数据\n");
    {
        LinkList A = Build("ADGS");
        LinkList B = Build("BDE");
        ShowList("La", A);
        ShowList("Lb", B);
        A = MergeList(A, B);
        ShowList("合并后", A);
        printf("  结点是原地摘接的：没有新建结点，只把 Lb 的头结点 free 掉\n\n");
    }

    printf("【三】对比：集合求并集（算法 2.1），不去重、不保序\n");
    {
        ElemType res[8];
        int n = 4, k;
        for (k = 0; k < 4; k++) res[k] = la[k];
        printf("  初始 A = A D G S\n");
        for (k = 0; k < 3; k++) {
            if (InList(res, n, lb[k])) {
                printf("  取 b 的 %c：A 中已有，跳过\n", lb[k]);
            } else {
                res[n++] = lb[k];
                printf("  取 b 的 %c：A 中没有，追加到表尾\n", lb[k]);
            }
        }
        printf("  结果 ");
        for (i = 0; i < n; i++) printf("%c ", res[i]);
        printf("（%d 个，D 被去重，且顺序不是非递减）\n", n);
        printf("  对比归并的 7 个：并集少一个 D，代价是每次都要 LocateElem，最坏 O(n²)\n");
    }
    return 0;
}
