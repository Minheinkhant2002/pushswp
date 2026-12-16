/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:29:35 by waihein           #+#    #+#             */
/*   Updated: 2026/12/09 12:06:06 by waihein          ###   ########.fr       */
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

static int	apply_flag(const char *arg, t_options *options)
{
	t_sort_mode	mode;

	if (matches_flag(arg, "--bench"))
	{
		options->bench_enabled = 1;
		return (1);
	}
	mode = parse_mode(arg);
	if (mode == SORT_DEFAULT || options->mode != SORT_DEFAULT)
		return (0);
	options->mode = mode;
	return (1);
}

int	parse_options(int argc, char **argv, t_options *options)
{
	int	read_index;
	int	write_index;

	options->mode = SORT_DEFAULT;
	options->bench_enabled = 0;
	read_index = 1;
	write_index = 1;
	while (read_index < argc)
	{
		if (argv[read_index][0] == '-' && argv[read_index][1] == '-')
		{
			if (!apply_flag(argv[read_index], options))
				return (0);
		}
		else
			argv[write_index++] = argv[read_index];
		read_index++;
	}
	argv[write_index] = NULL;
	if (options->mode == SORT_DEFAULT)
		options->mode = SORT_ADAPTIVE;
	return (1);
}
