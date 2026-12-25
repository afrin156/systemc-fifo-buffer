# FIFO Buffer Design Using SystemC

An 8-deep, 8-bit synchronous FIFO with full/empty control logic and a self-checking testbench.

## Features
- Circular buffer with read and write pointers
- Writes ignored when full, reads ignored when empty
- Full/empty are evaluated before the clock edge
- Tests: overflow, underflow, simultaneous read/write, random traffic
- Waveform output in `fifo_waves.vcd` (open with GTKWave)

## Setup (Ubuntu or Windows with WSL)
```bash
sudo apt update
sudo apt install build-essential libsystemc-dev
```
On Windows, run `wsl --install` in an administrator PowerShell, restart, then open the folder with the VS Code **WSL** extension.

## Run
```bash
make run
```
