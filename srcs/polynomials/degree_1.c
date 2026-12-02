#include "resolution.h"

int		degree_one(t_ast_chain *ast, t_solutions *solutions)
{
	float a = 0;
	float b = 0;

	for (t_ast_chain *current = ast; current; current = current->next)
	{
		if (current->x.exp_p == 0)
			a = current->a;
		else if (current->x.exp_p == 1)
			b = current->a;
	}

	if (b != 0)
	{
		float x0 = -a / b;

		#ifdef USE_BONUS
		printf("x0 = -a/b\n");
		printf("x0 = -%g/%g\n", a, b);
		#endif

		solutions->roots[0] = x0;
		solutions->root_count = 1;
		printf("%g\n", x0);
		return true;
	} else {
		printf("Division by zero, no solution\n");
		return false;
	}
}
