#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include <windows.h>
#include <stdio.h>
using namespace std;
void gotoxy(int x, int y)
{
	COORD coord = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void PaintWindow(int startX, int startY, int width, int height)
{
	int i = 0;//循环变量i初始化
	//打印顶部   
	//光标定位 找规律 ┗  ┛ ┏ ┓ ┃ ━
	//顶部 y行不变 x 列在变 (x到x+width)
	gotoxy(startX, startY); //光标起始
	printf("┏"); //光标起始定位先打印左上角
	for (i = 0; i < width - 2; i++)  //控制循环次数width-2次 打印顶部
	{

		printf("━ ");
	}
	printf("┓");
	//左边 x列不变 y行在变 (y到y+height) 打印左竖线
	for (i = 1; i <= height - 2; i++)  //竖线这边i初始值为1（第一行打过了） <=
	{
		gotoxy(startX, startY + i);//打印左竖线时光标一直移动  Y行在变
		printf("┃");     //打印左竖线
	}

	//右边 x不变 =startx+width-1(x列) y在变 y 到 y+height(y行)右竖线
	for (i = 1; i <= height - 2; i++)//竖线这边i初始值为1（第一行打过了） <=
	{
		gotoxy(startX + width * 2 - 3, startY + i);// startx+(width-1)*2-1 宽一//个横杠两个字符 横杠中文字符占两列
		printf("┃");   //打印右竖线
	}

	//底部 x在变化    y不变 （x到x+width） ━ 打印
	gotoxy(startX, startY + height - 1);//找到左下角    
	printf("┗");//打印左下角
	for (i = 0; i < width - 2; i++) //打印底部 打印横杠
	{
		printf("━ ");
	}
	printf("┛");//打印右下角

	gotoxy(startX, startX + height);
}
//定义类
class CLabel //标签的类
{
public:
	//构造函数
	CLabel(int _x, int _y, const char* _content = nullptr)
	{
		this->x = _x;
		this->y = _y;
		memset(this->content, 0, sizeof(content));
		if (content != nullptr)
		{
			strcpy(this->content, _content);
		}
	}
	void show()
	{
		gotoxy(this->x, this->y);
		cout << content << endl;
	}
private:
	//属性
	int x;
	int y;
	char content[20];

protected:
};

class CEdit //编辑框的类
{
public:
	//构造函数
	CEdit(int _x, int _y, int _w, int _h, int _ips, int _maxLenth, int _inputType, const char* _content = nullptr)
	{
		this->x = _x;
		this->y = _y;
		this->w = _w;
		this->h = _h;
		memset(content, 0, sizeof(content));
		if (content != nullptr)
		{
			strcpy(this->content, content);
		}
		this->ips = _ips;
		this->maxLenth = _maxLenth;
		this->inputType = _inputType;

	}
	//行为
	void show()
	{
		PaintWindow(x, y, w, h);
		cout << content << endl;
	}
private:;
	   //属性
	   int x, y;//位置
	   int w, h;//大小
	   int ips;//显示格式1明文 0密文
	   int maxLenth;//输入字符串的最大长度
	   int inputType;//输入字符的类型1数字2字母3数字加字母4中文
	   char content[20];//内容

protected:
};

class CButton //按钮的类
{
public:
	//构造函数
	CButton(int _x, int _y, int _w, int _h, const char* _content = nullptr)
	{
		this->x = _x;
		this->y = _y;
		this->w = _w;
		this->h = _h;
		memset(content, 0, sizeof(content));
		if (_content != nullptr)
		{
			strcpy(this->content, _content);
		}
	}
	//行为
	void show() {
		PaintWindow(x, y, w, h);
		int len = strlen(content);
		int X = x + 1 + ((w - 2) * 2 - len) / 2;  // 水平居中
		int Y = y + 1;  // 垂直居中
		gotoxy(X, Y);//字的大小
		cout << content << endl;
	}
private:
	//属性
	int x, y;//位置
	int w, h;//大小
	char content[20];//内容
protected:
};
int main() {
	//绘制窗口
	PaintWindow(5, 5, 25, 20);
	//绘制标签
	CLabel title_lab(25, 8, "登录界面");
	title_lab.show();
	CLabel name(10, 10, "账号");
	name.show();
	CLabel pwd(10, 15, "密码");
	pwd.show();
	//绘制编辑框
	PaintWindow(20, 10, 15, 3);
	PaintWindow(20, 15, 15, 3);
	//绘制按钮
	CButton register_t(15, 20, 5, 3, "注册");
	register_t.show();
	CButton login(35, 20, 5, 3, "登录");
	login.show();
	while (1);
	return 0;
}