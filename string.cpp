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
//汉明距离 指的是两个等长字符串相同位置的字符不同的数量
//字符串匹配问题 即在一个字符串中找到另一个子串
vector<int>bf_match(string s,string v)
{
   vector<int>pos;
   int n=s.size();
   int m=v.size();
   for(int i=0;i<n-m+1;i++)
   {
    for(int j=0;j<m;j++)
    {
      if(s[i+j]!=v[j]) break;
      if(j==m) pos.push_back(i);
    }
   }
   return pos;
}
//前缀函数算法,记得初始化pi[0]=0
vector<int> prefix_function(string s)
{
  int n=s.size();
  vector<int>pi(n);//元素默认为0
  for(int i=1;i<n;i++)//pi[0]已经初始化，所以从1开始
  {
    int j=pi[i-1];//j是i之前的子串的最大前后缀长度值
    while(j>0&&s[i]!=s[j])//如果在长度大于0 且第i位和长度j的下一位不同，就回溯
    {
      j=pi[j-1];//由于传递性必然存在k使得 0~k（k<j)位必然和i-k~i-1相同，找到那个k即可，而这个k首先要在长度为j-1的字串中找
      //pi[j-1]是s[0...j-1](长度为j)内部最长的公共前后缀长度，即k是当前能找到的「最大次优候选」
    }
    if(s[i]==s[j]) j++;//如果那第k位和i位相同就++
    pi[i]=j;
  }
  return pi;
}
vector<int>kmp(string text,string pattern)
{
    string cur=pattern+'#'+text;
    int sz1=text.size();
    int sz2=pattern.size();
    vector<int>v;
    vector<int>lps=prefix_function(cur);
    for(int i=sz2+1;i<=sz1+sz2;i++)
    {
      if(lps[i]==sz2) v.push_back(i-2*sz2); //i-2*sz2 实际是i-sz2+1-(sz2+1),是文本串的下标，不是拼接串的下标
    }
    return v;
}
//求回文串的两种算法 暴力 manacher
void center_expansion(string s)//d1表示奇数长度的字串 d2表示偶数长度的字串
{
   int n=s.size();
   vector<int>d1(n);
   vector<int>d2(n);
   for(int i=0;i<n;i++)
   {
     d1[i]=1;
     if(i-d1[i]>=0&&i+d1[i]<n&&s[i-d1[i]]==s[i+d1[i]])
     {
        d1[i]++;
     }
   }
   for(int i=0;i<n;i++)
   {
    d2[i]=0;
    if(i-d2[i]-1>=0&&i+d2[i]<n&&s[i-d2[i]-1]==s[i+d2[i]])
    {
      d2[i]++;
    }
   }
}
string manacher(string s)
{
  if(s.empty()) return " ";
  if(s.size()==1) return s;
  string t="#";
  for(char c:s)
  {
    t+=c;
    t+="#";
  }
  int n=t.size();
  vector<int>p(n,0);//记录以t[i]为中心的回文半径
  int l=0;
  int r=-1;//记录当前最右回文子串的左右边界
  int max_len=0;//记录最长回文子串对应原字符串的长度
  int max_center=0;//记录最长回文子串在预处理字符串的中心下标
  for(int i=0;i<n;i++)
  {
    int k=(i>r)?1:min(p[l+r-i],r-i+1);//k是初始的回文半径 如果i>r，表示没有可以用的边界，那么要从1开始重新计数，如果i<=r,l+r-i实际上是i关于l+r中心的对称位置
    //因为该对称位置比i小，已经循环过了，取p就是初始回文半径，但有可能越界，，r-i+1是i到r的半径长，取这两者的最小值
     while(i-k>=0&&i+k<n&&t[i-k]==t[i+k])
  {
    k++;
  }
  p[i]=k-1;//k在循环中多加了一次
  if(i+p[i]>r)
  {
    l=i-p[i];
    r=i+p[i];
  }
  if(p[i]>max_len)
  {
    max_len=p[i];
    max_center=i;
  }
  }
  string longest_s;
  for(int i=max_center-max_len;i<=max_center+max_len;i++)
  {
    if(t[i]!='#')
    {
      longest_s+=t[i];
    }
  }
  return longest_s;
}