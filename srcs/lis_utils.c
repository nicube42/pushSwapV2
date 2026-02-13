/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	binary_search(int *tails, int len, int val)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = len;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (tails[mid] < val)
			lo = mid + 1;
		else
			hi = mid;
	}
	return (lo);
}

int	find_lis_len(int *ranks, int n, int *parent, int *tails_idx)
{
	int	*tails;
	int	len;
	int	pos;
	int	i;

	tails = malloc(sizeof(int) * n);
	if (!tails)
		error_exit();
	len = 0;
	i = -1;
	while (++i < n)
	{
		pos = binary_search(tails, len, ranks[i]);
		tails[pos] = ranks[i];
		tails_idx[pos] = i;
		if (pos > 0)
			parent[i] = tails_idx[pos - 1];
		else
			parent[i] = -1;
		if (pos == len)
			len++;
	}
	free(tails);
	return (len);
}

static void	fill_rotated(int *dst, int *src, int off, int n)
{
	int	i;

	i = -1;
	while (++i < n)
		dst[i] = src[(off + i) % n];
}

static void	free_three(int *p1, int *p2, int *p3)
{
	free(p1);
	free(p2);
	free(p3);
}

int	get_best_offset(int *ranks, int n)
{
	int	best[2];
	int	off;
	int	len;
	int	*tmp;
	int	*dum[2];

	ft_bzero(best, sizeof(int) * 2);
	tmp = malloc(sizeof(int) * n);
	dum[0] = malloc(sizeof(int) * n);
	dum[1] = malloc(sizeof(int) * n);
	if (!tmp || !dum[0] || !dum[1])
		error_exit();
	off = -1;
	while (++off < n)
	{
		fill_rotated(tmp, ranks, off, n);
		len = find_lis_len(tmp, n, dum[0], dum[1]);
		if (len > best[0])
		{
			best[0] = len;
			best[1] = off;
		}
	}
	free_three(tmp, dum[0], dum[1]);
	return (best[1]);
}
