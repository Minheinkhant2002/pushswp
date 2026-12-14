/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:51:32 by waihein           #+#    #+#             */
/*   Updated: 2026/12/14 15:05:23 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min_index(t_stack *a)
{
	int	i;
	int	min_index;

	if (!a || a->size == 0)
		return (-1);
	i = 1;
	min_index = 0;
	while (i < a->size)
	{
		if (a->data[i] < a->data[min_index])
			min_index = i;
		i++;
	}
	return (min_index);
}

void	move_min_to_top(t_stack *a)
{
	int	min_index;

	min_index = find_min_index(a);
	if (min_index > a->size / 2)
	{
		while (a->size - min_index > 0)
		{
			rra(a);
			min_index++;
		}
		return ;
	}
	while (min_index > 0)
	{
		ra(a);
		min_index--;
	}
}

double	compute_disorder(const t_stack *a)
{
	long long	total_pair;
	long long	mistake;
	int			i;
	int			j;

	total_pair = 0;
	mistake = 0;
	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			if (a->data[i] > a->data[j])
				mistake++;
			j++;
			total_pair++;
		}
		i++;
	}
	if (total_pair == 0)
		return (0.0);
	return ((double)mistake / total_pair);
}

t_sort_mode	select_adaptive_mode(double disorder)
{
	if (disorder < 0.2)
		return (SORT_SIMPLE);
	if (disorder < 0.5)
		return (SORT_MEDIUM);
	return (SORT_COMPLEX);
}

int	handle_small_stack(t_stack *a, t_stack *b)
{
	if (a->size <= 5)
	{
		sort_simple(a, b);
		return (1);
	}
	return (0);
}
