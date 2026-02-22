/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/21 23:48:38 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/22 17:33:19 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
#include <unistd.h>

static const char	*strategy_name(t_strategy s)
{
	if (s == STRAT_SIMPLE)
		return ("Simple / O(n^2)");
	else if (s == STRAT_MEDIUM)
		return ("Medium / O(n√n)");
	else if (s == STRAT_COMPLEX)
		return ("Complex / O(n log n)");
	else
		return ("Adaptive");
}

void bench_report(double disorder, t_opcounts *ops, t_strategy used)
{
    if (!ops)
        return;

    dprintf(2, "[bench] disorder: %.2f%%\n", disorder * 100.0);
    dprintf(2, "[bench] strategy: %s\n", strategy_name(used));
    dprintf(2, "[bench] total_ops: %d\n", ops->total);
    dprintf(2,
        "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
        ops->sa, ops->sb, ops->ss, ops->pa, ops->pb);
    dprintf(2,
        "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
        ops->ra, ops->rb, ops->rr,
        ops->rra, ops->rrb, ops->rrr);
}
