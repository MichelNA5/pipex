*This project has been created as part of the 42 curriculum by mnaouss.*

# pipex

## Description

`pipex` recreates the behavior of a simple shell pipeline.

The program opens files, creates a pipe, forks child processes, redirects standard input and output with `dup2`, and executes commands with `execve`.

Its main goal is to understand Unix processes, pipes, file descriptors, and command execution.

## Instructions

Compile the project:

```sh
make
```

Run it with:

```sh
./pipex infile "cmd1" "cmd2" outfile
```

This behaves similarly to:

```sh
< infile cmd1 | cmd2 > outfile
```

## Resources

- `pipe`, `fork`, `dup2`, and `execve` manual pages
- Unix process and file-descriptor concepts

### AI Usage

AI was used as a learning assistant to clarify concepts and help prepare documentation. The implementation was written and reviewed manually.