/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 20:49:02 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/15 17:57:56 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	op_ra(t_stack *a, t_opcounts *ops)
{
	if (!a || a->size < 2)
		return ;
	rotate_up(a);
	write(1, "ra\n", 3);
	if (ops)
	{
		ops->total++;
		ops->ra++;
	}
}

void	op_rb(t_stack *b, t_opcounts *ops)
{
	if (!b || b->size < 2)
		return ;
	rotate_up(b);
	write(1, "rb\n", 3);
	if (ops)
	{
		ops->total++;
		ops->rb++;
	}
}

void	op_rr(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	did;

	did = 0;
	if (a && a->size >= 2)
	{
		rotate_up(a);
		did = 1;
	}
	if (b && b->size >= 2)
	{
		rotate_up(b);
		did = 1;
	}
	if (!did)
		return ;
	write(1, "rr\n", 3);
	if (ops)
	{
		ops->rr++;
		ops->total++;
	}
}
