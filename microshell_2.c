/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   microshell_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erpascua <erpascua@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 10:45:33 by erpascua          #+#    #+#             */
/*   Updated: 2025/11/07 15:29:08 by erpascua         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

void	ft_puterr(char *s)
{
	while (*s)
		write(2, s++, 1);
}

int	ft_cd(int i, char *dir)
{
	if (i != 2)
		return (ft_puterr("error: cd: bad arguments\n"), 1);
	if (chdir(dir) == -1)
		return (ft_puterr("error: cd: cannot change directory to "), ft_puterr(dir), ft_puterr("\n"), 1);
	return (0);
}

void	ft_pipe(int has_pipe, int *fd, int end)
{
	if (has_pipe && (dup2(fd[end], end) == -1 && close(fd[0]) == -1 && close(fd[1]) == -1))
		return (ft_puterr("error: fatal") ,exit(1))
}

int	exec(int i, char **av, char **ac, int has_pipe)
{
	int	pid;
	int	fd[2];
	int status;
	char *cmd;

	cmd = av[0];
	if (!has_pipe && !strcmp(cmd, "cd"))
		return (ft_cd(i, av[1]));
	if ((has_pipe && pipe(fd)) || (pid = fork()) == -1)
		(ft_puterr("error: fatal\n"), exit(1));
	waitpid(pid, &status, 0);
	ft_pipe(has_pipe, fd, 0);
	return (WIFEXITED(status), WEXITSTATUS(status));
}

void	main(int ac, char **av, char **env)
{
	(void)ac;
}
