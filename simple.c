/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salkhaso <salkhaso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 20:02:59 by salkhaso          #+#    #+#             */
/*   Updated: 2026/02/21 21:41:23 by salkhaso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	op_pa(t_stack *a, t_stack *b, t_opcounts *ops);

void	op_pb(t_stack *a, t_stack *b, t_opcounts *ops);

t_node	*find_min(t_node *curr)
{
	t_node	*min;

	min = curr;
	while (curr)
	{
		if (curr->value < min->value)
			min = curr;
		curr = curr->next;
	}
	return (min);
}

int	get_position(t_stack *stack, t_node *node)
{
	t_node	*tmp;
	int		pos;

	tmp = stack->top;
	pos = 0;
	while (tmp)
	{
		if (tmp == node)
			return (pos);
		tmp = tmp->next;
		pos++;
	}
	return (-1);
}

void	selection_sort(t_stack *a, t_stack *b, t_opcounts *ops)
{
	t_node	*min;
	int		pos;

	while (a->size > 0)
	{
		min = find_min(a->top);
		pos = get_position(a, min);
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
		op_pb(a, b, ops);
	}
	while (b->size > 0)
		op_pa(a, b, ops);
}
