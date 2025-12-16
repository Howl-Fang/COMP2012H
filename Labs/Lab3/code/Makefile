CXX = g++
# CXXFLAGS = -std=c++11 -Wall -g -fsanitize=address,leak,undefined
CXXFLAGS = -std=c++11 -Wall -g -fsanitize=address,undefined
# LDFLAGS = -fsanitize=address,leak,undefined
LDFLAGS = -fsanitize=address,undefined

SRCS = main.cpp mem_types.cpp
OBJS = $(SRCS:.cpp=.o)
# OBJS = main.o mem_types.o


EXE_ARRAY = mem_array
EXE_LINKED_LIST = mem_linked_list

.PHONY: all clean

all: $(EXE_ARRAY) $(EXE_LINKED_LIST)

mem_array: $(OBJS) mem_array.o
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

mem_linked_list: $(OBJS) mem_linked_list.o
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	-rm -f $(EXE_ARRAY) $(EXE_LINKED_LIST) $(OBJS) mem_array.o mem_linked_list.o