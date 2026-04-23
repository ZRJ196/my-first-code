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
void pre_in(string pre,string in)//输入二叉树的前中序遍历，得到后序遍历，同理可以写出中后序遍历得到前序的代码，只需要以后序的最后一个为根，把递归顺序修改即可
{
    if(pre.empty())
    {
        return;
    }
    char root=pre[0];
    int k=in.find(root);
    pre.erase(pre.begin());
    string pre_l=pre.substr(0,k);
    string pre_r=pre.substr(k);
    string in_l=in.substr(0,k);
    string in_r=in.substr(k+1);
    pre_in(pre_l,in_l);
    pre_in(pre_r,in_r);
    cout<<root;
}
void in_post(string in,string post)//由中后序遍历得到前序遍历
{
    if(post.empty())
    {
        return;
    }
    char root=post[post.size()-1];
    int k=in.find(root);
    post.erase(post.end()-1);
    string post_l=post.substr(0,k);
    string post_r=post.substr(k);
    string in_l=in.substr(0,k);
    string in_r=in.substr(k+1);
    cout<<root;
    in_post(in_l,post_l);
    in_post(in_r,post_r);
}
void pre_post(string s1,string s2)//根据前序和后序确定中序的个数，核心是求只有一个子节点的节点个数k，2^k就是个数，因为单个节点可能是左节点也可能是右节点
//且如果一个根节点有两个子节点，那么前序中根节点的下一位必是左孩子，后序中根节点的前一位必是右孩子，在元素均不相同时根节点必然不是要求的k中的一个，如果根节点
//只有一个孩子，那么前序中根节点的下一位和后序中根节点的下一位是同一个节点，因此就是k中的一个
{
    int cou=0;
    for(int i=0;i<s1.size();i++)
    {
        for(int j=1;j<s2.size();j++)
        {
            if(s1[i]==s2[j]&&s1[i+1]==s2[j-1])//核心判断，找到根节点且根节点前序后的子节点和后序前的子节点相同
            {
              cou++;  
            }
        }
    }
    cout<<pow(2,cou);
}



/// //////////二叉树的建立和遍历
struct Tree {
    char me;
    Tree* left;
    Tree* right;
    // 带默认参数的构造函数
    Tree(char w = 0) : me(w), left(nullptr), right(nullptr) {}
};
// 前序遍历（递归实现：根→左→右）
void preOrder(Tree* root) {
    if (root == nullptr) {
        return; // 空节点直接返回
    }
    cout << root->me; // 访问当前节点
    preOrder(root->left); // 遍历左子树
    preOrder(root->right); // 遍历右子树
}

// 递归释放所有节点内存（避免内存泄漏）
void freeTree(Tree* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left); // 先释放左子树
    freeTree(root->right); // 再释放右子树
    delete root; // 最后释放当前节点
    root = nullptr; // 避免野指针
}
void create_tree()//
{
map<char, Tree*> nodeMap; // 存储节点：字符→节点指针（快速查找）
    Tree* root = nullptr; // 根节点指针
    int n;
    cin >> n; // 读取节点数
    for (int i = 0; i < n; ++i) {
        char parent, leftChild, rightChild;
        cin >> parent >> leftChild >> rightChild; // 读取父节点和左右孩子

        // 1. 处理父节点：若不存在则创建
        if (nodeMap.find(parent) == nodeMap.end()) {
            nodeMap[parent] = new Tree(parent);
        }
        Tree* currParent = nodeMap[parent];

        // 2. 处理左孩子（不是*则创建/关联）
        if (leftChild != '*') {
            if (nodeMap.find(leftChild) == nodeMap.end()) {
                nodeMap[leftChild] = new Tree(leftChild);
            }
            currParent->left = nodeMap[leftChild];
        }

        // 3. 处理右孩子（不是*则创建/关联）
        if (rightChild != '*') {
            if (nodeMap.find(rightChild) == nodeMap.end()) {
                nodeMap[rightChild] = new Tree(rightChild);///////////////////new 动态分配堆内存，存储一个对象，并返回该内存的指针，delete用于释放内存
            }
            currParent->right = nodeMap[rightChild];
        }

        // 4. 第一个节点即为根节点（题目保证）
        if (i == 0) {
            root = currParent;
        }
    }

    // 输出前序遍历结果
    preOrder(root);
    cout << endl;

    // 释放所有节点内存
    freeTree(root);
    nodeMap.clear(); // 清空map（此时指针已释放，map仅存无效键，清空不影响）
}
void level_order(Tree*root)//二叉树的层序遍历，即bfs遍历
{
   if(root==nullptr)
   {
    return;
   }
   queue<Tree*>q;
   q.push(root);
   while(!q.empty())
   {
      Tree*cur=q.front();
      q.pop();
      cout<<cur->me;
      if(cur->left!=nullptr)
      {
        q.push(cur->left);
      }
      if(cur->right==nullptr)
      {
        q.push(cur->right);
      }
   }
   Tree*root=new Tree('A');
   root->left=new Tree('b');
}
//树的直径，指树中任意两个节点最长的路径 两种求法：对于没有负权边的树，用两次dfs法（一次dfs必然找到直径的一端，下一次必然找到另一端），有负权边的树用树形dp法
int max_dist;//记录最远距离
Tree*far_node;//记录最远节点
void tree_dfs(Tree*cur,Tree* start,int depth)
{
  if(cur==nullptr)
  {
    return;
  }
  if(depth>max_dist)
  {
    max_dist=depth;
    far_node=cur;
  }
  tree_dfs(cur->left,start,depth+1);
  tree_dfs(cur->right,start,depth+1);
}

int double_dfs(Tree*root)
{
  if(root==nullptr)
  {
    return;
  }
  max_dist=0;
  far_node=root;
  tree_dfs(root,root,0);
  max_dist=0;
  tree_dfs(far_node,far_node,0);
  return max_dist;
}
//树形dp法 分两步 先求一个节点向下的最长路径，再树形dp，用到后序遍历
int max_diameter;//直径
int tree_dp(Tree*cur)//dp[u]是任意节点到子节点的最长路径，u的子节点是l,r，那么经过u的最长路径长是dp[l]+dp[r]+2
{
   if(cur==nullptr) return -1;
   int left_dp=tree_dp(cur->left);
   int right_dp=tree_dp(cur->right);
   int cur_max=left_dp+right_dp+2;
   if(cur_max>max_diameter) max_diameter=cur_max;
   return max(left_dp,right_dp)+1;//u向下的最长路径是l,r最大向下路径+1
}
int Tree_diameter_dp(Tree*root)
{
   if(root==nullptr) return 0;
   max_diameter=0;
   tree_dp(root);
   return max_diameter;
}
//树的重心，将某一节点删除后剩下的连通分量中最大节点数最小，则为重心，可能有1个或两个
int total_nodes;//总节点个数
int min_max_component;//记录节点max_conponent的最小值
Tree* tree_centroid;//重心
//计算总节点数
int sum_nodes(Tree*root)
{
    if(root==nullptr) return 0;
    return 1+sum_nodes(root->left)+sum_nodes(root->right);
}
int dfs_find_centroid(Tree*cur)
{
    if(cur==nullptr) return 0;
    int left_size=dfs_find_centroid(cur->left);//记录当前节点的左子树节点数
    int right_size=dfs_find_centroid(cur->right);//记录当前节点的右子树节点数
    int cur_sub_size=1+left_size+right_size;//记录当前子树总节点数，包括节点自己
    int max_component=0;//记录当前节点被删除后各个连通分量的最大节点数
    max_component=max(max_component,left_size);
    max_component=max(max_component,right_size);
    max_component=max(max_component,total_nodes-cur_sub_size);//分别是左子树和右子树和父节点的连通树
    if(min_max_component>max_component)//如果max_component最小 
    {
        min_max_component=max_component;
        tree_centroid=cur;
    }
    else if(max_component==min_max_component)//如果存在第二个重心
    {
        cout<<"the second centroid"<<cur->me;
    }
    return cur_sub_size;
}
//总的封装函数
Tree*find_centroid_bydfs(Tree*root)
{
    if(root==nullptr) return nullptr;
    int total_nodes=sum_nodes(root);
    int min_max_component=0x3f3f3f3f;
    tree_centroid=nullptr;
    dfs_find_centroid(root);
    return tree_centroid;
}
//树形dp法，原理和dfs法类似
int find_centroid_bydp(Tree*cur)//dp值表示节点子树的总节点数
{
    if(cur==nullptr) return 0;
    int left_dp=find_centroid_bydp(cur->left);
    int right_dp=find_centroid_bydp(cur->right);
    int cur_dp=1+left_dp+right_dp;
    int max_component=0;
    max_component=max(max_component,left_dp);
    max_component=max(max_component,right_dp);
    max_component=max(max_component,total_nodes-cur_dp);
    if(max_component<min_max_component)
    {
        min_max_component=max_component;
    }
    else if(min_max_component=max_component)
    {
        cout<<"the second centroid"<<cur->me;
    }
    return cur_dp;//返回值供父节点使用
}
//最近公共祖先LCA
const int maxn=1e5+5;
const int log_maxn=20;
vector<int>adj[maxn];//邻接表，存储无向边
int depth[maxn];//节点深度
int fa[maxn][log_maxn];//fa[u][k],是u的第2^k个祖先，fa[u][0]是直接父节点，fa[u][1]是第2个，若要得到第3个节点，先跳fa[u'][1],再跳fa[u''][0]即可
void addedge(int u,int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}//添加无向边
void dfs_naive(int root,int par)//root是当前节点 对邻接表和depth初始化
{
  fa[root][0]=par;//par是root的直接父节点，当root为根时，需要初始化一个虚拟节点0作为根节点的父节点
  depth[root]=depth[par]+1;
  for(int v:adj[root])
  {
    if(v!=par) dfs_naive(v,root);
  }
}
//最近公共祖先的朴素算法
int lca_naive(int u,int v)
{
    if(depth[u]<depth[v]) swap(u,v);//保证u的深度更大
    while(depth[u]!=depth[v]) u=fa[u][0];//将u上移 使得和v的深度相同
    if(u==v) return u;//如果v就是u的祖先，直接返回
    while(fa[u][0]!=fa[v][0])
     {
        u=fa[u][0];
        v=fa[v][0];
     }
     return fa[u][0];
}
//倍增算法 和朴素算法一样第一步需要预处理直接父节点深度，第二步是构建倍增数组，第三步用lca算法，不过第一步和第二步是合为一步
void init_lca(int n,int root)//n为节点数
{
    dfs_naive(root,0);//初始化，根节点的父节点设为0
    for(int k=1;k<log_maxn;k++)
    {
        for(int u=1;u<=n;u++)
        {
            fa[u][k]=fa[fa[u][k-1]][k-1];//状态转移，u的第2^k个祖先是u的第2^k-1个祖先的第2^k-1个祖先
        }
    }
}
int lca_binary(int u,int v)
{
    if(depth[u]<depth[v]) swap(u,v);
    for(int k=log_maxn-1;k>=0;k--)
    {
        if(depth[fa[u][k]]>=depth[v])
        {
            u=fa[u][k];
        }
    }
    if(u==v) return u;
    for(int k=log_maxn-1;k>=0;k--)
    {
        if(fa[u][k]!=fa[v][k])
        {
            u=fa[u][k];
            v=fa[v][k];
        }
    }
     return fa[u][0];//循环结束时,u还不是公共节点，它的直接父节点才是
}
//在使用时，记得根节点1的父节点是0，0的深度是0