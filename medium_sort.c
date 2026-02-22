/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 23:59:51 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 23:13:43 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_phase(t_stack *a, t_stack *b, t_opcounts *ops, int chunk_size)
{
	int	pushed;
	int	limit;

	pushed = 0;
	limit = chunk_size;
	while (a->size)
	{
		if (a->top->index < limit)
		{
			op_pb(a, b, ops);
			pushed++;
		}
		else
			op_ra(a, ops);
		if (pushed == limit)
			limit += chunk_size;
	}
}

static int	find_max(t_stack *b)
{
	int		max;
	t_node	*cur;

	cur = b->top;
	max = cur->index;
	while (cur)
	{
		if (cur->index > max)
			max = cur->index;
		cur = cur->next;
	}
	return (max);
}

static int	find_pos(t_stack *b, int max)
{
	int		i;
	t_node	*cur;

	i = 0;
	cur = b->top;
	while (cur)
	{
		if (cur->index == max)
			break ;
		cur = cur->next;
		i++;
	}
	return (i);
}

static void	pull_phase(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	max;
	int	i;

	while (b->size)
	{
		max = find_max(b);
		i = find_pos(b, max);
		if (i <= b->size / 2)
		{
			while (b->top->index != max)
				op_rb(b, ops);
		}
		else
		{
			while (b->top->index != max)
				op_rrb(b, ops);
		}
		op_pa(a, b, ops);
	}
}

void	sort_medium(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	n;
	int	chunk_size;
	int	i;
	int	first;
	int	second;
	int	third;

	if (!a || a->size < 2)
		return ;
	if (a->size == 2)
	{
		if (a->top->value > a->top->next->value)
			op_sa(a, ops);
		return ;
	}
	if (a->size == 3)
	{
		first = a->top->value;
		second = a->top->next->value;
		third = a->top->next->next->value;
		if (first > second && second < third && first < third)
			op_sa(a, ops);
		else if (first > second && second > third)
		{
			op_sa(a, ops);
			op_rra(a, ops);
		}
		else if (first > second && second < third && first > third)
			op_ra(a, ops);
		else if (first < second && second > third && first < third)
		{
			op_sa(a, ops);
			op_ra(a, ops);
		}
		else if (first < second && second > third && first > third)
			op_rra(a, ops);
		return ;
	}
	assign_indexes(a);
	n = a->size;
	i = 1;
	while (i * i <= n)
		i++;
	chunk_size = i - 1;
	if (chunk_size < 1)
		chunk_size = 1;
	push_phase(a, b, ops, chunk_size);
	pull_phase(a, b, ops);
}
