/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:42:00 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/14 15:04:37 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_pos(t_stack *s, int value)
{
	int	i;

	i = 0;
	while (i < s->size)
	{
		if (s->data[i] == value)
			return (i);
		i++;
	}
	return (-1);
}

static void	bring_to_top(t_stack *b, int pos)
{
	int	n;

	n = b->size;
	if (pos <= n / 2)
	{
		while (pos > 0)
		{
			rb(b);
			pos--;
		}
	}
	else
	{
		while (pos < n)
		{
			rrb(b);
			pos++;
		}
	}
}

static void	push_chunks(t_stack *a, t_stack *b, int size)
{
	int	pushed;

	pushed = 0;
	while (a->size > 0)
	{
		if (a->data[0] <= pushed)
		{
			pb(a, b);
			if (b->size > 1)
				rb(b);
			pushed++;
		}
		else if (a->data[0] <= pushed + size)
		{
			pb(a, b);
			pushed++;
		}
		else
			ra(a);
	}
}

static void	pull_back(t_stack *a, t_stack *b)
{
	while (b->size > 0)
	{
		bring_to_top(b, find_pos(b, b->size - 1));
		pa(a, b);
	}
}

void	sort_medium(t_stack *a, t_stack *b)
{
	int	k;
	int	size;

	if (handle_small_stack(a, b))
		return ;
	k = 0;
	while ((k + 1) * (k + 1) <= a->size)
		k++;
	if (k < 1)
		k = 1;
	size = a->size / k;
	push_chunks(a, b, size);
	pull_back(a, b);
}
