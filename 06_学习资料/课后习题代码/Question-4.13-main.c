#include <stdio.h>	
#include "../../../▲课本算法实现/▲04 串/01 SequenceString/SequenceString.c"//**▲04 串**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
void Algo_4_13(SString S, SString T);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	char *s = "----***--*-**-****-*****-----";
	char *t = "**";
	SString T, S;

	printf("删除前...\n");	
	StrAssign_Sq(S, s);
	StrAssign_Sq(T, t);
	printf("S = ");
	StrPrint_Sq(S);
	printf("\n");
	printf("T = ");
	StrPrint_Sq(T);
	printf("\n\n");

	printf("删除后...\n");
	printf("S = ");
	Algo_4_13(S, T);
	StrPrint_Sq(S);
	printf("\n\n");

	return 0;
}

/*━━━━━━━━━━━┓
┃题4.13：删除S中包含的T┃
┗━━━━━━━━━━━*/
void Algo_4_13(SString S, SString T)
{
	int i;
	
	for(i=1; i=Index_Sq_1(S, T, 1); i++)
		StrDelete_Sq(S, i, T[0]);	
} 
