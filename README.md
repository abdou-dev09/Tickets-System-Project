# TicketsQueueProject

A lightweight, console-based C++ application for managing a FIFO (First-In, First-Out) ticket queue system. Designed with clean Object-Oriented Programming (OOP) principles and modular header-only libraries for date and string handling.

## Project Structure

- `TicketsQueueProject.h` — Core queue management logic for issuing, tracking, and serving tickets.
- `clsDate.h` — Custom date and timestamp utility class.
- `ClsString.h` — Custom string manipulation utility class.
- `main.cpp` — Application entry point demonstrating the ticket queue workflow.

## Getting Started

### Compile & Run
```bash
g++ main.cpp -o TicketsQueueProject
./TicketsQueueProject
```
### Features
- Modular, header-only C++ architecture.
- Built-in date/time and string utilities (clsDate.h, ClsString.h) with no external dependencies.
- Standard console I/O execution compatible with Linux and Windows compilers.