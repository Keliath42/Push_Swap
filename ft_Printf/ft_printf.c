/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:50:28 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/15 15:52:33 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_format(int fd, char c, va_list *args)
{
	int	count;

	count = 0;
	if (c == 'c')
		count = ft_print_char(fd, va_arg(*args, int));
	if (c == 's')
		count = ft_print_str(fd, va_arg(*args, char *));
	if (c == 'd' || c == 'i')
		count = ft_print_nbr(fd, va_arg(*args, int));
	if (c == 'u')
		count = ft_print_unsigned_nbr(fd, va_arg(*args, unsigned int));
	if (c == 'x')
		count = ft_print_hexa(fd, va_arg(*args, unsigned int), \
"0123456789abcdef", c);
	if (c == 'X')
		count = ft_print_hexa(fd, va_arg(*args, unsigned int), \
"0123456789ABCDEF", c);
	if (c == 'p')
		count = ft_print_hexa(fd, (unsigned long)va_arg(*args, void *), \
"0123456789abcdef", c);
	if (c == '%')
		count = ft_print_char(fd, c);
	return (count);
}

int	ft_printf(int fd, const char *str, ...)
{
	int		i;
	int		count;
	va_list	args;

	if (!str)
		return (-1);
	i = 0;
	count = 0;
	va_start(args, str);
	while (str[i])
	{
		if (str[i] == '%' && str[i + 1])
		{
			count += ft_format(fd, str[i + 1], &args);
			i += 2;
		}
		else
		{
			ft_putchar_fd(str[i], fd);
			i++;
			count++;
		}
	}
	va_end(args);
	return (count);
}

/*#include <stdio.h>
int	main (void)
{
	int i = 0;
	int test = 42;
	i = ft_printf(1, "Nombre : %d\n", test);
	printf("%d\n", i);
	test = 24;
	i = ft_printf(2, "Nombre : %d\n", test);
	printf("%d\n", i);
	return 0;
}*/
