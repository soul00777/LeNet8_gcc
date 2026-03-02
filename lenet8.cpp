#include "lenet8.h"
#include <string.h>
#include <iostream>
#include "global.h"
#include "fixed8.h"

#ifdef _WIN32
#pragma warning(disable : 4996)
#endif

int load_weight(char* path)
{
	double tempf;
	char c[10];
	char num[15];

	char* file_path[10];
	for (int i = 0; i < 10; ++i)
	{
		file_path[i] = new char[strlen(path) + 32]; 
		strcpy(file_path[i], path);
	}

	// Forward slashes work on both Windows and Linux
	strcat(file_path[0], "/image_test.txt");
	strcat(file_path[1], "/label_test.txt");
	strcat(file_path[2], "/weight1.txt");
	strcat(file_path[3], "/bias1.txt");
	strcat(file_path[4], "/weight2.txt");
	strcat(file_path[5], "/bias2.txt");
	strcat(file_path[6], "/weight3.txt");
	strcat(file_path[7], "/bias3.txt");
	strcat(file_path[8], "/weight4.txt");
	strcat(file_path[9], "/bias4.txt");

	FILE* w;

	// --- Image Test Data ---
	w = fopen(file_path[0], "r");
	if (w != NULL) {
		for (int i = 0; i < 10000; ++i)
			for (int j = 0; j < 28; ++j)
				for (int k = 0; k < 28; ++k) {
					if (fgets(c, 10, w)) { // Evaluation satisfies GCC attribute
						tempf = double(atoi(c)) / 255;
						testQ[i][j][k] = fq(tempf, 2, 6);
					}
				}
		fclose(w);
	}
	else { perror("Error opening file_path[0]"); return 1; }

	// --- Label Test Data ---
	w = fopen(file_path[1], "r");
	if (w != NULL) {
		for (int i = 0; i < 10000; ++i) {
			if (fgets(c, 10, w)) {
				label_test[i] = int(atoi(c));
			}
		}
		fclose(w);
	}
	else { perror("Error opening file_path[1]"); return 1; }

	// --- Weight 1 ---
	w = fopen(file_path[2], "r");
	if (w != NULL) {
		for (int i = 0; i < 20; ++i)
			for (int j = 0; j < 5; ++j)
				for (int k = 0; k < 5; ++k) {
					if (fgets(num, 15, w)) {
						tempf = atof(num);
						filter1Q[i][j][k] = fq(tempf, 2, 6);
					}
				}
		fclose(w);
	}
	else { perror("Error opening file_path[2]"); return 1; }

	// --- Bias 1 ---
	w = fopen(file_path[3], "r");
	if (w != NULL) {
		for (int i = 0; i < 20; ++i) {
			if (fgets(num, 15, w)) {
				tempf = atof(num);
				bias1Q[i] = fq(tempf, 4, 4);
			}
		}
		fclose(w);
	}
	else { perror("Error opening file_path[3]"); return 1; }

	// --- Weight 2 ---
	w = fopen(file_path[4], "r");
	if (w != NULL) {
		for (int i = 0; i < 50; ++i)
			for (int j = 0; j < 20; ++j)
				for (int k = 0; k < 5; ++k)
					for (int l = 0; l < 5; ++l) {
						if (fgets(num, 15, w)) {
							tempf = atof(num);
							filter2Q[i][j][k][l] = fq(tempf, 1, 7);
						}
					}
		fclose(w);
	}
	else { perror("Error opening file_path[4]"); return 1; }

	// --- Bias 2 ---
	w = fopen(file_path[5], "r");
	if (w != NULL) {
		for (int i = 0; i < 50; ++i) {
			if (fgets(num, 15, w)) {
				tempf = atof(num);
				bias2Q[i] = fq(tempf, 5, 3);
			}
		}
		fclose(w);
	}
	else { perror("Error opening file_path[5]"); return 1; }

	// --- Weight 3 ---
	w = fopen(file_path[6], "r");
	if (w != NULL) {
		for (int i = 0; i < 800; ++i)
			for (int j = 0; j < 500; ++j) {
				if (fgets(num, 15, w)) {
					tempf = atof(num);
					filter3Q[j][i] = fq(tempf, 1, 7);
				}
			}
		fclose(w);
	}
	else { perror("Error opening file_path[6]"); return 1; }

	// --- Bias 3 ---
	w = fopen(file_path[7], "r");
	if (w != NULL) {
		for (int i = 0; i < 500; ++i) {
			if (fgets(num, 15, w)) {
				tempf = atof(num);
				bias3Q[i] = fq(tempf, 5, 3);
			}
		}
		fclose(w);
	}
	else { perror("Error opening file_path[7]"); return 1; }

	// --- Weight 4 ---
	w = fopen(file_path[8], "r");
	if (w != NULL) {
		for (int i = 0; i < 500; ++i)
			for (int j = 0; j < 10; ++j) {
				if (fgets(num, 15, w)) {
					tempf = atof(num);
					filter4Q[j][i] = fq(tempf, 2, 6);
				}
			}
		fclose(w);
	}
	else { perror("Error opening file_path[8]"); return 1; }

	// --- Bias 4 ---
	w = fopen(file_path[9], "r");
	if (w != NULL) {
		for (int i = 0; i < 10; ++i) {
			if (fgets(num, 15, w)) {
				tempf = atof(num);
				bias4Q[i] = fq(tempf, 7, 1);
			}
		}
		fclose(w);
	}
	else { perror("Error opening file_path[9]"); return 1; }

	// Cleanup dynamic memory
	for (int i = 0; i < 10; ++i)
		delete[] file_path[i];

	return 0;
}

void reset_weight()
{
	for (int i = 0; i < 20; ++i)
		for (int j = 0; j < 24; ++j)
			for (int k = 0; k < 24; ++k)
				image1Q[i][j][k].reset(4, 4);

	for (int i = 0; i < 20; ++i)
		for (int j = 0; j < 12; ++j)
			for (int k = 0; k < 12; ++k)
				image1mQ[i][j][k].reset(4, 4);

	for (int i = 0; i < 50; ++i)
		for (int j = 0; j < 8; ++j)
			for (int k = 0; k < 8; ++k)
				image2Q[i][j][k].reset(5, 3);

	for (int i = 0; i < 50; ++i)
		for (int j = 0; j < 4; ++j)
			for (int k = 0; k < 4; ++k)
				image2mQ[i][j][k].reset(5, 3);

	for (int i = 0; i < 800; ++i)
		image2fQ[i].reset(5, 3);
	for (int i = 0; i < 500; ++i)
		image3Q[i].reset(5, 3);
	for (int i = 0; i < 10; ++i)
		image4Q[i].reset(7, 1);
}

void conv2d_1Q(int x)
{
	//for (int i = 0; i < 28; ++i)
	//	for (int j = 0; j < 28; ++j)
	//	{
	//		if (j == 27)
	//			printf("%02x\n", testQ[0][i][j].bin());
	//		else
	//			printf("%02x ", testQ[0][i][j].bin());
	//	}
	//printf("\n\n");

	fixed8 debug_tmp[20][24][24];
	fixed8 temp(4, 12);
	int tm = get_m(bias1Q[0]);
	int tn = get_n(bias1Q[0]);
	for (int i = 0; i < 20; ++i)
		for (int j = 0; j < 24; ++j)
			for (int k = 0; k < 24; ++k)
			{
				for (int jj = 0; jj < 5; ++jj)
					for (int kk = 0; kk < 5; ++kk)
						temp = filter1Q[i][jj][kk] * testQ[x][j + jj][k + kk] + temp;

				debug_tmp[i][j][k] = temp;


				image1Q[i][j][k] = truncate(temp, tm, tn);

				image1Q[i][j][k] = image1Q[i][j][k] + bias1Q[i];
				if ((image1Q[i][j][k].bin() & 0b10000000) != 0)
					image1Q[i][j][k].reset(tm, tn); //ReLu
				temp.reset(4, 12);
			}

	//for (int i = 0; i < 24; ++i)
	//	for (int j = 0; j < 24; ++j)
	//	{
	//		if (j == 23)
	//			printf("%04x\n", debug_tmp[0][i][j].bin());
	//		else
	//			printf("%04x ", debug_tmp[0][i][j].bin());
	//	}
	//printf("\n\n");

	//for (int i = 0; i < 24; ++i)
	//	for (int j = 0; j < 24; ++j)
	//	{
	//		if (j == 23)
	//			printf("%02x\n", image1Q[0][i][j].bin());
	//		else
	//			printf("%02x ", image1Q[0][i][j].bin());
	//	}
	//printf("\n\n");


}

void maxpool_1Q()
{
	for (int i = 0; i < 20; ++i)
		for (int j = 0; j < 12; ++j)
			for (int k = 0; k < 12; ++k)
			{
				image1mQ[i][j][k] = maxQ(image1Q[i][2 * j][2 * k], image1Q[i][2 * j + 1][2 * k], 
										 image1Q[i][2 * j][2 * k + 1], image1Q[i][2 * j + 1][2 * k + 1]);
			}

	//for (int i = 0; i < 12; ++i)
	//	for (int j = 0; j < 12; ++j)
	//	{
	//		if (j == 11)
	//			printf("%02x\n", image1mQ[0][i][j].bin());
	//		else
	//			printf("%02x ", image1mQ[0][i][j].bin());
	//	}
	//printf("\n\n");
}

void conv2d_2Q()
{
	fixed8 temp(5, 11);
	fixed8 temp2[50][20][8][8];
	fixed8 temp3(5, 11);
	int tm = get_m(bias2Q[0]);
	int tn = get_n(bias2Q[0]);
	for (int i = 0; i < 50; ++i)
		for (int j = 0; j < 20; ++j)
			for (int k = 0; k < 8; ++k)
				for (int l = 0; l < 8; ++l)
				{
					for (int kk = 0; kk < 5; ++kk)
						for (int ll = 0; ll < 5; ++ll)
							temp = filter2Q[i][j][kk][ll] * image1mQ[j][k + kk][l + ll] + temp;
					temp2[i][j][k][l] = temp;
					temp.reset(5, 11);
				}

	for (int i = 0; i < 50; ++i)
		for (int k = 0; k < 8; ++k)
			for (int l = 0; l < 8; ++l)
			{
				for (int j = 0; j < 20; ++j)
					temp3 = temp2[i][j][k][l] + temp3;
				image2Q[i][k][l] = temp3;
				image2Q[i][k][l] = truncate(image2Q[i][k][l], tm, tn);
				image2Q[i][k][l] = image2Q[i][k][l] + bias2Q[i];
				if ((image2Q[i][k][l].bin() & 0b10000000) != 0)
					image2Q[i][k][l].reset(tm, tn); //ReLu
				temp3.reset(5, 11);
			}
}

void maxpool_2Q()
{
	for (int i = 0; i < 50; ++i)
		for (int j = 0; j < 4; ++j)
			for (int k = 0; k < 4; ++k)
				image2mQ[i][j][k] = maxQ(image2Q[i][2 * j][2 * k], image2Q[i][2 * j + 1][2 * k],
										 image2Q[i][2 * j][2 * k + 1], image2Q[i][2 * j + 1][2 * k + 1]);
}

void flatQ()
{
	int cnt = 0;
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j)
			for (int k = 0; k < 50; ++k)
			{
				image2fQ[cnt] = image2mQ[k][i][j];
				cnt = cnt + 1;
			}
}

void dense_1Q()
{
	fixed8 temp(6, 10);
	int tm = get_m(bias3Q[0]);
	int tn = get_n(bias3Q[0]);
	for (int i = 0; i < 500; ++i) {
		for (int j = 0; j < 800; ++j)
			temp = image2fQ[j] * filter3Q[i][j] + temp;

		image3Q[i] = truncate(temp, tm, tn);
		image3Q[i] = image3Q[i] + bias3Q[i];
		if ((image3Q[i].bin() & 0b10000000) != 0)
			image3Q[i].reset(tm, tn);
		temp.reset(6, 10);
	}
}

void dense_2Q()
{
	fixed8 temp(7, 9);
	int tm = get_m(bias4Q[0]);
	int tn = get_n(bias4Q[0]);
	for (int i = 0; i < 10; ++i) {
		for (int j = 0; j < 500; ++j)
			temp = image3Q[j] * filter4Q[i][j] + temp;
		image4Q[i] = truncate(temp, tm, tn);
		image4Q[i] = image4Q[i] + bias4Q[i];
		temp.reset(7, 9);
	}
}

void predict(int x)
{
	int tm = get_m(bias4Q[0]);
	int tn = get_n(bias4Q[0]);
	fixed8 tempmax[10];
	int indQ = 0;
	for (int i = 0; i < 10; ++i)
	{
		if ((image4Q[i].bin() & 0b10000000) != 0)
			tempmax[i].reset(tm, tn);
		else
			tempmax[i] = image4Q[i];
	}
	uint16_t currentmaxQ = tempmax[0].bin();
	for (int i = 1; i < 10; ++i)
		if (tempmax[i].bin() > currentmaxQ)
		{
			currentmaxQ = tempmax[i].bin();
			indQ = i;
		}
	prediction[x] = indQ;
	if (prediction[x] == label_test[x])
		correct_cnt = correct_cnt + 1;
}

void show_result(int i)
{
	//if (prediction[i] == label_test[i])
	//{
	//	printf("Prediction of image[%d] is digit %d(%d)\n", i, prediction[i], label_test[i]);
	//	for (int i = 0; i < 10; ++i)
	//		printf("[%d]:%.2f ", i, image4Q[i].fiq());
	//	printf("\n");
	//}

	if (prediction[i] != label_test[i])
	{
		printf("Prediction of image[%d] is digit %d(%d)\n", i, prediction[i], label_test[i]);
		for (int i = 0; i < 10; ++i)
			printf("[%d]:%.2f ", i, image4Q[i].fiq());
		//for (int i = 0; i < 10; ++i)
		//	printf("[%d]:%2x ", i, image4Q[i].bin());
		//show_img(i);
		printf("\n");
	}
}

void show_img(int x)
{
	for (int i = 0; i < 28; ++i)
	{
		for (int j = 0; j < 28; ++j)
		{
			if (testQ[x][i][j].bin() == 0)
				printf("  ");
			else
				printf("//");
			//printf("%x", testQ[x][i][j].bin());
			if (j == 27)
				printf("\n");
		}
	}
}

void evaluate(int i)
{
	reset_weight();
	conv2d_1Q(i);
	maxpool_1Q();
	conv2d_2Q();
	maxpool_2Q();
	flatQ();
	dense_1Q();
	dense_2Q();
	predict(i);
	show_result(i);
}
