/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:25:49 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/04 14:19:38 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reset_ops(long *ops)
{
	int	i;

	i = 0;
	while (i < op_count)
	{
		ops[i] = 0;
		i++;
	}
}

int	init_stacks(t_stack *a, t_stack *b, int n, long *ops)
{
	reset_ops(ops);
	a->data = malloc(sizeof(int) * n);
	b->data = malloc(sizeof(int) * n);
	a->size = 0;
	b->size = 0;
	a->ops = ops;
	b->ops = ops;
	if (!a->data || !b->data)
	{
		free(a->data);
		free(b->data);
		a->data = NULL;
		b->data = NULL;
		return (0);
	}
	return (1);
}

static int	count_smaller(const int *data, int size, int value)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < size)
	{
		if (data[i] < value)
			count++;
		i++;
	}
	return (count);
}

int	assign_ranks(t_stack *a)
{
	int	*rank;
	int	i;

	rank = malloc(sizeof(int) * a->size);
	if (!rank)
		return (0);
	i = 0;
	while (i < a->size)
	{
		rank[i] = count_smaller(a->data, a->size, a->data[i]);
		i++;
	}
	i = 0;
	while (i < a->size)
	{
		a->data[i] = rank[i];
		i++;
	}
	free(rank);
	return (1);
}
