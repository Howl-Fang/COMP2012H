CXX = g++
CXXFLAGS = -std=c++11 -Wall -g -fsanitize=address,leak,undefined
LDFLAGS = -fsanitize=address,leak,undefined

SRCS = main.cpp submission.cpp config.cpp assignment.cpp
OBJS = $(SRCS:.cpp=.o)

SSH_REMOTE = hligi@csl2wk27.cse.ust.hk
SSH_REMOTE_DIR = hligi@csl2wk27.cse.ust.hk:~/Labs
SSH_REMOTE_CODE_DIR = ~/Labs/Lab4/code
SSH_LOCAL_DIR = ../../Lab4

EXE = lab4

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	CXXFLAGS = -std=c++11 -Wall -g -fsanitize=address,undefined
	LDFLAGS = -fsanitize=address,undefined
endif

.PHONY: clean

all: $(EXE)
	-zip -D -9 -q CODE ./*.cpp
	-cp CODE.zip ../

$(EXE): $(OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	-rm -rf $(OBJS) $(EXE)
	-rm -rf *.zip
	-rm -rf ../*.zip

upload:
	make clean
	# scp -r $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)
	# rsync -avz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)