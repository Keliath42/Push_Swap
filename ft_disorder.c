/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_disorder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:51:05 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/16 14:39:06 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_check_no_duplicate(t_element *lst, int nb)
{
	while (lst != NULL)
	{
		if (lst->content == nb)
			return (1);
		lst = lst->next;
	}
	return (0);
}

float	ft_disorder(t_element **stack_a)
{
	int			mistakes;
	int			total_pairs;
	t_element	*av_last;
	t_element	*stack;

	mistakes = 0;
	total_pairs = 0;
	av_last = *stack_a;
	stack = *stack_a;
	while (stack)
	{
		av_last = stack->next;
		while (av_last)
		{
			total_pairs += 1;
			if (stack->content > av_last->content)
				mistakes += 1;
			av_last = av_last->next;
		}
		stack = stack->next;
	}
	return ((float) mistakes / (float) total_pairs);
}
