/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 20:53:03 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/01 14:59:09 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_redir
	*new_redir(char *name, t_type type)
{
	t_redir	*redir;

	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->name = name;
	redir->type = type;
	return (redir);
}

void
	add_redir(t_redir **redir, char *name, t_type type)
{
	t_redir	*new;
	t_redir	*tmp;

	new = new_redir(name, type);
	if (new)
	{
		if (!(*redir))
			*redir = new;
		else
		{
			tmp = *redir;
			while (tmp->next)
				tmp = tmp->next;
			tmp->next = new;
		}
	}
}

void
	free_redir(t_redir **redir)
{
	t_redir	*tmp;
	t_redir	*tmp2;

	tmp = *redir;
	while (tmp)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	*redir = NULL;
}
