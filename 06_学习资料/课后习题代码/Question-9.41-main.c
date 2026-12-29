#include <stdio.h>
#include "../../../▲课本算法实现/▲09 查找/09 B+Tree/B+Tree.c"
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 宏定义 */
#define Max 15

/* 函数原型 */
Result Algo_9_41(B_Tree B_T, KeyType K);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	FILE *fp;
	Table T;
	B_Tree B_T;
	KeyType Key = 37;
	Result R;
	 
	printf("创建查找表...\n");
	fp = fopen("Data/Algo_9_41.txt", "r");	
	Create(fp, &T, Max);	
	Traverse(T, PrintKey);	
	printf("\n");

	printf("构造B+树...\n");
	CreateB_Tree(&B_T, T);
	PrintB_Tree(B_T);
	printf("\n");

	printf("查找关键字 %d ...\n", Key);	
	R = Algo_9_41(B_T, Key);
	if(R.tag)
		printf("已找到关键字 %d！", R.pt->key[R.i]); 
	else
		printf("未找到关键字！！");
	printf("\n\n");
		
	return 0;
}

Result Algo_9_41(B_Tree B_T, KeyType K)
{
	return SearchB_Tree(B_T, K);		//已定义 
}
