#include <stdio.h>
#include "../../../▲课本算法实现/▲09 查找/00 Base/Base.c" //**▲09 查找**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 宏定义 */
#define MAX 20						//关键字个数 

/* 函数原型 */
int Algo_9_25(Table T, KeyType key);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif	
	FILE *fp;
	Table T;
	KeyType key = 15;
	int i;
		
	printf("创建并输出一个查找表（自大至小）...\n");
	fp = fopen("Data/Algo_9_25.txt", "r");	
	Create(fp, &T, MAX+1);			//多开辟一个单位 
	Traverse(T, PrintKey);	
	printf("\n");
	
	i = Algo_9_25(T, key);
	if(i==MAX+1)
		printf("关键字 %d 未找到！！\n", key);
	else
		printf("关键字 %d 在第 %d 个位置。\n", key, i);
	printf("\n");
		
	return 0;
}

int Algo_9_25(Table T, KeyType key)
{
	int i;
	
	T.elem[MAX+1].key = key;
	
	for(i=1; T.elem[i].key!=key; ++i)
		;
	
	return i;
}
