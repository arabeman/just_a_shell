/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_getshlvl.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/24 19:42:40 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 13:10:22 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int
	ms_getshlvl(char **env)
{
	int	i;

	i = -1;
	if (!env || !(*env))
		return (1);
	while (env[++i])
	{
		if (!ft_strncmp("SHLVL=", env[i], 6))
			return (ft_atoi(env[i] + 6));
	}
	return (1);
}
