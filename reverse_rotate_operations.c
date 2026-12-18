/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_operations.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:23:46 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/16 17:14:20 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	reverse_r(t_element **stack)
{
	t_element	*last;
	t_element	*av_last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	av_last = *stack;
	while (av_last->next->next)
		av_last = av_last->next;
	last = av_last->next;
	last->next = *stack;
	av_last->next = NULL;
	*stack = last;
}

void	rra(t_element **stack_a)
{
	reverse_r(stack_a);
	print_op(RRA);
}

void	rrb(t_element **stack_b)
{
	reverse_r(stack_b);
	print_op(RRB);
}

void	rrr(t_element **stack_a, t_element **stack_b)
{
	reverse_r(stack_a);
	reverse_r(stack_b);
	print_op(RRR);
}
