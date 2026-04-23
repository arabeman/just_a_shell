/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 09:10:58 by nrabarij          #+#    #+#             */
/*   Updated: 2024/11/07 08:18:08 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

/// @brief Counts the number of characters in a string.
/// @param s The string.
/// @return The number of characters in the string.
size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

int
	__is_inset(char c, const char *set)
{
	while (*set)
	{
		if (c == *set)
			return (1);
		set++;
	}
	return (0);
}

size_t
	ft_strslen(const char *s, const char *set)
{
	size_t	i;

	i = 0;
	while (s && s[i] && !__is_inset(s[i], set))
		i++;
	return (i);
}

size_t
	ft_strskip(const char *s, const char *set)
{
	size_t	i;

	i = 0;
	while (s && s[i] && __is_inset(s[i], set))
		i++;
	return (i);
}
