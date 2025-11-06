/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   microshell_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ep <ep@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 04:07:40 by ep                #+#    #+#             */
/*   Updated: 2025/11/06 05:57:41 by ep               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void	ft_putstr(char *s)
{
	while (*s)
		write(2, s++, 1);
}

int	is_valid_cd(int ac, char *dir)
{
	if (ac != 2)
		return (ft_putstr("error: cd: bad arguments"), 1);
	if (chdir(dir) == -1)
		return (ft_putstr("error: cd: cannot change directory to "),
			ft_putstr(dir), ft_putstr("\n"), 1);
	return (0);
}

void	set_pipe(int has_pipe, int *fd, int end)
{
	if (has_pipe && (dup2(fd[end], end) == -1 || close(fd[0]) == -1
			|| close(fd[1]) == -1))
		(ft_putstr("error: fatal\n"), exit(1));
}

int	exec(int ac, char **av, char **env, int has_pipe)
{
	int		fd[2];
	int		status;
	int		pid;
	char	*cmd;

	cmd = av[0];
	if (!has_pipe && !strcmp(*av, "cd"))
		return (is_valid_cd(ac, av[1]));
	if ((has_pipe && pipe(fd) == -1) || (pid = fork()) == -1)
		(ft_putstr("error: fatal\n"), exit(1));
	if (pid == 0)
	{
		av[ac] = 0;
		set_pipe(has_pipe, fd, 1);
		if (!strcmp(*av, "cd"))
			exit(is_valid_cd(ac, av[1]));
		if (execve(cmd, av, env) == -1)
			(ft_putstr("error: cannot execute "), ft_putstr(cmd),
				ft_putstr("\n"), exit(1));
	}
	waitpid(pid, &status, 0);
	set_pipe(has_pipe, fd, 0);
	return (WIFEXITED(status) && WEXITSTATUS(status));
}

int	main(int ac, char **av, char **env)
{
	int	status;
	int	i;

	status = 0;
	i = 0;
	(void)ac;
	while (av[i])
	{
		av += i + 1;
		i = 0;
		while (av[i] && strcmp(av[i], "|") && strcmp(av[i], ";"))
			i++;
		if (i)
			status = exec(i, av, env, av[i] && !strcmp(av[i], "|"));
	}
	return (status);
}
