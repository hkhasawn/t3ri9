/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/22 17:01:29 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/22 17:01:50 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	adaptive_sort(t_stack *a, t_stack *b, t_opcounts *ops)
{
	double	disorder;

	disorder = compute_disorder(a);
	if (disorder < 0.2)
		selection_sort(a, b, ops);
	else if (disorder < 0.5)
		sort_medium(a, b, ops);
	else
		chunk_sort(a, b, ops);
}
