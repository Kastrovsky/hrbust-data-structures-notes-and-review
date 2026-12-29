/*
 * ============================================================================
 * 第3章 栈和队列 —— 3.4 链队列 LinkQueue
 * 对应教材：3.4.2 队列的链式表示和实现
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、链队列是什么
 *    用链表实现队列，需要“两个指针”配合：
 *      front：指向头结点（头结点不存数据）
 *      rear ：指向尾结点（真正的队尾）
 *    队头在头结点之后，队尾在 rear 所指结点。
 *
 * 二、为什么需要头结点
 *    无头结点时，空队与删到最后一个元素都要特判 rear/front 的修改；
 *    加头结点后，入队、出队操作统一，无需区分队列是否只有一个元素。
 *
 * 三、严书算法对照
 *    算法3.19 InitQueue / 3.20 DestroyQueue / 3.21 EnQueue / 3.22 DeQueue
 *
 * 四、优缺点
 *    优点：无容量上限(动态)，不会溢出；入队/出队 O(1)。
 *    缺点：每个元素多一个指针域，有额外空间开销。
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
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
#define OVERFLOW -1
typedef int   Status;
typedef int   QElemType;

typedef struct QNode
{
    QElemType      data;
    struct QNode  *next;
} QNode, *QueuePtr;

typedef struct
{
    QueuePtr front;   /* 队头指针（指向头结点） */
    QueuePtr rear;    /* 队尾指针（指向尾结点） */
} LinkQueue;

/* ---------- 函数声明 ---------- */
Status InitQueue(LinkQueue *Q);
Status DestroyQueue(LinkQueue *Q);
Status EnQueue(LinkQueue *Q, QElemType e);
Status DeQueue(LinkQueue *Q, QElemType *e);
Status QueueEmpty(LinkQueue Q);
int    QueueLength(LinkQueue Q);
Status GetHead(LinkQueue Q, QElemType *e);
void   QueueTraverse(LinkQueue Q);

/* ===================== 函数实现 ===================== */

/* 算法3.19：构造空链队列（建头结点，front=rear 指向它） */
Status InitQueue(LinkQueue *Q)
{
    Q->front = Q->rear = (QueuePtr)malloc(sizeof(QNode));
    if (!Q->front) exit(OVERFLOW);
    Q->front->next = NULL;
    return OK;
}

/* 算法3.20：销毁队列（含头结点） */
Status DestroyQueue(LinkQueue *Q)
{
    while (Q->front) {
        Q->rear = Q->front->next;
        free(Q->front);
        Q->front = Q->rear;
    }
    return OK;
}

/* 算法3.21：入队（尾插法） */
Status EnQueue(LinkQueue *Q, QElemType e)
{
    QueuePtr p = (QueuePtr)malloc(sizeof(QNode));
    if (!p) exit(OVERFLOW);
    p->data = e;
    p->next = NULL;
    Q->rear->next = p;   /* 接到原尾之后 */
    Q->rear = p;         /* rear 指向新尾 */
    return OK;
}

/* 算法3.22：出队（删头结点之后的首元结点） */
Status DeQueue(LinkQueue *Q, QElemType *e)
{
    if (Q->front == Q->rear) return ERROR;     /* 空队 */
    QueuePtr p = Q->front->next;               /* 待删首元结点 */
    *e = p->data;
    Q->front->next = p->next;
    if (Q->rear == p) Q->rear = Q->front;      /* 若删的是唯一元素，rear 回指头结点 */
    free(p);
    return OK;
}

/* 判空 */
Status QueueEmpty(LinkQueue Q)
{
    return (Q.front == Q.rear) ? TRUE : FALSE;
}

/* 求队长 */
int QueueLength(LinkQueue Q)
{
    int n = 0;
    for (QueuePtr p = Q.front->next; p; p = p->next) n++;
    return n;
}

/* 取队头（不出队） */
Status GetHead(LinkQueue Q, QElemType *e)
{
    if (Q.front == Q.rear) return ERROR;
    *e = Q.front->next->data;
    return OK;
}

/* 遍历（队头→队尾） */
void QueueTraverse(LinkQueue Q)
{
    for (QueuePtr p = Q.front->next; p; p = p->next)
        printf("%d ", p->data);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    LinkQueue Q;
    QElemType x;

    InitQueue(&Q);
    EnQueue(&Q, 10); EnQueue(&Q, 20); EnQueue(&Q, 30);
    printf("入队 10,20,30 后，队列(队头→队尾)："); QueueTraverse(Q);
    printf("队长 = %d，空队？%s\n", QueueLength(Q), QueueEmpty(Q) ? "是" : "否");

    GetHead(Q, &x); printf("队头元素 = %d\n", x);

    DeQueue(&Q, &x);
    printf("出队元素 = %d，出队后队列：", x); QueueTraverse(Q);

    DestroyQueue(&Q);
    return 0;
}
