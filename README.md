# DroneSMS

DroneSMS is a C++ research prototype for an interactive drone light show that aims to display user-submitted messages in the air. Its current focus is managing the movement of drones between a waiting queue and a display formation, with queue balancing and reentry collision detection.

## Features

- Queue management for drones entering and leaving the display.
- Neighboring-row reassignment based on queue deficits.
- Three-dimensional drone position representation.
- Distance-based collision detection during queue reentry.
- Secondary waiting queue for drones unable to safely reenter the primary queue.

## System Design

The intended drone circulation process is:

```mermaid
flowchart LR
    A[Primary queue] --> B[Display formation]
    B --> C{Reentry collision detected?}
    C -->|No| D[Queue balancing]
    D --> A
    C -->|Yes| E[Secondary waiting queue]
    E -->|When space is available| A
```

The prototype considers six primary queue rows for balancing and a seventh row for secondary-queue reentry. The distance threshold in the collision detection code is 0.3 meters.

## Project Structure

| File | Description |
| --- | --- |
| `main.cpp` | Entry point; creates a DroneSMS instance with 20 drones and a deficit threshold of 3. |
| `DroneSMS.h` / `DroneSMS.cpp` | Primary queue management, queue balancing, and position-command interface. |
| `ReentryCollision.h` / `ReentryCollision.cpp` | Three-dimensional positions, boundaries, distance-based collision checks, and secondary queue logic. |
| `CMakeLists.txt` | CMake build configuration. |

## Build and Run

### Requirements

- C++11 or later compiler
- CMake 3.15 or later
- Git

```bash
git clone https://github.com/chang4oh/DroneSMS.git
cd DroneSMS
cmake -S . -B build
cmake --build build
```

Run the executable on Linux or macOS:

```bash
./build/my_program
```

On Windows, run `build/my_program.exe` (or `build/Debug/my_program.exe` when using a multi-configuration generator such as Visual Studio).

> **Development status:** The prototype builds with a C++11-compatible compiler. The movement function remains a placeholder, queue counts start at zero until populated with actual drone counts, and the entry point does not yet execute a complete drone show. The collision and queue logic requires further simulation and validation before physical deployment.

## Future Development

- Complete queue initialization, balancing, and reentry logic.
- Develop drone movement and collision avoidance algorithms.
- Integrate message-to-character formation generation.
- Visualize drone movement and queue transitions in simulation.
- Validate flight constraints before physical drone deployment.

## Author

**Chang Oh**
