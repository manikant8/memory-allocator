# Custom Memory Allocator in C

## 🚀 Overview
This project implements a custom dynamic memory allocator in C, mimicking the behavior of standard `malloc` and `free`. It manages heap memory manually using `sbrk()` and maintains a free list for efficient allocation and deallocation.

---

## 🧠 Features
- Custom `my_malloc()` and `my_free()`
- Free list management using linked list
- Block splitting for efficient memory usage
- Block coalescing to reduce fragmentation
- Memory alignment (4-byte alignment)
- Implemented using low-level system calls (`sbrk`)

---

## 🏗️ Project Structure
