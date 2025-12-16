#ifndef MEM_H
#define MEM_H

#include "mem_types.h"

// Forward declaration of the MemoryManager struct.
// This allows other files to use pointers to MemoryManager without
// knowing its internal implementation details or data members.
struct MemoryManager;

/**
 * Creates a MemoryManager instance.
 * The user of this function is responsible for deallocating the created MemoryManager.
 */
MemoryManager* createMemoryManager();
/**
 * Deallocates the dynamic memory associated with this MemoryManager, including the instance itself.
 * 
 * @param manager The MemoryManager to delete
 */
void deleteMemoryManager(MemoryManager* manager);

/**
 * Adds a block to this memory manager.
 * 
 * If this memory manager is implemented as an array, 
 * you should double the capacity of the array if the array is full.
 * 
 * @param manager The MemoryManager to add the given block to
 * @param block The MemoryBlock to add
 */
void addBlock(MemoryManager* manager, const MemoryBlock& block);
/**
 * Checks if a block exists in the MemoryManager.
 * 
 * Two blocks are equal if `compareBlocks` returns 0.
 * 
 * @param manager The MemoryManager to check for the existence of the block
 * @param block The block to check existence for
 * 
 * @return True if the block exists in the given MemoryManager, false otherwise
 */
bool hasBlock(const MemoryManager* manager, const MemoryBlock& block);
/**
 * Removes the first block equal to the given block.
 * 
 * Again, two blocks are equal if `compareBlocks` returns 0.
 * 
 * If a block is not found, do nothing.
 * 
 * @param manager The MemoryManager to remove the memory blocks from
 * @param block The block to remove
 */
void removeBlock(MemoryManager* manager, const MemoryBlock& block);

/**
 * Sorts the blocks in the memory manager in ascending order.
 * 
 * Blocks are ordered first by their type, then by their address then finally by their size.
 * You should use `compareBlocks` (defined in `mem_types.h`) to order the blocks.
 * 
 * @param manager The memory manager to sort the blocks for
 */
void sortBlocks(MemoryManager* manager);
/**
 * Prints all blocks in the MemoryManager with the given type.
 * 
 * @param manager The manager to print the blocks for
 * @param type The block type to print
 */
void printType(const MemoryManager* manager, BlockType type);
/**
 * Prints all memory blocks of the MemoryManager, sorted by type.
 * 
 * @param manager The manager to print the blocks for
 */
void printMemoryMap(const MemoryManager* manager);

#endif // MEM_H
