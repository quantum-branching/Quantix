#include <stdlib.h>

/// This is how much of the block can get used by reading the file
/// This is so that string insertion is cheap on the file
#define INIT_BLOCK_SIZE 2048
/// This is the size of buffer (or block)
#define BLOCK_SIZE 4096

typedef struct block {
	char buffer[BLOCK_SIZE];
	struct block *next;
} block;


/// Creates a new block
block *block__new() {
	return malloc(sizeof(block));
}

/// Returns the last block
block *block__last(block *self) {
	if(self->next) {
		return block__last(self->next);
	}

	return self;
}

/// Inserts a block before next_block
block *block__insert(block *next_block) {
	block *result = malloc(sizeof(block));
	result->next = next_block;
	return result;
}

/// Removes next block from a list
block *block__remove(block *self) {
	block *next = self->next;
	free(self);
	return next;
}

/// Frees the block and all subsequent blocks
void block__free(block *self) {
	if(self->next) {
		block__free(self->next);
	}

	free(self);
}
