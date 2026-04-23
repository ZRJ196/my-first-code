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

//////////////////////////////////////////////////
const int MAXN = 100;          // 最大节点数
vector<int> adj[MAXN];         // 邻接表（存储图/树）
bool visited[MAXN];            // 访问标记（避免重复访问）

// 2. DFS 核心函数：参数为当前节点/状态
void dfs(int u) {
    // 步骤1：标记当前节点为已访问（避免循环/重复）
    visited[u] = true;
    
    // 步骤2：处理当前节点（根据问题需求，如收集结果、判断条件等）
    cout << "访问节点：" << u << endl;  // 示例：输出访问的节点
    
    // 步骤3：遍历当前节点的所有邻接节点/分支
    for (int v : adj[u]) {
        // 步骤4：跳过已访问的节点（避免环）
        if (!visited[v]) {
            dfs(v);  // 递归访问未访问的邻接节点（深度优先）
        }
    }
    
    // 【可选】回溯：如果需要重复使用visited数组，需恢复状态
    // visited[u] = false;  // 例如：排列组合、迷宫回溯场景
    //一层 DFS 函数执行完毕的规则：如果函数里没有显式写 return，当执行到函数最后一行代码后
    //会隐式执行 return，自动退出当前层递归，回到上一层调用处
}


void bfs()
{
    //bfs的基本思路
    //1. 将根节点放入队列
    //2. 取出一个节点进行处理
    //3. 将该节点的子节点放入队列，没有就不放
    //4. 判断队列是否为空，非空返回第二步，空则结束
  //模板
  //queue<类型>Q;
//Q.push(最初状态);
//while(!Q.empty()){
	//类型 u=Q.front(); Q.pop();
	//for(枚举所有可扩展到的状态){
		//if(满足入队条件){
			//Q.push(状态); //维护某些必要信息 
		//}
	//} 
//} zheshibdfsdemoban
}