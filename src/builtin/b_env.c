/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 06:50:19 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 15:16:41 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int
	b_env(char **args)
{
	t_data	*data;

	data = get_global_data();
	if (!args || !*args)
		return (1);
	if (ft_strncmp(*args, "env", 4))
		return (1);
	(void)display_env(data);
	return (0);
}
