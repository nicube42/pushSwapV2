/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

static t_node	*detach_top(t_stack *src)
{
	t_node	*node;

	node = src->top;
	if (src->size == 1)
		src->top = NULL;
	else
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
		src->top = node->next;
	}
	src->size--;
	return (node);
}

void	silent_swap(t_stack *stack)
{
	int	tmp_val;
	int	tmp_rank;

	if (!stack || stack->size < 2)
		return ;
	tmp_val = stack->top->value;
	tmp_rank = stack->top->rank;
	stack->top->value = stack->top->next->value;
	stack->top->rank = stack->top->next->rank;
	stack->top->next->value = tmp_val;
	stack->top->next->rank = tmp_rank;
}

void	silent_push(t_stack *dst, t_stack *src)
{
	t_node	*node;

	if (!src || src->size == 0)
		return ;
	node = detach_top(src);
	if (dst->size == 0)
	{
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->next = dst->top;
		node->prev = dst->top->prev;
		dst->top->prev->next = node;
		dst->top->prev = node;
	}
	dst->top = node;
	dst->size++;
}

void	silent_rotate(t_stack *stack)
{
	if (!stack || stack->size < 2)
		return ;
	stack->top = stack->top->next;
}

void	silent_rev_rotate(t_stack *stack)
{
	if (!stack || stack->size < 2)
		return ;
	stack->top = stack->top->prev;
}
