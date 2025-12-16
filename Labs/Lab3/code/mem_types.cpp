#include "mem_types.h"

int compareBlocks(const MemoryBlock& block1, const MemoryBlock& block2) {
  if (block1.type != block2.type) {
      // Since we defined the value of the enum constants, this subtraction is well-defined
      return block1.type - block2.type;
  } else if (block1.address != block2.address) {
    return block1.address - block2.address;
  } else {
    return block1.size - block2.size;
  }
}