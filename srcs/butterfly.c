/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   butterfly.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	butterfly_phase_1(t_stack *a, t_stack *b, int chunk_size)
{
	int	counter;

	counter = 0;
	while (a->size > 0)
	{
		if (a->top->rank <= counter)
		{
			pb(a, b);
			rb(b);
			counter++;
		}
		else if (a->top->rank <= counter + chunk_size)
		{
			pb(a, b);
			counter++;
		}
		else
			ra(a);
	}
}

static void	butterfly_phase_2(t_stack *a, t_stack *b, int n)
{
	int	next;
	int	ret;

	next = n - 1;
	while (b->size > 0 || next >= 0)
	{
		if (a->size > 0 && a->top->prev->rank == next)
		{
			rra(a);
			next--;
			continue ;
		}
		ret = bf_handle_push(a, b, next);
		if (ret == 1)
			next--;
		else if (ret == 0)
			break ;
	}
}

void	sort_butterfly(t_stack *a, t_stack *b, int chunk_size)
{
	int	n;

	n = a->size;
	butterfly_phase_1(a, b, chunk_size);
	butterfly_phase_2(a, b, n);
}
