/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:55:42 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/16 17:14:25 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_element **stack_1, t_element **stack_2)
{
	t_element	*first;

	if (!*stack_1 || !stack_1)
		return ;
	first = *stack_1;
	*stack_1 = first->next;
	first->next = *stack_2;
	*stack_2 = first;
}

void	pa(t_element **stack_b, t_element **stack_a)
{
	push(stack_b, stack_a);
	print_op(PA);
}

void	pb(t_element **stack_a, t_element **stack_b)
{
	push(stack_a, stack_b);
	print_op(PB);
}
