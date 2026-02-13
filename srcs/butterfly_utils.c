/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   butterfly_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_pos_by_rank(t_stack *s, int rank)
{
	t_node	*cur;
	int		i;

	if (s->size == 0)
		return (-1);
	cur = s->top;
	i = 0;
	while (i < s->size)
	{
		if (cur->rank == rank)
			return (i);
		cur = cur->next;
		i++;
	}
	return (-1);
}

static int	calc_cost(int size, int pos)
{
	if (pos == -1)
		return (999999);
	if (pos <= size / 2)
		return (pos);
	return (size - pos);
}

static void	rotate_b_to_pos(t_stack *b, int pos)
{
	if (pos <= b->size / 2)
	{
		while (pos-- > 0)
			rb(b);
	}
	else
	{
		pos = b->size - pos;
		while (pos-- > 0)
			rrb(b);
	}
}

int	bf_handle_push(t_stack *a, t_stack *b, int next)
{
	int	pos_1;
	int	pos_2;

	pos_1 = get_pos_by_rank(b, next);
	pos_2 = get_pos_by_rank(b, next - 1);
	if (pos_1 != -1 && (pos_2 == -1
			|| calc_cost(b->size, pos_1) <= calc_cost(b->size, pos_2)))
	{
		rotate_b_to_pos(b, pos_1);
		pa(a, b);
		return (1);
	}
	if (pos_2 != -1)
	{
		rotate_b_to_pos(b, pos_2);
		pa(a, b);
		ra(a);
		return (2);
	}
	return (0);
}
