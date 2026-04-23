/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xprint.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 09:38:31 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 09:41:16 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/xprint.h"

void
	p_tab(int fd, char **tab)
{
	if (fd < 0)
		return (xperror("p_tab(): invalid file descriptor"));
	if (!tab)
		return ;
	while (*tab)
	{
		p_str(fd, *tab);
		if (*(tab + 1))
			p_chr(fd, '\n');
		tab++;
	}
}

static
void
	_parser(int fd, int chr, void *args)
{
	if (chr == 37)
		(void)write(fd, "%", 1);
	else if (chr == 99)
		p_chr(fd, *(int *)(args));
	else if (chr == 100)
		p_nbr(fd, *(int *)(args), 10, 1);
	else if (chr == 112)
		p_ptr(fd, args);
	else if (chr == 115)
		p_str(fd, args);
	else if (chr == 116)
		p_tab(fd, args);
	else if (chr == 117)
		p_nbr(fd, *(int *)(args), 10, 0);
	else if (chr == 120)
		p_nbr(fd, *(int *)(args), 16, 0);
}

void
	xprint(int fd, const char *str, void **args)
{
	int		i;

	i = 0;
	if (fd < 0)
		return (xperror("xprint(): invalid file descriptor"));
	if (!str)
		return (xperror("xprint(): invalid string"));
	while (str[i])
	{
		if (str[i] == '%')
			_parser(fd, str[++i], *(args)++);
		else
			p_chr(fd, str[i]);
		i++;
	}
}

void
	xperror(char *str)
{
	if (str)
		xprint(2, "Error: %s\n", (void *[]){str});
	else
	{
		if (errno)
			xprint(2, "Error: %s\n", (void *[]){strerror(errno)});
		errno = 0;
	}
}
