/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:55:42 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/04 16:18:22 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_args(t_stack *a, char **args, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (!is_valid_int(args[i], &a->data[i]))
			return (0);
		i++;
	}
	a->size = count;
	return (!has_duplicate(a->data, count));
}
