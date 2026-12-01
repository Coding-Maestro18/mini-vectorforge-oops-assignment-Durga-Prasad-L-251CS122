# Mini-VectorForge
Mini-VectorForge is a simple vector search engine built in C++17 using object-oriented programming concepts
It allows you to store vectors with unique ID, search for the closest matches using different distance metrics, and save changes to a log file. The log can later be used to restore the engine's state if the program is restarted.

## Problems and Learnings during the building of this assignment
1. I had 0 idea about WAL and about file handling in CPP. Had learnt OOPs from the college course but it was very brief. I am really thankful that I got to learn the same.
2. I also had no idea about the .hpp part. Never even heard of it. I learnt it and it's actually really useful.
3. I initially used 'using namespace std' in all the .hpp files as well. But then later I found out how they worked and fixed it.
4. I was kind of aware about pure virtual functions but had never really used or implemented them before for abstract classes and all that. Also didn't know what exactly the override keyword did.
5. In the main engine.cpp I didn't get an idea on how to go about it and I used AI to give me some ideas and then learn about the arguments argv and argc passed onto main and how they work.
6. I thoroughly understood how real life applications are built using abstract classes (my sister also works as dev. I never really understood her code before. Now cause of this I can atleast partially understand).
7. Initially I didn't understand what you meant by search being independent of the distance metric type. Later I realised that the logic is independent of the metric so we have to make sure all three metrics have like the same parity(like lower values lower distances or vice-versa).
8. I also was not aware about the CMakeLists.txt part. I understood it partially through this assignment
9. Overall I really enjoyed doing this task as there was a lot of learning. At the point that I am writing this I haven't done the bonus task, but will try it before deadline.
10. Kindly forgive if this block was irrelevant. You can carry on for the setup and execution in the later parts.

## Building the Project
You'll need CMake 3.14 or later and a C++17-compatible compiler. GoogleTest is download automatically during the CMake build process.

```bash
cmake -S . -B build
cmake --build build
```

## Running the CLI
Once the project is built, you can start the program using:

```bash
./build/vectorforge [dim] [l2|cosine|dot] [logfile]
```

All three arguments are optional. If you don't provide them, the program uses these defaults:
- Dimension: `3`
- Distance metric: `l2`
- Log file: `vector_forge.log`

The CLI accepts the following commands, one at a time:

| Command | Description |
|---|---|
| `INSERT <id> <v1> ... <vn>` | Adds a new vector or updates an existing one. |
| `DELETE <id>` | Removes a vector. Prints `NOT FOUND` if the ID doesn't exist. |
| `SEARCH <k> <q1> ... <qn>` | Finds the k closest vectors to the given query. |
| `RECOVER` | Restores the engine's state by replaying the log file. |
| `QUIT` | Exits the program. |

### Example

```text
$ ./build/vectorforge 2 l2 demo.log
INSERT a 0 0
INSERT b 1 1
SEARCH 2 0 0
a 0
b 1.41421
```

## Running the Tests
The project includes GoogleTest-based tests for the distance calculations, vector search, updates, deletions, edge cases, and recovery.
You can run the test executable directly:

```bash
./build/vectorforge_tests
```

Or use CTest:
```bash
cd build
ctest
```

## How the Project Is Structured

The project is split into a few classes, with each one handling a specific part of the engine.

| Class | What it does |
|---|---|
| `Distance` | Defines the common interface for distance calculations. Its implementations are `L2Distance`, `CosineDistance`, and `DotDistance`. |
| `VectorIndex` | Defines the interface for storing vectors and searching through them. |
| `FlatIndex` | Implements the index using an `unordered_map` and performs an exact top-k search. |
| `WriteAheadLog` | Records every insertion and deletion in a log file, along with a sequence number. |
| `VectorEngine` | Brings the index, distance metric, and log together. It also handles dimension validation and recovery. |
| `main.cpp` | Handles command-line arguments and reads commands from the user. |

### OOP Concepts Used
A few OOP concepts are used throughout the project:
- **Abstraction and polymorphism:** `Distance` and `VectorIndex` define common interfaces. The engine works with these interfaces rather than depending on specific implementations. This makes it possible to change the distance metric or index without rewriting the engine.
- **Strategy pattern:** The distance calculation is selected at runtime using `choose_dis()`. The search algorithm doesn't need to know which metric is being used; it simply calls `getDistance()`.
- **Composition:** `VectorEngine` contains an index, a distance object, and a WAL. Each component has its own responsibility instead of putting all the functionality into one class.
- **Encapsulation:** Internal data such as the vector map, log file stream, and sequence counter are kept private and accessed through class methods.
- **RAII:** Smart pointers manage the index and distance objects, while the file stream closes automatically when the WAL object is destroyed. Copying the WAL is disabled to avoid accidentally duplicating ownership of the log resource.

## Log File Format

Every insert and delete is recorded in an append-only log file.
For example:
```text
1 INSERT a 0.5 1.25
2 DELETE a
```
Each operation gets an increasing sequence number. Floating-point values are written with 17 significant digits to preserve their values during recovery.
When recovering, the engine reads the log from the beginning and replays the operations in order. Malformed or incomplete lines are skipped.

## Current Limitations and Possible Improvements
1. The current implementation uses a flat index, meaning it checks every stored vector during a search. This gives exact results, but search takes \(O(n \cdot d)\) time, where \(n\) is the number of stored vectors and \(d\) is their dimension.
2. A possible improvement would be to implement a more efficient index, such as HNSW, as another implementation of `VectorIndex`.
3. Another limitation is that recovery replays the entire log file every time. As the log grows, recovery will take longer. This could be improved by periodically saving snapshots of the index and only replaying the log entries written after the latest snapshot.

