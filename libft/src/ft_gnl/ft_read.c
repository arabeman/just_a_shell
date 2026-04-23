/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_read.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/05 17:02:59 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 09:37:35 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

static char	*st_cat(char *text, char *tmp)
{
	char	*cat;

	cat = ft_strjoin(text, tmp);
	return (free(text), cat);
}

static char	*st_read(char *text, int fd, int mult)
{
	int		rd;
	char	*tmp;

	rd = 1;
	if (!text)
		text = ft_calloc(1, sizeof(char));
	if (!text)
		return (NULL);
	while (rd)
	{
		tmp = ft_calloc((FT_READ_BUFFER * mult) + 1, sizeof(char));
		if (!tmp)
			return (free(text), NULL);
		rd = read(fd, tmp, (FT_READ_BUFFER * mult));
		if (rd < 0)
			return (free(tmp), free(text), NULL);
		text = st_cat(text, tmp);
		if (!text)
			return (free(tmp), text);
		free(tmp);
		mult++;
	}
	if (text[0] == 0)
		return (free(text), NULL);
	return (text);
}

/// @brief Reads the entire content of a file from a given fd.
/// @param fd The file descriptor.
/// @return Returns the content of the file.
char	*ft_read(int fd)
{
	char	*text;

	text = NULL;
	if (fd < 0 || FT_READ_BUFFER < 1)
		return (NULL);
	text = st_read(text, fd, 1);
	return (text);
}
