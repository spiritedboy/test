#include <iostream>
using namespace std;

// 左值版本重载。
void process(int &x)
{
    cout<<"Left value:"<<x<<endl;
} 

// 右值版本重载。
void process(int &&x)
{
    cout<<"Right value:"<<x<<endl;
} 

template<typename T>
// 这里的 T&& 是转发引用，forward 用于保留实参的值类别。
void Example(T &&arg)
{
    process(std::forward<T>(arg));
}

int main()
{
    int x=10;
    // x 是左值，因此会调用 process(int&)。
    Example(x);
    // 20 是右值，因此会调用 process(int&&)。
    Example(20); 
}