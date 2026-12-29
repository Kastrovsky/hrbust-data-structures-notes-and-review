#include <stdio.h>
#include "../../../▲课本算法实现/▲01 绪论/Status.h"  	                     	//**▲01 绪论**//
#include "../../../▲课本算法实现/▲05 数组和广义表/05 GeneralizedList-H&T/GeneralizedList-H-T.c" //**▲05 数组和广义表**//
#include "../../../▲课本算法实现/▲04 串/01 SequenceString/SequenceString.c" 	//**▲04 串**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
Status Algo_5_32_1(GList A, GList B);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	GList A, B;
	char *s = "((),(e),(a,(b,c,d)))";
	SString S;
	
	printf("创建广义表 A、B ...\n");
	StrAssign_Sq(S, s);
	CreateGList_GL_H_T_1(&A, S);
	CreateGList_GL_H_T_1(&B, S);
	printf("A = ");
	Output_GL_H_T(A, Head);
	printf("\n");
	printf("B = ");
	Output_GL_H_T(B, Head);	
	printf("\n\n");	
	
	Algo_5_32_1(A, B) ? printf("两广义表相等！\n") : printf("两广义表不相等！！\n");
	printf("\n");
		
	return 0;
}

/*━━━━━━━━━━━━━━━━━━━━━━━━┓
┃题5.32-1：判断广义表是否相等（头尾链表存储表示）┃
┗━━━━━━━━━━━━━━━━━━━━━━━━*/ 
/* 头尾链表存储表示 */ 
Status Algo_5_32_1(GList A, GList B)
{
	if(!A && !B)							//两个空表相等 
		return OK;
	
	if(A && B)								//两个表均不为空
	{
		if(A->tag==B->tag)					//元素类型相同
		{
			if(A->tag==Atom)				//原子结点
			{
				if(A->Union.atom==B->Union.atom)
					return OK;
			}
			else							//表结点 
			{
				if(Algo_5_32_1(A->Union.ptr.hp, B->Union.ptr.hp))
				{
					if(Algo_5_32_1(A->Union.ptr.tp, B->Union.ptr.tp))
						return OK;
				}
			}
		} 
	}
	
	return ERROR;
}
