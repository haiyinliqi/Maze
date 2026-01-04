#include"Maze.h"
#include<cmath>
#include<string>
#include<iostream>
int main() {
	for (int i = 10; i < 200; i += i / 10 * 2) {
		maze::Maze maze(i, i, std::max(3, 500 / i), false);
		maze.start();
	}

	return 0;
}
