*This activity has been created as part of the 42 curriculum by kpuythor, dgammal.*

# Push_Swap

## Description

Push_swap sort a list of integers using two stacks (stack A and stack B) and a limited numbers of operations. The program does not only sort the list : it prints the operations done to sort the list.

| Operation | Effect |
|---|---|
| sa / sb / ss | Swap the first two elements of stack A (sa) / stack B (sb) or both (ss). |
| pa / pb | Push the first element of stack B into stack A (pa), or push the first element of stack A into stack B (pb). |
| ra / rb / rr | Shift up all the element of stack A (ra), stack B (rb) or both stacks (rr). The first element becomes the last one. |
| rra / rrb / rrr | Shift down all the element of stack A (rra), stack B (rrb) or both stacks (rrr). The last element becomes the first one.|

## Instructions

```sh
make			# builds the ./push_swap
make clean		# removes object files
make fclean		# removes object files and the binary
make re			# fclean + make
```

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```
+ the first integer is the top of stack A
+ Strategy selector (optionnal, default is `--adaptive` ) :
	+ `--simple` forces the O(n^2) algorithm.
	+ `--medium` forces the O(n√n) algorithm.
	+ `--complex` forces the O(n log n) algorithm.
	+ `--adaptive` choose the algorithm from the measured disorder.
+ `--bench` : after sorting, prints statistics on stderr (the operations stay on stdout).
+ Only one strategy selector is allowed.

### Error handling

The program prints `Error` followed by a newlines on `stderr` and exits when :

+ an argument is not an integer
+ an integer is outside the `int` range
+ a value appears twice
+ a flag is unknown (e.g. --fast)
+ two strategy selectors are given

with no arguments, the porgram prints nothing. An already sorted input produces no operation.

### Algorithm

#### Disorder metric

Before any move, we measure the disorder of stack A : the porportion of pairs `(i, j)` with `i < j` where `a[i] > a[j]`, divided byt he total numbers of pairs `n(n-1)/2`.

+ `0` means already sorted, `1` means sorted in reverse order.

#### Index normalisation

The medium and complex strategies do not work on raw values but on their rank (index) : the smallest values gets index `0`, the largest gets `n - 1`. Each node's index is the number of alues smaller than it. this makes the algorithm independant of the actual vales (negative numbers, gaps between values).

### 1. Simple: selection sort, O(n²)

**Principle:** repeatedly find the smallest element of `a`, bring it to the top with `ra` or `rra` (whichever direction is shorter), and push it to `b` with `pb`. When `a` is empty (or sorted), push everything back with `pa`. Since the smallest elements were pushed first, they end up at the top of `a` in the right order.

**Complexity (operations):** for each of the `n` elements, bringing the minimum to the top costs at most `n/2` rotations, plus one `pb` and one `pa`. Total: O(n²) operations.
**Space:** O(n) (the two stacks), O(1) extra.

**Why we chose it:** very simple to implement and to prove correct, and efficient on small inputs, where the quadratic term stays small.

### 2. Medium: bucket / chunk sort, O(n√n)

<!-- TODO: check that this description matches our bucket_sort implementation exactly -->

**Principle:** the indices `0 … n-1` are split into about √n buckets (ranges of consecutive indices). Bucket by bucket, we push to `b` every element of `a` whose index belongs to the current bucket, rotating `a` to reach them. Then we bring the elements back to `a` from the largest to the smallest, rotating `b` to bring the current maximum to the top before each `pa`.

**Complexity (operations):**
- Pushing phase: each of the √n buckets needs at most one full pass over `a`, so at most `n` rotations per bucket: O(n·√n).
- Return phase: thanks to the buckets, the current maximum is always close to the top of `b` (within the size of a bucket, about √n), so each of the `n` elements costs O(√n) rotations: O(n·√n).
- Total: O(n√n) operations.

**Space:** O(n).

**Why we chose it:** it is a good compromise between simplicity and performance, and it benefits from partially ordered inputs.

### 3. Complex: LSD radix sort on indices, O(n log n)

**Principle:** we sort the indices bit by bit, from the least significant bit to the most significant. For each bit `i`, we look at the top of `a` exactly `n` times:
- if bit `i` of the index is `0`: `pb`,
- if it is `1`: `ra`.

Then we push all of `b` back with `pa`. The number of passes is the number of bits needed to write `n - 1`.

**Why it works:** each pass is **stable**: inside each group (bit `0` / bit `1`), the relative order from the previous pass is kept (`pb` then `pa` reverses the order twice). After pass `i`, the stack is sorted on the `i + 1` lowest bits, so after the last pass it is fully sorted.

**Complexity (operations):** ⌈log₂ n⌉ passes, each with `n` operations (`pb` or `ra`) plus at most `n` `pa`: O(n log n) operations.
**Space:** O(n).

**Measured performance:** about 1,084 operations for 100 numbers and 6,784 for 500 numbers. The count does not depend on the input order, since after normalisation the indices are always `0 … n-1`.

### 4. Adaptive

The adaptive strategy reads the disorder measured before sorting and picks a method, following the thresholds required by the subject:

| Disorder | Method | Complexity |
|---|---|---|
| `disorder < 0.2` | simple (selection sort) | O(n²) |
| `0.2 ≤ disorder < 0.5` | medium (bucket sort) | O(n√n) |
| `disorder ≥ 0.5` | complex (radix sort) | O(n log n) |

**Rationale for the thresholds:**
- **Low disorder (< 0.2):** the input is almost sorted, so most elements are already close to their final position. The minimum is usually found near the top of `a`, so the rotations stay short and the simple method is cheap in practice.
- **Medium disorder (0.2 to 0.5):** the input is partly ordered. Chunk-based sorting takes advantage of it: elements of the same bucket tend to be grouped, which shortens the rotations.
- **High disorder (≥ 0.5):** the input is close to random or reversed. Radix sort has a cost that does not depend on the order of the input, which makes it the safest choice when the input is very messy.

An already sorted input (disorder `0`) produces no operation; in benchmark mode it is reported as `Adaptive / O(n²)`, since a disorder of 0 belongs to the low-disorder regime.

**Complexity:** the adaptive strategy adds one O(n²) comparison pass to compute the disorder (no operation generated), then has the complexity of the chosen method in its regime. Space: O(n).

### 5. Contribution

For this project, we split the work like this :

+ kpuythor did the parsing, the simple algo and medium algo
+ dgammal did the complex algo, the small list optimization, the operations and the bench flag.

## Benchmark mode

With `--bench`, the program prints on stderr, after sorting:
- the disorder, as a percentage with two decimals,
- the name of the requested strategy and the complexity class of the algorithm that actually ran,
- the total number of operations,
- the count of each operation type.

Every operation goes through a single function, `print_op`, which prints its name on stdout and increments its counter. The counters are kept in a `static` array local to `op_count` (no global variable), so the printed operations and the counted operations are always the same.

## Resources

+ [Simple algo](https://www.geeksforgeeks.org/dsa/sorting-algorithms/)
+ [Medium algo](https://www.geeksforgeeks.org/dsa/bucket-sort-2/)
+ [Complex algo](https://www.geeksforgeeks.org/dsa/radix-sort/)
+ [Push_swap concept](https://leofu890806.medium.com/push-swap-tutorial-fa746e6aba1e)

### Use of AI

AI tool such as Claude was used mainly to explain and clarify concepts.
All the code in this repository was written, debugged and tested by ourself.


