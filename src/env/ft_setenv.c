/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_setenv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/30 12:50:52 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:40:00 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__env_already_exist(t_env *env, char *new, char *key, char *value)
{
	if (!ft_strcmp(env->key, key) && !value)
		return (1);
	if (!ft_strcmp(env->key, key))
	{
		free(env->value);
		free(env->env);
		env->value = ft_strdup(value);
		env->env = ft_strdup(new);
		return (1);
	}
	return (0);
}

static
void
	__update_path(t_data *data, t_env *env, char *value)
{
	if (!ft_strcmp(env->key, "PATH"))
	{
		if (data->path)
			ft_free_tab(data->path);
		data->path = ft_split(value, ':');
	}
}

void
	ft_setenv(t_env **env, char *key, char *value, t_data *data)
{
	t_env	*tmp;
	char	*new;
	char	*with_equal;

	with_equal = ft_strjoin(key, "=");
	if (value)
		new = ft_strjoin(with_equal, value);
	else
		new = ft_strdup(with_equal);
	free(with_equal);
	tmp = *env;
	while (tmp)
	{
		if (__env_already_exist(tmp, new, key, value))
			return (__update_path(data, tmp, value), free(new));
		if (!tmp->next)
			break ;
		tmp = tmp->next;
	}
	if (tmp)
		tmp->next = new_env(new, value);
	else
		*env = new_env(new, value);
	free(new);
}
