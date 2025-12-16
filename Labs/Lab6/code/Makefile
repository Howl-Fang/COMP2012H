CXX = g++
CXXFLAGS = -std=c++11 -Wall -g -fsanitize=address,undefined,leak
SUBMIT = spotify.cpp playlist.cpp

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	CXXFLAGS := -std=c++11 -Wall -g -fsanitize=address,undefined
endif

SSH_REMOTE_DIR = hligi@csl2wk27.cse.ust.hk:~/Labs
SSH_LOCAL_DIR = ../../Lab6

all: package spotify_emulator

spotify_emulator: main.o spotify.o playlist.o
	$(CXX) $(CXXFLAGS) -o spotify_emulator main.o spotify.o playlist.o

main.o: main.cpp spotify.h playlist.h
	$(CXX) $(CXXFLAGS) -c main.cpp

spotify.o: spotify.cpp spotify.h playlist.h
	$(CXX) $(CXXFLAGS) -c spotify.cpp

playlist.o: playlist.cpp playlist.h
	$(CXX) $(CXXFLAGS) -c playlist.cpp

clean:
	-rm -f *.o spotify_emulator
	-rm CODE.zip
	-rm ../CODE.zip

package:
	-zip -D -9 -q CODE $(SUBMIT)
	-cp CODE.zip ../

upload:
	make clean
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)