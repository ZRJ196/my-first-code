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
void C_class()
{
    //类和结构体差不多
    //类的成员默认是private，只有类内成员可以访问，可以用pubilc修改为类外也可访问或者用protected修改为子类可以访问类外不能访问，struct默认public
    class stu{
        public:
     string name;
     int age;
     int grade1;
     int grade2;
     int*xue;
     int operator+(const stu&other)const{
        int total1=grade1+grade2;
        int total2=other.grade1+other.grade2;
        return total1+total2;
     }
     void print_age()
     {
        cout<<age<<endl;
     }
     ~stu(){delete xue;}//函数结束时释放指针内存
    };
    stu student1;
    student1.age=15;
    student1.print_age();
    stu student2;
   student1.grade1=90;
student2.grade1=88;
student1.grade2=30;
student2.grade2=100;
    cout<<student1+student2;
}
    //重载：C++允许名称相同的函数或者运算符定义不同的含义，本质是特殊的成员函数
    //class 类名 {
//public:
   // 返回值类型 operator@(const 类名& 右操作数) const {
        // 实现运算符逻辑，可直接访问类的成员变量
   // }这个适用于函数的左操作数是当前的类对象，如果不是，应该如下
   //// 需在类内声明为友元（friend），才能访问私有成员
//class 类名 {
   // friend 返回值类型 operator@(const 类名& 左操作数, const 类名& 右操作数);
//};

// 类外实现
//返回值类型 operator@(const 类名& 左操作数, const 类名& 右操作数) {
    // 实现运算符逻辑
//}
 
//如果类中有指针，在函数销毁时要手动管理内存，对于上面的函数，有例子：
//~stu(){delete xue};就是释放xue指针
void C_namesp()
{
 //命名空间机制，解决名字冲突问题
 //比如可以定义cin变量，又可以用std::cin输入，不必担心冲突,但它只能定义在全局，不能定义在函数内部,可以嵌套
 //namespace myspace{
 //    int add(int a,int b)
 //          {return a+b};
//        然后在main函数中用 c = myspace::add(3,5);得到8
//      在myspace 前加上using namespace 即可全局去掉myspace::
//       如果只想定义一个防止命名冲突的空间，可以定义一个没有名字的命名空间
}
void alg_enum()
 {
//枚举要考虑怎样使得枚举次数更少
 }

 void select_sort(int*a,int n)
 {
      for(int i=0;i<n-1;i++)//i是未排序区间的第一个元素
         {
            int min=i;//记录未排序区间最小元素的下标
            for(int j=i+1;j<n;j++)
            {
                if(a[j]<a[min])
                {
                    min=j;//将未排序区间最小元素的下标记录
                }
            }
            swap(a[i],a[min]);//将最小元素换到第一个元素位置
         }
 }//选择排序，是遍历未排序区间找到最小的那个元素后，将它移动到最前面，时间复杂度n^2 一般不用
void bubble_sort(int*a,int n)
{
    bool flag=true;
    while(flag)
    {
        flag=false;
        for(int i=0;i<n-1;i++)
        {
            if(a[i]>a[i+1])
            {
                flag=true;
                swap(a[i],a[i+1]);
            }
        }
        n--;//已经排序的最大元素已经在末尾了，因此可以少排一次，时间复杂度大 一般不用
    }
}//冒泡排序
void insertion_sort(int arr[],int len)//插入排序
{
    //原理是将排列分为未排序和已排序两个部分，每次把未排序的元素放到已排序元素中的正确位置，时间复杂度大，一般不用
    for(int i=0;i<len;i++)
    {
        int key=arr[i];//key是未排序的部分的第一个元素
        int j=i-1;//j对应已排序元素的最大的下标
        while(j>=0&&arr[j]>key)//如果j在已排序下标内且key比已排序的一个元素小
        {
            arr[j+1]=arr[j];//把这个已排序的元素移动到前一位
            j--;//j减小一位，继续判断
        }
        arr[j+1]=key;//j对应的是第一个比key小元素的下标，把key插在它后面
    }
}
int* count_sort(int*a,int n,int w)//适合元素方差不大的情况
{
    //a是数组 n是数组长度 w是最大元素
    //计数排序的原理是使用一个额外的数组 𝐶，其中第i个元素是A中待排序元素值为i的个数，再用C来排序
    int cnt[100010], b[100010];
    memset(cnt,0,sizeof(cnt));
    for (int i = 1; i <= n; ++i) ++cnt[a[i]];//首先统计各元素的个数并且存储
    for (int i = 1; i <= w; ++i) cnt[i] += cnt[i - 1];//然后将计数数组变为前缀和数组，就是a[i]表示小于等于i的元素个数，此时实际上已经有顺序了
    for (int i = n; i >= 1; --i) b[cnt[a[i]]--] = a[i];//反向遍历，由于最后一个i的位置就是cnt[i],这样最后一个a[i]的位置就是cnt[i]，--是遇到相同元素时放到前一个位置
    return b;//                                             对于只有一个的元素，--无影响因为只有一次，对应的cnt不会再进入for循环
} 

void radix_sort()
{//基数排序

}
void quick_sort()//STL中的sort就是快排
{

}
void merge_sort(const int*a,size_t alen,const int*b,size_t blen,int*c)//归并排序
{
    //a b是两个数组，c是合并数组，alen blen分别是a b的长度
    size_t i=0,j=0,k=0;
    while(i<alen&&j<blen)
    {
        if(b[j]<a[i])
        {
            c[k]=b[j];
            ++j;
        }
        else{
            c[k]=a[i];
            ++i;
        }
        ++k;
    }
    //此时一个数组空另一个数组非空
    for(;i<alen;++i,++k)c[k]=a[i];
    for(;j<blen;++j,++k)c[k]=b[j];
    //以上算法只是合并两个数组，并没有排序，后续排序即可
    //merge函数即可实现归并排序
}
void heapsort()//堆排序，是建立在堆上的选择排序，适用于数组，可以用queue实现
{
     
}
void bucket_sort()
{

}
template <typename T>//作用是声明模板代码，T是占位符，可以是任意数据类型的数据，这样提升了函数的通用性
void shell_sort(T array[], int length) {//希尔排序，生成一个间隔，在间隔内进行插入排序，实际上是先排一部分，后再全排
  int h = 1;
  while (h < length / 3) {
    h = 3 * h + 1;
  }
  while (h >= 1) {
    for (int i = h; i < length; i++) {
      for (int j = i; j >= h && array[j] < array[j - h]; j -= h) {
        std::swap(array[j], array[j - h]);
      }
    }
    h = h / 3;
  }
}

//求前缀和的函数 partial_sum() 头文件numeric partial_sum(first,last,arr)first last是迭代器 arr是存入结果的数组
//求差分(第i个减去第i-1个)函数 adjacent_difference(first,last,arr)迭代器，存入结果的数组 头文件均相同
int binary_search(int start, int end, int key,int arr[]) {
  int ret = -1;  // 未搜索到数据返回-1下标
  int mid;
  while (start <= end) {
    mid = start + ((end - start) >> 1);  // 一个数右移一位相当于除以2 向下取整，反之为乘2
    if (arr[mid] < key)//key是要找的数
      start = mid + 1;
    else if (arr[mid] > key)
      end = mid - 1;
    else {  // 最后检测相等是因为多数搜索情况不是大于就是小于
      ret = mid;
      break;
    }
  }
  return ret;  // 单一出口
}
//lower_bound(找不小于给定值首元素) upper_bound binary_search均定义在algorithm中
/////////////////////////////////////////////////
double f(double x) {
    return -x * x + 4 * x;
}

// 三分法求连续单峰函数的最大值（区间 [l, r]，精度 eps）
double ternary_search_max(double l, double r, double eps = 1e-7) {
    while (r - l > eps) {//1e-7表示10的-7次方
        double m1 = l + (r - l) / 3;  // 左三等分点
        double m2 = r - (r - l) / 3;  // 右三等分点
        double f1 = f(m1);
        double f2 = f(m2);
        if (f1 < f2) {
            l = m1;  // 峰值在 [m1, r]，舍弃左半区间
        } else {
            r = m2;  // 峰值在 [l, m2]，舍弃右半区间
        }
    }
    return (l + r) / 2;  // 最终区间中点作为极值点（也可直接返回 f((l+r)/2) 作为最大值）
}

int m;int arr[103];//m是拆分成几个数
//////////////////////////////////////////////////
void dfs(int n,int i,int a)//深度优先搜索，实质上是递归搜索
{//n表示还需要凑的数，i表示拆分项的位置，a表示当前拆分项的最小可选值，初始时n为要分的数，i为1，a为1
    if (n == 0) {//n为0表示不需要凑了，已经凑完了
    for (int j = 1; j <= i - 1; ++j) printf("%d ", arr[j]);
    printf("\n");
    return;
  }
  if (i <= m) {
    for (int j = a; j <= n; ++j) {
      arr[i] = j;
      dfs(n - j, i + 1, j); //在dfs中，常用清空现场
    }
  }
    //由于第一次选择1，后面选择的是不小于1的数，所以能保证不重复
  //初始调用：dfs(5, 1, 1) → j=1 → arr[1]=1 → 递归 dfs(4, 2, 1)；
//第 2 层：dfs(4, 2, 1) → j=1 → arr[2]=1 → 递归 dfs(3, 3, 1)；
//第 3 层：dfs(3, 3, 1) → i=3 ≤m=3，j 从 1 到 3：
//j=1：arr[3]=1 → 递归 dfs(2,4,1) → i=4>m=3，无后续，回溯；
//j=2：arr[3]=2 → 递归 dfs(1,4,2) → i=4>m，回溯；
//j=3：arr[3]=3 → 递归 dfs(0,4,3) → n=0，输出 1 1 3；
//回溯到上一层，继续枚举其他 j，直到所有分支探索完毕。//选数字类型的题目，一个pos记录当前选第几个数，begin表示正在选择的数，注意节点的回溯与删除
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
//} 
}
string add_con(string a,string b)//////////////高精度加法 用字符模拟加法
{
   vector<int>num1,num2,res;
   int car=0;//cai保存进位
   for(int i=a.size()-1;i>=0;i--)
   {
       num1.push_back(a[i]-'0');
   }
   for(int i=b.size()-1;i>=0;i--)
   {
       num2.push_back(b[i]-'0');//利用ascll码值 字符转数字，0-9内的任意一个字符减去‘0’即可得到该数字
   }
   int i=0;
   int j=0;
   while(i<a.size()||j<b.size()||car>0)
   {
    int sum=car;
    if(i<num1.size())
    {
        sum+=num1[i++];
    }
    if(j<num2.size())
    {
        sum+=num2[j++];
    }
    res.push_back(sum%10);
    car=sum/10;
   }
   string result;
   for(int i=res.size()-1;i>=0;i--)
   {
        result+=res[i]+'0';
   }
   return result;
}
//去除前导0的函数
string remove_leading_zero(string s)
{
   if(s.size()==1)
   {
    return s;
   }
   int pos=0;
   while(pos<s.size()&&s[pos]=='0')
   {
       pos++;
   }
   return pos==s.size()?"0":s.substr(pos);
}
string multiply(string a,string b)//高精度乘法
{
    if(a=="0"||b=="0")
    {
        return "0";
    }
    vector<int>num1,num2;
    int n=a.size();
    int m=b.size();
    vector<int>res(n+m,0);
    for(int i=n-1;i>=0;i--)
    {
        num1.push_back(a[i]-'0');
    }
    for(int i=m-1;i>=0;i--)
    {
        num2.push_back(b[i]-'0');
    }//储存a b的倒序
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            res[i+j]+=num1[i]*num2[j];
        }
    }//将每位数字乘积存储到对应的位置
    int carry=0;
    for(int i=0;i<res.size();i++)
    {
        int total=res[i]+carry;
        res[i]=total%10;
        carry=total/10;
    }//处理进位
    while(res.size()>1&&res.back()==0)
    {
        res.pop_back();
    }//由于res长度为n+m,可能有后缀0，去除
    string result;
    for(int i=res.size()-1;i>=0;i--)
    {
       result+=res[i]+'0';//数字转字符
    }
    return result;
}
//next_permutation(first,last)函数，能生成一个排列的下一个字典序排列
void posfix_ex()//后缀表达式，又叫逆波兰式
{              //核心在于数字的拼接
   string s;
   stack<char>c;
   int i,j;
   int a=0,b=0;//ab是拼接数字时用到的辅助变量
   for(int k=0;k<s.size();k++)
   {
    if(s[k]=='@')
    {
        break;
    }
    else if(s[k]=='.')
    {
      c.push(a);
      a=0;b=0;
    }
    else if(s[k]>='0'&&s[k]<='9')
    {
         a=b*10+s[k]-'0';
         b=a;
    }
    else{
        if(s[k]=='-')i=c.top();c.pop();j=c.top();c.pop();c.push(j-i);
        if(s[k]=='+')i=c.top();c.pop();j=c.top();c.pop();c.push(j+i);
        if(s[k]=='*')i=c.top();c.pop();j=c.top();c.pop();c.push(j*i);
        if(s[k]=='/')i=c.top();c.pop();j=c.top();c.pop();c.push(j/i);
    }
   }
   cout<<c.top()<<endl;
}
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
long long gcd(long long a,long long b)//求a b的最大公约数
{
    while(b)
    {
        a%=b;
        swap(a,b);
    }
    return a;
}
bool oneprime_big_than_p(long long x,long long p)//求一个数x是否有大于等于p的质因数
{
    if(x<p) return false;
    if(x%2==0)
    {
        if(p<=2)
        {
            return true;
        }
        while(x%2==0) x/=2;
    }
    for(long long i=3;i<=sqrt(x);i+=2)
    {
        if(x%i==0)
        {
           if(i>=p) return true;
           while(x%i==0) x/=i;
        }
    }
    return x>=p;
}
bool twoprime_gcd_big_than_p(long long a,long long b, long long p)//求两个数是否有大于等于p的最大质因数
{
    return oneprime_big_than_p(gcd(a,b),p);
}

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
int main()
{

}