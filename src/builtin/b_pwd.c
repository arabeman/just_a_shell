/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_pwd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 06:46:15 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/21 06:48:56 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int
	b_pwd(char **args)
{
	char	*pwd;

	if (!args || !*args)
		return (1);
	if (ft_strncmp(*args, "pwd", 4))
		return (1);
	errno = 0;
	pwd = getcwd(NULL, 0);
	if (!pwd && errno)
		return (xperror(NULL), 1);
	ft_putendl_fd(pwd, 1);
	free(pwd);
	pwd = NULL;
	return (0);
}
