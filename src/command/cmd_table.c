/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_table.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/04 12:01:32 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 14:54:25 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
void
	__fill_cmd_table(t_cmd *cmd, t_token *token)
{
	t_token	*tmp;

	tmp = token;
	while (tmp && tmp->type != PIPE)
	{
		if (tmp && tmp->type == TEXT)
			cmd->args = ft_tab_add_back(cmd->args, tmp->text);
		else if (tmp && tmp->next && tmp->type != PIPE)
		{
			add_redir(&cmd->redir, tmp->next->text, tmp->type);
			tmp = tmp->next;
		}
		if (tmp)
			tmp = tmp->next;
	}
}

void
	cmd_table_init(t_cmd **cmd, t_token **tokens)
{
	int		id;
	t_token	*token;
	t_cmd	*current;

	id = 0;
	token = *tokens;
	*cmd = NULL;
	while (token && token->type != PIPE)
	{
		add_cmd(cmd, id);
		current = last_cmd(cmd);
		__fill_cmd_table(current, token);
		while (token && token->type != PIPE)
			token = token->next;
		if (token && token->next)
			token = token->next;
		id++;
	}
}
