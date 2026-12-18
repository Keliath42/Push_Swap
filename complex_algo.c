/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_algo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:35:09 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/15 18:00:51 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	set_index_radix(t_element *stack)
{
	t_element		*first;
	t_element		*second;
	unsigned int	count;

	first = stack;
	while (first)
	{
		second = stack;
		count = 0;
		while (second)
		{
			if (second->content < first->content)
				count++;
			second = second->next;
		}
		first->index = count;
		first = first->next;
	}
}

unsigned int	get_max_bits(unsigned int s)
{
	unsigned int	max_bits;

	max_bits = 0;
	while ((s - 1) >> max_bits)
		max_bits++;
	return (max_bits);
}

void	radix(t_element **stack_a, t_element **stack_b)
{
	unsigned int	size;
	unsigned int	i;
	unsigned int	j;
	unsigned int	max_bits;

	size = ft_lstsize(*stack_a);
	i = 0;
	max_bits = get_max_bits(size);
	set_index_radix(*stack_a);
	while (i < max_bits)
	{
		j = 0;
		while (j < size)
		{
			if ((((*stack_a)->index >> i) & 1) == 0)
				pb(stack_a, stack_b);
			else
				ra(stack_a);
			j++;
		}
		while (*stack_b)
			pa(stack_b, stack_a);
		i++;
	}
}

t_strategy	adaptive(t_element **stack_a, t_element **stack_b, float disorder)
{
	if (disorder < 0.2)
	{
		selection_sort(stack_a, stack_b);
		return (SIMPLE);
	}
	else if (disorder < 0.5)
	{
		bucket_sort(stack_a, stack_b);
		return (MEDIUM);
	}
	else
	{
		radix(stack_a, stack_b);
		return (COMPLEX);
	}
}
