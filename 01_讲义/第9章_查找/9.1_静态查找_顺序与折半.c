/*
 * ============================================================================
 * 第9章 查找 —— 9.1 静态查找表：顺序查找 与 折半查找
 * 对应教材：9.1 静态查找表 / 9.2 有序表查找（折半查找）
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、查找是什么
 *    在含 n 个数据元素的集合中，找出“关键字等于给定值 key”的元素。
 *    静态查找：只查找、不增删。本文件覆盖“无序表”与“有序表”两类典型。
 *
 * 二、顺序查找（Sequential Search）
 *    做法：从第 n 个往前逐个比较，找到或越界为止。
 *    技巧【带哨兵 Sentinel】：把 key 放到 a[0]，可省去“i>=1”的边界判断，
 *        循环只需比较元素值，扫到 0 号必停。
 *    ASL（平均查找长度）= Σ Pi·Ci：等概率时 ASL = (n+1)/2，最坏 n+1（含哨兵一次）。
 *    特点：适用任何表（无序/有序均可），但效率最低。
 *
 * 三、折半查找（Binary Search，要求“有序 + 顺序存储”）
 *    设 low=1, high=n；取 mid=(low+high)/2：
 *        ST.elem[mid]==key → 找到；
 *        key<ST.elem[mid]  → high=mid-1（去前半）；
 *        key>ST.elem[mid]  → low=mid+1 （去后半）；
 *        至 low>high 失败。
 *    前提：ST.elem[1..n] 非递减有序；链表不可用（无法随机取 mid）。
 *    ASL≈log2(n+1)-1；判定树是“平衡二叉树”，高度 h=⌈log2(n+1)⌉=最坏比较次数。
 *
 * 四、ASL 与判定树（考试高频）
 *    ASL = 各层结点数·层号 之和 / n（等概率）。
 *    折半判定树：每个结点代表一次 mid 比较，树高即“最坏比较次数”。
 *    例：n=10 时 h=⌈log2(11)⌉=4，即最坏比较 4 次。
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
#define TRUE     1
#define FALSE    0
#define NMAX     100          /* 静态表最大容量 */
typedef int   Status;
typedef int   KeyType;       /* 关键字类型 */

/* 静态查找表（顺序存储，0 号单元作哨兵/备用） */
typedef struct {
    KeyType elem[NMAX + 1];   /* elem[1..length] 存数据，elem[0] 作哨兵 */
    int     length;
} SSTable;

/* ---------- 顺序查找（带哨兵） ----------
 * 参数：ST 静态表，key 待查关键字
 * 返回：找到返回位置 i(1..n)，未找到返回 0（停在哨兵处）
 */
int SeqSearch_Sentinel(SSTable ST, KeyType key)
{
    ST.elem[0] = key;                 /* 哨兵：放到 0 号位 */
    int i = ST.length;                /* 从表尾向前扫描 */
    while (ST.elem[i] != key)         /* 走到哨兵必停，免去 i>=1 判断 */
        i--;
    return i;                         /* i==0 表示未找到 */
}

/* ---------- 顺序查找（普通版，无哨兵，便于对照） ---------- */
int SeqSearch_Plain(SSTable ST, KeyType key)
{
    for (int i = ST.length; i >= 1; i--)
        if (ST.elem[i] == key) return i;
    return 0;
}

/* ---------- 折半查找 ----------
 * 前置：ST.elem[1..length] 非递减有序
 * 返回：找到返回 mid 位置，否则 0
 */
int BinarySearch(SSTable ST, KeyType key)
{
    int low = 1, high = ST.length, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (ST.elem[mid] == key)      return mid;       /* 命中 */
        else if (key < ST.elem[mid])  high = mid - 1;   /* 前半 */
        else                          low  = mid + 1;   /* 后半 */
    }
    return 0;                                        /* 失败 */
}

/* 打印表 */
void PrintTable(SSTable ST)
{
    for (int i = 1; i <= ST.length; i++) printf("%d ", ST.elem[i]);
    printf("\n");
}

/* ---------- 折半查找（带过程记录） ----------
 * 参数：ST 有序表；key 待查关键字；trace[] 依次记下每次比较的 mid 下标
 * 输出：*found = 1 表示命中、0 表示失败；返回值为比较次数
 */
static int BinarySearchCount(SSTable ST, KeyType key, int trace[], int *found)
{
    int low = 1, high = ST.length, mid, cnt = 0;
    *found = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        trace[cnt++] = mid;                 /* 这一格就是判定树上的一个结点 */
        if (ST.elem[mid] == key)      { *found = 1; return cnt; }
        else if (key < ST.elem[mid])  high = mid - 1;   /* 往左子树走 */
        else                          low  = mid + 1;   /* 往右子树走 */
    }
    return cnt;                             /* 走到空指针，失败 */
}

/* ---------- 不用 math.h 算 log2(x)：整数部分折半，小数部分逐位试乘 ---------- */
static double Log2(double x)
{
    int e = 0;
    while (x >= 2.0) { x /= 2.0; e++; }     /* 先把 x 归到 [1,2) */
    double frac = 0.0, base = 0.5;
    for (int k = 0; k < 20; k++) {
        x *= x;                             /* 平方一次 = 小数点后一位 */
        if (x >= 2.0) { x /= 2.0; frac += base; }
        base /= 2.0;
    }
    return e + frac;
}

/* ---------- 课堂例题：n=11 判定树的 c_i 与 ASL（第 113 页的表） ---------- */
void DemoJudgeTree11(void)
{
    SSTable ST;
    int t[] = {0, 5, 13, 19, 21, 37, 56, 64, 75, 80, 88, 92};
    int n = (int)(sizeof(t) / sizeof(t[0])) - 1;
    for (int i = 1; i <= n; i++) ST.elem[i] = t[i];
    ST.length = n;

    int trace[NMAX], c[NMAX + 1], found;
    int sum = 0, maxc = 0;

    printf("\n【课堂例题】n = %d 折半判定树的比较次数 c_i\n  查找表：", n);
    PrintTable(ST);

    printf("     i ");
    for (int i = 1; i <= n; i++) printf("%4d", i);
    printf("\n   c_i ");
    for (int i = 1; i <= n; i++) {
        c[i] = BinarySearchCount(ST, ST.elem[i], trace, &found);
        sum += c[i];
        if (c[i] > maxc) maxc = c[i];
        printf("%4d", c[i]);
    }
    printf("\n  Σc_i = %d，成功 ASL = %d/%d = %.2f\n", sum, sum, n, (double)sum / n);

    printf("  各关键字命中的比较下标序列：\n");
    for (int i = 1; i <= n; i++) {
        int cnt = BinarySearchCount(ST, ST.elem[i], trace, &found);
        printf("    查 %3d ：", ST.elem[i]);
        for (int k = 0; k < cnt; k++) printf(" %2d", trace[k]);
        printf("   （%d 次）\n", cnt);
    }

    int height = 0, tmp = 1;
    while (tmp < n + 1) { tmp *= 2; height++; }     /* h = ⌈log2(n+1)⌉ */
    printf("  判定树高 h = ⌈log2(n+1)⌉ = %d，与最大的 c_i = %d 一致\n", height, maxc);
    printf("  近似式 log2(n+1)-1 = %.2f，只是 n 较大时的估计，本题精确值是 %.2f\n",
           Log2(n + 1) - 1, (double)sum / n);
}

/* ---------- 幻灯片 25 两道选择题的验算 ---------- */
void DemoSlide25(void)
{
    SSTable R;
    int r[] = {0, 1, 3, 9, 12, 32, 41, 45, 62, 75, 77, 82, 95, 100};
    int m = (int)(sizeof(r) / sizeof(r[0])) - 1;
    for (int i = 1; i <= m; i++) R.elem[i] = r[i];
    R.length = m;

    int trace[NMAX], found, cnt;
    printf("\n【幻灯片 25 两道选择题验算】\n");
    printf("  第 2 题：R[1..13] 折半查 82\n    表：");
    PrintTable(R);
    cnt = BinarySearchCount(R, 82, trace, &found);
    printf("    比较的下标依次：");
    for (int k = 0; k < cnt; k++) printf("%d ", trace[k]);
    printf("⇒ 共 %d 次，%s，答案选 C\n", cnt, found ? "查找成功" : "查找失败");

    /* 第 3 题只要下标关系，令 A[i] = i 即可（A[8] 即关键字 8） */
    SSTable A;
    for (int i = 1; i <= 17; i++) A.elem[i] = i;
    A.length = 17;
    cnt = BinarySearchCount(A, A.elem[8], trace, &found);
    printf("  第 3 题：A[1..17] 折半查 A[8]（令 A[i]=i，即查关键字 8）\n");
    printf("    比较的下标依次：");
    for (int k = 0; k < cnt; k++) printf("%d ", trace[k]);
    printf("⇒ 共 %d 次，填空答 9,4,6,7,8\n", cnt);
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    /* ---- 无序表：顺序查找演示 ---- */
    SSTable ST;
    int a[] = {0, 5, 3, 8, 1, 9, 2, 7, 4, 6};   /* 下标0弃用 */
    int n = (int)(sizeof(a) / sizeof(a[0])) - 1;
    for (int i = 1; i <= n; i++) ST.elem[i] = a[i];
    ST.length = n;

    printf("【顺序查找】（无序表）：");
    PrintTable(ST);
    int key = 7;
    int pos = SeqSearch_Sentinel(ST, key);
    printf("  带哨兵查找 %d → 位置 %d %s\n", key, pos, pos ? "(找到)" : "(未找到)");
    pos = SeqSearch_Plain(ST, 10);
    printf("  普通查找 10  → 位置 %d %s\n", pos, pos ? "(找到)" : "(未找到)");

    /* ---- 有序表：折半查找演示 ---- */
    SSTable ST2;
    int b[] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 18};
    int m = (int)(sizeof(b) / sizeof(b[0])) - 1;
    for (int i = 1; i <= m; i++) ST2.elem[i] = b[i];
    ST2.length = m;

    printf("\n【折半查找】（有序表）：");
    PrintTable(ST2);
    key = 12;
    pos = BinarySearch(ST2, key);
    printf("  折半查找 %d → 位置 %d %s\n", key, pos, pos ? "(找到)" : "(未找到)");
    pos = BinarySearch(ST2, 13);
    printf("  折半查找 13 → 位置 %d %s\n", pos, pos ? "(找到)" : "(未找到)");

    /* ---- ASL 与判定树高度 ---- */
    printf("\n【ASL 与判定树】\n");
    printf("  顺序查找(等概率) ASL = (n+1)/2 = %.1f （n=%d，含哨兵比较）\n",
           (double)(n + 1) / 2, n);
    int height = 0, tmp = 1;
    while (tmp < m + 1) { tmp *= 2; height++; }    /* h=⌈log2(n+1)⌉ */
    printf("  折半查找 判定树高度 h = ⌈log2(n+1)⌉ = %d （n=%d，最坏比较 %d 次）\n",
           height, m, height);

    DemoJudgeTree11();       /* 课堂例题：n=11 的 c_i 表与 ASL */
    DemoSlide25();           /* 幻灯片 25 两道选择题验算 */

    return 0;
}
