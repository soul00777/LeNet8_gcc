// lenet8_vs19_win.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <ctime>
#include "lenet8.h"
#include "global.h"
#include "fixed8.h"

int main(int argc, char* argv[])
{
	if (argc == 1)
	{
		printf("Not enough input argument.\n");
		exit(EXIT_FAILURE);
	}

	if (load_weight(argv[1]) != 0)
	{
		printf("Failed to load weight files.\n");
		exit(EXIT_FAILURE);
	}
	else
	{
		printf("Loaded all weight files.\n");
		evaluate(0);
		int ni = 10000;
		clock_t begin = clock();
		for (int i = 0; i < ni; ++i)
			evaluate(i);
		clock_t end = clock();
		double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
		printf("acc: %.2f%%\n", (double(correct_cnt) / ni * 100));
		printf("Computational time: %lfs\n", time_spent);
		return 0;
	}

	//fixed8 a = fq(-10, 4, 4);
	//fixed8 b = fq(-3, 4, 4);

	//fixed8 c = a * b;
	//c = truncate(c, 6, 2);
	//std::cout << "a: " << fiq(a) << std::endl;
	//std::cout << "b: " << fiq(b) << std::endl;
	//std::cout << "c: " << fiq(c) << std::endl;
	//std::cout << c.m() << c.n() << std::endl;

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
