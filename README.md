# just_a_shell

A custom shell implementation written in C.

## Features

- Command execution with PATH resolution
- Built-in commands: `cd`, `echo`, `env`, `exit`, `export`, `pwd`, `unset`
- Pipe support
- Redirection operators (`>`, `>>`, `<`)
- Heredoc support
- Environment variable expansion
- Signal handling (Ctrl+C, Ctrl+D)

## Building

```bash
make          # build
make clean    # clean objects
make fclean   # clean everything
make re       # rebuild from scratch
```

## Running

```bash
./minishell           # run directly
make run             # build and run
make leak            # run with valgrind memory check
```

## Authors

- [arabeman](https://github.com/arabeman)
- [nrabarij](https://github.com/nrabarij)