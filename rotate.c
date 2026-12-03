/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mikhant <mikhant@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:07:19 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/02 20:52:03 by mikhant          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack *s)
{
	int	first;
	int	i;

	if (s->size < 2)
		return ;
	first = s->data[0];
	i = 0;
	while (i < s->size - 1)
	{
		s->data[i] = s->data[i + 1];
		i++;
	}
	s->data[s->size - 1] = first;
}

void	ra(t_stack *a)
{
	rotate(a);
	print_op(a, op_ra, "ra\n", 3);
}

void	rb(t_stack *b)
{
	rotate(b);
	print_op(a, op_rb, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b)
{
	rotate(a);
	rotate(b);
	print_op(a, op_rr, "rr\n", 3);
}
