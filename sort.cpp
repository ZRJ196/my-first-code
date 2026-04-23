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
