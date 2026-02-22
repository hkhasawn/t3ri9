/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/21 22:56:28 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/21 22:57:51 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	word_count(char *s)
{
	int	i;
	int	count;
	int	in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if (s[i] != ' ' && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (s[i] == ' ')
			in_word = 0;
		i++;
	}
	return (count);
}

static char	*copy_word(char *start, int len)
{
	char	*word;
	int		i;

	word = malloc(len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = start[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static int	total_tokens(char **argv, int start)
{
	int	i;
	int	total;

	i = start;
	total = 0;
	while (argv[i])
	{
		total += word_count(argv[i]);
		i++;
	}
	return (total);
}

char	**expand_argv(char **argv, int start)
{
	char	**new;
	int		i;
	int		k;
	int		j;
	int		len;

	new = malloc(sizeof(char *) * (total_tokens(argv, start) + 1));
	if (!new)
		return (NULL);
	i = start;
	k = 0;
	while (argv[i])
	{
		j = 0;
		while (argv[i][j])
		{
			while (argv[i][j] == ' ')
				j++;
			len = 0;
			while (argv[i][j + len] && argv[i][j + len] != ' ')
				len++;
			if (len > 0)
				new[k++] = copy_word(&argv[i][j], len);
			j += len;
		}
		i++;
	}
	new[k] = NULL;
	return (new);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}
