#include "mem.h"
#include "mem_types.h"

#define INITIAL_CAPACITY 10

// This is the implementation of the MemoryManager struct for arrays.
struct MemoryManager {
  /**
   * The memory blocks stored by this MemoryManager.
   */
  MemoryBlock* blocks;
  /**
   * The number of blocks stored by this MemoryManager.
   */
  int numBlocks;
  /**
   * The capacity of this MemoryManager.
   */
  int capacity;
};

MemoryManager* createMemoryManager() {
  MemoryManager *manager = new MemoryManager;
  manager->blocks = new MemoryBlock[INITIAL_CAPACITY];
  manager->numBlocks = 0;
  manager->capacity = INITIAL_CAPACITY;
  return manager;
}

void deleteMemoryManager(MemoryManager* manager) {
  if (manager) {
    delete[] manager->blocks;
    delete manager;
  }
}

void addBlock(MemoryManager* manager, const MemoryBlock& block) {
  if (manager->numBlocks >= manager->capacity) {
    // Double the capacity if full
    int newCapacity = manager->capacity * 2;
    MemoryBlock *newBlocks = new MemoryBlock[newCapacity];

    // Copy existing blocks to new array
    for (int i = 0; i < manager->numBlocks; i++) {
      newBlocks[i] = manager->blocks[i];
    }

    // Delete old array and update pointer
    delete[] manager->blocks;
    manager->blocks = newBlocks;
    manager->capacity = newCapacity;
  }
  manager->blocks[manager->numBlocks] = block;
  manager->numBlocks++;
}

bool hasBlock(const MemoryManager* manager, const MemoryBlock& block) {
  for (int i = 0; i < manager->numBlocks; i++) {
    if (compareBlocks(manager->blocks[i], block) == 0) {
      return true;
    }
  }
  return false;
}


void printType(const MemoryManager* manager, BlockType type) {
  for (int i = 0; i < manager->numBlocks; i++) {
    if (manager->blocks[i].type == type) {
      std::cout << "Block at 0x" << std::hex << manager->blocks[i].address << ": "
                << std::dec << manager->blocks[i].size << " bytes\n";
    }
  }
}

void printMemoryMap(const MemoryManager *manager) {
  std::cout << "Kernel blocks:\n";
  printType(manager, KERNEL);
  std::cout << "\nUser blocks:\n" ;
  printType(manager, USER);
  std::cout << "\nCache blocks:\n";
  printType(manager, CACHE);
}

// --- STUDENT IMPLEMENTATION STARTS HERE ---
void removeBlock(MemoryManager* manager, const MemoryBlock& block) {
  // Write your code here!

  if(!hasBlock(manager, block)) return;

  // for(int i=0; i<manager->numBlocks; i++){
  //   delete[] manager->blocks;
  // }

  // delete[] manager->blocks;
  int i;
  for (i=0; i<manager->numBlocks; i++) {
    if (compareBlocks(manager->blocks[i], block) == 0) {
      break;
    }
  }
  // delete manager->blocks[i];
  for(i++;i<manager->numBlocks;i++){
    manager->blocks[i-1] = manager->blocks[i];
  }
  // manager->blocks[i] = nullptr;
  manager->numBlocks--;
  // return false;

}

// void compareSwapBlocks()

void sortBlocks(MemoryManager* manager) {
  // Write your code here!

  int i, n;
  MemoryBlock tmp;

  for(n=manager->numBlocks - 1; n>0; n--){
    for(i=0; i<n; i++){
      // if(manager->blocks[i].type > manager->blocks[i+1].type){
      //   tmp = manager->blocks[i];
      //   manager->blocks[i] = manager->blocks[i+1];
      //   manager->blocks[i+1] = tmp;
      // }else if(manager->blocks[i].type == manager->blocks[i+1].type &&
      //           manager->blocks[i].address > manager->blocks[i+1].address){
      //   tmp = manager->blocks[i];
      //   manager->blocks[i] = manager->blocks[i+1];
      //   manager->blocks[i+1] = tmp;
      // }else if(manager->blocks[i].type == manager->blocks[i+1].type &&
      //           manager->blocks[i].address == manager->blocks[i+1].address &&
      //           manager->blocks[i].size > manager->blocks[i+1].size){
      //   tmp = manager->blocks[i];
      //   manager->blocks[i] = manager->blocks[i+1];
      //   manager->blocks[i+1] = tmp;
      // }
      if(compareBlocks(manager->blocks[i], manager->blocks[i+1])>0){
        tmp = manager->blocks[i];
        manager->blocks[i] = manager->blocks[i+1];
        manager->blocks[i+1] = tmp;
      }
    }
  }
}

// --- STUDENT IMPLEMENTATION ENDS HERE ---