# Kabuk

A minimal POSIX shell written in C11, built to explore process management, memory ownership, and low-level system calls on Linux.

Kabuk (Turkish for *shell*) is a small, dependency-free shell that parses input, resolves built-ins, and executes external programs using `fork` / `execvp` / `waitpid`. It was written as a study in systems programming fundamentals; careful resource handling, strict compilation, and clean API design, rather than as a full-featured interactive shell.

## Features

- **REPL (Read-Eval-Print Loop) main loop** with line reading, tokenization, dispatch, and execution cleanly separated into distinct stages.
- **Encapsulated state** via an opaque `kabuk_t` handle. Internals are hidden from the public header, and all internal helpers are `static` to the translation unit.
- **External command execution** using `fork()` and `execvp()`, with parent-side `waitpid()` and proper handling of interrupted waits (`EINTR`).
- **Exit status propagation**. Both normal exits (`WIFEXITED`) and signal terminations (`WIFSIGNALED`) are surfaced to the caller.
- **Extensible built-ins** (`cd`, `exit`, `help`) dispatched through a small table of `{name, function pointer}` entries.
- **Dynamic argument buffer** that grows on demand and always NULL terminates the argument vector for `execvp`.
- **Strict build**: compiles with `-Wall -Wextra -Wpedantic` and is developed under AddressSanitizer + UndefinedBehaviorSanitizer.

## Requirements

- Linux (developed and tested on WSL2)
- A C11 compiler (GCC or Clang)
- CMake ≥ 3.15

## Building

```sh
cmake -S . -B build
cmake --build build
```

The `kabuk` binary is produced under `build/src/`.

> Sanitizers (`-fsanitize=address,undefined`) are enabled by default in the top-level `CMakeLists.txt`.

## Usage

```sh
./build/src/kabuk
> ls -la
> cd /tmp
> echo hello
> exit
```

Currently supported built-ins:

| Built-in | Description |
|----------|-------------|
| `cd`     | Change the working directory |
| `exit`   | Leave the shell |
| `help`   | Get help |

## Design Notes

- **Public API vs. internals.** `kabuk.h` exposes only `kabuk_init`, `kabuk_destroy`, and `kabuk_main_loop`. Everything else, line reading, parsing, execution, and built-in dispatch, is `static`, so the translation unit keeps a tight, testable surface.
- **Explicit memory ownership.** Each allocation in `kabuk_init` has a corresponding failure path and is released in `kabuk_destroy`, making the lifecycle of the shell object obvious at a glance.
- **POSIX-first.** `_POSIX_C_SOURCE 200809L` is defined in the header, and the code uses `getline` and `strtok_r` rather than GNU extensions. `CMAKE_C_EXTENSIONS OFF` keeps the build honest.
- **Signal-safe waiting.** The `waitpid` loop retries on `EINTR`, so a signal delivered to the parent doesn't silently drop the child's exit status.

## Future Work

- Input/output redirection (`>`, `<`, `|`).
- Job control (`&`, background processes, `WUNTRACED`).
- Environment variable expansion.

## License

MIT License
