
typedef char elemtype;
#define maxsize 100
typedef struct
{
  elemtype data[maxsize];
  int front,rear;
}SeqQueue;
SeqQueue *InitQueue()
{
   SeqQueue *Q;
   Q=(SeqQueue *)malloc(sizeof(SeqQueue));
   Q->front=Q->rear=0;
   return Q;
}
int EmptyQueue (SeqQueue *Q)
 {
    if(Q->front==Q->rear) return 1;
    else return 0;
 }
void EnQueue(SeqQueue *Q,elemtype x)
 {
    if ((Q->rear+1)% maxsize==Q->front)
    printf ("overflow!");
    else
    {
       Q->data[Q->rear]=x;
      Q->rear=(Q->rear+1)% maxsize;
    }
 }
void OutQueue(SeqQueue*Q,elemtype *x)
{
  if(Q->front==Q->rear)
  printf ("underflow!");
  else
  {
   *x=Q->data[Q->front];
   Q->front=(Q->front+1) % maxsize;

   }
}
int GetQueue(SeqQueue *Q, elemtype *x)
{
    if(Q->front==Q->rear)
        return 0;
    else
    {
        *x=Q->data[Q->front];
        return 1;
    }
}