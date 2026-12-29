#include <stdio.h>
#include "../../../▲课本算法实现/▲10 内部排序/00 SequenceListType/SequenceListType.c"//**▲10 内部排序**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
void Algo_10_32(SqList_sort *L, int low, int high);
void PrintKey(KeyType e);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif	
	FILE *fp;
	SqList_sort L;
	
	printf("创建并输出一个任意序列...\n");
	fp = fopen("Data/Algo_10_32.txt", "r");
	CreateSortList(fp, &L);
	Traverse(L, PrintKey);
	printf("\n");	

	printf("重排不同色条按1.2.3的顺序输出...\n");
	Algo_10_32(&L, 1, L.length); 
	Traverse(L, PrintKey);
	printf("\n");	

	return 0;
}

/*━━━━━━━━━━━┓
┃题10.32：荷兰国旗问题 ┃
┗━━━━━━━━━━━*/
void Algo_10_32(SqList_sort *L, int low, int high)
{
	int cur;	
	RcdType tmp;						//辅助空间 
	
	cur = low;
	
	while(cur<=high)					
	{
		if((*L).r[cur].key==1)			//1代表红色在最前面 
		{
			tmp = (*L).r[low];
			(*L).r[low] = (*L).r[cur];
			(*L).r[cur] = tmp;
			low++;
			cur++;
		}
		else if((*L).r[cur].key==3)		//3代表蓝色在最后面
		{
			tmp = (*L).r[high];
			(*L).r[high] = (*L).r[cur];
			(*L).r[cur] = tmp;
			high--;
		}
		else
			cur++;		
	}
}

void PrintKey(KeyType e)
{
	printf("%d ", e);
}
