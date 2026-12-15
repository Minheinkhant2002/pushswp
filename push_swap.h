/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waihein <waihein@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:14:02 by mikhant           #+#    #+#             */
/*   Updated: 2026/12/14 15:05:12 by waihein          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef enum e_op
{
	op_sa,
	op_sb,
	op_ss,
	op_pa,
	op_pb,
	op_ra,
	op_rb,
	op_rr,
	op_rra,
	op_rrb,
	op_rrr,
	OP_COUNT
}	t_op;

typedef enum e_sort_mode
{
	SORT_DEFAULT,
	SORT_SIMPLE,
	SORT_MEDIUM,
	SORT_COMPLEX,
	SORT_ADAPTIVE
}	t_sort_mode;

typedef struct s_options
{
	t_sort_mode	mode;
	int			bench_enabled;
	int			first_number;
}	t_options;

typedef struct s_stack
{
	int		*data;
	int		size;
	long	*ops;
}	t_stack;

void		sa(t_stack *a);
void		sb(t_stack *b);
void		ss(t_stack *a, t_stack *b);

void		pa(t_stack *a, t_stack *b);
void		pb(t_stack *a, t_stack *b);

void		ra(t_stack *a);
void		rb(t_stack *b);
void		rr(t_stack *a, t_stack *b);

void		rra(t_stack *a);
void		rrb(t_stack *b);
void		rrr(t_stack *a, t_stack *b);

void		print_op(t_stack *s, t_op op, const char *name, int len);
int			is_valid_int(const char *s, const char *end, int *out);
int			has_duplicate(const int *data, int size);
int			count_numbers(char **args);
int			parse_args(t_stack *a, char **args);
int			parse_options(int argc, char **argv, t_options *options);

int			init_stacks(t_stack *a, t_stack *b, int n, long *ops);
int			count_smaller(const int *data, int size, int value);
int			assign_ranks(t_stack *a);

int			find_min_index(t_stack *a);
void		move_min_to_top(t_stack *a);
double		compute_disorder(const t_stack *a);
t_sort_mode	select_adaptive_mode(double disorder, int size);
void		sort_simple(t_stack *a, t_stack *b);
void		sort_medium(t_stack *a, t_stack *b);
void		sort_complex(t_stack *a, t_stack *b);
void		print_bench(const long *ops, double disorder, t_sort_mode requested,
				t_sort_mode mode);

#endif
