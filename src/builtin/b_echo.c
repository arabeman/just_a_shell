/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arabeman <arabeman@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 12:05:49 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/29 17:16:04 by arabeman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
int
	__get_printable_id(char **args, int *newline, int i, int j)
{
	while (args[i])
	{
		j = 0;
		if (args[i][j] == '-' && args[i][j + 1] == 'n')
		{
			j++;
			while (args[i][j] == 'n')
				j++;
			if (args[i][j] == '\0')
			{
				*newline = 0;
				i++;
				continue ;
			}
			else
				break ;
		}
		else
			break ;
		i++;
	}
	return (i);
}

static
int
	__has_newline(char **args, int *id)
{
	int	newline;

	newline = 1;
	if (!args || !*args || ft_strncmp(*args, "echo", 5))
		return (-1);
	if (!args[1])
		return (1);
	*id = __get_printable_id(args, &newline, 1, 0);
	return (newline);
}

int
	b_echo(char **args)
{
	int	id;
	int	newline;

	id = 1;
	if (!args || !*args || ft_strcmp(*args, "echo"))
		return (1);
	newline = __has_newline(args, &id);
	while (args[id])
	{
		ft_putstr_fd(args[id], 1);
		if (args[id + 1])
			ft_putchar_fd(' ', 1);
		id++;
	}
	if (newline)
		ft_putchar_fd('\n', 1);
	return (0);
}
