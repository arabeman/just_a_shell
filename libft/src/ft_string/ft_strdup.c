/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 09:05:20 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 13:44:26 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

char
	*ft_strdup(const char *src)
{
	size_t		i;
	char		*dst;

	dst = ft_calloc(ft_strlen(src) + 1, sizeof(char));
	if (!dst)
		return (NULL);
	i = 0;
	while (src && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	return (dst);
}
