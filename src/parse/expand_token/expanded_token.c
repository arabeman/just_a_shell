/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanded_token.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 10:16:00 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/02 15:29:50 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../inc/minishell.h"

static
int
	__no_squotes(char *new_token, char *old_token, int i)
{
	int	j;

	j = 0;
	i++;
	while (old_token[i])
	{
		if (old_token[i] == '\'')
			break ;
		new_token[j] = old_token[i];
		j++;
		i++;
	}
	i++;
	return (i);
}

static
int
	__no_dquotes(t_data *data, char *new_token, char *old_token, int i)
{
	int	j;

	j = 0;
	i++;
	while (old_token[i])
	{
		if (old_token[i] && old_token[i] == '\"')
			break ;
		else if (old_token[i] && old_token[i] == '$' && old_token[i + 1]
			&& old_token[i + 1] != '\"')
		{
			i = expanded_dollars(data, new_token + j, old_token, i);
			j = ft_strlen(new_token);
		}
		else
		{
			new_token[j] = old_token[i];
			j++;
			i++;
		}
	}
	i++;
	return (i);
}

char
	*expanded_token(t_data *data, char *str)
{
	char	*new;
	int		i;
	int		j;

	new = ft_calloc(expanded_length(data, str) + 1, sizeof(char));
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	while (str && str[i])
	{
		if (str[i] && str[i] == '\'')
			i = __no_squotes(new + j, str, i);
		else if (str[i] && str[i] == '\"')
			i = __no_dquotes(data, new + j, str, i);
		else if (str[i] && str[i] == '$' && str[i + 1])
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

int
	expanded_dollars(t_data *data, char *new_tkn, char *old_tkn, int i)
{
	int		start;
	char	*key;

	i++;
	start = i;
	if (!old_tkn[start] || ft_isspace(old_tkn[start]))
		return (ft_strcpy(new_tkn, "$"), i);
	if (old_tkn[start] && old_tkn[start] == '?')
	{
		i++;
		key = ft_itoa(data->exit_status);
		ft_strcpy(new_tkn, key);
		free(key);
	}
	else
	{
		while (old_tkn[i] && valid_var_char(old_tkn[i])
			&& !ft_isdigit(old_tkn[start]))
			i++;
		key = ft_substr(old_tkn, start, i - start);
		if (ft_getenv(&(data->env), key))
			ft_strcpy(new_tkn, ft_getenv(&(data->env), key));
		free(key);
	}
	return (i);
}
