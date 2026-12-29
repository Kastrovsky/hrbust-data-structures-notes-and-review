#include <stdio.h>
#include "../../../▲课本算法实现/▲01 绪论/Status.h"							//**▲01 绪论**//
#include "../../../▲课本算法实现/▲07 图/09 TopologicalSort/TopologicalSort.c"	//**▲07 图**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
Status Algo_7_34(ALGraph G, int Topo[]);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
	ALGraph G;
	FILE *fp;													//作为输入源	
	int Topo[MAX_VERTEX_NUM+1];									//存储拓扑序列
	int k;
		
	printf("创建并输出有向图...\n");
	fp = fopen("Data/Algo_7_34.txt", "r");	
	CreateGraph_AL(fp, &G); 
	fclose(fp);
	OutputALGraph(G);
	printf("\n");
	
	if(Algo_7_34(G, Topo))
	{
		printf("此有向无环图的拓扑序列为：\n");
		for(k=1; k<=G.vexnum; k++)
			printf("%d-%c ", k, G.vertices[Topo[k]].data); 
	}
	printf("\n\n");
	
	return 0;
}

/*━━━━━━━━┓
┃题7.34：拓扑排序┃
┗━━━━━━━━*/
Status Algo_7_34(ALGraph G, int Topo[])
{	
	return TopologicalSort(G, Topo);							//已定义 
}
