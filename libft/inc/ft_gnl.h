/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_gnl.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/29 20:25:01 by nrabarij          #+#    #+#             */
/*   Updated: 2024/10/31 11:07:21 by nrabarij         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_GNL_H
# define FT_GNL_H

# undef FT_READ_BUFFER
# define FT_READ_BUFFER 4096

# undef FDS
# define FDS 1024

char	*ft_read(int fd);

#endif
