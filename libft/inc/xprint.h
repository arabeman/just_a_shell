/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xprint.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 09:41:09 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/20 09:47:24 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef XPRINT_H
# define XPRINT_H

# include <unistd.h>
# include <errno.h>
# include <string.h>

void		p_chr(int fd, int c);
void		p_str(int fd, char *str);
void		p_nbr(int fd, int n, int base, int sign);
void		p_ptr(int fd, void *ptr);
void		p_tab(int fd, char **tab);
void		xprint(int fd, const char *str, void **args);
void		xperror(char *str);

#endif
