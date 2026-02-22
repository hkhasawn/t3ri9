/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/21 21:25:57 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 21:27:52 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_args(char **argv, int start_index)
{
	int	count;
	int	i;

	count = 0;
	i = start_index;
	while (argv[i])
	{
		count++;
		i++;
	}
	return (count);
}

static int	fill_array(char **argv, int start_index, int *arr, int count)
{
	int		i;
	int		k;
	long	val;

	i = start_index;
	k = 0;
	while (k < count)
	{
		if (!is_valid_int_token(argv[i]))
			return (-1);
		val = ft_atoi(argv[i]);
		if (val < INT_MIN || val > INT_MAX)
			return (-1);
		arr[k++] = (int)val;
		i++;
	}
	return (0);
}

static int	check_duplicates(int *arr, int count)
{
	int	i;
	int	k;

	i = 0;
	while (i < count)
	{
		k = i + 1;
		while (k < count)
		{
			if (arr[i] == arr[k])
				return (-1);
			k++;
		}
		i++;
	}
	return (0);
}

static int	build_stack_from_array(t_stack *a, int *arr, int count)
{
	int		i;
	t_node	*node;

	a->top = NULL;
	a->size = 0;
	i = 0;
	while (i < count)
	{
		node = new_node(arr[i]);
		if (!node)
			return (-1);
		if (append_bottom(a, node) == -1)
		{
			free(node);
			return (-1);
		}
		i++;
	}
	return (0);
}

int	parse_numbers(char **argv, int start_index, t_stack *a)
{
	int	count;
	int	*arr;

	count = count_args(argv, start_index);
	if (count == 0)
		return (-1);
	arr = malloc(sizeof(int) * count);
	if (!arr)
		return (-1);
	if (fill_array(argv, start_index, arr, count) == -1)
		return (free(arr), -1);
	if (check_duplicates(arr, count) == -1)
		return (free(arr), -1);
	if (build_stack_from_array(a, arr, count) == -1)
		return (free_stack(a), free(arr), -1);
	free(arr);
	return (0);
}
