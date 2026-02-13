*This project has been created as part of the 42 curriculum by ndiamant.*

## Description

Push_swap is an algorithmic project that sorts a stack of integers using a limited
set of operations (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr) with the goal
of achieving the lowest possible number of instructions.

The program receives a list of integers as arguments, determines an optimal sequence
of stack operations to sort them in ascending order, and outputs the instructions to
standard output. A bonus checker program validates that a given sequence of instructions
correctly sorts the input.

### Algorithms used

- **Small inputs (2-5 elements):** Hardcoded optimal sorting for minimal operations.
- **Medium inputs (6-100 elements):** LIS-based algorithm that identifies the Longest
  Increasing Subsequence (circular) to minimize the number of elements moved between
  stacks, combined with a cost-optimized insertion sort.
- **Large inputs (101-500+ elements):** Butterfly (range sort) algorithm that distributes
  elements to stack B in ranked chunks, then pushes them back to A using a smart
  lookahead phase that considers two candidates at a time.

## Instructions

### Compilation

```bash
make        # Builds the push_swap binary
make bonus  # Builds the checker binary
make clean  # Removes object files
make fclean # Removes object files and binaries
make re     # Full rebuild
```

### Usage

```bash
./push_swap 4 67 3 87 23          # Outputs sorting instructions
./push_swap "4 67 3 87 23"        # Also accepts a single quoted string

ARG="4 67 3 87 23"
./push_swap $ARG | wc -l          # Count operations
./push_swap $ARG | ./checker $ARG # Verify correctness (outputs OK or KO)
```

### Error handling

The program displays `Error` on stderr for invalid input (non-integers, values
exceeding integer limits, or duplicates). If no arguments are given, the program
exits silently.

## Resources

- [Push_swap subject (42)](https://projects.intra.42.fr) - Official project specification.
- Patience sorting algorithm for computing the Longest Increasing Subsequence in
  O(n log n) time.
- Range sort / butterfly sort concept for distributing elements across stacks in
  ranked chunks.

### AI usage

AI (Cursor with Claude) was used to assist with:
- Exploring and comparing algorithmic strategies (LIS-based vs butterfly vs Turk).
- Iterative benchmarking and parameter tuning for chunk sizes.

