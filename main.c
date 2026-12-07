/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/07 13:37:58 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_stacks(t_stack *a, t_stack *b)
{
	free(a->data);
	free(b->data);
}

static int	is_simple_flag(const char *arg)
{
	const char	*flag;
	int			i;

	flag = "--simple";
	i = 0;
	while (arg[i] && arg[i] == flag[i])
		i++;
	return (arg[i] == flag[i]);
}

static int	is_sorted(t_stack *a)
{
	int	i;

	i = a->size - 1;
	while (i > 0)
	{
		if (a->data[i] < a->data[i - 1])
			return (0);
		i--;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	long	ops[OP_COUNT];

	argv++;
	argc--;
	if (argc > 0 && is_simple_flag(argv[0]))
	{
		argv++;
		argc--;
	}
	if (argc == 0)
		return (0);
	if (!init_stacks(&a, &b, argc, ops))
		return (1);
	if (!parse_args(&a, argv, argc))
	{
		write(2, "Error\n", 6);
		free_stacks(&a, &b);
		return (1);
	}
	if (!is_sorted(&a))
		sort_simple(&a, &b);
	free_stacks(&a, &b);
	return (0);
}
