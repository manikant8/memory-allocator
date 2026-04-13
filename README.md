# **Custom Memory Allocator from Scratch in C Using sbrk**

# Overview
This project implements a custom dynamic memory allocator in C, mimicking the behavior of standard `malloc` and `free`. It manages heap memory manually using `sbrk()` and maintains a free list for efficient allocation and deallocation.

---

# Features
- Custom `my_malloc()` and `my_free()`
- Free list management using linked list
- Block splitting for efficient memory usage
- Block coalescing to reduce fragmentation
- Memory alignment (4-byte alignment)
- Implemented using low-level system calls (`sbrk`)

---

# Project Structure
memory_allocator/
│
├── src/
│ ├── mymalloc.c
│ └── main.c
│
├── include/
│ └── mymalloc.h
│
├── Makefile
└── README.md

---


---

# How It Works

# Allocation (`my_malloc`)
1. Align requested size
2. Search free list for suitable block (first-fit)
3. If not found → request memory using `sbrk()`
4. Split block if larger than needed
5. Return pointer to usable memory

# Deallocation (`my_free`)
1. Mark block as free
2. Merge adjacent free blocks (coalescing)

---

# How to Run

```bash
make
./test

Sample Output
0 10 20 30 40
