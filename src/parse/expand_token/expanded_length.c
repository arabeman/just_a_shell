/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanded_length.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 06:24:44 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/02 15:30:02 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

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
	__len_no_squotes(char *str, int i, int *len)
{
	i++;
	while (str[i] && str[i] != '\'')
		i++;
	if (str[i] == '\'')
		i++;
	*len -= 2;
	return (i);
}

static
int
	__len_no_dquotes(t_data *data, char *str, int i, int *len)
{
	i++;
	while (str[i])
	{
		if (str[i] == '\"')
			break ;
		if (str[i] == '$' && str[i + 1] && str[i + 1] != '\"')
			i = __expanded_dollars_len(data, str, i, len);
		else
			i++;
	}
	if (str[i] && str[i] == '\"')
		i++;
	*len -= 2;
	return (i);
}

int
	expanded_length(t_data *data, char *str)
{
	int	len;
	int	i;

	len = ft_strlen(str);
	i = 0;
	while (str && str[i])
	{
		if (str[i] && str[i] == '\'')
			i = __len_no_squotes(str, i, &len);
		else if (str[i] && str[i] == '\"')
			i = __len_no_dquotes(data, str, i, &len);
		else if (str[i] && str[i] == '$' && str[i + 1])
			i = __expanded_dollars_len(data, str, i, &len);
		else
		{
			if (str[i])
				i++;
		}
	}
	return (len);
}
