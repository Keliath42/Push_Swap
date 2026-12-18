/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 18:25:30 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/15 15:32:57 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_str(int fd, char *str)
{
	int	i;

	if (!str)
		str = "(null)";
	i = ft_strlen(str);
	ft_putstr_fd(str, fd);
	return (i);
}
