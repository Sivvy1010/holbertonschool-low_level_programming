# Crash Report: `crash_example`

**Valgrind Output**
```Run Valgrind on crash_example.
$ valgrind --track-origins=yes --leak-check=full ./crash_example
==15339== Memcheck, a memory error detector
==15339== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==15339== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==15339== Command: ./crash_example
==15339== 
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
==15339== Invalid write of size 4
==15339==    at 0x400128A: main (crash_example.c:32)
==15339==  Address 0x0 is not stack'd, malloc'd or (recently) free'd
==15339== 
==15339== 
==15339== Process terminating with default action of signal 11 (SIGSEGV)
==15339==  Access not within mapped region at address 0x0
==15339==    at 0x400128A: main (crash_example.c:32)
==15339==  If you believe this happened as a result of a stack
==15339==  overflow in your program's main thread (unlikely but
==15339==  possible), you can try to increase the size of the
==15339==  main thread stack using the --main-stacksize= flag.
==15339==  The main thread stack size used in this run was 8388608.
==15339== 
==15339== HEAP SUMMARY:
==15339==     in use at exit: 1,024 bytes in 1 blocks
==15339==   total heap usage: 1 allocs, 0 frees, 1,024 bytes allocated
==15339== 
==15339== LEAK SUMMARY:
==15339==    definitely lost: 0 bytes in 0 blocks
==15339==    indirectly lost: 0 bytes in 0 blocks
==15339==      possibly lost: 0 bytes in 0 blocks
==15339==    still reachable: 1,024 bytes in 1 blocks
==15339==         suppressed: 0 bytes in 0 blocks
==15339== Reachable blocks (those to which a pointer was found) are not shown.
==15339== To see them, rerun with: --leak-check=full --show-leak-kinds=all
==15339== 
==15339== For lists of detected and suppressed errors, rerun with: -s
==15339== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
Segmentation fault         (core dumped) valgrind --track-origins=yes --leak-check=full ./crash_example
```
## What happened

When I ran the program, it ended with a segmentation fault. Valgrind reported an invalid 4-byte write at `crash_example.c:32`, to address `0x0`.

In `main`, `n` is set to `0`, then passed to `allocate_numbers`. That function checks whether `n` is zero or less. Because it is, the function returns `NULL` without allocating an array. The returned value is stored in `nums`, so `nums` is still `NULL`. The next line tries to run `nums[0] = 42;`. This tries to write the value `42` to the location that `nums` points to—but `nums` does not point to a valid location.
That is why Valgrind reports a write to address `0x0`, and why the program stops at that line.

## What kind of memory problem it is

This is a null-pointer write. The variable `nums` is local to `main`, but the problem is not that the program is writing to the variable on the stack. It is trying to write to the address stored inside `nums`, which is null. 
The program never gets an array from the heap in this run, because `allocate_numbers` returns before calling `malloc`. Trying to use a null pointer this way is undefined behavior in C. The segmentation fault is what happened when the program made that invalid write.

## What Valgrind reported

- An invalid write of 4 bytes at line 32, to address `0x0`.
- The program then stopped with signal 11 (`SIGSEGV`).
- Valgrind reported 1,024 bytes as “still reachable” at exit, but no bytes as definitely, indirectly, or possibly lost.

The “still reachable” memory does not show that `allocate_numbers` leaked an array. For `n == 0`, that function does not allocate one. The output does not say where the 1,024-byte block came from, so I cannot identify its source from this run alone.

## Checking AI explanations

The explanation that the crash comes from writing through a null pointer is supported by both the code and Valgrind’s output. The code shows how `nums` becomes null, and Valgrind identifies the invalid write at the line that uses `nums[0]`.

A stack-overflow explanation does not fit this example: Valgrind reports a write to address `0x0`, and the code does not use recursion or a large stack allocation. A use-after-free explanation also does not fit, because `nums` is not freed before the write. The main issue is that the program uses `nums` even though it is null.

## Possible fix

Before using `nums`, check whether `allocate_numbers` returned `NULL` and handle that case. The program could also use a positive value for `n` if it needs an array. Since `allocate_numbers` returns `NULL` when `n` is zero, `main` must not assume that it received an array.

