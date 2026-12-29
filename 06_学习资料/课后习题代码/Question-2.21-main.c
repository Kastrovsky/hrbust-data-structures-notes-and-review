#include <stdio.h>	
#include "../../../▲课本算法实现/▲01 绪论/Status.h"  							//**▲01 绪论**//
#include "../../../▲课本算法实现/▲02 线性表/01 SequenceList/SequenceList.c"	//**▲02 线性表**//#include <stdio.h>	
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
Status Algo_2_21(SqList L);
	
void PrintElem(LElemType_Sq e);
	//测试函数，打印整型 

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	SqList L;
	int i;
	
	if(InitList_Sq(&L))					//链表L创建成功
	{
		for(i=1; i<=10; i++)			//链表L中元素1~10 
			ListInsert_Sq(&L, i, i);	
	}
	
	printf("L = ");
	ListTraverse_Sq(L, PrintElem); 			//输出L
	printf("\n\n");	
	
	printf("逆置顺序表...\n"); 
	Algo_2_21(L);
	printf("此时L = ");
	ListTraverse_Sq(L, PrintElem); 			//输出L
	printf("\n\n");
		
	return 0;
}

/*━━━━━━━━━┓
┃题2.21：顺序表逆置┃
┗━━━━━━━━━*/
Status Algo_2_21(SqList L)
{
	int i;
	int j;
	LElemType_Sq tmp;
	
	if(L.length==0)
		return ERROR;
	
	for(j=1,i=(L.length)/2; j<=i; j++)
	{
		tmp = L.elem[j-1];
		L.elem[j-1] = L.elem[L.length-j];
		L.elem[L.length-j] = tmp;
	}
	
	return OK;
}

void PrintElem(LElemType_Sq e)
{
	printf("%d ", e);
}
