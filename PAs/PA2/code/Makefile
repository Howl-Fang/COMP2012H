CXX = g++
# CXXFLAGS = -Wall -g -std=c++11
# CXXFLAGS = -Wall -g -std=c++11 -fsanitize=address,undefined -O3
CXXFLAGS = -Wall -g -std=c++11 -fsanitize=address,undefined
OBJ = FlightSeq.o Flight.o ScheduledFlightSeq.o ScheduledFlight.o Airport.o Airline.o FlightManagementSystem.o UI.o
SUBMIT = Airline.cpp Airport.cpp Flight.cpp FlightManagementSystem.cpp FlightSeq.cpp ScheduledFlight.cpp ScheduledFlightSeq.cpp
TARGET = flight
TARGET_TEST = test
SSH_REMOTE = cs2
SSH_REMOTE_DIR = $(SSH_REMOTE):~/PAs
SSH_REMOTE_CODE_DIR = ~/PAs/PA2/code
SSH_LOCAL_DIR = ../../PA2


# Detect the operating system
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    OS = unix
else ifeq ($(UNAME_S),Linux)  
    OS = unix
else
    OS = windows  
endif

ifeq ($(UNAME_S),Linux)
	CXXFLAGS = -Wall -g -std=c++11 -fsanitize=address,undefined,leak
endif

all: $(TARGET) $(TARGET_TEST)
	-zip -D -9 -q CODE $(SUBMIT)
	-cp CODE.zip ../
	# rm -f *.o
	# rm -rf *.dSYM

$(TARGET): $(OBJ) main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TARGET_TEST): $(OBJ) GivenTests.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TARGET)-given: $(OBJ) GivenTests.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<


clean:
ifeq ($(OS),unix)
	rm -f $(OBJ) $(TARGET) $(TARGET_TEST)
	rm -rf *.dSYM
	rm -f *.zip
	rm -f ../*.zip
else ifeq ($(OS),unix)
	rm -f $(OBJ) $(TARGET)
	rm -rf *.dSYM
	rm -f *.zip
	rm -f ../*.zip
else
	del $(TARGET).exe
	del $(OBJ)
endif

upload:
	make clean
	# scp -r $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)
	# rsync -avz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)
	rsync -auvz --delete -e ssh $(SSH_LOCAL_DIR) $(SSH_REMOTE_DIR)

# unavaliable below

ssh_connect:
	ssh $(SSH_REMOTE)
	cd $(SSH_REMOTE_CODE_DIR)
	pwd

ssh:
	# ssh $(SSH_REMOTE)
	# cd $(SSH_REMOTE_CODE_DIR)
	# pwd
	make ssh_connect
	make
	exit

ssh_flight:
	make ssh_connect
	./flight
	exit

ssh_test:
	make ssh_connect
	./test
	exit

ssh_clean:
	make ssh_connect
	make clean
	exit