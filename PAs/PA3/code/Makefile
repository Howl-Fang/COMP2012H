CPPFLAGS :=-std=c++11 -Wall -Werror=vla
OBJS := document.o search_engine.o main.o
SUBMIT := list.tpp map.tpp document.cpp search_engine.cpp
EXECUTABLE = pa3
SSH_REMOTE = cs2
SSH_REMOTE_DIR = $(SSH_REMOTE):~/PAs
SSH_LOCAL_DIR = ../../PA3

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    OS = unix
    CPPFLAGS := $(CPPFLAGS) -fsanitize=address,undefined
else ifeq ($(UNAME_S),Linux)  
    OS = unix
    CPPFLAGS := $(CPPFLAGS) -fsanitize=address,undefined,leak
else
    OS = windows  
endif

pa3: package $(OBJS)
	g++ $(CPPFLAGS) -o $@ $(OBJS)

# pa3-leak: $(OBJS)
# 	g++ $(CPPFLAGS) -fsanitize=address,leak,undefined -o $@ $(OBJS)

%.o: %.cpp
	g++ $(CPPFLAGS) -c $<

# For grading use only
unpack-test:
	unzip pa3-given-tests.zip

package:
	-zip -D -9 -q CODE $(SUBMIT)
	-cp CODE.zip ../

clean:
ifeq ($(OS),unix)
	rm -f $(EXECUTABLE) $(OBJS) $(TARGET) $(TARGET_TEST)
	rm -rf *.dSYM
	rm -f *.zip
	rm -f ../*.zip
else
	del $(TARGET).exe
	del $(OBJ)
endif

upload:
	make clean
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)
