/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   global_string.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 12:58:14 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 15:14:09 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
char
	**__global_string(void)
{
	static char	*value = NULL;

	return (&value);
}

char	*get_global_string(void)
{
	return (*__global_string());
}

void	set_global_string(char *str)
{
	*__global_string() = str;
}
