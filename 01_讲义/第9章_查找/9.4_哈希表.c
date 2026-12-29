/*
 * ============================================================================
 * 第9章 查找 —— 9.4 哈希表（Hash Table）：构造 + 冲突处理
 * 对应教材：9.4 哈希表（Hash Table）/ 9.4.1 哈希函数构造 / 9.4.2 处理冲突
 * ============================================================================
 *
 * 【知识点讲解】
 * 一、哈希查找思想
 *    构造哈希函数 H(key) → 直接算出“关键字 key 的存储地址”，理想情况下 O(1) 查找。
 *    冲突：不同 key 算出相同地址（H(key1)==H(key2)），不可避免，必须“处理冲突”。
 *
 * 二、哈希函数：除留余数法（本文件采用）
 *    H(key) = key % p，p 取“不大于表长 m 的质数”（减小聚集）。本文件取 p=m=13。
 *
 * 三、冲突处理方法：线性探测法（开放定址法）
 *    公式：Hi = (H(key) + di) % m，di = 0,1,2,...,m-1（逐个向后探测空位）。
 *    优点：实现简单；缺点：易产生“聚集（堆积）”。
 *    （备选：链地址法——把同义词的冲突结点挂成单链表，无聚集，见文件末尾注释。）
 *
 * 四、性能
 *    装填因子 α = 表中记录数 / 表长。α 越小冲突越少；平均查找长度随 α 增大而增。
 *    演示函数会打印“每次插入的探测路径”，直观展示冲突与聚集过程。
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
#define TRUE     1
#define FALSE    0
#define HASHSIZE 13          /* 表长 m（取质数减小聚集） */
#define NULLKEY -1           /* 空单元标记（约定关键字不为 -1） */
#define DELKEY  -2           /* 已删除标记（开放定址法删除用） */
typedef int   Status;
typedef int   KeyType;

/* 哈希表结构 */
typedef struct {
    KeyType *elem;           /* 哈希表基址，长度 HASHSIZE */
    int      count;          /* 当前元素个数 */
    int      size;           /* 表长 */
} HashTable;

/* ---------- 哈希函数：除留余数法 ---------- */
int Hash(KeyType key, int m) { return key % m; }

/* ---------- 初始化哈希表 ---------- */
Status InitHash(HashTable *H, int m)
{
    H->elem = (KeyType *)malloc(m * sizeof(KeyType));
    if (!H->elem) return ERROR;
    for (int i = 0; i < m; i++) H->elem[i] = NULLKEY;   /* 全部置空 */
    H->count = 0;
    H->size = m;
    return OK;
}

/* ---------- 插入（线性探测处理冲突） ----------
 * 打印探测路径，直观展示冲突过程。
 */
Status InsertHash(HashTable *H, KeyType key)
{
    int addr = Hash(key, H->size);
    int probe = addr;
    int step = 0;
    printf("  插入 %2d：H=%-2d", key, addr);
    while (H->elem[probe] != NULLKEY && H->elem[probe] != DELKEY) {
        printf(" → 冲突(位置%d被%d占) ", probe, H->elem[probe]);
        probe = (probe + 1) % H->size;     /* 线性探测：向后找 */
        step++;
        if (step >= H->size) { printf(" 表满!\n"); return ERROR; }
    }
    H->elem[probe] = key;
    H->count++;
    printf(" → 放入位置 %d\n", probe);
    return OK;
}

/* ---------- 查找（线性探测） ----------
 * 返回找到的位置；未找到返回 -1。*compare 带回比较次数。
 */
int SearchHash(HashTable H, KeyType key, int *compare)
{
    int addr = Hash(key, H.size);
    int probe = addr;
    *compare = 1;
    while (H.elem[probe] != NULLKEY) {
        if (H.elem[probe] == key) return probe;   /* 命中 */
        probe = (probe + 1) % H.size;              /* 探测下一位置 */
        (*compare)++;
        if (probe == addr) break;                 /* 绕回起点，表无此键 */
    }
    return -1;
}

/* ---------- 显示哈希表 ---------- */
void PrintHash(HashTable H)
{
    for (int i = 0; i < H.size; i++) {
        if (H.elem[i] == NULLKEY) printf("  [%2d] : 空\n", i);
        else                      printf("  [%2d] : %d\n", i, H.elem[i]);
    }
}

/* ==================================================================
 * 以下为 2026-11-24 课堂投影（课件 9.3 第 93/94/95/100 页）的配套验算
 * 讲义里每个哈希值都由这里打印，改代码后要同步改讲义
 * ================================================================== */

/* ---------- 字符关键字的哈希：首字母序号折半 ----------
 * key 只取首字母；返回 ⌊(Ord(首字母) - Ord('A') + 1) / 2⌋
 */
int HashByLetter(const char *key)
{
    int ord = (unsigned char)key[0];
    if (ord >= 'a' && ord <= 'z') ord -= 32;          /* 统一按大写算 */
    return (ord - 'A' + 1) / 2;                        /* 整数除法即向下取整 */
}

/* ---------- 课件第 93 页：9 个姓名关键字落进 14 个槽 ---------- */
void DemoCharHash(void)
{
    const char *names[] = {"Zhao", "Qian", "Sun", "Li", "Wu",
                           "Chen", "Han", "Ye", "Du"};
    int n = (int)(sizeof(names) / sizeof(names[0]));
    int slot[14];
    int i, h;

    for (i = 0; i < 14; i++) slot[i] = -1;

    printf("\n【课件第 93 页】H(key) = (Ord(首字母) - Ord('A') + 1) / 2\n");
    printf("  关键字   首字母  序号  序号/2   H(key)\n");
    for (i = 0; i < n; i++) {
        int ord = (unsigned char)names[i][0] - 'A' + 1;
        h = HashByLetter(names[i]);
        printf("  %-8s %-6c %-5d %-7.1f %d\n",
               names[i], names[i][0], ord, ord / 2.0, h);
        slot[h] = i;
    }

    printf("  填表结果：");
    for (i = 0; i < 14; i++) {
        if (slot[i] < 0) printf("[%d]空 ", i);
        else             printf("[%d]%s ", i, names[slot[i]]);
    }
    printf("\n");
}

/* ---------- 课件第 94 页：再插 Zhou，线性探测找空位 ---------- */
void DemoZhou(void)
{
    const char *names[] = {"Zhao", "Qian", "Sun", "Li", "Wu",
                           "Chen", "Han", "Ye", "Du"};
    int n = 9, i, h, probe;
    int used[14];

    for (i = 0; i < 14; i++) used[i] = 0;
    for (i = 0; i < n; i++) used[HashByLetter(names[i])] = 1;

    printf("\n【课件第 94 页】再插 Zhou：H(Zhou) = %d\n", HashByLetter("Zhou"));
    h = HashByLetter("Zhou");
    probe = 0;
    while (used[h]) {
        printf("  %d 号槽已被占用，探测下一格 → %d\n", h, (h + 1) % 14);
        h = (h + 1) % 14;
        probe++;
        if (probe > 14) { printf("  表已满\n"); return; }
    }
    printf("  %d 号槽为空，Zhou 放入 → 共探测 %d 次\n", h, probe + 1);
}

/* ---------- 课件第 95 页：数字分析法，取第 4 位与第 7、8 位 ---------- */
void DemoDigit(void)
{
    /* 关键字是 8 位编码，最高位为 0，必须用字符串存，否则前导 0 会丢，
       位序整体左移一位、算出来的地址全错。 */
    const char *keys[] = {"01942832", "01579885", "01959013",
                          "01281538", "01921827", "01711846"};
    int n = 6, i;

    printf("\n【课件第 95 页】数字分析法：取第 4 位与第 7、8 位拼成地址\n");
    printf("  Key        第4位  第7-8位  H(key)\n");
    for (i = 0; i < n; i++) {
        int d4  = keys[i][3] - '0';
        int d78 = (keys[i][6] - '0') * 10 + (keys[i][7] - '0');
        int h   = d4 * 100 + d78;
        printf("  %s   %d      %02d       %d\n", keys[i], d4, d78, h);
    }
}

/* ---------- 课件第 100 页：p=7 与 p=13 的冲突对比 ---------- */
void DemoMod(void)
{
    int data[] = {18, 75, 60, 43, 54, 90, 46};
    int n = 7, i, j, p, hit;

    for (p = 0; p < 2; p++) {
        int mod = (p == 0) ? 7 : 13;
        int addr[7];
        printf("\n【课件第 100 页】m=%s, p=%d：\n",
               (p == 0) ? "10" : "13", mod);
        for (i = 0; i < n; i++) {
            addr[i] = data[i] % mod;
            hit = 0;
            for (j = 0; j < i; j++)
                if (addr[j] == addr[i]) hit++;
            printf("  H(%2d) = %2d %% %d = %2d%s\n",
                   data[i], data[i], mod, addr[i],
                   hit ? "   ← 冲突" : "");
        }
    }
}

/* ==================================================================
 * 以下为 2026-12-01 课堂投影（课件 9.3 哈希表）的配套验算：
 * 关键字集合 {19,01,23,14,55,68,11,82,36}，分别用
 *   ① 线性探测再散列（m=11）  ② 二次探测再散列（m=11）  ③ 链地址法（m=7）
 * 讲义《六、课堂补充》里的每行数字都由这里打印，改代码后要同步改讲义。
 * ================================================================== */

static const int KEY_SET[9] = {19, 1, 23, 14, 55, 68, 11, 82, 36};

/* ---------- 课件 9.3：线性探测再散列（m=11） ---------- */
void DemoLinearProbe11(void)
{
    int m = 11, table[11], i, j, total = 0;

    for (i = 0; i < m; i++) table[i] = NULLKEY;
    printf("\n【课件 9.3·m=11】线性探测再散列：H(key)=key MOD 11\n");
    printf("  关键字  H   已占槽路径        落位  比较次数\n");
    for (i = 0; i < 9; i++) {
        int k = KEY_SET[i], h0 = k % m, d = 0, slot;
        int path[11], np = 0;
        char buf[48], kb[8];
        int len = 0;

        while (table[(h0 + d) % m] != NULLKEY) {      /* 一路往后找空位 */
            path[np++] = (h0 + d) % m;
            d++;
        }
        slot = (h0 + d) % m;
        table[slot] = k;
        total += d + 1;

        buf[0] = '\0';
        for (j = 0; j < np; j++)
            len += snprintf(buf + len, (size_t)(sizeof(buf) - len),
                            j ? ",%d" : "%d", path[j]);
        snprintf(kb, sizeof(kb), k < 10 ? "0%d" : "%d", k);
        printf("  %-6s   %2d   %-14s   %3d      %d\n",
               kb, h0, np ? buf : "（无冲突）", slot, d + 1);
    }
    printf("  最终表：");
    for (i = 0; i < m; i++) {
        if (table[i] == NULLKEY) printf("%d:空 ", i);
        else                     printf("%d:%02d ", i, table[i]);
    }
    printf("\n  比较总数 %d，成功 ASL = %d/9 ≈ %.2f\n",
           total, total, (double)total / 9.0);
}

/* ---------- 课件 9.3：二次探测再散列（m=11） ----------
 * d_i = 1^2, -1^2, 2^2, -2^2, ...（i 从 1 取到 m/2）
 */
void DemoQuadProbe11(void)
{
    int m = 11, table[11], i, total = 0;

    for (i = 0; i < m; i++) table[i] = NULLKEY;
    printf("\n【课件 9.3·m=11】二次探测再散列：d_i = 1², −1², 2², −2², …\n");
    printf("  关键字  H   已占槽路径      试到 d=   落位  比较次数\n");
    for (i = 0; i < 9; i++) {
        int k = KEY_SET[i], h0 = k % m, slot, t;
        int path[11], np = 0, used_d = 0, ok = 0;
        char buf[64], kb[8];

        snprintf(kb, sizeof(kb), k < 10 ? "0%d" : "%d", k);
        if (table[h0] == NULLKEY) {
            table[h0] = k;
            printf("  %-6s   %2d   %-14s   %-6d    %3d      %d\n",
                   kb, h0, "（无冲突）", 0, h0, 1);
            total += 1;
            continue;
        }
        path[np++] = h0;
        for (t = 1; t <= m / 2 && !ok; t++) {
            int ds[2] = { t * t, -(t * t) };
            for (int q = 0; q < 2; q++) {
                int cand = ((h0 + ds[q]) % m + m) % m;
                if (table[cand] == NULLKEY) {
                    slot = cand;
                    used_d = ds[q];
                    ok = 1;
                    break;
                }
                path[np++] = cand;
            }
        }
        table[slot] = k;
        total += np + 1;

        buf[0] = '\0';
        for (int j = 0, len = 0; j < np; j++)
            len += snprintf(buf + len, (size_t)(sizeof(buf) - len),
                            j ? ",%d" : "%d", path[j]);
        printf("  %-6s   %2d   %-14s   %-6d    %3d      %d\n",
               kb, h0, buf, used_d, slot, np + 1);
    }
    printf("  最终表：");
    for (i = 0; i < m; i++) {
        if (table[i] == NULLKEY) printf("%d:空 ", i);
        else                     printf("%d:%02d ", i, table[i]);
    }
    printf("\n  比较总数 %d，成功 ASL = %d/9 ≈ %.2f\n",
           total, total, (double)total / 9.0);
}

/* ---------- 课件 9.3：链地址法（m=7） ---------- */
void DemoChain7(void)
{
    int m = 7, bucket[7][9], blen[7] = {0}, i, j, total = 0;

    printf("\n【课件 9.3·m=7】链地址法：H(key)=key MOD 7，同义词挂单链表\n");
    for (i = 0; i < 9; i++) {
        int b = KEY_SET[i] % m;
        bucket[b][blen[b]++] = KEY_SET[i];
    }
    for (i = 0; i < m; i++) {
        printf("  %d 号桶：", i);
        if (blen[i] == 0) printf("^");
        for (j = 0; j < blen[i]; j++) printf("%02d → ", bucket[i][j]);
        if (blen[i]) printf("^");
        printf("\n");
    }
    for (i = 0; i < 9; i++) {
        int b = KEY_SET[i] % m;
        char kb[8];
        snprintf(kb, sizeof(kb), KEY_SET[i] < 10 ? "0%d" : "%d", KEY_SET[i]);
        for (j = 0; j < blen[b]; j++)
            if (bucket[b][j] == KEY_SET[i]) {
                total += j + 1;
                printf("  查 %-4s：桶 %d 第 %d 个结点，比较 %d 次\n",
                       kb, b, j + 1, j + 1);
            }
    }
    printf("  比较总数 %d，成功 ASL = %d/9 ≈ %.2f\n",
           total, total, (double)total / 9.0);
}

/* ---------- 补正：二次探测的覆盖率取决于表长 ----------
 * d_i = +1², −1², +2², −2², …（i ≤ m/2）
 * m 为质数且 m MOD 4 == 3 时能覆盖全部非零槽位；m MOD 4 == 1 时只覆盖一半。
 */
static void DemoQuadCoverage(void)
{
    int ms[2] = {11, 13};
    int t;

    printf("\n【补正】二次探测偏移覆盖：d_i = +1², -1², +2², -2², …\n");
    for (t = 0; t < 2; t++) {
        int m = ms[t], i;
        int hit[32] = {0}, cnt = 0;

        for (i = 1; i <= m / 2; i++) {
            int d = (i * i) % m;
            hit[d] = 1;
            hit[(m - d) % m] = 1;
        }
        for (i = 1; i < m; i++) cnt += hit[i];

        printf("  m=%2d（%d MOD 4 = %d）：覆盖 %2d / %2d 个非零槽位",
               m, m, m % 4, cnt, m - 1);
        if (cnt == m - 1)
            printf(" → 全覆盖，一定探得到空位\n");
        else
            printf(" → 只剩一半，有 %d 个槽位永远探不到\n", (m - 1) - cnt);
        printf("      偏移集：");
        for (i = 1, cnt = 0; i < m; i++)
            if (hit[i]) printf("%s%d", cnt++ ? " " : "", i);
        printf("\n");
    }
    printf("  结论：m 为质数且 m MOD 4 = 3 才全覆盖（本例 11 属此类）；"
           "m MOD 4 = 1 时表里有空位也可能探测失败\n");
}

/* ===================== 测试主函数 ===================== */
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    HashTable H;
    InitHash(&H, HASHSIZE);
    printf("哈希函数：除留余数法 H(key)=key%%%d；冲突处理：线性探测\n\n", HASHSIZE);

    /* 故意构造冲突：19 与 32 都落 6，38 也落 12→0... 观察聚集 */
    int data[] = {19, 14, 23, 1, 68, 20, 84, 27, 55, 11, 10, 79};
    int n = (int)(sizeof(data) / sizeof(data[0]));
    for (int i = 0; i < n; i++) InsertHash(&H, data[i]);
    printf("\n哈希表内容：\n");
    PrintHash(H);

    printf("\n查找演示：\n");
    int cmp;
    int key = 20;
    int pos = SearchHash(H, key, &cmp);
    printf("  查找 %d → 位置 %d，比较 %d 次 %s\n",
           key, pos, cmp, pos >= 0 ? "(命中)" : "(未找到)");

    key = 27;
    pos = SearchHash(H, key, &cmp);
    printf("  查找 %d → 位置 %d，比较 %d 次 %s\n",
           key, pos, cmp, pos >= 0 ? "(命中)" : "(未找到)");

    key = 99;
    pos = SearchHash(H, key, &cmp);
    printf("  查找 %d → 位置 %d，比较 %d 次 %s\n",
           key, pos, cmp, pos >= 0 ? "(命中)" : "(未找到)");

    printf("\n装填因子 α = %.2f （count=%d, size=%d），α 越小冲突越少。\n",
           (double)H.count / H.size, H.count, H.size);

    free(H.elem);

    /* 课堂补充：三个幻灯片实例的验算 */
    DemoCharHash();
    DemoZhou();
    DemoDigit();
    DemoMod();

    /* 2026-12-01 课堂投影：线性探测 / 二次探测 / 链地址法 */
    DemoLinearProbe11();
    DemoQuadProbe11();
    DemoChain7();

    /* 补正：二次探测的覆盖性与表长有关 */
    DemoQuadCoverage();

    return 0;
}
