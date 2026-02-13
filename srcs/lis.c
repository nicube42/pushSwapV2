/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	fill_ranks(int *ranks, t_stack *a)
{
	t_node	*cur;
	int		i;

	cur = a->top;
	i = -1;
	while (++i < a->size)
	{
		ranks[i] = cur->rank;
		cur = cur->next;
	}
}

static void	alloc_arrays(int **arr, int n)
{
	arr[0] = malloc(sizeof(int) * n);
	arr[1] = malloc(sizeof(int) * n);
	arr[2] = malloc(sizeof(int) * n);
	if (!arr[0] || !arr[1] || !arr[2])
		error_exit();
}

static void	mark_lis(t_stack *a, int *parent, int end_k, int off)
{
	int		*is_lis;
	int		k;
	t_node	*cur;
	int		i;

	is_lis = ft_calloc(a->size, sizeof(int));
	if (!is_lis)
		error_exit();
	k = end_k;
	while (k != -1)
	{
		is_lis[(off + k) % a->size] = 1;
		k = parent[k];
	}
	cur = a->top;
	i = -1;
	while (++i < a->size)
	{
		cur->in_lis = is_lis[i];
		cur = cur->next;
	}
	free(is_lis);
}

void	compute_lis(t_stack *a)
{
	int	*ranks;
	int	*arr[3];
	int	info[2];
	int	i;

	if (!a || a->size <= 1)
		return ;
	ranks = malloc(sizeof(int) * a->size);
	if (!ranks)
		error_exit();
	fill_ranks(ranks, a);
	info[0] = get_best_offset(ranks, a->size);
	alloc_arrays(arr, a->size);
	i = -1;
	while (++i < a->size)
		arr[0][i] = ranks[(info[0] + i) % a->size];
	info[1] = find_lis_len(arr[0], a->size, arr[1], arr[2]);
	mark_lis(a, arr[1], arr[2][info[1] - 1], info[0]);
	free(ranks);
	free(arr[0]);
	free(arr[1]);
	free(arr[2]);
}
