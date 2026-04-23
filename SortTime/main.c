#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define M 1000
#define NULL 0
#define R 10

//直接插入排序
void insertsort(int array[],int n)
//待排序元素用一个数组array[ ] 表示，数组有n个元素
{
    int i,j;
    int x ;
    for (i=1;i<n;i++)
    {
        x=array[i];
         j=i-1;
        while(j>=0&&x<array[j])
        {
            array[j+1]=array[j];
            j--;
        }
            array[j+1]=x;
    }
}

//希尔排序
void  shellsort(int  *array,int n, int  delta)
{ int i,j,temp;
for(i=delta; i<n; i++)
{ temp=array[i];
for(j=i-delta;j>=0&&temp<array[j];j-=delta)
array[j+delta]=array[j];       // 记录后移, 查找插入位置
      array[j+delta]=temp;           //  插入
}
}

void  shell(int  *array, int  n)
{
	int k;
	int d[]={20,15,10,5,3,1};//增量集合
	for(k=0; k<6; k++) shellsort(array, n,d[k]);
}

//冒泡排序
void Bubblesort( int array[],int n)
{
    int i,j=n-1,flag=1;
    int temp;;
    while(flag)
      {
        flag=0;//开始时元素未交换
        for ( i=0;i<j;i++)
        if (array[i]>array[i+1])
         {
             temp=array[i];
             array[i]=array[i+1];
             array[i+1]=temp;
             flag=1;
        }
        j--;
 }
}

//简单选择排序
void Selectsort(int array[],int n)
{
    int i,j, k;
    int x;
    for(i=0;i<=n-2;i++)
      {
        k=i;
        for(j=i+1;j<n;j++)
        if (array[j]<array[k])k=j;/*记录最小数的位置*/
        if (k!=i)
        {
            x=array[i];
            array[i]=array[k];
            array[k]=x;
        }
      }


}

//快速排序
void quicksort(int array[],int start , int end)
{  int i , j; int mid;
   if (start>=end) return;
   i=start;j=end;mid=array[i];
  while (i<j)
  {    while (i<j && array[j]>mid)  j--;
    if (i<j) {array[i]=array[j];  i++;    }
    while (i<j && array[i]<=mid)   i++;
    if (i<j)  {array[j]=array[i];  j--;    }  } //一次划分得到基准值的正确位置
	array[i]=mid;
  quicksort(array,start,i-1);       //递归调用左子区间
       quicksort(array,i+1,end); }//递归调用右子区间



//大根堆进行调整
void adjustHeap(int param1, int j, int inNums[])
{
	int k;
    int temp=inNums[param1];
    for (k=param1*2+1;k<j;k=k*2+1)
    {
        //如果右边值大于左边值，指向右边
        if (k+1<j && inNums[k]< inNums[k+1])
        {
            k++;
        }
        //如果子节点大于父节点，将子节点值赋给父节点,并以新的子节点作为父节点（不用进行交换）
        if (inNums[k]>temp)
        {
            inNums[param1]=inNums[k];
            param1=k;
        }
        else
            break;
    }
    inNums[param1]=temp;
}
//堆排序主要算法
void HeapSort(int inNums[],int nums)
{
	int i,j;
    //1.构建大顶堆
    for (i=nums/2-1;i>=0;i--)
    {
                //put the value in the final position
        adjustHeap(i,nums,inNums);
    }
    //2.调整堆结构+交换堆顶元素与末尾元素
    for (j=nums-1;j>0;j--)
    {
                //堆顶元素和末尾元素进行交换
        int temp=inNums[0];
        inNums[0]=inNums[j];
        inNums[j]=temp;

        adjustHeap(0,j,inNums);//重新对堆进行调整
    }
}

//归并排序
void Merge(int source[],int temp[], int start, int mid, int end)
{
    int i = start, j=mid+1, k = start;
    while(i!=mid+1 && j!=end+1)
    {
        if(source[i] > source[j])
            temp[k++] = source[j++];
        else
            temp[k++] = source[i++];
    }
    while(i != mid+1)
        temp[k++] = source[i++];//有剩余数组，移到辅助数组
    while(j != end+1)
        temp[k++] = source[j++];
    for(i=start; i<=end; i++)
        source[i] = temp[i];//把辅助内数据拷贝到原序列中
}

//内部使用递归
void MergeSort(int source[], int temp[], int start, int end)
{
    int mid;
    if(start < end)
    {
        mid = (start + end) / 2;//找到分组中点
        MergeSort(source, temp, start, mid);//对左半段进行归并排序
        MergeSort(source, temp, mid+1, end);//对右半段进行归并排序
        Merge(source, temp, start, mid, end);//合并左右两段
    }
}
typedef struct Node
{
    int key;//关键字
    struct Node *pNext;//指向下个结点的指针
}Node;
//分解
int resolve(int key,int level)
{
    switch(level)
    {
        case 1:key=key%10;break;//个位

        case 2:key=(key/10)%10;break;//十位

        case 3:key=key/100;break;//百位
    }
    return key;
}
//分配操作
void arrange(Node *pNode,Node *group[],int level)
{
    int index=resolve(pNode->key,level);//分解关键字，分解后的关键字为相应分组的下标
    Node *pPreNode;
    if(group[index]==NULL)//若每个分组的头结点为空，则先对头结点赋值
    {
        group[index]=pNode;
        pNode->pNext=NULL;
    }
    else//若不为空，则需要把pNode连接在相应分组的最后
    {
        pPreNode=group[index];
        while(pPreNode->pNext)
        pPreNode=pPreNode->pNext;//找到相应分组的最后一个结点
        pPreNode->pNext=pNode;//连接到最后
        pNode->pNext=NULL;
    }
}
//收集操作
Node *collect(Node *group[])
{
    Node *pNode=NULL;
    Node *pPreNode=NULL;
    Node *pHead=NULL;//收集完后的头结点
	int i;
    for(i=0;i<R;i++)//顺次收集group中的结点
    {
        if(group[i]==NULL)continue;//该分组没有结点，直接略过
        pNode=group[i];
        if(pHead==NULL)//若头结点为空，需要首先给头结点赋值
            pPreNode=pHead=pNode;
        else                       //把新结点插入到收集链表的末尾
            pPreNode->pNext=pNode;
        while(pPreNode->pNext)pPreNode=pPreNode->pNext;//找到链表新的末尾，为下次插入做准备
        group[i]=NULL;//收集完该分组，将分组头结点清空
    }
    return pHead;//最后返回收集完链表的头指针
}
 //基数排序
  void RadixSort(int a[],int n)
{
   Node *group[R];//定义存放每个分组头结点的指针数组
   int i,j,level;
   Node *pNode,*arrayNode,*p;
   for(i=0;i<R;i++)group[i]=NULL;//指针数组赋初值
   arrayNode=(Node *)malloc( n *sizeof(Node));//分配n个结点用于存放待分配的数据
   for (j=0;j<n;j++)//初始化每个结点的初值
   {
      arrayNode[j].key=a[j];
      arrayNode[j].pNext=&arrayNode[j+1];
   }
   arrayNode[j-1].pNext=NULL;//为最后一个结点赋值
   p=arrayNode;
   for(level=1;level<=3;level++)
   {
    while(p!=NULL)//对每个结点进行分配
    {
        pNode=p->pNext;
        arrange(p,group,level);
        p=pNode;
    }
    p=collect(group);//对分组数据进行收集
   }
   pNode=p;
   j=0;
   while(pNode)//基数排序完毕，把排序后的数据放回原始数组
   {
       a[j]=pNode->key;
       pNode=pNode->pNext;
       j++;
   }
   free(arrayNode);//释放结点空间
}
void fun(int *a,int *b,int n)
{
	int i;
	for(i=0;i<n;i++)b[i]=a[i];

}

    LARGE_INTEGER nFreq;
    LARGE_INTEGER nBeginTime;
    LARGE_INTEGER nEndTime;

void timestart()
{
	QueryPerformanceCounter(&nBeginTime);//高精度计时器的值
	}

void timestop()
{
	double t;//间隔时间
	QueryPerformanceCounter(&nEndTime);//高精度计时器的值
    t=(double)(nEndTime.QuadPart-nBeginTime.QuadPart)/(double)nFreq.QuadPart;
	printf( " \t%0.10f seconds\n", t);
}

void WriteNumbers(char *filename,int *a,int n)//写文件
{
	FILE *fp;
    int i;
	if((fp = fopen(filename, "wb")) == NULL)
	{
		printf("Can not write data file!\n");
		exit(0);
	}

    for(i=0;i<n;i++)
	fprintf(fp, "%6d", a[i]);

	fclose(fp);
}
void main(){
	int a[M];int x,i;
	int b[M],c[M];
	srand((int)time(NULL)) ;
	for(i=0;i<M;i++)//初始化数组
	{
		x=rand()%M;
		a[i]=x;
	}

	QueryPerformanceFrequency(&nFreq);//机器内部定时器的时钟频率
    WriteNumbers("yuan.txt",a,M);

	fun(a,b,M);
    timestart();
    insertsort(b,M);
    printf("直插\t");
    timestop();
    WriteNumbers("insert.txt",b,M);

    fun(a,b,M);
    timestart();
    shell(b,M);
	printf( "\n希尔\t");
	timestop();
	WriteNumbers("shell.txt",b,M);

    fun(a, b, M);
    timestart();
    Bubblesort(b, M);
    printf( "\n冒泡\t");
    timestop();
    WriteNumbers ("bubble.txt",b,M);

    fun (a,b,M) ;
    timestart();
    Selectsort(b, M);
    printf( "\n选择\t");
    timestop();
    WriteNumbers("select.txt",b,M);

    fun(a,b,M);
    timestart();
    quicksort(b,0,M-1);
    printf( "\n快速\t");
    timestop ();
    WriteNumbers ("quick.txt",b,M);

    fun(a,b,M);
    timestart();
    HeapSort(b,M);
    printf("\n堆\t");
    timestop();
    WriteNumbers("heap.txt",b,M);

    fun(a,b,M);
    timestart();
    MergeSort(b,c,0,M-1);
    printf( "\n归并\t");
    timestop();
    WriteNumbers("merge.txt",b,M);

    fun(a,b,M);
    timestart();
    RadixSort(b,M);
    printf( "\n基数\t");
    timestop();
    WriteNumbers("count.txt",b,M);
}
