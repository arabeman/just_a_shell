/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_minishell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/09 23:25:30 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 15:09:55 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void
	free_minishell(t_data *d)
{
	if (!d)
		return (ft_error(strerror(22), "free_minishell()", 0));
	free(d->user);
	free(d->cwd);
	free_data(d);
	rl_clear_history();
}
