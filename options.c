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

int	parse_options(int argc, char **argv, t_options *options)
{
	t_sort_mode	mode;

	options->mode = SORT_DEFAULT;
	options->bench_enabled = 0;
	options->first_number = 1;
	while (options->first_number < argc)
	{
		if (matches_flag(argv[options->first_number], "--bench"))
			options->bench_enabled = 1;
		else
		{
			mode = parse_mode(argv[options->first_number]);
			if (mode == SORT_DEFAULT)
				break ;
			if (options->mode != SORT_DEFAULT)
				return (0);
			options->mode = mode;
		}
		options->first_number++;
	}
	if (options->mode == SORT_DEFAULT)
		options->mode = SORT_ADAPTIVE;
	return (1);
}
