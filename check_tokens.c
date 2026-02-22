/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/21 21:28:42 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 21:29:08 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_valid_int_token(char *token)
{
	int	j;

	if (!token || token[0] == '\0')
		return (0);
	j = 0;
	if (token[j] == '+' || token[j] == '-')
		j++;
	if (token[j] == '\0')
		return (0);
	while (token[j])
	{
		if (token[j] < '0' || token[j] > '9')
			return (0);
		j++;
	}
	return (1);
}
