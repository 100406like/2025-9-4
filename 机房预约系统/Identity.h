#pragma once
#include <iostream>
using namespace std;

//身份抽象类
class Identity
{
public:
	virtual ~Identity() {}       //虚函数，释放父类指针指向的子类对象避免内存泄漏，子类不需要重写
	virtual void operMenu() = 0; //纯虚函数抽象类，子类必须重写函数，多态

	string m_Name; //用户名
	string m_Pwd;  //密码
};
