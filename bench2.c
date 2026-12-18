/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:25:21 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/16 14:36:45 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*strategy_name(t_strategy strategy)
{
	if (strategy == SIMPLE)
		return ("Simple");
	else if (strategy == MEDIUM)
		return ("Medium");
	else if (strategy == COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

char	*regime_name(t_strategy strategy, float disorder)
{
	if (strategy == ADAPTIVE)
	{
		if (disorder < 0.2)
			return ("O(n^2)");
		else if (disorder < 0.5)
			return ("O(n√n)");
		return ("O(n log n)");
	}
	else
	{
		if (strategy == SIMPLE)
			return ("O(n^2)");
		else if (strategy == MEDIUM)
			return ("O(n√n)");
		return (" O(n log n) ");
	}
}

void	print_strategy(t_strategy strategy, t_strategy regime, float disorder)
{
	ft_printf(2, "[bench] strategy: %s / %s\n", strategy_name(strategy),
		regime_name(regime, disorder));
}
