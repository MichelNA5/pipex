/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   children.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnaouss <mnaouss@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 12:10:32 by mnaouss           #+#    #+#             */
/*   Updated: 2025/09/22 16:31:34 by mnaouss          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	open_infile(const char *path, int *fd)
{
	int		infile;

	infile = open(path, O_RDONLY);
	if (infile < 0)
	{
		perror("file error");
		close(fd[0]);
		close(fd[1]);
		exit(1);
	}
	return (infile);
}

static int	open_outfile(const char *path)
{
	int		outfile;

	outfile = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile < 0)
		exit_error("file error", NULL, 1);
	return (outfile);
}

static void	exec_command(char *arg, char **envp)
{
	char	**cmd;
	char	*path;

	cmd = ft_split(arg, ' ');
	if (!cmd || !cmd[0] || cmd[0][0] == '\0')
		exit_error("Command not found", cmd, 127);
	path = get_cmd_path(cmd[0], envp);
	if (!path)
		exit_error("Command not found", cmd, 127);
	execve(path, cmd, envp);
	free(path);
	exit_error("execve", cmd, 126);
}

void	child1(char **argv, char **envp, int *fd)
{
	int		infile;

	infile = open_infile(argv[1], fd);
	dup2(infile, 0);
	close(infile);
	dup2(fd[1], 1);
	close(fd[0]);
	close(fd[1]);
	exec_command(argv[2], envp);
}

void	child2(char **argv, char **envp, int *fd)
{
	int		outfile;

	dup2(fd[0], 0);
	close(fd[1]);
	close(fd[0]);
	outfile = open_outfile(argv[4]);
	dup2(outfile, 1);
	close(outfile);
	exec_command(argv[3], envp);
}
