/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_algo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:20:47 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/17 12:21:02 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

unsigned int	ft_lstsize(t_element *lst)
{
	t_element	*temp;
	int			count;

	temp = lst;
	count = 0;
	while (temp != NULL)
	{
		temp = temp->next;
		count++;
	}
	return (count);
}

int	find_min(t_element *stack_a)
{
	int	min;
	int	min_pos;
	int	index;

	min = stack_a->content;
	min_pos = 0;
	index = 0;
	while (stack_a)
	{
		if (stack_a->content < min)
		{
			min = stack_a->content;
			min_pos = index;
		}
		index++;
		stack_a = stack_a->next;
	}
	return (min_pos);
}

void	selection_sort(t_element **stack_a, t_element **stack_b)
{
	int	size;

	size = ft_lstsize(*stack_a);
	while (size > 1)
	{
		min_to_top(stack_a);
		pb(stack_a, stack_b);
		size--;
	}
	while (*stack_b)
		pa(stack_b, stack_a);
}

int	ft_strcmp(char *s1, char *s2)
{
	size_t			i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	parse_flag(char *arg, t_strategy *strategy)
{
	if (ft_strcmp(arg, "--simple") == 0)
	{
		*strategy = SIMPLE;
		return (0);
	}
	if (ft_strcmp(arg, "--medium") == 0)
	{
		*strategy = MEDIUM;
		return (0);
	}
	if (ft_strcmp(arg, "--complex") == 0)
	{
		*strategy = COMPLEX;
		return (0);
	}
	if (ft_strcmp(arg, "--adaptive") == 0)
	{
		*strategy = ADAPTIVE;
		return (0);
	}
	else
		return (1);
}
