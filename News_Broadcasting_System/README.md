# News Broadcasting System

This project is a concurrent programming simulation of a news broadcasting system using the **Producer-Consumer** pattern. It demonstrates thread synchronization, bounded buffers, and message passing between multiple components.

## Project Structure

The system simulates the flow of news items from generation to display through a pipeline of threads:

1.  **Producers**: Generate news items of different types (SPORTS, NEWS, WEATHER).
2.  **Dispatcher**: Consumes items from Producers and routes them to specific queues based on their type.
3.  **CoEditors**: Process items from their respective category queues (Sports CoEditor, News CoEditor, Weather CoEditor).
4.  **ScreenManager**: Collects processed items from all CoEditors and displays them to the screen (stdout).

## Components

-   `Producer.c++`: Generates random news strings.
-   `Dispatcher.c++`: Sorts incoming messages.
-   `CoEditor.c++`: "Edits" the messages (simulated by a short sleep) and forwards them.
-   `ScreenManager.c++`: Prints the final stream.
-   `Bounded_Buffer.c++`: A thread-safe queue implementation using semaphores and mutexes.

## How to Run

### prerequisites
-   A C++ compiler (g++)
-   Make

### Compilation
To compile the project, run the following command in the terminal:

```bash
make
```

### Execution
After compilation, run the executable:

```bash
./ex4.out
```

(Note: You may need to provide a configuration file if the implementation requires it, typically `config.txt`).

## Technical details
- The system uses **pthreads** or **std::thread** for concurrency.
- Synchronization is managed via **semaphores** and **mutexes** to ensure thread safety in the `Bounded_Buffer`.
