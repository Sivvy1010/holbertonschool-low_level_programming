# Valgrind Analysis

## Method

I ran Valgrind with full leak checking, all leak kinds shown, and origin tracking:

```

valgrind --leak-check=full --show-leak-kinds=all \
  --track-origins=yes --errors-for-leak-kinds=all ./stack_example

valgrind --leak-check=full --show-leak-kinds=all \
  --track-origins=yes --errors-for-leak-kinds=all ./heap_example

valgrind --leak-check=full --show-leak-kinds=all \
  --track-origins=yes --errors-for-leak-kinds=all ./aliasing_example
```

#### stack_example
Valgrind reported 0 errors. It found no invalid reads or writes, uninitialized-value uses, or leaks. The heap summary showed one allocation and one free, with no heap blocks in use at exit. This seems consistent with my previous report as the memory management deals with the stack memory, not the heap memory, its own variables are automatic local objects with stack lifetime.

`walk_stack` creates a marker local in each recursive call. Each call’s marker stays alive while that call is paused for a deeper recursive call, so it can be printed after that recursive call returns.

The variables `local_int`, `local_buf`, and `p_local` are different: they are local to `dump_frame`, not to `walk_stack`. Each call to `dump_frame` creates these variables and returns before execution continues. Within a `dump_frame` call, `p_local` points to that call’s `local_int`. The program does not use the pointer after the function returns, so this run shows no use-after-lifetime error.

The printed addresses are observations from this run; they do not by themselves establish a universal stack layout. The lifetime analysis follows from the functions’ scopes and call sequence.

#### heap_example
Valgrind reported a definite leak of 6 bytes in one block. The allocation occurred in `person_new` at heap_example.c:21, called from `main` at heap_example.c:51. The block was still allocated when the program exited, and Valgrind reported no pointer to it as reachable.

The heap summary showed 5 allocations and 4 frees, with 6 bytes still in use at exit. This is consistent with one allocation not being freed. The stack trace identifies where that block was allocated, but the Valgrind output alone does not identify which field or object it represents. I need to inspect the source around line 21 and the ownership and cleanup code in `main` to name the object and explain exactly where its owning pointer was lost or left unfreed.

#### aliasing_example
Valgrind reported three invalid accesses to a 20-byte heap block after it had been freed. The block was allocated in `make_numbers` and freed in `main`. The program output indicates that `a` and `b` point to the same address, so they are aliases for the same allocation. Freeing the allocation through `a` ends its lifetime; it does not make `b` valid.

After the free, the program performed:

An invalid 4-byte read at offset 8 in the block, consistent with reading `b[2]`.
An invalid 4-byte write at offset 12, consistent with writing `b[3]`.
An invalid 4-byte read at offset 12, consistent with reading `b[3]` after the write.
These are use-after-free accesses. The fact that the program printed the old value `22` and later printed `1234` does not make the accesses valid; using a pointer to access an object after its lifetime ends is undefined behavior.

Valgrind reported no leak for this run: it showed 2 allocations and 2 frees, with no heap blocks in use at exit. This does not make the invalid accesses safe; leak checking and invalid-access checking identify different problems.

**Review of AI assistance**
An initial AI explanation described the printed `local_int`, `local_buf`, and `p_local` as though they belonged to the recursive `walk_stack` frames. That was imprecise: the source declares those variables inside `dump_frame`, so they belong to separate, short-lived `dump_frame` calls. Only marker belongs to each `walk_stack` call. I corrected the explanation by checking the variable declarations and the order in which `dump_frame` returns and recursion begins.

