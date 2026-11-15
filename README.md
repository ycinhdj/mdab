# Multi-Dimensional Array Benchmark (MDAB)

This project benchmarks the performance (time and memory usage) of multi-dimensional array operations using various C++ libraries: Armadillo, Boost.MultiArray, Eigen, and the C++ Standard Template Library (STL). The results of these benchmarks are stored in a CSV file (`mdab.csv`) and then visualized using a Python script (`plot.py`).

## Files

- `mdab_armadillo.cpp`: C++ source code for benchmarking multi-dimensional array operations using the Armadillo library.
- `mdab_boost.cpp`: C++ source code for benchmarking multi-dimensional array operations using the Boost.MultiArray library.
- `mdab_eigen.cpp`: C++ source code for benchmarking multi-dimensional array operations using the Eigen library.
- `mdab_stl.cpp`: C++ source code for benchmarking multi-dimensional array operations using the C++ Standard Template Library (STL).
- `mdab.csv`: Contains the raw benchmark data, including operation type, library used, matrix size, and measured time/memory.
- `plot.py`: A Python script to process `mdab.csv` and generate performance plots.

## Usage

### 1. Running Benchmarks (C++ executables)

The C++ source files (`mdab_armadillo.cpp`, `mdab_boost.cpp`, `mdab_eigen.cpp`, `mdab_stl.cpp`) are designed to generate the `mdab.csv` file. You will need a C++ compiler (e.g., g++) and the respective libraries (Armadillo, Boost, Eigen) installed to compile and run these benchmarks.

*Note: The compilation and execution steps for the C++ files are not included in this repository. It is assumed that these executables are run to produce `mdab.csv`.*

### 2. Generating Plots

To generate the plots from the `mdab.csv` data:

1.  **Install Dependencies:** Ensure you have the required Python libraries installed.
    ```bash
    pip install pandas matplotlib
    ```
2.  **Run the Plotting Script:**
    ```bash
    python plot.py
    ```

## Output

The `plot.py` script will create a directory named `plots/` (if it doesn't already exist) and save the generated plots as PDF and SVG files within this directory. Each plot visualizes the performance of a specific operation across different libraries and matrix sizes.

## Publication
- Y. Hadjadj, C. M. A. Zouaoui and N. Taleb, “Efficiency and Memory Utilization Benchmarking of C++ Multidimensional Array Libraries: A Comparative Study,” *4th Journées Doctorales en Génie Électrique (JDGE 2023)*, Sidi Bel Abbès, Algeria, 28–29 Nov. 2023. [Event page](https://www.univ-sba.dz/ge/fr/les-quatriemes-journees-doctorales-en-genie-electrique28-29-novembre-2023/) · [Abstract book](https://www.univ-sba.dz/ge/wp-content/uploads/2026/03/4%C2%B0-Journees-doctorales-en-genie-electrique-2023.pdf) (p. 97)
