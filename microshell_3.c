#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void	ft_err(char *s)
{
	while (*s)
		write(1, s++, 1);
}

int	ft_cd(int ac, char *dir)
{
	if (ac != 2)
		return (ft_err("error: cd: bad arguments\n"), 1);
	if (chdir(dir) == -1)
		return (ft_err("error: cd: cannot change directory to "), ft_err(dir),
			ft_err("\n"), 1);
	return (0);
}

void	ft_pipe(int has_pipe, int *fd, int end)
{
	if (has_pipe && (dup2(fd[end], end) == -1 || close(fd[0]) == -1
			|| close(fd[1]) == -1))
		return (ft_err("error: fatal"), exit(1));
}

int	exec(int ac, char **av, char **env, int has_pipe)
{
	int		status;
	int		fd[2];
	int		pid;
	char	*cmd;

	cmd = av[0];
	if (!has_pipe && !strcmp(cmd, "cd"))
		return (ft_cd(ac, av[1]));
	if (has_pipe && pipe(fd) == -1)
		(ft_err("error: fatal"), exit(1));
	if ((pid = fork()) == -1)
		(ft_err("error: fatal"), exit(1));
	if (pid == 0)
	{
		av[ac] = 0;
		ft_pipe(has_pipe, fd, 1);
		if (!strcmp(cmd, "cd"))
			exit(ft_cd(ac, av[1]));
		if (execve(cmd, av, env))
			return (ft_err("error: cannot execute "), ft_err(cmd), ft_err("\n"),
				1);
	}
	waitpid(pid, &status, 0);
	ft_pipe(has_pipe, fd, 0);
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
