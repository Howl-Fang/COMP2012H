#include "mem.h"
#include "mem_types.h"

/**
 * Class representing a single node in the linked list.
 */
struct MemoryNode {
  /**
   * The memory block stored by this node.
   */
  MemoryBlock block;
  /**
   * A pointer to the next node in the linked list.
   */
  MemoryNode* next;
};

struct MemoryManager {
  /**
   * The head node of the linked list.
   */
  MemoryNode* head;
  /**
   * The tail node of the linked list.
   */
  MemoryNode* tail;
};

MemoryManager* createMemoryManager() {
  MemoryManager* manager = new MemoryManager;
  manager->head = nullptr;
  manager->tail = nullptr;
  return manager;
}

void deleteMemoryManager(MemoryManager* manager) {
  if (manager) {
    MemoryNode* current = manager->head;
    while (current != nullptr) {
      MemoryNode* next = current->next;
      delete current;
      current = next;
    }
    delete manager;
  }
}

void printType(const MemoryManager* manager, BlockType type) {
  MemoryNode* current = manager->head;
  while (current != nullptr) {
    if (current->block.type == type) {
      std::cout << "Block at 0x" << std::hex << current->block.address << ": "
                << std::dec << current->block.size << " bytes\n";
    }
    current = current->next;
  }
}

void printMemoryMap(const MemoryManager* manager) {
  std::cout << "Kernel blocks:\n";
  printType(manager, KERNEL);
  std::cout << "\nUser blocks:\n" ;
  printType(manager, USER);
  std::cout << "\nCache blocks:\n";
  printType(manager, CACHE);
}

// --- STUDENT IMPLEMENTATION STARTS HERE ---
void addBlock(MemoryManager* manager, const MemoryBlock& block) {
  // Write your code here!
  
  // MemoryNode tmp;
  // tmp.block = block;
  // tmp.next = nullptr;

  // // in case of first node
  // if(manager->head == nullptr){
  //   manager->head = &tmp;
  //   manager->tail = &tmp;
  //   return;
  // }

  // manager->tail->next = &tmp;
  // manager->tail = &tmp;
  MemoryNode *tmp = new MemoryNode;
  tmp->block = block;
  tmp->next = nullptr;

  // in case of first node
  if(manager->head == nullptr){
    manager->head = tmp;
    manager->tail = tmp;
    return;
  }

  manager->tail->next = tmp;
  manager->tail = tmp;
}

bool operator==(const MemoryBlock& MB1, const MemoryBlock& MB2){
  // define == for memory blocks

  if(MB1.address != MB2.address) return false;
  if(MB1.size != MB2.size) return false;
  if(MB1.type != MB2.type) return false;

  return true;
}

bool hasBlock(const MemoryManager* manager, const MemoryBlock& block) {
  // Write your code here!
  MemoryNode* tmp = manager->head;
  // while(manager->head != nullptr){
  while(tmp != nullptr){
    // tmp = manager->head;
    if(block == (*tmp).block){
      return true;
    }
    tmp = tmp->next;

    // if(tmp == nullptr) break;
  }
  return false;
}

void removeBlock(MemoryManager* manager, const MemoryBlock& block) {
  // MemoryNode* current = manager->head;
  // Write your code here!

  // from hasBlock()
  MemoryNode *tmp = manager->head, *previous = nullptr;
  // while(manager->head != nullptr){
  while(tmp != nullptr){
    // tmp = manager->head;
    if(block == (*tmp).block){
      // return true;
      // in case that: first or last one to be deleted or only one in manager and to be deleted
      if(previous == nullptr){
        manager->head = tmp->next;
      }else previous->next = tmp->next;
      if(tmp->next == nullptr){
        manager->tail = previous;
      }
      delete tmp;
      return;
    }
    previous = tmp;
    tmp = tmp->next;

    // if(tmp == nullptr) break;
  }
  return;
}

int numBlocks(const MemoryManager* manager){
  int n=0;
  MemoryNode* tmp = manager->head;
  // while(manager->head != nullptr){
  while(tmp != nullptr){
    n++;
    tmp = tmp->next;
  }
  return n;
}

// void sortBlocks(MemoryManager* manager) {
//   // Write your code here!
//   int i, n;
//   MemoryNode *tmp=nullptr, *previous=nullptr, *current=nullptr, *prep=nullptr;
//   MemoryNode start;
//   if(numBlocks(manager)==0) return;

//   for(n=numBlocks(manager) - 1; n>0; n--){
//     // initialize
//     previous = manager->head;
//     current = previous->next;
//     start.next = manager->head;
//     prep = &start;
//     for(i=0; i<n; i++){
//       // if(previous->block.type > current->block.type){
//       //   prep->next = current;
//       //   previous->next = current->next;
//       //   current->next = previous;
//       // }else if(previous->block.type == current->block.type &&
//       //           previous->block.address > current->block.address){
//       //   prep->next = current;
//       //   previous->next = current->next;
//       //   current->next = previous;
//       // }else if(previous->block.type == current->block.type &&
//       //           previous->block.address == current->block.address &&
//       //           previous->block.size > current->block.size){
//       //   prep->next = current;
//       //   previous->next = current->next;
//       //   current->next = previous;
//       // }
//       if(compareBlocks(previous->block, current->block)>0){
//         prep->next = current;
//         previous->next = current->next;
//         current->next = previous;
//       }
//       if(i == 0){
//         manager->head = prep->next;
//       }else if(i == n-1){
//         manager->tail = current;
//       }
//       tmp = current->next;
//       prep = previous;
//       previous = current;
//       current = tmp;
//     }
//   }
// }
/////////////////////////////////////


MemoryNode* sortedMerge(MemoryNode* a, MemoryNode* b) {
    MemoryNode* result = nullptr;

    if (a == nullptr) {
        return b;
    } else if (b == nullptr) {
        return a;
    }

    if (compareBlocks(a->block, b->block) <= 0) {
        result = a;
        result->next = sortedMerge(a->next, b);
    } else {
        result = b;
        result->next = sortedMerge(a, b->next);
    }
    return result;
}

void split(MemoryNode* source, MemoryNode** frontRef, MemoryNode** backRef) {
    if (source == nullptr || source->next == nullptr) {
        *frontRef = source;
        *backRef = nullptr;
        return;
    }

    MemoryNode* slow = source;
    MemoryNode* fast = source->next;

    while (fast != nullptr) {
        fast = fast->next;
        if (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *frontRef = source;
    *backRef = slow->next;
    slow->next = nullptr;
}

void mergeSort(MemoryNode** headRef) {
    MemoryNode* head = *headRef;
    if (head == nullptr || head->next == nullptr) {
        return;
    }

    MemoryNode* a;
    MemoryNode* b;
    split(head, &a, &b);

    mergeSort(&a);
    mergeSort(&b);

    *headRef = sortedMerge(a, b);
}

void sortBlocks(MemoryManager* manager) {
    if (manager == nullptr || manager->head == nullptr) {
        return;
    }

    mergeSort(&(manager->head));

    MemoryNode* current = manager->head;
    while (current != nullptr && current->next != nullptr) {
        current = current->next;
    }
    manager->tail = current;
}
/////////////////////////////////////

// static MemoryNode* getMid(MemoryNode* head) {
//     if (head == nullptr || head->next == nullptr) {
//         return head;
//     }
//     MemoryNode* slow = head;
//     MemoryNode* fast = head->next;

//     while (fast != nullptr && fast->next != nullptr) {
//         slow = slow->next;
//         fast = fast->next->next;
//     }
//     return slow;
// }

// static MemoryNode* merge(MemoryNode* left, MemoryNode* right, MemoryNode** tail) {
//     MemoryNode dummy;
//     MemoryNode* cur = &dummy;

//     while (left != nullptr || right != nullptr) {
//         if (left == nullptr) {
//             cur->next = right;
//             cur = right;
//             right = right->next;
//         } else if (right == nullptr) {
//             cur->next = left;
//             cur = left;
//             left = left->next;
//         } else {
//             if (compareBlocks(left->block, right->block) <= 0) {
//                 cur->next = left;
//                 cur = left;
//                 left = left->next;
//             } else {
//                 cur->next = right;
//                 cur = right;
//                 right = right->next;
//             }
//         }
//     }

//     *tail = cur;
//     return dummy.next;
// }

// static MemoryNode* mergeSortHelper(MemoryNode* head, MemoryNode** tail) {
//     if (head == nullptr) {
//         *tail = nullptr;
//         return nullptr;
//     }
//     if (head->next == nullptr) {
//         *tail = head;
//         return head;
//     }

//     MemoryNode* mid = getMid(head);
//     MemoryNode* rightHead = mid->next;
//     mid->next = nullptr;

//     MemoryNode* leftTail = nullptr;
//     MemoryNode* rightTail = nullptr;

//     MemoryNode* leftHead = mergeSortHelper(head, &leftTail);
//     MemoryNode* rightHeadSorted = mergeSortHelper(rightHead, &rightTail);

//     MemoryNode* mergedTail = nullptr;
//     MemoryNode* mergedHead = merge(leftHead, rightHeadSorted, &mergedTail);

//     *tail = mergedTail;
//     return mergedHead;
// }

// void sortBlocks(MemoryManager* manager) {
//     if (manager == nullptr) {
//         return;
//     }
//     MemoryNode* newTail = nullptr;
//     manager->head = mergeSortHelper(manager->head, &newTail);
//     manager->tail = newTail;
// }
// --- STUDENT IMPLEMENTATION ENDS HERE ---