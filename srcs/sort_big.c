/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_big.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_non_lis_to_b(t_stack *a, t_stack *b)
{
	t_cost	cost;
	t_node	*cur;
	int		rem;
	int		lim;

	rem = 0;
	cur = a->top;
	lim = -1;
	while (++lim < a->size)
	{
		if (!cur->in_lis)
			rem++;
		cur = cur->next;
	}
	while (rem > 0)
	{
		cost = find_cheapest_to_b(a, b, -1);
		exec_move_to_b(a, b, cost);
		rem--;
	}
}

static void	rotate_a_to_pos(t_stack *a, int pos)
{
	int	rev;

	if (pos == 0)
		return ;
	rev = a->size - pos;
	if (pos <= rev)
	{
		while (pos-- > 0)
			ra(a);
	}
	else
	{
		while (rev-- > 0)
			rra(a);
	}
}

static void	push_b_to_a_sorted(t_stack *a, t_stack *b)
{
	t_node	*max;
	int		pos;

	max = find_max_node(b);
	pos = get_position(b, max);
	if (pos <= b->size / 2)
	{
		while (b->top != max)
			rb(b);
	}
	else
	{
		while (b->top != max)
			rrb(b);
	}
	while (b->size > 0)
	{
		rotate_a_to_pos(a, target_pos_in_a(b->top->rank, a));
		pa(a, b);
	}
}

static void	final_rotation(t_stack *a)
{
	t_node	*min;
	int		pos;

	min = find_min_node(a);
	pos = get_position(a, min);
	if (pos <= a->size / 2)
	{
		while (a->top != min)
			ra(a);
	}
	else
	{
		while (a->top != min)
			rra(a);
	}
}

void	sort_big(t_stack *a, t_stack *b)
{
	compute_lis(a);
	push_non_lis_to_b(a, b);
	push_b_to_a_sorted(a, b);
	final_rotation(a);
}
