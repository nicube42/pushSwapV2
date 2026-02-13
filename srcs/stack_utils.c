/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *a)
{
	t_node	*cur;
	int		i;

	if (!a || a->size <= 1)
		return (1);
	cur = a->top;
	i = 0;
	while (i < a->size - 1)
	{
		if (cur->rank > cur->next->rank)
			return (0);
		cur = cur->next;
		i++;
	}
	return (1);
}

t_node	*find_min_node(t_stack *stack)
{
	t_node	*cur;
	t_node	*min;
	int		i;

	if (!stack || !stack->top)
		return (NULL);
	min = stack->top;
	cur = stack->top->next;
	i = 1;
	while (i < stack->size)
	{
		if (cur->rank < min->rank)
			min = cur;
		cur = cur->next;
		i++;
	}
	return (min);
}

t_node	*find_max_node(t_stack *stack)
{
	t_node	*cur;
	t_node	*max;
	int		i;

	if (!stack || !stack->top)
		return (NULL);
	max = stack->top;
	cur = stack->top->next;
	i = 1;
	while (i < stack->size)
	{
		if (cur->rank > max->rank)
			max = cur;
		cur = cur->next;
		i++;
	}
	return (max);
}

int	get_position(t_stack *stack, t_node *node)
{
	t_node	*cur;
	int		pos;

	cur = stack->top;
	pos = 0;
	while (cur != node)
	{
		cur = cur->next;
		pos++;
	}
	return (pos);
}
