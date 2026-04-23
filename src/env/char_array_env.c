/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_array_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 11:12:46 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:44:30 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

char
	**char_array_env(t_env *env)
{
	int		i;
	char	**env2d;
	t_env	*tmp;

	i = 0;
	env2d = NULL;
	tmp = env;
	while (tmp && i++ >= 0)
		tmp = tmp->next;
	env2d = ft_calloc(i + 1, sizeof(char *));
	if (!env2d)
		return (NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		env2d[i++] = ft_strdup(tmp->env);
		tmp = tmp->next;
	}
	return (env2d);
}

char
	**char_array_env_key(t_env *env)
{
	int		i;
	char	**env2d;
	t_env	*tmp;

	i = 0;
	tmp = env;
	while (tmp && i++ >= 0)
		tmp = tmp->next;
	env2d = ft_calloc(i + 1, sizeof(char *));
	if (!env2d)
		return (NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		env2d[i++] = ft_strdup(tmp->key);
		tmp = tmp->next;
	}
	return (ft_tabsort_ascending(env2d));
}
