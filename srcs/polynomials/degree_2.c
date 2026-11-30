#include "resolution.h"

static float	coefficient_for_degree(t_ast_chain *ast, int exponent)
{
	while (ast)
	{
		if (ast->x.exp_p == exponent)
			return (ast->a);
		ast = ast->next;
	}
	return (0);
}

int		degree_two(t_ast_chain *ast)
{
	float a = coefficient_for_degree(ast, 2);
	float b = coefficient_for_degree(ast, 1);
	float c = coefficient_for_degree(ast, 0);

	if (a == 0)
	{
		printf("Division by zero, no quadratic solution\n");
		return (false);
	}

	float det = b * b - 4 * a * c;
	if (det > 0)
	{
		printf("a:%g b:%g c:%g\n", a, b, c);
		float x1 = (-b - sqrt(det)) / (2 * a);
		float x2 = (-b + sqrt(det)) / (2 * a);
		printf("Discriminant is strictly positive, the two solutions are:\n");
		printf("%g\n", x1);
		printf("%g\n", x2);
	}
	else if (det == 0)
	{
		float x0 = -b / (2 * a);
		printf("Discriminant is null, the only solution is:\n");
		printf("%g\n", x0);
	}
	else if (det < 0)
	{
		int div = 2 * a;
		int real = -b;
		int imag = (int)sqrt(-det);

		printf("Discriminant is strictly negative, the two complex solutions are:\n");

		// simplify
		int gcd = 1;
		for (int i = 1; i <= abs(div); i++) {
			if (real % i == 0 && imag % i == 0 && div % i == 0) {
				gcd = i;
			}
		}

		real /= gcd;
		imag /= gcd;
		div /= gcd;

		printf("%d/%d + %di/%d\n", real, div, imag, div);
		printf("%d/%d - %di/%d\n", real, div, imag, div);
	}
	return true;
}
