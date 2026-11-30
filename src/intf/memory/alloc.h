// alloc.h

#pragma once

#define mempool 0xF00000
#define block_size sizeof(memblock)

typedef struct memblock {
    struct memblock* next;
    unsigned int size;
    unsigned char used;
} memblock;

typedef struct {
    memblock* free_blocks;
    unsigned int memory[mempool];
} memmanager;

void meminit();
void* memalloc(unsigned int size);
void memfree(void* ptr);