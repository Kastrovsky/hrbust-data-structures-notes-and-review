/* 5.4 三角矩阵与三对角矩阵的压缩存储 —— 配套演示
 * 对照讲义：5.4_三角矩阵与三对角压缩.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 5.4.exe 5.4_三角矩阵与三对角压缩.c
 * 公式取课件 5.3（第 18/21/23 页），下标一律 1 起、按行优先。
 */
#include <stdio.h>

/* ---------- 对称矩阵：k = i*(i-1)/2 + j - 1（只存下三角含对角线） ---------- */
static int SymK(int i, int j) {
    int a = i, b = j;
    if (a < b) { a = j; b = i; }      /* a23 与 a32 同址，取大的作行号 */
    return a * (a - 1) / 2 + b - 1;
}

static int SymLen(int n) { return n * (n + 1) / 2; }

/* 由 k 反推 (i, j)：找满足 i(i-1)/2 <= k < i(i+1)/2 的 i */
static void SymIJ(int k, int *pi, int *pj) {
    int i = 1;
    while (i * (i + 1) / 2 <= k) i++;
    *pi = i;
    *pj = k - i * (i - 1) / 2 + 1;
}

/* ---------- 三对角矩阵：k = 2*i + j - 3 ---------- */
static int TriK(int i, int j) { return 2 * i + j - 3; }
static int TriLen(int n) { return 3 * n - 2; }

/* ---------- 下三角矩阵（上三角是常数 c）：多留一格存 c ---------- */
static int LowLen(int n) { return n * (n + 1) / 2 + 1; }

int main(void) {
    int n = 5, i, j, k;

    printf("【一】对称矩阵 n=%d：长度 n(n+1)/2 = %d\n", n, SymLen(n));
    printf("  %-6s %-6s %-6s %s\n", "i", "j", "k", "说明");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (j > i) continue;                 /* 只打下半部分 */
            k = SymK(i, j);
            printf("  %-6d %-6d %-6d %s\n", i, j, k,
                   (i == 3 && j == 2) ? "a32 与 a23 同址（课件例）" : "");
        }
    }
    printf("  课件例：a32 与 a23 都在 k = 3*(3-1)/2 + 2 - 1 = %d\n\n", SymK(3, 2));

    printf("【二】由 k 反推 (i,j) 的往返校验\n");
    printf("  %-6s %-8s %s\n", "k", "反推(i,j)", "是否一致");
    for (k = 0; k < SymLen(n); k++) {
        int pi, pj;
        SymIJ(k, &pi, &pj);
        printf("  %-6d (%d,%d)     %s\n", k, pi, pj,
               SymK(pi, pj) == k ? "一致" : "不一致");
    }
    printf("\n");

    printf("【三】三对角矩阵 n=%d：长度 3n-2 = %d，k = 2i+j-3\n", n, TriLen(n));
    printf("  %-6s %-6s %-6s %s\n", "i", "j", "k", "说明");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (j < i - 1 || j > i + 1) continue;   /* 只打三条对角线 */
            k = TriK(i, j);
            printf("  %-6d %-6d %-6d %s\n", i, j, k,
                   (i == 1 && j == 1) ? "首个，k=0" :
                   (i == n && j == n) ? "末个，k=3n-3" : "");
        }
    }
    printf("  末元素 a%d%d 的 k = 2*%d + %d - 3 = %d，故数组长度 = %d + 1 = %d\n\n",
           n, n, n, n, TriK(n, n), TriK(n, n), TriLen(n));

    printf("【四】下三角矩阵（上三角全为常数 c）\n");
    printf("  只存下三角 n(n+1)/2 = %d 个，再留 1 格放常数 c\n", n * (n + 1) / 2);
    printf("  合计 %d 格；k = i(i-1)/2 + j - 1（j<=i），否则 k 取最后一格\n", LowLen(n));
    return 0;
}
