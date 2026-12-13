# Stratos

A C++ desktop console application for air traffic control and mid-air collision prevention, built for **CS201 (Data Structures)** at **Ahram Canadian University**.

## Features

- **Flight Management:** Add, remove, and search active flights by flight ID.
- **20x20 ASCII Radar:** Displays live aircraft positions on a 20x20 sector grid and flags conflicting flights with `[!]`.
- **Collision Detection & Resolution:** Detects aircraft within `dx <= 2`, `dy <= 2`, and `altDiff < 1000` ft, and resolves conflicts by raising the lower-priority flight by `+2000` ft.
- **Priority Landing Queue:** Schedules landings by urgency (`1` Emergency, `2` High, `3` Normal) and lowest ETA.
- **Multi-Attribute Sorting:** Displays all flights sorted by Flight ID, Altitude, ETA, Speed, or Priority.

## Data Structures (No STL Containers)

| Structure | File | Role | Time Complexity |
| :--- | :--- | :--- | :--- |
| `AVLTree` (extends `BST`) | `AVLTree.h` | Store, search, insert, and remove flights by ID | $O(\log n)$ |
| `PriorityQueue` (`Heap`) | `PriorityQueue.h` | Order flights for landing by priority and ETA | $O(\log n)$ |
| `LinkedList` | `LinkedList.h` | Store active collision alerts and collect flights | $O(1)$ append |
| `genericSort` | `GenericSort.h` | Sort flights by any selected attribute | $O(n^2)$ |

## Project Structure & Branches

| File | Branch | Responsibility |
| :--- | :--- | :--- |
| `Flight.h` | `main` | `Flight` and `CollisionAlert` structs |
| `GenericSort.h` | `sort` | Multi-attribute sorting |
| `PriorityQueue.h` | `pqueue` | Binary `Heap` and `PriorityQueue` |
| `ConsoleUI.h`, `main.cpp` | `ui` | Console menu, input validation, and flight table |
| `AVLTree.h` | `avl` | `TreeNode`, `BST`, and `AVLTree` with rotations |
| `LinkedList.h` | `list` | `Node` and `LinkedList` |
| `AirspaceSystem.h` | `system` | Core airspace engine and collision detection |
| `ConsoleUI.h`, `AirspaceSystem.h` | `radar` | 20x20 ASCII radar (`displayRadar`) and sample data |

## Build & Run

```bash
g++ -std=c++11 main.cpp -o stratos.exe
./stratos.exe
```
