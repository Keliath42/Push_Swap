/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgammal <dimitri.gammal@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:32:19 by dgammal           #+#    #+#             */
/*   Updated: 2026/12/17 14:01:44 by dgammal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include "ft_Printf/ft_printf.h"

typedef struct s_list
{
	int				content;
	unsigned int	index;
	struct s_list	*next;
}	t_element;
typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;
typedef struct s_variables
{
	t_element	*stack_a;
	t_element	*stack_b;
	t_strategy	strategy;
	t_strategy	regime;
	int			bench;
	float		disorder;
}	t_variables;
typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	TOTAL_COUNTS
}	t_op;
int				ft_isdigit(int c);
int				is_valid_parameter(char *argv, int *nb);
long			ft_atoi(const char *str);
float			ft_disorder(t_element **stack_a);
int				ft_check_no_duplicate(t_element *lst, int nb);
void			push(t_element **stack_1, t_element **stack_2);
void			pa(t_element **stack_b, t_element **stack_a);
void			pb(t_element **stack_a, t_element **stack_b);
void			reverse_r(t_element **stack);
void			rra(t_element **stack_a);
void			rrb(t_element **stack_b);
void			rrr(t_element **stack_a, t_element **stack_b);
void			rotate(t_element **stack);
void			ra(t_element **stack_a);
void			rb(t_element **stack_b);
void			rr(t_element **stack_a, t_element **stack_b);
t_element		*ft_lstnew(int content);
t_element		*ft_lstlast(t_element *lst);
void			ft_lstadd_back(t_element **lst, t_element *new);
void			ft_lstclear(t_element **lst);
int				list_builder(int nb, t_element **list);
void			swap(t_element **stack);
void			sa(t_element **stack_a);
void			sb(t_element **stack_b);
void			ss(t_element **stack_a, t_element **stack_b);
int				find_min(t_element *stack_a);
void			selection_sort(t_element **stack_a, t_element **stack_b);
unsigned int	ft_lstsize(t_element *lst);
void			set_index_radix(t_element *stack);
unsigned int	get_max_bits(unsigned int s);
void			radix(t_element **stack_a, t_element **stack_b);
int				parse_flag(char *arg, t_strategy *strategy);
int				ft_strcmp(char *s1, char *s2);
int				square_root_calculator(unsigned int lst_size);
void			selection_sort_bucket(t_element **stack_b, t_element **stack_a);
void			bucket_sort(t_element **stack_a, t_element **stack_b);
int				find_max(t_element *stack_b);
t_strategy		adaptive(t_element **stack_a, t_element **stack_b, \
float disorder);
int				op_count(t_op op, int add);
void			print_op(t_op op);
void			print_bench(float disorder, t_strategy strategy,
					t_strategy regime);
void			print_disorder(float disorder);
void			print_strategy(t_strategy strategy, t_strategy regime,
					float disorder);
char			*strategy_name(t_strategy strategy);
char			*regime_name(t_strategy regime, float disorder);
void			algo_selector(t_variables *vars);
void			parsing(int argc, char **argv, t_variables *vars);
void			sort_three(t_element **stack_a);
void			min_to_top(t_element **stack_a);
void			sort_small(t_element **stack_a, t_element **stack_b);

#endif
