/* 3.7 栈的应用：迷宫求解 —— 配套演示
 * 对照讲义：3.7_栈的应用_迷宫求解.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 3.7.exe 3.7_栈的应用_迷宫求解.c
 * 算法按课件 3.2.4「穷举求解」：可通则纳入路径，不通则回退换方向，四周不通则出栈。
 */
#include <stdio.h>

#define W 7
#define H 5

/* 1 = 墙，0 = 通道 */
static int maze[H][W] = {
    {1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 1, 1},
    {1, 1, 1, 1, 1, 1, 1}
};
static int visited[H][W];

/* 方向按顺时针：东、南、西、北（课件先试"东邻"） */
static int dx[4] = {1, 0, -1, 0};
static int dy[4] = {0, 1, 0, -1};
static const char *dname[4] = {"东", "南", "西", "北"};

typedef struct {
    int x, y, dir;   /* dir = 下一步要尝试的方向编号 */
} Item;

typedef struct {
    Item data[64];
    int top;
} Stack;

static void Init(Stack *S) { S->top = 0; }
static int Empty(Stack *S) { return S->top == 0; }
static void Push(Stack *S, int x, int y, int dir) {
    S->data[S->top].x = x;
    S->data[S->top].y = y;
    S->data[S->top].dir = dir;
    S->top++;
}
static void Pop(Stack *S) { if (S->top > 0) S->top--; }
static Item *Top(Stack *S) { return &S->data[S->top - 1]; }

static void ShowPath(Stack *S) {
    int i;
    printf("  路径（栈底→栈顶，共 %d 个位置 / %d 次移动）：\n",
           S->top, S->top - 1);
    for (i = 0; i < S->top; i++) {
        printf("    (%d,%d)", S->data[i].y, S->data[i].x);
        if ((i + 1) % 5 == 0) printf("\n");
    }
    printf("\n");
}

int main(void) {
    Stack S;
    int sx = 1, sy = 1, ex = 4, ey = 3;   /* 入口(行1,列1)，出口(行3,列4) */
    int pushCnt = 0, popCnt = 0;
    Item *t;

    Init(&S);
    visited[sy][sx] = 1;
    Push(&S, sx, sy, 0);
    pushCnt++;

    while (!Empty(&S)) {
        t = Top(&S);
        if (t->x == ex && t->y == ey) break;      /* 到达出口 */

        if (t->dir >= 4) {                        /* 四周试遍，回退 */
            Pop(&S);
            popCnt++;
            continue;
        }
        {
            int d = t->dir;
            int nx, ny;
            t->dir++;                             /* 下次从下一个方向试 */
            nx = t->x + dx[d];
            ny = t->y + dy[d];
            if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
            if (maze[ny][nx] != 0 || visited[ny][nx]) continue;
            visited[ny][nx] = 1;
            Push(&S, nx, ny, 0);
            pushCnt++;
            printf("  前进到 (%d,%d)，方向 %s\n", ny, nx, dname[d]);
        }
    }

    if (Empty(&S)) {
        printf("  迷宫无通路\n");
    } else {
        printf("\n  到达出口 (%d,%d)\n", ey, ex);
        ShowPath(&S);
        printf("  进栈 %d 次、出栈 %d 次（出栈 = 走过的死胡同）\n", pushCnt, popCnt);
    }
    return 0;
}
