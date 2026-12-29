#include <stdio.h>
#include "../../../▲课本算法实现/▲07 图/06 StronglyConnectedComponents/SCC.c" //**▲07 图**//
/* ---------- Windows 控制台中文乱码修复：把输出代码页切到 UTF-8 ---------- */
/* 直接声明用到的 WinAPI 函数，不包含 windows.h，避免 ATOM/min/max 一类宏冲突 */
#ifdef _WIN32
__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);
#endif


/* 函数原型 */
void Algo_7_31(OLGraph G);

int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* 关键：让控制台按 UTF-8 解释中文，解决乱码 */
#endif
    OLGraph G;
    FILE *fp;											//作为输入源

    printf("初始化并输出有向图...\n");
    fp = fopen("Data/Algo_7_31.txt", "r");				//文档中弧的录入为逆序
    CreateDG_OL(fp, &G);
    fclose(fp);
    OutputOLGraph(G);
    printf("\n");

    printf("计算此有向图的强连通分量...\n");
    Algo_7_31(G);
    printf("\n");
}

/*━━━━━━━━━━━━━┓
┃题7.31：求有向图强连通分量┃
┗━━━━━━━━━━━━━*/
void Algo_7_31(OLGraph G)								//以十字链表存储结构为例 
{
	Kosaraju(G);
}
