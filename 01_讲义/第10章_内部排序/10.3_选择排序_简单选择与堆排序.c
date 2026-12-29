/*
 * ============================================================================
 * 第10章 内部排序 —— 10.3 选择排序：简单选择排序 与 堆排序
 * 对应教材：10.4 选择排序 / 10.4.1 简单选择排序 / 10.4.2 树形选择排序 / 10.4.3 堆排序
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、选择排序思想
 *    每一趟从“待排序列”中选关键字最小（或最大）的元素，放到已排序列末尾。
 *
 * 二、简单选择排序（Simple Selection Sort）
 *    第 i 趟在 R[i..n] 中找最小值下标 k，若 k≠i 则交换 R[i] 与 R[k]。
 *    时间：不论好坏均 O(n^2)（每趟都需扫 n-i+1 次比较）。空间 O(1)。
 *    【不稳定】（如 2a 2b 3，选最小可能跨过相等元素改变相对序）。
 *
 * 三、堆排序（Heap Sort）—— 重点
 *    堆：R[i] ≥ R[2i] 且 R[i] ≥ R[2i+1] 的“大根堆”（本文件采用）；小根堆反之。
 *    步骤：① 自底向上对 R[1..n] 调 HeapAdjust 建成大根堆；② 堆顶(最大)与 R[n] 交换，
 *          再对 R[1..n-1] 筛选（sift-down），如此反复，得到递增序列。
 *    HeapAdjust（筛选）：把以 s 为根的子树调整为堆，rc 暂存根值，孩子中取大者上移。
 *    时间：建堆 O(n) + n 次筛选 O(log n) → 总 O(n log2 n)。空间 O(1)。【不稳定】。
 *
 * 四、稳定性标注（考试常考）
 *    简单选择 = 不稳定；堆排序 = 不稳定。若要求“稳定”则选归并/插入/冒泡。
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
#define NMAX     100
typedef int   Status;

/* ---------- 简单选择排序 ---------- */
void SelectSort(int R[], int n)
{
    for (int i = 1; i <= n - 1; i++) {
        int k = i;                              /* k 记最小元素下标 */
        for (int j = i + 1; j <= n; j++)
            if (R[j] < R[k]) k = j;
        if (k != i) { int t = R[i]; R[i] = R[k]; R[k] = t; }
    }
}

/* ---------- 堆筛选（大根堆）：将以 s 为根、长度为 m 的子树调整为堆 ---------- */
void HeapAdjust(int R[], int s, int m)
{
    int rc = R[s];                             /* 暂存根值（相当于哨兵 R[0]） */
    for (int j = 2 * s; j <= m; j = 2 * j) {
        if (j < m && R[j] < R[j + 1]) j++;     /* 取“较大孩子” */
        if (rc >= R[j]) break;                 /* 根已够大，结束 */
        R[s] = R[j];                           /* 大孩子上移 */
        s = j;                                 /* 继续向下筛 */
    }
    R[s] = rc;                                 /* 根值落位 */
}

/* ---------- 堆排序（建大根堆 + 反复选顶） ---------- */
void HeapSort(int R[], int n)
{
    for (int i = n / 2; i >= 1; i--)           /* 自底向上建大根堆 */
        HeapAdjust(R, i, n);
    printf("    建大根堆后：");
    for (int i = 1; i <= n; i++) printf("%d ", R[i]);
    printf("\n");

    for (int i = n; i > 1; i--) {
        int t = R[1]; R[1] = R[i]; R[i] = t;   /* 堆顶(最大)换到末尾 */
        HeapAdjust(R, 1, i - 1);               /* 对剩余 i-1 个重新筛 */
    }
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
    int a1[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    int n = 10;
    printf("【简单选择排序】原始：");
    PrintArr(a1, n);
    SelectSort(a1, n);
    printf("  结果（不稳定）：");
    PrintArr(a1, n);
    printf("  时间 O(n^2)，空间 O(1)，不稳定。\n\n");

    int a2[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    printf("【堆排序】原始：");
    PrintArr(a2, n);
    HeapSort(a2, n);
    printf("  结果（不稳定，时间 O(nlogn)）：");
    PrintArr(a2, n);

    return 0;
}
