// alloc.c

#include "memory/alloc.h"
#include "print.h"

memmanager memmgr;

void meminit() {
    memmgr.free_blocks = (memblock*) memmgr.memory;
    memmgr.free_blocks->next = 0;
    memmgr.free_blocks->size = mempool - block_size;
    memmgr.free_blocks->used = 0;
}

void* memalloc(unsigned int size) {
    memblock* block = memmgr.free_blocks;
    memblock* previous = 0;

    size = (size + block_size - 1) / block_size * block_size;
    while (block) {
        if (block->used || block->size < size) {
            previous = block;
            block = block->next;
            continue;
        }

        if (block->size > size + block_size) {
            memblock* new_block = (memblock*) ((unsigned char*) block + block_size + size);
            new_block->size = block->size - size - block_size;
            new_block->used = 0;
            new_block->next = block->next;
            block->next = new_block;
            block->size = size;
        }

        block->used = 1;
        return (unsigned char*) block + block_size;
    }

    return 0;
}

void memfree(void* ptr) {
    if (!ptr) return;

    memblock* block = (memblock*) ((unsigned char*) ptr - block_size);
    block->used = 0;

    memblock* current = memmgr.free_blocks;

    while (current) {
        if ((unsigned char*) current + block_size + current->size == (unsigned char*) block) {
            current->size += block_size + block->size;
            current->next = block->next;

            return;
        }

        if ((unsigned char*) block + block_size + block->size == (unsigned char*) current) {
            block->size += block_size + current->size;
            block->next = current->next;

            if (memmgr.free_blocks == current) memmgr.free_blocks = block;

            return;
        }

        current = current->next;
    }

    block->next = memmgr.free_blocks;
    memmgr.free_blocks = block;
}