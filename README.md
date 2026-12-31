# RSH — Rojan Shell

A lightweight Unix shell written in C, built from scratch
to explore Linux and operating system fundamentals.

## Features

- Buffered input and command tokenization
- Process execution using fork(), execvp() and waitpid()
- Built-in commands: cd and exit
- Function-pointer-based command dispatch
- Custom Linux utilities: mycat and myhead
- Command exit-status and error handling
- Automatic PATH initialization to locate bundled utilities

## Building

Requirements: Linux, GCC, and GNU Make.

From the repository root:

```bash
make
./build/rsh
```

Make builds RSH, mycat, and myhead into the `build/` directory and recompiles only outdated targets. RSH automatically adds its executable directory to PATH so the custom utilities are available regardless of the working directory.

To remove generated build artifacts:

```bash
make clean
```

## Roadmap

- Improved command parsing and quoting
- Input/output redirection
- Pipelines
- Signal handling and job control
- Automated testing

## Contributing

RSH is an educational systems programming project.

Students and developers interested in C, Linux, and operating
systems are welcome to contribute, regardless of experience level.

Bug reports, discussions, code reviews, tests, and new features
are encouraged. For major changes, please open an issue first
so we can discuss the design together.

**Author:** Rojan Mahat

