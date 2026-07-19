#include <stdio.h>
#include "arena.h"

int main(void){
    Arena* arena = CreateArena(1024 * 1024); // 1MB reserve 
    if(!arena){
        fprintf(stderr, "CreateArena failed\n");
        return 1;
    }

    void* p = ArenaAlloc(arena, 64);
    if(!p){
        fprintf(stderr, "ArenaAlloc failed\n");
        ArenaRelease(arena);
        return 1;
    }

    ArenaReset(arena);
    ArenaRelease(arena);

    printf("Successfully executed\n");
    return 0;
}
