#include "resolution.h"

static int (*resolution_table[])(t_ast_chain*, t_solutions*) = {
	degree_zero,
	degree_one,
    degree_two,
    degree_three
};

int	resolve_polynomial(t_ast_chain *ast, int degree,
	t_solutions *solutions)
{
	t_ast_chain *current = ast;
	int max_handled_degree = sizeof(resolution_table) / sizeof(resolution_table[0]);

	// k = k style equation
	if (!ast)
	{
		printf("Reduced form: K * X^0 = K * X^0\n");
		printf("Any real number is a solution.\n");
		return 0;
	}

	// add a const a=0 to equation if no const yet
	if (ast->x.exp_p != 0)
	{
		t_ast_chain new = {.a=0, .x={.exp_p=0}, .next=ast};
		ast = &new;
	}

	printf("Reduced form: ");
	while (current)
	{
		printf("%c%g * X^%d", (current == ast && current->a < 0)?'-':'\0', (current->a < 0)?-current->a:current->a, current->x.exp_p);
		if (current->next && current->next->a >= 0)
			printf(" + ");
		else if (current->next && current->next->a < 0)
			printf(" - ");
		current = current->next;
	}

	printf(" = 0\n");
	if (degree > 0)
		printf("Polynomial degree: %d\n", degree);
	if (degree >= max_handled_degree)
	{
		printf("The polynomial degree is strictly greater than %i, I can't solve.\n", max_handled_degree - 1);
		return false;
	}

	return (resolution_table[degree](ast, solutions));
}
