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

int		degree_two(t_ast_chain *ast, t_solutions *solutions)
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
		float x1 = (-b - sqrt(det)) / (2 * a);
		float x2 = (-b + sqrt(det)) / (2 * a);

		#ifdef USE_BONUS
			#ifdef USE_UNICODE
			printf("Δ = b² - 4 * a * c\n");
			printf("Δ = %g - 4 * %g * %g\n", b * b, a, c);
			printf("---\n");
			printf("x1, x2 = (-b ± √Δ) ÷ (2 * a)\n");
			printf("x1, x2 = (-%g ± √%g) ÷ (2 * %g)\n", b, det, a);
			printf("x1, x2 = (-%g ± %g) ÷ %g\n", b, sqrt(det), 2*a);
			#else
			printf("det = b^2 - 4 * a * c\n");
			printf("det = %g - 4 * %g * %g\n", b * b, a, c);
			printf("---\n");
			printf("x1, x2 = (-b +- sqrt(det)) / (2 * a)\n");
			printf("x1, x2 = (-%g +- sqrt(%g)) / (2 * %g)\n", b, det, a);
			printf("x1, x2 = (-%g +- %g) / %g\n", b, sqrt(det), 2*a);
			#endif
		#endif

		solutions->roots[0] = x1;
		solutions->roots[1] = x2;
		solutions->root_count = 2;
		printf("Discriminant is strictly positive, the two solutions are:\n");
		printf("%g\n", x1);
		printf("%g\n", x2);
	}
	else if (det == 0)
	{
		float x0 = -b / (2 * a);
		solutions->roots[0] = x0;
		solutions->root_count = 1;
		printf("Discriminant is null, the only solution is:\n");
		printf("%g\n", x0);
	}
	else if (det < 0)
	{
		int div = 2 * a;
		int real = -b;
		int imag = (int)sqrt(-det);

		printf("Discriminant is strictly negative, the two complex solutions are:\n");

		// bonus: simplify fractions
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
