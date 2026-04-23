/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 14:55:06 by nrabarij          #+#    #+#             */
/*   Updated: 2024/06/15 14:55:25 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

/// @brief Print error message on STDERR.
/// @param msg The message.
/// @param det The details, if applicable.
/// @param code The exit code if greater than zero.
void	ft_error(char *msg, char *det, int code)
{
	ft_putstr_fd(FT_ERR, 2);
	if (msg)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(msg, 2);
	}
	if (det)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(det, 2);
	}
	ft_putchar_fd(10, 2);
	if (code > 0)
		exit(code);
}
