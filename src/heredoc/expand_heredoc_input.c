/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc_input.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 13:54:52 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:25:16 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__number_length(int number)
{
	int	count;

	count = 1;
	if (number < 0)
	{
		count++;
		number = number * -1;
	}
	while (number > 9)
	{
		number = number / 10;
		count++;
	}
	return (count);
}

static
int
	__expanded_dollars_len(t_data *data, char *str, int i, int *len)
{
	int		start;
	char	*key;

	i++;
	start = i;
	if (!str[start] || ft_isspace(str[start]))
		return (*len += 1, i);
	if (str[start] && str[start] == '?')
		*len += __number_length(data->exit_status) - 1;
	else
	{
		while (str[i] && valid_var_char(str[i]) && !ft_isdigit(str[start]))
			i++;
		key = ft_substr(str, start, i - start);
		if (ft_getenv(&(data->env), key))
			*len += ft_strlen(ft_getenv(&(data->env), key));
		free(key);
	}
	*len -= (i - start) + 1;
	return (i);
}

static
int
	_expanded_input_len(t_data *data, char *str)
{
	int	len;
	int	i;

	len = ft_strlen(str);
	i = 0;
	while (str[i])
	{
		if (str[i] && str[i] == '$' && str[i + 1])
			i = __expanded_dollars_len(data, str, i, &len);
		else
		{
			if (str[i])
				i++;
		}
	}
	return (len);
}

static
char
	*__expanded_input(t_data *data, char *str)
{
	char	*new;
	int		i;
	int		j;

	new = ft_calloc(_expanded_input_len(data, str) + 1, sizeof(char));
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] && str[i] == '$' && str[i + 1])
			i = expanded_dollars(data, new + j, str, i);
		else if (str[i])
		{
			new[j] = str[i];
			i++;
		}
		j = ft_strlen(new);
	}
	return (free(str), new);
}

char
	*expand_heredoc(t_data *data, char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			str = __expanded_input(data, str);
			break ;
		}
		i++;
	}
	return (str);
}
