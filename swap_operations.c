/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:41:00 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/16 17:15:12 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_element **stack)
{
	t_element	*first;
	t_element	*second;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	sa(t_element **stack_a)
{
	swap(stack_a);
	print_op(SA);
}

void	sb(t_element **stack_b)
{
	swap(stack_b);
	print_op(SB);
}

void	ss(t_element **stack_a, t_element **stack_b)
{
	swap(stack_a);
	swap(stack_b);
	print_op(SS);
}
