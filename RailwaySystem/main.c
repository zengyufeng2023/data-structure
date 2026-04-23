#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#define Dij_MAXN 100
#define MaxLaName 100//站点的数量
#define MaxTrName 100//交通路线的数量
#define MAX_TRAFFIC_NUM 100
#define true 1
#define LEN 10 //进度条长度
const char StationsFile[] = "stations.txt";
const char TrafficFile[] = "Traffic.txt";
typedef int StationsType;//StationsType  定义整形的变量
typedef struct TrafficNode
{
    char name[MaxTrName]; // 铁路名称  //MaxTrName 最为 10
    int EndStations; // 该有向边指向的顶点在数组中的位置，即该地点名编号
    int Length; // 用于记录每站之间的距离
} TrafficNodeDat;
typedef struct VNode
{
    StationsType stations;
    int TrafficNum; // 标记下面 Traffic 数组里元素个数
    TrafficNodeDat Traffic[MAX_TRAFFIC_NUM]; // 数组成员为结构体，记录了到达的终点站站、距离0、和铁路号
} Data;
Data AdjList[MaxLaName];
char StationsName[MaxLaName][MaxTrName]; // 地点名名，采用第一下标为该地点名在本程序中的编号
int StationsNum=0; // 地点名数目
// 寻找地点名
int FindStations(char *name)
{
    int i;
    for (i = 0; i<StationsNum; i++)
      {
        if(strcmp(name, StationsName[i])==0) // 比较函数，若相等，则返回 i 值
          {
             return i;
          }
     }
    return -1;
}
// 向程序输入数据
int Savefile()
{
    FILE *fp;
    int i, j, total;
    fp = fopen(StationsFile, "w"); // 打开 StationsFile 只写文档
    fprintf(fp, "%d\n", StationsNum); // 往文档中写地点名的数量
    for (i = 0; i<StationsNum; i++)
      {
         fprintf(fp, "%s\n", StationsName[i]); // 往文档中写地点名的名字
      }
    fclose(fp);// 将 StationsFile 文档关闭
    total = 0;//定义总数为0
    fp = fopen(TrafficFile, "w");// 打开 TrafficFile 文档
    for (i = 0; i<StationsNum; i++) // 计算铁路的数量
      {
         total += AdjList[i].TrafficNum;
      }
    fprintf(fp, "%d\n", total); // 往文档中写铁路的数量
    for (i = 0; i<StationsNum; i++)
     {
        for (j = 0; j<AdjList[i].TrafficNum; j++)
         {
            fprintf(fp, "%s %s %s ", AdjList[i].Traffic[j].name,StationsName[i],StationsName[AdjList[i].Traffic[j].EndStations]);// 往文档中写铁路的车次、始发站、终点站站
            fprintf(fp, " %d\n", AdjList[i].Traffic[j].Length);// 往文档中写
         }
     }
    fclose(fp);

    return 1;
}
// 添加地点名
int AddStations(char *Name)
{
    strcpy(StationsName[StationsNum], Name);//把输入过来的地点名复制给StationsName
    AdjList[StationsNum].stations = StationsNum;
    AdjList[StationsNum].TrafficNum = 0;
    StationsNum++;//地点数加1
    return 1;
}
// 删除站名
int DelStations(char *IntName)
{
    int stations, i,o=1,j,k=0;//i为行，j为列
    stations = FindStations(IntName);//把地点名传给FindStations函数

    while (strcmp(StationsName[k], IntName) != 0)
      {
        k++;
        if (k >= StationsNum)
         {
            o--;
            printf(" \t\t\t\t\t未找到此地点名，请重新输入！ ");
            return 0;
          }
      }
    for (i = stations; i < StationsNum - 1; i++)
      {
         strcpy(StationsName[i], StationsName[i + 1]);//把后一个站名复制给前一个
         AdjList[i].TrafficNum = AdjList[i + 1].TrafficNum;
         for (j = 0; j < AdjList[i].TrafficNum; j++)
           {
               strcpy(AdjList[i].Traffic[j].name, AdjList[i + 1].Traffic[j].name);//查找到要的删除站名并将后一行前移一位
               AdjList[i].Traffic[j].EndStations = AdjList[i + 1].Traffic[j].EndStations;
               AdjList[i].Traffic[j].Length = AdjList[i + 1].Traffic[j].Length;
           }
        }
    StationsNum--;//站数减1
    return 1;
}
//添加铁路
int AddTraffic(char *Traffic, char *StartStations, char *EndStations, int distance)
{
    int i, j;
    i = FindStations(StartStations);
    j = FindStations(EndStations);
    AdjList[i].Traffic[AdjList[i].TrafficNum].Length = distance;//写入结构体
    AdjList[i].Traffic[AdjList[i].TrafficNum].EndStations = j;//
    strcpy(AdjList[i].Traffic[AdjList[i].TrafficNum].name, Traffic);
    AdjList[i].TrafficNum++; // 铁路的数加 1
    return 1;
}
// 删除车号
int DelPath(char *name)
{
    int i, j, flag = 0;//i为行，j为列
    for (i = 0; i<StationsNum; i++)
     {
        for (j = 0; j<AdjList[i].TrafficNum; j++)
            if (strcmp(AdjList[i].Traffic[j].name, name) == 0)//比较所输入的车号与所保存的车号
             {
              for (;j<AdjList[i].TrafficNum - 1; j++)
                {
                 AdjList[i].Traffic[j].Length = AdjList[i].Traffic[j + 1].Length;// 把删除的铁路后的每个铁路都前移一位
                 AdjList[i].Traffic[j].EndStations = AdjList[i].Traffic[j + 1].EndStations;
                 strcpy(AdjList[i].Traffic[j].name, AdjList[i].Traffic[j + 1].name);
               }
             AdjList[i].TrafficNum--;//删除一个，列车号减一
             flag = 1;
             break;
           }
    }
    return flag;
}

void DijkstraOut(int matx[Dij_MAXN][Dij_MAXN], int PreCity[Dij_MAXN], int p_end, int Path)
{
    int track[Dij_MAXN];
    int i = 0, j, k, min, tmp, end, num = 0;
    j = p_end;
    track[i++] = j;
    while (PreCity[j] >= 0)
    {
        num += matx[PreCity[j]][j];
        track[i++] = j = PreCity[j];
    }
    printf("\n\t\t\t\t\tTraffic Way:\n");
    printf("\t\t\t\t\t地点名 \t 所坐公交 \n");
    char na[MaxTrName];//中间量，用于记录上一次输出的铁路名字
    if (!Path)
     {
        for (i--; i>0; i--)
         {
            printf("\t\t\t\t\t%s:  ", StationsName[track[i]]);
            end = track[i - 1];
            min = 32767;
            for (k = 0; k<AdjList[track[i]].TrafficNum; k++)
                if (AdjList[track[i]].Traffic[k].EndStations == end&&min>AdjList[track[i]].Traffic[k].Length)
                  {
                     min = AdjList[track[i]].Traffic[k].Length;
                     tmp = k;
                  }
                if(strcmp(na,AdjList[track[i]].Traffic[tmp].name) == 0)
                    printf("\t%s\n", AdjList[track[i]].Traffic[tmp].name);
                else
                    printf(" \t%s(请在此站乘坐此辆列车)\n", AdjList[track[i]].Traffic[tmp].name);
                strcpy(na,AdjList[track[i]].Traffic[tmp].name);
         }
     }
    printf("\t\t\t\t\t%s:\t已到达目的地!  ", StationsName[track[0]]);
    printf("\n\t\t\t\t\t一共需要坐这么多距离 : %d\n", num);
}

void Dijkstra(int matx[Dij_MAXN][Dij_MAXN], int startstations, int endstations, int Path)
{
    int PreCity[Dij_MAXN];
    int i, j, min, pre, pos;
    for (i = 0; i<StationsNum; i++)
     {
        PreCity[i] = -1;//找不到
     }
    PreCity[startstations] = -2;
    while (PreCity[endstations] == -1)
    {
        min = -1;//初始化
        for (i = 0; i<StationsNum; i++)
            if (PreCity[i] != -1)
            {
                for (j = 0; j<StationsNum; j++)
                    if (PreCity[j] == -1 && matx[i][j]>0 && (min<0 || matx[i][j]<min))
                    {
                        pre = i;
                        pos = j;
                        min = matx[i][j];
                    }
            }
        PreCity[pos] = pre;
    }
    DijkstraOut(matx, PreCity, endstations, Path);
}

int Readfile()
{
    FILE *fp;
    int i, j, num, distance;
    char stmp1[MaxTrName];
    char stmp2[MaxTrName];
    char stmp3[MaxTrName];
    fp = fopen(StationsFile, "r");//以只读方式打开文件
    if (!fp)
      {
        printf("\n\t\t\t\t\tError:Cannot Open Stations File...\n");
        return -1;
      }
    fscanf(fp, "%d", &StationsNum);// 往文档中写地点名的数量
    for (i = 0; i<StationsNum; i++)
      {
         fscanf(fp, "%s", StationsName[i]);
         AdjList[i].stations = i;
         AdjList[i].TrafficNum = 0;
      }
    fclose(fp);// 将文档关闭
    fp = fopen(TrafficFile, "r");
    if (!fp)
      {
         printf("\n\t\t\t\t\tError:Cannot Open Traffic File...\n");
         return -1;
      }
    fscanf(fp, "%d", &num);
    for (i = 0; i<num; i++)
      {
        fscanf(fp, "%s", stmp1); // 铁路的车次
        fscanf(fp, "%s", stmp2); // 铁路的始发站
        fscanf(fp, "%s", stmp3); // 铁路的终点站站
        j = FindStations(stmp2);
        AdjList[j].Traffic[AdjList[j].TrafficNum].EndStations = FindStations(stmp3); // 将铁路的车号、始发站、终点站站读出
        strcpy(AdjList[j].Traffic[AdjList[j].TrafficNum].name, stmp1);
        fscanf(fp, "%d", &distance);
        AdjList[j].Traffic[AdjList[j].TrafficNum].Length = distance;
        AdjList[j].TrafficNum++;
     }
    fclose(fp);
    return 1;
}

 //计算最短路径
int Minpath(int StartStations,int EndStations, int Path)
{
    int ma[Dij_MAXN][Dij_MAXN];//标记顶点
    int i, j, mindis, end;
    for (i = 0; i<StationsNum; i++)
        for (j = 0; j<StationsNum; j++)
            ma[i][j] = -1;//找不到
    if (Path==0)
     {
        for (i = 0; i<StationsNum; i++)
        {
            mindis = 32767;
            j = 0;
            while (j<AdjList[i].TrafficNum)//路线路线
            {
                mindis = 32767;
                end = AdjList[i].Traffic[j].EndStations;
                while (end == AdjList[i].Traffic[j].EndStations&&j<AdjList[i].TrafficNum)
                  {
                     if (AdjList[i].Traffic[j].Length<mindis)
                       {
                          mindis = AdjList[i].Traffic[j].Length;
                       }
                     j++;
                 }
                ma[i][end] = mindis;
            }
        }
     }
    Dijkstra(ma, StartStations, EndStations, Path);
    return 1;
}
// 查询列车所所有信息
int Search(char *name)
{
    FILE *fp;//文件指针
    int i,num,flag=0;//标志位，对是否查到进行判断
    char stmp1[MaxTrName];//
    char stmp2[MaxTrName];
    char stmp3[MaxTrName];
    int stmp4;
    fp = fopen(TrafficFile, "r");//只读的模式进行查找
    if (!fp)
     {
        printf("\n\t\t\t\t\tError:Cannot Open Traffic File...\n");
        return flag;
     }
    fscanf(fp, "%d", &num);
    for (i = 0; i<num; i++)
     {
        fscanf(fp, "%s", stmp1); // 列车的车号
        fscanf(fp, "%s", stmp2); // 铁路的始发站
        fscanf(fp, "%s", stmp3); // 铁路的终点站站
        fscanf(fp, "%d", &stmp4); // 地点名之间的距离
        if(strcmp(stmp1,name) == 0)//输入的列车号是否与文件里的相同
         {
            flag=1;
            printf("\t\t\t\t\t%s  %s  %s  %d\n" , stmp1 ,stmp2 ,stmp3 ,stmp4);
         }
     }
    fclose(fp);
    return flag;
}
void centre()
{
    int t;
    for(t=0;t<12;t++)
    printf("\n");
    printf("\t\t\t\t\t");
}
//密码
int password()
{
  char pass[10],user[20];
  int i,j,b=1;//i表示用户可以输入的次数，b为返回值
  int t;
  for(t=0;t<14;t++)
  printf("\n");
  printf("\t\t\t\t");
  printf("  请输入用户名与密码，在3次机会内正确输入方可登录！");
  Sleep(3000);
  system("cls");
  for(i=0;i<3;i++)
    {
      centre();
      printf("\t  您还剩%d次机会\n",3-i);
      printf("\t\t\t\t\t\t  请输入用户名:\n");
      printf("\t\t\t\t\t\t  ");
      gets(user);
      printf("\t\t\t\t\t\t  请输入密码：\n");
      j=0;//j用来表示数组下标的移动
      printf("\t\t\t\t\t\t   ");
      while((pass[j]=getch())!='\r')//getch接受密码并保存在pass[j]中，当没有读取到/r是输出*
      {
         printf("*");
         j++;
       }
      pass[j]='\0';
      printf("\n");//当密码为回车时，自动结束换行
      if((strcmp(user,"zengyufeng")==0)&&(strcmp(pass,"123456")==0))
       {
           printf("\t\t\t\t\t\t");
           printf("登录成功!\n");break;
       }
      else
       {
          printf("密码或用户名输入错误!\n");
          system("cls");
       }
    }
    if(i==3)//输入三次密码或用户名都不正确
      {
        centre();
        printf("\t登录失败，程序退出!\n");
        printf("\t\t\t\t\t\t");
        system("pause");//退出系统
        b=0;
        exit(1);
      }
  return b;
}
//加载进度条
int load()
{
    float p; //进度条刻度
    float progLen; //程序总耗时
    int i,j;
    progLen = 15.0;
    for (i=1;i<=progLen;i++)
        {
        system ("cls");
        p=(i/progLen)*LEN; //计算程序当前进度之于进度条的比例
        //将进度条打印在中间
        centre();
        for(j=1;j<=(int)(p+0.5); j++) //打印已执行刻度
            printf ("■");
        for(j=1;j<=LEN-(int)(p+0.5); j++) //打印待执行刻度
            printf ("□");
        printf (" %.1f%%", (i/progLen)*100); //计算程序当前进度的百分比
        Sleep(200);
    }
    printf("  加载完成！\n");
    printf("\t\t\t\t\t");
    system("pause");
    system("cls");
    centre();
    {
       printf("\t欢迎进入铁路信息编辑表！");
       Sleep(2000);
    }
    return 0;
}
//菜单
int ShowMenu()
{
    printf("\t\t\t\t\t|———————————————————|");
    printf("\n\t\t\t\t\t|\t欢迎使用铁路交通系统 \t       |\n");
    printf("\t\t\t\t\t|———————————————————|");
    printf("\n\t\t\t\t\t|\t  1:  添加站名  \t       |");
    printf("\n\t\t\t\t\t|\t  2:  删除站名  \t       |");
    printf("\n\t\t\t\t\t|\t  3:  添加列车路线\t       |");
    printf("\n\t\t\t\t\t|\t  4:  删除列车号\t       |");
    printf("\n\t\t\t\t\t|\t  5:  查询最短路径\t       |");
    printf("\n\t\t\t\t\t|\t  6:  查询列车所有信息\t       |");
    printf("\n\t\t\t\t\t|\t  0:  退出交通咨询系统\t       |");
    printf("\n\t\t\t\t\t|———————————————————|\n");
    printf("\n\t\t\t\t\t请输入你的选择(0-6) :");
    return 1;
}
int main()
{
    char name[MaxTrName]; // 地点名名
    char s_city[MaxTrName]; // 始发站
    char e_city[MaxTrName]; // 终点站站
    int choice, distance = 1;
    int StartStations,EndStations, Path = 0;
    system("color F9");//前面为背景，后面为前景
    if(password()==1)
    {
       load();
       system("cls");
       while (true)
        {
            printf("\n");
          ShowMenu(); // 主菜单
          scanf("%d", &choice);// 输入选择
          switch (choice) // 对菜单的内容进行选择
           {
            // 退出
             case 0:
                printf("\t\t\t\t\t");system("cls");
                centre();
                  {
                      printf("\t  感谢你的使用！");
                     Sleep(2000);
                  }
                system("cls");
                return 0;
            // 添加铁路
             case 1:
                Readfile(); // 读出文档中已存的信息
                printf("\n\t\t\t\t\t输入要添加的地点名 :");
                scanf("%s", name); // 输入地点名名
                if(AddStations(name)==1) // 将地点名插入到数组中
                printf("\n\t\t\t\t\t添加成功！");
                else
                    printf("\t\t\t\t\t添加失败");
                Savefile(); // 把铁路的信息写入文档中
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;
            // 删除地点名
             case 2:
                Readfile(); // 读出文档中已有的信息
                printf("\n\t\t\t\t\t输入要删除的地点名 :");
                scanf("%s", name);// 输入地点名名
                if(DelStations(name)==1)// 将铁路删除
                printf("\n\t\t\t\t\t删除地点名成功！");
                Savefile(); // 将处理过的信息写入文档中
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;
            // 添加路线
             case 3:
                Readfile();
                printf("\t\t\t\t\t始发站地点名 :");
                scanf("%s", s_city); // 始发站站
                printf("\t\t\t\t\t终点站地点名 :");
                scanf("%s", e_city); // 终点站站
                printf("\t\t\t\t\t输入列车号  :");
                scanf("%s", name);
                printf("\t\t\t\t\t距离 :");
                scanf("%d", &distance);
                AddTraffic(name, s_city, e_city, distance);
                Savefile();
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;
            // 删除列车
             case 4:
                Readfile();
                printf("\t\t\t\t\t输入需要删除的列车车名 :");
                scanf("%s", name);
                if(DelPath(name)==1) // 将路线进行删除
                printf("\t\t\t\t\t删除成功！\n");
                else
                    printf("\t\t\t\t\t未找到该列车号，删除失败！\n");
                Savefile();
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;
            // 查询最短路径
             case 5:
                Readfile();
                printf("\n\t\t\t\t\t始发站地点名 :");
                scanf("%s", name);
                StartStations = FindStations(name);//输入的始发站地点名文件里面是否有
                if (StartStations<0)
                  {
                    printf("\t\t\t\t\t该路径不存在！\n");
                    printf("\n\t\t\t\t\t");system("pause");system("cls");break;
                  }
                printf("\n\t\t\t\t\t终点站地点名 :");
                scanf("%s", name);
                EndStations = FindStations(name);//输入的终点站地点名文件里面是否有
                if (EndStations<0)
                  {
                    printf("\t\t\t\t\t该路径不存在！\n");
                    printf("\n\t\t\t\t\t");system("pause");system("cls");break;
                  }
                Minpath(StartStations,EndStations, Path); // 计算最少的站数
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;
            //查询列车号
             case 6:
                Readfile();
                printf("\t\t\t\t\t输入要查询的列车号 :");
                scanf("%s", name);
                if(Search(name)==0)
                printf("\t\t\t\t\t该列车号不存在！");
                printf("\n\t\t\t\t\t");system("pause");system("cls");break;

             default:printf("\t\t\t\t\t请输入有效数字！");
             printf("\n\t\t\t\t\t");system("pause");system("cls");break;
          }
      }
   }
}

