/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 16:46:31 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/09 16:47:21 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(const char *s)
{
	return (s && s[0] == '-' && s[1] == '-');
}

static int	set_selector(const char *arg, t_flags *flags)
{
	if (flags->has_selector)
		return (-1);
	flags->has_selector = 1;
	if (strcmp(arg, "--simple") == 0)
		flags->strategy = STRAT_SIMPLE;
	else if (strcmp(arg, "--medium") == 0)
		flags->strategy = STRAT_MEDIUM;
	else if (strcmp(arg, "--complex") == 0)
		flags->strategy = STRAT_COMPLEX;
	else if (strcmp(arg, "--adaptive") == 0)
		flags->strategy = STRAT_ADAPTIVE;
	else
		return (-1);
	return (0);
}

int	parse_flags(int argc, char **argv, t_flags *flags)
{
	int	i;

	(void)argc;
	if (!flags || !argv)
		return (-1);
	flags->bench = 0;
	flags->has_selector = 0;
	flags->strategy = STRAT_ADAPTIVE;
	if (!argv[1])
		return (1);
	i = 1;
	while (argv[i] && is_flag(argv[i]))
	{
		if (strcmp(argv[i], "--bench") == 0)
			flags->bench = 1;
		else
		{
			if (set_selector(argv[i], flags) == -1)
				return (-1);
		}
		i++;
	}
	return (i);
}
