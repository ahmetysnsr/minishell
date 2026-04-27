/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ryildiri <ryildiri@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 18:35:22 by ryildiri          #+#    #+#             */
/*   Updated: 2026/04/27 10:23:00 by ryildiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	export_set(t_env **env, char *key, char *eq)
{
	char	*dup_key;
	char	*dup_value;

	dup_key = gc_strdup(key, GC_PERM);
	if (eq)
		dup_value = gc_strdup(eq + 1, GC_PERM);
	else
		dup_value = NULL;
	env_set_value(env, dup_key, dup_value);
}

static int	process_export_arg(t_env **env, char *arg)
{
	char	*equal;
	char	*key;

	equal = ft_strchr(arg, '=');
	if (equal)
		key = gc_substr(arg, 0, equal - arg, GC_TEMP);
	else
		key = arg;
	if (!is_valid(key))
	{
		perror_and_sstatus("export", key, ERR_IDENTIFIER, EXIT_FAILURE);
		return (EXIT_FAILURE);
	}
	export_set(env, key, equal);
	return (EXIT_SUCCESS);
}

int	ft_export(t_cmd *cmd, t_env **env)
{
	int	i;
	int	ret;

	if (!cmd || !cmd->value[1])
		return (print_sorted_export(*env));
	i = 1;
	ret = EXIT_SUCCESS;
	while (cmd->value[i])
	{
		if (process_export_arg(env, cmd->value[i]) != EXIT_SUCCESS)
			ret = EXIT_FAILURE;
		i++;
	}
	return (ret);
}
