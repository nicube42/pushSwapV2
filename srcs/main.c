/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	dispatch_sort(t_stack *a, t_stack *b)
{
	if (a->size <= 5)
		sort_small(a, b);
	else if (a->size > 100)
		sort_butterfly(a, b, 40);
	else
		sort_big(a, b);
}

int	main(int argc, char **argv)
{
	int		*arr;
	int		n;
	t_stack	*a;
	t_stack	*b;

	if (argc < 2)
		return (0);
	arr = parse_args(argc, argv, &n);
	a = init_stack(arr, n);
	free(arr);
	b = stack_new();
	if (is_sorted(a) || a->size <= 1)
	{
		free_stack(a);
		free_stack(b);
		return (0);
	}
	dispatch_sort(a, b);
	free_stack(a);
	free_stack(b);
	return (0);
}
