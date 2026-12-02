#include "ast.h"
#include <limits.h>

#define CHARSET_SPACE " \t\n\r\v\f"

static void skip_spaces(const char *str, int *i)
{
	while (str[*i] && strchr(CHARSET_SPACE, str[*i]))
		(*i)++;
}

static int is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static int parse_number(const char *str, int *i, float *number)
{
	float value = 0;
	float scale = 0.1f;
	int digits = 0;

	while (is_digit(str[*i]))
	{
		value = value * 10 + str[*i] - '0';
		(*i)++;
		digits++;
	}
	if (str[*i] == '.')
	{
		(*i)++;
		if (!is_digit(str[*i]))
			return (false);
		while (is_digit(str[*i]))
		{
			value += (str[*i] - '0') * scale;
			scale *= 0.1f;
			(*i)++;
			digits++;
		}
	}
	if (!digits)
		return (false);
	*number = value;
	return (true);
}

static int parse_term(const char *str, int *i, float *coefficient,
	int *exponent)
{
	float number = 0;
	int has_number;

	skip_spaces(str, i);
	has_number = parse_number(str, i, &number);
	skip_spaces(str, i);
	if (str[*i] == '*')
	{
		if (!has_number)
			return (false);
		(*i)++;
		skip_spaces(str, i);
		if (str[*i] != 'X')
			return (false);
	}
	if (str[*i] == 'X')
	{
		(*i)++;
		*coefficient = has_number ? number : 1;
		*exponent = 1;
		skip_spaces(str, i);
		if (str[*i] == '^')
		{
			(*i)++;
			skip_spaces(str, i);
			if (!is_digit(str[*i]))
				return (false);
			*exponent = 0;
			while (is_digit(str[*i]))
			{
				if (*exponent > (INT_MAX - (str[*i] - '0')) / 10)
					return (false);
				*exponent = *exponent * 10 + str[*i] - '0';
				(*i)++;
			}
		}
		return (true);
	}
	if (!has_number)
		return (false);
	*coefficient = number;
	*exponent = 0;
	return (true);
}

int parse_polynomial(char *equation_str, t_ast_chain *current)
{
	int i = 0;
	int is_right_term = false;
	int need_term = true;
	t_ast_chain *top = current;

	memset(current, 0, sizeof(*current));
	while (1)
	{
		char sign = '+';
		float coefficient;
		int exponent;

		skip_spaces(equation_str, &i);
		if (!equation_str[i])
			break;
		if (equation_str[i] == '=' && !is_right_term)
		{
			if (need_term)
				goto error;
			current->next = calloc(1, sizeof(t_ast_chain));
			if (!current->next)
			{
				cleanup_ast_chain(&top);
				return (false);
			}
			current = current->next;
			is_right_term = true;
			need_term = true;
			i++;
			continue;
		}
		if (equation_str[i] == '+' || equation_str[i] == '-')
			sign = equation_str[i++];
		else if (!need_term)
			goto error;
		if (!parse_term(equation_str, &i, &coefficient, &exponent))
			goto error;
		if (sign == '-')
			coefficient = -coefficient;
		if (is_right_term)
			coefficient = -coefficient;
		current->a = coefficient;
		current->x.exp_p = exponent;
		need_term = false;
		skip_spaces(equation_str, &i);
		if (equation_str[i] && equation_str[i] != '+'
			&& equation_str[i] != '-' && equation_str[i] != '=')
			goto error;
		if (equation_str[i] == '+' || equation_str[i] == '-')
		{
			current->next = calloc(1, sizeof(t_ast_chain));
			if (!current->next)
			{
				cleanup_ast_chain(&top);
				return (false);
			}
			current = current->next;
			need_term = true;
		}
	}
	if (!is_right_term || need_term)
		goto error;
	return (true);

error:
	log(1, "Invalid polynomial form: expected terms like 5, X, 4*X, or X^2 on both sides of one '='\n");
	cleanup_ast_chain(&top);
	return (false);
}

void simplify_equation(t_ast_chain **ast, int *degree)
{
	t_ast_chain *current;
	t_ast_chain *cmp;
	t_ast_chain *prev;
	t_ast_chain *sorted;
	t_ast_chain *next;

	current = *ast;
	*degree = 0;
	while (current)
	{
		prev = current;
		cmp = current->next;
		while (cmp)
		{
			if (cmp->x.exp_p == current->x.exp_p)
			{
				float old_a = cmp->a;
				prev->next = cmp->next;
				free(cmp);
				cmp = prev->next;
				current->a += old_a;
			}
			else
			{
				prev = cmp;
				cmp = cmp->next;
			}
		}
		current = current->next;
	}

	current = *ast;
	prev = NULL;
	while (current)
	{
		next = current->next;
		if (current->a == 0)
		{
			if (prev)
				prev->next = next;
			else
				*ast = next;
			free(current);
		}
		else
			prev = current;
		current = next;
	}

	sorted = NULL;
	current = *ast;
	while (current)
	{
		next = current->next;
		if (!sorted || current->x.exp_p < sorted->x.exp_p)
		{
			current->next = sorted;
			sorted = current;
		}
		else
		{
			cmp = sorted;
			while (cmp->next && cmp->next->x.exp_p <= current->x.exp_p)
				cmp = cmp->next;
			current->next = cmp->next;
			cmp->next = current;
		}
		*degree = max(current->x.exp_p, *degree);
		current = next;
	}
	*ast = sorted;
}
