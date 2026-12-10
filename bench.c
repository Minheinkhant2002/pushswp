/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/09 12:06:06 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_text(const char *text)
{
	int	len;

	len = 0;
	while (text[len])
		len++;
	write(2, text, len);
}

static void	print_number(long number)
{
	char	digit;

	if (number >= 10)
		print_number(number / 10);
	digit = '0' + number % 10;
	write(2, &digit, 1);
}

static void	print_disorder(double disorder)
{
	long	percent;

	percent = (long)(disorder * 10000.0 + 0.5);
	print_text("[bench] disorder: ");
	print_number(percent / 100);
	print_text(".");
	if (percent % 100 < 10)
		print_text("0");
	print_number(percent % 100);
	print_text("%\n");
}

static void	print_counts(const long *ops, long total)
{
	static const char *const	names[OP_COUNT] = {"sa", "sb", "ss", "pa",
		"pb", "ra", "rb", "rr", "rra", "rrb", "rrr"};
	int							i;

	print_text("[bench] total_ops: ");
	print_number(total);
	print_text("\n");
	i = 0;
	while (i < OP_COUNT)
	{
		if (i == 0 || i == op_ra)
			print_text("[bench] ");
		else
			print_text("  ");
		print_text(names[i]);
		print_text(": ");
		print_number(ops[i]);
		i++;
		if (i == op_ra || i == OP_COUNT)
			print_text("\n");
	}
}

void	print_bench(const long *ops, double disorder, t_sort_mode requested,
		t_sort_mode mode)
{
	long	total;
	int		i;

	print_disorder(disorder);
	print_text("[bench] strategy: ");
	if (requested == SORT_ADAPTIVE)
		print_text("Adaptive");
	else if (mode == SORT_MEDIUM)
		print_text("Medium");
	else if (mode == SORT_COMPLEX)
		print_text("Complex");
	else
		print_text("Simple");
	if (mode == SORT_MEDIUM)
		print_text(" / O(n√n)\n");
	else if (mode == SORT_COMPLEX)
		print_text(" / O(n log n)\n");
	else
		print_text(" / O(n^2)\n");
	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += ops[i++];
	print_counts(ops, total);
}
