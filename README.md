# CPU Scheduling Simulator

This is my project for CSE325 (Operating System) at East West University. It is a menu-based program in C++ that simulates four CPU scheduling algorithms, shows the waiting time of each process, the average waiting time, and a Gantt chart.

## Algorithms
- First Come First Serve (FCFS)
- Shortest Job First (SJF, non-preemptive)
- Round Robin (RR) with a time quantum you choose
- Priority Scheduling (non-preemptive, lower number = higher priority)

## How to run
I used Code::Blocks. Open `cpu_scheduler.cpp` with File > Open, then press F9 to build and run.

Or with g++ in a terminal:
```
g++ cpu_scheduler.cpp -o cpu_scheduler
./cpu_scheduler
```
On Windows PowerShell the second line is `.\cpu_scheduler.exe`.

## Example
Choose 3 (Round Robin), enter 3 processes with arrival/burst `0 5`, `10 3`, `11 2` and quantum 2:
```
Gantt Chart:
-------------------------------
| P1  |IDLE | P2  | P3  | P2  |
-------------------------------
0     5     10    12    14    15
```
Average waiting time comes out as 1.00.

## Made by
Sams Bin Shahadat
