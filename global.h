#pragma once
#include "fixed8.h"

	extern int label_test[10000];
	extern int prediction[10000];
	extern fixed8 testQ[10000][28][28];
	extern fixed8 filter1Q[20][5][5];
	extern fixed8 bias1Q[20];
	extern fixed8 image1Q[20][24][24];
	extern fixed8 image1mQ[20][12][12];
	extern fixed8 filter2Q[50][20][5][5];
	extern fixed8 bias2Q[50];
	extern fixed8 image2Q[50][8][8];
	extern fixed8 image2mQ[50][4][4];
	extern fixed8 image2fQ[800];
	extern fixed8 filter3Q[500][800];
	extern fixed8 bias3Q[500];
	extern fixed8 image3Q[500];
	extern fixed8 filter4Q[10][500];
	extern fixed8 bias4Q[10];
	extern fixed8 image4Q[10];
	extern int correct_cnt;


