#include<iostream>
#include<iomanip>
#include<ctime>
#include<cstdlib>
#include<conio.h>
#include<Windows.h>
using namespace std;

void clearScreen()
{
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD topLeft = { 0, 0 };
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	DWORD length, written;

	GetConsoleScreenBufferInfo(hOut, &csbi);
	length = csbi.dwSize.X * csbi.dwSize.Y;

	FillConsoleOutputCharacter(hOut, ' ', length, topLeft, &written);
	FillConsoleOutputAttribute(hOut, csbi.wAttributes, length, topLeft, &written);
	SetConsoleCursorPosition(hOut, topLeft);
}


int rand_num(void)
{
	
	return rand() % (18 - 2) + 1;
}


class map
{
protected:
	int rows = 20;
	int colum = 25;
	int X = rand() % (rows  - 2) + 1;
	int Y = rand() % (colum - 2) + 1;
	int a = rand() % (rows - 2) + 1;
	int b = rand() % (colum - 2) + 1;
	char** snake = nullptr;
	int score;
	void set_score() { score = 0; }
	string name;
public:
	void set_name(string name);
	void array(void);
	void print(void);

};
void map::set_name(string name)
{
	this->name = name;
}
void map::array()
{
	snake = new char* [rows];
	for (int i = 0; i < rows; i++)
	{
		snake[i] = new char[colum];
	}

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < colum; j++)
		{
			if (i == 0 || i == rows - 1 || j == 0 || j == colum - 1)
			{
				snake[i][j] = '#';
			}
			else
			{
				snake[i][j] = ' ';
			}
		}
		cout << endl;
	}
	//
	
}
	
void map::print()
{

	snake[X][Y] = '-';

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < colum; j++)
		{
			cout << snake[i][j] << ' ';
		}
		cout << endl;
	}
	
	cout << "The score of " << name << " is: " << score;
}

class logic :public map
{
protected:
	char key;
	int bodyX[500];
	int bodyY[500];
	int length = 1;
public:
	void moving_logic();

};

void logic::moving_logic()
{

	

	do
	{

		if (_kbhit())
		{
			key = _getch();
			snake[X][Y] = ' ';
			if (key == 'W' || key == 'w') {
				X--;
			}
			else if (key == 'S' || key == 's') {
				X++;
			}
			else if (key == 'A' || key == 'a') {
				Y--;
			}
			else if (key == 'D' || key == 'd') {
				Y++;
			}
		}

		if (X <= 0 || X >= rows - 1 || Y <= 0 || Y >= colum - 1)
		{
			break;
		}
		for (int i = length; i > 0; i--)
		{
			bodyX[i] = bodyX[i - 1];
			bodyY[i] = bodyY[i - 1];
		}

		bodyX[0] = X;
		bodyY[0] = Y;

		snake[a][b] = '@';
	
		
		if (X == a && Y == b)
		{
			snake[a][b] = ' ';
			score += 10;
			length++;
			a = rand() % (rows - 2) + 1;
			b = rand() % (colum - 2) + 1;
		}

		
		for (int i = 1; i < rows - 1; i++)
			for (int j = 1; j < colum - 1; j++)
				snake[i][j] = ' ';

	
		snake[a][b] = '@';

		
		snake[bodyX[0]][bodyY[0]] = '-'; // head
		for (int i = 1; i < length; i++)
		{
			snake[bodyX[i]][bodyY[i]] = 'o'; // body
		}



		//system("cls");
		

		clearScreen();


		print();

		Sleep(50);
		

	} while (true);
}




int main(void)
{
	srand(time(0));

	string name;
	cout << "enter the name of the player: ";
	cin >> name;
	
		logic l1;
		l1.set_name(name);
		l1.array();      // Create the map
		l1.print();      // Show initial position
		l1.moving_logic(); // Start snake movement


	return 0;
}

