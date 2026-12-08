/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/08 18:59:35 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	matches_flag(const char *arg, const char *flag)
{
	int	i;

	i = 0;
	while (arg[i] && arg[i] == flag[i])
		i++;
	return (arg[i] == flag[i]);
}

static t_sort_mode	parse_mode(const char *arg)
{
	if (matches_flag(arg, "--simple"))
		return (SORT_SIMPLE);
	if (matches_flag(arg, "--medium"))
		return (SORT_MEDIUM);
	if (matches_flag(arg, "--complex"))
		return (SORT_COMPLEX);
	if (matches_flag(arg, "--adaptive"))
		return (SORT_ADAPTIVE);
	return (SORT_DEFAULT);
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

int	sort_stack(t_stack *a, t_stack *b, t_sort_mode mode)
{
	if (is_sorted(a))
		return (1);
	if (mode == SORT_ADAPTIVE)
		mode = select_adaptive_mode(a);
	if (mode == SORT_MEDIUM)
	{
		if (!assign_ranks(a))
			return (0);
		sort_medium(a, b);
	}
	else
		sort_simple(a, b);
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack			a;
	t_stack			b;
	long			ops[OP_COUNT];
	t_sort_mode		mode;
	int				success;

	if (argc < 2)
		return (0);
	mode = parse_mode(argv[1]);
	if (mode != SORT_DEFAULT)
	{
		argv++;
		argc--;
	}
	if (argc == 1)
		return (0);
	if (!init_stacks(&a, &b, argc - 1, ops))
		return (1);
	success = parse_args(&a, argv + 1, argc - 1) && sort_stack(&a, &b, mode);
	if (!success)
		write(2, "Error\n", 6);
	free(a.data);
	free(b.data);
	return (!success);
}
