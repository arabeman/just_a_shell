/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 09:05:20 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 14:56:39 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

/// @brief Takes two strings and joins them to a single new string.
/// @param s1 The first string.
/// @param s2 The second string.
/// @return The pointer to the newly allocated concatenated string.
char	*ft_strjoin(char const *s1, char const *s2)
{
	int		i;
	size_t	sl;
	char	*new;

	if (s1 && s2)
	{
		sl = ft_strlen(s1);
		new = ft_calloc(sl + ft_strlen(s2) + 1, sizeof(char));
		if (!new)
			return (NULL);
		i = -1;
		while (s1[++i])
			new[i] = s1[i];
		i = -1;
		while (s2[++i])
		{
			new[sl] = s2[i];
			sl++;
		}
		return (new);
	}
	return (NULL);
}
