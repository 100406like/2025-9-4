#pragma once
#include <iostream>
#include <fstream>
#include "Identity.h"
#include "student.h"
#include <vector>
#include "teacher.h"
#include "globalFile.h"
#include "globalFile.h"
#include <algorithm>
#include "computer.h"
using namespace std;

//管理员类
class Manager :public Identity
{
public:

	//默认构造
	Manager();

	//有参构造
	Manager(string name, string pwd);

	//菜单界面
	virtual void operMenu();

	//添加账号
	void addPerson();

	//查看账号
	void showPerson();

	//查看机房信息
	void showComputer();

	//清空预约记录
	void cleanFile();

	//初始化容器
	void initVector();

	//去重
	bool checkRepeat(int id, int type);

	//学生容器
	vector<Student> stu;

	//教师容器
	vector<Teacher> tea;

	//机房容器
	vector<ComputerRoom> com;
};
