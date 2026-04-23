/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_unset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 09:25:50 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 09:26:23 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__update_path(void)
{
	t_data	*data;

	data = get_global_data();
	ft_free_tab(data->path);
	data->path = NULL;
}

void
	__st_unsetenv(char *key)
{
	t_env	*tmp;
	t_env	**env;

	env = get_global_env_list();
	if (!env || !*env)
		return ;
	while (*env)
	{
		if ((*env)->next && !ft_strcmp((*env)->next->key, key))
		{
			if (!ft_strncmp((*env)->next->key, "PATH", 5))
				__update_path();
			tmp = (*env)->next;
			(*env)->next = (*env)->next->next;
			free(tmp->env);
			free(tmp->key);
			free(tmp->value);
			free(tmp);
			return ;
		}
		env = &(*env)->next;
	}
}

int
	b_unset(char **args)
{
	int	i;

	if (!args || !*args || ft_strcmp(*args, "unset"))
		return (1);
	i = 0;
	while (args[++i])
	{
		__st_unsetenv(args[i]);
	}
	return (0);
}
