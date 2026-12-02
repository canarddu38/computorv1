#ifndef MATHS_H
#define MATHS_H

#define MAX_ITERATIONS 10

static inline float	sqrt(float nbr)
{
	float	scale = 1.0f;
	float	x;
	float	next;
	int		i;

	if (nbr == 0)
		return (0);
	if (nbr < 0)
		return (0);
	i = 0;
	while (nbr < 1.0f && i < 128)
	{
		nbr *= 4.0f;
		scale *= 0.5f;
		i++;
	}
	while (nbr >= 4.0f && i < 128)
	{
		nbr *= 0.25f;
		scale *= 2.0f;
		i++;
	}
	x = 1.5f;
	i = 0;
	while (i < 20)
	{
		next = 0.5f * (x + nbr / x);
		if (next == x)
			break;
		x = next;
		i++;
	}
	return (x * scale);
}

#endif
