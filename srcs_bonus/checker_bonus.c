/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

void	silent_swap(t_stack *stack);
void	silent_push(t_stack *dst, t_stack *src);
void	silent_rotate(t_stack *stack);
void	silent_rev_rotate(t_stack *stack);

static int	exec_double_op(char *line, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(line, "ss\n", 3))
	{
		silent_swap(a);
		silent_swap(b);
	}
	else if (!ft_strncmp(line, "rr\n", 3))
	{
		silent_rotate(a);
		silent_rotate(b);
	}
	else if (!ft_strncmp(line, "rrr\n", 4))
	{
		silent_rev_rotate(a);
		silent_rev_rotate(b);
	}
	else
		return (0);
	return (1);
}

static int	exec_op(char *line, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(line, "sa\n", 3))
		silent_swap(a);
	else if (!ft_strncmp(line, "sb\n", 3))
		silent_swap(b);
	else if (!ft_strncmp(line, "pa\n", 3))
		silent_push(a, b);
	else if (!ft_strncmp(line, "pb\n", 3))
		silent_push(b, a);
	else if (!ft_strncmp(line, "ra\n", 3))
		silent_rotate(a);
	else if (!ft_strncmp(line, "rb\n", 3))
		silent_rotate(b);
	else if (!ft_strncmp(line, "rra\n", 4))
		silent_rev_rotate(a);
	else if (!ft_strncmp(line, "rrb\n", 4))
		silent_rev_rotate(b);
	else if (!exec_double_op(line, a, b))
		return (0);
	return (1);
}

static void	read_and_exec(t_stack *a, t_stack *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!exec_op(line, a, b))
		{
			free(line);
			free_stack(a);
			free_stack(b);
			error_exit();
		}
		free(line);
		line = get_next_line(0);
	}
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
	read_and_exec(a, b);
	if (is_sorted(a) && b->size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(a);
	free_stack(b);
	return (0);
}
