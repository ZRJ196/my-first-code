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