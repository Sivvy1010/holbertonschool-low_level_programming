## Secure Data Handling Lab

___
### Introduction and Context
Many real-world security vulnerabilities do not come from obvious buffer overflows, but from incorrect handling of dynamically allocated data inside data structures.

Common problems include:

- memory that is freed while still referenced,
- memory that is never freed,
- ownership rules that are unclear or inconsistent,
- cleanup code that works only in the “happy path”.

In this lab, you will work with a small C codebase that implements an in-memory data store using dynamic data structures. The program appears to work correctly, but it contains security-relevant memory management flaws.

Your task is to identify and fix these issues by correcting how memory ownership, lifetime, and cleanup are handled.

The final result must be a secure, memory-safe implementation.
