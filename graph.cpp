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
void graph()//图的邻接矩阵存储和邻接表存储
{
  //邻接矩阵存储 用一个二维数组记录图 下标表示编号 数组的赋值表示是否有边和权值，只用于没有重边的情况 查找方便，但是多用于稠密图 少用在稀疏图
                //用一个vis数组记录是否访问
  //                  int n,m;              
//               vector<bool> vis;
//          vector<vector<bool>> adj;

//         bool find_edge(int u, int v) { return adj[u][v]; } 找到u v是否有边

//         void dfs(int u) {        //找到和u连通的节点
  //           if (vis[u]) return;
  //             vis[u] = true;
  //           for (int v = 1; v <= n; ++v) {
    //           if (adj[u][v]) {
      //             dfs(v);
    //                    }
  //                      }
//                       }
//                   
//      邻接表存储  外层数组下标表示一个节点 内层数组存储该节点的终点
//                  int n,m;'
//                 vector<bool>vis;
//               vector<vector<int>>adj;
//              bool find_edge(int u,int v)
//                 {
//                   for(int i=0;i<adj[u].size();i++)
//                     {    if(adj[u][i]==v) return true;}
//                             return false;}// u v间是否有边
//                    void dfs(int u)
//              {if(vis[u])
//                      return;}
//                   vis[u]=true;
//                for(int i=0;i<adj[u].size();i++) dfs(adj[u][i]); 遍历u的所有可达节点
//            
//         反向建图 可以建立终点到起点的图，便于求出到达最大编号点的问题
//
//
//
}
void topo()//拓扑排序 在有向无环图中将所有的节点排成一个线性序列，使得在对于每一边u->v，都有u排在v前，入度就是节点有几条作为终点的边
{           
     //有两种实现方式 kahn算法为核心 dfs算法为补充 ,kahn算法可以判断是否有拓扑序，即是否有环
}
bool kahn(int n)//n为节点数
{
   //算法思想  入度为0的节点入队，出队时遍历它的邻接节点并把度-1，若度为0则入队，最后统计拓扑序
   vector<vector<int>> adj;   // 动态邻接表
vector<int> in_degree;     // 动态入度数组
vector<int> topo;          // 拓扑序数组
queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (int v : adj[u]) {
            in_degree[v]--;
            if (in_degree[v] == 0) {
                q.push(v);
            }
        }
    }

    return topo.size() == n;
}
//拓扑排序可以配合动态规划解决最长路问题
void long_length()
{
    int n, m;
    cin >> n >> m;

    // 邻接表：adj[u] 存储 pair<邻接顶点v, 边权w>
    vector<vector<pair<int, int>>> adj(n + 1);
    // 入度数组，记录每个顶点的入度
    vector<int> in_degree(n + 1, 0);

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].emplace_back(v, w);
        in_degree[v]++;
    }

    // 2. 拓扑排序（队列实现，Kahn算法）
    queue<int> q;
    vector<int> topo_order; // 存储拓扑排序结果

    // 初始化队列：将所有入度为0的顶点加入
    for (int i = 1; i <= n; ++i) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo_order.push_back(u); // 加入拓扑序列

        // 遍历u的所有邻接顶点，更新入度
        for (auto &edge : adj[u]) {
            int v = edge.first;
            in_degree[v]--;
            if (in_degree[v] == 0) {
                q.push(v);
            }
        }
    }

    // 3. 动态规划求解最长路径
    vector<long long> dp(n + 1, LLONG_MIN); // 用long long避免溢出
    dp[1] = 0; // 起点1到自身的最长路径长度为0

    for (int u : topo_order) {
        if (dp[u] == LLONG_MIN) {
            continue; // 该顶点无法从起点1到达，跳过
        }
        // 遍历u的邻接边，更新后续顶点的最长路径
        for (auto &edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            if (dp[v] < dp[u] + w) {
                dp[v] = dp[u] + w;
            }
        }
    }

    // 4. 输出结果
    if (dp[n] == LLONG_MIN) {
        cout << -1 << endl;
    } else {
        cout << dp[n] << endl;
    }
}
void floyd() //该算法可用于求任意两个点间的最短路 复杂度高 适用于任何图 不管边权正负 有向和无向 但最短路必须存在,唯一是不能有负值环
{
   const int maxn=505;
   const int INF=0x3f3f3f3f;
   int dist[maxn][maxn];//dist[i][j]表示i到j的最短路
   int n,m;
   memset(dist,0x3f,sizeof(dist));
   for(int i=1;i<=n;i++)
   {
    dist[i][i]=0;//自己到自己的最短路为0
   }
   for(int i=0;i<m;i++)
   {
    int u,v,w;
    cin>>u>>v>>w;//分别表示起点 终点 权
    dist[u][v]=min(dist[u][v],w);
    dist[v][u]=min(dist[v][u],w);//无向图需要两段代码 有向图只需要前面一句即可 用min函数的意义在于两个节点间可以有两条权值不同的边 应该记录小的那条
   }
   for(int k=1;k<=n;k++)
   {
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(dist[i][k]==INF||dist[k][j]==INF) continue;
           dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);
        }
    }
   }
}
bool bellman_ford() //返回判断是否存在负权环，有负权环则不存在最短路
{
   int maxn=1e4+5;
   const int INF=0x3f3f3f3f;
   struct Edge{
   int u,v,w;
   };
   vector<Edge>edges;
   int dist[maxn];//存储start到i的最短路
   int n,m,start;//start 是最短路的起点
   memset(dist,0x3f,sizeof(dist));
   dist[start]=0;
   for(int i=1;i<=n-1;i++)
    {
        bool update=false;
        for(auto e:edges)
        {
            int u=e.u,v=e.v,w=e.w;
            if(dist[u]!=INF&&dist[v]>dist[u]+w)
            {
                dist[v]=dist[u]+w;
            }
            update=true;
        }
        if(!update)
        {
           break;
        }
    }//松弛部分

    for(auto e:edges)
    {
        int u=e.u,v=e.v,w=e.w;
        if(dist[u]!=INF&&dist[v]>dist[u]+w)
          {
            return true;//存在负权环返回true
          }
    }
    return false;
}

bool SPFA()//SPFA是bellman_ford的队列优化算法 核心是松弛操作：即已知u->v的权和dist[u],若dist[v]>dist[u]+w,则更新dist[v]
{
    const int maxn=1e5+5;
    const int INF=0x3f3f3f3f;
    vector<pair<int,int>>adj[maxn];
    int dist[maxn];
    int cnt[maxn];//记录入队次数，判断是否有负值环
    bool in_queue[maxn];//记录节点入队情况
    int n,m,start;
    memset(dist,0x3f,sizeof(dist));
    memset(cnt,0,sizeof(cnt));
    memset(in_queue,false,sizeof(in_queue));
    queue<int>q;
    dist[start]=0;
    q.push(start);
    in_queue[start]=true;
    cnt[start]++;
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        in_queue[u]=false;//标记为出队
        for(auto edge:adj[u])
        {
            int v=edge.first;
            int w=edge.second;
            if(dist[u]!=INF&&dist[v]>dist[u]+w)
            {
                dist[v]=dist[u]+w;
            
            if(!in_queue[v])
            {
                q.push(v);
                in_queue[v]=true;
                cnt[v]++;
            
            if(cnt[v]>=n)//如果一个节点入队n-1次以上，那么必然有负值环
            {
                return true;
            }
            }
            }
        }
    }
    return false;
}

void dijkstra_brute()//该算法只能用于无负值环的图,这个是暴力算法
{
  const int MAXN = 1e3 + 5;  // 暴力版仅适配n≤1e3（邻接矩阵空间O(n²)）
const int INF = 0x3f3f3f3f; // 代表“无穷大”（不可达）

int graph[MAXN][MAXN]; // 邻接矩阵：graph[u][v] = u→v的边权，INF表示无边
int dist[MAXN];        // dist[i]：起点到i的当前最短距离
bool visited[MAXN];    // 标记节点是否“已确定最短距离”
int n, m, start;       // n=节点数，m=边数，start=起点
memset(dist, 0x3f, sizeof(dist));
    memset(visited, false, sizeof(visited));
    dist[start] = 0; // 起点到自己的距离为0

    // 步骤2：循环n次，确定所有节点的最短距离（n个节点最多循环n次）
    for (int i = 0; i < n; ++i) {
        // 子步骤1：暴力找「未确定且dist最小」的节点u（贪心核心）
        int u = -1;
        int min_dist = INF;
        for (int j = 1; j <= n; ++j) {
            // 条件：未确定（!visited[j]） + 可达（dist[j]<INF） + 距离最小
            if (!visited[j] && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        // 所有节点都不可达，提前退出
        if (u == -1) break;

        // 子步骤2：标记u为“已确定最短距离”
        visited[u] = true;

        // 子步骤3：用u松弛所有出边（更新邻接节点的距离）
        for (int v = 1; v <= n; ++v) {
            // 松弛条件：
            // 1. v未确定（已确定的无需更新）；
            // 2. u→v有边（graph[u][v]≠INF）；
            // 3. 走u→v比当前v的距离更短（dist[v] > dist[u]+graph[u][v]）。
            if (!visited[v] && graph[u][v] != INF && dist[v] > dist[u] + graph[u][v]) {
                dist[v] = dist[u] + graph[u][v]; // 更新v的最短距离
            }
        }
    }
}
void dijkstra_prior_queue()
{
 const int MAXN = 100005;
// 无穷大取值：0x3f3f3f3f（十进制约1e9，加和不溢出）
const int INF = 0x3f3f3f3f;

// 邻接表存储：adj[u] 存储 pair<终点v, 边权w>
vector<pair<int, int>> adj[MAXN];
// dist[i]：起点到节点i的最短距离
int dist[MAXN];
// 节点数n，边数m，起点start
int n, m, start;
 memset(dist, 0x3f, sizeof(dist));
    // 起点到自身的距离为0
    dist[start] = 0;

    // 小根堆定义：
    // 存储 pair<当前最短距离, 节点编号>，优先队列按距离升序排列
    // greater<> 表示小根堆，必须显式指定，否则默认大根堆
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;

    // 起点入堆：距离0，节点start
    heap.push({0, start});

    // 2. 堆松弛核心循环
    while (!heap.empty()) {
        // 取出堆顶（当前距离最小的节点）
        auto top = heap.top();
        heap.pop();
        // 堆中存储的距离
        int d = top.first;
        // 当前节点u
        int u = top.second;

        // 关键：跳过无效的旧松弛信息（核心修正点）
        // 若堆中存储的距离 > 已知的最短距离，说明是过时数据，直接跳过
        if (d > dist[u]) {
            continue;
        }

        // 遍历u的所有出边，执行松弛操作
        for (auto &edge : adj[u]) {
            // 边的终点v
            int v = edge.first;
            // 边的权值w
            int w = edge.second;

            // 松弛条件：通过u→v的路径，能让dist[v]更短
            if (dist[v] > dist[u] + w) {
                // 更新v的最短距离
                dist[v] = dist[u] + w;
                // 新的距离入堆（同一节点可能多次入堆，靠上面的d>dist[u]过滤）
                heap.push({dist[v], v});
            }
        }
    }
}
//最小生成树，用并查集实现，kruskal算法中按秩合并时秩可以是深度也可以是节点个数，这里是深度
struct edge{
  int u,v;
  long long w;//u v 是起点和终点 w是边权
  bool operator<(const edge&other) const{
    return w<other.w;
  }
};//定义边的结构体
const int maxn=1e5+10;
int parent[maxn];//并查集的父节点数组
int rank_arr[maxn];//并查集秩数组
int find(int x)//带路径压缩的并查集查找
{
  if(parent[x]!=x)
  {
    parent[x]=find(parent[x]);
  }
  return parent[x];
}
void unite(int x,int y)
{
    int rx=find(x);
    int ry=find(y);
    if(rx==ry) return;
    if(rank_arr[rx]<rank_arr[ry])
    {
        parent[rx]=ry;
    }
    else{
        parent[ry]=rx;
        if(rank_arr[rx]==rank_arr[ry])
        {
            rank_arr[rx]++;
        }
    }
}
long long kruskal(int n,vector<edge>&edges)//适合小数据
{
    for(int i=1;i<=n;i++)
    {
        parent[i]=i;
        rank_arr[i]=1;
    }
    sort(edges.begin(),edges.end());//按边权值排序
    long long sum=0;//记录边权和
    int selected_edges=0;//记录选了多少条边
    for(auto edge:edges)
    {
        int u=edge.u;
        int v=edge.v;
        long long w=edge.w;
        if(find(u)!=find(v))//两点不在同一集合，避免成环
        {
            unite(u,v);
            sum+=w;
            selected_edges++;
            if(selected_edges==n-1) break;//选到n-1条边时结束
        }
    }
    if(selected_edges!=n-1) return -1;
    return sum;
}//用该算法前要初始化edges数组和节点数n


