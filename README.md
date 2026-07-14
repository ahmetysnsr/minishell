# minishell

`minishell` is a Unix shell implementation written in C as part of the 42 curriculum. It recreates the core behavior of a command-line shell: parsing user input, expanding variables, handling redirections, executing commands, and managing built-ins.

## Overview

The project is organized as a pipeline:

1. Read user input with `readline`
2. Tokenize the line in the lexer
3. Expand variables and remove quotes
4. Parse tokens into commands and redirections
5. Execute built-ins or external commands
6. Handle signals and cleanup safely

The codebase also uses a custom garbage-collector-like allocator layer to simplify cleanup across parsing and execution stages.

## Implemented features

- interactive prompt with history
- environment variable expansion
- single and double quote handling
- pipes
- input and output redirections
- append redirection
- heredoc support
- built-in commands
- signal handling for interactive use
- PATH resolution for external commands

## Built-ins

| Built-in | Description |
|---|---|
| `echo` | Prints arguments |
| `cd` | Changes directory |
| `pwd` | Prints the current directory |
| `export` | Adds or updates environment variables |
| `unset` | Removes environment variables |
| `env` | Prints the environment |
| `exit` | Exits the shell |

## Project structure

```text
minishell/
├── inc/
├── lib/
├── src/
│   ├── core/
│   ├── lexer/
│   ├── expander/
│   ├── parser/
│   ├── executer/
│   ├── builtins/
│   └── utils/
└── Makefile
```

The main stages are split as follows:

- `lexer/` turns raw input into tokens
- `expander/` processes `$VAR` and quote rules
- `parser/` builds command and redirection structures
- `executer/` launches pipelines and external commands
- `builtins/` contains shell built-in implementations
- `utils/` contains environment management, signals, cleanup, and status helpers

## Build

```bash
make
```

Common targets:

```bash
make clean
make fclean
make re
```

The project links against `readline`.

## Run

```bash
./minishell
```

Example session:

```bash
minishell$ echo hello | wc -c
minishell$ export NAME=asari
minishell$ echo "$NAME"
minishell$ cat input.txt > out.txt
```

## Signal handling

The shell includes dedicated signal setup for:

- the main interactive prompt
- child processes
- heredoc input

That keeps the shell responsive to `Ctrl+C`, `Ctrl+D`, and other terminal interrupts.

## Memory management

The project uses a custom collector layer to track temporary and persistent allocations. That makes it easier to free parser and execution artifacts without leaking memory across complex command chains.

## Notes

- Commands are resolved through `PATH` or by absolute/relative path.
- Redirections are handled separately from command execution.
- The codebase follows a modular layout so the lexer, parser, and executor can evolve independently.
- The implementation is intended for Linux or macOS environments with `readline` installed.
