#include <stdlib.h>
#include <stdio.h>

struct Allocator {
  void *memory_begin;
  void *memory_end;
  void *memory_ptr; 
  void *(*allocator)(struct Allocator *, size_t);
  void (*deallocator)(struct Allocator *, size_t);
};

typedef struct Allocator Allocator;

// Heap Allocator

Allocator HeapAllocator__new(size_t size) {
	void *memory = malloc(size);
	return (Allocator) {memory, memory + size - 1, memory, NULL};
}

// Stack Allocator

void *StackAllocator__push(struct Allocator *allocator, size_t size) {
	void *result = allocator->memory_ptr;

	if(result > allocator->memory_end) {
		#ifdef DEBUG
		puts("StackAllocator::push() - stack pointer is too large!");
		#endif
	
		return NULL;
	}
	
	allocator->memory_ptr = allocator->memory_ptr + size;
	return result;
}

void StackAllocator__pop(struct Allocator *allocator, size_t size) {
	if(allocator->memory_ptr  - size < allocator->memory_begin) {
		#ifdef DEBUG
		puts("StackAllocator::pop() - stack pointer is too low!");
		#endif
	return;
	}

	allocator->memory_ptr -= size;
}

Allocator StackAllocator__new(size_t size) {
  void *memory = malloc(size);
  return (Allocator) {memory, memory + size - 1, memory, StackAllocator__push, StackAllocator__pop};
}

// Arena Allocator
// 
void *ArenaAllocator__allocate(struct Allocator *allocator, size_t size) {
	void *result = allocator->memory_ptr;

	if(result > allocator->memory_end) {
		
		#ifdef DEBUG
		puts("StackAllocator::push() - stack pointer is too large!");
		#endif
		
		return NULL;
	}
}
