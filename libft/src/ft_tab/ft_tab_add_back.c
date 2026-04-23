/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tab_add_back.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/30 01:10:44 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/22 06:40:24 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

char	**ft_tab_add_back(char **tab, char *str)
{
	size_t	i;
	char	**n_tab;

	n_tab = ft_calloc(ft_tablen(tab) + 2, sizeof(char *));
	if (!n_tab)
		return (ft_free_tab(tab), NULL);
	i = 0;
	while (tab && tab[i])
	{
		n_tab[i] = tab[i];
		i++;
	}
	free(tab);
	n_tab[i] = ft_strdup(str);
	return (n_tab);
}
