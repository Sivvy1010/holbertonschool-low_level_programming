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
