*This project was created as part of the 42 curriculum by mikhant and waihein.*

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

- GCC or another C compiler
- Make
- Linux or macOS terminal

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

You can also provide numbers as a single quoted argument:

```bash
./push_swap "4 67 3 87 23"
```

### Sorting Options

The program supports different sorting strategies:

| Option | Algorithm | Complexity |
|---|---|---|
| `--simple` | Selection-based Sort | O(n²) |
| `--medium` | Chunk-based Sort | O(n√n) |
| `--complex` | Binary Radix Sort | O(n log n) |
| `--adaptive` | Automatically selects a strategy | Depends on selected strategy |

Without specifying an algorithm, the program uses adaptive mode by default.

Examples:

```bash
./push_swap --simple 5 2 8 1 3
./push_swap --medium 5 2 8 1 3
./push_swap --complex 5 2 8 1 3
./push_swap --adaptive 5 2 8 1 3
```

### Benchmark Mode

Use `--bench` to display performance information.

```bash
./push_swap --bench 5 2 8 1 3
```

The benchmark reports:

- Initial disorder percentage.
- Selected sorting strategy.
- Total number of operations.
- Individual operation counts (`sa`, `pb`, `ra`, etc.).

You can combine benchmarking with a sorting strategy:

```bash
./push_swap --bench --complex 5 2 8 1 3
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

### 1. Simple Sort

A selection-based approach that repeatedly finds the smallest element in Stack A, moves it to the top, and pushes it onto Stack B.

Once Stack A contains three or fewer elements, it sorts the remaining elements and pushes everything back from Stack B to Stack A.

This approach is suitable for small datasets.

### 2. Medium Sort

A chunk-based algorithm that divides the ranked values into smaller groups.

It pushes elements from Stack A to Stack B according to their rank. Smaller-ranked elements are rotated in Stack B to help organize the chunks.

After Stack A is empty, the algorithm repeatedly brings the largest remaining rank in Stack B to the top and pushes it back to Stack A.

This reduces unnecessary rotations compared with the simple approach for medium-sized datasets.

### 3. Complex Sort

A Binary Radix Sort algorithm.

Before sorting, the program converts the original integers into normalized ranks. This allows the algorithm to work with non-negative indexed values instead of the original numbers.

It then examines the binary representation of each rank, one bit at a time:

- If the current bit is `0`, the element is pushed to Stack B.
- If the current bit is `1`, the element is rotated in Stack A.
- After processing all elements for that bit, everything in Stack B is pushed back to Stack A.
- The process repeats for the next bit.

After processing all required bits, the stack is sorted.

### 4. Adaptive Sort

Adaptive mode calculates the initial disorder of Stack A by comparing pairs of elements.

Based on the calculated disorder, it automatically selects a sorting strategy:

| Disorder | Selected Algorithm |
|---|---|
| Below 20% | Simple |
| 20% to below 50% | Medium |
| 50% or higher | Complex |

This allows the program to choose a strategy based on the input rather than always using the same algorithm.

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

- [42 School](https://42.fr/)
- [Push_swap subject](https://cdn.intra.42.fr/pdf/pdf/000/000/000/0000000000000000000000000000000000000000000000000000000000000000/push_swap_subject.pdf)
- [Binary Radix Sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Big O Notation](https://www.geeksforgeeks.org/analysis-of-algorithms-set-1-asymptotic-analysis/)

## AI Usage

AI tools were used as learning and development assistance during this project.

They helped with understanding algorithmic concepts, exploring sorting strategies, debugging, reviewing implementation logic, and preparing documentation.

The implementation was developed and tested as part of the learning process at 42.
