# The Comanche Command (tccsh)

A small interactive shell written in C. It displays the current folder in the prompt and runs external commands like `ls` and `pwd` using your `PATH`.

## Build and run

On macOS with Clang installed, run these commands from the project directory.

```sh
clang -g *.c -o tccsh
./tccsh
```

To rebuild and launch only if compilation succeeds, use

```sh
clang -g *.c -o tccsh && ./tccsh
```

## Built-in commands

| Command | What it does |
| --- | --- |
| `cd <directory>` | Change directories. Use `cd` alone to go home. |
| `help` | Show the help page. |
| `hello` | Print a greeting. |
| `comanche` | Describe what the Comanche shell is |
| `exit` | Exit the shell |
| `history` | Display command history |
| `time` | Display the current date and time |

## Try it

Enter these commands one at a time at the tccsh prompt.

```sh
pwd
ls
cd ..
pwd
exit
```

The shell splits arguments on spaces. Quoted paths, pipes, and redirection are currently unsupported.
