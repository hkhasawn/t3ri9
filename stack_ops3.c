/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 21:15:50 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/15 20:51:14 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	op_rra(t_stack *a, t_opcounts *ops)
{
	if (!a || a->size <= 1)
		return ;
	rotate_down(a);
	write(1, "rra\n", 4);
	if (ops)
	{
		ops->total++;
		ops->rra++;
	}
}

void	op_rrb(t_stack *b, t_opcounts *ops)
{
	if (!b || b->size <= 1)
		return ;
	rotate_down(b);
	write(1, "rrb\n", 4);
	if (ops)
	{
		ops->total++;
		ops->rrb++;
	}
}

void	op_rrr(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	did;

	did = 0;
	if (a && a->size >= 2)
	{
		rotate_down(a);
		did = 1;
	}
	if (b && b->size >= 2)
	{
		rotate_down(b);
		did = 1;
	}
	if (!did)
		return ;
	write(1, "rrr\n", 4);
	if (ops)
	{
		ops->rrr++;
		ops->total++;
	}
}
