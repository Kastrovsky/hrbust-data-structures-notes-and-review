/*
 * ============================================================================
 * 第10章 内部排序 —— 10.4 归并排序 与 基数排序
 * 对应教材：10.5 归并排序 / 10.6 基数排序
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、归并排序（Merge Sort）
 *    把两个“已有序”的子序列合并成一个有序序列（Merge）。自顶向下“分治”：
 *    把序列二分，各自递归排序，再合并；或自底向上两两合并。
 *    本文件采用“递归（自顶向下）”实现，用辅助数组 TR 暂存。
 *    时间：无论好坏 O(n log2 n)（每趟合并 O(n)，共 log n 层）。空间 O(n)（辅助数组+栈）。
 *    【稳定】（Merge 时相等元素取前者，保持相对序）。适合“外部排序”与大规模数据。
 *
 * 二、基数排序（Radix Sort，多关键字排序）
 *    按“关键字各位”依次分配收集，无需比较关键字大小，属“分配-收集”类。
 *    本文件用 LSD（最低位优先）：先排个位、再十位、再百位……（位数低→高）。
 *    用计数排序思路按某一位“分配”到 0~9 十个桶，“收集”回到数组，逐位重复。
 *    时间：O(d·(n+r))，d=位数，r=基数(10)；空间 O(n+r)。【稳定】。适合整数/字符串定长。
 *
 * 三、稳定性标注（考试常考）
 *    归并 = 稳定；基数 = 稳定。二者都是“比较/分配型稳定排序”的代表。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


#define OK       1
#define ERROR    0
#define NMAX     100
typedef int   Status;

/* ===================== 归并排序 ===================== */

/* 合并 R[low..mid] 与 R[mid+1..high] 到 TR1 */
void Merge(int R[], int TR1[], int low, int mid, int high)
{
    int i = low, j = mid + 1, k = low;
    while (i <= mid && j <= high) {
        if (R[i] <= R[j]) TR1[k++] = R[i++];   /* <= 保证稳定 */
        else              TR1[k++] = R[j++];
    }
    while (i <= mid) TR1[k++] = R[i++];
    while (j <= high) TR1[k++] = R[j++];
}

/* 递归归并（自顶向下） */
void MSort(int R[], int TR[], int low, int high)
{
    int mid;
    int *TR2 = (int *)malloc((high - low + 2) * sizeof(int));
    if (low == high) TR[low] = R[low];
    else {
        mid = (low + high) / 2;
        MSort(R, TR2, low, mid);
        MSort(R, TR2, mid + 1, high);
        Merge(TR2, TR, low, mid, high);
    }
    free(TR2);
}

/* 对外接口 */
void MergeSort(int R[], int n)
{
    int *TR = (int *)malloc((n + 1) * sizeof(int));
    MSort(R, TR, 1, n);
    for (int i = 1; i <= n; i++) R[i] = TR[i];
    free(TR);
}

/* ===================== 基数排序（LSD，十进制） ===================== */

/* 取 key 第 d 位（d=0 个位，1 十位，2 百位...） */
int GetDigit(int key, int d) { int p = 1; while (d-- > 0) p *= 10; return (key / p) % 10; }

/* 基数排序：对 R[1..n] 排序，maxd 为最大位数 */
void RadixSort(int R[], int n, int maxd)
{
    int *output = (int *)malloc((n + 1) * sizeof(int));
    for (int d = 0; d < maxd; d++) {                 /* 每位做一次分配-收集 */
        int count[10] = {0};
        for (int i = 1; i <= n; i++) count[GetDigit(R[i], d)]++;
        for (int b = 1; b < 10; b++) count[b] += count[b - 1];  /* 前缀和→落位 */
        for (int i = n; i >= 1; i--) {               /* 逆序收集，保持同桶内稳定 */
            int dig = GetDigit(R[i], d);
            output[count[dig]--] = R[i];
        }
        for (int i = 1; i <= n; i++) R[i] = output[i];   /* 写回 */
        printf("    第 %d 位（%s）后：", d + 1,
               d == 0 ? "个位" : (d == 1 ? "十位" : "百位"));
        for (int i = 1; i <= n; i++) printf("%d ", R[i]);
        printf("\n");
    }
    free(output);
}

/* ---------- 打印（1 基） ---------- */
void PrintArr(int R[], int n)
{
    for (int i = 1; i <= n; i++) printf("%d ", R[i]);
    printf("\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    /* 归并排序演示 */
    int a1[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    int n1 = 10;
    printf("【归并排序】原始：");
    PrintArr(a1, n1);
    MergeSort(a1, n1);
    printf("  结果（稳定）：");
    PrintArr(a1, n1);
    printf("  时间 O(nlogn)，空间 O(n)，稳定。\n\n");

    /* 基数排序演示（严书示例数据） */
    int a2[NMAX + 1] = {0, 278, 109, 63, 930, 589, 184, 505, 269, 8, 83};
    int n2 = 10;
    printf("【基数排序(LSD)】原始：");
    PrintArr(a2, n2);
    RadixSort(a2, n2, 3);                            /* 最大位数 3（930 等） */
    printf("  结果（稳定）：");
    PrintArr(a2, n2);
    printf("  时间 O(d(n+r))，空间 O(n+r)，稳定。\n");

    return 0;
}
