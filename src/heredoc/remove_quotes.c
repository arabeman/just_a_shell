/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 07:11:25 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 15:29:12 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__delim_len(char *delimiter)
{
	int		length;
	int		i;
	char	quote;

	length = ft_strlen(delimiter);
	i = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
		{
			quote = delimiter[i];
			i++;
			while (delimiter[i] && delimiter[i] != quote)
				i++;
			i++;
			length -= 2;
		}
		else
			i++;
	}
	return (i);
}

char
	*remove_quotes(char *delimiter)
{
	char	*new_delimiter;
	int		i;
	int		j;
	char	quote;

	new_delimiter = ft_calloc(__delim_len(delimiter) + 1, sizeof(char));
	if (!new_delimiter)
		return (NULL);
	i = 0;
	j = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
		{
			quote = delimiter[i];
			i++;
			while (delimiter[i] && delimiter[i] != quote)
				new_delimiter[j++] = delimiter[i++];
			i++;
		}
		else
			new_delimiter[j++] = delimiter[i++];
	}
	return (new_delimiter);
}
