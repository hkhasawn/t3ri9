/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 19:46:03 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/15 23:22:31 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	op_sa(t_stack *a, t_opcounts *ops)
{
	if (!a || a->size <= 1)
		return ;
	swap_top2(a);
	write(1, "sa\n", 3);
	if (ops)
	{
		ops->sa++;
		ops->total++;
	}
}

void	op_sb(t_stack *b, t_opcounts *ops)
{
	if (!b || b->size <= 1)
		return ;
	swap_top2(b);
	if (ops)
	{
		ops->sb++;
		ops->total++;
	}
	write(1, "sb\n", 3);
}

void	op_ss(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	did;

	did = 0;
	if (a && a->size >= 2)
	{
		swap_top2(a);
		did = 1;
	}
	if (b && b->size >= 2)
	{
		swap_top2(b);
		did = 1;
	}
	if (!did)
		return ;
	write(1, "ss\n", 3);
	if (ops)
	{
		ops->ss++;
		ops->total++;
	}
}

void	op_pb(t_stack *a, t_stack *b, t_opcounts *ops)
{
	t_node	*x;

	if (!a || a->size < 1)
		return ;
	x = pop_top(a);
	push_top(b, x);
	write(1, "pb\n", 3);
	if (ops)
	{
		ops->pb++;
		ops->total++;
	}
}

void	op_pa(t_stack *a, t_stack *b, t_opcounts *ops)
{
	t_node	*x;

	if (!b || b->size < 1)
		return ;
	x = pop_top(b);
	push_top(a, x);
	write(1, "pa\n", 3);
	if (ops)
	{
		ops->pa++;
		ops->total++;
	}
}
