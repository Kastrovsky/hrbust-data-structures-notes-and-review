/* 3.9 栈与递归：Hanoi 塔 —— 配套演示
 * 对照讲义：3.9_栈与递归_Hanoi.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 3.9.exe 3.9_栈与递归_Hanoi.c
 * 除搬动序列外，同时打印"调用层次"，用来对照运行栈的压栈/出栈。
 */
#include <stdio.h>

static int moveCnt = 0;    /* 搬动次数 */
static int callCnt = 0;    /* hanoi 被调用的次数 */
static int maxDepth = 0;   /* 运行栈的最大深度 */

static void move(int n, char x, char z, int depth) {
    moveCnt++;
    printf("  %2d. 把 %d 号盘 %c → %c      （第 %d 层返回）\n",
           moveCnt, n, x, z, depth);
}

/* n 个盘从 x 借 y 移到 z；depth 表示当前是第几层调用（0 起） */
static void hanoi(int n, char x, char y, char z, int depth) {
    callCnt++;
    if (depth + 1 > maxDepth) maxDepth = depth + 1;

    if (n == 1) {
        move(1, x, z, depth);          /* 只剩一个，直接搬 */
    } else {
        hanoi(n - 1, x, z, y, depth + 1);  /* ① 先把上面 n-1 个挪到辅助柱 */
        move(n, x, z, depth);              /* ② 把最大的那个搬到位 */
        hanoi(n - 1, y, x, z, depth + 1);  /* ③ 再把 n-1 个挪到目标柱 */
    }
}

int main(void) {
    int n;

    for (n = 1; n <= 3; n++) {
        moveCnt = 0;
        callCnt = 0;
        maxDepth = 0;
        printf("【n = %d】\n", n);
        hanoi(n, 'A', 'B', 'C', 0);
        printf("  合计：搬动 %d 次，hanoi 被调用 %d 次，运行栈最深 %d 层\n",
               moveCnt, callCnt, maxDepth);
        printf("  核对：2^%d - 1 = %d\n\n", n, (1 << n) - 1);
    }
    return 0;
}
