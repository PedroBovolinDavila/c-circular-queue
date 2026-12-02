# C Circular Queue

A circular queue implementation in C using dynamic memory allocation.

## About

This project implements a circular queue using a dynamically allocated array. It uses modular arithmetic (`%`) to manage circular indexing, allowing elements to be inserted and removed while reusing available positions in the array.

## Features

- Dynamic memory allocation using `malloc`
- Circular indexing using the modulo operator (`%`)
- Enqueue operation
- Dequeue operation
- Peek operation
- Empty check
- Size retrieval
- Queue display
- Memory deallocation

## Implementation

The queue is implemented using a structure containing:

- `data`: dynamically allocated array
- `capacity`: maximum number of elements
- `start`: index of the first element
- `size`: current number of elements

*Developed for learning and practicing data structures in C.*
