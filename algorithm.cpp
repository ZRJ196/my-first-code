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