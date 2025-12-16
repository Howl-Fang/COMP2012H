#ifndef MEM_TYPES_H
#define MEM_TYPES_H

#include <iostream>

/**
 * Enum representing the different types of memory blocks in the program.
 */
enum BlockType { 
    /**
     * The kernel memory block type.
     */
    KERNEL, 
    /**
     * The user memory block type.
     */
     USER, 
     /**
      * The cache memory block type.
      */
     CACHE };

// Struct to represent a single memory block
struct MemoryBlock {
  BlockType type;
  size_t size;
  int address;
};

/**
 * Compares two memory blocks for sorting purposes.
 * The primary sorting key is the type, followed by the address and then the block size.
 *
 * @param block1 The first memory block.
 * @param block2 The second memory block.
 * @return A positive value if block1 is "larger" than block2, a negative value
 * if block1 is "smaller", and 0 if they are equal.
 */
int compareBlocks(const MemoryBlock &block1, const MemoryBlock &block2);

#endif // MEMTYPES_H
