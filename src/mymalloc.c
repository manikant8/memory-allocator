#include "mymalloc.h"
#include <unistd.h>
#include <stdio.h>

#define ALIGN4(x) (((((x)-1)>>2)<<2)+4)

typedef struct block {
    size_t size;
    int free;
    struct block *next;
} block_t;

#define BLOCK_SIZE sizeof(block_t)

static block_t *free_list = NULL;

/* Find free block, using first fit strategy */
block_t *find_free_block(size_t size) {
    block_t *curr = free_list;
    while (curr) {
        if (curr->free && curr->size >= size)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

/* Request memory from OS */
block_t *request_space(size_t size) {
    block_t *block;
    block = sbrk(0);

    void *request = sbrk(size + BLOCK_SIZE);
    if (request == (void*) -1) // sbrk returns (void*) -1, if fails to allocate memory
        return NULL;

    block->size = size;
    block->free = 0;
    block->next = NULL;

    return block;
}

/* Split block */
void split_block(block_t *block, size_t size) {
    if (block->size <= size + BLOCK_SIZE)
        return;

    block_t *new_block = (block_t *)((char*)block + BLOCK_SIZE + size);

    new_block->size = block->size - size - BLOCK_SIZE;
    new_block->free = 1;
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;
}

/* Coalesce adjacent free blocks */
void merge_blocks() {
    block_t *curr = free_list;

    while (curr && curr->next) {
        if (curr->free && curr->next->free) {
            curr->size += BLOCK_SIZE + curr->next->size;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

void *my_malloc(size_t size) {
    size = ALIGN4(size);

    block_t *block;

    // initially heap is empty, so free_list will be NULL
    if (!free_list) {
        block = request_space(size);  // So, we have to request memory from OS
        if (!block)
            return NULL;
        free_list = block;
    } else {
        block = find_free_block(size);
        if (!block) {
            block_t *last = free_list;
            while (last->next)
                last = last->next;

            block = request_space(size);
            if (!block)
                return NULL;

            last->next = block;
        } else {
            block->free = 0;
            split_block(block, size);
        }
    }

    return (block + 1);
}

void my_free(void *ptr) {
    if (!ptr)
        return;

    block_t *block = (block_t*)ptr - 1;
    block->free = 1;

    merge_blocks();
}