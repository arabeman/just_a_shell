/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tab.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/29 20:06:56 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 11:06:02 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_TAB_H
# define FT_TAB_H

size_t	ft_tablen(char **tab);
char	**ft_tab_add_back(char **tab, char *str);
char	**ft_tabsort_ascending(char **tab);

#endif
