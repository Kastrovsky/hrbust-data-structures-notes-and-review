/*
 * ============================================================================
 * 第10章 内部排序 —— 10.2 交换排序：冒泡排序 与 快速排序
 * 对应教材：10.3 交换排序 / 10.3.1 起泡排序 / 10.3.2 快速排序
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、交换排序思想
 *    通过“两两比较并交换逆序对”，把关键字较小的元素逐步交换到前面。
 *
 * 二、冒泡排序（Bubble Sort，起泡）
 *    自底向上（或自顶向下）相邻比较：若 R[j]>R[j+1] 则交换，每趟把“当前最大”沉底。
 *    优化：设 flag，若某趟“一次都没交换”说明已有序，提前结束。
 *    时间：最好(已序,flag优化) O(n)，最坏/平均 O(n^2)。空间 O(1)。【稳定】。
 *
 * 三、快速排序（Quick Sort，应用最广）
 *    选一个“基准 pivot”（本文件取首元素），Partition 一趟划分，使 pivot 左边都
 *    比它小、右边都比它大；再对左右子区间递归。分治思想。
 *    时间：平均 O(n log2 n)，最坏(已序且首为基准) O(n^2)；空间 O(log2 n)（递归栈）。
 *    【不稳定】（划分时跳跃交换会打乱相等元素相对次序）。
 *
 * 四、稳定性标注（考试常考）
 *    冒泡 = 稳定；快排 = 不稳定。快排是“平均最快”的比较排序之一。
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

/* ---------- 冒泡排序（带 flag 优化） ----------
 * 使 R[1..n] 非递减有序。
 */
void BubbleSort(int R[], int n)
{
    for (int i = 1; i <= n - 1; i++) {
        int flag = OK;                          /* 本趟是否发生交换 */
        for (int j = 1; j <= n - i; j++) {
            if (R[j] > R[j + 1]) {
                int t = R[j]; R[j] = R[j + 1]; R[j + 1] = t;
                flag = ERROR;
            }
        }
        printf("    第 %d 趟后：", i);
        for (int k = 1; k <= n; k++) printf("%d ", R[k]);
        printf(flag ? "(已有序，提前结束)\n" : "\n");
        if (flag) break;                        /* 无交换则已有序 */
    }
}

/* ---------- 快速排序：一趟划分 ----------
 * 取 low 为 pivot，返回其最终位置。
 */
int Partition(int R[], int low, int high)
{
    int pivot = R[low];
    while (low < high) {
        while (low < high && R[high] >= pivot) high--;   /* 右端找小的 */
        R[low] = R[high];
        while (low < high && R[low]  <= pivot) low++;    /* 左端找大的 */
        R[high] = R[low];
    }
    R[low] = pivot;                                    /* pivot 归位 */
    return low;
}

/* ---------- 递归快速排序 ---------- */
void QSort(int R[], int low, int high)
{
    if (low < high) {
        int pivotloc = Partition(R, low, high);
        QSort(R, low, pivotloc - 1);
        QSort(R, pivotloc + 1, high);
    }
}

/* ---------- 对外接口 ---------- */
void QuickSort(int R[], int n) { QSort(R, 1, n); }

/* ---------- 打印（1 基） ---------- */
void PrintArr(int R[], int n)
{
    for (int i = 1; i <= n; i++) printf("%d ", R[i]);
    printf("\n");
}

/* ---------- 2026-12-01 课堂投影：快排一趟划分（首元素 52 为枢轴） ---------- */
void DemoPartitionClass(void)
{
    int R[NMAX + 1] = {0, 52, 49, 80, 36, 14, 58, 61, 97, 23, 75};
    int n = 10, low = 1, high = n, pivot = R[low];

    printf("\n【课件 10.3】快排一趟划分：52 49 80 36 14 58 61 97 23 75\n");
    printf("  初始     : ");
    PrintArr(R, n);
    printf("             pivot=52，low=%d，high=%d\n", low, high);
    while (low < high) {
        while (low < high && R[high] >= pivot) high--;
        R[low] = R[high];
        printf("  high填坑 : ");
        PrintArr(R, n);
        printf("             low=%d，high=%d\n", low, high);
        while (low < high && R[low] <= pivot) low++;
        R[high] = R[low];
        printf("  low填坑  : ");
        PrintArr(R, n);
        printf("             low=%d，high=%d\n", low, high);
    }
    R[low] = pivot;
    printf("  枢轴归位 : ");
    PrintArr(R, n);
    printf("             low=high=%d（52 最终位置）\n", low);
}

/* ---------- 2026-12-01 课堂投影·思考题：每一趟（每次划分）的状态 ---------- */
static void QTrace(int R[], int n, int low, int high, int *pass)
{
    if (low >= high) return;
    int pivot = R[low];
    int p = Partition(R, low, high);
    (*pass)++;
    printf("  第%d趟[%d..%d] 枢轴 %2d : ", *pass, low, high, pivot);
    PrintArr(R, n);
    QTrace(R, n, low, p - 1, pass);
    QTrace(R, n, p + 1, high, pass);
}

void DemoQuickClass(void)
{
    int R[NMAX + 1] = {0, 54, 38, 96, 23, 15, 72, 60, 45, 83};
    int n = 9, pass = 0;

    printf("\n【课件 10.3·思考题】54 38 96 23 15 72 60 45 83 各趟状态\n");
    printf("  初始         : ");
    PrintArr(R, n);
    QTrace(R, n, 1, n, &pass);
    printf("  完成（全序） : ");
    PrintArr(R, n);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    int a1[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    int n = 10;
    printf("【冒泡排序】原始：");
    PrintArr(a1, n);
    BubbleSort(a1, n);
    printf("  结果（稳定）：");
    PrintArr(a1, n);
    printf("  时间 O(n^2)，空间 O(1)，稳定。\n\n");

    int a2[NMAX + 1] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    printf("【快速排序】原始：");
    PrintArr(a2, n);
    QuickSort(a2, n);
    printf("  结果（不稳定，平均 O(nlogn)）：");
    PrintArr(a2, n);

    DemoPartitionClass();  /* 2026-12-01 课堂投影例题 */
    DemoQuickClass();      /* 2026-12-01 课堂投影·思考题 */

    return 0;
}
