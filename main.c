/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/10 18:09:28 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

static int	sort_stack(t_stack *a, t_stack *b, t_sort_mode mode)
{
	if (mode == SORT_MEDIUM)
	{
		if (!assign_ranks(a))
			return (0);
		sort_medium(a, b);
	}
	else if (mode == SORT_COMPLEX)
	{
		if (!assign_ranks(a))
			return (0);
		sort_complex(a, b);
	}
	else
		sort_simple(a, b);
	return (1);
}

static int	sort_and_report(t_stack *a, t_stack *b, const t_options *options)
{
	double		disorder;
	t_sort_mode	mode;
	int			sorted;

	sorted = is_sorted(a);
	disorder = 0.0;
	mode = options->mode;
	if (!sorted && (options->bench_enabled || mode == SORT_ADAPTIVE))
		disorder = compute_disorder(a);
	if (mode == SORT_ADAPTIVE)
		mode = select_adaptive_mode(disorder);
	if (a->size <= 3)
		mode = SORT_SIMPLE;
	if (!sorted && !sort_stack(a, b, mode))
		return (0);
	if (options->bench_enabled)
		print_bench(a->ops, disorder, options->mode, mode);
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	long		ops[OP_COUNT];
	t_options	options;
	int			success;

	if (!parse_options(argc, argv, &options))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (argc == options.first_number)
		return (0);
	if (!init_stacks(&a, &b, argc - options.first_number, ops))
		return (1);
	success = parse_args(&a, argv + options.first_number,
			argc - options.first_number) && sort_and_report(&a, &b, &options);
	if (!success)
		write(2, "Error\n", 6);
	free(a.data);
	free(b.data);
	return (!success);
}
