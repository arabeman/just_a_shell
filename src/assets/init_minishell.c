/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_minishell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/09 22:59:39 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 15:10:02 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int
	init_minishell(t_data *d, char **en)
{
	if (!d)
		return (ft_error(strerror(22), "init_minishell()", 0), 1);
	ft_bzero(d, sizeof(t_data));
	init_data(d, en);
	return (0);
}
