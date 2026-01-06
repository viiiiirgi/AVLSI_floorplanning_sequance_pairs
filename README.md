# Floorplanning with Sequence Pairs and Simulated Annealing

## Overview

This project implements a VLSI floorplanning algorithm based on
**Sequence Pairs** and **Simulated Annealing (SA)**.

The objective is to place rectangular blocks on a plane such that:
- No blocks overlap
- Total bounding box area is minimized
- Blocks can optionally:
  - be rotated
  - be resized while preserving area (soft modules)

## Methodology

### Sequence Pairs

A sequence pair consists of two permutations of block indices: sequence 1 and sequence 2.
For any two blocks i and j:
| Order in seq1 | Order in seq2 | Relationship    |

| i before j    | i before j    | i is left of j  |

| i after j     | i after j     | i is right of j |

| i before j    | i after j     | i is above j    |

| i after j     | i before j    | i is below j    |


From the sequence pair, two constraint graphs are built:
- Horizontal constraint graph
- Vertical constraint graph

Block coordinates are computed using **longest path algorithms** on these DAGs.

### Simulated Annealing

Simulated Annealing is used to explore the solution space.

**Moves include:**
- Swapping blocks in sequence 1
- Swapping blocks in sequence 2
- Swapping in both sequences
- Rotating a block
- Resizing a block (soft module)

Moves that improve the solution are always accepted, while worse solutions may be accepted with a probability depending on the temperature, allowing the algorithm to escape local minima.

### Sequence pair reuse and reproducibility
To ensure fair comparison between different experiments, the program reuses the same initial sequence pair for each benchmark.
   - At the first execution, a random sequence pair is generated
   - It is saved in input/seq_pairs/ with the same name as the input file
   - On subsequent runs, the saved sequence pair is loaded instead of generating a new one

This guarantees that:
   - All configurations (no rotation, rotation only, rotation + soft) start from the same initial solution
   - Differences in results are due to enabled moves, not different starting points
   - Experiments are reproducible

## Requirements
- C++17 compatible compiler
- Python 3
- Python libreries: matplotlib and pandas

## Input format

Input files must be placed in the `input/` directory.

Each line of a file represents a block: id  width  height


Example:
id width height

0  5     5

1  4     4

2  6     3

## Output

Results are saved in the `output/` directory:

1. **Convergence CSV**
   - Tracks best area over iterations

2. **Floorplan CSV**
   - Contains final block positions and dimensions

The plots are saved in the `plots/` directory.

## How to Run

### Compile and run all experiments
```bash
chmod +x run.sh
./run.sh
```

This will:
- Compile the program
- Run all test cases (small, medium, big) with: no rotation no soft, rotation only and rotation + soft
- Generate convergence and floorplan plots

## Visualization
The Python script generates:
- Convergence plots showing optimization progress
- Floorplan plots showing final block placement

## Project structure
- floorplanning_sequence_pairs_ElYazidi_Nicosia.cpp — main C++ implementation
- plotting.py — Python visualization
- run.sh — automation script
- input/ — input benchmarks
   - seq_pairs/ - sequence pairs saved from the first run
- output/ — CSV results
- plots/ — generated figures

## Contributions
Jairo
- Input parsing
- Sequence pair generation and reuse
- Constraint graph construction
- Longest-path computation


Virginia
- Cost evaluation
- Simulated annealing loop
- Move operators (rotation, resize)
- Experimental analysus and visualization
