# Physiotherapy Clinic Scheduling Simulator

A C++ discrete-time simulation of a physiotherapy clinic. The project explores custom queues, priority queues and stacks to manage patient arrivals, waiting lists, concurrent treatment resources and completion statistics. It is an educational data structures project, not clinical scheduling software.

## Build and run

Requires a C++17 compiler and, optionally, CMake 3.16+.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/physiotherapy_sim --input input_files/patients1.txt --output build/report.txt --silent
```

With GCC on Linux or macOS, you can also build directly:

```bash
mkdir -p build
g++ -std=c++17 -Iinclude src/*.cpp -o build/physiotherapy_sim
./build/physiotherapy_sim --input input_files/patients1.txt --output build/report.txt --silent
```

For multi-configuration CMake generators, select a configuration (e.g. `--config Release` and `ctest -C Release`) and use the executable under that configuration's directory.

Run from the repository root. Without options, the program uses `input_files/patients1.txt`, writes `outputfile.txt`, and runs silently. Use `--interactive` to inspect queues each timestep (press Enter to continue), or `--help` for options. Use a distinct output path; the report overwrites an existing file at that path.

## Repository layout

| Path | Purpose |
| --- | --- |
| `src/` | Scheduler, patients, resources, queues and console interface implementations |
| `include/` | Headers and data structure templates |
| `input_files/` | Six small sample inputs and the original 500-patient workload |
| `sample_outputs/` | Original example reports, not exact regression expectations |
| `CMakeLists.txt` | Portable build target and sample smoke test |

## Simulation model

At each timestep, patients arrive, early or late patients enter the waiting queues when eligible, completed treatments release resources, probabilistic cancellation/rescheduling events occur, and available resources are assigned. Normal (N) patients require their specified treatment order; recovering (R) patients may use an alternative order based on availability and waiting lists. Treatments are electrotherapy (E), ultrasound (U) and exercise therapy (X, using a gym room with capacity).

## Input format

Example, from `input_files/patients1.txt`:

```text
3 1 2
10 5
10 30
4
N 30 25 3 E 5 U 12 X 10
R 30 35 3 U 6 E 5 X 10
R 50 40 1 X 5
N 40 40 2 X 15 U 10
```

1. Number of E devices, U devices and X rooms.
2. One positive capacity per X room (blank line if there are no X rooms).
3. Cancellation and rescheduling probability parameters (integers 0–100).
4. Number of patients (1–1000, limited by the current finished-patient stack).
5. Each patient: `type PT VT treatment_count treatment duration ...`. PT is the appointment timestep; VT is the arrival timestep. IDs are assigned automatically in file order. Records must be sorted by nondecreasing VT, times and durations must be positive, and each required therapy must be unique and have an available resource type.

## Output and limitations

The report records patient ID, type, appointment/arrival/finish times, waiting and treatment times, cancellation and rescheduling flags, plus aggregates. The simulator uses random events, so outputs may differ between runs when event probabilities are nonzero. The included historical reports are examples, not golden test files. The smoke test checks that a small run completes; it does not establish scheduling optimality or clinical correctness.

The original scheduling rules and custom data structure implementations have been retained. No license was provided with the original project.
