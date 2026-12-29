#include <stdio.h>
#include <math.h>						//提供pow原型 
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
int Algo_1_20(int a[], int x, int n);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	int a[5] = {-2, 3, 6,-8, 7};
	int n = 5;
	int Xo = 3;
	
	printf("作为示范，设定项数n = 5，变量Xo = 3，计算Pn(Xo)...\n");
	printf("P%d(%d) = %d\n", n, Xo, Algo_1_20(a, Xo, n));
	printf("\n");

	return 0;
}

/*━━━━━━━━━━━━━━┓
┃题1.20：计算多项式Pn(Xo)的值┃
┗━━━━━━━━━━━━━━*/
int Algo_1_20(int a[], int x, int n)
{
	int i;
	int tmp;
	
	for(i=1,tmp=0; i<=n; i++)
		tmp += a[i-1]*pow(x, i-1);
	
	return tmp;
}
