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
//最长公共子序列
//给定一个长度为n,m的序列A B求一个最长的公共子序列LCS
int LCS(string s1,string s2)//计算LCS的长度并获取该串
{
  int n=s1.size();
  int m=s2.size();
  vector<vector<int>>dp(n+1,vector<int>(m+1,0));
  for(int i=1;i<=n;i++)
  {
    for(int j=1;j<=m;j++)
    {
        if(s1[i-1]==s2[j-1])
        {
            dp[i][j]=dp[i-1][j-1]+1;
        }
        else{
            dp[i][j]=max(dp[i-1][j],dp[i][j-1]);
        }
    }
  }
  //以上是dp部分，dp[n][m]就是最大值，以下是回溯找子串
  string res;
  int i=n;
  int j=m;
  while(i>0&&j>0)
  {
    if(s1[i-1]==s2[j-1])
    {
        res.push_back(s1[i-1]);
        i--;
        j--;
    }
    else if(dp[i-1][j]>dp[i][j-1])
    {
        i--;
    }
    else{
        j--;
    }
  }
  reverse(res.begin(),res.end());//反转字符串
  return 0;
}
//最长不下降子序列LNDS或LIS
void LNDS()//简而言之，算法的原理就是对于每一个结尾的元素a,判断所有a之前的元素是不是大于它，每一次a之前的元素判断完了要更新最大长度len
{
    int n;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    vector<int>dp(n,1);//dp[i]：以a[i]为结尾的序列的LNDS
    int max_len=1;
    for(int i=1;i<n;i++)
    {
        for(int j=0;j<i;j++)
        {
            if(a[j]<=a[i])
            {
                dp[i]=max(dp[i],dp[j]+1);
            }
        }
        max_len=max(max_len,dp[i]);
    } 
}
void zreo_one_bag()//01背包特点是每个物品只能选一次
{
   int n,V;
   cin>>n>>V;//n是物品数量 V是背包体积
   vector<int>v(n+1);//每个物品体积和价值
   vector<int>w(n+1);
   for(int i=1;i<=n;i++)
   {
    cin>>v[i]>>w[i];
   }
   vector<int>dp(V+1,0);//dp[j]表示体积上限为j的背包能装的最大价值 j不表示实际体积 表示的是体积上限
   for(int i=1;i<=n;i++)//v[i]表示当前选择的物品体积
   {
    for(int j=V;j>=v[i];j--)
    {
        dp[j]=max(dp[j],dp[j-v[i]]+w[i]);//注意 当题目要求不小于体积V时用min
    }
   }//dp[v]即答案
}
//注意 完全背包问题（每个物品可以多次选）就是把内层循环由逆序改为顺序即可
void tot_bag()
{
    int n,V;
   cin>>n>>V;//n是物品数量 V是背包体积
   vector<int>v(n+1);//每个物品体积和价值
   vector<int>w(n+1);
   for(int i=1;i<=n;i++)
   {
    cin>>v[i]>>w[i];
   }
   vector<int>dp(n+1,0);//dp[j]表示体积上限为j的背包能装的最大价值 j不表示实际体积 表示的是体积上限
   for(int i=1;i<=n;i++)
   {
    for(int j=v[i];j<=V;j++)
    {
        dp[j]=max(dp[j],dp[j-v[i]]+w[i]);
    }
   }//dp[v]即答案
}
//二维费用背包 背包有两个限制条件
void two_div_bag()
{
   int n,V,M;//V M分别为体积和重量上限
   cin>>n>>V>>M;
   vector<int>v(n+1),m(n+1),w(n+1);
   for(int i=1;i<=n;i++)
   {
    cin>>v[i]>>m[i]>>w[i];
   }
   vector<vector<int>>dp(n+1,vector<int>(M+1));//dp[j][k]表示体积上限为j重量上限为k时的最大价值
   for(int i=1;i<=n;i++)
   {
    for(int j=V;j>=v[i];j--)
    {
        for(int k=M;k>=m[i];k--)
        {
            dp[j][k]=max(dp[j][k],dp[j-v[i]][k-m[i]]+w[i]);
        }
    }
   }
   //dp[V][M]即最大价值
}
//多重背包，每样物品有一个数量，看作是k个相同的物品每个都可以选或者不选，就转化为01背包
void duo_chong_bag()
{
    int n,V;
    cin>>n>>V;
    vector<int>v(n+1),w(n+1),cnt(n+1),dp(V+1,0);
    for(int i=1;i<=n;i++)
    {
        cin>>v[i]>>w[i]>>cnt[i];
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=V;j>=v[i];j--)
        {
            for(int k=1;k<=cnt[i]&&k*cnt[i]<=j;k++)
            {
                dp[j]=max(dp[j],dp[j-k*cnt[i]]+k*w[i]);
            }
        }
    }
}
//多重背包优化，将物品数量二进制拆分为1，2，4......个，转化为01背包问题
void duo_chong_bag_pro()
{
    struct viritem{
      int v,w;
    };
    int n, V;
    cin >> n >> V;
    vector<viritem> items;  // 存储拆分后的虚拟物品
    vector<int> dp(V + 1, 0);
    for(int i=0;i<n;i++)
    {
        int v,w,cnt;
        cin>>v>>w>>cnt;
        for(int k=1;k<=cnt;k*=2)
        {
            items.push_back({v*k,w*k});
            cnt-=k;
        }
        if(cnt>0)
        {
            items.push_back({v*cnt,w*cnt});
        }
    }
    for(auto &item:items)
    {
      int v=item.v;
      int w=item.w;
      for(int j=V;j>=v;j--)
      {
        dp[j]=max(dp[j],dp[j-v]+w);
      }
    }
}
//混合背包，将01背包，完全背包，多重背包分类计算
void mix_bag()
{
    struct Item {
    int v, w, type, cnt;
};
    int n, V;  // n:物品种类数，V:背包容量
    cin >> n >> V;
    vector<Item> items;
    vector<int> dp(V + 1, 0);

    // 读取物品信息
    for (int i = 0; i < n; i++) {
        int v, w, type, cnt = 0;
        cin >> v >> w >> type;
        if (type == 2) {  // 多重背包需要输入数量
            cin >> cnt;
        }

        // 处理不同类型的物品
        if (type == 0) {  // 01背包：直接加入
            items.push_back({v, w, 0, 1});
        } else if (type == 1) {  // 完全背包：标记类型，后续正序处理
            items.push_back({v, w, 1, 0});
        } else if (type == 2) {  // 多重背包：二进制拆分
            // 二进制拆分：将cnt拆分为1,2,4,...,剩余数
            for (int k = 1; k <= cnt; k *= 2) {
                items.push_back({v * k, w * k, 0, 1});  // 拆分为01背包物品
                cnt -= k;
            }
            if (cnt > 0) {
                items.push_back({v * cnt, w * cnt, 0, 1});
            }
        }
    }

    // 混合背包核心DP
    for (auto &item : items) {
        int v = item.v, w = item.w;
        if (item.type == 0) {  // 01背包/拆分后的多重背包：倒序
            for (int j = V; j >= v; j--) {
                dp[j] = max(dp[j], dp[j - v] + w);
            }
        } else if (item.type == 1) {  // 完全背包：正序
            for (int j = v; j <= V; j++) {
                dp[j] = max(dp[j], dp[j - v] + w);
            }
        }
    }

}
void count_road_dp()//计数dp的一种，网格路径计数，只能从左上格子到右下格子，有几种方案
{
   int mod=1e9+9;
   int n,m;
   cin>>n>>m;
   vector<vector<int>>dp(n,vector<int>(m,0));
   for(int i=0;i<n;i++)
   {
    dp[i][0]=1;
   }
   for(int j=0;j<m;j++)
   {
    dp[0][j]=1;
   }
   for(int i=1;i<n;i++)
   {
    for(int j=1;j<m;j++)
    {
        dp[i][j]=(dp[i-1][j]+dp[i][j-1])%mod;//如果(a,b)有障碍,dp[a][b]=0
    }
   }
   //输出dp[n-1][m-1]即可
}
//区间dp 例如计算 有 n 堆石子排成一行，每次合并相邻的两堆石子，合并代价为两堆石子数量之和，求合并成一堆的最小 / 最大总代价。
void stone_dp()
{
    const int INF=INT_MAX/2;
    int n;
    cin >> n;
    vector<int> stones(n + 1); // 石子数量，下标1~n
    for (int i = 1; i <= n; i++) cin >> stones[i];

    // 前缀和：快速计算区间[i,j]的石子总数
    vector<int> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) pre[i] = pre[i - 1] + stones[i];

    // dp[i][j]：合并区间[i,j]的石子成一堆的最小代价
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, INF));

    // 边界：单个石子无需合并，代价为0
    for (int i = 1; i <= n; i++) dp[i][i] = 0;
    for (int len = 2; len <= n; len++) { // len：区间长度（从2到n）
        for (int i = 1; i + len - 1 <= n; i++) { // i：区间起点
            int j = i + len - 1; // j：区间终点
            // 枚举分割点k，将[i,j]拆分为[i,k]和[k+1,j]
            for (int k = i; k < j; k++) {
                // 转移逻辑：左区间代价 + 右区间代价 + 合并当前两堆的代价
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + pre[j] - pre[i - 1]);
            }
        }
    } 
}


int main()
{
    
}