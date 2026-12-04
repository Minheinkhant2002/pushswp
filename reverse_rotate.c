/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:10:41 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/04 16:14:31 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rev_rotate(t_stack *s)
{
	int	i;
	int	last;

	if (s->size < 2)
		return ;
	last = s->data[s->size - 1];
	i = s->size - 1;
	while (i > 0)
	{
		s->data[i] = s->data[i - 1];
		i--;
	}
	s->data[0] = last;
}

void	rra(t_stack *a)
{
	rev_rotate(a);
	print_op(a, op_rra, "rra\n", 4);
}

void	rrb(t_stack *b)
{
	rev_rotate(b);
	print_op(b, op_rrb, "rrb\n", 4);
}

void	rrr(t_stack *a, t_stack *b)
{
	rev_rotate(a);
	rev_rotate(b);
	print_op(a, op_rrr, "rrr\n", 4);
}
