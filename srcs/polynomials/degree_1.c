#include "resolution.h"

int		degree_one(t_ast_chain *ast)
{
	float a = (ast)?ast->a:0;
	float b = (ast)?ast->next->a:0;

	if (b != 0)
	{
		float x0 = -a / b;
		printf("%g\n", x0);
		return true;
	} else {
		printf("Division by zero, no solution\n");
		return false;
	}
}
