#include <stdio.h>
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
int Algo_6_35(int i);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	int i, j;
	char BiTree[100] = {'A', 'B', 'C', 'D', 'E', 'F', '\0', 'G', '\0', 'H', 'I', '\0', 'J'};
	
	printf("作为示例，建立二叉树的顺序存储结构（^代表空字符）：ABCDEF^G^HI^J^^");
	printf("\n");
	
	printf("请输入0-14之间的下标值： ");
	fflush(stdin);
	scanf("%d", &i);
	printf("\n");
		
	j = Algo_6_35(i);
	
	printf("下标值为 %d 的结点的对应的十进制整数为 %d 。\n\n", i, j);
	
	return 0;
}

/*━━━━━━━━━━━━━┓
┃题6.35：求符合题意的整数值┃
┗━━━━━━━━━━━━━*/
int Algo_6_35(int i)					//结点从0号单元开始存储			
{
	return i+1;
}
