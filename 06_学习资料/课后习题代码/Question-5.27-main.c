#include <stdio.h>
#include "../../../▲课本算法实现/▲01 绪论/Status.h"  	                     	//**▲01 绪论**//
#include "../../../▲课本算法实现/▲05 数组和广义表/04 CrossList/CrossList.c"   //**▲05 数组和广义表**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
Status Algo_5_27(CrossList M, CrossList N, CrossList *Q);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	CrossList M, N, Q;
	FILE *fp;
		
	printf("创建十字链表 M、N...\n");
	fp = fopen("Data/Algo_5_27.txt", "r");
	CreateSMatrix_OL(fp, 2, &M, &N);
	fclose(fp);
	printf("M = \n");
	PrintSMatrix_OL(M);
	printf("N = \n");
	PrintSMatrix_OL(N);
	printf("\n");

	Algo_5_27(M, N, &Q);
	printf("Q = M + N = \n");
	PrintSMatrix_OL(Q);
	printf("\n");
		
	return 0;
}

/*━━━━━━━━━┓
┃题5.27：Q = M + N ┃
┗━━━━━━━━━*/ 
Status Algo_5_27(CrossList M, CrossList N, CrossList *Q)
{
	if(AddSMatri_OL(M, N, Q))				//已定义 
		return OK;
	else
		return ERROR;
}
