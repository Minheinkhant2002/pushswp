/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:24:50 by waihein           #+#    #+#             */
/*   Updated: 2026/12/05 13:30:57 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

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
		if (count ==(a->size - 1))
			return (i);
		i++;
	}
}

int	main(void)
{
	int		arr[4];
	t_stack	a;
	int		index;

	arr[0] = 3;
	arr[1] = 1;
	arr[2] = 2;
	arr[3] = 5;
	a.data = arr;
	a.size = sizeof(arr) / sizeof(arr[0]);
	a.ops = NULL;
	index = find_min_index(&a);
	printf("Expected 1, got %d\n", index);
	return (index != 1);
}
