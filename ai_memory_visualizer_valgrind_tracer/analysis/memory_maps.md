# Memory Maps

## stack_example.c
This program demonstrates recursion. Recursion happens when a function calls itself. Each time `walk_stack` calls itself, a new call starts with its own `depth`, `max_depth` and `marker`. 

**The main execution flow is as followed**\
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

The program starts in `main`, which calls `walk_stack` with a depth of 0. That call uses `dump_frame` to print information, then calls `walk_stack` again with a larger depth. Each call waits for the deeper call to finish, essentially pausing itself, waiting for the deeper function call to return. This continues until the depth reaches 3. After that, the calls continue in reverse order. depth 2, 1, until 0.

In order to understand recursive, we should think of it as a pile of unfinished tasks. 
1. `walk_stack(0, 3)` starts and reaches the recursive call for depth 1, and so it pauses
2. `walk_stack(1, 3)` starts and calls depth 2. pauses
3. `walk_stack(2, 3)` starts and calls depth 3. pauses
4. `walk_stack(3, 3)` starts, since 3 < 3 is false, it does not make another recursive call, it continues to the `exit` code.
5. Depth 3 finishes and returns to the paused depth-2 call. That call continues after it's recursive call, so it prints `exit` with its own `depth` which is still 2.
6. Depth 2 returns to depth 1
7. Depth 1 returns to depth 0

   The backwards order is the order in which the waiting calls resume. Each call keeps its own `depth` value while it is paused. In this program, nothing changes that value. 

**Local variable and lifetimes**\
The local variables have automatic storage duration. They exist for the relevant function call, meaning they only belong to their particular function calls. They begin to exist when the call begins, their lifetime ends when that call returns. Returning from a deeper recursive call does not end the earlier call's lifetime, that earlier call resumes and finishes afterwards. 

**Pointer Aliasing**\
In `dump_frame`, `p_local` is an alias for `local_int`. 

`p_local = &local_int`

They both refer to the same memory location on the stack in the `dump_frame` call. This is an example of aliasing. When the `dump_frame` call returns, the lifetime of both local objects ends, and so the program must not keep using that pointer to access `local_int`. 

**Heap memory**\
This program does not call malloc or free, so it does not create or release any heap allocations. The memory shown by this example is for the active function calls and their locale variables which are allocated to the stack memory. 


## aliasing_example.c
This program demonstrates heap allocation, pointer aliasing, and a use-after-free bug.\
**The `main` execution is as followed**

-`main` begins and creates local variables on the stack\
`a = NULL`\
`b = NULL`\
`n = 5`

Here `a` and `b` are pointer variables. They exist in `main` yet they do not point anywhere yet.

- `a = make_numbers(n);`- here make_numbers is called with n. n = 5 so the function call looks like `a  = make_numbers(5);`
- Inside `make_numbers` function, it creates its own local variables
- `int i = 0;`
- `int *arr = NULL`;\
  After the local variables have been declared this function then asks malloc to create space on the heap for five integers:
- `arr = (int *)malloc((size_t)n * sizeof(int));` : This request is 5 * sizeof(int) which creates space for five int values.

After this we then have the for loop\
`for (i = 0; i < n; i++)`\
   `arr[i] = i * 11;`
   - the values after each loop will be 0, 11, 22, 33, 44. These elements are then stored on the heap. we can follow the mapping like this

     stack - make_numbers\
           - n = 5\
           - i = 5 (after loop)\

     Heap - arr[0] [11] [22] [33] [44]

- `return arr;` sends the address of the first heap slot back to `main`. The local pointer `arr` belongs to `make_numbers`, so its lifetime ends when `make_numbers` returns. The heap array does not end then, it remains allocated.

  After `make_numbers` returns, that address is stored in `a`.
  then we have this line
  `b = a` this copies the address from `a` into `b`. it does not copy the array. This now makes both `a` and `b` aliases that point to the array\
  After that this line runs\
  `printf("  a=%p b=%p a[2]=%d b[2]=%d\n", (void *)a, (void *)b, a[2], b[2]);` a[2] and b[2] both print 22 because both pointers refer to the same array.

The program then runs `free(a);`: a refers to the heap array, so `free(a);` releases that one array. To understand what happens here we can visualize the pointers like this:\

Both pointers reference the same heap allocation.
- Before `free(a);`

```-before free(a):
a ------┐
        |
        v
HEAP: [0] [11] [22] [33] [44]
        ^
        |
b ------┘
```

- After `free(a);`
The allocated memory has been released. Both pointers are now dangling.

```-after free(a);
a ------┐
        |
        v
HEAP: [ FREED MEMORY ]
        ^
        |
b ------┘
```




The pointers variables `a` and `b` have not gone out of scope, `main` is still running, yet the heap array has been freed and the pointers should not be used to access the array. In C, a safe rule regarding a pointer that points to an object whose lifetime has ended should not be read, printed, or used. 

Finally the remaining statements which try to use `b` after the array it referred to has been released.\
`printf(" after free(a) : b=%p (dangling)\n", (void *)b);` - this line tries to print `b` old pointer value.\
`printf( " reading b[2]=%d\n", b[2]);` - `b[2]` tries to read from the old array.\
`b[3] = 1234;` - this tries to write to the old array. \
`printf( " wrote b[3]=%d\n", b[3]);` - the final line tries to read from it again. \

During my findings and running the program, we found this output: \
$ ./a.out \
`aliasing_example: aliasing and use-after-free (Valgrind should report it)`\
  `a=0x61c6058d6420 b=0x61c6058d6420 a[2]=22 b[2]=22`\
  `after free(a): b=0x61c6058d6420 (dangling)`\
 `reading b[2]=98209083`\
`wrote b[3]=1234`\
None of these operations are safe and can have undefined results. Some results can be, it may run, print unexpected data, or crash. As we can see from the above output, after `free(a)` was ran the dangling pointer `b` read undefined output at b[2] printed`98209083` when it read b[2] after the array had been freed, This is evidence of undefined behaviour. Yet after the read, it was still able to write `1234` at b[3]. This does not make the write valid or safe. 


  
## heap_example.c (if included)
### Execution trace
[Your step-by-step maps]

### Findings
[Explain allocation, ownership, and deallocation]

## AI review
An earlier AI explanation described `b` as still containing the old address after `free(a)`, This was an incomplete way to explain what happens. `a` and `b` are still pointer variables in `main`, but the heap array they referred to has been released. In C, I must not rely on either old pointer values after that object's lifetime ends. I must not derefference or print it.
I corrected my memory map by showing that the array has been released and that `a` and `b` must no longer be used to access it. I do not treat the old address printed by one run as a reliable value.
