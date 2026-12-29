/*
 * ============================================================================
 * 第10章 内部排序 —— 10.1 插入排序：直接插入排序 与 希尔排序
 * 对应教材：10.2 插入排序 / 10.2.1 直接插入排序 / 10.2.2 希尔排序
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、插入排序思想
 *    把元素逐个“插入”到已排好序的子序列中，使子序列保持有序。如同理扑克牌。
 *
 * 二、直接插入排序（Straight Insertion Sort）
 *    设 R[1..i-1] 已有序，取 R[i] 为“哨兵”R[0]，从后向前比，遇更小则后移，
 *    最后把哨兵放入空位。哨兵既存待插值，又免去“j>=1”的边界判断。
 *    时间：最好(已序) O(n)，最坏(逆序) O(n^2)，平均 O(n^2)。
 *    空间：O(1)。【稳定】。适用于“基本有序 / 规模小”的数据。
 *
 * 三、希尔排序（Shell Sort，缩小增量排序）
 *    取递减增量序列 dk（本文件 dk=n/2, n/4, ..., 1），对每个 dk 做“间隔插入排序”。
 *    增量大时元素大跨度移动，快速让整体接近有序；增量缩到 1 时退化为直接插入，
 *    但此时已基本有序，移动很少。
 *    时间：依赖增量序列，本序列约 O(n^2)（较优序列可达 O(n^1.3)）。
 *    空间：O(1)。【不稳定】（相同关键字可能分到不同 dk 组被移动）。
 *
 * 四、稳定性标注（考试常考）
 *    直接插入 = 稳定；希尔 = 不稳定。
 * ============================================================================
 */

#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define OK       1
#define ERROR    0
#define NMAX     100          /* 数组最大容量 */
typedef int   Status;

/* ---------- 直接插入排序（哨兵 a[0] 存待插元素） ----------
 * R[1..n] 为待排序列；本函数使 R[1..n] 非递减有序。
 */
void InsertSort(int R[], int n)
{
    for (int i = 2; i <= n; i++) {
        if (R[i] < R[i - 1]) {                 /* 需插入 */
            R[0] = R[i];                       /* 哨兵 */
            int j = i - 1;
            do {
                R[j + 1] = R[j];               /* 后移 */
                j--;
            } while (R[0] < R[j]);             /* 直到找到插入位置 */
            R[j + 1] = R[0];                   /* 放入 */
        }
    }
}

/* ---------- 一趟希尔插入（增量 dk） ---------- */
void ShellInsert(int R[], int dk, int n)
{
    for (int i = dk + 1; i <= n; i++) {
        if (R[i] < R[i - dk]) {                /* 间隔 dk 的插入 */
            R[0] = R[i];
            int j;
            for (j = i - dk; j > 0 && R[0] < R[j]; j -= dk)
                R[j + dk] = R[j];
            R[j + dk] = R[0];
        }
    }
}

/* ---------- 希尔排序（增量 n/2, n/4, ... ,1） ---------- */
void ShellSort(int R[], int n)
{
    for (int dk = n / 2; dk >= 1; dk /= 2) {
        ShellInsert(R, dk, n);
        printf("    dk=%d 后：", dk);
        for (int i = 1; i <= n; i++) printf("%d ", R[i]);
        printf("\n");
    }
}

/* ---------- 打印（1 基） ---------- */
void PrintArr(int R[], int n)
{
    for (int i = 1; i <= n; i++) printf("%d ", R[i]);
    printf("\n");
}

/* ---------- 2026-12-01 课堂投影：希尔排序 n=11，增量 5,3,1 ----------
 * 课件例题：16 25 12 30 47 11 23 36 9 18 31，d 取小于 n 的奇素数
 */
void DemoShellClass(void)
{
    int R[NMAX + 1] = {0, 16, 25, 12, 30, 47, 11, 23, 36, 9, 18, 31};
    int before[NMAX + 1];
    int n = 11, gaps[3] = {5, 3, 1};

    printf("\n【课件 10.2】希尔排序：n=11，d 取小于 n 的奇素数 → 5,3,1\n");
    printf("  初始  : ");
    PrintArr(R, n);
    for (int g = 0; g < 3; g++) {
        int d = gaps[g];
        for (int i = 0; i <= n; i++) before[i] = R[i];
        ShellInsert(R, d, n);
        printf("  d=%d 后: ", d);
        PrintArr(R, n);
        for (int s = 1; s <= d; s++) {
            printf("    组%d：", s);
            for (int i = s; i <= n; i += d) printf("%d ", before[i]);
            printf("→ ");
            for (int i = s; i <= n; i += d) printf("%d ", R[i]);
            printf("\n");
        }
    }
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    int a1[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};  /* 严书示例 */
    int n = 10;
    printf("【直接插入排序】原始：");
    PrintArr(a1, n);
    InsertSort(a1, n);
    printf("  排序后（稳定）：");
    PrintArr(a1, n);
    printf("  时间 O(n^2)，空间 O(1)，稳定。\n\n");

    int a2[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    printf("【希尔排序】原始：");
    PrintArr(a2, n);
    ShellSort(a2, n);
    printf("  时间约 O(n^2)（本增量序列），空间 O(1)，不稳定。\n");

    DemoShellClass();      /* 2026-12-01 课堂投影例题 */

    return 0;
}
