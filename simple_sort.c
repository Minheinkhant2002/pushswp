/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:21:34 by waihein           #+#    #+#             */
/*   Updated: 2026/12/07 14:21:34 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a)
{
	if (count_smaller(a->data, a->size, a->data[0]) == 2)
		ra(a);
	else if (count_smaller(a->data, a->size, a->data[1]) == 2)
		rra(a);
	if (a->data[0] > a->data[1])
		sa(a);
}

void	sort_simple(t_stack *a, t_stack *b)
{
	while (a->size > 3)
	{
		move_min_to_top(a);
		pb(a, b);
	}
	if (a->size == 3)
		sort_three(a);
	else if (a->size == 2 && a->data[0] > a->data[1])
		sa(a);
	while (b->size > 0)
		pa(a, b);
}
