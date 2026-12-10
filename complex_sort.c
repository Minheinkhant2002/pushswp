/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mikhant <mikhant@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:06:09 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/10 15:23:44 by mikhant          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_bits(int size)
{
	int	bits;

	bits = 0;
	while (((size - 1) >> bits) != 0)
		bits++;
	return (bits);
}

void	sort_complex(t_stack *a, t_stack *b)
{
	int	bit;
	int	bits;
	int	i;
	int	size;

	if (!assign_rank(a))
		return ;
	size = a->size;
	bits = max_bits(size);
	bits = 0;
	while (bit < bits)
	{
		i = 0;
		while (i < size)
		{
			if (((a->data[0] >> bit) & 1) == 0)
				pb(a, b);
			else
				ra(a);
			i++;
		}
		while (b->size > 0)
			pa(a, b);
		bit++;
	}
}
