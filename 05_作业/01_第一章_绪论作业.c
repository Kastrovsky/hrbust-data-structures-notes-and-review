/*
 * 第一章 绪论作业 —— 时间复杂度两题的验算程序
 *
 * 对应作业题：
 *   二．时间复杂度计算（共 2 小题，每小题 9 分，共 18 分）
 *   1、下面程序段中带有下划线的语句的执行次数的数量级是 ______。
 *        while (i != 1) {    i = i / 2; }
 *   2、计算机执行下面的语句时，语句 s 的执行次数为 ______。
 *        for (i = 1; i < n - 1; i++) {
 *            for (j = n; j >= i; j--) {
 *                s;
 *            }
 *        }
 *
 * 编译：gcc -Wall -Wextra -std=c11 01_第一章_绪论作业.c -o ch01
 *
 * 说明：第 1 题原题未给出 i 的初值，教材惯例取初值 i = n，
 *       此时下划线语句的执行次数为 floor(log2 n)，数量级 O(log2 n)。
 */

#include <stdio.h>

/*
 * 函数：count_div2
 * 功能：模拟题目 1 的循环，统计下划线语句 i = i / 2 的执行次数
 * 参数：n —— 循环变量 i 的初值（正整数）
 * 返回：下划线语句的执行次数
 * 逻辑：i 依次变为 n, n/2, n/4, ...，直到等于 1 退出，
 *       每一次迭代恰好把 i 的二进制长度减 1，故次数为 floor(log2 n)。
 */
long count_div2(long n)
{
    long i = n;
    long cnt = 0;

    while (i != 1) {
        i = i / 2;      /* 题目中带下划线的语句 */
        cnt++;
    }
    return cnt;
}

/*
 * 函数：count_s_bruteforce
 * 功能：直接照题目写出双重循环，用计数器统计语句 s 的执行次数
 * 参数：n —— 外层循环的上界参数（要求 n >= 2）
 * 返回：语句 s 的执行次数
 * 逻辑：外层 i 从 1 走到 n-2，共 n-2 次；
 *       内层 j 从 n 递减到 i，共 n - i + 1 次。
 */
long count_s_bruteforce(int n)
{
    long cnt = 0;
    int i, j;

    for (i = 1; i < n - 1; i++) {
        for (j = n; j >= i; j--) {
            cnt++;      /* 题目中的语句 s */
        }
    }
    return cnt;
}

/*
 * 函数：count_s_formula
 * 功能：按等比/等差求和推出的闭式公式计算 s 的执行次数，用于交叉验证
 * 参数：n —— 同 count_s_bruteforce
 * 返回：(n + 3)(n - 2) / 2
 * 逻辑：sum_{i=1}^{n-2} (n - i + 1) = (n - 2)(n + 3) / 2
 */
long count_s_formula(int n)
{
    return (long)(n + 3) * (long)(n - 2) / 2;
}

/*
 * 函数：floor_log2
 * 功能：求 floor(log2(n))，用来和 count_div2 的结果比对
 * 参数：n —— 正整数
 * 返回：满足 2^k <= n 的最大 k
 * 逻辑：反复右移，累计移位次数
 */
int floor_log2(long n)
{
    int k = 0;

    while (n > 1) {
        n >>= 1;
        k++;
    }
    return k;
}

int main(void)
{
    int samples[] = {4, 8, 16, 32, 64, 128, 1000};
    int m = (int)(sizeof(samples) / sizeof(samples[0]));
    int k;

    printf("========== 第 1 题：while (i != 1) { i = i / 2; } ==========\n");
    printf("%8s %14s %14s\n", "n", "实测执行次数", "floor(log2 n)");
    for (k = 0; k < m; k++) {
        int n = samples[k];
        printf("%8d %14ld %14d\n", n, count_div2((long)n), floor_log2((long)n));
    }
    printf("结论：执行次数 = floor(log2 n)，数量级为 O(log2 n)，通常写作 O(log n)。\n\n");

    printf("========== 第 2 题：双重循环中语句 s 的执行次数 ==========\n");
    printf("%8s %14s %18s %8s\n", "n", "直接计数", "(n+3)(n-2)/2", "是否相等");
    for (k = 0; k < m; k++) {
        int n = samples[k];
        long a = count_s_bruteforce(n);
        long b = count_s_formula(n);
        printf("%8d %14ld %18ld %8s\n", n, a, b, (a == b) ? "是" : "否");
    }
    printf("结论：s 的执行次数 = (n+3)(n-2)/2 = (n^2 + n - 6)/2，数量级为 O(n^2)。\n");
    printf("      其中 n-2 为外层循环次数，n-i+1 为第 i 次外层循环对应的内层次数。\n");

    return 0;
}
