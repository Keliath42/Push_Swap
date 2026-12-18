/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:49:54 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/15 15:37:37 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "Libft/libft.h"
# include <stdarg.h>

int	ft_printf(int fd, const char *str, ...);
int	ft_print_char(int fd, char c);
int	ft_print_str(int fd, char *str);
int	ft_print_nbr(int fd, int n);
int	ft_print_unsigned_nbr(int fd, unsigned int n);
int	ft_print_hexa(int fd, unsigned long n, char *base, char c);

#endif
