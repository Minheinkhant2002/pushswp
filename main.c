/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/07 13:37:58 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_stacks(t_stack *a, t_stack *b)
{
	free(a->data);
	free(b->data);
}

int	find_min_index(t_stack *a)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	while (i < a->size)
	{
		j = 0;
		count = 0;
		while (j < a->size)
		{
			if (a->data[i] < a->data[j])
				count++;
			j++;
		}
		if (count == a->size - 1)
			return (i);
		i++;
	}
	return (-1);
}

void	sort_three(t_stack *a)
{
	if (count_smaller(a->data, a->size, a->data[0]) == 2)
		ra(a);
	else if (count_smaller(a->data, a->size, a->data[1]) == 2)
		rra(a);
	if (a->data[0] > a->data[1])
		sa(a);
}

int	is_sorted(t_stack *a, int n)
{
	int	i;

	i = n - 1;
	while (i > 0)
	{
		if (a->data[i] < a->data[i - 1])
			return (0);
		i--;
	}
	return (1);
}

/* for main returning 1 mean failure */
int	main(int argc, char **argv)
{
	int		n;
	t_stack	a;
	t_stack	b;
	long	ops[OP_COUNT];

	n = argc - 1;
	if (!init_stacks(&a, &b, n, ops))
		return (1);
	if (!parse_args(&a, &argv[1], n))
	{
		write(2, "Error\n", 6);
		free_stacks(&a, &b);
		return (1);
	}
	if (is_sorted(&a, n))
	{
		free_stacks(&a, &b);
		return (0);
	}
	if (a.size <= 2)
		sa(&a);
	else if (a.size == 3)
		sort_three(&a);
	free_stacks(&a, &b);
}
