/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mikhant <mikhant@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:55:42 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/02 20:45:13 by mikhant          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_arg(t_stack *a, char **args, int count)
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
