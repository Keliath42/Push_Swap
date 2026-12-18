/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:29:29 by kpuythor          #+#    #+#             */
/*   Updated: 2026/12/17 14:35:49 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_exit_error(t_element **stack_a, t_element **stack_b)
{
	ft_lstclear(stack_a);
	ft_lstclear(stack_b);
	write(2, "Error\n", 6);
	exit(1);
}

int	is_valid_parameter(char *argv, int *nb)
{
	int		i;
	long	temp;

	i = 0;
	if (!argv)
		return (1);
	if (argv[i] == '+' || argv[i] == '-')
		i++;
	if (ft_isdigit(argv[i]))
		i++;
	else
		return (1);
	while (ft_isdigit(argv[i]))
		i++;
	if (argv[i] == '\0')
	{
		temp = ft_atoi(argv);
		if (temp > 2147483647 || temp < -2147483648)
			return (1);
		*nb = temp;
		return (0);
	}
	else
		return (1);
}

void	parsing(int argc, char **argv, t_variables *vars)
{
	int	i;
	int	nb;
	int	strat_select_seen;

	i = 1;
	strat_select_seen = 0;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] && argv[i][1] == '-')
		{
			if (ft_strcmp(argv[i], "--bench") == 0)
				vars->bench = 1;
			else
			{
				if (strat_select_seen == 1
					|| parse_flag(argv[i], &vars->strategy) == 1)
					ft_exit_error(&vars->stack_a, &vars->stack_b);
				strat_select_seen = 1;
			}
		}
		else if (is_valid_parameter(argv[i], &nb) == 1 || \
ft_check_no_duplicate(vars->stack_a, nb) == 1 || \
list_builder(nb, &vars->stack_a) == 1)
			ft_exit_error(&vars->stack_a, &vars->stack_b);
		i++;
	}
}

void	algo_selector(t_variables *vars)
{
	if (vars->disorder > 0 && ft_lstsize(vars->stack_a) <= 5)
		sort_small(&(vars->stack_a), &(vars->stack_b));
	else if (vars->disorder > 0 && vars->strategy == ADAPTIVE)
		vars->regime = adaptive(&(vars->stack_a), &(vars->stack_b), \
vars->disorder);
	else if (vars->disorder > 0 && vars->strategy == SIMPLE)
		selection_sort(&(vars->stack_a), &(vars->stack_b));
	else if (vars->disorder > 0 && vars->strategy == MEDIUM)
		bucket_sort(&(vars->stack_a), &(vars->stack_b));
	else if (vars->disorder > 0 && vars->strategy == COMPLEX)
		radix(&(vars->stack_a), &(vars->stack_b));
}

int	main(int argc, char **argv)
{
	t_variables	vars;

	vars.stack_a = NULL;
	vars.stack_b = NULL;
	vars.strategy = ADAPTIVE;
	vars.bench = 0;
	if (argc <= 1)
		return (0);
	parsing(argc, argv, &vars);
	if (!vars.stack_a)
		return (0);
	vars.disorder = ft_disorder(&(vars.stack_a));
	vars.regime = vars.strategy;
	algo_selector(&vars);
	if (vars.bench)
		print_bench(vars.disorder, vars.strategy, vars.regime);
	ft_lstclear(&(vars.stack_a));
	ft_lstclear(&(vars.stack_b));
	return (0);
}
