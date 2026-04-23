/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 09:05:20 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 14:56:44 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

static void	st_init(int i[4])
{
	i[0] = -1;
	i[1] = 0;
	i[2] = 0;
	i[3] = 0;
}

static char	**st_wrdcpy(char **strs, int i[4], const char *s)
{
	strs[i[2]] = ft_calloc(i[1] - i[0] + 1, sizeof(char));
	if (!(strs[i[2]]))
	{
		while ((i[2]) >= 0)
			free(strs[(i[2])--]);
		free(strs);
		strs = NULL;
		return (strs);
	}
	i[3] = 0;
	while (i[0] < i[1])
	{
		strs[i[2]][i[3]] = s[i[0]];
		(i[3])++;
		(i[0])++;
	}
	strs[i[2]][i[3]] = '\0';
	i[0] = -1;
	i[2]++;
	return (strs);
}

static int	st_word(const char *s, char c)
{
	int	i;
	int	wrd;
	int	chk;

	i = 0;
	wrd = 0;
	chk = 0;
	while (s[i])
	{
		if (s[i] != c && chk == 0)
		{
			chk = 1;
			wrd++;
		}
		else if (s[i] == c)
			chk = 0;
		i++;
	}
	return (wrd);
}

char	**ft_split(const char *s, char c)
{
	int		i[4];
	char	**strs;

	if (!s)
		return (NULL);
	strs = ft_calloc(st_word(s, c) + 1, sizeof(char *));
	if (!strs)
		return (NULL);
	st_init(i);
	while (i[1] <= (int)ft_strlen(s) && i[2] < st_word(s, c))
	{
		if (s[(i[1])] != c && (i[0]) < 0)
			(i[0]) = (i[1]);
		else if ((s[(i[1])] == c || (i[1]) == (int)ft_strlen(s)) && (i[0]) >= 0)
			strs = st_wrdcpy(strs, i, s);
		if (strs == NULL)
			return (NULL);
		(i[1])++;
	}
	return (strs);
}
