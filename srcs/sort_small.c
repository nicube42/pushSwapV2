/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_two(t_stack *a)
{
	if (a->top->rank > a->top->next->rank)
		sa(a);
}

static void	sort_three(t_stack *a)
{
	int	f;
	int	s;
	int	t;

	f = a->top->rank;
	s = a->top->next->rank;
	t = a->top->next->next->rank;
	if (f > s && s < t && f < t)
		sa(a);
	else if (f > s && s > t)
	{
		sa(a);
		rra(a);
	}
	else if (f > s && s < t && f > t)
		ra(a);
	else if (f < s && s > t && f < t)
	{
		sa(a);
		ra(a);
	}
	else if (f < s && s > t && f > t)
		rra(a);
}

static void	push_min_to_b(t_stack *a, t_stack *b)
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
	pb(a, b);
}

static void	sort_four_five(t_stack *a, t_stack *b)
{
	int	pushes;

	pushes = a->size - 3;
	while (pushes > 0)
	{
		push_min_to_b(a, b);
		pushes--;
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}

void	sort_small(t_stack *a, t_stack *b)
{
	if (a->size == 2)
		sort_two(a);
	else if (a->size == 3)
		sort_three(a);
	else
		sort_four_five(a, b);
}
