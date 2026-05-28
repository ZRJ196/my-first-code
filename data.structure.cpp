#include<iostream>//标准输入输出
#include<cstdio>
#include<cstring>
#include<cstdlib>//qsort快速排序
#include <stddef.h>//size_t定义
//cin和cout输入输出用法 需要iostream头文件,运行速度没有scanf printf快
#include<vector>//STL向量
#include<string>//字符串
#include<list>//链表
#include<set>//集合
#include<map>//映射
#include<queue>//队列
#include<stack>//栈
#include<array>//定长数组
#include<algorithm>//通用算法 排序 搜索
#include <iterator>//迭代器
#include <functional>//函数适配器
#include <fstream>//文件io
#include<numeric>
#include<iomanip>//setprecision()函数，可以保留浮点数几位小数
#include<cmath>
#include<bitset>
#include <utility>
#include<numeric>
#include <climits>
using namespace std;
//并查集,只关心节点之间的关系，不关心节点的具体赋值
void DSU()
{
    //初始化
    struct dsu{
    vector<size_t>pa,size;//size数组用于记录树的节点个数
    explicit dsu(size_t size_):pa(size_),size(size_,1){iota(pa.begin(),pa.end(),0);}//explicit防止隐式转换，强制显式传入，允许dsu d(5),不允许dsu d=5;
    //dsu(size_t size)是表示该结构体在初始化时需要的形式参数 后面：成员1（参数）{初始函数}，成员2（参数）{初始函数}...... 
    //iota 函数在numeric函数中，传入两个迭代器，和一个初始值，将从初始值开始，依次递增1，填充区间内的元素，此时各个节点都是独立的，互相没有关系
    //size数组初始化时每个都是1，因为都是独立的单个节点
    size_t find(size_t x)
    {
        return pa[x]==x?x:find(pa[x]);//查询函数，找根节点
    }
    size_t path_press(size_t x)//路径压缩，查询过程中找到的每个节点都属于该集合，就把所有节点指向根节点，便于查询
    {
        return pa[x]==x?x:pa[x]=path_press(x);//路径压缩是查询过程中绑定的操作，不需分开写两个
    }
    void unite(size_t x,size_t y)//合并两棵树，只需要把一个根节点连到另一个即可，但是显然将节点少的树根接到节点多的树根复杂度小，因此用到启发式合并
    {
       x=find(x);y=find(y);//找xy的根节点
       if(x==y)
       {
        return;//如果x y是同一个根节点，直接返回
       }
       if(size[x]<size[y])swap(x,y);//如果x节点比y少，交换
       pa[y]=x;//x是y的父亲
       size[x]+=size[y];
    }
};
}
void tree_arr()//树状数组 c[x]存储一段区间和，管辖的范围是2^k,k是x的二进制表示中最低位1的位数，2^k是x二进制中最低位1和后面所有0组成的数
{
  //记录 2^k为lowbit,lowbit=x&-x,c[x]范围是[x-lowbit+1,x]，因此idx的父节点是idx+lowbit,子节点是idx-lowbit
  class Fenwicktree{
     private:
     vector<long long>tree;
     public:
     Fenwicktree(int n)
     {
        tree.resize(n+1,0);
     }
     void update(int idx,long long val)//给原数组的idx位置加val
     {
        while(idx<tree.size())
        {
            tree[idx]+=val;
            idx+=idx&-idx;
        }
     }
     long long query(int idx)//查询原数组1~idx的和
     {
        long long res=0;
        while(idx>0)
        {
            res+=tree[idx];
            idx-=idx&-idx;
        }
        return res;
     }
     long long rangequery(int l,int r)//区间查询，查询原数组l~r的和
     {
        return query(r)-query(l-1);
     }
     void rangeupdate(int l,int r,long long val)//区间更新，对原数组l~r的部分加val
     {
        update(l,val);
        update(r+1,-val);
     }
     long long singlequery(int idx)
     {
        return query(idx);
     }
  };
  //注意，这些函数有自己使用的场景，不能混用，update,query,rangequery维护原数组，用于单点更新和区间查询，query的作用是求原数组的1~idx的前缀和
  //rangeupdate,singlequery,query维护差分数组，用于区间更新和单点查询，此时query的作用是求差分数组的1~idx的和
  //差分数组初始化时用rangeupdate(i,i,a),原数组初始化时用update(i,a)
}
//线段树
void SegTree_()//记得初始化arr数组
{
   const int maxn=1e5+5;
   struct seg{
      long long sum[maxn<<2];
      long long lazy[maxn<<2];
      void pushup(long long rt)//向上更新，用子节点的值更新父节点，比如节点1的左右节点是2，3
      {
         sum[rt]=sum[rt<<1]+sum[rt<<1|1];//左节点rt*2(rt<<1),右节点rt*2+1(rt<<1|1)
      }
      void pushdown(int rt,int l,int r)//rt是当前节点编号，l r分别是rt的左右边界
      {
           if(lazy[rt]==0) return;
           int mid=(l+r)>>1;//区间中点
           int left=rt<<1;//左子节点编号
           int right=rt<<1|1;//右子节点编号
           sum[left]+=lazy[rt]*(mid-l+1);//左子区间长度*懒惰标记即总和
           lazy[left]+=lazy[rt];//懒惰标记传给左子节点
           sum[right]+=lazy[rt]*(r-mid);
           lazy[right]+=lazy[rt];
           lazy[rt]=0;//清除标记
      }
      void build(int rt,int l,int r,vector<int>arr)//arr是原数组，初始化：seg.build(1,1,arr.size(),arr)
      {
             lazy[rt]=0;
             if(l==r)
             {
               sum[rt]=arr[l];//对于叶子节点，当前节点rt的sum值就是原数组对应位置的值
               return;
             }
             int mid=(l+r)>>1;
             build(rt<<1,l,mid,arr);//递归构建左右子树 2*rt->[l,mid],2*rt+1->[mid+1,r]
             build(rt<<1|1,mid+1,r,arr);
             pushup(rt);//合并左右子节点修改结果，更新当前节点的sum
      }
      void update(int rt,int l,int r,int L,int R,long long val)//rt是节点，l,r是节点管辖范围，LR是要修改的区间范围 val是值
      {
            //如果节点管辖范围完全再修改范围内
            if(l>=L&&r<=R)
            {
               sum[rt]+=val*(r-l+1);
               lazy[rt]+=val;
               return;
            }
            pushdown(rt,l,r);//将懒惰标记下放，保证节点的sum最新
            int mid=(l+r)>>1;
            if(L<=mid) update(rt<<1,l,mid,L,R,val);//如果[l,mid] [L,R]有交集 [mid+1,r] [L,R]有交集
            if(R>mid) update(rt<<1|1,mid+1,r,L,R,val);
            pushup(rt);//合并左右子节点修改结果
      }
      long long query(int rt,int l,int r,int L,int R)
      {
         if(l>=L&&r<=R)
         {
            return sum[rt];//如果[l,r]在[L,R]内部，直接返回节点sum值
         }
         pushdown(rt,l,r);
         int mid=(l+r)>>1;
         long long res=0;
         if(L<=mid) res+=query(rt<<1,l,mid,L,R);
         if(R>mid) res+=query(rt<<1|1,mid+1,r,L,R);
         return res;
      }
   };
}
///////////////////////////////链表
typedef int Elemtype;
typedef struct node{
	Elemtype data;
	struct node* next;
}node;
//初始化
node* initlist()
{
	node* head = (node*)malloc(sizeof(node));
	head->data = 0;
	head->next = NULL;
	return head;
}
//头插法 每次把元素插在头节点的后面
int inserthead(node* L, Elemtype a)
{
	node* p = (node*)malloc(sizeof(node));//开辟P节点
	p->data = a;//p的数据域为a
	p->next = L->next;//p指针域为L指针域，就是把头节点指向的地址赋给p指向的地址
	L->next = p;//L的指针域指向p
	return 0;
}
//遍历
void listnode(node* L)
{
	node* p = L->next;
	while (p != NULL)
	{
		printf("%d\n", p->data);
		p = p->next;
	}
	printf("\n");
}
//尾插法
node* gettail(node*L)
{
	node* p = L;
	while (p->next != NULL)
	{
		p = p->next;
	}
	return p;//用一个循环来找到尾节点
}
node* inserttail(node* tail, Elemtype a)
{
	node* p = (node*)malloc(sizeof(node));
	p->data = a;//把a赋给p的数据域
	tail->next = p;//令尾节点指向新节点p
	p->next = NULL;//令p的指针域为空，成为新的尾节点
	return p;
}
//指定位置插入元素
int insertnode(node* L, int pos, Elemtype a)
{
	node* p = L;
	int i = 0;
	while (i < pos - 1)
	{
		p = p->next;
		i++;
		if (p == NULL)
		{
			return 0;
		}
	}//通过循环找到目标位置的前置节点
	node* q = (node*)malloc(sizeof(node));
	q->data = a;
	q->next = p->next;//新节点q要指向p原来指向的节点
	p->next = q;//p节点指向新节点q完成插入元素
	return 1;
}
//删除节点
int deletenode(node*L,int pos)
{
	node* p = L;
	int i = 0;
	while (i < pos - 1)
	{
		p = p->next;
		i++;
		if (p == NULL)
		{
			return 0;
		}
	}//找到目标位置的前置节点
	if (p->next == NULL)
	{
		printf("删除位置错误\n");
		return 0;
	}
	node* q = p->next;//p指向q
	p->next = q->next;//p指向q原来指向的节点，整个链表不再链接p
	free(q);
	return 1;
}
//获取链表长度
int listlength(node* L)
{
	node* p = L->next;
	int len = 0;
	while (p != NULL)
	{
		p = p->next;
		len++;
	}
	return len;
}
//释放链表，但是保留头节点
void freelist(node* L)
{
	node* p = L->next;
	node* q;
	while (p != NULL)
	{
		q = p->next;
		free(p);
		p = q;
	}
	L->next = NULL;
}

/////////////////////顺序表
#define MAXSIZE 100
typedef struct Seqlist {
	int data[MAXSIZE];
	int length;
}Seqlist;//顺序表定义
//顺序表的初始化
void initlist(Seqlist*L)
{
	L->length = 0;
}
//尾部添加元素
 int addElem(Seqlist* L, Elemtype a)
{
	if (L->length >=MAXSIZE)
	{
		printf("顺序表已经满了");
		return 0;
	}
	L->data[L->length] = a;
	L->length++;
	return 1;
};
 //遍历
 int listElem(Seqlist*L)
 {
	 for (int i = 0; i < L -> length; i++)
	 {
		 printf("%d", L->data[i]);
	 }
	 return 1;
 }
//冒泡排序
 void bubble_sort(Seqlist* L, int sz)
{
	int i = 0;
	for (i = 0; i < L->length; i++)
	{
		int flag = 1;
		for (int j = 0; j < L->length - i-1; j++)
		{
			if (L->data[j] > L->data[j + 1])
			{
				int tmp = L->data[j];
				L->data[j] = L->data[j + 1];
				L->data[j + 1] = tmp;
				flag = 0;
			}
		}
		if (flag == 1)
		{
			break;
		}
	}
}
 //获取顺序表长度
 int get_length(Seqlist*L)
 {
	 int t = L->length;
	 return t;
 }
 //将一个数插入一个递增的顺序表中
 int insertlist(Seqlist* L, Elemtype x)
 {
	 if (L->length >= MAXSIZE)
	 {
		 printf("顺序表满了");
			 return 0;
	 }
	 int i;
	 for ( i = 0; i < L->length; i++)
	 {
		 if (L->data[i] > x)
		 {
			 break;
		 }
	 }
	 for (int j = L->length; j > i; j--)
	 {
		 L->data[j] = L->data[j - 1];
	 }
	 L->data[i] = x;
	 L->length++;
 }
 //将顺序表中的元素排序且插入一个数使其仍然排序不变
 void bubble_insert(Seqlist*L,Elemtype x)
 {
	 bubble_sort(L, get_length(L));
	 insertlist(L, x);
 }
 /// @brief //////////////////////////////////////////////栈
 typedef struct stackt{
	int data[MAXSIZE];
	int top;
}stack;
//栈初始化
void initstack(stackt* S)
{
	S->top = -1;
}
//判断是否为空
int isEmpty(stackt*S)
{
	if (S->top == -1)
	{
		printf("空的");
			return 1;
	}
	else return 0;
}
//进栈
int push(stackt* S,Elemtype a)
{
	if (S->top > MAXSIZE - 1)
	{
		printf("满了");
		return 0;
	}
	S->top++;
	S->data[S->top] = a;
	return 1;
}
//出栈
int pop(stackt* S,Elemtype*b)
{
	if (S->top == -1)
	{
		printf("空的");
		return 0;
	}
	*b = S->data[S->top];
	S->top--;
	return 1;//所谓删除数据并非真的删除，只是覆盖
}
//获取栈顶元素
int get_top(stackt* S, Elemtype* e)
{
	if (S->top == -1)
	{
		printf("空的");
		return 0;
	}
	*e = S->data[S->top];
	printf("%d", S->data[S->top]);
	return 1;
}

/// @brief /////////////////////////////////////链栈
typedef struct stackl {
	Elemtype data;
	struct stackl* next;
};
//初始化
stackl* initstack()
{
	stackl* s = (stackl*)malloc(sizeof(stackl));
	s->data = 0;
	s->next = NULL;
	return s;
}
//判断是否为空
int isEmpty(stackl*s)
{
	if (s->next == NULL)
	{
		printf("是空的");
		return 1;
	}
	else return 0;
}
//进栈
int push(stackl* s, Elemtype a)
{
	stackl* p = (stackl*)malloc(sizeof(stackl));
	p->data = a;
	p->next = s->next;
	s->next = p;
	return 1;
}
//出栈
int pop(stackl* s, Elemtype*e)
{
	if (s->next == NULL)
	{
		printf("空的");
		return 0;
	}
	*e = s->next->data;
	stackl* q = s->next;
	s->next = q->next;
	free(q);
	return 1;
}
//获取栈顶元素
int get_top(stackl*s,Elemtype*e)
{
	if (s->next == NULL)
	{
		printf("empty");
		return 0;
	}
	*e = s->next->data;
	printf("%d", *e);
	return 1;
} 
/// @brief ///////////////////////////////////////////////////队列
typedef struct queuet {
	Elemtype data[MAXSIZE];
	int front;
	int rear;
}queuet;
//初始化
void initqueue(queuet* q)
{
	q->front = 0;
	q->rear = 0;
}
//判断是否为空
int isEmpty(queuet* q)
{
	if (q->front == q->rear)
	{
		printf("空的\n");
		return 1;
	}
	else return 0;
}
//出队
int dequeue(queuet* q)
{
	if (q->front == q->rear)
	{
		printf("空的\n");
		return 0;
	}
	int a = q->data[q->front];
	q->front++;
	return a;
}
//队尾满了。调整队列
int queuefull(queuet* q)
{
	if (q->front > 0)
	{
		int step = q->front;
		for (int i = q->front; i <= q->rear; ++i)
		{
			q->data[i - step] = q->data[i];
			q->front = 0;
			q->rear = q->rear - step;
			return 1;//意义是当队尾达到上限而队头由于元素出队而使得队列未满时，将对头调整至头使得空的位置在尾部
		}
	}
	else 
	{
		printf("确实满了");
		return 0;
	}
}
//入队
int equeue(queuet* q,Elemtype a)
{
	if (q->rear > MAXSIZE)
	{
		if (!queuefull(q))
		{
			return 0;
		}
	}
	q->data[q->rear] = a;
	q->rear++;
	return 1;
}
//获取队头元素
int gethead(queuet* q, Elemtype *a)
{
	if (q->front == q->rear)
	{
		printf("空的\n");
		return 0;
	}
	*a = q->data[q->front];
	printf("%d", q->data[q->front]);
	return 1;
}

/// @brief //////////////////////////////////循环队列
typedef struct queues {
	int data[MAXSIZE];
	int front;
	int rear;
}queues;
void initqueue(queues* q)
{
	q->front = 0;
	q->rear = 0;
}
//入队
int equeue(queues* q,Elemtype a)
{
	if ((q->rear + 1) % MAXSIZE == q->front)
	{
		printf("满了");
		return 0;

	}
	q->data[q->rear] = a;
	q->rear = (q->rear + 1) % MAXSIZE;
}
//出队
int dqueue(queues* q, Elemtype* a)
{
	if (q->front == q->rear)
	{
		printf("空的");
		return 0;
	}
	*a = q->data[q->front];
	q->front = (q->front + 1) % MAXSIZE;
}
//打印队头元素
int print_front(queues* q)
{
	printf("%d", q->data[q->front]);
	return 1;
}


/// @brief //////////////////////////////////////链式队列
typedef struct queuenode {
	Elemtype data;
	struct queuenode* next;
}queuenode;
typedef struct queuel {
	queuenode* front;
	queuenode* rear;
};
//初始化
queuel* initqueue()
{
	queuel* q = (queuel*)malloc(sizeof(queuel));
	queuenode* node = (queuenode*)malloc(sizeof(queuenode));
	node->data = 0;
	node->next = NULL;
	q->front = node;
	q->rear = node;
	return q;
}
//判断是否为空
int isEmpty(queuel* q)
{
	if (q->front == q->rear)
	{
		printf("空的");
		return 1;
	}
	else {
		return 0;
	}
}
//入队
void equeue(queuel* q, Elemtype a)
{
	queuenode* node = (queuenode*)malloc(sizeof(queuenode));
	node->data = a;
	node->next = NULL;
	q->rear->next = node;
	q->rear = node;

}
//出队
int dequeue(queuel* q, Elemtype* a)
{
	queuenode* node = q->front->next;
	*a = node->data;
	q->front->next = node->next;
	if (q->rear == node)
	{
		q->rear = q->front;
		free(node);
		return 1;
	}
}
//获取队头
int gethead(queuel* q)
{
	if (isEmpty(q))
	{
		printf("空的\n");
		return 0;
	}
	printf("%d", q->front->next->data);
}

/// @brief /////////////////////////////////////二叉树
typedef char Elemtypes;
typedef struct treenode {
	Elemtypes data;
	treenode* lchild;
	treenode* rchild;
};
//创建根节点
treenode* root_char(Elemtypes a)
{
	treenode* root = (treenode*)malloc(sizeof(treenode));
	root->data = a;
	root->lchild = NULL;
	root->rchild = NULL;
	return root;
}
//给二叉树的左孩子赋值
treenode*left_char(treenode*root,Elemtypes a)
{
	treenode* t = (treenode*)malloc(sizeof(treenode));
	t->data = a;
	root->lchild = t;
	t->lchild = NULL;
	t->rchild = NULL;
	return t;
}
//给右孩子赋值
treenode* right_char(treenode* root, Elemtypes a)
{
	treenode* t = (treenode*)malloc(sizeof(treenode));
	t->data = a;
	root->rchild = t;
	t->lchild = NULL;
	t->rchild = NULL;
	return t;
}
//前序遍历
void preorder(treenode* root)
{
	if (root == NULL)
	{
		return;
	}
	printf("%c", root->data);
	preorder(root->lchild);
	preorder(root->rchild);
}
//中序遍历
void inorder(treenode* root)
{
	if (root == NULL)
	{
		return;
	}
	inorder(root->lchild);
	printf("%c", root->data);
	inorder(root->rchild);
}
//后序遍历
void lastorder(treenode* root)
{
	if (root == NULL)
	{
		return;
	}
	lastorder(root->lchild);
	lastorder(root->rchild);
	printf("%c", root->data);
}
//线索二叉树
typedef struct threadnode {
	Elemtypes data;
	struct threadnode* lchild;
	struct threadnode* rchild;
	int ltag;
	int rtag;
};
//创建树
char str[] = "ABDH##I##EJ###CF##G##";
int idx = 0;
threadnode prev;
void create_tree(threadnode* t)
{
	Elemtypes ch;
	ch = str[idx++];
	if (ch == '#')
	{
		t = NULL;
	}
	else {
		t = (threadnode*)malloc(sizeof(threadnode));
		t->data = ch;
		create_tree(t->lchild);
		if (t->lchild != NULL)
		{
			t->ltag = 0;
		}
		create_tree(t->rchild);
		if (t->rchild != NULL)
		{
			t->rtag = 0;
		}
	}
}