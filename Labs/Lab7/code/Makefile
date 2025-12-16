# CPPFLAGS := -std=c++11 -Wall
CPPFLAGS := -std=c++11 -Wall -fsanitize=address,leak,undefined
OBJS := transport.o main.o
SUBMIT := transport.cpp

SSH_REMOTE_DIR = hligi@csl2wk27.cse.ust.hk:~/Labs
SSH_LOCAL_DIR = ../../Lab7

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	CPPFLAGS := -std=c++11 -Wall -g -fsanitize=address,undefined
endif

all: package lab7

lab7: $(OBJS)
	g++ $(CPPFLAGS) -o $@ $(OBJS)

lab7-leak: $(OBJS)
	g++ $(CPPFLAGS) -fsanitize=address,leak,undefined -o $@ $(OBJS)

%.o : %.cpp
	g++ $(CPPFLAGS) -c $<

clean:
	-rm -f *.o lab7
	-rm CODE.zip
	-rm ../CODE.zip

package:
	-zip -D -q CODE $(SUBMIT)
	-cp CODE.zip ../

upload:
	make clean
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)