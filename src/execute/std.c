/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   std.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 07:58:05 by arabeman          #+#    #+#             */
/*   Updated: 2024/10/31 13:17:57 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void
	restore_std(t_data *data)
{
	dup2(data->std_in, STDIN_FILENO);
	dup2(data->std_out, STDOUT_FILENO);
}

void
	close_std(t_data *data)
{
	if (data->std_in != -1)
	{
		close(data->std_in);
		data->std_in = -1;
	}
	if (data->std_out != -1)
	{
		close(data->std_out);
		data->std_in = -1;
	}
}
