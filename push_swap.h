/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/22 17:09:26 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/22 17:31:01 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <string.h>

/* ===================== ENUMS ===================== */

typedef enum e_strategy
{
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
}	t_strategy;

/* ===================== STRUCTS ===================== */

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_flags
{
	int			bench;
	int			has_selector;
	t_strategy	strategy;
}	t_flags;

typedef struct s_opcounts
{
	int	total;
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_opcounts;

/* ===================== PARSING ===================== */

int			parse_flags(int argc, char **argv, t_flags *flags);
int			parse_numbers(char **argv, int start_index, t_stack *a);
int			is_valid_int_token(char *token);
long		ft_atoi(char *argv);
char		**expand_argv(char **argv, int start);
void		free_split(char **split);

/* ===================== STACK ===================== */

t_node		*new_node(int value);
int			append_bottom(t_stack *a, t_node *node);
void		free_stack(t_stack *a);
int			is_sorted(t_stack *a);

t_node		*pop_top(t_stack *s);
void		push_top(t_stack *s, t_node *n);
void		swap_top2(t_stack *s);
void		rotate_up(t_stack *s);
void		rotate_down(t_stack *s);

/* ===================== OPERATIONS ===================== */

void		op_sa(t_stack *a, t_opcounts *ops);
void		op_sb(t_stack *b, t_opcounts *ops);
void		op_ss(t_stack *a, t_stack *b, t_opcounts *ops);
void		op_pa(t_stack *a, t_stack *b, t_opcounts *ops);
void		op_pb(t_stack *a, t_stack *b, t_opcounts *ops);
void		op_ra(t_stack *a, t_opcounts *ops);
void		op_rb(t_stack *b, t_opcounts *ops);
void		op_rr(t_stack *a, t_stack *b, t_opcounts *ops);
void		op_rra(t_stack *a, t_opcounts *ops);
void		op_rrb(t_stack *b, t_opcounts *ops);
void		op_rrr(t_stack *a, t_stack *b, t_opcounts *ops);

/* ===================== STRATEGIES ===================== */

void		sort_medium(t_stack *a, t_stack *b, t_opcounts *ops);
void		selection_sort(t_stack *a, t_stack *b, t_opcounts *ops);
void		chunk_sort(t_stack *a, t_stack *b, t_opcounts *ops);
void		adaptive_sort(t_stack *a, t_stack *b, t_opcounts *ops);
void		assign_indexes(t_stack *a);

/* ===================== DISORDER ===================== */

double		compute_disorder(t_stack *a);
t_strategy	choose_strategy(t_flags *flags, t_stack *a);

/* ===================== BENCH ===================== */

void bench_report(double disorder, t_opcounts *ops, t_strategy used);
#endif
