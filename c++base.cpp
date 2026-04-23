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
int cin_cout()
{
	int x, y;
	std::cin >> x >> y;
	std::cout << x << std::endl << y;
	return 0;
}
//#define命令用于定义宏，本质是文本替换，，也可以带参数
int hong()
{
#define sum(x,y)((x)+(y));
	//std::cout << sum(1, 2) << ' ' << 2 * sum(3, 5) << std::endl;
	//结果是3，11，是因为sum直接被替换，导致语句为2*3+5
#undef sum(x,y)((x)+(y))
	//由于宏是对整个程序的某个元素替换，因此一般多用函数实现而不用宏
	return 0;
}
//布尔类型：布尔类型bool只有true false两种取值占1各字节空间
//int类型 short   long   long long  分别表示至少16，32，64位整数（这个位数被称作位宽），而当位宽
//为x时，signed类型表示范围 -2^(x-1)~2^(x-1)-1,unsigned表示0~(2^x)-1
/*char类型 比赛只用到窄字符类型，有8位，表示范围与上面范围一致*/
//浮点类型，float double   long double,float范围小精度不高，常用double
//定宽整数类型 intN_t表示宽为N的整型
//数值提升过程中，值本身不变，但值的类型发生变化，而数值转换时值可能会变
//const修饰后变量不可以更改
//操作符分为单目（+-表示正负）双目（+-*/%运算），单目优先于双目，当操作数类型不同时会类型转换
//位运算符 ~逐位非  &逐位与（同为1才为1）
//   |逐位或（有一个为1就为1） ^逐位异或（不同就为1）
//  <<逐位左移 >>逐位右移，num<<i表示num的二进制左移i位后的数，消去的位用0代替
// 位运算符优先级低于运算操作符
//自增自减运算符要注意位置前缀后缀
//i = 100;
//op1 = i++;  // op1 = 100，先 op1 = i，然后 i = i + 1
//i = 100;
//op2 = ++i;  // op2 = 101，先 i = i + 1，然后赋值 op2
//i = 100;
//op3 = i--;  // op3 = 100，先赋值 op3，然后 i = i - 1
//i = 100;
//op4 = --i;  // op4 = 99，先 i = i - 1，然后赋值 op4 后缀时会后执行，前缀时先执行
//条件运算符 a?b:c,如果a成立则表达式值为b，否则为c
//逻辑运算符 &&逻辑与 都为真则为真 ||逻辑或 都为或则为或 ！逻辑非 若假则变为真
//swtich语句在条件句选择的语句后面都会运行，因此若不想后面的运行就应该break跳出
//while语句先判断在执行，do while语句先执行再判断
//break跳出循环，continue是跳过之后的循环部分
//arr[3][4]表示三行四列数组
//联合体 union myunion{
        //int x},类似结构体，但是所有成员共享内存和地址，一个成员被赋值后其他成员被覆盖
//int* 占32位，char*占8位bit 指针偏移就是对指针的加减
//动态内存分配 new
int new_ ()
{
	int* p = new int(1234);//用new开辟一块int 大小空间并赋值为1234，用p指向这块空间
	delete p;//释放空间
	size_t a = 5;//无符号整数
	int* p1 = new int[a];//开辟数组空间
	delete[]p1;
	return 1;
}
//函数指针，动态选择要执行的函数
int (*binary_int_op)(int, int);//函数指针
int foo1(int a, int b) { return a * b + b; }

int foo2(int a, int b) { return (a + b) * b; }

int zhizhen() {
	int choice;
	std::cin >> choice;
	if (choice == 1) {
		binary_int_op = foo1;
	}
	else {
		binary_int_op = foo2;
	}

	int m, n;
	std::cin >> m >> n;
	std::cout << binary_int_op(m, n);
	return 1;//有两个操作数，当choice为1时执行foo1,否则执行foo2,函数指针是把哪个函数赋给它
	//它就是哪个函数了
}
//文件操作 freopen("文件名",'操作',stdin),stdin表示标准文件流，操作是规定的某符号，比如
//r表示以只读模式打开文件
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