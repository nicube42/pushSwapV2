/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*node_new(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		error_exit();
	node->value = value;
	node->rank = 0;
	node->index = 0;
	node->in_lis = 0;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

t_stack	*stack_new(void)
{
	t_stack	*stack;

	stack = malloc(sizeof(t_stack));
	if (!stack)
		error_exit();
	stack->top = NULL;
	stack->size = 0;
	return (stack);
}

static void	stack_add_bottom(t_stack *stack, t_node *node)
{
	if (stack->size == 0)
	{
		node->next = node;
		node->prev = node;
		stack->top = node;
	}
	else
	{
		node->next = stack->top;
		node->prev = stack->top->prev;
		stack->top->prev->next = node;
		stack->top->prev = node;
	}
	stack->size++;
}

static void	assign_ranks(t_stack *a, int *arr, int n)
{
	t_node	*cur;
	int		i;
	int		j;

	cur = a->top;
	i = 0;
	while (i < n)
	{
		cur->rank = 0;
		j = 0;
		while (j < n)
		{
			if (arr[j] < cur->value)
				cur->rank++;
			j++;
		}
		cur = cur->next;
		i++;
	}
}

t_stack	*init_stack(int *arr, int n)
{
	t_stack	*a;
	int		i;

	a = stack_new();
	i = 0;
	while (i < n)
	{
		stack_add_bottom(a, node_new(arr[i]));
		i++;
	}
	assign_ranks(a, arr, n);
	return (a);
}
