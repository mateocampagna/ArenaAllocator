#ifndef ARENA_H
#define ARENA_H

#include <stdlib.h>
#include <stddef.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

// OS page size
size_t get_page_size(void);

#define PAGE_SIZE get_page_size()

struct Arena {
    char* base_ptr;          // Start of the reservation
    size_t reserved_size;    // Total size (e.g., 1GB)
    size_t committed_size;   // Currently committed memory
    size_t current_offset;   // Bump pointer
};

typedef struct Arena Arena;

// create arena -> reserves virtual adress space
Arena* CreateArena(size_t reserve_size);

// allocation
void* ArenaAlloc(Arena* arena, size_t size);

// reset / release
void ArenaReset(Arena* arena);
void ArenaRelease(Arena* arena);

#endif // ARENA_H
