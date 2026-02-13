/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cost_target.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	target_pos_in_b(int rank, t_stack *b)
{
	t_node	*cur;
	t_node	*max;
	int		i;

	if (b->size == 0)
		return (0);
	max = find_max_node(b);
	if (rank > max->rank || rank < find_min_node(b)->rank)
		return (get_position(b, max));
	cur = b->top;
	i = 0;
	while (i < b->size)
	{
		if (cur->rank > rank && cur->next->rank < rank)
			return ((i + 1) % b->size);
		cur = cur->next;
		i++;
	}
	return (get_position(b, max));
}

int	target_pos_in_a(int rank, t_stack *a)
{
	t_node	*cur;
	t_node	*min;
	int		i;

	if (a->size == 0)
		return (0);
	min = find_min_node(a);
	if (rank < min->rank || rank > find_max_node(a)->rank)
		return (get_position(a, min));
	cur = a->top;
	i = 0;
	while (i < a->size)
	{
		if (cur->rank < rank && cur->next->rank > rank)
			return ((i + 1) % a->size);
		cur = cur->next;
		i++;
	}
	return (get_position(a, min));
}
