#include <stdio.h>
#include <stdlib.h>
#include"cirqueue.h"
//图的邻接矩陈.(Adjacency Matrix)表示的类型,其形式描述
#define MaxVertexNum 100
#define FALSE -1
#define TRUE 1
typedef char VertexType;
typedef int EdgeType;//边的权值设为整型
typedef struct
{
    VertexType vexs[MaxVertexNum];//顶点表
    EdgeType edges[MaxVertexNum][MaxVertexNum];//邻接短陈,即边表
     int n, e;//顶点数和边数*
}MGraph;
int getnum(MGraph *G,VertexType x)
{
    int i;
     for(i=0;i<G->n;i++)
      if(G->vexs[i]==x)return i;
      if(i==G->n)
      {
          printf("图中未有此数据\n");
          return FALSE;
      }

}
//建立有向图的邻接矩阵算法如下
void CreateMGraph(MGraph*G)
{
    int i,j,k;
    char x,y;
    printf("\t\t\t\t\t请输入顶点数和边数(格式:顶点数,边数):\n");
    printf("\t\t\t\t\t");
    scanf("%d,%d",&(G->n),&(G->e));//输定点数和边数
    printf("\t\t\t\t\t请输入顶点信息(格式:顶点号):");
    getchar();
    for (i=0;i<G->n;i++)
    scanf("%c",&(G->vexs[i]));//输入顶点信息，建立顶点表
    for (i=0;i<G->n;i++)
    for (j=0;j<G->n;j++)
     G->edges[i][j]=0;
    printf("\t\t\t\t\t请输入每条边对应的顶点(格式:vl,v2):\n");
    for(k=0;k<G->e;k++)
    {
        getchar();
     printf("\t\t\t\t\t");
     scanf("%c,%c",&x,&y);//输e条边，建立知接短陈*/
    i=getnum(G,x);
    j=getnum(G,y);
    G->edges[i][j]=1;
    }
}
int visited[MaxVertexNum];
void BFSM(MGraph *G,int k)
{   int i, j;
    SeqQueue *q;
    q=InitQueue();
    printf("visit vertex:%c\n", G->vexs[k]);               /*访问原点vk*/
    visited[k]=TRUE;
    EnQueue(q, k);                /*原点vk入队列*/
    while (!EmptyQueue(q))
    {	   OutQueue(q,&i);                      	/*vi出队列*/
              for (j=0; j<G->n; j++)                   	/*依次搜索vi的邻接点vj*/
	        if (G->edges[i][j]==1 &&!visited[j]) 		/*若vj未访问*/
	        {	printf("visit vertex:%c\n", G->vexs[j]); 	/*访问vj */
                visited[j]=TRUE;
   	        	EnQueue(q, j);            	/*访问过的vj入队列*/
            }
    }
}
void dfs(MGraph *G, int i)//对图的.连通分量.的深度遍历
{
    int j;
     printf("%2c",G->vexs[i]);
     visited[i]=TRUE;//标记顶点i己被访问
    for(j=0;j<G->n;j++)
    if(G->edges[i][j]==1&&!visited[j])//顶点i有邻接点j，.且j没有被访点
    dfs(G,j);
}
void dfst(MGraph *G)
{
   int i;
   for(i=0;i<G->n;i++)
    visited[i]=0;
   for(i=0;i<G->n;i++)
   if(!visited[i])dfs(G,i);
}
void bfs(MGraph *G, int i)
{
    int j;
    SeqQueue *q;
    q=InitQueue();
    printf("%2c",G->vexs[i]);
    visited[i]=TRUE;
    EnQueue(q,i);
    while(!EmptyQueue(q))
     {
        OutQueue(q,&i);
        for(j=0;j<G->n;j++)
        if(G->edges[i][j]==1&&!visited[j])
        {
            printf("%2c",G->vexs[j]);
            visited[j]=TRUE;
            EnQueue(q,j);
        }
}
}
void bfst (MGraph*G)//对整个全图的广度遍历
{
    int i;
    for(i=0;i<G->n;i++)
        visited[i]=0;
    for(i=0;i<G->n;i++)
    if(!visited[i])bfs(G,i) ;
}
//插入顶点（邻接矩阵）
int insertvertex(MGraph *G,VertexType v)
{//插入顶点vertex
   if(G->n==MaxVertexNum) return FALSE;//顶点表满，不插入
   G->vexs[G->n++]=v ;
   int i;
   for(i=0;i<G->n;i++)
    {
       G->edges[G->n-1][i]=0;
       G->edges[i][G->n-1]=0;
    }
   return TRUE;
}
//删除顶点
int removevertex(MGraph*G, VertexType v)
{//删去顶点v和所有与它相关联的边
    int ii=getnum(G,v);
    if(ii<0)return FALSE; // v不在图中,不删除
    if (G->n==1 )return FALSE; //只剩―个顶点,不删除
    int i,j;
    G->vexs[ii]=G->vexs[G->n-1];//删除顶点,用最后一个顶点来替换删除的顶点
    for(i=0;i<G->n;i++)//减去和v相关联的边数
    if (G->edges[i][ii]==1)
    G->e--;
    for(i=0;i<G->n;i++)//减去和v相关联的边数
    if (G->edges[ii][i]==1)
    G->e--;
    for(i=0;i<G->n;i++)//用最后一列填补第v列
    G->edges[i][ii]=G->edges[i][G->n-1];
    for(j=0;j<G->n;j++)//用最后―行填补第v行
    G->edges[ii][j]=G->edges[G->n][j];
    G->n--;//顶点数减1
    return TRUE;
}
//插入边
int insertEdge(MGraph *G,VertexType v1,VertexType v2)
{//插入边(v1, v2),权值为cost
    int i=getnum(G,v1);
    int j=getnum(G,v2);
    if(i>-1&&i<G->n&&j>-1&&j<G->n&&G->edges[i][j]==0)//插入条件
    {
        G->edges[i][j]=1;
        G->e++;
        return TRUE;
    }
    else
    return FALSE;

}
//删除边
int removeEdge(MGraph *G,VertexType v1,VertexType v2)
{//在图中删去边(v1, v2)
   int i=getnum(G,v1);
   int j=getnum(G,v2);
   if(i>-1&&i<G->n&&j>-1&&j<G->n&&G->edges[i][j]==1)//删除条件
   {
       G->edges[i][j]=0;
       G->e--;
       return TRUE;
   }
   else
   return FALSE;
}
int main()
{
    MGraph G;
    CreateMGraph(&G);
    printf("\t\t\t\t\t广度遍历序列:");
    bfst (&G);
    printf("\n\t\t\t\t\t深度遍历序列:");
    dfst(&G);
    printf("\n\t\t\t\t\t");
    system("pause");
      while(1)
      { system("cls");
        printf("\t\t\t\t\t++++++++++++++++++++++++++++++++++++++++++\n");
        printf("\n\t\t\t\t\t+             1--添加顶点             +\n");
        printf("\t\t\t\t\t+             2--添加边               +\n");
        printf("\t\t\t\t\t+             3--删除顶点             +\n");
        printf("\t\t\t\t\t+             4--删除边               +\n");
        printf("\t\t\t\t\t+             0--退出系统             +\n");
        printf("\t\t\t\t\t++++++++++++++++++++++++++++++++++++++++++\n");
        int ch;
        printf("\t\t\t\t\t请输入你的选择(0-4)：");
        scanf("%d",&ch);
        getchar();
        switch(ch)
        {
        case 1:
                printf("\n\t\t\t\t\t请输入要添加的顶点(格式顶点号)：");
                int a;
                scanf("%c",&a);
                if(insertvertex(&G,a)!=-1)
                  {
                     printf("\t\t\t\t\t添加成功！");
                     printf("\n\t\t\t\t\t广度遍历序列:");
                     bfst (&G);
                   }
                else printf("\t\t\t\t\t添加失败！");
                printf("\n\t\t\t\t\t");system("pause");break;

        case 2:
               printf("\n\t\t\t\t\t请输入要添加的边(格式为A,B)：");
               int k1,k2;
               scanf("%c,%c",&k1,&k2);
               if(insertEdge(&G,k1,k2)!=-1)
                {
                   printf("\t\t\t\t\t添加成功！");
                   printf("\n\t\t\t\t\t广度遍历序列:");
                   bfst (&G);
                }
              else printf("\n\t\t\t\t\t添加失败！");
              printf("\n\t\t\t\t\t");system("pause");break;

        case 3:
               printf("\n\t\t\t\t\t请输入要删除的顶点(格式顶点号)：");
               int b;
               scanf("%c",&b);
               if(removevertex(&G,b)!=-1)
                 {
                   printf("\t\t\t\t\t删除成功！");
                   printf("\n\t\t\t\t\t广度遍历序列:");
                   bfst (&G);
                  }
               else printf("\t\t\t\t\t删除失败！");
               printf("\n\t\t\t\t\t");system("pause");break;

        case 4:
               printf("\n\t\t\t\t\t请输入要删除的边(格式为A,B)：");
               int m1,m2;
               scanf("%c,%c",&m1,&m2);
               if(removeEdge(&G,m1,m2)!=-1)
                {
                   printf("\t\t\t\t\t删除成功！");
                    printf("\n\t\t\t\t\t广度遍历序列:");
                   bfst (&G);
                 }
               else printf("\t\t\t\t\t删除失败！");
            printf("\n\t\t\t\t\t");system("pause");break;

        case 0:printf("\n\t\t\t\t\t");system("pause");system("cls");exit(1);
        default:printf("\t\t\t\t\t请输入有效数字！\n");system("pause");break;
        }
    }
}

