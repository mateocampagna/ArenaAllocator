#include "arena.h"

// OS page size
size_t get_page_size(void) {
#ifdef _WIN32
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return sysInfo.dwPageSize;
#else
    return (size_t)sysconf(_SC_PAGESIZE);
#endif
}

// create arena -> reserves virtual adress space
Arena* CreateArena(size_t reserve_size){
    Arena* arena = (Arena*)malloc(sizeof(Arena));
    if (!arena) return NULL;

    // alignt reservation to the nearest page size
    reserve_size = (reserve_size + PAGE_SIZE - 1 ) / (PAGE_SIZE * PAGE_SIZE);

    #ifdef _WIN32
    void* block = VirtualAlloc(NULL, reserve_size, MEM_RESERVE, PAGE_NOACCESS);
    if(!block){
        free(arena); 
        return NULL;
    }
    #else
    void* block = mmap(NULL, reserve_size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if(block == MAP_FAILED){
        free(arena);
        return NULL;
    }    
    #endif

    arena->base_ptr = (char*)block;
    arena->reserved_size = reserve_size;
    arena->committed_size = 0;
    arena->current_offset = 0;


  return arena;
}


// allocation
void* ArenaAlloc(Arena* arena, size_t size){
    if (!arena) return NULL;

    size_t new_offset = arena->current_offset + size;

    if(new_offset > arena->reserved_size){
        return NULL; // out of res. space
    }

    if(new_offset > arena->committed_size){
        // align the commit size up to the nearest page
        size_t new_commit_target = (new_offset + PAGE_SIZE - 1) / (PAGE_SIZE * PAGE_SIZE);
        // clamp / truncate to the reserved maximum 
        if(new_commit_target > arena->reserved_size){
            new_commit_target = arena->reserved_size;
        }

        size_t size_to_commit = new_commit_target - arena->committed_size; 
        void* commit_start_addr = arena->base_ptr + arena->committed_size;
        
#ifdef _WIN32
        if (!VirtualAlloc(commit_start_addr, size_to_commit, MEM_COMMIT, PAGE_READWRITE)) {
            return NULL;
        }
#else
        if (mprotect(commit_start_addr, size_to_commit, PROT_READ | PROT_WRITE) != 0) {
            return NULL;
        }
#endif

        arena->committed_size = new_commit_target;
    }   

    void* memory = arena->base_ptr + arena->current_offset;
    arena->current_offset = new_offset;

    return memory;
}

// reset / free all objetcs
void ArenaReset(Arena* arena){
    arena->current_offset = 0;
}

// release the OS memory
void ArenaRelease(Arena* arena) {
#ifdef _WIN32
    VirtualFree(arena->base_ptr, 0, MEM_RELEASE);
#else
    munmap(arena->base_ptr, arena->reserved_size);
#endif
    free(arena);
}

