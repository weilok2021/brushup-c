# Lesson 11 confirmed: linked queue, and a leak report misread

On 2026-09-23 the user finished lesson 11 (`exercises/11-queue/`, commit 115cb0d). They wrote the queue themselves. The agent wrote `main.c` at the user's request. The main new insight: the user read the line in a leak report as the bug's location.

## Evidence

- The user wrote `queue.c` with five bugs:
  - enqueue on an empty queue never set `head`;
  - enqueue never moved `tail` forward;
  - dequeue never reset `tail` to NULL;
  - `queue_is_empty` returned the inverted result;
  - `queue_free` read `q->head` before the NULL check.
- The user fixed all five after the agent named them. None were found alone.
- First leak (16 bytes, `queue.c:44`): the user could not find the cause. They stripped `main.c` down and added `printf("Problem is here?")` probes. Misconception corrected: a leak report's line is where the lost block was **allocated**, not where the bug is.
- Final build: exactly seven lines; `make check` gave 7 allocs, 7 frees, 0 errors.
- Experiment 1 (tail reset removed): the user ran it and saw the heap-use-after-free. They said they "still couldn't have intuition" from the report. They were taught to read only four parts: kind, WRITE line, freed by, allocated by. Then read the timeline from bottom to top and ask which pointer still held the address after `free`. No evidence yet that they can do this unaided.
- Experiment 2 and the rest of step 6 skipped by choice; the user wants to do them in CS107.
- Misconception corrected: the user thought CS107 uses only GDB. CS107 uses GDB and Valgrind, and grades Valgrind errors. ASan belongs to the compiler (gcc and clang), not to GDB or Valgrind.
- Good questions, answered with sources:
  - linked queue vs circular array (algs4 slides, Aspnes);
  - a circular linked queue with only `tail` (algs4 exercise 1.3.29).
- The user stated their model of DSA as "find the best implementation without breaking the invariants". Refined to: the ADT (interface and contract) is fixed by the problem. The implementation is chosen by trade-offs for the actual use, and its invariants keep the contract true. The user did not push back.

## Implications

- Reading sanitizer reports is not yet a skill. Lesson 12's use-after-free experiment (`bst_min` read after `bst_free`) is the next report. Show the four-part reading once more, then ask the user to name the three lines before explaining.
- Every leak report should say near the top: "the line shown is the allocation site."
- The user fixes bugs well once they are named, but does not yet find them alone. Prefer hints that point at the case ("what happens to `head` when the queue is empty?") over naming the line.
- Next is lesson 12, the BST. Before issuing it, rewrite it in the CS61B style (Working notes) and add the one-line half-open range note (Preferences, range convention rule 4).
