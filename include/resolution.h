#ifndef RESOLUTION_H
#define RESOLUTION_H

#include "ast.h"
#include "maths.h"

typedef struct s_solutions
{
	float	roots[3];
	int		root_count;
} t_solutions;

int		resolve_polynomial(t_ast_chain *ast, int degree,
			t_solutions *solutions);

// degrees
int		degree_zero(t_ast_chain *ast, t_solutions *solutions);
int		degree_one(t_ast_chain *ast, t_solutions *solutions);
int		degree_two(t_ast_chain *ast, t_solutions *solutions);
int		degree_three(t_ast_chain *ast, t_solutions *solutions);

#endif
