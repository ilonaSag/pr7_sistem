
#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;
class Game {
public:
	struct Snake {
		int x;
		int y;
		Snake* next;

	};

	Snake* head = nullptr;
	Snake* tail = nullptr;

	const int width = 10;
	const int height = 10;
	char area[9][9];
	bool ending = false;
	int score;
	char direction;
	int appleX, appleY;

	void Setup() {
		ending = false;
		score = 0;
		direction = 'r';
		head = new Snake;
		head->x = 0;
		head->y = 0;
		tail = head;
		tail->next = nullptr;
		GenerateApple();
	}

	void GenerateApple() {
		bool onSnake;
		do {
			onSnake = false;
			appleX = rand() % 9;
			appleY = rand() % 9;
			for (Snake* i = head; i != nullptr; i = i->next) {
				if (i->x == appleX && i->y == appleY) {
					onSnake = true;
					break;
				}
			}
		} while (onSnake);
	}

	void Generate() {
		system("cls");
		for (int i = 0; i < 9; i++) {
			for (int j = 0; j < 9; j++) {
				area[i][j] = '-';
			}
		}
		area[appleY][appleX] = 'O';
		for (Snake* i = head; i != nullptr; i = i->next) {
			area[i->y][i->x] = '*';
		}
		for (int i = 0; i < 9; i++) {
			for (int j = 0; j < 9; j++) {
				cout << area[i][j] << " ";
			}
			cout << endl;
		}
	}

	void Input() {
		if (_kbhit()) {
			switch (_getch()) {
			case 'w':
				if (direction != 'd')
					direction = 'u';
				break;
			case 's':
				if (direction != 'u')
					direction = 'd';
				break;
			case 'a':
				if (direction != 'r')
					direction = 'l';
				break;
			case 'd': if
				(direction != 'l')
				direction = 'r';
				break;
			}
		}
	}

	void Move() {
		int oldX = head->x;
		int oldY = head->y;
		switch (direction) {
		case 'u':
			head->y--;
			break;
		case 'd':
			head->y++;
			break;
		case 'l':
			head->x--;
			break;
		case 'r':
			head->x++;
			break;
		}

		if (head->x < 0 || head->x >= 9 || head->y < 0 || head->y >= 9) {
			ending = true;
			return;
		}
		if (head->x == appleX && head->y == appleY) {
			Snake* newSegment = new Snake{ oldX, oldY, nullptr };
			tail->next = newSegment;
			tail = newSegment;
			score++;
			GenerateApple();
		}
		else {
			if (head->next != nullptr) {
				Snake* current = head->next;
				int prevX = oldX;
				int prevY = oldY;

				while (current != nullptr) {
					int tempX = current->x;
					int tempY = current->y;
					current->x = prevX;
					current->y = prevY;
					prevX = tempX;
					prevY = tempY;
					current = current->next;
				}
			}
		}
}
};
int main()
{
	Game snake;
	snake.Setup();
	while (!(snake.ending)) {
		snake.Generate();
		snake.Input();
		snake.Move();
		Sleep(200);
	}
}
