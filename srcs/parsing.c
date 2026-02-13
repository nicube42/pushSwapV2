/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndiamant <ndiamant@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 10:00:00 by ndiamant          #+#    #+#             */
/*   Updated: 2025/02/07 10:00:00 by ndiamant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_valid_int(const char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	has_duplicates(int *arr, int n)
{
	int	i;
	int	j;

	i = 0;
	while (i < n)
	{
		j = i + 1;
		while (j < n)
		{
			if (arr[i] == arr[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

static int	count_words(char **split)
{
	int	n;

	n = 0;
	while (split[n])
		n++;
	return (n);
}

static int	*parse_single_arg(char *arg, int *n)
{
	char	**split;
	int		*arr;
	int		i;
	long	val;

	split = ft_split(arg, ' ');
	if (!split || !split[0])
		free_parse_err(split, NULL);
	*n = count_words(split);
	arr = malloc(sizeof(int) * (*n));
	if (!arr)
		free_parse_err(split, NULL);
	i = -1;
	while (++i < *n)
	{
		if (!is_valid_int(split[i]))
			free_parse_err(split, arr);
		val = ft_atol(split[i]);
		if (val > INT_MAX || val < INT_MIN)
			free_parse_err(split, arr);
		arr[i] = (int)val;
	}
	free_split(split);
	return (arr);
}

int	*parse_args(int argc, char **argv, int *n)
{
	int		*arr;
	int		i;
	long	val;

	if (argc == 2)
		arr = parse_single_arg(argv[1], n);
	else
	{
		*n = argc - 1;
		arr = malloc(sizeof(int) * (*n));
		if (!arr)
			error_exit();
		i = -1;
		while (++i < *n)
		{
			val = ft_atol(argv[i + 1]);
			if (!is_valid_int(argv[i + 1])
				|| val > INT_MAX || val < INT_MIN)
				free_parse_err(NULL, arr);
			arr[i] = (int)val;
		}
	}
	if (has_duplicates(arr, *n))
		free_parse_err(NULL, arr);
	return (arr);
}
