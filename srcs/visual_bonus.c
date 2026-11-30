#include "ast.h"
#include "bonus.h"
#include "maths.h"

#define GRAPH_W 81
#define GRAPH_H 25
#define GRAPH_MINX -10.0f
#define GRAPH_MAXX 10.0f
#define GRAPH_MINY -10.0f
#define GRAPH_MAXY 10.0f

static float coefficient_for_degree(t_ast_chain *expr, int exponent)
{
	while (expr)
	{
		if (expr->x.exp_p == exponent)
			return (expr->a);
		expr = expr->next;
	}
	return (0);
}

static float power(float base, int exponent)
{
	float result = 1;

	while (exponent-- > 0)
		result *= base;
	return (result);
}

static float calculate(t_ast_chain *expr, float x)
{
	float result = 0;

	while (expr)
	{
		result += expr->a * power(x, expr->x.exp_p);
		expr = expr->next;
	}
	return (result);
}

static int x_to_column(float x)
{
	return ((int)(((x - GRAPH_MINX) / (GRAPH_MAXX - GRAPH_MINX))
		* (GRAPH_W - 1) + 0.5f));
}

static int y_to_row(float y)
{
	return ((int)(((GRAPH_MAXY - y) / (GRAPH_MAXY - GRAPH_MINY))
		* (GRAPH_H - 1) + 0.5f));
}

static int get_real_roots(t_ast_chain *expr, int degree, float *roots)
{
	float a = coefficient_for_degree(expr, 2);
	float b = coefficient_for_degree(expr, 1);
	float c = coefficient_for_degree(expr, 0);
	float det;

	if (degree == 1)
	{
		if (b != 0)
		{
			roots[0] = -c / b;
			return (1);
		}
	}
	else if (degree == 2 && a != 0)
	{
		det = b * b - 4 * a * c;
		if (det > 0)
		{
			roots[0] = (-b - sqrt(det)) / (2 * a);
			roots[1] = (-b + sqrt(det)) / (2 * a);
			return (2);
		}
		if (det == 0)
		{
			roots[0] = -b / (2 * a);
			return (1);
		}
	}
	return (0);
}

void visualize_graph(t_ast_chain *expr, int degree)
{
	char graph[GRAPH_H][GRAPH_W];
	float roots[2];
	int root_count;
	int x_axis = y_to_row(0);
	int y_axis = x_to_column(0);

	for (int row = 0; row < GRAPH_H; row++)
		for (int column = 0; column < GRAPH_W; column++)
			graph[row][column] = ' ';

	for (int column = 0; column < GRAPH_W; column++)
	{
		float x = GRAPH_MINX + (GRAPH_MAXX - GRAPH_MINX) * column
			/ (GRAPH_W - 1);
		float y = calculate(expr, x);
		int row = y_to_row(y);

		if (row >= 0 && row < GRAPH_H)
			graph[row][column] = '*';
	}

	for (int row = 0; row < GRAPH_H; row++)
	{
		if (row == x_axis)
			for (int column = 0; column < GRAPH_W; column++)
				if (graph[row][column] == ' ')
					graph[row][column] = '-';
		if (row != x_axis && graph[row][y_axis] == ' ')
			graph[row][y_axis] = '|';
	}
	graph[x_axis][y_axis] = '+';

	root_count = get_real_roots(expr, degree, roots);
	for (int i = 0; i < root_count; i++)
	{
		int column = x_to_column(roots[i]);
		if (column >= 0 && column < GRAPH_W)
			graph[x_axis][column] = 'O';
	}

	printf("\nGraph (x: %.0f..%.0f, y: %.0f..%.0f; O = real solution):\n",
		GRAPH_MINX, GRAPH_MAXX, GRAPH_MINY, GRAPH_MAXY);
	for (int row = 0; row < GRAPH_H; row++)
	{
		for (int column = 0; column < GRAPH_W; column++)
			printf("%c", graph[row][column]);
		printf("\n");
	}
}
