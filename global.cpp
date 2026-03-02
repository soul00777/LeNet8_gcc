#include "global.h"


int label_test[10000];
int prediction[10000];
fixed8 testQ[10000][28][28];
fixed8 filter1Q[20][5][5];
fixed8 bias1Q[20];
fixed8 image1Q[20][24][24];
fixed8 image1mQ[20][12][12];
fixed8 filter2Q[50][20][5][5];
fixed8 bias2Q[50];
fixed8 image2Q[50][8][8];
fixed8 image2mQ[50][4][4];
fixed8 image2fQ[800];
fixed8 filter3Q[500][800];
fixed8 bias3Q[500];
fixed8 image3Q[500];
fixed8 filter4Q[10][500];
fixed8 bias4Q[10];
fixed8 image4Q[10];
int correct_cnt = 0;