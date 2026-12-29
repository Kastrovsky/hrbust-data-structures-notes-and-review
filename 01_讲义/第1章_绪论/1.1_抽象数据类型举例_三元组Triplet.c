/*
 * ============================================================================
 * 第1章 绪论 —— 抽象数据类型(ADT)举例：三元组 Triplet
 * 对应教材：严蔚敏《数据结构(C语言版)》 第1章 1.3 抽象数据类型
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、什么是抽象数据类型(ADT)
 *    ADT = 数据对象 + 数据关系 + 基本操作集。它只规定“能做什么”(操作名、
 *    输入/输出、前置/后置条件)，不规定“怎么做”(具体存储结构与算法)。
 *    这是“数据结构”的核心思想：把“数据”和“对数据的操作”绑定封装。
 *
 * 二、严书的三元组 Triplet 定义
 *    数据对象 D = {e1, e2, e3 | ei ∈ ElemSet}
 *    数据关系 R1 = {<e1,e2>, <e2,e3>}   (三个元素有序)
 *    基本操作(12个)：构造/销毁/取第i个/改第i个/判升序/判降序/取最大/取最小
 *
 * 三、本文件实现说明
 *    用“动态分配的 3 个连续 ElemType 空间”表示三元组：Triplet 即 ElemType*。
 *    严书原版算法使用 C++ 引用 & 作为参数(如 Status InitTriplet(Triplet &T,...))，
 *    这里全部改为纯 C 指针(Triplet *T)，保证 gcc 可直接编译运行。
 *
 * 四、复杂度
 *    Get/Put/Max/Min/IsAscending/IsDescending 均只访问固定 3 个元素，时间 O(1)。
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* ---------- 状态码与类型定义（与教材一致） ---------- */
#define OK       1
#define ERROR    0
#define TRUE     1
#define FALSE    0
#define OVERFLOW -1
typedef int   Status;    /* 函数返回状态类型 */
typedef int   ElemType;  /* 元素类型，本例取 int */

/* 三元组：指向 3 个连续 ElemType 的指针 */
typedef ElemType *Triplet;

/* ---------- 基本操作函数声明 ---------- */
Status InitTriplet(Triplet *T, ElemType v1, ElemType v2, ElemType v3);
Status DestroyTriplet(Triplet *T);
Status Get(Triplet T, int i, ElemType *e);
Status Put(Triplet T, int i, ElemType e);
Status IsAscending(Triplet T);
Status IsDescending(Triplet T);
Status Max(Triplet T, ElemType *e);
Status Min(Triplet T, ElemType *e);

/* ===================== 函数实现 ===================== */

/* 构造三元组 T，依次存入 v1, v2, v3 */
Status InitTriplet(Triplet *T, ElemType v1, ElemType v2, ElemType v3)
{
    *T = (ElemType *)malloc(3 * sizeof(ElemType));  /* 分配 3 个元素空间 */
    if (*T == NULL) exit(OVERFLOW);                 /* 分配失败则退出 */
    (*T)[0] = v1; (*T)[1] = v2; (*T)[2] = v3;       /* 下标 0/1/2 存三个分量 */
    return OK;
}

/* 销毁三元组 T，释放堆空间（防止内存泄漏） */
Status DestroyTriplet(Triplet *T)
{
    free(*T);
    *T = NULL;   /* 置空，避免野指针 */
    return OK;
}

/* 取第 i 个(1..3)元素，存入 *e 带回 */
Status Get(Triplet T, int i, ElemType *e)
{
    if (i < 1 || i > 3) return ERROR;  /* 位置不合法 */
    *e = T[i - 1];
    return OK;
}

/* 将第 i 个(1..3)元素改为 e */
Status Put(Triplet T, int i, ElemType e)
{
    if (i < 1 || i > 3) return ERROR;
    T[i - 1] = e;
    return OK;
}

/* 判升序：e1<=e2<=e3 返回 TRUE，否则 FALSE */
Status IsAscending(Triplet T)
{
    return (T[0] <= T[1] && T[1] <= T[2]) ? TRUE : FALSE;
}

/* 判降序：e1>=e2>=e3 返回 TRUE，否则 FALSE */
Status IsDescending(Triplet T)
{
    return (T[0] >= T[1] && T[1] >= T[2]) ? TRUE : FALSE;
}

/* 取三个分量的最大值，存入 *e */
Status Max(Triplet T, ElemType *e)
{
    *e = (T[0] >= T[1]) ? ((T[0] >= T[2]) ? T[0] : T[2])
                        : ((T[1] >= T[2]) ? T[1] : T[2]);
    return OK;
}

/* 取三个分量的最小值，存入 *e */
Status Min(Triplet T, ElemType *e)
{
    *e = (T[0] <= T[1]) ? ((T[0] <= T[2]) ? T[0] : T[2])
                        : ((T[1] <= T[2]) ? T[1] : T[2]);
    return OK;
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    Triplet T;
    ElemType x;

    InitTriplet(&T, 12, 8, 20);                  /* 构造三元组 (12,8,20) */
    printf("三元组元素：%d %d %d\n", T[0], T[1], T[2]);

    Get(T, 2, &x);
    printf("取第 2 个元素 = %d\n", x);

    Put(T, 2, 15);
    printf("修改第 2 个元素为 15 后：%d %d %d\n", T[0], T[1], T[2]);

    printf("是否升序：%s\n", IsAscending(T)  ? "是" : "否");
    printf("是否降序：%s\n", IsDescending(T) ? "是" : "否");

    Max(T, &x); printf("最大值 = %d\n", x);
    Min(T, &x); printf("最小值 = %d\n", x);

    DestroyTriplet(&T);   /* 释放内存 */
    return 0;
}
