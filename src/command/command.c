/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/11 07:54:16 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 14:53:49 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_cmd
	*new_cmd(int id)
{
	t_cmd	*new;

	new = ft_calloc(1, sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->pid = -5;
	new->id = id;
	return (new);
}

void
	add_cmd(t_cmd **cmd, int id)
{
	t_cmd	*new;
	t_cmd	*tmp;

	new = new_cmd(id);
	if (new)
	{
		if (!(*cmd))
			*cmd = new;
		else
		{
			tmp = *cmd;
			while (tmp->next)
				tmp = tmp->next;
			tmp->next = new;
			new->prev = tmp;
		}
	}
}

t_cmd
	*last_cmd(t_cmd **cmd)
{
	t_cmd	*tmp;

	tmp = *cmd;
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}

void
	free_cmd(t_cmd **cmd)
{
	t_cmd	*tmp;
	t_cmd	*tmp2;

	if (!(*cmd))
		return ;
	tmp = *cmd;
	while (tmp)
	{
		tmp2 = tmp->next;
		if (tmp->args)
		{
			ft_free_tab(tmp->args);
			tmp->args = NULL;
		}
		if (tmp->redir)
			free_redir(&tmp->redir);
		free(tmp);
		tmp = tmp2;
	}
	*cmd = NULL;
}
