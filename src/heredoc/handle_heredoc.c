/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 10:14:19 by arabeman          #+#    #+#             */
/*   Updated: 2024/11/01 16:22:06 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__is_last_hd(t_redir *heredoc)
{
	t_redir	*last_heredoc;
	t_redir	*tmp;

	last_heredoc = heredoc;
	tmp = heredoc;
	while (tmp)
	{
		if (tmp->type == HEREDOC)
			last_heredoc = tmp;
		tmp = tmp->next;
	}
	return (last_heredoc == heredoc);
}

static
void
	__create_hd_and_set_gstring(t_redir *redir,
		t_cmd *cmd, char *string)
{
	if (__is_last_hd(redir))
		create_heredoc_file(cmd, string);
	set_global_string(NULL);
}

static
int
	__already_handle(t_cmd *cmd)
{
	char	*filename;

	filename = hd_filename(cmd);
	if (!access(filename, F_OK))
	{
		free(filename);
		return (1);
	}
	free(filename);
	return (0);
}

static
void
	__sigint_heredoc(t_data *data)
{
	if (get_global_bool())
	{
		free_tokens(&data->token);
		data->token = NULL;
		free_cmd(&data->cmd);
		data->cmd = NULL;
		set_global_bool(false);
		data->exit_status = 130;
	}
}

void
	handle_heredoc(t_data *data, t_cmd **commands)
{
	t_cmd	*cmd;
	t_redir	*redir;
	char	*string;

	cmd = *commands;
	while (cmd && !get_global_bool())
	{
		redir = cmd->redir;
		while (redir && !get_global_bool())
		{
			if (redir->type == HEREDOC && !__already_handle(cmd))
			{
				get_file_content(data, cmd, redir->name, ft_strdup(""));
				string = get_global_string();
				if (string)
					__create_hd_and_set_gstring(redir, cmd, string);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	__sigint_heredoc(data);
}
