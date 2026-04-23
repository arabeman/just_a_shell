/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   global_env_list.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/07 16:15:50 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:35:20 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
t_env
	***global_env_list(void)
{
	static t_env	**value = NULL;

	return (&value);
}

t_env	**get_global_env_list(void)
{
	return (*global_env_list());
}

void	set_global_env_list(t_env **env)
{
	*global_env_list() = env;
}
