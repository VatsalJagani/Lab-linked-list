# Linked List in C

A singly linked list in C, with a small menu to try every operation. I wrote it to learn pointers and to think through the algorithms.

[![Build and test](https://github.com/VatsalJagani/Lab-linked-list/actions/workflows/build.yml/badge.svg)](https://github.com/VatsalJagani/Lab-linked-list/actions/workflows/build.yml)

Developer: [Vatsal Jagani](https://github.com/VatsalJagani)

## What it does

| Operation | Function |
|---|---|
| Add at the beginning, at the end, or at a position | `insert_beginning`, `insert_end`, `insert_position` |
| Add after or before a value | `insert_after`, `insert_before` |
| Delete by position or by value | `delete_position`, `delete_data` |
| Sort ascending or descending, moving nodes, not only their data | `sort` |
| Reverse the list | `reverse` |

Each function takes a `list` (head and length) and returns `LL_OK`, or `LL_NOT_FOUND` for a missing value or position. Nothing changes when it fails.

The insert and delete functions walk a pointer to the link (`node **`) rather than the node. That way, the head is handled like any other node.

## Run it

```sh
make                 # or: gcc -std=c99 -Wall -o linked_list linked_list.c
./linked_list
```

```
1. Add value
2. Print list
3. Delete value
4. Sort ascending
5. Sort descending
6. Reverse list
0. Exit
Enter your choice : 2
Length of List : 3
-> 10 -> 5 -> 7
```

## Tests

```sh
make test
```

- Unit tests for every operation, including the head, the tail and an empty list.
- 20,000 random operations checked against a plain array after each step.
- A script that drives the real menu, including letters and bad choices.

GitHub Actions runs them with GCC and Clang on Linux and macOS, with address and undefined-behaviour sanitizers, and checks for leaks with Valgrind. It also builds `linked_list.exe` for Windows.
