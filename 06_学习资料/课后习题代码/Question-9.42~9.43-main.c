#include <stdio.h>
#include "../../../▲课本算法实现/▲09 查找/11 TrieTree/TrieTree.c"
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
void Algo_9_42(TrieTree *TT, Record R);
void Algo_9_43(TrieTree *TT, KeysType K);
void Print(Record *r);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	FILE *fp;
	TrieTree TT;
	Record R = {"SUN"};
	KeysType K = {"YANG", 4};
	
	printf("创建一棵键树...\n");
	fp = fopen("Data/Algo_9_42-9_43.txt", "r");	
	CreateTrie(fp, &TT);	
	TraverseTrie(TT, Print);
	printf("\n\n");

	printf("███ 题 9.42 验证... ███\n");
	printf("插入含关键字 %s 的记录...\n", R.key);	
	Algo_9_42(&TT, R);
	TraverseTrie(TT, Print);
	printf("\n\n");	

	printf("███ 题 9.43 验证... ███\n");
	printf("删除含关键字 %s 的记录...\n", K.ch);
	Algo_9_43(&TT, K);
	TraverseTrie(TT, Print);
	printf("\n\n");	
		
	return 0;
}

void Algo_9_42(TrieTree *TT, Record R)
{
	InsertTrie(TT, R);		//已定义 
}

void Algo_9_43(TrieTree *TT, KeysType K)
{
	DeleteTrie(TT, K);		//已定义 
}

void Print(Record *r)
{
	printf("%s ", r->key);
}
