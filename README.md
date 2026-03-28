# Scan Chain Stitcher ⛓️

A C++ EDA (Electronic Design Automation) tool for stitching digital flip-flops into an optimized scan chain. It minimizes the total routing wirelength (using Manhattan distance) while rigorously checking and respecting user-defined precedence constraints.

## Features
- **Nearest-Neighbor Routing:** Generates an initial short scan chain by hooking up adjacent flip-flops.
- **Dependency Graph (DAG) Validation:** Automatically parses `CONSTRAINT` definitions, detects invalid dependency cycles, and ensures all logic constraints are logically met.
- **Relocation Local Search Optimization:** Runs a 2-opt-style post-pass to iteratively re-insert nodes in mathematically optimal bounds, squeezing extra wirelength savings out of the chain without breaking dependencies.
- **File I/O Parsing:** Reads flip-flops and constraints from standard syntax files (or piped via `stdin`).

## Requirements
- A modern C++ compiler (`g++`, `clang++`, or MSVC / `cl.exe`) supporting C++17 or later.
- (Optional) CMake 3.10+ if you prefer using the provided CMake scripts.

## How to Build

### Option 1: Direct Compilation (g++ / clang++)
You can compile the application directly from the command line:
```bash
g++ -std=c++17 main.cpp Stitcher.cpp -o stitcher
```

### Option 2: Using CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Usage
Run the generated executable and pass an input file as an argument:
```bash
./stitcher input_file.txt
```
If no file is provided, it will read from `stdin` until EOF.

### Input File Format
The syntax is straightforward and line-based. You can define flip-flops using `FF` and logic constraints using `CONSTRAINT`. Lines starting with `#` are comments.

```text
# Define Flip-Flops: `FF <id> <x_coordinate> <y_coordinate>`
FF FF1 0 0
FF FF2 10 0
FF FF3 10 10
FF FF4 0 10
FF FF5 5 5

# Define Constraints: `CONSTRAINT <before_id> <after_id>`
# (Ensures that FF4 physically comes before FF2 in the final stitched chain)
CONSTRAINT FF4 FF2
```

## Example Output
```
Starting stitch process...
Initial Manhattan Wirelength (Nearest Neighbor): 40
Running relocation local search optimization...
Optimized Manhattan Wirelength: 30

Final Scan Chain Order:
FF1 (0, 0)
FF4 (0, 10)
FF5 (5, 5)
FF2 (10, 0)
FF3 (10, 10)
```
