CPPFLAGS :=-std=c++11 -Wall -Werror=vla
OBJS := drink.o bst.o main.o
SUBMIT := bst.cpp bst.tpp
EXE := lab8

SSH_REMOTE_DIR = cslab:Labs
SSH_LOCAL_DIR = ../../Lab8

UNAME_S := $(shell uname -s)
CPPFLAGSEXT := -fsanitize=address,leak,undefined
ifeq ($(UNAME_S),Darwin)
	CPPFLAGSEXT := -fsanitize=address,undefined
endif

all: package lab8-leak

lab8: $(OBJS)
	g++ $(CPPFLAGS) -o $(EXE) $(OBJS)

lab8-leak: $(OBJS)
	g++ $(CPPFLAGS) $(CPPFLAGSEXT) -o $(EXE) $(OBJS)

%.o : %.cpp
	g++ $(CPPFLAGS) -c $<

clean:
	-rm -f *.o lab8 lab8-leak
	-rm CODE.zip
	-rm ../CODE.zip

package:
	-zip -D -q CODE $(SUBMIT)
	-cp CODE.zip ../

upload: clean
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)