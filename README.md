# Floorplanning with Sequence Pairs and Simulated Annealing

## Overview

This project implements a VLSI floorplanning algorithm based on
**Sequence Pairs** and **Simulated Annealing (SA)**.

The objective is to place rectangular blocks on a plane such that:
- No blocks overlap
- Total bounding box area is minimized
- Blocks can optionally:
  - be rotated
  - change width/height while preserving area (soft modules)

## Methodology

### Sequence Pairs

A sequence pair consists of two permutations of block indices.
The relative order of two blocks in the two sequences determines whether
one block is placed:
- to the left
- to the right
- above
- below the other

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

## Input Format

Input files must be placed in the `input/` directory.

Each line of a file represents a block: id area min_width max_width


Example:
id area min_width max_width
0  25   2         10
1  16   2         8

## Output

Results are saved in the `output/` directory:

1. **Convergence CSV**
   - Tracks best area over iterations

2. **Floorplan CSV**
   - Contains final block positions and dimensions

Plots are saved in the `plots/` directory.

## How to Run

### Compile and run all experiments
```bash
chmod +x run.sh
./run.sh
```

This will:
- Compile the program
- Run all test cases (small, medium, big)
- Generate convergence and floorplan plots

## Visualization
The Python script generates:
- Convergence plots showing optimization progress
- Floorplan plots showing final block placement

## Files
- floorplanning_sequence_pairs_ElYazidi_Nicosia.cpp — main C++ implementation
- plotting.py — Python visualization
- run.sh — automation script
- input/ — input benchmarks
- output/ — CSV results
- plots/ — generated figures