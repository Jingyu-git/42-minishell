*This project has been created as part of the 42 curriculum by jingywu and qijin.*
# minishell

## Description
The goal of this project is to understand how a shell works by implementing lexical analysis, parsing, environment variable expansion, process creation, pipes, redirections, and built-in commands.

This project reproduces the behavior of a real shell for the supported features while deepening the understanding of operating systems, file descriptors, signals, and process management.

## Features

### Interactive Shell

* Interactive prompt powered by the GNU Readline library

* Command history support

* Signal handling compatible with Bash (`Ctrl-C`, `Ctrl-D`, `Ctrl-\`)

### Parsing

* Tokenization of user input

* Quote handling (`'` and `"`)

* Environment variable expansion (`$VAR`)

* Exit status expansion (`$?`)

### Execution

* Execution of external programs using `$PATH`
* Support for absolute and relative executable paths
* Multiple command pipelines (`|`)
* Input and output redirections
	* `<`
	* `>`
	* `>>`
	* `<<` (Heredoc)

### Built-in Commands

* `echo` (`-n`)
* `cd`
* `wd`
* `export`
* `unset`
* `env`
* `exit`

## Instructions

### Compilation

Compile the project with:

```bash
make
```

Launch the shell with:

```bash
./minishell
```

Example:

```bash
minishell$ ls -la | grep minishell
minishell$ export MY_VAR=42
minishell$ echo "$MY_VAR"
42
minishell$ cat file.txt | wc -l
minishell$ exit
```

## Project Overview

The shell is organized into several logical components:

* **Lexer** – Converts the input string into tokens.
* **Parser** – Builds executable command structures.
* **Expander** – Handles environment variable expansion.
* **Executor** – Executes built-in commands and external programs.
* **Redirection Manager** – Configures input/output redirections.
* **Pipeline Handler** – Connects multiple commands using pipes.
* **Signal Handler** – Manages interactive and child-process signals.

## Resources

The following references were used throughout the project:

* The Linux Programming Interface — Michael Kerrisk
* GNU Bash Reference Manual
* GNU Readline Documentation
POSIX.1-2017 Standard
* Linux `man` pages (`fork`, `execve`, `pipe`, `dup2`, `waitpid`, `signal`, `readline`, etc.)

## AI Usage

Artificial Intelligence tools were used as learning and documentation assistants during the development of this project.

AI was mainly used to:

* clarify Unix and POSIX concepts;
* discuss parser and execution design ideas;
* identify potential edge cases for shell behavior;

All implementation decisions were made manually. Any information obtained from AI was verified against official documentation, including Linux man pages, the POSIX standard, and the Bash Reference Manual before being incorporated into the project.
