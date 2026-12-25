# systemc-fifo-buffer
# FIFO Buffer Design Using SystemC

A model of an 8-deep, 8-bit synchronous FIFO (First-In First-Out) buffer, simulating how hardware stores and transfers data.

## Technologies
C++, SystemC, Object-Oriented Programming

## Features
- Circular buffer with read and write pointers
- Full and empty flags
- Writes are ignored when full, reads are ignored when empty
- Synchronous, active-low reset
- Waveform output (`fifo_waves.vcd`)

## Project Structure
- `src/fifo.h`: FIFO design
- `src/main.cpp`: self-checking testbench
- `Makefile`: build and run commands

## How to Run (Ubuntu or WSL)
```bash
sudo apt install build-essential libsystemc-dev
make run
```

## Tests
1. Fill the FIFO, then overflow
2. Drain the FIFO, then underflow
3. Simultaneous read and write
4. Random traffic

## Result
```
Checks: 1623, Errors: 0
TEST PASSED
```

## What I Learned
- How read and write pointers wrap around in a circular buffer
- How to check a design against a reference model
