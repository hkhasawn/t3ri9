/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/22 17:06:18 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/22 17:39:19 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* ===================== HELPERS ===================== */

static int get_chunk_size(int size)
{
    if (size <= 100)
        return (size / 5);
    else
        return (size / 11);
}

static int	find_closest_in_range(t_stack *a, int min, int max)
{
	t_node	*cur;
	int		pos;

	cur = a->top;
	pos = 0;
	while (cur)
	{
		if (cur->index >= min && cur->index <= max)
			return (pos);
		cur = cur->next;
		pos++;
	}
	return (-1);
}

static void	rotate_to_top_a(t_stack *a, int pos, t_opcounts *ops)
{
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
			op_ra(a, ops);
	}
	else
	{
		pos = a->size - pos;
		while (pos-- > 0)
			op_rra(a, ops);
	}
}

static int	find_max_position(t_stack *b)
{
	t_node	*cur;
	int		max;
	int		pos;
	int		max_pos;

	cur = b->top;
	max = cur->index;
	pos = 0;
	max_pos = 0;
	while (cur)
	{
		if (cur->index > max)
		{
			max = cur->index;
			max_pos = pos;
		}
		cur = cur->next;
		pos++;
	}
	return (max_pos);
}

static void	rotate_to_top_b(t_stack *b, int pos, t_opcounts *ops)
{
	if (pos <= b->size / 2)
	{
		while (pos-- > 0)
			op_rb(b, ops);
	}
	else
	{
		pos = b->size - pos;
		while (pos-- > 0)
			op_rrb(b, ops);
	}
}

/* ===================== MAIN COMPLEX ===================== */

void	chunk_sort(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	chunk_size;
	int	start;
	int	end;
	int	pos;

	if (!a || a->size < 2)
		return ;
	assign_indexes(a);
	chunk_size = get_chunk_size(a->size);
	start = 0;
	end = chunk_size - 1;
	while (a->size > 0)
	{
		pos = find_closest_in_range(a, start, end);
		if (pos == -1)
		{
			start += chunk_size;
			end += chunk_size;
			continue ;
		}
		rotate_to_top_a(a, pos, ops);
		op_pb(a, b, ops);
	}
	while (b->size > 0)
	{
		pos = find_max_position(b);
		rotate_to_top_b(b, pos, ops);
		op_pa(a, b, ops);
	}
}
