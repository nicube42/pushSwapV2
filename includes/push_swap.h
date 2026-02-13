/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include "ft_printf.h"
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				rank;
	int				index;
	int				in_lis;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_cost
{
	int	ra;
	int	rb;
	int	total;
}	t_cost;

/* free.c */
void	error_exit(void);
void	free_stack(t_stack *stack);
void	free_split(char **split);
void	free_parse_err(char **split, int *arr);

/* parsing.c */
int		*parse_args(int argc, char **argv, int *n);

/* stack_init.c */
t_node	*node_new(int value);
t_stack	*stack_new(void);
t_stack	*init_stack(int *arr, int n);

/* stack_utils.c */
int		is_sorted(t_stack *a);
t_node	*find_min_node(t_stack *stack);
t_node	*find_max_node(t_stack *stack);
int		get_position(t_stack *stack, t_node *node);

/* ops_swap.c */
void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);

/* ops_push.c */
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);

/* ops_rotate.c */
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);

/* ops_rev_rotate.c */
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

/* lis_utils.c */
int		find_lis_len(int *ranks, int n, int *parent, int *tails_idx);
int		get_best_offset(int *ranks, int n);

/* lis.c */
void	compute_lis(t_stack *a);

/* sort_small.c */
void	sort_small(t_stack *a, t_stack *b);

/* sort_big.c */
void	sort_big(t_stack *a, t_stack *b);

/* butterfly_utils.c */
int		bf_handle_push(t_stack *a, t_stack *b, int next);

/* butterfly.c */
void	sort_butterfly(t_stack *a, t_stack *b, int chunk_size);

/* cost_target.c */
int		target_pos_in_b(int rank, t_stack *b);
int		target_pos_in_a(int rank, t_stack *a);

/* cost.c */
t_cost	find_cheapest_to_b(t_stack *a, t_stack *b, int max_rank);
t_cost	find_cheapest_to_a(t_stack *a, t_stack *b);

/* exec_move.c */
void	exec_move_to_b(t_stack *a, t_stack *b, t_cost cost);
void	exec_move_to_a(t_stack *a, t_stack *b, t_cost cost);

#endif
