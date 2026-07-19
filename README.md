# Arena Allocator

A small educational project demonstrating how an **arena allocator** works using operating system-level memory reservation and commitment.

- **Purpose:** Educational code intended for learning and experimentation.
- **Build:** Using Make (internally uses CMake):

```bash
make
./build/arena-allocator
```

Or directly with CMake:

```bash
cmake -S . -B build
cmake --build build -- -j
./build/arena-allocator
```

**Entry point:** `src/main.c`  
**Public header:** `include/arena.h`