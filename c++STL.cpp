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
//STL容器 vector向量（尾部可以高效添加的顺序表）deque双端队列（两端都可以添加元素的顺序表）
//list列表（双端可以遍历的链表） forword_list单向列表（一端可以遍历的链表）
//set 集合（有序存储互异元素的集合，本质是节点组成的红黑树)
//multiset(允许存储相同元素的集合) map映射（用键和值对组成的集合，以某种比较键大小关系的谓词排列
//谓词就是返回值真或假的函数 共有的函数 begin(指向开头元素迭代器）end(指向末尾元素迭代器）
//size(返回容器元素个数） max_size(返回容器理论最大元素个数）empty(返回容器是否为空）
//swap(交换容器），clear(返回容器）
//迭代器 本身可以看作一个数据指针，++用于移动迭代器，*用于获取迭代器指向的元素
//vector本身效率不高，有时低于静态数组，因此一般不用,不过它可以动态分配内存，初始化方便
//
void STL_vector()
{
	vector<int>v0;//创建一个空的向量
	v0.reserve(3);//向v0插入前三个元素时保证常量复杂度
	// 2. 创建一个初始空间为3的vector，其元素的默认值是0; 线性复杂度
	vector<int> v1(3);
	// 3. 创建一个初始空间为3的vector，其元素的默认值是2; 线性复杂度
	vector<int> v2 = { 10,20,30 };
	v2.push_back(5);//尾部添加5
	// 4. 创建一个初始空间为3的vector，其元素的默认值是1，
	// 并且使用v2的空间配置器; 线性复杂度
	vector<int> v3(3, 1, v2.get_allocator());
	// 5. 创建一个v2的拷贝vector v4， 其内容元素和v2一样; 线性复杂度
	vector<int> v4(v2);
	// 6. 创建一个v4的拷贝vector v5，其内容是{v4[1], v4[2]}; 线性复杂度
	vector<int> v5(v4.begin() + 1, v4.begin() + 3);//注意
	//v5后面的括号表示一个区间，满足左闭右开原则,+3不被读入（所有STL容器都满足)会读入1和2元素，
	// 7. 移动v2到新创建的vector v6，不发生拷贝; 常数复杂度;
	vector<int> v6(std::move(v2));  // 或者 v6 = std::move(v2);move之后v2为空
	cout << v1.at(0) << endl;//访问v1下表为0的元素，但是单独写逻辑并不完整
	cout << v6.front() << endl;//访问v2的首元素
	cout << v3.back() << endl;//访问v6的尾元素
	cout << v6.data() << endl;//访问首元素指针
	//vector迭代器 （1）begin()返回首元素指针 *begin=front
	//(2)end()返回指向尾部元素下一个位置 （3）rbegin()指向末元素（4）rend()指向容器首的前一个位置
	//4个迭代器签名加上c表示只读，无法通过只读迭代器修改容器元素 end和rend不能解引用因为无定义
	cout << *v6.begin() << endl;
	cout << *v6.rbegin() << endl;
	if (v0.empty())
	{
		cout << "v0是空的" << endl;//empty是一个bool类型的函数，true为空，false为非空
	}
	cout << v1.size() << endl;//size返回元素个数
	v6.resize(10);//resize用于修改元素个数，若修改后比原来长，则用默认值代替未初始化的元素
	//如果短，则删除多余元素
	cout << v6.max_size() << endl;//求最大容纳元素个数
	cout << v6.capacity() << endl;//求已经为多少个元素分配了空间
	vector<int>v7 = { 1,2,3,4,5,6,7,8,9 };
	v7.insert(v7.begin(), 12);//首元素前插入
	v7.insert(v7.begin() + 3,13);//第三个元素后插入
	v7.insert(v7.end() - 1, 3, 88);//末尾元素前插入3个88
	v7.insert(v7.begin() + 4, v6.begin(), v6.end());//第四个元素后插入v6
	for (size_t i = 0; i < v7.size(); i++)
	{
		cout << v7[i] << " ";
	}
	cout << endl;
	v7.erase(v7.begin());//删除首元素，返回第二个元素的迭代器
	v7.erase(v7.begin() + 4);//删除v7[4]元素
	v7.erase(v7.begin(),v7.begin()+2);//删除[0,2)元素
	for (size_t i = 0; i < v7.size(); i++)
	{
		cout << v7[i] << " ";
	}
	cout << endl;
	v7.push_back(1);//末尾插入元素
	v7.push_back(2);
	v7.push_back(3);
	v7.pop_back();
	for (size_t i = 0; i < v7.size(); i++)
	{
		cout << v7[i] << " ";
	}
	cout << endl;
	vector<int>v8 = { 10,20,40 };
	v7.swap(v8);//交换容器
	for (size_t i = 0; i < v7.size(); i++)
	{
		cout << v7[i] << " ";
	}
	cout << endl;
	v7.clear();//清除v7
}
void STL_array()//array就是定长数组，vector是动态数组
{
	array<int, 4>v0 = { 0,0,0,0 };
	// 2. 用指定常数创建array; 常数复杂度
	array<int, 3> v1{ 1, 2, 3 };  
	fill(v0.begin(), v0.begin() + 3, 81);//填充数组
	// 访问数组
	for (int i = 0; i != v1.size(); ++i)
	{
		cout << v1[i] << " ";
	}
	cout << endl;
	for (int i = 0; i != v0.size(); ++i)
	{
		cout << v0[i] << " ";
	}
	cout << endl;
}//对于array，其他的访问函数都与vertor差不多

void STL_deque()
{
	// 1. 定义一个int类型的空双端队列 v0
	deque<int> v0;
	// 2. 定义一个int类型的双端队列 v1，并设置初始大小为10; 线性复杂度
	deque<int> v1(10);
	// 3. 定义一个int类型的双端队列 v2，并初始化为10个1; 线性复杂度
	deque<int> v2(10, 1);
	// 4. 复制已有的双端队列 v1; 线性复杂度
	deque<int> v3(v1);
	// 5. 创建一个v2的拷贝deque v4，其内容是v4[0]至v4[2]; 线性复杂度
	deque<int> v4(v2.begin(), v2.begin() + 3);
	// 6. 移动v2到新创建的deque v5，不发生拷贝; 常数复杂度; 
	for (size_t i = 0; i < v2.size(); i++)
	{
		cout << v2[i] << " ";
	}
	cout << endl;
	deque<int> v5(std::move(v2));
	//元素访问，迭代器，长度，增删改函数均和vector相同，另外有增删改头部元素的函数
	deque<int>v6 = { 1,2,3,4,5,6,7,8 };
	v6.push_front(10);
	for (size_t i = 0; i < v6.size(); i++)
	{
		cout << v6[i] << " ";
	}
	cout << endl;
	v6.push_front(20);//头插入
	v6.push_front(90);
	v6.pop_front();//头删除
	v6.pop_back();//尾删除
	for (size_t i = 0; i < v6.size(); i++)
	{
		cout << v6[i] << " ";
	}
	cout << endl;
}

void STL_list()//双端可以遍历的链表
{
	//list的基本函数用法和deque一样
	//front()back()返回首元素和末元素引用
	list<int>list1 = { 1,2,3,4,5,6,7,8 };
	list<int>list2 = { 10,20,30,40,50,60,70,80 };
	list1.splice(list1.begin(), list2);//将list2整个转移到list1的开头，不是复制
	auto pos = list2.begin();//auto是类型推导关键字 根据初始化值自动推到类型
	advance(pos, 1);//将迭代器移动1位，list的特殊用法，因为不支持list.begin()+i
	list1.splice(list1.end(), list2, pos);//将迭代器指向的元素转移到list1的末尾前
	list1.remove(1);//将list1中的1全部删除
	list1.sort();//从小到大排序
	list1.unique();//删除连续重复的元素，比如111222333->123,但要先排序，否则删除不完全
	list1.merge(list2);//合并两个链表，并且保持升序，是将list2转移到list1后再排序，合并后list2为空
	//forword_list与list大致相同，不过迭代器是单向的
}
void STL_set()//set元素都不相同，multiset可以有相同元素
{//适合处理兼顾查找插入删除的情况
	//迭代器和vector相同
	set<int>s1 = { 1,2,3,5,4,6,7,10,33,45,1,1 };
	s1.insert(9);//当没有等价元素时，插入元素
	s1.erase(1);//删除所有的1，并返回删除的元素个数
	s1.erase(s1.begin());//删除迭代器指向的元素
	s1.erase(s1.begin(), s1.end());//删除迭代器之间的元素
	s1.clear();//清除s1
	//查找操作
	set<int>s2 = { 1,1,2,3,5,4,6,7,10,33,45,1 };
	cout << s2.count(1) << endl;//输出为1是set会自动去重
	auto pos = s2.find(2);//迭代器是不能被打印的，find返回该元素的迭代器，若无该元素返回end()
	auto pos2 = s2.lower_bound(4);//返回首个不小于给定元素的迭代器，若无 返回end()
	auto pos3 = s2.upper_bound(4);
	cout << s2.empty() << endl;//返回是否为空，空为1，不空为2
	cout << s2.size() << endl;
	//set中元素就是键

}
void STL_map()//map中键和值分离,没有键相同的元素，multimap则允许有键相同的元素
{
	map<string, int>mp;//键是string类型，值是int类型
	mp["a"] = 10;
	mp["b"] = 20; 
	mp["c"] = 30;
	mp["d"] = 40;//下表插入法
	mp["e"] = 40;
	mp["f"] = 40;
	mp["g"] = 40;
	mp.insert(pair<string, int>("Alan", 100));//函数插入法pair是一个类型
	mp.erase("a");//删除所有键为"a"的元素，返回删除个数
	mp.erase(mp.begin());//删除迭代器指向的元素，
	auto it = mp.begin();
	advance(it, 3);//修改迭代器要声明变量和advance函数
	mp.erase(mp.begin(), it);//删除两个迭代器范围的元素
	cout << mp.count("a") << endl;//打印键为a的元素个数
	mp.find("b");//返回元素b的迭代器
	//其他查询操作和set相同
	//应用中，键可以表示状态，而值可以表示某个状态下的值
}
//在set和map前加上unordered_可以表示无序型，是用哈希实现的，不是红黑树，其他操作基本相同
//无序型中的数据没有特定顺序，unordered_map就是基于哈希表实现的map,


//容器适配器
void STL_stack()
{
	stack<int>s1;//要声明底层容器类型，不声明就默认为deque，还可以是list vector，常规下用默认
	//stack适配器不存储数据，只是提供栈接口，相当于扩展，而底层容器存储数据
	s1.push(1);
	s1.push(2);
	s1.push(3);
	s1.push(4);
	s1.push(5);
	s1.push(6);
	s1.push(7);
	s1.push(8);//插入数据
	cout << s1.top() << endl;//访问栈顶元素
	s1.pop();//删除栈顶元素
	cout << s1.size() << endl;//查询元素个数
	cout << s1.empty() << endl;//是否为空
}
void STL_queue()
{
	queue<int>q;
	q.push(1);
	q.push(2);
	q.push(3);
	q.push(4);
	q.push(5);
	q.push(6);
	q.push(7);
	q.push(8);
	cout << q.front() << endl;
	q.pop();
	cout << q.size() << endl;
	cout << q.empty() << endl;
}

//优先队列
void prior_queue()//是一种二叉堆,默认容器是vector,默认优先级是最大元素优先，可以自己设定优先级
{//堆是一种完全二叉树，能以O（1）复杂度查找优先级最高元素
	priority_queue<int>q;
	q.push(1);
	q.push(2);
	q.push(900);
	q.push(4);
	q.push(5);
	q.push(67);
	q.push(7);
	q.push(8);
	q.push(334);
	cout << q.top() << endl;//访问堆顶元素
	q.pop();//删除堆顶元素
	cout << q.top() << endl;
	cout << q.size() << endl;
	cout << q.empty() << endl;
	priority_queue<int,vector<int>,greater<int>>q1;//创建小根堆，类型是int 底层容器是vector,比较函数是greater,如果是less就是大根堆
}
void STL_algorithm()
{
	vector<int>v1 = {1,2,3,4,5,6,7,8,9};
	int pos1 = 1;
	auto it1 = find(v1.begin(), v1.end(), 1);
	if (it1 != v1.end())
	{
		cout << "找到了1" << endl;
	}
	else {
		cout << "没找到1" << endl;
	}//find函数可以在基本的容器中使用，有对应元素则返回对应迭代器，没有则返回end()
	vector<int>v2 = { 1,2,3,4,5,6,7,8,9 };
	reverse(v2.begin() + 0, v2.end() + 0);//reverse函数颠倒数组和字符串
	for (int i = 0; i < v2.size(); i++)
	{
		cout << v2[i];
	}
	cout << endl;

	vector<int>v3 = { 1,1,1,2,3,3,4,5,5,6,7,8,8,9 };
	auto it2=unique(v3.begin(), v3.end());//去除相邻的重复元素，返回去除后的末尾迭代器，没排序则会失灵
	//原容器的大小不变
	for (auto i = v3.begin(); i != it2; i++)
	{
		cout << *i << " ";
	}
	cout << endl;//unique

	vector<int>v4 = { 1,2,3,4,5,6,7,8,9 };
	random_shuffle(v4.begin(), v4.end());
	for (int i = 0; i < v4.size(); i++)
	{
		cout << v4[i];
	}
	cout << endl;//random_shuffle函数随机打乱数组

	//sort 是不稳定排序（相等元素的相对顺序可能改变）若需稳定排序用 std::stable_sort
	//sort(v.begin(), v.end(), cmp)，cmp是自定义的比较函数，若无，默认升序
	vector<int>v5 = { 1,22,3,41,5,69,7,866,91 };
	sort(v5.begin(), v5.end());
	for (int i = 0; i < v5.size(); i++)
	{
		cout << v5[i] << " ";
	}
	cout << endl;
	vector<int>v6 = { 1,22,3,41,5,69,7,866,91 };
	sort(v6.begin(), v6.end(), greater<int>());//greater<int>（）是STL自带的函数，表示大于比较
	for (int i = 0; i < v6.size(); i++)
	{
		cout << v6[i] << " ";
	}
	cout << endl;
	//nth_element
	vector<int>v7 = { 1,22,3,41,5,69,7,866,91,111,345 };
	nth_element(v7.begin(), v7.begin() + 4, v7.end());//找出第4大的元素
	for (int i = 0; i < v7.size(); i++)
	{
		cout << v7[i] << " ";
	}
	cout << endl;


	//二分查找 在已经排序的序列中快速查找目标值，效率高
	bool t1 = binary_search(v7.begin(), v7.end(), 1);
	cout << t1 << endl;//查找前提是已经排序，返回值为bool类型
	//lower_bound(v.begin(), v.end(), x)返回第一个不小于x的元素的迭代器，upper_bound返回第一个大于x的元素的迭代器
	//merge(v1.begin(), v1.end(), v2.begin(), v2.end() ,back_inserter(v3))
	//将两个（已排序的）序列 有序合并 到第三个序列的 插入迭代器 上。
	//两个序列必须以相同方式排列
	vector<int>v8 = { 1,2,3,4,5,6,7,8,9 };
	vector<int>v9 = { 1,22,3,41,5,69,7,866,91 };
	sort(v9.begin(), v9.end());
	vector<int>v10;
	merge(v8.begin(), v8.end(), v9.begin(), v9.end(), back_inserter(v10));
	for (int i = 0; i < v10.size(); i++)
	{
		cout << v10[i] << " ";
	}
	cout << endl;

	//inplace_merge 用于排列两个子序列 [first,middle),[middle,end)
	//语法inplace_merge(v.begin(), v.begin() + middle,v.end())
	vector<int>v11 = { 1,3,5,7,2,4,6,8 };
	inplace_merge(v11.begin(), v11.begin() + 4, v11.end());
	for (int i = 0; i < v11.size(); i++)
	{
		cout << v11[i] << " ";
	}
	cout << endl;
	//lower_bound是查找不小于x的元素并返回迭代器，upper_bound反之
	//next_permutation 把当前的排列改为下一个排列，比如123可能改为312，常与循环一起用
	//如果已经是最后一个排列，则返回false并改为第一个排列，否则返回true
	//prev_permutation：将当前排列更改为 全排列中的上一个排列,其他与next_permutation相同
	//partial_sum 求前缀和 partial_sum(src.begin(), src.end(), back_inserter(dst))
	vector<int>v12 = { 1,2,3,4,5 };
	vector<int>v13;
	v13.reserve(v12.size());//给v13预留v12元素个数个空间
	partial_sum(v12.begin(), v12.end(), back_inserter(v13));
	for (int i = 0; i < v13.size(); i++)
	{
		cout << v13[i] << " ";
	}
	cout << endl;
	//1到9的全排列
	vector<int>v14 = { 1,2,3,4,5 }; //next_permutation(v.begin(), v.end())
	do {
		for (int i = 0; i < v14.size(); i++)
		{
			cout << v14[i] << " ";
		}
		cout << endl;
	} while (next_permutation(v14.begin(), v14.end()));
}//

//%运算符不能用于浮点数
//质数不能被2到根号n之间的数整除
//c++中没有^运算符

void STL_biset()//bitset是存储0 1 的大小不可变的容器，用于高效处理二进制位问题
{
	//bitset可以节省空间,且空间大小是以比特为单位的
	bitset<1000>b1; //1000位初始化为0
	bitset<8>b2(13);//将13的二进制存储，不足补0，超过则截断
	bitset<8>b3("00100010");//字符串初始化
	//bitset的位运算只能在同样大小的bitset之间运算
	bitset<8>b4 = b2 & b3;//按位与 同时为1才为1 否则为0
	bitset<8>b5 = b2 | b3;//按位或 只要有1就为1 否则为0
	bitset<8>b6 = b2 ^ b3;//按位异或 数字不同为1 否则为0
	bitset<8>b7 = ~b2;//按位取反
	bitset<8>b8 = b2 << 2;//左移两位 左边丢弃右边补0
	bitset<8>b9 = b2 >> 2;//右移两位 右边丢弃左边补0
	cout << b2.test(2) << endl;//判断下标为2的数字是否为1，为1则真
	cout << b2.set(3) << endl;//设置下标为3的数字为1,返回整个数
	cout << b2.reset(4) << endl;//设置pos位置为0，返回整个数
	cout << b3.flip(3) << endl;//翻转pos的数字，返回整个数
	cout << b3.size() << endl;//求位数
	cout << b3.count() << endl;//返回二进制 1 的个数
	cout << b3.any() << endl;//判断是否至少有1个1
	cout << b3.none() << endl;//判断是否全为零
	cout << b3.all() << endl;//判断是否全为1
	cout << b3.to_ulong() << endl;//转换为unsigned long
	cout << b3.to_ullong() << endl;//转换为unsigned long long
	cout << b3.to_string() << endl;//转换为01字符串
	cout << b3 << endl;//直接输出b3
}

void STL_string()
{
	//string 可以动态分配内存 可以用cin输入
	string s1="oi wiki";
	string s2 = "oi wiki";
	string s3 = "oi wiki";
	cout << s1.c_str()<<endl;//将string 转换为C风格的const char*类型的字符数组
	cout << s1.size() << endl;
	cout << s1.length()<<endl;//size length都可以用于返回长度 类型是size_t
	cout << s2.find("oi")<<endl;//find(str,pos) 用于查找一个字符或字符串第一次出现的位置
	//pos默认为0
	//如果没有，返回npos（被定义为-1，类型为size_t),强制转换为int可以正常输出-1
	cout << s2.substr(3, 3) << endl;//substr(pos,len),从第pos位开始截取长为len的字符串
	string t = "big";
	cout<<s3.insert(1, "big")<<endl;//在pos处插入字符串
	cout << s3.insert(2, 3, 'u')<<endl;//在pos处开始插入3个字符
	cout << s3.erase(4, 1)<<endl;//删除pos处开始的n个字符，不传参就删除pos后所有字符
	cout << s3.replace(1, 1, " ")<<endl;//将从pos开始的1个字符替换
	cout << s3 << endl;//输出s3
	cout << (int)s2.find("oi") << endl;
	//用cin输入一个string时，遇到空格自动停止，比如输入12 34，输出是12
	//整行输入用getline(cin,s)
}

void STL_pair()
{
	//pair可以将两个不同数据类型的变量联系起来，组成一个对
	pair<int, double>p1(1, 2.0);
	pair<int, double>p2;
	p2.first = 1;
	p2.second = 2.0;
	pair<int, double>p3(12, 2.0);//两种定义，pair有成员first second
	if (p1 >= p2)
	{
		cout << "p1=p2";
	}//pair 之间可以比较，先比较第一个，再比较第二个

	p1 = p3;//赋值
	swap(p2, p1);
	p3.swap(p2);//pair可以交换
	cout << p1.first;//输出
}

void sprin_can()
{
	//sprint函数可以将不同类型的数据拼接成一个字符串
	//语法 需要一个char数组存储字符串 各种类型数组
	char arr[100];
	int a = 123;
	char c = 's';
	sprintf(arr, "%d %c",a,c);
	printf("%s\n", arr);
	const char* str = "2025-11-23 14:30:00 85.5";
	int year, month, day, h, m, s;
	double temp;

	printf("日期：%d年%d月%d日，时间：%d:%d:%d，温度：%.1lf\n",
		year, month, day, h, m, s, temp);//sscanf用于从字符串中提取数据
	char atr[50];
	memset(atr, 0, sizeof(str));//memset用来给数组初始化，清理缓冲区
}