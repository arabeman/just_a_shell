/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/30 11:39:29 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:47:34 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_data
	*get_global_data(void)
{
	static t_data	data;

	return (&data);
}

static
void
	__init_env(t_data *data, char **env)
{
	int		i;
	int		j;
	char	*key;
	char	*value;

	i = 0;
	data->env = NULL;
	while (env[i])
	{
		j = 0;
		while (env[i][j] && env[i][j] != '=')
			j++;
		key = ft_substr(env[i], 0, j);
		value = ft_strdup(env[i] + j + 1);
		ft_setenv(&data->env, key, value, data);
		free(key);
		free(value);
		i++;
	}
	set_global_env_list(&(data->env));
}

void
	init_data(t_data *data, char **env)
{
	data->std_in = -1;
	data->std_out = -1;
	__init_env(data, env);
	if (ft_getenv(&(data->env), "PATH"))
		data->path = ft_split(ft_getenv(&(data->env), "PATH"), ':');
	if (ft_getenv(&(data->env), "USER"))
		data->user = ft_strdup(ft_getenv(&(data->env), "USER"));
	else if (ft_getenv(&(data->env), "USERNAME"))
		data->user = ft_strdup(ft_getenv(&(data->env), "USERNAME"));
}

void
	free_data(t_data *data)
{
	free_env(data->env);
	ft_free_tab(data->path);
	if (data->cmd)
	{
		free_cmd(&data->cmd);
		data->cmd = NULL;
	}
	if (data->token)
	{
		free_tokens(&data->token);
		data->token = NULL;
	}
	if (data->pipes)
	{
		free_pipe(data);
		data->pipes = NULL;
	}
	close_std(data);
}
