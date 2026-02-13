/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	exec_both_up(t_stack *a, t_stack *b, t_cost c)
{
	while (c.ra > 0 && c.rb > 0)
	{
		rr(a, b);
		c.ra--;
		c.rb--;
	}
	while (c.ra > 0)
	{
		ra(a);
		c.ra--;
	}
	while (c.rb > 0)
	{
		rb(b);
		c.rb--;
	}
}

static void	exec_both_down(t_stack *a, t_stack *b, t_cost c)
{
	int	abs_a;
	int	abs_b;

	abs_a = -c.ra;
	abs_b = -c.rb;
	while (abs_a > 0 && abs_b > 0)
	{
		rrr(a, b);
		abs_a--;
		abs_b--;
	}
	while (abs_a > 0)
	{
		rra(a);
		abs_a--;
	}
	while (abs_b > 0)
	{
		rrb(b);
		abs_b--;
	}
}

static void	exec_mixed(t_stack *a, t_stack *b, t_cost c)
{
	int	abs_val;

	abs_val = c.ra;
	if (abs_val < 0)
		abs_val = -abs_val;
	while (abs_val-- > 0)
	{
		if (c.ra > 0)
			ra(a);
		else
			rra(a);
	}
	abs_val = c.rb;
	if (abs_val < 0)
		abs_val = -abs_val;
	while (abs_val-- > 0)
	{
		if (c.rb > 0)
			rb(b);
		else
			rrb(b);
	}
}

void	exec_move_to_b(t_stack *a, t_stack *b, t_cost c)
{
	if (c.ra >= 0 && c.rb >= 0)
		exec_both_up(a, b, c);
	else if (c.ra < 0 && c.rb < 0)
		exec_both_down(a, b, c);
	else
		exec_mixed(a, b, c);
	pb(a, b);
}

void	exec_move_to_a(t_stack *a, t_stack *b, t_cost c)
{
	if (c.ra >= 0 && c.rb >= 0)
		exec_both_up(a, b, c);
	else if (c.ra < 0 && c.rb < 0)
		exec_both_down(a, b, c);
	else
		exec_mixed(a, b, c);
	pa(a, b);
}
