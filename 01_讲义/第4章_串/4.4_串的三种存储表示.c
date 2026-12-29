/* 4.4 串的三种存储表示 —— 配套演示
 * 对照讲义：4.4_串的三种存储表示.md
 * 编译：gcc -Wall -Wextra -std=c11 -o 4.4.exe 4.4_串的三种存储表示.c
 *
 * 演示三件事：
 *   (1) 定长顺序串：长度上限写死，超了要截断
 *   (2) 堆分配长串：靠 sv/len/size 三元组，len 是实际长度、size 是容量
 *   (3) 块链串：结点大小 CHUNKSIZE，末块不满补 '#'
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSTRLEN 10     /* 定长顺序串的容量（不含结束符） */
#define CHUNKSIZE 4      /* 块链串的结点大小 */

/* ---------------- (1) 定长顺序串 ---------------- */
typedef struct {
    char ch[MAXSTRLEN + 1];
    int len;
} SString;

/* 从 C 串构造定长顺序串，超长直接截断（这正是定长串的毛病） */
static void SStrAssign(SString *S, const char *cs) {
    int n = (int)strlen(cs);
    if (n > MAXSTRLEN) n = MAXSTRLEN;
    memcpy(S->ch, cs, (size_t)n);
    S->ch[n] = '\0';
    S->len = n;
}

/* ---------------- (2) 堆分配长串 ---------------- */
typedef struct {
    char *sv;    /* 串值数组，容量 size+1 */
    int len;     /* 实际长度 */
    int size;    /* 容量，size - len 是未用容量 */
} LStr;

static LStr *LStrNew(const char *cs) {
    LStr *S = (LStr *)malloc(sizeof(LStr));
    int n = (int)strlen(cs);
    if (S == NULL) return NULL;
    S->sv = (char *)malloc((size_t)n + 1);
    if (S->sv == NULL) { free(S); return NULL; }
    memcpy(S->sv, cs, (size_t)n + 1);
    S->len = n;
    S->size = n;
    return S;
}

/* 算法 4.6：新开一块 len+1 的空间，先拷 S1 再拷 S2 */
static LStr *LStrConcat(const LStr *S1, const LStr *S2) {
    LStr *T = (LStr *)malloc(sizeof(LStr));
    int len = S1->len + S2->len;
    if (T == NULL) return NULL;
    if (len == 0) { T->sv = NULL; T->len = 0; T->size = 0; return T; }
    T->sv = (char *)malloc((size_t)len + 1);
    if (T->sv == NULL) { free(T); return NULL; }
    memcpy(T->sv, S1->sv, (size_t)S1->len);
    memcpy(T->sv + S1->len, S2->sv, (size_t)S2->len);
    T->sv[len] = '\0';
    T->len = len;
    T->size = len;
    return T;
}

/* ---------------- (3) 块链串 ---------------- */
typedef struct Chunk {
    char sv[CHUNKSIZE];
    struct Chunk *next;
} Chunk;

typedef struct {
    Chunk *head, *tail;
    int len;
} CLStr;

static void CLStrAssign(CLStr *S, const char *cs) {
    int n = (int)strlen(cs);
    int i = 0;
    S->head = S->tail = NULL;
    S->len = 0;
    while (i < n) {
        Chunk *c = (Chunk *)malloc(sizeof(Chunk));
        int k, take = n - i;
        if (c == NULL) return;
        if (take > CHUNKSIZE) take = CHUNKSIZE;
        for (k = 0; k < CHUNKSIZE; k++) c->sv[k] = '#';
        for (k = 0; k < take; k++) c->sv[k] = cs[i + k];
        c->next = NULL;
        if (S->head == NULL) S->head = c;
        else S->tail->next = c;
        S->tail = c;
        i += take;
        S->len += take;
    }
}

static void CLStrShow(const CLStr *S) {
    Chunk *c = S->head;
    int idx = 1;
    printf("  len = %d，块数 = %d\n", S->len, S->head == NULL ? 0 : (S->len + CHUNKSIZE - 1) / CHUNKSIZE);
    while (c != NULL) {
        int k;
        printf("    块%d [", idx++);
        for (k = 0; k < CHUNKSIZE; k++) printf("%c", c->sv[k]);
        printf("]\n");
        c = c->next;
    }
}

int main(void) {
    printf("【一】定长顺序串：容量 MAXSTRLEN = %d，超了静默截断\n", MAXSTRLEN);
    {
        SString S;
        SStrAssign(&S, "ABCDEFGHIJKLM");
        printf("  输入 ABCDEFGHIJKLM（13 字符）\n");
        printf("  实际存下 \"%s\"，len = %d —— 丢掉了 %d 个字符\n\n",
               S.ch, S.len, 13 - S.len);
    }

    printf("【二】堆分配长串：len 是实际长度，size 是容量\n");
    {
        LStr *A = LStrNew("ABCDEFG");
        LStr *B = LStrNew("RSTUVWXYZ");
        LStr *T;
        printf("  S1 len=%d size=%d \"%s\"\n", A->len, A->size, A->sv);
        printf("  S2 len=%d size=%d \"%s\"\n", B->len, B->size, B->sv);
        T = LStrConcat(A, B);
        printf("  连接后 T len=%d size=%d \"%s\"\n", T->len, T->size, T->sv);
        printf("  核对：7 + 9 = %d，与 T->len 一致\n\n", 7 + 9);
    }

    printf("【三】块链串：结点大小 CHUNKSIZE = %d，末块不满补 '#'\n", CHUNKSIZE);
    {
        CLStr S;
        CLStrAssign(&S, "ABCDEFGHIJ");
        printf("  输入 ABCDEFGHIJ（10 字符）\n");
        CLStrShow(&S);
        printf("  10 / %d 上取整 = %d 块，末块占 2 格，另 2 格补 '#'\n", CHUNKSIZE,
               (10 + CHUNKSIZE - 1) / CHUNKSIZE);
    }
    return 0;
}
