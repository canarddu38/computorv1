#include "resolution.h"
#include "complex_format.h"

static float coefficient_for_degree(t_ast_chain *ast, int exponent)
{
	while (ast)
	{
		if (ast->x.exp_p == exponent)
			return (ast->a);
		ast = ast->next;
	}
	return (0);
}

static float absolute(float value)
{
	return (value < 0 ? -value : value);
}

static float evaluate(float a, float b, float c, float d, float x)
{
	return (((a * x + b) * x + c) * x + d);
}

static int close_to_zero(float a, float b, float c, float d, float x, float value)
{
	float scale = absolute(a * x * x * x) + absolute(b * x * x) + absolute(c * x) + absolute(d) + 1;
	return (absolute(value) <= 0.00001f * scale);
}

static int add_root(float *roots, int count, float root)
{
	if (root == 0)
		root = 0;
	for (int i = 0; i < count; i++)
		if (absolute(roots[i] - root) <= 0.0001f * (absolute(root) + 1))
			return (count);
	roots[count++] = root;
	return (count);
}

static float bisect_root(float a, float b, float c, float d, float left, float right)
{
	float left_value = evaluate(a, b, c, d, left);

	for (int i = 0; i < 80; i++)
	{
		float middle = (left + right) / 2;
		float middle_value = evaluate(a, b, c, d, middle);

		if (middle_value == 0)
			return (middle);

		if ((left_value < 0) == (middle_value < 0))
		{
			left = middle;
			left_value = middle_value;
		}
		else
			right = middle;
	}
	return ((left + right) / 2);
}

static void sort_roots(float *roots, int count)
{
	for (int i = 0; i < count; i++)
		for (int j = i + 1; j < count; j++)
			if (roots[j] < roots[i])
			{
				float temp = roots[i];
				roots[i] = roots[j];
				roots[j] = temp;
			}
}

static int find_real_roots(float a, float b, float c, float d, float *roots)
{
	float bound = 1;
	float max_ratio = absolute(b / a);
	float critical[2];
	float critical_det = 4 * b * b - 12 * a * c;
	int critical_count = 0;
	float points[4];
	int point_count = 0;
	int root_count = 0;

	if (absolute(c / a) > max_ratio)
		max_ratio = absolute(c / a);
	if (absolute(d / a) > max_ratio)
		max_ratio = absolute(d / a);

	bound += max_ratio;
	if (critical_det >= 0)
	{
		#ifdef USE_BONUS
			#ifdef USE_UNICODE
			printf("Δ = √%g\n", critical_det);
			printf("Δ = %g\n", sqrt(critical_det));
			printf("---\n");
			printf("x1, x2 = (-2 * b ± Δ) / (6 * a)\n");
			printf("x1, x2 = (%g ± %g) / %g\n", -2 * b, critical_det, 6 * a);
			#else
			printf("det = sqrt(%g)\n", critical_det);
			printf("det = %g\n", sqrt(critical_det));
			printf("---\n");
			printf("x1, x2 = (-2 * b +- det) / (6 * a)\n");
			printf("x1, x2 = (%g +- %g) / %g\n", -2 * b, critical_det, 6 * a);
			#endif
		#endif

		float delta = sqrt(critical_det);
		critical[critical_count++] = (-2 * b - delta) / (6 * a);
		critical[critical_count++] = (-2 * b + delta) / (6 * a);

		// sort roots
		if (critical[1] < critical[0])
		{
			float temp = critical[0];
			critical[0] = critical[1];
			critical[1] = temp;
		}
	}
	points[point_count++] = -bound;
	for (int i = 0; i < critical_count; i++)
		if (critical[i] > -bound && critical[i] < bound)
			points[point_count++] = critical[i];

	points[point_count++] = bound;
	for (int i = 0; i < point_count; i++)
	{
		float value = evaluate(a, b, c, d, points[i]);
		if (close_to_zero(a, b, c, d, points[i], value)) // root is found
			root_count = add_root(roots, root_count, points[i]);

		if (i + 1 < point_count)
		{
			float next_value = evaluate(a, b, c, d, points[i + 1]);
			if (value != 0 && next_value != 0
				&& (value < 0) != (next_value < 0))
				root_count = add_root(roots, root_count, bisect_root(a, b, c, d, points[i], points[i + 1]));
		}
	}
	sort_roots(roots, root_count);
	return (root_count);
}

int degree_three(t_ast_chain *ast, t_solutions *solutions)
{
	float a = coefficient_for_degree(ast, 3);
	float b = coefficient_for_degree(ast, 2);
	float c = coefficient_for_degree(ast, 1);
	float d = coefficient_for_degree(ast, 0);
	float roots[3];
	int root_count;

	if (a == 0)
	{
		printf("Division by zero, no cubic solution\n");
		return (false);
	}
	root_count = find_real_roots(a, b, c, d, roots);
	solutions->root_count = root_count;
	for (int i = 0; i < root_count; i++)
		solutions->roots[i] = roots[i];

	if (root_count == 1)
	{
		float pair_sum = roots[0] + b / a;
		float pair_real = -pair_sum / 2;
		float pair_imag_sq = c / a + roots[0] * pair_sum - pair_real * pair_real;
		if (pair_imag_sq > 0)
		{
			printf("One real solution and two complex solutions:\n");
			printf("%g\n", roots[0]);
			print_complex_pair(pair_real, sqrt(pair_imag_sq));
		}
		else
		{
			printf("The real solution is:\n%g\n", roots[0]);
		}
	}
	else
	{
		printf("The real solutions are:\n");
		for (int i = 0; i < root_count; i++)
			printf("%g\n", roots[i]);
	}
	return (true);
}
