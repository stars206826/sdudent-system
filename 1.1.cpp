#include<iostream>
#include<vector>
#include<fstream>
#include<algorithm>
using namespace std;
//学生信息
class student {
private :
	string name;//成员：姓名，成绩，学号

	double scores;
	string id;
public:
	student(string sid, string sname, double sscores)
		: id(sid), name(sname), scores(sscores) {
	}
	
	string getname();//姓名
	double getscores();//成绩
	string getid();//学号
	//文件读取赋值
	void set(string& sid, string& sname, double& sscorses)
	{
		id = sid;
		name = sname;
		scores = sscorses;


	}
};
bool compare(student& a, student& b)
{
	return a.getscores() > b.getscores();
}

//管理系统
class systemm {
private:
	vector<student>s;//学生数组
public:

	void addstudent();//添加学生信息
	void deletestudent();//删除学生信息
	void modifystudent();//识别学生
	void display();//显示
	void csort();//按成绩排序
	void total();//计算总分
	void totalaver();//计算平均分
	//操作文件 
	void savefile(const string& filname);
	void loadfile(const string& filname);
	//辅助函数
	bool findhs(string& id)
	{
		for (int i = 0;i < s.size();i++)
		{
			if (s[i].getid() == id) {
				return true;
			}
		}
		return false;
	}

	//找到学生
	int zxh(string id)
	{
		for (int i = 0;i < s.size();i++)
		{
			if (s[i].getid() == id)
			{
				return i;
			}
		}
		return -1;
	}
};

	

string student::getname() {
	return name;
}double student::getscores() {
	return scores;
}
string student::getid() {
	return id;
}
//添加学生
void systemm::addstudent()
{
	string name, id;
	double scores;
	
	
	
	cout << "请输入ID" << endl;
	cin >> id;
	cout << "请输入姓名" << endl;
	cin >> name;
	if (findhs(id))
	{
		cout << "该ID已存在" << endl;
	}
	cout << "请输入成绩" << endl;
	cin >> scores;

	s.emplace_back(id, name, scores);
	string filename = "students.txt";
	savefile(filename);


	cout << "添加成功！" << endl;


}
//识别学生
void systemm::modifystudent()
{
	string id;
	cout << "输入学生ID" << endl;
	cin >> id;
	if (zxh(id) == -1)
	{
		cout << "未找到该学生信息" << endl;
		

	}
	else {
		int c = zxh(id);
		cout << s[c].getname() << " ";
		cout << s[c].getid() << " ";
		cout << s[c].getscores() << " " << endl;

	}
}
//删除学生
void systemm::deletestudent()
{
	string id;
	cout << "请输入删除学生学号"<<endl;
	cin >> id;


	int c = zxh(id);
	s.erase(s.begin() + c);

}
//显示学生
void systemm::display()
{
	for (int i = 0;i < s.size();i++)
	{
		cout  << s[i].getid() << s[i].getname() << s[i].getscores() << endl;
	}
}
//计算总分
void systemm::total()
{
	double total=0;
	for (int i = 0;i < s.size();i++)
	{
		total += s[i].getscores();
	}
	cout<<total<<endl;
}
//计算平均分
void systemm::totalaver()
{

	double total = 0;
	for (int i = 0;i < s.size();i++)
	{
		total += s[i].getscores();
	}
	cout<<(total / s.size());
}
//排序
void systemm::csort()
{
	sort(s.begin(), s.end(), compare);
	cout << "排序成功！" << endl;

}
//读取文件
void systemm::loadfile(const string& filname)
{
	ifstream file(filname);
	if (!file.is_open())
	{
		cout << "无法打开文件" << filname << endl;
		return;
	}
	string id, name;
	double scores;
	while (file >> id >> name >> scores)
	{
		student s1(id, name, scores);
		s1.set(id, name, scores);
		s.push_back(s1);
	}
	file.close();
	cout << "成功读取" << endl;
}
//写入文件
void systemm::savefile(const string& filname)
{
	ofstream file(filname);
	if (!file.is_open())
	{
		cout << "无法写入文件" << endl;
		return;
	}
	for (student& s1 : s)
	{
		file << s1.getid() << " " << s1.getname() << " " << s1.getscores() << endl;
	}
	file.close();
	cout << "已保存文件" << endl;
}


//主界面

void showMenu() {
	cout << "========== 学生成绩管理系统 ==========" << endl;
	cout << "1. 添加学生信息" << endl;
	cout << "2. 删除学生信息" << endl;
	
	cout << "3. 查询学生信息" << endl;
	cout << "4. 显示所有学生信息" << endl;
	cout << "5. 按总分排序" << endl;
	
	cout << "6. 计算总分" << endl;
	cout << "7. 计算平均分" << endl;
	cout << "8. 保存文件" << endl;
	cout << "9. 读取文件" << endl;
	cout << "0. 退出系统" << endl;
	cout << "=====================================" << endl;
	cout << "请选择操作: ";
}

int main() {
	systemm m;
	int choice;

	do {
		showMenu();
		cin >> choice;

		switch (choice) {
		case 1: m.addstudent(); break;//添加学生信息
		case 2: m.deletestudent(); break;//删除学生信息
		case 3: m.modifystudent(); break;//识别学生
		case 4: m.display(); break;//显示
		case 5: m.csort(); break;//按成绩排序
		case 6: m.total(); break;//计算总分
		case 7: m.totalaver(); break;//计算平均分
			//操作文件 
		case 8: m.savefile("students.txt"); break;
		case 9: m.loadfile("students.txt"); break;
		case 0: cout << "感谢使用，再见!" << endl; break;
		default: cout << "无效的选择，请重新输入!" << endl;
		}
	} while (choice != 0);

	return 0;
}
