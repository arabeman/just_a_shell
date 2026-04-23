/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xput.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/20 09:41:32 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/20 09:48:44 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libft.h"

void
	p_chr(int fd, int c)
{
	if (fd < 0)
		return (xperror("p_chr(): invalid file descriptor"));
	(void)write(fd, &c, 1);
}

void
	p_str(int fd, char *str)
{
	if (fd < 0)
		return (xperror("p_str(): invalid file descriptor"));
	if (!str)
		return (p_str(fd, "(null)"));
	(void)write(fd, str, ft_strlen(str));
}

void
	p_nbr(int fd, int n, int base, int sign)
{
	long	nbr;
	char	*hex;

	if (fd < 0)
		return (xperror("p_nbr(): invalid file descriptor"));
	if (base < 2 || base > 16)
		return (xperror("p_nbr(): invalid base"));
	hex = "0123456789abcdef";
	nbr = n;
	if (nbr < 0)
	{
		if (sign)
			(void)write(fd, "-", 1);
		nbr = -nbr;
	}
	if (nbr >= base)
		p_nbr(fd, nbr / base, base, sign);
	p_chr(fd, hex[nbr % base]);
}

static
void
	_pptr(int fd, unsigned long nbr)
{
	char			*hex;

	hex = "0123456789abcdef";
	if (nbr >= 16)
		_pptr(fd, nbr / 16);
	p_chr(fd, hex[nbr % 16]);
}

void
	p_ptr(int fd, void *ptr)
{
	if (fd < 0)
		return (xperror("p_ptr(): invalid file descriptor"));
	if (!ptr)
		return (p_str(fd, "(nil)"));
	p_str(fd, "0x");
	_pptr(fd, (unsigned long)ptr);
}
