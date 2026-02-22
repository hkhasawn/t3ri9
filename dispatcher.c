/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatcher.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 18:05:00 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 23:38:37 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

t_strategy	choose_strategy(t_flags *flags, t_stack *a)
{
	double	disorder;

	if (!flags || !a)
		return (STRAT_MEDIUM);
	if (flags->has_selector)
		return (flags->strategy);
	disorder = compute_disorder(a);
	if (disorder < 0.2)
		return (STRAT_SIMPLE);
	else if (disorder < 0.5)
		return (STRAT_MEDIUM);
	else
		return (STRAT_COMPLEX);
}
