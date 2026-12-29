#include <stdio.h>
#include "../../../▲课本算法实现/▲10 内部排序/00 SequenceListType/SequenceListType.c"//**▲10 内部排序**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 类型定义 */
typedef SqList_sort HeapType;

/* 函数原型 */
void Algo_10_34(FILE *fp, HeapType *H);
void PrintKey(KeyType e);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif	
	FILE *fp;
	HeapType H;
	
	printf("逐次插入记录创建二叉堆...\n");
	fp = fopen("Data/Algo_10_34.txt", "r");
	Algo_10_34(fp, &H); 
	Traverse(H, PrintKey);
	printf("\n");	

	return 0;
}

/*━━━━━━━━━━━━┓
┃题10.34：二叉堆插入算法 ┃
┗━━━━━━━━━━━━*/
void Algo_10_34(FILE *fp, HeapType *H)
{
	RcdType tmp;
	int p, s;
	
	(*H).length = 0;
	
	while((Scanf(fp, "%d", &tmp.key))==1)
	{
		s = ++(*H).length;
		p = s/2;
		
		while(p && (*H).r[p].key>tmp.key)
		{
			(*H).r[s] = (*H).r[p];
			s = p;
			p = s/2;
		}
		
		(*H).r[s] = tmp;
	}
} 

void PrintKey(KeyType e)
{
	printf("%d ", e);
}
