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

static const char	*skip_spaces(const char *s)
{
	while (*s == ' ' || (*s >= '\t' && *s <= '\r'))
		s++;
	return (s);
}

static const char	*token_end(const char *s)
{
	while (*s && *s != ' ' && (*s < '\t' || *s > '\r'))
		s++;
	return (s);
}

int	count_numbers(char **args)
{
	const char	*start;
	int			count;

	count = 0;
	while (*args)
	{
		start = skip_spaces(*args++);
		if (!*start)
			return (0);
		while (*start)
		{
			if (count == INT_MAX)
				return (0);
			count++;
			start = skip_spaces(token_end(start));
		}
	}
	return (count);
}

int	parse_args(t_stack *a, char **args)
{
	const char	*start;
	const char	*end;

	while (*args)
	{
		start = skip_spaces(*args++);
		while (*start)
		{
			end = token_end(start);
			if (!is_valid_int(start, end, &a->data[a->size]))
				return (0);
			a->size++;
			start = skip_spaces(end);
		}
	}
	return (!has_duplicate(a->data, a->size));
}
