#include "manager.h"

//打印函数
void printStudent(Student &s)
{
	cout << "学号：" << s.m_Id << " 姓名：" << s.m_Name << " 密码：" << s.m_Pwd << endl;
}
void printTeacher(Teacher& s)
{
	cout << "职工号：" << s.m_EmpId << " 姓名：" << s.m_Name << " 密码：" << s.m_Pwd << endl;
}

//默认构造
Manager::Manager()
{
}

//有参构造
Manager::Manager(string name, string pwd)
{
	this->m_Name = name;
	this->m_Pwd = pwd;

	//初始化容器
	this->initVector();

	//初始化机房信息
	this->com.clear();
	ifstream ifs;
	ifs.open(COMPUTER_FILE, ios::in);

	ComputerRoom c;
	while (ifs >> c.m_ComId >> c.m_MaxNum)
	{
		this->com.push_back(c);
	}

	cout << "当前机房数量为： " << this->com.size() << endl;
	ifs.close();
}

//菜单界面
void Manager::operMenu()
{
	while (1)
	{
		cout << "欢迎管理员：" << this->m_Name << "登录！" << endl;
		cout << "\t\t ---------------------------------\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t|          1.添加账号            |\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t|          2.查看账号            |\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t|          3.查看机房            |\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t|          4.清空预约            |\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t|          0.注销登录            |\n";
		cout << "\t\t|                                |\n";
		cout << "\t\t ---------------------------------\n";
		cout << "请选择您的操作： " << endl;

		int select = 0;
		cin >> select;
		if (select == 1)
		{
			//cout << "添加账号" << endl;
			this->addPerson();
		}
		else if (select == 2)
		{
			//cout << "查看账号" << endl;
			this->showPerson();
		}
		else if (select == 3)
		{
			//cout << "查看机房" << endl;
			this->showComputer();
		}
		else if (select == 4)
		{
			//cout << "清空预约" << endl;
			this->cleanFile();
		}
		else
		{
			cout << "注销登录成功" << endl;
			system("pause");
			system("cls");
			return;
		}
	}
}

//添加账号
void Manager::addPerson()
{
	cout << "请输入你要添加的账号类型" << endl;
	cout << "1、添加学生" << endl;
	cout << "2、添加老师" << endl;

	string file;
	string tip;
	string errotip;
	ofstream ofs;

	int select;
	cin >> select;

	if (select == 1)
	{
		file = STUDENT_FILE;
		tip = "请输入学号：";
		errotip = "学号重复，请重新输入！";
	}
	else
	{
		file = TEACHER_FILE;
		tip = "请输入职工号：";
		errotip = "职工号重复，请重新输入！";
	}
	ofs.open(file, ios::out | ios::app);
	//准备接收输入
	int id;
	string name;
	string pwd;

	cout << tip << endl;
	while (true)   //死循环，直到不重复才能继续
	{
		cin >> id;
		bool ret=this->checkRepeat(id, select);
		if (ret == 1)
		{
			cout << errotip << endl;
		}
		else
		{
			break;
		}
	}
	cout << "请输入姓名:" << endl;
	cin >> name;
	cout << "请输入密码：" << endl;
	cin >> pwd;

	ofs << id << " " << name << " " << pwd << " " << endl; 
	cout << "添加成功!" << endl;
	this->initVector();   //更新容器
	system("pause");
	system("cls");

	ofs.close();
}

//查看账号
void Manager::showPerson()
{
	cout << "请选择查看内容：" << endl;
	cout << "1、查看所有学生" << endl;
	cout << "2、查看所有老师" << endl;

	int select = 0;
	cin >> select;
	if (select == 1)
	{
		cout << "所有的学生信息如下：" << endl;
		for_each(this->stu.begin(), stu.end(), printStudent);
	}
	else
	{
		cout << "所有的教师信息如下：" << endl;
		for_each(this->tea.begin(), tea.end(), printTeacher);
	}

	system("pause");
	system("cls");
}

//查看机房信息
void Manager::showComputer()
{
	cout << "机房信息如下：" << endl;
	for (vector<ComputerRoom>::iterator it = com.begin(); it != com.end(); it++)
	{
		cout << "机房编号： " << it->m_ComId << " 机房最大容量： " << it->m_MaxNum << endl;
	}
	system("pause");
	system("cls");
}

//清空预约记录
void Manager::cleanFile()
{
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::trunc);
	ofs.close();

	cout << "清空成功！" << endl;
	system("pause");
	system("cls");
}

//初始化容器
void  Manager::initVector()
{
	//清空容器内容
	this->stu.clear();
	this->tea.clear();

	ifstream ifs;
	//读取学生信息
	Student s;
	ifs.open(STUDENT_FILE, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件读取失败" << endl;
		return;
	}

	while (ifs >> s.m_Id >> s.m_Name >> s.m_Pwd)
	{
		this->stu.push_back(s);
	}
	cout << "学生数量为：" << stu.size() << endl;
	ifs.close();

	//读取老师信息
	ifs.open(TEACHER_FILE, ios::in);
	Teacher t;
	while (ifs >> t.m_EmpId && ifs >> t.m_Name && ifs >> t.m_Pwd)
	{
		tea.push_back(t);
	}
	cout << "当前教师数量为： " << tea.size() << endl;

	ifs.close();
}

//去重
bool Manager::checkRepeat(int id, int type)
{
	if (type == 1)
	{
		//学生
		for (vector<Student>::iterator it=this->stu.begin(); it != this->stu.end(); it++)
		{
			if (id == it->m_Id)
			{
				return true;
			}
		}
	}
	else
	{
		for (vector<Teacher>::iterator it=this->tea.begin(); it != this->tea.end(); it++)
		{
			if (id == it->m_EmpId)
			{
				return true;
			}
		}
	}
	return false;
}