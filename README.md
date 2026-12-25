# delta-demo

A small C program for practicing Git and GitHub.

## Build and run

Use a terminal on Linux or macOS with a C compiler such as GCC or Clang
available as `cc`. From the directory containing `hello.c`, run

```sh
cc -std=c11 -Wall -Wextra hello.c -o hello
./hello
```

The first command compiles `hello.c` into an executable named `hello`.
The second runs it and prints `hello world` without a trailing newline,
so your shell prompt may appear on the same line.

After editing `hello.c`, run both commands again. Running `./hello` alone
will still use the previous build.
