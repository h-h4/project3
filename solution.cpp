#include <iostream>
#include <Windows.h>
#include <cmath>
using namespace std;

const int TILE_EMPTY = 0;   // 빈칸
const int TILE_PLAYER = 1;   // 플레이어
const int TILE_MON1 = 2;   // 몬스터 A
const int TILE_MON2 = 3;   // 몬스터 B
const int TILE_MON3 = 4;   // 몬스터 C
const int TILE_BOSS = 5;   // 보스

const char DISP_EMPTY = '-';
const char DISP_PLAYER = 'P';
const char DISP_MON1 = 'a';
const char DISP_MON2 = 'b';
const char DISP_MON3 = 'c';
const char DISP_BOSS = 'B';

// 시야 밖(#) 은 별도로 사용
const char DISP_OUTSIDE = '#';

const int WIDTH = 20;
const int HEIGHT = 10;

int map[WIDTH * HEIGHT] =
{
	// 0행
	0,0,0,0,0,  2,0,0,0,0,  0,0,0,0,0,  0,0,0,0,0,
	// 1행
	0,0,3,0,0,  0,0,0,0,0,  0,0,0,0,4,  0,0,0,0,0,
	// 2행
	0,0,0,0,0,  0,0,2,0,0,  0,0,0,0,0,  0,0,0,0,0,
	// 3행
	0,0,0,0,0,  0,0,0,0,3,  0,0,0,0,0,  0,0,0,0,0,
	// 4행
	0,0,0,0,0,  0,0,0,1,0,  0,0,0,0,0,  0,0,2,0,0,
	// 5행
	0,0,0,0,0,  4,0,0,0,0,  0,0,0,0,0,  0,0,0,0,0,
	// 6행
	0,3,0,0,0,  0,0,0,0,0,  0,0,0,2,0,  0,0,0,0,0,
	// 7행
	0,0,0,0,0,  0,0,4,0,0,  0,0,0,0,0,  0,3,0,0,0,
	// 8행
	0,0,0,0,0,  0,0,0,0,0,  0,2,0,0,0,  0,0,0,0,0,
	// 9행
	0,0,0,0,0,  0,0,0,0,0,  0,0,0,0,0,  0,0,0,5,0,
};

// 상, 하, 좌, 우 입력
const int DIR_UP = 1;
const int DIR_DOWN = 2;
const int DIR_LEFT = 3;
const int DIR_RIGHT = 4;

void displayMap(int playerX, int playerY) {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			// 플레이어 시야 범위(5칸) 밖은 #으로 표시
			if (abs(playerX - x) > 5 || abs(playerY - y) > 5) {
				cout << DISP_OUTSIDE;
				continue;
			}
			int tile = map[y * WIDTH + x];
			char dispChar;
			switch (tile) {
			case TILE_EMPTY:
				dispChar = DISP_EMPTY;
				break;
			case TILE_PLAYER:
				dispChar = DISP_PLAYER;
				break;
			case TILE_MON1:
				dispChar = DISP_MON1;
				break;
			case TILE_MON2:
				dispChar = DISP_MON2;
				break;
			case TILE_MON3:
				dispChar = DISP_MON3;
				break;
			case TILE_BOSS:
				dispChar = DISP_BOSS;
				break;
			default:
				dispChar = '?';
				break;
			}
			cout << dispChar;
		}
		cout << endl;
	}
}

int main() {
	int playerX = 8; // 플레이어 초기 X 좌표
	int playerY = 4; // 플레이어 초기 Y 좌표
	map[playerY * WIDTH + playerX] = TILE_PLAYER; // 맵에 플레이어 위치 설정
	while (true) {
		system("cls"); // 콘솔 화면 지우기
		displayMap(playerX, playerY); // 맵 출력
		cout << "1)상 2)하 3)좌 4)우 5)게임 종료: ";
		char input;
		cin >> input;
		int newX = playerX;
		int newY = playerY;
		if (input == '1') {
			newY--;
		}
		else if (input == '2') {
			newY++;
		}
		else if (input == '3') {
			newX--;
		}
		else if (input == '4') {
			newX++;
		}
		else if (input == '5') {
			break; // 게임 종료
		}
		else {
			cout << "잘못된 입력입니다!";
			Sleep(1000);
			continue;
		}
		// 맵 경계 검사
		if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
			// 몬스터와의 충돌 검사
			if (map[newY * WIDTH + newX] != TILE_EMPTY) {
				cout << "몬스터가 있어 이동할 수 없습니다!";
				Sleep(1000);
				continue;
			}
			// 이전 위치를 빈칸으로 설정
			map[playerY * WIDTH + playerX] = TILE_EMPTY;
			// 새로운 위치로 이동
			playerX = newX;
			playerY = newY;
			map[playerY * WIDTH + playerX] = TILE_PLAYER;
		}
		else {
			cout << "밖으로 나갈 수 없습니다!";
			Sleep(1000);
		}
	}
	return 0;
}