*This project has been created as part of the 42 curriculum by mikhant, waihein.*

# Push_swap

## Description

Push_swap is an algorithmic project from the 42 School curriculum. The objective is to sort a stack of integers using a limited set of operations while minimizing the total number of operations.

The program uses two stacks, **Stack A** and **Stack B**, to sort integers in ascending order. Only a predefined set of operations can be used to manipulate the stacks.

This implementation includes three sorting strategies:

- **Simple Sort:** Selection-based sorting for small datasets.
- **Medium Sort:** Chunk-based sorting to improve efficiency on medium-sized datasets.
- **Complex Sort:** Binary Radix Sort using indexed values for larger datasets.

It also includes an adaptive sorting mode that selects an algorithm based on the initial disorder of the input, as well as a benchmarking mode to analyze sorting performance.

## Instructions

### Requirements

- CC
- Make
- Linux

### Compilation

Clone the repository:

```bash
git clone https://github.com/Minheinkhant2002/pushswp.git
cd pushswp
```

Compile the project:

```bash
make
```

This generates the `push_swap` executable.

### Usage

Run the program with a list of integers:

```bash
./push_swap 4 67 3 87 23
```

The program prints the operations required to sort Stack A.

### Sorting Options

The program supports different sorting strategies:

| Option | Algorithm | Push_swap move bound |
|---|---|---|
| `--simple` | Selection-based Sort | O(n²) |
| `--medium` | Chunk-based Sort | O(n√n) |
| `--complex` | Binary Radix Sort | O(n log n) |
| `--adaptive` | Automatically selects a strategy | Depends on selected strategy |

Without specifying an algorithm, the program uses adaptive mode by default.

Examples:

```bash
./push_swap --simple 5 2 8 1 3 4
./push_swap --medium 5 2 8 1 3 4
./push_swap --complex 5 2 8 1 3 4
./push_swap --adaptive 5 2 8 1 3 4
```

### Benchmark Mode

Use `--bench` to display performance information.

```bash
./push_swap --bench 5 2 8 1 3 4
```

The benchmark reports:

- Initial disorder percentage.
- Selected sorting strategy.
- Total number of operations.
- Individual operation counts (`sa`, `pb`, `ra`, etc.).

You can combine benchmarking with a sorting strategy:

```bash
./push_swap --bench --complex 5 2 8 1 3 4
```

Benchmark information is printed to standard error, while sorting operations are printed to standard output.

### Available Operations

The program implements the following operations:

| Operation | Description |
|---|---|
| `sa` | Swap the first two elements of Stack A |
| `sb` | Swap the first two elements of Stack B |
| `ss` | Perform `sa` and `sb` simultaneously |
| `pa` | Push the top element of B onto A |
| `pb` | Push the top element of A onto B |
| `ra` | Rotate Stack A upwards |
| `rb` | Rotate Stack B upwards |
| `rr` | Rotate both stacks upwards |
| `rra` | Reverse rotate Stack A |
| `rrb` | Reverse rotate Stack B |
| `rrr` | Reverse rotate both stacks |

### Testing

The repository includes `checker_linux` for validating the generated operations.

Example:

```bash
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG
```

Expected output:

```text
OK
```

You can also test with random numbers:

```bash
ARG=$(shuf -i 0-100 -n 10 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG
```

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and executable |
| `make re` | Recompile everything |

## Algorithm Overview

Here, `n` is the number of integers, and each printed Push_swap instruction counts as one move.

### 1. Simple Sort

A selection-based approach that repeatedly finds the smallest element in Stack A, moves it to the top, and pushes it onto Stack B.

Once Stack A contains three or fewer elements, it sorts the remaining elements and pushes everything back from Stack B to Stack A.

The algorithm needs no rank preprocessing, which makes it a straightforward choice for small or lightly disordered inputs. Each extraction takes at most half of the remaining stack size in rotations and one `pb` move. Returning the extracted values takes at most `n` additional `pa` moves, so the total is **O(n²) moves**.

### 2. Medium Sort

A chunk-based algorithm that divides the ranked values into smaller groups.

It pushes elements from Stack A to Stack B according to their rank. Smaller-ranked elements are rotated in Stack B to help organize the chunks.

After Stack A is empty, the algorithm repeatedly brings the largest remaining rank in Stack B to the top and pushes it back to Stack A.

The moving window gives Stack A several eligible ranks per scan, and choosing the shorter rotation direction in Stack B keeps retrieval costs down. Let `w = n / floor(√n)` rounded down be the window size used in the code, so `w` grows as `√n`.

- **Moving to Stack B.** After `p` pushes, the cutoff is `p + w`. At least `min(w + 1, n - p)` eligible ranks remain at the start of a scan, and the cutoff can only rise during that scan. A scan costs at most `O(n)` moves, and there are `O(n/w)` scans, for **O(n²/w) moves**.
- **Returning to Stack A.** Each value enters at one end of Stack B. Imagine restoring the original boundary between the two ends after each removal. From that boundary, a rank is at most one rotation plus the number of later pushes still ahead of it on the same end. Each such later push has a smaller rank, since larger ranks have already been removed. If rank `r` was pushed at zero-based step `t`, every earlier rank was at most `t + w`, so at most `t + w - r` earlier pushes can have larger ranks. Summing this bound gives `nw`, since the push steps and ranks are both permutations of `0` through `n - 1`. The actual code can use the shorter route from the previous removal position. Its rotation count is bounded by the cost of going back to the boundary and then to the next target, for **O(nw) moves** in this phase.

With `w` proportional to `√n`, the two phases use **O(n√n) moves** in total.

### 3. Complex Sort

A Binary Radix Sort algorithm.

Before sorting, the program converts the original integers into normalized ranks. This allows the algorithm to work with non-negative indexed values instead of the original numbers.

It then examines the binary representation of each rank, one bit at a time:

- If the current bit is `0`, the element is pushed to Stack B.
- If the current bit is `1`, the element is rotated in Stack A.
- After processing all elements for that bit, everything in Stack B is pushed back to Stack A.
- The process repeats for the next bit.

After processing all required bits, the stack is sorted. Ranks `0` through `n - 1` use `O(log n)` bits. Each bit pass visits all `n` elements and uses at most `n` extra `pa` moves, for **O(n log n) moves**. The fixed sequence of bit passes keeps this bound even for heavily disordered inputs.

### 4. Adaptive Sort

Adaptive mode uses simple sort for stacks of up to five integers to keep move counts low. It calculates the initial disorder of Stack A by comparing pairs of elements.

For larger stacks, it selects a strategy based on the calculated disorder:

| Disorder | Selected Algorithm |
|---|---|
| Below 20% | Simple sort avoids rank preprocessing and uses direct extraction. |
| 20% to below 50% | Chunk sort uses the rank window to move several eligible values per scan. |
| 50% or higher | Radix sort limits the work to a fixed number of bit passes for the input size. |

The subject sets the 20% and 50% cutoffs. The program uses them to switch from the simple baseline to strategies with stronger move bounds as disorder increases. Measuring disorder compares every pair in `O(n²)` C time and emits zero moves, so the adaptive move bound is the bound of the strategy it selects.

### Space and C runtime

The two stack arrays and the temporary rank array use **O(n) space** in total. The operation counters and disorder calculation use constant extra space. Rank assignment and duplicate checking use up to `O(n²)` C time. Pushes and rotations can also shift `O(n)` array elements per move, so a printed move can take more than constant time in this implementation.

## Contributions

- **waihein** implemented simple sort and the adaptive strategy.
- **mikhant** implemented medium sort and complex sort.

We worked together to integrate the sorting strategies into `push_swap` and complete the rest of the project.

## Error Handling

The program validates input before sorting.

It handles:

- Non-numeric arguments.
- Duplicate integers.
- Values outside the integer range.
- Invalid sorting options.
- Multiple sorting strategies specified simultaneously.
- Memory allocation failures.

Invalid input displays `Error`.

## Resources

- 42, *Push_swap* subject, version 1.2
- [Binary Radix Sort](https://en.wikipedia.org/wiki/Radix_sort)
- [YouTube](https://www.youtube.com/) videos on sorting algorithms
- [Big O Notation](https://www.geeksforgeeks.org/analysis-of-algorithms-set-1-asymptotic-analysis/)

### AI Usage

We used AI to explore sorting strategies and their operation counts, review the sorting logic and error handling, and improve the README’s usage examples and submission documentation.
