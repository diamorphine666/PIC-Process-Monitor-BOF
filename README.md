# PIC Process Monitor BOF

## Overview

An educational project written in C, demonstrating the use of
Position-Independent Code (PIC) within the context of BOF development.

The project uses the Stardust framework, with periodic monitoring
of the explorer.exe process serving as a proof of concept.

## What is PIC?

Position-Independent Code (PIC) is machine code that can execute
at different memory addresses without requiring a fixed base address.

Unlike code that depends on absolute memory addresses, PIC relies
on position-independent references to its internal code and data.

This approach is useful in environments where the memory location
of a program is not known at compile time.

## Implementation

The project consists of two main components:

- **BOF** — the integration layer.
- **Stardust** — the framework providing the PIC infrastructure.

The monitoring logic is implemented within the Stardust component.
It periodically enumerates running Windows processes, identifies
explorer.exe, and reports its process identifier (PID).

The monitoring routine operates in a separate thread.

## Execution Flow

```text
        ┌─────────────────────┐
        │   BOF Integration   │
        └──────────┬──────────┘
                   │
                   ▼
        ┌─────────────────────┐
        │ Stardust Component  │
        │        (PIC)        │
        └──────────┬──────────┘
                   │
                   ▼
        ┌─────────────────────┐
        │   Separate Thread   │
        └──────────┬──────────┘
                   │
                   ▼
        ┌─────────────────────┐
        │ Process Enumeration │◄─────┐
        └──────────┬──────────┘      │
                   │                 │
                   ▼                 │
        ┌─────────────────────┐      │
        │ Filter explorer.exe │      │
        └──────────┬──────────┘      │
                   │                 │
                   ▼                 │
        ┌─────────────────────┐      │
        │    PID Reporting    │      │
        └──────────┬──────────┘      │
                   │                 │
                   ▼                 │
        ┌─────────────────────┐      │
        │   Wait 10 Seconds   ├──────┘
        └─────────────────────┘
```

## Concurrent Execution

The project demonstrates concurrent execution through a separate
worker thread responsible for periodic process monitoring.

The main execution flow and the monitoring routine have separate
responsibilities within the same process.

```text
              Process
                 │
        ┌────────┴────────┐
        ▼                 ▼
   Main Thread       Worker Thread
        │                 │
   Primary tasks     PIC routine
        │                 │
        │            PID monitoring
        │                 │
        ▼                 ▼
      ...           Periodic execution
```

Both threads share the same process address space but have
independent execution contexts.

### Thread Visualization

<img width="623" height="374" alt="изображение" src="https://github.com/user-attachments/assets/6ee8c5ae-2fbe-4cca-abf2-5e13f9ee0fad" />



## Demonstration

<img width="1280" height="556" alt="изображение" src="https://github.com/user-attachments/assets/be9ea445-229a-41e0-810b-a1faf33a88ab" />


## Credits

- Stardust Framework

## Disclaimer

Developed for educational purposes and authorized security research
in controlled laboratory environments.
