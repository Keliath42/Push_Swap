/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_operations.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:23:52 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/16 17:14:27 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(t_element **stack)
{
	t_element	*first;
	t_element	*last;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = ft_lstlast(*stack);
	last->next = first;
	*stack = first->next;
	first->next = NULL;
}

void	ra(t_element **stack_a)
{
	rotate(stack_a);
	print_op(RA);
}

void	rb(t_element **stack_b)
{
	rotate(stack_b);
	print_op(RB);
}

void	rr(t_element **stack_a, t_element **stack_b)
{
	rotate(stack_a);
	rotate(stack_b);
	print_op(RR);
}
