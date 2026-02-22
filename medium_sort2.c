/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/21 00:25:18 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 00:31:09 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	sort_int_array(int *arr, int n)
{
	int	i;
	int	key;
	int	j;

	i = 1;
	while (i < n)
	{
		key = arr[i];
		j = i - 1;
		while (j >= 0 && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
		i++;
	}
}

static void	fill_array_from_stack(int *arr, t_stack *a)
{
	t_node	*cur;
	int		i;

	cur = a->top;
	i = 0;
	while (cur)
	{
		arr[i] = cur->value;
		cur = cur->next;
		i++;
	}
}

static int	find_index(int *arr, int n, int value)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (arr[i] == value)
			return (i);
		i++;
	}
	return (-1);
}

void	assign_indexes(t_stack *a)
{
	int		n;
	int		*arr;
	t_node	*cur;

	if (!a || a->size <= 0)
		return ;
	n = a->size;
	arr = malloc(sizeof(int) * n);
	if (!arr)
		return ;
	fill_array_from_stack(arr, a);
	sort_int_array(arr, n);
	cur = a->top;
	while (cur)
	{
		cur->index = find_index(arr, n, cur->value);
		cur = cur->next;
	}
	free(arr);
}
