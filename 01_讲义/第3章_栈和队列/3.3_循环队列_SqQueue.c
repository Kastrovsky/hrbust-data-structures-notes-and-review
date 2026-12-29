/*
 * ============================================================================
 * 第3章 栈和队列 —— 3.3 循环队列 SqQueue（顺序存储的队列）
 * 对应教材：3.4 队列 / 3.4.1 队列的顺序表示和实现
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、队列的定义
 *    只允许在“一端(队尾)插入、另一端(队头)删除”的线性表，FIFO(先进先出)。
 *
 * 二、为什么要“循环”
 *    普通顺序队列(数组)出队后 front 后移，会出现“尾指针到数组末尾但前面有空位”
 *    的“假溢出”。把数组在逻辑上首尾相接成环，即为循环队列。
 *
 * 三、关键约定（严书定义）
 *    front：队头指针，指向队头元素。
 *    rear ：队尾指针，指向“队尾元素的下一个位置”。
 *    为区分“队空”与“队满”都表现为 front==rear，牺牲一个存储单元：
 *      - 队空：front == rear
 *      - 队满：(rear + 1) % MAXQSIZE == front
 *      - 队长：(rear - front + MAXQSIZE) % MAXQSIZE
 *    入队：base[rear]=e; rear=(rear+1)%MAXQSIZE
 *    出队：e=base[front]; front=(front+1)%MAXQSIZE
 *
 * 四、严书算法对照
 *    算法3.11 InitQueue / 3.12 DestroyQueue / 3.13 ClearQueue / 3.14 QueueEmpty /
 *    3.15 QueueLength / 3.16 GetHead / 3.17 EnQueue / 3.18 DeQueue
 *
 * 五、复杂度：入队/出队 O(1)。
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
#define MAXQSIZE 100
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
#define OVERFLOW -1
typedef int   Status;
typedef int   QElemType;   /* 队列元素类型 */

typedef struct
{
    QElemType *base;   /* 队列空间基址（数组） */
    int        front;  /* 队头指针（指向队头元素） */
    int        rear;   /* 队尾指针（指向队尾元素下一个位置） */
} SqQueue;

/* ---------- 函数声明 ---------- */
Status InitQueue(SqQueue *Q);
Status DestroyQueue(SqQueue *Q);
Status ClearQueue(SqQueue *Q);
Status QueueEmpty(SqQueue Q);
int    QueueLength(SqQueue Q);
Status GetHead(SqQueue Q, QElemType *e);
Status EnQueue(SqQueue *Q, QElemType e);
Status DeQueue(SqQueue *Q, QElemType *e);
void   QueueTraverse(SqQueue Q);

/* ===================== 函数实现 ===================== */

/* 算法3.11：构造空循环队列 */
Status InitQueue(SqQueue *Q)
{
    Q->base = (QElemType *)malloc(MAXQSIZE * sizeof(QElemType));
    if (!Q->base) exit(OVERFLOW);
    Q->front = Q->rear = 0;
    return OK;
}

/* 算法3.12：销毁队列 */
Status DestroyQueue(SqQueue *Q)
{
    if (Q->base) free(Q->base);
    Q->base = NULL; Q->front = Q->rear = 0;
    return OK;
}

/* 算法3.13：清空队列 */
Status ClearQueue(SqQueue *Q)
{
    Q->front = Q->rear = 0;
    return OK;
}

/* 算法3.14：判空 */
Status QueueEmpty(SqQueue Q)
{
    return (Q.front == Q.rear) ? TRUE : FALSE;
}

/* 算法3.15：求队长 */
int QueueLength(SqQueue Q)
{
    return (Q.rear - Q.front + MAXQSIZE) % MAXQSIZE;
}

/* 算法3.16：取队头元素（不出队） */
Status GetHead(SqQueue Q, QElemType *e)
{
    if (Q.front == Q.rear) return ERROR;   /* 空队 */
    *e = Q.base[Q.front];
    return OK;
}

/* 算法3.17：入队 */
Status EnQueue(SqQueue *Q, QElemType e)
{
    if ((Q->rear + 1) % MAXQSIZE == Q->front) return ERROR;  /* 队满（牺牲1单元） */
    Q->base[Q->rear] = e;
    Q->rear = (Q->rear + 1) % MAXQSIZE;
    return OK;
}

/* 算法3.18：出队 */
Status DeQueue(SqQueue *Q, QElemType *e)
{
    if (Q->front == Q->rear) return ERROR;  /* 空队 */
    *e = Q->base[Q->front];
    Q->front = (Q->front + 1) % MAXQSIZE;
    return OK;
}

/* 自队头向队尾遍历 */
void QueueTraverse(SqQueue Q)
{
    for (int i = Q.front; i != Q.rear; i = (i + 1) % MAXQSIZE)
        printf("%d ", Q.base[i]);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    SqQueue Q;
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
