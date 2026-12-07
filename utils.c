/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:51:32 by waihein           #+#    #+#             */
/*   Updated: 2026/12/07 13:51:33 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	move_min_to_top(t_stack *a)
{
	int	min_index;

	min_index = find_min_index(a);
	while (min_index > 0)
	{
		ra(a);
		min_index--;
	}
}
