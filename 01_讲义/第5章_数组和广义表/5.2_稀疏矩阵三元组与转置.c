/*
 * ============================================================================
 * 第5章 数组和广义表 —— 5.2 稀疏矩阵三元组顺序表与转置
 * 对应教材：5.3.2 稀疏矩阵的压缩存储 / 算法 5.1 一般转置 / 算法 5.2 快速转置
 * ============================================================================
 *
 * 【知识点讲解】
 *
 * ───────────────── 一、什么是稀疏矩阵 ─────────────────
 *  非零元个数远小于总元素数、且分布无规律的矩阵。若用二维数组存会浪费大量空间，
 *  故只记录“非零元”的三元组 (行号, 列号, 值)。
 *
 * ───────────────── 二、三元组顺序表 TSMatrix ─────────────────
 *  用一个“顺序表”存放所有非零元的三元组，外加矩阵的 行数mu、列数nu、非零元数tu。
 *    typedef struct { int row, col, value; } Triple;   // 单个非零元
 *    typedef struct { Triple data[MAX]; int mu, nu, tu; } TSMatrix;
 *  约定：data 按下标 1..tu 存放（教材习惯，data[0] 闲置或作哨兵），
 *        且三元组按“行优先、行内按列”有序排列，便于转置与后续运算。
 *
 * ───────────────── 三、一般转置（算法 5.1，O(nu*tu)） ─────────────────
 *  朴素思路：扫描原矩阵列号 col 从 1 到 nu，每固定一个列号，从头到尾扫原 data，
 *  凡是 data[k].col == 当前列号的，就把 (col->行, row->列, value) 依次写入转置结果。
 *  因为每个目标行（原列）都要扫一遍原表，时间 = nu * tu。
 *  适合 tu 较小；tu≈mu*nu 时退化成 O(mu*nu^2) 反而更慢，故仅“真稀疏”才划算。
 *
 * ───────────────── 四、快速转置（算法 5.2，O(nu+tu)） ─────────────────
 *  核心：预先统计“每一列有几个非零元”num[col]，再求“每一列首个非零元在
 *  转置表中应放的位置”cpot[col]：
 *      num[col] = 原矩阵第 col 列的非零元个数；
 *      cpot[1] = 1;
 *      cpot[col] = cpot[col-1] + num[col-1];   // 列 col 的起始写入位置
 *  之后只扫原 data 一遍：对三元组 (i,j,v)，其转置后落在转置表的 cpot[j] 处，
 *  写入后 cpot[j]++ 指向下一个同列元素。一趟扫描完成，O(mu+nu+tu)。
 *
 * ───────────────── 五、复杂度与适用 ─────────────────
 *  一般转置 O(nu*tu)；快速转置 O(nu+tu)（需 O(nu) 额外空间存 num/cpot）。
 *  二者空间均为 O(tu)，都要求三元组按行优先有序。快速转置在“列数/非零元较多”时
 *  明显更快，是考试重点（常考 num/cpot 的推演与填空）。
 * ============================================================================
 */

#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 宏与类型 ---------- */
#define OK     1
#define ERROR  0
#define MAXSIZE 100            /* 非零元三元组的最大个数 */
typedef int   Status;

/* 三元组：第 row 行、第 col 列、值为 value */
typedef struct
{
    int row;     /* 行号（从 1 开始计数，与教材一致） */
    int col;     /* 列号 */
    int value;   /* 非零元素值 */
} Triple;

/* 三元组顺序表 */
typedef struct
{
    Triple data[MAXSIZE + 1];  /* data[0] 闲置，有效从 data[1] 起 */
    int mu;     /* 行数 */
    int nu;     /* 列数 */
    int tu;     /* 非零元个数 */
} TSMatrix;

/* ---------- 辅助：按行优先顺序打印三元组表 ---------- */
void PrintTSMatrix(TSMatrix M, const char *name)
{
    printf("%s（%d 行 %d 列，%d 个非零元）：\n", name, M.mu, M.nu, M.tu);
    for (int k = 1; k <= M.tu; k++)
        printf("  (%d, %d, %d)\n", M.data[k].row, M.data[k].col, M.data[k].value);
}

/* 由硬编码的小矩阵构造三元组表（按行优先录入，保证有序） */
void BuildTSMatrix(TSMatrix *M)
{
    /* 示例稀疏矩阵 M (3 行 4 列)：
     *   1  0  0  2
     *   0  0  3  0
     *   4  0  5  0
     * 非零元： (1,1,1)(1,4,2)(2,3,3)(3,1,4)(3,3,5)
     */
    M->mu = 3; M->nu = 4; M->tu = 5;
    M->data[1].row = 1; M->data[1].col = 1; M->data[1].value = 1;
    M->data[2].row = 1; M->data[2].col = 4; M->data[2].value = 2;
    M->data[3].row = 2; M->data[3].col = 3; M->data[3].value = 3;
    M->data[4].row = 3; M->data[4].col = 1; M->data[4].value = 4;
    M->data[5].row = 3; M->data[5].col = 3; M->data[5].value = 5;
}

/* ---------- 算法 5.1：一般转置 ---------- */
/* 将 M 转置存入 T：M 的 (i,j,v) -> T 的 (j,i,v)，按 T 行优先（即 M 列优先）输出 */
Status TransposeSMatrix(TSMatrix M, TSMatrix *T)
{
    T->mu = M.nu; T->nu = M.mu; T->tu = M.tu;   /* 行列互换 */
    if (T->tu == 0) return ERROR;

    int q = 1;   /* 转置表当前写入位置 */
    /* 外层按“原列号 col”从小到大（即转置后的行号） */
    for (int col = 1; col <= M.nu; col++) {
        /* 内层扫描原表所有非零元，挑出 col 列的 */
        for (int p = 1; p <= M.tu; p++) {
            if (M.data[p].col == col) {
                T->data[q].row = M.data[p].col;   /* 新行 = 原列 */
                T->data[q].col = M.data[p].row;   /* 新列 = 原行 */
                T->data[q].value = M.data[p].value;
                q++;
            }
        }
    }
    return OK;
}

/* ---------- 算法 5.2：快速转置 ---------- */
Status FastTransposeSMatrix(TSMatrix M, TSMatrix *T)
{
    T->mu = M.nu; T->nu = M.mu; T->tu = M.tu;
    if (T->tu == 0) return ERROR;

    int num[MAXSIZE + 1];   /* num[col]：原矩阵第 col 列的非零元个数 */
    int cpot[MAXSIZE + 1];  /* cpot[col]：第 col 列首个非零元在 T 中的起始位置 */

    /* 1) 统计每列非零元个数 */
    for (int col = 1; col <= M.nu; col++) num[col] = 0;
    for (int k = 1; k <= M.tu; k++) num[M.data[k].col]++;

    /* 2) 计算每列在 T 中的起始位置：cpot[1]=1，cpot[col]=cpot[col-1]+num[col-1] */
    cpot[1] = 1;
    for (int col = 2; col <= M.nu; col++)
        cpot[col] = cpot[col - 1] + num[col - 1];

    /* 3) 一趟扫描原表，按列定位写入 T */
    for (int p = 1; p <= M.tu; p++) {
        int col = M.data[p].col;
        int q = cpot[col];          /* 本元素在 T 中应放的位置 */
        T->data[q].row = M.data[p].col;
        T->data[q].col = M.data[p].row;
        T->data[q].value = M.data[p].value;
        cpot[col]++;                /* 同列下一个元素位置后移 */
    }
    return OK;
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    TSMatrix M, T1, T2;
    BuildTSMatrix(&M);

    printf("===== 原始稀疏矩阵 M =====\n");
    PrintTSMatrix(M, "M");

    printf("\n===== 一般转置（算法 5.1）=====\n");
    TransposeSMatrix(M, &T1);
    PrintTSMatrix(T1, "T1(一般转置)");

    printf("\n===== 快速转置（算法 5.2）=====\n");
    FastTransposeSMatrix(M, &T2);
    PrintTSMatrix(T2, "T2(快速转置)");

    /* 校验：两种转置结果应一致 */
    int same = 1;
    if (T1.tu != T2.tu) same = 0;
    else for (int k = 1; k <= T1.tu; k++)
        if (T1.data[k].row != T2.data[k].row ||
            T1.data[k].col != T2.data[k].col ||
            T1.data[k].value != T2.data[k].value) { same = 0; break; }
    printf("\n两种转置结果一致：%s\n", same ? "是" : "否（异常！）");

    return 0;
}
