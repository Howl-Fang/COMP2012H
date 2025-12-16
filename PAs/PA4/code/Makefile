MAKEFLAGS += -j
CPPFLAGS :=-std=c++11 -Wall -Werror=vla
OBJS := utils.o post.o user.o social.o main.o
SUBMIT := utils.cpp post.cpp user.cpp social.cpp
EXE := pa4

SSH_REMOTE_DIR = hligi@csl2wk27.cse.ust.hk:~/PAs
SSH_LOCAL_DIR = ../../PA4

UNAME_S := $(shell uname -s)
CPPFLAGSEXT := -fsanitize=address,leak,undefined
ifeq ($(UNAME_S),Darwin)
	CPPFLAGSEXT := -fsanitize=address,undefined
endif

all: package pa4-leak

pa4: $(OBJS)
	g++ $(CPPFLAGS) -o $(EXE) $(OBJS)

pa4-leak: $(OBJS)
	g++ $(CPPFLAGS) $(CPPFLAGSEXT) -o $(EXE) $(OBJS)

%.o: %.cpp
	g++ $(CPPFLAGS) -c $<

clean:
	-rm -f *.o pa4 pa4-leak
	-rm CODE.zip
	-rm ../CODE.zip

package:
	-zip -D -q CODE $(SUBMIT)
	-cp CODE.zip ../

upload:
	make clean
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)