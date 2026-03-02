#pragma once

int load_weight(char* path);
void reset_weight();
void conv2d_1Q(int);
void maxpool_1Q();
void conv2d_2Q();
void maxpool_2Q();
void flatQ();
void dense_1Q();
void dense_2Q();
void predict(int);
void show_result(int);
void show_img(int);
void evaluate(int);