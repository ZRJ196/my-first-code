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
string add_con(string a,string b)//////////////高精度加法 用字符模拟加法
{
   vector<int>num1,num2,res;
   int car=0;//car保存进位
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
//高精度减法 先判断二者大小
bool compare_a_b(string a,string b) //a>b时返回真
{
   if(a.size()!=b.size())
   {
     return a.size()>b.size();
   }
   for(int i=0;i<a.size();i++)
   {
     if(a[i]!=b[i])
     {
        return a[i]>b[i];
     }
   }
   return true;
}
string sub(string a,string b)
{
    bool ispositive =true;
    if(!compare_a_b(a,b))
    {
        swap(a,b);
    }
    ispositive=false;
    reverse(a.begin(),a.end());
    reverse(b.begin(),b.end());
    string res;
    int numa,numb;
    int borrow=0;
    int maxsize=max(a.size(),b.size());
    while(a.size()<maxsize) a+='0';
    while(b.size()<maxsize) b+='0';
    for(int i=0;i<maxsize;i++)
    {
        numa=a[i]-'0'-borrow;
        numb=b[i]-'0';
    } 
    borrow=0;
    if(numa<numb)
    {
        numa+=10;
        borrow=1;
    }
    res+=(numa-numb)+'0';
    while(res.size()>1&&res.back()=='0') res.pop_back();
    reverse(res.begin(),res.end());
    if(ispositive==false)
    {
        res="-"+res;
    } 
    return res;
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
long long gcd(long long a,long long b)//求a b的最大公约数
{
    while(b)
    {
        a%=b;
        swap(a,b);
    }
    return a;
}
//a,b 的最小公倍数算法是：a*b/gcd(a,b)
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

int mulpoweroftwo(int n,int m)//利用位移操作符计算n*(2^m)
{
   return n<<m;
}
int divpoweroftwo(int n,int m)//计算n/(2^m)
{
   return n>>m;
}
//对于32位int类型，位数下标从0开始到31，31位是符号位，>>31为0则为非负，为-1则为负，-1的二进制32为全为1
//x^0=x,x^-1=~x
int getbit(int a,int b)
{
    return (a>>b)&1;//下标为b的位移到第一位，再和1按位与，则得到b位的数
}
int unsetbit(int a,int b)
{
    return a&~(1<<b);//将a的第b位置0 1<<b是掩码 只有b位是1其余为0 然后取反
}
int setbit(int a,int b)
{
    return a|(1<<b);//将a的b位置设为1
}
int flapbit(int a,int b)
{
   return a^(1<<b);//将a的b位置取反
}
//求汉明权重 二进制数的汉明权重就是1的个数
int popcount(int x)
{
    int cnt=0;
    while(x)
    {
        cnt+=x&1;
        x>>=1;
    }
    return cnt;
}
//集合和二进制的关系 元素值是位索引值，1表示存在 0表示不存在
//可以用操作符表示集合的关系 a&b 求交集 a|b求并集 ~a求补集 a&（~b）求a-b
bool ispoweroftwo(int n)//判断n是否为2的n次幂
{
    return n>0&&(n&(n-1)==0);//如果n是2的幂，那么它的二进制必然是 10000.... n-1必然是01111...按位与之后必然为0
}
int son_set(int n)//子集遍历，给定一个n，求0~n的整数中子集
{
   for(int s=0;s<(1<<n);s++) //s表示子集 假如n=4 1<<n 为16 那么从0到15的二进制可以表示四个数的存在情况
   {
       for(int i=0;i<n;i++)
       {
        if(s&(1<<i)==1)
        {
            cout<<i<<" ";//元素值=索引值 判断第i位是否存在 存在就输出
        }
       }
       cout<<endl;
   }
}
//输出所有子集的子集
void sun_sun_set(int n)//取一个子集，遍历它的所有子掩码
{
   for(int s=0;s<(1<<n);s++)
   {
     for(int i=s;;i=(i-1)&s)//这是双重子集的核心代码
     {
          if(i==0) break;
     }
   }
}
//字符0 转整型0 字符减去‘0’   sum*n+x可以方便的计算n进制转10进制数，x是当前位数 ‘A'的ascll码值是65 ’a'是97
//^的性质：一个数和自己异或是0 和0异或是自己
long long fast_expos(long long a,long long b,long long mod)//快速幂 一个在logn复杂度下计算a^n的技巧，原理是当计算a^b 时，把b化为二进制 只有为1的位参与了乘法 为0的位那一项为1 不影响乘法
{//且当指数每多一位时，底数要平方
   long long result=1%mod;
   a=a%mod;
   while(b>0)
   {
    if(b&1)
    {
        result=(result*a)%mod;
    }
    a=a*a&mod;
    b>>1;
   }
   return result;
}
//埃氏筛 筛选1~n中的质数 每得到一个质数 就把它的倍数记录 后面遇到时直接跳过
void erato(int n)
{
    vector<int>v;
    bool is_prime[n+1];
    is_prime[0]=false;
    is_prime[1]=false;
    for(int i=2;i<=n;i++) is_prime[i]=true;
    for(int i=2;i<=n;i++)
    {
        if(is_prime[i])
        {
            v.push_back(i);
        }
        if((long long)i*i>n) continue;
        for(int j=i*i;j<=n;j+=i)//j从i^2开始的原因是  i平方之前的数已经被筛过，可以把k倍的i分解，发现存在比i更小的质数，就能说明i平方之前的数被筛过
        {
            is_prime[j]=false;
        }
    }
}
//埃氏筛还可以优化为线性筛，更高效
void pre_shai(int n,vector<int>&primes,vector<bool>&isprime)
{
   isprime.resize(n+1,true);
   isprime[0]=false;
   isprime[1]=false;
   for(int i=2;i<=n;i++)
   {
    if(isprime[i]=true)
    {
        primes.push_back(i);
    }
    for(int p:primes)
    {
        if((long long)i*p>n) break;
        isprime[i*p]=false;   //核心是保证每个合数被它的最小质因子筛除
        if(i%p==0) break;
    }
   }
}
//在numeric头文件中 partial_sum(起始位置迭代器，末位置迭代器，存储起始位置迭代器)求前缀和 adjacent_difference求差分（参数和前缀和函数相同）
//离散化：当数据很大且很分散时，影响结果的只有数据间的相对大小关系时，将原来的数据按排名处理
vector<int>discrrtize(vector<int>raw)
{
    vector<int>tmp=raw;
    sort(tmp.begin(),tmp.end());
    tmp.erase(unique(tmp.begin(),tmp.end()),tmp.end());
    vector<int>discretize_data;
    for(int val:tmp)
    {
        int idx=lower_bound(tmp.begin(),tmp.end(),val)-tmp.begin();
        discretize_data.push_back(idx);
    }
    return discretize_data;
}
//快速幂，把指数化为二进制后计算
long long fastpow(long long n,long long m,long long p=1)//n为底数，m为指数，p为模数
{
      //有公式 (a*b)mod p=[(a mod p)*(b mod p)]mod p 即分步取模等价于统一取模
      long long res=1;
      n=n%p;
      //原理是指数拆为二进制后，为1时则乘入底数，不为1不乘，本质是拆分a*b
      while(m>0)
      {
        if(m%2==1)
         {
            res=(res*n)%p;
         }
         n=(n*n)%p;
         m>>=1;
      }
      return res;
}
//同余定理（乘法） 对一个乘法过程，在乘法中取余和最后一起取余得到的余数相同