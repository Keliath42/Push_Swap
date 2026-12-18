/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:01:30 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/17 14:36:03 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	op_count(t_op op, int add)
{
	static int	count[TOTAL_COUNTS];

	if (add)
	{
		count[op]++;
		count[TOTAL_COUNTS]++;
	}
	return (count[op]);
}

static char	*op_name(t_op op)
{
	if (op == SA)
		return ("sa");
	if (op == SB)
		return ("sb");
	if (op == SS)
		return ("ss");
	if (op == PA)
		return ("pa");
	if (op == PB)
		return ("pb");
	if (op == RA)
		return ("ra");
	if (op == RB)
		return ("rb");
	if (op == RR)
		return ("rr");
	if (op == RRA)
		return ("rra");
	if (op == RRB)
		return ("rrb");
	return ("rrr");
}

void	print_bench(float disorder, t_strategy strategy, t_strategy regime)
{
	print_disorder(disorder);
	print_strategy(strategy, regime, disorder);
	ft_printf(2, "[bench] total_ops: %d\n", op_count(TOTAL_COUNTS, 0));
	ft_printf(2, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		op_count(SA, 0), op_count(SB, 0),
		op_count(SS, 0), op_count(PA, 0), op_count(PB, 0));
	ft_printf(2, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		op_count(RA, 0), op_count(RB, 0), op_count(RR, 0),
		op_count(RRA, 0), op_count(RRB, 0), op_count(RRR, 0));
}

void	print_op(t_op op)
{
	char	*s;

	s = op_name(op);
	ft_printf(1, "%s\n", s);
	op_count(op, 1);
}

void	print_disorder(float disorder)
{
	int	x;

	x = (int)(disorder * 10000 + 0.5);
	ft_printf(2, "[bench] disorder: ");
	ft_printf(2, "%d", x / 100);
	ft_printf(2, ".");
	if (x % 100 < 10)
		ft_printf(2, "0");
	ft_printf(2, "%d", x % 100);
	ft_printf(2, "%%");
	ft_printf(2, "\n");
}
