# Memory Maps

## stack_example.c
This program demonstrates recursion. Recursion happens when a function calls itself. Each time `walk_stack` calls itself, a new call starts with its own `depth`, `max_depth` and `marker`. 

**The main execution flow is as followed**
`main` --> `walk_stack` --> `dump_frame` --> `walk_stack[1]` up to `depth 3`. 

- `main` starts:
- `walk_stack` at depth 0: enter
- `walk_stack` at depth 1: enter
- `walk_stack` at depth 2: enter
- `walk_stack` at depth 3: enter
- `walk_stack` at depth 3: exit
- `walk_stack` at depth 2: exit
- `walk_stack` at depth 1: exit
- `walk_stack` at depth 0: exit
- `main` returns.

The program starts in `main`, which calls `walk_stack` with a depth of 0. That call uses `dump_frame` to print information, then calls `walk_stack` again with a larger depth. Each call waits for the deeper call to finish, essentially pausing itself, waiting for the next function to return it's call. This continues until the depth reaches 3. After that, the calls continue in reverse order. depth 2, 1, until 0.

In order to understand recursive, we should think of it as a pile of unfinished tasks. 
1. `walk_stack(0, 3)` starts and reaches the recursive call for depth 1, and so it pauses
2. `walk_stack(1, 3)` starts and calls depth 2. pauses
3. `walk_stack(2, 3)` starts and calls depth 3. pauses
4. `walk_stack(3, 3)` starts, since 3 < 3 is false, it does not make another recursive call, it continues to the `exit` code.
5. Depth 3 finishes and returns to the paused depth-2 call. That call continues after it's recursive call, so it prints `exit` with its own `depth` which is still 2.
6. Depth 2 returns to depth 1
7. Depth 1 returns to depth 0

   The backwards order is the order in which the waiting calls resume. Each call keeps its own `depth` value while it is paused. In this program, nothing changes that value. 

**Local variable and lifetimes**
The local variables have automatic storage duration. They exist for the relevant function call, meaning they only belong to their particular function calls. They begin to exist when the call begins, their lifetime ends when that call returns. Returning from a deeper recursive call does not end the earlier call's lifetime, that earlier call resumes and finishes afterwards. 

**Pointer Aliasing**
In `dump_frame`, `p_local` is an alias for `local_int`. 

`p_local = &local_int`

They both refer to the same memory location on the stack in the `dump_frame` call. This is an example of aliasing. When the `dump_frame` call returns, the lifetime of both local objects ends, and so the program must not keep using that pointer to access `local_int`. 

**Heap memory**
This program does not call malloc or free, so it does not create or release any heap allocations. The memory shown by this example is for the active function calls and their locale variables which are allocated to the stack memory. 

**AI Correction Error**
- Common AI Error: An AI might claim that `p_local` persists after `dump_frame` returns because it is a pointer.

- Correction: `p_local` is a local variable on the stack. When dump_frame returns, its entire stack frame is dropped. Both the pointer `p_local` and the integer `local_int` it pointed to cease to exist. Any attempt to access that memory from `walk_stack` would be an invalid access.

## aliasing_example.c
### Execution trace
[Your step-by-step maps]

### Findings
[Explain aliases and ownership responsibility]

## heap_example.c (if included)
### Execution trace
[Your step-by-step maps]

### Findings
[Explain allocation, ownership, and deallocation]

## AI review
[One specific AI explanation that was wrong, incomplete, or misleading.
State the claim, what the code actually does, and how you corrected it.]

