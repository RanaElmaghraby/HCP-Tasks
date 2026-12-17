# High Performance Computing (HPC) Tasks

This repository contains practical tasks for the HPC course.

## The file `All Sections About MPI` includes all practical examples and task codes:

**1.✅** Test 1 – Print Message

**2.✅** Point-to-Point Communication

**3.✅** Ping Pong – 3 Versions

**4.✅** Ring Communication – 2 Versions

**5.✅** One Sender, Four Receivers

**6.✅** Broadcast

**7.✅** Parallel Summation Equal Process - 3 Versions

**8.✅** Parallel Summation Unequal Process - 2 Versions

-----------------------------------------------------------------------------------------------------------------------------

## Task 1️⃣: CPU Cache Levels & Policies
A report covering CPU cache hierarchy (L1-L3), inclusion policies, and write operations.
**Report:** `Task1_Cache_Levels.pdf`

## Task 2️⃣: Matrix Traversal Performance
Comparing execution time between row-by-row (`row.c`) and column-by-column (`col.c`) matrix traversal without compiler optimization.
- **Compile:** `gcc -O0 row.c -o row` and `gcc -O0 col.c -o col`
- **Run & Measure:** `time ./row` and `time ./col`
**Report:** `time_report.pdf`

## Task 3️⃣: Loop Unrolling Technique
A report discussing the loop unrolling technique, its impact on execution performance, and Instruction-Level Parallelism (ILP).
**Report:** `Task3_Loop Unrolling.pdf`

## Task 4️⃣: Ring Communication
Organized in a closed circular pipeline
**Report:** `Task4_Ring_v1_v2`

## Task 5️⃣: Unequal Parallel Sum
Handles manually unequal data distribution among MPI processes.
**Report:** Task5_Unequal_Parallel_Sum


-----------------------------------------------------------------------------------------------------------------------------




Rana Elmaghraby
