/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cost.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	try_better(t_cost *best, int ra, int rb, int total)
{
	if (total < best->total)
	{
		best->total = total;
		best->ra = ra;
		best->rb = rb;
	}
}

static int	ft_max(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

static t_cost	compute_cost(int pa, int pb, int sa, int sb)
{
	t_cost	best;
	int		da;
	int		db;

	da = sa - pa;
	db = sb - pb;
	best.total = INT_MAX;
	best.ra = 0;
	best.rb = 0;
	try_better(&best, pa, pb, ft_max(pa, pb));
	try_better(&best, -da, -db, ft_max(da, db));
	try_better(&best, pa, -db, pa + db);
	try_better(&best, -da, pb, da + pb);
	return (best);
}

t_cost	find_cheapest_to_b(t_stack *a, t_stack *b, int max_rank)
{
	t_node	*cur;
	t_cost	best;
	t_cost	tmp;
	int		i;

	best.total = INT_MAX;
	cur = a->top;
	i = 0;
	while (i < a->size)
	{
		if (!cur->in_lis && (max_rank == -1 || cur->rank < max_rank))
		{
			tmp = compute_cost(i,
					target_pos_in_b(cur->rank, b), a->size, b->size);
			if (tmp.total < best.total)
				best = tmp;
		}
		cur = cur->next;
		i++;
	}
	return (best);
}

t_cost	find_cheapest_to_a(t_stack *a, t_stack *b)
{
	t_node	*cur;
	t_cost	best;
	t_cost	tmp;
	int		i;

	best.total = INT_MAX;
	cur = b->top;
	i = 0;
	while (i < b->size)
	{
		tmp = compute_cost(target_pos_in_a(cur->rank, a),
				i, a->size, b->size);
		if (tmp.total < best.total)
			best = tmp;
		cur = cur->next;
		i++;
	}
	return (best);
}
