#include "qLib8.h"
#include <cstdint>
#include <iostream>
#include <cmath>

using namespace qNum8;

uint16_t qNum8::sum(uint16_t x, uint16_t y, int xm, int xn, int ym, int yn)
{
	if (xm != ym || xn != yn)
	{
		printf("ERROR: Invalid input from function 'sum'.\n");
		printf("CAUSE: The Q(m,n) of the two numbers must be match.");
		exit(1);
	}

	uint16_t temp = x + y;
	int k = xm + xn;
	uint16_t ref = (1 << (k - 1));
	uint16_t max = (1 << k) - 1;
	temp = temp & max;
	if (((x & ref) != 0) && ((y & ref) != 0) && ((temp & ref) == 0))
		return ref;
	else if (((x & ref) == 0) && ((y & ref) == 0) && ((temp & ref) != 0))
		return (ref - 1);
	else
		return temp;
}

uint16_t qNum8::mult_8b(uint16_t x, uint16_t y)
{
	if ((x & 0b10000000) != 0)
		x = x + 0b1111111100000000;           //sign extension if negative
	if ((y & 0b10000000) != 0)
		y = y + 0b1111111100000000;           //sign extension if negative
	return x * y;
}

uint16_t qNum8::truncation(uint16_t x, int mi, int ni, int mo, int no)
{
	int ndiff = ni - no;
	int mdiff = mi - mo;
	int total_in_bits = mi + ni;
	int total_out_bits = mo + no;

	uint16_t temp = x;
	uint16_t in_mask = (total_in_bits >= 16) ? 0xFFFF : (uint16_t)((1U << total_in_bits) - 1);
	uint16_t out_mask = (total_out_bits >= 16) ? 0xFFFF : (uint16_t)((1U << total_out_bits) - 1);
	uint16_t max_pos_val = (total_out_bits >= 16) ? 0x7FFF : (uint16_t)((1U << (total_out_bits - 1)) - 1);
	uint16_t sign_bit = (total_in_bits >= 16) ? 0x8000 : (uint16_t)(1U << (total_in_bits - 1));
	uint16_t upBound, loBound;

	if (ndiff >= 0 && mdiff >= 0)
	{
		upBound = (max_pos_val << ndiff);
		uint16_t neg_mask = (uint16_t)~0U;
		loBound = neg_mask << (mo + ni - 1);
	}
	else
	{
		printf("ERROR: Invalid input from function 'qNum::truncation'.\n");
		printf("CAUSE: Not enought bits for truncation.");
		exit(EXIT_FAILURE);
	}

	if (x >= upBound && x < sign_bit)
		return max_pos_val;
	else if (x <= loBound && x >= sign_bit)
		return (max_pos_val + 1);
	else
	{
		if ((x & sign_bit) != 0) {
			temp = (temp - 1) ^ in_mask;
			if (ndiff > 0)
				temp = temp + (1U << (ndiff - 1));
			temp = temp >> ndiff;
			temp = temp & out_mask;
			temp = (temp ^ out_mask) + 1;
			if (temp > out_mask)
				temp = 0;
		}
		else
		{
			if (ndiff > 0)
				temp = temp + (1U << (ndiff - 1));
			temp = temp >> ndiff;
			temp = temp & out_mask;
			if (temp > max_pos_val)
				temp = max_pos_val;
		}
		return temp;
	}
}

uint32_t qNum8::print_bin(uint16_t x, int k)
{
	uint32_t temp = 0, r = 0;
	uint16_t ref = (1 << (k - 1));
	for (int j = 0; j < k; j++)
	{
		temp = uint32_t(!!((x << j) & ref));
		r = r + (temp * uint32_t(qNum8::ipow(10, k - j - 1)));
	}
	// std::cout << std::setw(k) << std::setfill('0');
	return r;
}

int qNum8::ipow(int base, uint32_t exp)
{
	int result = 1;
	while (true)
	{
		if (exp & 1)
			result *= base;
		exp >>= 1;
		if (!exp)
			break;
		base *= base;
	}

	return result;
}

uint16_t qNum8::fast_quantizer(double x, int m, int n)
{
	double max = pow(2, m - 1) - pow(2, -n);
	double min = -pow(2, m - 1);
	double h_step = pow(2, -n - 1);

	double a_max = max + h_step;
	double a_min = min - h_step;
	double mid = (a_max + a_min) / 2;

	int k = m + n;
	uint16_t ref = (1 << (k - 1));
	uint16_t bin = 0;
	uint16_t bin_max = (1 << k) - 1;

	if (x > mid)
	{
		bin = bin + (1 << (k - 1));
		a_min = mid;
		mid = (mid + a_max) / 2;

		for (int i = 1; i < k; ++i)
		{
			if (x >= mid)
			{
				bin = bin + (1 << (k - i - 1));
				a_min = mid;
				mid = (mid + a_max) / 2;
			}
			else
			{
				a_max = mid;
				mid = (mid + a_min) / 2;
			}
		}
	}
	else
	{
		a_max = mid;
		mid = (mid + a_min) / 2;

		for (int i = 1; i < k; ++i)
		{
			if (x > mid)
			{
				bin = bin + (1 << (k - i - 1));
				a_min = mid;
				mid = (mid + a_max) / 2;
			}
			else
			{
				a_max = mid;
				mid = (mid + a_min) / 2;
			}
		}
	}

	bin = (bin + ref) & bin_max;
	return bin;
}

double qNum8::fast_inverse_quantizer(uint16_t x, int m, int n)
{
	int k = m + n;
	uint16_t temp;
	uint16_t xmax = (1 << k) - 1;
	uint16_t q_min = (1 << (k - 1));
	double step = pow(2, -n);
	double result = 0;

	if (x == q_min)
		return -pow(2, m - 1);
	else if ((x & q_min) != 0)
	{
		temp = (x - 1) ^ xmax;
		for (int i = 0; i < k - 1; ++i)
		{
			if ((temp & 1) == 1)
				result = result + step;
			temp = temp >> 1;
			step = step * 2;
		}
		return -result;
	}
	else
	{
		temp = x;
		for (int i = 0; i < k - 1; ++i)
		{
			if ((temp & 1) == 1)
				result = result + step;
			temp = temp >> 1;
			step = step * 2;
		}
		return result;
	}
}
