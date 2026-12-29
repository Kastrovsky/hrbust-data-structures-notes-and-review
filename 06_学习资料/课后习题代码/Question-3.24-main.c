#include <stdio.h>
#include <stdlib.h>							//提供malloc、realloc、free、exit原型
#include "../../../▲课本算法实现/▲01 绪论/Status.h"  			//**▲01 绪论**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
int Algo_3_24(int m, int n);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	int m, n;
	
	m = 5;
	n = 2;
	
	printf("g(%d,%d) = %d\n", m, n, Algo_3_24(m, n));
	printf("\n");

	return 0;
}

/*━━━━━━━━━━━┓
┃题3.24：递归计算g(m,n)┃
┗━━━━━━━━━━━*/
int Algo_3_24(int m, int n)
{
	if(m<0 || n<0)
		exit(ERROR);
		
	if(m==0)
		return 0;
	else
		return Algo_3_24(m-1, 2*n) + n;
}
