# Process Management Tournament

This project simulates a **Gladiator Tournament** using Operating System process management concepts. It demonstrates `fork()`, `exec()`, process synchronization with `wait()`, and file I/O.

## Overview

The tournament consists of a main process (the arena) that spawns multiple "Gladiator" child processes. Each gladiator fights against others by reading damage values from opponent files and updating their own health state.

## Mechanism

1.  **Tournament (Parent Process)**:
    -   Forks 4 child processes (Gladiators).
    -   Waits for all children to terminate.
    -   The last process to terminate is declared the winner (simulation of "last man standing").

2.  **Gladiator (Child Process)**:
    -   Reads its attributes (Health, Damage) and opponent order from a config file (e.g., `G1.txt`).
    -   In a loop, it "attacks" opponents by reading their stats and checking damage.
    -   Updates its own status in a log file (e.g., `G1_log.txt`).
    -   Exits when health reaches zero.

## Components

-   `tournament.c`: The main controller program.
-   `gladiator.c`: The code for an individual gladiator process.
-   `G1.txt`, `G2.txt`, etc.: Configuration files defining gladiator stats.

## How to Run

### Compilation
You need to compile both the tournament driver and the gladiator executable.

```bash
gcc -o tournament tournament.c
gcc -o gladiator gladiator.c
```

### Execution
Run the tournament executable:

```bash
./tournament
```

The program will output the winner to the console, and detailed battle logs will be written to `G<id>_log.txt` files.
