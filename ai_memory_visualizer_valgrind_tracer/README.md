# AI Memory Visualizer + Valgrind Tracer

## C Memory Analysis Project
This project explores how C programs use stack and heap memory, how pointer aliasing works, and how memory misuse can lead to leaks, invalid accesses, or crashes. 
The goal is not just to observe a program’s behavior, but to explain the memory states and lifetimes that cause it.

## Learning objectives
By completing the analyses, you should be able to:

- Identify stack frames, local variables, and their lifetimes.
- Identify heap allocations and explain who is responsible for freeing them.
- Track when multiple pointers refer to the same object.
- Distinguish memory leaks, invalid reads or writes, and use-after-free errors.
- Connect a diagnostic or crash to the relevant code and memory state.
- Review AI-generated explanations critically and correct inaccuracies.

# C Memory Analysis Project

This project explores how C programs use stack and heap memory, how pointer aliasing works, and how memory misuse can lead to leaks, invalid accesses, or crashes. The goal is not just to observe a program’s behavior, but to explain the memory states and lifetimes that cause it.

## Learning objectives

By completing the analyses, you should be able to:

- Identify stack frames, local variables, and their lifetimes.
- Identify heap allocations and explain who is responsible for freeing them.
- Track when multiple pointers refer to the same object.
- Distinguish memory leaks, invalid reads or writes, and use-after-free errors.
- Connect a diagnostic or crash to the relevant code and memory state.
- Review AI-generated explanations critically and correct inaccuracies.

## Build and run

From the `programs/` directory, use the provided Makefile to build the examples:

```sh
cd programs
make
```

The Makefile uses `-Wall -Wextra -Werror -pedantic -std=gnu89 -g`. Check the Makefile for the available targets and the names of the resulting executables.

Run each example normally before using Valgrind. Record the program’s observable behavior and identify key points where memory changes, such as function calls and returns, allocations, frees, and pointer assignments.

To inspect a program with Valgrind, run the corresponding executable with an appropriate command, for example:

```sh
valgrind --leak-check=full --track-origins=yes ./<executable>
```

Replace `<executable>` with the actual executable name shown in the Makefile.A Valgrind report is evidence to interpret, not a substitute for tracing the code.

