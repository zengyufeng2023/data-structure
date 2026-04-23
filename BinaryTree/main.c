#include
//#include
#include
typedef struct node
{ int data;
struct node *lchild, *rchild;
}bitree;

bitree *createtree()
{ bitree *bt;
char ch=getchar();
if(ch==',')bt=NULL;
else
{
bt=(bitree*)malloc(sizeof(bitree));
bt->data=ch;
bt->lchild=createtree();
bt->rchild=createtree();
}
return bt;
}
void printtree (bitree *tree, int n)
{
if(tree==NULL)return;
printtree(tree->rchild, n+1);
for(int i=0;i<=n;i++) printf(" ");
printf("---%c \n", tree->data);
printtree(tree->lchild, n+1);
}
//前序
void preorder (bitree *tree)
{
if(tree==NULL)return;
printf ("%c",tree->data);
preorder (tree->lchild) ;
preorder (tree->rchild) ;
}
void inorder (bitree *tree)
{
if(tree==NULL)return;

preorder (tree->lchild);
printf ("%c",tree->data);
preorder (tree->rchild);
}
void postorder (bitree *tree)
{
if(tree==NULL)return;
preorder (tree->lchild);
preorder (tree->rchild);
printf ("%c",tree->data);
}
//深度
int bitreedepth(bitree *tree)
{
if(tree==NULL)return 0;
int depthl=bitreedepth(tree->lchild);
int depthr=bitreedepth(tree->rchild);
if(depthl>depthr)
return depthl+1;
else return depthr+1;
}
//叶子结点数
int bitreeleaf(bitree *bt)
{
if (bt==NULL) return 0;
if (bt->lchild==NULL&&bt->rchild==NULL) return 1;
else return (bitreeleaf(bt->lchild)+bitreeleaf(bt->rchild));
}
//叶子结点
void PreOrder(bitree *T)//先序遍历，输出叶子节点
{
if(T!=NULL)
{
if(T->lchild==NULL&&T->rchild==NULL)
printf("%c ",T->data);
PreOrder(T->lchild);
PreOrder(T->rchild);
}
}
//结点总数
int Count(bitree *T)
{
if(T==NULL)
return 0; //空二叉树结点数为0
else //左右子树结点总数加1
return Count(T->lchild)+Count(T->rchild)+1;
}
int main()
{
bitree *tree;
printf("请输入一叉树的字符序列:");
tree=createtree();
printf("二叉树的输出:\n");
printtree(tree,1);
printf("二叉树的前序遍历:");
preorder(tree);
printf("\n二叉树的中序遍历:");
inorder(tree);
printf("\n二叉树的后序遍历:");
postorder(tree);
int b=bitreedepth(tree);
if(b!=0)
printf("\n二叉树的深度是：%d",b);
else printf("\n深度不存在");
int c=bitreedepth(tree);
if(c!=1&&c!=0)
printf("\n叶子结点数：%d",c);
else printf("\n叶子结点数不存在");
printf("\n叶子结点");
PreOrder(tree);
int d=Count(tree);
if(d!=0)
printf("\n二叉树结点总数:%d",d);
else printf("\n二叉树结点总数不存在");
return 0;

}