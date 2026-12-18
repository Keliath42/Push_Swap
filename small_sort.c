/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:50:02 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/17 14:04:17 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_element **stack_a)
{
	t_element	*one;
	t_element	*two;
	t_element	*three;

	one = *stack_a;
	two = (*stack_a)->next;
	three = (*stack_a)->next->next;
	if (one->content > two->content && one->content > three->content)
		ra(stack_a);
	else if (two->content > one->content && two->content > three->content)
		rra(stack_a);
	if ((*stack_a)->content > ((*stack_a)->next->content))
		sa(stack_a);
}

void	min_to_top(t_element **stack_a)
{
	int	size;
	int	i;
	int	min_pos;

	size = ft_lstsize(*stack_a);
	i = 0;
	min_pos = find_min(*stack_a);
	if (min_pos > size / 2)
	{
		while (i++ < size - min_pos)
			rra(stack_a);
	}
	else
	{
		while (i++ < min_pos)
			ra(stack_a);
	}
}

void	sort_small(t_element **stack_a, t_element **stack_b)
{
	if (ft_lstsize(*stack_a) == 2)
		ra(stack_a);
	else if (ft_lstsize(*stack_a) == 3)
		sort_three(stack_a);
	else if (ft_lstsize(*stack_a) > 3)
		selection_sort(stack_a, stack_b);
}
