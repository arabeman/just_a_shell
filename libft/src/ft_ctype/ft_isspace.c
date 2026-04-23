/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isspace.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/24 11:41:39 by nrabarij          #+#    #+#             */
/*   Updated: 2024/08/05 19:02:10 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

/// @brief Check for white-space characters. Space,
/// form-feed '\f',
/// newline '\n',
/// carriage return '\r',
/// horizontal tab '\t',
/// and vertical tab '\v'.
/// @param c The character to check.
/// @return Retruns a non zero value if TRUE.
int	ft_isspace(int c)
{
	if ((c > 8 && c < 14) || c == 32)
		return (1);
	return (0);
}
