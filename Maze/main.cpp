/*
      GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <vector>
#include <time.h>
#include <stdio.h>
#include <iomanip>

#include "Framework.h"
using namespace std;

// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

/*
      2 Dimensional Arrays
      You can think of these as being an array of arrays

      The maze has kMazeColumnsX columns across (20 by default) represented by an array
      We then have kMazeRowsY (20) of these arrays, one for each row

      Columns and rows can be confusing so we tend to prefer working with x and y
      x is the horizontal axis (columns) across and y is the vertical axis (rows) down.

      Each single item is called a cell.

      E.g. to output the value of the cell at 16 X (column 16) and 1 Y (row 1) we would write:
      cout << map[1][16] << endl; // outputs G
*/

char map[kMazeRowsY][kMazeColumnsX] = {
	// 20 columns (x axis) by 20 rows (y axis)
	// X0   X1   X2   X3   X4   X5   X6   X7   X8   X9   X10  X11  X12  X13  X14  X15  X16  X17  X18  X19
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },//Y0
	{ 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },//Y1
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', '.', 'W', 'W', 'W', 'W', 'W', 'W', 'F', 'W' },//Y2
	{ 'W', '.', 'W', '.', 'F', '.', 'W', '.', '.', 'W', '.', 'W', 'W', '.', 'W', '.', '.', '.', '.', 'W' },//Y3
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W' },//Y4
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },//Y5
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', '.', '.', 'W' },//Y6
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },//Y7
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', '.', '.', '.', '.', 'W' },//Y8
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W', 'W' },//Y9
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W' },//Y10
	{ 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },//Y11
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', '.', '.', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W' },//Y12
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },//Y13
	{ 'W', '.', 'W', 'F', 'W', '.', 'W', '.', 'W', 'W', 'W', '.', 'W', 'F', 'W', '.', 'W', 'W', 'W', 'W' },//Y14
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', 'W', '.', '.', '.', 'W', 'W' },//Y15
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W' },//Y16
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', '.', 'W', 'W', 'W', '.', 'W', 'W', '.', 'W' },//Y17
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W' },//Y18
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },//Y19
};

void DrawMaze()
{


	int Width{ 40 };
	int Height{ 30 };


	for (int x = 0; x < kMazeColumnsX; x++)
	{
		for (int y = 0; y < kMazeRowsY; y++) {
			switch (map[y][x])
			{
			case 'W':
				ChangeColour(0, 0, 0);
				break;

			case '.':
				ChangeColour(255, 255, 255);
				break;
			case 'G':
				ChangeColour(255, 0, 0);
				break;
			case 'P':
				ChangeColour(0, 140, 255);
				break;
			case 'F':
				ChangeColour(170, 66, 3);
				break;
			}
			DrawRectangle(x * Width, y * Height, Width, Height);
		}
	}
}

int TotalFreeSpaces() {

	int NumberOfSpaces = 0;

	for (int x = 0; x < kMazeColumnsX; x++)
	{
		for (int y = 0; y < kMazeRowsY; y++)
		{
			if (map[y][x] == '.')
				NumberOfSpaces++;
		}

	}
	return NumberOfSpaces;
}



void CreateRandomSpace(char entity)
{
	int RandPos = rand() % TotalFreeSpaces();

	bool escapeloop = false;
	for (int x = 0; x < kMazeColumnsX && !escapeloop; x++)
	{
		for (int y = 0; y < kMazeRowsY && !escapeloop; y++)
		{
			if (map[y][x] == '.')
			{
				RandPos--;
				if (RandPos == 0)
				{
					map[y][x] = entity;
					escapeloop = true;
				}
			}
		}

	}
}




bool CanMoveThere(int y, int x)
{
	if (map[y][x] == '.' || map[y][x] == 'G' || map[y][x] == 'F')
	{
		return true;
	}
	else {
		return false;
	}


}



void PrintElapsedTime();

void isGoal(int y, int x, bool& HasWon, int health)
{

	if (map[y][x] == 'G')
	{
		cout << "You win!!" << endl;
		HasWon = true;
		PrintElapsedTime();
		CreateRandomSpace('G');
		StartClock();
	}

}

void FireDamage(int y, int x, bool& HasHealth, int& health)
{

	if (map[y][x] == 'F')
	{
		health = health - 1;
		cout << "You have " << health << " health" << endl;
		CreateRandomSpace('F');
	}

	if (health <= 0)
	{
		HasHealth = false;
		cout << "You Lose :(" << endl;
	}

}



void movement(int& playerX, int& playerY, bool& HasWon, int& health, bool& HasHealth)
{
	EKeyPressed GetLastKeyPressed();
	switch (GetLastKeyPressed())
	{
	case EKeyPressed::eUp:
		if (CanMoveThere(playerY - 1, playerX))
		{
			playerY -= 1;
			isGoal(playerY, playerX, HasWon, health);
			FireDamage(playerY, playerX, HasHealth, health);
			map[playerY][playerX] = 'P';
			map[playerY + 1][playerX] = '.';

		}
		break;

	case EKeyPressed::eLeft:
		if (CanMoveThere(playerY, playerX - 1))
		{
			playerX -= 1;
			isGoal(playerY, playerX, HasWon, health);
			FireDamage(playerY, playerX, HasHealth, health);
			map[playerY][playerX] = 'P';
			map[playerY][playerX + 1] = '.';

		}
		break;

	case EKeyPressed::eDown:
		if (CanMoveThere(playerY + 1, playerX))
		{
			playerY += 1;
			isGoal(playerY, playerX, HasWon, health);
			FireDamage(playerY, playerX, HasHealth, health);
			map[playerY][playerX] = 'P';
			map[playerY - 1][playerX] = '.';

		}
		break;
	case EKeyPressed::eRight:
		if (CanMoveThere(playerY, playerX + 1))
		{
			playerX += 1;
			isGoal(playerY, playerX, HasWon, health);
			FireDamage(playerY, playerX, HasHealth, health);
			map[playerY][playerX] = 'P';
			map[playerY][playerX - 1] = '.';

		}
		break;

	default:
		break;



	}



}

void PlayerLocation(int& playerX, int& playerY)
{
	bool escapeloop = false;
	for (int x = 0; x < kMazeColumnsX && !escapeloop; x++)
	{
		for (int y = 0; y < kMazeRowsY && !escapeloop; y++)
		{
			if (map[y][x] == 'P')
			{
				playerX = x;
				playerY = y;
				escapeloop = true;
			}
		}

	}

}


int main()
{
	srand(time(0)); // makes a random seed to generate a different random postion
	StartClock();

	int playerX = 0;
	int playerY = 0;
	int health = 3;
	bool HasWon = false;
	bool HasHealth = true;
	CreateRandomSpace('P');
	CreateRandomSpace('G');

	cout << "You have " << health << " health" << endl;



	PlayerLocation(playerX, playerY);





	while (UpdateFramework() && HasHealth)
	{
		DrawMaze();
		movement(playerX, playerY, HasWon, health, HasHealth);

	}
}