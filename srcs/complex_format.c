#include "complex_format.h"
#include <limits.h>
#include <stdio.h>

static float absolute(float value)
{
	return (value < 0 ? -value : value);
}

static int gcd(int a, int b)
{
	while (b)
	{
		int remainder = a % b;
		a = b;
		b = remainder;
	}
	return (a);
}

static void print_number(float value)
{
	int denominator;
	int numerator;
	int divisor;
	float nearest;

	for (denominator = 1; denominator <= 1000; denominator++)
	{
		if (absolute(value) * denominator > 2147483000.0f)
			break;
		nearest = value * denominator;
		numerator = (nearest < 0) ? (int)(nearest - 0.5f)
			: (int)(nearest + 0.5f);
		if (absolute(value - (float)numerator / denominator)
			<= 0.0000001f * (absolute(value) + 1))
		{
			divisor = gcd(numerator < 0 ? -numerator : numerator,
				 denominator);
			if (divisor == 0)
				divisor = 1;
			numerator /= divisor;
			denominator /= divisor;
			if (denominator == 1)
				printf("%d", numerator);
			else
				printf("%d/%d", numerator, denominator);
			return;
		}
	}
	printf("%.6g", value);
}

void print_complex_pair(float real, float imag)
{
	print_number(real);
	printf(" + ");
	print_number(absolute(imag));
	printf("i\n");
	print_number(real);
	printf(" - ");
	print_number(absolute(imag));
	printf("i\n");
}
