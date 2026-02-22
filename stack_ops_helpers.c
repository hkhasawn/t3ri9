/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 16:48:00 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/11 20:47:51 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*pop_top(t_stack *s)
{
	t_node	*node;

	if (!s || s->size == 0)
		return (NULL);
	node = s->top;
	s->top = node->next;
	if (s->top != NULL)
		s->top->prev = NULL;
	node->next = NULL;
	node->prev = NULL;
	s->size--;
	return (node);
}

void	push_top(t_stack *s, t_node *n)
{
	if (!s || !n)
		return ;
	n->prev = NULL;
	n->next = s->top;
	if (s->top != NULL)
		s->top->prev = n;
	s->top = n;
	s->size++;
}

void	swap_top2(t_stack *s)
{
	t_node	*a;
	t_node	*b;

	if (!s || s->size < 2)
		return ;
	a = s->top;
	b = a->next;
	a->next = b->next;
	if (b->next != NULL)
		b->next->prev = a;
	b->prev = NULL;
	b->next = a;
	a->prev = b;
	s->top = b;
}

void	rotate_up(t_stack *s)
{
	t_node	*first;
	t_node	*second;
	t_node	*last;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	second = first->next;
	last = first;
	while (last->next != NULL)
		last = last->next;
	s->top = second;
	second->prev = NULL;
	last->next = first;
	first->prev = last;
	first->next = NULL;
}

void	rotate_down(t_stack *s)
{
	t_node	*last;
	t_node	*before_last;

	if (!s || s->size < 2)
		return ;
	last = s->top;
	while (last->next != NULL)
		last = last->next;
	before_last = last->prev;
	before_last->next = NULL;
	last->prev = NULL;
	last->next = s->top;
	s->top->prev = last;
	s->top = last;
}
