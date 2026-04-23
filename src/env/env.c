/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 11:14:49 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:39:44 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_env
	*new_env(char *env, char *value)
{
	t_env	*new;
	int		i;

	new = ft_calloc(1, sizeof(t_env));
	if (!new)
		return (NULL);
	new->env = ft_strdup(env);
	i = 0;
	while (env[i] && env[i] != '=')
		i++;
	new->key = ft_substr(env, 0, i);
	if (value)
		new->value = ft_strdup(env + i + 1);
	return (new);
}

void
	free_env(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (env)
	{
		tmp = env;
		env = env->next;
		if (tmp->env)
			free(tmp->env);
		if (tmp->key)
			free(tmp->key);
		if (tmp->value)
			free(tmp->value);
		free(tmp);
	}
}

void
	display_env(t_data *data)
{
	t_env	*tmp;

	tmp = data->env;
	while (tmp)
	{
		if (tmp->value)
			xprint(1, "%s=%s\n", (void *[]){tmp->key, tmp->value});
		tmp = tmp->next;
	}
}

char
	*ft_getenv(t_env **env, const char *key)
{
	t_env	*tmp;

	tmp = *env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->key, key))
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}
