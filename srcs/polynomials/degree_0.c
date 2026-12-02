#include "resolution.h"

int		degree_zero(t_ast_chain *ast, t_solutions *solutions)
{
	(void)solutions;
	float a = (ast)?ast->a:0;
	if (a == 0)
	{
		printf("Any real number is a solution.\n");
		return true;
	}
	else
	{
		printf("No solution.\n");
		return false;
	}
}
