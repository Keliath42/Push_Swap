/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_algo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:07:50 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/15 14:36:24 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	square_root_calculator(unsigned int lst_size)
{
	long long	x;

	x = lst_size;
	if (lst_size == 1)
		return (1);
	while (x * x > lst_size)
		x = (x + (lst_size / x)) / 2;
	return ((int)(x));
}

int	find_max(t_element *stack_b)
{
	int	max;
	int	max_pos;
	int	index;

	max = stack_b->content;
	max_pos = 0;
	index = 0;
	while (stack_b)
	{
		if (stack_b->content > max)
		{
			max = stack_b->content;
			max_pos = index;
		}
		index++;
		stack_b = stack_b->next;
	}
	return (max_pos);
}

void	selection_sort_bucket(t_element **stack_b, t_element **stack_a)
{
	int	size;
	int	i;
	int	max_pos;

	size = ft_lstsize(*stack_b);
	while (size > 0)
	{
		i = 0;
		max_pos = find_max(*stack_b);
		if (max_pos > size / 2)
		{
			while (i++ < size - max_pos)
				rrb(stack_b);
		}
		else
		{
			while (i++ < max_pos)
				rb(stack_b);
		}
		pa(stack_b, stack_a);
		size--;
	}
}

void	rotate_bucket(t_element **stack_a, unsigned int count,\
	unsigned int lst_size)
{
	if (count <= (lst_size / 2))
	{
		while (count > 0)
		{
			ra(stack_a);
			count--;
		}
	}
	else
	{
		while (count < lst_size)
		{
			rra(stack_a);
			count++;
		}
	}
}

void	bucket_sort(t_element **stack_a, t_element **stack_b)
{
	t_element		*temp;
	unsigned int	lst_size;
	unsigned int	count;
	int				bucket_size;
	unsigned int	initial_size;

	lst_size = ft_lstsize(*stack_a);
	bucket_size = square_root_calculator(lst_size);
	initial_size = lst_size;
	set_index_radix(*stack_a);
	while (*stack_a)
	{
		temp = *stack_a;
		count = 0;
		while (temp && \
temp->index / bucket_size != (initial_size - lst_size) / bucket_size)
		{
			count++;
			temp = temp->next;
		}
		rotate_bucket(stack_a, count, lst_size);
		pb(stack_a, stack_b);
		lst_size--;
	}
	selection_sort_bucket(stack_b, stack_a);
}
