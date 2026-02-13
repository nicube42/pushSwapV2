/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	error_exit(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

void	free_stack(t_stack *stack)
{
	t_node	*cur;
	t_node	*next;
	int		i;

	if (!stack)
		return ;
	if (stack->top)
	{
		cur = stack->top;
		i = 0;
		while (i < stack->size)
		{
			next = cur->next;
			free(cur);
			cur = next;
			i++;
		}
	}
	free(stack);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	free_parse_err(char **split, int *arr)
{
	free_split(split);
	free(arr);
	error_exit();
}
