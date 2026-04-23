/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   global_bool.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/07 14:42:10 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 11:30:56 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static
bool
	*__g_bool(void)
{
	static bool	value = false;

	return (&value);
}

bool
	get_global_bool(void)
{
	return (*__g_bool());
}

void
	set_global_bool(bool boolean)
{
	*__g_bool() = boolean;
}
