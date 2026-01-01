# Bash Chess Demonstrator

This project is a **Bash-based Chess Simulator** that reads a Portable Game Notation (PGN) file and simulates the game move by move directly in the terminal.

## Features

-   **PGN Parsing**: Extracts metadata and moves from `.pgn` files.
-   **Move Validation**: Supports complex chess moves including:
    -   Castling
    -   En Passant
    -   Pawn Promotion
-   **Interactive/Automated Play**: Can simulate the game step-by-step or automatically.
-   **Board Visualization**: Displays the 8x8 chess board in ASCII format after each move.

## Components

-   `chess_sim.sh`: The main bash script that drives the simulation.
-   `parse_moves.py`: A Python helper script to parse compressed PGN move formats.
-   `pgns/`: Directory containing example PGN games.

## How to Run

### Prerequisites
-   Bash shell
-   Python 3 (for the parser)

### Execution
Run the script by providing a path to a PGN file as an argument:

```bash
./chess_sim.sh pgns/your_game.pgn
```

### Controls
During the simulation (if interactive mode is enabled):
-   `d`: Move forward
-   `a`: Move backward
-   `w`: Go to start
-   `s`: Go to end
-   `q`: Quit
