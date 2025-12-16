#include "mem.h"
#include "mem_types.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

// Helper function to create a MemoryBlock for demonstration
MemoryBlock create_block(BlockType type, size_t size, int address) {
  MemoryBlock block;
  block.type = type;
  block.size = size;
  block.address = address;
  return block;
}

// Function to convert string to BlockType
BlockType stringToBlockType(const std::string& typeStr) {
  if (typeStr == "0" || typeStr == "KERNEL") {
    return KERNEL;
  } else if (typeStr == "1" || typeStr == "USER") {
    return USER;
  } else if (typeStr == "2" || typeStr == "CACHE") {
    return CACHE;
  }
  throw std::invalid_argument("Invalid block type: " + typeStr);
}

// Function to parse hexadecimal string to int
int parseHexAddress(const std::string& addrStr) {
  int addr;
  std::stringstream ss;
  ss << std::hex << addrStr;
  if (!(ss >> addr)) {
    throw std::invalid_argument("Invalid hexadecimal address: " + addrStr);
  }
  return addr;
}

// Trim whitespace from string
std::string trim(const std::string& str) {
  size_t start = str.find_first_not_of(" \t");
  if (start == std::string::npos)
    return "";
  size_t end = str.find_last_not_of(" \t");
  return str.substr(start, end - start + 1);
}

// Parse a block from string "type,size,address"
MemoryBlock parseBlock(const std::string& line, int lineNumber) {
  std::stringstream ss(line);
  std::string typeStr, sizeStr, addrStr;

  if (!std::getline(ss, typeStr, ','))
    throw std::invalid_argument("Missing type");
  if (!std::getline(ss, sizeStr, ','))
    throw std::invalid_argument("Missing size");
  if (!std::getline(ss, addrStr, ','))
    throw std::invalid_argument("Missing address");

  // Trim whitespace
  typeStr = trim(typeStr);
  sizeStr = trim(sizeStr);
  addrStr = trim(addrStr);

  // Convert to appropriate types
  BlockType type = stringToBlockType(typeStr);
  size_t size = std::stoul(sizeStr);
  int addr = parseHexAddress(addrStr);

  return create_block(type, size, addr);
}

void print_help_message() {
  std::cout << "=== Memory Manager Command Interface ===\n";
  std::cout << "Supported commands:\n";
  std::cout << "  ADD <type>,<size>,<address>    - Add a memory block\n";
  std::cout << "  REMOVE <type>,<size>,<address> - Remove a memory block\n";
  std::cout << "  HAS <type>,<size>,<address>    - Check if block exists\n";
  std::cout << "  SORT                           - Sort blocks by address, then size\n";
  std::cout << "  PRINT                          - Print memory map\n";
  std::cout << "  HELP                           - Show this help message\n";
  std::cout << "  QUIT                           - Exit program\n";
}

// Execute commands from standard input
void executeCommands(MemoryManager* manager) {
  std::string line;
  int lineNumber = 0;

  print_help_message();
  std::cout << "\n";
  std::cout << "For types, you can use: 0 = KERNEL, 1 = USER, 2 = CACHE (or use the names directly)\n";
  std::cout << "Example: ADD 0,4096,1000\n";
  std::cout << "Example: REMOVE KERNEL,4096,1000\n";
  std::cout << "\n";

  while (true) {
    std::cout << "> ";
    if (!std::getline(std::cin, line)) {
      break; // EOF (Ctrl+D)
    }

    lineNumber++;

    // Skip empty lines and comments
    if (line.empty()) {
      continue;
    } else if (line[0] == '#') {
      continue;
    }

    std::stringstream ss(line);
    std::string command;
    ss >> command;

    // Convert command to uppercase for case-insensitive comparison
    std::transform(command.begin(), command.end(), command.begin(), ::toupper);

    try {
      if (command == "ADD") {
        std::string blockStr;
        std::getline(ss, blockStr);
        blockStr = trim(blockStr);

        MemoryBlock block = parseBlock(blockStr, lineNumber);
        addBlock(manager, block);
        std::cout << "Added block: type=" << block.type
                  << ", size=" << block.size << ", address=0x" << std::hex << block.address
                  << std::dec << "\n";
      } else if (command == "REMOVE") {
        std::string blockStr;
        std::getline(ss, blockStr);
        blockStr = trim(blockStr);

        MemoryBlock block = parseBlock(blockStr, lineNumber);
        if (hasBlock(manager, block)) {
          removeBlock(manager, block);
          std::cout << "Removed block: type=" << block.type
                    << ", size=" << block.size << ", address=" << block.address
                    << "\n";
        } else {
          std::cout << "Block not found: type=" << block.type
                    << ", size=" << block.size << ", address=" << block.address
                    << "\n";
        }
      } else if (command == "HAS") {
        std::string blockStr;
        std::getline(ss, blockStr);
        blockStr = trim(blockStr);

        MemoryBlock block = parseBlock(blockStr, lineNumber);
        bool exists = hasBlock(manager, block);
        std::cout << (exists ? "✓" : "✗") << " Block "
                  << (exists ? "exists" : "does not exist")
                  << ": type=" << block.type << ", size=" << block.size
                  << ", address=" << block.address << "\n";
      } else if (command == "SORT") {
        sortBlocks(manager);
        std::cout << "Memory blocks sorted by type, then by address then size.\n";
      } else if (command == "PRINT") {
        std::cout << "=== Memory Map ===\n";
        printMemoryMap(manager);
        std::cout << "==================\n";
      } else if (command == "HELP") {
        print_help_message();
      } else if (command == "QUIT" || command == "EXIT") {
        std::cout << "Exiting...\n";
        break;
      } else {
        std::cout << "Unknown command: " << command << "\n";
        std::cout << "Type HELP for available commands" << "\n";
      }
    } catch (const std::exception &e) {
      std::cerr << "Error executing command on line " << lineNumber << ": "
                << line << std::endl;
      std::cerr << "  Reason: " << e.what() << "\n";
    }
  }
}

int main(int argc, char* argv[]) {
  std::cout << "=== Memory Manager Test Program ===\n";

  MemoryManager* mgr = createMemoryManager();
  executeCommands(mgr);
  deleteMemoryManager(mgr);
  std::cout << "=== Program terminated successfully ===" << std::endl;

  return 0;
}