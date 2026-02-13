/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack *stack)
{
	int	tmp_val;
	int	tmp_rank;
	int	tmp_lis;

	if (!stack || stack->size < 2)
		return ;
	tmp_val = stack->top->value;
	tmp_rank = stack->top->rank;
	tmp_lis = stack->top->in_lis;
	stack->top->value = stack->top->next->value;
	stack->top->rank = stack->top->next->rank;
	stack->top->in_lis = stack->top->next->in_lis;
	stack->top->next->value = tmp_val;
	stack->top->next->rank = tmp_rank;
	stack->top->next->in_lis = tmp_lis;
}

void	sa(t_stack *a)
{
	swap(a);
	write(1, "sa\n", 3);
}

void	sb(t_stack *b)
{
	swap(b);
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b)
{
	swap(a);
	swap(b);
	write(1, "ss\n", 3);
}
