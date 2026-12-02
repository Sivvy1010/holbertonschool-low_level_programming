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

- `--leak-check=full` checks memory leaks in detail.
- `--show-leak-kinds=all` shows the different types of leaks.
- `--track-origins=yes` helps find where some memory problems started.
- `--errors-for-leak-kinds=all` counts all leak types as errors
___
## stack_example

Valgrind reported no errors. It found no invalid reads or writes, and no heap memory left unfreed. It reported one allocation and one free, with no heap blocks still in use when the program ended. This seems consistent with my previous report as the memory management deals with the stack memory, not the heap memory, its own variables are automatic local objects with stack lifetime.

The program also uses local variables. In `walk_stack`, each recursive call creates its own `marker`. A call’s marker stays available while that call waits for a deeper call to finish.
The variables `local_int`, `local_buf`, and `p_local` are declared inside dump_frame, not inside `walk_stack`. Each time `dump_frame` runs, it creates those local variables. During that call, `p_local` points to that call’s `local_int`. The program does not use `p_local` after `dump_frame` returns, so this run does not show it being used after its local variable’s lifetime ends.

The addresses printed by the program show what happened in this particular run. They do not prove that all programs will use the same stack layout.
___
## heap_example

Valgrind reported one definite leak of 6 bytes in one block that was allocated but no freed before the program ended. It traced the allocation to `person_new` at `heap_example.c:21`, which was called from `main` at heap_example.c:51.
Valgrind counted 5 allocations and 4 frees, with 6 bytes still in use at exit. That matches the report of one block not being freed. The output tells me where the block was allocated, but not what the block represents, I need to check the source code to identify which object it belongs to and why it was not freed.
___
## aliasing_example

Valgrind reported three invalid accesses involving a 20-byte heap block that had already been freed. The block was allocated in `make_numbers` and freed in `main`. The program output shows that `a` and `b` point to the same address, This means they are two pointers to the same block of memory. Freeing the block through `a` ends its lifetime, which in turn makes `b` invalid.

After the block is freed, the program used b to:
- Read 4 bytes at offset 8, which matches reading b[2].
- Write 4 bytes at offset 12, which matches writing b[3].
- Read 4 bytes at offset 12, which matches reading b[3] after the write.
  
These are use-after-free errors. The program is trying to access memory after it has been freed. Seeing the old value of `22` or the later value of `1234` in the output does not make those access safe. The programs behaviour is undefined after it access the freed block.

Valgrind reported no memory leak in this run, it counted 2 allocations and 2 frees, with no heap block left in use at exit.  That does not make the invalid access a sign of things running normal. Memory leaks and use-after-free errors are different kinds of memory problems. 
___

**Review of AI assistance**\
An early AI explanation made it sound as if `local_int`, `local_buf`, and `p_local` belonged to the recursive calls to `walk_stack`. That was incorrect: the source declares them in `dump_frame`. Each call to `dump_frame` creates those variables, and they stop being valid when that call returns. The variable marker, on the other hand, is declared in `walk_stack`, so each recursive call has its own marker.
I corrected the explanation by checking where the variables are declared and when each function returns.
___
