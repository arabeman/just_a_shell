/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 13:12:13 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:12:24 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

char
	*hd_filename(t_cmd *cmd)
{
	char	*filename;
	char	*id;
	char	*shlvl;

	filename = NULL;
	id = ft_itoa(cmd->id);
	shlvl = ft_getenv(get_global_env_list(), "SHLVL");
	if (shlvl)
		filename = ft_strjoin(id, shlvl);
	free(id);
	return (filename);
}

void
	create_heredoc_file(t_cmd *cmd, char *str)
{
	int		fd;
	char	*filename;

	filename = hd_filename(cmd);
	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd == -1)
		ft_error(strerror(errno), "create_heredoc_file()", 0);
	ft_putstr_fd(str, fd);
	close(fd);
	free(str);
	free(filename);
}

void
	delete_heredoc_file(t_cmd **cmds)
{
	char	*filename;
	t_cmd	*cmd;

	cmd = *cmds;
	while (cmd)
	{
		filename = hd_filename(cmd);
		unlink(filename);
		free(filename);
		cmd = cmd->next;
	}
}
