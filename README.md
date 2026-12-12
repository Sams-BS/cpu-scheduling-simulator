# CPU Scheduling Simulator

This is my project for CSE325 (Operating Systems) at East West University. It is a menu-based C++ program that simulates four CPU scheduling algorithms. For each one it shows the waiting time of every process, the average waiting time, and a Gantt chart.

I made this to understand how an operating system decides which process gets the CPU next.

## Algorithms

### 1. First Come First Serve (FCFS)
The process that arrives first runs first, like a queue at a shop. It is simple, but a long process at the front makes everyone else wait.

### 2. Shortest Job First (SJF, non-preemptive)
From the processes that have arrived, the one with the smallest burst time runs next. This gives the lowest average waiting time, but long jobs can wait for a long time.

### 3. Round Robin (RR)
Every process gets a fixed time slice (the quantum). If it doesn't finish, it goes to the back of the queue. This is fair, and it is how time-sharing systems work.

### 4. Priority Scheduling (non-preemptive)
The process with the highest priority runs first. In this program, **a lower number means a higher priority** (1 runs before 3).

If two processes are tied, the one that arrived first runs first.

## Features
- A simple menu to pick an algorithm
- You enter arrival time, burst time (and priority for option 4)
- Shows a table of each process's waiting time
- Shows the average waiting time
- Draws a Gantt chart, including IDLE time when the CPU has nothing to run
- Checks input, so typing a letter or 0 doesn't crash it

## How to run

**Code::Blocks (what I used):**
1. Open `cpu_scheduler.cpp` with File > Open
2. Press F9 to build and run

**Terminal with g++:**
```
g++ cpu_scheduler.cpp -o cpu_scheduler
./cpu_scheduler
```
On Windows PowerShell, run `.\cpu_scheduler.exe` instead of the second line.

## Example
Choose 3 (Round Robin), enter 3 processes with these arrival and burst times, and quantum 2:

| Process | Arrival | Burst |
|---------|---------|-------|
| P1      | 0       | 5     |
| P2      | 10      | 3     |
| P3      | 11      | 2     |

Output:
```
Gantt Chart:
-------------------------------
| P1  |IDLE | P2  | P3  | P2  |
-------------------------------
0     5     10    12    14    15
```
Average waiting time: 1.00

## Formula used
```
Waiting Time = Finish Time - Arrival Time - Burst Time
Average Waiting Time = Total Waiting Time / Number of Processes
```

## What I learned
- How different scheduling algorithms affect waiting time
- Why SJF gives the lowest average waiting time
- How Round Robin keeps things fair with a time quantum
- Using structs, vectors and queues in C++

## Made by
Sams Bin Shahadat,
East West University
