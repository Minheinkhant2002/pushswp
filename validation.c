/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:55:39 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/04 13:33:39 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_valid_int(const char *s, const char *end, int *out)
{
	long	n;
	int		sign;

	sign = 1;
	if (s != end && (*s == '+' || *s == '-'))
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	if (s == end)
		return (0);
	n = 0;
	while (s != end && *s >= '0' && *s <= '9')
	{
		n = n * 10 + (*s++ - '0');
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			return (0);
	}
	if (s != end)
		return (0);
	*out = (int)(n * sign);
	return (1);
}

int	has_duplicate(const int	*data, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (data[i] == data[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
